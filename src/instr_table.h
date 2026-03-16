#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>

typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_U,
    FMT_J
} InstrFormat;

typedef struct {
    const char *mnemonic;
    InstrFormat format;
    uint8_t opcode;
    uint8_t funct3;   /* ใช้ 0xFF ถ้าไม่ใช้ */
    uint8_t funct7;   /* ใช้ 0xFF ถ้าไม่ใช้ / ไม่เกี่ยว */
} InstrSpec;

/**
 * ค้นหา specification ของคำสั่งจาก mnemonic (เช่น "add", "lw").
 *
 * \param mnemonic  ชื่อคำสั่ง (ตัวพิมพ์เล็กตาม reference card)
 * \return          pointer ไปยัง InstrSpec ถ้าพบ, หรือ NULL ถ้าไม่พบ
 */
const InstrSpec *instr_lookup(const char *mnemonic);

#endif /* INSTR_TABLE_H */

