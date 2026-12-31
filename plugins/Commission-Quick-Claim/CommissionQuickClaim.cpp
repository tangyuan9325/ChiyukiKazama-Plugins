#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>

#include <MinHook.h>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

enum CQCStatus
{
    CQC_UNBOUND = 0,
    CQC_WAITING_FOR_OBJECT = 1,
    CQC_READY = 2,
    CQC_PENDING = 3,
    CQC_STAGE_FAILED = 4,
    CQC_INVALID_BINDING = 5,
    CQC_STOPPED = 6,
    CQC_UNSUPPORTED_GAME = 7,
    CQC_HOOK_FAILED = 8
};

enum CQCDiagnosticCode
{
    CQC_DIAG_NONE = 0, CQC_DIAG_INITIALIZED = 1, CQC_DIAG_TRIGGERED = 2,
    CQC_DIAG_STAGE_CALLED = 3, CQC_DIAG_UNBOUND = 4, CQC_DIAG_NOT_READY = 5,
    CQC_DIAG_BUSY = 6, CQC_DIAG_MISSING_TYPE = 7, CQC_DIAG_ALLOCATION_FAILED = 8,
    CQC_DIAG_CALLBACK_FAILED = 9, CQC_DIAG_EXCEPTION = 10, CQC_DIAG_UNSUPPORTED = 11,
    CQC_DIAG_HOOK_FAILED = 13, CQC_DIAG_STOPPED = 14
};

typedef struct CQCDiagnostic
{
    uint32_t size;
    uint32_t code;
    uint32_t stage;
    uint32_t tick;
    uint64_t sequence;
    char message[192];
} CQCDiagnostic;

typedef int (__cdecl *CQCStageCallback)(void* context, uintptr_t object, unsigned stage);

typedef struct CQCBinding
{
    uint32_t size;
    uint32_t abi_version;
    uintptr_t module_base;
    uintptr_t root_slot_rva;
    uintptr_t object_offset;
    uintptr_t required_pointer_offset;
    uintptr_t ready_byte_offset;
    CQCStageCallback stage_callback;
    void* context;
} CQCBinding;

static int __cdecl CommissionQuickClaimBind(const CQCBinding* binding);
static int __cdecl CommissionQuickClaimTick(void);
static int __cdecl CommissionQuickClaimReloadConfig(void);
static void __cdecl CommissionQuickClaimShutdown(void);

namespace commission_quick_claim
{
    struct RecoveredLayout
    {
        std::uintptr_t root_slot_rva;
        std::uintptr_t object_offset;
        std::uintptr_t required_pointer_offset;
        std::uintptr_t ready_byte_offset;
        std::uintptr_t slot_20;
        std::uintptr_t slot_28;
        std::uintptr_t slot_30;
        std::uintptr_t slot_38;
        std::uintptr_t slot_40;
    };

    inline constexpr std::uint32_t kSecondStageDelayMs = 600;
    inline constexpr int kDefaultClaimAllKey = 120;

    using StageCall = bool (*)(void* context, unsigned stage) noexcept;

    enum class TickResult { idle, first_failed, first_called, second_called, second_failed };

    class Scheduler
    {
    public:
        TickResult tick(bool ready, std::uint32_t now, bool claim_pressed,
                        StageCall call, void* context) noexcept;
        void reset() noexcept;
        bool pending() const noexcept { return pending_; }

    private:
        bool pending_{};
        std::uint32_t deadline_{};
    };

    int parse_claim_key(const char* text) noexcept;

    bool read_bytes(std::uintptr_t address, void* output, std::size_t size) noexcept;
    bool valid_user_pointer(std::uintptr_t address) noexcept;
    std::uintptr_t find_ready_object(std::uintptr_t module_base,
                                     const RecoveredLayout& layout) noexcept;
    bool object_ready(std::uintptr_t object, const RecoveredLayout& layout) noexcept;
}

