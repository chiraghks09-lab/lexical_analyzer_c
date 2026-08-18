#include <stdio.h>

// This is a single-line comment to verify comment skipping

/* 
 * This is a multi-line comment.
 * It contains operators like <=, ==, and string-like tokens "ignored" inside comments.
 */

int main() {
    // Testing string literal with embedded comparison symbols
    char str1[] = "hello world <= world";
    
    // Testing string literal with escaped quotes inside
    char str2[] = "Testing \"escaped quotes\" inside string";

    int count = 42;
    if (count <= 100) {
        printf("%s\n", str1);
    }

    return 0;
}
