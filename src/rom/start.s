.include "consts/memory.inc"
.include "consts/framebuffer.inc"

.global _start
.text
_start:
wait_for_any_key:
    li t0, INPUT_START
    lbu t0, 0(t0)
    bnez t0, start_game
    j wait_for_any_key
    
start_game:
    addi sp, sp, -16
    sw ra, 0(sp)

    li a0, 5
    li a1, 251
    li a2, 7
    li a3, 221
    li a4, 0xFFFFFF

    call draw_line
loop:
    wfi
    j loop

# params:
#   a0 = x0
#   a1 = x1
#   a2 = y0
#   a3 = y1
#   a4 = color
draw_line:
    addi sp, sp, -48
    sw s0, 0(sp)
    sw s1, 4(sp)
    sw s2, 8(sp)
    sw s3, 12(sp)
    sw s4, 16(sp)
    sw s5, 20(sp)
    sw s6, 24(sp)
    sw s7, 28(sp)
    sw s8, 32(sp)
    sw s9, 36(sp)
    sw ra, 40(sp)

    mv s0, a0
    mv s1, a1
    mv s2, a2
    mv s3, a3
    mv s9, a4

    # s4 = dx
    sub t0, s1, s0
    srai t3, t0, 31
    xor  t2, t0, t3
    sub  s4, t2, t3

    # s5 = sx
    slt t0, s0, s1
    slli t0, t0, 1
    addi s5, t0, -1

    # s6 = dy
    sub  t0, s3, s2
    srai t3, t0, 31
    xor  t2, t0, t3
    sub  t2, t2, t3
    neg  s6, t2
    # s7 = sy
    slt t0, s2, s3
    slli t0, t0, 1
    addi s7, t0, -1

    # s8 = err
    add s8, s4, s6

draw_line_while:
    # draw_pixel
    li a0, FRAMEBUFFER_WIDTH
    mv a1, s2
    jal mul
    add t0, a0, s0
    slli t0, t0, 2
    li t1, FRAMEBUFFER_START
    add t0, t0, t1              # t0 = (y_0 * FB_WIDTH + x_0) * 4 + FB_START
    sw s9, 0(t0)
    
    xor t0, s0, s1
    xor t1, s2, s3
    or t0, t0, t1
    beqz t0, draw_line_while_end

    # e2
    slli t0, s8, 1

    blt t0, s6, draw_line_skip_x
    
    add s8, s8, s6
    add s0, s0, s5
draw_line_skip_x:
    blt s4, t0, draw_line_skip_y
    add s8, s8, s4
    add s2, s2, s7
draw_line_skip_y:
    j draw_line_while
draw_line_while_end:
    lw s0, 0(sp)
    lw s1, 4(sp)
    lw s2, 8(sp)
    lw s3, 12(sp)
    lw s4, 16(sp)
    lw s5, 20(sp)
    lw s6, 24(sp)
    lw s7, 28(sp)
    lw s8, 32(sp)
    lw s9, 36(sp)
    lw ra, 40(sp)
    addi sp, sp, 48
    ret

# params:
#   a0 = x
#   a1 = y
# ret:
#   a0 = x * y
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
