#include "core/cpu/RV32I/exec_s.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/decoding/decode_utils.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_S::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;
    Memory& memory = ctx.memory;

    uint32_t funct3     = (instruction >> 12) & 0x7;
    uint32_t rs1        = (instruction >> 15) & 0x1F;
    uint32_t rs2        = (instruction >> 20) & 0x1F;
    int32_t imm         = ((instruction >> 7) & 0x1F) | ((instruction >> 25) << 5);
    uint32_t address    = state.regs[rs1] + DecodeUtils::sign_extend(imm, 12);

    CPUState newState = state;

    switch(funct3)
    {
        // SB
        case 0b000: {
            std::optional<MemoryView> fetch = memory.getView(address, 1);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.write == false)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };

            if(memory.write8(view, state.regs[rs2]) != MemoryAccessResult::OK)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };

            break;
        }
        
        // SH
        case 0b001: {
            std::optional<MemoryView> fetch = memory.getView(address, 2);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.write == false)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };

            MemoryAccessResult result = memory.write16(view, state.regs[rs2]);
            if(result == MemoryAccessResult::MISALIGNED)
                return { .state = newState, .result = ExecutionResult::STORE_MISALIGNED };
            if(result == MemoryAccessResult::ACCESS_FAULT)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };

            break;
        }

        // SW
        case 0b010: {
            std::optional<MemoryView> fetch = memory.getView(address, 4);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.write == false)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };

            MemoryAccessResult result = memory.write32(view, state.regs[rs2]);            
            if(result == MemoryAccessResult::MISALIGNED)
                return { .state = newState, .result = ExecutionResult::STORE_MISALIGNED };
            if(result == MemoryAccessResult::ACCESS_FAULT)
                return { .state = newState, .result = ExecutionResult::STORE_ACCESS_FAULT };

            break;
        }

        default:
            return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
    }

    newState.pc += 4;

    return { .state = newState, .result = ExecutionResult::OK };
}
