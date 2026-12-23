#include "common.h"
#include "game/board.h"
#include "game/duel.h"

typedef struct RowWork {
    /* 0x00 */ s32 side;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 slot;
    /* 0x0C */ f32 angle;
} RowWork;

typedef struct HitWork {
    /* 0x00 */ s32 side;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 playerNo;
    /* 0x0C */ s32 unk_0C;
} HitWork;

/* where and when two attacks meet, and whether they are meeting now */
typedef struct HitState {
    /* 0x00 */ Vec offset;
    /* 0x0C */ f32 time;
    /* 0x10 */ s32 isActive;
} HitState;

typedef struct RopeWork {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 playerNo;
    /* 0x08 */ f32 x;
    /* 0x0C */ s32 index;
    /* 0x10 */ f32 points[100];
} RopeWork;

typedef struct ShotWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} ShotWork;

typedef struct SparkWork {
    /* 0x00 */ u8 color[3][4];
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 length;
    /* 0x1C */ Vec dir;
    /* 0x28 */ f32 speed;
} SparkWork;

extern s32 D_8010A098_2C8018_PirateDuel[];
extern s32 D_80109DE0_2C7D60_PirateDuel[];
extern s32 D_80109DE8_2C7D68_PirateDuel;
extern s32 D_80109D94_2C7D14_PirateDuel;
extern s32 D_80109D90_2C7D10_PirateDuel;
extern u16 D_800F6098_F6C98[];
extern s32 D_80109D98_2C7D18_PirateDuel[];
extern BoardStatus D_80101510_102110[];
extern s32 D_80109DA8_2C7D28_PirateDuel;
extern s32 D_80109D70_2C7CF0_PirateDuel;
extern s32 D_80109D74_2C7CF4_PirateDuel;
extern Object *D_8010A0B8_2C8038_PirateDuel;
extern s32 D_8010A060_2C7FE0_PirateDuel;
extern s32 D_80109DB0_2C7D30_PirateDuel[];
extern PanelMove D_801098A0_2C7820_PirateDuel[];
extern s32 D_80109B10_2C7A90_PirateDuel;
extern Vec2f D_800FD854_FE454;
extern Vec2f D_800FC990_FD590;
extern s16 D_800FA604_FB204;
extern u8 D_800F851A_F911A;
extern s32 D_80109DCC_2C7D4C_PirateDuel;
extern s32 D_80109DC0_2C7D40_PirateDuel;
extern s32 D_80109D88_2C7D08_PirateDuel;
extern u16 D_800F9D24_FA924[];
extern s32 D_80109DC4_2C7D44_PirateDuel;
extern u8 D_01164160[];
extern s32 D_80109D80_2C7D00_PirateDuel;
extern s32 D_80109D8C_2C7D0C_PirateDuel;
extern s32 D_80109D84_2C7D04_PirateDuel;
extern s32 D_80109D78_2C7CF8_PirateDuel;
extern s32 D_80109D7C_2C7CFC_PirateDuel;
extern u16 D_8010A070_2C7FF0_PirateDuel[];
extern u16 D_8010A07A_2C7FFA_PirateDuel[];
extern u16 D_8010A088_2C8008_PirateDuel[];
extern u16 D_8010A08C_2C800C_PirateDuel[];
extern s32 D_8010A090_2C8010_PirateDuel[];
extern s16 D_80109DFC_2C7D7C_PirateDuel[];
extern s16 D_80109DF4_2C7D74_PirateDuel[];
extern s32 D_80109DEC_2C7D6C_PirateDuel;
extern s32 D_80109DF0_2C7D70_PirateDuel;
extern s32 D_80109DC8_2C7D48_PirateDuel;
extern s32 D_80109DD0_2C7D50_PirateDuel[];
extern s16 D_80109E08_2C7D88_PirateDuel[][150];
extern u8 D_800FDBE0_FE7E0;
extern u8 D_800FDBCA_FE7CA;
extern Vtx *D_8010A0C0_2C8040_PirateDuel[];
extern Gfx *D_8010A0E0_2C8060_PirateDuel[];
extern omObjData *D_8010A100_2C8080_PirateDuel;
extern s32 D_80109BAC_2C7B2C_PirateDuel;
extern HitState D_80109B98_2C7B18_PirateDuel;
extern f32 D_80109BA4_2C7B24_PirateDuel;
extern u8 D_80109BB0_2C7B30_PirateDuel[][4];
extern s32 D_8010A0A0_2C8020_PirateDuel[];

void func_80106B5C_2C4ADC_PirateDuel(omObjData *obj);
void func_80042E44_43A44(Vec *arg0, f32 arg1);
void func_8002D274_2DE74(s16 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8002D2B4_2DEB4(s16 arg0, f32 x, f32 y, f32 z);
s32 func_80027FA4_28BA4(s32 attr, void *dl, s32 mode);
void func_8005AA98_5B698(s16 arg0);
s32 func_80059FD0_5ABD0(s32);
s32 func_800A5610_A6210(char *);
void func_80069764_6A364(s16 arg0);
void func_801055E8_2C3568_PirateDuel(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105724_2C36A4_PirateDuel(omObjData *obj);
void func_80105640_2C35C0_PirateDuel(omObjData *obj);
void func_80105514_2C3494_PirateDuel(omObjData *obj);
void func_800600F8_60CF8(s32, s16, s16);
void func_801070F4_2C5074_PirateDuel(s32 cursor, s32 target, s32 mode);
s32 func_8010511C_2C309C_PirateDuel(void);
s32 func_801078C4_2C5844_PirateDuel(void);
s32 BoardSpaceGet(s32 arg0, s32 arg1);
void func_80107724_2C56A4_PirateDuel(omObjData *obj);
void func_8010298C_2C090C_PirateDuel(void);
void func_80057730_58330(s32, s32);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2);
void func_80102CA0_2C0C20_PirateDuel(void);
void func_80102BC0_2C0B40_PirateDuel(omObjData *obj);
s16 func_80104FB4_2C2F34_PirateDuel(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6);
void func_8005FE10_60A10(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_800798F8_7A4F8(s32 seNo, s32 pan);
s16 func_800691FC_69DFC(s16 mesNo, ...);
void func_8006961C_6A21C(s16 arg0, f32 arg1, f32 arg2);
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y);
void func_8001A788_1B388(u16 arg0, u16 arg1);
void func_80107E20_2C5DA0_PirateDuel(void);
void func_80108000_2C5F80_PirateDuel(omObjData *obj);
void func_801093D8_2C7358_PirateDuel(omObjData *obj);
void func_80109648_2C75C8_PirateDuel(omObjData *obj);
void func_801078D0_2C5850_PirateDuel(void);
void func_80108384_2C6304_PirateDuel(f32 x, f32 y, f32 z, u8 time);
void func_80108F98_2C6F18_PirateDuel(omObjData *obj);
void func_80109344_2C72C4_PirateDuel(s32 side);
void func_801094D4_2C7454_PirateDuel(s32 side);

void func_80102800_2C0780_PirateDuel(void) {
    omInitObjMan(30, 15);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_8010298C_2C090C_PirateDuel();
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
    omAddPrcObj(func_80102CA0_2C0C20_PirateDuel, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102BC0_2C0B40_PirateDuel);
}

void func_8010298C_2C090C_PirateDuel(void) {
    s32 mask;
    s32 i;

    D_80109D94_2C7D14_PirateDuel = -1;
    D_80109D88_2C7D08_PirateDuel = 0;
    D_8010A060_2C7FE0_PirateDuel = 0;
    if (_CheckFlag(23) == 0) {
        D_8010A060_2C7FE0_PirateDuel = 1;
    }
    mask = D_800F8CE4_F98E4.unk_38;
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 1;
            D_8010A060_2C7FE0_PirateDuel = 0;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 1;
            D_8010A060_2C7FE0_PirateDuel = 1;
        }
    }
    D_80109D90_2C7D10_PirateDuel = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        D_80109D90_2C7D10_PirateDuel++;
    }
    D_80109DA8_2C7D28_PirateDuel = 1;
    D_80109D98_2C7D18_PirateDuel[i] = 1;
    mask = D_800F8CE4_F98E4.unk_36;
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
            D_80109DA8_2C7D28_PirateDuel++;
            D_80109D98_2C7D18_PirateDuel[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        D_80109DE0_2C7D60_PirateDuel[i] = 0;
        D_8010A098_2C8018_PirateDuel[i] = 0;
    }
    if (D_80109DA8_2C7D28_PirateDuel == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (D_80109D98_2C7D18_PirateDuel[i] == 1 && i != D_80109D90_2C7D10_PirateDuel) {
                D_80109D94_2C7D14_PirateDuel = i;
                break;
            }
        }
    }
    D_80109DC4_2C7D44_PirateDuel = GwSystem.current_turn;
}

