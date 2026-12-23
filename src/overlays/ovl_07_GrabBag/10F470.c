#include "common.h"
#include "game/mgplayer.h"

extern s32 D_8010A7E0_113DF0_GrabBag;
extern f32 D_800BF7A0_C03A0;

void func_8000C460_D060(void);
void func_80105F4C_10F55C_GrabBag(omObjData *);
void func_80109940_112F50_GrabBag(omObjData *);

void func_80105E60_10F470_GrabBag(void) {
    s32 i;

    D_8010A7E0_113DF0_GrabBag = rand8() & 3;
    func_8000C460_D060();
    D_800BF7A0_C03A0 = 0.2f;
    D_800FC87A_FD47A = 0;
    for (i = 0; i < 4; i++) {
        D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(2, 11, 50, -1, func_80105F4C_10F55C_GrabBag);
        omSetStatBit(D_800FFFD8_100BD8[i], 0xA0);
    }
    omAddObj(2, 0, 0, -1, func_80109940_112F50_GrabBag);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80105F4C_10F55C_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80106624_10FC34_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80106C40_110250_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80106DD0_1103E0_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80106E38_110448_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80106F00_110510_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801076A0_110CB0_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801077E8_110DF8_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80107F10_111520_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_8010866C_111C7C_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801086F8_111D08_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801087B8_111DC8_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801089DC_111FEC_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80108C38_112248_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80108E94_1124A4_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80108F7C_11258C_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80109210_112820_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80109388_112998_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_8010946C_112A7C_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801095B8_112BC8_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_801096E0_112CF0_GrabBag);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", D_8010A644_113C54_GrabBag);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", D_8010A654_113C64_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80109940_112F50_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_80109CE8_1132F8_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_8010A108_113718_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_8010A1EC_1137FC_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_07_GrabBag/10F470", func_8010A2CC_1138DC_GrabBag);
