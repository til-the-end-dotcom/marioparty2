#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"

typedef struct MinigameArea {
    /* 0x00 */ char unk00[0x42];
    /* 0x42 */ s16 minX;
    /* 0x44 */ char unk44[2];
    /* 0x46 */ s16 minZ;
    /* 0x48 */ s16 maxX;
    /* 0x4A */ char unk4A[2];
    /* 0x4C */ s16 maxZ;
} MinigameArea;

typedef struct MinigameSeWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[8];
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[5];
    /* 0x57 */ s8 unk57;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 unk59;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ char unk64[0x60];
    /* 0xC4 */ s8 unkC4;
    /* 0xC5 */ s8 unkC5;
} MinigameSeWork;

extern u8 D_800BF794_C0394;
extern s32 D_800BF790_C0390;
extern s32 D_800F8FD0_F9BD0;
extern s8 D_800BF795_C0395;
extern u8 D_800BF79A_C039A;
extern f32 D_800BF79C_C039C;
extern f32 D_800BF7A0_C03A0;
extern f32 D_800BF7A4_C03A4;
extern f32 D_800BF7A8_C03A8;
extern f32 D_800BF7AC_C03AC;
extern f32 D_800BF7B0_C03B0;
extern f32 D_800BF7BC_C03BC;
extern f32 D_800BF7C0_C03C0;
extern f32 D_800BF7C4_C03C4;
extern f32 D_800BF7C8_C03C8;
extern f32 D_800BF7CC_C03CC;
extern s32 D_800BF7D0_C03D0;
extern f32 D_800BF7D4_C03D4;
extern f32 D_800BF7D8_C03D8;
extern f32 D_800BF7DC_C03DC;
extern u8 D_800BF799_C0399;
extern s16 D_800F64B8_F70B8[];
extern u8 D_800F8C50_F9850[];
extern s8 D_800FA6F0_FB2F0[];
extern s8 D_800FC898_FD498[];
extern s16 D_800FD86A_FE46A[];
extern u8 D_80102704_103304[];

void func_8002CB0C_2D70C(s16, s16, f32);
f32 func_800B3500_B4100(Vec *, Vec *);
void func_8002D9AC_2E5AC(Vec *);
f32 func_8000DA2C_E62C(f32, f32, f32, f32);
void func_8000C584_D184(MinigameSeWork *work, s32 se);
void func_8000DF74_EB74(MinigameSeWork *, f32, f32);

