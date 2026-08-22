#pragma once

#include <cstdint>

class CSRFile
{
private:
    uint32_t mstatus = 0;
    uint32_t mie     = 0;
    uint32_t mtvec   = 0;
    uint32_t mepc    = 0;
    uint32_t mcause  = 0;
    uint32_t mtval   = 0;
    uint32_t mip     = 0;
    uint32_t mscratch = 0;

public:
    uint32_t read(uint16_t address);
    bool write(uint16_t address, uint32_t value);

    uint32_t pendingInterrupt() const;

    void setPending(uint32_t mask);
    void clearPending(uint32_t mask);

    void enterTrap(uint32_t pc, uint32_t cause, uint32_t value);
    uint32_t mret();
};
