#ifndef ASSEMBLER_H
#define ASSEMBLER_H

/*
 * ประกอบไฟล์ RISC-V assembly (.s) ให้เป็น machine code 32-bit ต่อบรรทัดแบบ text.
 *
 * input_path  - path ไปยังไฟล์ assembly ต้นฉบับ
 * output_path - path ไฟล์เอาต์พุต (แต่ละคำสั่ง 1 บรรทัดในรูปแบบ 8-hex เช่น 003100b3)
 *
 * คืนค่า 0 ถ้าสำเร็จ, ค่าไม่เป็นศูนย์ถ้าเกิดข้อผิดพลาด
 */
int assemble_file(const char *input_path, const char *output_path);

#endif /* ASSEMBLER_H */

