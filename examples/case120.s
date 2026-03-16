# ~120-line stress test program
# Uses arithmetic, shifts, comparisons, memory stores, and branches.

start:
    addi x1, x0, 0       # i = 0
    addi x2, x0, 16      # outer_limit = 16
    addi x3, x0, 0       # outer_acc = 0
    addi x4, x0, 0       # inner_acc = 0
    addi x5, x0, 8       # inner_limit = 8
    addi x6, x0, 1       # one = 1
    addi x7, x0, 2       # two = 2
    addi x8, x0, 4       # four = 4

outer_loop:
    addi x9,  x0, 0      # j = 0
    addi x4,  x0, 0      # inner_acc = 0

inner_loop:
    add  x10, x1, x9     # x10 = i + j
    sll  x11, x10, x6    # x11 = (i+j) << 1
    add  x4,  x4, x11    # inner_acc += x11

    addi x9, x9, 1       # j++
    slt  x12, x9, x5     # x12 = (j < inner_limit)
    beq  x12, x0, end_inner
    jal  x0, inner_loop

end_inner:
    add  x3, x3, x4      # outer_acc += inner_acc

    addi x1, x1, 1       # i++
    slt  x13, x1, x2     # x13 = (i < outer_limit)
    beq  x13, x0, end_outer
    jal  x0, outer_loop

end_outer:
    # Store some summary results
    sw   x1,  x0, 0      # final i
    sw   x2,  x0, 4      # outer_limit
    sw   x3,  x0, 8      # outer_acc
    sw   x4,  x0, 12     # last inner_acc
    sw   x5,  x0, 16     # inner_limit

    # Additional arithmetic / bit tests
    add  x14, x3, x5     # x14 = outer_acc + inner_limit
    sub  x15, x3, x5     # x15 = outer_acc - inner_limit
    and  x16, x3, x8     # x16 = outer_acc & 4
    or   x17, x3, x8     # x17 = outer_acc | 4
    xor  x18, x3, x8     # x18 = outer_acc ^ 4
    srl  x19, x3, x6     # x19 = outer_acc >> 1 (logical)
    sra  x20, x3, x6     # x20 = outer_acc >> 1 (arith)
    slt  x21, x14, x15   # x21 = (x14 < x15)
    sltu x22, x14, x15   # unsigned compare

    sw   x14, x0, 20
    sw   x15, x0, 24
    sw   x16, x0, 28
    sw   x17, x0, 32
    sw   x18, x0, 36
    sw   x19, x0, 40
    sw   x20, x0, 44
    sw   x21, x0, 48
    sw   x22, x0, 52

    # Branch pattern tests
    addi x23, x0, 0
    addi x24, x0, 1
    addi x25, x0, 2

branch_test_loop:
    beq  x23, x0, label_beq_zero
    bne  x23, x24, label_bne
    blt  x23, x25, label_blt
    bge  x23, x24, label_bge
    bltu x23, x25, label_bltu
    bgeu x23, x24, label_bgeu
    jal  x0, branch_test_done

label_beq_zero:
    addi x26, x0, 10
    jal  x0, next_branch_step

label_bne:
    addi x26, x26, 1
    jal  x0, next_branch_step

label_blt:
    addi x26, x26, 2
    jal  x0, next_branch_step

label_bge:
    addi x26, x26, 3
    jal  x0, next_branch_step

label_bltu:
    addi x26, x26, 4
    jal  x0, next_branch_step

label_bgeu:
    addi x26, x26, 5
    jal  x0, next_branch_step

next_branch_step:
    addi x23, x23, 1
    slt  x27, x23, x25
    bne  x27, x0, branch_test_loop

branch_test_done:
    sw   x26, x0, 56

