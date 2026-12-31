#include "Profile.h"
#include <Windows.h>
#include <cwchar>

namespace pickup {
const Profile* SelectProfile(const wchar_t* file) {
    if (!_wcsicmp(file, CN.exe)) return &CN;
    if (!_wcsicmp(file, OS.exe)) return &OS;
    return nullptr;
}

static bool MatchEntry(const uint8_t* base, const Method& m,
                       const RUNTIME_FUNCTION* entries, size_t count) {
    size_t lo = 0, hi = count;
    while (lo < hi) {
        const auto mid = lo + (hi - lo) / 2;
        if (entries[mid].BeginAddress < m.rva) lo = mid + 1;
        else hi = mid;
    }
    if (lo == count || entries[lo].BeginAddress != m.rva ||
        entries[lo].EndAddress != m.rva + m.length) return false;
    uint64_t hash = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < m.length; ++i)
        hash = (hash ^ base[m.rva + i]) * 1099511628211ull;
    return hash == m.fingerprint;
}

bool MatchesImage(const Profile& p, const uint8_t* base, Features& features) {
    features = {};
    if (!base) return false;
    const auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 64 ||
        dos->e_lfanew > 4096) return false;
    const auto nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    const auto& opt = nt->OptionalHeader;
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
        opt.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
        nt->FileHeader.TimeDateStamp != p.timestamp || opt.SizeOfImage != p.imageSize ||
        opt.CheckSum != p.checksum || opt.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_EXCEPTION)
        return false;
    const auto& dir = opt.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
    if (!dir.VirtualAddress || dir.VirtualAddress >= p.imageSize ||
        dir.Size > p.imageSize - dir.VirtualAddress || dir.Size % sizeof(RUNTIME_FUNCTION))
        return false;
    const auto entries = reinterpret_cast<const RUNTIME_FUNCTION*>(base + dir.VirtualAddress);
    auto matches = [&](size_t i) {
        const Method& m = p.sites[i];
        return m.rva < p.imageSize && m.length && m.length <= p.imageSize - m.rva &&
               MatchEntry(base, m, entries, dir.Size / sizeof(*entries));
    };
    for (size_t i = 0; i < BuildOption; ++i)
        if (!matches(i)) return false;
    features.names = matches(ItemName) && matches(Language) && matches(GadgetName);
    features.investigate = matches(BuildOption) && matches(InitGadget) && matches(AddInteraction);
    features.silent = matches(ItemLimit) && matches(TipDialog) && matches(TipNonblock) && matches(TipToast);
    return true;
}
}
