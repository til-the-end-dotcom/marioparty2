#include "common.h"
#include "game/board.h"
#include "game/duel.h"

typedef struct RingWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 alpha[6];
    /* 0x20 */ s32 unk_20[2];
    /* 0x28 */ s32 alphaSpeed;
} RingWork;

extern s32 D_80108988_30CD28_name_48;
extern s32 D_80108934_30CCD4_name_48;
extern s32 D_80108930_30CCD0_name_48;
extern u16 D_800F6098_F6C98[];
extern s32 D_80108938_30CCD8_name_48[];
extern BoardStatus D_80101510_102110[];
extern s32 D_80108948_30CCE8_name_48;
extern s32 D_80108910_30CCB0_name_48;
extern s32 D_80108914_30CCB4_name_48;
extern Object *D_80108BF4_30CF94_name_48;
extern s32 D_80108BEC_30CF8C_name_48;
extern s32 D_80108950_30CCF0_name_48[];
extern u8 D_800F851A_F911A;
extern s32 D_80108964_30CD04_name_48;
extern s32 D_8010896C_30CD0C_name_48;
extern s32 D_80108960_30CD00_name_48;
extern PanelMove D_801084D0_30C870_name_48[];
extern s32 D_801086C8_30CA68_name_48;
extern Vec2f D_800FD854_FE454;
extern Vec2f D_800FC990_FD590;
extern s16 D_800FA604_FB204;
extern s32 D_80108928_30CCC8_name_48;
extern u16 D_800F9D24_FA924[];
extern s32 D_80108980_30CD20_name_48[];
extern s32 D_800FC87C_FD47C[];
extern s32 D_800F8C58_F9858[];
extern u8 D_01164160[];
extern s32 D_80109D80_2C7D00_PirateDuel;
extern s32 D_80109D74_2C7CF4_PirateDuel;
extern s32 D_80109D8C_2C7D0C_PirateDuel;
extern s32 D_80109D84_2C7D04_PirateDuel;
extern s32 D_80109D78_2C7CF8_PirateDuel;
extern s32 D_80109D7C_2C7CFC_PirateDuel;
extern s32 D_80109D88_2C7D08_PirateDuel;
extern s32 D_80109D90_2C7D10_PirateDuel;
extern s32 D_80109D94_2C7D14_PirateDuel;
extern s32 D_80109D70_2C7CF0_PirateDuel;
extern s32 D_80108920_30CCC0_name_48;
extern s32 D_8010892C_30CCCC_name_48;
extern s32 D_80108924_30CCC4_name_48;
extern s32 D_80108918_30CCB8_name_48;
extern s32 D_8010891C_30CCBC_name_48;
extern s32 D_80108778_30CB18_name_48;
extern f32 D_8010877C_30CB1C_name_48[];
extern s16 D_80108BF8_30CF98_name_48[];
extern f32 D_80108C40_30CFE0_name_48[];
extern f32 D_80108C48_30CFE8_name_48;
extern Vec D_80108750_30CAF0_name_48[];
extern s32 D_80108970_30CD10_name_48[];
extern s16 D_80108990_30CD30_name_48[][150];
extern s16 D_80108C00_30CFA0_name_48[];
extern u16 D_80108C0E_30CFAE_name_48[];
extern u16 D_80108C12_30CFB2_name_48[];
extern f32 D_80108C20_30CFC0_name_48[];
extern s16 D_80108C18_30CFB8_name_48[];
extern s16 D_80108C1C_30CFBC_name_48[];
extern s32 D_80108968_30CD08_name_48;
extern u16 D_8010163C_10223C[];

