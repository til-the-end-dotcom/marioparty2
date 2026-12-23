#include "common.h"
#include "game/board.h"
#include "game/duel.h"

typedef struct BobWork {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
    /* 0x08 */ s32 index;
} BobWork;

typedef struct WinnerWork {
    /* 0x00 */ f32 modelScale;
    /* 0x04 */ f32 effectScale;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 index;
    /* 0x10 */ f32 objScale;
} WinnerWork;

typedef struct TimerWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 time;
} TimerWork;

extern s32 D_80108248_2F7178_name_46;
extern s32 D_80108238_2F7168_name_46[2];
extern s32 D_801081F4_2F7124_name_46;
extern s32 D_801081F0_2F7120_name_46;
extern u16 D_800F6098_F6C98[];
extern s32 D_801081F8_2F7128_name_46[];
extern BoardStatus D_80101510_102110[];
extern s32 D_80108208_2F7138_name_46;
extern s32 D_801081D0_2F7100_name_46;
extern s32 D_801081D4_2F7104_name_46;
extern Object *D_80108278_2F71A8_name_46;
extern s32 D_8010826C_2F719C_name_46;
extern s32 D_80108210_2F7140_name_46[];
extern PanelMove D_80107DD0_2F6D00_name_46[];
extern s32 D_80107FB0_2F6EE0_name_46;
extern Vec2f D_800FD854_FE454;
extern Vec2f D_800FC990_FD590;
extern s16 D_800FA604_FB204;
extern s32 D_80108234_2F7164_name_46;
extern s32 D_80108220_2F7150_name_46;
extern u8 D_800F851A_F911A;
extern s32 D_80108224_2F7154_name_46;
extern s32 D_801081E8_2F7118_name_46;
extern u16 D_800F9D24_FA924[];
extern s32 D_80108240_2F7170_name_46[];
extern s32 D_800FC87C_FD47C[];
extern s32 D_800F8C58_F9858[];
extern u8 D_01164160[];
extern s16 D_80108268_2F7198_name_46[];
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
extern s32 D_801081E0_2F7110_name_46;
extern s32 D_801081EC_2F711C_name_46;
extern s32 D_80108298_2F71C8_name_46;
extern s32 D_801081E4_2F7114_name_46;
extern s32 D_801081D8_2F7108_name_46;
extern s32 D_801081DC_2F710C_name_46;
extern s16 D_8010827C_2F71AC_name_46;
extern s16 D_8010827E_2F71AE_name_46[];
extern s16 D_80108288_2F71B8_name_46;
extern s16 D_8010828A_2F71BA_name_46;
extern s16 D_8010828C_2F71BC_name_46;
extern Object *D_80108250_2F7180_name_46[];
extern s32 D_80108230_2F7160_name_46;
extern f32 D_800CA02C_CAC2C;
extern s32 D_8010824C_2F717C_name_46;
extern s16 D_80108270_2F71A0_name_46;
extern s32 D_80108228_2F7158_name_46;
extern s32 D_8010822C_2F715C_name_46;
extern Object *D_80108260_2F7190_name_46;
extern Object *D_80108264_2F7194_name_46;
extern s16 D_80108272_2F71A2_name_46;
extern u16 D_8010163C_10223C[];

