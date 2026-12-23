#include "common.h"
#include "game/board.h"
#include "types.h"
#include "enums.h"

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

typedef struct UnkVecStruct {
    Vec unk_00;
    Vec coords; //?
    Vec* unk_18;
    s32 unk_1C;
} UnkVecStruct;

f32 func_800431FC_43DFC(Vec *vec_1, Vec *vec_2);
void func_80056A68_57668(void);
void func_80042D38_43938(Vec *vec);
void func_800576F8_582F8(s32 arg0);
s16 func_80062CCC_638CC(void);
void func_80067040_67C40(s32 arg0, s16 arg1, s16 arg2);

extern s32 D_800CC5E0_CD1E0[];
extern s16 D_800F8D12_F9912;

extern f32 D_800CC5C0_CD1C0[][2];
f32 func_80042BE0_437E0(Vec *);
void func_80042E44_43A44(Vec *, f32);

void func_80056550_57150(s16 playerNo, s16 spaceIdx, Vec* out) {
    SpaceData* space = GetSpaceData(spaceIdx);

    out->x = space->coords.x;
    out->y = space->coords.y;
    out->z = space->coords.z;
}

void func_80056594_57194(s16 corner, s16 spaceIdx, Vec *out) {
    SpaceData *space = GetSpaceData(spaceIdx);

    out->x = space->coords.x + D_800CC5C0_CD1C0[corner][0];
    out->y = space->coords.y;
    out->z = space->coords.z + D_800CC5C0_CD1C0[corner][1];
}

void func_8005660C_5720C(s16 playerNo, s16 spaceIdx) {
    func_80056550_57150(playerNo, spaceIdx, &gPlayers[playerNo].player_obj->coords);
}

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

void func_80056800_57400(s16 playerNo1, s16 playerNo2) {
    GW_PLAYER *player1 = BoardPlayerGet(playerNo1);
    GW_PLAYER *player2 = BoardPlayerGet(playerNo2);
    s16 temp;

    temp = player1->cur_chain_index;
    player1->cur_chain_index = player2->cur_chain_index;
    player2->cur_chain_index = temp;
    temp = player1->cur_space_index;
    player1->cur_space_index = player2->cur_space_index;
    player2->cur_space_index = temp;
    temp = player1->next_chain_index;
    player1->next_chain_index = player2->next_chain_index;
    player2->next_chain_index = temp;
    temp = player1->next_space_index;
    player1->next_space_index = player2->next_space_index;
    player2->next_space_index = temp;
}

void func_80056884_57484(s16 playerNo, s16 spaceType) {
    GW_PLAYER* player = BoardPlayerGet(playerNo);
    u8 newColor;

    switch (spaceType) {
    case SPACE_BLUE:
        newColor = 1;
        break;
    case SPACE_RED:
    case SPACE_BOWSER:
        newColor = 2;
        break;
    case SPACE_NONE:
    case SPACE_HAPPENING:
    case SPACE_CHANCE_TIME:
    case SPACE_ITEM:
    case SPACE_BANK:
    case SPACE_BATTLE:
        newColor = 4;
        break;
    default:
        newColor = 0;
        break;
    }
    player->player_space_color = newColor;
}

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

s16 func_80056994_57594(void) {
    GW_SYSTEM *system = &GwSystem;

    return system->total_turns - system->current_turn + 1;
}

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

void func_80056A68_57668(void) {
    UnkProcess *work = HuPrcCurrentGet()->user_data;
    s32 time = work->interpolationTime;
    f32 diff;
    f32 step;
    f32 angle;

    angle = func_80042BE0_437E0(&work->vec1);
    diff = func_80042BE0_437E0(&work->vec2) - angle;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    step = func_800431FC_43DFC(&work->vec1, &work->vec2) / time;
    if (!(diff < 180.0f)) {
        step = -step;
    }
    angle = 0.0f;
    diff = step;
    while (work->interpolationTime != 0) {
        func_800B3170_B3D70(work->outVec, &work->vec1);
        angle += diff;
        func_80042E44_43A44(work->outVec, angle);
        work->interpolationTime--;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

Process* func_80056B78_57778(Vec* arg0, Vec* arg1, Vec* arg2, s32 arg3) {
    Process* temp_v0 = omAddPrcObj(func_80056A68_57668, 0x4001U, 0, 0x50);
    UnkVecStruct* temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkVecStruct));

    temp_v0->user_data = temp_v0_2;
    func_800B3160_B3D60(&temp_v0_2->unk_00, arg0->x, 0.0f, arg0->z);
    func_800B3160_B3D60(&temp_v0_2->coords, arg1->x, 0.0f, arg1->z);
    temp_v0_2->unk_18 = arg2;
    temp_v0_2->unk_1C = arg3;
    return temp_v0;
}

