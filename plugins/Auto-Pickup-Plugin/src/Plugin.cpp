// Based on Autopickup by 花生. The launcher owns installation and enablement.
#include "Storage.h"
#include <Windows.h>
#include <MinHook.h>
#include <intrin.h>

namespace pickup {
namespace {
Engine engine;

void OnAdd(void* self, void* option, void* method) {
    engine.OnAdd(self, option, method);
}

void OnInteraction(void* self, void* option, void* method) {
    engine.OnInteraction(self, option, method);
}
void OnLimit(void* self, void* message, void* method) {
    engine.OnLimit(self, message, method);
}
void OnDialog(void* message, bool flag, int type, void* callback) {
    engine.OnDialog(message, flag, type, callback, _ReturnAddress());
}
void OnToast(void* self, void* message, bool a, bool b) {
    engine.OnToast(self, message, a, b, _ReturnAddress());
}
void OnNonblock(void* message, bool flag, int type) {
    engine.OnNonblock(message, flag, type, _ReturnAddress());
}

bool Install(uint8_t* base, const Profile& p, Features features) {
    if (MH_Initialize() != MH_OK) return false;
    auto& g = engine.game;
    auto address = [&](Site s) { return base + p.sites[s].rva; };
    g.profile = &p;
    g.execute = reinterpret_cast<decltype(g.execute)>(address(Execute));
    g.count = reinterpret_cast<decltype(g.count)>(address(Count));
    g.at = reinterpret_cast<decltype(g.at)>(address(OptionAt));
    g.globals = reinterpret_cast<void**>(base + p.globals);
    g.materialClass = reinterpret_cast<void**>(base + p.materialClass);
    g.equipmentClass = reinterpret_cast<void**>(base + p.equipmentClass);
    if (features.investigate) g.gadgetClass = reinterpret_cast<void**>(base + p.gadgetClass);
    g.findEntity = reinterpret_cast<decltype(g.findEntity)>(address(FindEntity));
    g.itemId = reinterpret_cast<decltype(g.itemId)>(address(ItemId));
    g.itemType = reinterpret_cast<decltype(g.itemType)>(address(ItemType));
    g.itemRank = reinterpret_cast<decltype(g.itemRank)>(address(ItemRank));
    g.findGather = reinterpret_cast<decltype(g.findGather)>(address(FindGather));
    g.gatherItemId = reinterpret_cast<decltype(g.gatherItemId)>(address(GatherItemId));
    g.findItem = reinterpret_cast<decltype(g.findItem)>(address(FindItem));
    if (features.names) {
        g.language = reinterpret_cast<decltype(g.language)>(address(Language));
        g.itemName = reinterpret_cast<decltype(g.itemName)>(address(ItemName));
        g.gadgetName = reinterpret_cast<decltype(g.gadgetName)>(address(GadgetName));
    } else {
        OutputDebugStringW(L"Autopickup: localized list matching unavailable.");
    }
    if (MH_CreateHook(address(Add), OnAdd, reinterpret_cast<void**>(&g.add)) != MH_OK ||
        MH_EnableHook(address(Add)) != MH_OK) {
        MH_Uninitialize();
        return false;
    }

    if (features.investigate &&
        (MH_CreateHook(address(AddInteraction), OnInteraction,
                       reinterpret_cast<void**>(&g.addInteraction)) != MH_OK ||
         MH_EnableHook(address(AddInteraction)) != MH_OK)) {
        MH_RemoveHook(address(AddInteraction));
        OutputDebugStringW(L"Autopickup: single interaction hook unavailable.");
    }

    // Limit notifications are optional. A conflicting tip plugin must not
    // prevent normal pickup or leave a partially installed set of hooks.
    if (features.silent && !GetModuleHandleW(L"TipSilent.dll")) {
        g.limitHandler = address(ItemLimit);
        auto queue = [&]<class Fn>(Site site, Fn replacement, Fn& original) {
            return MH_CreateHook(address(site), reinterpret_cast<void*>(replacement),
                                 reinterpret_cast<void**>(&original)) == MH_OK &&
                   MH_QueueEnableHook(address(site)) == MH_OK;
        };
        if (!queue(TipDialog, OnDialog, g.dialog) ||
            !queue(TipNonblock, OnNonblock, g.nonblock) ||
            !queue(TipToast, OnToast, g.toast) ||
            !queue(ItemLimit, OnLimit, g.limit) || MH_ApplyQueued() != MH_OK) {
            for (auto site : {ItemLimit, TipToast, TipNonblock, TipDialog}) MH_RemoveHook(address(site));
            OutputDebugStringW(L"Autopickup: limit filtering unavailable.");
        }
    }
    return true;
}

void Run(HMODULE module) {
    const auto& p = *engine.game.profile;
    auto base = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
    Features features;
    if (!MatchesImage(p, base, features)) {
        OutputDebugStringW(L"Autopickup: unsupported image or pickup method already modified.");
        return;
    }
    wchar_t path[1024];
    const DWORD len = GetModuleFileNameW(module, path, 1024);
    if (!len || len >= 1024) return;
    const auto slash = wcsrchr(path, L'\\');
    if (!slash) return;
    slash[1] = 0;
    Storage storage(engine, path);
    storage.Poll();

    // Both launchers load once per process. Keep callbacks and the worker
    // resident together; never wait for a worker under the loader lock.
    HMODULE pinned{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                            reinterpret_cast<LPCWSTR>(module), &pinned)) return;
    if (!Install(base, p, features)) {
        OutputDebugStringW(L"Autopickup: hook setup failed.");
        return;
    }
    for (;;) {
        Sleep(1000);
        storage.Poll();
    }
}

DWORD WINAPI Worker(void* self) {
    auto module = static_cast<HMODULE>(self);
    try { Run(module); }
    catch (...) {
        engine.Configure({});
        OutputDebugStringW(L"Autopickup: worker stopped.");
    }
    FreeLibraryAndExitThread(module, 0);
}
}
} // namespace pickup

BOOL WINAPI DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    wchar_t path[1024];
    const DWORD len = GetModuleFileNameW(nullptr, path, 1024);
    if (!len || len >= 1024) return TRUE;
    const auto slash = wcsrchr(path, L'\\');
    const auto profile = pickup::SelectProfile(slash ? slash + 1 : path);
    if (!profile) return TRUE;
    pickup::engine.game.profile = profile;
    HMODULE reference{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                            reinterpret_cast<LPCWSTR>(module), &reference)) return FALSE;
    auto thread = CreateThread(nullptr, 0, pickup::Worker, reference, 0, nullptr);
    if (!thread) return FALSE;
    CloseHandle(thread);
    return TRUE;
}
