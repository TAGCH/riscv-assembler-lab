# ~50-line test program using various arithmetic, memory, and branches

start:
    addi x1, x0, 0       # i = 0
    addi x2, x0, 10      # limit = 10
    addi x3, x0, 0       # sum = 0
    addi x4, x0, 1       # step = 1
    addi x5, x0, 2       # const 2
    addi x6, x0, 4       # const 4

loop:
    add  x7, x1, x1      # x7 = 2*i
    add  x7, x7, x5      # x7 = 2*i + 2
    add  x3, x3, x7      # sum += (2*i + 2)

    slt  x8, x1, x2      # x8 = (i < limit)
    beq  x8, x0, done    # if i >= limit -> done

    addi x1, x1, 1       # i++
    jal  x0, loop

done:
    # Store some results
    sw   x1, x0, 0       # mem[0] = i
    sw   x2, x0, 4       # mem[1] = limit
    sw   x3, x0, 8       # mem[2] = sum

    # Extra arithmetic / logical ops
    and  x9,  x3, x6     # x9  = sum & 4
    or   x10, x3, x6     # x10 = sum | 4
    xor  x11, x3, x6     # x11 = sum ^ 4
    sll  x12, x3, x4     # x12 = sum << 1
    srl  x13, x3, x4     # x13 = sum >> 1 (logical)
    sra  x14, x3, x4     # x14 = sum >> 1 (arith)

    sw   x9,  x0, 12
    sw   x10, x0, 16
    sw   x11, x0, 20
    sw   x12, x0, 24
    sw   x13, x0, 28
    sw   x14, x0, 32

    # Simple branch tests
    addi x15, x0, 5
    addi x16, x0, 5
    beq  x15, x16, equal_label
    jal  x0, not_taken

equal_label:
    addi x17, x0, 1
    jal  x0, after_branch

not_taken:
    addi x17, x0, 2

after_branch:
    sw   x17, x0, 36

