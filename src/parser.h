#ifndef PARSER_H
#define PARSER_H

#define MAX_LABEL_LEN    64
#define MAX_MNEMONIC_LEN 16
#define MAX_OPERANDS      4
#define MAX_OPERAND_LEN  32

typedef struct {
    char label[MAX_LABEL_LEN];                 /* "" ถ้าไม่มี label */
    char mnemonic[MAX_MNEMONIC_LEN];           /* "" ถ้าเป็นบรรทัดว่าง/มีแต่ label */
    char operands[MAX_OPERANDS][MAX_OPERAND_LEN];
    int  operand_count;                        /* จำนวน operands ที่ใช้งานจริง */
} ParsedLine;

/**
 * Parse one line of RISC-V assembly.
 *
 * รูปแบบที่รองรับ เช่น:
 *   "loop: add x1, x2, x3"
 *   "addi x5, x0, 10"
 *   "beq x1, x2, loop   # comment"
 *
 * - รองรับ label ด้านหน้าที่ลงท้ายด้วย ':'
 * - ตัด comment ที่เริ่มด้วย '#'
 * - แยก operands ด้วย ',' และช่องว่าง
 *
 * \param line  ข้อความ 1 บรรทัด (null-terminated)
 * \param out   โครงสร้างผลลัพธ์ (จะถูกเขียนทับทั้งหมด)
 * \return      1 ถ้าบรรทัดมีคำสั่งหรือ label, 0 ถ้าบรรทัดว่าง/มีแต่ comment
 */
int parse_line(const char *line, ParsedLine *out);

#endif /* PARSER_H */

