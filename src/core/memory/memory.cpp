#include "core/memory/memory.hpp"

#include <optional>
#include <cstdint>
#include <vector>
#include <memory>

// TODO: validate sections
Memory::Memory(
    uint32_t size,
    std::vector<MemorySection> sections
) : data(size, 0),
    sections(std::move(sections))
{}

bool Memory::belongsTo(uint32_t address, MemorySection section, uint32_t bytesRequired)
{
    if (address < section.base)
        return false;

    uint32_t offset = address - section.base;
    return offset < section.size &&
           bytesRequired <= section.size - offset;
}

std::optional<MemoryView> Memory::getView(uint32_t address, uint32_t bytesRequired)
{
    for(auto& sec : sections)
    {
        if(belongsTo(address, sec, bytesRequired))
            return MemoryView(address, sec.machinePermissions, sec.userPermissions);
    }

    return std::nullopt;
}

uint16_t Memory::make16(uint32_t address)
{
    return static_cast<uint16_t>(data[address]) |
        static_cast<uint16_t>(data[address + 1]) << 8;
}

uint32_t Memory::make32(uint32_t address)
{
    return static_cast<uint32_t>(data[address]) |
        (static_cast<uint32_t>(data[address + 1]) << 8) |
        (static_cast<uint32_t>(data[address + 2]) << 16) |
        (static_cast<uint32_t>(data[address + 3]) << 24);
}

MemoryReadResult<uint8_t> Memory::read8(MemoryView view)
{
    return {
        MemoryAccessResult::OK,
        data[view.address]
    };
}

MemoryReadResult<uint16_t> Memory::read16(MemoryView view)
{
    return {
        MemoryAccessResult::OK,
        make16(view.address)
    };
}

MemoryReadResult<uint32_t> Memory::read32(MemoryView view)
{
    return {
        MemoryAccessResult::OK,
        make32(view.address)
    };
}

MemoryAccessResult Memory::write8(MemoryView view, uint8_t value)
{
    data[view.address] = value;
    return MemoryAccessResult::OK;
}

MemoryAccessResult Memory::write16(MemoryView view, uint16_t value)
{
    data[view.address]      = value;
    data[view.address]      = value & 0xFF;
    data[view.address + 1]  = (value >> 8) & 0xFF;
    return MemoryAccessResult::OK;
}

MemoryAccessResult Memory::write32(MemoryView view, uint32_t value)
{
    data[view.address]     = value & 0xFF;
    data[view.address + 1] = (value >> 8) & 0xFF;
    data[view.address + 2] = (value >> 16) & 0xFF;
    data[view.address + 3] = (value >> 24) & 0xFF;
    return MemoryAccessResult::OK;
}

MemorySection& Memory::section(MemorySectionId id)
{
    for(auto& sec : sections)
    {
        if(sec.id == id)
            return sec;
    }

    throw std::runtime_error("Invalid section id.");
}

uint32_t* Memory::ptr32(uint32_t address)
{
    return reinterpret_cast<uint32_t*>(data.data() + address);
}
