#include "common.h"
#include "game/board.h"
#include "game/duel.h"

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

s32 func_80059FD0_5ABD0(s32);
void func_801088A4_2E0954_name_44(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80105BB8_2DDC68_name_44(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_80105CF4_2DDDA4_name_44(omObjData *obj);
void func_80105C10_2DDCC0_name_44(omObjData *obj);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80102800_2DA8B0_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_8010298C_2DAA3C_name_44);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108CE8_2E0D98_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105158_2DD208_name_44);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801057AC_2DD85C_name_44);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108CF4_2E0DA4_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80105D84_2DDE34_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D00_2E0DB0_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D18_2E0DC8_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D28_2E0DD8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80106050_2DE100_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801068CC_2DE97C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80106C24_2DECD4_name_44);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108D38_2E0DE8_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108DB8_2E0E68_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108DC8_2E0E78_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107208_2DF2B8_name_44);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801079E4_2DFA94_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107B1C_2DFBCC_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108DD8_2E0E88_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E08_2E0EB8_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E38_2E0EE8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107BF4_2DFCA4_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80107F28_2DFFD8_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_8010838C_2E043C_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E50_2E0F00_name_44);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", D_80108E64_2E0F14_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801085BC_2E066C_name_44);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_80108750_2E0800_name_44);

void func_80108870_2E0920_name_44(void) {
    omAddObj(0x10, 0, 0, -1, func_801088A4_2E0954_name_44);
}

void func_801088A4_2E0954_name_44(omObjData *obj) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_44_name/2DA8B0", func_801088AC_2E095C_name_44);
