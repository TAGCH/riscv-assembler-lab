#include "assembler.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h> /* สำหรับ strtol */

#include "parser.h"
#include "instr_table.h"
#include "registers.h"
#include "symbols.h"
#include "encode.h"

static int pass1_build_symbols(FILE *fp, SymbolTable *table) {
    char line[256];
    int pc = 0;

    symbols_init(table);

    while (fgets(line, sizeof(line), fp) != NULL) {
        ParsedLine pl;
        int used = parse_line(line, &pl);
        if (!used) {
            continue; /* บรรทัดว่าง/มีแต่ comment */
        }

        if (pl.label[0] != '\0') {
            if (symbols_add(table, pl.label, pc) != 0) {
                fprintf(stderr, "Duplicate label: %s\n", pl.label);
                return -1;
            }
        }

        if (pl.mnemonic[0] != '\0') {
            pc += 4; /* ทุกคำสั่ง 4 ไบต์ */
        }
    }

    return 0;
}

static int assemble_instruction(const ParsedLine *pl,
                                const SymbolTable *syms,
                                int pc,
                                uint32_t *out_inst) {
    const InstrSpec *spec = instr_lookup(pl->mnemonic);
    if (!spec) {
        fprintf(stderr, "Unknown instruction: %s\n", pl->mnemonic);
        return -1;
    }

    uint32_t inst = 0;

    switch (spec->format) {
    case FMT_R: {
        if (pl->operand_count != 3) {
            fprintf(stderr, "R-type expects 3 operands: %s\n", pl->mnemonic);
            return -1;
        }
        int rd  = parse_register(pl->operands[0]);
        int rs1 = parse_register(pl->operands[1]);
        int rs2 = parse_register(pl->operands[2]);
        if (rd < 0 || rs1 < 0 || rs2 < 0) {
            fprintf(stderr, "Invalid register in R-type\n");
            return -1;
        }
        inst = encode_r(spec->opcode, spec->funct3, spec->funct7,
                        (uint8_t)rd, (uint8_t)rs1, (uint8_t)rs2);
        break;
    }
    case FMT_I: {
        if (strcmp(pl->mnemonic, "jalr") == 0) {
            /* jalr rd, rs1, imm */
            if (pl->operand_count != 3) {
                fprintf(stderr, "jalr expects 3 operands\n");
                return -1;
            }
            int rd  = parse_register(pl->operands[0]);
            int rs1 = parse_register(pl->operands[1]);
            int imm = (int)strtol(pl->operands[2], NULL, 0);
            if (rd < 0 || rs1 < 0) {
                fprintf(stderr, "Invalid register in jalr\n");
                return -1;
            }
            inst = encode_i(spec->opcode, spec->funct3,
                            (uint8_t)rd, (uint8_t)rs1, imm);
        } else if (strcmp(pl->mnemonic, "lb") == 0 ||
                   strcmp(pl->mnemonic, "lbu") == 0 ||
                   strcmp(pl->mnemonic, "lh") == 0 ||
                   strcmp(pl->mnemonic, "lhu") == 0 ||
                   strcmp(pl->mnemonic, "lw") == 0) {
            /* load: rd, imm(rs1) แต่ใน lab นี้เพื่อความง่าย
               สมมติ parser ให้มาเป็น ["rd", "rs1", "imm"] (หรือตามแบบที่คุณจะใช้) */
            if (pl->operand_count != 3) {
                fprintf(stderr, "Load expects 3 operands\n");
                return -1;
            }
            int rd  = parse_register(pl->operands[0]);
            int rs1 = parse_register(pl->operands[1]);
            int imm = (int)strtol(pl->operands[2], NULL, 0);
            if (rd < 0 || rs1 < 0) {
                fprintf(stderr, "Invalid register in load\n");
                return -1;
            }
            inst = encode_i(spec->opcode, spec->funct3,
                            (uint8_t)rd, (uint8_t)rs1, imm);
        } else {
            /* immediate arithmetic: rd, rs1, imm */
            if (pl->operand_count != 3) {
                fprintf(stderr, "I-type expects 3 operands: %s\n", pl->mnemonic);
                return -1;
            }
            int rd  = parse_register(pl->operands[0]);
            int rs1 = parse_register(pl->operands[1]);
            int imm = (int)strtol(pl->operands[2], NULL, 0);
            if (rd < 0 || rs1 < 0) {
                fprintf(stderr, "Invalid register in I-type\n");
                return -1;
            }
            inst = encode_i(spec->opcode, spec->funct3,
                            (uint8_t)rd, (uint8_t)rs1, imm);
        }
        break;
    }
    case FMT_S: {
        /* store: rs2, rs1, imm */
        if (pl->operand_count != 3) {
            fprintf(stderr, "S-type expects 3 operands\n");
            return -1;
        }
        int rs2 = parse_register(pl->operands[0]);
        int rs1 = parse_register(pl->operands[1]);
        int imm = (int)strtol(pl->operands[2], NULL, 0);
        if (rs1 < 0 || rs2 < 0) {
            fprintf(stderr, "Invalid register in S-type\n");
            return -1;
        }
        inst = encode_s(spec->opcode, spec->funct3,
                        (uint8_t)rs1, (uint8_t)rs2, imm);
        break;
    }
    case FMT_B: {
        /* branch: rs1, rs2, label */
        if (pl->operand_count != 3) {
            fprintf(stderr, "B-type expects 3 operands\n");
            return -1;
        }
        int rs1 = parse_register(pl->operands[0]);
        int rs2 = parse_register(pl->operands[1]);
        if (rs1 < 0 || rs2 < 0) {
            fprintf(stderr, "Invalid register in B-type\n");
            return -1;
        }
        int target_addr = symbols_find(syms, pl->operands[2]);
        if (target_addr < 0) {
            fprintf(stderr, "Unknown label in branch: %s\n", pl->operands[2]);
            return -1;
        }
        int offset = target_addr - pc;
        inst = encode_b(spec->opcode, spec->funct3,
                        (uint8_t)rs1, (uint8_t)rs2, offset);
        break;
    }
    case FMT_U: {
        /* (ถ้ามีใช้ในภายหลังเช่น lui/auipc) */
        fprintf(stderr, "U-type not implemented in this subset\n");
        return -1;
    }
    case FMT_J: {
        if (strcmp(pl->mnemonic, "jal") != 0) {
            fprintf(stderr, "Only jal supported for J-type\n");
            return -1;
        }
        if (pl->operand_count != 2) {
            fprintf(stderr, "jal expects 2 operands (rd, label)\n");
            return -1;
        }
        int rd = parse_register(pl->operands[0]);
        if (rd < 0) {
            fprintf(stderr, "Invalid rd in jal\n");
            return -1;
        }
        int target_addr = symbols_find(syms, pl->operands[1]);
        if (target_addr < 0) {
            fprintf(stderr, "Unknown label in jal: %s\n", pl->operands[1]);
            return -1;
        }
        int offset = target_addr - pc;
        inst = encode_j(spec->opcode, (uint8_t)rd, offset);
        break;
    }
    default:
        fprintf(stderr, "Unsupported format\n");
        return -1;
    }

    *out_inst = inst;
    return 0;
}

