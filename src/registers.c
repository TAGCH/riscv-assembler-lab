#include "registers.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int parse_register(const char *name) {
    if (name == NULL) {
        return -1;
    }

    // Expect form "x<number>"
    if (name[0] != 'x' && name[0] != 'X') {
        return -1;
    }

    // There must be at least one digit after 'x'
    if (name[1] == '\0') {
        return -1;
    }

    // Ensure all remaining characters are digits
    for (const char *p = name + 1; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) {
            return -1;
        }
    }

    // Convert substring after 'x' to integer
    int reg_num = atoi(name + 1);
    if (reg_num < 0 || reg_num > 31) {
        return -1;
    }

    return reg_num;
}

