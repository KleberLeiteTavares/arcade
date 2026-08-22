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

MemoryReadResult<uint32_t> CPU::fetchInstruction()
{
    return memory.read32(state.pc);
}

void CPU::ensureRegZero()
{
    state.regs[0] = 0;
}

void CPU::raiseInterrupt(uint32_t mask)
{
    csr.setPending(mask);
}

void CPU::clearInterrupt(uint32_t mask)
{
    csr.clearPending(mask);
}

void CPU::takeInterrupt(uint32_t mcause)
{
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
        case ExecutionResult::INSTRUCTION_MISALIGNED:
            return 0;

        case ExecutionResult::INSTRUCTION_ACCESS_FAULT:
            return 1;

        case ExecutionResult::ILLEGAL_INSTRUCTION:
            return 2;

        case ExecutionResult::BREAKPOINT:
            return 3;

        case ExecutionResult::LOAD_MISALIGNED:
            return 4;

        case ExecutionResult::LOAD_ACCESS_FAULT:
            return 5;

        case ExecutionResult::STORE_MISALIGNED:
            return 6;

        case ExecutionResult::STORE_ACCESS_FAULT:
            return 7;

        case ExecutionResult::ECALL:
            return 11;

        default:
            return 2;
    }
}

void CPU::takeException(ExecutionResult exception, uint32_t value)
{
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
    std::cout << "Pending: " << mcause << std::endl;
    if(mcause != 0)
    {
        takeInterrupt(mcause);
        return;
    }

    // Instruction decoding
    MemoryReadResult<uint32_t> fetch = fetchInstruction();
    if (fetch.accessResult != MemoryAccessResult::OK)
    {
        takeException(
            ExecutionResult::INSTRUCTION_ACCESS_FAULT,
            state.pc
        );
        return;
    }
    
    uint32_t instruction = fetch.value;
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
