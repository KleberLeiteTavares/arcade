#pragma once

#include "core/cpu/state.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>

enum class ExecutionResult
{
    OK,
    ILLEGAL_INSTRUCTION,
    ACCESS_FAULT,
    MISALIGNED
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
};

class Executor
{
public:
    virtual ~Executor() = default;

    virtual Execution execute(const ExecutionContext& ctx) = 0;
};