namespace commission_quick_claim
{
    using AllocateRequest = std::uintptr_t (__fastcall *)(std::uintptr_t klass, std::uintptr_t zero,
                                                          std::uintptr_t type_rva, std::uintptr_t zero2);
    using SendRequest = void (__fastcall *)(std::uintptr_t client, std::uintptr_t request,
                                            unsigned option, std::uintptr_t zero);

    enum class SubmitResult { called, invalid_stage, missing_client, missing_type, allocation_failed };

    struct GameBackend
    {
        std::uintptr_t module_base{};
        std::uintptr_t first_type_rva{}, second_type_rva{};
        AllocateRequest allocate{};
        SendRequest send{};
        SubmitResult submit(std::uintptr_t client, unsigned stage) const;
    };

    inline constexpr std::uint32_t kLiveGameTimestamp = 1788945104;
    inline constexpr std::uint32_t kLiveGameImageSize = 0x1B0AD000;
    inline constexpr RecoveredLayout kLiveGameLayout{
        0x05783DE8, 0xA080, 0xC0, 0xF1,
        0x0724A3B0, 0x118834D0, 0x057CF260, 0x057B4FF8, 0x0F2002A0
    };
}

namespace commission_quick_claim
{
    void diagnostic(unsigned code, unsigned stage, const char* text) noexcept;
    CQCDiagnostic last_diagnostic() noexcept;
    void start_native_runtime(HMODULE module) noexcept;
    void set_runtime_status(int value) noexcept;
}

namespace commission_quick_claim
{
    namespace
    {
        bool space(char c) noexcept { return c == ' ' || c == '\t'; }

        bool trailing(char c) noexcept
        {
            return space(c) || c == '\r' || c == '\n' || c == '\v' || c == '\f';
        }

        char* trim(char* value) noexcept
        {
            while (space(*value)) ++value;
            auto end = value + std::strlen(value);
            while (end > value && trailing(end[-1])) --end;
            *end = '\0';
            return value;
        }

        bool equal_ascii_ci(const char* left, const char* right) noexcept
        {
            for (;;)
            {
                auto a = static_cast<unsigned char>(*left++);
                auto b = static_cast<unsigned char>(*right++);
                if (a >= 'A' && a <= 'Z') a = static_cast<unsigned char>(a + 'a' - 'A');
                if (b >= 'A' && b <= 'Z') b = static_cast<unsigned char>(b + 'a' - 'A');
                if (a != b) return false;
                if (!a) return true;
            }
        }
    }

    int parse_claim_key(const char* text) noexcept
    {
        if (!text) return kDefaultClaimAllKey;
        int key = kDefaultClaimAllKey;
        std::array<char, 64> section{};

        while (*text)
        {
            std::array<char, 256> line{};
            std::size_t used = 0;
            while (*text && used < line.size() - 1)
            {
                const char c = *text++;
                line[used++] = c;
                if (c == '\n') break;
            }
            char* start = line.data();
            while (space(*start)) ++start;
            if (!*start || *start == ';' || *start == '#' || *start == '\r' || *start == '\n') continue;
            if (*start == '[')
            {
                char* end = std::strchr(start, ']');
                section.fill(0);
                if (end)
                {
                    const auto length = static_cast<std::size_t>(end - start - 1);
                    const auto count = length < 62 ? length : std::size_t{62};
                    std::memcpy(section.data(), start + 1, count);
                }
                continue;
            }
            char* equal = std::strchr(start, '=');
            if (!equal) continue;
            *equal = '\0';
            if (!equal_ascii_ci(trim(start), "Value") || !equal_ascii_ci(section.data(), "ClaimAllKey")) continue;
            char* value = trim(equal + 1);
            unsigned number = 0;
            bool digits = *value != '\0';

            for (std::size_t i = 0; value[i] && !trailing(value[i]) && i < 31; ++i)
            {
                if (value[i] < '0' || value[i] > '9')
                {
                    digits = false;
                    break;
                }
                if (number > 254)
                {
                    digits = false;
                    break;
                }
                number = number * 10 + static_cast<unsigned>(value[i] - '0');
            }
            if (digits && number >= 1 && number <= 254) key = static_cast<int>(number);
        }
        return key;
    }
}

