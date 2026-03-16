#include <stdio.h>
#include <string.h>

#include "parser.h"

static void print_parsed(const ParsedLine *pl) {
    printf("  label=\"%s\" mnemonic=\"%s\" operands(%d):",
           pl->label, pl->mnemonic, pl->operand_count);
    for (int i = 0; i < pl->operand_count; ++i) {
        printf(" [%s]", pl->operands[i]);
    }
    printf("\n");
}

static void test_case(const char *line,
                      const char *exp_label,
                      const char *exp_mnemonic,
                      int exp_operand_count,
                      const char *op0,
                      const char *op1,
                      const char *op2) {
    ParsedLine pl;
    int used = parse_line(line, &pl);

    printf("Line: \"%s\"\n", line);
    print_parsed(&pl);

    if (!used && (exp_label[0] != '\0' || exp_mnemonic[0] != '\0')) {
        printf("  FAIL: expected non-empty line\n");
        return;
    }
    if (strcmp(pl.label, exp_label) != 0 ||
        strcmp(pl.mnemonic, exp_mnemonic) != 0 ||
        pl.operand_count != exp_operand_count) {
        printf("  FAIL: header mismatch\n");
        return;
    }

    const char *exp_ops[3] = { op0, op1, op2 };
    for (int i = 0; i < exp_operand_count; ++i) {
        if (strcmp(pl.operands[i], exp_ops[i]) != 0) {
            printf("  FAIL: operand %d mismatch (got \"%s\", expected \"%s\")\n",
                   i, pl.operands[i], exp_ops[i]);
            return;
        }
    }

    printf("  OK\n\n");
}

int main(void) {
    /* บรรทัดว่าง / comment */
    ParsedLine pl;
    int used = parse_line("   # only comment", &pl);
    printf("Line: \"   # only comment\"\n");
    if (used != 0) {
        printf("  FAIL: expected empty/comment-only line to return 0\n");
    } else {
        printf("  OK (ignored comment-only line)\n\n");
    }

    /* มี label + คำสั่ง + 3 operands */
    test_case("loop: add x1, x2, x3",
              "loop", "add", 3, "x1", "x2", "x3");

    /* ไม่มี label, มี 3 operands + comment */
    test_case("  addi x5, x0, 10   # add immediate",
              "", "addi", 3, "x5", "x0", "10");

    /* มีแต่ label */
    test_case("start:",
              "start", "", 0, NULL, NULL, NULL);

    /* คำสั่ง branch ใช้ label operand */
    test_case("  beq x1, x2, loop",
              "", "beq", 3, "x1", "x2", "loop");

    return 0;
}

