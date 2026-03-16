#include <stdio.h>

#include "instr_table.h"

static void check(const char *mnemonic,
                  InstrFormat fmt,
                  unsigned opcode,
                  unsigned funct3,
                  unsigned funct7) {
    const InstrSpec *spec = instr_lookup(mnemonic);
    printf("Testing \"%s\": ", mnemonic);
    if (!spec) {
        printf("FAIL (not found)\n");
        return;
    }

    if (spec->format != fmt ||
        spec->opcode != opcode ||
        spec->funct3 != funct3 ||
        spec->funct7 != funct7) {
        printf("FAIL (got fmt=%d opcode=0x%02x funct3=0x%02x funct7=0x%02x)\n",
               spec->format, spec->opcode, spec->funct3, spec->funct7);
        return;
    }

    printf("OK\n");
}

int main(void) {
    /* R-type */
    check("add",  FMT_R, 0x33, 0x0, 0x00);
    check("sub",  FMT_R, 0x33, 0x0, 0x20);
    check("sll",  FMT_R, 0x33, 0x1, 0x00);
    check("srl",  FMT_R, 0x33, 0x5, 0x00);
    check("sra",  FMT_R, 0x33, 0x5, 0x20);

    /* I-type (arithmetic) */
    check("addi",  FMT_I, 0x13, 0x0, 0xFF);
    check("andi",  FMT_I, 0x13, 0x7, 0xFF);
    check("ori",   FMT_I, 0x13, 0x6, 0xFF);
    check("xori",  FMT_I, 0x13, 0x4, 0xFF);

    /* Loads */
    check("lw",   FMT_I, 0x03, 0x2, 0xFF);

    /* Stores */
    check("sw",   FMT_S, 0x23, 0x2, 0xFF);

    /* Branches */
    check("beq",  FMT_B, 0x63, 0x0, 0xFF);
    check("bne",  FMT_B, 0x63, 0x1, 0xFF);

    /* Jumps */
    check("jal",  FMT_J, 0x6F, 0xFF, 0xFF);
    check("jalr", FMT_I, 0x67, 0x0,  0xFF);

    /* Unknown mnemonic should return NULL */
    const InstrSpec *missing = instr_lookup("foo");
    printf("Testing \"foo\" (should be missing): %s\n",
           missing ? "FAIL (found something)" : "OK (not found)");

    return 0;
}

