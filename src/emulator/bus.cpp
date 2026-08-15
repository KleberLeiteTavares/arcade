#include "emulator/bus.hpp"
#include <cstdint>
#include <vector>
#include <stdexcept>

void Bus::map(uint32_t base, uint32_t size, Device* device)
{
    if(device == nullptr || size == 0)
        throw std::invalid_argument("Invalid device mapping");

    uint64_t end = static_cast<uint64_t>(base) + size;

    if(end > UINT32_MAX + 1ull)
        throw std::out_of_range("Device mapping exceeds address space");

    for(const auto& mapping : devices)
    {
        uint64_t other_begin = mapping.base;
        uint64_t other_end = static_cast<uint64_t>(mapping.base) + mapping.size;

        if(base < other_end && other_begin < end)
            throw std::runtime_error("Device address range conflict");
    }

    devices.push_back({
        base,
        size,
        device
    });
}

DeviceMapping* Bus::find_device(uint32_t address)
{
    for(DeviceMapping& mapping : devices)
    {
        if(address >= mapping.base &&
           address - mapping.base < mapping.size)
        {
            return &mapping;
        }
    }

    return nullptr;
}

BusResult<uint8_t> Bus::read8(uint32_t address)
{
    DeviceMapping* mapping = find_device(address);

    if(mapping == nullptr)
        return {BusStatus::ACCESS_FAULT, 0};

    uint32_t offset = address - mapping->base;

    if(offset > mapping->size - 1)
        return {BusStatus::ACCESS_FAULT, 0};

    return mapping->device->read8(offset);
}

BusResult<uint16_t> Bus::read16(uint32_t address)
{
    DeviceMapping* mapping = find_device(address);

    if(mapping == nullptr)
        return {BusStatus::ACCESS_FAULT, 0};

    uint32_t offset = address - mapping->base;

    if(offset > mapping->size - 2)
        return {BusStatus::ACCESS_FAULT, 0};

    return mapping->device->read16(offset);
}

BusResult<uint32_t> Bus::read32(uint32_t address)
{
    DeviceMapping* mapping = find_device(address);

    if(mapping == nullptr)
        return {BusStatus::ACCESS_FAULT, 0};

    uint32_t offset = address - mapping->base;

    if(offset > mapping->size - 4)
        return {BusStatus::ACCESS_FAULT, 0};

    return mapping->device->read32(offset);
}

BusStatus Bus::write8(uint32_t address, uint8_t value)
{
    DeviceMapping* mapping = find_device(address);

    if(mapping == nullptr)
        return BusStatus::ACCESS_FAULT;

    uint32_t offset = address - mapping->base;

    if(offset > mapping->size - 1)
        return BusStatus::ACCESS_FAULT;

    return mapping->device->write8(offset, value);
}

BusStatus Bus::write16(uint32_t address, uint16_t value)
{
    DeviceMapping* mapping = find_device(address);

    if(mapping == nullptr)
        return BusStatus::ACCESS_FAULT;

    uint32_t offset = address - mapping->base;

    if(offset > mapping->size - 2)
        return BusStatus::ACCESS_FAULT;

    return mapping->device->write16(offset, value);
}

BusStatus Bus::write32(uint32_t address, uint32_t value)
{
    DeviceMapping* mapping = find_device(address);

    if(mapping == nullptr)
        return BusStatus::ACCESS_FAULT;

    uint32_t offset = address - mapping->base;

    if(offset > mapping->size - 4)
        return BusStatus::ACCESS_FAULT;

    return mapping->device->write32(offset, value);
}
