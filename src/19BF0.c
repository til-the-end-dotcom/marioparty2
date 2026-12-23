#include "common.h"

typedef struct MinigameTimerC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ f32 unk0C;
} MinigameTimerC;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ s32 unk08;
} func_800E1BA8_minigame_UnkE8_ObjData;

typedef struct {
    /* 0x000 */ s8 unk00[6];
    /* 0x006 */ u16 unk06;
    /* 0x008 */ s32 unk08;
    /* 0x00C */ s32 unk0C;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ char unk18[9];
    /* 0x021 */ u8 unk21[0x13];
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ f32 unk44;
    /* 0x048 */ f32 unk48;
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ u16 unk50;
    /* 0x052 */ s8 unk52;
    /* 0x053 */ char unk53[2];
    /* 0x055 */ u8 unk55;
    /* 0x056 */ char unk56[1];
    /* 0x057 */ s8 unk57;
    /* 0x058 */ char unk58[1];
    /* 0x059 */ s8 unk59;
    /* 0x05A */ s8 unk5A;
    /* 0x05B */ s8 unk5B;
    /* 0x05C */ char unk5C[4];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ f32 unk64;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ f32 unk6C;
    /* 0x070 */ f32 unk70;
    /* 0x074 */ char unk74[0x18];
    /* 0x08C */ f32 unk8C;
    /* 0x090 */ char unk90[8];
    /* 0x098 */ f32 unk98;
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ s16 unkA8;
    /* 0x0AA */ char unkAA[2];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unkB8[0xB];
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ s8 unkC4;
    /* 0x0C5 */ char unkC5[7];
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ s16 unkD2;
    /* 0x0D4 */ char unkD4[2];
    /* 0x0D6 */ s16 unkD6;
    /* 0x0D8 */ u16 unkD8;
    /* 0x0DA */ u16 unkDA;
    /* 0x0DC */ char unkDC[0xC];
    /* 0x0E8 */ func_800E1BA8_minigame_UnkE8_ObjData *unkE8;
    /* 0x0EC */ char unkEC[6];
    /* 0x0F2 */ u8 unkF2[0x12];
    /* 0x104 */ s32 unk104[21];
    /* 0x158 */ s32 unk158;
} func_800E1BA8_minigame_ObjData;

void func_80019114_19D14(u8 mdl);
typedef struct MinigameE5848Work {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ char unk3C[0x14];
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 unk52;
    /* 0x53 */ char unk53[6];
    /* 0x59 */ s8 player;
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 unk5B;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ char unk60[0x2C];
    /* 0x8C */ f32 floorY;
    /* 0x90 */ char unk90[0x18];
    /* 0xA8 */ u16 squashTime;
    /* 0xAA */ char unkAA[2];
    /* 0xAC */ f32 squashScale;
    /* 0xB0 */ f32 height;
    /* 0xB4 */ char unkB4[4];
    /* 0xB8 */ f32 frameMax;
    /* 0xBC */ char unkBC[2];
    /* 0xBE */ u16 blinkTime;
    /* 0xC0 */ char unkC0[2];
    /* 0xC2 */ u8 blinkFrame;
    /* 0xC3 */ char unkC3[0xD];
    /* 0xD0 */ u16 unkD0;
    /* 0xD2 */ u16 unkD2;
    /* 0xD4 */ char unkD4[2];
    /* 0xD6 */ u16 unkD6;
    /* 0xD8 */ MinigameTimerC timer;
    /* 0xE8 */ func_800E1BA8_minigame_UnkE8_ObjData *unkE8;
} MinigameE5848Work;
s32 func_80018FF0_19BF0(omObjData *arg0);
void func_80019B28_1A728(omObjData *, u8);
extern u16 D_800FD7FC_FE3FC;
void func_8002C6F4_2D2F4(HmfModel *, u16);
void func_80019E04_1AA04(omObjData *, s32, s32);
s16 func_80018ACC_196CC(s32);
s16 func_80025684_26284(s32);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80018FF0_19BF0);

s32 func_80019000_19C00(omObjData *obj) {
    MinigameE5848Work *work = obj->data;
    s32 ret;
    u16 id;

    if (work->unkD0 == 0xFFFF) {
        return 1;
    }
    id = func_80018FF0_19BF0(obj);
    switch (id) {
        case 0:
        case 11:
        case 24:
            ret = 2;
            break;
        case 16:
            ret = 0x20000;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            ret = 4;
            break;
        case 25:
        case 27:
            ret = 8;
            break;
        case 26:
            ret = 0x10;
            break;
        case 6:
            ret = 0x20;
            break;
        case 20:
            ret = 0x80;
            break;
        case 5:
            ret = 0x40;
            break;
        case 7:
            ret = 0x100;
            break;
        case 8:
            ret = 0x200;
            break;
        case 21:
            ret = 0x10000;
            break;
        case 18:
        case 19:
        case 28:
        case 30:
        case 31:
        case 33:
        case 34:
            ret = 0x8000;
            break;
        case 9:
        case 12:
        case 29:
            ret = 0x400;
            break;
        case 10:
        case 23:
            ret = 0x800;
            break;
        case 13:
        case 14:
        case 15:
            ret = 0x1000;
            break;
        case 17:
            ret = 0x2000;
            break;
        case 32:
            ret = 0x4000;
            break;
        case 35:
            ret = 0x40000;
            break;
        case 36:
            ret = 0x80000;
            break;
        case 37:
            ret = 0x100000;
            break;
        default:
            ret = id >= 38 ? 0x200000 : 0;
            break;
    }
    work->unk5C = ret;
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019114_19D14);

