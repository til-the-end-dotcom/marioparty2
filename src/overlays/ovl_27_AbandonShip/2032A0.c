#include "common.h"
#include "game/mgplayer.h"

extern s32 D_8010960C_205C6C_AbandonShip;
extern f32 D_800BF7A0_C03A0;

void func_8000C460_D060(void);
void func_80106D04_203364_AbandonShip(omObjData *);

void func_80106C40_2032A0_AbandonShip(void) {
    s32 i;

    D_8010960C_205C6C_AbandonShip = rand8() >> 6;
    func_8000C460_D060();
    D_800BF7A0_C03A0 = 0.5f;
    for (i = 0; i < 4; i++) {
        D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 2, 60, -1, func_80106D04_203364_AbandonShip);
        omSetStatBit(D_800FFFD8_100BD8[i], 0xA0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/2032A0", func_80106D04_203364_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/2032A0", func_80106F5C_2035BC_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/2032A0", func_801089A4_205004_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/2032A0", func_80108AB0_205110_AbandonShip);

void func_80108DF0_205450_AbandonShip(Vec *out, Vec *from, Vec *to) {
    f32 length;

    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    length = out->x * out->x + out->y * out->y;
    length = func_800B1830_B2430(length + out->z * out->z);
    if (length != 0.0f) {
        out->x /= length;
        out->y /= length;
        out->z /= length;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/2032A0", func_80108EA0_205500_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/2032A0", func_80109064_2056C4_AbandonShip);