s32 func_80059FD0_5ABD0(s32);
void func_80106038_2F4F68_name_46(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_801052BC_2F41EC_name_46(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_801053F8_2F4328_name_46(omObjData *obj);
void func_80105314_2F4244_name_46(omObjData *obj);
void func_800600F8_60CF8(s32, s16, s16);
s32 BoardSpaceGet(s32 arg0, s32 arg1);
void func_80057730_58330(s32, s32);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
void func_8010675C_2F568C_name_46(s32 cursor, s32 target, s32 mode);
s32 func_80106F2C_2F5E5C_name_46(void);
void func_801051E8_2F4118_name_46(omObjData *obj);
void func_801029F8_2F1928_name_46(void);
s32 func_800A5610_A6210(char *);
void func_80106D8C_2F5CBC_name_46(omObjData *obj);
void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2);
s16 func_80107158_2F6088_name_46(s16, s16);
void func_801070C8_2F5FF8_name_46(void);
void func_80102CA0_2C0C20_PirateDuel(void);
void func_80102D0C_2F1C3C_name_46(void);
void func_80102C2C_2F1B5C_name_46(omObjData *obj);
s16 func_80104C88_2F3BB8_name_46(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6);
s32 func_80104DF0_2F3D20_name_46(void);
void func_801073EC_2F631C_name_46(s16 group);
void func_8005FE10_60A10(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void *DataRead(s32 dirAndFile);
void func_80107D00_2F6C30_name_46(omObjData *obj);
void func_80107978_2F68A8_name_46(omObjData *obj);

void func_80102800_2F1730_name_46(void) {
    s32 i;
    s16 group;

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
    func_801029F8_2F1928_name_46();
    func_80088640_89240();
    func_801070C8_2F5FF8_name_46();
    func_8005FE10_60A10();
    func_80060034_60C34(0, gPlayers[0].player_space_color);
    func_80060034_60C34(1, gPlayers[1].player_space_color);
    func_80060034_60C34(2, gPlayers[2].player_space_color);
    func_80060034_60C34(3, gPlayers[3].player_space_color);
    func_800601A0_60DA0(0, 1);
    func_800601A0_60DA0(1, 1);
    func_800601A0_60DA0(2, 1);
    func_800601A0_60DA0(3, 1);
    omAddPrcObj(func_80102D0C_2F1C3C_name_46, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102C2C_2F1B5C_name_46);
    for (i = 0; i < 2; i++) {
        group = func_80107158_2F6088_name_46(i * 116 + 110, 80);
        D_80108268_2F7198_name_46[i] = group;
        func_801073EC_2F631C_name_46(group);
    }
}

void func_801029F8_2F1928_name_46(void) {
    s32 mask;
    s32 i;

    D_801081F4_2F7124_name_46 = -1;
    D_801081E8_2F7118_name_46 = 0;
    D_8010826C_2F719C_name_46 = 0;
    if (_CheckFlag(23) == 0) {
        D_8010826C_2F719C_name_46 = 1;
    }
    mask = D_800F8CE4_F98E4.unk_38;
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 1;
            D_8010826C_2F719C_name_46 = 0;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 1;
            D_8010826C_2F719C_name_46 = 1;
        }
    }
    D_801081F0_2F7120_name_46 = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        D_801081F0_2F7120_name_46++;
    }
    D_80108208_2F7138_name_46 = 1;
    D_801081F8_2F7128_name_46[i] = 1;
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
            D_80108208_2F7138_name_46++;
            D_801081F8_2F7128_name_46[i] = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        D_80108240_2F7170_name_46[i] = 0;
    }
    if (D_80108208_2F7138_name_46 == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (D_801081F8_2F7128_name_46[i] == 1 && i != D_801081F0_2F7120_name_46) {
                D_801081F4_2F7124_name_46 = i;
                break;
            }
        }
    }
    D_800FC87C_FD47C[1] = 0;
    D_800F8C58_F9858[1] = 0;
    D_80108224_2F7154_name_46 = GwSystem.current_turn;
}

