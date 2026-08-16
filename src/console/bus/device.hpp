#pragma once

#include "console/bus/busResult.hpp"

#include <cstdint>

class Device
{
public:
    virtual ~Device() = default;

    virtual BusResult<uint8_t> read8(uint32_t offset) = 0;
    virtual BusStatus write8(uint32_t offset, uint8_t value) = 0;

    virtual BusResult<uint16_t> read16(uint32_t offset) = 0;
    virtual BusStatus write16(uint32_t offset, uint16_t value) = 0;

    virtual BusResult<uint32_t> read32(uint32_t offset) = 0;
    virtual BusStatus write32(uint32_t offset, uint32_t value) = 0;

    virtual uint64_t size() = 0;
    
    virtual void reset() = 0;
};