void func_80019178_19D78(omObjData *obj) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (i >= obj->mdlcnt) {
            break;
        }
        func_80019114_19D14((u8)obj->model[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_800191D4_19DD4);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_800192E4_19EE4);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_80019378_19F78);

void func_80019644_1A244(omObjData *obj) {
    MinigameE5848Work *work = obj->data;
    u16 start;
    u16 end;
    u16 time;
    f32 width;
    f32 height;
    f32 t;
    s16 attr;

    if (work->flags & 7) {
        work->squashTime += 2;
        if (work->flags & 2) {
            start = 60;
            end = 106;
            height = 0.6f;
            width = work->squashScale * 1.4f;
        } else {
            start = 120;
            end = 166;
            height = 0.1f;
            width = work->squashScale * 1.6f;
            if (work->squashTime >= 120 && (work->flags & 1)) {
                work->flags = (work->flags & ~1) | 4;
            }
        }
        if (work->squashTime < end) {
            if (work->squashTime <= start) {
                obj->scale.x = obj->scale.z = width;
                obj->scale.y = height;
            } else if (work->squashTime <= start + 10) {
                t = work->squashTime - start;
                obj->scale.y = t * 0.05f + 0.2;
                obj->scale.z = obj->scale.x = 1.8 - t * 0.08f;
            } else if (work->squashTime <= start + 20) {
                t = work->squashTime - (start + 10);
                obj->scale.y = 0.9 - t * 0.05f;
                obj->scale.z = obj->scale.x = t * 0.05f + 1.0;
            } else if (work->squashTime <= start + 30) {
                t = work->squashTime - (start + 20);
                obj->scale.y = t * 0.05f + 0.7;
                obj->scale.z = obj->scale.x = 1.4 - t * 0.04f;
            } else if (work->squashTime <= start + 38) {
                t = work->squashTime - (start + 30);
                obj->scale.y = 1.3 - t * 0.1f;
                obj->scale.z = obj->scale.x = t * 0.02f + 1.0;
            } else {
                t = work->squashTime - (start + 38);
                obj->scale.y = t * 0.1f + 0.3;
                obj->scale.z = obj->scale.x = 1.1 - t * 0.01f;
            }
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            work->flags &= ~7;
            work->squashTime = 0;
        }
    } else if (work->floorY != 65536.0f) {
        if (work->unk38 == 1000.0f) {
            if (obj->scale.y <= 0.5f) {
                func_80019B28_1A728(obj, 1);
            } else {
                obj->scale.y = work->height;
                obj->scale.x = obj->scale.z = (1.0f - work->height) * 2.0f + 1.0f;
            }
        }
    } else {
        work->height = obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    }
    if (work->blinkTime != 0) {
        time = work->blinkTime;
        work->blinkTime--;
        if (work->blinkTime == 0) {
            if (D_800FD7FC_FE3FC != 0) {
                work->blinkTime = time;
            } else {
                work->blinkFrame = 1;
            }
        }
        attr = (work->blinkFrame & 1) ? 0 : 4;
        func_800298A4_2A4A4(obj->model[0], 4, attr);
        if (attr != 0) {
            func_8002C6F4_2D2F4(&D_800FC834_FD434[obj->model[0]], 2);
        }
        work->blinkFrame = (work->blinkFrame + 1) & 3;
    }
    func_80019178_19D78(obj);
}

void func_80019B28_1A728(omObjData *arg0, u8 arg1) {
    func_800E1BA8_minigame_ObjData *temp_data = arg0->data;

    temp_data->unk50 |= arg1;
    temp_data->unkA8 = 0;
}

void func_80019B44_1A744(MinigameTimerC *arg0, u16 arg1, u16 arg2, u16 arg3, s16 arg4) {
    arg0->unk00 = arg1;
    arg0->unk02 = arg2;
    arg0->unk08 = 0;
    arg0->unk0C = arg3;
    arg0->unk06 = arg4;
}

s32 func_80019B70_1A770(omObjData *arg0, u16 arg1) {
    func_800E1BA8_minigame_ObjData *temp_data = arg0->data;

    return temp_data->unkDA == arg1;
}

s32 func_80019B88_1A788(func_800E1BA8_minigame_ObjData *arg0, u16 arg1) {
    return arg0->unkDA == arg1;
}

