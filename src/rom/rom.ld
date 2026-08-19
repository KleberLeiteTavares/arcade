ENTRY(_start)

MEMORY
{
    ROM (rx) : ORIGIN = 0x54B400, LENGTH = 0x0800000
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
