#pragma once
#include "Pickup.h"

namespace pickup {
// Owned exclusively by the worker. Disk access stays out of the UI callbacks.
class Storage {
    Engine& engine;
    std::wstring ini, cooldown;
    std::string saved, previous;
public:
    Storage(Engine& engine, const std::wstring& directory);
    void Poll();
};
}
