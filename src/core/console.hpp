#pragma once

#include <integration/environment/environment.hpp>

#include "core/cpu/cpu.hpp"
#include "core/input/inputDevice.hpp"
#include "core/display/display.hpp"
#include "core/memory/memory.hpp"

#include <memory>

class Console
{
private:
    std::unique_ptr<Memory> memory;
    std::unique_ptr<Environment> environment;
    std::unique_ptr<Display> display;
    std::unique_ptr<Decoder> decoder;
    std::unique_ptr<InputDevice> input;
    std::unique_ptr<CPU> cpu;

    void processInputs();
    void processInstructions();
    void processVblank();

public:
    explicit Console(
        std::unique_ptr<Display> display,
        std::unique_ptr<Decoder> decoder,
        std::unique_ptr<CPU> cpu,
        std::unique_ptr<Memory> memory,
        std::unique_ptr<InputDevice> input,
        std::unique_ptr<Environment> env
    ) : memory(std::move(memory)),
        environment(std::move(env)),
        display(std::move(display)),
        decoder(std::move(decoder)),
        input(std::move(input)),
        cpu(std::move(cpu))
    {}

    void setup();
    void loop();
};