void func_80056C30_57830(s16 playerNo, s32 arg1, s16 masuAbsIndex) {
    GW_PLAYER* player = BoardPlayerGet(playerNo);
    Vec sp10;

    func_800B3200_B3E00(&sp10, &GetSpaceData(masuAbsIndex)->coords, &player->player_obj->coords);
    func_80042D38_43938(&sp10);
    func_80056B78_57778(&player->player_obj->rot, &sp10, &player->player_obj->rot, arg1);
}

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

Process *func_80056D80_57980(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime) {
    Process *interpolationProcess = omAddPrcObj(func_80056CB4_578B4, 0x4001, 0, 0x50);
    UnkProcess *temp_v0_2 = HuMemMemoryAlloc(interpolationProcess->heap, sizeof(UnkProcess));

    interpolationProcess->user_data = temp_v0_2;
    temp_v0_2->vec1 = *arg0;
    temp_v0_2->vec2 = *arg1;
    temp_v0_2->outVec = outVec;
    temp_v0_2->interpolationTime = interpolationTime;
    return interpolationProcess;
}

void func_80056E34_57A34(s16 playerNo, s32 interpolationFrameTotal) {
    Vec sp10;
    Vec sp20;
    Process *temp_s0;
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    func_80056550_57150(playerNo, func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index), &sp10);
    func_80056550_57150(playerNo, func_80054BB0_557B0(player->next_chain_index, player->next_space_index), &sp20);
    func_80056658_57258(&sp10, &sp20, &player->player_obj->rot);
    temp_s0 = func_80056D80_57980(&sp10, &sp20, &player->player_obj->coords, interpolationFrameTotal);
    HuPrcChildLink(HuPrcCurrentGet(), temp_s0);
    HuPrcChildWatch();
}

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

Process* func_80056FD4_57BD4(Vec* arg0, Vec* arg1, Vec* arg2, f32 arg3) {
    Process* temp_v0 = omAddPrcObj(func_80056F0C_57B0C, 0x4001, 0, 0x50);
    UnkVecStruct2* temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkVecStruct2));

    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = *arg0;
    temp_v0_2->coords = *arg1;
    temp_v0_2->unk_18 = arg2;
    temp_v0_2->unk_1C = arg3;
    return temp_v0;
}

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

Process* func_80057150_57D50(Vec* arg0, Vec* arg1, Vec* arg2, f32 arg3) {
    Process* temp_v0 = omAddPrcObj(func_80057088_57C88, 0x4001, 0, 0x50);
    UnkVecStruct2* temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkVecStruct2));

    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = *arg0;
    temp_v0_2->coords = *arg1;
    temp_v0_2->unk_18 = arg2;
    temp_v0_2->unk_1C = arg3;
    return temp_v0;
}

void func_80057204_57E04(s16 arg0, f32 arg1) {
    Vec sp10;
    Vec sp20;
    GW_PLAYER* temp_v0;
    Process* temp_s0;

    temp_v0 = BoardPlayerGet(arg0);
    func_80056550_57150(arg0, func_80054BB0_557B0(temp_v0->cur_chain_index, temp_v0->cur_space_index), &sp10);
    func_80056550_57150(arg0, func_80054BB0_557B0(temp_v0->next_chain_index, temp_v0->next_space_index), &sp20);
    func_80056658_57258(&sp10, &sp20, &temp_v0->player_obj->rot);
    temp_s0 = func_80056FD4_57BD4(&sp10, &sp20, &temp_v0->player_obj->coords, arg1);
    HuPrcChildLink(HuPrcCurrentGet(), temp_s0);
    HuPrcChildWatch();
}

void func_800572E0_57EE0(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (link >= 0) {
        player->cur_chain_index = link;
        player->next_chain_index = link;
    }
    if (idx >= 0) {
        player->cur_space_index = idx;
        player->next_space_index = idx + 1;
    }
}

void func_8005734C_57F4C(s16 playerNo, s16 arg1, s16 arg2) {
    GW_PLAYER* player = BoardPlayerGet(playerNo);

    if (arg1 > -1) {
        player->next_chain_index = arg1;
    }
    if (arg2> -1) {
        player->next_space_index = arg2;
    }
}

s32 func_800573AC_57FAC(void) {
    s32 ret = 0;

    _SetFlag(GwSystem.unk_1A);
    _SetFlag(0x4D);
    D_800F8D12_F9912 = 0;
    if (func_80062CCC_638CC() == 1) {
        if (_CheckFlag(0x43) != 0) {
            func_80062A70_63670(-2, 4, 0x192);
            ret = 1;
        }
    } else if (_CheckFlag(0x43) != 0) {
        func_80067040_67C40(-2, 4, 2);
        ret = 1;
    }
    return ret;
}

void func_80057448_58048(void) {
    _SetFlag(GwSystem.unk_1A);
    _SetFlag(0x4D);
    D_800F8D12_F9912 = 1;
}