void func_80054040_54C40(s16 arg0, s16 arg1);
s32 func_80059FD0_5ABD0(s32);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105D50_30A0F0_name_48(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_801084C0_30C860_name_48(s16 arg0);
void func_80105E8C_30A22C_name_48(omObjData *obj);
void func_80105DA8_30A148_name_48(omObjData *obj);
void func_801077F4_30BB94_name_48(s32 cursor, s32 target, s32 mode);
s32 BoardSpaceGet(s32 arg0, s32 arg1);
void func_80057730_58330(s32, s32);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
s32 func_80107FBC_30C35C_name_48(void);
void func_80105C7C_30A01C_name_48(omObjData *obj);
void func_800600F8_60CF8(s32, s16, s16);
s32 func_800A5610_A6210(char *);
void func_80107E1C_30C1BC_name_48(omObjData *obj);
void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2);
void func_80102CA0_2C0C20_PirateDuel(void);
void func_80102CB4_307054_name_48(void);
void func_801029A0_306D40_name_48(void);
void func_80102BD4_306F74_name_48(omObjData *obj);
s16 func_8010571C_309ABC_name_48(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6);
s32 func_80105884_309C24_name_48(void);
void func_8005FE10_60A10(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_800695D8_6A1D8(s16 arg0, s16 arg1);
void func_80106DEC_30B18C_name_48(omObjData *obj);

void func_80102800_306BA0_name_48(void) {
    RectF scissor = { 8.0f, 8.0f, 312.0f, 232.0f };

    omInitObjMan(40, 15);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    CameraScissorSet(0, &scissor);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_801029A0_306D40_name_48();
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
    omAddPrcObj(func_80102CB4_307054_name_48, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102BD4_306F74_name_48);
}

void func_801029A0_306D40_name_48(void) {
    s32 mask;
    s32 i;

    D_80108934_30CCD4_name_48 = -1;
    D_80108928_30CCC8_name_48 = 0;
    D_80108BEC_30CF8C_name_48 = 0;
    if (_CheckFlag(23) == 0) {
        D_80108BEC_30CF8C_name_48 = 1;
    }
    mask = D_800F8CE4_F98E4.unk_38;
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 1;
            D_80108BEC_30CF8C_name_48 = 0;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 1;
            D_80108BEC_30CF8C_name_48 = 1;
        }
    }
    D_80108930_30CCD0_name_48 = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        D_80108930_30CCD0_name_48++;
    }
    D_80108948_30CCE8_name_48 = 1;
    D_80108938_30CCD8_name_48[i] = 1;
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
            D_80108948_30CCE8_name_48++;
            D_80108938_30CCD8_name_48[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        D_80108980_30CD20_name_48[i] = 0;
    }
    if (D_80108948_30CCE8_name_48 == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (D_80108938_30CCD8_name_48[i] == 1 && i != D_80108930_30CCD0_name_48) {
                D_80108934_30CCD4_name_48 = i;
                break;
            }
        }
    }
    D_800FC87C_FD47C[1] = 0;
    D_800F8C58_F9858[1] = 0;
    D_80108964_30CD04_name_48 = GwSystem.current_turn;
}

