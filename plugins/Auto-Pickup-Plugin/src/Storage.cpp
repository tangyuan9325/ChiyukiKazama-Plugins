#include "Storage.h"
#include <Windows.h>
#include <memory>

namespace pickup {
namespace {
using File = std::unique_ptr<void, decltype(&CloseHandle)>;

std::optional<std::string> Read(const std::wstring& path) {
    auto raw = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return {};
    File file(raw, CloseHandle);
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(file.get(), &info) ||
        (info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) ||
        info.nFileSizeHigh || info.nFileSizeLow > 1024 * 1024) return {};
    std::string bytes(info.nFileSizeLow, '\0');
    DWORD count{};
    if (!ReadFile(file.get(), bytes.data(), info.nFileSizeLow, &count, nullptr) ||
        count != info.nFileSizeLow) return {};
    return bytes;
}

bool SaveBans(const std::wstring& path, const std::string& bytes) {
    auto raw = CreateFileW(path.c_str(), GENERIC_WRITE | GENERIC_READ, 0, nullptr, OPEN_ALWAYS,
                           FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (raw == INVALID_HANDLE_VALUE) return false;
    File file(raw, CloseHandle);
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(file.get(), &info) || info.nNumberOfLinks != 1 ||
        (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) return false;
    DWORD n{};
    return WriteFile(file.get(), bytes.data(), static_cast<DWORD>(bytes.size()), &n, nullptr)
        && n == bytes.size() && SetEndOfFile(file.get());
}

} // namespace

Storage::Storage(Engine& instance, const std::wstring& directory)
    : engine(instance), ini(directory + L"config.ini"), cooldown(directory + L"Autopickup.cooldown") {
    // Old flat installations can have a separate INI with the DLL's name.
    const auto named = directory + L"Autopickup.ini";
    if (GetFileAttributesW(named.c_str()) != INVALID_FILE_ATTRIBUTES &&
        GetFileAttributesW(ini.c_str()) == INVALID_FILE_ATTRIBUTES &&
        GetFileAttributesW((ini + L".disabled").c_str()) == INVALID_FILE_ATTRIBUTES)
        ini = named;
    saved = Read(cooldown).value_or("");
    engine.Restore(saved);
}

void Storage::Poll() {
    auto data = Read(ini).value_or("");
    if (data != previous) {
        auto parsed = Rules::Parse(data);
        if (!parsed) OutputDebugStringW(L"Autopickup: missing or invalid config, paused.");
        engine.Configure(parsed ? std::move(*parsed) : Rules{});
        previous = std::move(data);
    }
    auto bans = engine.Bans();
    if (bans != saved && SaveBans(cooldown, bans)) saved = std::move(bans);
}
}