void func_8000CE80_DA80(s16 *, s16 *);
extern s32 D_800BF860_C0460[];
s16 func_80025384_25F84(s16 model, s16 arg1, s16 arg2, s32 arg3);
typedef struct MinigameE12B0Work {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 value;
} MinigameE12B0Work;
f32 func_8002D958_2E558(f32);
typedef struct MinigameE1370Work {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 value;
} MinigameE1370Work;
typedef struct MinigameE1510Work {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 player;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ u16 flags;
} MinigameE1510Work;
typedef struct MinigameSprModel {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} MinigameSprModel;
s16 func_80018D64_19964(s32, s32, s32);
extern MinigameSprModel *D_800F86D8_F92D8;
s16 func_80018A64_19664(s32, s32);
s16 func_80018DC0_199C0(HmfData *, s32, char *);
void func_8003E4F4_3F0F4(s16, s32, s32);
void func_80021160_21D60(s16, s32, s32);
typedef struct MinigameE1B3CWork {
    /* 0x00 */ char unk00[0xC5];
    /* 0xC5 */ s8 seNo;
} MinigameE1B3CWork;
typedef struct MinigameE23E0Work {
    /* 0x00 */ char unk00[0x58];
    /* 0x58 */ u8 index;
    /* 0x59 */ char unk59[0x1B];
    /* 0x74 */ s32 unk74[6];
} MinigameE23E0Work;
typedef struct MinigameMtxWork {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0x10];
    /* 0x18 */ f32 rotMtx[4][4];
    /* 0x58 */ f32 worldMtx[4][4];
} MinigameMtxWork;
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);
void func_800B37C0_B43C0(f32 (*)[4]);
void func_80025884_26484(f32 (*)[4], f32, f32, f32);
void func_800A3D80_A4980(void *, f32 (*)[4], f32 (*)[4]);
void func_8001B170_1BD70(f32 (*)[4], f32 (*)[4]);
void func_80030CD4_318D4(f32 (*)[4], f32 (*)[4]);
typedef struct MinigameE2E98Work {
    /* 0x000 */ char unk00[0x50];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk52[0x22];
    /* 0x074 */ f32 unk74;
    /* 0x078 */ char unk78[8];
    /* 0x080 */ omObjData *holder;
    /* 0x084 */ char unk84[0x30];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unkB8[0x10];
    /* 0x0C8 */ omObjData *held;
    /* 0x0CC */ char unkCC[0x84];
    /* 0x150 */ s32 (*releaseFunc)(omObjData *, omObjData *);
} MinigameE2E98Work;
void func_8002C628_2D228(s16, s16, char *);
void func_8003C8E0_3D4E0(s16);
void func_80007790_8390(omObjData *);
void func_8000BEB0_CAB0(omObjData *arg0, f32 arg1);
void func_8000BEBC_CABC(omObjData *arg0, f32 arg1);
void func_8000BEC8_CAC8(omObjData *arg0, f32 arg1);
void func_8000BED4_CAD4(omObjData *arg0, f32 arg1);
void func_8000BEE0_CAE0(omObjData *arg0, f32 arg1);
void func_8000BEEC_CAEC(omObjData *arg0, f32 arg1);
void func_8000BE74_CA74(omObjData *arg0, f32 arg1);
extern s16 D_800BF7E4_C03E4[][14];
s32 func_80025718_26318(s16, s16, s16);
extern s16 D_800F6090_F6C90[];
u8 func_80025684_26284(s32);
extern s32 D_800C9A70_CA670[][10];

void func_8000BCE0_C8E0(omObjData *obj, u16 index, u16 player, s32 dataNum, s32 attr, f32 speed) {
    s32 base = D_800BF860_C0460[gPlayers[player].character];
    s16 motion;

    obj->model[index] = func_80018A98_19698(dataNum, attr & ~0x11);
    motion = func_80025384_25F84(obj->model[index], 0, gPlayers[player].character, base);
    func_80025554_26154(obj->model[index], 0, gPlayers[player].character, motion);
}

void func_8000BDC4_C9C4(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 speed) {
    s16 model = func_80018A98_19698(dataNum, attr);

    obj->model[index] = model;
    func_8002CB0C_2D70C(obj->model[0], model, speed);
}

void func_8000BE38_CA38(omObjData *obj, f32 value) {
    MinigameE12B0Work *work = obj->data;

    work->value = func_8002D958_2E558(value);
}

void func_8000BE68_CA68(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk40 = value;
}

void func_8000BE74_CA74(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk38 = value;
}

void func_8000BE80_CA80(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk44 = value;
}

void func_8000BE8C_CA8C(omObjData *obj, f32 value) {
    MinigameE1370Work *work = obj->data;

    work->unk08 = value;
}

void func_8000BE98_CA98(omObjData *obj, f32 value) {
    MinigameE1370Work *work = obj->data;

    work->unk0C = value;
}

void func_8000BEA4_CAA4(omObjData *obj, f32 value) {
    MinigameE1370Work *work = obj->data;

    work->unk10 = value;
}

void func_8000BEB0_CAB0(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk48 = value;
}

void func_8000BEBC_CABC(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk34 = value;
}

void func_8000BEC8_CAC8(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk64 = value;
}

void func_8000BED4_CAD4(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk68 = value;
}

void func_8000BEE0_CAE0(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk6C = value;
}

void func_8000BEEC_CAEC(omObjData *obj, f32 value) {
    MgPlayerData *data = obj->data;

    data->unk70 = value;
}

void func_8000BEF8_CAF8(omObjData *obj, u8 flags, f32 value) {
    MinigameE1370Work *work = obj->data;

    work->flags |= flags;
    if (flags & 2) {
        work->value = value;
    }
}

void func_8000BF24_CB24(omObjData *obj, f32 speed, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    MgObjWork *work = obj->data;

    work->flags |= 8;
    work->unk14 = speed;
    work->minX = minX;
    work->minZ = minZ;
    work->maxX = maxX;
    work->maxZ = maxZ;
}