void func_80102BC0_2C0B40_PirateDuel(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C14_2C0B94_PirateDuel(void) {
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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BC0_2C7B40_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BCC_2C7B4C_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BD8_2C7B58_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80102CA0_2C0C20_PirateDuel);

void func_80104B88_2C2B08_PirateDuel(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (D_80109D80_2C7D00_PirateDuel == 3) {
        sprintf(coins, "%d", D_80109D74_2C7CF4_PirateDuel);
        func_8008D974_8E574((u32)coins, 0);
    }
    if (D_80109D80_2C7D00_PirateDuel == 4) {
        sprintf(coins, "%d", D_80109D74_2C7CF4_PirateDuel);
        sprintf(player, "%c%c", 24, gPlayers[D_80109D8C_2C7D0C_PirateDuel].character);
        func_8008D974_8E574((u32)player, 0);
        func_8008D974_8E574((u32)coins, 1);
        func_8008D974_8E574((u32)player, 2);
    }
    if (D_80109D80_2C7D00_PirateDuel == 5) {
        sprintf(coins, "%c%c", 24, gPlayers[D_80109D8C_2C7D0C_PirateDuel].character);
        func_8008D974_8E574((u32)coins, 0);
    }
    func_8008DACC_8E6CC(1, size, D_80109D84_2C7D04_PirateDuel);
    win = func_80104FB4_2C2F34_PirateDuel(D_80109D78_2C7CF8_PirateDuel, D_80109D7C_2C7CFC_PirateDuel, size[0], size[1], 0, 0, 200);
    if (D_80109D88_2C7D08_PirateDuel & 1) {
        func_80057534_58134(win);
    }
    if (D_80109D80_2C7D00_PirateDuel == 3 || D_80109D80_2C7D00_PirateDuel == 5) {
        func_80089308_89F08(win, (u32)coins, 0);
    }
    if (D_80109D80_2C7D00_PirateDuel == 4) {
        func_80089308_89F08(win, (u32)player, 0);
        func_80089308_89F08(win, (u32)coins, 1);
        func_80089308_89F08(win, (u32)player, 2);
    }
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, D_80109D84_2C7D04_PirateDuel, -1, -1);
    func_80057A78_58678(win, D_80109D90_2C7D10_PirateDuel, D_80109D94_2C7D14_PirateDuel);
    if (D_80109D80_2C7D00_PirateDuel == 1 && (gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1) && (gPlayers[D_80109D94_2C7D14_PirateDuel].flags & 1)) {
        func_801070F4_2C5074_PirateDuel(0, 0, 0);
    }
    while (1) {
        switch (D_80109D80_2C7D00_PirateDuel) {
        case 1:
            if ((gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1) && (gPlayers[D_80109D94_2C7D14_PirateDuel].flags & 1)) {
                pressed = func_801078C4_2C5844_PirateDuel() & 0x1000;
            } else {
                pressed = func_8010511C_2C309C_PirateDuel() & 0x1000;
            }
            if (pressed != 0) {
                func_8007959C_7A19C(2);
                D_80109D70_2C7CF0_PirateDuel = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            if (D_80109D88_2C7D08_PirateDuel & 1) {
                func_8005762C_5822C(win);
            } else {
                func_8008CCA8_8D8A8(win);
            }
            D_80109D70_2C7CF0_PirateDuel = 1;
            omDelPrcObj(NULL);
            break;
        }
        HuPrcVSleep();
    }
}

s16 func_80104FB4_2C2F34_PirateDuel(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6) {
    s16 win;

    win = func_800888A8_894A8(x, y, w, h, arg4, arg5);
    func_80089284_89E84(win, 0x40, 0x40);
    func_80089A48_8A648(win, 0);
    func_8008D88C_8E48C(win);
    func_80089B2C_8A72C(win, arg6);
    if (D_80109D94_2C7D14_PirateDuel != -1) {
        func_8008D59C_8E19C(win, (1 << gPlayers[D_80109D90_2C7D10_PirateDuel].port) | (1 << gPlayers[D_80109D94_2C7D14_PirateDuel].port));
    } else {
        func_8008D59C_8E19C(win, 1 << gPlayers[D_80109D90_2C7D10_PirateDuel].port);
    }
    return win;
}

s32 func_8010511C_2C309C_PirateDuel(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1)) {
        keys = D_800F6098_F6C98[gPlayers[D_80109D90_2C7D10_PirateDuel].port];
    }
    if (D_80109D94_2C7D14_PirateDuel != -1 && keys == 0) {
        if (!(gPlayers[D_80109D94_2C7D14_PirateDuel].flags & 1)) {
            keys = D_800F6098_F6C98[gPlayers[D_80109D94_2C7D14_PirateDuel].port];
        }
    }
    return keys;
}

