#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <span>

namespace eb {
// Host-owned MSU-1 track reader. The driver selects a track, and its sample
// clock controls playback. No external audio data enters a machine snapshot.
class MsuAudio {
public:
    explicit MsuAudio(const std::filesystem::path &directory);
    bool start(std::uint8_t track);
    // Add 44.1 kHz PCM to a 32 kHz interleaved effect buffer. On a read
    // failure the caller discards this buffer and retains the original mix.
    bool mix(std::span<std::int16_t> stereo, std::uint8_t gain = 255);

private:
    using Frame = std::array<std::int16_t, 2>;
    bool read(Frame &frame);

    std::array<std::filesystem::path, 256> paths_;
    std::ifstream stream_;
    std::uint64_t frames_{}, remaining_{};
    std::uint32_t loop_{};
    Frame current_{}, next_{};
    unsigned phase_{};
};
} // namespace eb
