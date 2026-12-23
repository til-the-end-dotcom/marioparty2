#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_801064B2_402752_name_6B;
extern Vec D_8010651C_4027BC_name_6B;
extern Vec D_80106528_4027C8_name_6B;
extern Vec D_80106534_4027D4_name_6B;
extern Vec D_80106540_4027E0_name_6B;
extern Vec D_8010654C_4027EC_name_6B;
extern s8 D_80106465_402705_name_6B[];
extern Process *D_80106558_4027F8_name_6B;
extern Process *D_8010655C_4027FC_name_6B;
extern Object *D_80106560_402800_name_6B;
extern Object *D_80106564_402804_name_6B;
extern Object *D_80106568_402808_name_6B;
extern RuleWin D_80106478_402718_name_6B[7];
extern UnkBoard8 *D_80106494_402734_name_6B;

void func_801030B8_3FF358_name_6B(s32);
void func_80102CE4_3FEF84_name_6B(void);
void func_80103284_3FF524_name_6B(void);
void func_80105EF8_402198_name_6B(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80102830_3FEAD0_name_6B);

s32 func_8010288C_3FEB2C_name_6B(s32 arg0) {
    return D_80106465_402705_name_6B[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_801028D0_3FEB70_name_6B);

void func_80102C88_3FEF28_name_6B(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106478_402718_name_6B[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106494_402734_name_6B);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", D_80106424_4026C4_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80102CE4_3FEF84_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_801030B8_3FF358_name_6B);

void func_801031D0_3FF470_name_6B(void) {
    D_800FD8AA_FE4AA = 7;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x6B, 1, 0x192);
}

void func_8010320C_3FF4AC_name_6B(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075424_76024(45);
    func_80075424_76024(46);
    func_80075424_76024(47);
    func_80075424_76024(48);
    func_80075424_76024(49);
    func_80075424_76024(50);
    func_800753D4_75FD4(44);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80103284_3FF524_name_6B);

void func_80103310_3FF5B0_name_6B(void) {
    func_80103284_3FF524_name_6B();
    func_80074DB8_759B8(0);
    PlayMusic(79);
}

void func_8010333C_3FF5DC_name_6B(void) {
    func_80073410_74010(36);
    func_801030B8_3FF358_name_6B(36);
}

void func_80103360_3FF600_name_6B(void) {
    func_80073410_74010(37);
    func_801030B8_3FF358_name_6B(37);
}

void func_80103384_3FF624_name_6B(void) {
    func_80073410_74010(38);
    func_801030B8_3FF358_name_6B(38);
}

void func_801033A8_3FF648_name_6B(void) {
    func_80073410_74010(39);
    func_801030B8_3FF358_name_6B(39);
}

void func_801033CC_3FF66C_name_6B(void) {
    func_80073410_74010(40);
    func_801030B8_3FF358_name_6B(40);
}

void func_801033F0_3FF690_name_6B(void) {
    func_80073410_74010(41);
    func_801030B8_3FF358_name_6B(41);
}

void func_80103414_3FF6B4_name_6B(void) {
    func_80073410_74010(-2);
    func_80102CE4_3FEF84_name_6B();
}

void func_80103438_3FF6D8_name_6B(void) {
    func_80074FAC_75BAC(8, 0, 1, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80103460_3FF700_name_6B);

void func_80104224_4004C4_name_6B(void) {
    func_8008CCA8_8D8A8(D_801064B2_402752_name_6B);
}

void func_80104244_4004E4_name_6B(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_8010651C_4027BC_name_6B, &D_80106528_4027C8_name_6B, &D_80106534_4027D4_name_6B);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106540_4027E0_name_6B, &D_8010654C_4027EC_name_6B);
}

void func_801042AC_40054C_name_6B(void) {
    while (1) {
        func_80104244_4004E4_name_6B();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", D_80106428_4026C8_name_6B);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", D_80106430_4026D0_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_801042D8_400578_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_801046D8_400978_name_6B);

void func_801049A4_400C44_name_6B(void) {
    omDelPrcObj(D_80106558_4027F8_name_6B);
    omDelPrcObj(D_8010655C_4027FC_name_6B);
    func_8004430C_44F0C(D_80106560_402800_name_6B);
    func_8004430C_44F0C(D_80106564_402804_name_6B);
    func_8004430C_44F0C(D_80106568_402808_name_6B);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_801049F4_400C94_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80104A60_400D00_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80104BA8_400E48_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80104D28_400FC8_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80104EA8_401148_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105530_4017D0_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105808_401AA8_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105988_401C28_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105B38_401DD8_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105D14_401FB4_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105DE0_402080_name_6B);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80105EF8_402198_name_6B);

void func_801060F8_402398_name_6B(void) {
    func_80103284_3FF524_name_6B();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105EF8_402198_name_6B, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6B_name/3FEAA0", func_80106134_4023D4_name_6B);
