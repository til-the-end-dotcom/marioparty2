#include "common.h"

typedef struct UnkSize10 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 curPlayerNo;
    /* 0x08 */ char unk_08[0x08];
} UnkSize10;

typedef struct TelopData {
    s32 unk_00;
    s32 playerNo;
    char unk_08[8];
} TelopData;

void func_8004FE88_50A88(void);
void func_8004F5E8_501E8(void);
void func_8004F7F0_503F0(s32 arg0);
void func_80050144_50D44(void);
void func_8004EE40_4FA40(omObjData *obj);

extern s16 D_800DF7C4_E03C4;
extern u8 D_800DF7C6_E03C6;
extern s16 D_800DF7C8_E03C8;
extern s16 D_800DF7CA_E03CA[];
extern omObjData* D_800DF7D0_E03D0;
extern omObjData* D_800DF7D4_E03D4;
extern GAMEMES D_800DF750_E0350;
extern u8 D_800DF7D8_E03D8;
extern s32 D_800DF944_E0544;
extern s16 D_800DF948_E0548;
extern s16 D_800DF94A_E054A;
extern s16 D_800DF94C_E054C[5];
extern s16 D_800DF956_E0556;

#include "game/gamemes.h"
#include "game/audio.h"

extern char *D_800CC090_CCC90[];
extern s8 D_800CC0A8_CCCA8[];
extern char *D_800CC0B0_CCCB0[];
extern char *D_800CC0B8_CCCB8;
extern s8 D_800CC0BC_CCCBC[];
extern s16 D_800CC0C4_CCCC4[][2];
extern GAMEMES D_800DF7E0_E03E0[3];
extern s16 D_800DF93C_E053C[3];
extern char D_800DF958_E0558[];
extern u16 D_8010163C_10223C[];
void func_8004AD34_4B934(s32);
s32 func_80060A1C_6161C(void);

void func_8004EA50_4F650(void) {
    D_800DF7C4_E03C4 = -1;
    D_800DF7C6_E03C6 = 0;
    D_800DF7C8_E03C8 = -1;
    D_800DF7CA_E03CA[0] = D_800DF7CA_E03CA[1] = -1;
    D_800DF7D0_E03D0 = NULL;
    D_800DF7D4_E03D4 = NULL;
}

void func_8004EA90_4F690(void) {
    if (D_800DF7C6_E03C6 & 0x20) {
        func_8006AE14_6BA14(&D_800DF750_E0350);
    }
    if (D_800DF7C6_E03C6 & 0x10) {
        SprKill(D_800DF7C8_E03C8);
        SprAnimKill(D_800DF7CA_E03CA[0]);
        SprAnimKill(D_800DF7CA_E03CA[1]);
    }
    if (D_800DF7D0_E03D0 != NULL) {
        omDelObj(D_800DF7D0_E03D0);
        D_800DF7D0_E03D0 = NULL;
    }
    if (D_800DF7D4_E03D4 != NULL) {
        omDelObj(D_800DF7D4_E03D4);
        D_800DF7D4_E03D4 = NULL;
    }
    D_800DF7C6_E03C6 &= ~(0x20 | 0x10);
}

