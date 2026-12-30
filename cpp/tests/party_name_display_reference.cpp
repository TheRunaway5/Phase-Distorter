// Compare six-letter names that differ only at the last glyph, using real
// command menus after Continue in both sessions. No user's save is touched.
#include "eb/asset_store.hpp"
#include "eb/game_session.hpp"
#include "eb/native_session.hpp"
#include "generated_assets.hpp"
#include "native_session_fixture.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace eb;
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
using Picture = std::vector<std::uint32_t>;
template<class Session>
Picture menu(Session& session, const std::string& name, unsigned opening) {
    session.set_party_names({name});
    while (session.frames() < opening + 100) {
        const auto frame = session.frames();
        const bool start = 660 <= frame && frame < 1325 && frame % 60 < 5;
        session.advance_frame(start ? 0x1080 : frame == opening ? 0x80 : 0);
        (void)session.take_audio_samples();
    }
    // From Talk to Goods, Equip, Status. The title and HP/PP meter use
    // different renderers and character spacing.
    for (auto buttons : {0x100, 0x400, 0x400, 0x80}) {
        session.advance_frame(buttons);
        for (unsigned i = 0; i < 24; ++i) session.advance_frame(0);
    }
    for (unsigned i = 0; i < 64; ++i) session.advance_frame(0);
    return {session.native_pixels().begin(), session.native_pixels().end()};
}
Picture run(const GameAssets& assets, bool native, const std::string& name) {
    const auto save = native_session_save(assets.version);
    if (native) {
        NativeSession session(assets.image, assets.version, save.bytes(), 1);
        auto picture = menu(session, name, 100);
        check(session.diagnostics().native_world_menu_active, "Native command menu did not open");
        check(std::equal(save.bytes().begin(), save.bytes().end(), session.save_memory().begin()),
              "Native display name altered the saved game");
        return picture;
    }
    GameSession session(assets.image, assets.version);
    session.enable_native_sprite_runtime();
    session.set_logical_clock_policy(LogicalClockPolicy::ActorFrames);
    std::copy(save.bytes().begin(), save.bytes().end(), session.save_memory().begin());
    auto picture = menu(session, name, 2200);
    // Original Continue also updates a byte in the SRAM footer. Compare all
    // six actual slot blocks, including headers, backups and checksums.
    using Archive = native::saves::SaveArchive;
    constexpr unsigned all_slots = Archive::slot_count * Archive::copies_per_slot * Archive::block_size;
    check(std::equal(save.bytes().begin(), save.bytes().begin() + all_slots, session.save_memory().begin()),
          "Display name altered a saved game");
    return picture;
}
void verify(const GameAssets& assets, bool native) {
    if (assets.version == GameVersion::JP) {
        try {
            (void)run(assets, native, "George");
        } catch (const std::invalid_argument& error) {
            check(std::string(error.what()).find("--party-name") != std::string::npos,
                  "Unexpected error while rejecting names in Mother 2");
            return;
        }
        throw std::runtime_error("Mother 2 accepted US display names");
    }
    const auto first = run(assets, native, "George");
    const auto second = run(assets, native, "Georgy");
    // Both letters have ink in all five columns of the last advance. No
    // difference may spill into the status cell at x=144 or other labels.
    std::array<bool, 5> meter{}, title{};
    for (unsigned i = 0; i < first.size(); ++i) {
        if (first[i] == second[i]) continue;
        const auto x = i % 256, y = i / 256;
        if (x >= 139 && x < 144 && y >= 152 && y < 168) meter[x - 139] = true;
        else if (x >= 54 && x < 59 && y >= 8 && y < 16) title[x - 54] = true;
        else throw std::runtime_error("Sixth letter escaped its meter or status title cell");
    }
    const auto visible = [](bool v) { return v; };
    check(std::all_of(meter.begin(), meter.end(), visible), "Sixth letter missing or clipped in meter");
    check(std::all_of(title.begin(), title.end(), visible), "Sixth letter missing or clipped in title");
    std::cout << assets.title << (native ? " native" : " compatibility") << " sixth letter visible\n";
}
}
int main(int argc, char** argv) {
    if (argc < 2) return 77;
    try {
        for (int i = 1; i < argc; ++i) {
            const auto assets = eb::load_game_assets(argv[i], eb::asset_profiles());
            verify(assets, false);
            verify(assets, true);
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
