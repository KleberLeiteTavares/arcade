.include "consts/gamepad.inc"
.include "consts/memory.inc"
.include "consts/input.inc"
.include "consts/interrupts.inc"

.section .text
.global _start
_start:
    # setup stack-pointer
    li sp, RAM_END

    call setup_trap_handler
    call setup_enable_interrupts

    # load game
    li a0, ROM_START
    li a7, 1
    ecall

    j _fatal_handler

setup_trap_handler:
    la t0, trap_handler
    csrw mtvec, t0

    ret


setup_enable_interrupts:
    # Enable TIMER + GAMEPAD
    li t0, INPUT_MASK | VBLANK_MASK
    csrs mie, t0

    # Enable machine interrupts
    li t0, (1 << 3)
    csrs mstatus, t0

    ret


trap_handler:
    addi sp, sp, -32
    sw t0,  0(sp)
    sw t1,  4(sp)
    sw t2,  8(sp)
    sw t3, 12(sp)
    sw t4, 16(sp)
    sw t5, 20(sp)
    sw t6, 24(sp)
    sw ra, 28(sp)
    
    csrr t0, mcause

    # interrupt
    bltz t0, trap_handler_interrupt
    
    # exception
    call exception_handler
    j trap_handler_exit

trap_handler_interrupt:
    call interrupt_handler

trap_handler_exit:
    lw t0,  0(sp)
    lw t1,  4(sp)
    lw t2,  8(sp)
    lw t3, 12(sp)
    lw t4, 16(sp)
    lw t5, 20(sp)
    lw t6, 24(sp)
    lw ra, 28(sp)
    addi sp, sp, 32

    mret


exception_handler:
    addi sp, sp, -16
    sw ra, 0(sp)

    li t0, 1
    beq a7, t0, ecall_launch_game

    # Unknown exception
    j exception_handler_unknown

ecall_launch_game:
    # set return address
    csrw mepc, a0

    # MPP = U (00)
    li t0, (3 << 11)
    csrc mstatus, t0

    j exception_handler_exit

exception_handler_unknown:
    ebreak

exception_handler_exit:
    lw ra, 0(sp)
    addi sp, sp, 16

    ret


interrupt_handler:
    addi sp, sp, -16
    sw ra, 0(sp)

    # get cause
    csrr t0, mcause
    slli t0, t0, 1
    srli t0, t0, 1

    li t1, VBLANK_CAUSE
    beq t0, t1, interrupt_handler_vblank

    li t1, INPUT_CAUSE
    beq t0, t1, interrupt_handler_input

    j interrupt_handler_unknown

interrupt_handler_vblank:
    call vblank_interrupt_handler
    j interrupt_handler_exit

interrupt_handler_input:
    call gamepad_interrupt_handler
    j interrupt_handler_exit

interrupt_handler_unknown:
    ebreak

interrupt_handler_exit:
    lw ra, 0(sp)
    addi sp, sp, 16

    ret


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
    add t2, t2, t0
    
    # t2 = input_data
    lbu t2, 0(t2)       
    
    # t3 = keyMask
    andi t3, t2, 0x7F

    # t4 = isPressed
    srli t4, t2, 7

    # t5 = current gamepad state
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

    ret


vblank_interrupt_handler:
    li t0, SYSTEM_START
    li t1, 1
    sb t1, 0(t0)

    ret


.section .fatal, "ax"
.global _fatal_handler

_fatal_handler:
fatal_loop:
    ebreak
    j fatal_loop
