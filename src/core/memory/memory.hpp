#pragma once

#include "core/cpu/privileges.hpp"

#include <optional>
#include <cstdint>
#include <vector>
#include <memory>


enum class MemoryAccessResult
{
    OK,
    ACCESS_FAULT
};


template<typename T>
struct MemoryReadResult
{
    MemoryAccessResult accessResult;
    T value;
};


enum class MemoryPermission
{
    None    = 0,
    R       = 1,
    W       = 1 << 1,
    X       = 1 << 2,
    RW      = R | W,
    RWX     = R | W | X,
    RX      = R | X
};


class Memory
{
private:
    std::vector<uint8_t> values;
    std::vector<uint8_t> permissions;

    bool internalCheckPermission(
        uint32_t address,
        std::size_t bytesRequired,
        PrivilegeMode privilegeMode,
        MemoryPermission requiredPermission
    );

    template<typename T>
    MemoryReadResult<T> makeReadResultError(MemoryAccessResult accessResult);

    template<typename T>
    MemoryReadResult<T> makeReadResult(
        uint32_t address,
        std::size_t bytesCount
    );

public:
    explicit Memory(
        std::vector<uint8_t> values,
        std::vector<uint8_t> permissions
    );

    MemoryReadResult<uint8_t>  read8(uint32_t address, PrivilegeMode privilegeMode);
    MemoryReadResult<uint16_t> read16(uint32_t address, PrivilegeMode privilegeMode);
    MemoryReadResult<uint32_t> read32(uint32_t address, PrivilegeMode privilegeMode);

    MemoryAccessResult write8(uint32_t address, uint8_t value, PrivilegeMode privilegeMode);
    MemoryAccessResult write16(uint32_t address, uint16_t value, PrivilegeMode privilegeMode);
    MemoryAccessResult write32(uint32_t address, uint32_t value, PrivilegeMode privilegeMode);

    bool checkPermission(
        uint32_t address,
        std::size_t bytesRequired,
        PrivilegeMode privilegeMode,
        MemoryPermission permission
    );

    uint32_t* ptr32(uint32_t address);
};


class MemoryBuilder
{
private:
    std::vector<uint8_t> values;
    std::vector<uint8_t> permissions;

public:
    explicit MemoryBuilder(uint32_t size);

    void writeRegionPermissions(
        uint32_t base,
        uint32_t size,
        MemoryPermission machine,
        MemoryPermission user
    );

    std::unique_ptr<Memory> build();
};
