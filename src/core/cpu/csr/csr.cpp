#include "core/cpu/csr/csr.hpp"

#include "core/cpu/csr/csr_constants.hpp"
#include "core/cpu/interrupts/interrupts.hpp"

#include <cstdint>

void CSRFile::setPending(uint32_t mask)
{
    mip |= mask;
}

void CSRFile::clearPending(uint32_t mask)
{
    mip &= ~mask;
}

void CSRFile::enterTrap(
    uint32_t pc,
    uint32_t cause,
    uint32_t value
)
{
    mepc = pc;
    mcause = cause;
    mtval = value;

    // MPIE <- MIE
    if (mstatus & (1 << 3))
        mstatus |= (1 << 7);
    else
        mstatus &= ~(1 << 7);

    // MIE <- 0
    mstatus &= ~(1 << 3);
}

uint32_t CSRFile::mret()
{
    uint32_t pc = mepc;

    // MIE <- MPIE
    if (mstatus & (1 << 7))
        mstatus |= (1 << 3);
    else
        mstatus &= ~(1 << 3);

    // MPIE <- 1
    mstatus |= (1 << 7);

    return pc;
}

uint32_t CSRFile::pendingInterrupt() const
{
    constexpr uint32_t MIE_BIT = 1u << 3;

    if (!(mstatus & MIE_BIT))
        return 0;

    uint32_t pending = mip & mie;

    for (const auto& interrupt : Interrupt::ALL_INTERRUPTS)
    {
        if (pending & interrupt.mask)
            return 0x80000000u | interrupt.cause;
    }

    return 0;
}

uint32_t CSRFile::read(uint16_t address)
{
    switch (address)
    {
        case CSR::MSTATUS:  return mstatus;
        case CSR::MIE:      return mie;
        case CSR::MTVEC:    return mtvec;
        case CSR::MSCRATCH: return mscratch;
        case CSR::MEPC:     return mepc;
        case CSR::MCAUSE:   return mcause;
        case CSR::MTVAL:    return mtval;
        case CSR::MIP:      return mip;

        default:
            return 0;
    }
}

bool CSRFile::write(uint16_t address, uint32_t value)
{
    switch (address)
    {
        case CSR::MSTATUS:
            mstatus = value;
            return true;

        case CSR::MIE:
            mie = value;
            return true;

        case CSR::MTVEC:
            mtvec = value;
            return true;

        case CSR::MSCRATCH:
            mscratch = value;
            return true;

        case CSR::MEPC:
            mepc = value;
            return true;

        case CSR::MCAUSE:
            mcause = value;
            return true;

        case CSR::MTVAL:
            mtval = value;
            return true;

        case CSR::MIP:
            mip = value;
            return true;

        default:
            return false;
    }
}
