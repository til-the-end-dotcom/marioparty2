#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_801065A6_3F7186_name_68;
extern Vec D_8010660C_3F71EC_name_68;
extern Vec D_80106618_3F71F8_name_68;
extern Vec D_80106624_3F7204_name_68;
extern Vec D_80106630_3F7210_name_68;
extern Vec D_8010663C_3F721C_name_68;
extern Object *D_801065A0_3F7180_name_68[];
extern s8 D_80106555_3F7135_name_68[];
extern Process *D_80106648_3F7228_name_68;
extern Process *D_8010664C_3F722C_name_68;
extern Object *D_80106650_3F7230_name_68;
extern Object *D_80106654_3F7234_name_68;
extern Object *D_80106658_3F7238_name_68;
extern RuleWin D_80106568_3F7148_name_68[7];
extern UnkBoard8 *D_80106584_3F7164_name_68;

void func_801030B8_3F3C98_name_68(s32);
void func_80102CE4_3F38C4_name_68(void);
void func_80103284_3F3E64_name_68(void);
void func_80105FE4_3F6BC4_name_68(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);
void func_80103344_3F3F24_name_68(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80102830_3F3410_name_68);

s32 func_8010288C_3F346C_name_68(s32 arg0) {
    return D_80106555_3F7135_name_68[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_801028D0_3F34B0_name_68);

void func_80102C88_3F3868_name_68(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106568_3F7148_name_68[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106584_3F7164_name_68);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_68_name/3F33E0", D_80106514_3F70F4_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80102CE4_3F38C4_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_801030B8_3F3C98_name_68);

void func_801031D0_3F3DB0_name_68(void) {
    D_800FD8AA_FE4AA = 4;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x68, 1, 0x192);
}

void func_8010320C_3F3DEC_name_68(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075424_76024(27);
    func_80075424_76024(28);
    func_80075424_76024(29);
    func_80075424_76024(30);
    func_80075424_76024(31);
    func_80075424_76024(32);
    func_800753D4_75FD4(26);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80103284_3F3E64_name_68);

void func_80103318_3F3EF8_name_68(void) {
    func_80103284_3F3E64_name_68();
    func_80074DB8_759B8(0);
    PlayMusic(76);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80103344_3F3F24_name_68);

void func_801033D4_3F3FB4_name_68(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        D_801065A0_3F7180_name_68[i] = NULL;
        func_80103344_3F3F24_name_68(i);
    }
}

void func_80103428_3F4008_name_68(void) {
    func_80073410_74010(18);
    func_801030B8_3F3C98_name_68(18);
}

void func_8010344C_3F402C_name_68(void) {
    func_80073410_74010(19);
    func_801030B8_3F3C98_name_68(19);
}

void func_80103470_3F4050_name_68(void) {
    func_80073410_74010(20);
    func_801030B8_3F3C98_name_68(20);
}

void func_80103494_3F4074_name_68(void) {
    func_80073410_74010(21);
    func_801030B8_3F3C98_name_68(21);
}

void func_801034B8_3F4098_name_68(void) {
    func_80073410_74010(22);
    func_801030B8_3F3C98_name_68(22);
}

void func_801034DC_3F40BC_name_68(void) {
    func_80073410_74010(23);
    func_801030B8_3F3C98_name_68(23);
}

void func_80103500_3F40E0_name_68(void) {
    func_80073410_74010(-2);
    func_80102CE4_3F38C4_name_68();
}

void func_80103524_3F4104_name_68(void) {
    func_80074FAC_75BAC(5, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_8010354C_3F412C_name_68);

void func_80104310_3F4EF0_name_68(void) {
    func_8008CCA8_8D8A8(D_801065A6_3F7186_name_68);
}

void func_80104330_3F4F10_name_68(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_8010660C_3F71EC_name_68, &D_80106618_3F71F8_name_68, &D_80106624_3F7204_name_68);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106630_3F7210_name_68, &D_8010663C_3F721C_name_68);
}

void func_80104398_3F4F78_name_68(void) {
    while (1) {
        func_80104330_3F4F10_name_68();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_68_name/3F33E0", D_80106518_3F70F8_name_68);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_68_name/3F33E0", D_80106520_3F7100_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_801043C4_3F4FA4_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_801047C4_3F53A4_name_68);

void func_80104A90_3F5670_name_68(void) {
    omDelPrcObj(D_80106648_3F7228_name_68);
    omDelPrcObj(D_8010664C_3F722C_name_68);
    func_8004430C_44F0C(D_80106650_3F7230_name_68);
    func_8004430C_44F0C(D_80106654_3F7234_name_68);
    func_8004430C_44F0C(D_80106658_3F7238_name_68);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80104AE0_3F56C0_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80104B4C_3F572C_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80104C94_3F5874_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80104E14_3F59F4_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80104F94_3F5B74_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_8010561C_3F61FC_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_801058F4_3F64D4_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80105A74_3F6654_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80105C24_3F6804_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80105E00_3F69E0_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80105ECC_3F6AAC_name_68);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80105FE4_3F6BC4_name_68);

void func_801061E4_3F6DC4_name_68(void) {
    func_80103284_3F3E64_name_68();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105FE4_3F6BC4_name_68, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_68_name/3F33E0", func_80106220_3F6E00_name_68);
