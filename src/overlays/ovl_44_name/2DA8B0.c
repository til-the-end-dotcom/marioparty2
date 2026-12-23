#include "common.h"
#include "game/board.h"
#include "game/duel.h"

typedef struct FlashWork {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 index;
} FlashWork;

typedef struct HammerWork {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 index;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 speed;
    /* 0x10 */ s32 time;
    /* 0x14 */ s32 playerNo;
    /* 0x18 */ s32 screenX;
    /* 0x1C */ s32 screenY;
    /* 0x20 */ s32 flags;
    /* 0x24 */ f32 scale;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 isRight;
} HammerWork;

typedef struct StageWork {
    /* 0x000 */ s32 delay[32];
    /* 0x080 */ s32 step[2];
    /* 0x088 */ s32 isWrong[32];
    /* 0x108 */ s32 choice[32];
    /* 0x188 */ s32 timer[2];
} StageWork;

extern s32 D_80108EE8_2E0F98_name_44;
extern s32 D_80108EA4_2E0F54_name_44;
extern s32 D_80108EA0_2E0F50_name_44;
extern u16 D_800F6098_F6C98[];
extern s32 D_80108EA8_2E0F58_name_44[];
extern BoardStatus D_80101510_102110[];
extern s32 D_80108EB8_2E0F68_name_44;
extern s32 D_80108E80_2E0F30_name_44;
extern s32 D_80108E84_2E0F34_name_44;
extern Object *D_80108FF0_2E10A0_name_44;
extern s32 D_80108FE4_2E1094_name_44;
extern s32 D_80108EC0_2E0F70_name_44[];
extern PanelMove D_80108920_2E09D0_name_44[];
extern s32 D_80108AE8_2E0B98_name_44;
extern Vec2f D_800FD854_FE454;
extern Vec2f D_800FC990_FD590;
extern s16 D_800FA604_FB204;
extern s32 D_80108EDC_2E0F8C_name_44;
extern s32 D_80108ED0_2E0F80_name_44;
extern s32 D_80108ED4_2E0F84_name_44;
extern u8 D_800F851A_F911A;
extern s32 D_80108E90_2E0F40_name_44;
extern s32 D_80108E9C_2E0F4C_name_44;
extern s32 D_80108E94_2E0F44_name_44;
extern s32 D_80108E88_2E0F38_name_44;
extern s32 D_80108E98_2E0F48_name_44;
extern u8 D_01164160[];
extern s32 D_80108E8C_2E0F3C_name_44;
extern s16 D_800F8D1A_F991A[2];
extern u16 D_800F9D24_FA924[];
extern s32 D_800FC87C_FD47C[];
extern s32 D_800F8C58_F9858[];
extern s32 D_80108EE0_2E0F90_name_44[];
extern omObjData *D_80108FD0_2E1080_name_44[];
extern s32 D_80108FB8_2E1068_name_44[];
extern omObjData *D_80108FC8_2E1078_name_44[];
extern s32 D_80108FD8_2E1088_name_44[];
extern s32 D_80108FE0_2E1090_name_44;
extern s32 D_80108F00_2E0FB0_name_44[];
extern s32 D_80108F4C_2E0FFC_name_44[];
extern s32 D_80108F70_2E1020_name_44[];
extern s32 D_80108F58_2E1008_name_44;
extern s32 D_80108AEC_2E0B9C_name_44[];
extern Vec D_80108B98_2E0C48_name_44[];
extern s32 D_80108F60_2E1010_name_44[];
extern s32 D_80109000_2E10B0_name_44[];
extern s32 D_80109018_2E10C8_name_44[];
extern omObjData *D_80108FC4_2E1074_name_44;
extern Vec D_80109020_2E10D0_name_44[];
extern u16 D_8010163C_10223C[];

