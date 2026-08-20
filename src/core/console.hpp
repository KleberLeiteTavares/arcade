#pragma once

#include <memory>
#include <integration/environment.hpp>

#include "core/cpu/cpu.hpp"
#include "core/display/display.hpp"
#include "core/memory/memory.hpp"

class Console
{
private:
    std::unique_ptr<Memory> memory;
    std::unique_ptr<Environment> environment;
    std::unique_ptr<Display> display;
    std::unique_ptr<CPU> cpu;

    void processInstructions();

public:
    explicit Console(
        std::unique_ptr<Display> display,
        std::unique_ptr<CPU> cpu,
        std::unique_ptr<Memory> memory,
        std::unique_ptr<Environment> env
    );

    void loop();
};
