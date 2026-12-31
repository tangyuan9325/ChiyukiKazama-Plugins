#include "Pickup.h"
#include <Windows.h>

namespace pickup {
namespace {
thread_local bool inside = false;

template<class T>
T& Field(void* object, uint32_t offset) {
    return *reinterpret_cast<T*>(static_cast<uint8_t*>(object) + offset);
}

// Entity and item type values from the 7.3 client enums. None are item IDs.
enum class EntityType : uint32_t {
    DropItem = 17, GatherPoint = 21, GatherObject = 22, Chest = 26, EnvAnimal = 34
};
enum class Interaction : uint32_t { Pickup = 1, OneIntee = 2, MultiIntee = 3 };
enum class ConfigType : uint32_t { Material = 2, Reliquary = 3 };

uint32_t RuntimeAt(void* self, const Profile& p, int index) {
    // List<uint32_t> is appended by Add, in the same order as the pickup rows.
    auto list = Field<void*>(self, p.pickupIds);
    if (!list || Field<int>(list, 0x18) != index + 1) return 0;
    auto array = Field<void*>(list, 0x10);
    if (!array || Field<int>(array, 0x18) <= index) return 0;
    return Field<uint32_t>(array, 0x20 + 4 * static_cast<uint32_t>(index));
}

void* ComponentConfig(const Game& game, void* entity) {
    // InitComponents populates slot 26 for both equipment and materials.
    // Validate the actual runtime class before using either payload layout.
    const auto& p = *game.profile;
    auto manager = Field<void*>(entity, p.manager);
    auto array = manager ? Field<void*>(manager, p.components) : nullptr;
    constexpr uint32_t slot = 26;
    if (!array || Field<uint32_t>(array, 0x18) <= slot) return nullptr;
    auto component = Field<void*>(array, 0x20 + slot * sizeof(void*));
    if (!component) return nullptr;
    auto type = Field<void*>(component, 0);
    if (!type) return nullptr;
    if (type == *game.materialClass) return Field<void*>(component, p.materialConfig);
    if (type == *game.equipmentClass) return Field<void*>(component, p.equipmentConfig);
    return nullptr;
}

// IL2CPP strings remain owned by the game. Copy names before the next native call.
std::wstring_view ManagedText(void* value) {
    if (!value) return {};
    const auto count = Field<int>(value, 0x10);
    if (count <= 0 || count > 160) return {};
    return {&Field<wchar_t>(value, 0x14), static_cast<size_t>(count)};
}

constexpr auto SearchIcon = L"UI_Icon_Intee_Investigation";

bool SearchPoint(const Game& game, void* entity) {
    if (!game.gadgetClass || !*game.gadgetClass) return false;
    const auto& p = *game.profile;
    auto config = Field<void*>(entity, p.entityConfig);
    if (!config || Field<void*>(config, 0) != *game.gadgetClass) return false;
    const auto key = ManagedText(Field<void*>(config, p.jsonName));
    const auto icon = ManagedText(Field<void*>(config, 0x58));
    return icon == SearchIcon && (key == L"SearchPoint" || key.starts_with(L"SearchPoint_") ||
           key == L"SearchPointV2" || key.find(L"_SearchPoint_") != std::wstring_view::npos);
}

// The interaction list can be inserted into by priority. Its 8-byte entries
// hold a runtime ID and a sub-option. Never select a previously present row.
int InteractionIndex(void* self, void* panel, const Profile& p, uint32_t runtime, int& count) {
    auto list = Field<void*>(self, p.interactionIds);
    auto group = Field<void*>(panel, 0x20);
    auto rows = group ? Field<void*>(group, 0x40) : nullptr;
    if (!list || !rows) return -2;
    const int n = Field<int>(list, 0x18);
    if (n < 0 || n > 1024 || Field<int>(rows, 0x18) != n) return -2;
    count = n;
    if (!n) return -1;
    auto array = Field<void*>(list, 0x10);
    if (!array || Field<int>(array, 0x18) < n) return -2;
    int found = -1;
    for (int i = 0; i < n; ++i) {
        const auto entry = Field<uint64_t>(array, 0x20 + 8 * static_cast<uint32_t>(i));
        if (static_cast<uint32_t>(entry) != runtime) continue;
        if (entry != runtime || found != -1) return -2;
        found = i;
    }
    return found;
}

int IgnoreInvalidRead(unsigned code) {
    return code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_IN_PAGE_ERROR
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH;
}

// Notify 311 contains separate repeated fields for item IDs and item types.
// The dialog branch prioritizes category warnings. Leave all mixed payloads alone.
enum class LimitMode : uint32_t { Default, Toast, Dialog, Nonblock };
struct LimitContext {
    uint32_t id{};
    LimitMode mode{};
};
thread_local LimitContext limitContext;

LimitContext ReadLimit(void* message, const Profile& p) {
    __try {
        if (!message) return {};
        const auto mode = Field<LimitMode>(message, 0x28);
        if (mode > LimitMode::Nonblock) return {};
        auto types = Field<void*>(message, p.limitTypes);
        if (types && Field<int>(types, 0x18) != 0) return {};
        auto ids = Field<void*>(message, p.limitIds);
        if (!ids || Field<int>(ids, 0x18) != 1) return {};
        auto array = Field<void*>(ids, 0x10);
        if (!array || Field<int>(array, 0x18) < 1) return {};
        return {Field<uint32_t>(array, 0x20), mode};
    } __except (IgnoreInvalidRead(GetExceptionCode())) { return {}; }
}

} // namespace

ResolvedItem Game::Resolve(uint32_t runtime) const {
    if (!runtime || !*globals) return {};
    const auto& p = *profile;
    auto scene = Field<void*>(*globals, p.scene);
    auto entity = scene ? findEntity(scene, runtime) : nullptr;
    if (!entity || Field<uint32_t>(entity, p.runtimeId) != runtime) return {};

    const auto type = Field<EntityType>(entity, p.entityType);
    if (type == EntityType::Chest && SearchPoint(*this, entity)) return {{0, Kind::Investigate}};
    const bool gather = type == EntityType::GatherPoint || type == EntityType::GatherObject ||
                        type == EntityType::EnvAnimal;
    if (!gather && type != EntityType::DropItem) return {};

    auto config = ComponentConfig(*this, entity);
    uint32_t expected{};
    if (!config && gather) {
        // The native pickup request resolves a gather record by gadget config ID.
        // Only the converted material ID is valid as an item key.
        const auto gadget = Field<uint32_t>(entity, p.gadgetId);
        auto record = gadget ? findGather(gadget) : nullptr;
        if (!record) return {};
        expected = gatherItemId(Field<uint32_t>(record, p.gatherItem));
        if (expected) config = findItem(expected);
    }
    if (!config) return {};
    const auto id = itemId(config);
    if (!id || (expected && expected != id)) return {};
    const auto category = static_cast<ConfigType>(itemType(config));
    if (!gather && category == ConfigType::Reliquary) return {{id, Kind::Relic}, config};
    if (category != ConfigType::Material) return {};
    if (gather) {
        const auto gadget = Field<uint32_t>(entity, p.gadgetId);
        void* source = gadget && Field<void*>(entity, p.entityConfig) ? entity : nullptr;
        return {{id, Kind::Gather}, config, source, gadget};
    }

    const auto rank = itemRank(id);
    if (rank < 1 || rank > 4) return {};
    return {{id, static_cast<Kind>(rank - 1)}, config};
}

uint64_t Now() {
    FILETIME t;
    GetSystemTimeAsFileTime(&t);
    return ((uint64_t(t.dwHighDateTime) << 32) | t.dwLowDateTime) / 10000;
}

void Engine::Configure(Rules config) {
    std::lock_guard guard(lock);
    rules = std::move(config);
    history.ClearRecent();
    nameMatches.clear();
    investigate = rules.Match({0, Kind::Investigate});
    enabled = rules.enabled;
}

void Engine::Restore(std::string_view data) {
    std::lock_guard guard(lock);
    history.Restore(data, Now());
}

std::string Engine::Bans() {
    std::lock_guard guard(lock);
    return history.ActiveBans(Now());
}

bool Engine::Accept(const ResolvedItem& item) {
    try {
        std::unique_lock guard(lock);
        if (!rules.Eligible(item)) return false;
        bool named = false;
        if (item.id && !rules.names.empty() && !rules.ids.contains(item.id)) {
            // Resolve only a newly encountered ID, on the game's pickup thread.
            // Different gathering sources can produce the same inventory item.
            guard.unlock();
            const int language = game.language ? game.language() : 0;
            if (!language) return false;
            guard.lock();
            if (language != listLanguage) {
                nameMatches.clear();
                listLanguage = language;
            }
            const uint64_t key = (uint64_t(item.gadget) << 32) | item.id;
            if (auto it = nameMatches.find(key); it != nameMatches.end()) {
                named = it->second;
            } else {
                guard.unlock();
                const std::wstring name(ManagedText(game.itemName(item.config)));
                std::wstring source;
                if (item.source) source = ManagedText(game.gadgetName(item.source));
                if (name.empty()) return false;
                guard.lock();
                // The worker may have reloaded the list during either native call.
                named = rules.names.contains(name) || rules.names.contains(source);
                nameMatches.emplace(key, named);
            }
        }
        return rules.Match(item, named) && history.Allow(item, Now());
    } catch (...) {
        return false;
    }
}

void Engine::Remember(uint32_t id) {
    std::lock_guard guard(lock);
    if (rules.enabled && rules.silent) history.Remember(id, GetTickCount64());
}

void Engine::OnLimit(void* self, void* message, void* method) {
    // Preserve the game's dispatch of ItemAddExceedLimitNotify even when the
    // presentation is filtered. Nested messages must never share IDs.
    const auto previous = limitContext;
    limitContext = ReadLimit(message, *game.profile);
    __try {
        game.limit(self, message, method);
    } __finally {
        limitContext = previous;
    }
}

bool Engine::Hide(void* caller, uint32_t returnOffset) {
    if (!limitContext.id || !game.limitHandler ||
        caller != static_cast<uint8_t*>(game.limitHandler) + returnOffset) return false;
    // Some action reasons turn a normal dialog into a nonblocking one.
    if ((limitContext.mode == LimitMode::Toast) != (returnOffset == ToastReturn) ||
        (limitContext.mode == LimitMode::Nonblock && returnOffset != NonblockReturn)) return false;
    std::lock_guard guard(lock);
    return rules.enabled && rules.silent && history.Consume(limitContext.id, GetTickCount64());
}

void Engine::OnDialog(void* message, bool flag, int type, void* callback, void* caller) {
    if (!message || flag || type != 1 || callback || !Hide(caller, DialogReturn))
        game.dialog(message, flag, type, callback);
}

void Engine::OnToast(void* self, void* message, bool a, bool b, void* caller) {
    if (!self || !message || a || b || !Hide(caller, ToastReturn))
        game.toast(self, message, a, b);
}

void Engine::OnNonblock(void* message, bool flag, int type, void* caller) {
    if (!message || flag || type != 1 || !Hide(caller, NonblockReturn))
        game.nonblock(message, flag, type);
}

int Engine::Before(void* self, void*& panel) {
    __try {
        panel = Field<void*>(self, game.profile->panel);
        return panel ? game.count(panel) : -1;
    } __except (IgnoreInvalidRead(GetExceptionCode())) { return -1; }
}

void Engine::After(void* self, void* panel, int before) {
    // AddPickupOption(-1) appends in the pickup list. The other interactions
    // follow that list in GetOptionAt. Never act on the previous last entry.
    __try {
        if (before < 0 || before >= 1024 || Field<void*>(self, game.profile->panel) != panel ||
            game.count(panel) != before + 1) return;
        void* row = game.at(panel, before);
        if (!row || !Field<void*>(row, 0x10)) return;
        const auto& p = *game.profile;
        const auto runtime = RuntimeAt(self, p, before);
        const auto item = game.Resolve(runtime);
        // The native name getters can touch game resources. Recheck the row last.
        if (!item || !Accept(item) || Field<void*>(self, p.panel) != panel ||
            game.count(panel) != before + 1 || game.at(panel, before) != row ||
            RuntimeAt(self, p, before) != runtime) return;

        Select(self, panel, before, item);
    } __except (IgnoreInvalidRead(GetExceptionCode())) {
        // Do not retry if the native panel disappeared during a transition.
    }
}

void Engine::Select(void* self, void* panel, int index, Item item) {
    int& selected = Field<int>(self, game.profile->selected);
    const int old = selected;
    __try {
        selected = index;
        if (game.execute(self) && item.id) Remember(item.id);
    } __finally {
        if (Field<void*>(self, game.profile->panel) == panel) selected = old;
    }
}

void Engine::OnInteraction(void* self, void* option, void* method) {
    if (inside || !self || !option || !investigate.load()) {
        game.addInteraction(self, option, method);
        return;
    }
    inside = true;
    __try {
        const auto& p = *game.profile;
        uint32_t runtime = 0;
        void* panel = nullptr;
        int before = -1;
        __try {
            panel = Field<void*>(self, p.panel);
            // Only OneIntee. Reject menus and any overridden action icon.
            if (panel && Field<Interaction>(option, p.optionKind) == Interaction::OneIntee &&
                ManagedText(Field<void*>(option, p.optionIcon)) == SearchIcon) {
                const auto id = Field<uint32_t>(option, p.optionRuntime);
                if (id && InteractionIndex(self, panel, p, id, before) == -1) runtime = id;
            }
        } __except (IgnoreInvalidRead(GetExceptionCode())) { runtime = 0; }

        game.addInteraction(self, option, method);
        if (!runtime) return;
        __try {
            if (Field<void*>(self, p.panel) != panel) return;
            const auto item = game.Resolve(runtime);
            if (item.kind != Kind::Investigate || Field<void*>(self, p.panel) != panel) return;
            int after = -1;
            const int slot = InteractionIndex(self, panel, p, runtime, after);
            const int pickups = game.count(panel);
            if (slot < 0 || after != before + 1 || pickups < 0 || pickups > 1024) return;
            auto ids = Field<void*>(self, p.pickupIds);
            if (!ids || Field<int>(ids, 0x18) != pickups) return;
            auto row = game.at(panel, pickups + slot);
            if (!row || !Field<void*>(row, 0x10) || Field<void*>(self, p.panel) != panel ||
                game.count(panel) != pickups || game.at(panel, pickups + slot) != row ||
                InteractionIndex(self, panel, p, runtime, after) != slot || after != before + 1 ||
                !Accept(item)) return;
            Select(self, panel, pickups + slot, item);
        } __except (IgnoreInvalidRead(GetExceptionCode())) {}
    } __finally {
        inside = false;
    }
}

void Engine::OnAdd(void* self, void* option, void* method) {
    if (inside || !self || !option || !enabled.load()) {
        game.add(self, option, method);
        return;
    }
    inside = true;
    __try {
        void* panel = nullptr;
        int before = Before(self, panel);
        game.add(self, option, method);
        After(self, panel, before);
    } __finally {
        inside = false;
    }
}

}
