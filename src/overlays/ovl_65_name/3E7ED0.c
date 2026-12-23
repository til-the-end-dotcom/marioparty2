#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern Object *D_80106530_3EBC00_name_65[];
extern s8 D_800FD8AA_FE4AA;
extern s16 D_80106536_3EBC06_name_65;
extern Vec D_8010659C_3EBC6C_name_65;
extern Vec D_801065A8_3EBC78_name_65;
extern Vec D_801065B4_3EBC84_name_65;
extern Vec D_801065C0_3EBC90_name_65;
extern Vec D_801065CC_3EBC9C_name_65;
extern s8 D_801064E5_3EBBB5_name_65[];
extern Process *D_801065D8_3EBCA8_name_65;
extern Process *D_801065DC_3EBCAC_name_65;
extern Object *D_801065E0_3EBCB0_name_65;
extern Object *D_801065E4_3EBCB4_name_65;
extern Object *D_801065E8_3EBCB8_name_65;
extern RuleWin D_801064F8_3EBBC8_name_65[7];
extern UnkBoard8 *D_80106514_3EBBE4_name_65;

void func_801030B8_3E8788_name_65(s32);
void func_80102CE4_3E83B4_name_65(void);
void func_8010327C_3E894C_name_65(void);
void func_80105FB8_3EB688_name_65(void);
void func_8010333C_3E8A0C_name_65(s16 arg0);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80102830_3E7F00_name_65);

s32 func_8010288C_3E7F5C_name_65(s32 arg0) {
    return D_801064E5_3EBBB5_name_65[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_801028D0_3E7FA0_name_65);

void func_80102C88_3E8358_name_65(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_801064F8_3EBBC8_name_65[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106514_3EBBE4_name_65);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", D_801064A4_3EBB74_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80102CE4_3E83B4_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_801030B8_3E8788_name_65);

void func_801031D0_3E88A0_name_65(void) {
    D_800FD8AA_FE4AA = 1;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x65, 1, 0x192);
}

void func_8010320C_3E88DC_name_65(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075424_76024(13);
    func_80075424_76024(14);
    func_80075424_76024(15);
    func_80075424_76024(16);
    func_80075424_76024(17);
    func_800753D4_75FD4(12);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_8010327C_3E894C_name_65);

void func_80103310_3E89E0_name_65(void) {
    func_8010327C_3E894C_name_65();
    func_80074DB8_759B8(0);
    PlayMusic(73);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_8010333C_3E8A0C_name_65);

void func_801033CC_3E8A9C_name_65(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        D_80106530_3EBC00_name_65[i] = NULL;
        func_8010333C_3E8A0C_name_65(i);
    }
}

void func_80103420_3E8AF0_name_65(void) {
    func_80073410_74010(4);
    func_801030B8_3E8788_name_65(4);
}

void func_80103444_3E8B14_name_65(void) {
    func_80073410_74010(5);
    func_801030B8_3E8788_name_65(5);
}

void func_80103468_3E8B38_name_65(void) {
    func_80073410_74010(6);
    func_801030B8_3E8788_name_65(6);
}

void func_8010348C_3E8B5C_name_65(void) {
    func_80073410_74010(7);
    func_801030B8_3E8788_name_65(7);
}

void func_801034B0_3E8B80_name_65(void) {
    func_80073410_74010(8);
    func_801030B8_3E8788_name_65(8);
}

void func_801034D4_3E8BA4_name_65(void) {
    func_80073410_74010(-2);
    func_80102CE4_3E83B4_name_65();
}

void func_801034F8_3E8BC8_name_65(void) {
    func_80074FAC_75BAC(2, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80103520_3E8BF0_name_65);

void func_801042E4_3E99B4_name_65(void) {
    func_8008CCA8_8D8A8(D_80106536_3EBC06_name_65);
}

void func_80104304_3E99D4_name_65(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_8010659C_3EBC6C_name_65, &D_801065A8_3EBC78_name_65, &D_801065B4_3EBC84_name_65);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_801065C0_3EBC90_name_65, &D_801065CC_3EBC9C_name_65);
}

void func_8010436C_3E9A3C_name_65(void) {
    while (1) {
        func_80104304_3E99D4_name_65();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", D_801064A8_3EBB78_name_65);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", D_801064B0_3EBB80_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104398_3E9A68_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104798_3E9E68_name_65);

void func_80104A64_3EA134_name_65(void) {
    omDelPrcObj(D_801065D8_3EBCA8_name_65);
    omDelPrcObj(D_801065DC_3EBCAC_name_65);
    func_8004430C_44F0C(D_801065E0_3EBCB0_name_65);
    func_8004430C_44F0C(D_801065E4_3EBCB4_name_65);
    func_8004430C_44F0C(D_801065E8_3EBCB8_name_65);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104AB4_3EA184_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104B20_3EA1F0_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104C68_3EA338_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104DE8_3EA4B8_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80104F68_3EA638_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_801055F0_3EACC0_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_801058C8_3EAF98_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80105A48_3EB118_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80105BF8_3EB2C8_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80105DD4_3EB4A4_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80105EA0_3EB570_name_65);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_80105FB8_3EB688_name_65);

void func_801061B8_3EB888_name_65(void) {
    func_8010327C_3E894C_name_65();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105FB8_3EB688_name_65, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_65_name/3E7ED0", func_801061F4_3EB8C4_name_65);
