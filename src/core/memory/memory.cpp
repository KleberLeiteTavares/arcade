#include "core/memory/memory.hpp"

#include <iostream>
#include <cstdint>
#include <vector>
#include <memory>
#include <fstream>

Memory::Memory(
    uint32_t size,
    std::vector<MemorySection> sections
) : data(size, 0),
    sections(std::move(sections))
{
    int n = sections.size();
    for(int i = 0; i < n; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(sections[i].id == sections[j].id)
                throw std::runtime_error("Repeated id in sections!");
        }
    }
}

void Memory::dump()
{
    std::ofstream file("ram.bin", std::ios::binary);

    file.write(
        reinterpret_cast<const char*>(data.data()),
        data.size()
    );
}

bool Memory::belongsTo(uint32_t address, MemorySection section, uint32_t bytesRequired)
{
    if (address < section.base)
        return false;

    uint32_t offset = address - section.base;
    return offset < section.size &&
           bytesRequired <= section.size - offset;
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

MemoryReadResult<uint8_t> Memory::read8(uint32_t address)
{
    for(const auto& sec : sections)
    {
        if(belongsTo(address, sec, 1))
            return { MemoryAccessResult::OK, data[address] };
    }

    return { MemoryAccessResult::ACCESS_FAULT, 0 };
}

MemoryReadResult<uint16_t> Memory::read16(uint32_t address)
{
    for(const auto& sec : sections)
    {
        if(belongsTo(address, sec, 2))
            return { MemoryAccessResult::OK, make16(address) };
    }

    return { MemoryAccessResult::ACCESS_FAULT, 0 };
}

MemoryReadResult<uint32_t> Memory::read32(uint32_t address)
{
    for(const auto& sec : sections)
    {
        if(belongsTo(address, sec, 4))
            return { MemoryAccessResult::OK, make32(address) };
    }

    return { MemoryAccessResult::ACCESS_FAULT, 0 };
}

MemoryAccessResult Memory::write8(uint32_t address, uint8_t value)
{
    for(const auto& sec : sections)
    {
        if(belongsTo(address, sec, 1))
        {
            data[address] = value;
            return MemoryAccessResult::OK;
        }
    }

    return MemoryAccessResult::ACCESS_FAULT;
}

MemoryAccessResult Memory::write16(uint32_t address, uint16_t value)
{
    for(const auto& sec : sections)
    {
        if(belongsTo(address, sec, 2))
        {
            data[address]     = value & 0xFF;
            data[address + 1] = (value >> 8) & 0xFF;
            return MemoryAccessResult::OK;
        }
    }

    return MemoryAccessResult::ACCESS_FAULT;
}

MemoryAccessResult Memory::write32(uint32_t address, uint32_t value)
{
    std::cout
        << "write32 at 0x"
        << std::hex
        << address
        << " with value 0x"
        << value
        << std::dec
        << std::endl;

    for(const auto& sec : sections)
    {
        if(belongsTo(address, sec, 4))
        {
            data[address]     = value & 0xFF;
            data[address + 1] = (value >> 8) & 0xFF;
            data[address + 2] = (value >> 16) & 0xFF;
            data[address + 3] = (value >> 24) & 0xFF;
            return MemoryAccessResult::OK;
        }
    }

    return MemoryAccessResult::ACCESS_FAULT;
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
