#pragma once

#include <optional>
#include <cstdint>
#include <vector>
#include <memory>

enum class MemoryAccessResult
{
    OK,
    ACCESS_FAULT,
    MISALIGNED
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
    INPUT,
    FRAMEBUFFER,
    RAM,
    ROM,
    INPUT_DEVICE
};

struct MemoryPermissions
{
    bool read;
    bool write;
    bool execute;
};

struct MemorySection
{
    uint32_t base;
    uint32_t size;

    MemorySectionId id;

    MemoryPermissions machinePermissions;
    MemoryPermissions userPermissions;
};

struct MemoryView
{
private:
    friend class Memory;

    MemoryView(
        uint32_t address,
        MemoryPermissions machine,
        MemoryPermissions user
    ) : address(address),
        machinePermissions(machine),
        userPermissions(user)
    {}

public:
    const uint32_t address;
    const MemoryPermissions machinePermissions;
    const MemoryPermissions userPermissions;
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

    std::optional<MemoryView> getView(uint32_t address, uint32_t bytesRequired);

    MemoryReadResult<uint8_t>  read8(MemoryView view);
    MemoryReadResult<uint16_t> read16(MemoryView view);
    MemoryReadResult<uint32_t> read32(MemoryView view);

    MemoryAccessResult write8(MemoryView view, uint8_t value);
    MemoryAccessResult write16(MemoryView view, uint16_t value);
    MemoryAccessResult write32(MemoryView view, uint32_t value);

    MemorySection& section(MemorySectionId id);

    uint32_t* ptr32(uint32_t address);

    void dump();
};
