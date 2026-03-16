start:
    addi x1, x0, 5      # x1 = 5
    addi x2, x0, 10     # x2 = 10

loop:
    add  x3, x1, x2     # x3 = x1 + x2
    beq  x1, x2, done   # if x1 == x2, jump to done
    addi x1, x1, 1      # x1++
    jal  x0, loop       # jump back to loop

done:
    sw   x3, x0, 0      # simplified S-type: rs2=x3, rs1=x0, imm=0

