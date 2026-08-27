cmake_minimum_required(VERSION 3.20)

project(Arcade LANGUAGES CXX)

find_package(SDL2 REQUIRED)

# ====================== GENERATED ======================
set(FRAMEBUFFER_WIDTH 320)
set(FRAMEBUFFER_HEIGHT 240)
math(EXPR FRAMEBUFFER_PITCH "${FRAMEBUFFER_WIDTH} * 4")

set(GAMEPAD_UP 0)
set(GAMEPAD_RIGHT 1)
set(GAMEPAD_DOWN 2)
set(GAMEPAD_LEFT 3)
set(GAMEPAD_A 4)
set(GAMEPAD_B 5)
set(GAMEPAD_PRESSED 7)

set(RAM_SIZE 4096)
set(ROM_SIZE 0x0800000)
set(FIRMWARE_SIZE 0x1400)
set(INPUT_SIZE 4)
set(INPUT_DEVICE_SIZE 256)
set(SYSTEM_SIZE 4)
math(EXPR FRAMEBUFFER_SIZE "${FRAMEBUFFER_WIDTH} * ${FRAMEBUFFER_HEIGHT} * 4")

set(FIRMWARE_START 0)
set(FIRMWARE_END ${FIRMWARE_SIZE})
set(INPUT_START ${FIRMWARE_END})
math(EXPR INPUT_END "${INPUT_START} + ${INPUT_SIZE}")
set(RAM_START ${INPUT_END})
math(EXPR RAM_END "${RAM_START} + ${RAM_SIZE}")
set(ROM_START ${RAM_END})
math(EXPR ROM_END "${ROM_END} + ${ROM_SIZE}")
set(INPUT_DEVICE_START ${ROM_END})
math(EXPR INPUT_DEVICE_END "${INPUT_DEVICE_START} + ${INPUT_DEVICE_SIZE}")
set(FRAMEBUFFER_START ${INPUT_DEVICE_END})
math(EXPR FRAMEBUFFER_END "${FRAMEBUFFER_START} + ${FRAMEBUFFER_SIZE}")
set(SYSTEM_START ${FRAMEBUFFER_END})
math(EXPR SYSTEM_END "${SYSTEM_START} + ${SYSTEM_SIZE}")
SET(MEMORY_SIZE ${SYSTEM_END})

set(SCREEN_WIDTH 640)
set(SCREEN_HEIGHT 480)
set(SCREEN_HZ 60)

set(FIRMWARE_PATH "${CMAKE_BINARY_DIR}/assets/firmware.bin")
set(ROM_PATH      "${CMAKE_BINARY_DIR}/assets/rom.bin")

set(CPU_MHZ 3000)
math(EXPR INSTRUCTIONS_PER_FRAME "${CPU_MHZ} * 10000 / ${SCREEN_HZ}")

set(INPUT_CAUSE 11)
math(EXPR INPUT_MASK "1 << ${INPUT_CAUSE}")
set(VBLANK_CAUSE 10)
math(EXPR VBLANK_MASK "1 << ${VBLANK_CAUSE}")

math(EXPR INPUT_DEVICE_HEAD "${INPUT_DEVICE_END} - 8")
math(EXPR INPUT_DEVICE_TAIL "${INPUT_DEVICE_END} - 6")
math(EXPR INPUT_DEVICE_COUNT "${INPUT_DEVICE_END} - 4")
math(EXPR INPUT_DEVICE_CAPACITY "${INPUT_DEVICE_END} - 8")

set(GENERATED_FILES
    cpu.hpp
    cpu.inc
    framebuffer.hpp
    framebuffer.inc
    gamepad.hpp
    gamepad.inc
    input.hpp
    input.inc
    interrupts.hpp
    interrupts.inc
    memory.hpp
    memory.inc
    screen.hpp
    screen.inc
    source.hpp
)

file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/generated)

foreach(FILE IN LISTS GENERATED_FILES)
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/src/consts/${FILE}.in
        ${CMAKE_CURRENT_BINARY_DIR}/generated/consts/${FILE}
    )
endforeach()
# ====================== GENERATED ======================


# ====================== SOURCE ======================
# Core
add_library(arcade_core STATIC
    src/core/cpu/cpu.cpp
    src/core/cpu/csr/csr.cpp
    src/core/cpu/decoding/decoder.cpp
    src/core/cpu/RV32I/exec_auipc.cpp
    src/core/cpu/RV32I/exec_b.cpp
    src/core/cpu/RV32I/exec_i.cpp
    src/core/cpu/RV32I/exec_j.cpp
    src/core/cpu/RV32I/exec_jalr.cpp
    src/core/cpu/RV32I/exec_l.cpp
    src/core/cpu/RV32I/exec_r.cpp
    src/core/cpu/RV32I/exec_s.cpp
    src/core/cpu/RV32I/exec_system.cpp
    src/core/cpu/RV32I/exec_u.cpp
    src/core/display/display.cpp
    src/core/input/inputDevice.cpp
    src/core/memory/memory.cpp
    src/core/console.cpp
)

target_include_directories(arcade_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Bootstrap
add_library(arcade_bootstrap STATIC
    src/bootstrap/bootstrap.cpp
)
target_include_directories(arcade_bootstrap PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# SDL
add_library(arcade_sdl STATIC
    src/sdl/environment/environment.cpp
)
target_include_directories(arcade_sdl PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Header-only integrations
add_library(arcade_integrations INTERFACE)
target_include_directories(arcade_integrations INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/integrations
)
target_include_directories(arcade_integrations INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Dependencies
target_link_libraries(arcade_sdl PRIVATE
    SDL2::SDL2
    arcade_integrations
)

target_link_libraries(arcade_bootstrap PRIVATE
    arcade_core
    arcade_sdl
)

# Executable
add_executable(Arcade
    src/main.cpp
)

target_link_libraries(Arcade PRIVATE
    arcade_bootstrap
)
target_include_directories(Arcade PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_compile_features(Arcade PRIVATE cxx_std_20)

target_compile_options(Arcade PRIVATE
    -Wall
    -Wextra
)

add_subdirectory(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/firmware
)

add_subdirectory(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rom
)
# ====================== SOURCE ======================
