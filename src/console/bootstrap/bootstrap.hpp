#pragma once

#include <SDL2/SDL.h>

#include "console/console.hpp"
#include "console/cpu/cpu.hpp"
#include "console/memory/memory.hpp"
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

struct MemorySettings
{
    uint32_t size;
};

struct CPUSettings
{
    uint32_t hz;
};

struct FirmwareSettings
{
    const char* firmwareFilename;
    const char* romFilename;
};

class Bootstrap
{
private:
    DisplaySettings displaySettings;
    CPUSettings cpuSettings;
    FirmwareSettings firmwareSettings;

    SDL_Renderer* renderer;
    SDL_Window* window;

    MemorySection firmwareMemorySection;
    MemorySection gameROMMemorySection;
    MemorySection gameRAMMemorySection;
    MemorySection framebufferMemorySection;
    MemorySection systemMemorySection;

    std::unique_ptr<Memory> memory;
    std::unique_ptr<Display> display;
    std::unique_ptr<CPU> cpu;

    void setupMemory();
    void setupDisplay();
    void setupFirmware();
    void setupROM();
    void setupCPU();

public:
    explicit Bootstrap(
        DisplaySettings displaySettings,
        CPUSettings cpuSettings,
        FirmwareSettings firmwareSettings
    );

    Console setup();

    void kill();
};