void func_80102C2C_2F1B5C_name_46(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C80_2F1BB0_name_46(void) {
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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108080_2F6FB0_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_8010808C_2F6FBC_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80102D0C_2F1C3C_name_46);

void func_80104880_2F37B0_name_46(void) {
    s16 size[2];
    char coins[256];
    char player[256];
    s16 win;
    s32 pressed;

    if (D_801081E0_2F7110_name_46 == 2) {
        sprintf(coins, "%d", D_801081D4_2F7104_name_46);
        func_8008D974_8E574((u32)coins, 0);
    }
    if (D_801081E0_2F7110_name_46 == 3) {
        sprintf(coins, "%d", D_801081D4_2F7104_name_46);
        sprintf(player, "%c%c", 24, gPlayers[D_801081EC_2F711C_name_46].character);
        func_8008D974_8E574((u32)player, 0);
        func_8008D974_8E574((u32)coins, 1);
        func_8008D974_8E574((u32)player, 2);
    }
    if (D_801081E0_2F7110_name_46 == 4) {
        sprintf(coins, "%d", D_80108298_2F71C8_name_46);
        func_8008D974_8E574((u32)coins, 0);
    }
    func_8008DACC_8E6CC(1, size, D_801081E4_2F7114_name_46);
    win = func_80104C88_2F3BB8_name_46(D_801081D8_2F7108_name_46, D_801081DC_2F710C_name_46, size[0], size[1], 0, 0, 200);
    if (D_801081E8_2F7118_name_46 & 1) {
        func_80057534_58134(win);
    }
    if (D_801081E0_2F7110_name_46 == 2 || D_801081E0_2F7110_name_46 == 4) {
        func_80089308_89F08(win, (u32)coins, 0);
    }
    if (D_801081E0_2F7110_name_46 == 3) {
        func_80089308_89F08(win, (u32)player, 0);
        func_80089308_89F08(win, (u32)coins, 1);
        func_80089308_89F08(win, (u32)player, 2);
    }
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, D_801081E4_2F7114_name_46, -1, -1);
    func_80057A78_58678(win, D_801081F0_2F7120_name_46, D_801081F4_2F7124_name_46);
    if (D_801081E0_2F7110_name_46 == 1 && (gPlayers[D_801081F0_2F7120_name_46].flags & 1) && (gPlayers[D_801081F4_2F7124_name_46].flags & 1)) {
        func_8010675C_2F568C_name_46(0, 0, 0);
    }
    while (1) {
        switch (D_801081E0_2F7110_name_46) {
        case 1:
            if ((gPlayers[D_801081F0_2F7120_name_46].flags & 1) && (gPlayers[D_801081F4_2F7124_name_46].flags & 1)) {
                pressed = func_80106F2C_2F5E5C_name_46() & 0x1000;
            } else {
                pressed = func_80104DF0_2F3D20_name_46() & 0x1000;
            }
            if (pressed != 0) {
                func_8007959C_7A19C(2);
                D_801081D0_2F7100_name_46 = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 2:
        case 3:
        case 4:
            if (D_801081E8_2F7118_name_46 & 1) {
                func_8005762C_5822C(win);
            } else {
                func_8008CCA8_8D8A8(win);
            }
            D_801081D0_2F7100_name_46 = 1;
            omDelPrcObj(NULL);
            break;
        }
        HuPrcVSleep();
    }
}

s16 func_80104C88_2F3BB8_name_46(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6) {
    s16 win;

    win = func_800888A8_894A8(x, y, w, h, arg4, arg5);
    func_80089284_89E84(win, 0x40, 0x40);
    func_80089A48_8A648(win, 0);
    func_8008D88C_8E48C(win);
    func_80089B2C_8A72C(win, arg6);
    if (D_801081F4_2F7124_name_46 != -1) {
        func_8008D59C_8E19C(win, (1 << gPlayers[D_801081F0_2F7120_name_46].port) | (1 << gPlayers[D_801081F4_2F7124_name_46].port));
    } else {
        func_8008D59C_8E19C(win, 1 << gPlayers[D_801081F0_2F7120_name_46].port);
    }
    return win;
}

s32 func_80104DF0_2F3D20_name_46(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[D_801081F0_2F7120_name_46].flags & 1)) {
        keys = D_800F6098_F6C98[gPlayers[D_801081F0_2F7120_name_46].port];
    }
    if (D_801081F4_2F7124_name_46 != -1 && keys == 0) {
        if (!(gPlayers[D_801081F4_2F7124_name_46].flags & 1)) {
            keys = D_800F6098_F6C98[gPlayers[D_801081F4_2F7124_name_46].port];
        }
    }
    return keys;
}

void func_80104EB0_2F3DE0_name_46(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    D_801081D0_2F7100_name_46 = 0;
    obj = omAddObj(0x12, 0, 0, -1, func_801051E8_2F4118_name_46);
    work = obj->data = func_80027154_27D54(sizeof(PanelWork), 0x7918);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_801081F8_2F7128_name_46[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_801081F0_2F7120_name_46) {
                slot = 3;
            } else if (i == D_801081F4_2F7124_name_46) {
                slot = 2;
            } else {
                slot = others;
                D_80108210_2F7140_name_46[slot] = i;
                others = slot + 1;
            }
            if (D_80107DD0_2F6D00_name_46[index].pos[slot][0] != -1) {
                status->xPos = D_80107DD0_2F6D00_name_46[index].pos[slot][0];
            }
            if (D_80107DD0_2F6D00_name_46[index].pos[slot][1] != -1) {
                status->yPos = D_80107DD0_2F6D00_name_46[index].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_80107DD0_2F6D00_name_46[index].time - 1;
            if (D_80107DD0_2F6D00_name_46[index].pos[slot][2] != -1) {
                status->unk_18 = D_80107DD0_2F6D00_name_46[index].pos[slot][2];
            }
            if (D_80107DD0_2F6D00_name_46[index].pos[slot][3] != -1) {
                status->unk_1C = D_80107DD0_2F6D00_name_46[index].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_80107FB0_2F6EE0_name_46 == 1) {
        status = &D_80101510_102110[D_801081F0_2F7120_name_46];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_80107DD0_2F6D00_name_46[index].time - 1;
    }
}

void func_801051E8_2F4118_name_46(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_801081F8_2F7128_name_46[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                count++;
            }
        }
    }
    if (count == D_80108208_2F7138_name_46) {
        D_801081D0_2F7100_name_46 = 1;
        omDelObj(obj);
    }
}

