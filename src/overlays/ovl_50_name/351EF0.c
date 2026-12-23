#include "common.h"

typedef struct UnkEntry20 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[0x1C];
} UnkEntry20;

// sizeof 0x20
extern UnkEntry20 D_80112640_352EA0_name_50[4];
extern UnkEntry20 D_801126C0_352F20_name_50[4];

void func_80111690_351EF0_name_50(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80112640_352EA0_name_50[i].unk00 = 0;
        D_801126C0_352F20_name_50[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/351EF0", func_801116C8_351F28_name_50);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_50_name/351EF0", func_80111868_3520C8_name_50);
