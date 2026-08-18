#include "console/console.hpp"

#include <SDL2/SDL.h>

#include "console/memory/memory.hpp"
#include "console/display/display.hpp"
#include "console/cpu/cpu.hpp"

Console::Console(
    Display* display,
    CPU* cpu,
    Memory* memory
) : display(display),
    cpu(cpu),
    memory(memory)
{}

void Console::processInstructions()
{
    uint32_t instructionsPerFrame = cpu->stats().hz() / display->stats().frameHz();
    for(int i = 0; i < instructionsPerFrame; i++)
        cpu->step();
}

void Console::loop()
{
    SDL_Event event;
    while(true)
    {
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
                return;
        }

        processInstructions();
        display->present();
    }
}
