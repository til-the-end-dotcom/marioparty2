#include "common.h"
#include "game/board.h"
#include "game/duel.h"

typedef struct ChoiceWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 unk_08[8];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 isChosen[2];
} ChoiceWork;

extern s32 D_80108CF0_325330_name_4A;
extern s32 D_80108CA4_3252E4_name_4A;
extern s32 D_80108CA0_3252E0_name_4A;
extern u16 D_800F6098_F6C98[];
extern s32 D_80108CA8_3252E8_name_4A[];
extern BoardStatus D_80101510_102110[];
extern s32 D_80108CB8_3252F8_name_4A;
extern s32 D_80108C80_3252C0_name_4A;
extern s32 D_80108C84_3252C4_name_4A;
extern Object *D_80108F5C_32559C_name_4A;
extern s32 D_80108F54_325594_name_4A;
extern s32 D_80108CC0_325300_name_4A[];
extern u8 D_800F851A_F911A;
extern s32 D_80108CD4_325314_name_4A;
extern s32 D_80108CDC_32531C_name_4A;
extern s32 D_80108CD0_325310_name_4A;
extern PanelMove D_80108840_324E80_name_4A[];
extern s32 D_80108A38_325078_name_4A;
extern Vec2f D_800FD854_FE454;
extern Vec2f D_800FC990_FD590;
extern s16 D_800FA604_FB204;
extern s32 D_80108C98_3252D8_name_4A;
extern u16 D_800F9D24_FA924[];
extern s32 D_80108CE8_325328_name_4A[];
extern s32 D_800FC87C_FD47C[];
extern s32 D_800F8C58_F9858[];
extern s32 D_80108C90_3252D0_name_4A;
extern s32 D_80108C9C_3252DC_name_4A;
extern s32 D_80108C94_3252D4_name_4A;
extern u8 D_01164160[];
extern s32 D_80108C88_3252C8_name_4A;
extern s32 D_80108C8C_3252CC_name_4A;
extern s32 D_80108FB8_3255F8_name_4A[];
extern Object *D_80108F60_3255A0_name_4A[];
extern s16 D_80108F92_3255D2_name_4A;
extern s32 D_80108F94_3255D4_name_4A;
extern s32 D_80108F98_3255D8_name_4A;
extern s32 D_80108FA0_3255E0_name_4A[];
extern s32 D_80108FA8_3255E8_name_4A[];
extern s32 D_80108FB0_3255F0_name_4A[];
extern s16 D_80108AD8_325118_name_4A[];
extern s32 D_80108CE0_325320_name_4A[];
extern s16 D_80108CF8_325338_name_4A[][150];
extern s32 D_80108CD8_325318_name_4A;
extern s16 D_80108F50_325590_name_4A;
extern Object *D_80108F68_3255A8_name_4A[];
extern s32 D_80108FC0_325600_name_4A;
extern s32 D_80108FC4_325604_name_4A;
extern u16 D_8010163C_10223C[];

