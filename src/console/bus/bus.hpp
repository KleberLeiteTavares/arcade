#pragma once

#include "console/bus/busResult.hpp"
#include "console/bus/device.hpp"

#include <cstdint>
#include <vector>

struct DeviceMapping
{
    uint32_t base;
    uint32_t size;
    Device* device;
};

class Bus
{
private:

    std::vector<DeviceMapping> devices;

    DeviceMapping* find_device(uint32_t adress);
    
public:
    void map(uint32_t base, uint32_t size, Device* device);

    BusResult<uint8_t> read8(uint32_t address);
    BusResult<uint16_t> read16(uint32_t address);
    BusResult<uint32_t> read32(uint32_t address);

    BusStatus write8(uint32_t address, uint8_t value);
    BusStatus write16(uint32_t address, uint16_t value);
    BusStatus write32(uint32_t address, uint32_t value);
};
