#include "console/bootstrap/bootstrap.hpp"

#include <SDL2/SDL.h>

#include "console/bus/bus.hpp"
#include "console/bus/devices/ram.hpp"
#include "console/bus/devices/framebuffer.hpp"

#include "console/cpu/cpu.hpp"

#include "console/display/display.hpp"

#include <memory>
#include <cstdint>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>

std::vector<uint32_t> load_binary(const char* filename)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (!file)
        return {};

    const std::streamsize size = file.tellg();

    if (size < 0 || size % sizeof(uint32_t) != 0)
        return {};

    std::vector<uint32_t> code(size / sizeof(uint32_t));

    file.seekg(0, std::ios::beg);

    file.read(
        reinterpret_cast<char*>(code.data()),
        size
    );

    if (!file)
        throw std::runtime_error("Could not read binary");

    return code;
}

Bootstrap::Bootstrap(
    DisplaySettings displaySettings,
    DevicesSettings devicesSettings,
    CPUSettings cpuSettings,
    FirmwareSettings firmwareSettings
) : displaySettings(displaySettings),
    devicesSettings(devicesSettings),
    cpuSettings(cpuSettings),
    firmwareSettings(firmwareSettings)
{}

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

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    std::cout << "[*] SDL2 initialized!" << std::endl;


    // Console
    std::cout << "[-] Initializing Console..." << std::endl;

    // Display
    framebuffer = std::make_unique<Framebuffer>(
        displaySettings.resolutionWidth,
        displaySettings.resolutionHeight
    );
    display = std::make_unique<Display>(
        displaySettings.frameHz,
        framebuffer.get(),
        renderer
    );

    std::cout << "\t[*] Initialized diplay!" << std::endl;

    // Devices
    ram = std::make_unique<RAM>(devicesSettings.ramSize);
    systemRAM = std::make_unique<RAM>(devicesSettings.systemRAMSize);

    std::cout << "\t[*] Initialized devices!" << std::endl;

    // Bus
    bus = std::make_unique<Bus>();
    bus->map(0, ram->size(), ram.get());
    bus->map(ram->size(), systemRAM->size(), systemRAM.get());
    bus->map(ram->size() + systemRAM->size(), framebuffer->size(), framebuffer.get());

    std::cout << "\t[*] Initialized bus!" << std::endl;
    
    // Code
    std::vector<uint32_t> code = load_binary(firmwareSettings.filename);

    std::cout << "\t[*] Initialized code with size = " << code.size() << std::endl;

    // CPU
    cpu = std::make_unique<CPU>(
        cpuSettings.hz,
        bus.get(),
        load_binary(firmwareSettings.filename)
    );

    std::cout << "\t[*] Initialized cpu!" << std::endl;
    
    Console console(
        display.get(),
        cpu.get(),
        bus.get()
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
