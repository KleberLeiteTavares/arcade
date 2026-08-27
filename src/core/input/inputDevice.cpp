#include "core/input/inputDevice.hpp"

#include "core/cpu/privileges.hpp"
#include "core/memory/memory.hpp"

#include <integration/input/input.hpp>
#include <consts/memory.hpp>

#include <cstdint>
#include <exception>
#include <iostream>

uint8_t InputDevice::encode(const InputEvent& event)
{
    uint8_t pressed = event.type == InputType::PRESSED ? 1 : 0;
    return (pressed << 7) | (1 << event.keyId);
}

void InputDevice::push(const InputEvent& event)
{
    MemoryReadResult<uint32_t> headTailResult = memory.read32(
        Config::Memory::INPUT_DEVICE_END - 8,
        PrivilegeMode::M
    );
    uint16_t head = headTailResult.value & 0xFFFF;
    uint16_t tail = headTailResult.value >> 16;

    uint16_t capacity = Config::Memory::INPUT_DEVICE_SIZE - 8;
    uint16_t expectedTail = tail + 1;
    if (expectedTail >= capacity)
        expectedTail = 0;

    MemoryReadResult<uint32_t> countResult = memory.read32(
        Config::Memory::INPUT_DEVICE_END - 4,
        PrivilegeMode::M
    );
    uint16_t count = countResult.value & 0xFFFF;

    memory.write8(
        Config::Memory::INPUT_DEVICE_START + tail,
        encode(event),
        PrivilegeMode::M
    );
    
    tail = expectedTail;
    count++;
    
    memory.write32(
        Config::Memory::INPUT_DEVICE_END - 8,
        head | (static_cast<uint32_t>(tail) << 16),
        PrivilegeMode::M
    );
    memory.write16(
        Config::Memory::INPUT_DEVICE_END - 4,
        count,
        PrivilegeMode::M
    );
}