void func_800695D8_6A1D8(s16 arg0, s16 arg1);
void func_80069654_6A254(s16 arg0);
void func_8006961C_6A21C(s16 arg0, f32 arg1, f32 arg2);
s32 func_80059FD0_5ABD0(s32);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_801061C4_322804_name_4A(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_80106300_322940_name_4A(omObjData *obj);
void func_8010621C_32285C_name_4A(omObjData *obj);
void func_80107918_323F58_name_4A(s32 cursor, s32 target, s32 mode);
s32 BoardSpaceGet(s32 arg0, s32 arg1);
void func_80057730_58330(s32, s32);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
s32 func_801080DC_32471C_name_4A(void);
void func_801060F0_322730_name_4A(omObjData *obj);
void func_800600F8_60CF8(s32, s16, s16);
s32 func_800A5610_A6210(char *);
void func_80107F3C_32457C_name_4A(omObjData *obj);
void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2);
s16 func_80105B90_3221D0_name_4A(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6);
s32 func_80105CF8_322338_name_4A(void);
void func_8010298C_31EFCC_name_4A(void);
void func_8005FE10_60A10(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_80102CA0_31F2E0_name_4A(void);
void func_80102BC0_31F200_name_4A(omObjData *obj);
void func_80107224_323864_name_4A(omObjData *obj);
void func_801075B0_323BF0_name_4A(omObjData *obj);
void func_80108780_324DC0_name_4A(void);

void func_80102800_31EE40_name_4A(void) {
    omInitObjMan(40, 15);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_8010298C_31EFCC_name_4A();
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
    omAddPrcObj(func_80102CA0_31F2E0_name_4A, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102BC0_31F200_name_4A);
}

void func_8010298C_31EFCC_name_4A(void) {
    s32 mask;
    s32 i;

    D_80108CA4_3252E4_name_4A = -1;
    D_80108C98_3252D8_name_4A = 0;
    D_80108F54_325594_name_4A = 0;
    if (_CheckFlag(23) == 0) {
        D_80108F54_325594_name_4A = 1;
    }
    mask = D_800F8CE4_F98E4.unk_38;
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 1;
            D_80108F54_325594_name_4A = 0;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 1;
            D_80108F54_325594_name_4A = 1;
        }
    }
    D_80108CA0_3252E0_name_4A = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        D_80108CA0_3252E0_name_4A++;
    }
    D_80108CB8_3252F8_name_4A = 1;
    D_80108CA8_3252E8_name_4A[i] = 1;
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
            D_80108CB8_3252F8_name_4A++;
            D_80108CA8_3252E8_name_4A[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        D_80108CE8_325328_name_4A[i] = 0;
    }
    if (D_80108CB8_3252F8_name_4A == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (D_80108CA8_3252E8_name_4A[i] == 1 && i != D_80108CA0_3252E0_name_4A) {
                D_80108CA4_3252E4_name_4A = i;
                break;
            }
        }
    }
    D_800FC87C_FD47C[1] = 0;
    D_800F8C58_F9858[1] = 0;
    D_80108CD4_325314_name_4A = GwSystem.current_turn;
}

void func_80102BC0_31F200_name_4A(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C14_31F254_name_4A(void) {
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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108AF0_325130_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108AF8_325138_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B0C_32514C_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B20_325160_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B34_325174_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B40_325180_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B4C_32518C_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80102CA0_31F2E0_name_4A);

void func_801057C8_321E08_name_4A(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (D_80108C90_3252D0_name_4A == 1) {
        sprintf(coins, "%c%c", 24, gPlayers[D_80108C9C_3252DC_name_4A].character);
        func_8008D974_8E574((u32)coins, 0);
    }
    if (D_80108C90_3252D0_name_4A == 3) {
        sprintf(coins, "%d", D_80108C84_3252C4_name_4A);
        sprintf(player, "%c%c", 24, gPlayers[D_80108C9C_3252DC_name_4A].character);
        func_8008D974_8E574((u32)player, 0);
        func_8008D974_8E574((u32)coins, 1);
        func_8008D974_8E574((u32)player, 2);
    }
    func_8008DACC_8E6CC(1, size, D_80108C94_3252D4_name_4A);
    win = func_80105B90_3221D0_name_4A(D_80108C88_3252C8_name_4A, D_80108C8C_3252CC_name_4A, size[0], size[1], 0, 0, 200);
    if (D_80108C98_3252D8_name_4A & 1) {
        func_80057534_58134(win);
    }
    if (D_80108C90_3252D0_name_4A == 3) {
        func_80089308_89F08(win, (u32)player, 0);
        func_80089308_89F08(win, (u32)coins, 1);
        func_80089308_89F08(win, (u32)player, 2);
    }
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, D_80108C94_3252D4_name_4A, -1, -1);
    func_80057A78_58678(win, D_80108CA0_3252E0_name_4A, D_80108CA4_3252E4_name_4A);
    if (D_80108C90_3252D0_name_4A == 2 && (gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) && (gPlayers[D_80108CA4_3252E4_name_4A].flags & 1)) {
        func_80107918_323F58_name_4A(0, 0, 0);
    }
    while (1) {
        switch (D_80108C90_3252D0_name_4A) {
        case 0:
        case 1:
        case 3:
            if (D_80108C98_3252D8_name_4A & 1) {
                func_8005762C_5822C(win);
            } else {
                func_8008CCA8_8D8A8(win);
            }
            D_80108C80_3252C0_name_4A = 1;
            omDelPrcObj(NULL);
            break;
        case 2:
            if ((gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) && (gPlayers[D_80108CA4_3252E4_name_4A].flags & 1)) {
                pressed = func_801080DC_32471C_name_4A() & 0x1000;
            } else {
                pressed = func_80105CF8_322338_name_4A() & 0x1000;
            }
            if (pressed != 0) {
                func_8007959C_7A19C(2);
                D_80108C80_3252C0_name_4A = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        }
        HuPrcVSleep();
    }
}

s16 func_80105B90_3221D0_name_4A(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6) {
    s16 win;

    win = func_800888A8_894A8(x, y, w, h, arg4, arg5);
    func_80089284_89E84(win, 0x40, 0x40);
    func_80089A48_8A648(win, 0);
    func_8008D88C_8E48C(win);
    func_80089B2C_8A72C(win, arg6);
    if (D_80108CA4_3252E4_name_4A != -1) {
        func_8008D59C_8E19C(win, (1 << gPlayers[D_80108CA0_3252E0_name_4A].port) | (1 << gPlayers[D_80108CA4_3252E4_name_4A].port));
    } else {
        func_8008D59C_8E19C(win, 1 << gPlayers[D_80108CA0_3252E0_name_4A].port);
    }
    return win;
}

s32 func_80105CF8_322338_name_4A(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[D_80108CA0_3252E0_name_4A].flags & 1)) {
        keys = D_800F6098_F6C98[gPlayers[D_80108CA0_3252E0_name_4A].port];
    }
    if (D_80108CA4_3252E4_name_4A != -1 && keys == 0) {
        if (!(gPlayers[D_80108CA4_3252E4_name_4A].flags & 1)) {
            keys = D_800F6098_F6C98[gPlayers[D_80108CA4_3252E4_name_4A].port];
        }
    }
    return keys;
}

