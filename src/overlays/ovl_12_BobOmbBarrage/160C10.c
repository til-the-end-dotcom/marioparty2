#include "common.h"
#include "types.h"

typedef struct StormChasersCCC0 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ omObjData *unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} StormChasersCCC0;

extern StormChasersCCC0 D_801092C0_1675E0_BobOmbBarrage;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160C10", func_801028F0_160C10_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160C10", func_80102B2C_160E4C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160C10", func_80102B50_160E70_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160C10", func_80102C04_160F24_BobOmbBarrage);

void func_80102C64_160F84_BobOmbBarrage(void) {
    D_801092C0_1675E0_BobOmbBarrage.unk00 = -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160C10", func_80102C74_160F94_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160C10", func_80102D94_1610B4_BobOmbBarrage);
