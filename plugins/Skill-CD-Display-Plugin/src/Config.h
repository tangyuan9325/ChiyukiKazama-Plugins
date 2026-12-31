// Copyright (c) FufuLauncher Dev Team. AGPL-3.0.
#pragma once
#include <filesystem>
#include <string>

namespace Config
{
    struct Style
    {
        float burstBackdropAlpha = 0.10f;
        float burstFullRingCoolingAlpha = 0.50f;
        float burstIconCoolingAlpha = 0.25f;
        float trackAlpha = 0.79f;
        float ringLift = 0.25f;
        float textAlpha = 1.0f;
        float textScale = 1.0f;
    };

    struct Settings
    {
        bool elementalSkill = true;
        bool elementalBurst = true;
        bool chargeIndicators = true;
        bool burstEnergy = true;
        bool alwaysShowBurstIcon = false;
        bool showOnFieldCharacter = true;
        Style style;
    };
    // Complete snapshots are published atomically; HUD callbacks never read files.
    Settings Get();
    Settings Parse(std::string text);
    unsigned long Reload(const std::filesystem::path& path);
    unsigned long Watch(const std::filesystem::path& path);
}
