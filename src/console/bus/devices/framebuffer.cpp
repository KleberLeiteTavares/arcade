#include "console/bus/devices/framebuffer.hpp"

#include "console/bus/busResult.hpp"

#include <cstdint>
#include <vector>
#include <cstring>

BusResult<uint8_t> Framebuffer::read8(uint32_t offset)
{
    return {BusStatus::ACCESS_FAULT, 0};
}

BusStatus Framebuffer::write8(uint32_t offset, uint8_t value)
{
    return BusStatus::ACCESS_FAULT;
}

BusResult<uint16_t> Framebuffer::read16(uint32_t offset)
{
    return {BusStatus::ACCESS_FAULT, 0};
}

BusStatus Framebuffer::write16(uint32_t offset, uint16_t value)
{
    return BusStatus::ACCESS_FAULT;
}

BusResult<uint32_t> Framebuffer::read32(uint32_t offset)
{
    return {BusStatus::ACCESS_FAULT, 0};
}

BusStatus Framebuffer::write32(uint32_t offset, uint32_t value)
{
    if(offset % 4 != 0)
        return BusStatus::MISSALIGNED;

    if(offset + 4 > size())
        return BusStatus::ACCESS_FAULT;

    buffer[offset / 4] = value;
    return BusStatus::OK;
}

uint32_t* Framebuffer::data()
{
    return buffer.data();
}

uint64_t Framebuffer::size()
{
    return buffer.size() * sizeof(uint32_t);
}

void Framebuffer::reset()
{
    std::fill(buffer.begin(), buffer.end(), 0);
}

uint32_t Framebuffer::width()
{
    return w;
}

uint32_t Framebuffer::height()
{
    return h;
}