void func_8010838C_2E043C_name_44(void);
void func_8001A854_1B454(u16 spriteId, s32 arg1, s32 arg2);
void func_8001A89C_1B49C(u16 arg0, u16 arg1);
s32 func_80059FD0_5ABD0(s32);
void func_801088A4_2E0954_name_44(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105BB8_2DDC68_name_44(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_80105CF4_2DDDA4_name_44(omObjData *obj);
void func_80105C10_2DDCC0_name_44(omObjData *obj);
void func_80105AE4_2DDB94_name_44(omObjData *obj);
void func_800600F8_60CF8(s32, s16, s16);
void func_80057730_58330(s32, s32);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
void func_80107208_2DF2B8_name_44(s32 cursor, s32 target, s32 mode);
s32 func_801079D8_2DFA88_name_44(void);
s32 func_801056EC_2DD79C_name_44(void);
s32 BoardSpaceGet(s32 arg0, s32 arg1);
s32 func_800A5610_A6210(char *);
void func_80107838_2DF8E8_name_44(omObjData *obj);
void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2);
s16 func_80105584_2DD634_name_44(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6);
void func_8010298C_2DAA3C_name_44(void);
void func_8005FE10_60A10(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_80102D00_2DADB0_name_44(void);
void func_80102C20_2DACD0_name_44(omObjData *obj);
void func_80108750_2E0800_name_44(omObjData *obj);
void func_80107F28_2DFFD8_name_44(omObjData *obj);
void func_801085BC_2E066C_name_44(s32 index, f32 y);
void func_801079E4_2DFA94_name_44(void);
void func_80106C24_2DECD4_name_44(omObjData *obj);
void func_80107BF4_2DFCA4_name_44(s32 kind, s32 index, s32 playerNo, s32 isRight);

void func_80102800_2DA8B0_name_44(void) {
    omInitObjMan(40, 40);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_8010298C_2DAA3C_name_44();
    func_80088640_89240();
    func_8005FE10_60A10();
    func_80060034_60C34(0, gPlayers[0].player_space_color);
    func_80060034_60C34(1, gPlayers[1].player_space_color);
    func_80060034_60C34(2, gPlayers[2].player_space_color);
    func_80060034_60C34(3, gPlayers[3].player_space_color);
    func_800601A0_60DA0(0, 1);
    func_800601A0_60DA0(1, 1);
    func_800601A0_60DA0(2, 1);
    func_800601A0_60DA0(3, 1);
    omAddPrcObj(func_80102D00_2DADB0_name_44, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102C20_2DACD0_name_44);
}

void func_8010298C_2DAA3C_name_44(void) {
    s32 mask;
    s32 i;

    D_80108EA4_2E0F54_name_44 = -1;
    D_80108E98_2E0F48_name_44 = 0;
    D_80108FE4_2E1094_name_44 = 0;
    if (_CheckFlag(23) == 0) {
        D_80108FE4_2E1094_name_44 = 1;
    }
    mask = D_800F8D1A_F991A[1];
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 1;
            D_80108FE4_2E1094_name_44 = 0;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 1;
            D_80108FE4_2E1094_name_44 = 1;
        }
    }
    D_80108EA0_2E0F50_name_44 = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        D_80108EA0_2E0F50_name_44++;
    }
    D_80108EB8_2E0F68_name_44 = 1;
    D_80108EA8_2E0F58_name_44[i] = 1;
    mask = D_800F8D1A_F991A[0];
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 14;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 2;
        }
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if ((mask >> i) & 1) {
            D_80108EB8_2E0F68_name_44++;
            D_80108EA8_2E0F58_name_44[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        D_80108EE0_2E0F90_name_44[i] = 0;
    }
    if (D_80108EB8_2E0F68_name_44 == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (D_80108EA8_2E0F58_name_44[i] == 1 && i != D_80108EA0_2E0F50_name_44) {
                D_80108EA4_2E0F54_name_44 = i;
                break;
            }
        }
    }
    func_801079E4_2DFA94_name_44();
    for (i = 0; i < 2; i++) {
        D_80108FB8_2E1068_name_44[i] = 0;
        D_80108FC8_2E1078_name_44[i] = NULL;
        D_80108FD0_2E1080_name_44[i] = NULL;
        D_80108FD8_2E1088_name_44[i] = 0;
    }
    D_80108FE0_2E1090_name_44 = 0;
    D_800FC87C_FD47C[1] = 0;
    D_800F8C58_F9858[1] = 0;
    D_80108ED4_2E0F84_name_44 = GwSystem.current_turn;
}

