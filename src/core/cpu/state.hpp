#pragma once

#include "core/cpu/privileges.hpp"

#include <cstdint>
#include <iostream>
#include <iomanip>
#include <format>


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
        constexpr const char* abi_names[] = {
            "zero", "ra", "sp", "gp", "tp",
            "t0", "t1", "t2",
            "s0", "s1",
            "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7",
            "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11",
            "t3", "t4", "t5", "t6"
        };
        
        os << std::format("=== CPU State ===\n");
        os << std::format("PC: 0x{:08X} | Halted: {} | Mode: {} | WaitingForInterrupt: {}\n", cpu.pc, cpu.halted ? "true" : "false", cpu.mode == PrivilegeMode::U ? "U" : "M", cpu.waitingForInterrupt);
        os << "Registers:\n";

        for (int i = 0; i < 32; ++i)
        {
            os << std::format("{}: 0x{:08X}  ", abi_names[i], cpu.regs[i]);
            if ((i + 1) % 4 == 0)
                os << "\n";
        }
        return os;
    }
};
