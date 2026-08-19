#include "bootstrap/bootstrap.hpp"

#include <config.hpp>
#include <sdl/sdlBootstrap.hpp>
#include <integration/environment.hpp>

#include <core/cpu/cpu.hpp>
#include <core/display/display.hpp>
#include <core/memory/memory.hpp>
#include <core/console.hpp>

#include <cstdint>
#include <memory>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>

void tryLoadBinary(
    const char* filename,
    MemorySection& memorySection,
    Memory& memory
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
        reinterpret_cast<char*>(memory.ptr32(memorySection.base)),
        size
    );

    if (!file)
        throw std::runtime_error("Could not read binary");
}

std::unique_ptr<Memory> setupMemory()
{
    MemorySection firmwareMemorySection = { 0, config::firmware_size, MemorySectionId::FIRMWARE };
    uint32_t memorySize = config::firmware_size;

    MemorySection systemMemorySection = { 0, config::system_size, MemorySectionId::SYSTEM };
    memorySize += config::system_size;

    MemorySection framebufferMemorySection = { memorySize, config::fb_size, MemorySectionId::FRAMEBUFFER };
    memorySize += config::fb_size;

    MemorySection ramMemorySection = { memorySize, config::ram_size, MemorySectionId::RAM };
    memorySize += config::ram_size;

    MemorySection romMemorySection = { memorySize, config::rom_size, MemorySectionId::ROM };
    memorySize += config::rom_size;

    std::vector<MemorySection> memorySections = {
        firmwareMemorySection,
        systemMemorySection,
        framebufferMemorySection,
        ramMemorySection,
        romMemorySection
    };

    auto memory = std::make_unique<Memory>(
        memorySize,
        std::move(memorySections)
    );

    std::cout << "[*] Initialized memory..." << std::endl;

    return memory;
}

std::unique_ptr<Display> setupDisplay(
    Memory& memory,
    Environment& environment
)
{
    auto display = std::make_unique<Display>(
        memory,
        memory.section(MemorySectionId::FRAMEBUFFER),
        environment
    );

    std::cout << "\t[*] Initialized display!" << std::endl;

    return display;
}

void setupFirmware(Memory& memory)
{
    std::cout << "\t[-] Loading Firmware at: \"" << config::firmware_path << "\"" << std::endl;

    tryLoadBinary(
        config::firmware_path,
        memory.section(MemorySectionId::FIRMWARE),
        memory
    );

    std::cout << "\t[*] Loaded Firmware!" << std::endl;
}

void setupROM(Memory& memory)
{
    std::cout << "\t[-] Loading ROM at: \"" << config::rom_path << "\"" << std::endl;

    tryLoadBinary(
        config::rom_path,
        memory.section(MemorySectionId::ROM),
        memory
    );

    std::cout << "\t[*] Loaded ROM!" << std::endl;
}

std::unique_ptr<CPU> setupCPU(Memory& memory)
{
    auto cpu = std::make_unique<CPU>(memory);

    std::cout << "\t[*] Initialized cpu!" << std::endl;

    return cpu;
}

Console Bootstrap::makeConsole()
{
    std::cout << "[-] Initializing SDL2..." << std::endl;

    auto env = SDLBootstrap::makeEnvironment();

    std::cout << "[*] SDL2 initialized!" << std::endl;

    std::cout << "[-] Initializing Console..." << std::endl;

    auto memory = setupMemory();

    auto display = setupDisplay(
        *memory,
        *env
    );

    setupFirmware(*memory);
    setupROM(*memory);

    auto cpu = setupCPU(*memory);

    Console console(
        std::move(display),
        std::move(cpu),
        std::move(memory),
        std::move(env)
    );

    std::cout << "[*] Initialized Console!" << std::endl;
    std::cout << "[*] Bootstrap completed!" << std::endl << std::endl;

    return console;
}
