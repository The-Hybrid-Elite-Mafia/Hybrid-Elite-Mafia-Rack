#include "ai/AceStepTags.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace hem::ai {

namespace {

std::string lowerTrim(std::string s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))  s.pop_back();
    for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool containsAny(const std::string& hay, std::string_view needle) {
    if (needle.empty()) return false;
    const std::string h = lowerTrim(hay);
    const std::string n = lowerTrim(std::string(needle));
    return h.find(n) != std::string::npos;
}

} // namespace

void TagSet::addTag(std::string t) {
    const std::string tl = lowerTrim(t);
    if (tl.empty()) return;
    for (const auto& existing : tags)
        if (lowerTrim(existing) == tl) return;
    tags.push_back(std::move(t));
}

void TagSet::addTagsFromCsv(std::string_view csv) {
    std::string cur;
    for (char c : csv) {
        if (c == ',') {
            if (!cur.empty()) addTag(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) addTag(cur);
}

std::size_t TagSet::applyHemVocalRules() noexcept {
    const std::size_t before = tags.size();
    tags.erase(std::remove_if(tags.begin(), tags.end(), [](const std::string& t) {
        const std::string lower = lowerTrim(t);
        for (auto bad : kHemVocalRuleForbidden) {
            const std::string needle = lowerTrim(std::string(bad));
            const auto pos = lower.find(needle);
            if (pos == std::string::npos) continue;
            // Allow "no <forbidden>" and "without <forbidden>" -- these are
            // instructions to the model to EXCLUDE the forbidden trait, so
            // they are part of the HEM vocal rules themselves.
            auto startsWith = [&](const std::string& prefix) {
                return pos >= prefix.size() &&
                       lower.compare(pos - prefix.size(), prefix.size(), prefix) == 0;
            };
            if (startsWith("no ") || startsWith("without ")) continue;
            return true;
        }
        return false;
    }), tags.end());
    return before - tags.size();
}

std::string TagSet::toTagsField() const {
    std::ostringstream ss;
    bool first = true;
    for (const auto& t : tags) {
        if (!first) ss << ", ";
        ss << t;
        first = false;
    }
    return ss.str();
}

void TagSet::loadPresetCountryTrap() {
    clear();
    addTagsFromCsv(kHemCountryTrapPreset);
}

void TagSet::loadPresetInstrumentalOnly() {
    clear();
    addTagsFromCsv(kHemInstrumentalOnlyPreset);
}

// ---- LyricScript ----------------------------------------------------------

void LyricScript::addSection(std::string header, std::string body) {
    sections.emplace_back(std::move(header), std::move(body));
}

std::string LyricScript::toLyricsField() const {
    std::ostringstream ss;
    for (const auto& [h, b] : sections) {
        ss << "[" << h << "]\n";
        if (!b.empty()) ss << b;
        if (!b.empty() && b.back() != '\n') ss << "\n";
        ss << "\n";
    }
    return ss.str();
}

} // namespace hem::ai
