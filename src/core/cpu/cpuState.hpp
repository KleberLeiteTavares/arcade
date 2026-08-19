#pragma once

#include <cstdint>

class CPUState
{
public:
    uint32_t regs[32];
    uint32_t pc = 0;
};
