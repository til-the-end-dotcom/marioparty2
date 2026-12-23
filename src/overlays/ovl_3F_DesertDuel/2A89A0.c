#include "common.h"
#include "game/board.h"
#include "game/duel.h"

/* tumbleweed that rolls through the scene */
typedef struct TumbleWork {
    /* 0x00 */ s32 active;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 startX;
    /* 0x0C */ f32 endX;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 count;
} TumbleWork;

typedef struct WinnerWork {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 time;
} WinnerWork;

/* waits for the A button of the two duelists */
typedef struct DrawWork {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 delay[2];
} DrawWork;

/* hat that flies away from the loser */
typedef struct HatWork {
    /* 0x00 */ s32 falling;
    /* 0x04 */ f32 speedX;
    /* 0x08 */ f32 speedY;
    /* 0x0C */ s32 player;
    /* 0x10 */ s16 bounces;
} HatWork;

extern s32 D_80108C98_2AEE38_DesertDuel;
extern s32 D_80108C4C_2AEDEC_DesertDuel;
extern omObjData *D_80108CE0_2AEE80_DesertDuel;
extern s32 D_80108C9C_2AEE3C_DesertDuel;
extern Object *D_80108CA8_2AEE48_DesertDuel;
extern BoardStatus D_80101510_102110[];
extern s32 D_80108C38_2AEDD8_DesertDuel[];
extern s32 D_80108C48_2AEDE8_DesertDuel;
extern s32 D_80108C50_2AEDF0_DesertDuel;
extern s32 D_80108C18_2AEDB8_DesertDuel;
extern s32 D_80108C1C_2AEDBC_DesertDuel;
extern s32 D_80108C20_2AEDC0_DesertDuel[];
extern s32 D_80108C34_2AEDD4_DesertDuel;
extern s32 D_80108C58_2AEDF8_DesertDuel;
extern s32 D_80108C78_2AEE18_DesertDuel;
extern omObjData *D_80108CD4_2AEE74_DesertDuel;
extern u16 D_800F6098_F6C98[];
extern u8 D_80108C14_2AEDB4_DesertDuel;
extern s32 D_80108C10_2AEDB0_DesertDuel;
extern s32 D_80108C30_2AEDD0_DesertDuel;
extern s32 D_80108C5C_2AEDFC_DesertDuel[2];
extern s32 D_80108C64_2AEE04_DesertDuel;
extern s32 D_80108C68_2AEE08_DesertDuel;
extern s32 D_80108C6C_2AEE0C_DesertDuel;
extern s32 D_80108C70_2AEE10_DesertDuel;
extern s32 D_80108C74_2AEE14_DesertDuel;
extern s32 D_80108C7C_2AEE1C_DesertDuel;
extern s32 D_80108C80_2AEE20_DesertDuel[];
extern s16 D_80108C88_2AEE28_DesertDuel[];
extern s32 D_80108C8C_2AEE2C_DesertDuel;
extern s32 D_80108C90_2AEE30_DesertDuel;
extern s32 D_80108C94_2AEE34_DesertDuel;
extern s16 D_80108CA0_2AEE40_DesertDuel;
extern s16 D_80108CA2_2AEE42_DesertDuel;
extern Object *D_80108CA4_2AEE44_DesertDuel;
extern s32 D_80108CD8_2AEE78_DesertDuel;
extern PanelMove D_80108730_2AE8D0_DesertDuel[];
extern s32 D_80108940_2AEAE0_DesertDuel;
extern s32 D_80108944_2AEAE4_DesertDuel;
extern Vec D_80108954_2AEAF4_DesertDuel;
extern Vec D_80108984_2AEB24_DesertDuel[];
extern u16 D_800F8FE0_F9BE0;
extern u16 D_800FC87A_FD47A;
extern u16 D_800FA606_FB206;
extern u16 D_800F9D24_FA924[];
extern u8 D_800F851A_F911A;
extern Vec2f D_800FC990_FD590;
extern Vec2f D_800FD854_FE454;
extern s16 D_800FA604_FB204;
extern GAMEMES D_800F9570_FA170[];
extern s8 D_80102708_103308;
extern u8 D_01164160[];
extern s16 D_80108C54_2AEDF4_DesertDuel;

s32 func_80059FD0_5ABD0(s32);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80102D48_2A8EE8_DesertDuel(void);
void func_80104CE4_2AAE84_DesertDuel(omObjData *obj);
void func_80107350_2AD4F0_DesertDuel(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_801043E4_2AA584_DesertDuel(omObjData *obj);
void func_801071C8_2AD368_DesertDuel(omObjData *obj);
void func_80104EF8_2AB098_DesertDuel(omObjData *obj);
void func_80104DF4_2AAF94_DesertDuel(omObjData *obj);
void func_80106988_2ACB28_DesertDuel(s32, s32);
void func_801073A8_2AD548_DesertDuel(omObjData *obj);
void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2);
void func_80107EE4_2AE084_DesertDuel(s32 cursor, s32 target, s32 mode);
void func_80106328_2AC4C8_DesertDuel(omObjData *obj);
void func_80106C94_2ACE34_DesertDuel(omObjData *obj);
void func_80105DB8_2ABF58_DesertDuel(void);
void func_801073FC_2AD59C_DesertDuel(void);
void func_80105AAC_2ABC4C_DesertDuel(void);
void func_80107018_2AD1B8_DesertDuel(void);
void func_80107128_2AD2C8_DesertDuel(void);
s32 func_80107940_2ADAE0_DesertDuel(void);
s32 func_80108720_2AE8C0_DesertDuel(void);
s32 func_800A5610_A6210(char *);
void func_80057730_58330(s32, s32);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
void func_801029C0_2A8B60_DesertDuel(void);
void func_80102D1C_2A8EBC_DesertDuel(void);
void func_801047AC_2AA94C_DesertDuel(omObjData *obj);
void func_80104D28_2AAEC8_DesertDuel(void);
void func_80108580_2AE720_DesertDuel(omObjData *obj);

