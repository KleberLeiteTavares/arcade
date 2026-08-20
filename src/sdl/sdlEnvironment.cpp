#include "sdlEnvironment.hpp"

#include <SDL2/SDL.h>

#include <integration/environment.hpp>
#include <config.hpp>

#include <iostream>
#include <cstdint>
#include <stdexcept>

SDLEnvironment::SDLEnvironment()
{
    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Arcade",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        config::screen_width,
        config::screen_height,
        0
    );
    if (!window)
        throw std::runtime_error(SDL_GetError());

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );
    if (!renderer)
        throw std::runtime_error(SDL_GetError());

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGB888,
        SDL_TEXTUREACCESS_STREAMING,
        config::fb_width,
        config::fb_height
    );
    if (!texture)
        throw std::runtime_error(SDL_GetError());
}

SDLEnvironment::~SDLEnvironment()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void SDLEnvironment::draw(uint32_t* framebuffer, std::size_t pitch)
{
    SDL_UpdateTexture(
        texture,
        nullptr,
        framebuffer,
        pitch
    );

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}

bool SDLEnvironment::shouldExit()
{
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
        if(event.type == SDL_QUIT)
            return true;
    }
    
    return false;
}
