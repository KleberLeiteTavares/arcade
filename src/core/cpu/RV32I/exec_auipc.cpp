#include "core/cpu/RV32I/exec_auipc.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_AUIPC::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;

    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t imm = instruction & 0xFFFFF000;

    CPUState newState = state;

    newState.regs[rd] = state.pc + imm;
    newState.pc = state.pc + 4;

    return { .state = newState, .result = ExecutionResult::OK };
}
