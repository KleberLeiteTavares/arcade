#pragma once

#include <cstdint>

class DecodeUtils
{
public:
    static int32_t sign_extend(uint32_t value, unsigned bits)
    {
        if(bits == 32)
            return static_cast<int32_t>(value);

        uint32_t mask = 1u << (bits - 1);

        if(value & mask)
            value |= ~0u << bits;

        return static_cast<int32_t>(value);
    }
};
