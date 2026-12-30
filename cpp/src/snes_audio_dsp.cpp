#include "eb/snes_audio_dsp.hpp"
#include "eb/msu_audio.hpp"
#include "SPC_DSP.h"
#include "eb/spc700_audio_cpu.hpp"
#include "eb/snapshot_archive.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace eb {
// The synthesis core advances the original DSP machinery (BRR decoding,
// voices, envelopes, and echo). Keep its original samples and state intact
// even when the frontend requests a different mix.
struct SnesAudioDsp::SynthesisState {
    SPC_DSP processor;
    std::array<SPC_DSP::sample_t, 128> sample_buffer{};
    std::uint8_t *ram{};
    struct HostMix {
        MsuAudio *player{};
        std::vector<std::int16_t> queue;
        SPC_DSP effects;
        std::array<std::uint8_t, 65536> ram{};
        std::array<SPC_DSP::sample_t, 128> samples{};
        std::uint8_t track{}, voices{}, fade_length{}, fade_left{}, gain{};
        bool active{}, priming{};
        void prepare(SynthesisState &source);
        void write(std::uint8_t reg, std::uint8_t value);
        void advance(unsigned clocks, std::span<const std::int16_t> original);
    };
    std::unique_ptr<HostMix> host;
};

namespace {
thread_local unsigned char *dsp_archive_end{};
void write_dsp_state(unsigned char **io, void *state, std::size_t count) {
    if (count > static_cast<std::size_t>(dsp_archive_end - *io))
        throw std::runtime_error("DSP snapshot exceeds its processor state limit");
    std::memcpy(*io, state, count);
    *io += count;
}
void read_dsp_state(unsigned char **io, void *state, std::size_t count) {
    if (count > static_cast<std::size_t>(dsp_archive_end - *io))
        throw std::runtime_error("DSP snapshot is truncated");
    std::memcpy(state, *io, count);
    *io += count;
}
} // namespace

void SnesAudioDsp::SynthesisState::HostMix::write(std::uint8_t reg, std::uint8_t value) {
    if ((reg & 15) <= 1 && !(voices & (1u << (reg >> 4)))) value = 0;
    // The source echo history can contain music from every voice.
    if (reg == SPC_DSP::r_evoll || reg == SPC_DSP::r_evolr) value = 0;
    effects.write(reg, value);
}

void SnesAudioDsp::SynthesisState::HostMix::prepare(SynthesisState &source) {
    // Both regions use generated/audio_driver_instructions.cpp. Instruction
    // $0772 stores the accepted track at $04 (CPUIO_OUT_MIRRORS), separate
    // from upload traffic on port 0. $0661 reads SFX_PLAYING_BITS at $1A.
    const auto selected = source.ram[0x04];
    const auto mask = source.ram[0x1a];
    const bool changed = selected != track;
    if (changed) {
        track = selected;
        fade_length = fade_left = 0;
        active = player->start(track);
        if (!active) return;
        // Clone at the current sample phase, including effects already playing.
        // All echo writes from this auxiliary mix go into its private RAM.
        std::copy_n(source.ram, ram.size(), ram.begin());
        effects.init(ram.data());
        std::array<unsigned char, SPC_DSP::state_size> state{};
        auto *cursor = state.data();
        dsp_archive_end = cursor + state.size();
        source.processor.copy_state(&cursor, write_dsp_state);
        dsp_archive_end = cursor;
        cursor = state.data();
        effects.copy_state(&cursor, read_dsp_state);
        dsp_archive_end = nullptr;
        effects.write(SPC_DSP::r_evoll, 0);
        effects.write(SPC_DSP::r_evolr, 0);
    }
    if (!active) return;
    // Wait through the driver's two initialization ticks ($0782/$080F).
    // The host PCM follows explicit short/long fades ($15F6/$15E7 and
    // $1609) without applying song-specific instrument automation twice.
    priming = source.ram[0x0c] != 0;
    const auto left = source.ram[0x491];
    if (priming || left == 0xff || (!left && fade_left > 1)) fade_length = 0;
    else if (left > fade_left) fade_length = left;
    fade_left = left;
    gain = fade_length ? std::uint8_t(255 * left / fade_length) : 255;
    if (source.processor.read(SPC_DSP::r_flg) & 0xc0) gain = 0;
    if (changed || mask != voices) {
        voices = mask;
        for (unsigned i = 0; i < SPC_DSP::voice_count; ++i) {
            for (unsigned side : {SPC_DSP::v_voll, SPC_DSP::v_volr}) {
                const auto reg = std::uint8_t(i * 16 + side);
                write(reg, source.processor.read(reg));
            }
        }
    }
}

void SnesAudioDsp::SynthesisState::HostMix::advance(unsigned clocks, std::span<const std::int16_t> original) {
    if (active) {
        effects.set_output(samples.data(), int(samples.size()));
        effects.run(int(clocks));
        if (original.empty()) return;
        auto output = std::span(samples).first(original.size());
        if (!voices) std::fill(output.begin(), output.end(), 0);
        active = std::size_t(effects.sample_count()) == output.size() && (priming || player->mix(output, gain));
        if (active) original = output;
    }
    queue.insert(queue.end(), original.begin(), original.end());
}

void SnesAudioDsp::set_msu_audio(MsuAudio *player) {
    auto &host = synthesis_->host;
    if (!player) {
        host.reset();
        return;
    }
    host = std::make_unique<SynthesisState::HostMix>();
    host->player = player;
    host->queue = queued_stereo_samples_;
}

