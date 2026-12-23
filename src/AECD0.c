#include "common.h"
#define VI_STATE_BLACK 0x20
typedef struct
{
    /* 0x0 */ f32 factor;
    /* 0x4 */ u16 offset;
    /* 0x8 */ u32 scale;
} __OSViScale;
typedef struct
{
    /* 0x0 */ u16 state;
    /* 0x2 */ u16 retraceCount;
    /* 0x4 */ void *framep;
    /* 0x8 */ OSViMode *modep;
    /* 0xC */ u32 control;
    /* 0x10 */ OSMesgQueue *msgq;
    /* 0x14 */ OSMesg msg;
    /* 0x18 */ __OSViScale x;
    /* 0x24 */ __OSViScale y;
} __OSViContext;
extern void func_800A5530_A6130(void *, int);
extern __OSViContext D_800CF3C0_CFFC0[2];
extern __OSViContext *D_800CF420_D0020;
extern __OSViContext *D_800CF424_D0024;
extern s32 D_80000300;
extern OSViMode D_800CF480_D0080;
extern OSViMode D_800CF4D0_D00D0;
extern OSViMode D_800CF430_D0030;
void __osViSwapContext(void);

void __osViInit(void) {
    func_800A5530_A6130(D_800CF3C0_CFFC0, sizeof(D_800CF3C0_CFFC0));
    D_800CF420_D0020 = &D_800CF3C0_CFFC0[0];
    D_800CF424_D0024 = &D_800CF3C0_CFFC0[1];
    D_800CF424_D0024->retraceCount = 1;
    D_800CF420_D0020->retraceCount = 1;
    D_800CF424_D0024->framep = (void *)K0BASE;
    D_800CF420_D0020->framep = (void *)K0BASE;
    if (D_80000300 == OS_TV_PAL) {
        D_800CF424_D0024->modep = &D_800CF480_D0080;
    } else if (D_80000300 == OS_TV_MPAL) {
        D_800CF424_D0024->modep = &D_800CF4D0_D00D0;
    } else {
        D_800CF424_D0024->modep = &D_800CF430_D0030;
    }
    D_800CF424_D0024->state = VI_STATE_BLACK;
    D_800CF424_D0024->control = D_800CF424_D0024->modep->comRegs.ctrl;
    while (IO_READ(VI_CURRENT_REG) > 10) {
    }
    IO_WRITE(VI_CONTROL_REG, 0);
    __osViSwapContext();
}
