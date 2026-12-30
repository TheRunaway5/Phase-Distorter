#pragma once

#include "eb/game_version.hpp"
#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>

namespace eb {
// Host-side US display names. The byte following a saved US name is the
// character's level, so a sixth letter must never be written into that field.
class PartyNames {
  public:
    using Options = std::array<std::string, 4>;
    static constexpr unsigned width = 6;

    PartyNames() = default;
    PartyNames(GameVersion version, const Options& names) {
        for (unsigned i = 0; i < names.size(); ++i) {
            if (names[i].empty()) continue;
            if (version != GameVersion::US)
                throw std::invalid_argument("--party-name requires the US EarthBound profile");
            if (names[i].size() > width)
                throw std::invalid_argument("--party-name accepts up to six letters");
            for (unsigned j = 0; j < names[i].size(); ++j) {
                const char c = names[i][j];
                if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
                    throw std::invalid_argument("--party-name accepts ASCII letters only");
                names_[i][j] = std::uint8_t(c + 0x30);
            }
            enabled_ = true;
        }
    }
    bool enabled() const noexcept { return enabled_; }
    // A present alias always has six bytes, padded with zeros if shorter.
    std::span<const std::uint8_t> alias(unsigned member) const noexcept {
        if (member == 0 || member > names_.size() || !names_[member - 1][0]) return {};
        return names_[member - 1];
    }
  private:
    std::array<std::array<std::uint8_t, width>, 4> names_{};
    bool enabled_{};
};
} // namespace eb
