cmake_minimum_required(VERSION 3.20)

project(Arcade)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)

add_executable(Arcade
    src/main.cpp
    src/console/bootstrap/bootstrap.cpp
    src/console/cpu/cpu.cpp
    src/console/display/display.cpp
    src/console/memory/memory.cpp
    src/console/console.cpp
)

target_include_directories(Arcade PRIVATE
    src
)

target_link_libraries(Arcade PRIVATE
    SDL2::SDL2
)

add_custom_target(firmware ALL
    COMMAND ${CMAKE_MAKE_PROGRAM}
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/src/firmware/firmware.bin
        ${CMAKE_BINARY_DIR}/firmware.bin
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/src/firmware/rom.bin
        ${CMAKE_BINARY_DIR}/rom.bin

    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/src/firmware

    BYPRODUCTS
        ${CMAKE_BINARY_DIR}/firmware.bin
        ${CMAKE_BINARY_DIR}/rom.bin
)

add_custom_target(firmclean
    COMMAND ${CMAKE_MAKE_PROGRAM} clean
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/src/firmware
)

add_dependencies(Arcade firmware)