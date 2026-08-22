#pragma once

#include "core/cpu/state.hpp"
#include "core/cpu/csr/csr.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>

enum class ExecutionResult
{
    OK,

    ILLEGAL_INSTRUCTION,

    INSTRUCTION_ACCESS_FAULT,
    INSTRUCTION_MISALIGNED,

    LOAD_ACCESS_FAULT,
    LOAD_MISALIGNED,

    STORE_ACCESS_FAULT,
    STORE_MISALIGNED,

    BREAKPOINT,
    ECALL,
    EBREAK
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
};
