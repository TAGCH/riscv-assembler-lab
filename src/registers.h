#ifndef REGISTERS_H
#define REGISTERS_H

/**
 * Parse a RISC-V integer register name.
 *
 * Supported form in this lab: x0 .. x31
 *
 * \param name  Null-terminated register name string.
 * \return      Register number 0–31 on success, -1 on invalid input.
 */
int parse_register(const char *name);

#endif /* REGISTERS_H */

