#include "common.h"
#include "game/board.h"

typedef struct UnkModelFade {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ Object *unk04;
    /* 0x08 */ omObjData *unk08;
} UnkModelFade;

extern s32 D_8010B750_36A640_name_55;
extern u16 D_8010C58A_36B47A_name_55;
extern UnkModelFade D_800FDCD8_FE8D8[16];

void func_80105328_364218_name_55(s32 arg0, s32 arg1);
void func_80047B78_48778(void);
void func_8005FF9C_60B9C(void);
void func_8010B3B4_36A2A4_name_55(void);
void func_80102B58_361A48_name_55(void);
void func_80103D08_362BF8_name_55(void);
void func_80103D94_362C84_name_55(void);
void func_80104B1C_363A0C_name_55(void);
void func_80105074_363F64_name_55(void);
void func_801054B4_3643A4_name_55(omObjData *);
void func_80102AE0_3619D0_name_55(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80102800_3616F0_name_55);

void func_80102968_361858_name_55(void) {
    func_80102B58_361A48_name_55();
    if (D_8010C58A_36B47A_name_55 != 6) {
        func_80103D08_362BF8_name_55();
    }
    func_80103D94_362C84_name_55();
    func_80104B1C_363A0C_name_55();
    func_80105074_363F64_name_55();
    func_800794A8_7A0A8(40);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    func_80102AE0_3619D0_name_55();
    omOvlKill();
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_801029F4_3618E4_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80102AB4_3619A4_name_55);

void func_80102AE0_3619D0_name_55(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
    func_80047B78_48778();
    if (D_8010C58A_36B47A_name_55 == 5) {
        func_8010B3B4_36A2A4_name_55();
    }
    func_80059400_5A000();
    func_8008CE5C_8DA5C();
    if (D_8010B750_36A640_name_55 != 0) {
        func_8005FF9C_60B9C();
    }
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80102B58_361A48_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80102F34_361E24_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_8010308C_361F7C_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_801036B4_3625A4_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_8010390C_3627FC_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80103D08_362BF8_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80103D94_362C84_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80104B1C_363A0C_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_80105074_363F64_name_55);

void func_80105284_364174_name_55(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (gPlayers[j].turn > gPlayers[j + 1].turn) {
                func_80105328_364218_name_55(j, j + 1);
            }
        }
    }
}

void func_80105328_364218_name_55(s32 player1, s32 player2) {
    GW_PLAYER *a = BoardPlayerGet(player1);
    GW_PLAYER *b = BoardPlayerGet(player2);
    GW_PLAYER *temp = HuMemMemoryAllocPerm(sizeof(GW_PLAYER));

    bcopy(a, temp, sizeof(GW_PLAYER));
    bcopy(b, a, sizeof(GW_PLAYER));
    bcopy(temp, b, sizeof(GW_PLAYER));
    HuMemMemoryFreePerm(temp);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_55_name/3616F0", D_8010C4F0_36B3E0_name_55);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_55_name/3616F0", D_8010C4FC_36B3EC_name_55);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_55_name/3616F0", D_8010C508_36B3F8_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_801053B0_3642A0_name_55);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_name/3616F0", func_801054B4_3643A4_name_55);

s32 func_801055A4_364494_name_55(Object *arg0, s16 arg1, s16 arg2, u8 arg3) {
    UnkModelFade *fade;
    s32 i;
    s32 ret;

    for (i = 0; i < 16; i++) {
        fade = &D_800FDCD8_FE8D8[i];
        if (fade->unk08 == NULL) {
            break;
        }
    }
    if (i != 16) {
        fade->unk08 = omAddObj(0x2000, 0, 0, -1, func_801054B4_3643A4_name_55);
        fade->unk08->work[0] = i;
        fade->unk08->work[1] = arg3;
        fade->unk08->work[2] = 0;
        fade->unk04 = arg0;
        fade->unk00 = arg1;
        fade->unk02 = arg2;
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}