s32 func_80019B9C_1A79C(omObjData *obj, u16 motion) {
    MinigameE5848Work *work = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    u16 unk00;
    u16 unk02;
    s16 unk04;

    if (work->unk52 != 0) {
        return 0;
    }
    entry = &work->unkE8[(u16)func_80018FF0_19BF0(obj)];
    if (work->unkD0 != 0xFFFF) {
        if (entry->unk00 & 2) {
            return 0;
        }
        if (func_80019B88_1A788((func_800E1BA8_minigame_ObjData *)work, motion) != 0) {
            return 0;
        }
    }
    entry = &work->unkE8[motion];
    if ((u16)obj->motion[motion] == 0xFFFF) {
        return 0;
    }
    unk00 = entry->unk00;
    unk02 = entry->unk02;
    unk04 = entry->unk04;
    work->unkD0 = 0;
    work->unkD2 = 1;
    func_80019B44_1A744(&work->timer, unk00, motion, unk02, unk04);
    work->unkD6 = 1;
    return 1;
}

s32 func_80019CA4_1A8A4(omObjData *obj, u16 motion) {
    MinigameE5848Work *work = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;
    u16 unk00;
    u16 unk02;
    s16 unk04;

    if (work->unk52 != 0 || (entry = &work->unkE8[motion], (u16)obj->motion[motion] == 0xFFFF)) {
        return 0;
    }
    unk00 = entry->unk00;
    unk02 = entry->unk02;
    unk04 = entry->unk04;
    work->unkD0 = 0;
    work->unkD2 = 1;
    func_80019B44_1A744(&work->timer, unk00, motion, unk02, unk04);
    work->unkD6 = 1;
    return 1;
}

s32 func_80019D54_1A954(omObjData *obj, u16 motion, u16 attr) {
    MinigameE5848Work *work = obj->data;

    if (func_80019CA4_1A8A4(obj, motion) == 1) {
        func_80019E04_1AA04(obj, 0x16, attr);
        work->flags |= 0x100;
        return 1;
    }
    return 0;
}

void func_80019DC0_1A9C0(omObjData *arg0, s32 arg1, s32 arg2) {
    arg0->motion[arg2] = arg0->motion[arg1];
}

void func_80019DE0_1A9E0(omObjData *arg0, s32 arg1, s16 arg2, s16 arg3) {
    func_800E1BA8_minigame_ObjData *temp_data = arg0->data;
    func_800E1BA8_minigame_UnkE8_ObjData *temp = &temp_data->unkE8[arg1];

    temp->unk00 = arg2;
    temp->unk02 = arg3;
}

void func_80019E04_1AA04(omObjData *obj, s32 a, s32 b) {
    func_800E1BA8_minigame_ObjData *data = obj->data;
    func_800E1BA8_minigame_UnkE8_ObjData *entryA;
    func_800E1BA8_minigame_UnkE8_ObjData *entryB;
    s32 motion;
    s16 unk00;
    s16 unk02;
    s16 unk04;

    motion = obj->motion[a];
    obj->motion[a] = obj->motion[b];
    obj->motion[b] = motion;
    entryA = &data->unkE8[a];
    entryB = &data->unkE8[b];
    unk02 = entryA->unk02;
    unk00 = entryA->unk00;
    unk04 = entryA->unk04;
    entryA->unk02 = entryB->unk02;
    entryA->unk00 = entryB->unk00;
    entryA->unk04 = entryB->unk04;
    entryB->unk02 = unk02;
    entryB->unk00 = unk00;
    entryB->unk04 = unk04;
}

void func_80019E84_1AA84(omObjData *obj, u16 index, s32 dataNum, s16 attr, u16 arg4) {
    s16 motion = func_80018ACC_196CC(dataNum);
    func_800E1BA8_minigame_ObjData *data;
    func_800E1BA8_minigame_UnkE8_ObjData *entry;

    if (motion >= 0) {
        data = obj->data;
        obj->motion[index] = motion;
        entry = &data->unkE8[index];
        entry->unk00 = attr;
        entry->unk02 = arg4;
    }
}

void func_80019F0C_1AB0C(omObjData *arg0, u16 arg1, s32 arg2, s32 arg3, u16 arg4) {
    func_800E1BA8_minigame_ObjData *temp_a1;
    func_800E1BA8_minigame_UnkE8_ObjData *temp_v0_2;
    s16 temp_v0;

    temp_v0 = func_8002C8B8_2D4B8(DataRead(arg2), 0x18);
    if (temp_v0 < 0) {
        return;
    }
    temp_a1 = (func_800E1BA8_minigame_ObjData *)arg0->data;
    arg0->motion[arg1] = temp_v0;
    temp_v0_2 = &temp_a1->unkE8[arg1];
    temp_v0_2->unk00 = arg3 | 4;
    temp_v0_2->unk02 = arg4;
}

s16 func_80019FA4_1ABA4(omObjData *obj, s32 dataNum) {
    func_800E1BA8_minigame_ObjData *data = obj->data;
    s32 i;

    for (i = 0; i < obj->mtncnt; i++) {
        if (data->unkE8[i].unk08 == dataNum) {
            return data->unkE8[i].unk04;
        }
    }
    return func_80025684_26284(dataNum);
}

INCLUDE_ASM("asm/nonmatchings/19BF0", func_8001A014_1AC14);

INCLUDE_ASM("asm/nonmatchings/19BF0", func_8001A12C_1AD2C);
