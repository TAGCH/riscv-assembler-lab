#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stddef.h>

#define MAX_SYMBOL_NAME 64
#define MAX_SYMBOLS     512

typedef struct {
    char name[MAX_SYMBOL_NAME];
    int  address; /* byte address (PC) */
} Symbol;

typedef struct {
    Symbol entries[MAX_SYMBOLS];
    size_t count;
} SymbolTable;

/* เริ่มต้นตาราง symbol ให้ว่าง */
void symbols_init(SymbolTable *table);

/* 
 * เพิ่ม label ใหม่:
 *  - คืน 0 ถ้าสำเร็จ
 *  - คืน -1 ถ้าเจอชื่อซ้ำ
 *  - คืน -2 ถ้า table เต็ม
 */
int symbols_add(SymbolTable *table, const char *name, int address);

/*
 * ค้นหา address ของ label:
 *  - คืน address ถ้าพบ
 *  - คืน -1 ถ้าไม่พบ
 */
int symbols_find(const SymbolTable *table, const char *name);

#endif /* SYMBOLS_H */

