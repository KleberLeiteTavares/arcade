ENTRY(_start)

MEMORY
{
    RAM   (rwx) : ORIGIN = 0x00000000, LENGTH = 512
    FATAL (rx)  : ORIGIN = 0x200, LENGTH = 4K
}

SECTIONS
{
    .text :
    {
        KEEP(*(.text*))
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

    .fatal 0x200 :
    {
        KEEP(*(.fatal))
    } > FATAL
}