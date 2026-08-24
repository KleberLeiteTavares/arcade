#pragma once

#include "sdl/environment/environment.hpp"

#include <memory>

namespace SDLBootstrap
{
    std::unique_ptr<Environment> makeEnvironment()
    {
        return std::make_unique<SDLEnvironment>();
    }
}
