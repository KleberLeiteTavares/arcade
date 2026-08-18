#pragma once

#include <SDL2/SDL.h>

#include "console/display/displayStats.hpp"
#include "console/memory/memory.hpp"

#include <cstdint>
#include <vector>

class Display
{
private:
    DisplayStats m_stats;
    Memory* memory;
    MemorySection framebufferMemorySection;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

public:
    explicit Display(
        DisplayStats stats,
        Memory* memory,
        MemorySection framebufferMemorySection,
        SDL_Renderer* renderer
    );

    void present();

    DisplayStats stats();
};