void func_80105DB8_3223F8_name_4A(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    D_80108C80_3252C0_name_4A = 0;
    obj = omAddObj(0x12, 0, 0, -1, func_801060F0_322730_name_4A);
    work = obj->data = func_80027154_27D54(52, 0x7918);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108CA8_3252E8_name_4A[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_80108CA0_3252E0_name_4A) {
                slot = 3;
            } else if (i == D_80108CA4_3252E4_name_4A) {
                slot = 2;
            } else {
                slot = others;
                D_80108CC0_325300_name_4A[slot] = i;
                others = slot + 1;
            }
            if (D_80108840_324E80_name_4A[index].pos[slot][0] != -1) {
                status->xPos = D_80108840_324E80_name_4A[index].pos[slot][0];
            }
            if (D_80108840_324E80_name_4A[index].pos[slot][1] != -1) {
                status->yPos = D_80108840_324E80_name_4A[index].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_80108840_324E80_name_4A[index].time - 1;
            if (D_80108840_324E80_name_4A[index].pos[slot][2] != -1) {
                status->unk_18 = D_80108840_324E80_name_4A[index].pos[slot][2];
            }
            if (D_80108840_324E80_name_4A[index].pos[slot][3] != -1) {
                status->unk_1C = D_80108840_324E80_name_4A[index].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_80108A38_325078_name_4A == 1) {
        status = &D_80101510_102110[D_80108CA0_3252E0_name_4A];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_80108840_324E80_name_4A[index].time - 1;
    }
}

void func_801060F0_322730_name_4A(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108CA8_3252E8_name_4A[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                count++;
            }
        }
    }
    if (count == D_80108CB8_3252F8_name_4A) {
        D_80108C80_3252C0_name_4A = 1;
        omDelObj(obj);
    }
}

void func_80106188_3227C8_name_4A(void) {
    omAddObj(0x10, 0, 0, -1, func_801061C4_322804_name_4A);
    func_80069764_6A364(60);
}

