#include "common.h"
#include "types.h"

extern u8 D_800F921C_F9E1C;
extern u8 D_800F921D_F9E1D;
extern u8 D_800F921E_F9E1E;
extern u8 D_800F921F_F9E1F;
extern u8 D_800F9220_F9E20;
extern u8 D_800FCE0C_FDA0C;
extern u8 D_800FCE0D_FDA0D;
extern u8 D_800FCE0E_FDA0E;
extern u8 D_800FCE0F_FDA0F;
extern u8 D_800FCE10_FDA10;
void osUnmapTLBAll(void);
extern u32 D_80101634_102234;

typedef struct {
    u32 inst1;
    u32 inst2;
    u32 inst3;
    u32 inst4;
} __osExceptionVector;
void __osSetSR(u32 value);
u32 func_800ADD60_AE960(void);
void func_800ADD70_AE970(u32 value);
void __osSetWatchLo(u32 value);
s32 __osSpRawReadIo(u32 devAddr, u32 *data);
s32 __osSpRawWriteIo(u32 devAddr, u32 data);
extern __osExceptionVector __osExceptionPreamble[];
extern u64 D_800CF0A0_CFCA0;
extern s32 D_8000030C;
extern void func_800A5530_A6130(void *, int);
extern u8 D_8000031C[];
extern s32 D_80000300;
extern u32 D_800CF0A8_CFCA8;
u32 __osGetCause(void);

u32 func_800A7CA0_A88A0(void) {
    vu32 *ptr;
    u32 size = 0x400000;
    u32 data0;
    u32 data1;

    while (size < 0x800000) {
        ptr = (vu32 *)(0xA0000000 + size);
        data0 = *ptr;
        data1 = ptr[0x100000 / 4 - 1];
        *ptr ^= ~0;
        ptr[0x100000 / 4 - 1] ^= ~0;
        if ((*ptr != (data0 ^ ~0)) || (ptr[0x100000 / 4 - 1] != (data1 ^ ~0))) {
            return size;
        }
        *ptr = data0;
        ptr[0x100000 / 4 - 1] = data1;
        size += 0x100000;
    }
    return size;
}

void __osInitialize_common(void) {
    u32 pifdata;

    D_80101634_102234 = 1;
    __osSetSR(func_800ADD60_AE960() | 0x20000000);
    func_800ADD70_AE970(0x01000800);
    __osSetWatchLo(0x04900000);
    while (__osSpRawReadIo(0x1FC007FC, &pifdata)) {
    }
    while (__osSpRawWriteIo(0x1FC007FC, pifdata | 8)) {
    }
    *(__osExceptionVector *)0x80000000 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000080 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000100 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000180 = *__osExceptionPreamble;
    osWritebackDCache((void *)0x80000000, 0x190);
    osInvalICache((void *)0x80000000, 0x190);
    createSpeedParam();
    osUnmapTLBAll();
    osMapTLBRdb();
    D_800CF0A0_CFCA0 = D_800CF0A0_CFCA0 * 3 / 4;
    if (D_8000030C == 0) {
        func_800A5530_A6130(D_8000031C, 0x40);
    }
    if (D_80000300 == 0) {
        D_800CF0A8_CFCA8 = 49656530;
    } else if (D_80000300 == 2) {
        D_800CF0A8_CFCA8 = 48628316;
    } else {
        D_800CF0A8_CFCA8 = 48681812;
    }
    if (__osGetCause() & 0x1000) {
        while (TRUE) {
        }
    }
    *(vu32 *)0xA4500008 = 1;
    *(vu32 *)0xA4500010 = 0x3FFF;
    *(vu32 *)0xA4500014 = 0xF;
}

void createSpeedParam(void) {
    D_800FCE0C_FDA0C = 7;
    D_800FCE0D_FDA0D = *(vu32 *)0xA4600014;
    D_800FCE10_FDA10 = *(vu32 *)0xA4600018;
    D_800FCE0E_FDA0E = *(vu32 *)0xA460001C;
    D_800FCE0F_FDA0F = *(vu32 *)0xA4600020;
    D_800F921C_F9E1C = 7;
    D_800F921D_F9E1D = *(vu32 *)0xA4600024;
    D_800F9220_F9E20 = *(vu32 *)0xA4600028;
    D_800F921E_F9E1E = *(vu32 *)0xA460002C;
    D_800F921F_F9E1F = *(vu32 *)0xA4600030;
}
