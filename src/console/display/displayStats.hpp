#pragma once

#include <cstdint>

class DisplayStats
{
private:
    uint32_t m_frameHz;
    uint32_t m_width;
    uint32_t m_height;

public:
    explicit DisplayStats(
        uint32_t frameHz,
        uint32_t width,
        uint32_t height
    ) : m_frameHz(frameHz),
        m_width(width),
        m_height(height)
    {}

    uint32_t frameHz() const
    {
        return m_frameHz;
    }

    uint32_t width() const
    {
        return m_width;
    }

    uint32_t height() const
    {
        return m_height;
    }
};
