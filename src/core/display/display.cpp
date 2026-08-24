#include "core/display/display.hpp"

#include <consts/framebuffer.hpp>
#include <consts/memory.hpp>
#include <integration/environment/environment.hpp>

#include "core/memory/memory.hpp"

#include <iostream>
#include <cstdint>

Display::Display(
    Memory& memory,
    Environment& environment
) : memory(memory),
    environment(environment)
{}

void Display::present()
{
    environment.draw(
        memory.ptr32(Config::Memory::FRAMEBUFFER_START),
        Config::Framebuffer::FRAMEBUFFER_PITCH
    );
}
