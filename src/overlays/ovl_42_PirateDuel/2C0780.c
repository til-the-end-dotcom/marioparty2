#include "common.h"
#include "game/board.h"
#include "game/duel.h"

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

s32 func_80059FD0_5ABD0(s32);
void func_80069764_6A364(s16 arg0);
void func_801055E8_2C3568_PirateDuel(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105724_2C36A4_PirateDuel(omObjData *obj);
void func_80105640_2C35C0_PirateDuel(omObjData *obj);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80102800_2C0780_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_8010298C_2C090C_PirateDuel);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109BFC_2C7B7C_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80104B88_2C2B08_PirateDuel);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801051DC_2C315C_PirateDuel);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C08_2C7B88_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801057B4_2C3734_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C14_2C7B94_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C2C_2C7BAC_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C3C_2C7BBC_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_80105A80_2C3A00_PirateDuel);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109C68_2C7BE8_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109CE8_2C7C68_PirateDuel);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", D_80109CF8_2C7C78_PirateDuel);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_42_PirateDuel/2C0780", func_801070F4_2C5074_PirateDuel);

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
