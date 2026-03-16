#include "symbols.h"

#include <string.h>

void symbols_init(SymbolTable *table) {
    if (!table) return;
    table->count = 0;
}

int symbols_add(SymbolTable *table, const char *name, int address) {
    if (!table || !name) {
        return -2;
    }

    /* ตรวจ duplicate ก่อน */
    for (size_t i = 0; i < table->count; ++i) {
        if (strcmp(table->entries[i].name, name) == 0) {
            return -1; /* duplicate label */
        }
    }

    if (table->count >= MAX_SYMBOLS) {
        return -2; /* table เต็ม */
    }

    Symbol *sym = &table->entries[table->count++];
    strncpy(sym->name, name, MAX_SYMBOL_NAME - 1);
    sym->name[MAX_SYMBOL_NAME - 1] = '\0';
    sym->address = address;

    return 0;
}

int symbols_find(const SymbolTable *table, const char *name) {
    if (!table || !name) {
        return -1;
    }

    for (size_t i = 0; i < table->count; ++i) {
        if (strcmp(table->entries[i].name, name) == 0) {
            return table->entries[i].address;
        }
    }
    return -1;
}

