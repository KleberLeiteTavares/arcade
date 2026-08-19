.include "config.inc"

.section .text
.global _start

_start:
    li sp, RAM_END
    li t0, ROM_START

    jr t0

_fatal_loop:
    j _fatal_loop

.section .fatal, "ax"
.global _fatal_handler

_fatal_handler:
    ebreak
fatal_loop:
    j fatal_loop
