#include "common.h"
#include "game/board.h"
#include "game/duel.h"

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

s32 func_80059FD0_5ABD0(s32);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_801061C4_322804_name_4A(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_80106300_322940_name_4A(omObjData *obj);
void func_8010621C_32285C_name_4A(omObjData *obj);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80102800_31EE40_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010298C_31EFCC_name_4A);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801057C8_321E08_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B78_3251B8_name_4A);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80105DB8_3223F8_name_4A);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B7C_3251BC_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80106390_3229D0_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108B88_3251C8_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BA0_3251E0_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BB0_3251F0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010665C_322C9C_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80106ED8_323518_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BC0_325200_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80107224_323864_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801075B0_323BF0_name_4A);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108BE0_325220_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108C60_3252A0_name_4A);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_name/31EE40", D_80108C70_3252B0_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80107918_323F58_name_4A);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_801080E8_324728_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_8010828C_3248CC_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108394_3249D4_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108468_324AA8_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108540_324B80_name_4A);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_name/31EE40", func_80108780_324DC0_name_4A);
