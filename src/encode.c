#include "encode.h"

uint32_t encode_r(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t funct7,
                  uint8_t rd,
                  uint8_t rs1,
                  uint8_t rs2) {
    uint32_t inst = 0;
    inst |= ((uint32_t)opcode & 0x7F);
    inst |= ((uint32_t)rd & 0x1F) << 7;
    inst |= ((uint32_t)funct3 & 0x07) << 12;
    inst |= ((uint32_t)rs1 & 0x1F) << 15;
    inst |= ((uint32_t)rs2 & 0x1F) << 20;
    inst |= ((uint32_t)funct7 & 0x7F) << 25;
    return inst;
}

uint32_t encode_i(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t rd,
                  uint8_t rs1,
                  int32_t imm) {
    uint32_t uimm = (uint32_t)imm & 0xFFF; /* 12-bit immediate */

    uint32_t inst = 0;
    inst |= ((uint32_t)opcode & 0x7F);
    inst |= ((uint32_t)rd & 0x1F) << 7;
    inst |= ((uint32_t)funct3 & 0x07) << 12;
    inst |= ((uint32_t)rs1 & 0x1F) << 15;
    inst |= uimm << 20;
    return inst;
}

uint32_t encode_s(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t rs1,
                  uint8_t rs2,
                  int32_t imm) {
    uint32_t uimm = (uint32_t)imm & 0xFFF; /* 12-bit immediate */
    uint32_t imm_lo = uimm & 0x1F;        /* bits [4:0] */
    uint32_t imm_hi = (uimm >> 5) & 0x7F; /* bits [11:5] */

    uint32_t inst = 0;
    inst |= ((uint32_t)opcode & 0x7F);
    inst |= (imm_lo & 0x1F) << 7;
    inst |= ((uint32_t)funct3 & 0x07) << 12;
    inst |= ((uint32_t)rs1 & 0x1F) << 15;
    inst |= ((uint32_t)rs2 & 0x1F) << 20;
    inst |= (imm_hi & 0x7F) << 25;
    return inst;
}

uint32_t encode_b(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t rs1,
                  uint8_t rs2,
                  int32_t imm) {
    /* B-type immediate is 13 bits (including sign), but we take 12 LSBs of offset.
       Caller should provide offset in bytes; low bit (bit 0) must be zero. */
    uint32_t uimm = (uint32_t)imm & 0x1FFF; /* keep 13 bits for safety */

    /* Layout:
       imm[12]    -> bit 31
       imm[10:5]  -> bits 30:25
       imm[4:1]   -> bits 11:8
       imm[11]    -> bit 7
     */
    uint32_t imm_11 = (uimm >> 11) & 0x1;
    uint32_t imm_4_1 = (uimm >> 1) & 0xF;
    uint32_t imm_10_5 = (uimm >> 5) & 0x3F;
    uint32_t imm_12 = (uimm >> 12) & 0x1;

    uint32_t inst = 0;
    inst |= ((uint32_t)opcode & 0x7F);
    inst |= (imm_4_1 & 0xF) << 8;
    inst |= (imm_11 & 0x1) << 7;
    inst |= ((uint32_t)funct3 & 0x07) << 12;
    inst |= ((uint32_t)rs1 & 0x1F) << 15;
    inst |= ((uint32_t)rs2 & 0x1F) << 20;
    inst |= (imm_10_5 & 0x3F) << 25;
    inst |= (imm_12 & 0x1) << 31;
    return inst;
}

uint32_t encode_u(uint8_t opcode,
                  uint8_t rd,
                  int32_t imm) {
    /* For U-type, immediate is upper 20 bits (imm << 12 in assembly) */
    uint32_t uimm = (uint32_t)imm & 0xFFFFF000;

    uint32_t inst = 0;
    inst |= ((uint32_t)opcode & 0x7F);
    inst |= ((uint32_t)rd & 0x1F) << 7;
    inst |= uimm;
    return inst;
}

uint32_t encode_j(uint8_t opcode,
                  uint8_t rd,
                  int32_t imm) {
    /* J-type immediate: 21 bits including sign.
       Layout in instruction:
         imm[20]    -> bit 31
         imm[10:1]  -> bits 30:21
         imm[11]    -> bit 20
         imm[19:12] -> bits 19:12
     */
    uint32_t uimm = (uint32_t)imm & 0x1FFFFF; /* 21 bits */

    uint32_t imm_20 = (uimm >> 20) & 0x1;
    uint32_t imm_10_1 = (uimm >> 1) & 0x3FF;
    uint32_t imm_11 = (uimm >> 11) & 0x1;
    uint32_t imm_19_12 = (uimm >> 12) & 0xFF;

    uint32_t inst = 0;
    inst |= ((uint32_t)opcode & 0x7F);
    inst |= ((uint32_t)rd & 0x1F) << 7;
    inst |= (imm_19_12 & 0xFF) << 12;
    inst |= (imm_11 & 0x1) << 20;
    inst |= (imm_10_1 & 0x3FF) << 21;
    inst |= (imm_20 & 0x1) << 31;
    return inst;
}

