#pragma once

#include <SDL2/SDL.h>

#include <integration/input/input.hpp>
#include <integration/environment/environment.hpp>

#include <cstdint>
#include <queue>

class SDLEnvironment : public Environment
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    std::queue<InputEvent> inputEventsBuffer;
    bool flaggedExit = false;

    void processKey(uint32_t scancode, bool keyDown);

public:
    SDLEnvironment();
    ~SDLEnvironment();

    void draw(uint32_t* framebuffer, std::size_t pitch) override;

    void update() override;
    bool pollInputEvent(InputEvent* event) override;
    bool shouldExit() override;
};
