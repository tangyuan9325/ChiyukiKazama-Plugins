#include "Rules.h"
#include <Windows.h>
#include <algorithm>
#include <charconv>

namespace pickup {
namespace {
using View = std::string_view;
constexpr uint64_t BanMs = 300000;

View Trim(View s) {
    constexpr View spaces = " \t\r\n";
    const auto begin = s.find_first_not_of(spaces);
    if (begin == View::npos) return {};
    return s.substr(begin, s.find_last_not_of(spaces) - begin + 1);
}

View Line(View& input) {
    const auto end = input.find('\n');
    const auto line = input.substr(0, end);
    input.remove_prefix(end == View::npos ? input.size() : end + 1);
    return Trim(line);
}

std::string Lower(View s) {
    std::string v(s);
    for (char& c : v)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    return v;
}

template<typename T>
bool ReadNumber(View s, T& value) {
    if (s.empty()) return false;
    const auto end = s.data() + s.size();
    const auto result = std::from_chars(s.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end && value != 0;
}

bool ParseEntry(View entry, Rules& rules) {
    entry = Trim(entry);
    if (entry.empty()) return true;
    // Preserve legacy space-separated ID lists without splitting multi-word names.
    if (entry.find_first_not_of("0123456789 +-.") == View::npos) {
        while (!entry.empty()) {
            const auto end = entry.find(' ');
            uint32_t id{};
            if (!ReadNumber(entry.substr(0, end), id)) return false;
            rules.ids.insert(id);
            if (end == View::npos) break;
            entry = Trim(entry.substr(end + 1));
        }
        return true;
    }
    const int size = static_cast<int>(entry.size());
    const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, entry.data(), size, nullptr, 0);
    if (!count) return false;
    std::wstring name(count, L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, entry.data(), size, name.data(), count))
        return false;
    rules.names.insert(std::move(name));
    return true;
}

bool ParseList(View value, Rules& rules) {
    std::string list(value);
    for (View separator : {"，", "、", "；", "　"}) {
        size_t pos = 0;
        while ((pos = list.find(separator, pos)) != std::string::npos)
            list.replace(pos, separator.size(), ",");
    }
    View remaining(list);
    while (!remaining.empty()) {
        const auto end = remaining.find_first_of("\t,;|");
        if (!ParseEntry(remaining.substr(0, end), rules)) return false;
        if (end == View::npos) break;
        remaining.remove_prefix(end + 1);
    }
    return true;
}
} // namespace

std::optional<Rules> Rules::Parse(View ini) {
    if (ini.starts_with("\xEF\xBB\xBF")) ini.remove_prefix(3);
    if (ini.empty() || ini.size() > 1024 * 1024 || ini.find('\0') != View::npos ||
        !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, ini.data(), static_cast<int>(ini.size()), nullptr, 0))
        return {};

    std::map<std::string, View> fields;
    std::string section;
    while (!ini.empty()) {
        auto line = Line(ini);
        if (line.empty() || line.front() == ';' || line.front() == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = Lower(Trim(line.substr(1, line.size() - 2)));
            continue;
        }
        const auto eq = line.find('=');
        if (eq == View::npos) return {};
        auto key = Lower(Trim(line.substr(0, eq)));
        auto value = Trim(line.substr(eq + 1));
        if (key == "value" && !fields.emplace(section, value).second) return {};
        if (key == "file" && section == "general") fields["dll"] = value;
    }
    if (Lower(fields["dll"]) != "autopickup.dll") return {};
    // All list sections must exist even when empty. Reject partial and pre-ID files.
    for (auto k : {"presetids1", "presetids2", "presetids3", "whiteids"})
        if (!fields.contains(k)) return {};

    Rules r;
    auto readBool = [&](const char* key, bool& result) {
        auto value = Lower(fields[key]);
        if (value == "1" || value == "true" || value == "yes" || value == "on") result = true;
        else if (value == "0" || value == "false" || value == "no" || value == "off") result = false;
        else return false;
        return true;
    };
    if (!readBool("option_1", r.enabled) || !readBool("option_9", r.white)) return {};
    // A 2.0 configuration lacking the new switches keeps its original behavior.
    if ((fields.contains("investigate") && !readBool("investigate", r.investigate)) ||
        (fields.contains("silentfull") && !readBool("silentfull", r.silent))) return {};
    size_t cat = 0;
    for (auto k : {"option_2","option_3","option_4","option_5","option_6","option_8"})
        if (!readBool(k, r.categories[cat++])) return {};
    auto preset = fields["option_7"];
    if (preset != "1" && preset != "2" && preset != "3") return {};
    const std::string key = r.white ? "whiteids" : "presetids" + std::string(preset);
    if (!ParseList(fields.at(key), r)) return {};
    return r;
}

bool Rules::Eligible(Item item) const {
    // An investigation has no item ID. It can never satisfy an item whitelist.
    if (item.kind == Kind::Investigate)
        return !item.id && enabled && investigate && !white && categories[static_cast<size_t>(Kind::Gather)];
    const auto index = static_cast<size_t>(item.kind);
    return enabled && item.id && index < categories.size() && categories[index];
}

bool Rules::Match(Item item, bool named) const {
    return Eligible(item) && (item.kind == Kind::Investigate || white == (named || ids.contains(item.id)));
}

bool History::Allow(Item item, uint64_t now) {
    if (item.kind >= Kind::Relic) return true;
    auto& record = stars[item.id];
    if (record.until > now) return false;
    if (record.count == record.times.size() && now - record.times.front() < 1000) {
        record.until = now + BanMs;
        record.count = 0;
        return false;
    }
    std::shift_left(record.times.begin(), record.times.end(), 1);
    record.times.back() = now;
    if (record.count < record.times.size()) ++record.count;
    return true;
}

void History::Remember(uint32_t id, uint64_t now) {
    if (id) recent[next++ % recent.size()] = {id, now};
}

bool History::Consume(uint32_t id, uint64_t now) {
    if (!id) return false;
    for (auto& entry : recent) {
        if (entry.id == id && now - entry.time <= 1500) {
            entry = {};
            return true;
        }
    }
    return false;
}

void History::Restore(View data, uint64_t now) {
    while (!data.empty()) {
        const auto line = Line(data);
        const auto tab = line.find('\t');
        uint32_t id{};
        uint64_t until{};
        if (tab == View::npos || !ReadNumber(line.substr(0, tab), id) ||
            !ReadNumber(line.substr(tab + 1), until)) continue;
        if (until > now && until - now <= BanMs) stars[id].until = until;
    }
}

std::string History::ActiveBans(uint64_t now) {
    std::string data;
    for (auto it = stars.begin(); it != stars.end();) {
        const auto& record = it->second;
        if (record.until > now) {
            data.append(std::to_string(it->first)).append("\t")
                .append(std::to_string(record.until)).append("\r\n");
        } else if (!record.count || now - record.times.back() >= 1000) {
            it = stars.erase(it);
            continue;
        }
        ++it;
    }
    return data;
}
}
