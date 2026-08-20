#include "core/display/display.hpp"

#include <config.hpp>

#include "core/memory/memory.hpp"

#include <iostream>
#include <cstdint>

Display::Display(
    Memory& memory,
    MemorySection& framebufferMemorySection,
    Environment& environment
) : memory(memory),
    framebufferMemorySection(framebufferMemorySection),
    environment(environment)
{}

void Display::present()
{
    environment.draw(
        memory.ptr32(framebufferMemorySection.base),
        config::fb_pitch
    );
}
