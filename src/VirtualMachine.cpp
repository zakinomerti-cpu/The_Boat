//
// Created by xinitrix on 31.12.2026.
//

#include "VirtualMachine.h"
#include <meta>

consteval std::array<OpDef, 256> build_table() {
    std::array<OpDef, 256> table{};
    table.fill({
        +[](ChibiChip& chip, Instruction) {
            chip.hlt = true;
            chip.err = CpuErr::ERR_UNK_OPCD;
        },
        "UNKN"
    });

    for(auto e : std::meta::enumerators_of(^^OpEnum)) {
        auto ann = std::meta::annotations_of_with_type(e, ^^Handler);
        Handler f = std::meta::extract<Handler>(ann[0]);
        OpEnum op = std::meta::extract<OpEnum>(e);

        OpDef def{
            f,
            std::meta::identifier_of(e)
        };

        table[static_cast<uint8_t>(op)] = def;
    }

    return table;
}

constexpr auto op_table = build_table();

void run(ChibiChip& chip, const Instruction* iarr, uint32_t iarr_len) {
    chip.program = iarr;
    chip.ip = 0;
    chip.hlt = false;

    while (!chip.hlt) {
        if (chip.ip >= iarr_len) {
            chip.hlt = true;
            chip.err = CpuErr::ERR_BAD_ADDR;
            break;
        }
        Instruction ins = chip.program[chip.ip];
        op_table.data()[ins.opc].handler(chip, ins);
    }
}