void func_8000BF54_CB54(omObjData *obj, f32 speed, f32 height, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    MgObjWork *work = obj->data;

    work->flags |= 0x10;
    work->unk14 = speed;
    work->unk98 = height;
    work->minX = minX;
    work->minZ = minZ;
    work->maxX = maxX;
    work->maxZ = maxZ;
}

void func_8000BF8C_CB8C(omObjData *obj, f32 speed, f32 radius) {
    MgObjWork *work = obj->data;

    work->flags |= 0x20;
    work->unk14 = speed;
    work->radius = radius;
}

void func_8000BFA8_CBA8(omObjData *obj, f32 speed, f32 height, f32 radius) {
    MgObjWork *work = obj->data;

    work->flags |= 0x40;
    work->unk14 = speed;
    work->unk98 = height;
    work->radius = radius;
}

void func_8000BFC8_CBC8(omObjData *obj) {
    MgPlayerData *data = obj->data;

    data->unk06 |= 0x80;
}

void func_8000BFDC_CBDC(omObjData *obj) {
    MgPlayerData *data = obj->data;

    data->unk06 |= 0x100;
}

void func_8000BFF0_CBF0(omObjData *obj) {
    MgPlayerData *data = obj->data;

    data->unk06 |= 0x200;
}

void func_8000C004_CC04(omObjData *obj) {
    MgPlayerData *data = obj->data;

    data->unk06 |= 0x400;
}

void func_8000C018_CC18(u16 arg0) {
    D_800BF794_C0394 = arg0;
}

void func_8000C024_CC24(omObjData *obj, u8 index, s8 value) {
    MgPlayerData *data = obj->data;

    data->unk00[index] = value;
}

void func_8000C038_CC38(omObjData *obj, u8 index, u8 loop) {
    if (loop == 0) {
        func_800298A4_2A4A4(obj->model[index], 4, 4);
    } else {
        func_800298A4_2A4A4(obj->model[index], 4, 0);
    }
}

s32 func_8000C098_CC98(s8 player) {
    MinigameE1510Work *work;
    s32 i;

    if (player < 0) {
        return FALSE;
    }
    for (i = 0; i < (u16)D_800F8FE0_F9BE0; i++) {
        work = D_800FC7B0_FD3B0[i]->data;
        if (work->player == player) {
            if (work->flags & 0x200) {
                return FALSE;
            }
            break;
        }
    }
    return TRUE;
}

void func_8000C11C_CD1C(omObjData *obj, s32 dataNum, s32 arg2, s32 arg3) {
    MgPlayerData *work = obj->data;

    work->unk55 = func_80018D64_19964(dataNum, arg2, arg3);
    obj->model[0] = D_800F86D8_F92D8[work->unk55].model;
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
}

void func_8000C198_CD98(omObjData *obj, u8 index, s32 dataNum, s32 animFile, char *animName, s32 attr) {
    MgPlayerData *work = obj->data;
    HmfModel *model;
    u8 anim;

    obj->model[index] = func_80018A64_19664(dataNum, attr);
    model = &D_800FC834_FD434[obj->model[index]];
    anim = func_80018DC0_199C0(model->hmf, animFile, animName);
    work->unk21[index] = anim;
    func_80029A8C_2A68C(obj->model[index]);
    func_8003E4F4_3F0F4(anim, 1, 1);
    func_8003E4F4_3F0F4(anim, 2, 2);
    func_800297E8_2A3E8(obj->model[index], 2.0f, 2.0f, 2.0f);
}

void func_8000C2A0_CEA0(omObjData *obj, u8 index, s32 dataNum, s32 arg3, s32 arg4) {
    MgPlayerData *work = obj->data;
    u8 spr = func_80018D64_19964(dataNum, arg3, arg4);

    obj->model[index] = D_800F86D8_F92D8[spr].model;
    work->unk21[index] = spr;
    HmfModelObjAttrSet(D_800F86D8_F92D8[spr].model, 0x70000000, 0x70000000);
    func_80021160_21D60(spr, 4, 4);
}

