#ifndef LEX_H
#define LEX_H

#include <stdio.h>

/* Maximum token size */
#define MAX_TOKEN_LEN 100

/* Function Prototypes */
int is_keyword(const char *str);
int is_operator(char ch);
int is_special_symbol(char ch);
void process_file(FILE *fp);

#endif