void func_80102BD4_306F74_name_48(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C28_306FC8_name_48(void) {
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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801087A0_30CB40_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801087B0_30CB50_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80102CB4_307054_name_48);

void func_80105354_3096F4_name_48(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (D_80108920_30CCC0_name_48 == 1) {
        sprintf(coins, "%c%c", 24, gPlayers[D_8010892C_30CCCC_name_48].character);
        func_8008D974_8E574((u32)coins, 0);
    }
    if (D_80108920_30CCC0_name_48 == 3) {
        sprintf(coins, "%d", D_80108914_30CCB4_name_48);
        sprintf(player, "%c%c", 24, gPlayers[D_8010892C_30CCCC_name_48].character);
        func_8008D974_8E574((u32)player, 0);
        func_8008D974_8E574((u32)coins, 1);
        func_8008D974_8E574((u32)player, 2);
    }
    func_8008DACC_8E6CC(1, size, D_80108924_30CCC4_name_48);
    win = func_8010571C_309ABC_name_48(D_80108918_30CCB8_name_48, D_8010891C_30CCBC_name_48, size[0], size[1], 0, 0, 200);
    if (D_80108928_30CCC8_name_48 & 1) {
        func_80057534_58134(win);
    }
    if (D_80108920_30CCC0_name_48 == 3) {
        func_80089308_89F08(win, (u32)player, 0);
        func_80089308_89F08(win, (u32)coins, 1);
        func_80089308_89F08(win, (u32)player, 2);
    }
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, D_80108924_30CCC4_name_48, -1, -1);
    func_80057A78_58678(win, D_80108930_30CCD0_name_48, D_80108934_30CCD4_name_48);
    if (D_80108920_30CCC0_name_48 == 2 && (gPlayers[D_80108930_30CCD0_name_48].flags & 1) && (gPlayers[D_80108934_30CCD4_name_48].flags & 1)) {
        func_801077F4_30BB94_name_48(0, 0, 0);
    }
    while (1) {
        switch (D_80108920_30CCC0_name_48) {
        case 0:
        case 1:
        case 3:
            if (D_80108928_30CCC8_name_48 & 1) {
                func_8005762C_5822C(win);
            } else {
                func_8008CCA8_8D8A8(win);
            }
            D_80108910_30CCB0_name_48 = 1;
            omDelPrcObj(NULL);
            break;
        case 2:
            if ((gPlayers[D_80108930_30CCD0_name_48].flags & 1) && (gPlayers[D_80108934_30CCD4_name_48].flags & 1)) {
                pressed = func_80107FBC_30C35C_name_48() & 0x1000;
            } else {
                pressed = func_80105884_309C24_name_48() & 0x1000;
            }
            if (pressed != 0) {
                func_8007959C_7A19C(2);
                D_80108910_30CCB0_name_48 = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        }
        HuPrcVSleep();
    }
}

s16 func_8010571C_309ABC_name_48(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6) {
    s16 win;

    win = func_800888A8_894A8(x, y, w, h, arg4, arg5);
    func_80089284_89E84(win, 0x40, 0x40);
    func_80089A48_8A648(win, 0);
    func_8008D88C_8E48C(win);
    func_80089B2C_8A72C(win, arg6);
    if (D_80108934_30CCD4_name_48 != -1) {
        func_8008D59C_8E19C(win, (1 << gPlayers[D_80108930_30CCD0_name_48].port) | (1 << gPlayers[D_80108934_30CCD4_name_48].port));
    } else {
        func_8008D59C_8E19C(win, 1 << gPlayers[D_80108930_30CCD0_name_48].port);
    }
    return win;
}

s32 func_80105884_309C24_name_48(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[D_80108930_30CCD0_name_48].flags & 1)) {
        keys = D_800F6098_F6C98[gPlayers[D_80108930_30CCD0_name_48].port];
    }
    if (D_80108934_30CCD4_name_48 != -1 && keys == 0) {
        if (!(gPlayers[D_80108934_30CCD4_name_48].flags & 1)) {
            keys = D_800F6098_F6C98[gPlayers[D_80108934_30CCD4_name_48].port];
        }
    }
    return keys;
}

void func_80105944_309CE4_name_48(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    D_80108910_30CCB0_name_48 = 0;
    obj = omAddObj(0x12, 0, 0, -1, func_80105C7C_30A01C_name_48);
    work = obj->data = func_80027154_27D54(44, 0x7918);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108938_30CCD8_name_48[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_80108930_30CCD0_name_48) {
                slot = 3;
            } else if (i == D_80108934_30CCD4_name_48) {
                slot = 2;
            } else {
                slot = others;
                D_80108950_30CCF0_name_48[slot] = i;
                others = slot + 1;
            }
            if (D_801084D0_30C870_name_48[index].pos[slot][0] != -1) {
                status->xPos = D_801084D0_30C870_name_48[index].pos[slot][0];
            }
            if (D_801084D0_30C870_name_48[index].pos[slot][1] != -1) {
                status->yPos = D_801084D0_30C870_name_48[index].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_801084D0_30C870_name_48[index].time - 1;
            if (D_801084D0_30C870_name_48[index].pos[slot][2] != -1) {
                status->unk_18 = D_801084D0_30C870_name_48[index].pos[slot][2];
            }
            if (D_801084D0_30C870_name_48[index].pos[slot][3] != -1) {
                status->unk_1C = D_801084D0_30C870_name_48[index].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_801086C8_30CA68_name_48 == 1) {
        status = &D_80101510_102110[D_80108930_30CCD0_name_48];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_801084D0_30C870_name_48[index].time - 1;
    }
}

void func_80105C7C_30A01C_name_48(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108938_30CCD8_name_48[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                count++;
            }
        }
    }
    if (count == D_80108948_30CCE8_name_48) {
        D_80108910_30CCB0_name_48 = 1;
        omDelObj(obj);
    }
}