void func_8004EB58_4F758(omObjData *obj) {
    s32 i;

    switch (obj->work[0]) {
        case 0:
            obj->rot.x += 30.0f;
            obj->scale.x = func_800B83C0_B8FC0(obj->rot.x) * 0.5f + 1.0f;
            for (i = 1; i <= (D_800DF944_E0544 + 1) / 10 + 1; i++) {
                SprScaleSet(D_800DF7E0_E03E0[2].strGId[D_800DF93C_E053C[2]], i, obj->scale.x, obj->scale.x);
            }
            if (obj->rot.x >= 360.0f) {
                obj->rot.x -= 360.0f;
            }
            break;
        case 1:
            for (i = 1; i <= (D_800DF944_E0544 + 1) / 10 + 1; i++) {
                func_80082488_83088(D_800DF7E0_E03E0[2].strGId[D_800DF93C_E053C[2]], i, obj->work[1]);
            }
            for (i = 1; i < 5; i++) {
                func_80082488_83088(D_800DF7E0_E03E0[0].strGId[D_800DF93C_E053C[0]], i, obj->work[1]);
                func_80082488_83088(D_800DF7E0_E03E0[1].strGId[D_800DF93C_E053C[1]], i, obj->work[1]);
            }
            obj->work[1] -= 10;
            if (obj->work[1] == 0) {
                obj->work[0] = 2;
            }
            break;
        case 2:
            func_8006AE14_6BA14(&D_800DF7E0_E03E0[0]);
            func_8006AE14_6BA14(&D_800DF7E0_E03E0[1]);
            func_8006AE14_6BA14(&D_800DF7E0_E03E0[2]);
            D_800DF7D4_E03D4 = NULL;
            omDelObj(obj);
            break;
    }
}

void func_8004EE40_4FA40(omObjData *obj) {
    s32 i;

    switch (obj->work[0]) {
        case 0:
            obj->scale.x += 0.2f;
            SprScaleSet(D_800DF7C8_E03C8, 0, obj->scale.x, obj->scale.x);
            if (obj->scale.x >= 1.0f) {
                obj->work[0] = 1;
                obj->work[1] = 12;
            }
            break;
        case 1:
            if (obj->work[3] == 6) {
                obj->work[1]--;
                for (i = 0; i < 4; i++) {
                    if (!(gPlayers[i].flags & 1)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if (!(gPlayers[i].flags & 1) && (D_8010163C_10223C[gPlayers[i].port] & 0xC000)) {
                            obj->work[0] = 2;
                        }
                    }
                } else if (obj->work[1] == 0) {
                    obj->work[0] = 2;
                }
                if (obj->work[2] == 0) {
                    SprPosSet(D_800DF7C8_E03C8, 0, 160, (s32)(func_800B83C0_B8FC0(obj->rot.x) * 5.0f + 0.5f) + 120);
                    obj->rot.x += 10.0f;
                    if (obj->rot.x >= 360.0f) {
                        obj->rot.x -= 360.0f;
                    }
                } else {
                    obj->work[2]--;
                }
            } else {
                if (obj->work[1] != 0) {
                    obj->work[1]--;
                } else if ((gPlayers[obj->work[3]].flags & 1) || (D_8010163C_10223C[gPlayers[obj->work[3]].port] & 0xC000)) {
                    obj->work[0] = 2;
                }
            }
            break;
        case 2:
            SprKill(D_800DF7C8_E03C8);
            SprAnimKill(D_800DF7CA_E03CA[0]);
            D_800DF7C8_E03C8 = -1;
            D_800DF7CA_E03CA[0] = -1;
            if (D_800DF7D4_E03D4 != NULL) {
                func_8006AE14_6BA14(&D_800DF7E0_E03E0[0]);
                func_8006AE14_6BA14(&D_800DF7E0_E03E0[1]);
                func_8006AE14_6BA14(&D_800DF7E0_E03E0[2]);
                omDelObj(D_800DF7D4_E03D4);
                D_800DF7D4_E03D4 = NULL;
            }
            D_800DF7D0_E03D0 = NULL;
            omDelObj(obj);
            break;
    }
}

void func_8004F1A4_4FDA4(void) {
    D_800DF7D8_E03D8 = 1;
}

