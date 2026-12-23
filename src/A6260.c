#include "common.h"
#include "types.h"
#include "xstdio.h"

static char *func_800A56B8_A62B8(char *dst, const char *src, unsigned int count);

int sprintf(char *dst, const char *fmt, ...) {
    s32 ans;
    va_list ap;
    va_start(ap, fmt);
    ans = _Printf(func_800A56B8_A62B8, dst, fmt, ap);
    if (ans >= 0) {
        dst[ans] = 0;
    }
    return ans;
}

char *func_800A56B8_A62B8(char *dst, const char *src, unsigned int count) {
    return (char *)memcpy((u8 *)dst, (u8 *)src, count) + count;
}
