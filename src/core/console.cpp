#include "core/console.hpp"

#include <consts/cpu.hpp>
#include <integration/environment/environment.hpp>

#include "core/cpu/cpu.hpp"
#include "core/input/inputDevice.hpp"
#include "core/cpu/interrupts/interrupts.hpp"
#include "core/display/display.hpp"
#include "core/memory/memory.hpp"

void Console::setup()
{
    input->setup();
}

void Console::processInputs()
{
    bool atLeastOneInput = false;
    InputEvent event;
    while(environment->pollInputEvent(&event))
    {
        input->push(event);
        atLeastOneInput = true;
    }
    if(atLeastOneInput)
        cpu->raiseInterrupt(Interrupt::INPUT.mask);
}

void Console::processInstructions()
{
    for(int i = 0; i < Config::CPU::INSTRUCTIONS_PER_FRAME; i++)
        cpu->step();
}

void Console::processVblank()
{
    cpu->raiseInterrupt(Interrupt::VBLANK.mask);
    display->present();
}

void Console::loop()
{   
    while(true)
    {
        environment->update();

        if(environment->shouldExit())
            return;

        processInputs();
        processInstructions();
        processVblank();
    }
}
