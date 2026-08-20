#pragma once

#include <SDL2/SDL.h>

#include <integration/environment.hpp>

#include <cstdint>

class SDLEnvironment : public Environment
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

public:
    explicit SDLEnvironment();
    ~SDLEnvironment();

    void draw(uint32_t* framebuffer, std::size_t pitch) override;
    bool shouldExit() override;
};
