#include "core/memory/memory.hpp"

#include <optional>
#include <cstdint>
#include <vector>
#include <memory>


MemoryBuilder::MemoryBuilder(
    uint32_t size
) : values(size),
    permissions(size)
{}

void MemoryBuilder::writeRegionPermissions(
    uint32_t base,
    uint32_t size,
    MemoryPermission machine,
    MemoryPermission user
)
{
    for(uint32_t i = base; i < base + size; i++)
    {
        permissions[i] = (
            static_cast<uint32_t>(machine) << 3
            | static_cast<uint32_t>(user)
        );
    }
}

std::unique_ptr<Memory> MemoryBuilder::build()
{
    return std::make_unique<Memory>(
        std::move(values),
        std::move(permissions)
    );
}


Memory::Memory(
    std::vector<uint8_t> values,
    std::vector<uint8_t> permissions
) : values(std::move(values)),
    permissions(std::move(permissions))
{}

bool Memory::internalCheckPermission(
    uint32_t address,
    std::size_t bytesRequired,
    PrivilegeMode privilegeMode,
    MemoryPermission requiredPermission
)
{
    uint32_t requiredPermissionMask = static_cast<uint32_t>(requiredPermission);
    if(privilegeMode == PrivilegeMode::M)
        requiredPermissionMask = requiredPermissionMask << 3;

    for(int i = 0; i < bytesRequired; i++)
    {
        uint8_t cellPermission = permissions[i];
        if((cellPermission & requiredPermissionMask) == 0)
            return false;
    }

    return true;
}

template<typename T>
MemoryReadResult<T> Memory::makeReadResultError(MemoryAccessResult accessResult)
{
    return { .accessResult = accessResult, .value = 0 };
}

template<typename T>
MemoryReadResult<T> Memory::makeReadResult(uint32_t address, std::size_t bytesCount)
{
    T value = 0;
    for(uint8_t i = 0; i < bytesCount; i++)
        value |= static_cast<T>(values[address + i]) << (8 * i);

    return { .accessResult = MemoryAccessResult::OK, .value = value };
}

MemoryReadResult<uint8_t> Memory::read8(uint32_t address, PrivilegeMode privilegeMode)
{
    if(address > values.size() - 1)
        return makeReadResultError<uint8_t>(MemoryAccessResult::ACCESS_FAULT);

    if(!internalCheckPermission(address, sizeof(uint8_t), privilegeMode, MemoryPermission::R))
        return makeReadResultError<uint8_t>(MemoryAccessResult::ACCESS_FAULT);

    return makeReadResult<uint8_t>(address, sizeof(uint8_t));
}

MemoryReadResult<uint16_t> Memory::read16(uint32_t address, PrivilegeMode privilegeMode)
{
    if(address > values.size() - 2)
        return makeReadResultError<uint16_t>(MemoryAccessResult::ACCESS_FAULT);

    if(!internalCheckPermission(address, sizeof(uint16_t), privilegeMode, MemoryPermission::R))
        return makeReadResultError<uint16_t>(MemoryAccessResult::ACCESS_FAULT);

    return makeReadResult<uint16_t>(address, sizeof(uint16_t));
}

MemoryReadResult<uint32_t> Memory::read32(uint32_t address, PrivilegeMode privilegeMode)
{
    if(address > values.size() - 4)
        return makeReadResultError<uint32_t>(MemoryAccessResult::ACCESS_FAULT);

    if(!internalCheckPermission(address, sizeof(uint32_t), privilegeMode, MemoryPermission::R))
        return makeReadResultError<uint32_t>(MemoryAccessResult::ACCESS_FAULT);

    return makeReadResult<uint32_t>(address, sizeof(uint32_t));
}

MemoryAccessResult Memory::write8(uint32_t address, uint8_t value, PrivilegeMode privilegeMode)
{
    if(address > values.size() - 1)
        return MemoryAccessResult::ACCESS_FAULT;

    if(!internalCheckPermission(address, sizeof(uint8_t), privilegeMode, MemoryPermission::W))
        return MemoryAccessResult::ACCESS_FAULT;

    values[address] = value;
    return MemoryAccessResult::OK;
}

MemoryAccessResult Memory::write16(uint32_t address, uint16_t value, PrivilegeMode privilegeMode)
{
    if(address > values.size() - 2)
        return MemoryAccessResult::ACCESS_FAULT;

    if(!internalCheckPermission(address, sizeof(uint16_t), privilegeMode, MemoryPermission::W))
        return MemoryAccessResult::ACCESS_FAULT;

    values[address]     = value & 0xFF;
    values[address + 1] = (value >> 8) & 0xFF;
    return MemoryAccessResult::OK;
}

MemoryAccessResult Memory::write32(uint32_t address, uint32_t value, PrivilegeMode privilegeMode)
{
    if(address > values.size() - 4)
        return MemoryAccessResult::ACCESS_FAULT;

    if(!internalCheckPermission(address, sizeof(uint32_t), privilegeMode, MemoryPermission::W))
        return MemoryAccessResult::ACCESS_FAULT;

    values[address]     = value & 0xFF;
    values[address + 1] = (value >> 8) & 0xFF;
    values[address + 2] = (value >> 16) & 0xFF;
    values[address + 3] = (value >> 24) & 0xFF;
    return MemoryAccessResult::OK;
}

bool Memory::checkPermission(
    uint32_t address,
    std::size_t bytesRequired,
    PrivilegeMode privilegeMode,
    MemoryPermission permission
)
{
    return internalCheckPermission(
        address,
        bytesRequired,
        privilegeMode,
        permission
    );
}

uint32_t* Memory::ptr32(uint32_t address)
{
    return reinterpret_cast<uint32_t*>(values.data() + address);
}
