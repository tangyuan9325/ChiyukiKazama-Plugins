#pragma once

#include <cstddef>
#include <cstdint>

namespace pickup {
struct Method {
    uint32_t rva, length;
    uint64_t fingerprint;
};

// Witness methods verify the data layout and the branches that populate the panel.
enum Site : size_t {
    Add, Execute, Count, OptionAt, FindEntity, ItemId, ItemType, ItemRank,
    FindGather, GatherItemId, FindItem, InitComponents, PickupRequest, RouteOption,
    BuildOption, InitGadget, AddInteraction, ItemLimit, TipDialog, TipNonblock, TipToast,
    ItemName, Language, GadgetName, SiteCount
};

struct Profile {
    const wchar_t* exe;
    uint32_t timestamp, imageSize, checksum;
    uint32_t panel, selected, pickupIds;
    uint32_t globals, scene, runtimeId, entityType, gadgetId;
    uint32_t manager, components, materialClass, equipmentClass;
    uint32_t materialConfig, equipmentConfig, gatherItem;
    uint32_t entityConfig, gadgetClass, jsonName, limitIds, limitTypes;
    uint32_t interactionIds, optionKind, optionRuntime, optionIcon;
    Method sites[SiteCount];
};

inline constexpr Profile CN{
    L"YuanShen.exe", 0x6B0FE040, 0x164BE000, 0x15C5773E,
    0x78, 0xCC, 0xB0,
    0x56ED890, 0x5AD0, 0x340, 0x330, 0x494,
    0x198, 0x70, 0x5745D20, 0x5745C60,
    0x138, 0x148, 0x30,
    0x2D8, 0x5716EC0, 0x60, 0x18, 0x20,
    0xA8, 0x58, 0x60, 0x28, {
        {0xE4DEA10, 0xBB7, 0x3A4DDA6BE31EFBF4ull},
        {0xE4E5F90, 0x3BF, 0xE98D99044B47B1AAull},
        {0xB2B9BC0, 0x029, 0xAEE648B60620AA0Bull},
        {0xB2B9BF0, 0x191, 0x440A7DD85A2C777Full},
        {0x8B47A30, 0x479, 0xC81BFA18D6A086E4ull},
        {0xCF125D0, 0x0F6, 0x66E20FCE2D4EAA08ull},
        {0xCF128B0, 0x058, 0x660705957756F06Dull},
        {0xCF126D0, 0x1DB, 0xE273DD57F5DE504Cull},
        {0xEFE29C0, 0x094, 0x38E85B0A86463F6Full},
        {0xEE209A0, 0x0A5, 0x64555D98D15D28ECull},
        {0xCF0CC10, 0x2A9, 0xA94E4253776B4872ull},
        {0x8B604E0, 0x9A5, 0x60501B31617BBADFull},
        {0xAE21D70, 0x536, 0x67E161177172FD3Bull},
        {0xE4DDA30, 0xA62, 0xB6E697FAB633A2EAull},
        {0xD1A9600, 0x6D4, 0x554C11E2DC74059Aull},
        {0x9BEF340, 0x220, 0x7DF11D48EBC79A96ull},
        {0xE4DF5D0, 0x1428, 0x6414282397DD59C6ull},
        {0xAE16460, 0x403, 0x6018C4C2126F258Aull},
        {0xF7D0C50, 0x069, 0xA102B61B53AD2E49ull},
        {0xF7C7780, 0x059, 0xD1D50DE857F06B5Aull},
        {0xE915A10, 0x32A, 0x1A8C247E8A8CE1BDull},
        {0xCF12C90, 0x0B4, 0x136557046BBE1964ull},
        {0xF53DE10, 0x058, 0x1BD249C05DFB8F21ull},
        {0xF536CD0, 0x24D, 0x207376C0CA38BB86ull}
    }
};
inline constexpr Profile OS{
    L"GenshinImpact.exe", 0x6B0FEFC5, 0x164CB000, 0x15C6CBCD,
    0x38, 0xCC, 0x68,
    0x56E6850, 0x5330, 0x3CC, 0x4FC, 0x368,
    0x10, 0x40, 0x573EDB8, 0x573ECB8,
    0x138, 0x150, 0x1C,
    0x58, 0x5712898, 0x48, 0x20, 0x18,
    0x48, 0x78, 0x40, 0x38, {
        {0xE4D6210, 0xB86, 0x445F340397F5D9C1ull},
        {0xE4DB200, 0x3B3, 0xA09F7E4C0BC687A0ull},
        {0xB2B1C20, 0x029, 0x5AA1299931CE18DFull},
        {0xB2B0880, 0x191, 0xB03BD690D8215FE2ull},
        {0x8B53150, 0x469, 0xCCC07C11152AE4A1ull},
        {0xCF044F0, 0x0F6, 0x0D4E225A37312DCCull},
        {0xCF047D0, 0x058, 0xF2D26D88C2CCD335ull},
        {0xCF045F0, 0x1DB, 0xF2B665C266BF27B2ull},
        {0xEFD8670, 0x094, 0xAD28F1F1A621E1D7ull},
        {0xEE17EF0, 0x0A5, 0xD11AC2FE4404ECF1ull},
        {0xCEFF3F0, 0x2A9, 0x356FF3695E78D514ull},
        {0x8B6E1B0, 0x987, 0xF9565E2F1250344Dull},
        {0xAE1ECA0, 0x536, 0x456BB7BB7839CE74ull},
        {0xE4D5380, 0xA0A, 0x470F8B763C8CC0AAull},
        {0xD1B3820, 0x6CA, 0x6F691081FD7107AFull},
        {0x9BFABA0, 0x21D, 0x4A920A6D1AE17DAAull},
        {0xE4D6DA0, 0x13D9, 0x97C1DB789D149D03ull},
        {0xAE22F70, 0x403, 0x27C46DFA889FE091ull},
        {0xF7BCDE0, 0x069, 0xEF8C814FA28D90B0ull},
        {0xF7CDFF0, 0x059, 0xED55D24C1C351416ull},
        {0xE901940, 0x327, 0x791BAEA272A054C8ull},
        {0xCF06260, 0x0B4, 0x4B9C80EAB4704B2Eull},
        {0xF528DD0, 0x058, 0xB04344FAED19B543ull},
        {0xF530DE0, 0x23C, 0x8E1C3CCBB094F329ull}
    }
};
// Return sites within the verified ItemAddExceedLimitNotify handler.
inline constexpr uint32_t DialogReturn = 0x2EA, NonblockReturn = 0x2D2, ToastReturn = 0x1FE;
struct Features {
    bool investigate{}, silent{}, names{};
};
const Profile* SelectProfile(const wchar_t* file);
bool MatchesImage(const Profile& p, const uint8_t* base, Features& features);
}
