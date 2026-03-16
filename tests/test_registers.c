#include <stdio.h>
#include "registers.h"

static void expect(const char *name, int expected) {
    int got = parse_register(name);
    if (got != expected) {
        printf("FAIL: parse_register(\"%s\") -> %d (expected %d)\n",
               name ? name : "NULL", got, expected);
    } else {
        printf("OK  : parse_register(\"%s\") == %d\n",
               name ? name : "NULL", got);
    }
}

int main(void) {
    /* Valid registers */
    expect("x0", 0);
    expect("x1", 1);
    expect("x5", 5);
    expect("x10", 10);
    expect("x31", 31);
    expect("X3", 3); /* Allow uppercase X as a minor convenience */

    /* Invalid formats */
    expect("x", -1);
    expect("x32", -1);
    expect("x-1", -1);
    expect("x1a", -1);
    expect("r1", -1);
    expect("", -1);
    expect(NULL, -1);

    return 0;
}