int assemble_file(const char *input_path, const char *output_path) {
    if (!input_path || !output_path) {
        return 1;
    }

    FILE *in = fopen(input_path, "r");
    if (!in) {
        perror("fopen input");
        return 1;
    }

    SymbolTable syms;

    /* PASS 1: สร้าง symbol table */
    if (pass1_build_symbols(in, &syms) != 0) {
        fclose(in);
        return 1;
    }

    /* กลับไปต้นไฟล์เพื่อเริ่ม PASS 2 */
    if (fseek(in, 0, SEEK_SET) != 0) {
        perror("fseek");
        fclose(in);
        return 1;
    }

    FILE *out = fopen(output_path, "w");
    if (!out) {
        perror("fopen output");
        fclose(in);
        return 1;
    }

    char line[256];
    int pc = 0;

    while (fgets(line, sizeof(line), in) != NULL) {
        ParsedLine pl;
        int used = parse_line(line, &pl);
        if (!used || pl.mnemonic[0] == '\0') {
            continue; /* ข้ามบรรทัดว่าง/label-only */
        }

        uint32_t inst = 0;
        if (assemble_instruction(&pl, &syms, pc, &inst) != 0) {
            fclose(in);
            fclose(out);
            return 1;
        }

        /* เขียนเป็น 8 digit hex ต่อบรรทัด */
        fprintf(out, "%08x\n", inst);
        pc += 4;
    }

    fclose(in);
    fclose(out);
    return 0;
}