namespace commission_quick_claim
{
    TickResult Scheduler::tick(bool ready, std::uint32_t now, bool claim_pressed,
                               StageCall call, void* context) noexcept
    {
        if (!ready || !call) return TickResult::idle;

        if (pending_)
        {
            const auto difference = std::bit_cast<std::int32_t>(now - deadline_);
            if (difference < 0) return TickResult::idle;
            pending_ = false;
            return call(context, 1) ? TickResult::second_called : TickResult::second_failed;
        }

        if (claim_pressed)
        {
            if (!call(context, 0)) return TickResult::first_failed;
            pending_ = true;
            deadline_ = now + kSecondStageDelayMs;
            return TickResult::first_called;
        }

        return TickResult::idle;
    }

    void Scheduler::reset() noexcept
    {
        pending_ = false;
        deadline_ = 0;
    }
}

namespace commission_quick_claim
{
    bool valid_user_pointer(std::uintptr_t address) noexcept
    {
        return address >= 0x10000 && address <= 0x00007FFFFFFFFFFF;
    }

    bool read_bytes(std::uintptr_t address, void* output, std::size_t size) noexcept
    {
        if (!output || !size || !valid_user_pointer(address) ||
            size - 1 > std::numeric_limits<std::uintptr_t>::max() - address)
            return false;
        auto cursor = address;
        auto remaining = size;
        while (remaining)
        {
            MEMORY_BASIC_INFORMATION info{};
            if (!VirtualQuery(reinterpret_cast<void*>(cursor), &info, sizeof(info)) ||
                info.State != MEM_COMMIT || (info.Protect & (PAGE_GUARD | PAGE_NOACCESS)))
                return false;
            const auto access = info.Protect & 0xFF;
            if (access != PAGE_READONLY && access != PAGE_READWRITE && access != PAGE_WRITECOPY &&
                access != PAGE_EXECUTE_READ && access != PAGE_EXECUTE_READWRITE && access != PAGE_EXECUTE_WRITECOPY)
                return false;
            const auto region_end = reinterpret_cast<std::uintptr_t>(info.BaseAddress) + info.RegionSize;
            if (region_end <= cursor) return false;
            const auto available = region_end - cursor;
            const auto chunk = available < remaining ? available : remaining;
            cursor += chunk;
            remaining -= chunk;
        }
        __try
        {
            std::memcpy(output, reinterpret_cast<const void*>(address), size);
            return true;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    }

    namespace
    {
        template <typename T>
        bool read_at(std::uintptr_t base, std::uintptr_t offset, T& output) noexcept
        {
            if (offset > std::numeric_limits<std::uintptr_t>::max() - base) return false;
            return read_bytes(base + offset, &output, sizeof(output));
        }
    }

    bool object_ready(std::uintptr_t object, const RecoveredLayout& layout) noexcept
    {
        if (!valid_user_pointer(object)) return false;
        std::uintptr_t pointer{};
        std::uint8_t ready{};
        return read_at(object, layout.required_pointer_offset, pointer) && pointer != 0 &&
            read_at(object, layout.ready_byte_offset, ready) && ready != 0;
    }

    std::uintptr_t find_ready_object(std::uintptr_t module_base,
                                     const RecoveredLayout& layout) noexcept
    {
        if (!module_base || !layout.root_slot_rva || !layout.object_offset) return 0;
        std::uintptr_t root{}, object{};
        if (!read_at(module_base, layout.root_slot_rva, root) || !valid_user_pointer(root) ||
            !read_at(root, layout.object_offset, object) || !object_ready(object, layout))
            return 0;
        return object;
    }
}

namespace commission_quick_claim
{
    SubmitResult GameBackend::submit(std::uintptr_t client, unsigned stage) const
    {
        if (stage > 1) return SubmitResult::invalid_stage;
        if (!client || !allocate || !send) return SubmitResult::missing_client;
        const auto rva = stage == 0 ? first_type_rva : second_type_rva;
        std::uintptr_t klass{};
        if (module_base > UINTPTR_MAX - rva ||
            !read_bytes(module_base + rva, &klass, sizeof(klass)) || !valid_user_pointer(klass))
            return SubmitResult::missing_type;
        const auto request = allocate(klass, 0, rva, 0);
        if (!request) return SubmitResult::allocation_failed;

        send(client, request, 0, 0);
        return SubmitResult::called;
    }
}


namespace
{
    HMODULE self_module{};
    commission_quick_claim::Scheduler scheduler;
    commission_quick_claim::RecoveredLayout layout{};
    CQCBinding binding{};
    std::uintptr_t client_object{};
    std::atomic<int> status{CQC_UNBOUND};
    int claim_key = commission_quick_claim::kDefaultClaimAllKey;
    bool previous_claim{};

