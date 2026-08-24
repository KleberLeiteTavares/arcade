#include "sdl/environment/environment.hpp"

#include <SDL2/SDL.h>

#include <integration/input/input.hpp>
#include <integration/environment/environment.hpp>
#include <consts/screen.hpp>
#include <consts/gamepad.hpp>
#include <consts/framebuffer.hpp>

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
        Config::Screen::SCREEN_WIDTH,
        Config::Screen::SCREEN_HEIGHT,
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
        Config::Framebuffer::FRAMEBUFFER_WIDTH,
        Config::Framebuffer::FRAMEBUFFER_HEIGHT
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

void SDLEnvironment::processKey(uint32_t scancode, bool keyDown)
{
    InputType inputType = keyDown ? InputType::PRESSED : InputType::RELEASED;

    switch (scancode)
    {
        case SDL_SCANCODE_W:
            inputEventsBuffer.push({
                Config::Gamepad::GAMEPAD_UP,
                inputType
            });
            break;

        case SDL_SCANCODE_S:
            inputEventsBuffer.push({
                Config::Gamepad::GAMEPAD_DOWN,
                inputType
            });
            break;

        case SDL_SCANCODE_A:
            inputEventsBuffer.push({
                Config::Gamepad::GAMEPAD_LEFT,
                inputType
            });
            break;

        case SDL_SCANCODE_D:
            inputEventsBuffer.push({
                Config::Gamepad::GAMEPAD_RIGHT,
                inputType
            });
            break;

        case SDL_SCANCODE_I:
            inputEventsBuffer.push({
                Config::Gamepad::GAMEPAD_A,
                inputType
            });
            break;

        case SDL_SCANCODE_O:
            inputEventsBuffer.push({
                Config::Gamepad::GAMEPAD_B,
                inputType
            });
            break;

        default:
            break;
    }
}

void SDLEnvironment::update()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            flaggedExit = true;
            continue;
        }

        if (event.type == SDL_KEYDOWN)
        {
            if (event.key.repeat)
                continue;

            processKey(event.key.keysym.scancode, true);
        }
        else if (event.type == SDL_KEYUP)
        {
            processKey(event.key.keysym.scancode, false);
        }
    }
}

bool SDLEnvironment::pollInputEvent(InputEvent* event)
{
    if(!inputEventsBuffer.empty())
    {
        InputEvent ev = inputEventsBuffer.front();
        inputEventsBuffer.pop();

        event->keyId = ev.keyId;
        event->type = ev.type;

        return true;
    }

    return false;
}

bool SDLEnvironment::shouldExit()
{
    return flaggedExit;
}
