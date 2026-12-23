#include "common.h"

void func_80103A0C_20006C_AbandonShip(omObjData *);
void func_80102F5C_1FF5BC_AbandonShip(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80102800_1FEE60_AbandonShip);

void func_8010292C_1FEF8C_AbandonShip(void) {
    s32 camIndex;

    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 200.0f;
    D_8010274C_10334C.z = -250.0f;
    D_800FD474_FE074.x = -10.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_800FA610_FB210 = 2500.0f;
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(camIndex, 30.0f, 80.0f, 8000.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80102A50_1FF0B0_AbandonShip);

void func_80102EF8_1FF558_AbandonShip(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omSetStatBit(omAddObj(2, 2, 0, -1, func_80102F5C_1FF5BC_AbandonShip), 0xA0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80102F5C_1FF5BC_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80103070_1FF6D0_AbandonShip);

void func_801039B4_200014_AbandonShip(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(2, 2, 2, -1, func_80103A0C_20006C_AbandonShip);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80103A0C_20006C_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80103BDC_20023C_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80104350_2009B0_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_801044E0_200B40_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80104678_200CD8_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80104A8C_2010EC_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80104B54_2011B4_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80104C5C_2012BC_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_801050B8_201718_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_8010547C_201ADC_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105508_201B68_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105590_201BF0_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_801055EC_201C4C_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105754_201DB4_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105A9C_2020FC_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105C88_2022E8_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105EC8_202528_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_80105F38_202598_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_8010642C_202A8C_AbandonShip);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_27_AbandonShip/1FEE60", func_801068F8_202F58_AbandonShip);
