#pragma once

#include "console/bus/bus.hpp"

#include <vector>
#include <cstdint>

class CPU
{
    private:
        static constexpr uint32_t FATAL_HANDLER = 0x80000000;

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

        uint32_t regs[32];
        uint32_t pc = 0;

        uint32_t m_hz;

        std::vector<uint32_t> code; // TODO: remove it and put on a device
        Bus* bus;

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
        void debug_dump();

    public:
        CPU(uint32_t hz, Bus* bus, std::vector<uint32_t> code);

        void step();

        uint32_t hz();
};