void func_80102C20_2DACD0_name_44(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C74_2DAD24_name_44(void) {
    Vec eye;
    Vec at;
    Vec up;

    eye.x = 0.0f;
    eye.y = 150.0f;
    eye.z = 1300.0f;
    at.x = at.z = 0.0f;
    at.y = 100.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    func_80020260_20E60(0, &eye, &at, &up);
    func_800203DC_20FDC(0);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108BD0_2E0C80_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108BDC_2E0C8C_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108BE8_2E0C98_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108C00_2E0CB0_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108C80_2E0D30_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108C8C_2E0D3C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80102D00_2DADB0_name_44);

void func_80105158_2DD208_name_44(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (D_80108E90_2E0F40_name_44 == 3) {
        sprintf(coins, "%d", D_80108E84_2E0F34_name_44);
        func_8008D974_8E574((u32)coins, 0);
    }
    if (D_80108E90_2E0F40_name_44 == 4) {
        sprintf(coins, "%d", D_80108E84_2E0F34_name_44);
        sprintf(player, "%c%c", 24, gPlayers[D_80108E9C_2E0F4C_name_44].character);
        func_8008D974_8E574((u32)player, 0);
        func_8008D974_8E574((u32)coins, 1);
        func_8008D974_8E574((u32)player, 2);
    }
    if (D_80108E90_2E0F40_name_44 == 5) {
        sprintf(coins, "%c%c", 24, gPlayers[D_80108E9C_2E0F4C_name_44].character);
        func_8008D974_8E574((u32)coins, 0);
    }
    func_8008DACC_8E6CC(1, size, D_80108E94_2E0F44_name_44);
    win = func_80105584_2DD634_name_44(D_80108E88_2E0F38_name_44, D_80108E8C_2E0F3C_name_44, size[0], size[1], 0, 0, 200);
    if (D_80108E98_2E0F48_name_44 & 1) {
        func_80057534_58134(win);
    }
    if (D_80108E90_2E0F40_name_44 == 3 || D_80108E90_2E0F40_name_44 == 5) {
        func_80089308_89F08(win, (u32)coins, 0);
    }
    if (D_80108E90_2E0F40_name_44 == 4) {
        func_80089308_89F08(win, (u32)player, 0);
        func_80089308_89F08(win, (u32)coins, 1);
        func_80089308_89F08(win, (u32)player, 2);
    }
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, D_80108E94_2E0F44_name_44, -1, -1);
    func_80057A78_58678(win, D_80108EA0_2E0F50_name_44, D_80108EA4_2E0F54_name_44);
    if (D_80108E90_2E0F40_name_44 == 1 && (gPlayers[D_80108EA0_2E0F50_name_44].flags & 1) && (gPlayers[D_80108EA4_2E0F54_name_44].flags & 1)) {
        func_80107208_2DF2B8_name_44(0, 0, 0);
    }
    while (1) {
        switch (D_80108E90_2E0F40_name_44) {
        case 1:
            if ((gPlayers[D_80108EA0_2E0F50_name_44].flags & 1) && (gPlayers[D_80108EA4_2E0F54_name_44].flags & 1)) {
                pressed = func_801079D8_2DFA88_name_44() & 0x1000;
            } else {
                pressed = func_801056EC_2DD79C_name_44() & 0x1000;
            }
            if (pressed != 0) {
                func_8007959C_7A19C(2);
                D_80108E80_2E0F30_name_44 = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            if (D_80108E98_2E0F48_name_44 & 1) {
                func_8005762C_5822C(win);
            } else {
                func_8008CCA8_8D8A8(win);
            }
            D_80108E80_2E0F30_name_44 = 1;
            omDelPrcObj(NULL);
            break;
        }
        HuPrcVSleep();
    }
}

s16 func_80105584_2DD634_name_44(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6) {
    s16 win;

    win = func_800888A8_894A8(x, y, w, h, arg4, arg5);
    func_80089284_89E84(win, 0x40, 0x40);
    func_80089A48_8A648(win, 0);
    func_8008D88C_8E48C(win);
    func_80089B2C_8A72C(win, arg6);
    if (D_80108EA4_2E0F54_name_44 != -1) {
        func_8008D59C_8E19C(win, (1 << gPlayers[D_80108EA0_2E0F50_name_44].port) | (1 << gPlayers[D_80108EA4_2E0F54_name_44].port));
    } else {
        func_8008D59C_8E19C(win, 1 << gPlayers[D_80108EA0_2E0F50_name_44].port);
    }
    return win;
}

s32 func_801056EC_2DD79C_name_44(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[D_80108EA0_2E0F50_name_44].flags & 1)) {
        keys = D_800F6098_F6C98[gPlayers[D_80108EA0_2E0F50_name_44].port];
    }
    if (D_80108EA4_2E0F54_name_44 != -1 && keys == 0) {
        if (!(gPlayers[D_80108EA4_2E0F54_name_44].flags & 1)) {
            keys = D_800F6098_F6C98[gPlayers[D_80108EA4_2E0F54_name_44].port];
        }
    }
    return keys;
}

void func_801057AC_2DD85C_name_44(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    D_80108E80_2E0F30_name_44 = 0;
    obj = omAddObj(0x12, 0, 0, -1, func_80105AE4_2DDB94_name_44);
    work = obj->data = func_80027154_27D54(sizeof(PanelWork), 0x7918);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108EA8_2E0F58_name_44[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_80108EA0_2E0F50_name_44) {
                slot = 3;
            } else if (i == D_80108EA4_2E0F54_name_44) {
                slot = 2;
            } else {
                slot = others;
                D_80108EC0_2E0F70_name_44[slot] = i;
                others = slot + 1;
            }
            if (D_80108920_2E09D0_name_44[index].pos[slot][0] != -1) {
                status->xPos = D_80108920_2E09D0_name_44[index].pos[slot][0];
            }
            if (D_80108920_2E09D0_name_44[index].pos[slot][1] != -1) {
                status->yPos = D_80108920_2E09D0_name_44[index].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_80108920_2E09D0_name_44[index].time - 1;
            if (D_80108920_2E09D0_name_44[index].pos[slot][2] != -1) {
                status->unk_18 = D_80108920_2E09D0_name_44[index].pos[slot][2];
            }
            if (D_80108920_2E09D0_name_44[index].pos[slot][3] != -1) {
                status->unk_1C = D_80108920_2E09D0_name_44[index].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_80108AE8_2E0B98_name_44 == 1) {
        status = &D_80101510_102110[D_80108EA0_2E0F50_name_44];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_80108920_2E09D0_name_44[index].time - 1;
    }
}

void func_80105AE4_2DDB94_name_44(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108EA8_2E0F58_name_44[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                count++;
            }
        }
    }
    if (count == D_80108EB8_2E0F68_name_44) {
        D_80108E80_2E0F30_name_44 = 1;
        omDelObj(obj);
    }
}

void func_80105B7C_2DDC2C_name_44(void) {
    omAddObj(0x10, 0, 0, -1, func_80105BB8_2DDC68_name_44);
    func_80069764_6A364(60);
}

void func_80105BB8_2DDC68_name_44(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        if (D_80108FE4_2E1094_name_44 != 0) {
            func_80079614_7A214(20);
        }
        obj->func = func_80105C10_2DDCC0_name_44;
    }
}

