#include "common.h"
#include "game/board.h"
#include "types.h"
s16 func_800569B8_575B8(s16 arg0, f32 arg1);
f32 func_800431FC_43DFC(Vec *vec_1, Vec *vec_2);
UnkEA790Struct* func_800419A4_425A4(s16 arg0, s16* arg1, s32 arg2);
UnkBoard2 *func_80040F20_41B20(void);
UnkBoard2 *func_80040FA4_41BA4(void);

void func_80029F2C_2AB2C(s16 modelId, u32 attr);

UnkBoard2 *func_80040F20_41B20(void) {
    UnkBoard2 *work = HuMemMemoryAllocTemp(sizeof(UnkBoard2));

    work->unk_00 = 0;
    work->obj = func_80043510_44110(0x15, NULL);
    func_800298A4_2A4A4(work->obj->omObj1->model[0], 0x180, 0);
    func_80029A8C_2A68C(work->obj->omObj1->model[0]);
    func_80029F2C_2AB2C(work->obj->omObj1->model[0], 0x1400);
    return work;
}

UnkBoard2 *func_80040FA4_41BA4(void) {
    UnkBoard2 *work = HuMemMemoryAllocTemp(sizeof(UnkBoard2));

    work->unk_00 = 0;
    work->obj = func_80043510_44110(0x9F, NULL);
    func_800298A4_2A4A4(work->obj->omObj1->model[0], 0x180, 0);
    func_80029A8C_2A68C(work->obj->omObj1->model[0]);
    func_80029F2C_2AB2C(work->obj->omObj1->model[0], 0x1400);
    return work;
}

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

void func_8004108C_41C8C(UnkEA790Struct* arg0) {
    UnkBoard2** var_s1;
    s32 i;

    if (arg0->unk_02 != 0) {
        var_s1 = arg0->unk_04;
        for (i = 0; i < arg0->unk_02; i++) {
            func_80041028_41C28(*var_s1++);
        }
        HuMemMemoryFreeTemp(arg0->unk_04);
    }
    
    if (arg0->proc != NULL) {
        omDelPrcObj(arg0->proc);
    }
    
    HuMemMemoryFreeTemp(arg0);
}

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

void func_800412CC_41ECC(void) {
    s32 mesg;
    s32 ret;
    UnkEA790Struct *work;
    Vec *scale;
    f32 scaleZ;
    f32 speed;
    f32 angle;
    s16 timer;
    s16 sel;
    s16 delay;
    s32 i;

    timer = -1;
    work = HuPrcCurrentGet()->user_data;
    sel = work->unk_0C;
    angle = 0.0f;
    delay = 0;

    while (timer != 0) {
        HuPrcVSleep();

        if (timer < 0) {
            if (delay == 0) {
                ret = osRecvMesg(&work->unk10, (OSMesg *)&mesg, 0);
                if (ret == -1) {
                    mesg = ret;
                }
                if (work->unk_00 & 1) {
                    delay = 8;
                }
            } else {
                mesg = -1;
                delay--;
            }

            switch (mesg) {
                case -1:
                    break;
                case -2:
                    work->unk_0C++;
                    if (work->unk_0C >= work->unk_02) {
                        work->unk_0C = 0;
                    }
                    break;
                case -3:
                    work->unk_0C--;
                    if (work->unk_0C < 0) {
                        work->unk_0C = work->unk_02 - 1;
                    }
                    break;
                case -4:
                    if (work->unk_0C >= 0) {
                        func_8007959C_7A19C(3);
                        D_800FA198_FAD98 = 0;
                        D_80101058_101C58 = 0;
                        timer = 30;
                    }
                    break;
                case -5:
                    func_8007959C_7A19C(4);
                    work->unk_0C = -1;
                    timer = 0;
                    break;
                case -6:
                    work->unk_0C = -1;
                    break;
                default:
                    if (mesg < work->unk_02) {
                        work->unk_0C = mesg;
                    }
                    break;
            }

            if (sel != work->unk_0C) {
                func_8007959C_7A19C(1);
                if (sel >= 0) {
                    func_800B3160_B3D60(&func_800412B4_41EB4(work, sel)->obj->scale, 1.0f, 1.0f, 1.0f);
                    angle = 0.0f;
                }
                sel = work->unk_0C;
            }
        }

        if (sel >= 0) {
            f32 temp;
            if (timer >= 0) {
                speed = 50.0f;
            } else {
                speed = 15.0f;
            }
            angle += speed;
            temp = 360.0f;
            if (angle > temp) {
                angle -= temp;
            }
            scaleZ = (func_800B7890_B8490(angle) * 0.3f) + 1.2f;
            func_800B3160_B3D60(&func_800412B4_41EB4(work, sel)->obj->scale, scaleZ, 1.0f, scaleZ);
        }

        if (timer > 0) {
            timer--;
            scaleZ = timer * (1.0f / 30.0f);
            for (i = 0; i < work->unk_02; i++) {
                if (i != sel) {
                    scale = &func_800412B4_41EB4(work, i)->obj->scale;
                    func_800B3240_B3E40(scale, scaleZ, scale);
                }
            }
        }
    }
    omDelPrcObj(NULL);
}

