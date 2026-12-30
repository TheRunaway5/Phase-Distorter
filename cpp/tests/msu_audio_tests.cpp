#include "eb/msu_audio.hpp"
#include "eb/snapshot_archive.hpp"
#include "eb/snes_audio_dsp.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
namespace fs = std::filesystem;
using Samples = std::vector<std::int16_t>;
using Ram = std::array<std::uint8_t, 65536>;
void require(bool ok, const char *why) {
    if (!ok) throw std::runtime_error(why);
}

struct Tracks {
    fs::path path = fs::temp_directory_path() /
        ("phase-msu-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Tracks() { require(fs::create_directory(path), "Cannot create PCM fixture directory"); }
    ~Tracks() { std::error_code error; fs::remove_all(path, error); }

    void write(const char *name, std::uint32_t loop, const Samples &samples) const {
        std::ofstream file(path / name, std::ios::binary);
        file.write("MSU1", 4);
        for (unsigned i = 0; i < 4; ++i) file.put(char(loop >> (8 * i)));
        for (auto sample : samples) {
            file.put(char(sample));
            file.put(char(std::uint16_t(sample) >> 8));
        }
        require(bool(file), "Cannot write PCM fixture");
    }
};

void track_format(const Tracks &tracks) {
    eb::MsuAudio missing(tracks.path / "missing");
    require(!missing.start(1), "Missing directory produced audio");
    eb::MsuAudio player(tracks.path);
    for (const auto id : {0, 1, 2, 3, 4, 8, 255}) {
        Samples stereo{12,34};
        require(!player.start(id) && !player.mix(stereo) && stereo == Samples{12,34},
                "Accepted an invalid or missing track");
    }
    require(player.start(42), "Could not select a numbered PCM track");
    // Linear resampling from 0,3200,6400 with a repeat at input frame 1.
    // Positions 0, 1+121/320, 2+242/320, 2+43/320 and 1+164/320.
    Samples output(10);
    require(player.mix(output), "Valid PCM mix failed");
    require(output == Samples{0,0,4410,-4410,3980,-3980,5970,-5970,4840,-4840},
            "Loop, resampling or stereo ordering changed");
    Samples again(10);
    require(player.start(42) && player.mix(std::span(again).first(2)) &&
            player.mix(std::span(again).subspan(2)) && output == again, "Chunking changed PCM output");
    Samples loud{32000, -32000, 0, 0};
    require(player.start(6) && player.mix(loud) && loud == Samples{32767,-32768,1234,-1234},
            "Single-frame repeat or saturation failed");
}

// Two simultaneous synthetic BRR test voices, panned to opposite sides.
// The SPC driver assigns one to SFX and one to the score.
void setup(Ram &ram, eb::SnesAudioDsp &dsp) {
    ram[0x201] = ram[0x203] = 3;
    constexpr std::array<std::uint8_t, 9> block{0xb3, 0x01, 0x35, 0x67, 0x65, 0x31, 0xfe, 0xcb, 0xae};
    std::copy(block.begin(), block.end(), ram.begin() + 0x300);
    for (int reg = 0; reg < 128; ++reg) dsp.write_register(reg, 0);
    dsp.write_register(0x6c, 0x20);
    dsp.write_register(0x5d, 0x02);
    for (auto base : {0, 0x60}) {
        dsp.write_register(base + (base ? 1 : 0), 0x7f);
        dsp.write_register(base + 3, 0x10);
        dsp.write_register(base + 7, 0x7f);
    }
    dsp.write_register(0x0c, 0x7f);
    dsp.write_register(0x1c, 0x7f);
    dsp.write_register(0x4c, 0x41);
}

auto snapshot(eb::SnesAudioDsp &dsp) {
    eb::SnapshotArchive archive;
    dsp.snapshot_io(archive);
    return archive.release_bytes();
}

void effects_and_fallback(const Tracks &tracks) {
    eb::MsuAudio player(tracks.path);
    Ram a{}, b{};
    eb::SnesAudioDsp original(a), mixed(b);
    mixed.set_msu_audio(&player);
    setup(a, original);
    setup(b, mixed);
    const auto play = [&](unsigned track, unsigned mask) {
        a[4] = b[4] = track;
        a[0x1a] = b[0x1a] = mask;
        for (int i = 0; i < 70; ++i) {
            original.advance_audio_clocks(197);
            mixed.advance_audio_clocks(197);
        }
        require(a == b && snapshot(original) == snapshot(mixed), "Host mix changed source RAM or snapshot");
        auto base = original.take_stereo_samples();
        auto out = mixed.take_stereo_samples();
        require(base.size() == out.size() && base.size() > 128, "Mixer lost sample frames");
        require(*std::max_element(base.begin(), base.end()) > 1000, "Synthetic voices were silent");
        return std::pair{base, out};
    };
    for (unsigned track : {0, 1, 2, 3, 4}) {
        const auto [base, out] = play(track, 0);
        require(out == base, "Missing or invalid track changed the original mix");
    }
    for (unsigned mask : {0, 0x40, 1, 0}) {
        const auto [base, out] = play(7, mask); // silent replacement
        for (std::size_t i = 4; i < out.size(); i += 2) {
            require(out[i] == (mask == 1 ? base[i] : 0), "Left voice did not follow SPC effect ownership");
            require(out[i+1] == (mask == 0x40 ? base[i+1] : 0), "Right voice did not follow SPC effect ownership");
        }
    }
    a[0x0c] = b[0x0c] = 2;
    const auto priming = play(6, 0).second;
    require(std::all_of(priming.begin(), priming.end(), [](auto sample) {return sample == 0;}),
            "PCM started during the driver's initialization delay");
    a[0x0c] = b[0x0c] = 0;
    const auto [base, out] = play(6, 0);
    require(out[0] == 1234 && out[1] == -1234 && out.back() == -1234, "PCM was not played on track change");
    for (int left = 24; left >= 0; --left) {
        a[0x491] = b[0x491] = left;
        const auto [source, faded] = play(6, 0x40);
        const auto volume = 1234 * (255 * left / 24) / 255;
        require(faded[12] == volume && faded[13] == source[13] - volume,
                "Music fade did not preserve the sound effect");
    }
    const auto [stopped, restored] = play(0, 0);
    require(stopped == restored, "Stopping a replacement did not restore the original mix");
}
} // namespace

int main() {
    try {
        Tracks tracks;
        std::ofstream(tracks.path / "1.pcm") << "BAD!abcdefgh";
        tracks.write("2.pcm", 0, {});
        tracks.write("3.pcm", 1, {0,0});
        tracks.write("4.pcm", 0, {0,0,0});
        tracks.write("6.pcm", 0, {1234,-1234});
        tracks.write("7.pcm", 0, Samples(64));
        tracks.write("test pack-0042.PCM", 1, {0,0,3200,-3200,6400,-6400});
        track_format(tracks);
        effects_and_fallback(tracks);
        std::cout << "MSU track selection, fallback, looping, 44.1 to 32 kHz, SFX and source state passed\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
