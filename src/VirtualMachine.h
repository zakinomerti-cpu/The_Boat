//
// Created by xinitrix on 31.12.2026.
//

#ifndef THE_BOAT_VIRTUALMACHINE_H
#define THE_BOAT_VIRTUALMACHINE_H

#include <cstdint>
#include <array>
#include <string_view>

enum class CpuErr : uint8_t {
    ERR_DIV_ZERO,
    ERR_BAD_ADDR,
    ERR_UNK_OPCD,
};

struct Instruction {
    uint8_t  opc;
    uint8_t  dst;
    uint8_t  src;
    uint8_t  res;
    uint32_t imm;
};

struct ChibiChip {
    CpuErr err;
    bool hlt = false;
    std::array<uint32_t, 8> regs{};
    uint8_t cmp_result = 0;
    uint32_t ip = 0;
    const Instruction* program = nullptr;
};

using Handler = void(*)(ChibiChip&, Instruction);

struct OpDef {
    Handler handler;
    std::string_view name;
};

enum class OpEnum : uint8_t {
    HALT [[=Handler{
        +[](ChibiChip& chip, Instruction) {
            chip.hlt = true;
        }
    }]],

    NOP [[=Handler{
        +[](ChibiChip& chip, Instruction) {
            chip.ip += 1;
        }
    }]],

    MOVI [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.regs[ins.dst & 7] = ins.imm;
            chip.ip += 1;
        }
    }]],

    MOV [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.regs[ins.dst & 7] = chip.regs[ins.src & 7];
            chip.ip += 1;
        }
    }]],

    ADD [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.regs[ins.dst & 7] += chip.regs[ins.src & 7];
            chip.ip += 1;
        }
    }]],

    SUB [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.regs[ins.dst & 7] -= chip.regs[ins.src & 7];
            chip.ip += 1;
        }
    }]],

    CMP [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            int32_t a = static_cast<int32_t>(chip.regs[ins.dst & 7]);
            int32_t b = static_cast<int32_t>(chip.regs[ins.src & 7]);
            chip.cmp_result = static_cast<int8_t>((a > b) - (a < b));
            chip.ip += 1;
        }
    }]],

    JMP [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.ip = ins.imm;
        }
    }]],

    // Jump if Zero, cmp_result == 0
    JZ [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.ip = (chip.cmp_result == 0) ? ins.imm : (chip.ip + 1);
        }
    }]],

    // Jump if Positive, cmp_result == 1
    JP [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.ip = (chip.cmp_result == 1) ? ins.imm : (chip.ip + 1);
        }
    }]],

    // Jump if Negative, cmp_result == -1
    JN [[=Handler{
        +[](ChibiChip& chip, Instruction ins) {
            chip.ip = (chip.cmp_result == -1) ? ins.imm : (chip.ip + 1);
        }
    }]],
};


#endif //THE_BOAT_VIRTUALMACHINE_H