void func_80105D14_30A0B4_name_48(void) {
    omAddObj(0x10, 0, 0, -1, func_80105D50_30A0F0_name_48);
    func_80069764_6A364(60);
}

void func_80105D50_30A0F0_name_48(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        if (D_80108BEC_30CF8C_name_48 != 0) {
            func_80079614_7A214(20);
        }
        obj->func = func_80105DA8_30A148_name_48;
    }
}

void func_80105DA8_30A148_name_48(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80105DFC_30A19C_name_48(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_80105E8C_30A22C_name_48);
    work = obj->data = func_80027154_27D54(sizeof(ShrinkWork), 0x7918);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

void func_80105E8C_30A22C_name_48(omObjData *obj) {
    ShrinkWork *work = obj->data;

    D_80108BF4_30CF94_name_48->scale.x += work->scaleSpeed;
    D_80108BF4_30CF94_name_48->scale.y += work->scaleSpeed;
    D_80108BF4_30CF94_name_48->scale.z += work->scaleSpeed;
    D_80108BF4_30CF94_name_48->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        func_800442DC_44EDC(D_80108BF4_30CF94_name_48);
        omDelObj(obj);
    }
}

void func_80105F1C_30A2BC_name_48(void) {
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
    win = func_8010571C_309ABC_name_48(70, 178, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x212, -1, -1);
    cursor = 0;
    count = D_80108948_30CCE8_name_48 - 1;
    if (D_80108948_30CCE8_name_48 == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < D_80108948_30CCE8_name_48; i++) {
        rows[i] = *src++;
    }
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[D_80108930_30CCD0_name_48].flags & 1) {
        func_801077F4_30BB94_name_48(cursor, 0, 2);
    }
    while (1) {
        keys = func_80105884_309C24_name_48();
        if (gPlayers[D_80108930_30CCD0_name_48].flags & 1) {
            keys = func_80107FBC_30C35C_name_48();
        }
        if ((keys & 0x8000) && BoardSpaceGet(D_80108950_30CCF0_name_48[cursor], 1)) {
            func_8007959C_7A19C(2);
            D_80108910_30CCB0_name_48 = 1;
            D_80108934_30CCD4_name_48 = D_80108950_30CCF0_name_48[cursor];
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

void func_801061E8_30A588_name_48(void) {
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

    turn = D_80108964_30CD04_name_48;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(D_80108930_30CCD0_name_48)->coins;
    otherCoins = BoardPlayerGet(D_80108934_30CCD4_name_48)->coins;
    D_8010896C_30CD0C_name_48 = ownCoins;
    if (ownCoins > otherCoins) {
        D_8010896C_30CD0C_name_48 = otherCoins;
    }
    kind++;
    while (D_8010896C_30CD0C_name_48 < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    D_80108914_30CCB4_name_48 = D_80108960_30CD00_name_48 = minBets[kind];
    x = 47;
    y = 46;
    bet = D_80108914_30CCB4_name_48;
    sprintf(header, "", bet);
    func_8008D974_8E574((u32)header, 0);
    func_8008DACC_8E6CC(1, size, 0x213);
    win = func_8010571C_309ABC_name_48(24, 72, size[0], size[1], 0, 0, 200);
    func_80089308_89F08(win, (u32)header, 0);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x213, -1, -1);
    HuPrcVSleep();
    func_80089284_89E84(win, 0x10004, 0x10004);
    BET_DRAW(win, bet);
    func_80057730_58330(win, D_80108930_30CCD0_name_48);
    func_8005DCC8_5E8C8(D_80108930_30CCD0_name_48, -D_80108914_30CCB4_name_48);
    func_8005DCC8_5E8C8(D_80108934_30CCD4_name_48, -D_80108914_30CCB4_name_48);
    func_80089284_89E84(win, 4, 4);
    if (gPlayers[D_80108930_30CCD0_name_48].flags & 1) {
        func_801077F4_30BB94_name_48(D_80108914_30CCB4_name_48, D_8010896C_30CD0C_name_48, 3);
    }
    while (1) {
        D_80108914_30CCB4_name_48 = bet;
        keys = D_800F6098_F6C98[gPlayers[D_80108930_30CCD0_name_48].port];
        if (gPlayers[D_80108930_30CCD0_name_48].flags & 1) {
            keys = func_80107FBC_30C35C_name_48();
        }
        if (keys & 0x8000) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            func_8008CCA8_8D8A8(win);
            D_80108910_30CCB0_name_48 = 1;
            omDelPrcObj(NULL);
        } else if (keys & 0x800) {
            if (gPlayers[D_80108930_30CCD0_name_48].coins > 0 && gPlayers[D_80108934_30CCD4_name_48].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108930_30CCD0_name_48, -1);
                func_8005DCC8_5E8C8(D_80108934_30CCD4_name_48, -1);
            }
        } else if (keys & 0x400) {
            if (bet > D_80108960_30CD00_name_48) {
                bet--;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108930_30CCD0_name_48, 1);
                func_8005DCC8_5E8C8(D_80108934_30CCD4_name_48, 1);
            }
        } else if (keys & 0x200) {
            if (bet - 10 >= D_80108960_30CD00_name_48) {
                bet -= 10;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108930_30CCD0_name_48, 10);
                func_8005DCC8_5E8C8(D_80108934_30CCD4_name_48, 10);
            }
        } else if (keys & 0x100) {
            if (gPlayers[D_80108930_30CCD0_name_48].coins >= 10 && gPlayers[D_80108934_30CCD4_name_48].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108930_30CCD0_name_48, -10);
                func_8005DCC8_5E8C8(D_80108934_30CCD4_name_48, -10);
            }
        }
        HuPrcVSleep();
    }
}