void func_80105C10_2DDCC0_name_44(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80105C64_2DDD14_name_44(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_80105CF4_2DDDA4_name_44);
    work = obj->data = func_80027154_27D54(sizeof(ShrinkWork), 0x7918);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

void func_80105CF4_2DDDA4_name_44(omObjData *obj) {
    ShrinkWork *work = obj->data;

    D_80108FF0_2E10A0_name_44->scale.x += work->scaleSpeed;
    D_80108FF0_2E10A0_name_44->scale.y += work->scaleSpeed;
    D_80108FF0_2E10A0_name_44->scale.z += work->scaleSpeed;
    D_80108FF0_2E10A0_name_44->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        func_800442DC_44EDC(D_80108FF0_2E10A0_name_44);
        omDelObj(obj);
    }
}

void func_80105D84_2DDE34_name_44(void) {
    s32 threeRows[3] = { 32, 90, 148 };
    s32 twoRows[2];
    s32 rows[4];
    s16 size[2];
    s16 win;
    s16 sprite;
    s32 *src;
    s32 count;
    s32 cursor;
    s32 keys;
    s32 i;

    twoRows[0] = 59;
    twoRows[1] = 121;
    func_8008DACC_8E6CC(1, size, 0x212);
    win = func_80105584_2DD634_name_44(70, 178, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x212, -1, -1);
    cursor = 0;
    count = D_80108EB8_2E0F68_name_44 - 1;
    if (D_80108EB8_2E0F68_name_44 == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < D_80108EB8_2E0F68_name_44; i++) {
        rows[i] = *src++;
    }
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(66), 0, 1);
    espDispOn(sprite);
    if (gPlayers[D_80108EA0_2E0F50_name_44].flags & 1) {
        func_80107208_2DF2B8_name_44(cursor, 0, 2);
    }
    while (1) {
        keys = func_801056EC_2DD79C_name_44();
        if (gPlayers[D_80108EA0_2E0F50_name_44].flags & 1) {
            keys = func_801079D8_2DFA88_name_44();
        }
        if ((keys & 0x8000) && BoardSpaceGet(D_80108EC0_2E0F70_name_44[cursor], 1)) {
            func_8007959C_7A19C(2);
            D_80108E80_2E0F30_name_44 = 1;
            D_80108EA4_2E0F54_name_44 = D_80108EC0_2E0F70_name_44[cursor];
            espDispOff(sprite);
            func_8008CCA8_8D8A8(win);
            omDelPrcObj(NULL);
        }
        if (keys & 0x400) {
            func_8007959C_7A19C(1);
            if (++cursor >= count) {
                cursor = 0;
            }
        }
        if (keys & 0x800) {
            func_8007959C_7A19C(1);
            if (--cursor < 0) {
                cursor = count - 1;
            }
        }
        espPosSet(sprite, 184, rows[cursor]);
        D_800F851A_F911A = 1;
        HuPrcVSleep();
    }
}

void func_80106050_2DE100_name_44(void) {
    s32 minBets[6] = { 1, 5, 10, 20, 30, 50 };
    s32 turnLimits[4] = { 11, 21, 36, 46 };
    char text[512];
    char header[32];
    s16 size[2];
    char number[8];
    char pad[16];
    s16 win;
    s32 ownCoins;
    s32 otherCoins;
    s32 turn;
    s32 kind;
    s32 bet;
    s32 keys;
    s32 len;
    s32 i;
    s32 x;
    s32 y;

    turn = D_80108ED4_2E0F84_name_44;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(D_80108EA0_2E0F50_name_44)->coins;
    otherCoins = BoardPlayerGet(D_80108EA4_2E0F54_name_44)->coins;
    D_80108EDC_2E0F8C_name_44 = ownCoins;
    if (ownCoins > otherCoins) {
        D_80108EDC_2E0F8C_name_44 = otherCoins;
    }
    kind++;
    while (D_80108EDC_2E0F8C_name_44 < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    D_80108E84_2E0F34_name_44 = D_80108ED0_2E0F80_name_44 = minBets[kind];
    x = 47;
    y = 46;
    bet = D_80108E84_2E0F34_name_44;
    sprintf(header, "", bet);
    func_8008D974_8E574((u32)header, 0);
    func_8008DACC_8E6CC(1, size, 0x213);
    win = func_80105584_2DD634_name_44(24, 72, size[0], size[1], 0, 0, 200);
    func_80089308_89F08(win, (u32)header, 0);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x213, -1, -1);
    HuPrcVSleep();
    func_80089284_89E84(win, 0x10004, 0x10004);
    BET_DRAW(win, bet);
    func_80057730_58330(win, D_80108EA0_2E0F50_name_44);
    func_8005DCC8_5E8C8(D_80108EA0_2E0F50_name_44, -D_80108E84_2E0F34_name_44);
    func_8005DCC8_5E8C8(D_80108EA4_2E0F54_name_44, -D_80108E84_2E0F34_name_44);
    func_80089284_89E84(win, 4, 4);
    if (gPlayers[D_80108EA0_2E0F50_name_44].flags & 1) {
        func_80107208_2DF2B8_name_44(D_80108E84_2E0F34_name_44, D_80108EDC_2E0F8C_name_44, 3);
    }
    while (1) {
        D_80108E84_2E0F34_name_44 = bet;
        keys = D_800F6098_F6C98[gPlayers[D_80108EA0_2E0F50_name_44].port];
        if (gPlayers[D_80108EA0_2E0F50_name_44].flags & 1) {
            keys = func_801079D8_2DFA88_name_44();
        }
        if (keys & 0x8000) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            func_8008CCA8_8D8A8(win);
            D_80108E80_2E0F30_name_44 = 1;
            omDelPrcObj(NULL);
        } else if (keys & 0x800) {
            if (gPlayers[D_80108EA0_2E0F50_name_44].coins > 0 && gPlayers[D_80108EA4_2E0F54_name_44].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108EA0_2E0F50_name_44, -1);
                func_8005DCC8_5E8C8(D_80108EA4_2E0F54_name_44, -1);
            }
        } else if (keys & 0x400) {
            if (bet > D_80108ED0_2E0F80_name_44) {
                bet--;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108EA0_2E0F50_name_44, 1);
                func_8005DCC8_5E8C8(D_80108EA4_2E0F54_name_44, 1);
            }
        } else if (keys & 0x200) {
            if (bet - 10 >= D_80108ED0_2E0F80_name_44) {
                bet -= 10;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108EA0_2E0F50_name_44, 10);
                func_8005DCC8_5E8C8(D_80108EA4_2E0F54_name_44, 10);
            }
        } else if (keys & 0x100) {
            if (gPlayers[D_80108EA0_2E0F50_name_44].coins >= 10 && gPlayers[D_80108EA4_2E0F54_name_44].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108EA0_2E0F50_name_44, -10);
                func_8005DCC8_5E8C8(D_80108EA4_2E0F54_name_44, -10);
            }
        }
        HuPrcVSleep();
    }
}

