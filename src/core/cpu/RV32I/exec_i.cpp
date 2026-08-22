#include "core/cpu/RV32I/exec_i.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/decoding/decode_utils.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_I::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;

    uint32_t rd     = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1    = (instruction >> 15) & 0x1F;
    int32_t imm     = DecodeUtils::sign_extend(instruction >> 20, 12);
    uint32_t shamt  = imm & 0x1F;
    uint32_t funct7 = instruction >> 25;
    int32_t r1      = static_cast<int32_t>(state.regs[rs1]);
    uint32_t uimm   = static_cast<uint32_t>(imm);

    CPUState newState = state;

    switch(funct3)
    {
        // ADDI
        case 0b000:
            newState.regs[rd] = state.regs[rs1] + imm;
            break;

        // SLLI
        case 0b001:
            shamt = imm & 0x1F;
            newState.regs[rd] = state.regs[rs1] << shamt;
            break;

        // SLTI
        case 0b010:
            newState.regs[rd] = r1 < imm ? 1 : 0;
            break;

        // STLIU
        case 0b011:
            newState.regs[rd] = state.regs[rs1] < uimm ? 1 : 0;
            break;

        // XORI
        case 0b100:
            newState.regs[rd] = state.regs[rs1] ^ imm;
            break;

        // SRAI & SRLI
        case 0b101:
            // SRAI
            if(funct7 == 0x20)
                newState.regs[rd] = r1 >> shamt;
            // SRLI
            else
                newState.regs[rd] = state.regs[rs1] >> shamt;

            break;

        // ORI
        case 0b110:
            newState.regs[rd] = state.regs[rs1] | imm;
            break;

        // ANDI
        case 0b111:
            newState.regs[rd] = state.regs[rs1] & imm;
            break;

        default:
            return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
    }

    newState.pc += 4;

    return { .state = newState, .result = ExecutionResult::OK };
}
