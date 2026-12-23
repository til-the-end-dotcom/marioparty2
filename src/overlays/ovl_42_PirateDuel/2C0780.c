#include "common.h"
#include "game/board.h"
#include "game/duel.h"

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801062FC_2C427C_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C4C_2C7BCC_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C58_2C7BD8_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801064E8_2C4468_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80106B5C_2C4ADC_PirateDuel);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801078D0_2C5850_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80107D00_2C5C80_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80107E20_2C5DA0_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80108000_2C5F80_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80108384_2C6304_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801086B0_2C6630_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D08_2C7C88_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D20_2C7CA0_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D38_2C7CB8_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D50_2C7CD0_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801088FC_2C687C_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80108F98_2C6F18_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109D68_2C7CE8_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109040_2C6FC0_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_8010913C_2C70BC_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109214_2C7194_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109344_2C72C4_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801093D8_2C7358_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801094D4_2C7454_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109648_2C75C8_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80109780_2C7700_PirateDuel);
