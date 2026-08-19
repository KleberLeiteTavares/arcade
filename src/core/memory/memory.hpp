#pragma once

#include <cstdint>
#include <vector>
#include <memory>

enum class MemoryAccessResult
{
    OK,
    ACCESS_FAULT,
    MISS_ALIGNED
};

template<typename T>
struct MemoryReadResult
{
    MemoryAccessResult accessResult;
    T value;
};

enum class MemorySectionId : std::size_t
{
    FIRMWARE,
    SYSTEM,
    FRAMEBUFFER,
    RAM,
    ROM
};

struct MemorySection
{
    uint32_t base;
    uint32_t size;

    MemorySectionId id;
};

class Memory
{
private:
    std::vector<uint8_t> data;
    std::vector<MemorySection> sections;

    bool belongsTo(
        uint32_t address,
        MemorySection section,
        uint32_t bytesRequired
    );

    uint16_t make16(uint32_t address);
    uint32_t make32(uint32_t address);

public:
    explicit Memory(
        uint32_t size,
        std::vector<MemorySection> sections
    );

    MemoryReadResult<uint8_t>  read8(uint32_t address);
    MemoryReadResult<uint16_t> read16(uint32_t address);
    MemoryReadResult<uint32_t> read32(uint32_t address);

    MemoryAccessResult write8(uint32_t address, uint8_t value);
    MemoryAccessResult write16(uint32_t address, uint16_t value);
    MemoryAccessResult write32(uint32_t address, uint32_t value);

    MemorySection& section(MemorySectionId id);

    uint32_t* ptr32(uint32_t address);

    void dump();
};
