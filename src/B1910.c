/* KMC C library: fmod.c (Mario Party 3: src/libkmc). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

double __fint(double x);

// Drop the fraction of a double.
double __fint(double x) {
    union {
        double d;
        s64 l;
        struct {
            u32 hi;
            u32 lo;
        } w;
    } u;
    int e;

    u.d = x;
    e = ((u.w.hi >> 20) & 0x7FF) - 0x3FF;
    if (e < 0) {
        return 0.0;
    }
    u.l &= (s64)0x8000000000000000LL >> (e + 11);
    return u.d;
}

// Remainder of x / y, or 0 if y is 0.
double fmod(double x, double y) {
    if (y == 0.0) {
        return 0.0;
    }
    return x - __fint(x / y) * y;
}

// Round up.
double ceil(double x) {
    double i = __fint(x);

    if ((x >= 0.0) & (i != x)) {
        return i + 1.0;
    }
    return i;
}

// Round down.
double kmc_floor(double x) {
    double i = __fint(x);

    if ((x < 0.0) & (i != x)) {
        return i - 1.0;
    }
    return i;
}
