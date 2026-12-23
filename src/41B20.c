#include "common.h"
#include "game/board.h"
#include "types.h"
s16 func_800569B8_575B8(s16 arg0, f32 arg1);
f32 func_800431FC_43DFC(Vec *vec_1, Vec *vec_2);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80040F20_41B20);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80040FA4_41BA4);

static void func_80041028_41C28(UnkBoard2* arg0) {
    func_8004430C_44F0C(arg0->obj);
    HuMemMemoryFreeTemp(arg0);
}

UnkEA790Struct* func_80041058_41C58(void) {
    UnkEA790Struct* temp_v0;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(UnkEA790Struct));
    temp_v0->unk_00 = 0;
    temp_v0->unk_02 = 0;
    temp_v0->unk_04 = 0;
    temp_v0->proc = NULL;
    temp_v0->unk_0C = 0;
    temp_v0->player = NULL;
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/41B20", func_8004108C_41C8C);

void func_80041118_41D18(UnkEA790Struct *arg0, UnkBoard2 *arg1, u16 arg2) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s32 i;

    newList = HuMemMemoryAllocTemp(++arg0->unk_02 * sizeof(UnkBoard2 *));
    dst = newList;
    if (arg0->unk_04 != NULL) {
        src = arg0->unk_04;
        for (i = 0; i < arg0->unk_02 - 1; i++) {
            *dst++ = *src++;
        }
    }

    *dst = arg1;

    if (arg0->unk_04 != NULL) {
        HuMemMemoryFreeTemp(arg0->unk_04);
    }
    
    arg0->unk_04 = newList;

    arg1->unk_00 = arg2;
    if (arg2 & 1) {
        arg0->unk_0C = arg0->unk_02 - 1;
    }
}

//unused
void func_800411EC_41DEC(UnkEA790Struct *arg0, UnkBoard2* arg1) {
    UnkBoard2 **newList;
    UnkBoard2 **dst;
    UnkBoard2 **src;
    s16 count;
    s32 i;

    count = arg0->unk_02;
    newList = NULL;
    if (count >= 2) {
        count--;
        arg0->unk_02 = count;
        newList = HuMemMemoryAllocTemp(count * sizeof(s32));
        dst = newList;
        src = arg0->unk_04;
        for (i = 0; i <= arg0->unk_02; i++) {
            if (*src == arg1) {
                src++;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
    } else {
        arg0->unk_02 = 0;
    }

    if (arg0->unk_04 != NULL) {
        HuMemMemoryFreeTemp(arg0->unk_04);
    }
    arg0->unk_04 = newList;
}

UnkBoard2* func_800412B4_41EB4(UnkEA790Struct* arg0, s16 arg1) {
    return arg0->unk_04[arg1];
}

INCLUDE_ASM("asm/nonmatchings/41B20", func_800412CC_41ECC);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041610_42210);

void func_80041640_42240(void) {
    Vec stick;
    Vec diff;
    UnkEA790Struct *work;
    GW_PLAYER *player;
    s32 sel;
    s32 i;
    s16 run;

    run = 1;
    work = HuPrcCurrentGet()->user_data;
    player = work->player;
    sel = work->unk_0C;

    while (run) {
        HuPrcVSleep();

        stick.x = D_800F870C_F930C[work->unkE];
        stick.z = D_800FDC94_FE894[work->unkE];
        stick.z = -stick.z;
        stick.y = 0.0f;

        if (func_800569B8_575B8(work->unkE, 40.0f) != 0) {
            for (i = 0; i < work->unk_02; i++) {
                func_800B3200_B3E00(&diff,
                              &func_800412B4_41EB4(work, i)->obj->coords,
                              &player->player_obj->coords);
                diff.y = 0.0f;
                if (func_800431FC_43DFC(&stick, &diff) <= 38.0f) {
                    if (sel != i) {
                        sel = i;
                        func_80041610_42210(work, sel);
                    }
                    break;
                }
            }
        }

        if ((D_800F6098_F6C98[work->unkE] & 0x8000) && (sel >= 0)) {
            sel = -4;
            func_80041610_42210(work, sel);
            run = 0;
        }
    }
    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/41B20", func_800417EC_423EC);

INCLUDE_ASM("asm/nonmatchings/41B20", func_800418D8_424D8);

void func_80041924_42524(UnkBoard2* arg0, Vec* arg1, Vec* arg2, f32 arg3) {
    Vec sp10;

    func_80056658_57258(arg1, arg2, &sp10);
    func_800B3170_B3D70(&arg0->obj->rot, &sp10);
    func_800B3240_B3E40(&sp10, arg3, &sp10);
    func_800B31C0_B3DC0(&arg0->obj->coords, &sp10, arg1);
}

INCLUDE_ASM("asm/nonmatchings/41B20", func_800419A4_425A4);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041A74_42674);
