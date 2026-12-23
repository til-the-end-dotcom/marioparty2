#include "common.h"
#include "game/board.h"

/* one text window of the rules screens */
typedef struct RuleWin {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 winId;
} RuleWin;

extern s8 D_800FD8AA_FE4AA;
extern s16 D_8010679A_40669A_name_6C;
extern Vec D_80106804_406704_name_6C;
extern Vec D_80106810_406710_name_6C;
extern Vec D_8010681C_40671C_name_6C;
extern Vec D_80106828_406728_name_6C;
extern Vec D_80106834_406734_name_6C;
extern Object *D_80106794_406694_name_6C[];
extern s8 D_80106745_406645_name_6C[];
extern Process *D_80106840_406740_name_6C;
extern Process *D_80106844_406744_name_6C;
extern Object *D_80106848_406748_name_6C;
extern Object *D_8010684C_40674C_name_6C;
extern Object *D_80106850_406750_name_6C;
extern RuleWin D_80106758_406658_name_6C[7];
extern UnkBoard8 *D_80106774_406674_name_6C;

void func_80102CE4_402BE4_name_6C(void);
void func_801032A0_4031A0_name_6C(void);
void func_801062A0_4061A0_name_6C(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);
void func_80103428_403328_name_6C(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80102830_402730_name_6C);

s32 func_8010288C_40278C_name_6C(s32 arg0) {
    return D_80106745_406645_name_6C[arg0 / 8] & (1 << (arg0 % 8));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801028D0_4027D0_name_6C);

void func_80102C88_402B88_name_6C(void) {
    RuleWin *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106758_406658_name_6C[i];
        func_8008CCA8_8D8A8(win->winId);
    }
    func_8005E6E4_5F2E4(D_80106774_406674_name_6C);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6C_name/402700", D_801066F4_4065F4_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80102CE4_402BE4_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801030B8_402FB8_name_6C);

void func_801031D0_4030D0_name_6C(void) {
    D_800FD8AA_FE4AA = 8;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x6C, 1, 0x192);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_8010320C_40310C_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801032A0_4031A0_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_8010333C_40323C_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801033B8_4032B8_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80103428_403328_name_6C);

void func_801034B8_4033B8_name_6C(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        D_80106794_406694_name_6C[i] = NULL;
        func_80103428_403328_name_6C(i);
    }
}

void func_8010350C_40340C_name_6C(void) {
    func_80073410_74010(-2);
    func_80102CE4_402BE4_name_6C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80103530_403430_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80103808_403708_name_6C);

void func_801045CC_4044CC_name_6C(void) {
    func_8008CCA8_8D8A8(D_8010679A_40669A_name_6C);
}

void func_801045EC_4044EC_name_6C(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_80106804_406704_name_6C, &D_80106810_406710_name_6C, &D_8010681C_40671C_name_6C);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106828_406728_name_6C, &D_80106834_406734_name_6C);
}

void func_80104654_404554_name_6C(void) {
    while (1) {
        func_801045EC_4044EC_name_6C();
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6C_name/402700", D_80106700_406600_name_6C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6C_name/402700", D_80106708_406608_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80104680_404580_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80104A80_404980_name_6C);

void func_80104D4C_404C4C_name_6C(void) {
    omDelPrcObj(D_80106840_406740_name_6C);
    omDelPrcObj(D_80106844_406744_name_6C);
    func_8004430C_44F0C(D_80106848_406748_name_6C);
    func_8004430C_44F0C(D_8010684C_40674C_name_6C);
    func_8004430C_44F0C(D_80106850_406750_name_6C);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80104D9C_404C9C_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80104E08_404D08_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80104F50_404E50_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801050D0_404FD0_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80105250_405150_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801058D8_4057D8_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80105BB0_405AB0_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80105D30_405C30_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80105EE0_405DE0_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801060BC_405FBC_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_80106188_406088_name_6C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801062A0_4061A0_name_6C);

void func_801064A0_4063A0_name_6C(void) {
    func_801032A0_4031A0_name_6C();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_801062A0_4061A0_name_6C, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6C_name/402700", func_801064DC_4063DC_name_6C);
