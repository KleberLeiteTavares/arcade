#include "core/console.hpp"

#include <config.hpp>
#include <integration/environment.hpp>

#include <iostream>
#include <memory>

#include "core/cpu/cpu.hpp"
#include "core/display/display.hpp"
#include "core/memory/memory.hpp"

Console::Console(
    std::unique_ptr<Display> display,
    std::unique_ptr<CPU> cpu,
    std::unique_ptr<Memory> memory,
    std::unique_ptr<Environment> environment
) : display(std::move(display)),
    cpu(std::move(cpu)),
    memory(std::move(memory)),
    environment(std::move(environment))
{}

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
