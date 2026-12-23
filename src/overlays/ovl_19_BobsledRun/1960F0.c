#include "common.h"
#include "types.h"

typedef struct BobsledStickWork {
    /* 0x00 */ char unk_00[0x74];
    /* 0x74 */ s32 history[6]; // stick x in the upper half, y in the lower half
} BobsledStickWork;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107550_1960F0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_801075C8_196168_BobsledRun);

s32 func_80107720_1962C0_BobsledRun(omObjData *obj) {
    BobsledStickWork *work = obj->data;
    s32 sumX;
    s16 sumY;
    s16 x;
    u8 i;

    sumY = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->history[i] >> 16;
        sumY += work->history[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumY /= 6;
    return (x << 16) | (sumY & 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_801077A4_196344_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107920_1964C0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107C6C_19680C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107CF4_196894_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107E38_1969D8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107EA4_196A44_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010982C_1983CC_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80109D94_198934_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80109F78_198B18_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010A3AC_198F4C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010A648_1991E8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010A840_1993E0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010AB30_1996D0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010AC18_1997B8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010ADD8_199978_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010AF5C_199AFC_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010B630_19A1D0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010BD18_19A8B8_BobsledRun);
