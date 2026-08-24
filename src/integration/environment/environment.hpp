#pragma once

#include "integration/input/input.hpp"

#include <cstdint>

class Environment
{
public:
    virtual ~Environment() = default;

    virtual void draw(uint32_t* framebuffer, std::size_t size) = 0;
    
    virtual void update() = 0;
    virtual bool pollInputEvent(InputEvent* event) = 0;
    virtual bool shouldExit() = 0;
};
