#include "bootstrap/bootstrap.hpp"

#include <config.hpp>
#include <sdl/sdlBootstrap.hpp>
#include <integration/environment.hpp>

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
#include <unordered_map>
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
    MemorySection firmwareMemorySection = {
        .base = 0,
        .size = config::firmware_size,
        .id = MemorySectionId::FIRMWARE,
        .machinePermissions = { .read = true, .write = false, .execute = true },
        .userPermissions = { .read = false, .write = false, .execute = false }
    };
    uint32_t memorySize = config::firmware_size;

    MemorySection inputMemorySection = {
        .base = memorySize,
        .size = config::input_size,
        .id = MemorySectionId::INPUT,
        .machinePermissions = { .read = true, .write = true, .execute = false },
        .userPermissions = { .read = true, .write = false, .execute = false }
    };
    memorySize += config::input_size;

    MemorySection framebufferMemorySection = {
        .base = memorySize,
        .size = config::fb_size,
        .id = MemorySectionId::FRAMEBUFFER,
        .machinePermissions = { .read = true, .write = true, .execute = false },
        .userPermissions = { .read = false, .write = true, .execute = false }
    };
    memorySize += config::fb_size;

    MemorySection ramMemorySection = {
        .base = memorySize,
        .size = config::ram_size,
        .id = MemorySectionId::RAM,
        .machinePermissions = { .read = true, .write = true, .execute = false },
        .userPermissions = { .read = true, .write = true, .execute = false }
    };
    memorySize += config::ram_size;

    MemorySection romMemorySection = {
        .base = memorySize,
        .size = config::rom_size,
        .id = MemorySectionId::ROM,
        .machinePermissions = { .read = true, .write = true, .execute = true },
        .userPermissions = { .read = false, .write = false, .execute = true }
    };
    memorySize += config::rom_size;

    MemorySection inputDeviceMemorySection = {
        .base = memorySize,
        .size = config::input_device_size,
        .id = MemorySectionId::INPUT_DEVICE,
        .machinePermissions = { .read = true, .write = true, .execute = false },
        .userPermissions = { .read = false, .write = false, .execute = false }
    };
    memorySize += config::input_device_size;

    std::vector<MemorySection> memorySections = {
        firmwareMemorySection,
        inputMemorySection,
        framebufferMemorySection,
        ramMemorySection,
        romMemorySection,
        inputDeviceMemorySection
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

std::unique_ptr<InputDevice> setupInputDevice(Memory& memory)
{
    return std::make_unique<InputDevice>(
        memory.section(MemorySectionId::INPUT_DEVICE),
        memory
    );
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

    console.setup();

    std::cout << "[*] Initialized Console!" << std::endl;
    std::cout << "[*] Bootstrap completed!" << std::endl << std::endl;

    return console;
}
