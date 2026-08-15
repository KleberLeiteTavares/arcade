#pragma once

#include "emulator/bus.hpp"
#include <cstdint>
#include <vector>

class DisplayBuffer : public Device
{
private:
    std::vector<uint32_t> data;
    uint32_t w;
    uint32_t h;

public:
    explicit DisplayBuffer(uint32_t width, uint32_t height)
        : data(width * height, 0),
            w(width),
            h(height)
    {}

    BusResult<uint8_t> read8(uint32_t offset) override;
    BusStatus write8(uint32_t offset, uint8_t value) override;

    BusResult<uint16_t> read16(uint32_t offset) override;
    BusStatus write16(uint32_t offset, uint16_t value) override;

    BusResult<uint32_t> read32(uint32_t offset) override;
    BusStatus write32(uint32_t offset, uint32_t value) override;

    uint32_t* framebuffer();

    void reset() override;
    uint64_t size() override;

    uint32_t width();
    uint32_t height();
};
