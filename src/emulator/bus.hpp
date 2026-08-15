#pragma once

#include <cstdint>
#include <vector>

enum class BusStatus : uint8_t
{
    OK,
    ACCESS_FAULT,
    MISSALIGNED
};

template<typename T>
struct BusResult
{
    BusStatus status;
    T value;
};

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

    virtual void reset() = 0;
    virtual uint64_t size() = 0;
};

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
    void map(
        uint32_t base,
        uint32_t size,
        Device* device
    );

    BusResult<uint8_t> read8(uint32_t address);
    BusResult<uint16_t> read16(uint32_t address);
    BusResult<uint32_t> read32(uint32_t address);

    BusStatus write8(uint32_t address, uint8_t value);
    BusStatus write16(uint32_t address, uint16_t value);
    BusStatus write32(uint32_t address, uint32_t value);
};
