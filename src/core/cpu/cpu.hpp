#pragma once

#include "core/cpu/state.hpp"
#include "core/cpu/csr/csr.hpp"
#include "core/cpu/decoding/decoder.hpp"
#include "core/memory/memory.hpp"

#include <cstdint>
#include <optional>

class CPU
{
    private:
        CSRFile csr;
        CPUState state;
        Memory& memory;
        Decoder& decoder;

        std::pair<ExecutionResult, uint32_t> fetchInstruction();

        void ensureRegZero();

        void takeInterrupt(uint32_t cause);
        uint32_t exceptionCause(ExecutionResult result);
        void takeException(ExecutionResult exception, uint32_t value);

    public:
        CPU(Decoder& decoder, Memory& memory);

        void step();
        void raiseInterrupt(uint32_t mask);
        void clearInterrupt(uint32_t mask);
        void setPrivilege(PrivilegeMode mode);

        CPUState readState();
};