void func_80106A64_30AE04_name_48(void) {
    f32 scales[3] = { 1.4f, 1.0f, 1.0f };
    omObjData *obj;
    RingWork *work;
    s32 playerNo;
    s32 count;
    s32 side;
    s32 slot;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, func_80106DEC_30B18C_name_48);
    work = obj->data = func_80027154_27D54(sizeof(RingWork), 0x7918);
    D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] = 0;
    D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48] = 0;
    count = 0;
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            playerNo = D_80108930_30CCD0_name_48;
        } else {
            playerNo = D_80108934_30CCD4_name_48;
        }
        switch (gPlayers[playerNo].cpu_difficulty) {
            case 3:
                count = (rand8() & 0xF) + 60;
                break;
            case 2:
                count = (rand8() & 7) + 58;
                break;
            case 1:
                count = (rand8() & 0xF) + 42;
                break;
            case 0:
                count = rand8() % 11 + 30;
                break;
        }
        for (i = 0; i < 150; i++) {
            D_80108990_30CD30_name_48[side][i] = 0;
        }
        for (i = 0; i < count; i++) {
            while (TRUE) {
                slot = rand8() % 150;
                if (D_80108990_30CD30_name_48[side][slot] == 0) {
                    D_80108990_30CD30_name_48[side][slot] = 1;
                    break;
                }
            }
        }
        espDispOn(D_80108C0E_30CFAE_name_48[side]);
        func_800298A4_2A4A4(D_80108C00_30CFA0_name_48[side], 4, 0);
        for (i = 0; i < 150; i++) {
        }
    }
    for (i = 0; i < 6; i++) {
        D_80108C20_30CFC0_name_48[i] = scales[i >> 1];
        func_80029714_2A314(D_80108C00_30CFA0_name_48[i], D_80108750_30CAF0_name_48[i & 1].x, 237.0207f, D_80108750_30CAF0_name_48[i & 1].z);
        func_800297E8_2A3E8(D_80108C00_30CFA0_name_48[i], D_80108C20_30CFC0_name_48[i], D_80108C20_30CFC0_name_48[i], D_80108C20_30CFC0_name_48[i]);
        work->alpha[i] = 0;
    }
    work->time = 0;
    work->alphaSpeed = 5;
}

