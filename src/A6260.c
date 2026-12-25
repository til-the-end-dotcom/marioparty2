/* libultra: libc/sprintf.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "gcc/string.h"
#include "xstdio.h"

static char *proutSprintf(char *dst, const char *src, unsigned int count);

int sprintf(char *dst, const char *fmt, ...) {
    s32 ans;
    va_list ap;
    va_start(ap, fmt);
    ans = _Printf(proutSprintf, dst, fmt, ap);
    if (ans >= 0) {
        dst[ans] = 0;
    }
    return ans;
}

// Output function of sprintf.
char *proutSprintf(char *dst, const char *src, unsigned int count) {
    return (char *)memcpy(dst, src, count) + count;
}
