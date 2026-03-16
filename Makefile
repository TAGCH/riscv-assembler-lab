CC=gcc
CFLAGS=-Wall -Wextra -Isrc

SRC=src/main.c src/assembler.c src/parser.c \
    src/registers.c src/instr_table.c \
    src/symbols.c src/encode.c

all: assembler

assembler: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o assembler

test_registers: tests/test_registers.c src/registers.c
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o tests/test_registers

test_parser: tests/test_parser.c src/parser.c
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o tests/test_parser

test_instr_table: tests/test_instr_table.c src/instr_table.c
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o tests/test_instr_table

test_symbols: tests/test_symbols.c src/symbols.c
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o tests/test_symbols

test_encode: tests/test_encode.c src/encode.c
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o tests/test_encode

test_assembler: tests/test_assembler.c $(SRC)
	$(CC) $(CFLAGS) tests/test_assembler.c $(SRC) -o tests/test_assembler

.PHONY: clean
clean:
	rm -f assembler tests/test_registers tests/test_parser \
	      tests/test_instr_table tests/test_symbols \
	      tests/test_encode tests/test_assembler

