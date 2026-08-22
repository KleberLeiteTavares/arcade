#pragma once

#include <cstdint>

class CPUState
{
public:
    uint32_t regs[32] = {0};
    uint32_t pc = 0;
    bool halted = false;
};
