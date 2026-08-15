#include <SDL2/SDL.h>
#include <cstdint>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>
#include "emulator/cpu.hpp"
#include "emulator/bus.hpp"
#include "emulator/display.hpp"
#include "emulator/devices/displaybuffer.hpp"
#include "emulator/devices/ram.hpp"

static constexpr uint32_t WIDTH = 640;
static constexpr uint32_t HEIGHT = 480;
static constexpr uint32_t RESOLUTION_WIDTH = 320;
static constexpr uint32_t RESOLUTION_HEIGHT = 240;
static constexpr uint32_t CPU_HZ = 10'000'000;
static constexpr uint32_t FRAME_HZ = 60;
static constexpr uint64_t INSTRUCTIONS_PER_FRAME = CPU_HZ / FRAME_HZ;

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

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Arcade",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    std::cout << "Starting emulator..." << std::endl;

    DisplayBuffer displaybuffer(RESOLUTION_WIDTH, RESOLUTION_HEIGHT);
    Display display(&displaybuffer, renderer);

    RAM ram(5 * 1024 * 1024);
    RAM system_ram(4096);

    Bus bus;
    bus.map(0, ram.size(), &ram);
    bus.map(ram.size(), system_ram.size(), &system_ram);
    bus.map(ram.size() + system_ram.size(), displaybuffer.size(), &displaybuffer);

    std::vector<uint32_t> code = load_binary("console.bin");

    CPU cpu(bus, code);

    SDL_Event event;
    while(true)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                return 0;
        }
        
        for(int i = 0; i < INSTRUCTIONS_PER_FRAME; i++)
            cpu.step();

        display.present();
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}