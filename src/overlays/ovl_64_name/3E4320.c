#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s16 D_80106402_3E7F22_name_64;
extern Vec D_8010646C_3E7F8C_name_64;
extern Vec D_80106478_3E7F98_name_64;
extern Vec D_80106484_3E7FA4_name_64;
extern Vec D_80106490_3E7FB0_name_64;
extern Vec D_8010649C_3E7FBC_name_64;
extern s8 D_801063B5_3E7ED5_name_64[];
extern Process *D_801064A8_3E7FC8_name_64;
extern Process *D_801064AC_3E7FCC_name_64;
extern Object *D_801064B0_3E7FD0_name_64;
extern Object *D_801064B4_3E7FD4_name_64;
extern Object *D_801064B8_3E7FD8_name_64;
extern RuleWin D_801063C8_3E7EE8_name_64[7];
extern s8 D_800FD8AA_FE4AA;
extern UnkBoard8 *D_801063E4_3E7F04_name_64;

void func_801030B8_3E4BD8_name_64(s32);
void func_80103270_3E4D90_name_64(void);
void func_80102CE4_3E4804_name_64(void);
void func_80105EB0_3E79D0_name_64(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80102830_3E4350_name_64);

s32 func_8010288C_3E43AC_name_64(s32 arg0) {
    return D_801063B5_3E7ED5_name_64[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_801028D0_3E43F0_name_64);

void func_80102C88_3E47A8_name_64(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_801063C8_3E7EE8_name_64[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_801063E4_3E7F04_name_64);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_64_name/3E4320", D_80106374_3E7E94_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80102CE4_3E4804_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_801030B8_3E4BD8_name_64);

void func_801031D0_3E4CF0_name_64(void) {
    D_800FD8AA_FE4AA = 0;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x63, 0, 0x192);
}

void func_80103208_3E4D28_name_64(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075010_75C10(0);
    func_80075424_76024(9);
    func_80075424_76024(10);
    func_80075424_76024(11);
    func_80075424_76024(12);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80103270_3E4D90_name_64);

void func_801032FC_3E4E1C_name_64(void) {
    func_80103270_3E4D90_name_64();
    func_80074DB8_759B8(0);
    PlayMusic(56);
}

void func_80103328_3E4E48_name_64(void) {
    func_80073410_74010(0);
    func_801030B8_3E4BD8_name_64(0);
}

void func_8010334C_3E4E6C_name_64(void) {
    func_80073410_74010(1);
    func_801030B8_3E4BD8_name_64(1);
}

void func_80103370_3E4E90_name_64(void) {
    func_80073410_74010(2);
    func_801030B8_3E4BD8_name_64(2);
}

void func_80103394_3E4EB4_name_64(void) {
    func_80073410_74010(3);
    func_801030B8_3E4BD8_name_64(3);
}

void func_801033B8_3E4ED8_name_64(void) {
    func_80067170_67D70(-1, 3);
    func_80075010_75C10(1);
    func_80073410_74010(-2);
    func_80102CE4_3E4804_name_64();
}

void func_801033F0_3E4F10_name_64(void) {
    func_80074FAC_75BAC(1, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80103418_3E4F38_name_64);

void func_801041DC_3E5CFC_name_64(void) {
    func_8008CCA8_8D8A8(D_80106402_3E7F22_name_64);
}

void func_801041FC_3E5D1C_name_64(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_8010646C_3E7F8C_name_64, &D_80106478_3E7F98_name_64, &D_80106484_3E7FA4_name_64);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106490_3E7FB0_name_64, &D_8010649C_3E7FBC_name_64);
}

void func_80104264_3E5D84_name_64(void) {
    while (1) {
        func_801041FC_3E5D1C_name_64();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_64_name/3E4320", D_80106378_3E7E98_name_64);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_64_name/3E4320", D_80106380_3E7EA0_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80104290_3E5DB0_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80104690_3E61B0_name_64);

void func_8010495C_3E647C_name_64(void) {
    omDelPrcObj(D_801064A8_3E7FC8_name_64);
    omDelPrcObj(D_801064AC_3E7FCC_name_64);
    func_8004430C_44F0C(D_801064B0_3E7FD0_name_64);
    func_8004430C_44F0C(D_801064B4_3E7FD4_name_64);
    func_8004430C_44F0C(D_801064B8_3E7FD8_name_64);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_801049AC_3E64CC_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80104A18_3E6538_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80104B60_3E6680_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80104CE0_3E6800_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80104E60_3E6980_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_801054E8_3E7008_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_801057C0_3E72E0_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80105940_3E7460_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80105AF0_3E7610_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80105CCC_3E77EC_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80105D98_3E78B8_name_64);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_80105EB0_3E79D0_name_64);

void func_801060B0_3E7BD0_name_64(void) {
    func_80103270_3E4D90_name_64();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105EB0_3E79D0_name_64, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_64_name/3E4320", func_801060EC_3E7C0C_name_64);
