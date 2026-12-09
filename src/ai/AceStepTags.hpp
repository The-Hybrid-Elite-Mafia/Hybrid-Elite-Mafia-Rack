#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace hem::ai {

// Hybrid Elite Mafia Studio Vocal Rules. The forbidden tag list must never
// reach the ACE-Step 1.5 server; the validator strips or refuses them.
inline constexpr std::string_view kHemVocalRuleForbidden[] = {
    "vocal fry",
    "raspy vocal",
    "gravelly vocal",
    "female vocal",
    "backing vocals",
    "parenthetical echo",
    "nursery rhyme",
    "nursery-rhyme",
};

// Locked HEM Country-Trap preset tag string.
inline constexpr std::string_view kHemCountryTrapPreset =
    "country trap crossover, Deering electric banjo, acoustic slide guitar, "
    "fiddle, deep 808 sub bass, crisp trap hi-hats, no snare, no piano, "
    "clean dry close-mic male lead vocal, no backing vocals";

inline constexpr std::string_view kHemInstrumentalOnlyPreset =
    "country trap crossover, Deering electric banjo, acoustic slide guitar, "
    "fiddle, deep 808 sub bass, crisp trap hi-hats, no snare, no piano, "
    "instrumental, no vocals";

struct TagSet {
    std::vector<std::string> tags;

    void clear() noexcept { tags.clear(); }
    void addTag(std::string t);
    void addTagsFromCsv(std::string_view csv);

    // Reject-pass filter: removes anything in the forbidden list.
    // Returns the number of tags stripped.
    std::size_t applyHemVocalRules() noexcept;

    // Produce the ACE-Step tags= form field value.
    std::string toTagsField() const;

    // Load a preset. Clears and repopulates.
    void loadPresetCountryTrap();
    void loadPresetInstrumentalOnly();
};

// Structured lyric script -- the bracketed sections ACE-Step expects.
// Example: [Intro - Solo Banjo Riff]\n\n[Verse 1]\nyeah i been...\n\n
struct LyricScript {
    std::vector<std::pair<std::string, std::string>> sections;

    void clear() noexcept { sections.clear(); }
    void addSection(std::string header, std::string body);

    // Produce the ACE-Step lyrics= form field value.
    std::string toLyricsField() const;
};

} // namespace hem::ai
