#include "console/bus/devices/ram.hpp"

#include "console/bus/busResult.hpp"

#include <cstdint>
#include <vector>
#include <cstring>

BusResult<uint8_t> RAM::read8(uint32_t offset)
{
    return {BusStatus::OK, data[offset]};
}

BusStatus RAM::write8(uint32_t offset, uint8_t value)
{
    data[offset] = value;
    return BusStatus::OK;
}

BusResult<uint16_t> RAM::read16(uint32_t offset)
{
    uint16_t value =
        static_cast<uint16_t>(data[offset]) |
        static_cast<uint16_t>(
            static_cast<uint16_t>(data[offset + 1]) << 8
        );

    return {
        BusStatus::OK,
        value
    };
}

BusStatus RAM::write16(uint32_t offset, uint16_t value)
{
    data[offset]     = value & 0xFF;
    data[offset + 1] = (value >> 8) & 0xFF;
    return BusStatus::OK;
}

BusResult<uint32_t> RAM::read32(uint32_t offset)
{    
    return {
        BusStatus::OK,
        static_cast<uint32_t>(data[offset]) |
            (static_cast<uint32_t>(data[offset + 1]) << 8) |
            (static_cast<uint32_t>(data[offset + 2]) << 16) |
            (static_cast<uint32_t>(data[offset + 3]) << 24)
    };
}

BusStatus RAM::write32(uint32_t offset, uint32_t value)
{
    data[offset]     = value & 0xFF;
    data[offset + 1] = (value >> 8) & 0xFF;
    data[offset + 2] = (value >> 16) & 0xFF;
    data[offset + 3] = (value >> 24) & 0xFF;
    return BusStatus::OK;
}

uint64_t RAM::size()
{
    return data.size() * sizeof(uint8_t);
}

void RAM::reset()
{
    std::fill(data.begin(), data.end(), 0);
}
