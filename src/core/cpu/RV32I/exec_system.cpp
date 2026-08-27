#include "core/cpu/RV32I/exec_system.hpp"

#include "core/cpu/state.hpp"
#include "core/cpu/csr/csr_constants.hpp"
#include "core/cpu/decoding/executor.hpp"

#include <cstdint>
#include <iostream>

Execution ExecutorRV32I_SYSTEM::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;
    CSRFile& csr = ctx.csr;
    
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t imm    = instruction >> 20;

    CPUState newState = state;

    if(funct3 == 0)
    {
        switch(imm)
        {
            // EBREAK
            case 0x001:
                std::cout << state << std::endl;
                return { .state = newState, .result = ExecutionResult::EBREAK };

            // ECALL
            case 0x000:
                return { .state = newState, .result = ExecutionResult::ECALL };

            // WFI
            case 0x105:
                newState.waitingForInterrupt = true;
                newState.pc = state.pc + 4;
                return { .state = newState, .result = ExecutionResult::OK };
            
            // MRET
            case 0x302: {
                uint32_t mpp = (csr.read(CSR::MSTATUS) >> 11) & 0x3;
                switch (mpp)
                {
                    case 0:
                        newState.mode = PrivilegeMode::U;
                        break;

                    case 3:
                        newState.mode = PrivilegeMode::M;
                        break;

                    default:
                        return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
                }

                newState.pc = csr.mret();
                break;
            }

            default:
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
        }

        return { .state = newState, .result = ExecutionResult::OK };
    }
    // CSR
    else
    {
        if(state.mode == PrivilegeMode::U)
            return { .state = newState, .result = ExecutionResult::INSTRUCTION_ACCESS_FAULT };

        uint16_t csrAddress = (instruction >> 20) & 0xFFF;
        uint32_t rs1        = (instruction >> 15) & 0x1F;
        uint32_t rd         = (instruction >> 7)  & 0x1F;
        uint32_t funct3     = (instruction >> 12) & 0x7;
        uint32_t zimm       = (instruction >> 15) & 0x1F;

        switch(funct3)
        {
        // CSRRW
        case 0b001: {
            uint32_t oldValue = csr.read(csrAddress);

            if (!csr.write(csrAddress, state.regs[rs1]))
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };

            newState.regs[rd] = oldValue;
            break;
        }

        // CSRRR
        case 0b010: {
            uint32_t oldValue = csr.read(csrAddress);
            uint32_t newValue = oldValue | state.regs[rs1];

            if (!csr.write(csrAddress, newValue))
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };

            newState.regs[rd] = oldValue;
            break;
        }

        // CSRRC
        case 0b011: {
            uint32_t oldValue = csr.read(csrAddress);
            uint32_t newValue = oldValue & ~state.regs[rs1];

            if (!csr.write(csrAddress, newValue))
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };

            newState.regs[rd] = oldValue;
            break;
        }


        // CSRRWI
        case 0b101: {
            uint32_t oldValue = csr.read(csrAddress);

            if (!csr.write(csrAddress, zimm))
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };

            newState.regs[rd] = oldValue;
            break;
        }

        // CSRRR
        case 0b110: {
            uint32_t oldValue = csr.read(csrAddress);
            uint32_t newValue = oldValue | zimm;

            if (!csr.write(csrAddress, newValue))
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };

            newState.regs[rd] = oldValue;
            break;
        }

        // CSRRC
        case 0b111: {
            uint32_t oldValue = csr.read(csrAddress);
            uint32_t newValue = oldValue & ~zimm;

            if (!csr.write(csrAddress, newValue))
                return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };

            newState.regs[rd] = oldValue;
            break;
        }

        default:
            return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
        }

        newState.pc += 4;

        return {
            .state = newState,
            .result = ExecutionResult::OK
        };
    }
    
    return { .state = newState, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
}
