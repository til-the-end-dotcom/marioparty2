#include "common.h"
#include "types.h"

extern u8 D_80102C10_37F290_name_59[512];
extern s16 D_80102BD0_37F250_name_59;
extern s32 D_800F8420_F9020;

void func_80102B78_37F1F8_name_59(omObjData *);
void func_80102BA4_37F224_name_59(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_59_name/37EE80", func_80102830_37EEB0_name_59);

void func_80102918_37EF98_name_59(void) {
    s32 var_s2;
    s32 i, j;

    var_s2 = D_80102BD0_37F250_name_59;
    D_800F8420_F9020 = 15;

    for (i = 0; i < 16 && (i * 8) < ARRAY_COUNT(D_80102C10_37F290_name_59); i++) {
        sprintf(D_80101080_101C80, "%3X:", var_s2);
        DrawDebugText(40, (i * 10 + 48), D_80101080_101C80);
        for (j = 0; j < 8; j++) {
            sprintf(D_80101080_101C80, "%02X", D_80102C10_37F290_name_59[var_s2 + j]);
            DrawDebugText((j * 24 + 80), (i * 10 + 48), D_80101080_101C80);
        }
        var_s2 += 8;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_59_name/37EE80", func_80102A34_37F0B4_name_59);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_59_name/37EE80", func_80102ACC_37F14C_name_59);

void func_80102B78_37F1F8_name_59(omObjData *arg0) {
    if (D_801011FC_101DFC != 0) {
        omOvlReturnEx(1);
    }
}

void func_80102BA4_37F224_name_59(s16 arg0) {
}