void func_801068CC_2DE97C_name_44(void) {
    omObjData *obj;
    StageWork *work;
    s32 playerNo;
    s32 count;
    s32 side;
    s32 slot;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, func_80106C24_2DECD4_name_44);
    work = obj->data = func_80027154_27D54(sizeof(StageWork), 0x7918);
    count = 0;
    D_80108FC4_2E1074_name_44 = obj;
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            playerNo = D_80108EA0_2E0F50_name_44;
        } else {
            playerNo = D_80108EA4_2E0F54_name_44;
        }
        if (gPlayers[playerNo].flags & 1) {
            switch (gPlayers[playerNo].cpu_difficulty) {
                case 0:
                    count = rand8() % 5 + 3;
                    break;
                case 1:
                    count = rand8() % 5 + 6;
                    break;
                case 2:
                    count = rand8() % 5 + 10;
                    break;
                case 3:
                    count = (rand8() & 3) + 12;
                    break;
            }
            count = 16 - count;
            for (i = 0; i < 16; i++) {
                work->isWrong[side * 16 + i] = 0;
                work->choice[side * 16 + i] = D_80108F00_2E0FB0_name_44[i];
            }
            for (i = 0; i < count; i++) {
                while (TRUE) {
                    slot = rand8() & 0xF;
                    if (work->isWrong[side * 16 + slot] == 0) {
                        while (work->choice[side * 16 + slot] == D_80108F00_2E0FB0_name_44[slot]) {
                            work->choice[side * 16 + slot] = rand8() % 3;
                            work->isWrong[side * 16 + slot] = 1;
                        }
                        break;
                    }
                }
            }
            work->step[side] = -1;
            work->delay[0] = 4;
            for (i = 1; i < 16; i++) {
                work->delay[i] = D_80108AEC_2E0B9C_name_44[i - 1] + 5;
            }
            work->timer[side] = 4;
        }
    }
}

void func_80106C24_2DECD4_name_44(omObjData *obj) {
    StageWork *work = obj->data;

    if (!(gPlayers[D_80108EA0_2E0F50_name_44].flags & 1)) {
        if (D_8010163C_10223C[gPlayers[D_80108EA0_2E0F50_name_44].port] == 0x8000) {
            func_80107BF4_2DFCA4_name_44(0, 0, D_80108EA0_2E0F50_name_44, D_80108F58_2E1008_name_44 == 0);
        }
        if (D_8010163C_10223C[gPlayers[D_80108EA0_2E0F50_name_44].port] == 0x4000) {
            func_80107BF4_2DFCA4_name_44(1, 0, D_80108EA0_2E0F50_name_44, D_80108F58_2E1008_name_44 == 1);
        }
        if (D_8010163C_10223C[gPlayers[D_80108EA0_2E0F50_name_44].port] == 0x2000) {
            func_80107BF4_2DFCA4_name_44(2, 0, D_80108EA0_2E0F50_name_44, D_80108F58_2E1008_name_44 == 2);
        }
    } else if (work->timer[0] != 0) {
        work->timer[0]--;
        if (work->timer[0] == 0) {
            func_80107BF4_2DFCA4_name_44(work->choice[work->step[0]], 0, D_80108EA0_2E0F50_name_44, work->choice[work->step[0]] == D_80108F58_2E1008_name_44);
        }
    }
    if (!(gPlayers[D_80108EA4_2E0F54_name_44].flags & 1)) {
        if (D_8010163C_10223C[gPlayers[D_80108EA4_2E0F54_name_44].port] == 0x8000) {
            func_80107BF4_2DFCA4_name_44(0, 1, D_80108EA4_2E0F54_name_44, D_80108F58_2E1008_name_44 == 0);
        }
        if (D_8010163C_10223C[gPlayers[D_80108EA4_2E0F54_name_44].port] == 0x4000) {
            func_80107BF4_2DFCA4_name_44(1, 1, D_80108EA4_2E0F54_name_44, D_80108F58_2E1008_name_44 == 1);
        }
        if (D_8010163C_10223C[gPlayers[D_80108EA4_2E0F54_name_44].port] == 0x2000) {
            func_80107BF4_2DFCA4_name_44(2, 1, D_80108EA4_2E0F54_name_44, D_80108F58_2E1008_name_44 == 2);
        }
    } else if (work->timer[1] != 0) {
        work->timer[1]--;
        if (work->timer[1] == 0) {
            func_80107BF4_2DFCA4_name_44(work->choice[work->step[1] + 16], 1, D_80108EA4_2E0F54_name_44, work->choice[work->step[1] + 16] == D_80108F58_2E1008_name_44);
        }
    }
}