void func_80105280_2F41B0_name_46(void) {
    omAddObj(0x10, 0, 0, -1, func_801052BC_2F41EC_name_46);
    func_80069764_6A364(60);
}

void func_801052BC_2F41EC_name_46(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        if (D_8010826C_2F719C_name_46 != 0) {
            func_80079614_7A214(20);
        }
        obj->func = func_80105314_2F4244_name_46;
    }
}

void func_80105314_2F4244_name_46(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80105368_2F4298_name_46(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_801053F8_2F4328_name_46);
    work = obj->data = func_80027154_27D54(sizeof(ShrinkWork), 0x7918);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

void func_801053F8_2F4328_name_46(omObjData *obj) {
    ShrinkWork *work = obj->data;

    D_80108278_2F71A8_name_46->scale.x += work->scaleSpeed;
    D_80108278_2F71A8_name_46->scale.y += work->scaleSpeed;
    D_80108278_2F71A8_name_46->scale.z += work->scaleSpeed;
    D_80108278_2F71A8_name_46->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        func_800442DC_44EDC(D_80108278_2F71A8_name_46);
        omDelObj(obj);
    }
}

void func_80105488_2F43B8_name_46(void) {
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
    win = func_80104C88_2F3BB8_name_46(70, 178, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x212, -1, -1);
    cursor = 0;
    count = D_80108208_2F7138_name_46 - 1;
    if (D_80108208_2F7138_name_46 == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < D_80108208_2F7138_name_46; i++) {
        rows[i] = *src++;
    }
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(66), 1, 1);
    espDispOn(sprite);
    if (gPlayers[D_801081F0_2F7120_name_46].flags & 1) {
        func_8010675C_2F568C_name_46(cursor, 0, 2);
    }
    while (1) {
        keys = func_80104DF0_2F3D20_name_46();
        if (gPlayers[D_801081F0_2F7120_name_46].flags & 1) {
            keys = func_80106F2C_2F5E5C_name_46();
        }
        if ((keys & 0x8000) && BoardSpaceGet(D_80108210_2F7140_name_46[cursor], 1)) {
            func_8007959C_7A19C(2);
            D_801081D0_2F7100_name_46 = 1;
            D_801081F4_2F7124_name_46 = D_80108210_2F7140_name_46[cursor];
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

void func_80105754_2F4684_name_46(void) {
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

    turn = D_80108224_2F7154_name_46;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(D_801081F0_2F7120_name_46)->coins;
    otherCoins = BoardPlayerGet(D_801081F4_2F7124_name_46)->coins;
    D_80108234_2F7164_name_46 = ownCoins;
    if (ownCoins > otherCoins) {
        D_80108234_2F7164_name_46 = otherCoins;
    }
    kind++;
    while (D_80108234_2F7164_name_46 < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    D_801081D4_2F7104_name_46 = D_80108220_2F7150_name_46 = minBets[kind];
    x = 47;
    y = 46;
    bet = D_801081D4_2F7104_name_46;
    sprintf(header, "", bet);
    func_8008D974_8E574((u32)header, 0);
    func_8008DACC_8E6CC(1, size, 0x213);
    win = func_80104C88_2F3BB8_name_46(24, 72, size[0], size[1], 0, 0, 200);
    func_80089308_89F08(win, (u32)header, 0);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x213, -1, -1);
    HuPrcVSleep();
    func_80089284_89E84(win, 0x10004, 0x10004);
    BET_DRAW(win, bet);
    func_80057730_58330(win, D_801081F0_2F7120_name_46);
    func_8005DCC8_5E8C8(D_801081F0_2F7120_name_46, -D_801081D4_2F7104_name_46);
    func_8005DCC8_5E8C8(D_801081F4_2F7124_name_46, -D_801081D4_2F7104_name_46);
    func_80089284_89E84(win, 4, 4);
    if (gPlayers[D_801081F0_2F7120_name_46].flags & 1) {
        func_8010675C_2F568C_name_46(D_801081D4_2F7104_name_46, D_80108234_2F7164_name_46, 3);
    }
    while (1) {
        D_801081D4_2F7104_name_46 = bet;
        keys = D_800F6098_F6C98[gPlayers[D_801081F0_2F7120_name_46].port];
        if (gPlayers[D_801081F0_2F7120_name_46].flags & 1) {
            keys = func_80106F2C_2F5E5C_name_46();
        }
        if (keys & 0x8000) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            func_8008CCA8_8D8A8(win);
            D_801081D0_2F7100_name_46 = 1;
            omDelPrcObj(NULL);
        } else if (keys & 0x800) {
            if (gPlayers[D_801081F0_2F7120_name_46].coins > 0 && gPlayers[D_801081F4_2F7124_name_46].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_801081F0_2F7120_name_46, -1);
                func_8005DCC8_5E8C8(D_801081F4_2F7124_name_46, -1);
            }
        } else if (keys & 0x400) {
            if (bet > D_80108220_2F7150_name_46) {
                bet--;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_801081F0_2F7120_name_46, 1);
                func_8005DCC8_5E8C8(D_801081F4_2F7124_name_46, 1);
            }
        } else if (keys & 0x200) {
            if (bet - 10 >= D_80108220_2F7150_name_46) {
                bet -= 10;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_801081F0_2F7120_name_46, 10);
                func_8005DCC8_5E8C8(D_801081F4_2F7124_name_46, 10);
            }
        } else if (keys & 0x100) {
            if (gPlayers[D_801081F0_2F7120_name_46].coins >= 10 && gPlayers[D_801081F4_2F7124_name_46].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_801081F0_2F7120_name_46, -10);
                func_8005DCC8_5E8C8(D_801081F4_2F7124_name_46, -10);
            }
        }
        HuPrcVSleep();
    }
}

