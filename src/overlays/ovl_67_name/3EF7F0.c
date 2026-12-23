#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_80106442_3F3432_name_67;
extern Vec D_801064AC_3F349C_name_67;
extern Vec D_801064B8_3F34A8_name_67;
extern Vec D_801064C4_3F34B4_name_67;
extern Vec D_801064D0_3F34C0_name_67;
extern Vec D_801064DC_3F34CC_name_67;
extern s8 D_801063F5_3F33E5_name_67[];
extern Process *D_801064E8_3F34D8_name_67;
extern Process *D_801064EC_3F34DC_name_67;
extern Object *D_801064F0_3F34E0_name_67;
extern Object *D_801064F4_3F34E4_name_67;
extern Object *D_801064F8_3F34E8_name_67;
extern RuleWin D_80106408_3F33F8_name_67[7];
extern UnkBoard8 *D_80106424_3F3414_name_67;

void func_801030B8_3F00A8_name_67(s32);
void func_80102CE4_3EFCD4_name_67(void);
void func_8010327C_3F026C_name_67(void);
void func_80105ECC_3F2EBC_name_67(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80102830_3EF820_name_67);

s32 func_8010288C_3EF87C_name_67(s32 arg0) {
    return D_801063F5_3F33E5_name_67[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_801028D0_3EF8C0_name_67);

void func_80102C88_3EFC78_name_67(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106408_3F33F8_name_67[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106424_3F3414_name_67);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", D_801063B4_3F33A4_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80102CE4_3EFCD4_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_801030B8_3F00A8_name_67);

void func_801031D0_3F01C0_name_67(void) {
    D_800FD8AA_FE4AA = 3;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x67, 1, 0x192);
}

void func_8010320C_3F01FC_name_67(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075424_76024(22);
    func_80075424_76024(23);
    func_80075424_76024(24);
    func_80075424_76024(25);
    func_80075424_76024(26);
    func_800753D4_75FD4(21);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_8010327C_3F026C_name_67);

void func_80103308_3F02F8_name_67(void) {
    func_8010327C_3F026C_name_67();
    func_80074DB8_759B8(0);
    PlayMusic(75);
}

void func_80103334_3F0324_name_67(void) {
    func_80073410_74010(13);
    func_801030B8_3F00A8_name_67(13);
}

void func_80103358_3F0348_name_67(void) {
    func_80073410_74010(14);
    func_801030B8_3F00A8_name_67(14);
}

void func_8010337C_3F036C_name_67(void) {
    func_80073410_74010(15);
    func_801030B8_3F00A8_name_67(15);
}

void func_801033A0_3F0390_name_67(void) {
    func_80073410_74010(16);
    func_801030B8_3F00A8_name_67(16);
}

void func_801033C4_3F03B4_name_67(void) {
    func_80073410_74010(17);
    func_801030B8_3F00A8_name_67(17);
}

void func_801033E8_3F03D8_name_67(void) {
    func_80073410_74010(-2);
    func_80102CE4_3EFCD4_name_67();
}

void func_8010340C_3F03FC_name_67(void) {
    func_80074FAC_75BAC(4, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80103434_3F0424_name_67);

void func_801041F8_3F11E8_name_67(void) {
    func_8008CCA8_8D8A8(D_80106442_3F3432_name_67);
}

void func_80104218_3F1208_name_67(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_801064AC_3F349C_name_67, &D_801064B8_3F34A8_name_67, &D_801064C4_3F34B4_name_67);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_801064D0_3F34C0_name_67, &D_801064DC_3F34CC_name_67);
}

void func_80104280_3F1270_name_67(void) {
    while (1) {
        func_80104218_3F1208_name_67();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", D_801063B8_3F33A8_name_67);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", D_801063C0_3F33B0_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_801042AC_3F129C_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_801046AC_3F169C_name_67);

void func_80104978_3F1968_name_67(void) {
    omDelPrcObj(D_801064E8_3F34D8_name_67);
    omDelPrcObj(D_801064EC_3F34DC_name_67);
    func_8004430C_44F0C(D_801064F0_3F34E0_name_67);
    func_8004430C_44F0C(D_801064F4_3F34E4_name_67);
    func_8004430C_44F0C(D_801064F8_3F34E8_name_67);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_801049C8_3F19B8_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80104A34_3F1A24_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80104B7C_3F1B6C_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80104CFC_3F1CEC_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80104E7C_3F1E6C_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80105504_3F24F4_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_801057DC_3F27CC_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_8010595C_3F294C_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80105B0C_3F2AFC_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80105CE8_3F2CD8_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80105DB4_3F2DA4_name_67);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80105ECC_3F2EBC_name_67);

void func_801060CC_3F30BC_name_67(void) {
    func_8010327C_3F026C_name_67();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105ECC_3F2EBC_name_67, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_67_name/3EF7F0", func_80106108_3F30F8_name_67);