s32 func_80106F1C_2DEFCC_name_44(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
        if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 0 && gPlayers[D_80108EC0_2E0F70_name_44[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 1 && gPlayers[D_80108EC0_2E0F70_name_44[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 2 && gPlayers[D_80108EC0_2E0F70_name_44[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 3 && gPlayers[D_80108EC0_2E0F70_name_44[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

void func_80107208_2DF2B8_name_44(s32 cursor, s32 target, s32 mode) {
    s32 slots[4];
    s32 leaders[4];
    s32 betTable[32] = {
        -1, 1, 3, 2, 3, 3, 3, 3,
        0, 1, -1, 1, 1, 2, 1, 2,
        0, 1, 0, 1, -1, 1, 1, 2,
        0, 0, 0, 1, 0, 1, -1, -1
    };
    s32 betRange[4] = { 10, 20, 20, 9 };
    s32 betBase[4] = { 90, 60, 20, 1 };
    omObjData *obj;
    CpuKeyWork *work;
    s32 count;
    s32 i;
    s16 ownStars;
    s16 otherStars;

    obj = omAddObj(0x10, 0, 0, -1, func_80107838_2DF8E8_name_44);
    work = obj->data = func_80027154_27D54(sizeof(CpuKeyWork), 0x7918);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    D_80108EE8_2E0F98_name_44 = 0;
    if (mode == 2) {
        if (gPlayers[D_80108EA0_2E0F50_name_44].coins >= 20) {
            count = 0;
            for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108EC0_2E0F70_name_44[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                if (leaders[i] != 0 && gPlayers[D_80108EC0_2E0F70_name_44[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108EB8_2E0F68_name_44 - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[D_80108EC0_2E0F70_name_44[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = func_80106F1C_2DEFCC_name_44();
            }
        } else {
            work->target = func_80106F1C_2DEFCC_name_44();
        }
    }
    if (mode == 3) {
        i = func_80059FD0_5ABD0(D_80108EA0_2E0F50_name_44) * 8;
        i += func_80059FD0_5ABD0(D_80108EA0_2E0F50_name_44) * 2;
        ownStars = gPlayers[D_80108EA0_2E0F50_name_44].stars;
        count = ownStars;
        otherStars = gPlayers[D_80108EA4_2E0F54_name_44].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * D_80108EDC_2E0F8C_name_44 / 100;
        if (work->target < D_80108ED0_2E0F80_name_44) {
            work->target = D_80108ED0_2E0F80_name_44;
        }
    }
}

void func_80107838_2DF8E8_name_44(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    D_80108EE8_2E0F98_name_44 = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
    case 0:
        if (work->timer >= 30) {
            D_80108EE8_2E0F98_name_44 = 0x1000;
            omDelObj(obj);
        }
        break;
    case 1:
        if (work->timer >= 30) {
            D_80108EE8_2E0F98_name_44 = 0x8000;
            omDelObj(obj);
        }
        break;
    case 2:
        if (work->cursor == work->target) {
            D_80108EE8_2E0F98_name_44 = 0x8000;
            omDelObj(obj);
        } else if (work->cursor < work->target) {
            D_80108EE8_2E0F98_name_44 = 0x400;
            work->cursor++;
            work->timer = 0;
        } else if (work->cursor > work->target) {
            D_80108EE8_2E0F98_name_44 = 0x800;
            work->cursor--;
            work->timer = 0;
        }
        break;
    case 3:
        work->cursor = D_80108E84_2E0F34_name_44;
        if (work->cursor == work->target) {
            D_80108EE8_2E0F98_name_44 = 0x8000;
            omDelObj(obj);
        } else if (work->cursor - work->target >= 10) {
            D_80108EE8_2E0F98_name_44 = 0x200;
            work->timer = 0;
        } else if (work->cursor - work->target <= -10) {
            D_80108EE8_2E0F98_name_44 = 0x100;
            work->timer = 0;
        } else if (work->cursor - work->target < 10) {
            D_80108EE8_2E0F98_name_44 = 0x800;
            work->timer = 0;
        } else if (work->cursor - work->target > -10) {
            D_80108EE8_2E0F98_name_44 = 0x400;
            work->timer = 0;
        }
        break;
    }
}

s32 func_801079D8_2DFA88_name_44(void) {
    return D_80108EE8_2E0F98_name_44;
}

void func_801079E4_2DFA94_name_44(void) {
    s32 run;
    s32 value;
    s32 i;
    s32 ok;

    run = 0;
    for (i = 0; i < 16; i++) {
        do {
            value = rand8() % 3;
            ok = TRUE;
            if (i > 0 && value == D_80108F00_2E0FB0_name_44[i - 1]) {
                run++;
                if (run == 3) {
                    run = 2;
                    ok = FALSE;
                }
                if (i >= 4 && D_80108F00_2E0FB0_name_44[i - 3] == D_80108F00_2E0FB0_name_44[i - 2]) {
                    run--;
                    ok = FALSE;
                }
            } else {
                run = 1;
            }
        } while (!ok);
        D_80108F00_2E0FB0_name_44[i] = value;
    }
}

void func_80107B1C_2DFBCC_name_44(void) {
    s32 i;
    s32 value;

    for (i = 0; i < 16; i++) {
        func_8010838C_2E043C_name_44();
        value = D_80108F00_2E0FB0_name_44[i];
        D_80108F58_2E1008_name_44 = value;
        espPosSet(D_80108F4C_2E0FFC_name_44[value], 160, 80);
        espDispOn(D_80108F4C_2E0FFC_name_44[value]);
        HuPrcSleep(D_80108AEC_2E0B9C_name_44[i]);
        espDispOff(D_80108F4C_2E0FFC_name_44[value]);
        HuPrcSleep(5);
    }
    D_80108E80_2E0F30_name_44 = 1;
    omDelPrcObj(NULL);
}

void func_80107BF4_2DFCA4_name_44(s32 kind, s32 index, s32 playerNo, s32 isRight) {
    Vec2f screen;
    Vec pos;
    f32 offsetX[12] = { 40.0f, 40.0f, 25.0f, 45.0f, 50.0f, 40.0f, 80.0f, 80.0f, 5.0f, 95.0f, 100.0f, 110.0f };
    f32 offsetY[12] = { 110.0f, 120.0f, 110.0f, 110.0f, 110.0f, 95.0f, 110.0f, 120.0f, 110.0f, 110.0f, 110.0f, 95.0f };
    f32 offsetZ[6] = { -100.0f, -65.0f, -65.0f, -88.0f, -110.0f, -115.0f };
    omObjData *obj;
    HammerWork *work;

    if (D_80109018_2E10C8_name_44[index] == 0) {
        obj = omAddObj(16, 0, 0, -1, func_80107F28_2DFFD8_name_44);
        obj->data = func_80027154_27D54(sizeof(HammerWork), 0x7918);
        D_80108FC8_2E1078_name_44[index] = obj;
        work = obj->data;
        work->time = 0;
        work->kind = kind;
        work->index = index;
        work->y = 250.0f;
        work->speed = 30.0f;
        work->playerNo = playerNo;
        D_80109018_2E10C8_name_44[index] = 1;
        func_80044494_45094(gPlayers[playerNo].player_obj, 2, 0);
        func_80029FE4_2ABE4(*gPlayers[playerNo].player_obj->omObj1->model, 6.0f);
        func_8007959C_7A19C(0x3EA);
        work->flags = 0;
        work->scale = 1.0f;
        work->unk_28 = 255.0f;
        work->isRight = isRight;
        D_80109020_2E10D0_name_44[index].x = gPlayers[playerNo].player_obj->coords.x + offsetX[index * 6 + gPlayers[playerNo].character];
        D_80109020_2E10D0_name_44[index].y = gPlayers[playerNo].player_obj->coords.y + offsetY[index * 6 + gPlayers[playerNo].character];
        D_80109020_2E10D0_name_44[index].z = gPlayers[playerNo].player_obj->coords.z + offsetZ[gPlayers[playerNo].character];
        pos.x = D_80109020_2E10D0_name_44[index].x;
        pos.y = D_80109020_2E10D0_name_44[index].y;
        pos.z = D_80109020_2E10D0_name_44[index].z;
        func_800207C4_213C4(0, &pos, &screen);
        work->screenX = screen.x;
        work->screenY = screen.y;
    }
}

void func_80107F28_2DFFD8_name_44(omObjData *obj) {
    HammerWork *work = obj->data;
    u32 step;

    work->time++;
    if (work->time == 6) {
        espPosSet(D_80108F60_2E1010_name_44[work->index], work->screenX - 10, work->screenY - 10);
        espDispOn(D_80108F60_2E1010_name_44[work->index]);
        func_8001A854_1B454(D_80108F60_2E1010_name_44[work->index], 0, 0);
        func_801085BC_2E066C_name_44(work->index, work->y);
    }
    if (work->time == 12) {
        espDispOff(D_80108F60_2E1010_name_44[work->index]);
    }
    if (work->time == 10) {
        func_800298A4_2A4A4(D_80109000_2E10B0_name_44[work->kind * 2 + work->index], 4, 0);
        D_800FC834_FD434[D_80109000_2E10B0_name_44[work->kind * 2 + work->index]].pos.y = work->y;
        work->scale = 1.0f;
        func_800297E8_2A3E8(D_80109000_2E10B0_name_44[work->kind * 2 + work->index], 0.0f, 0.0f, 0.0f);
        func_80044530_45130(gPlayers[work->playerNo].player_obj, 1, 0, 5, 2);
        func_80029FE4_2ABE4(*gPlayers[work->playerNo].player_obj->omObj1->model, 1.0f);
        func_8007975C_7A35C(0x3D5, work->playerNo);
        if (work->kind == D_80108F58_2E1008_name_44) {
            D_80108FB8_2E1068_name_44[work->index]++;
            work->isRight = TRUE;
        } else {
            work->isRight = FALSE;
        }
    }
    step = work->time - 11;
    if (step < 7) {
        work->scale = func_800B83C0_B8FC0((s32)step * 270.0f / 6.0f + -90.0f) + 1.0f;
        func_800297E8_2A3E8(D_80109000_2E10B0_name_44[work->kind * 2 + work->index], work->scale, work->scale, work->scale);
        D_800FC834_FD434[D_80109000_2E10B0_name_44[work->kind * 2 + work->index]].pos.y = work->y;
    }
    if (work->time >= 18 && !(work->flags & 1)) {
        D_800FC834_FD434[D_80109000_2E10B0_name_44[work->kind * 2 + work->index]].pos.y = work->y;
        work->y -= work->speed;
        work->speed += 2.0f;
        if (work->y <= 100.0f) {
            work->flags |= 1;
            D_80109018_2E10C8_name_44[work->index] = 0;
            func_800298A4_2A4A4(D_80109000_2E10B0_name_44[work->kind * 2 + work->index], 4, 4);
        }
    }
    if (work->time == 23) {
        D_80108FC8_2E1078_name_44[work->index] = NULL;
        omDelObj(obj);
    }
}

void func_8010838C_2E043C_name_44(void) {
    s32 players[2] = { D_80108EA0_2E0F50_name_44, D_80108EA4_2E0F54_name_44 };
    StageWork *work;
    s32 i;
    s32 j;

    work = D_80108FC4_2E1074_name_44->data;
    for (i = 0; i < 2; i++) {
        if (D_80108FC8_2E1078_name_44[i] != NULL) {
            D_80109018_2E10C8_name_44[i] = 0;
            func_80044530_45130(gPlayers[players[i]].player_obj, 1, 0, 5, 2);
            func_80029FE4_2ABE4(*gPlayers[players[i]].player_obj->omObj1->model, 1.0f);
            omDelObj(D_80108FC8_2E1078_name_44[i]);
            D_80108FC8_2E1078_name_44[i] = NULL;
            if (D_80108FD0_2E1080_name_44[i] != NULL) {
                D_80108FD8_2E1088_name_44[i] = 1;
                espDispOff(D_80108F70_2E1020_name_44[i]);
            }
            espDispOff(D_80108F60_2E1010_name_44[i]);
            for (j = 0; j < 3; j++) {
                func_800298A4_2A4A4(D_80109000_2E10B0_name_44[j * 2 + i], 4, 4);
                func_800297E8_2A3E8(D_80109000_2E10B0_name_44[j * 2 + i], 1.0f, 1.0f, 1.0f);
                D_800FC834_FD434[D_80109000_2E10B0_name_44[j * 2 + i]].pos.y = 0.0f;
            }
        }
        work->step[i]++;
        work->timer[i] = 4;
    }
}

void func_801085BC_2E066C_name_44(s32 index, f32 y) {
    Vec pos;
    Vec2f screen;
    s32 offsetX[5] = { 0, 0, -16, 0, 0 };
    s32 offsetY[5] = { 0, 16, 0, -16, 0 };
    omObjData *obj;
    FlashWork *work;
    s32 x;
    s32 screenY;

    if (D_80108FD0_2E1080_name_44[index] != NULL) {
        omDelObj(D_80108FD0_2E1080_name_44[index]);
    }
    obj = omAddObj(16, 0, 0, -1, func_80108750_2E0800_name_44);
    obj->data = func_80027154_27D54(0x48, 0x7918);
    D_80108FD0_2E1080_name_44[index] = obj;
    work = obj->data;
    pos.x = D_80108B98_2E0C48_name_44[index].x;
    pos.y = y;
    pos.z = D_80108B98_2E0C48_name_44[index].z;
    func_800207C4_213C4(0, &pos, &screen);
    x = (s32)screen.x + offsetX[0];
    screenY = (s32)screen.y + offsetY[0];
    espPosSet(D_80108F70_2E1020_name_44[index], x, screenY);
    work->time = 0;
    work->index = index;
}

void func_80108750_2E0800_name_44(omObjData *obj) {
    FlashWork *work = obj->data;

    if (work->time == 0) {
        espDispOn(D_80108F70_2E1020_name_44[work->index]);
        func_8001A854_1B454(D_80108F70_2E1020_name_44[work->index], 0, 0);
        func_8001A89C_1B49C(D_80108F70_2E1020_name_44[work->index], 1);
    }
    if (work->time == 11) {
        espDispOff(D_80108F70_2E1020_name_44[work->index]);
    }
    if (work->time == 12 || D_80108FD8_2E1088_name_44[work->index] == 1) {
        D_80108FD0_2E1080_name_44[work->index] = NULL;
        D_80108FD8_2E1088_name_44[work->index] = 0;
        omDelObj(obj);
    }
    work->time++;
}

void func_80108870_2E0920_name_44(void) {
    omAddObj(0x10, 0, 0, -1, func_801088A4_2E0954_name_44);
}

void func_801088A4_2E0954_name_44(omObjData *obj) {
}

void func_801088AC_2E095C_name_44(void) {
    while (D_80108FE0_2E1090_name_44 == 0) {
        func_80079D10_7A910(D_80108EA0_2E0F50_name_44, 10, 0, 10);
        func_80079D10_7A910(D_80108EA4_2E0F54_name_44, 10, 0, 10);
        HuPrcSleep(20);
    }
    omDelPrcObj(NULL);
}
