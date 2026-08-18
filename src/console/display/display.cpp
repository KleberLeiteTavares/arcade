#include "console/display/display.hpp"

#include <SDL2/SDL.h>

#include "console/memory/memory.hpp"

#include <cstdint>
#include <vector>
#include <cstring>

Display::Display(
    DisplayStats stats,
    Memory* memory,
    MemorySection framebufferMemorySection,
    SDL_Renderer* renderer
) : m_stats(stats),
    memory(memory),
    renderer(renderer),
    framebufferMemorySection(framebufferMemorySection),
    texture(SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGB888,
        SDL_TEXTUREACCESS_STREAMING,
        stats.width(),
        stats.height()
    ))
{}

void Display::present()
{
    SDL_UpdateTexture(
        texture,
        nullptr,
        memory->ptr32(framebufferMemorySection.base),
        m_stats.width() * sizeof(uint32_t)
    );

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}

DisplayStats Display::stats()
{
    return m_stats;
}
