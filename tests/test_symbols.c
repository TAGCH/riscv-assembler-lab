#include <stdio.h>

#include "symbols.h"

int main(void) {
    SymbolTable table;
    symbols_init(&table);

    /* เพิ่ม symbol พื้นฐาน */
    int r;
    r = symbols_add(&table, "start", 0);
    printf("add start -> %d (expected 0)\n", r);
    r = symbols_add(&table, "loop", 12);
    printf("add loop  -> %d (expected 0)\n", r);

    /* หาค่า address */
    int addr_start = symbols_find(&table, "start");
    int addr_loop  = symbols_find(&table, "loop");
    int addr_missing = symbols_find(&table, "missing");

    printf("find start   = %d (expected 0)\n", addr_start);
    printf("find loop    = %d (expected 12)\n", addr_loop);
    printf("find missing = %d (expected -1)\n", addr_missing);

    /* ทดสอบ duplicate */
    r = symbols_add(&table, "start", 100);
    printf("add duplicate start -> %d (expected -1)\n", r);

    return 0;
}