    bool invoke(void*, unsigned stage) noexcept
    {
        if (!binding.stage_callback || !client_object) return false;
        __try { return binding.stage_callback(binding.context, client_object, stage) != 0; }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            commission_quick_claim::diagnostic(CQC_DIAG_EXCEPTION, stage,
                                        "An exception occurred during the claim call. This operation was canceled.");
            return false;
        }
    }

    std::filesystem::path config_path()
    {
        std::wstring path(32768, L'\0');
        const DWORD length = GetModuleFileNameW(self_module, path.data(), static_cast<DWORD>(path.size()));
        if (!length || length >= path.size()) return {};
        path.resize(length);
        return std::filesystem::path(path).parent_path() / L"config.ini";
    }

    constexpr const char* config_template =
        "[General]\nName = CommissionQuickClaim\n"
        "Description = F9 quick claim with two-stage dispatch and status logging\n"
        "File = CommissionQuickClaim.dll\nVersion = 0.2.0\nLicense = AGPLv3\n\n"
        "[ClaimAllKey]\nName = Claim All Hotkey\nType = key\n"
        "Description = Select a key or enter a decimal Windows virtual-key code (1-254). "
        "Default: F9 (120). Restart the game after changes.\nValue = 120\n";
}

int __cdecl CommissionQuickClaimReloadConfig()
{
    try
    {
        const auto path = config_path();
        if (path.empty()) return 0;
        FILE* file{};
        if (_wfopen_s(&file, path.c_str(), L"rb") || !file)
        {
            if (std::filesystem::exists(path)) return 0;

            const HANDLE handle = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                                              CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (handle == INVALID_HANDLE_VALUE) return 0;
            DWORD written{};
            const auto length = static_cast<DWORD>(std::strlen(config_template));
            const bool ok = WriteFile(handle, config_template, length, &written, nullptr) && written == length;
            CloseHandle(handle);
            claim_key = commission_quick_claim::kDefaultClaimAllKey;
            return ok ? claim_key : 0;
        }
        std::string text;
        char buffer[4096];
        std::size_t count{};
        while ((count = std::fread(buffer, 1, sizeof(buffer), file)) != 0)
        {
            text.append(buffer, count);
            if (text.size() > 1024 * 1024)
            {
                std::fclose(file);
                return 0;
            }
        }
        const bool ok = std::ferror(file) == 0;
        std::fclose(file);
        if (!ok) return 0;
        claim_key = commission_quick_claim::parse_claim_key(text.c_str());
        return claim_key;
    }
    catch (...) { return 0; }
}

