#include "core/console.hpp"

#include <config.hpp>
#include <integration/environment.hpp>

#include "core/cpu/cpu.hpp"
#include "core/cpu/interrupts/interrupts.hpp"
#include "core/display/display.hpp"
#include "core/memory/memory.hpp"

#include <memory>

// FOR DEV ONLY
#include <iostream>
void debug_cpu(CPU* cpu)
{
    for(int i = 0; i < 50; i++)
        cpu->step();

    std::cout << cpu->readState() << std::endl;    
}

void Console::processInstructions()
{
    uint32_t instructionsPerFrame = config::cpu_mhz * 10000 / config::screen_hz;
    for(int i = 0; i < instructionsPerFrame; i++)
        cpu->step();
}

void Console::loop()
{   
    while(true)
    {
        if(environment->shouldExit())
            return;

        processInstructions();
        display->present();
    }
}
