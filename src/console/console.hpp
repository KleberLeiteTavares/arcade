#pragma once

#include "console/bus/bus.hpp"
#include "console/display/display.hpp"
#include "console/cpu/cpu.hpp"

class Console
{
private:
    Display* display;
    CPU* cpu;
    Bus* bus;

    void tick();
    void kill();
    
public:
    Console(Display* display, CPU* cpu, Bus* bus);

    void loop();
};
