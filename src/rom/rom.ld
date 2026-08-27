ENTRY(_start)

MEMORY
{
    ROM (rx) : ORIGIN = 0x2402, LENGTH = 0x0800000
}

SECTIONS
{
    .text :
    {
        KEEP(*(.text*))
    } > ROM

    .rodata :
    {
        *(.rodata*)
    } > ROM

    .data :
    {
        *(.data*)
    } > ROM

    .bss :
    {
        *(.bss*)
        *(COMMON)
    } > ROM
}
