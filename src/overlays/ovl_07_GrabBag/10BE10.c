#include "common.h"

extern omObjData *D_800F9CE0_FA8E0[];
extern u16 D_800FA606_FB206;

void func_801030F0_10C700_GrabBag(omObjData *);
void func_8010364C_10CC5C_GrabBag(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_80102800_10BE10_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_80102998_10BFA8_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_80102B60_10C170_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_80102D38_10C348_GrabBag);

void func_80103004_10C614_GrabBag(void) {
    s32 i;

    D_800FA606_FB206 = 0;
    for (i = 0; i < 4; i++) {
        D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(3, 16, 0, -1, func_801030F0_10C700_GrabBag);
    }
    for (i = 0; i < 4; i++) {
        D_800F9CE0_FA8E0[D_800FA606_FB206++] = omAddObj(4, 16, 0, -1, func_8010364C_10CC5C_GrabBag);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_801030F0_10C700_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_801032E0_10C8F0_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_8010364C_10CC5C_GrabBag);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", D_8010A530_113B40_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_80103B00_10D110_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_801049F0_10E000_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10BE10", func_80104AA8_10E0B8_GrabBag);
