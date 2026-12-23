#include "common.h"
#include "game/board.h"
#include "game/duel.h"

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

s32 func_80059FD0_5ABD0(s32);
void func_80106038_2F4F68_name_46(omObjData *obj);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_801052BC_2F41EC_name_46(omObjData *obj);
void func_80069764_6A364(s16 arg0);
void func_801053F8_2F4328_name_46(omObjData *obj);
void func_80105314_2F4244_name_46(omObjData *obj);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80102800_2F1730_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801029F8_2F1928_name_46);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080A8_2F6FD8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80104880_2F37B0_name_46);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80104EB0_2F3DE0_name_46);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080B4_2F6FE4_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80105488_2F43B8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080C0_2F6FF0_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080D8_2F7008_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080E8_2F7018_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80105754_2F4684_name_46);

void func_80105FD0_2F4F00_name_46(void) {
    omObjData *obj = omAddObj(0x10, 0, 0, -1, func_80106038_2F4F68_name_46);
    s32 *work = func_80027154_27D54(sizeof(s32) * 2, 0x7918);

    obj->data = work;
    work[1] = 0;
    D_80108238_2F7168_name_46[0] = -1;
    D_80108238_2F7168_name_46[1] = -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80106038_2F4F68_name_46);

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

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801080F8_2F7028_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108178_2F70A8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108188_2F70B8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_8010675C_2F568C_name_46);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801070C8_2F5FF8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_80108198_2F70C8_name_46);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_46_name/2F1730", D_801081AC_2F70DC_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107158_2F6088_name_46);

void func_801073EC_2F631C_name_46(s16 group) {
    s16 i;

    for (i = 0; i < 6; i++) {
        SprAttrSet(group, i, 0x8000);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107448_2F6378_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107644_2F6574_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_801076B4_2F65E4_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107850_2F6780_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107978_2F68A8_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107C44_2F6B74_name_46);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_46_name/2F1730", func_80107D00_2F6C30_name_46);