MsuAudio *SnesAudioDsp::msu_audio() const {
    return synthesis_->host ? synthesis_->host->player : nullptr;
}

void SnesAudioDsp::snapshot_io(SnapshotArchive &archive) {
    std::vector<std::uint8_t> state;
    if (!archive.loading()) {
        state.resize(SPC_DSP::state_size);
        auto *cursor = state.data();
        dsp_archive_end = cursor + state.size();
        synthesis_->processor.copy_state(&cursor, write_dsp_state);
        state.resize(static_cast<std::size_t>(cursor - state.data()));
    }
    archive(state, queued_stereo_samples_, generated_stereo_frames_);
    if (archive.loading()) {
        if (state.empty() || state.size() > SPC_DSP::state_size || (queued_stereo_samples_.size() & 1))
            throw std::runtime_error("Invalid DSP snapshot state");
        auto *cursor = state.data();
        dsp_archive_end = cursor + state.size();
        // The supported DSP state copier restores its internal pointers onto
        // this candidate's initialized SPC RAM and voice/register ownership.
        synthesis_->processor.copy_state(&cursor, read_dsp_state);
        if (cursor != dsp_archive_end) throw std::runtime_error("DSP snapshot contains trailing data");
        synthesis_->processor.set_output(synthesis_->sample_buffer.data(),
                                         static_cast<int>(synthesis_->sample_buffer.size()));
        if (msu_audio()) set_msu_audio(msu_audio());
    }
    dsp_archive_end = nullptr;
}

SnesAudioDsp::SnesAudioDsp(std::span<std::uint8_t, 65536> audio_ram) : synthesis_(std::make_unique<SynthesisState>()) {
    static_assert(sizeof(SPC_DSP::sample_t) == sizeof(std::int16_t));
    synthesis_->ram = audio_ram.data();
    synthesis_->processor.init(audio_ram.data());
    queued_stereo_samples_.reserve(2048);
}

// Binding to the SPC keeps every register access and elapsed sound-CPU cycle
// on one ordered path. Declare the DSP after its SPC owner so it is destroyed
// first and can safely remove these callbacks.
SnesAudioDsp::SnesAudioDsp(Spc700AudioCpu& audio_cpu)
    : SnesAudioDsp(std::span<std::uint8_t, 65536>(audio_cpu.audio_ram)) {
    audio_cpu_ = &audio_cpu;
    audio_cpu.read_dsp_register = [this](std::uint8_t address) { return read_register(address); };
    audio_cpu.write_dsp_register = [this](std::uint8_t address, std::uint8_t value) { write_register(address, value); };
    audio_cpu.advance_dsp_clocks = [this](unsigned audio_clocks) { advance_audio_clocks(audio_clocks); };
}

SnesAudioDsp::~SnesAudioDsp() {
    if (audio_cpu_) {
        audio_cpu_->read_dsp_register = {};
        audio_cpu_->write_dsp_register = {};
        audio_cpu_->advance_dsp_clocks = {};
    }
}

// The DSP's address latch has asymmetric behavior: reads mirror bit 7, while
// writes with bit 7 set are ignored. Keep that rule at this boundary as well
// as at the SPC register port.
std::uint8_t SnesAudioDsp::read_register(std::uint8_t address) const {
    return static_cast<std::uint8_t>(synthesis_->processor.read(address & 127));
}

void SnesAudioDsp::write_register(std::uint8_t address, std::uint8_t value) {
    if (!(address & 128)) {
        synthesis_->processor.write(address, value);
        if (synthesis_->host && synthesis_->host->active) synthesis_->host->write(address, value);
    }
}

// Feed bounded clock chunks because the processor writes into a fixed output
// buffer. sample_count counts individual interleaved samples, whereas the
// public counter counts stereo frames; neither depends on frontend playback.
void SnesAudioDsp::advance_audio_clocks(unsigned audio_clocks) {
    while (audio_clocks) {
        // At most 64 samples plus a pending sample pair fit in the 128-entry buffer.
        const auto chunk_clocks = std::min(audio_clocks, 1024u);
        if (synthesis_->host) synthesis_->host->prepare(*synthesis_);
        synthesis_->processor.set_output(synthesis_->sample_buffer.data(),
                                         static_cast<int>(synthesis_->sample_buffer.size()));
        synthesis_->processor.run(static_cast<int>(chunk_clocks));
        const auto produced_sample_count = synthesis_->processor.sample_count();
        if (synthesis_->host)
            synthesis_->host->advance(chunk_clocks, std::span(synthesis_->sample_buffer).first(produced_sample_count));
        queued_stereo_samples_.insert(queued_stereo_samples_.end(), synthesis_->sample_buffer.begin(),
                                      synthesis_->sample_buffer.begin() + produced_sample_count);
        generated_stereo_frames_ += produced_sample_count / 2;
        audio_clocks -= chunk_clocks;
    }
}

// Transfer queue ownership to the caller so device queuing or WAV export can
// run without holding a reference into mutable synthesis storage. The running
// total is intentionally unaffected by draining the pending sample vector.
std::vector<std::int16_t> SnesAudioDsp::take_stereo_samples() {
    if (synthesis_->host) {
        queued_stereo_samples_.clear();
        auto pending = std::exchange(synthesis_->host->queue, {});
        synthesis_->host->queue.reserve(2048);
        return pending;
    }
    auto pending_samples = std::move(queued_stereo_samples_);
    queued_stereo_samples_.clear();
    queued_stereo_samples_.reserve(2048);
    return pending_samples;
}
} // namespace eb