void func_801051DC_2C315C_PirateDuel(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    D_80109D70_2C7CF0_PirateDuel = 0;
    obj = omAddObj(0x12, 0, 0, -1, func_80105514_2C3494_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(PanelWork), 0x7918);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80109D98_2C7D18_PirateDuel[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_80109D90_2C7D10_PirateDuel) {
                slot = 3;
            } else if (i == D_80109D94_2C7D14_PirateDuel) {
                slot = 2;
            } else {
                slot = others;
                D_80109DB0_2C7D30_PirateDuel[slot] = i;
                others = slot + 1;
            }
            if (D_801098A0_2C7820_PirateDuel[index].pos[slot][0] != -1) {
                status->xPos = D_801098A0_2C7820_PirateDuel[index].pos[slot][0];
            }
            if (D_801098A0_2C7820_PirateDuel[index].pos[slot][1] != -1) {
                status->yPos = D_801098A0_2C7820_PirateDuel[index].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_801098A0_2C7820_PirateDuel[index].time - 1;
            if (D_801098A0_2C7820_PirateDuel[index].pos[slot][2] != -1) {
                status->unk_18 = D_801098A0_2C7820_PirateDuel[index].pos[slot][2];
            }
            if (D_801098A0_2C7820_PirateDuel[index].pos[slot][3] != -1) {
                status->unk_1C = D_801098A0_2C7820_PirateDuel[index].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_80109B10_2C7A90_PirateDuel == 1) {
        status = &D_80101510_102110[D_80109D90_2C7D10_PirateDuel];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_801098A0_2C7820_PirateDuel[index].time - 1;
    }
}

void func_80105514_2C3494_PirateDuel(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80109D98_2C7D18_PirateDuel[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                count++;
            }
        }
    }
    if (count == D_80109DA8_2C7D28_PirateDuel) {
        D_80109D70_2C7CF0_PirateDuel = 1;
        omDelObj(obj);
    }
}

void func_801055AC_2C352C_PirateDuel(void) {
    func_80069764_6A364(60);
    omAddObj(0x10, 0, 0, -1, func_801055E8_2C3568_PirateDuel);
}

void func_801055E8_2C3568_PirateDuel(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        if (D_8010A060_2C7FE0_PirateDuel != 0) {
            func_80079614_7A214(20);
        }
        obj->func = func_80105640_2C35C0_PirateDuel;
    }
}

void func_80105640_2C35C0_PirateDuel(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80105694_2C3614_PirateDuel(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_80105724_2C36A4_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(ShrinkWork), 0x7918);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

void func_80105724_2C36A4_PirateDuel(omObjData *obj) {
    ShrinkWork *work = obj->data;

    D_8010A0B8_2C8038_PirateDuel->scale.x += work->scaleSpeed;
    D_8010A0B8_2C8038_PirateDuel->scale.y += work->scaleSpeed;
    D_8010A0B8_2C8038_PirateDuel->scale.z += work->scaleSpeed;
    D_8010A0B8_2C8038_PirateDuel->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        func_800442DC_44EDC(D_8010A0B8_2C8038_PirateDuel);
        omDelObj(obj);
    }
}

void func_801057B4_2C3734_PirateDuel(void) {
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
    win = func_80104FB4_2C2F34_PirateDuel(70, 178, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x212, -1, -1);
    cursor = 0;
    count = D_80109DA8_2C7D28_PirateDuel - 1;
    if (D_80109DA8_2C7D28_PirateDuel == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < D_80109DA8_2C7D28_PirateDuel; i++) {
        rows[i] = *src++;
    }
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1) {
        func_801070F4_2C5074_PirateDuel(cursor, 0, 2);
    }
    while (1) {
        keys = func_8010511C_2C309C_PirateDuel();
        if (gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1) {
            keys = func_801078C4_2C5844_PirateDuel();
        }
        if ((keys & 0x8000) && BoardSpaceGet(D_80109DB0_2C7D30_PirateDuel[cursor], 1)) {
            func_8007959C_7A19C(2);
            D_80109D70_2C7CF0_PirateDuel = 1;
            D_80109D94_2C7D14_PirateDuel = D_80109DB0_2C7D30_PirateDuel[cursor];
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

void func_80105A80_2C3A00_PirateDuel(void) {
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

    turn = D_80109DC4_2C7D44_PirateDuel;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(D_80109D90_2C7D10_PirateDuel)->coins;
    otherCoins = BoardPlayerGet(D_80109D94_2C7D14_PirateDuel)->coins;
    D_80109DCC_2C7D4C_PirateDuel = ownCoins;
    if (ownCoins > otherCoins) {
        D_80109DCC_2C7D4C_PirateDuel = otherCoins;
    }
    kind++;
    while (D_80109DCC_2C7D4C_PirateDuel < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    D_80109D74_2C7CF4_PirateDuel = D_80109DC0_2C7D40_PirateDuel = minBets[kind];
    x = 47;
    y = 46;
    bet = D_80109D74_2C7CF4_PirateDuel;
    sprintf(header, "", bet);
    func_8008D974_8E574((u32)header, 0);
    func_8008DACC_8E6CC(1, size, 0x213);
    win = func_80104FB4_2C2F34_PirateDuel(24, 72, size[0], size[1], 0, 0, 200);
    func_80089308_89F08(win, (u32)header, 0);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x213, -1, -1);
    HuPrcVSleep();
    func_80089284_89E84(win, 0x10004, 0x10004);
    BET_DRAW(win, bet);
    func_80057730_58330(win, D_80109D90_2C7D10_PirateDuel);
    func_8005DCC8_5E8C8(D_80109D90_2C7D10_PirateDuel, -D_80109D74_2C7CF4_PirateDuel);
    func_8005DCC8_5E8C8(D_80109D94_2C7D14_PirateDuel, -D_80109D74_2C7CF4_PirateDuel);
    func_80089284_89E84(win, 4, 4);
    if (gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1) {
        func_801070F4_2C5074_PirateDuel(D_80109D74_2C7CF4_PirateDuel, D_80109DCC_2C7D4C_PirateDuel, 3);
    }
    while (1) {
        D_80109D74_2C7CF4_PirateDuel = bet;
        keys = D_800F6098_F6C98[gPlayers[D_80109D90_2C7D10_PirateDuel].port];
        if (gPlayers[D_80109D90_2C7D10_PirateDuel].flags & 1) {
            keys = func_801078C4_2C5844_PirateDuel();
        }
        if (keys & 0x8000) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            func_8008CCA8_8D8A8(win);
            D_80109D70_2C7CF0_PirateDuel = 1;
            omDelPrcObj(NULL);
        } else if (keys & 0x800) {
            if (gPlayers[D_80109D90_2C7D10_PirateDuel].coins > 0 && gPlayers[D_80109D94_2C7D14_PirateDuel].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80109D90_2C7D10_PirateDuel, -1);
                func_8005DCC8_5E8C8(D_80109D94_2C7D14_PirateDuel, -1);
            }
        } else if (keys & 0x400) {
            if (bet > D_80109DC0_2C7D40_PirateDuel) {
                bet--;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80109D90_2C7D10_PirateDuel, 1);
                func_8005DCC8_5E8C8(D_80109D94_2C7D14_PirateDuel, 1);
            }
        } else if (keys & 0x200) {
            if (bet - 10 >= D_80109DC0_2C7D40_PirateDuel) {
                bet -= 10;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80109D90_2C7D10_PirateDuel, 10);
                func_8005DCC8_5E8C8(D_80109D94_2C7D14_PirateDuel, 10);
            }
        } else if (keys & 0x100) {
            if (gPlayers[D_80109D90_2C7D10_PirateDuel].coins >= 10 && gPlayers[D_80109D94_2C7D14_PirateDuel].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80109D90_2C7D10_PirateDuel, -10);
                func_8005DCC8_5E8C8(D_80109D94_2C7D14_PirateDuel, -10);
            }
        }
        HuPrcVSleep();
    }
}

