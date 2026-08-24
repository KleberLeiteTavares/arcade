.include "consts/gamepad.inc"
.include "consts/memory.inc"
.include "consts/input.inc"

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
    ebreak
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
    addi sp, sp, -32

    sw t0,  0(sp)
    sw t1,  4(sp)
    sw t2,  8(sp)
    sw t3, 12(sp)
    sw t4, 16(sp)
    sw t5, 20(sp)
    sw t6, 24(sp)

    csrr t0, mcause

    # discard most significant bit
    slli t0, t0, 1
    srli t0, t0, 1

    li t1, INPUT_CAUSE
    beq t0, t1, gamepad_interrupt_handler

    lw t0,  0(sp)
    lw t1,  4(sp)
    lw t2,  8(sp)
    lw t3, 12(sp)
    lw t4, 16(sp)
    lw t5, 20(sp)
    lw t6, 24(sp)

    addi sp, sp, 32

    mret

gamepad_interrupt_handler:
    li t0, INPUT_DEVICE_COUNT
    lh t0, 0(t0)
    beqz t0, gamepad_interrupt_end

    li t0, INPUT_DEVICE_HEAD
    lh t0, 0(t0)

    li t1, INPUT_DEVICE_COUNT
    lh t1, 0(t1)

gamepad_interrupt_loop:
    beqz t1, gamepad_interrupt_end

    li t2, INPUT_DEVICE_START
    add t2, t2, t0      # t2 = INPUT_DEVICE_START + HEAD
    lbu t2, 0(t2)       # t2 = data
    # t3 = keyMask
    andi t3, t2, 0x7F

    # t4 = isPressed
    srli t4, t2, 7

    # t5 = current gamepad sate
    li t6, INPUT_START
    lbu t5, 0(t5)

    beqz t4, gamepad_interrupt_released
    # Pressed
    or t5, t5, t3
    j gamepad_interrupt_writeback

gamepad_interrupt_released:
    # Released
    xori t3, t3, -1
    and t5, t5, t3

gamepad_interrupt_writeback:
    sb t5, 0(t6)

    addi t1, t1, -1
    addi t0, t0, 1

    li t2, INPUT_DEVICE_CAPACITY
    blt t0, t2, gamepad_interrupt_loop
    li t0, 0

    j gamepad_interrupt_loop

gamepad_interrupt_end:
    # count = 0
    li t1, INPUT_DEVICE_COUNT
    sh zero, 0(t1)

    # head = tail
    li t0, INPUT_DEVICE_HEAD
    li t1, INPUT_DEVICE_TAIL
    lh t2, 0(t1)
    sh t2, 0(t0)

    lw t0,  0(sp)
    lw t1,  4(sp)
    lw t2,  8(sp)
    lw t3, 12(sp)
    lw t4, 16(sp)
    lw t5, 20(sp)
    lw t6, 24(sp)

    addi sp, sp, 32

    mret


_fatal_loop:
    j _fatal_loop


.section .fatal, "ax"
.global _fatal_handler

_fatal_handler:
    ebreak

fatal_loop:
    j fatal_loop
