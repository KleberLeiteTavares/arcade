#include "emulator/devices/displaybuffer.hpp"
#include <cstdint>
#include <vector>
#include <cstring>

BusResult<uint8_t> DisplayBuffer::read8(uint32_t offset)
{
    return {BusStatus::ACCESS_FAULT, 0};
}

BusStatus DisplayBuffer::write8(uint32_t offset, uint8_t value)
{
    return BusStatus::ACCESS_FAULT;
}

BusResult<uint16_t> DisplayBuffer::read16(uint32_t offset)
{
    return {BusStatus::ACCESS_FAULT, 0};
}

BusStatus DisplayBuffer::write16(uint32_t offset, uint16_t value)
{
    return BusStatus::ACCESS_FAULT;
}

BusResult<uint32_t> DisplayBuffer::read32(uint32_t offset)
{
    return {BusStatus::ACCESS_FAULT, 0};
}

BusStatus DisplayBuffer::write32(uint32_t offset, uint32_t value)
{
    if(offset % 4 != 0)
        return BusStatus::MISSALIGNED;

    if(offset + 4 > size())
        return BusStatus::ACCESS_FAULT;

    data[offset / 4] = value;
    return BusStatus::OK;
}

uint32_t* DisplayBuffer::framebuffer()
{
    return data.data();
}

void DisplayBuffer::reset()
{
    std::fill(data.begin(), data.end(), 0);
}

uint64_t DisplayBuffer::size()
{
    return data.size() * sizeof(uint32_t);
}

uint32_t DisplayBuffer::width()
{
    return w;
}

uint32_t DisplayBuffer::height()
{
    return h;
}