void func_801062FC_2C427C_PirateDuel(void) {
    omObjData *obj;
    ShotWork *work;
    s32 side;
    s32 row;
    s32 count;
    s32 i;
    s32 slot;

    obj = omAddObj(16, 0, 0, -1, func_80106B5C_2C4ADC_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(ShotWork), 0x7918);
    D_80109DD0_2C7D50_PirateDuel[D_80109D90_2C7D10_PirateDuel] = 0;
    D_80109DD0_2C7D50_PirateDuel[D_80109D94_2C7D14_PirateDuel] = 0;
    for (side = 0; side < 2; side++) {
        count = rand8() % 5 + 7;
        for (row = 0; row < 5; row++) {
            for (i = 0; i < 30; i++) {
                D_80109E08_2C7D88_PirateDuel[side][row * 30 + i] = 0;
            }
            for (i = 0; i < count; i++) {
                while (TRUE) {
                    slot = rand8() % 30;
                    if (D_80109E08_2C7D88_PirateDuel[side][row * 30 + slot] == 0) {
                        D_80109E08_2C7D88_PirateDuel[side][row * 30 + slot] = 1;
                        break;
                    }
                }
            }
        }
    }
    work->unk_04 = 0;
}

void func_801064E8_2C4468_PirateDuel(void) {
    s32 buttons[3] = { 0x8000, 0x4000, 0x2000 };
    s32 wait[2];
    s32 delays[4] = { 4, 3, 2, 1 };
    s32 playerNo;
    s32 key;
    s32 miss;
    s32 i;
    s32 side;

    for (i = 0; i < 2; i++) {
        if (playerNo == 0) { /* used before it is set in the original */
            playerNo = D_80109D90_2C7D10_PirateDuel;
        } else {
            playerNo = D_80109D94_2C7D14_PirateDuel;
        }
        wait[i] = delays[gPlayers[playerNo].cpu_difficulty] * 6 + rand8() % 6 - 3;
        if (wait[i] <= 0) {
            wait[i] = 1;
        }
    }
    while (D_80109D70_2C7CF0_PirateDuel == 0) {
        key = -1;
        playerNo = D_80109D90_2C7D10_PirateDuel;
        side = 0;
        if (D_8010A098_2C8018_PirateDuel[side] == 0) {
            if (!(gPlayers[playerNo].flags & 1)) {
                for (i = 0; i < 3; i++) {
                    if (D_8010163C_10223C[gPlayers[playerNo].port] == buttons[i]) {
                        key = i;
                        break;
                    }
                }
                if (key >= 0) {
                    if (key == D_8010A0A0_2C8020_PirateDuel[D_8010A090_2C8010_PirateDuel[side]]) {
                        func_80109344_2C72C4_PirateDuel(side);
                    } else {
                        func_801094D4_2C7454_PirateDuel(side);
                    }
                }
            } else {
                wait[side]--;
                if (wait[side] == 0) {
                    miss = FALSE;
                    if (gPlayers[playerNo].cpu_difficulty == 0) {
                        miss = rand8() % 11 == 0;
                    }
                    if (miss) {
                        func_801094D4_2C7454_PirateDuel(side);
                    } else {
                        func_80109344_2C72C4_PirateDuel(side);
                    }
                    wait[side] = delays[gPlayers[playerNo].cpu_difficulty] * 6 + rand8() % 6 - 3;
                    if (wait[side] <= 0) {
                        wait[side] = 1;
                    }
                }
            }
        }
        key = -1;
        playerNo = D_80109D94_2C7D14_PirateDuel;
        side = 1;
        if (D_8010A098_2C8018_PirateDuel[side] == 0) {
            if (!(gPlayers[playerNo].flags & 1)) {
                for (i = 0; i < 3; i++) {
                    if (D_8010163C_10223C[gPlayers[playerNo].port] == buttons[i]) {
                        key = i;
                        break;
                    }
                }
                if (key >= 0) {
                    if (key == D_8010A0A0_2C8020_PirateDuel[D_8010A090_2C8010_PirateDuel[side]]) {
                        func_80109344_2C72C4_PirateDuel(side);
                    } else {
                        func_801094D4_2C7454_PirateDuel(side);
                    }
                }
            } else {
                wait[side]--;
                if (wait[side] == 0) {
                    miss = FALSE;
                    if (gPlayers[playerNo].cpu_difficulty == 0) {
                        miss = rand8() % 11 == 0;
                    }
                    if (miss) {
                        func_801094D4_2C7454_PirateDuel(side);
                    } else {
                        func_80109344_2C72C4_PirateDuel(side);
                    }
                    wait[side] = delays[gPlayers[playerNo].cpu_difficulty] * 6 + rand8() % 6 - 3;
                    if (wait[side] <= 0) {
                        wait[side] = 1;
                    }
                }
            }
        }
        if (D_8010A090_2C8010_PirateDuel[0] == 5) {
            if (D_8010A090_2C8010_PirateDuel[1] == D_8010A090_2C8010_PirateDuel[0]) {
                D_80109DC8_2C7D48_PirateDuel = 1;
            } else {
                D_80109DC8_2C7D48_PirateDuel = 2;
            }
            break;
        }
        if (D_8010A090_2C8010_PirateDuel[1] == 5) {
            D_80109DC8_2C7D48_PirateDuel = 3;
            break;
        }
        HuPrcVSleep();
    }
    D_80109D70_2C7CF0_PirateDuel = 1;
    for (i = 0; i < 2; i++) {
        espDispOff(D_8010A088_2C8008_PirateDuel[i]);
        espDispOff(D_8010A08C_2C800C_PirateDuel[i]);
    }
    for (i = 0; i < 10; i++) {
        espDispOff(D_8010A070_2C7FF0_PirateDuel[i]);
    }
    omDelPrcObj(NULL);
}

