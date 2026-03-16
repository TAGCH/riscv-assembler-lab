#include <stdio.h>
#include <stdlib.h>

#include "assembler.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.s> <output.txt>\n", argv[0]);
        return 1;
    }

    const char *input_path = argv[1];
    const char *output_path = argv[2];

    int rc = assemble_file(input_path, output_path);
    if (rc != 0) {
        fprintf(stderr, "Assembly failed.\n");
        return rc;
    }

    printf("Assembled %s -> %s\n", input_path, output_path);
    return 0;
}

