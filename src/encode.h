#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

/* R-type: funct7 | rs2 | rs1 | funct3 | rd | opcode */
uint32_t encode_r(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t funct7,
                  uint8_t rd,
                  uint8_t rs1,
                  uint8_t rs2);

/* I-type: imm[11:0] | rs1 | funct3 | rd | opcode */
uint32_t encode_i(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t rd,
                  uint8_t rs1,
                  int32_t imm);

/* S-type: imm[11:5] | rs2 | rs1 | funct3 | imm[4:0] | opcode */
uint32_t encode_s(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t rs1,
                  uint8_t rs2,
                  int32_t imm);

/* B-type: imm[12|10:5] | rs2 | rs1 | funct3 | imm[4:1|11] | opcode */
uint32_t encode_b(uint8_t opcode,
                  uint8_t funct3,
                  uint8_t rs1,
                  uint8_t rs2,
                  int32_t imm);

/* U-type: imm[31:12] | rd | opcode */
uint32_t encode_u(uint8_t opcode,
                  uint8_t rd,
                  int32_t imm);

/* J-type: imm[20|10:1|11|19:12] | rd | opcode */
uint32_t encode_j(uint8_t opcode,
                  uint8_t rd,
                  int32_t imm);

#endif /* ENCODE_H */