int __cdecl CommissionQuickClaimBind(const CQCBinding* supplied)
{
    CQCBinding candidate{};
    if (!supplied || !commission_quick_claim::read_bytes(reinterpret_cast<std::uintptr_t>(supplied), &candidate,
                                                  sizeof(candidate)) ||
        candidate.size != sizeof(CQCBinding) || candidate.abi_version != 1 || !candidate.stage_callback ||
        !candidate.module_base || !candidate.root_slot_rva || !candidate.object_offset)
    {
        CommissionQuickClaimShutdown();
        status = CQC_INVALID_BINDING;
        return 0;
    }
    scheduler.reset();
    client_object = 0;
    previous_claim = false;
    binding = candidate;
    layout = {
        candidate.root_slot_rva, candidate.object_offset, candidate.required_pointer_offset,
        candidate.ready_byte_offset, 0, 0, 0, 0, 0
    };
    CommissionQuickClaimReloadConfig();
    status = CQC_WAITING_FOR_OBJECT;
    return 1;
}

int __cdecl CommissionQuickClaimTick()
{
    if (!binding.stage_callback) return status.load();
    bool triggered{};
    const auto foreground = GetForegroundWindow();
    DWORD process_id{};
    if (foreground) GetWindowThreadProcessId(foreground, &process_id);
    if (process_id == GetCurrentProcessId())
    {
        const bool claim = (GetAsyncKeyState(claim_key) & 0x8000) != 0;
        triggered = claim && !previous_claim;
        previous_claim = claim;
    }
    else previous_claim = false;
    if (triggered)
        commission_quick_claim::diagnostic(CQC_DIAG_TRIGGERED, 0,
                                    "Claim operation requested.");
    if (!commission_quick_claim::object_ready(client_object, layout))
    {
        if (client_object) scheduler.reset();
        client_object = commission_quick_claim::find_ready_object(binding.module_base, layout);
    }
    if (!client_object)
    {
        status = CQC_WAITING_FOR_OBJECT;
        if (triggered)
            commission_quick_claim::diagnostic(CQC_DIAG_NOT_READY, 0,
                                        "The game state is not ready. No claim request was sent.");
        return status.load();
    }
    if (triggered && scheduler.pending())
    {
        commission_quick_claim::diagnostic(CQC_DIAG_BUSY, 0, "A claim operation is in progress. Please try again later.");
        triggered = false;
    }
    const auto before = commission_quick_claim::last_diagnostic().sequence;
    const auto result = scheduler.tick(true, GetTickCount(), triggered, invoke, nullptr);
    if (result == commission_quick_claim::TickResult::first_failed || result == commission_quick_claim::TickResult::second_failed)
    {
        status = CQC_STAGE_FAILED;
        if (commission_quick_claim::last_diagnostic().sequence == before)
            commission_quick_claim::diagnostic(CQC_DIAG_CALLBACK_FAILED,
                                        result == commission_quick_claim::TickResult::first_failed ? 0 : 1,
                                        "The claim backend did not accept this call.");
    }
    else status = scheduler.pending() ? CQC_PENDING : CQC_READY;
    return status.load();
}

void __cdecl CommissionQuickClaimShutdown()
{
    scheduler.reset();
    binding = {};
    client_object = 0;
    status = CQC_STOPPED;
    commission_quick_claim::diagnostic(CQC_DIAG_STOPPED, 0, "Claim operations have stopped.");
}

namespace commission_quick_claim
{
    void set_runtime_status(int value) noexcept { status = value; }
}

BOOL WINAPI DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        self_module = module;
        DisableThreadLibraryCalls(module);
        commission_quick_claim::start_native_runtime(module);
    }
    return TRUE;
}

namespace commission_quick_claim
{
    namespace
    {
        HMODULE own_module{};
        std::mutex diagnostic_mutex;
        CQCDiagnostic latest{};
        std::array<CQCDiagnostic, 32> messages{};
        std::size_t queue_begin{}, queue_count{};
        std::uint64_t sequence{};
        GameBackend backend;
        CQCBinding native_binding{};
        using Update = void (__fastcall *)(std::uintptr_t);
        Update original_update{};
        bool bound_on_game_thread{};

        void __fastcall update(std::uintptr_t context)
        {
            if (!bound_on_game_thread)
            {
                bound_on_game_thread = true;
                CommissionQuickClaimBind(&native_binding);
                diagnostic(CQC_DIAG_INITIALIZED, 0, "The claim backend has been initialized on the game update thread.");
            }
            CommissionQuickClaimTick();
            original_update(context);
        }