void func_801061C4_322804_name_4A(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        if (D_80108F54_325594_name_4A != 0) {
            func_80079614_7A214(20);
        }
        obj->func = func_8010621C_32285C_name_4A;
    }
}

void func_8010621C_32285C_name_4A(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80106270_3228B0_name_4A(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_80106300_322940_name_4A);
    work = obj->data = func_80027154_27D54(sizeof(ShrinkWork), 0x7918);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

void func_80106300_322940_name_4A(omObjData *obj) {
    ShrinkWork *work = obj->data;

    D_80108F5C_32559C_name_4A->scale.x += work->scaleSpeed;
    D_80108F5C_32559C_name_4A->scale.y += work->scaleSpeed;
    D_80108F5C_32559C_name_4A->scale.z += work->scaleSpeed;
    D_80108F5C_32559C_name_4A->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        func_800442DC_44EDC(D_80108F5C_32559C_name_4A);
        omDelObj(obj);
    }
}

void func_80106390_3229D0_name_4A(void) {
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
    win = func_80105B90_3221D0_name_4A(70, 178, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x212, -1, -1);
    cursor = 0;
    count = D_80108CB8_3252F8_name_4A - 1;
    if (D_80108CB8_3252F8_name_4A == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < D_80108CB8_3252F8_name_4A; i++) {
        rows[i] = *src++;
    }
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) {
        func_80107918_323F58_name_4A(cursor, 0, 2);
    }
    while (1) {
        keys = func_80105CF8_322338_name_4A();
        if (gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) {
            keys = func_801080DC_32471C_name_4A();
        }
        if ((keys & 0x8000) && BoardSpaceGet(D_80108CC0_325300_name_4A[cursor], 1)) {
            func_8007959C_7A19C(2);
            D_80108C80_3252C0_name_4A = 1;
            D_80108CA4_3252E4_name_4A = D_80108CC0_325300_name_4A[cursor];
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

void func_8010665C_322C9C_name_4A(void) {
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

    turn = D_80108CD4_325314_name_4A;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(D_80108CA0_3252E0_name_4A)->coins;
    otherCoins = BoardPlayerGet(D_80108CA4_3252E4_name_4A)->coins;
    D_80108CDC_32531C_name_4A = ownCoins;
    if (ownCoins > otherCoins) {
        D_80108CDC_32531C_name_4A = otherCoins;
    }
    kind++;
    while (D_80108CDC_32531C_name_4A < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    D_80108C84_3252C4_name_4A = D_80108CD0_325310_name_4A = minBets[kind];
    x = 47;
    y = 46;
    bet = D_80108C84_3252C4_name_4A;
    sprintf(header, "", bet);
    func_8008D974_8E574((u32)header, 0);
    func_8008DACC_8E6CC(1, size, 0x213);
    win = func_80105B90_3221D0_name_4A(24, 72, size[0], size[1], 0, 0, 200);
    func_80089308_89F08(win, (u32)header, 0);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x213, -1, -1);
    HuPrcVSleep();
    func_80089284_89E84(win, 0x10004, 0x10004);
    BET_DRAW(win, bet);
    func_80057730_58330(win, D_80108CA0_3252E0_name_4A);
    func_8005DCC8_5E8C8(D_80108CA0_3252E0_name_4A, -D_80108C84_3252C4_name_4A);
    func_8005DCC8_5E8C8(D_80108CA4_3252E4_name_4A, -D_80108C84_3252C4_name_4A);
    func_80089284_89E84(win, 4, 4);
    if (gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) {
        func_80107918_323F58_name_4A(D_80108C84_3252C4_name_4A, D_80108CDC_32531C_name_4A, 3);
    }
    while (1) {
        D_80108C84_3252C4_name_4A = bet;
        keys = D_800F6098_F6C98[gPlayers[D_80108CA0_3252E0_name_4A].port];
        if (gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) {
            keys = func_801080DC_32471C_name_4A();
        }
        if (keys & 0x8000) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            func_8008CCA8_8D8A8(win);
            D_80108C80_3252C0_name_4A = 1;
            omDelPrcObj(NULL);
        } else if (keys & 0x800) {
            if (gPlayers[D_80108CA0_3252E0_name_4A].coins > 0 && gPlayers[D_80108CA4_3252E4_name_4A].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108CA0_3252E0_name_4A, -1);
                func_8005DCC8_5E8C8(D_80108CA4_3252E4_name_4A, -1);
            }
        } else if (keys & 0x400) {
            if (bet > D_80108CD0_325310_name_4A) {
                bet--;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108CA0_3252E0_name_4A, 1);
                func_8005DCC8_5E8C8(D_80108CA4_3252E4_name_4A, 1);
            }
        } else if (keys & 0x200) {
            if (bet - 10 >= D_80108CD0_325310_name_4A) {
                bet -= 10;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108CA0_3252E0_name_4A, 10);
                func_8005DCC8_5E8C8(D_80108CA4_3252E4_name_4A, 10);
            }
        } else if (keys & 0x100) {
            if (gPlayers[D_80108CA0_3252E0_name_4A].coins >= 10 && gPlayers[D_80108CA4_3252E4_name_4A].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108CA0_3252E0_name_4A, -10);
                func_8005DCC8_5E8C8(D_80108CA4_3252E4_name_4A, -10);
            }
        }
        HuPrcVSleep();
    }
}

