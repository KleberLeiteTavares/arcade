.include "config.inc"

.section .text
.global _start

_start:
    li sp, RAM_END

    # Setup trap handler
    la t0, trap_handler
    csrw mtvec, t0

    # Enable TIMER + GAMEPAD
    li t0, (1 << 11) | (1 << 7)
    csrs mie, t0

    # Enable machine interrupts
    li t0, (1 << 3)
    csrs mstatus, t0

    li a0, ROM_START
    li a7, 1
    ecall


trap_handler:
    csrr t0, mcause

    # interrupt: mcause[31] == 1
    bltz t0, interrupt_handler

    # Otherwise: exception
exception_handler:
    # ECALL launch_game
    li t0, 1
    beq a7, t0, launch_game

    # Unknown exception
    j exception_handler_end

launch_game:
    # Return address
    csrw mepc, a0

    # MPP = U (00)
    li t0, (3 << 11)
    csrc mstatus, t0

    mret

exception_handler_end:
    j _fatal_loop




# Interrupts
interrupt_handler:
    # t0 = mcause
    #
    # 0x80000007 -> TIMER
    # 0x8000000B -> GAMEPAD

    # TODO: dispatch IRQ

    mret


_fatal_loop:
    j _fatal_loop


.section .fatal, "ax"
.global _fatal_handler

_fatal_handler:
    ebreak

fatal_loop:
    j fatal_loop
