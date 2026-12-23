#include "common.h"
#include "game/board.h"
#include "game/duel.h"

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

s32 func_80059FD0_5ABD0(s32);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105D50_30A0F0_name_48(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_801084C0_30C860_name_48(s16 arg0);
void func_80105E8C_30A22C_name_48(omObjData *obj);
void func_80105DA8_30A148_name_48(omObjData *obj);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_80108790_30CB30_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80102800_306BA0_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_801029A0_306D40_name_48);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80105354_3096F4_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801087F0_30CB90_name_48);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80105944_309CE4_name_48);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801087F4_30CB94_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80105F1C_30A2BC_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_80108800_30CBA0_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_80108818_30CBB8_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_80108828_30CBC8_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_801061E8_30A588_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_80108838_30CBD8_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80106A64_30AE04_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80106DEC_30B18C_name_48);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_80108844_30CBE4_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088C4_30CC64_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088D4_30CC74_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_801077F4_30BB94_name_48);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088E4_30CC84_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088E8_30CC88_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088EC_30CC8C_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088F0_30CC90_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088F4_30CC94_name_48);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_48_name/306BA0", D_801088F8_30CC98_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80107FC8_30C368_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80108168_30C508_name_48);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_48_name/306BA0", func_80108220_30C5C0_name_48);

void func_8010848C_30C82C_name_48(void) {
    omAddObj(0x10, 0, 0, -1, func_801084C0_30C860_name_48);
}

void func_801084C0_30C860_name_48(s16 arg0) {
}
