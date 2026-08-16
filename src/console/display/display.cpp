#include "console/display/display.hpp"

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
        framebuffer->data(),
        framebuffer->width() * sizeof(uint32_t)
    );

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}

uint32_t Display::frameHz()
{
    return m_frameHz;
}

uint32_t Display::width()
{
    return framebuffer->width();
}

uint32_t Display::height()
{
    return framebuffer->height();
}