void func_80106DEC_30B18C_name_48(omObjData *obj) {
    s32 buttons[2] = { 0x8000, 0x4000 };
    RingWork *work = obj->data;
    f32 speed;
    s32 i;
    s32 j;

    speed = 0.005f;
    if ((!(gPlayers[D_80108930_30CCD0_name_48].flags & 1) && (D_8010163C_10223C[gPlayers[D_80108930_30CCD0_name_48].port] & buttons[D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] & 1])) ||
        ((gPlayers[D_80108930_30CCD0_name_48].flags & 1) && D_80108990_30CD30_name_48[0][work->time] != 0)) {
        D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48]++;
        if ((D_80108C1C_30CFBC_name_48[0] = D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] / 80.0f * 500.0f) > 500.0f) {
            D_80108C1C_30CFBC_name_48[0] = 500;
        }
        func_800796F0_7A2F0(D_80108C18_30CFB8_name_48[0], D_80108C1C_30CFBC_name_48[0]);
        if (D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] & 1) {
            espDispOff(D_80108C0E_30CFAE_name_48[0]);
            espDispOn(D_80108C12_30CFB2_name_48[0]);
        } else {
            espDispOn(D_80108C0E_30CFAE_name_48[0]);
            espDispOff(D_80108C12_30CFB2_name_48[0]);
        }
        speed += 0.01f;
    }
    if ((!(gPlayers[D_80108934_30CCD4_name_48].flags & 1) && (D_8010163C_10223C[gPlayers[D_80108934_30CCD4_name_48].port] & buttons[D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48] & 1])) ||
        ((gPlayers[D_80108934_30CCD4_name_48].flags & 1) && D_80108990_30CD30_name_48[1][work->time] != 0)) {
        D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48]++;
        if ((D_80108C1C_30CFBC_name_48[1] = D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48] / 80.0f * 500.0f) > 500.0f) {
            D_80108C1C_30CFBC_name_48[1] = 500;
        }
        func_800796F0_7A2F0(D_80108C18_30CFB8_name_48[1], D_80108C1C_30CFBC_name_48[1]);
        if (D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48] & 1) {
            espDispOff(D_80108C0E_30CFAE_name_48[1]);
            espDispOn(D_80108C12_30CFB2_name_48[1]);
        } else {
            espDispOn(D_80108C0E_30CFAE_name_48[1]);
            espDispOff(D_80108C12_30CFB2_name_48[1]);
        }
        speed += 0.01f;
    }
    for (i = 0; i < 6; i++) {
        if (D_80108C20_30CFC0_name_48[i] > 1.1f) {
            D_80108C20_30CFC0_name_48[i] -= speed;
            if (D_80108C20_30CFC0_name_48[i] < 1.1f) {
                func_800298A4_2A4A4(D_80108C00_30CFA0_name_48[i], 4, 4);
            }
        }
        if (D_80108C20_30CFC0_name_48[i] <= 1.25f) {
            j = i - 2;
            if (j < 0) {
                j = i + 4;
            }
            if (D_80108C20_30CFC0_name_48[j] <= 1.1f) {
                D_80108C20_30CFC0_name_48[j] = 1.4f;
                work->alpha[j] = 0;
                func_800298A4_2A4A4(D_80108C00_30CFA0_name_48[j], 4, 0);
            }
        }
        func_800297E8_2A3E8(D_80108C00_30CFA0_name_48[i], D_80108C20_30CFC0_name_48[i], D_80108C20_30CFC0_name_48[i], D_80108C20_30CFC0_name_48[i]);
        func_8002D0A0_2DCA0(D_80108C00_30CFA0_name_48[i], work->alpha[i]);
        work->alpha[i] += work->alphaSpeed;
        if (work->alpha[i] > 255) {
            work->alpha[i] = 255;
        }
    }
    work->time++;
    if (work->time == 150) {
        if (D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] > D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48]) {
            D_80108968_30CD08_name_48 = 2;
        }
        if (D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] < D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48]) {
            D_80108968_30CD08_name_48 = 3;
        }
        if (D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] == D_80108970_30CD10_name_48[D_80108934_30CCD4_name_48]) {
            if (D_80108970_30CD10_name_48[D_80108930_30CCD0_name_48] == 0) {
                D_80108968_30CD08_name_48 = 1;
            } else if (rand8() & 1) {
                D_80108968_30CD08_name_48 = 3;
            } else {
                D_80108968_30CD08_name_48 = 2;
            }
        }
        for (i = 0; i < 2; i++) {
            espDispOff(D_80108C0E_30CFAE_name_48[i]);
            espDispOff(D_80108C12_30CFB2_name_48[i]);
        }
        for (i = 0; i < 6; i++) {
            func_800298A4_2A4A4(D_80108C00_30CFA0_name_48[i], 4, 4);
        }
        omDelObj(obj);
    }
}

