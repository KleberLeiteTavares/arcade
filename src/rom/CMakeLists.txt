set(ROM_SOURCES
    start.s
)

set(ROM_OBJECTS)

set(ROM_BIN ${CMAKE_BINARY_DIR}/assets/rom.bin)
set(ROM_ELF ${CMAKE_CURRENT_BINARY_DIR}/rom.elf)

foreach(source ${ROM_SOURCES})
    get_filename_component(name ${source} NAME_WE)

    set(object ${CMAKE_CURRENT_BINARY_DIR}/${name}.o)

    add_custom_command(
        OUTPUT ${object}
        COMMAND riscv64-elf-gcc
            -march=rv32i_zicsr
            -mabi=ilp32
            -ffreestanding
            -nostdlib
            -I${CMAKE_BINARY_DIR}/generated
            -c ${CMAKE_CURRENT_SOURCE_DIR}/${source}
            -o ${object}
        DEPENDS
            ${CMAKE_CURRENT_SOURCE_DIR}/${source}
            ${CMAKE_BINARY_DIR}/generated/config.inc
    )

    list(APPEND ROM_OBJECTS ${object})
endforeach()

add_custom_command(
    OUTPUT ${ROM_ELF}
    COMMAND riscv64-elf-gcc
        -march=rv32i_zicsr
        -mabi=ilp32
        -nostdlib
        -T ${CMAKE_CURRENT_SOURCE_DIR}/rom.ld
        ${ROM_OBJECTS}
        -o ${ROM_ELF}
    DEPENDS ${ROM_OBJECTS} rom.ld
)

add_custom_command(
    OUTPUT ${ROM_BIN}
    COMMAND ${CMAKE_COMMAND} -E make_directory
        ${CMAKE_BINARY_DIR}/assets
    COMMAND riscv64-elf-objcopy
        -O binary
        ${ROM_ELF}
        ${ROM_BIN}
    DEPENDS ${ROM_ELF}
)

add_custom_target(rom ALL
    DEPENDS ${ROM_BIN}
)
