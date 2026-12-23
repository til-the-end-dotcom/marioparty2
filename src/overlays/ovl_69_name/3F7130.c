#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_80106562_3FAE92_name_69;
extern Vec D_801065CC_3FAEFC_name_69;
extern Vec D_801065D8_3FAF08_name_69;
extern Vec D_801065E4_3FAF14_name_69;
extern Vec D_801065F0_3FAF20_name_69;
extern Vec D_801065FC_3FAF2C_name_69;
extern s8 D_80106515_3FAE45_name_69[];
extern Process *D_80106608_3FAF38_name_69;
extern Process *D_8010660C_3FAF3C_name_69;
extern Object *D_80106610_3FAF40_name_69;
extern Object *D_80106614_3FAF44_name_69;
extern Object *D_80106618_3FAF48_name_69;
extern RuleWin D_80106528_3FAE58_name_69[7];
extern UnkBoard8 *D_80106544_3FAE74_name_69;

void func_801030B8_3F79E8_name_69(s32);
void func_80102CE4_3F7614_name_69(void);
void func_80103284_3F7BB4_name_69(void);
void func_80105F74_3FA8A4_name_69(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80102830_3F7160_name_69);

s32 func_8010288C_3F71BC_name_69(s32 arg0) {
    return D_80106515_3FAE45_name_69[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_801028D0_3F7200_name_69);

void func_80102C88_3F75B8_name_69(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106528_3FAE58_name_69[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106544_3FAE74_name_69);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_69_name/3F7130", D_801064D4_3FAE04_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80102CE4_3F7614_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_801030B8_3F79E8_name_69);

void func_801031D0_3F7B00_name_69(void) {
    D_800FD8AA_FE4AA = 5;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x69, 1, 0x192);
}

void func_8010320C_3F7B3C_name_69(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075424_76024(33);
    func_80075424_76024(34);
    func_80075424_76024(35);
    func_80075424_76024(36);
    func_80075424_76024(37);
    func_80075424_76024(38);
    func_800753D4_75FD4(32);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80103284_3F7BB4_name_69);

void func_80103310_3F7C40_name_69(void) {
    func_80103284_3F7BB4_name_69();
    func_80074DB8_759B8(0);
    PlayMusic(77);
}

void func_8010333C_3F7C6C_name_69(void) {
    func_80073410_74010(24);
    func_801030B8_3F79E8_name_69(24);
}

void func_80103360_3F7C90_name_69(void) {
    func_80073410_74010(25);
    func_801030B8_3F79E8_name_69(25);
}

void func_80103384_3F7CB4_name_69(void) {
    func_80073410_74010(26);
    func_801030B8_3F79E8_name_69(26);
}

void func_801033A8_3F7CD8_name_69(void) {
    func_80073410_74010(27);
    func_801030B8_3F79E8_name_69(27);
}

void func_801033CC_3F7CFC_name_69(void) {
    func_80073410_74010(28);
    func_801030B8_3F79E8_name_69(28);
}

void func_801033F0_3F7D20_name_69(void) {
    func_80073410_74010(29);
    func_801030B8_3F79E8_name_69(29);
}

void func_80103414_3F7D44_name_69(void) {
    func_80073410_74010(-2);
    func_80102CE4_3F7614_name_69();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80103438_3F7D68_name_69);

void func_8010348C_3F7DBC_name_69(void) {
    func_80074FAC_75BAC(8, 0, 1, 0);
}

void func_801034B4_3F7DE4_name_69(void) {
    func_80074FAC_75BAC(6, 0, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_801034DC_3F7E0C_name_69);

void func_801042A0_3F8BD0_name_69(void) {
    func_8008CCA8_8D8A8(D_80106562_3FAE92_name_69);
}

void func_801042C0_3F8BF0_name_69(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_801065CC_3FAEFC_name_69, &D_801065D8_3FAF08_name_69, &D_801065E4_3FAF14_name_69);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_801065F0_3FAF20_name_69, &D_801065FC_3FAF2C_name_69);
}

void func_80104328_3F8C58_name_69(void) {
    while (1) {
        func_801042C0_3F8BF0_name_69();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_69_name/3F7130", D_801064D8_3FAE08_name_69);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_69_name/3F7130", D_801064E0_3FAE10_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104354_3F8C84_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104754_3F9084_name_69);

void func_80104A20_3F9350_name_69(void) {
    omDelPrcObj(D_80106608_3FAF38_name_69);
    omDelPrcObj(D_8010660C_3FAF3C_name_69);
    func_8004430C_44F0C(D_80106610_3FAF40_name_69);
    func_8004430C_44F0C(D_80106614_3FAF44_name_69);
    func_8004430C_44F0C(D_80106618_3FAF48_name_69);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104A70_3F93A0_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104ADC_3F940C_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104C24_3F9554_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104DA4_3F96D4_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80104F24_3F9854_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_801055AC_3F9EDC_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80105884_3FA1B4_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80105A04_3FA334_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80105BB4_3FA4E4_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80105D90_3FA6C0_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80105E5C_3FA78C_name_69);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_80105F74_3FA8A4_name_69);

void func_80106174_3FAAA4_name_69(void) {
    func_80103284_3F7BB4_name_69();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105F74_3FA8A4_name_69, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_69_name/3F7130", func_801061B0_3FAAE0_name_69);
