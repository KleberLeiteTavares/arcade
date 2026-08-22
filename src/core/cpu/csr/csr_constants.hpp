#pragma once

#include <cstdint>

namespace CSR
{
    constexpr uint16_t MSTATUS  = 0x300;
    constexpr uint16_t MIE      = 0x304;
    constexpr uint16_t MTVEC    = 0x305;
    constexpr uint16_t MSCRATCH = 0x340;
    constexpr uint16_t MEPC     = 0x341;
    constexpr uint16_t MCAUSE   = 0x342;
    constexpr uint16_t MTVAL    = 0x343;
    constexpr uint16_t MIP      = 0x344;
}
