#include "emulator/display.hpp"
#include <SDL2/SDL.h>
#include <cstdint>
#include <vector>
#include <cstring>

void Display::reset()
{
    framebuffer->reset();
}

void Display::present()
{
    SDL_UpdateTexture(
        texture,
        nullptr,
        framebuffer->framebuffer(),
        framebuffer->width() * sizeof(uint32_t)
    );

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}
