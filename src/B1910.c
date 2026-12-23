#include "common.h"
#include "types.h"

double func_800B0D10_B1910(double x);

double func_800B0D10_B1910(double x) {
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

double func_800B0D98_B1998(double x, double y) {
    if (y == 0.0) {
        return 0.0;
    }
    return x - func_800B0D10_B1910(x / y) * y;
}

double func_800B0DF4_B19F4(double x) {
    double i = func_800B0D10_B1910(x);

    if ((x >= 0.0) & (i != x)) {
        return i + 1.0;
    }
    return i;
}

double func_800B0E70_B1A70(double x) {
    double i = func_800B0D10_B1910(x);

    if ((x < 0.0) & (i != x)) {
        return i - 1.0;
    }
    return i;
}
