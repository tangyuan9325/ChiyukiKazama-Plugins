#pragma once
namespace GameBuild { struct Profile; }
namespace NativePages {
    using Logger = void (*)(const char*);
    void* FindNative(const char* pattern); // Worker-only unique-match resolver.
    // Called once on the worker after validating the host build.
    bool Initialize(Logger log, bool diagnostics, const GameBuild::Profile& build);
    bool RequestMap(bool enabled); // Arms one native action conversion; false leaves input unchanged.
    void CancelMapRequest();
}
