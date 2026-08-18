#include "lex.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

static const char *keywords[] = {
    "const", "volatile", "extern", "auto", "register",
    "static", "signed", "unsigned", "short", "long",
    "double", "char", "int", "float", "struct",
    "union", "enum", "void", "typedef", "goto",
    "return", "continue", "break", "if", "else",
    "for", "while", "do", "switch", "case",
    "default", "sizeof", NULL
};

int is_keyword(const char *str) {
    int i = 0;
    while (keywords[i] != NULL) {
        if (strcmp(str, keywords[i]) == 0) return 1;
        i++;
    }
    return 0;
}

int is_operator(char ch) {
    char ops[] = "+-*/%=<>!&|^~";
    int i = 0;
    while (ops[i] != '\0') {
        if (ch == ops[i]) return 1;
        i++;
    }
    return 0;
}

int is_special_symbol(char ch) {
    char symbols[] = "(){}[];,";
    int i = 0;
    while (symbols[i] != '\0') {
        if (ch == symbols[i]) return 1;
        i++;
    }
    return 0;
}

void process_file(FILE *fp) {
    int ch;
    char buffer[MAX_TOKEN_LEN];
    int idx = 0;

    while ((ch = fgetc(fp)) != EOF) {
        /* Ignore whitespace */
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') continue;

        /* Handle Comments */
        if (ch == '/') {
            int next_ch = fgetc(fp);
            if (next_ch == '/') {
                /* Single-line comment: skip until newline */
                while ((ch = fgetc(fp)) != EOF && ch != '\n');
                continue;
            } else if (next_ch == '*') {
                /* Multi-line comment: skip until closing token */
                int prev = 0;
                while ((ch = fgetc(fp)) != EOF) {
                    if (prev == '*' && ch == '/') break;
                    prev = ch;
                }
                continue;
            } else {
                ungetc(next_ch, fp);
            }
        }

        /* Handle String Literals */
        if (ch == '"') {
            idx = 0;
            buffer[idx++] = ch;
            while ((ch = fgetc(fp)) != EOF && ch != '"') {
                if (ch == '\\') {
                    /* Handle escaped characters inside strings */
                    if (idx < MAX_TOKEN_LEN - 1) buffer[idx++] = ch;
                    ch = fgetc(fp);
                    if (ch == EOF) break;
                }
                if (idx < MAX_TOKEN_LEN - 1) buffer[idx++] = ch;
            }
            if (ch == '"' && idx < MAX_TOKEN_LEN - 1) {
                buffer[idx++] = ch;
            }
            buffer[idx] = '\0';
            printf("%-20s : String literal\n", buffer);
            continue;
        }

        /* Preprocessor Directives */
        if (ch == '#') {
            buffer[0] = '#';
            idx = 1;
            while ((ch = fgetc(fp)) != EOF && ch != '\n') {
                if (idx < MAX_TOKEN_LEN - 1) buffer[idx++] = ch;
            }
            buffer[idx] = '\0';
            printf("%-20s : Preprocessor directive\n", buffer);
            continue;
        }

        /* Identifiers and Keywords */
        if (isalpha(ch) || ch == '_') {
            idx = 0;
            buffer[idx++] = ch;
            while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '_')) {
                if (idx < MAX_TOKEN_LEN - 1) buffer[idx++] = ch;
            }
            buffer[idx] = '\0';
            ungetc(ch, fp);

            if (is_keyword(buffer)) printf("%-20s : Keyword\n", buffer);
            else printf("%-20s : Identifier\n", buffer);
            continue;
        }

        /* Constants / Numerics */
        if (isdigit(ch)) {
            idx = 0;
            buffer[idx++] = ch;
            while ((ch = fgetc(fp)) != EOF && isdigit(ch)) {
                if (idx < MAX_TOKEN_LEN - 1) buffer[idx++] = ch;
            }
            buffer[idx] = '\0';
            ungetc(ch, fp);
            printf("%-20s : Constant\n", buffer);
            continue;
        }

        /* Operators (Single & Double Character) */
        if (is_operator(ch)) {
            int next_ch = fgetc(fp);
            char op_str[3] = {0};

            if ((ch == '=' && next_ch == '=') ||
                (ch == '!' && next_ch == '=') ||
                (ch == '<' && next_ch == '=') ||
                (ch == '>' && next_ch == '=') ||
                (ch == '+' && next_ch == '+') ||
                (ch == '-' && next_ch == '-')) {
                
                op_str[0] = (char)ch;
                op_str[1] = (char)next_ch;
                op_str[2] = '\0';

                if (ch == '<' || ch == '>' || ch == '=') {
                    printf("%-20s : Relational operator\n", op_str);
                } else {
                    printf("%-20s : Operator\n", op_str);
                }
            } else {
                ungetc(next_ch, fp);
                op_str[0] = (char)ch;
                op_str[1] = '\0';

                if (ch == '=') printf("%-20s : Assignment operator\n", op_str);
                else if (ch == '<' || ch == '>') printf("%-20s : Relational operator\n", op_str);
                else printf("%-20s : Operator\n", op_str);
            }
            continue;
        }

        /* Special Characters / Symbols */
        if (is_special_symbol(ch)) {
            char sym_str[2] = {(char)ch, '\0'};
            printf("%-20s : Special character\n", sym_str);
            continue;
        }
    }
}