void func_80106ED8_323518_name_4A(void) {
    omObjData *obj;
    ChoiceWork *work;
    s32 playerNo;
    s32 count;
    s32 side;
    s32 row;
    s32 slot;
    s32 i;

    obj = omAddObj(16, 0, 0, -1, func_80107224_323864_name_4A);
    work = obj->data = func_80027154_27D54(sizeof(ChoiceWork), 0x7918);
    D_80108CE0_325320_name_4A[0] = 0;
    D_80108CE0_325320_name_4A[1] = 0;
    count = 0;
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            playerNo = D_80108CA0_3252E0_name_4A;
        } else {
            playerNo = D_80108CA4_3252E4_name_4A;
        }
        switch (gPlayers[playerNo].cpu_difficulty) {
            case 0:
                count = (rand8() & 3) + 3;
                break;
            case 1:
                count = (rand8() & 3) + 7;
                break;
            case 2:
                count = (rand8() & 3) + 9;
                break;
        }
        for (row = 0; row < 5; row++) {
            for (i = 0; i < 30; i++) {
                D_80108CF8_325338_name_4A[side][row * 30 + i] = 0;
            }
            for (i = 0; i < count; i++) {
                while (TRUE) {
                    slot = rand8() % 30;
                    if (D_80108CF8_325338_name_4A[side][row * 30 + slot] == 0) {
                        D_80108CF8_325338_name_4A[side][row * 30 + slot] = 1;
                        break;
                    }
                }
            }
        }
        espDispOn(D_80108F92_3255D2_name_4A);
    }
    work->time = 0;
    work->unk_28 = 5;
    work->unk_00 = 0;
    work->isChosen[0] = 0;
    work->isChosen[1] = 0;
    if (gPlayers[D_80108CA0_3252E0_name_4A].flags & 1) {
        D_80108CE0_325320_name_4A[0] = rand8() % 3;
    }
    if (gPlayers[D_80108CA4_3252E4_name_4A].flags & 1) {
        D_80108CE0_325320_name_4A[1] = rand8() % 3;
    }
    D_80108FB8_3255F8_name_4A[0] = -1;
    D_80108FB8_3255F8_name_4A[1] = -1;
}

