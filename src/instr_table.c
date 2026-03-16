#include "instr_table.h"

#include <string.h>

/* ข้อมูลจาก CS61C reference card สำหรับชุดคำสั่งที่ใบงานกำหนด */
static const InstrSpec INSTR_TABLE[] = {
    /* Arithmetic R-type */
    { "add",  FMT_R, 0x33, 0x0, 0x00 },
    { "sub",  FMT_R, 0x33, 0x0, 0x20 },
    { "and",  FMT_R, 0x33, 0x7, 0x00 },
    { "or",   FMT_R, 0x33, 0x6, 0x00 },
    { "xor",  FMT_R, 0x33, 0x4, 0x00 },
    { "sll",  FMT_R, 0x33, 0x1, 0x00 },
    { "srl",  FMT_R, 0x33, 0x5, 0x00 },
    { "sra",  FMT_R, 0x33, 0x5, 0x20 },
    { "slt",  FMT_R, 0x33, 0x2, 0x00 },
    { "sltu", FMT_R, 0x33, 0x3, 0x00 },

    /* Immediate arithmetic (I-type) */
    { "addi",  FMT_I, 0x13, 0x0, 0xFF },
    { "andi",  FMT_I, 0x13, 0x7, 0xFF },
    { "ori",   FMT_I, 0x13, 0x6, 0xFF },
    { "xori",  FMT_I, 0x13, 0x4, 0xFF },
    { "slli",  FMT_I, 0x13, 0x1, 0x00 }, /* I* type: funct7=0 for shift */
    { "srli",  FMT_I, 0x13, 0x5, 0x00 },
    { "srai",  FMT_I, 0x13, 0x5, 0x20 },
    { "slti",  FMT_I, 0x13, 0x2, 0xFF },
    { "sltiu", FMT_I, 0x13, 0x3, 0xFF },

    /* Memory load (I-type, opcode 0000011 = 0x03) */
    { "lb",   FMT_I, 0x03, 0x0, 0xFF },
    { "lbu",  FMT_I, 0x03, 0x4, 0xFF },
    { "lh",   FMT_I, 0x03, 0x1, 0xFF },
    { "lhu",  FMT_I, 0x03, 0x5, 0xFF },
    { "lw",   FMT_I, 0x03, 0x2, 0xFF },

    /* Memory store (S-type, opcode 0100011 = 0x23) */
    { "sb",   FMT_S, 0x23, 0x0, 0xFF },
    { "sh",   FMT_S, 0x23, 0x1, 0xFF },
    { "sw",   FMT_S, 0x23, 0x2, 0xFF },

    /* Control: branches (B-type, opcode 1100011 = 0x63) */
    { "beq",  FMT_B, 0x63, 0x0, 0xFF },
    { "bne",  FMT_B, 0x63, 0x1, 0xFF },
    { "blt",  FMT_B, 0x63, 0x4, 0xFF },
    { "bge",  FMT_B, 0x63, 0x5, 0xFF },
    { "bltu", FMT_B, 0x63, 0x6, 0xFF },
    { "bgeu", FMT_B, 0x63, 0x7, 0xFF },

    /* Control: jumps */
    { "jal",  FMT_J, 0x6F, 0xFF, 0xFF },  /* opcode 1101111 */
    { "jalr", FMT_I, 0x67, 0x0,  0xFF },  /* opcode 1100111, funct3=000 */
};

static const int INSTR_TABLE_SIZE = (int)(sizeof(INSTR_TABLE) / sizeof(INSTR_TABLE[0]));

const InstrSpec *instr_lookup(const char *mnemonic) {
    if (!mnemonic) {
        return NULL;
    }

    for (int i = 0; i < INSTR_TABLE_SIZE; ++i) {
        if (strcmp(INSTR_TABLE[i].mnemonic, mnemonic) == 0) {
            return &INSTR_TABLE[i];
        }
    }
    return NULL;
}