void func_80106B5C_2C4ADC_PirateDuel(omObjData *obj) {
    ShotWork *work;

    func_801078D0_2C5850_PirateDuel();
    if (D_8010A098_2C8018_PirateDuel[0] == 0 && D_8010A098_2C8018_PirateDuel[1] == 0) {
        work = obj->data;
        if (D_80109E08_2C7D88_PirateDuel[0][work->unk_04] != 0) {
            if (D_80109DE0_2C7D60_PirateDuel[0] == 0) {
                func_80044494_45094(gPlayers[D_80109D90_2C7D10_PirateDuel].player_obj, 3, 0);
            }
            D_80109DE0_2C7D60_PirateDuel[0] = 1;
        }
        if (D_80109E08_2C7D88_PirateDuel[1][work->unk_04] != 0) {
            if (D_80109DE0_2C7D60_PirateDuel[1] == 0) {
                func_80044530_45130(gPlayers[D_80109D94_2C7D14_PirateDuel].player_obj, 3, 0, 5, 0);
            }
            D_80109DE0_2C7D60_PirateDuel[1] = 1;
        }
        if (func_80029CE4_2A8E4(*gPlayers[D_80109D90_2C7D10_PirateDuel].player_obj->omObj1->model) >= func_80029D0C_2A90C(*gPlayers[D_80109D90_2C7D10_PirateDuel].player_obj->omObj1->model)) {
            D_80109DE0_2C7D60_PirateDuel[0] = 0;
        }
        if (func_80029CE4_2A8E4(*gPlayers[D_80109D94_2C7D14_PirateDuel].player_obj->omObj1->model) >= func_80029D0C_2A90C(*gPlayers[D_80109D94_2C7D14_PirateDuel].player_obj->omObj1->model)) {
            D_80109DE0_2C7D60_PirateDuel[1] = 0;
        }
        if (D_80109D70_2C7CF0_PirateDuel == 1) {
            omDelObj(obj);
        }
        work->unk_04 = (work->unk_04 + 1) % 150;
    }
}

