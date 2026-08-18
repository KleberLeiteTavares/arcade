#include "console/bootstrap/bootstrap.hpp"

#include <SDL2/SDL.h>

#include "console/memory/memory.hpp"
#include "console/cpu/cpu.hpp"
#include "console/cpu/cpuStats.hpp"
#include "console/display/display.hpp"
#include "console/display/displayStats.hpp"

#include <memory>
#include <cstdint>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>

void tryLoadBinary(
    const char* filename,
    MemorySection memorySection,
    Memory* memory
)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (!file)
        throw std::runtime_error("Cannot find binary file!");

    const std::streamsize size = file.tellg();

    if (size < 0 || size % sizeof(uint32_t) != 0 || size > memorySection.size)
    {
        std::cout << size << std::endl;
        throw std::runtime_error("Invalid binary file!");
    }

    file.seekg(0, std::ios::beg);

    file.read(
        reinterpret_cast<char*>(memory->ptr32(memorySection.base)),
        size
    );

    if (!file)
        throw std::runtime_error("Could not read binary");
}

Bootstrap::Bootstrap(
    DisplaySettings displaySettings,
    CPUSettings cpuSettings,
    FirmwareSettings firmwareSettings
) : displaySettings(displaySettings),
    cpuSettings(cpuSettings),
    firmwareSettings(firmwareSettings)
{}

void Bootstrap::setupMemory()
{
    uint32_t memorySize = 0x1200;
    firmwareMemorySection = { 0, 0x1200 };

    systemMemorySection = { 0, 512 };
    memorySize += 512;

    uint32_t framebufferBytesSize = displaySettings.resolutionWidth * displaySettings.resolutionHeight * 4;
    framebufferMemorySection = { memorySize, framebufferBytesSize };
    memorySize += framebufferBytesSize;

    uint32_t gameRAMSize = 5 * 1024 * 1024;
    gameRAMMemorySection = { memorySize, gameRAMSize };
    memorySize += gameRAMSize;

    uint32_t gameROMSize = 0x0800000;
    gameROMMemorySection = { memorySize, gameROMSize };
    memorySize += gameROMSize;

    std::vector<MemorySection> memorySections = {
        systemMemorySection,
        framebufferMemorySection,
        gameRAMMemorySection,
        gameROMMemorySection
    };
    memory = std::make_unique<Memory>(memorySize, memorySections);

    std::cout << "[*] Initialized memory..." << std::endl; 
}

void Bootstrap::setupDisplay()
{
    DisplayStats displayStats(
        displaySettings.frameHz,
        displaySettings.resolutionWidth,
        displaySettings.resolutionHeight
    );
    display = std::make_unique<Display>(
        displayStats,
        memory.get(),
        framebufferMemorySection,
        renderer
    );

    std::cout << "\t[*] Initialized display!" << std::endl;
}

void Bootstrap::setupFirmware()
{
    tryLoadBinary(
        firmwareSettings.firmwareFilename,
        firmwareMemorySection,
        memory.get()
    );

    std::cout << "\t[*] Loaded Firmware!" << std::endl;
}

void Bootstrap::setupROM()
{
    tryLoadBinary(
        firmwareSettings.romFilename,
        gameROMMemorySection,
        memory.get()
    );

    std::cout << "\t[*] Loaded ROM!" << std::endl;
}

void Bootstrap::setupCPU()
{
    CPUStats stats(cpuSettings.hz);
    cpu = std::make_unique<CPU>(
        stats,
        memory.get()
    );

    std::cout << "\t[*] Initialized cpu!" << std::endl;
}

Console Bootstrap::setup()
{
    // SDL Setup
    std::cout << "[-] Initializing SDL2..." << std::endl;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Arcade",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        displaySettings.screenWidth,
        displaySettings.screenHeight,
        0
    );
    if (!window)
        throw std::runtime_error(SDL_GetError());

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );
    if (!renderer)
        throw std::runtime_error(SDL_GetError());

    std::cout << "[*] SDL2 initialized!" << std::endl;


    // Console
    std::cout << "[-] Initializing Console..." << std::endl;
    setupMemory();
    setupDisplay();
    setupFirmware();
    setupROM();
    setupCPU();    
    
    Console console(
        display.get(),
        cpu.get(),
        memory.get()
    );

    std::cout << "[*] Initialized Console!" << std::endl;
    std::cout << std::endl << "[*] Boostrap completed!" << std::endl << std::endl;

    return console;
}

void Bootstrap::kill()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}
