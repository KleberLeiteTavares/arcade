#pragma once

#include <SDL2/SDL.h>

#include "console/bus/devices/framebuffer.hpp"

#include <cstdint>
#include <vector>

class Display
{
private:
    Framebuffer* framebuffer;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    uint32_t m_frameHz;

public:
    explicit Display(
        uint32_t frameHz,
        Framebuffer* framebuffer,
        SDL_Renderer* renderer
    ) : m_frameHz(frameHz),
        framebuffer(framebuffer),
        renderer(renderer),
        texture(SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGB888,
            SDL_TEXTUREACCESS_STREAMING,
            framebuffer->width(),
            framebuffer->height()
        ))
    {}

    void present();

    void reset();

    uint32_t frameHz();
    uint32_t width();
    uint32_t height();
};
