#pragma once

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

class ExecutorRV32I_J : public Executor
{
    Execution execute(const ExecutionContext& ctx) override;
};