s32 func_80041610_42210(UnkEA790Struct* arg0, s32 arg1) {
    if (arg0->proc != NULL) {
        return osSendMesg(&arg0->unk10, (void* ) arg1, 0);
    }
    return - 1;
}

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

s32 func_800417EC_423EC(UnkEA790Struct* arg0, s16 playerNo, s32 arg2) {
    GW_PLAYER* player;
    Process* proc;

    if (arg0->proc == NULL) {
        proc = omAddPrcObj(func_800412CC_41ECC, 0xEFFF, 0, 0);
        arg0->proc = proc;
        proc->user_data = arg0;
        osCreateMesgQueue(&arg0->unk10, &arg0->unk28, 0x10);
        arg0->unk_00 = arg2 | arg0->unk_00;
        player = BoardPlayerGet(playerNo);
        if (player->flags & 1) {
            arg0->unk_00 |= 1;
            func_80041610_42210(arg0, -1);
        } else {
            arg0->unkE = player->port;
            omAddPrcObj(func_80041640_42240, 0xEFFF, 0, 0)->user_data = arg0;
        }
        return player->flags & 1;
    }
    return -1;
}

s32 func_800418D8_424D8(UnkEA790Struct *arg0) {
    if (arg0->proc != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), arg0->proc);
        HuPrcChildWatch();
    }
    return arg0->unk_0C;
}

void func_80041924_42524(UnkBoard2* arg0, Vec* arg1, Vec* arg2, f32 arg3) {
    Vec sp10;

    func_80056658_57258(arg1, arg2, &sp10);
    func_800B3170_B3D70(&arg0->obj->rot, &sp10);
    func_800B3240_B3E40(&sp10, arg3, &sp10);
    func_800B31C0_B3DC0(&arg0->obj->coords, &sp10, arg1);
}

UnkEA790Struct* func_800419A4_425A4(s16 arg0, s16* arg1, s32 arg2) {
    GW_PLAYER* player;
    UnkBoard2* temp_s0;
    UnkEA790Struct* temp_v0;

    player = BoardPlayerGet(arg0);
    temp_v0 = func_80041058_41C58();
    temp_v0->player = player;
    for (; *arg1 >= 0; arg1++) {
        if (arg2 == 0) {
            temp_s0 = func_80040F20_41B20();
        } else {
            temp_s0 = func_80040FA4_41BA4();
        }
        func_80041924_42524(temp_s0, &player->player_obj->coords, &GetSpaceData(*arg1)->coords, 18.0f);
        func_80041118_41D18(temp_v0, temp_s0, 0);
    }
    
    return temp_v0;
}

UnkEA790Struct* func_80041A74_42674(s16 arg0, s16* arg1) {
    return func_800419A4_425A4(arg0, arg1, 0);
}
