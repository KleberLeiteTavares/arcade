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
            std::optional<MemoryView> fetch = memory.getView(address, 1);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.read == false)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            MemoryReadResult<uint8_t> result = memory.read8(view);
            if(result.accessResult != MemoryAccessResult::OK)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            newState.regs[rd] = DecodeUtils::sign_extend(result.value, 8);
            break;
        }

        // LH
        case 0b001: {
            std::optional<MemoryView> fetch = memory.getView(address, 2);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.read == false)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            MemoryReadResult<uint16_t> result = memory.read16(view);            
            if(result.accessResult == MemoryAccessResult::MISALIGNED)
                return { .state = newState, .result = ExecutionResult::LOAD_MISALIGNED };
            if(result.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            newState.regs[rd] = DecodeUtils::sign_extend(result.value, 16);
            break;
        }

        // LW
        case 0b010: {
            std::optional<MemoryView> fetch = memory.getView(address, 4);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.read == false)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            MemoryReadResult<uint32_t> result = memory.read32(view);            
            if(result.accessResult == MemoryAccessResult::MISALIGNED)
                return { .state = newState, .result = ExecutionResult::LOAD_MISALIGNED };
            if(result.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            newState.regs[rd] = result.value;
            break;
        }

        // LBU
        case 0b100: {
            std::optional<MemoryView> fetch = memory.getView(address, 1);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.read == false)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            MemoryReadResult<uint8_t> result = memory.read8(view);
            if(result.accessResult != MemoryAccessResult::OK)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            newState.regs[rd] = result.value;
            break;
        }

        // LHU
        case 0b101: {
            std::optional<MemoryView> fetch = memory.getView(address, 2);
            if(!fetch)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };
            
            MemoryView view = *fetch;
            MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
            if(permissions.read == false)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            MemoryReadResult<uint16_t> result = memory.read16(view);            
            if(result.accessResult == MemoryAccessResult::MISALIGNED)
                return { .state = newState, .result = ExecutionResult::LOAD_MISALIGNED };
            if(result.accessResult == MemoryAccessResult::ACCESS_FAULT)
                return { .state = newState, .result = ExecutionResult::LOAD_ACCESS_FAULT };

            newState.regs[rd] = result.value;
            break;
        }

        default:
            return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
    }

    newState.pc += 4;
    
    return { .state = newState, .result = ExecutionResult::OK };
}
