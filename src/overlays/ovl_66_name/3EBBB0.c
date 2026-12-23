#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_80106492_3EF842_name_66;
extern Vec D_801064FC_3EF8AC_name_66;
extern Vec D_80106508_3EF8B8_name_66;
extern Vec D_80106514_3EF8C4_name_66;
extern Vec D_80106520_3EF8D0_name_66;
extern Vec D_8010652C_3EF8DC_name_66;
extern s8 D_80106445_3EF7F5_name_66[];
extern Process *D_80106538_3EF8E8_name_66;
extern Process *D_8010653C_3EF8EC_name_66;
extern Object *D_80106540_3EF8F0_name_66;
extern Object *D_80106544_3EF8F4_name_66;
extern Object *D_80106548_3EF8F8_name_66;
extern RuleWin D_80106458_3EF808_name_66[7];
extern UnkBoard8 *D_80106474_3EF824_name_66;

void func_801030B8_3EC468_name_66(s32);
void func_80102CE4_3EC094_name_66(void);
void func_80103274_3EC624_name_66(void);
void func_80105F18_3EF2C8_name_66(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80102830_3EBBE0_name_66);

s32 func_8010288C_3EBC3C_name_66(s32 arg0) {
    return D_80106445_3EF7F5_name_66[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_801028D0_3EBC80_name_66);

void func_80102C88_3EC038_name_66(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106458_3EF808_name_66[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106474_3EF824_name_66);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", D_80106404_3EF7B4_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80102CE4_3EC094_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_801030B8_3EC468_name_66);

void func_801031D0_3EC580_name_66(void) {
    D_800FD8AA_FE4AA = 2;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x66, 1, 0x192);
}

void func_8010320C_3EC5BC_name_66(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 2, 0);
    func_80075424_76024(18);
    func_80075424_76024(19);
    func_80075424_76024(20);
    func_80075424_76024(21);
    func_800753D4_75FD4(17);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80103274_3EC624_name_66);

void func_80103300_3EC6B0_name_66(void) {
    func_80103274_3EC624_name_66();
    func_80074DB8_759B8(0);
    PlayMusic(74);
}

void func_8010332C_3EC6DC_name_66(void) {
    func_80073410_74010(9);
    func_801030B8_3EC468_name_66(9);
}

void func_80103350_3EC700_name_66(void) {
    func_80073410_74010(10);
    func_801030B8_3EC468_name_66(10);
}

void func_80103374_3EC724_name_66(void) {
    func_80073410_74010(11);
    func_801030B8_3EC468_name_66(11);
}

void func_80103398_3EC748_name_66(void) {
    func_80073410_74010(12);
    func_801030B8_3EC468_name_66(12);
}

void func_801033BC_3EC76C_name_66(void) {
    func_80073410_74010(-2);
    func_80102CE4_3EC094_name_66();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_801033E0_3EC790_name_66);

void func_80103430_3EC7E0_name_66(void) {
    func_80074FAC_75BAC(8, 0, 1, 0);
}

void func_80103458_3EC808_name_66(void) {
    func_80074FAC_75BAC(3, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80103480_3EC830_name_66);

void func_80104244_3ED5F4_name_66(void) {
    func_8008CCA8_8D8A8(D_80106492_3EF842_name_66);
}

void func_80104264_3ED614_name_66(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_801064FC_3EF8AC_name_66, &D_80106508_3EF8B8_name_66, &D_80106514_3EF8C4_name_66);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106520_3EF8D0_name_66, &D_8010652C_3EF8DC_name_66);
}

void func_801042CC_3ED67C_name_66(void) {
    while (1) {
        func_80104264_3ED614_name_66();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", D_80106408_3EF7B8_name_66);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", D_80106410_3EF7C0_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_801042F8_3ED6A8_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_801046F8_3EDAA8_name_66);

void func_801049C4_3EDD74_name_66(void) {
    omDelPrcObj(D_80106538_3EF8E8_name_66);
    omDelPrcObj(D_8010653C_3EF8EC_name_66);
    func_8004430C_44F0C(D_80106540_3EF8F0_name_66);
    func_8004430C_44F0C(D_80106544_3EF8F4_name_66);
    func_8004430C_44F0C(D_80106548_3EF8F8_name_66);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80104A14_3EDDC4_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80104A80_3EDE30_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80104BC8_3EDF78_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80104D48_3EE0F8_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80104EC8_3EE278_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80105550_3EE900_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80105828_3EEBD8_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_801059A8_3EED58_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80105B58_3EEF08_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80105D34_3EF0E4_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80105E00_3EF1B0_name_66);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80105F18_3EF2C8_name_66);

void func_80106118_3EF4C8_name_66(void) {
    func_80103274_3EC624_name_66();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105F18_3EF2C8_name_66, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_66_name/3EBBB0", func_80106154_3EF504_name_66);
