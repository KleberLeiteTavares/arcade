#include "bootstrap/bootstrap.hpp"

#include <consts/cpu.hpp>
#include <consts/framebuffer.hpp>
#include <consts/screen.hpp>
#include <consts/memory.hpp>
#include <consts/source.hpp>

#include <integration/environment/environment.hpp>

#include <sdl/bootstrap/bootstrap.hpp>

#include <core/cpu/cpu.hpp>
#include <core/cpu/state.hpp>
#include <core/cpu/decoding/decoder.hpp>
#include <core/cpu/decoding/executor.hpp>
#include <core/cpu/RV32I/exec_auipc.hpp>
#include <core/cpu/RV32I/exec_b.hpp>
#include <core/cpu/RV32I/exec_i.hpp>
#include <core/cpu/RV32I/exec_j.hpp>
#include <core/cpu/RV32I/exec_jalr.hpp>
#include <core/cpu/RV32I/exec_l.hpp>
#include <core/cpu/RV32I/exec_r.hpp>
#include <core/cpu/RV32I/exec_s.hpp>
#include <core/cpu/RV32I/exec_system.hpp>
#include <core/cpu/RV32I/exec_u.hpp>
#include <core/display/display.hpp>
#include <core/memory/memory.hpp>
#include <core/console.hpp>

#include <utility>
#include <cstdint>
#include <memory>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>

void tryLoadBinary(
    const char* filename,
    uint32_t base,
    uint32_t size,
    Memory& memory
)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (!file)
        throw std::runtime_error("Cannot find binary file!");

    const std::streamsize fileSize = file.tellg();

    if (fileSize < 0 || fileSize % sizeof(uint32_t) != 0 || fileSize > size)
    {
        std::cout << size << std::endl;
        throw std::runtime_error("Invalid binary file!");
    }

    file.seekg(0, std::ios::beg);

    file.read(
        reinterpret_cast<char*>(memory.ptr32(base)),
        fileSize
    );

    if (!file)
        throw std::runtime_error("Could not read binary");
}

std::unique_ptr<Memory> setupMemory()
{
    MemoryBuilder memoryBuilder(Config::Memory::MEMORY_SIZE);

    memoryBuilder.writeRegionPermissions(
        Config::Memory::FIRMWARE_START,
        Config::Memory::FIRMWARE_SIZE,
        MemoryPermission::RX,
        MemoryPermission::None
    );

    memoryBuilder.writeRegionPermissions(
        Config::Memory::INPUT_START,
        Config::Memory::INPUT_SIZE,
        MemoryPermission::RW,
        MemoryPermission::R
    );

    memoryBuilder.writeRegionPermissions(
        Config::Memory::FRAMEBUFFER_START,
        Config::Memory::FRAMEBUFFER_SIZE,
        MemoryPermission::W,
        MemoryPermission::W
    );

    memoryBuilder.writeRegionPermissions(
        Config::Memory::RAM_START,
        Config::Memory::RAM_SIZE,
        MemoryPermission::RW,
        MemoryPermission::RW
    );

    memoryBuilder.writeRegionPermissions(
        Config::Memory::ROM_START,
        Config::Memory::ROM_SIZE,
        MemoryPermission::RWX,
        MemoryPermission::X
    );

    memoryBuilder.writeRegionPermissions(
        Config::Memory::INPUT_DEVICE_START,
        Config::Memory::INPUT_DEVICE_SIZE,
        MemoryPermission::RW,
        MemoryPermission::None
    );

    memoryBuilder.writeRegionPermissions(
        Config::Memory::SYSTEM_START,
        Config::Memory::SYSTEM_SIZE,
        MemoryPermission::RW,
        MemoryPermission::RW
    );

    std::cout << "[*] Initialized memory..." << std::endl;

    return std::move(memoryBuilder.build());
}

std::unique_ptr<Display> setupDisplay(
    Memory& memory,
    Environment& environment
)
{
    auto display = std::make_unique<Display>(memory, environment);
    
    std::cout << "\t[*] Initialized display!" << std::endl;

    return display;
}

void setupFirmware(Memory& memory)
{
    std::cout << "\t[-] Loading Firmware at: \"" << Config::Source::FIRMWARE_PATH << "\"" << std::endl;

    tryLoadBinary(
        Config::Source::FIRMWARE_PATH,
        Config::Memory::FIRMWARE_START,
        Config::Memory::FIRMWARE_SIZE,
        memory
    );

    std::cout << "\t[*] Loaded Firmware!" << std::endl;
}

void setupROM(Memory& memory)
{
    std::cout << "\t[-] Loading ROM at: \"" << Config::Source::ROM_PATH << "\"" << std::endl;

    tryLoadBinary(
        Config::Source::ROM_PATH,
        Config::Memory::ROM_START,
        Config::Memory::ROM_SIZE,
        memory
    );

    std::cout << "\t[*] Loaded ROM!" << std::endl;
}

std::unique_ptr<InputDevice> setupInputDevice(Memory& memory)
{
    return std::make_unique<InputDevice>(memory);
}

std::pair<
    std::unique_ptr<CPU>,
    std::unique_ptr<Decoder>
> setupCPU(Memory& memory)
{
    ExecutorMap executors;

    executors.emplace(0b0110011, std::make_unique<ExecutorRV32I_R>());
    executors.emplace(0b0010011, std::make_unique<ExecutorRV32I_I>());
    executors.emplace(0b0000011, std::make_unique<ExecutorRV32I_L>());
    executors.emplace(0b0100011, std::make_unique<ExecutorRV32I_S>());
    executors.emplace(0b1100011, std::make_unique<ExecutorRV32I_B>());
    executors.emplace(0b1101111, std::make_unique<ExecutorRV32I_J>());
    executors.emplace(0b1100111, std::make_unique<ExecutorRV32I_JALR>());
    executors.emplace(0b0110111, std::make_unique<ExecutorRV32I_U>());
    executors.emplace(0b0010111, std::make_unique<ExecutorRV32I_AUIPC>());
    executors.emplace(0b1110011, std::make_unique<ExecutorRV32I_SYSTEM>());

    auto decoder = std::make_unique<Decoder>(std::move(executors));
    auto cpu = std::make_unique<CPU>(*decoder, memory);
    cpu->setPrivilege(PrivilegeMode::M);

    std::cout << "\t[*] Initialized cpu!" << std::endl;

    return { std::move(cpu), std::move(decoder) };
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

    auto [cpu, decoder] = setupCPU(*memory);

    auto inputDevice = setupInputDevice(*memory);

    Console console(
        std::move(display),
        std::move(decoder),
        std::move(cpu),
        std::move(memory),
        std::move(inputDevice),
        std::move(env)
    );

    std::cout << "[*] Initialized Console!" << std::endl;
    std::cout << "[*] Bootstrap completed!" << std::endl << std::endl;

    return console;
}
