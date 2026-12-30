#include "eb/msu_audio.hpp"

#include <algorithm>
#include <charconv>
#include <string>

namespace eb {
namespace {
std::uint32_t le32(const unsigned char *b) {
    return b[0] | (unsigned(b[1]) << 8) | (unsigned(b[2]) << 16) | (unsigned(b[3]) << 24);
}
} // namespace

MsuAudio::MsuAudio(const std::filesystem::path &directory) {
    std::error_code error;
    for (std::filesystem::directory_iterator it(directory, error), end; !error && it != end; it.increment(error)) {
        std::error_code status;
        if (!it->is_regular_file(status)) continue;
        const auto &path = it->path();
        const auto extension = path.extension();
        if (extension != ".pcm" && extension != ".PCM") continue;
        const auto stem = path.stem().u8string();
        // Numeric names and conventional <pack>-<number>.pcm, with optional
        // leading zeroes. Parse only the ASCII suffix, even in Unicode paths.
        const auto suffix = stem.rfind(u8'-');
        const auto *first = reinterpret_cast<const char *>(stem.data());
        const auto *last = first + stem.size();
        unsigned id{};
        const auto parsed = std::from_chars(first + (suffix == stem.npos ? 0 : suffix + 1), last, id);
        if (parsed.ec != std::errc{} || parsed.ptr != last || !id || id >= paths_.size()) continue;
        if (paths_[id].empty() || path < paths_[id]) paths_[id] = path;
    }
}

bool MsuAudio::start(std::uint8_t track) {
    stream_ = std::ifstream{};
    frames_ = 0;
    if (!track || paths_[track].empty()) return false;
    stream_.open(paths_[track], std::ios::binary | std::ios::ate);
    const std::streamoff size = stream_.tellg();
    if (size < 12 || (size - 8) % 4) return false;
    stream_.seekg(0);
    std::array<unsigned char, 8> header{};
    if (!stream_.read(reinterpret_cast<char *>(header.data()), header.size()) ||
        !std::equal(header.begin(), header.begin() + 4, "MSU1")) return false;
    frames_ = remaining_ = (size - 8) / 4;
    loop_ = le32(header.data() + 4);
    phase_ = 0;
    return loop_ < frames_ && read(current_) && read(next_);
}

bool MsuAudio::read(Frame &frame) {
    if (!remaining_) {
        stream_.seekg(8 + std::streamoff(loop_) * 4);
        remaining_ = frames_ - loop_;
    }
    std::array<unsigned char, 4> bytes{};
    if (!stream_.read(reinterpret_cast<char *>(bytes.data()), bytes.size())) return false;
    const auto pair = le32(bytes.data());
    frame = {std::int16_t(pair), std::int16_t(pair >> 16)};
    --remaining_;
    return true;
}

bool MsuAudio::mix(std::span<std::int16_t> stereo, std::uint8_t gain) {
    if (frames_ <= loop_ || !stream_ || stereo.size() % 2) return false;
    // 44100 / 32000 = 441 / 320. Keep fractional source frames through
    // chunk boundaries and loops, including loops shorter than one step.
    for (std::size_t i = 0; i < stereo.size(); i += 2) {
        for (unsigned channel = 0; channel < 2; ++channel) {
            const auto value = (current_[channel] * (320 - int(phase_)) + next_[channel] * int(phase_)) / 320;
            stereo[i + channel] = std::int16_t(std::clamp(value * gain / 255 + stereo[i + channel], -32768, 32767));
        }
        phase_ += 441;
        while (phase_ >= 320) {
            phase_ -= 320;
            current_ = next_;
            if (!read(next_)) return false;
        }
    }
    return true;
}
} // namespace eb