void func_8000C35C_CF5C(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->trans.x = x;
    arg0->trans.y = y;
    arg0->trans.z = z;
}

void func_8000C36C_CF6C(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->rot.x = x;
    arg0->rot.y = y;
    arg0->rot.z = z;
}

void func_8000C37C_CF7C(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->scale.x = x;
    arg0->scale.y = y;
    arg0->scale.z = z;
}

void func_8000C38C_CF8C(void) {
    D_800BF790_C0390 = 0;
}

void func_8000C398_CF98(void) {
    D_800BF790_C0390 = 2;
}

void func_8000C3A8_CFA8(void) {
    D_800BF790_C0390 = 3;
}

void func_8000C3B8_CFB8(void) {
    D_800BF790_C0390 = 1;
}

void func_8000C3C8_CFC8(void) {
    D_800F8FD0_F9BD0 = D_800BF790_C0390;
}

s32 func_8000C3DC_CFDC(s32 arg0) {
    s32 i;

    for (i = 0; i < (u16)D_800F8FE0_F9BE0; i++) {
        if ((u8)(u32)D_800FC7B0_FD3B0[i]->data == arg0) {
            return i;
        }
    }
    return D_800BF794_C0394;
}

void func_8000C43C_D03C(void) {
    u8 sp10;

    func_800B0EF0_B1AF0(&sp10, 0, sizeof(sp10));
}

void func_8000C460_D060(void) {
    D_800BF79C_C039C = 15.0f;
    D_800BF7A0_C03A0 = 0.5f;
    D_800BF7A4_C03A4 = 1.45f;
    D_800BF7A8_C03A8 = 0.15f;
    D_800BF7AC_C03AC = 7.0f;
    D_800BF7B0_C03B0 = 30.0f;
    D_800BF7D8_C03D8 = 0.5f;
    D_800BF7BC_C03BC = 3.3333333f;
    D_800BF7C0_C03C0 = 18.0f;
    D_800BF7C4_C03C4 = 13.5f;
    D_800BF7C8_C03C8 = 9.0f;
    D_800BF7CC_C03CC = 4.5f;
    D_800BF7D0_C03D0 = 0;
    D_800BF7D4_C03D4 = 1.6f;
    D_800BF7DC_C03DC = 0.14500001f;
    D_800BF795_C0395 = 1;
    D_800BF79A_C039A = 0;
}

void func_8000C56C_D16C(u8 arg0) {
    D_800BF79A_C039A = arg0;
}

void func_8000C578_D178(u8 arg0) {
    D_800BF799_C0399 = arg0;
}

void func_8000C584_D184(MinigameSeWork *work, s32 se) {
    u16 id = D_800BF7E4_C03E4[work->unk59][se];

    if (work->unkC4 != se) {
        work->unkC5 = func_80079798_7A398(id, work->unk59);
        work->unkC4 = se;
        D_800F6090_F6C90[work->unk59] = id;
    }
}

void func_8000C610_D210(MinigameSeWork *work, s32 se) {
    s8 player = work->unk59;
    s16 id = D_800BF7E4_C03E4[player][se];

    work->unkC5 = func_80079798_7A398(id, player);
    work->unkC4 = se;
    D_800F6090_F6C90[work->unk59] = id;
}

void func_8000C690_D290(void) {
    s32 i;

    for (i = 0; i < D_800FC87A_FD47A; i++) {
        MinigameE1B3CWork *work = D_800FFFD8_100BD8[i]->data;

        func_80079848_7A448(work->seNo);
    }
}

