#include "core/cpu/cpu.hpp"

#include "core/cpu/state.hpp"
#include "core/cpu/decoding/decoder.hpp"
#include "core/cpu/decoding/executor.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>

CPU::CPU(
    Decoder& decoder,
    Memory& memory
) : decoder(decoder),
    memory(memory)
{}

std::optional<uint32_t> CPU::fetchInstruction()
{
    MemoryReadResult<uint32_t> result = memory.read32(state.pc);
    if(result.accessResult != MemoryAccessResult::OK)
        return std::nullopt;

    return result.value;
}

void CPU::ensureRegZero()
{
    state.regs[0] = 0;
}

void CPU::step()
{
    if(state.halted)
        return;

    std::optional<uint32_t> fetchResult = fetchInstruction();

    if(!fetchResult)
        return;
    
    uint32_t instruction = fetchResult.value();
    ExecutionContext ctx = { .instruction = instruction, .state = state, .memory = memory };   
    Executor* executor = decoder.tryGetExecutor(instruction);

    if(!executor)
    {
        state.halted = true;
        return;
    }

    Execution execution = executor->execute(ctx);

    // TODO: adds trap here
    if(execution.result != ExecutionResult::OK)
        state.halted = true;

    if(execution.result == ExecutionResult::OK)
        state = execution.state;

    ensureRegZero();
}

