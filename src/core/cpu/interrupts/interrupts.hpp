#pragma once

#include <cstdint>
#include <array>

namespace Interrupt
{
    struct Definition
    {
        uint32_t mask;
        uint32_t cause;
    };

    constexpr Definition INPUT { 1u << 11, 11 };
    constexpr Definition TIMER   { 1u << 7,   7 };

    constexpr std::array<Definition, 3> ALL_INTERRUPTS = {
        INPUT,
        TIMER
    };
}
