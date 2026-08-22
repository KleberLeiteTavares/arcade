#include "core/cpu/decoding/decoder.hpp"

#include "core/cpu/decoding/executor.hpp"

#include <cstdint>
#include <unordered_map>
#include <memory>

Executor* Decoder::tryGetExecutor(uint32_t instruction)
{
    uint8_t opcode = instruction & 0x7F;

    if(!executors.contains(opcode))
        return nullptr;

    return executors.at(opcode).get();
}