s32 func_80106E08_2C4D88_PirateDuel(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
        if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 0 && gPlayers[D_80109DB0_2C7D30_PirateDuel[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
            if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 1 && gPlayers[D_80109DB0_2C7D30_PirateDuel[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
            if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 2 && gPlayers[D_80109DB0_2C7D30_PirateDuel[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
            if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 3 && gPlayers[D_80109DB0_2C7D30_PirateDuel[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

void func_801070F4_2C5074_PirateDuel(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, func_80107724_2C56A4_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(CpuKeyWork), 0x7918);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    D_80109DE8_2C7D68_PirateDuel = 0;
    if (mode == 2) {
        if (gPlayers[D_80109D90_2C7D10_PirateDuel].coins >= 20) {
            count = 0;
            for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80109DB0_2C7D30_PirateDuel[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                if (leaders[i] != 0 && gPlayers[D_80109DB0_2C7D30_PirateDuel[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80109DA8_2C7D28_PirateDuel - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[D_80109DB0_2C7D30_PirateDuel[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = func_80106E08_2C4D88_PirateDuel();
            }
        } else {
            work->target = func_80106E08_2C4D88_PirateDuel();
        }
    }
    if (mode == 3) {
        i = func_80059FD0_5ABD0(D_80109D90_2C7D10_PirateDuel) * 8;
        i += func_80059FD0_5ABD0(D_80109D90_2C7D10_PirateDuel) * 2;
        ownStars = gPlayers[D_80109D90_2C7D10_PirateDuel].stars;
        count = ownStars;
        otherStars = gPlayers[D_80109D94_2C7D14_PirateDuel].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * D_80109DCC_2C7D4C_PirateDuel / 100;
        if (work->target < D_80109DC0_2C7D40_PirateDuel) {
            work->target = D_80109DC0_2C7D40_PirateDuel;
        }
    }
}

void func_80107724_2C56A4_PirateDuel(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    D_80109DE8_2C7D68_PirateDuel = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
    case 0:
        if (work->timer >= 30) {
            D_80109DE8_2C7D68_PirateDuel = 0x1000;
            omDelObj(obj);
        }
        break;
    case 1:
        if (work->timer >= 30) {
            D_80109DE8_2C7D68_PirateDuel = 0x8000;
            omDelObj(obj);
        }
        break;
    case 2:
        if (work->cursor == work->target) {
            D_80109DE8_2C7D68_PirateDuel = 0x8000;
            omDelObj(obj);
        } else if (work->cursor < work->target) {
            D_80109DE8_2C7D68_PirateDuel = 0x400;
            work->cursor++;
            work->timer = 0;
        } else if (work->cursor > work->target) {
            D_80109DE8_2C7D68_PirateDuel = 0x800;
            work->cursor--;
            work->timer = 0;
        }
        break;
    case 3:
        work->cursor = D_80109D74_2C7CF4_PirateDuel;
        if (work->cursor == work->target) {
            D_80109DE8_2C7D68_PirateDuel = 0x8000;
            omDelObj(obj);
        } else if (work->cursor - work->target >= 10) {
            D_80109DE8_2C7D68_PirateDuel = 0x200;
            work->timer = 0;
        } else if (work->cursor - work->target <= -10) {
            D_80109DE8_2C7D68_PirateDuel = 0x100;
            work->timer = 0;
        } else if (work->cursor - work->target < 10) {
            D_80109DE8_2C7D68_PirateDuel = 0x800;
            work->timer = 0;
        } else if (work->cursor - work->target > -10) {
            D_80109DE8_2C7D68_PirateDuel = 0x400;
            work->timer = 0;
        }
        break;
    }
}

s32 func_801078C4_2C5844_PirateDuel(void) {
    return D_80109DE8_2C7D68_PirateDuel;
}

void func_801078D0_2C5850_PirateDuel(void) {
    Vec dir;
    Vec pos;
    Object *left;
    Object *right;
    Object *winner;
    Object *loser;
    f32 leftTime;
    f32 rightTime;
    f32 angle;
    s32 side;

    side = -1;
    left = gPlayers[D_80109D90_2C7D10_PirateDuel].player_obj;
    right = gPlayers[D_80109D94_2C7D14_PirateDuel].player_obj;
    leftTime = func_80029CE4_2A8E4(*left->omObj1->model);
    rightTime = func_80029CE4_2A8E4(*right->omObj1->model);
    if (leftTime == D_80109BA4_2C7B24_PirateDuel && rightTime > 0.0f && rightTime < 15.0f && D_80109B98_2C7B18_PirateDuel.isActive == 0) {
        side = 0;
        D_80109B98_2C7B18_PirateDuel.isActive = 1;
    }
    if (rightTime == D_80109BA4_2C7B24_PirateDuel && leftTime > 0.0f && leftTime < 15.0f && D_80109B98_2C7B18_PirateDuel.isActive == 0) {
        side = 1;
        D_80109B98_2C7B18_PirateDuel.isActive = 1;
    }
    if (leftTime < D_80109BA4_2C7B24_PirateDuel && D_80109B98_2C7B18_PirateDuel.isActive == 1) {
        D_80109B98_2C7B18_PirateDuel.isActive = 0;
    }
    if (D_80109BAC_2C7B2C_PirateDuel == 0 && side >= 0) {
        if (side == 0) {
            loser = left;
            winner = right;
        } else {
            loser = right;
            winner = left;
        }
        angle = func_80042BE0_437E0(&winner->rot);
        pos.x = D_80109B98_2C7B18_PirateDuel.offset.x;
        pos.y = D_80109B98_2C7B18_PirateDuel.offset.y;
        pos.z = D_80109B98_2C7B18_PirateDuel.offset.z;
        func_80042E44_43A44(&pos, angle);
        pos.x += winner->coords.x;
        pos.y += winner->coords.y;
        pos.z += winner->coords.z;
        func_80108384_2C6304_PirateDuel(pos.x, pos.y, pos.z, 9);
        func_8007959C_7A19C(0x3AE);
        D_80109BAC_2C7B2C_PirateDuel = 4;
        dir.x = D_80109B98_2C7B18_PirateDuel.offset.x;
        dir.y = D_80109B98_2C7B18_PirateDuel.offset.y;
        dir.z = D_80109B98_2C7B18_PirateDuel.offset.z;
        func_80042D38_43938(&dir);
        func_80042E44_43A44(&dir, angle);
        func_8002D2B4_2DEB4(*winner->omObj1->model, dir.x, dir.y, dir.z);
        func_8002D274_2DE74(*winner->omObj1->model, 0xF0, 0x96, 0x50);
        dir.x = winner->coords.x + D_80109B98_2C7B18_PirateDuel.offset.x - loser->coords.x;
        dir.y = winner->coords.y + D_80109B98_2C7B18_PirateDuel.offset.y - loser->coords.y;
        dir.z = winner->coords.z + D_80109B98_2C7B18_PirateDuel.offset.z - loser->coords.z;
        func_80042D38_43938(&dir);
        angle = func_80042BE0_437E0(&loser->rot) - 180.0f;
        func_80042E44_43A44(&dir, angle);
        func_8002D2B4_2DEB4(*loser->omObj1->model, dir.x, dir.y, dir.z);
        func_8002D274_2DE74(*loser->omObj1->model, 0xF0, 0x96, 0x50);
    }
    if (D_80109BAC_2C7B2C_PirateDuel != 0) {
        D_80109BAC_2C7B2C_PirateDuel--;
        if (D_80109BAC_2C7B2C_PirateDuel == 0) {
            func_8002D274_2DE74(*left->omObj1->model, 0, 0, 0);
            func_8002D274_2DE74(*right->omObj1->model, 0, 0, 0);
        }
    }
}

void func_80107D00_2C5C80_PirateDuel(void) {
    s32 i;

    D_8010A100_2C8080_PirateDuel = omAddObj(500, 1, 0, -1, func_80108000_2C5F80_PirateDuel);
    D_8010A100_2C8080_PirateDuel->data = func_80027154_27D54(16 * sizeof(SparkWork), 0x7918);
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        D_8010A0C0_2C8040_PirateDuel[i] = func_80027154_27D54(48 * sizeof(Vtx), 0x7918);
        D_8010A0E0_2C8060_PirateDuel[i] = func_80027154_27D54(114 * sizeof(Gfx), 0x7918);
    }
    func_80107E20_2C5DA0_PirateDuel();
    *D_8010A100_2C8080_PirateDuel->model = func_80027FA4_28BA4(0x684, D_8010A0E0_2C8060_PirateDuel[D_800FDBE0_FE7E0], 4);
    D_8010A100_2C8080_PirateDuel->work[0] = 0;
}

void func_80107E20_2C5DA0_PirateDuel(void) {
    Gfx *gfx;
    Vtx *vtx;
    s32 left;
    s32 first;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        gfx = D_8010A0E0_2C8060_PirateDuel[i];
        vtx = D_8010A0C0_2C8040_PirateDuel[i];
        left = 48;
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, 0x552230, 0);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        first = 0;
        do {
            count = left;
            if (count >= 30) {
                count = 30;
            }
            left -= count;
            gSPVertex(gfx++, &vtx[first], count, 0);
            for (j = 0; j < count; j += 3) {
                gSP1Triangle(gfx++, j, j + 1, j + 2, 0);
            }
            first += count;
        } while (left != 0);
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

void func_80108000_2C5F80_PirateDuel(omObjData *obj) {
    Vec dir;
    Vtx *vtx;
    SparkWork *spark;
    s32 i;
    s32 j;
    s16 value;

    *D_800FC834_FD434[*obj->model].hmf->unk3C->unk00 = D_8010A0E0_2C8060_PirateDuel[D_800FDBE0_FE7E0];
    if (D_8010A100_2C8080_PirateDuel->work[0] != 0) {
        vtx = D_8010A0C0_2C8040_PirateDuel[D_800FDBE0_FE7E0];
        spark = obj->data;
        for (i = 0; i < 16; i++, spark++) {
            dir.x = spark->dir.x;
            dir.y = spark->dir.y;
            dir.z = spark->dir.z;
            func_80042D38_43938(&dir);
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[0][j];
            }
            vtx->v.ob[0] = spark->pos.x;
            vtx->v.ob[1] = spark->pos.y;
            vtx->v.ob[2] = spark->pos.z;
            vtx++;
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[1][j];
            }
            vtx->v.ob[0] = dir.x * spark->length + spark->pos.x;
            vtx->v.ob[1] = dir.y * spark->length + spark->pos.y;
            vtx->v.ob[2] = dir.z * spark->length + spark->pos.z;
            vtx++;
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[1][j];
            }
            vtx->v.ob[0] = (dir.x + 0.08f) * (spark->length - 15.0f) + spark->pos.x;
            vtx->v.ob[1] = (spark->length - 15.0f) * dir.y + spark->pos.y;
            vtx->v.ob[2] = (spark->length - 15.0f) * dir.z + spark->pos.z;
            vtx++;
            spark->pos.x = dir.x * spark->speed + spark->pos.x;
            spark->pos.y = dir.y * spark->speed + spark->pos.y;
            spark->pos.z = dir.z * spark->speed + spark->pos.z;
            for (j = 0; j < 3; j++) {
                value = spark->color[j][0];
                value -= 5;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][0] = value;
                value = spark->color[j][1];
                value -= 13;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][1] = value;
                value = spark->color[j][2];
                value -= 18;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][2] = value;
            }
        }
        if (++obj->work[2] >= obj->work[1]) {
            obj->work[0] = 0;
            func_800298A4_2A4A4(*obj->model, 4, 4);
        }
    }
}

void func_80108384_2C6304_PirateDuel(f32 x, f32 y, f32 z, u8 time) {
    SparkWork *spark;
    s32 i;
    s32 j;
    s32 k;

    omSetTra(D_8010A100_2C8080_PirateDuel, x, y, z);
    D_8010A100_2C8080_PirateDuel->work[1] = time;
    D_8010A100_2C8080_PirateDuel->work[0] = 1;
    D_8010A100_2C8080_PirateDuel->work[2] = 0;
    func_800298A4_2A4A4(*D_8010A100_2C8080_PirateDuel->model, 4, 0);
    spark = D_8010A100_2C8080_PirateDuel->data;
    for (i = 0; i < 16; i++, spark++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                spark->color[j][k] = D_80109BB0_2C7B30_PirateDuel[j][k];
            }
        }
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->length = rand8() % 120 - 40;
        spark->speed = rand8() % 110 - 50;
        spark->dir.x = func_800B83C0_B8FC0((rand8() + rand8()) % 360);
        spark->dir.y = func_800B83C0_B8FC0((rand8() + rand8()) % 360);
        spark->dir.z = func_800B83C0_B8FC0((rand8() + rand8()) % 360);
        if (spark->dir.x == 0.0f && spark->dir.y == 0.0f && spark->dir.z == 0.0f) {
            spark->dir.y = 1.0f;
        }
        func_80042D38_43938(&spark->dir);
    }
}

void func_801086B0_2C6630_PirateDuel(void) {
    f32 speedY;
    f32 x;
    f32 y;
    f32 z;
    f32 rotX;
    f32 rotY;
    f32 rotZ;

    func_8005AA98_5B698(D_80109DF4_2C7D74_PirateDuel[D_80109DEC_2C7D6C_PirateDuel]);
    func_8002979C_2A39C(D_80109DF4_2C7D74_PirateDuel[D_80109DEC_2C7D6C_PirateDuel], 0.0f, 0.0f, 0.0f);
    speedY = 20.0f;
    if (D_80109DF0_2C7D70_PirateDuel == 2) {
        speedY = 0.0f;
    }
    x = gPlayers[D_80109DEC_2C7D6C_PirateDuel].player_obj->coords.x;
    y = gPlayers[D_80109DEC_2C7D6C_PirateDuel].player_obj->coords.y + 100.0f;
    z = gPlayers[D_80109DEC_2C7D6C_PirateDuel].player_obj->coords.z;
    rotX = 0.0f;
    rotY = 90.0f;
    rotZ = rotX;
    while (y > 0.0f) {
        if (D_80109DF0_2C7D70_PirateDuel == 2) {
            x -= 40.0f;
        } else if (D_80109DEC_2C7D6C_PirateDuel == D_80109D90_2C7D10_PirateDuel) {
            x -= 20.0f;
        } else {
            x += 20.0f;
        }
        y += speedY;
        speedY -= 2.0f;
        if (D_80109DF0_2C7D70_PirateDuel == 1) {
            if (D_80109DEC_2C7D6C_PirateDuel == D_80109D90_2C7D10_PirateDuel) {
                rotZ -= 45.0f;
            } else {
                rotZ += 45.0f;
            }
        }
        func_80029714_2A314(D_80109DF4_2C7D74_PirateDuel[D_80109DEC_2C7D6C_PirateDuel], x, y, z);
        func_8002979C_2A39C(D_80109DF4_2C7D74_PirateDuel[D_80109DEC_2C7D6C_PirateDuel], rotX, rotY, rotZ);
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void func_801088FC_2C687C_PirateDuel(s32 playerNo, s32 kind) {
    f32 near[6] = { 55.0f, 30.0f, 55.0f, 50.0f, 30.0f, 20.0f };
    f32 far[6] = { 70.0f, 80.0f, 80.0f, 80.0f, 70.0f, 50.0f };
    f32 back[6] = { 40.0f, 30.0f, 0.0f, 0.0f, 0.0f, -10.0f };
    f32 backTime[6] = { 10.0f, 10.0f, 10.0f, 0.0f, 0.0f, 0.0f };
    omObjData *obj;
    RopeWork *work;
    f32 start;
    f32 end;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, func_80108F98_2C6F18_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(RopeWork), 0x7918);
    if (kind == 0) {
        start = 0.0f;
        end = near[gPlayers[playerNo].character];
        work->count = func_80029D0C_2A90C(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == D_80109D94_2C7D14_PirateDuel) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == 1) {
        start = near[gPlayers[playerNo].character];
        end = far[gPlayers[playerNo].character];
        work->count = func_80029D0C_2A90C(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == D_80109D94_2C7D14_PirateDuel) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == 2) {
        start = far[gPlayers[playerNo].character];
        end = near[gPlayers[playerNo].character];
        work->count = func_80029D0C_2A90C(*gPlayers[playerNo].player_obj->omObj1->model) * 10.0f;
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == D_80109D94_2C7D14_PirateDuel) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == 3) {
        start = near[gPlayers[playerNo].character];
        end = 0.0f;
        work->count = func_80029D0C_2A90C(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == D_80109D94_2C7D14_PirateDuel) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == 4) {
        start = near[gPlayers[playerNo].character];
        end = back[gPlayers[playerNo].character];
        work->count = func_80029D0C_2A90C(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            if (i < (s32)backTime[gPlayers[playerNo].character]) {
                work->points[i] = start;
            } else {
                work->points[i] = end;
            }
            if (playerNo == D_80109D94_2C7D14_PirateDuel) {
                work->points[i] = -work->points[i];
            }
        }
    }
    if (kind == 5) {
        start = back[gPlayers[playerNo].character];
        end = 0.0f;
        work->count = func_80029D0C_2A90C(*gPlayers[playerNo].player_obj->omObj1->model);
        for (i = 0; i < work->count; i++) {
            work->points[i] = (end - start) * i / work->count + start;
            if (playerNo == D_80109D94_2C7D14_PirateDuel) {
                work->points[i] = -work->points[i];
            }
        }
    }
    work->index = 0;
    work->playerNo = playerNo;
    work->x = gPlayers[playerNo].player_obj->omObj2->trans.x;
}

void func_80108F98_2C6F18_PirateDuel(omObjData *obj) {
    RopeWork *work = obj->data;
    f32 x;

    x = work->x + work->points[work->index];
    func_80029714_2A314(D_80109DFC_2C7D7C_PirateDuel[work->playerNo], x, 0.0f, gPlayers[work->playerNo].player_obj->coords.z);
    work->index += 2;
    if (work->index >= work->count) {
        omDelObj(obj);
    }
}

void func_80109040_2C6FC0_PirateDuel(void) {
    s16 pos[2][2] = { { 88, 46 }, { 232, 46 } };
    s32 i;

    for (i = 0; i < 2; i++) {
        espPosSet(D_8010A088_2C8008_PirateDuel[i], pos[i][0], pos[i][1]);
        espPosSet(D_8010A08C_2C800C_PirateDuel[i], pos[i][0], pos[i][1]);
        espDispOn(D_8010A088_2C8008_PirateDuel[i]);
        espDispOn(D_8010A08C_2C800C_PirateDuel[i]);
        func_8001A788_1B388(D_8010A088_2C8008_PirateDuel[i], 0x100);
        func_8001A788_1B388(D_8010A08C_2C800C_PirateDuel[i], 0xF8);
    }
}

void func_8010913C_2C70BC_PirateDuel(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        espPosSet(D_8010A070_2C7FF0_PirateDuel[i], i * 24 + 40, 46);
        espPosSet(D_8010A07A_2C7FFA_PirateDuel[i], i * 24 + 184, 46);
        espDispOn(D_8010A070_2C7FF0_PirateDuel[i]);
        espDispOn(D_8010A07A_2C7FFA_PirateDuel[i]);
        func_8001A788_1B388(D_8010A070_2C7FF0_PirateDuel[i], 0xF0);
        func_8001A788_1B388(D_8010A07A_2C7FFA_PirateDuel[i], 0xF0);
    }
}

void func_80109214_2C7194_PirateDuel(void) {
    f32 angle;
    f32 scale;
    s32 i;

    angle = 0.0f;
    do {
        scale = func_800B83C0_B8FC0(angle) * 0.2f + 1.0f;
        for (i = 0; i < 2; i++) {
            if (D_8010A090_2C8010_PirateDuel[i] < 5) {
                func_8001A91C_1B51C(D_8010A070_2C7FF0_PirateDuel[i * 5 + D_8010A090_2C8010_PirateDuel[i]], scale, scale);
            }
        }
        angle += 30.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    } while (D_8010A090_2C8010_PirateDuel[0] < 5 && D_8010A090_2C8010_PirateDuel[1] < 5);
}

void func_80109344_2C72C4_PirateDuel(s32 side) {
    omObjData *obj;
    RowWork *work;

    obj = omAddObj(16, 0, 0, -1, func_801093D8_2C7358_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(RowWork), 0x7918);
    work->side = side;
    work->slot = D_8010A090_2C8010_PirateDuel[side];
    D_8010A090_2C8010_PirateDuel[side]++;
    work->angle = 60.0f;
}

void func_801093D8_2C7358_PirateDuel(omObjData *obj) {
    RowWork *work = obj->data;
    f32 scale;

    if (work->angle > 270.0f) {
        work->angle = 270.0f;
    }
    scale = func_800B83C0_B8FC0(work->angle) + 1.0f;
    func_8001A91C_1B51C(D_8010A070_2C7FF0_PirateDuel[work->side * 5 + work->slot], scale, scale);
    work->angle += 15.0f;
    if (work->angle == 270.0f || D_8010A098_2C8018_PirateDuel[work->side] == 1) {
        omDelObj(obj);
    }
}

void func_801094D4_2C7454_PirateDuel(s32 side) {
    omObjData *obj;
    HitWork *work;
    s32 i;
    s16 sound;

    obj = omAddObj(16, 0, 0, -1, func_80109648_2C75C8_PirateDuel);
    work = obj->data = func_80027154_27D54(sizeof(HitWork), 0x7918);
    work->side = side;
    if (side == 0) {
        work->playerNo = D_80109D90_2C7D10_PirateDuel;
    } else {
        work->playerNo = D_80109D94_2C7D14_PirateDuel;
    }
    work->time = 0;
    D_8010A098_2C8018_PirateDuel[side] = 1;
    func_80044530_45130(gPlayers[work->playerNo].player_obj, 11, 0, 5, 0);
    for (i = 0; i < 5; i++) {
        espDispOff(D_8010A070_2C7FF0_PirateDuel[side * 5 + i]);
        func_8001A91C_1B51C(D_8010A070_2C7FF0_PirateDuel[side * 5 + i], 1.0f, 1.0f);
    }
    sound = func_8007959C_7A19C(0x3B7);
    if (side == 0) {
        func_800798F8_7A4F8(sound, 32);
    } else {
        func_800798F8_7A4F8(sound, 96);
    }
}

void func_80109648_2C75C8_PirateDuel(omObjData *obj) {
    HitWork *work = obj->data;
    s32 i;

    work->time++;
    if (work->time == 15) {
        D_8010A098_2C8018_PirateDuel[work->side] = 0;
        if (D_80109D70_2C7CF0_PirateDuel == 0) {
            for (i = 0; i < 5; i++) {
                espDispOn(D_8010A070_2C7FF0_PirateDuel[work->side * 5 + i]);
                func_8001A91C_1B51C(D_8010A070_2C7FF0_PirateDuel[work->side * 5 + i], 1.0f, 1.0f);
            }
            D_8010A090_2C8010_PirateDuel[work->side] = 0;
        }
        omDelObj(obj);
    }
    if (D_80109D70_2C7CF0_PirateDuel == 1) {
        D_8010A098_2C8018_PirateDuel[work->side] = 0;
        omDelObj(obj);
    }
}

void func_80109780_2C7700_PirateDuel(void) {
    s32 count;
    s32 timer;

    for (timer = 0; timer < 1650; timer++) {
        if (D_80109D70_2C7CF0_PirateDuel != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    count = 5;
    timer = 30;
    func_8006961C_6A21C(func_800691FC_69DFC(10, count, 160, 28), 154.0f, 28.0f);
    func_8007959C_7A19C(8);
    do {
        timer--;
        if (timer == 0) {
            timer = 30;
            count--;
        }
        func_8006D4D0_6E0D0(count);
        if (D_80109D70_2C7CF0_PirateDuel != 0) {
            func_8006D518_6E118();
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    } while (count > 0);
    func_8006D518_6E118();
    if (D_8010A060_2C7FE0_PirateDuel != 0) {
        func_800794A8_7A0A8(30);
    }
    D_80109D70_2C7CF0_PirateDuel = 1;
    D_80109DC8_2C7D48_PirateDuel = 1;
    omDelPrcObj(NULL);
}
