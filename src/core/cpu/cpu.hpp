#pragma once

#include "core/cpu/state.hpp"
#include "core/cpu/decoding/decoder.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>
#include <optional>

class CPU
{
    private:
        CPUState state;
        Memory& memory;
        Decoder& decoder;

        std::optional<uint32_t> fetchInstruction();

        void ensureRegZero();

    public:
        CPU(Decoder& decoder, Memory& memory);

        void step();
};