void func_8000C6FC_D2FC(omObjData *arg0, u32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5) {
    MgPlayerData *temp_s0;
    s32 var_a0;

    for (var_a0 = 0; var_a0 < arg0->mdlcnt; var_a0++) {
        arg0->model[var_a0] = 0;
    }
    arg0->data = func_80027154_27D54(sizeof(MgPlayerData), 31000);
    func_800B0EF0_B1AF0(arg0->data, 0, sizeof(MgPlayerData));
    temp_s0 = arg0->data;
    temp_s0->unkE8 = func_80027154_27D54(arg0->mtncnt * sizeof(MgPlayerMotion), 31000);
    if (D_800BF79A_C039A == 1) {
        func_8000BCE0_C8E0(arg0, 0, arg3, arg1 | arg2, arg4, 750.0f);
    } else {
        arg0->model[0] = func_80018A98_19698(arg1 | arg2, arg4);
    }
    arg0->model[1] = func_80018A64_19664((D_800BF799_C0399 != 0) ? 0xD : 1, arg5);
    func_8003C8E0_3D4E0(arg0->model[1]);
    for (var_a0 = 0; var_a0 < arg0->mtncnt; var_a0++) {
        arg0->motion[var_a0] = -1;
    }
    for (var_a0 = 0; var_a0 < 21; var_a0++) {
        temp_s0->unk104[var_a0] = 0;
    }
    for (var_a0 = 0; var_a0 < arg0->mtncnt; var_a0++) {
        temp_s0->unkE8[var_a0].unk00 = 0;
        temp_s0->unkE8[var_a0].unk02 = 0;
        temp_s0->unkE8[var_a0].unk04 = -1;
        temp_s0->unkE8[var_a0].unk08 = -1;
    }
    temp_s0->unk57 = gPlayers[arg3].port;
    arg0->func = func_80007790_8390;
    temp_s0->unk52 = 0;
    temp_s0->unkB4 = 1.0f;
    temp_s0->unk8C = 65536.0f;
    temp_s0->unkD0 = 0xFFFF;
    temp_s0->unk4C = 0.5f;
    temp_s0->unkCC = 1.0f;
    temp_s0->unk60 = 0;
    func_8000BEB0_CAB0(arg0, 60.0f);
    func_8000BEBC_CABC(arg0, 150.0f);
    func_8000BEC8_CAC8(arg0, 20.0f);
    func_8000BED4_CAD4(arg0, 30.0f);
    func_8000BEE0_CAE0(arg0, 50.0f);
    func_8000BEEC_CAEC(arg0, 40.0f);
    func_8000BE74_CA74(arg0, 1000.0f);
    temp_s0->unk9C = temp_s0->unkA0 = temp_s0->unkA4 = 0.0f;
    temp_s0->unk59 = (s8)arg3;
    temp_s0->unkC3 = -1;
    temp_s0->unkC4 = -1;
    temp_s0->unkB0 = 1.0f;
    switch (arg1 >> 16) {
        case 6:
            temp_s0->unkAC = 0.7f;
            break;
        case 4:
            temp_s0->unkAC = 0.9f;
            break;
        case 5:
            temp_s0->unkAC = 0.8f;
            break;
        default:
            temp_s0->unkAC = 1.0f;
            break;
    }
    var_a0 = gPlayers[arg3].character + 1;
    D_800BF7E4_C03E4[temp_s0->unk59][0] = var_a0 + 0x33;
    D_800BF7E4_C03E4[temp_s0->unk59][1] = var_a0 + 0x3A;
    D_800BF7E4_C03E4[temp_s0->unk59][2] = var_a0 + 0x48;
    D_800BF7E4_C03E4[temp_s0->unk59][3] = var_a0 + 0x41;
    D_800BF7E4_C03E4[temp_s0->unk59][4] = var_a0 + 0x4F;
    D_800BF7E4_C03E4[temp_s0->unk59][5] = var_a0 + 0x56;
    D_800BF7E4_C03E4[temp_s0->unk59][6] = var_a0 + 0x5D;
    D_800BF7E4_C03E4[temp_s0->unk59][7] = 0xA4;
    D_800BF7E4_C03E4[temp_s0->unk59][8] = 0xA5;
    D_800BF7E4_C03E4[temp_s0->unk59][9] = 0xA6;
    D_800BF7E4_C03E4[temp_s0->unk59][10] = var_a0 + 0x64;
    D_800BF7E4_C03E4[temp_s0->unk59][11] = var_a0 + 0x6B;
    D_800BF7E4_C03E4[temp_s0->unk59][12] = 0xAA;
    D_800BF7E4_C03E4[temp_s0->unk59][13] = 0xAC;
}

