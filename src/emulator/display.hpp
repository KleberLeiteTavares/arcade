#pragma once

#include "emulator/devices/displaybuffer.hpp"
#include <SDL2/SDL.h>
#include <cstdint>
#include <vector>

class Display
{
private:
    DisplayBuffer* framebuffer;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

public:
    explicit Display(
        DisplayBuffer* framebuffer,
        SDL_Renderer* renderer
    ) : framebuffer(framebuffer),
        renderer(renderer),
        texture(SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGB888,
            SDL_TEXTUREACCESS_STREAMING,
            framebuffer->width(),
            framebuffer->height()
        ))
    {
    }

    void present();
    void reset();
};
