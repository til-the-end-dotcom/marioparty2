#include "common.h"

#define BUFF_LEN 0x18

#define FLAGS_MINUS 4

#define FLAGS_ZERO 16

typedef struct {
    /* 0x0 */ union {
        /* 0x0 */ long long ll;
        /* 0x0 */ double ld;
    } v;
    /* 0x8 */ char* s;
    /* 0xC */ int n0;
    /* 0x10 */ int nz0;
    /* 0x14 */ int n1;
    /* 0x18 */ int nz1;
    /* 0x1C */ int n2;
    /* 0x20 */ int nz2;
    /* 0x24 */ int prec;
    /* 0x28 */ int width;
    /* 0x2C */ unsigned int nchar;
    /* 0x30 */ unsigned int flags;
    /* 0x34 */ char qual;
} _Pft;

typedef struct lldiv_t
{
    long long quot;
    long long rem;
} lldiv_t;

extern char D_800CF530_D0130[];
extern char D_800CF544_D0144[];

void _Litob(_Pft *args, char type);
lldiv_t lldiv(long long num, long long denom);
short func_800AFF0C_B0B0C(short *pex, void *px);

INCLUDE_ASM("asm/nonmatchings/B0360", bcmp);

void _Litob(_Pft *args, char type) {
    char buff[BUFF_LEN];
    const char *digs;
    int base;
    int i;
    unsigned long long ullval;

    digs = (type == 'X') ? D_800CF544_D0144 : D_800CF530_D0130;
    base = (type == 'o') ? 8 : ((type != 'x' && type != 'X') ? 10 : 16);
    i = BUFF_LEN;
    ullval = args->v.ll;

    if ((type == 'd' || type == 'i') && args->v.ll < 0) {
        ullval = -ullval;
    }

    if (ullval != 0 || args->prec != 0) {
        buff[--i] = digs[ullval % base];
    }

    args->v.ll = ullval / base;

    while (args->v.ll > 0 && i > 0) {
        lldiv_t qr = lldiv(args->v.ll, base);
        args->v.ll = qr.quot;
        buff[--i] = digs[qr.rem];
    }

    args->n1 = BUFF_LEN - i;
    func_800A5634_A6234(args->s, buff + i, args->n1);

    if (args->n1 < args->prec) {
        args->nz0 = args->prec - args->n1;
    }

    if (args->prec < 0 && (args->flags & (FLAGS_ZERO | FLAGS_MINUS)) == FLAGS_ZERO) {
        if ((i = args->width - args->n0 - args->nz0 - args->n1) > 0) {
            args->nz0 += i;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/B0360", D_800D4970_D5570);

INCLUDE_RODATA("asm/nonmatchings/B0360", D_800D49B8_D55B8);

INCLUDE_RODATA("asm/nonmatchings/B0360", D_800D49BC_D55BC);

INCLUDE_ASM("asm/nonmatchings/B0360", _Ldtob);

short func_800AFF0C_B0B0C(short *pex, void *px) {
    unsigned short *ps = (unsigned short *)px;
    short xchar = (ps[0] & 0x7FF0) >> 4;

    if (xchar == 0x7FF) {
        *pex = 0;
        return (ps[0] & 0xF || ps[1] || ps[2] || ps[3]) ? 2 : 1;
    } else if (0 < xchar) {
        ps[0] = (ps[0] & ~0x7FF0) | 0x3FF0;
        *pex = xchar - 0x3FE;
        return -1;
    } else if (0 > xchar) {
        return 2;
    } else {
        *pex = 0;
        return 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/B0360", _Genld);
