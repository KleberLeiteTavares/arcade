set(FIRMWARE_SOURCES
    start.s
)

set(FIRMWARE_OBJECTS)

set(FIRMWARE_BIN ${CMAKE_BINARY_DIR}/assets/firmware.bin)
set(FIRMWARE_ELF ${CMAKE_CURRENT_BINARY_DIR}/firmware.elf)

foreach(source ${FIRMWARE_SOURCES})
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

    list(APPEND FIRMWARE_OBJECTS ${object})
endforeach()

add_custom_command(
    OUTPUT ${FIRMWARE_ELF}
    COMMAND riscv64-elf-gcc
        -march=rv32i_zicsr
        -mabi=ilp32
        -nostdlib
        -T ${CMAKE_CURRENT_SOURCE_DIR}/firmware.ld
        ${FIRMWARE_OBJECTS}
        -o ${FIRMWARE_ELF}
    DEPENDS ${FIRMWARE_OBJECTS} firmware.ld
)

add_custom_command(
    OUTPUT ${FIRMWARE_BIN}
    COMMAND ${CMAKE_COMMAND} -E make_directory
        ${CMAKE_BINARY_DIR}/assets
    COMMAND riscv64-elf-objcopy
        -O binary
        ${FIRMWARE_ELF}
        ${FIRMWARE_BIN}
    DEPENDS ${FIRMWARE_ELF}
)

add_custom_target(firmware ALL
    DEPENDS ${FIRMWARE_BIN}
)
