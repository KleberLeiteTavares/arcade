#include "core/cpu/RV32I/exec_r.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_R::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;
    
    uint32_t rd     = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1    = (instruction >> 15) & 0x1F;
    uint32_t rs2    = (instruction >> 20) & 0x1F;
    uint32_t funct7 = instruction >> 25;
    int32_t r1      = static_cast<int32_t>(state.regs[rs1]);
    int32_t r2      = static_cast<int32_t>(state.regs[rs2]);

    CPUState newState = state;

    switch(funct3)
    {
        // SUB & ADD
        case 0b000:
            // SUB
            if(funct7 == 0b0100000)
                newState.regs[rd] = state.regs[rs1] - state.regs[rs2];
            // ADD
            else
                newState.regs[rd] = state.regs[rs1] + state.regs[rs2];
            break;

        // SLL
        case 0b001:
            newState.regs[rd] = state.regs[rs1] << (state.regs[rs2] & 0x1F);
            break;

        // SLT
        case 0b010:
            newState.regs[rd] = r1 < r2 ? 1 : 0;
            break;

        // SLTU
        case 0b011:
            newState.regs[rd] = state.regs[rs1] < state.regs[rs2] ? 1 : 0;
            break;

        // XOR
        case 0b100:
            newState.regs[rd] = state.regs[rs1] ^ state.regs[rs2];
            break;

        // SRA & SRL
        case 0b101:
            // SRA
            if(funct7 == 0b0100000)
                newState.regs[rd] = r1 >> (state.regs[rs2] & 0x1F);
            // SRL
            else
                newState.regs[rd] = state.regs[rs1] >> (state.regs[rs2] & 0x1F);
            break;

        // OR
        case 0b110:
            newState.regs[rd] = state.regs[rs1] | state.regs[rs2];
            break;

        // AND
        case 0b111:
            newState.regs[rd] = state.regs[rs1] & state.regs[rs2];
            break;

        default:
            return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
    }

    newState.pc += 4;

    return { .state = newState, .result = ExecutionResult::OK };
}
