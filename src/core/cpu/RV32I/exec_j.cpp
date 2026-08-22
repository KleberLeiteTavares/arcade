#include "core/cpu/RV32I/exec_j.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/decoding/decode_utils.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_J::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;

    uint32_t rd     = (instruction >> 7) & 0x1F;
    uint32_t imm    = (((instruction >> 31) & 0x1)   << 20) |
                      (((instruction >> 21) & 0x3FF) << 1)  |
                      (((instruction >> 20) & 0x1)   << 11) |
                      (((instruction >> 12) & 0xFF)  << 12);
    int32_t offset  = DecodeUtils::sign_extend(imm, 21);

    CPUState newState = state;

    newState.regs[rd] = state.pc + 4;
    newState.pc = state.pc + offset;

    return { .state = newState, .result = ExecutionResult::OK };
}
