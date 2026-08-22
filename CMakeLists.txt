cmake_minimum_required(VERSION 3.20)

project(Arcade LANGUAGES CXX)

find_package(SDL2 REQUIRED)

set(SCREEN_WIDTH 640)
set(SCREEN_HEIGHT 480)
set(SCREEN_HZ 60)

set(FB_WIDTH 320)
set(FB_HEIGHT 240)

set(FIRM_SIZE 0x1200)
set(SYS_SIZE 512)
set(RAM_SIZE 5242880)
set(ROM_SIZE 0x0800000)

set(FATAL_HANDLER_PC 0x200)
set(CPU_MHZ 100)

set(TRACE_SIZE 32)

math(EXPR FB_PITCH "${FB_WIDTH} * 4")
math(EXPR FB_SIZE "${FB_PITCH} * ${FB_HEIGHT}")

set(SYS_START ${FIRM_SIZE})
math(EXPR FB_START "${SYS_START} + ${SYS_SIZE}")
math(EXPR FB_LASTPIXEL "${FB_START} + ${FB_SIZE} - 4")
math(EXPR RAM_START "${FB_START} + ${FB_SIZE}")
math(EXPR RAM_END "${RAM_START} + ${RAM_SIZE}")
set(ROM_START ${RAM_END})
math(EXPR ROM_END "${ROM_START} + ${ROM_SIZE}")


set(FIRMWARE_PATH "${CMAKE_BINARY_DIR}/assets/firmware.bin")
set(ROM_PATH      "${CMAKE_BINARY_DIR}/assets/rom.bin")

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/config.hpp
)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/config.inc.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/config.inc
)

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

# SDL integration
add_library(arcade_sdl STATIC
    src/sdl/sdlEnvironment.cpp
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
