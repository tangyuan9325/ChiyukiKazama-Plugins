#pragma once

#include "Profile.h"
#include "Rules.h"
#include <atomic>
#include <mutex>

namespace pickup {
// Non-owning references valid only during the current pickup callback.
struct ResolvedItem : Item {
    void* config{};
    void* source{};
    uint32_t gadget{};
};

struct Game {
    const Profile* profile{};
    void (*add)(void*, void*, void*){};
    void (*addInteraction)(void*, void*, void*){};
    bool (*execute)(void*){};
    int (*count)(void*){};
    void* (*at)(void*, int){};
    void** globals{};
    void** materialClass{};
    void** equipmentClass{};
    void** gadgetClass{};
    void* limitHandler{};
    void (*limit)(void*, void*, void*){};
    void (*dialog)(void*, bool, int, void*){};
    void (*toast)(void*, void*, bool, bool){};
    void (*nonblock)(void*, bool, int){};
    void* (*findEntity)(void*, uint32_t){};
    uint32_t (*itemId)(void*){};
    uint32_t (*itemType)(void*){};
    uint32_t (*itemRank)(uint32_t){};
    void* (*findGather)(uint32_t){};
    uint32_t (*gatherItemId)(uint32_t){};
    void* (*findItem)(uint32_t){};

    int (*language)(){};
    void* (*itemName)(void*){};
    void* (*gadgetName)(void*){};

    ResolvedItem Resolve(uint32_t runtime) const;
};

uint64_t Now();

class Engine {
    std::mutex lock;
    Rules rules;
    History history;
    std::atomic<bool> enabled{}, investigate{};
    int listLanguage{};
    std::map<uint64_t, bool> nameMatches;
    bool Accept(const ResolvedItem& item);
    void Remember(uint32_t id);
    bool Hide(void* caller, uint32_t returnOffset);
    int Before(void* self, void*& panel);
    void After(void* self, void* panel, int before);
    void Select(void* self, void* panel, int index, Item item);
public:
    Game game;
    void Configure(Rules config);
    bool Enabled() const { return enabled.load(); }
    void Restore(std::string_view data);
    std::string Bans();
    void OnAdd(void* self, void* option, void* method);
    void OnInteraction(void* self, void* option, void* method);
    void OnLimit(void* self, void* message, void* method);
    void OnDialog(void* message, bool flag, int type, void* callback, void* caller);
    void OnToast(void* self, void* message, bool a, bool b, void* caller);
    void OnNonblock(void* message, bool flag, int type, void* caller);
};
}
