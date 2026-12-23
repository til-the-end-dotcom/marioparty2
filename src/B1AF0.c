#include "common.h"

void *func_800B0EF0_B1AF0(void *dst, int c, unsigned int n) {
    u8 *p;
    unsigned int words;

    if (n != 0) {
        c &= 0xFF;
        c |= c << 8;
        c |= c << 16;
        p = dst;
        if ((u32)dst & 1) {
            *p++ = c;
            n--;
        }
        if (n >= 2 && ((u32)p & 2)) {
            *(u16 *)p = c;
            p += 2;
            n -= 2;
        }
        words = n >> 2;
        while (words--) {
            *(u32 *)p = c;
            p += 4;
        }
        if (n & 2) {
            *(u16 *)p = c;
            p += 2;
        }
        if (n & 1) {
            *p = c;
        }
    }
    return dst;
}

void func_800B0F90_B1B90(void *dst, unsigned int n, int c) {
    func_800B0EF0_B1AF0(dst, c, n);
}
