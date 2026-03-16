# RISC-V Assembler Lab (Lab 8-4)

This project implements a simple two-pass assembler for a subset of the RV32I
instruction set, following the lab 8-4 specification.

## Supported instruction subset

From the CS61C reference card:

- Arithmetic (R-type)
  - `add`, `sub`, `and`, `or`, `xor`, `sll`, `srl`, `sra`, `slt`, `sltu`
- Immediate arithmetic (I-type)
  - `addi`, `andi`, `ori`, `xori`, `slli`, `srli`, `srai`, `slti`, `sltiu`
- Memory
  - `lb`, `lbu`, `lh`, `lhu`, `lw`, `sb`, `sh`, `sw`
- Control
  - `beq`, `bne`, `blt`, `bge`, `bltu`, `bgeu`, `jal`, `jalr`

The assembler encodes these into 32-bit machine code using the standard
R/I/S/B/U/J formats.

## Building

From the project root:

```sh
gcc src/main.c src/assembler.c src/parser.c src/registers.c \
    src/instr_table.c src/symbols.c src/encode.c -Isrc -o assembler
```

If `make` is available, you can also run:

```sh
make assembler
```

## Running the assembler

Usage:

```sh
./assembler <input.s> <output.txt>
```

Example:

```sh
./assembler examples/case20.s examples/test_case_20.out
./assembler examples/case50.s examples/test_case_50.out
./assembler examples/case120.s examples/test_case_120.out
```

The output file contains one 32-bit instruction per line, printed as an
8-digit hexadecimal value (no `0x` prefix).

## Unit tests

Each module has a small test program:

- `tests/test_registers.c` – tests `parse_register`
- `tests/test_parser.c` – tests `parse_line`
- `tests/test_instr_table.c` – tests the instruction table lookup
- `tests/test_symbols.c` – tests the symbol table (labels)
- `tests/test_encode.c` – tests the instruction encoders
- `tests/test_assembler.c` – simple end-to-end assembler test

You can build and run them with `gcc`, for example:

```sh
gcc tests/test_registers.c src/registers.c -Isrc -o tests/test_registers
tests/test_registers

gcc tests/test_parser.c src/parser.c -Isrc -o tests/test_parser
tests/test_parser
```

Or, if `make` is available:

```sh
make test_registers
make test_parser
make test_instr_table
make test_symbols
make test_encode
make test_assembler
```

## Test cases and Venus verification

Three larger test programs are provided in `examples/`:

- `case20.s`  – at least 20 lines
- `case50.s`  – at least 50 lines
- `case120.s` – at least 120 lines

For each one, we:

1. Assembled the file with our assembler to produce:
   - `examples/test_case_20.out`
   - `examples/test_case_50.out`
   - `examples/test_case_120.out`
2. Created equivalent versions for the Venus simulator, using standard
   RISC-V syntax for S-type memory instructions (`sw rd, imm(rs1)`).
3. Loaded the Venus versions into `venus.kvakil.me`, collected the machine
   code from the simulator, and compared it line-by-line to our `.out` files.

The results and details are documented in `examples/test_report.txt`.  
In all three cases, the machine code produced by our assembler matches the
machine code produced by Venus for the required RV32I subset.