void func_8004F1B4_4FDB4(omObjData *obj) {
    f32 scale;
    s16 alpha;
    s32 i;

    if (obj->trans.x >= -100.0f) {
        obj->trans.x -= 16.0f;
    }
    SprPosSet(D_800DF948_E0548, 0, obj->trans.x, 60);
    if (obj->work[3] != 0) {
        obj->work[3]--;
    } else {
        obj->trans.z += 16.0f;
        if (obj->trans.z >= 1000.0f) {
            obj->trans.z = 1000.0f;
        }
        obj->rot.y += 8.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
        for (i = 0; i < 5; i++) {
            alpha = (s32)obj->trans.z - i * 24;
            if (alpha > 256) {
                alpha = 256;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            scale = (obj->trans.z - i * 24) / 256.0f;
            if (scale >= 1.0f) {
                scale = 1.0f;
            }
            if (scale <= 0.0f) {
                scale = 0.0f;
            }
            obj->trans.y = func_800B83C0_B8FC0(i * 90 + obj->rot.y) * 5.0f;
            SprPosSet(D_800DF94C_E054C[i], 0, 245 - i * 40, obj->trans.y + 60.0f);
            func_80082488_83088(D_800DF94C_E054C[i], 0, alpha);
            SprScaleSet(D_800DF94C_E054C[i], 0, scale, scale);
        }
    }
    if (obj->work[2] != 0) {
        obj->work[2]--;
    } else {
        obj->scale.x += 0.05f;
        if (obj->scale.x >= 1.0f) {
            obj->scale.x = 1.0f;
            obj->rot.z += 20.0f;
            if (obj->rot.z >= 360.0f) {
                obj->rot.z -= 360.0f;
            }
        }
        SprPosSet(D_800DF750_E0350.strGId[D_800DF7C4_E03C4], 0, obj->rot.x + 80.0f, func_800B83C0_B8FC0(obj->rot.z) * 2.0f + 60.0f);
        for (i = 1; i <= D_800CC0A8_CCCA8[obj->work[0]]; i++) {
            SprScaleSet(D_800DF750_E0350.strGId[obj->work[1]], i, 1.0f, obj->scale.x);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CAC_D38AC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CBC_D38BC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CCC_D38CC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CDC_D38DC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CEC_D38EC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2CFC_D38FC);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2D0C_D390C);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2D14_D3914);

INCLUDE_RODATA("asm/nonmatchings/4F650", D_800D2D1C_D391C);

void func_8004F5E8_501E8(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i != 2) {
            if (i == 1 && D_800DF944_E0544 == 0) {
                D_800DF93C_E053C[i] = func_8006A608_6B208(&D_800DF7E0_E03E0[i], D_800CC0B0_CCCB0[2], 1, -1, -1);
            } else {
                D_800DF93C_E053C[i] = func_8006A608_6B208(&D_800DF7E0_E03E0[i], D_800CC0B0_CCCB0[i], 1, -1, -1);
            }
        } else {
            sprintf(D_800DF958_E0558, "%d", D_800DF944_E0544 + 1);
            D_800DF93C_E053C[i] = func_8006A608_6B208(&D_800DF7E0_E03E0[i], D_800DF958_E0558, 1, -1, -1);
        }
        if (D_800DF944_E0544 == 0) {
            SprPosSet(D_800DF7E0_E03E0[i].strGId[D_800DF93C_E053C[i]], 0, D_800CC0C4_CCCC4[i + 3][0], D_800CC0C4_CCCC4[i + 3][1]);
        } else {
            SprPosSet(D_800DF7E0_E03E0[i].strGId[D_800DF93C_E053C[i]], 0, D_800CC0C4_CCCC4[i][0], D_800CC0C4_CCCC4[i][1]);
        }
    }
    D_800DF7D4_E03D4 = omAddObj(-0x8000, 0, 0, -1, func_8004EB58_4F758);
    D_800DF7D4_E03D4->rot.x = 0.0f;
    D_800DF7D4_E03D4->work[0] = 0;
}