void func_8000CC74_D874(omObjData *obj, s32 model, s32 motion) {
    MgPlayerData *work = obj->data;
    s32 chr;
    s32 base;

    work->unk5A = model;
    work->unk5B = motion;
    chr = gPlayers[work->unk59].character;
    base = D_800CD438_CE038[chr][1];
    func_80025384_25F84(model, motion, chr, base | func_80025718_26318(chr, motion, 0));
}

void func_8000CD28_D928(omObjData *obj, s32 player, s32 index) {
    MgPlayerData *work = obj->data;

    work->unkF2[index] = func_80025684_26284(D_800C9A70_CA670[gPlayers[player].character][index] | D_800CD438_CE038[gPlayers[0].character][1]);
}

s32 func_8000CDC8_D9C8(omObjData *obj, s16 x, s16 z) {
    MinigameE23E0Work *work = obj->data;
    s32 sumX;
    s16 sumZ;
    u8 i;

    sumX = (x << 16) | (z & 0xFFFF);
    work->unk74[work->index++] = sumX;
    if (work->index >= 6) {
        work->index = 0;
    }
    sumZ = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->unk74[i] >> 16;
        sumZ += work->unk74[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumZ /= 6;
    return (x << 16) | (sumZ & 0xFFFF);
}

void func_8000CE80_DA80(s16 *stickX, s16 *stickY) {
    f32 x = *stickX;
    f32 y = *stickY;
    Vec dir;

    if (func_800B1830_B2430(x * x + y * y) > 60.0f) {
        dir.x = x;
        dir.y = 0.0f;
        dir.z = y;
        func_8002D9AC_2E5AC(&dir);
        *stickX = dir.x * 60.0f;
        *stickY = dir.z * 60.0f;
    }
}

void func_8000CF58_DB58(omObjData *obj) {
    MinigameE23E0Work *work = obj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        work->unk74[i] = 0;
    }
}

s16 func_8000CF84_DB84(s16 index, s16 limit, s8 x, s8 y) {
    s16 scale = 1;
    s16 dir;
    s16 diff;
    s8 sign;

    if (x == 0 && y == 0) {
        return 0;
    }
    dir = func_800B75A8_B81A8(y, x);
    if (dir < 0) {
        dir += 360;
    }
    dir /= 90;
    if (dir == D_800F8C50_F9850[index]) {
        if (++D_800FC898_FD498[index] > limit) {
            D_800FC898_FD498[index] = limit;
            D_800FA6F0_FB2F0[index] = 0;
            D_80102704_103304[index] = dir;
            D_800F64B8_F70B8[index] = 0;
            return 0;
        }
        D_800F64B8_F70B8[index]++;
        return D_800FA6F0_FB2F0[index];
    }
    D_800F64B8_F70B8[index]++;
    D_800FC898_FD498[index] = 0;
    if (D_80102704_103304[index] == dir) {
        scale = 2;
        D_800FD86A_FE46A[index] = D_800F64B8_F70B8[index];
        D_800F64B8_F70B8[index] = 0;
    }
    diff = dir - D_800F8C50_F9850[index];
    if ((diff < 0 ? -diff : diff) == 3) {
        diff = -diff;
    }
    sign = diff < 0 ? -1 : 1;
    if (sign != 0 && sign != D_800FA6F0_FB2F0[index]) {
        D_800FA6F0_FB2F0[index] = sign;
        D_800F8C50_F9850[index] = dir;
        D_800FC898_FD498[index] = 0;
        D_80102704_103304[index] = dir;
        D_800F64B8_F70B8[index] = 0;
        return 0;
    }
    D_800F64B8_F70B8[index]++;
    if (((D_800F8C50_F9850[index] + D_800FA6F0_FB2F0[index]) & 3) == dir) {
        D_800F8C50_F9850[index] = dir;
        return D_800FA6F0_FB2F0[index] * scale;
    }
    D_800FA6F0_FB2F0[index] = sign;
    D_800F8C50_F9850[index] = dir;
    D_800FC898_FD498[index] = 0;
    D_800F64B8_F70B8[index] = 0;
    return 0;
}

