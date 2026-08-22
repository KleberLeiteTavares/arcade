#include "core/cpu/RV32I/exec_b.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/decoding/decode_utils.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_B::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;

    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1    = (instruction >> 15) & 0x1F;
    uint32_t rs2    = (instruction >> 20) & 0x1F;
    uint32_t imm    = (((instruction >> 8) & 0xF) << 1) |
                      (((instruction >> 7) & 0b1) << 11) |
                      ((instruction >> 25 & 0x3F) << 5) |
                      ((instruction >> 31) << 12);
    int32_t r1      = static_cast<int32_t>(state.regs[rs1]);
    int32_t r2      = static_cast<int32_t>(state.regs[rs2]);
    
    CPUState newState = state;
    
    bool cond = false;
    switch(funct3)
    {
        // BEQ
        case 0b000:
            cond = state.regs[rs1] == state.regs[rs2];
            break;

        // BNE
        case 0b001:
            cond = state.regs[rs1] != state.regs[rs2];
            break;

        // BLT
        case 0b100:
            cond = r1 < r2;
            break;

        // BGE
        case 0b101:
            cond = r1 >= r2;
            break;

        // BLTU
        case 0b110:
            cond = state.regs[rs1] < state.regs[rs2];
            break;

        // BGEU
        case 0b111:
            cond = state.regs[rs1] >= state.regs[rs2];
            break;

        default:
            return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
    }

    if(cond)
        newState.pc = state.pc + DecodeUtils::sign_extend(imm, 13);
    else
        newState.pc = state.pc + 4;

    return { .state = newState, .result = ExecutionResult::OK };
}
