/*
 * Name : CHIRAG H K S
 * Project : Lexical Analyzer
 * Date of Submission : 18/08/2026
 */

#include <stdio.h>
#include <stdlib.h>
#include "lex.h"

int main(int argc, char *argv[]) {
    FILE *fp;

    /* Command Line Argument Validation */
    if (argc < 2) {
        printf("Error: Missing input file argument.\n");
        printf("Usage: %s <source_file.c>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'. Please check file existence.\n", argv[1]);
        return 1;
    }

    printf("--- TOKEN STREAM ANALYSIS ---\n");
    process_file(fp);
    printf("-----------------------------\n");

    fclose(fp);
    return 0;
}
