cmake_minimum_required(VERSION 3.20)

project(Arcade)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)

add_executable(Arcade
    src/main.cpp
    src/console/bootstrap/bootstrap.cpp
    src/console/cpu/cpu.cpp
    src/console/bus/bus.cpp
    src/console/bus/devices/framebuffer.cpp
    src/console/bus/devices/ram.cpp
    src/console/display/display.cpp
    src/console/console.cpp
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
        -T ${CMAKE_SOURCE_DIR}/src/firmware/linker.ld
        ${CMAKE_SOURCE_DIR}/src/firmware/start.s
        -o ${CMAKE_BINARY_DIR}/console.elf

    COMMAND riscv64-elf-objcopy
        -O binary
        ${CMAKE_BINARY_DIR}/console.elf
        ${CMAKE_BINARY_DIR}/console.bin

    DEPENDS
        ${CMAKE_SOURCE_DIR}/src/firmware/start.s
        ${CMAKE_SOURCE_DIR}/src/firmware/linker.ld
)

add_custom_target(console ALL
    DEPENDS ${CMAKE_BINARY_DIR}/console.bin
)

add_dependencies(Arcade console)
