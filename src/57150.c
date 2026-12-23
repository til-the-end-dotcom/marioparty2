#include "common.h"
#include "game/board.h"
#include "types.h"

typedef struct UnkProcess {
    /* 0x00 */ Vec vec1;
    /* 0x0C */ Vec vec2;
    /* 0x18 */ Vec *outVec;
    /* 0x1C */ s32 interpolationTime;
} UnkProcess;

typedef struct UnkVecStruct2 {
    Vec unk_00;
    Vec coords; //?
    Vec* unk_18;
    f32 unk_1C;
} UnkVecStruct2;

extern s32 D_800CC5E0_CD1E0[];
f32 func_800431FC_43DFC(Vec *vec_1, Vec *vec_2);

void func_80056550_57150(s16 playerNo, s16 spaceIdx, Vec* out) {
    SpaceData* space = GetSpaceData(spaceIdx);

    out->x = space->coords.x;
    out->y = space->coords.y;
    out->z = space->coords.z;
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80056594_57194);

INCLUDE_ASM("asm/nonmatchings/57150", func_8005660C_5720C);

void func_80056658_57258(Vec *arg0, Vec *arg1, Vec *arg2) {
    func_800B3200_B3E00(arg2, arg1, arg0);
    func_80042D38_43938(arg2);
}

void func_80056690_57290(s16 playerIdx, Vec* arg1) {
    Object* playerObj;

    playerObj = BoardPlayerGet(playerIdx)->player_obj;
    func_80056658_57258(&playerObj->coords, arg1, &playerObj->rot);
}

void func_800566D0_572D0(Object* arg0, s16 arg1) {
    func_80056658_57258(&arg0->coords, &GetSpaceData(arg1)->coords, &arg0->rot);
}

void func_8005670C_5730C(Vec* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
}

void func_80056728_57328(s16 playerNo) {
    func_8005670C_5730C(&BoardPlayerGet(playerNo)->player_obj->rot);
}

void func_80056754_57354(Object* obj) {
    Vec sp10;
    Vec sp20;

    func_800B3200_B3E00(&sp10, &D_800C9B80_CA780->pos, &obj->coords);
    func_800B3160_B3D60(&sp20, sp10.x, 0.0f, sp10.z);
    obj->omObj1->rot.x = -func_800431FC_43DFC(&sp10, &sp20);
    func_80056658_57258(&obj->coords, &D_800C9B80_CA780->pos, &sp10);
    obj->omObj1->rot.y = func_80042BE0_437E0(&sp10);
    obj->omObj1->rot.z = 0;
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80056800_57400);

INCLUDE_ASM("asm/nonmatchings/57150", func_80056884_57484);

s16 func_800568FC_574FC(void) {
    s32 starTotal = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        starTotal += BoardPlayerGet(i)->stars;
    }
    return starTotal;
}

s16 func_8005694C_5754C(s8 arg0) {
    u8 randByte = rand8();
    s32 chance = arg0;
    return (randByte * 99 >> 8) < chance;
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80056994_57594);

s32 func_800569B8_575B8(s16 arg0, f32 arg1) {
    Vec sp10;
    s32 var_v0;

    sp10.x = D_800F870C_F930C[arg0];
    sp10.y = 0.0f;
    sp10.z = D_800FDC94_FE894[arg0];
    
    if (!(arg1 <= func_800B33B0_B3FB0(&sp10))) {
        var_v0 = 0;
    } else {
        var_v0 = 1;
    }
    return var_v0;
}

void func_80056A3C_5763C(s16 arg0) {
    func_800576F8_582F8(D_800CC5E0_CD1E0[arg0]);
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80056A68_57668);

INCLUDE_ASM("asm/nonmatchings/57150", func_80056B78_57778);

INCLUDE_ASM("asm/nonmatchings/57150", func_80056C30_57830);

void func_80056CB4_578B4(omObjData *obj) {
    UnkProcess *temp_s0 = HuPrcCurrentGet()->user_data;
    s32 interpolationTime = temp_s0->interpolationTime;

    while (temp_s0->interpolationTime) {
        func_800B3200_B3E00(temp_s0->outVec, &temp_s0->vec2, &temp_s0->vec1);
        func_800B3240_B3E40(temp_s0->outVec, 1.0f - ((1.0f / (f32)interpolationTime) * (f32)(temp_s0->interpolationTime - 1)), temp_s0->outVec);
        func_800B31C0_B3DC0(temp_s0->outVec, temp_s0->outVec, &temp_s0->vec1);
        temp_s0->interpolationTime--;
        HuPrcVSleep();
    }

    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80056D80_57980);

INCLUDE_ASM("asm/nonmatchings/57150", func_80056E34_57A34);

static void func_80056F0C_57B0C(void) {
    UnkVecStruct2* temp_s0 = HuPrcCurrentGet()->user_data;
    f32 temp_f20 = temp_s0->unk_1C;
    Vec* temp_s1 = &temp_s0->coords;
    
    while (!(func_800B34B0_B40B0(&temp_s0->unk_00, temp_s1) < temp_f20)) {
        func_800B3200_B3E00(temp_s0->unk_18, temp_s1, &temp_s0->unk_00);
        func_80042D38_43938(temp_s0->unk_18);
        func_800B3240_B3E40(temp_s0->unk_18, temp_f20, temp_s0->unk_18);
        func_800B31C0_B3DC0(temp_s0->unk_18, temp_s0->unk_18, &temp_s0->unk_00);
        func_800B3170_B3D70(&temp_s0->unk_00, temp_s0->unk_18);
        HuPrcVSleep();
    }

    func_800B3170_B3D70(temp_s0->unk_18, &temp_s0->coords);
    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80056FD4_57BD4);

static void func_80057088_57C88(void) {
    UnkVecStruct2* temp_s0 = HuPrcCurrentGet()->user_data;
    f32 temp_f20 = temp_s0->unk_1C;
    s32 var_s1 = 0;

    while (1) {
        if (func_800B34B0_B40B0(&temp_s0->unk_00, &temp_s0->coords) < temp_f20) {
            var_s1 = 1;
        }
        func_800B3200_B3E00(temp_s0->unk_18, &temp_s0->coords, &temp_s0->unk_00);
        func_80042D38_43938(temp_s0->unk_18);
        func_800B3240_B3E40(temp_s0->unk_18, temp_f20, temp_s0->unk_18);
        func_800B31C0_B3DC0(temp_s0->unk_18, temp_s0->unk_18, &temp_s0->unk_00);
        func_800B3170_B3D70(&temp_s0->unk_00, temp_s0->unk_18);
            
        if (var_s1 != 0) {
            break;
        }
        HuPrcVSleep();
    }
    

    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/57150", func_80057150_57D50);

INCLUDE_ASM("asm/nonmatchings/57150", func_80057204_57E04);

INCLUDE_ASM("asm/nonmatchings/57150", func_800572E0_57EE0);

INCLUDE_ASM("asm/nonmatchings/57150", func_8005734C_57F4C);

INCLUDE_ASM("asm/nonmatchings/57150", func_800573AC_57FAC);

INCLUDE_ASM("asm/nonmatchings/57150", func_80057448_58048);
