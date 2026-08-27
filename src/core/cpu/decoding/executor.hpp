#pragma once

#include "core/cpu/state.hpp"
#include "core/cpu/csr/csr.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>

enum class ExecutionResult
{
    OK,

    ILLEGAL_INSTRUCTION,
    ILLEGAL_MEMX,

    INSTRUCTION_ACCESS_FAULT,
    INSTRUCTION_MISALIGNED,

    LOAD_ACCESS_FAULT,
    LOAD_MISALIGNED,

    STORE_ACCESS_FAULT,
    STORE_MISALIGNED,

    BREAKPOINT,
    EBREAK,
    ECALL
};

struct Execution
{
    CPUState state;
    ExecutionResult result;
};

struct ExecutionContext
{
    const uint32_t instruction;
    const CPUState& state;
    Memory& memory;
    CSRFile& csr;
};

class Executor
{
public:
    virtual ~Executor() = default;

    virtual Execution execute(const ExecutionContext& ctx) = 0;

    Execution throwExecutionError(ExecutionResult result)
    {
        return { .state = 0, .result = result };
    }

    Execution throwIllegalInstruction()
    {
        return { .state = 0, .result = ExecutionResult::ILLEGAL_INSTRUCTION };
    }

    Execution sucessExecution(CPUState state)
    {
        return { .state = state, .result = ExecutionResult::OK };
    }
};
