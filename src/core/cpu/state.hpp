#pragma once

#include <cstdint>
#include <iostream>
#include <iomanip>
#include <format>

enum class PrivilegeMode
{
    U = 0,
    M = 1
};

class CPUState
{
public:
    uint32_t regs[32] = {0};
    uint32_t pc = 0;
    bool halted = false;
    bool waitingForInterrupt = false;
    PrivilegeMode mode = PrivilegeMode::U;

    friend std::ostream& operator<<(std::ostream& os, const CPUState& cpu)
    {
        os << std::format("=== CPU State ===\n");
        os << std::format("PC: 0x{:08X} | Halted: {} | Mode: {} | WaitingForInterrupt: {}\n", cpu.pc, cpu.halted ? "true" : "false", cpu.mode == PrivilegeMode::U ? "U" : "M", cpu.waitingForInterrupt);
        os << "Registers:\n";

        for (int i = 0; i < 32; ++i)
        {
            os << std::format("x{:02d}: 0x{:08X}  ", i, cpu.regs[i]);
            if ((i + 1) % 4 == 0)
                os << "\n";
        }
        return os;
    }
};