        int __cdecl submit(void* context, std::uintptr_t client, unsigned stage)
        {
            const auto result = static_cast<GameBackend*>(context)->submit(client, stage);
            if (result == SubmitResult::called)
            {
                diagnostic(CQC_DIAG_STAGE_CALLED, stage,
                           stage == 0
                               ? "First-stage claim call executed. Awaiting game feedback."
                               : "Second-stage claim call executed. Awaiting game feedback.");
                return 1;
            }
            if (result == SubmitResult::missing_type)
                diagnostic(CQC_DIAG_MISSING_TYPE, stage, "The request type is not ready. No claim request was sent.");
            else if (result == SubmitResult::allocation_failed)
                diagnostic(CQC_DIAG_ALLOCATION_FAILED, stage,
                           "Failed to create the request object. No claim request was sent.");
            else
                diagnostic(CQC_DIAG_CALLBACK_FAILED, stage,
                           "Invalid claim call parameters. No claim request was sent.");
            return 0;
        }

        template <std::size_t N>
        bool match(std::uintptr_t address, const std::array<unsigned char, N>& expected)
        {
            std::array<unsigned char, N> actual{};
            return read_bytes(address, actual.data(), actual.size()) && actual == expected;
        }

        bool matching_header(std::uintptr_t main)
        {
            IMAGE_DOS_HEADER dos{};
            IMAGE_NT_HEADERS64 nt{};
            return read_bytes(main, &dos, sizeof(dos)) && dos.e_magic == IMAGE_DOS_SIGNATURE &&
                dos.e_lfanew > 0 && dos.e_lfanew<0x100000 &&
                    read_bytes(main + static_cast<std::uintptr_t>(dos.e_lfanew), &nt, sizeof(nt)) &&
                    nt.Signature == IMAGE_NT_SIGNATURE && nt.OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC &&
                    nt.FileHeader.TimeDateStamp == kLiveGameTimestamp &&
                    nt.OptionalHeader.SizeOfImage == kLiveGameImageSize;
        }

        bool initialize_game()
        {
            const auto main = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));

            constexpr std::array<unsigned char, 16> sender{
                0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x44, 0x89, 0xC3, 0x48, 0x89, 0xD7, 0x48, 0x89, 0xCE
            };
            constexpr std::array<unsigned char, 16> allocator{
                0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x30, 0x48, 0x89, 0xCF, 0x83, 0x3D, 0xC3, 0x2A, 0xF0, 0xF3
            };
            constexpr std::array<unsigned char, 5> tick{0x56, 0x48, 0x83, 0xEC, 0x20};
            bool ready{};
            for (unsigned i = 0; i < 600; ++i)
            {
                ready = matching_header(main) && match(main + kLiveGameLayout.slot_20, sender) &&
                    match(main + kLiveGameLayout.slot_28, allocator) && match(main + kLiveGameLayout.slot_40, tick);
                if (ready) break;
                Sleep(100);
            }
            if (!ready)
            {
                set_runtime_status(CQC_UNSUPPORTED_GAME);
                diagnostic(CQC_DIAG_UNSUPPORTED, 0, "The current game build or function signatures failed validation.");
                return false;
            }
            backend = {
                main, kLiveGameLayout.slot_30, kLiveGameLayout.slot_38,
                reinterpret_cast<AllocateRequest>(main + kLiveGameLayout.slot_28),
                reinterpret_cast<SendRequest>(main + kLiveGameLayout.slot_20)
            };
            native_binding = {
                sizeof(CQCBinding), 1, main,
                kLiveGameLayout.root_slot_rva, kLiveGameLayout.object_offset,
                kLiveGameLayout.required_pointer_offset, kLiveGameLayout.ready_byte_offset, submit, &backend
            };
            const auto target = reinterpret_cast<void*>(main + kLiveGameLayout.slot_40);
            const auto initialized = MH_Initialize();
            void* trampoline{};
            const auto created = (initialized == MH_OK || initialized == MH_ERROR_ALREADY_INITIALIZED)
                                     ? MH_CreateHook(target, reinterpret_cast<void*>(&update), &trampoline)
                                     : initialized;
            if (created != MH_OK)
            {
                set_runtime_status(CQC_HOOK_FAILED);
                diagnostic(CQC_DIAG_HOOK_FAILED, 0,
                           "Failed to create the game update hook. The claim backend was not enabled.");
                return false;
            }
            original_update = reinterpret_cast<Update>(trampoline);
            if (MH_EnableHook(target) != MH_OK)
            {
                MH_RemoveHook(target);
                set_runtime_status(CQC_HOOK_FAILED);
                diagnostic(CQC_DIAG_HOOK_FAILED, 0,
                           "Failed to enable the game update hook. The claim backend was not enabled.");
                return false;
            }
            return true;
        }

