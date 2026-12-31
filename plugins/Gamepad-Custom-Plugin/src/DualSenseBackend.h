#pragma once
namespace GameBuild { struct Profile; }
#include <Windows.h>
#include <Xinput.h>

namespace DualSenseBackend {
    using Logger = void (*)(const char*);
    using Resolver = void* (*)(const char*);
    using Wanted = bool (*)();
    using Process = bool (*)(void* device, XINPUT_GAMEPAD& pad);
    using Disconnect = void (*)(void* device);
    void Configure(Logger log, Wanted wanted, Process process, Disconnect disconnect);
    void Prepare(Resolver resolve, const GameBuild::Profile& build);
    void Install(); // Worker only.
}
