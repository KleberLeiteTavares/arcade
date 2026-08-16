#pragma once

#include <SDL2/SDL.h>

#include "console/console.hpp"
#include "console/bus/bus.hpp"
#include "console/bus/devices/ram.hpp"
#include "console/bus/devices/framebuffer.hpp"
#include "console/cpu/cpu.hpp"
#include "console/display/display.hpp"

#include <cstdint>
#include <memory>

struct DisplaySettings
{
    uint32_t resolutionWidth;
    uint32_t resolutionHeight;
    uint32_t frameHz;
    
    uint32_t screenWidth;
    uint32_t screenHeight;
};

struct DevicesSettings
{
    uint32_t ramSize;
    uint32_t systemRAMSize;
};

struct CPUSettings
{
    uint32_t hz;
};

struct FirmwareSettings
{
    const char* filename;
};

class Bootstrap
{
private:
    DisplaySettings displaySettings;
    DevicesSettings devicesSettings;
    CPUSettings cpuSettings;
    FirmwareSettings firmwareSettings;

    SDL_Renderer* renderer;
    SDL_Window* window;

    std::unique_ptr<Framebuffer> framebuffer;
    std::unique_ptr<Display> display;
    std::unique_ptr<RAM> ram;
    std::unique_ptr<RAM> systemRAM;
    std::unique_ptr<Bus> bus;
    std::unique_ptr<CPU> cpu;

public:
    Bootstrap(
        DisplaySettings displaySettings,
        DevicesSettings devicesSettings,
        CPUSettings cpuSettings,
        FirmwareSettings firmwareSettings
    );

    Console setup();
    void kill();
};
