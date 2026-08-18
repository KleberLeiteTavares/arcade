#pragma once

#include "console/cpu/cpuState.hpp"
#include "console/cpu/cpuStats.hpp"
#include "console/memory/memory.hpp"

#include <vector>
#include <cstdint>

class CPU
{
    private:
        static constexpr uint32_t FATAL_HANDLER = 0x200;

        enum class OpcodeType : uint8_t
        {
            R       = 0b0110011,
            I       = 0b0010011,
            L       = 0b0000011,
            S       = 0b0100011,
            B       = 0b1100011,
            J       = 0b1101111,
            JALR    = 0b1100111,
            U       = 0b0110111,
            AUIPC   = 0b0010111,
            SYSTEM  = 0b1110011
        };

        CPUStats m_stats;
        CPUState state;
        Memory* memory;

        bool tryFetch(uint32_t* instruction);
        void ensureRegZero();

        void resolve_R(uint32_t instruction);
        void resolve_I(uint32_t instruction);
        void resolve_L(uint32_t instruction);
        void resolve_S(uint32_t instruction);
        void resolve_B(uint32_t instruction);
        void resolve_J(uint32_t instruction);
        void resolve_JALR(uint32_t instruction);
        void resolve_U(uint32_t instruction);
        void resolve_AUIPC(uint32_t instruction);
        void resolve_SYSTEM(uint32_t instruction);

        int32_t sign_extend(uint32_t value, unsigned bits);

        void fatal();

    public:
        CPU(CPUStats stats, Memory* memory);

        void step();

        CPUStats stats();
        CPUState copyState();
};
