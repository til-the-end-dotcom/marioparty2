#ifndef _STDLIB_H
#define _STDLIB_H

typedef struct ldiv_t {
    /* 0x00 */ long quot;
    /* 0x04 */ long rem;
} ldiv_t;

typedef struct lldiv_t {
    /* 0x00 */ long long quot;
    /* 0x08 */ long long rem;
} lldiv_t;

ldiv_t ldiv(long num, long denom);
lldiv_t lldiv(long long num, long long denom);

#endif
