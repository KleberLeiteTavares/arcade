#pragma once

#include "core/memory/memory.hpp"

#include <integration/input.hpp>

#include <cstdint>

class InputDevice {
private:
    MemorySection& mmioSection;
    Memory& memory;

    static uint8_t encode(const InputEvent& event);

public:
    explicit InputDevice(
        MemorySection& mmioSection,
        Memory& memory
    ) : mmioSection(mmioSection),
        memory(memory)
    {}

    void setup();
    void push(const InputEvent& event);
};