DWORD WINAPI runtime_worker(void*)
        {
            try
            {
                std::wstring executable(32768, L'\0');
                const auto length = GetModuleFileNameW(nullptr, executable.data(),
                                                       static_cast<DWORD>(executable.size()));
                if (!length || length >= executable.size()) return 0;
                executable.resize(length);
                if (_wcsicmp(std::filesystem::path(executable).filename().c_str(), L"YuanShen.exe")) return 0;
                std::wstring own_path(32768, L'\0');
                const auto own_length = GetModuleFileNameW(own_module, own_path.data(),
                                                           static_cast<DWORD>(own_path.size()));
                if (!own_length || own_length >= own_path.size()) return 0;
                own_path.resize(own_length);
                std::ofstream log(std::filesystem::path(own_path).parent_path() / L"CommissionQuickClaim.log", std::ios::app);
                initialize_game();

                for (;;)
                {
                    std::array<CQCDiagnostic, 32> batch{};
                    std::size_t count{};
                    {
                        const std::lock_guard guard(diagnostic_mutex);
                        count = queue_count;
                        for (std::size_t i = 0; i < count; ++i)
                            batch[i] = messages[(queue_begin + i) % messages.
                                size()];
                        queue_begin = (queue_begin + count) % messages.size();
                        queue_count = 0;
                    }
                    for (std::size_t i = 0; i < count; ++i)
                    {
                        const auto& item = batch[i];
                        SYSTEMTIME time{};
                        GetLocalTime(&time);
                        log << time.wYear << '-' << time.wMonth << '-' << time.wDay << ' '
                            << time.wHour << ':' << time.wMinute << ':' << time.wSecond
                            << " sequence=" << item.sequence << " code=" << item.code << " stage=" << item.stage
                            << " " << item.message << '\n';
                    }
                    if (count) log.flush();
                    Sleep(50);
                }
            }
            catch (...) { return 1; }
        }
    }

    void diagnostic(unsigned code, unsigned stage, const char* text) noexcept
    {
        try
        {
            const std::lock_guard guard(diagnostic_mutex);
            latest = {};
            latest.size = sizeof(latest);
            latest.code = code;
            latest.stage = stage;
            latest.tick = GetTickCount();
            latest.sequence = ++sequence;
            strncpy_s(latest.message, text, _TRUNCATE);
            if (queue_count == messages.size())
            {
                queue_begin = (queue_begin + 1) % messages.size();
                --queue_count;
            }
            messages[(queue_begin + queue_count) % messages.size()] = latest;
            ++queue_count;
        }
        catch (...)
        {
        }
    }

    CQCDiagnostic last_diagnostic() noexcept
    {
        try
        {
            const std::lock_guard guard(diagnostic_mutex);
            return latest;
        }
        catch (...) { return {}; }
    }

    void start_native_runtime(HMODULE module) noexcept
    {
        own_module = module;
        const auto thread = CreateThread(nullptr, 0, runtime_worker, nullptr, 0, nullptr);
        if (thread) CloseHandle(thread);
    }
}
