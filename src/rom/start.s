.include "consts/memory.inc"
.include "consts/gamepad.inc"
.include "consts/framebuffer.inc"

.equ pad_size_width,        10
.equ pad_size_height,       40
.equ pad_speed,             3
.equ pad_dist_from_side,    20
.equ pad_data_position,     0
.equ pad_default_position,  100

.equ p1_data_position,      0
.equ p2_data_position,      4

.equ players_data_position,  RAM_START

.global _start
.text
_start:
    li t0, players_data_position

    li t1, pad_default_position
    sh t1, p1_data_position(t0)
    sh t1, p2_data_position(t0)

    addi sp, sp, -16
    sw ra, 0(sp)

    call game_loop

    lw ra, 0(sp)
    addi sp, sp, 16

    ret


game_loop:
    addi sp, sp, -16
    sw ra, 0(sp)

    call clear_framebuffer

    li a0, players_data_position
    li a1, INPUT_START
    call move_pad

    li a0, players_data_position
    call draw_pad

    lw ra, 0(sp)
    addi sp, sp, 16

    li t0, SYSTEM_START

wait_for_vblank:
    lb t1, 0(t0)
    li t2, 1 # vblank
    beq t1, t2, game_loop
    wfi
    j wait_for_vblank


clear_framebuffer:
    li t0, FRAMEBUFFER_START
    li t1, FRAMEBUFFER_END

clear_framebuffer_loop:
    beq t0, t1, clear_framebuffer_end
    sw zero, 0(t0)
    addi t0, t0, 4
    j clear_framebuffer_loop

clear_framebuffer_end:
    ret


# a0: player_data_address
# a1: player_gamepad_address
move_pad:
    # t0 = pad_y
    lh t0, pad_data_position(a0)

    # t1 = p1_inputs
    lbu t1, 0(a1)

    # t2 = p1_up
    li t6, GAMEPAD_UP
    li t5, 1
    sll t5, t5, t6
    and t2, t1, t5
    
    beqz t2, move_pad_test_gamepad_down

    # goes up
    addi t0, t0, -pad_speed 

move_pad_test_gamepad_down:
    # t2 = p1_down
    li t6, GAMEPAD_DOWN
    li t5, 1
    sll t5, t5, t6
    and t2, t1, t5

    beqz t2, move_pad_clamp_pad_position

    # goes p1_down
    addi t0, t0, pad_speed

move_pad_clamp_pad_position:
    bgez t0, move_pad_clamp_up

    # clamp down
    li t0, 0

    j move_pad_save_position

move_pad_clamp_up:
    li t5, FRAMEBUFFER_HEIGHT
    li t2, pad_size_height
    sub t5, t5, t2
    blt t0, t5, move_pad_save_position

    # clamp up
    mv t0, t5

move_pad_save_position:
    sh t0, pad_data_position(a0)

    ret


# a0: pad address
draw_pad:
    addi sp, sp, -16
    sw ra, 0(sp)

    lhu a1, pad_data_position(a0)
    li a0, pad_dist_from_side
    li a2, pad_size_width
    li a3, pad_size_height
    call draw_rect

    lw ra, 0(sp)
    addi sp, sp, 16

    ret


# a0: x
# a1: y
# a2: w
# a3: h
draw_rect:
    addi sp, sp, -32
    sw ra, 0(sp)
    sw s0, 4(sp)
    sw s1, 8(sp)
    sw s2, 12(sp)
    sw s3, 16(sp)
    sw s4, 20(sp)
    sw s5, 24(sp)
    sw s6, 28(sp)

    mv s0, a0
    mv s1, a1
    mv s2, a2
    mv s3, a3

    # i = 0
    li s4, 0

    # j = 0
    li s5, 0

draw_rect_loop_y:
    beq s5, s3, draw_rect_end

    # s6 = FRAMEBUFFER_START + 4 * (y + j) * FRAMEBUFFER_WIDTH
    add a0, s1, s5
    li a1, FRAMEBUFFER_WIDTH
    call mul
    slli s6, a0, 2
    li t0, FRAMEBUFFER_START
    add s6, s6, t0

draw_rect_loop_x:
    beq s4, s2, draw_rect_loop_x_end

    # t0 = x + i
    add t0, s0, s4
    slli t0, t0, 2
    
    # t2 = 4 * (x + i)
    #       + FRAMEBUFFER_START
    #       + 4 * (y + j) * FRAMEBUFFER_WIDTH
    add t3, s6, t0

    # t4 = white
    li t4, 0xFFFFFFFF
    sw t4, 0(t3)

    addi s4, s4, 1
    j draw_rect_loop_x

draw_rect_loop_x_end:
    addi s5, s5, 1
    li s4, 0
    j draw_rect_loop_y

draw_rect_end:
    lw ra, 0(sp)
    lw s0, 4(sp)
    lw s1, 8(sp)
    lw s2, 12(sp)
    lw s3, 16(sp)
    lw s4, 20(sp)
    lw s5, 24(sp)
    lw s6, 28(sp)
    addi sp, sp, 32

    ret

# a0: x
# a1: y
# a0: x * y
mul:
    # t0 = bsign(x)
    srli t0, a0, 31

    # t1 = bsign(y)
    srli t1, a1, 31

    # t2 = |x|
    srai t3, a0, 31
    xor  t2, a0, t3
    sub  t2, t2, t3

    # t4 = |y|
    srai t3, a1, 31
    xor  t4, a1, t3
    sub  t4, t4, t3

    # t5 = result
    li   t5, 0
mul_loop:
    # if (y == 0) end
    beqz t4, mul_end

    # if (y & 1)
    andi t3, t4, 1
    beqz t3, mul_skip

    add  t5, t5, t2
mul_skip:
    slli t2, t2, 1       # x <<= 1
    srli t4, t4, 1       # y >>= 1
    j    mul_loop
mul_end:
    # sign = bsign(x) XOR bsign(y)
    xor  t0, t0, t1

    # if negative: result = -result
    beqz t0, mul_positive
    neg  t5, t5
mul_positive:
    mv   a0, t5
    ret
