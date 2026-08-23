#include "core/input/inputDevice.hpp"

#include "core/memory/memory.hpp"

#include <integration/input.hpp>
#include <config.hpp>

#include <cstdint>
#include <exception>
#include <iostream>

void InputDevice::setup()
{
    auto headTail = memory.getView(config::INPUT_DEVICE_END - 8, 4);
    if(!headTail)
        throw std::runtime_error("Cannot see MMIO Input Device head/tail.");
    memory.write32(*headTail, 0);
    
    auto count = memory.getView(config::INPUT_DEVICE_END - 4, 4);
    if(!count)
        throw std::runtime_error("Cannot see MMIO Input Device count.");
    memory.write32(*count, 0);
}

uint8_t InputDevice::encode(const InputEvent& event)
{
    uint8_t pressed = event.type == InputType::PRESSED ? 1 : 0;
    return (pressed << 7) | (1 << event.keyId);
}

void InputDevice::push(const InputEvent& event)
{
    std::cout
        << "Pushing key=" << event.keyId
        << " type=" << static_cast<uint32_t>(event.type)
        << " encoded=0x"
        << std::hex
        << static_cast<uint32_t>(encode(event))
        << std::dec
        << '\n';

    // TODO: Make this #@!#$@# better
    auto viewHeadTail = memory.getView(config::INPUT_DEVICE_END - 8, 4);
    MemoryReadResult<uint32_t> resultHeadTail = memory.read32(*viewHeadTail);
    if(resultHeadTail.accessResult != MemoryAccessResult::OK)
        throw std::runtime_error("Something blocked memory.read32(meta)!");
    uint32_t dataHeadTail = resultHeadTail.value;
    uint16_t head = dataHeadTail & 0xFFFF;
    uint16_t tail = dataHeadTail >> 16;

    const uint16_t capacity = config::input_device_size - 8;
    uint16_t expectedTail = tail + 1;
    if (expectedTail >= capacity)
        expectedTail = 0;

    auto viewCount = memory.getView(config::INPUT_DEVICE_END - 4, 4);
    MemoryReadResult<uint32_t> resultCount = memory.read32(*viewCount);
    if(resultCount.accessResult != MemoryAccessResult::OK)
        throw std::runtime_error("Something blocked memory.read32(meta + 4)!");
    uint32_t dataCount = resultCount.value;
    uint16_t count = dataCount & 0xFFFF;

    auto inputDeviceView = memory.getView(config::INPUT_DEVICE_START + tail, 1);
    MemoryAccessResult inputDeviceWriteResult = memory.write8(*inputDeviceView, encode(event)); 
    if(inputDeviceWriteResult != MemoryAccessResult::OK)
        throw std::runtime_error("Something blocked memory.write8(queue, encode(event)).");

    tail = expectedTail;
    count++;
    memory.write32(*viewHeadTail, head | (static_cast<uint32_t>(tail) << 16));
    memory.write16(*viewCount, count);

    std::cout << "Count: " << count << std::endl;
}