void func_8004F7F0_503F0(s32 arg0) {
    omObjData *obj;
    void *data;
    u16 files[8] = { 0x133, 0x134, 0x135, 0x136, 0x137, 0x138, 0x138, 0x139 };

    D_800DF7C8_E03C8 = SprCreate(1, 5);
    if (arg0 >= 6) {
        data = DataRead(files[arg0] | 0xA0000);
    } else {
        data = DataRead(files[gPlayers[arg0].character] | 0xA0000);
    }
    D_800DF7CA_E03CA[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_800DF7C8_E03C8, 0, D_800DF7CA_E03CA[0], 0);
    SprPrioSet(D_800DF7C8_E03C8, 0, 0x10);
    SprAttrSet(D_800DF7C8_E03C8, 0, 0x1000);
    SprPosSet(D_800DF7C8_E03C8, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0, 0, -1, func_8004EE40_4FA40);
    D_800DF7D0_E03D0 = obj;
    obj->scale.x = 0;
    obj->rot.x = 180.0f;
    obj->work[2] = 30;
    obj->work[0] = 1;
    obj->work[1] = 12;
    if (D_800DF7D4_E03D4 != NULL) {
        obj->work[1] = 24;
    }
    obj->work[3] = arg0;
    if (arg0 >= 4) {
        obj->work[3] = 4;
    }
}

s32 func_8004F9C8_505C8(void) {
    return D_800DF7C6_E03C6 & 4;
}

void func_8004F9D8_505D8(void) {
    SprKill(D_800DF7C8_E03C8);
    SprAnimKill(D_800DF7CA_E03CA[0]);
    SprAnimKill(D_800DF7CA_E03CA[1]);
    omDelObj(D_800DF7D0_E03D0);
    D_800DF7D0_E03D0 = 0;
    D_800DF7C6_E03C6 &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

void func_8004FA40_50640(s32 arg0) {
    omObjData *obj;
    void *data;
    s32 type;
    s32 i;

    if (D_800DF7C6_E03C6 & 4) {
        return;
    }
    type = func_80060A1C_6161C();
    if (type == -1 || arg0 != 0) {
        if (arg0 == 0) {
            return;
        }
        type = arg0 + 2;
    }
    D_800DF948_E0548 = SprCreate(1, 5);
    data = DataRead(0xA0162);
    D_800DF94A_E054A = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_800DF948_E0548, 0, D_800DF94A_E054A, 0);
    SprPrioSet(D_800DF948_E0548, 0, 4);
    SprAttrSet(D_800DF948_E0548, 0, 0x1000);
    SprPosSet(D_800DF948_E0548, 0, 400, 60);
    data = DataRead(0xA0163);
    D_800DF956_E0556 = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 5; i++) {
        D_800DF94C_E054C[i] = SprCreate(1, 5);
        SprAnimSet(D_800DF94C_E054C[i], 0, D_800DF956_E0556, 0);
        func_80082450_83050(D_800DF94C_E054C[i], 0, 0xFF, 0xFF, 0xFF);
        SprPrioSet(D_800DF94C_E054C[i], 0, 6);
        SprAttrSet(D_800DF94C_E054C[i], 0, 0x1000);
        SprPosSet(D_800DF94C_E054C[i], 0, 245 - i * 40, 60);
        func_80082488_83088(D_800DF94C_E054C[i], 0, 0);
        SprScaleSet(D_800DF94C_E054C[i], 0, 0.0f, 0.0f);
    }
    D_800DF7C4_E03C4 = func_8006A608_6B208(&D_800DF750_E0350, D_800CC090_CCC90[type], 0, 0, 0);
    SprPosSet(D_800DF750_E0350.strGId[D_800DF7C4_E03C4], 0, D_800CC0BC_CCCBC[type] + 80, 60);
    for (i = 1; i <= D_800CC0A8_CCCA8[type]; i++) {
        SprScaleSet(D_800DF750_E0350.strGId[D_800DF7C4_E03C4], i, 1.0f, 0.0f);
    }
    obj = omAddObj(-0x8000, 0, 0, -1, func_8004F1B4_4FDB4);
    D_800DF7D0_E03D0 = obj;
    obj->scale.x = 0.0f;
    obj->trans.x = 400.0f;
    obj->trans.z = 0.0f;
    obj->rot.x = D_800CC0BC_CCCBC[type];
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->work[0] = type;
    obj->work[1] = D_800DF7C4_E03C4;
    obj->work[2] = 15;
    obj->work[3] = 7;
    D_800DF7C6_E03C6 = 0x26;
    if (type >= 3) {
        func_8004AD34_4B934(type - 3);
    } else {
        func_8004AD34_4B934(-1);
    }
    func_8007959C_7A19C(0x3AF);
}

