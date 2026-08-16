#pragma once

#include "console/bus/busResult.hpp"
#include "console/bus/device.hpp"

#include <cstdint>
#include <vector>

class RAM : public Device
{
private:
    std::vector<uint8_t> data;

public:
    explicit RAM(uint32_t size)
        : data(size, 0)
    {}

    BusResult<uint8_t> read8(uint32_t offset) override;
    BusStatus write8(uint32_t offset, uint8_t value) override;

    BusResult<uint16_t> read16(uint32_t offset) override;
    BusStatus write16(uint32_t offset, uint16_t value) override;

    BusResult<uint32_t> read32(uint32_t offset) override;
    BusStatus write32(uint32_t offset, uint32_t value) override;

    uint64_t size() override;
    
    void reset() override;
};
