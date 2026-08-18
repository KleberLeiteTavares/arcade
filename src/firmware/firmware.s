.equ FIRMWARE_SIZE, 0x1200
.equ SYSTEM_SIZE,   512
.equ FB_SIZE,       (320 * 240 * 4)
.equ RAM_SIZE,      (5 * 1024 * 1024)

.equ SYSTEM_START,  FIRMWARE_SIZE
.equ FB_START,      (SYSTEM_START + SYSTEM_SIZE)
.equ RAM_START,     (FB_START + FB_SIZE)
.equ RAM_END,       (RAM_START + RAM_SIZE)
.equ ROM_START,     RAM_END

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
fatal_loop:
    j fatal_loop
