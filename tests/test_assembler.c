#include <stdio.h>

#include "assembler.h"

int main(void) {
    const char *input = "examples/test_case_1.s";
    const char *output = "examples/test_case_1.out";

    int rc = assemble_file(input, output);
    if (rc != 0) {
        printf("assemble_file failed with code %d\n", rc);
        return 1;
    }

    printf("Assembled %s -> %s successfully.\n", input, output);
    return 0;
}

