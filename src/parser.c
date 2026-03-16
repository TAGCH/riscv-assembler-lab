#include "parser.h"

#include <ctype.h>
#include <string.h>

static void init_parsed_line(ParsedLine *pl) {
    if (!pl) return;
    memset(pl->label, 0, sizeof(pl->label));
    memset(pl->mnemonic, 0, sizeof(pl->mnemonic));
    for (int i = 0; i < MAX_OPERANDS; ++i) {
        memset(pl->operands[i], 0, sizeof(pl->operands[i]));
    }
    pl->operand_count = 0;
}

static char *trim_leading(char *s) {
    while (*s && isspace((unsigned char)*s)) {
        ++s;
    }
    return s;
}

static void trim_trailing(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}

int parse_line(const char *line, ParsedLine *out) {
    if (!line || !out) {
        return 0;
    }

    init_parsed_line(out);

    /* ทำสำเนาเพื่อตัด comment / แก้ไขสตริงได้ */
    char buf[256];
    strncpy(buf, line, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    /* ตัด comment ที่เริ่มด้วย '#' */
    char *comment = strchr(buf, '#');
    if (comment) {
        *comment = '\0';
    }

    char *p = trim_leading(buf);
    trim_trailing(p);

    if (*p == '\0') {
        /* บรรทัดว่างหรือบรรทัดมีแต่ comment */
        return 0;
    }

    /* tokenize แบบง่าย ๆ ด้วยช่องว่างและ comma */
    char *token = strtok(p, " \t,");
    if (!token) {
        return 0;
    }

    /* เช็ค label ตัวแรกอาจเป็น label: */
    char *first = token;
    char *colon = strchr(first, ':');
    if (colon && colon[1] == '\0') {
        /* ตัด ':' ออกแล้วเก็บเป็น label */
        *colon = '\0';
        strncpy(out->label, first, MAX_LABEL_LEN - 1);
        out->label[MAX_LABEL_LEN - 1] = '\0';

        /* mnemonic จะเป็น token ถัดไป */
        token = strtok(NULL, " \t,");
        if (!token) {
            /* บรรทัดที่มีแค่ label */
            return 1;
        }
    }

    /* token ปัจจุบันคือ mnemonic */
    strncpy(out->mnemonic, token, MAX_MNEMONIC_LEN - 1);
    out->mnemonic[MAX_MNEMONIC_LEN - 1] = '\0';

    /* operands ที่เหลือ */
    int idx = 0;
    while (idx < MAX_OPERANDS && (token = strtok(NULL, " \t,")) != NULL) {
        if (*token == '\0') {
            continue;
        }
        strncpy(out->operands[idx], token, MAX_OPERAND_LEN - 1);
        out->operands[idx][MAX_OPERAND_LEN - 1] = '\0';
        ++idx;
    }
    out->operand_count = idx;

    return 1;
}