void func_80105FD0_2F4F00_name_46(void) {
    omObjData *obj = omAddObj(0x10, 0, 0, -1, func_80106038_2F4F68_name_46);
    s32 *work = func_80027154_27D54(sizeof(s32) * 2, 0x7918);

    obj->data = work;
    work[1] = 0;
    D_80108238_2F7168_name_46[0] = -1;
    D_80108238_2F7168_name_46[1] = -1;
}

void func_80106038_2F4F68_name_46(omObjData *obj) {
    TimerWork *work = obj->data;
    s32 diff1;
    s32 diff2;

    if (gPlayers[D_801081F0_2F7120_name_46].flags & 1) {
        if (work->time == D_80108228_2F7158_name_46) {
            func_80029E80_2AA80(*gPlayers[D_801081F0_2F7120_name_46].player_obj->omObj1->model, 1, 0);
            func_80029E80_2AA80(*D_80108260_2F7190_name_46->omObj1->model, 1, 0);
            func_80029E80_2AA80(*D_80108260_2F7190_name_46->omObj1->model, 2, 0);
            D_80108238_2F7168_name_46[0] = work->time;
            func_8007975C_7A35C(0x3C8, D_801081F0_2F7120_name_46);
        }
    } else if ((D_8010163C_10223C[gPlayers[D_801081F0_2F7120_name_46].port] & 0x8000) && D_80108238_2F7168_name_46[0] == -1) {
        func_80029E80_2AA80(*gPlayers[D_801081F0_2F7120_name_46].player_obj->omObj1->model, 1, 0);
        func_80029E80_2AA80(*D_80108260_2F7190_name_46->omObj1->model, 1, 0);
        func_80029E80_2AA80(*D_80108260_2F7190_name_46->omObj1->model, 2, 0);
        D_80108238_2F7168_name_46[0] = work->time;
        func_8007975C_7A35C(0x3C8, D_801081F0_2F7120_name_46);
    }
    if (gPlayers[D_801081F4_2F7124_name_46].flags & 1) {
        if (work->time == D_8010822C_2F715C_name_46) {
            func_80029E80_2AA80(*gPlayers[D_801081F4_2F7124_name_46].player_obj->omObj1->model, 1, 0);
            func_80029E80_2AA80(*D_80108264_2F7194_name_46->omObj1->model, 1, 0);
            func_80029E80_2AA80(*D_80108264_2F7194_name_46->omObj1->model, 2, 0);
            D_80108238_2F7168_name_46[1] = work->time;
            func_8007975C_7A35C(0x3C8, D_801081F4_2F7124_name_46);
        }
    } else if ((D_8010163C_10223C[gPlayers[D_801081F4_2F7124_name_46].port] & 0x8000) && D_80108238_2F7168_name_46[1] == -1) {
        func_80029E80_2AA80(*gPlayers[D_801081F4_2F7124_name_46].player_obj->omObj1->model, 1, 0);
        func_80029E80_2AA80(*D_80108264_2F7194_name_46->omObj1->model, 1, 0);
        func_80029E80_2AA80(*D_80108264_2F7194_name_46->omObj1->model, 2, 0);
        D_80108238_2F7168_name_46[1] = work->time;
        func_8007975C_7A35C(0x3C8, D_801081F4_2F7124_name_46);
    }
    work->time++;
    if (work->time == 900) {
        if (D_80108238_2F7168_name_46[0] == -1) {
            D_80108238_2F7168_name_46[0] = 1000;
        }
        if (D_80108238_2F7168_name_46[1] == -1) {
            D_80108238_2F7168_name_46[1] = 1000;
        }
    }
    if (D_80108238_2F7168_name_46[0] != -1 && D_80108238_2F7168_name_46[1] != -1) {
        diff1 = abs(D_80108298_2F71C8_name_46 * 30 - D_80108238_2F7168_name_46[0]);
        diff2 = abs(D_80108298_2F71C8_name_46 * 30 - D_80108238_2F7168_name_46[1]);
        if (diff1 < diff2) {
            D_80108230_2F7160_name_46 = 2;
        }
        if (diff2 < diff1) {
            D_80108230_2F7160_name_46 = 3;
        }
        if (diff1 == diff2) {
            D_80108230_2F7160_name_46 = 1;
        }
        D_801081D0_2F7100_name_46 = 1;
        func_80079848_7A448(D_80108272_2F71A2_name_46);
        omDelObj(obj);
    }
}