s32 func_8005A7E8_5B3E8(Object *obj, Vec *target, f32 speed);
void func_801047AC_2AA94C_DesertDuel(omObjData *obj);
void func_800600F8_60CF8(s32, s16, s16);
s32 BoardSpaceGet(s32 arg0, s32 arg1);
Name81Alloc *func_8005A718_5B318(Object *obj, f32 speed, s16 arg2, Vec *pos);
s32 func_8005A778_5B378(Name81Alloc *move);
void func_800695D8_6A1D8(s16 arg0, s16 arg1);
omObjData *func_800446B4_452B4(Object *obj, Vec *pos, s32 time);
void func_8005ACD0_5B8D0(GW_PLAYER *player, s16 arg1);
s32 func_80059120_59D20(Object* arg0, f32 arg1, f32 arg2);
s32 func_80059158_59D58(Object*);
void func_8005AC6C_5B86C(Object *obj, s32 file);
void func_80108580_2AE720_DesertDuel(omObjData *obj);
void func_8005FE10_60A10(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_800601A0_60DA0(s32 playerNo, s32 arg1);
void func_80102C3C_2A8DDC_DesertDuel(omObjData *obj);

void func_80102800_2A89A0_DesertDuel(void) {
    omInitObjMan(30, 10);
    func_80079128_79D28();
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_800581A0_58DA0();
    func_801029C0_2A8B60_DesertDuel();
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
    omAddPrcObj(func_80102D1C_2A8EBC_DesertDuel, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, func_80102C3C_2A8DDC_DesertDuel);
    D_80108C54_2AEDF4_DesertDuel = 0;
    func_80104D28_2AAEC8_DesertDuel();
    D_80108CD8_2AEE78_DesertDuel = 0;
    func_8007273C_7333C((const s16 *)"\x82\x60\x82\x61\x82\x62\x81\x49", 1);
    func_8007273C_7333C((const s16 *)"\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58", 1);
}

void func_801029C0_2A8B60_DesertDuel(void) {
    s32 mask;
    s32 i;

    D_800F8FE0_F9BE0 = 0;
    D_800FC87A_FD47A = 0;
    D_800FA606_FB206 = 0;
    D_80108C14_2AEDB4_DesertDuel = GwSystem.current_player_index;
    D_80108C1C_2AEDBC_DesertDuel = -1;
    D_80108C30_2AEDD0_DesertDuel = 0;
    for (i = 0; i < 2; i++) {
        D_80108C5C_2AEDFC_DesertDuel[i] = 0;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        D_80108C38_2AEDD8_DesertDuel[i] = 0;
    }
    D_80108C7C_2AEE1C_DesertDuel = 0;
    D_80108C9C_2AEE3C_DesertDuel = 0;
    if (_CheckFlag(23) == 0) {
        D_80108C9C_2AEE3C_DesertDuel = 1;
    }
    mask = D_800F8CE4_F98E4.unk_38;
    if (_CheckFlag(25)) {
        if (D_800F9D24_FA924[0] & 0x8000) {
            mask = 1;
            D_80108C9C_2AEE3C_DesertDuel = 0;
        }
        if (D_800F9D24_FA924[0] & 0x4000) {
            mask = 1;
            D_80108C9C_2AEE3C_DesertDuel = 1;
        }
    }
    D_80108C18_2AEDB8_DesertDuel = 0;
    for (i = 0; mask != 0; i++) {
        mask >>= 1;
        if (mask == 0) {
            break;
        }
        D_80108C18_2AEDB8_DesertDuel++;
    }
    D_80108C48_2AEDE8_DesertDuel = 1;
    D_80108C38_2AEDD8_DesertDuel[i] = 1;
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
            D_80108C48_2AEDE8_DesertDuel++;
            D_80108C38_2AEDD8_DesertDuel[i] = 1;
        }
    }
    if (D_80108C48_2AEDE8_DesertDuel == 2) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (D_80108C38_2AEDD8_DesertDuel[i] == 1 && i != D_80108C18_2AEDB8_DesertDuel) {
                D_80108C1C_2AEDBC_DesertDuel = i;
                break;
            }
        }
    }
    D_80108C90_2AEE30_DesertDuel = GwSystem.current_turn;
}

void func_80102C3C_2A8DDC_DesertDuel(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_80102C90_2A8E30_DesertDuel(void) {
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

void func_80102D1C_2A8EBC_DesertDuel(void) {
    func_80102D48_2A8EE8_DesertDuel();
    while (TRUE) {
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", D_80108A14_2AEBB4_DesertDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3F_DesertDuel/2A89A0", func_80102D48_2A8EE8_DesertDuel);

void func_80104354_2AA4F4_DesertDuel(void) {
    omObjData *obj;
    ShrinkWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_801043E4_2AA584_DesertDuel);
    work = obj->data = func_80027154_27D54(sizeof(ShrinkWork), 0x7918);
    work->scaleSpeed = -0.06666667f;
    work->rotSpeed = -3.0f;
    work->unk_10 = 0;
    work->unk_0C = 1.0f;
    work->time = 15;
}

void func_801043E4_2AA584_DesertDuel(omObjData *obj) {
    ShrinkWork *work = obj->data;

    D_80108CA8_2AEE48_DesertDuel->scale.x += work->scaleSpeed;
    D_80108CA8_2AEE48_DesertDuel->scale.y += work->scaleSpeed;
    D_80108CA8_2AEE48_DesertDuel->scale.z += work->scaleSpeed;
    D_80108CA8_2AEE48_DesertDuel->omObj1->rot.x += work->rotSpeed;
    if (--work->time == 0) {
        func_800442DC_44EDC(D_80108CA8_2AEE48_DesertDuel);
        omDelObj(obj);
    }
}

void func_80104474_2AA614_DesertDuel(s32 index) {
    omObjData *obj;
    PanelWork *work;
    BoardStatus *status;
    s32 others;
    s32 slot;
    s32 i;

    D_80108C50_2AEDF0_DesertDuel = 0;
    obj = omAddObj(0x12, 0, 0, -1, func_801047AC_2AA94C_DesertDuel);
    work = obj->data = func_80027154_27D54(sizeof(PanelWork), 0x7918);
    work->index = index;
    others = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108C38_2AEDD8_DesertDuel[i] != 0) {
            status = &D_80101510_102110[i];
            if (i == D_80108C18_2AEDB8_DesertDuel) {
                slot = 3;
            } else if (i == D_80108C1C_2AEDBC_DesertDuel) {
                slot = 2;
            } else {
                slot = others;
                D_80108C20_2AEDC0_DesertDuel[slot] = i;
                others = slot + 1;
            }
            if (D_80108730_2AE8D0_DesertDuel[index].pos[slot][0] != -1) {
                status->xPos = D_80108730_2AE8D0_DesertDuel[index].pos[slot][0];
            }
            if (D_80108730_2AE8D0_DesertDuel[index].pos[slot][1] != -1) {
                status->yPos = D_80108730_2AE8D0_DesertDuel[index].pos[slot][1];
            }
            func_800600F8_60CF8(i, status->xPos, status->yPos);
            status->unk_0C = D_80108730_2AE8D0_DesertDuel[index].time - 1;
            if (D_80108730_2AE8D0_DesertDuel[index].pos[slot][2] != -1) {
                status->unk_18 = D_80108730_2AE8D0_DesertDuel[index].pos[slot][2];
            }
            if (D_80108730_2AE8D0_DesertDuel[index].pos[slot][3] != -1) {
                status->unk_1C = D_80108730_2AE8D0_DesertDuel[index].pos[slot][3];
            }
            status->unk_20 = status->unk_28 = 2.0f * (status->unk_18 - status->xPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
            status->unk_24 = status->unk_2C = 2.0f * (status->unk_1C - status->yPos) / ((status->unk_0C + 1) * (status->unk_0C + 1));
        }
    }
    if (D_80108CD8_2AEE78_DesertDuel == 6) {
        status = &D_80101510_102110[D_80108C18_2AEDB8_DesertDuel];
        D_800FD854_FE454.x = D_800FC990_FD590.x = status->unk_28;
        D_800FD854_FE454.y = D_800FC990_FD590.y = status->unk_2C;
        D_800FA604_FB204 = D_80108730_2AE8D0_DesertDuel[index].time - 1;
    }
}

void func_801047AC_2AA94C_DesertDuel(omObjData *obj) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (D_80108C38_2AEDD8_DesertDuel[i] != 0) {
            BoardStatus *status = &D_80101510_102110[i];

            if (status->unk_0C == 0) {
                status->xPos = status->unk_18;
                status->yPos = status->unk_1C;
                count++;
            }
        }
    }
    if (count == D_80108C48_2AEDE8_DesertDuel) {
        D_80108C50_2AEDF0_DesertDuel = 1;
        omDelObj(obj);
    }
}

