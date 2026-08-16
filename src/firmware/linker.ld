ENTRY(_start)

MEMORY
{
    RAM   (rwx) : ORIGIN = 0x00000000, LENGTH = 128K
    FATAL (rx)  : ORIGIN = 0x80000000, LENGTH = 4K
}

SECTIONS
{
    .text :
    {
        KEEP(*(.text))
    } > RAM

    .rodata :
    {
        *(.rodata*)
    } > RAM

    .data :
    {
        *(.data*)
    } > RAM

    .bss :
    {
        *(.bss*)
        *(COMMON)
    } > RAM

    .fatal 0x80000000 :
    {
        KEEP(*(.fatal))
    } > FATAL
}