s32 func_80106470_2F53A0_name_46(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
        if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 0 && gPlayers[D_80108210_2F7140_name_46[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 1 && gPlayers[D_80108210_2F7140_name_46[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 2 && gPlayers[D_80108210_2F7140_name_46[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 3 && gPlayers[D_80108210_2F7140_name_46[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

void func_8010675C_2F568C_name_46(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, func_80106D8C_2F5CBC_name_46);
    work = obj->data = func_80027154_27D54(sizeof(CpuKeyWork), 0x7918);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    D_80108248_2F7178_name_46 = 0;
    if (mode == 2) {
        if (gPlayers[D_801081F0_2F7120_name_46].coins >= 20) {
            count = 0;
            for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108210_2F7140_name_46[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                if (leaders[i] != 0 && gPlayers[D_80108210_2F7140_name_46[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108208_2F7138_name_46 - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[D_80108210_2F7140_name_46[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = func_80106470_2F53A0_name_46();
            }
        } else {
            work->target = func_80106470_2F53A0_name_46();
        }
    }
    if (mode == 3) {
        i = func_80059FD0_5ABD0(D_801081F0_2F7120_name_46) * 8;
        i += func_80059FD0_5ABD0(D_801081F4_2F7124_name_46) * 2;
        ownStars = gPlayers[D_801081F0_2F7120_name_46].stars;
        count = ownStars;
        otherStars = gPlayers[D_801081F4_2F7124_name_46].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * D_80108234_2F7164_name_46 / 100;
        if (work->target < D_80108220_2F7150_name_46) {
            work->target = D_80108220_2F7150_name_46;
        }
    }
}

void func_80106D8C_2F5CBC_name_46(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    D_80108248_2F7178_name_46 = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
    case 0:
        if (work->timer >= 30) {
            D_80108248_2F7178_name_46 = 0x1000;
            omDelObj(obj);
        }
        break;
    case 1:
        if (work->timer >= 30) {
            D_80108248_2F7178_name_46 = 0x8000;
            omDelObj(obj);
        }
        break;
    case 2:
        if (work->cursor == work->target) {
            D_80108248_2F7178_name_46 = 0x8000;
            omDelObj(obj);
        } else if (work->cursor < work->target) {
            D_80108248_2F7178_name_46 = 0x400;
            work->cursor++;
            work->timer = 0;
        } else if (work->cursor > work->target) {
            D_80108248_2F7178_name_46 = 0x800;
            work->cursor--;
            work->timer = 0;
        }
        break;
    case 3:
        work->cursor = D_801081D4_2F7104_name_46;
        if (work->cursor == work->target) {
            D_80108248_2F7178_name_46 = 0x8000;
            omDelObj(obj);
        } else if (work->cursor - work->target >= 10) {
            D_80108248_2F7178_name_46 = 0x200;
            work->timer = 0;
        } else if (work->cursor - work->target <= -10) {
            D_80108248_2F7178_name_46 = 0x100;
            work->timer = 0;
        } else if (work->cursor - work->target < 10) {
            D_80108248_2F7178_name_46 = 0x800;
            work->timer = 0;
        } else if (work->cursor - work->target > -10) {
            D_80108248_2F7178_name_46 = 0x400;
            work->timer = 0;
        }
        break;
    }
}

s32 func_80106F2C_2F5E5C_name_46(void) {
    return D_80108248_2F7178_name_46;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80106F38_2F5E68_name_46);

void func_801070C8_2F5FF8_name_46(void) {
    void *data;

    data = DataRead(0x3A);
    D_8010827C_2F71AC_name_46 = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x38);
    D_8010828C_2F71BC_name_46 = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x3C);
    D_8010828A_2F71BA_name_46 = SprAnimRead(data);
    DataClose(data);
    D_80108288_2F71B8_name_46 = 0;
}

s16 func_80107158_2F6088_name_46(s16 x, s16 y) {
    s32 offsetX[5] = { -36, -16, 4, 8, 22 };
    s32 offsetY[5] = { 0, 0, 0, 4, 4 };
    s32 anims[5] = { D_8010827C_2F71AC_name_46, D_8010827C_2F71AC_name_46, D_8010828A_2F71BA_name_46, D_8010828C_2F71BC_name_46, D_8010828C_2F71BC_name_46 };
    s16 group;
    s16 i;

    group = D_8010827E_2F71AE_name_46[D_80108288_2F71B8_name_46] = SprCreate(6, 5);
    func_800824F4_830F4(group, 1, 0);
    func_800824F4_830F4(group, 2, 0);
    func_800824F4_830F4(group, 3, 0);
    func_800824F4_830F4(group, 4, 0);
    func_800824F4_830F4(group, 5, 0);
    SprAnimSet(group, 0, D_8010827C_2F71AC_name_46, 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, 0x8000);
    SprPosSet(group, 0, x, y);
    for (i = 1; i < 6; i++) {
        SprAnimSet(group, i, anims[i - 1], 0);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, 0x8000);
        SprPosSet(group, i, offsetX[i - 1], offsetY[i - 1]);
    }
    D_80108288_2F71B8_name_46++;
    return group;
}

void func_801073EC_2F631C_name_46(s16 group) {
    s16 i;

    for (i = 0; i < 6; i++) {
        SprAttrSet(group, i, 0x8000);
    }
}

void func_80107448_2F6378_name_46(s16 group, f32 time) {
    s32 value;

    value = time * 100.0f;
    SprAttrReset(group, 5, 0x8000);
    func_800822A8_82EA8(group, 5, value % 10, 0);
    func_8008225C_82E5C(group, 5, 1);
    value /= 10;
    SprAttrReset(group, 4, 0x8000);
    func_800822A8_82EA8(group, 4, value % 10, 0);
    func_8008225C_82E5C(group, 4, 1);
    SprAttrReset(group, 3, 0x8000);
    func_800822A8_82EA8(group, 3, 7, 0);
    func_8008225C_82E5C(group, 3, 1);
    value /= 10;
    SprAttrReset(group, 2, 0x8000);
    func_800822A8_82EA8(group, 2, value % 10, 0);
    func_8008225C_82E5C(group, 2, 1);
    value /= 10;
    if (value != 0) {
        SprAttrReset(group, 1, 0x8000);
        func_800822A8_82EA8(group, 1, value, 0);
        func_8008225C_82E5C(group, 1, 1);
    } else {
        SprAttrSet(group, 1, 0x8000);
    }
}

void func_80107644_2F6574_name_46(s16 group, f32 scale) {
    s16 i;

    for (i = 0; i < 6; i++) {
        SprScaleSet(group, i, scale, scale);
    }
}

void func_801076B4_2F65E4_name_46(void) {
    f32 speed;
    f32 scale;
    s32 time;
    s32 index;

    scale = 1.0f;
    index = 0;
    if (D_80108230_2F7160_name_46 == 2) {
        index = 0;
    }
    if (D_80108230_2F7160_name_46 == 3) {
        index = 1;
    }
    if (D_80108230_2F7160_name_46 == 1) {
        omDelPrcObj(NULL);
    }
    speed = -0.05f;
    time = 0;
    do {
        scale += speed;
        if ((speed < 0.0f & scale < 0.8f) || (speed > 0.0f & scale > 1.2f)) {
            speed = -speed;
        }
        time++;
        func_80107644_2F6574_name_46(D_80108268_2F7198_name_46[index], scale);
        HuPrcVSleep();
    } while (((time >= 30) & (scale == 1.0f)) == 0);
    omDelPrcObj(NULL);
}

void func_80107850_2F6780_name_46(void) {
    omObjData *obj;
    WinnerWork *work;
    s32 index;

    index = 0;
    if (D_80108230_2F7160_name_46 == 2) {
        index = 1;
    }
    if (D_80108230_2F7160_name_46 == 3) {
        index = 0;
    }
    if (D_80108230_2F7160_name_46 != 1) {
        obj = omAddObj(16, 0, 0, -1, func_80107978_2F68A8_name_46);
        work = obj->data = func_80027154_27D54(sizeof(WinnerWork), 0x7918);
        work->modelScale = 0.0f;
        work->effectScale = 0.0f;
        work->time = 0;
        work->index = index;
        work->objScale = 1.0f;
        HmfModelObjAttrSet(*D_80108250_2F7180_name_46[work->index]->omObj1->model, 0x20000, 0x20000);
        func_80029A8C_2A68C(*D_80108250_2F7180_name_46[work->index]->omObj1->model);
        func_8002A00C_2AC0C(*D_80108250_2F7180_name_46[work->index]->omObj1->model);
        D_800CA02C_CAC2C = 0.0f;
    }
}

void func_80107978_2F68A8_name_46(omObjData *obj) {
    WinnerWork *work = obj->data;

    work->objScale += 0.01f;
    if (work->objScale < 1.3f) {
        D_80108250_2F7180_name_46[work->index]->scale.x = work->objScale;
        D_80108250_2F7180_name_46[work->index]->scale.y = work->objScale;
        D_80108250_2F7180_name_46[work->index]->scale.z = work->objScale;
        return;
    }
    if (work->modelScale == 0.0f) {
        func_800298A4_2A4A4(D_8010824C_2F717C_name_46, 4, 0);
        func_80029714_2A314(D_8010824C_2F717C_name_46, D_80108250_2F7180_name_46[work->index]->coords.x, D_80108250_2F7180_name_46[work->index]->coords.y + 250.0f, D_80108250_2F7180_name_46[work->index]->coords.z);
        func_800297E8_2A3E8(D_8010824C_2F717C_name_46, 5.0f, 5.0f, 5.0f);
        func_80029E80_2AA80(D_8010824C_2F717C_name_46, 1, 0);
        func_80029FE4_2ABE4(D_8010824C_2F717C_name_46, 2.5f);
        func_80079D10_7A910(D_800F8C58_F9858[1], 20, 0, 20);
        func_800794A8_7A0A8(45);
        func_8007959C_7A19C(0x3C7);
        D_80108270_2F71A0_name_46 = func_8007959C_7A19C(0x4B5);
    }
    func_8002AC10_2B810(*D_80108250_2F7180_name_46[work->index]->omObj1->model, work->modelScale, work->effectScale, 2);
    D_800CA02C_CAC2C += 20.0f;
    if (work->modelScale < 1.0f) {
        work->modelScale += 0.02f;
    }
    func_800297E8_2A3E8(*D_80108250_2F7180_name_46[work->index]->omObj1->model, work->effectScale, work->effectScale, work->effectScale);
    work->effectScale += 0.4f;
    work->time++;
    if (work->time == 2) {
        D_801081D0_2F7100_name_46 = 1;
    }
    if (work->effectScale >= 16.0f) {
        func_800442DC_44EDC(D_80108250_2F7180_name_46[work->index]);
        omDelObj(obj);
    }
}

void func_80107C44_2F6B74_name_46(s32 index) {
    f32 speeds[2] = { 2.5f, -2.5f };
    f32 accels[2] = { 1.0f, -1.0f };
    omObjData *obj;
    BobWork *work;

    obj = omAddObj(16, 0, 0, -1, func_80107D00_2F6C30_name_46);
    work = obj->data = func_80027154_27D54(sizeof(BobWork), 0x7918);
    work->speed = speeds[index];
    work->accel = accels[index];
    work->index = index;
}

void func_80107D00_2F6C30_name_46(omObjData *obj) {
    BobWork *work = obj->data;

    D_80108250_2F7180_name_46[work->index]->coords.y += work->speed;
    work->speed += work->accel * 0.1f;
    if (work->speed >= 1.0) {
        work->speed = 1.0f;
        work->accel = -work->accel;
    }
    if (work->speed <= -1.0) {
        work->speed = -1.0f;
        work->accel = -work->accel;
    }
}
