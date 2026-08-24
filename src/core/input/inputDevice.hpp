#pragma once

#include "core/memory/memory.hpp"

#include <integration/input/input.hpp>

#include <cstdint>

class InputDevice {
private:
    Memory& memory;

    static uint8_t encode(const InputEvent& event);

public:
    explicit InputDevice(Memory& memory)
      : memory(memory)
    {}

    void setup();
    void push(const InputEvent& event);
};