s32 func_80107508_30B8A8_name_48(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
        if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 0 && gPlayers[D_80108950_30CCF0_name_48[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 1 && gPlayers[D_80108950_30CCF0_name_48[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 2 && gPlayers[D_80108950_30CCF0_name_48[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 3 && gPlayers[D_80108950_30CCF0_name_48[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

void func_801077F4_30BB94_name_48(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, func_80107E1C_30C1BC_name_48);
    work = obj->data = func_80027154_27D54(sizeof(CpuKeyWork), 0x7918);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    D_80108988_30CD28_name_48 = 0;
    if (mode == 2) {
        if (gPlayers[D_80108930_30CCD0_name_48].coins >= 20) {
            count = 0;
            for (i = 0; i < D_80108948_30CCE8_name_48; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
                if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108950_30CCF0_name_48[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
                if (leaders[i] != 0 && gPlayers[D_80108950_30CCF0_name_48[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108948_30CCE8_name_48 - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[D_80108950_30CCF0_name_48[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = func_80107508_30B8A8_name_48();
            }
        } else {
            work->target = func_80107508_30B8A8_name_48();
        }
    }
    if (mode == 3) {
        i = func_80059FD0_5ABD0(D_80108930_30CCD0_name_48) * 8;
        i += func_80059FD0_5ABD0(D_80108934_30CCD4_name_48) * 2;
        ownStars = gPlayers[D_80108930_30CCD0_name_48].stars;
        count = ownStars;
        otherStars = gPlayers[D_80108934_30CCD4_name_48].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * D_8010896C_30CD0C_name_48 / 100;
        if (work->target < D_80108960_30CD00_name_48) {
            work->target = D_80108960_30CD00_name_48;
        }
    }
}

void func_80107E1C_30C1BC_name_48(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    D_80108988_30CD28_name_48 = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
    case 0:
        if (work->timer >= 30) {
            D_80108988_30CD28_name_48 = 0x1000;
            omDelObj(obj);
        }
        break;
    case 1:
        if (work->timer >= 30) {
            D_80108988_30CD28_name_48 = 0x8000;
            omDelObj(obj);
        }
        break;
    case 2:
        if (work->cursor == work->target) {
            D_80108988_30CD28_name_48 = 0x8000;
            omDelObj(obj);
        } else if (work->cursor < work->target) {
            D_80108988_30CD28_name_48 = 0x400;
            work->cursor++;
            work->timer = 0;
        } else if (work->cursor > work->target) {
            D_80108988_30CD28_name_48 = 0x800;
            work->cursor--;
            work->timer = 0;
        }
        break;
    case 3:
        work->cursor = D_80108914_30CCB4_name_48;
        if (work->cursor == work->target) {
            D_80108988_30CD28_name_48 = 0x8000;
            omDelObj(obj);
        } else if (work->cursor - work->target >= 10) {
            D_80108988_30CD28_name_48 = 0x200;
            work->timer = 0;
        } else if (work->cursor - work->target <= -10) {
            D_80108988_30CD28_name_48 = 0x100;
            work->timer = 0;
        } else if (work->cursor - work->target < 10) {
            D_80108988_30CD28_name_48 = 0x800;
            work->timer = 0;
        } else if (work->cursor - work->target > -10) {
            D_80108988_30CD28_name_48 = 0x400;
            work->timer = 0;
        }
        break;
    }
}

s32 func_80107FBC_30C35C_name_48(void) {
    return D_80108988_30CD28_name_48;
}

void func_80107FC8_30C368_name_48(void) {
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x54", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x53", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x52", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x51", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x50", 160, 56, 1.0, 1.0, 1), 25);
    HuPrcSleep(30);
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x4F", 160, 56, 1.0, 1.0, 1), 30);
    D_80108910_30CCB0_name_48 = 1;
    omDelPrcObj(NULL);
}

void func_80108168_30C508_name_48(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_80054040_54C40(0, 8 - i * 2);
        HuPrcVSleep();
        func_80054040_54C40(0, i * 2 - 8);
        HuPrcVSleep();
        func_80054040_54C40(8 - i, 0);
        HuPrcVSleep();
        func_80054040_54C40(i - 8, 0);
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void func_80108220_30C5C0_name_48(void) {
    s32 i;

    if (D_80108778_30CB18_name_48 == 0) {
        D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48] = 90.0f;
        while (TRUE) {
            D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48] += D_8010877C_30CB1C_name_48[D_80108778_30CB18_name_48];
            D_800FC834_FD434[D_80108BF8_30CF98_name_48[D_80108778_30CB18_name_48]].rot.y = D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48];
            HuPrcVSleep();
            if (!(D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48] > 0.0f)) {
                break;
            }
        }
    } else {
        D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48] = 270.0f;
        do {
            D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48] += D_8010877C_30CB1C_name_48[D_80108778_30CB18_name_48];
            D_800FC834_FD434[D_80108BF8_30CF98_name_48[D_80108778_30CB18_name_48]].rot.y = D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48];
            HuPrcVSleep();
        } while (D_80108C40_30CFE0_name_48[D_80108778_30CB18_name_48] < 360.0f);
    }
    D_800FC834_FD434[D_80108BF8_30CF98_name_48[D_80108778_30CB18_name_48]].rot.y = 0.0f;
    HuPrcSleep(15);
    D_80108C48_30CFE8_name_48 = 32.0f;
    for (i = 0; i < 8; i++) {
        D_80108C48_30CFE8_name_48 -= 4.0f;
        D_800FC834_FD434[D_80108BF8_30CF98_name_48[D_80108778_30CB18_name_48]].pos.y = D_80108C48_30CFE8_name_48 + 237.0207f;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void func_8010848C_30C82C_name_48(void) {
    omAddObj(0x10, 0, 0, -1, func_801084C0_30C860_name_48);
}

void func_801084C0_30C860_name_48(s16 arg0) {
}