void func_80107224_323864_name_4A(omObjData *obj) {
    ChoiceWork *work = obj->data;

    if (!(gPlayers[D_80108CA0_3252E0_name_4A].flags & 1)) {
        if (work->isChosen[0] == 0) {
            switch (D_8010163C_10223C[gPlayers[D_80108CA0_3252E0_name_4A].port]) {
                case 0x8000:
                    D_80108CE0_325320_name_4A[0] = 0;
                    goto chosen1;
                case 0x4000:
                    D_80108CE0_325320_name_4A[0] = 1;
                    goto chosen1;
                case 0x2000:
                    D_80108CE0_325320_name_4A[0] = 2;
                    goto chosen1;
            }
        }
    } else if (work->time == 30) {
    chosen1:
        work->isChosen[0]++;
        D_80108FB8_3255F8_name_4A[0] = func_800691FC_69DFC(9, "\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78", 100, 96, 1.0, 1.0, 0);
        func_800695D8_6A1D8(D_80108FB8_3255F8_name_4A[0], -1);
    }
    if (!(gPlayers[D_80108CA4_3252E4_name_4A].flags & 1)) {
        if (work->isChosen[1] == 0) {
            switch (D_8010163C_10223C[gPlayers[D_80108CA4_3252E4_name_4A].port]) {
                case 0x8000:
                    D_80108CE0_325320_name_4A[1] = 0;
                    goto chosen2;
                case 0x4000:
                    D_80108CE0_325320_name_4A[1] = 1;
                    goto chosen2;
                case 0x2000:
                    D_80108CE0_325320_name_4A[1] = 2;
                    goto chosen2;
            }
        }
    } else if (work->time == 30) {
    chosen2:
        work->isChosen[1]++;
        D_80108FB8_3255F8_name_4A[1] = func_800691FC_69DFC(9, "\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78", 220, 96, 1.0, 1.0, 0);
        func_800695D8_6A1D8(D_80108FB8_3255F8_name_4A[1], -1);
    }
    if (work->isChosen[0] != 0 && work->isChosen[1] != 0) {
        if (D_80108CE0_325320_name_4A[0] == 0 && D_80108CE0_325320_name_4A[1] == 2) {
            D_80108CD8_325318_name_4A = 2;
        } else if (D_80108CE0_325320_name_4A[0] == 2 && D_80108CE0_325320_name_4A[1] == 0) {
            D_80108CD8_325318_name_4A = 3;
        } else if (D_80108CE0_325320_name_4A[0] > D_80108CE0_325320_name_4A[1]) {
            D_80108CD8_325318_name_4A = 2;
        } else if (D_80108CE0_325320_name_4A[0] == D_80108CE0_325320_name_4A[1]) {
            D_80108CD8_325318_name_4A = 1;
        } else {
            D_80108CD8_325318_name_4A = 3;
        }
        work->time = 30;
        obj->func = func_801075B0_323BF0_name_4A;
    }
    work->time++;
    if (work->time == 750) {
        omAddPrcObj(func_80108780_324DC0_name_4A, 18, 0, 0);
    }
    if (work->time == 900) {
        if (work->isChosen[0] != 0) {
            D_80108CD8_325318_name_4A = 5;
        } else if (work->isChosen[1] != 0) {
            D_80108CD8_325318_name_4A = 6;
        } else {
            D_80108CD8_325318_name_4A = 4;
        }
        work->time = 30;
        obj->func = func_801075B0_323BF0_name_4A;
    }
}

void func_801075B0_323BF0_name_4A(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    work->cursor--;
    if (work->cursor == 0) {
        if (D_80108FB8_3255F8_name_4A[0] != -1) {
            func_80069654_6A254(D_80108FB8_3255F8_name_4A[0]);
        }
        if (D_80108FB8_3255F8_name_4A[1] != -1) {
            func_80069654_6A254(D_80108FB8_3255F8_name_4A[1]);
        }
        omDelObj(obj);
    }
}