s16 func_80104844_2AA9E4_DesertDuel(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 arg5, s32 arg6) {
    s16 win;

    win = func_800888A8_894A8(x, y, w, h, arg4, arg5);
    func_80089284_89E84(win, 0x40, 0x40);
    func_80089A48_8A648(win, 0);
    func_8008D88C_8E48C(win);
    func_80089B2C_8A72C(win, arg6);
    if (D_80108C1C_2AEDBC_DesertDuel != -1) {
        func_8008D59C_8E19C(win, (1 << gPlayers[D_80108C18_2AEDB8_DesertDuel].port) | (1 << gPlayers[D_80108C1C_2AEDBC_DesertDuel].port));
    } else {
        func_8008D59C_8E19C(win, 1 << gPlayers[D_80108C18_2AEDB8_DesertDuel].port);
    }
    return win;
}

void func_801049AC_2AAB4C_DesertDuel(void) {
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
    win = func_80104844_2AA9E4_DesertDuel(70, 178, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x212, -1, -1);
    cursor = 0;
    count = D_80108C48_2AEDE8_DesertDuel - 1;
    if (D_80108C48_2AEDE8_DesertDuel == 4) {
        src = threeRows;
    } else {
        src = twoRows;
    }
    for (i = 0; i < D_80108C48_2AEDE8_DesertDuel; i++) {
        rows[i] = *src++;
    }
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(66), 1, 1);
    espPosSet(sprite, 184, rows[cursor]);
    espDispOn(sprite);
    if (gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) {
        func_80107EE4_2AE084_DesertDuel(cursor, 0, 2);
    }
    while (1) {
        keys = func_80107940_2ADAE0_DesertDuel();
        if (gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) {
            keys = func_80108720_2AE8C0_DesertDuel();
        }
        if ((keys & 0x8000) && BoardSpaceGet(D_80108C20_2AEDC0_DesertDuel[cursor], 1)) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            D_80108C50_2AEDF0_DesertDuel = 1;
            D_80108C1C_2AEDBC_DesertDuel = D_80108C20_2AEDC0_DesertDuel[cursor];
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

void func_80104C9C_2AAE3C_DesertDuel(void) {
    D_80108C4C_2AEDEC_DesertDuel = 210;
    D_80108CE0_2AEE80_DesertDuel = omAddObj(0x10, 0, 0, -1, func_80104CE4_2AAE84_DesertDuel);
}

void func_80104CE4_2AAE84_DesertDuel(omObjData *obj) {
    if (--D_80108C4C_2AEDEC_DesertDuel == 0) {
        func_80104DF4_2AAF94_DesertDuel(D_80108CD4_2AEE74_DesertDuel);
        D_80108C4C_2AEDEC_DesertDuel = 210;
    }
}

void func_80104D28_2AAEC8_DesertDuel(void) {
    omObjData *obj;
    TumbleWork *work;

    obj = omAddObj(0x10, 3, 3, -1, func_80104EF8_2AB098_DesertDuel);
    obj->model[0] = func_80018A98_19698(0xA019E, 0x699);
    obj->model[1] = func_80018A98_19698(0xD, 0x299);
    work = obj->data = func_80027154_27D54(sizeof(TumbleWork), 0x7918);
    obj->trans.x = 600.0f;
    obj->trans.y = 45.0f;
    obj->trans.z = 1500.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    work->active = 0;
    work->count = 0;
    D_80108CD4_2AEE74_DesertDuel = obj;
}

void func_80104DF4_2AAF94_DesertDuel(omObjData *obj) {
    TumbleWork *work = obj->data;

    work->active = 1;
    work->angle = 0.0f;
    work->count &= 0xFF;
    if (work->count == 0 || (rand8() & 1)) {
        work->startX = 140.0f;
        work->endX = -300.0f;
        work->speed = -13.0f;
    } else {
        work->startX = -140.0f;
        work->endX = 300.0f;
        work->speed = 13.0f;
    }
    obj->trans.x = work->startX * 5.0f;
    obj->trans.y = 45.0f;
    obj->trans.z = 1350.0f;
    work->count++;
}

void func_80104EF8_2AB098_DesertDuel(omObjData *obj) {
    TumbleWork *work = obj->data;

    if (work->active != 0) {
        obj->trans.x += work->speed;
        obj->trans.y = 36.0f;
        obj->trans.z = 850.0f;
        work->angle -= work->speed;
        if (work->angle < 0.0f) {
            work->angle += 360.0f;
        }
        omSetRot(obj, 0.0f, 0.0f, work->angle);
        omSetSca(obj, 0.8f, 0.8f, 0.8f);
        func_80029714_2A314(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        if ((work->speed < 0.0f && obj->trans.x < work->endX) || (work->speed > 0.0f && obj->trans.x > work->endX)) {
            work->active = 0;
        }
    }
}

void func_80105054_2AB1F4_DesertDuel(void) {
    char text[512];
    char header[32];
    s16 size[2];
    s32 minBets[6] = { 1, 5, 10, 20, 30, 50 };
    s32 turnLimits[4] = { 11, 21, 36, 46 };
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

    turn = D_80108C90_2AEE30_DesertDuel;
    kind = 0;
    while (turn >= turnLimits[kind]) {
        kind++;
        if (kind == 4) {
            break;
        }
    }
    ownCoins = BoardPlayerGet(D_80108C18_2AEDB8_DesertDuel)->coins;
    otherCoins = BoardPlayerGet(D_80108C1C_2AEDBC_DesertDuel)->coins;
    D_80108C94_2AEE34_DesertDuel = ownCoins;
    if (ownCoins > otherCoins) {
        D_80108C94_2AEE34_DesertDuel = otherCoins;
    }
    kind++;
    while (D_80108C94_2AEE34_DesertDuel < minBets[kind]) {
        kind--;
        if (kind == 0) {
            break;
        }
    }
    D_80108C34_2AEDD4_DesertDuel = D_80108C8C_2AEE2C_DesertDuel = minBets[kind];
    x = 47;
    y = 46;
    bet = D_80108C34_2AEDD4_DesertDuel;
    sprintf(header, "", bet);
    func_8008D974_8E574((u32)header, 0);
    func_8008DACC_8E6CC(1, size, 0x213);
    win = func_80104844_2AA9E4_DesertDuel(24, 72, size[0], size[1], 0, 0, 200);
    func_80089308_89F08(win, (u32)header, 0);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x213, -1, -1);
    HuPrcVSleep();
    func_80089284_89E84(win, 0x10004, 0x10004);
    BET_DRAW(win, bet);
    func_80057730_58330(win, D_80108C18_2AEDB8_DesertDuel);
    func_8005DCC8_5E8C8(D_80108C18_2AEDB8_DesertDuel, -D_80108C34_2AEDD4_DesertDuel);
    func_8005DCC8_5E8C8(D_80108C1C_2AEDBC_DesertDuel, -D_80108C34_2AEDD4_DesertDuel);
    func_80089284_89E84(win, 0x10004, 0x10004);
    if (gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) {
        func_80107EE4_2AE084_DesertDuel(D_80108C34_2AEDD4_DesertDuel, D_80108C94_2AEE34_DesertDuel, 3);
    }
    while (1) {
        D_80108C34_2AEDD4_DesertDuel = bet;
        keys = D_800F6098_F6C98[gPlayers[D_80108C18_2AEDB8_DesertDuel].port];
        if (gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) {
            keys = func_80108720_2AE8C0_DesertDuel();
        }
        if (keys & 0x8000) {
            func_8007959C_7A19C(2);
            D_800F851A_F911A = 0;
            func_8008CCA8_8D8A8(win);
            D_80108C50_2AEDF0_DesertDuel = 1;
            omDelPrcObj(NULL);
        } else if (keys & 0x800) {
            if (gPlayers[D_80108C18_2AEDB8_DesertDuel].coins > 0 && gPlayers[D_80108C1C_2AEDBC_DesertDuel].coins > 0) {
                bet++;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108C18_2AEDB8_DesertDuel, -1);
                func_8005DCC8_5E8C8(D_80108C1C_2AEDBC_DesertDuel, -1);
            }
        } else if (keys & 0x400) {
            if (bet > D_80108C8C_2AEE2C_DesertDuel) {
                bet--;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108C18_2AEDB8_DesertDuel, 1);
                func_8005DCC8_5E8C8(D_80108C1C_2AEDBC_DesertDuel, 1);
            }
        } else if (keys & 0x200) {
            if (bet - 10 >= D_80108C8C_2AEE2C_DesertDuel) {
                bet -= 10;
                func_8007959C_7A19C(892);
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108C18_2AEDB8_DesertDuel, 10);
                func_8005DCC8_5E8C8(D_80108C1C_2AEDBC_DesertDuel, 10);
            }
        } else if (keys & 0x100) {
            if (gPlayers[D_80108C18_2AEDB8_DesertDuel].coins >= 10 && gPlayers[D_80108C1C_2AEDBC_DesertDuel].coins >= 10) {
                bet += 10;
                if (bet >= 1000) {
                    bet = 999;
                } else {
                    func_8007959C_7A19C(891);
                }
                BET_DRAW(win, bet);
                func_8005DCC8_5E8C8(D_80108C18_2AEDB8_DesertDuel, -10);
                func_8005DCC8_5E8C8(D_80108C1C_2AEDBC_DesertDuel, -10);
            }
        }
        HuPrcVSleep();
    }
}

