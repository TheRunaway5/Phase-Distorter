#pragma once

#include "eb/main_cpu_65816.hpp"
#include "eb/party_names.hpp"
#include "eb/snes_bus.hpp"
#include <algorithm>

namespace eb {
// US display-only adaptations at the corresponding translated source sites.
// Leave the original pointer and all five name bytes intact. In particular,
// a sixth character must never become a write to char_struct::level.
class PartyNameDisplay {
    PartyNames names_;

  public:
    explicit PartyNameDisplay(PartyNames names = {}) : names_(names) {}
    bool enabled() const { return names_.enabled(); }

    void before_step(MainCpu65816& cpu, SnesBus& bus) const {
        // The US source stores four chosen characters at PARTY_CHARACTERS,
        // followed by two guests. Restrict every adaptation to known pointers.
        const auto lookup = [&](unsigned offset, unsigned& index) {
            const unsigned addr = cpu.direct_page + offset;
            const auto& ram = bus.work_ram;
            const unsigned pointer = ram[addr] | (ram[addr + 1] << 8) | (ram[addr + 2] << 16);
            const unsigned relative = pointer - 0x7e99ce;
            index = relative % 95;
            return names_.alias(relative / 95 + 1);
        };
        unsigned index;
        switch (cpu.program_counter) {
        // Allow six letters when the caller passes the US field width (5).
        // The direct-page offsets are the respective pointer parameters.
        case 0xc10f06: // PRINT_STRING, TAX
        case 0xc43e3b: // UNKNOWN_C43E31, TAY (string width)
        case 0xc44805: { // UNKNOWN_C447FB, TAY (wrapped print)
            const unsigned parameter = cpu.program_counter == 0xc10f06 ? 0x22 :
                                       cpu.program_counter == 0xc43e3b ? 0x24 : 0x26;
            if (cpu.accumulator == 5 && !lookup(parameter, index).empty() && !index)
                cpu.accumulator = PartyNames::width;
            break;
        }
        case 0xc20335: // SET_WINDOW_TITLE, STX @VIRTUAL02
            if (cpu.x_index == 5 && !lookup(0x1d, index).empty() && !index)
                cpu.x_index = PartyNames::width;
            break;
        // After LDA [pointer], before AND #$ff or the title's byte store.
        case 0xc10f35: // PRINT_STRING
        case 0xc43ee7: // string width
        case 0xc20366: // SET_WINDOW_TITLE
        case 0xc49d01: // coffee and tea names
        case 0xc47d6b: { // LOAD_WINDOW_GFX, meter name artwork
            const auto name = lookup(cpu.program_counter == 0xc47d6b ? 0x0a : 0x06, index);
            if (!name.empty() && index <= name.size())
                cpu.accumulator = (cpu.accumulator & 0xff00) | (index == name.size() ? 0 : name[index]);
            break;
        }
        case 0xc49cfb: { // Coffee and tea, BCS after CPX #5
            const auto name = lookup(0x06, index);
            if (!name.empty() && name.back() && index == 5 && cpu.x_index == 5)
                cpu.status_register &= ~MainCpu65816::Carry;
            break;
        }
        // PREPARE_DYNAMIC_CAST_NAME_TEXT copies the four party members and
        // three guardians into a zeroed 16-byte local before adding suffixes.
        case 0xc4e810:
        case 0xc4e905:
        case 0xc4e9a7:
        case 0xc4ea50: {
            const auto name = lookup(0x12, index);
            if (!name.empty() && !index)
                std::copy(name.begin(), name.end(), bus.work_ram.begin() + cpu.direct_page + 0x16);
            break;
        }
        // COPY_ENEMY_NAME resolves the first party member's placeholder
        // directly (no pointer). Its fixed-width loop normally stops at five.
        case 0xc23b94: { // STA @LOCAL00
            const auto name = names_.alias(1);
            if (cpu.x_index < name.size())
                cpu.accumulator = (cpu.accumulator & 0xff00) | name[cpu.x_index];
            break;
        }
        case 0xc23ba9: { // BCC after CPX #5
            const auto name = names_.alias(1);
            if (!name.empty() && name.back() && cpu.x_index == 5)
                cpu.status_register &= ~MainCpu65816::Carry;
            break;
        }
        // CHAR_SELECT_PROMPT terminates its label at five after MEMCPY16.
        // The 49-byte TEMPORARY_TEXT_BUFFER can hold all six plus a NUL.
        case 0xc1289b: {
            const auto name = lookup(0x0e, index); // MEMCPY16 source
            if (!name.empty() && !index)
                *std::copy(name.begin(), name.end(), bus.work_ram.begin() + 0x9c9f) = 0;
            break;
        }
        // UNKNOWN_C1AC4A / C1ACA1 copy an actor name into the 27-byte
        // prepared-message buffers. Replace only that copy after its STZ.
        case 0xc1ac91:
        case 0xc1ace8: {
            const auto name = lookup(0x12, index); // MEMCPY24 source
            if (!name.empty() && !index && cpu.x_index == 5 && cpu.data_bank == 0x7e) {
                const auto destination = cpu.program_counter == 0xc1ac91 ? 0x9cd7 : 0x9cf5;
                *std::copy(name.begin(), name.end(), bus.work_ram.begin() + destination) = 0;
            }
            break;
        }
        case 0xc47d63: { // LOAD_WINDOW_GFX, glyph advance for four 8px tiles
            const auto name = lookup(0x0a, index);
            if (!name.empty() && name.back() && index <= name.size()) cpu.accumulator = 5;
            break;
        }
        case 0xc20501: // DRAW_HP_PP_WINDOW after STRLEN (upper half)
        case 0xc205a5: { // lower half
            const auto name = lookup(0x0e, index);
            if (!name.empty() && !index)
                cpu.accumulator = std::uint16_t(std::find(name.begin(), name.end(), 0) - name.begin());
            break;
        }
        }
    }
};
} // namespace eb
