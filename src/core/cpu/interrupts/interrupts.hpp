#pragma once

#include <consts/interrupts.hpp>

#include <cstdint>
#include <array>

namespace Interrupt
{
    struct Definition
    {
        uint32_t mask;
        uint32_t cause;
    };

    constexpr Definition INPUT { Config::Interrupts::INPUT_MASK, Config::Interrupts::INPUT_CAUSE };

    constexpr std::array<Definition, 1> ALL_INTERRUPTS = { INPUT };
}
