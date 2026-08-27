#include "core/cpu/RV32I/exec_l.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/decoding/decode_utils.hpp"
#include "core/cpu/state.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>

Execution ExecutorRV32I_L::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;
    Memory& memory = ctx.memory;

    uint32_t rd         = (instruction >> 7) & 0x1F;
    uint32_t funct3     = (instruction >> 12) & 0x7;
    uint32_t rs1        = (instruction >> 15) & 0x1F;
    int32_t imm         = instruction >> 20;
    uint32_t address    = state.regs[rs1] + DecodeUtils::sign_extend(imm, 12);

    CPUState newState = state;

    switch(funct3)
    {
        // LB
        case 0b000: {
            MemoryReadResult<uint8_t> readResult = memory.read8(address, state.mode);

            if(readResult.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return throwExecutionError(ExecutionResult::LOAD_ACCESS_FAULT);

            newState.regs[rd] = DecodeUtils::sign_extend(readResult.value, 8);
            break;
        }

        // LH
        case 0b001: {
            MemoryReadResult<uint16_t> readResult = memory.read16(address, state.mode);

            if(readResult.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return throwExecutionError(ExecutionResult::LOAD_ACCESS_FAULT);

            newState.regs[rd] = DecodeUtils::sign_extend(readResult.value, 16);
            break;
        }

        // LW
        case 0b010:  {
            MemoryReadResult<uint32_t> readResult = memory.read32(address, state.mode);

            if(readResult.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return throwExecutionError(ExecutionResult::LOAD_ACCESS_FAULT);

            newState.regs[rd] = readResult.value;
            break;
        }

        // LBU
        case 0b100: {
            MemoryReadResult<uint8_t> readResult = memory.read8(address, state.mode);

            if(readResult.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return throwExecutionError(ExecutionResult::LOAD_ACCESS_FAULT);

            newState.regs[rd] = readResult.value;
            break;
        }

        // LHU
        case 0b101: {
            MemoryReadResult<uint16_t> readResult = memory.read16(address, state.mode);

            if(readResult.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return throwExecutionError(ExecutionResult::LOAD_ACCESS_FAULT);

            newState.regs[rd] = readResult.value;
            break;
        }

        default:
            return throwIllegalInstruction();
    }

    newState.pc += 4;
    return sucessExecution(newState);
}
