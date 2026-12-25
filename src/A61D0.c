/* libultra: libc/string.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Finds a character in a string.
char *strchr(const char *s, int c) {
    const char ch = c;
    while (*s != ch) {
        if (*s == 0) {
            return NULL;
        }
        s++;
    }
    return (char *)s;
}

// Length of a string.
unsigned int strlen(const char *s) {
    const char *sc = s;
    while (*sc != 0) {
        sc++;
    }
    return sc - s;
}

void *memcpy(void *s1, const void *s2, unsigned int n) {
    char *su1 = (char *)s1;
    const char *su2 = (const char *)s2;
    while (n > 0) {
        *su1 = *su2;
        su1++;
        su2++;
        n--;
    }
    return s1;
}
