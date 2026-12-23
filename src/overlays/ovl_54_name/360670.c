#include "common.h"

extern Object *D_80103880_3616F0_name_54;
extern s16 D_80103888_3616F8_name_54;
extern s16 D_8010388A_3616FA_name_54;
extern s16 D_8010388E_3616FE_name_54;

void func_80103430_3612A0_name_54(omObjData *);
void func_801036A8_361518_name_54(void);
void func_801037A8_361618_name_54(void);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_54_name/360670", func_80102800_360670_name_54);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_54_name/360670", func_801028B4_360724_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_801037E0_361650_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_801037EC_36165C_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_801037F8_361668_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103804_361674_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103810_361680_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_8010381C_36168C_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103828_361698_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103834_3616A4_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103840_3616B0_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_8010384C_3616BC_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103858_3616C8_name_54);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_54_name/360670", D_80103864_3616D4_name_54);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_54_name/360670", func_80102ACC_36093C_name_54);

void func_80103430_3612A0_name_54(omObjData *arg0) {
    if (func_8008F618_90218() == 0) {
        func_801037A8_361618_name_54();
        func_801036A8_361518_name_54();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80103474_3612E4_name_54(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_8008F624_90224(255, 255, 255);
        InitFadeOut(0, 20);
        obj->func = func_80103430_3612A0_name_54;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_54_name/360670", func_801034C8_361338_name_54);

void func_801036A8_361518_name_54(void) {
    func_8004430C_44F0C(D_80103880_3616F0_name_54);
    func_8005E260_5EE60(D_8010388E_3616FE_name_54);
    SprAnimKill(D_8010388A_3616FA_name_54);
    SprKill(D_80103888_3616F8_name_54);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_54_name/360670", func_801036EC_36155C_name_54);

void func_801037A8_361618_name_54(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}