s32 func_8004FDD0_509D0(void) {
    return D_800DF7C6_E03C6 & (8 | 4);
}

void func_8004FDE0_509E0(void) {
    s32 i;

    SprKill(D_800DF948_E0548);
    SprAnimKill(D_800DF94A_E054A);
    for (i = 0; i < 5; i++) {
        SprKill(D_800DF94C_E054C[i]);
    }
    SprAnimKill(D_800DF956_E0556);
    omDelObj(D_800DF7D0_E03D0);
    D_800DF7D0_E03D0 = NULL;
    func_8006AE14_6BA14(&D_800DF750_E0350);
    D_800DF7C6_E03C6 &= ~0x3C;
}

void func_8004FE88_50A88(void) {
    UnkSize10 *work = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        switch (work->unk_00) {
            case 0:
                func_8004F7F0_503F0(work->curPlayerNo);
                work->unk_00++;
                break;
            case 1:
                if (D_800DF7C8_E03C8 == -1) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

Process *func_8004FF20_50B20(void) {
    Process *temp_v0;
    UnkSize10 *temp_v0_2;

    temp_v0 = omAddPrcObj(&func_8004FE88_50A88, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkSize10));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = 0;
    temp_v0_2->curPlayerNo = 6;
    return temp_v0;
}

Process *func_8004FF78_50B78(void) {
    Process *temp_v0;
    UnkSize10 *temp_v0_2;

    temp_v0 = omAddPrcObj(&func_8004FE88_50A88, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkSize10));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = 0;
    temp_v0_2->curPlayerNo = 5;
    return temp_v0;
}

void func_8004FFD0_50BD0(void) {
    s32 temp_v0;
    s32 temp_v1;
    TelopData* temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;
    while (1) {
        temp_v0 = temp_s0->unk_00;
        switch (temp_v0) {
        case 0:
            func_8007959C_7A19C(0x340);
            if (temp_s0->playerNo == 0) {
                s32 turnsRemaining = GwSystem.total_turns - GwSystem.current_turn;
                D_800DF944_E0544 = turnsRemaining;
                if (turnsRemaining >= 0) {
                    if (turnsRemaining < 5) {
                        func_8004F5E8_501E8();
                    } else if (turnsRemaining == 9) {
                        func_8004F5E8_501E8();
                    }
                }
            }
            func_8004F7F0_503F0(temp_s0->playerNo);
            temp_s0->unk_00++;
            break;
        case 1:
            if (D_800DF7C8_E03C8 == -1) {
                omDelPrcObj(NULL);
            }
            break;
        }
        HuPrcVSleep();
    }
}

Process *func_800500CC_50CCC(s32 playerNo) {
    Process *process = omAddPrcObj(func_8004FFD0_50BD0, 0, 0, 0x40);
    TelopData *work = HuMemMemoryAlloc(process->heap, sizeof(TelopData));

    process->user_data = work;
    work->unk_00 = 0;
    if (playerNo >= 0 && playerNo < 4) {
        work->playerNo = playerNo;
    } else {
        work->playerNo = 7;
    }
    return process;
}

void func_80050144_50D44(void) {
    UnkSize10 *work = HuPrcCurrentGet()->user_data;

    D_800DF944_E0544 = GwSystem.total_turns - GwSystem.current_turn;
    switch (D_800DF944_E0544) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            break;
        default:
            work->unk_00 = 1;
            break;
    }
    while (TRUE) {
        switch (work->unk_00) {
            case 0:
                func_8007959C_7A19C(0x33F);
                func_8004F5E8_501E8();
                work->unk_00++;
                break;
            case 1:
                if (D_800DF7D0_E03D0 == NULL) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

Process *func_80050218_50E18(void) {
    Process *proc;
    UnkSize10 *data;

    proc = omAddPrcObj(&func_80050144_50D44, 0, 0, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(UnkSize10));
    proc->user_data = data;
    data->unk_00 = 0;
    return proc;
}
