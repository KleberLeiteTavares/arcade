#pragma once

#include <config.hpp>

#include "core/cpu/cpuState.hpp"
#include "core/memory/memory.hpp"

#include <sstream>
#include <array>
#include <optional>
#include <vector>
#include <cstdint>

class CPU
{
    private:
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

        struct TraceEntry
        {
            uint32_t pc;
            uint32_t instruction;
            std::string whatsDone;
            CPUState before;
            CPUState after;
        };

        std::array<TraceEntry, config::trace_size> trace;
        size_t trace_pos = 0;

        CPUState state;
        Memory& memory;
        bool halted;

        std::optional<uint32_t> tryFetch();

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

        std::string reg_name(uint32_t reg);
        void dump_trace();
        void fatal(const char* cause);

    public:
        CPU(Memory& memory);

        void step();

        CPUState copyState();
};
