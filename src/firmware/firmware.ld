ENTRY(_start)

MEMORY
{
    RAM   (rwx) : ORIGIN = 0x0, LENGTH = 0x1200
    FATAL (rx)  : ORIGIN = 0x1200, LENGTH = 0x200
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

    .fatal 0x1200 :
    {
        KEEP(*(.fatal))
    } > FATAL
}