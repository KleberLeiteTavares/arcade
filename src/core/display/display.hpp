#pragma once

#include <integration/environment.hpp>

#include "core/memory/memory.hpp"

class Display
{
private:
    Memory& memory;
    MemorySection& framebufferMemorySection;
    Environment& environment;

public:
    explicit Display(
        Memory& memory,
        MemorySection& framebufferMemorySection,
        Environment& environment
    );

    void present();
};
