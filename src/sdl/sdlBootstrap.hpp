#pragma once

#include "sdl/sdlEnvironment.hpp"

#include <memory>

namespace SDLBootstrap {
    std::unique_ptr<Environment> makeEnvironment()
    {
        return std::make_unique<SDLEnvironment>();
    }
}
