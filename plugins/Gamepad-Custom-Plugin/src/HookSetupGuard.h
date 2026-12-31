#pragma once
#include <Windows.h>
#include <cwchar>

// Match the process-local setup mutex used by DisplayCD and MainUICustomizer.
// Each DLL has its own MinHook state. Only the worker may wait for this lock.
class HookSetupGuard final {
    HANDLE mutex_ = nullptr;
    bool acquired_ = false;

public:
    HookSetupGuard() {
        wchar_t name[80]{};
        swprintf_s(name, L"Local\\FufuDetachedHookSetup-%lu", GetCurrentProcessId());
        mutex_ = CreateMutexW(nullptr, FALSE, name);
        if (mutex_) {
            const DWORD result = WaitForSingleObject(mutex_, 30000);
            acquired_ = result == WAIT_OBJECT_0 || result == WAIT_ABANDONED;
        }
    }

    ~HookSetupGuard() {
        if (acquired_) ReleaseMutex(mutex_);
        if (mutex_) CloseHandle(mutex_);
    }

    explicit operator bool() const { return acquired_; }
    HookSetupGuard(const HookSetupGuard&) = delete;
    HookSetupGuard& operator=(const HookSetupGuard&) = delete;
};
