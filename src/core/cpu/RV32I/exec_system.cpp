#include "core/cpu/RV32I/exec_system.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>
#include <iostream>

Execution ExecutorRV32I_SYSTEM::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;
    
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t imm    = instruction >> 20;

    CPUState newState = state;

    if(funct3 == 0b000)
    {
        switch(imm)
        {
            // EBREAK
            case 0x001:
                std::cout << "[EBREAK]" << std::endl;

                newState.pc += 4;
                newState.halted = true;
                break;

            // ECALL
            case 0x000:
                std::cout << "[ECALL]" << std::endl;
                newState.pc += 4;
                break;

            default:
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
        }

        return { .state = newState, .result = ExecutionResult::OK };
    }

    return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
}
