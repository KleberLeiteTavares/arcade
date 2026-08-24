#include "core/cpu/cpu.hpp"

#include "core/cpu/state.hpp"
#include "core/cpu/csr/csr.hpp"
#include "core/cpu/csr/csr_constants.hpp"
#include "core/cpu/decoding/decoder.hpp"
#include "core/cpu/decoding/executor.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>
#include <iostream>

CPU::CPU(
    Decoder& decoder,
    Memory& memory
) : decoder(decoder),
    memory(memory)
{}

CPUState CPU::readState()
{
    return state;
}

void CPU::setPrivilege(PrivilegeMode mode)
{
    state.mode = mode;
}

std::pair<ExecutionResult, uint32_t> CPU::fetchInstruction()
{
    std::optional<MemoryView> fetch = memory.getView(state.pc, 4);
    if(!fetch)
        return { ExecutionResult::INSTRUCTION_ACCESS_FAULT, -1 };

    MemoryView view = *fetch;
    MemoryPermissions permissions = state.mode == PrivilegeMode::U ? view.userPermissions : view.machinePermissions;
    if(permissions.execute == false)
        return { ExecutionResult::ILLEGAL_MEMX, -1 };

    MemoryReadResult<uint32_t> instruction = memory.read32(view);
    if(instruction.accessResult == MemoryAccessResult::OK)
        return { ExecutionResult::OK, instruction.value };
    else if(instruction.accessResult == MemoryAccessResult::MISALIGNED)
        return { ExecutionResult::INSTRUCTION_MISALIGNED, -1 };
    else // ACCESS_FAULT
        return { ExecutionResult::INSTRUCTION_ACCESS_FAULT, -1 };
}

void CPU::ensureRegZero()
{
    state.regs[0] = 0;
}

void CPU::raiseInterrupt(uint32_t mask)
{
    csr.setPending(mask);
}

void CPU::takeInterrupt(uint32_t mcause)
{
    state.mode = PrivilegeMode::M;

    csr.enterTrap(
        state.pc,
        mcause,
        0
    );

    state.pc = csr.read(CSR::MTVEC);
}

uint32_t CPU::exceptionCause(ExecutionResult result)
{
    switch (result)
    {
        case ExecutionResult::ILLEGAL_INSTRUCTION:
            return 0;

        case ExecutionResult::ILLEGAL_MEMX:
            return 1;

        case ExecutionResult::INSTRUCTION_ACCESS_FAULT:
            return 2;

        case ExecutionResult::INSTRUCTION_MISALIGNED:
            return 3;

        case ExecutionResult::LOAD_ACCESS_FAULT:
            return 4;

        case ExecutionResult::LOAD_MISALIGNED:
            return 5;

        case ExecutionResult::STORE_ACCESS_FAULT:
            return 6;

        case ExecutionResult::STORE_MISALIGNED:
            return 7;

        case ExecutionResult::BREAKPOINT:
            return 9;

        case ExecutionResult::EBREAK:
            return 10;

        case ExecutionResult::ECALL:
            return 11;

        default:
            return 0;
    }
}

void CPU::takeException(ExecutionResult exception, uint32_t value)
{
    state.mode = PrivilegeMode::M;

    csr.enterTrap(
        state.pc,
        exceptionCause(exception),
        value
    );

    state.pc = csr.read(CSR::MTVEC);
}

void CPU::step()
{
    if(state.halted)
        return;

    // Interrupts
    uint32_t mcause = csr.pendingInterrupt();
    bool hasInterrupt = mcause != 0;

    if(state.waitingForInterrupt && !hasInterrupt)
        return;

    if(hasInterrupt)
    {
        takeInterrupt(mcause);
        
        uint32_t cause = mcause & 0x7FFFFFFF;
        csr.clearPending(1u << cause);

        return;
    }

    // Instruction decoding
    auto [fetchResult, instruction] = fetchInstruction();
    if (fetchResult != ExecutionResult::OK)
    {
        takeException(
            fetchResult,
            state.pc
        );
        return;
    }
    
    ExecutionContext ctx = {
        .instruction = instruction,
        .state = state,
        .memory = memory,
        .csr = csr
    };
    Executor* executor = decoder.tryGetExecutor(instruction);

    // Exception
    if (!executor)
    {
        takeException(ExecutionResult::ILLEGAL_INSTRUCTION, instruction);
        return;
    }

    Execution execution = executor->execute(ctx);

    // Exception
    if(execution.result != ExecutionResult::OK)
    {
        takeException(execution.result, instruction);
        return;
    }
    
    state = execution.state;
    ensureRegZero();
}
