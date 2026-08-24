#pragma once

#include <integration/environment/environment.hpp>

#include "core/memory/memory.hpp"

class Display
{
private:
    Memory& memory;
    Environment& environment;

public:
    explicit Display(
        Memory& memory,
        Environment& environment
    );

    void present();
};