void func_8000D2F8_DEF8(omObjData *obj) {
    s32 model = obj->model[0];
    MinigameMtxWork *data = obj->data;

    if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f) {
        func_800B1F50_B2B50(data->rotMtx, obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        func_800B37C0_B43C0(data->rotMtx);
    }
    if (obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
        func_80025884_26484(data->rotMtx, obj->rot.x, obj->rot.y, obj->rot.z);
    }
    if (data->flags & 0x100) {
        func_800A3D80_A4980(D_800FC834_FD434[model].mtx, data->rotMtx, data->rotMtx);
    }
    func_8001B170_1BD70(data->rotMtx, data->worldMtx);
}

void func_8000D434_E034(f32 (*work)[4], f32 (*mtx)[4], Vec *pos, omObjData *obj) {
    MinigameMtxWork *data = obj->data;
    s32 model = obj->model[0];
    f32 rotX = obj->rot.x;
    f32 rotY = obj->rot.y;
    f32 rotZ = obj->rot.z;
    f32 transX = obj->trans.x;
    f32 transY = obj->trans.y;
    f32 transZ = obj->trans.z;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    if (data->flags & 0x80) {
        func_80030CD4_318D4(work, data->rotMtx);
        func_80030CD4_318D4(mtx, data->worldMtx);
    } else {
        if (transX != 0.0f || transY != 0.0f || transZ != 0.0f) {
            func_800B1F50_B2B50(work, transX, transY, transZ);
        } else {
            func_800B37C0_B43C0(work);
        }
        if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
            func_80025884_26484(work, rotX, rotY, rotZ);
        }
        if (data->flags & 0x100) {
            func_800A3D80_A4980(D_800FC834_FD434[model].mtx, work, work);
        }
        func_8001B170_1BD70(work, mtx);
    }
    pos->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    pos->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    pos->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

