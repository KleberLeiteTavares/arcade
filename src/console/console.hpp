#pragma once

#include "console/memory/memory.hpp"
#include "console/display/display.hpp"
#include "console/cpu/cpu.hpp"

class Console
{
private:
    Display* display;
    CPU* cpu;
    Memory* memory;

    void processInstructions();

public:
    Console(
        Display* display,
        CPU* cpu,
        Memory* memory
    );

    void loop();
};
