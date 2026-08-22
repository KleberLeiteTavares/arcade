#include "core/cpu/RV32I/exec_jalr.hpp"

#include "core/cpu/decoding/executor.hpp"
#include "core/cpu/decoding/decode_utils.hpp"
#include "core/cpu/state.hpp"

#include <cstdint>

Execution ExecutorRV32I_JALR::execute(const ExecutionContext& ctx)
{
    const uint32_t instruction = ctx.instruction;
    const CPUState& state = ctx.state;

    uint32_t rd     = (instruction >> 7) & 0x1F;
    uint32_t rs1    = (instruction >> 15) & 0x1F;
    int32_t imm     = DecodeUtils::sign_extend(instruction >> 20, 12);

    CPUState newState = state;

    newState.regs[rd] = state.pc + 4;
    newState.pc = (state.regs[rs1] + imm) & ~1u;

    return { .state = newState, .result = ExecutionResult::OK };
}
