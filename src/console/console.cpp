#include "console/console.hpp"

#include <SDL2/SDL.h>

#include "console/bus/bus.hpp"
#include "console/display/display.hpp"
#include "console/cpu/cpu.hpp"

Console::Console(Display* display, CPU* cpu, Bus* bus)
    : display(display),
      cpu(cpu),
      bus(bus)
{}

void Console::tick()
{
    uint32_t instructionsPerFrame = cpu->hz() / display->frameHz();
    for(int i = 0; i < instructionsPerFrame; i++)
        cpu->step();

    display->present();
}

void Console::loop()
{
    // TODO: move it to input system
    SDL_Event event;
    while(true)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                return;
        }
        
        tick();
    }
}
