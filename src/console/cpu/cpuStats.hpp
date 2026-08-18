#pragma once

#include <cstdint>

class CPUStats
{
private:
    uint32_t m_hz;

public:
    explicit CPUStats(const uint32_t hz)
        : m_hz(hz)
    {}

    uint32_t hz() const
    {
        return m_hz;
    }
};