s32 func_8010762C_323C6C_name_4A(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
        if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 0 && gPlayers[D_80108CC0_325300_name_4A[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 1 && gPlayers[D_80108CC0_325300_name_4A[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 2 && gPlayers[D_80108CC0_325300_name_4A[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 3 && gPlayers[D_80108CC0_325300_name_4A[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

void func_80107918_323F58_name_4A(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, func_80107F3C_32457C_name_4A);
    work = obj->data = func_80027154_27D54(sizeof(CpuKeyWork), 0x7918);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    D_80108CF0_325330_name_4A = 0;
    if (mode == 2) {
        if (gPlayers[D_80108CA0_3252E0_name_4A].coins >= 20) {
            count = 0;
            for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < MAX_PLAYERS - 1; i++) {
                if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108CC0_325300_name_4A[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
                if (leaders[i] != 0 && gPlayers[D_80108CC0_325300_name_4A[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108CB8_3252F8_name_4A - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[D_80108CC0_325300_name_4A[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = func_8010762C_323C6C_name_4A();
            }
        } else {
            work->target = func_8010762C_323C6C_name_4A();
        }
    }
    if (mode == 3) {
        i = (func_80059FD0_5ABD0(D_80108CA0_3252E0_name_4A) & 3) << 3;
        i |= (func_80059FD0_5ABD0(D_80108CA4_3252E4_name_4A) & 3) << 1;
        ownStars = gPlayers[D_80108CA0_3252E0_name_4A].stars;
        count = ownStars;
        otherStars = gPlayers[D_80108CA4_3252E4_name_4A].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        if (count < 2) {
            i |= 1;
        }
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * D_80108CDC_32531C_name_4A / 100;
        if (work->target < D_80108CD0_325310_name_4A) {
            work->target = D_80108CD0_325310_name_4A;
        }
    }
}

void func_80107F3C_32457C_name_4A(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    D_80108CF0_325330_name_4A = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
    case 0:
        if (work->timer >= 30) {
            D_80108CF0_325330_name_4A = 0x1000;
            omDelObj(obj);
        }
        break;
    case 1:
        if (work->timer >= 30) {
            D_80108CF0_325330_name_4A = 0x8000;
            omDelObj(obj);
        }
        break;
    case 2:
        if (work->cursor == work->target) {
            D_80108CF0_325330_name_4A = 0x8000;
            omDelObj(obj);
        } else if (work->cursor < work->target) {
            D_80108CF0_325330_name_4A = 0x400;
            work->cursor++;
            work->timer = 0;
        } else if (work->cursor > work->target) {
            D_80108CF0_325330_name_4A = 0x800;
            work->cursor--;
            work->timer = 0;
        }
        break;
    case 3:
        work->cursor = D_80108C84_3252C4_name_4A;
        if (work->cursor == work->target) {
            D_80108CF0_325330_name_4A = 0x8000;
            omDelObj(obj);
        } else if (work->cursor - work->target >= 10) {
            D_80108CF0_325330_name_4A = 0x200;
            work->timer = 0;
        } else if (work->cursor - work->target <= -10) {
            D_80108CF0_325330_name_4A = 0x100;
            work->timer = 0;
        } else if (work->cursor - work->target < 10) {
            D_80108CF0_325330_name_4A = 0x800;
            work->timer = 0;
        } else if (work->cursor - work->target > -10) {
            D_80108CF0_325330_name_4A = 0x400;
            work->timer = 0;
        }
        break;
    }
}

s32 func_801080DC_32471C_name_4A(void) {
    return D_80108CF0_325330_name_4A;
}

void func_801080E8_324728_name_4A(void) {
    s32 i;
    s32 time;

    D_80108F98_3255D8_name_4A = D_80108AD8_325118_name_4A[1];
    for (time = 0; time < 30; time++) {
        espPosSet(D_80108F92_3255D2_name_4A, D_80108F94_3255D4_name_4A, D_80108F98_3255D8_name_4A);
        D_80108F98_3255D8_name_4A += 4;
        for (i = 0; i < 2; i++) {
            espPosSet(D_80108FA0_3255E0_name_4A[i], D_80108FA8_3255E8_name_4A[i], D_80108FB0_3255F0_name_4A[i]);
            D_80108FB0_3255F0_name_4A[i] += 4;
        }
        HuPrcVSleep();
    }
    espPosSet(D_80108F92_3255D2_name_4A, D_80108F94_3255D4_name_4A, D_80108F98_3255D8_name_4A);
    D_80108F98_3255D8_name_4A += 4;
    HuPrcVSleep();
    espPosSet(D_80108F92_3255D2_name_4A, D_80108F94_3255D4_name_4A, D_80108F98_3255D8_name_4A);
    D_80108F98_3255D8_name_4A -= 4;
    HuPrcVSleep();
    espPosSet(D_80108F92_3255D2_name_4A, D_80108F94_3255D4_name_4A, D_80108F98_3255D8_name_4A);
    D_80108F98_3255D8_name_4A += 4;
    HuPrcVSleep();
    espPosSet(D_80108F92_3255D2_name_4A, D_80108F94_3255D4_name_4A, D_80108F98_3255D8_name_4A);
    omDelPrcObj(NULL);
}

void func_8010828C_3248CC_name_4A(void) {
    s32 i;
    s32 time;

    for (time = 0; time < 20; time++) {
        espPosSet(D_80108F92_3255D2_name_4A, D_80108F94_3255D4_name_4A, D_80108F98_3255D8_name_4A);
        D_80108F98_3255D8_name_4A -= 6;
        for (i = 0; i < 2; i++) {
            espPosSet(D_80108FA0_3255E0_name_4A[i], D_80108FA8_3255E8_name_4A[i], D_80108FB0_3255F0_name_4A[i]);
            D_80108FB0_3255F0_name_4A[i] -= 6;
        }
        HuPrcVSleep();
    }
    espPosSet(D_80108F92_3255D2_name_4A, D_80108AD8_325118_name_4A[0], D_80108AD8_325118_name_4A[1]);
    omDelPrcObj(NULL);
}

void func_80108394_3249D4_name_4A(void) {
    s32 i;
    s32 time;
    f32 scale;

    for (i = 0; i < 2; i++) {
        func_80044258_44E58(D_80108F60_3255A0_name_4A[i]);
    }
    for (time = 0; time < 30; time++) {
        scale = func_800B83C0_B8FC0(time * 3) * 0.8f;
        for (i = 0; i < 2; i++) {
            D_80108F60_3255A0_name_4A[i]->scale.y = scale;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void func_80108468_324AA8_name_4A(void) {
    s32 i;
    s32 time;
    f32 scale;

    for (time = 0; time < 30; time++) {
        scale = func_800B83C0_B8FC0(time * 3 + 90) * 0.8f;
        for (i = 0; i < 2; i++) {
            D_80108F60_3255A0_name_4A[i]->scale.y = scale;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        func_800442DC_44EDC(D_80108F60_3255A0_name_4A[i]);
    }
    omDelPrcObj(NULL);
}

void func_80108540_324B80_name_4A(void) {
    f32 scaleSpeed;
    f32 angle;
    f32 y;
    s32 i;

    if (D_80108CE0_325320_name_4A[D_80108FC4_325604_name_4A] == 0) {
        func_80044530_45130(D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A], 3, 0, 5, 2);
    } else {
        func_80044530_45130(D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A], 3, 0, 5, 0);
    }
    HuPrcSleep(30);
    scaleSpeed = D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->scale.x / 60.0f;
    angle = 0.0f;
    y = 150.0f;
    for (i = 0; i < 60.0f; i++) {
        angle += 30.0f;
        D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->rot.x = func_800B83C0_B8FC0(angle);
        D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->rot.y = 0.0f;
        D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->rot.z = func_800B7890_B8490(angle);
        D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->scale.x -= scaleSpeed;
        D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->scale.y -= scaleSpeed;
        D_80108F68_3255A8_name_4A[D_80108FC4_325604_name_4A]->scale.z -= scaleSpeed;
        if (i >= 45 && i < 60) {
            if (i == 45) {
                func_80044530_45130(D_80108F68_3255A8_name_4A[D_80108FC0_325600_name_4A], 0, 0, 5, 2);
                D_80108F50_325590_name_4A = func_8007959C_7A19C(0x4B5);
            }
            y -= 10.0f;
            D_80108F68_3255A8_name_4A[D_80108FC0_325600_name_4A]->coords.y = y;
            if (i == 59) {
                func_800442DC_44EDC(D_80108F68_3255A8_name_4A[D_80108FC0_325600_name_4A]);
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    omDelPrcObj(NULL);
}

void func_80108780_324DC0_name_4A(void) {
    s32 count;
    s32 timer;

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
        if (D_80108C80_3252C0_name_4A != 0) {
            func_8006D518_6E118();
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    } while (count > 0);
    func_8006D518_6E118();
    omDelPrcObj(NULL);
}
