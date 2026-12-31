#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>

namespace pickup {
enum class Kind { Star1, Star2, Star3, Star4, Relic, Gather, Investigate };
struct Item {
    uint32_t id{};
    Kind kind{};
    explicit operator bool() const { return id != 0 || kind == Kind::Investigate; }
};

struct Rules {
    bool enabled{}, white{}, investigate{}, silent{};
    std::array<bool, 6> categories{};
    std::set<uint32_t> ids;
    std::set<std::wstring> names;

    static std::optional<Rules> Parse(std::string_view ini);
    bool Eligible(Item item) const;
    bool Match(Item item, bool named = false) const;
};

class History {
    struct Attempts {
        std::array<uint64_t, 4> times{};
        unsigned count{};
        uint64_t until{};
    };
    std::map<uint32_t, Attempts> stars;
    struct Recent { uint32_t id{}; uint64_t time{}; };
    std::array<Recent, 32> recent{};
    size_t next{};
public:
    bool Allow(Item item, uint64_t now);
    void ClearRecent() { recent = {}; }
    void Remember(uint32_t id, uint64_t now);
    bool Consume(uint32_t id, uint64_t now);
    void Restore(std::string_view data, uint64_t now);
    std::string ActiveBans(uint64_t now);
};
}
