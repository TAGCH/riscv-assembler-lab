#include <stdio.h>
#include <stdint.h>

#include "encode.h"

static void print_inst(const char *name, uint32_t inst) {
    printf("%s: 0x%08x\n", name, inst);
}

int main(void) {
    /* ตัวอย่างง่าย ๆ บางคำสั่ง (ค่าคาดหวังคำนวณจากสเปก) */

    /* add x1, x2, x3  -> opcode=0x33 funct3=0 funct7=0 rs1=2 rs2=3 rd=1 */
    uint32_t add_inst = encode_r(0x33, 0x0, 0x00, 1, 2, 3);
    print_inst("add x1,x2,x3", add_inst);

    /* addi x5, x0, 10 */
    uint32_t addi_inst = encode_i(0x13, 0x0, 5, 0, 10);
    print_inst("addi x5,x0,10", addi_inst);

    /* sw x5, 8(x2) */
    uint32_t sw_inst = encode_s(0x23, 0x2, 2, 5, 8);
    print_inst("sw x5,8(x2)", sw_inst);

    /* beq x1, x2, offset=8 */
    uint32_t beq_inst = encode_b(0x63, 0x0, 1, 2, 8);
    print_inst("beq x1,x2,8", beq_inst);

    /* lui x1, imm (just test layout) */
    uint32_t lui_inst = encode_u(0x37, 1, 0x00012000); /* imm already <<12 */
    print_inst("lui x1,0x12000", lui_inst);

    /* jal x1, offset=16 */
    uint32_t jal_inst = encode_j(0x6F, 1, 16);
    print_inst("jal x1,16", jal_inst);

    return 0;
}