void func_8000D6D0_E2D0(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    vec->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

void func_8000D74C_E34C(f32 mtx[4][4], Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    v->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    v->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    v->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

void func_8000D7E0_E3E0(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
}

void func_8000D81C_E41C(omObjData *obj, f32 arg1) {
    MinigameE2E98Work *work = obj->data;
    omObjData *held;
    MinigameE2E98Work *heldWork;

    if (work->flags & 0x10) {
        held = work->held;
        heldWork = held->data;
        if (work->releaseFunc == NULL || work->releaseFunc(obj, held) != 1) {
            work->flags &= ~0x150;
            heldWork->flags &= ~0x10;
            func_800298A4_2A4A4(held->model[0], 0x4000, 0);
            func_8002C570_2D170(obj->model[0]);
            if (held->model[1] != 0) {
                func_800298A4_2A4A4(held->model[1], 4, 0);
            }
            func_80001F44_2B44(obj, held);
            work->held = NULL;
            work->unkB4 = 1.0f;
        }
    }
}

s32 func_8000D900_E500(omObjData *obj, omObjData *other) {
    MinigameE2E98Work *work = obj->data;
    MinigameE2E98Work *otherWork = other->data;

    if (!(otherWork->flags & 0x20)) {
        return FALSE;
    }
    if (otherWork->flags & 0x10) {
        return FALSE;
    }
    if (work->flags & 0x10) {
        return FALSE;
    }
    work->flags |= 0x110;
    otherWork->flags |= 0x10;
    if (otherWork->flags & 0x40) {
        work->flags |= 0x40;
    }
    work->held = other;
    otherWork->holder = obj;
    func_8002C628_2D228(other->model[0], obj->model[0], "item_hook");
    func_800298A4_2A4A4(other->model[0], 0x4000, 0x4000);
    work->unkB4 = otherWork->unk74;
    if (other->model[1] != 0) {
        func_800298A4_2A4A4(other->model[1], 4, 4);
    }
    return TRUE;
}

void func_8000D9F4_E5F4(omObjData *obj) {
    MgPlayerData *data = obj->data;

    func_8002C570_2D170(obj->model[0]);
    data->unk50 &= ~0x100;
}

f32 func_8000DA2C_E62C(f32 ax, f32 az, f32 bx, f32 bz) {
    Vec a;
    Vec b;

    a.x = ax;
    a.y = 0.0f;
    a.z = az;
    func_8002D9AC_2E5AC(&a);
    b.x = bx;
    b.y = 0.0f;
    b.z = bz;
    func_8002D9AC_2E5AC(&b);
    return func_800B3500_B4100(&b, &a);
}

s32 func_8000DA98_E698(MinigameArea *area, Vec *pos) {
    f32 minX = area->minX;
    f32 minZ = area->minZ;
    f32 maxX = area->maxX;
    f32 maxZ = area->maxZ;

    if (minX <= pos->x && minZ <= pos->z && pos->x <= maxX && pos->z <= maxZ) {
        return 1;
    }
    return 0;
}

s32 func_8000DB30_E730(MinigameArea *area, Vec *pos, f32 margin) {
    f32 maxX, minX;
    f32 maxZ, minZ;
    f32 x = pos->x;
    f32 z = pos->z;

    minX = area->minX - margin;
    minZ = area->minZ - margin;
    maxX = area->maxX + margin;
    maxZ = area->maxZ + margin;

    if ((minX <= x) & (minZ <= z)) {
        if ((x <= maxX) & (z <= maxZ)) {
            return 1;
        }
    }
    return 0;
}

s32 func_8000DC10_E810(Vec *pos, MgObjWork *work) {
    f32 x;
    f32 z;

    if (!(work->flags & 0x50)) {
        return TRUE;
    }
    x = pos->x;
    z = pos->z;
    if (work->flags & 0x10) {
        if (work->minX <= x && x <= work->maxX && work->minZ <= z && z <= work->maxZ) {
            return TRUE;
        }
    } else if (func_800B1830_B2430(x * x + z * z) <= work->radius) {
        return TRUE;
    }
    return FALSE;
}

void func_8000DCD4_E8D4(omObjData *obj, f32 x, f32 z) {
    MinigameSeWork *work = obj->data;
    s16 stickX;
    s16 stickY;
    s32 stick;
    f32 dirX;

    if (work->unk5C & 0x200) {
        work->unk4C = 0.7f;
    } else {
        work->unk4C = 0.6f;
    }
    func_80019B9C_1A79C(obj, 6);
    if (abs(D_800F870C_F930C[work->unk57]) > 8 || abs(D_800FDC94_FE894[work->unk57]) > 8) {
        stickX = D_800F870C_F930C[work->unk57];
        stickY = D_800FDC94_FE894[work->unk57];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        func_8000CE80_DA80(&stickX, &stickY);
        func_8000CDC8_D9C8(obj, stickX, stickY);
        func_8000CDC8_D9C8(obj, stickX, stickY);
        func_8000CDC8_D9C8(obj, stickX, stickY);
        func_8000CDC8_D9C8(obj, stickX, stickY);
        func_8000CDC8_D9C8(obj, stickX, stickY);
        stick = func_8000CDC8_D9C8(obj, stickX, stickY);
        stickX = stick >> 16;
        stickY = stick;
        work->rotY = func_800B75A8_B81A8(stickX, -stickY) + work->unk60;
        work->speed = D_800BF7C0_C03C0;
    } else {
        dirX = func_800B83C0_B8FC0(work->rotY);
        if (func_8000DA2C_E62C(dirX, func_800B7890_B8490(work->rotY), x, z) < 0.0f) {
            work->speed = D_800BF7C0_C03C0;
        } else {
            work->speed = -D_800BF7C0_C03C0;
        }
    }
    work->unk38 = -D_800BF7A4_C03A4 * 0.9f;
    work->flags |= 8;
}

void func_8000DF74_EB74(MinigameSeWork *work, f32 x, f32 z) {
    if (func_8000DA2C_E62C(func_800B83C0_B8FC0(work->rotY), func_800B7890_B8490(work->rotY), x, z) >= 0.0f) {
        work->speed = D_800BF7C4_C03C4;
    } else {
        work->speed = -D_800BF7C4_C03C4;
    }
    work->flags |= 8;
    func_8000C584_D184(work, 7);
}

void func_8000E030_EC30(omObjData *a, omObjData *b) {
    void *bData = b->data;

    func_8000DF74_EB74(a->data, a->trans.x - b->trans.x, a->trans.z - b->trans.z);
    func_8000DF74_EB74(bData, b->trans.x - a->trans.x, b->trans.z - a->trans.z);
}
