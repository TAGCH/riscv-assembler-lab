# Simple 20-line test program exercising arithmetic, memory, and control

start:
    addi x1, x0, 1
    addi x2, x0, 2
    addi x3, x0, 3
    addi x4, x0, 4

loop:
    add  x5, x1, x2      # x5 = x1 + x2
    sub  x6, x3, x1      # x6 = x3 - x1
    and  x7, x5, x6      # bitwise and
    or   x8, x5, x6      # bitwise or
    xor  x9, x7, x8      # bitwise xor

    sw   x5, x0, 0       # mem[0] = x5
    sw   x6, x0, 4       # mem[1] = x6

    addi x1, x1, 1       # x1++
    slt  x10, x1, x4     # x10 = (x1 < x4)
    beq  x10, x0, done   # if x1 >= x4 -> done
    jal  x0, loop        # else loop

done:
    sw   x9, x0, 8       # mem[2] = x9