void func_801058C8_2ABA68_DesertDuel(void) {
    s16 size[2];
    s16 win;
    s32 pressed;

    func_8008DACC_8E6CC(1, size, 0x219);
    win = func_80104844_2AA9E4_DesertDuel(100, 40, size[0], size[1], 0, 0, 200);
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, 0x219, -1, -1);
    func_80057A78_58678(win, D_80108C18_2AEDB8_DesertDuel, D_80108C1C_2AEDBC_DesertDuel);
    D_800F851A_F911A = 1;
    if ((gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) && (gPlayers[D_80108C1C_2AEDBC_DesertDuel].flags & 1)) {
        func_80107EE4_2AE084_DesertDuel(0, 0, 0);
    }
    while (1) {
        if ((gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) && (gPlayers[D_80108C1C_2AEDBC_DesertDuel].flags & 1)) {
            pressed = func_80108720_2AE8C0_DesertDuel() & 0x1000;
        } else {
            pressed = func_80107940_2ADAE0_DesertDuel() & 0x1000;
        }
        if (pressed != 0) {
            func_8007959C_7A19C(2);
            D_80108C50_2AEDF0_DesertDuel = 1;
            func_8008CCA8_8D8A8(win);
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
}

void func_80105AAC_2ABC4C_DesertDuel(void) {
    s16 size[2];
    char coins[256];
    char name[256];
    s16 win;

    if (D_80108C74_2AEE14_DesertDuel == 5) {
        sprintf(coins, "%d", D_80108C34_2AEDD4_DesertDuel);
        func_8008D974_8E574((u32)coins, 0);
    }
    if (D_80108C74_2AEE14_DesertDuel == 7) {
        sprintf(coins, "%d", D_80108C34_2AEDD4_DesertDuel);
        sprintf(name, "%c%c", 24, gPlayers[D_80108C30_2AEDD0_DesertDuel].character);
        func_8008D974_8E574((u32)name, 0);
        func_8008D974_8E574((u32)coins, 1);
        func_8008D974_8E574((u32)name, 2);
    }
    func_8008DACC_8E6CC(1, size, D_80108C68_2AEE08_DesertDuel);
    win = func_80104844_2AA9E4_DesertDuel(D_80108C6C_2AEE0C_DesertDuel, D_80108C70_2AEE10_DesertDuel, size[0], size[1], 0, 0, 200);
    if (D_80108C74_2AEE14_DesertDuel == 5) {
        func_80089308_89F08(win, (u32)coins, 0);
    }
    if (D_80108C74_2AEE14_DesertDuel == 7) {
        func_80089308_89F08(win, (u32)name, 0);
        func_80089308_89F08(win, (u32)coins, 1);
        func_80089308_89F08(win, (u32)name, 2);
    }
    func_8008AD44_8B944(win);
    func_800890CC_89CCC(win, D_80108C68_2AEE08_DesertDuel, -1, -1);
    func_80057A78_58678(win, D_80108C18_2AEDB8_DesertDuel, D_80108C1C_2AEDBC_DesertDuel);
    while (1) {
        switch (D_80108C74_2AEE14_DesertDuel) {
        case 0:
            if (D_80108C50_2AEDF0_DesertDuel == 1) {
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 1:
            if (func_80107940_2ADAE0_DesertDuel() & 0x1000) {
                D_80108C50_2AEDF0_DesertDuel = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 2:
            if (func_80107940_2ADAE0_DesertDuel() & 0x8000) {
                D_80108C50_2AEDF0_DesertDuel = 1;
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 3:
            if (func_80107940_2ADAE0_DesertDuel() & 0x8000) {
                func_8008CCA8_8D8A8(win);
                omDelPrcObj(NULL);
            }
            break;
        case 4:
        case 5:
        case 7:
            func_8008CCA8_8D8A8(win);
            D_80108C50_2AEDF0_DesertDuel = 1;
            omDelPrcObj(NULL);
            break;
        case 6:
            func_8008CCA8_8D8A8(win);
            return;
        }
        HuPrcVSleep();
    }
}

void func_80105DB8_2ABF58_DesertDuel(void) {
    Name81Alloc *moves[2];
    s32 done;
    s32 i;

    func_80044530_45130(gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj, 0, 0, 5, 2);
    moves[0] = func_8005A718_5B318(gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj, 5.0f, 1, &D_80108984_2AEB24_DesertDuel[D_80108C10_2AEDB0_DesertDuel]);
    D_80108C10_2AEDB0_DesertDuel++;
    func_80044530_45130(gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj, 0, 0, 5, 2);
    moves[1] = func_8005A718_5B318(gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj, 5.0f, 1, &D_80108984_2AEB24_DesertDuel[D_80108C10_2AEDB0_DesertDuel]);
    D_80108C10_2AEDB0_DesertDuel++;
    while (1) {
        done = 0;
        for (i = 0; i < 2; i++) {
            if (func_8005A778_5B378(moves[i])) {
                done++;
            }
        }
        if (done == 2 || D_80108C58_2AEDF8_DesertDuel != 0) {
            break;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuMemMemoryFreePerm(moves[i]);
    }
    func_80044530_45130(gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj, 2, 0, 5, 2);
    func_80044530_45130(gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj, 2, 0, 5, 2);
    omDelPrcObj(NULL);
}

void func_80106040_2AC1E0_DesertDuel(void) {
    omObjData *obj;
    DrawWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_80106328_2AC4C8_DesertDuel);
    work = obj->data = func_80027154_27D54(sizeof(DrawWork), 0x7918);
    work->time = 0;
    D_80108C50_2AEDF0_DesertDuel = 0;
    D_80108C64_2AEE04_DesertDuel = 0;
    if (gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) {
        switch (gPlayers[D_80108C18_2AEDB8_DesertDuel].cpu_difficulty) {
        case 0:
            work->delay[0] = rand8() % 15 + 16;
            break;
        case 1:
            work->delay[0] = rand8() % 5 + 11;
            break;
        case 2:
            work->delay[0] = rand8() % 8 + 3;
            break;
        case 3:
            work->delay[0] = rand8() % 6 + 2;
            break;
        }
    }
    if (gPlayers[D_80108C1C_2AEDBC_DesertDuel].flags & 1) {
        switch (gPlayers[D_80108C1C_2AEDBC_DesertDuel].cpu_difficulty) {
        case 0:
            work->delay[1] = rand8() % 15 + 16;
            break;
        case 1:
            work->delay[1] = rand8() % 5 + 11;
            break;
        case 2:
            work->delay[1] = rand8() % 8 + 3;
            break;
        case 3:
            work->delay[1] = rand8() % 6 + 2;
            break;
        }
    }
}

void func_80106328_2AC4C8_DesertDuel(omObjData *obj) {
    DrawWork *work = obj->data;
    s32 shots;

    shots = 0;
    if (!(gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) && (D_800F9D24_FA924[gPlayers[D_80108C18_2AEDB8_DesertDuel].port] & 0x8000)) {
        shots++;
        if (D_80108C64_2AEE04_DesertDuel == 0) {
            D_80108C58_2AEDF8_DesertDuel = 2;
        } else {
            D_80108C58_2AEDF8_DesertDuel = 3;
        }
    }
    if (!(gPlayers[D_80108C1C_2AEDBC_DesertDuel].flags & 1) && (D_800F9D24_FA924[gPlayers[D_80108C1C_2AEDBC_DesertDuel].port] & 0x8000)) {
        shots++;
        if (D_80108C64_2AEE04_DesertDuel == 0) {
            D_80108C58_2AEDF8_DesertDuel = 4;
        } else {
            D_80108C58_2AEDF8_DesertDuel = 5;
        }
    }
    if (D_80108C64_2AEE04_DesertDuel != 0) {
        if (gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1) {
            if (--work->delay[0] == 0) {
                shots++;
                D_80108C58_2AEDF8_DesertDuel = 3;
            }
        }
        if (gPlayers[D_80108C1C_2AEDBC_DesertDuel].flags & 1) {
            if (--work->delay[1] == 0) {
                shots++;
                D_80108C58_2AEDF8_DesertDuel = 5;
            }
        }
    }
    if (shots == 2) {
        if (!(rand8() & 1)) {
            if (D_80108C64_2AEE04_DesertDuel == 0) {
                D_80108C58_2AEDF8_DesertDuel = 2;
            } else {
                D_80108C58_2AEDF8_DesertDuel = 3;
            }
        } else {
            if (D_80108C64_2AEE04_DesertDuel == 0) {
                D_80108C58_2AEDF8_DesertDuel = 4;
            } else {
                D_80108C58_2AEDF8_DesertDuel = 5;
            }
        }
    }
    if (shots > 0) {
        if (D_80108C64_2AEE04_DesertDuel == 0) {
            omAddPrcObj(func_801073FC_2AD59C_DesertDuel, 0x12, 0, 0);
        }
        omAddPrcObj(func_80107018_2AD1B8_DesertDuel, 0x12, 0, 0);
        func_80107128_2AD2C8_DesertDuel();
        omDelObj(obj);
    }
    if (D_80108C64_2AEE04_DesertDuel != 0) {
        if (++work->time >= 900) {
            D_80108C58_2AEDF8_DesertDuel = 1;
            D_80108C50_2AEDF0_DesertDuel = 1;
            omDelObj(obj);
        }
    }
}

void func_80106600_2AC7A0_DesertDuel(void) {
    Vec pos[2];
    omObjData *moveA;
    omObjData *moveB;
    s32 i;
    s32 wait;

    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x52", 160, 56, 1.0, 1.0, 1), 25);
    D_80108C10_2AEDB0_DesertDuel = 4;
    func_800B3160_B3D60(&pos[0], -1000.0f, gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj->coords.y, gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj->coords.z);
    func_800B3160_B3D60(&pos[1], 1000.0f, gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj->coords.y, gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj->coords.z);
    moveA = func_800446B4_452B4(gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj, &pos[0], 10);
    moveB = func_800446B4_452B4(gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj, &pos[1], 10);
    for (i = 0; i < 30; i++) {
        if (D_80108C58_2AEDF8_DesertDuel != 0) {
            if (i < 10) {
                if (D_80108C58_2AEDF8_DesertDuel == 2) {
                    omDelObj(moveA);
                }
                if (D_80108C58_2AEDF8_DesertDuel == 4) {
                    omDelObj(moveB);
                }
            }
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x51", 160, 56, 1.0, 1.0, 1), 25);
    omAddPrcObj(func_80105DB8_2ABF58_DesertDuel, 0x12, 0, 0);
    for (i = 0; i < 30; i++) {
        if (D_80108C58_2AEDF8_DesertDuel != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x50", 160, 56, 1.0, 1.0, 1), 25);
    omAddPrcObj(func_80105DB8_2ABF58_DesertDuel, 0x12, 0, 0);
    wait = rand8() % 45 + 30;
    for (i = 0; i < wait; i++) {
        if (D_80108C58_2AEDF8_DesertDuel != 0) {
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
    func_8007959C_7A19C(232);
    func_800695D8_6A1D8(func_800691FC_69DFC(9, "\x82\x66\x82\x6E\x81\x49", 160, 56, 1.0, 1.0, 1), 45);
    D_80108C64_2AEE04_DesertDuel = 1;
    omDelPrcObj(NULL);
}

void func_80106988_2ACB28_DesertDuel(s32 shooter, s32 loser) {
    f32 distX[6] = { -47.5f, -10.0f, -15.0f, -19.0f, -35.0f, -0.5f };
    f32 height[6] = { 77.5f, 85.0f, 102.0f, 65.0f, 90.0f, 124.0f };
    f32 distZ[6] = { 87.5f, 60.0f, 62.5f, 80.0f, 80.0f, 87.5f };
    omObjData *obj;
    HatWork *work;
    f32 dir;

    obj = omAddObj(0x10, 3, 3, -1, func_80106C94_2ACE34_DesertDuel);
    obj->model[0] = func_80018A98_19698(0xA0192, 0x699);
    obj->model[1] = func_80018A98_19698(0xD, 0x299);
    work = obj->data = func_80027154_27D54(sizeof(HatWork), 0x7918);
    obj->trans.x = gPlayers[shooter].player_obj->coords.x - func_800B83C0_B8FC0(func_80042BE0_437E0(&gPlayers[shooter].player_obj->rot)) * distX[gPlayers[shooter].character];
    obj->trans.y = height[gPlayers[shooter].character];
    obj->trans.z = gPlayers[shooter].player_obj->coords.z + func_800B7890_B8490(func_80042BE0_437E0(&gPlayers[shooter].player_obj->rot)) * distZ[gPlayers[shooter].character];
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    work->player = loser;
    work->bounces = 0;
    dir = gPlayers[loser].player_obj->coords.x - gPlayers[shooter].player_obj->coords.x;
    if (dir > 0.0f) {
        dir = 1.0f;
    } else if (dir < 0.0f) {
        dir = -1.0f;
    } else {
        dir = 0.0f;
    }
    work->speedX = dir * 30.0f;
    work->speedY = 30.0f;
    work->falling = 0;
    func_800297E8_2A3E8(obj->model[1], 0.3f, 0.3f, 0.3f);
    func_8007959C_7A19C(928);
}

void func_80106C94_2ACE34_DesertDuel(omObjData *obj) {
    s16 sounds[5] = { 929, 930, 930, 931, 932 };
    HatWork *work = obj->data;
    f32 playerX;
    f32 dist;
    f32 shadowX;

    playerX = gPlayers[work->player].player_obj->coords.x;
    if (work->falling == 0) {
        obj->trans.x += work->speedX;
        dist = obj->trans.x - playerX;
        if (func_800B1830_B2430(dist * dist) < 30.0f) {
            func_8007959C_7A19C(933);
            work->falling = 1;
            work->speedX *= 0.2f;
            func_80044530_45130(gPlayers[work->player].player_obj, 5, 0, 5, 0);
            func_8005ACD0_5B8D0(&gPlayers[work->player], 9);
            func_80079D10_7A910(work->player, 20, 0, 20);
            func_800794A8_7A0A8(45);
            D_80108CA2_2AEE42_DesertDuel = func_8007959C_7A19C(1205);
        }
    }
    if (work->falling == 1) {
        obj->trans.x -= work->speedX;
        obj->trans.y += work->speedY;
        work->speedY -= 2.0;
    }
    shadowX = obj->trans.x + obj->trans.x * -10.0f / 215.0f;
    func_80029714_2A314(obj->model[1], shadowX, 0.0f, obj->trans.z + 50.0f);
    if (obj->trans.y <= 0.0f) {
        obj->trans.y = 0.0f;
        work->speedY = -work->speedY * 0.5f;
        work->speedX *= 0.6f;
        if (ABS(work->speedX) >= 0.4f) {
            D_80108CA0_2AEE40_DesertDuel = func_8007959C_7A19C(sounds[work->bounces]);
            work->bounces++;
        }
        if (ABS(work->speedX) <= 0.2f) {
            omDelObj(obj);
            D_80108C50_2AEDF0_DesertDuel = 1;
        }
    }
}

void func_80107018_2AD1B8_DesertDuel(void) {
    s32 loser = 0;
    s32 winner = 0;
    s32 done;

    if (D_80108C58_2AEDF8_DesertDuel == 2 || D_80108C58_2AEDF8_DesertDuel == 3) {
        winner = D_80108C18_2AEDB8_DesertDuel;
        loser = D_80108C1C_2AEDBC_DesertDuel;
    }
    if (D_80108C58_2AEDF8_DesertDuel == 4 || D_80108C58_2AEDF8_DesertDuel == 5) {
        winner = D_80108C1C_2AEDBC_DesertDuel;
        loser = D_80108C18_2AEDB8_DesertDuel;
    }
    func_80044494_45094(gPlayers[winner].player_obj, 3, 0);
    do {
        done = func_8005A7E8_5B3E8(gPlayers[winner].player_obj, &gPlayers[loser].player_obj->coords, 20.0f);
        HuPrcVSleep();
    } while (done == 0);
    omDelPrcObj(NULL);
}

void func_80107128_2AD2C8_DesertDuel(void) {
    omObjData *obj;
    WinnerWork *work;

    obj = omAddObj(0x10, 0, 0, -1, func_801071C8_2AD368_DesertDuel);
    work = obj->data = func_80027154_27D54(sizeof(WinnerWork), 0x7918);
    if (D_80108C58_2AEDF8_DesertDuel == 2 || D_80108C58_2AEDF8_DesertDuel == 3) {
        work->player = D_80108C18_2AEDB8_DesertDuel;
    }
    if (D_80108C58_2AEDF8_DesertDuel == 4 || D_80108C58_2AEDF8_DesertDuel == 5) {
        work->player = D_80108C1C_2AEDBC_DesertDuel;
    }
    work->time = 0;
}

void func_801071C8_2AD368_DesertDuel(omObjData *obj) {
    WinnerWork *work = obj->data;
    s32 opponent;

    work->time += 2;
    func_80029CE4_2A8E4(gPlayers[work->player].player_obj->omObj1->motion[3]);
    if (gPlayers[work->player].player_obj->unk46 == 3 && work->time == 50) {
        if (work->player == D_80108C18_2AEDB8_DesertDuel) {
            opponent = D_80108C1C_2AEDBC_DesertDuel;
        } else {
            opponent = D_80108C18_2AEDB8_DesertDuel;
        }
        if (D_80108C58_2AEDF8_DesertDuel == 3 || D_80108C58_2AEDF8_DesertDuel == 5) {
            func_80106988_2ACB28_DesertDuel(work->player, opponent);
        }
    }
    if (D_80108C78_2AEE18_DesertDuel == 1) {
        func_80044530_45130(gPlayers[work->player].player_obj, 2, 0, 5, 0);
        omDelObj(obj);
    }
}

void func_80107314_2AD4B4_DesertDuel(void) {
    omAddObj(0x10, 0, 0, -1, func_80107350_2AD4F0_DesertDuel);
    func_80069764_6A364(60);
}

void func_80107350_2AD4F0_DesertDuel(omObjData *obj) {
    if (func_800696E4_6A2E4() == 0) {
        InitFadeOut(0, 20);
        if (D_80108C9C_2AEE3C_DesertDuel != 0) {
            func_80079614_7A214(20);
        }
        obj->func = func_801073A8_2AD548_DesertDuel;
    }
}

void func_801073A8_2AD548_DesertDuel(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        func_80050E1C_51A1C();
        func_80050AE0_516E0();
        func_80059400_5A000();
        func_80069770_6A370();
        func_8008CE5C_8DA5C();
        omOvlReturnEx(1);
    }
}

void func_801073FC_2AD59C_DesertDuel(void) {
    Vec target;
    Name81Alloc *move;
    s32 x;

    x = -1;
    func_80059120_59D20(D_80108CA4_2AEE44_DesertDuel, 32.0f, -4.0f);
    func_80059158_59D58(D_80108CA4_2AEE44_DesertDuel);
    if (D_80108C58_2AEDF8_DesertDuel == 2) {
        target.x = gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj->coords.x;
        target.y = gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj->coords.y;
        target.z = gPlayers[D_80108C18_2AEDB8_DesertDuel].player_obj->coords.z;
    } else {
        target.x = gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj->coords.x;
        target.y = gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj->coords.y;
        target.z = gPlayers[D_80108C1C_2AEDBC_DesertDuel].player_obj->coords.z;
    }
    move = func_8005A718_5B318(D_80108CA4_2AEE44_DesertDuel, 30.0f, 1, &target);
    while (1) {
        if (func_8005A778_5B378(move)) {
            break;
        }
        if (func_800B1830_B2430((target.x * target.x - D_80108CA4_2AEE44_DesertDuel->coords.x * D_80108CA4_2AEE44_DesertDuel->coords.x) + (target.z * target.z - D_80108CA4_2AEE44_DesertDuel->coords.z * D_80108CA4_2AEE44_DesertDuel->coords.z)) < 350.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    func_8005AC6C_5B86C(D_80108CA4_2AEE44_DesertDuel, D_80108944_2AEAE4_DesertDuel);
    func_80044530_45130(D_80108CA4_2AEE44_DesertDuel, 1, 0, 5, 2);
    func_8005ACD0_5B8D0(&gPlayers[D_80108C18_2AEDB8_DesertDuel], 0);
    func_8005ACD0_5B8D0(&gPlayers[D_80108C1C_2AEDBC_DesertDuel], 0);
    func_80059120_59D20(D_80108CA4_2AEE44_DesertDuel, 32.0f, -4.0f);
    HuPrcSleep(3);
    func_8007959C_7A19C(934);
    func_80059158_59D58(D_80108CA4_2AEE44_DesertDuel);
    D_80108C78_2AEE18_DesertDuel = 1;
    func_8007959C_7A19C(935);
    func_80088640_89240();
    D_80102708_103308 = 1;
    switch (D_80108C58_2AEDF8_DesertDuel) {
    case 2:
        if (D_80108C5C_2AEDFC_DesertDuel[0] == 0) {
            D_80108C68_2AEE08_DesertDuel = 0x217;
            D_80108C6C_2AEE0C_DesertDuel = 90;
            D_80108C70_2AEE10_DesertDuel = 70;
            D_80108C74_2AEE14_DesertDuel = 6;
            func_80105AAC_2ABC4C_DesertDuel();
            x = 64;
            D_80108C80_2AEE20_DesertDuel[D_80108C7C_2AEE1C_DesertDuel] = D_80108C18_2AEDB8_DesertDuel;
        } else {
            D_80108C68_2AEE08_DesertDuel = 0x218;
            D_80108C6C_2AEE0C_DesertDuel = 90;
            D_80108C70_2AEE10_DesertDuel = 70;
            D_80108C74_2AEE14_DesertDuel = 6;
            func_80105AAC_2ABC4C_DesertDuel();
            D_80108C30_2AEDD0_DesertDuel = D_80108C1C_2AEDBC_DesertDuel;
        }
        D_80108C5C_2AEDFC_DesertDuel[0]++;
        break;
    case 4:
        if (D_80108C5C_2AEDFC_DesertDuel[1] == 0) {
            D_80108C68_2AEE08_DesertDuel = 0x217;
            D_80108C6C_2AEE0C_DesertDuel = 90;
            D_80108C70_2AEE10_DesertDuel = 70;
            D_80108C74_2AEE14_DesertDuel = 6;
            func_80105AAC_2ABC4C_DesertDuel();
            x = 256;
            D_80108C80_2AEE20_DesertDuel[D_80108C7C_2AEE1C_DesertDuel] = D_80108C1C_2AEDBC_DesertDuel;
        } else {
            D_80108C68_2AEE08_DesertDuel = 0x218;
            D_80108C6C_2AEE0C_DesertDuel = 90;
            D_80108C70_2AEE10_DesertDuel = 70;
            D_80108C74_2AEE14_DesertDuel = 6;
            func_80105AAC_2ABC4C_DesertDuel();
            D_80108C30_2AEDD0_DesertDuel = D_80108C18_2AEDB8_DesertDuel;
        }
        D_80108C5C_2AEDFC_DesertDuel[1]++;
        break;
    }
    if (x != -1) {
        D_80108C88_2AEE28_DesertDuel[D_80108C7C_2AEE1C_DesertDuel] = func_800691FC_69DFC(9, "\x82\x6C\x82\x68\x82\x72\x82\x72", x, 64, 1.0, 1.0, 0);
        func_800695D8_6A1D8(D_80108C88_2AEE28_DesertDuel[D_80108C7C_2AEE1C_DesertDuel], -1);
        D_80108C7C_2AEE1C_DesertDuel++;
    }
    func_8005AC6C_5B86C(D_80108CA4_2AEE44_DesertDuel, D_80108940_2AEAE0_DesertDuel);
    func_80044530_45130(D_80108CA4_2AEE44_DesertDuel, 0, 0, 5, 2);
    move = func_8005A718_5B318(D_80108CA4_2AEE44_DesertDuel, 30.0f, 1, &D_80108954_2AEAF4_DesertDuel);
    while (func_8005A778_5B378(move) == 0) {
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    D_80108CA4_2AEE44_DesertDuel->rot.x = func_800B83C0_B8FC0(0.0f);
    D_80108CA4_2AEE44_DesertDuel->rot.y = 0.0f;
    D_80108CA4_2AEE44_DesertDuel->rot.z = func_800B7890_B8490(0.0f);
    D_80108C50_2AEDF0_DesertDuel = 1;
    func_8008CE5C_8DA5C();
    if (x == -1 && D_80108C9C_2AEE3C_DesertDuel != 0) {
        func_800794A8_7A0A8(60);
    }
    omDelPrcObj(NULL);
}

s32 func_80107940_2ADAE0_DesertDuel(void) {
    u16 keys;

    keys = 0;
    if (!(gPlayers[D_80108C18_2AEDB8_DesertDuel].flags & 1)) {
        keys = D_800F6098_F6C98[gPlayers[D_80108C18_2AEDB8_DesertDuel].port];
    }
    if (D_80108C1C_2AEDBC_DesertDuel != -1 && keys == 0) {
        if (!(gPlayers[D_80108C1C_2AEDBC_DesertDuel].flags & 1)) {
            keys = D_800F6098_F6C98[gPlayers[D_80108C1C_2AEDBC_DesertDuel].port];
        }
    }
    return keys;
}

void func_80107A00_2ADBA0_DesertDuel(void) {
    GAMEMES *mes;
    f32 scaleX;
    f32 scaleY;
    s32 i;

    if (D_80108C7C_2AEE1C_DesertDuel == 0) {
        omDelPrcObj(NULL);
    }
    for (i = 0; i < D_80108C7C_2AEE1C_DesertDuel; i++) {
        if (D_80108C80_2AEE20_DesertDuel[i] != D_80108C30_2AEDD0_DesertDuel) {
            break;
        }
    }
    mes = &D_800F9570_FA170[D_80108C88_2AEE28_DesertDuel[i]];
    scaleX = mes->unk68;
    scaleY = mes->unk6C;
    while (1) {
        while (scaleX >= 0.8f) {
            for (i = 0; i < mes->unk08; i++) {
                SprScaleSet(mes->strGId[0], i + 1, scaleX, scaleY);
            }
            scaleX -= 0.05f;
            scaleY -= 0.05f;
            HuPrcVSleep();
        }
        while (scaleX <= 1.2f) {
            for (i = 0; i < mes->unk08; i++) {
                SprScaleSet(mes->strGId[0], i + 1, scaleX, scaleY);
            }
            scaleX += 0.05f;
            scaleY += 0.05f;
            HuPrcVSleep();
        }
    }
}

s32 func_80107BF8_2ADD98_DesertDuel(void) {
    s32 slots[MAX_PLAYERS];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
        if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 0 && gPlayers[D_80108C20_2AEDC0_DesertDuel[i]].coins > 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 1 && gPlayers[D_80108C20_2AEDC0_DesertDuel[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 2 && gPlayers[D_80108C20_2AEDC0_DesertDuel[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
            if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 3 && gPlayers[D_80108C20_2AEDC0_DesertDuel[i]].coins > 0) {
                slots[count] = i;
                count++;
            }
        }
    }
    return slots[rand8() % count];
}

void func_80107EE4_2AE084_DesertDuel(s32 cursor, s32 target, s32 mode) {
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

    obj = omAddObj(0x10, 0, 0, -1, func_80108580_2AE720_DesertDuel);
    work = obj->data = func_80027154_27D54(sizeof(CpuKeyWork), 0x7918);
    work->timer = 0;
    work->cursor = cursor;
    work->target = target;
    work->mode = mode;
    D_80108C98_2AEE38_DesertDuel = 0;
    if (mode == 2) {
        if (gPlayers[D_80108C18_2AEDB8_DesertDuel].coins >= 20) {
            count = 0;
            for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                leaders[i] = 0;
            }
            for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 0) {
                    leaders[i] = 1;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 1) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 2) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                    if (func_80059FD0_5ABD0(D_80108C20_2AEDC0_DesertDuel[i]) == 3) {
                        leaders[i] = 1;
                        count++;
                    }
                }
            }
            count = 0;
            for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                if (leaders[i] != 0 && gPlayers[D_80108C20_2AEDC0_DesertDuel[i]].coins >= 20) {
                    slots[count] = i;
                    count++;
                }
            }
            if (count == 0) {
                for (i = 0; i < D_80108C48_2AEDE8_DesertDuel - 1; i++) {
                    if (leaders[i] == 0 && gPlayers[D_80108C20_2AEDC0_DesertDuel[i]].coins >= 20) {
                        slots[count] = i;
                        count++;
                    }
                }
            }
            if (count > 0) {
                work->target = slots[rand8() % count];
            } else {
                work->target = func_80107BF8_2ADD98_DesertDuel();
            }
        } else {
            work->target = func_80107BF8_2ADD98_DesertDuel();
        }
    }
    if (mode == 3) {
        i = func_80059FD0_5ABD0(D_80108C18_2AEDB8_DesertDuel) * 8;
        i += func_80059FD0_5ABD0(D_80108C1C_2AEDBC_DesertDuel) * 2;
        ownStars = gPlayers[D_80108C18_2AEDB8_DesertDuel].stars;
        count = ownStars;
        otherStars = gPlayers[D_80108C1C_2AEDBC_DesertDuel].stars;
        count -= otherStars;
        if (ownStars - otherStars < 0) {
            count = otherStars - ownStars;
        }
        i += count < 2;
        work->target = (rand8() % betRange[betTable[i]] + betBase[betTable[i]]) * D_80108C94_2AEE34_DesertDuel / 100;
        if (work->target < D_80108C8C_2AEE2C_DesertDuel) {
            work->target = D_80108C8C_2AEE2C_DesertDuel;
        }
    }
}

void func_80108580_2AE720_DesertDuel(omObjData *obj) {
    CpuKeyWork *work = obj->data;

    D_80108C98_2AEE38_DesertDuel = 0;
    if (++work->timer < 10) {
        return;
    }
    switch (work->mode) {
    case 0:
        if (work->timer >= 30) {
            D_80108C98_2AEE38_DesertDuel = 0x1000;
            omDelObj(obj);
        }
        break;
    case 1:
        if (work->timer >= 30) {
            D_80108C98_2AEE38_DesertDuel = 0x8000;
            omDelObj(obj);
        }
        break;
    case 2:
        if (work->cursor == work->target) {
            D_80108C98_2AEE38_DesertDuel = 0x8000;
            omDelObj(obj);
        } else if (work->cursor < work->target) {
            D_80108C98_2AEE38_DesertDuel = 0x400;
            work->cursor++;
            work->timer = 0;
        } else if (work->cursor > work->target) {
            D_80108C98_2AEE38_DesertDuel = 0x800;
            work->cursor--;
            work->timer = 0;
        }
        break;
    case 3:
        work->cursor = D_80108C34_2AEDD4_DesertDuel;
        if (work->cursor == work->target) {
            D_80108C98_2AEE38_DesertDuel = 0x8000;
            omDelObj(obj);
        } else if (work->cursor - work->target >= 10) {
            D_80108C98_2AEE38_DesertDuel = 0x200;
            work->timer = 0;
        } else if (work->cursor - work->target <= -10) {
            D_80108C98_2AEE38_DesertDuel = 0x100;
            work->timer = 0;
        } else if (work->cursor - work->target < 10) {
            D_80108C98_2AEE38_DesertDuel = 0x800;
            work->timer = 0;
        } else if (work->cursor - work->target > -10) {
            D_80108C98_2AEE38_DesertDuel = 0x400;
            work->timer = 0;
        }
        break;
    }
}

s32 func_80108720_2AE8C0_DesertDuel(void) {
    return D_80108C98_2AEE38_DesertDuel;
}
