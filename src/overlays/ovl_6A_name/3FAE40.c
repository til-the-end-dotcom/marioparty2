#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_801064B2_3FEAF2_name_6A;
extern Vec D_8010651C_3FEB5C_name_6A;
extern Vec D_80106528_3FEB68_name_6A;
extern Vec D_80106534_3FEB74_name_6A;
extern Vec D_80106540_3FEB80_name_6A;
extern Vec D_8010654C_3FEB8C_name_6A;
extern s8 D_80106465_3FEAA5_name_6A[];
extern Process *D_80106558_3FEB98_name_6A;
extern Process *D_8010655C_3FEB9C_name_6A;
extern Object *D_80106560_3FEBA0_name_6A;
extern Object *D_80106564_3FEBA4_name_6A;
extern Object *D_80106568_3FEBA8_name_6A;
extern RuleWin D_80106478_3FEAB8_name_6A[7];
extern UnkBoard8 *D_80106494_3FEAD4_name_6A;

void func_801030B8_3FB6F8_name_6A(s32);
void func_80102CE4_3FB324_name_6A(void);
void func_80103284_3FB8C4_name_6A(void);
void func_80105EF8_3FE538_name_6A(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80102830_3FAE70_name_6A);

s32 func_8010288C_3FAECC_name_6A(s32 arg0) {
    return D_80106465_3FEAA5_name_6A[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_801028D0_3FAF10_name_6A);

void func_80102C88_3FB2C8_name_6A(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106478_3FEAB8_name_6A[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106494_3FEAD4_name_6A);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", D_80106424_3FEA64_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80102CE4_3FB324_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_801030B8_3FB6F8_name_6A);

void func_801031D0_3FB810_name_6A(void) {
    D_800FD8AA_FE4AA = 6;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x6A, 1, 0x192);
}

void func_8010320C_3FB84C_name_6A(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075424_76024(39);
    func_80075424_76024(40);
    func_80075424_76024(41);
    func_80075424_76024(42);
    func_80075424_76024(43);
    func_80075424_76024(44);
    func_800753D4_75FD4(38);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80103284_3FB8C4_name_6A);

void func_80103310_3FB950_name_6A(void) {
    func_80103284_3FB8C4_name_6A();
    func_80074DB8_759B8(0);
    PlayMusic(78);
}

void func_8010333C_3FB97C_name_6A(void) {
    func_80073410_74010(30);
    func_801030B8_3FB6F8_name_6A(30);
}

void func_80103360_3FB9A0_name_6A(void) {
    func_80073410_74010(31);
    func_801030B8_3FB6F8_name_6A(31);
}

void func_80103384_3FB9C4_name_6A(void) {
    func_80073410_74010(32);
    func_801030B8_3FB6F8_name_6A(32);
}

void func_801033A8_3FB9E8_name_6A(void) {
    func_80073410_74010(33);
    func_801030B8_3FB6F8_name_6A(33);
}

void func_801033CC_3FBA0C_name_6A(void) {
    func_80073410_74010(34);
    func_801030B8_3FB6F8_name_6A(34);
}

void func_801033F0_3FBA30_name_6A(void) {
    func_80073410_74010(35);
    func_801030B8_3FB6F8_name_6A(35);
}

void func_80103414_3FBA54_name_6A(void) {
    func_80073410_74010(-2);
    func_80102CE4_3FB324_name_6A();
}

void func_80103438_3FBA78_name_6A(void) {
    func_80074FAC_75BAC(7, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80103460_3FBAA0_name_6A);

void func_80104224_3FC864_name_6A(void) {
    func_8008CCA8_8D8A8(D_801064B2_3FEAF2_name_6A);
}

void func_80104244_3FC884_name_6A(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_8010651C_3FEB5C_name_6A, &D_80106528_3FEB68_name_6A, &D_80106534_3FEB74_name_6A);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106540_3FEB80_name_6A, &D_8010654C_3FEB8C_name_6A);
}

void func_801042AC_3FC8EC_name_6A(void) {
    while (1) {
        func_80104244_3FC884_name_6A();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", D_80106428_3FEA68_name_6A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", D_80106430_3FEA70_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_801042D8_3FC918_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_801046D8_3FCD18_name_6A);

void func_801049A4_3FCFE4_name_6A(void) {
    omDelPrcObj(D_80106558_3FEB98_name_6A);
    omDelPrcObj(D_8010655C_3FEB9C_name_6A);
    func_8004430C_44F0C(D_80106560_3FEBA0_name_6A);
    func_8004430C_44F0C(D_80106564_3FEBA4_name_6A);
    func_8004430C_44F0C(D_80106568_3FEBA8_name_6A);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_801049F4_3FD034_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80104A60_3FD0A0_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80104BA8_3FD1E8_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80104D28_3FD368_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80104EA8_3FD4E8_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105530_3FDB70_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105808_3FDE48_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105988_3FDFC8_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105B38_3FE178_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105D14_3FE354_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105DE0_3FE420_name_6A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80105EF8_3FE538_name_6A);

void func_801060F8_3FE738_name_6A(void) {
    func_80103284_3FB8C4_name_6A();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105EF8_3FE538_name_6A, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6A_name/3FAE40", func_80106134_3FE774_name_6A);
