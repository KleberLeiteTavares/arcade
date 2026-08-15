cmake_minimum_required(VERSION 3.20)

project(Arcade)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)

add_executable(Arcade
    src/main.cpp
    src/emulator/cpu.cpp
    src/emulator/bus.cpp
    src/emulator/display.cpp
    src/emulator/devices/displaybuffer.cpp
    src/emulator/devices/ram.cpp
)

target_include_directories(Arcade PRIVATE
    src
)

target_link_libraries(Arcade PRIVATE SDL2::SDL2)

add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/console.bin
    COMMAND riscv64-elf-gcc
        -march=rv32i
        -mabi=ilp32
        -nostdlib
        -ffreestanding
        -T ${CMAKE_SOURCE_DIR}/console/linker.ld
        ${CMAKE_SOURCE_DIR}/console/start.s
        -o ${CMAKE_BINARY_DIR}/console.elf

    COMMAND riscv64-elf-objcopy
        -O binary
        ${CMAKE_BINARY_DIR}/console.elf
        ${CMAKE_BINARY_DIR}/console.bin

    DEPENDS
        ${CMAKE_SOURCE_DIR}/console/start.s
        ${CMAKE_SOURCE_DIR}/console/linker.ld
)

add_custom_target(console ALL
    DEPENDS ${CMAKE_BINARY_DIR}/console.bin
)

add_dependencies(Arcade console)
