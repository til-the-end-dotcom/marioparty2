#include "common.h"
#include "game/board.h"
#include "game/hmfman.h"
#include "game/audio.h"

typedef struct UnkSharedBoard {
    s32 playerNo;
    s32 unk_04;
    char unk_08[8];
} UnkSharedBoard;

typedef struct UnkCoinProc {
    /* 0x00 */ s32  playerNo;
    /* 0x04 */ s32  state;
    /* 0x08 */ s32  unk_08;    // item ID; also indexes D_8010197C texture table
    /* 0x0C */ char unk_0C[4];
} UnkCoinProc;

extern u16 D_8010163C_10223C[4];
extern u8 D_800DF646_E0246;
extern UnkDiceRelated D_800DF4C0_E00C0[5];
extern u8 D_800DF644_E0244;
extern f32 D_800DF640_E0240;
extern u8 D_800DF63C_E023C;
extern u8 D_800DF63D_E023D;
extern u8 D_800DF63F_E023F;
extern u8 D_800DF645_E0245;

s32 func_80047E70_48A70(s32 arg0);
s32 func_80046D2C_4792C(s32 arg0);
void func_80046E94_47A94(s32 arg0);
void func_80046EFC_47AFC(s32 arg0);
void func_80047A50_48650(s32 arg0);
static void func_80047EC0_48AC0(void);
static void func_80048860_49460(void);
static void func_80048E80_49A80(void);
static void func_80049090_49C90(void);
static void func_800491F0_49DF0(void);
static void func_800495E4_4A1E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void func_80049800_4A400(void);
static void func_80049760_4A360(void);

static void func_80048AA8_496A8(void);
extern s8 D_800DF63E_E023E;
void func_800479E4_485E4(s32 arg0);
void func_80059120_59D20(Object* arg0, f32 arg1, f32 arg2);
void func_80047BB8_487B8(s32 arg0);
void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4) ;
void func_800537F8_543F8(Vec* arg0, f32* arg1);
void func_80046308_46F08(s32 arg0);
s16 func_80062CCC_638CC(void);
f32 func_80052E5C_53A5C(void);
void func_80045B40_46740(omObjData *arg0);
void func_80045F54_46B54(omObjData *arg0);
extern u8 D_800DF647_E0247;
extern s32 D_800CBC90_CC890[6];
extern s32 D_800CBCA8_CC8A8[6];
void func_800456BC_462BC(omObjData *arg0);
typedef struct UnkDice2 {
    s32 unk0;
    s32 unk4;
} UnkDice2;
extern s16 D_800CBCC0_CC8C0[3][2];
extern f32 D_800CA02C_CAC2C;
typedef struct UnkSharedBoard2 {
    char unk_00[0xC];
    Vec unk_0C;
} UnkSharedBoard2;
Process *func_80056D80_57980(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime);
void func_80059158_59D58(Object*);

void func_80045650_46250(s32 arg0) {
    UnkDiceRelated* temp_s0;

    temp_s0 = &D_800DF4C0_E00C0[arg0];
    if ((temp_s0->unk28 == -1) && (temp_s0->dice->work[0] == 1)) {
        temp_s0->unk28 = func_8007959C_7A19C(0x314);
    }
}

void func_800456BC_462BC(omObjData *arg0) {
    UnkDiceRelated *entry;
    f32 base;
    f32 scale;
    f32 decay;
    s32 i;

    entry = &D_800DF4C0_E00C0[arg0->work[3]];
    if (D_800DF63D_E023D == 1) {
        base = 1.0f;
    } else {
        base = 0.1f;
    }

    switch (arg0->work[0]) {
        case 0:
            if (D_800FDC9C_FE89C != 0) {
                return;
            }
            arg0->trans.y = gPlayers[arg0->work[3]].player_obj->coords.y + D_800DF640_E0240;

            scale = (func_800B83C0_B8FC0(arg0->work[1] * 2) * entry->unk48 * base) + base;
            arg0->scale.x = arg0->scale.y = arg0->scale.z = scale;

            if (D_800DF647_E0247 == 0) {
                arg0->rot.y += 22.5f;
            } else {
                arg0->rot.y -= 22.5f;
            }
            arg0->work[1] += 25;
            arg0->work[1] %= 180;

            decay = entry->unk48 - 0.05;
            entry->unk48 = decay;
            if (decay <= 0.0f) {
                entry->unk48 = 0.0f;
                arg0->scale.x = arg0->scale.y = arg0->scale.z = base;
                arg0->work[1] = 0;
                arg0->work[0] = 1;

                if (D_800DF63D_E023D == 1) {
                    for (i = 0; i < 4; i++) {
                        if (D_800DF4C0_E00C0[i].unk28 != -1) {
                            break;
                        }
                    }
                    
                    if (i == 4) {
                        if (GwSystem.current_board_index == 8) {
                            entry->unk28 = func_8007959C_7A19C(830);
                        } else {
                            entry->unk28 = func_8007959C_7A19C(788);
                        }
                        return;
                    }
                    entry->unk28 = D_800DF4C0_E00C0[i].unk28;
                } else if ((entry->unk2A == 0) && (D_800DF63D_E023D != 3) &&
                           (entry->unk_0A != 5) && (D_800DF63D_E023D != 4) &&
                           (D_800DF644_E0244 != 0)) {
                    entry->unk28 = func_8007959C_7A19C(788);
                    return;
                }
            }
            break;

        case 1:
            if (D_800FDC9C_FE89C == 0) {
                arg0->trans.y = gPlayers[arg0->work[3]].player_obj->coords.y
                              + D_800DF640_E0240
                              + (func_800B83C0_B8FC0(arg0->work[1] * 2) * 10.0f * base);
                arg0->work[1] += 5;
                arg0->work[1] %= 180;
                return;
            }
            break;

        case 2:
            D_800CA02C_CAC2C = entry->unk48;
            HmfModelObjAttrSet(*arg0->model, 0x22000, 0x20000);
            func_8002AC10_2B810(*arg0->model, entry->unk40, entry->unk44, 2);
            if (D_800FDC9C_FE89C == 0) {
                entry->unk48 += 39.0f;
                entry->unk40 += 0.05f;
                entry->unk44 = ((10.0f - entry->unk44) / 30.0f) + entry->unk44;
                if (entry->unk40 > 1.0f) {
                    func_80047A50_48650(arg0->work[3]);
                }
            }
            break;
    }
}

void func_80045B40_46740(omObjData *arg0) {
    UnkDiceRelated *entry;
    Vec pos;
    f32 pos2d[2];
    u32 roll;

    entry = &D_800DF4C0_E00C0[arg0->work[3]];

    if ((arg0->work[0] == 0) && (D_800FDC9C_FE89C == 0)) {
        arg0->scale.x = (func_800B83C0_B8FC0(arg0->rot.x) * arg0->scale.z) + 1.0f;
        arg0->rot.x += 20.0f;
        if (arg0->rot.x >= 360.0f) {
            arg0->rot.x -= 360.0f;
        }
        arg0->scale.z -= 0.15;
        if (arg0->scale.z <= 0.0f) {
            arg0->scale.x = 1.0f;
            arg0->work[0] = 1;
        }
    }

    SprScaleSet(entry->sprites[arg0->work[1]], 0, arg0->scale.x / 2.0f, arg0->scale.x / 2.0f);
    SprScaleSet(entry->sprites[arg0->work[1]], 1, arg0->scale.x / 2.0f, arg0->scale.x / 2.0f);

    if (entry->unk_00 == 0) {
        roll = arg0->work[1];
        func_800822A8_82EA8(entry->sprites[roll], 0, entry->rollValue[roll] % 10, 0);
        func_8008225C_82E5C(entry->sprites[arg0->work[1]], 0, 1);

        roll = arg0->work[1];
        func_800822A8_82EA8(entry->sprites[roll], 1, entry->rollValue[roll] / 10, 0);
        func_8008225C_82E5C(entry->sprites[arg0->work[1]], 1, 1);
    }

    pos.x = gPlayers[arg0->work[3]].player_obj->coords.x;
    pos.y = gPlayers[arg0->work[3]].player_obj->coords.y + D_800DF640_E0240 + arg0->trans.y;
    pos.z = gPlayers[arg0->work[3]].player_obj->coords.z;
    func_800537F8_543F8(&pos, pos2d);

    SprPosSet(entry->sprites[arg0->work[1]], 0, pos2d[0], pos2d[1] - 8.0f);

    if ((pos2d[0] >= 0.0f) && (pos2d[0] <= 320.0f) &&
        (pos2d[1] >= 0.0f) && (pos2d[1] <= 240.0f)) {
        func_800495E4_4A1E4(arg0->work[3], arg0->work[1], 160,
                                         120 - (s32)(func_80052E5C_53A5C() * 24.0f));
    }
}

void func_80045F54_46B54(omObjData *arg0) {
    UnkDiceRelated *entry;
    Vec pos;
    f32 pos2d[2];
    s8 roll;

    entry = &D_800DF4C0_E00C0[arg0->work[3]];

    if ((arg0->work[0] == 0) && (D_800FDC9C_FE89C == 0)) {
        arg0->scale.x = (func_800B83C0_B8FC0(arg0->rot.x) * arg0->scale.z) + 1.0f;

        arg0->rot.x += 20.0f;
        if (arg0->rot.x >= 360.0f) {
            arg0->rot.x -= 360.0f;
        }

        arg0->scale.z -= 0.05;
        if (arg0->scale.z <= 0.0f) {
            arg0->scale.x = 1.0f;
            arg0->work[0] = 1;
        }
    }

    SprScaleSet(entry->sprites[entry->rollValueIdx], 0, arg0->scale.x, arg0->scale.x);

    if (entry->unk_00 == 0) {
        roll = entry->rollValueIdx;
        func_800822A8_82EA8(entry->sprites[roll], 0, entry->rollValue[roll], 0);
        func_8008225C_82E5C(entry->sprites[entry->rollValueIdx], 0, 1);
    }

    pos.x = gPlayers[arg0->work[3]].player_obj->coords.x;
    pos.y = gPlayers[arg0->work[3]].player_obj->coords.y + D_800DF640_E0240 + arg0->trans.y;
    pos.z = gPlayers[arg0->work[3]].player_obj->coords.z;
    func_800537F8_543F8(&pos, pos2d);

    SprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d[0], pos2d[1]);
}

void func_800461C8_46DC8(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < DICE_TOTAL; j++) {
            D_800DF4C0_E00C0[i].rollValue[j] = 0;
            D_800DF4C0_E00C0[i].predecidedRollValue[j] = 0;
        }
    }
    D_800DF646_E0246 = 0;
}

void func_80046238_46E38(void) {
    UnkDiceRelated *entry;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        entry = &D_800DF4C0_E00C0[i];

        for (j = 0; j < DICE_TOTAL; j++) {
            entry->sprites[j] = -1;
            entry->predecidedRollValue[j] = 0;
        }

        entry->rollValueIdx = 0;
        entry->unk_16 = -1;
        entry->unk_18 = -1;
        entry->unk_30 = NULL;
        entry->unk_26 = -1;
        entry->unk_14 = -1;
        entry->unk_0C = 0;
        entry->dice = NULL;
        entry->unk_38 = NULL;
        entry->omObj = NULL;
        entry->unk_0B = 0;
        entry->unk_00 = 0;
        entry->unk28 = -1;
        entry->unk2A = 0;
        entry->unk_09 = -1;
    }

    D_800DF63D_E023D = 0;
    D_800DF63E_E023E = 1;
    D_800DF640_E0240 = 25.0f;
    D_800DF644_E0244 = 1;
    D_800DF645_E0245 = 1;
}



void func_80046308_46F08(s32 arg0) {
    s32 files[9] = { 0xA00DB, 0xA00DC, 0xA0199, 0xA0198, 0xA000B, 0xA000C, 0xA000D, 0xA00DD, 0xA00DC };
    UnkDiceRelated *dice = &D_800DF4C0_E00C0[arg0];
    void *data;
    s32 i;

    if (dice->unk_00 != 0) {
        data = DataRead(files[dice->unk_00 - 1]);
        dice->unk_14 = SprAnimRead(data);
        dice->unk_0C = 1;
        DataClose(data);
    } else if (arg0 != 0 && D_800DF4C0_E00C0[0].unk_14 != -1) {
        dice->unk_14 = D_800DF4C0_E00C0[0].unk_14;
        D_800DF4C0_E00C0[0].unk_0C++;
    } else if (dice->rollValueIdx == 0 || D_800DF645_E0245 == 1) {
        data = DataRead(0xA0008);
        dice->unk_14 = SprAnimRead(data);
        dice->unk_0C = 1;
        DataClose(data);
    }
    dice->sprites[dice->rollValueIdx] = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(dice->sprites[dice->rollValueIdx], i, dice->unk_14, 0);
        SprPrioSet(dice->sprites[dice->rollValueIdx], i, 0x4000);
        SprAttrSet(dice->sprites[dice->rollValueIdx], i, 0x9000);
        func_8008221C_82E1C(dice->sprites[dice->rollValueIdx], i, 0.0f);
        SprScaleSet(dice->sprites[dice->rollValueIdx], i, 0.0f, 0.0f);
        if (dice->unk_00 == 0) {
            func_800822A8_82EA8(dice->sprites[dice->rollValueIdx], i, 0, 0);
        }
        func_8008225C_82E5C(dice->sprites[dice->rollValueIdx], i, 1);
    }
    dice->unk_0B = 1;
}

void func_8004655C_4715C(s32 arg0) {
    UnkDiceRelated *entry;
    omObjData *obj;
    Vec pos;
    f32 pos2d[2];
    s8 roll;

    entry = &D_800DF4C0_E00C0[arg0];

    if (entry->rollValue[entry->rollValueIdx] != 0 || entry->unk_00 != 0) {
        if ((entry->dice == NULL) || (entry->dice->work[0] == 2)) {
            pos.x = gPlayers[arg0].player_obj->coords.x;
            pos.y = gPlayers[arg0].player_obj->coords.y + D_800DF640_E0240;
            pos.z = gPlayers[arg0].player_obj->coords.z;
            func_800537F8_543F8(&pos, pos2d);

            if (entry->sprites[entry->rollValueIdx] == -1) {
                func_80046308_46F08(arg0);
                entry->unk_0B = 0;
            } else {
                roll = entry->rollValueIdx;
                func_800822A8_82EA8(entry->sprites[roll], 0, entry->rollValue[roll], 0);
                SprPrioSet(entry->sprites[entry->rollValueIdx], 0, 0x4000);
                func_8008225C_82E5C(entry->sprites[entry->rollValueIdx], 0, 1);
            }

            if ((func_80062CCC_638CC() == 0) && (D_800DF63D_E023D == 0)) {
                func_800495E4_4A1E4(arg0, entry->rollValueIdx, pos2d[0], pos2d[1] - 8.0f);
            } else {
                SprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d[0], pos2d[1]);
            }

            if ((pos2d[0] >= 0.0f) && (pos2d[0] <= 320.0f) &&
                (pos2d[1] >= 0.0f) && (pos2d[1] <= 240.0f)) {
                SprPosSet(entry->sprites[entry->rollValueIdx], 0, 160,
                                    120 - (s32)(func_80052E5C_53A5C() * 24.0f));
            }

            SprAttrReset(entry->sprites[entry->rollValueIdx], 0, 0x8000);

            if (entry->omObj == NULL) {
                if ((func_80062CCC_638CC() == 0) && (D_800DF63D_E023D == 0)) {
                    obj = omAddObj(-0x8000, 0, 0, -1, func_80045B40_46740);
                    entry->omObj = obj;
                    obj->scale.z = 3.0f;
                    obj->work[1] = entry->rollValueIdx;
                } else {
                    obj = omAddObj(-0x8000, 0, 0, -1, func_80045F54_46B54);
                    entry->omObj = obj;
                    obj->scale.z = 1.0f;
                }
                obj->work[0] = 0;
                obj->work[3] = arg0;
                obj->scale.x = 0.0f;
                obj->rot.x = 270.0f;
                obj->trans.y = 0.0f;
            }
        }
    }
}

void func_80046918_47518(s32 arg0) {
    UnkDiceRelated *entry = &D_800DF4C0_E00C0[arg0];
    s8 forcedRoll;
    s32 i;

    if (entry->unk_0B == 0) {
        if (entry->rollValueIdx == 0) {
            func_80046D2C_4792C(arg0);
        }
    }

    entry->unk_0B = 0;

    if (D_800DF63D_E023D == 2) {
        entry->unk_00 = (rand8() % 3) + 1;
        if (entry->unk_00 != 1) {
            entry->unk_00 = 2;
        }
    } else if (D_800DF63D_E023D == 5) {
        entry->unk_00 = (rand8() % 3) + 8;
        if (entry->unk_00 != 9) {
            entry->unk_00 = 8;
        }
    } else if (D_800DF63D_E023D == 3) {
        if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
            entry->unk_01 = entry->unk_00 = entry->predecidedRollValue[entry->rollValueIdx];
            entry->predecidedRollValue[entry->rollValueIdx] = 0;
        } else {
            entry->unk_01 = entry->unk_00 = (rand8() % 6) + 3;
            if (entry->unk_00 != 3) {
                entry->unk_01 = entry->unk_00 = 4;
            }
        }
    } else if (D_800DF63D_E023D == 4) {
        entry->unk_01 = entry->unk_00 = (rand8() % 3) + 5;
    } else if (D_800DF63D_E023D == 1) {
        do {
            if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
                entry->rollValue[entry->rollValueIdx] = entry->predecidedRollValue[entry->rollValueIdx];
                entry->predecidedRollValue[entry->rollValueIdx] = 0;
            } else {
                entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
            }

            for (i = 0; i < 5; i++) {
                if (i == arg0) {
                    continue;
                }
                if (D_800DF4C0_E00C0[i].rollValue[D_800DF4C0_E00C0[i].rollValueIdx] == entry->rollValue[entry->rollValueIdx]) {
                    break;
                }
            }
        } while (i != 5);
    } else {
        switch (entry->unk_0A) {
            case 0:
            case 1:
            case 2:
            case 4:
                forcedRoll = entry->predecidedRollValue[entry->rollValueIdx];
                if (forcedRoll != 0) {
                    entry->rollValue[entry->rollValueIdx] = forcedRoll;
                    entry->predecidedRollValue[entry->rollValueIdx] = 0;
                } else {
                    entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
                }
                break;

            case 3:
                entry->rollValue[entry->rollValueIdx] = (rand8() % 3) + 1;
                break;

            case 5:
                entry->rollValue[entry->rollValueIdx] = 0;
                break;
        }
    }

    func_8004655C_4715C(arg0);
}

void func_80046CD8_478D8(s32 arg0) {
    UnkDiceRelated* dice = &D_800DF4C0_E00C0[arg0];

    if (dice->omObj != NULL) {
        omDelObj(dice->omObj);
        dice->omObj = NULL;
    }
}

s32 func_80046D2C_4792C(s32 arg0) {
    s32 count = 0;
    UnkDiceRelated *entry = &D_800DF4C0_E00C0[arg0];
    s32 i;

    entry->unk_00 = 0;
    for (i = 0; i < DICE_TOTAL; i++) {
        if (entry->sprites[i] != -1) {
            count++;
            SprKill(entry->sprites[i]);
            entry->sprites[i] = -1;
        }
    }

    if (entry->unk_14 != -1) {
        if (entry->unk_0C != 0) {
            entry->unk_0C--;
            if (entry->unk_0C == 0) {
                SprAnimKill(entry->unk_14);
                entry->unk_14 = -1;
            }
        }
        count++;
    }

    if (entry->omObj != NULL) {
        omDelObj(entry->omObj);
        entry->omObj = NULL;
        count++;
    }

    return count;
}

void func_80046E2C_47A2C(s32 arg0) {
    UnkDiceRelated* dice = &D_800DF4C0_E00C0[arg0];

    dice->rollValue[dice->rollValueIdx]--;
    if (dice->rollValue[dice->rollValueIdx] <= 0) {
        func_80046D2C_4792C(arg0);
    }
}

void func_80046E94_47A94(s32 arg0) {
    if (D_800DF4C0_E00C0[arg0].unk_16 != -1) {
        func_800298A4_2A4A4(D_800DF4C0_E00C0[arg0].unk_16, 4, 4);
    }
}

void func_80046EDC_47ADC(s32 arg0) {
    D_800DF644_E0244 = 0;
    func_80046E94_47A94(arg0);
}

void func_80046EFC_47AFC(s32 arg0) {
    if (D_800DF644_E0244 != 0) {
        if (D_800DF4C0_E00C0[arg0].unk_16 != -1) {
            func_800298A4_2A4A4(D_800DF4C0_E00C0[arg0].unk_16, 4, 0);
        }
    }
}

void func_80046F50_47B50(s32 arg0) {
    D_800DF644_E0244 = 1;
    func_80046EFC_47AFC(arg0);
}

void func_80046F74_47B74(s32 arg0, s8 arg1) {
    D_800DF4C0_E00C0[arg0].unk_09 = arg1;
}

s16 func_80046F98_47B98(s32 arg0) {
    UnkDiceRelated *entry;
    omObjData *dice;
    f32 chance;
    s8 mode;
    s8 val;
    s16 sound;
    s32 rot;
    s32 tile;
    s32 i;
    s16 ret;
    s32* temp;

    D_800DF647_E0247 = 0;
    entry = &D_800DF4C0_E00C0[arg0];
    
    if (entry->unk_16 != -1) {
        return -1;
    }
    
    if (entry->rollValueIdx == 0) {
        func_80046D2C_4792C(arg0);
    }

    if (entry->unk_09 != -1) {
        entry->unk_0A = entry->unk_09;
        entry->unk_09 = -1;
    } else {
        entry->unk_0A = 0;
        if (_CheckFlag(0x3) != 0) {
            entry->unk_0A = 3;
            _ClearFlag(0x3);
        }
        if (D_800DF645_E0245 == 2) {
            entry->unk_0A = 2;
        } else if (D_800DF645_E0245 == 3) {
            entry->unk_0A = 4;
            if (entry->rollValueIdx == 0) {
                if (arg0 != 4) {
                    if (D_800DF646_E0246 != 0) {
                        chance = 6.0f;
                    } else {
                        chance = 30.0f;
                    }
                    if (func_8005A358_5AF58(chance) == 0) {
                        val = (rand8() % 10) + 1;
                        entry->predecidedRollValue[1] = val;
                        entry->predecidedRollValue[0] = val;
                        D_800DF647_E0247 = 1;
                    }
                }
            }
        }
        if (_CheckFlag(0x4) != 0) {
            entry->unk_0A = 5;
        }
    }

    entry->unk_16 = Hu3DModelCreate(DataRead(D_800CBC90_CC890[entry->unk_0A]), 0x6A9);
    func_80029EDC_2AADC(entry->unk_16, 1);
    func_800297E8_2A3E8(entry->unk_16, 0.0f, 0.0f, 0.0f);
    HmfModelObjAttrSet(entry->unk_16, 0x20000, 0x20000);

    if (entry->unk_0A != 5) {
        entry->unk_2C = DataRead(D_800CBCA8_CC8A8[entry->unk_0A]);
        entry->unk_1A[0] = func_8003D8F0_3E4F0(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_2C, 0, "tile01_DEF");
        entry->unk_1A[1] = func_8003DBE8_3E7E8(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile02_DEF");
        entry->unk_1A[2] = func_8003DBE8_3E7E8(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile03_DEF");
        entry->unk_1A[3] = func_8003DBE8_3E7E8(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile04_DEF");
        entry->unk_1A[4] = func_8003DBE8_3E7E8(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile06_DEF");
        entry->unk_1A[5] = func_8003DBE8_3E7E8(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile10_DEF");

        tile = rand8() % 10;
        rot = rand8() & 3;
        for (i = 0; i < 6; i++) {
            if ((entry->unk_0A < 3)) {
                if ((entry->unk_0A >= 0)) {
                    func_8003E52C_3F12C(entry->unk_1A[i], rot);
                }
            }
            func_8003E560_3F160(entry->unk_1A[i], tile);
        }
    } else {
        entry->unk_2C = NULL;
        for (i = 0; i < 6; i++) {
            entry->unk_1A[i] = -1;
        }
        func_80029E80_2AA80(entry->unk_16, 0, 2);
    }

    func_80029A8C_2A68C(entry->unk_16);
    func_8002A00C_2AC0C(entry->unk_16);

    dice = omAddObj(-0x8000, 1, 1, -1, func_800456BC_462BC);
    entry->dice = dice;
    *dice->model = entry->unk_16;
    omSetStatBit(dice, 0xA0);

    dice->trans.x = gPlayers[arg0].player_obj->coords.x;
    dice->trans.y = gPlayers[arg0].player_obj->coords.y + D_800DF640_E0240;
    dice->trans.z = gPlayers[arg0].player_obj->coords.z;

    if (D_800DF647_E0247 == 0) {
        dice->rot.y = -90.0f;
    } else {
        dice->rot.y = 90.0f;
    }
    dice->scale.z =
    dice->scale.y =
    dice->scale.x =
    dice->rot.x =
    dice->rot.z = 0.0f;
    dice->work[0] = 0;
    dice->work[1] = 0x87;
    dice->work[2] = 0;
    dice->work[3] = arg0;

    entry->unk48 = 1.0f;
    entry->unk40 = 0.0f;
    entry->unk44 = 1.0f;

    D_800DF63D_E023D = 0;
    ret = -1;
    switch (entry->unk_0A) {
        case 0:
            if (D_800DF63D_E023D != 4) {
                ret = func_8007959C_7A19C(0x31A);
            } else {
                func_8007959C_7A19C(0x34B);
            }
            break;
        case 1:
            func_8007959C_7A19C(0x31A);
            break;
        case 2:
            func_8007959C_7A19C(0x357);
            break;
        case 3:
            func_8007959C_7A19C(0x31A);
            break;
        case 4:
            func_8007959C_7A19C(0x358);
            break;
        case 5:
            func_8007959C_7A19C(0x356);
            break;
        default:
            func_8007959C_7A19C(0x34B);
            break;
    }

    return ret;
}

void func_80047580_48180(s32 arg0, s32 arg1, s32 arg2, char *arg3[]) {
    UnkDiceRelated *entry = &D_800DF4C0_E00C0[arg0];
    omObjData *dice;
    f32 height;
    s32 i;

    if (entry->unk_16 == -1) {
        if (D_800DF63D_E023D == 1) {
            D_800DF640_E0240 = 250.0f;
        } else {
            D_800DF640_E0240 = 25.0f;
        }

        func_80046D2C_4792C(arg0);
        entry->unk_0A = 0;

        entry->unk_16 = Hu3DModelCreate(DataRead(arg1), 0x6A9);
        func_80029EDC_2AADC(entry->unk_16, 1);
        func_800297E8_2A3E8(entry->unk_16, 0.0f, 0.0f, 0.0f);
        HmfModelObjAttrSet(entry->unk_16, 0x20000, 0x20000);
        
        
        if (arg2 != -1) {
            entry->unk_2C = DataRead(arg2);
        } else {
            entry->unk_2C = NULL;
        }

        for (i = 0; i < 6; i++) {
            if (arg3[i] != 0) {
                if (i == 0) {
                    entry->unk_1A[0] = func_8003D8F0_3E4F0(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_2C, 0, arg3[0]);
                } else {
                    entry->unk_1A[1] = func_8003DBE8_3E7E8(D_800FC834_FD434[entry->unk_16].hmf, entry->unk_1A[0], 0, arg3[i]);
                }
            } else {
                entry->unk_1A[i] = -1;
            }
        }

        func_80029A8C_2A68C(entry->unk_16);
        func_8002A00C_2AC0C(entry->unk_16);
        D_800DF647_E0247 = 0;

        dice = omAddObj(-0x8000, 1, 1, -1, func_800456BC_462BC);
        entry->dice = dice;
        dice->model[0] = entry->unk_16;
        omSetStatBit(dice, 0xA0);
        dice->trans.x = gPlayers[arg0].player_obj->coords.x;
        dice->trans.y = gPlayers[arg0].player_obj->coords.y + D_800DF640_E0240;
        dice->trans.z = gPlayers[arg0].player_obj->coords.z;
        dice->rot.y = -90.0f;
        dice->scale.z =
        dice->scale.y =
        dice->scale.x =
        dice->rot.x =
        dice->rot.z = 0.0f;
        dice->work[0] = 0;
        dice->work[1] = 0x87;
        dice->work[2] = 0;
        dice->work[3] = arg0;

        entry->unk48 = 1.0f;
        entry->unk40 = 0.0f;
        entry->unk44 = 1.0f;

        func_8007959C_7A19C(0x34B);
    }
}

void func_80047868_48468(s32 arg0, s32 arg1) {
    char* anims[6] =  {"donkeyxi_DEF", "starxi_DEF", NULL, NULL, NULL, NULL};
    s32 files[2];

    files[0] = 0xA00D8;
    files[1] = 0xA00D9;
    func_80047580_48180(arg0, 0xA00D7, files[arg1], anims);
    D_800DF63D_E023D = 2;
    D_800DF63C_E023C = arg1;
}

void func_80047908_48508(s32 arg0) {
    char* anims[6] =  {"donkeyxi_DEF", "starxi_DEF", NULL, NULL, NULL, NULL};

    func_80047580_48180(arg0, 0xA00D7, 0xA00DA, anims);
    D_800DF63D_E023D = 5;
}

void func_80047978_48578(s32 arg0) {
    char* anims[6] =  {NULL, NULL, NULL, NULL, NULL, NULL};

    func_80047580_48180(arg0, 0xA0193, -1, anims);
    D_800DF63D_E023D = 3;
}

void func_800479E4_485E4(s32 arg0) {
    char* anims[6] =  {NULL, NULL, NULL, NULL, NULL, NULL};

    func_80047580_48180(arg0, 0xA0003, -1, anims);
    D_800DF63D_E023D = 4;
}

void func_80047A50_48650(s32 arg0) {
    UnkDiceRelated *entry = &D_800DF4C0_E00C0[arg0];
    s16 id;
    s32 i;

    if (entry->unk_16 != -1) {
        func_800283DC_28FDC(entry->unk_16);
        for (i = 0; i < 6; i++) {
            if (entry->unk_1A[i] != -1) {
                func_8003E964_3F564(entry->unk_1A[i]);
            }
        }
        if (entry->unk_2C != NULL) {
            DataClose(entry->unk_2C);
        }
        omDelObj(entry->dice);
        entry->dice = NULL;
        entry->unk_16 = -1;
    }

    if (entry->unk_18 != -1) {
        func_800283DC_28FDC(entry->unk_18);
        entry->unk_18 = -1;
        if (entry->unk_38 != NULL) {
            omDelObj(entry->unk_38);
            entry->unk_38 = NULL;
        }
    }

    if (entry->unk_26 != -1) {
        func_8003E964_3F564(entry->unk_26);
        entry->unk_26 = -1;
    }

    if (entry->unk_30 != NULL) {
        DataClose(entry->unk_30);
        entry->unk_30 = NULL;
    }
}

void func_80047B78_48778(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        func_80047A50_48650(i);
        func_80046D2C_4792C(i);
    }
}

void func_80047BB8_487B8(s32 arg0) {
    UnkDiceRelated *dice = &D_800DF4C0_E00C0[arg0];
    s32 count;
    s32 i;

    if (dice->unk_16 == -1) {
        return;
    }
    dice->dice->work[0] = 2;
    if (D_800DF63D_E023D != 4) {
        func_80046918_47518(arg0);
    }
    if (D_800DF63D_E023D == 1) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (D_800DF4C0_E00C0[i].unk28 != -1) {
                count++;
            }
        }
    } else {
        count = 1;
    }
    if (count == 1) {
        func_80079848_7A448(dice->unk28);
    }
    dice->unk28 = -1;
    dice->unk2A = 0;
    switch (D_800DF63D_E023D) {
        case 3:
            if (func_80047E70_48A70(arg0) == 0) {
                func_8007959C_7A19C(0xD);
            } else {
                func_8007959C_7A19C(0xC);
            }
            break;
        case 2:
            break;
        case 4:
        case 5:
            func_8007959C_7A19C(0x342);
            break;
        default:
            if (dice->unk_0A == 5) {
                func_8007959C_7A19C(0x342);
            } else {
                func_8007959C_7A19C(0x31B);
            }
            break;
    }
}

void func_80047D2C_4892C(void) {
    D_800DF63D_E023D = 1;
    D_800DF640_E0240 = 250.0f;
}

s32 func_80047D4C_4894C(s32 arg0) {
    if (~D_800DF4C0_E00C0[arg0].unk_16) {
        return 1;
    } else {
        return 0;
    }
}

void func_80047D78_48978(s32 arg0, s32 arg1) {
    D_800DF4C0_E00C0[arg0].rollValue[D_800DF4C0_E00C0[arg0].rollValueIdx] = arg1;
}

void func_80047DB0_489B0(s32 arg0, s32 arg1) {
    D_800DF4C0_E00C0[arg0].predecidedRollValue[D_800DF4C0_E00C0[arg0].rollValueIdx] = arg1;
}

s32 func_80047DE8_489E8(s32 arg0) {
    return D_800DF4C0_E00C0[arg0].rollValue[D_800DF4C0_E00C0[arg0].rollValueIdx];
}

s32 func_80047E20_48A20(s32 arg0) {
    return D_800DF4C0_E00C0[arg0].unk_00 - 1;
}

s32 func_80047E48_48A48(s32 arg0) {
    return D_800DF4C0_E00C0[arg0].unk_00 - 8;
}

s32 func_80047E70_48A70(s32 arg0) {
    return D_800DF4C0_E00C0[arg0].unk_01 - 3;
}

s32 func_80047E98_48A98(s32 arg0) {
    return D_800DF4C0_E00C0[arg0].unk_01 - 5;
}

INCLUDE_ASM("asm/nonmatchings/46250", func_80047EC0_48AC0);

Process* func_80048800_49400(s32 playerNo) {
    Process* proc = omAddPrcObj(func_80047EC0_48AC0, 0, 0, 0x40);
    UnkSharedBoard* temp_v0_2 = HuMemMemoryAlloc(proc->heap, sizeof(UnkSharedBoard));

    proc->user_data = temp_v0_2;
    temp_v0_2->playerNo = playerNo;
    temp_v0_2->unk_04 = 0;
    return proc;
}

void func_80048860_49460(void) {
    UnkCoinProc *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_800DF63E_E023E = 0;
                func_80047978_48578(work->playerNo);
                D_800DF63E_E023E = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if ((gPlayers[work->playerNo].flags & 1) || (D_8010163C_10223C[gPlayers[work->playerNo].port] & A_BUTTON)) {
                    work->state++;
                    func_8005DD68_5E968(work->playerNo, 2, 0);
                    func_80059120_59D20(gPlayers[work->playerNo].player_obj, 2.0f, -0.3f);
                    D_800FA198_FAD98 = 0;
                    D_800FA1A4_FADA4 = 0;
                }
                break;

            case 2:
                timer++;
                if (timer >= 5) {
                    func_80047BB8_487B8(work->playerNo);
                    func_8005DDEC_5E9EC(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;

            case 3:
                HuPrcSleep(5);
                HuPrcSleep(15);
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

Process* func_80048A48_49648(s32 playerNo) {
    Process* proc = omAddPrcObj(func_80048860_49460, 0, 0, 0x40);
    UnkSharedBoard* temp_v0_2 = HuMemMemoryAlloc(proc->heap, sizeof(UnkSharedBoard));

    proc->user_data = temp_v0_2;
    temp_v0_2->playerNo = playerNo;
    temp_v0_2->unk_04 = 0;
    return proc;
}

void func_80048AA8_496A8(void) {
    Vec target;
    GW_PLAYER *player;
    Object *star;
    Object *playerObj;
    UnkStruct80049ED4 *glow;
    UnkSharedBoard2 *work;
    f32 scale;
    f32 angle;
    s32 i;

    work = HuPrcCurrentGet()->user_data;
    player = BoardPlayerGet(CUR_PLAYER);
    func_8007959C_7A19C(844);
    star = func_80043510_44110(25, NULL);
    star->flags |= 4;
    func_80056754_57354(star);
    func_800B3160_B3D60(&star->coords, work->unk_0C.x, work->unk_0C.y + 10.0f, work->unk_0C.z - 10.0f);
    func_800B3160_B3D60(&target, D_800C9B80_CA780->pos.x, D_800C9B80_CA780->pos.y, D_800C9B80_CA780->pos.z);
    star->velocity.x = 15.0f;
    glow = func_80049ED4_4AAD4(star, 0);
    glow->unk18 = 0.1f;

    for (scale = 0.0f, i = 0; i < 6; i++) {
        func_800B3160_B3D60(&star->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        func_800B3160_B3D60(&star->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }

    HuPrcSleep(20);
    func_8004947C_4A07C();

    while (TRUE) {
        if (D_800DF63F_E023F != 0) {
            HuPrcVSleep();
        } else {
            break;
        }
    }

    func_8007959C_7A19C(812);
    angle = 0.0f;
    playerObj = player->player_obj;
    func_800B3160_B3D60(&target, playerObj->coords.x, playerObj->coords.y - 10.0f, playerObj->coords.z);
    func_80056D80_57980(&star->coords, &target, &star->coords, 40);

    for (i = 0; i < 40; i++) {
        func_800B39F0_B45F0(D_800FC834_FD434[star->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        func_800B3160_B3D60(&star->scale, scale, scale, scale);
        HuPrcVSleep();
    }

    func_8004430C_44F0C(star);
    func_80049F90_4AB90(glow);
    func_80067170_67D70(-1, 5);
    func_80079428_7A028(92);
    gPlayers[GwSystem.current_player_index].stars++;
    func_8005670C_5730C(&player->player_obj->rot);
    func_8005DD68_5E968(-1, 6, 0);
    func_80079718_7A318(245, gPlayers[GwSystem.current_player_index].character);
    HuPrcSleep(60);
    omDelPrcObj(NULL);
}

static void func_80048E0C_49A0C(void* arg0) {
    Process* temp_v0;

    D_800FC734_FD334 = 0;
    temp_v0 = omAddPrcObj(func_80048AA8_496A8, 0x4800U, 0, 0);
    temp_v0->user_data = arg0;
    HuPrcChildLink(HuPrcCurrentGet(), temp_v0);
    HuPrcChildWatch();
    D_800FC734_FD334 = 1;
}

void func_80048E80_49A80(void) {
    UnkCoinProc *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_800DF63E_E023E = 0;
                func_800479E4_485E4(work->playerNo);
                D_800DF63E_E023E = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (D_800DF63F_E023F == 0) {
                    work->state++;
                    func_8005DD68_5E968(work->playerNo, 2, 0);
                    func_80059120_59D20(gPlayers[work->playerNo].player_obj, 2.0f, -0.3f);
                    D_800FA198_FAD98 = 0;
                    D_800FA1A4_FADA4 = 0;
                }
                break;

            case 2:
                timer++;
                if (timer >= 5) {
                    func_80047BB8_487B8(work->playerNo);
                    func_8005DDEC_5E9EC(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;

            case 3:
                func_80048E0C_49A0C(gPlayers[work->playerNo].player_obj);
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

Process* func_80049028_49C28(s32 arg0) {
    Process* temp_v0;
    UnkCoinProc* temp_v0_2;

    temp_v0 = omAddPrcObj(func_80048E80_49A80, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkCoinProc));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->playerNo = arg0;
    temp_v0_2->state = 0;
    D_800DF63F_E023F = 0;
    return temp_v0;
}

void func_80049090_49C90(void) {
    Object* temp_v0;
    Object* temp_s0;
    f32 var_f20;
    s32 i;
    
    temp_s0 = HuPrcCurrentGet()->user_data;
    temp_v0 = func_80043510_44110(0x18U, NULL);
    func_800B3160_B3D60(&temp_v0->coords, temp_s0->coords.x, 0.0f, temp_s0->coords.z);
    func_800B3160_B3D60(&temp_v0->scale, 2.0f, 2.0f, 2.0f);
    temp_v0->velocity.x = 35.0f;
    var_f20 = (f32) func_8005A358_5AF58(360.0f);

    for (i = 0; i < 5; i++) {
        HuPrcVSleep();
        temp_v0->velocity.x += 3.0f;
        var_f20 += 40.0f;
        func_800B39F0_B45F0(D_800FC834_FD434[temp_v0->omObj1->model[0]].mtx, var_f20);
    }

    func_8004430C_44F0C(temp_v0);
    omDelPrcObj(NULL);
}

static void func_800491B4_49DB4(void* arg0) {
    omAddPrcObj(func_80049090_49C90, 0x4800, 0, 0)->user_data = arg0;
}

void func_800491F0_49DF0(void) {
    UnkCoinProc *work;
    s32 i;

    work = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_800DF63E_E023E = 0;
                func_800479E4_485E4(work->playerNo);
                D_800DF63E_E023E = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (D_800DF63F_E023F == 0) {
                    work->state++;
                    D_800FA198_FAD98 = 0;
                    D_800FA1A4_FADA4 = 0;
                }
                break;

            case 2:
                func_8004947C_4A07C();
                for (i = 0; i < 20; i++) {
                    func_8005DD68_5E968(work->playerNo, 2, 0);
                    func_80059120_59D20(gPlayers[work->playerNo].player_obj, 8.0f, -2.4f);
                    HuPrcSleep(2);
                    func_800491B4_49DB4(gPlayers[work->playerNo].player_obj);
                    func_800614B4_620B4(work->playerNo, 1);
                    if (i == 19) {
                        func_80047BB8_487B8(work->playerNo);
                    }
                    func_80059158_59D58(gPlayers[work->playerNo].player_obj);
                }
                func_80079718_7A318(259, gPlayers[work->playerNo].character);
                func_8005DD68_5E968(work->playerNo, 5, 0);
                work->state++;
                break;

            case 3:
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

Process* func_80049408_4A008(s32 arg0) {
    Process* temp_v0;
    UnkCoinProc* temp_v0_2;

    temp_v0 = omAddPrcObj(func_800491F0_49DF0, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkCoinProc));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->playerNo = arg0;
    temp_v0_2->state = 0;
    D_800DF63F_E023F = 0;
    return temp_v0;
}

u8 func_80049470_4A070(void) {
    return D_800DF63F_E023F;
}

void func_8004947C_4A07C(void) {
    D_800DF63F_E023F = 1;
}

void func_8004948C_4A08C(void) {
    D_800DF63F_E023F = 0;
}

void func_80049498_4A098(s32 arg0) {
    UnkDiceRelated* temp_s0 = &D_800DF4C0_E00C0[arg0];

    if (temp_s0->unk28 != -1) {
        func_80079848_7A448(temp_s0->unk28);
        temp_s0->unk28 = -1;
    }
    temp_s0->unk2A = 1;
}

void func_800494FC_4A0FC(s32 arg0) {
    UnkDiceRelated* temp_s0;
    
    temp_s0 = &D_800DF4C0_E00C0[arg0];
    if ((temp_s0->unk2A == 1) && (temp_s0->unk_16 != -1)) {
        if ((temp_s0->dice != NULL) && (temp_s0->dice->work[0] != 2) && (D_800DF63D_E023D != 3) && (temp_s0->unk_0A != 5) && (D_800DF63D_E023D != 4)) {
            temp_s0->unk28 = func_8007959C_7A19C(788);
        }
    }
    temp_s0->unk2A = 0;
}

void func_800495A8_4A1A8(s8 arg0) {
    D_800DF63D_E023D = arg0;
}

void func_800495B4_4A1B4(s32 arg0, s8 arg1) {
    D_800DF4C0_E00C0[arg0].rollValueIdx = arg1;
}

void func_800495D8_4A1D8(s32 arg0, s32 arg1) {
    D_800DF645_E0245 = arg1;
}

static void func_800495E4_4A1E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    UnkDiceRelated *entry;

    entry = &D_800DF4C0_E00C0[arg0];

    if (entry->rollValue[arg1] >= 10) {
        SprAttrReset(entry->sprites[arg1], 1, 0x8000);
        SprPosSet(entry->sprites[arg1], 0, arg2 + 10, arg3);
        SprPosSet(entry->sprites[arg1], 1, -0x1C, 0);
    } else {
        SprAttrSet(entry->sprites[arg1], 1, 0x8000);
        SprPosSet(entry->sprites[arg1], 0, arg2, arg3);
    }
}

void func_800496CC_4A2CC(s32 arg0) {
    UnkDiceRelated* temp_a1 = &D_800DF4C0_E00C0[arg0];
    
    if (temp_a1->dice != NULL) {
        temp_a1->dice->trans.x = gPlayers[arg0].player_obj->coords.x;
        temp_a1->dice->trans.y = gPlayers[arg0].player_obj->coords.y + D_800DF640_E0240;
        temp_a1->dice->trans.z = gPlayers[arg0].player_obj->coords.z;
    }
}

static void func_80049760_4A360(void) {
    f32 var_f20 = 96.0f;

    func_800794F0_7A0F0(0x60);

    while (var_f20 < 127.0f) {
        HuPrcVSleep();
        var_f20 += 1.9375f;
        if (var_f20 >= 127.0f) {
            var_f20 = 127.0f;
        }
        func_800794F0_7A0F0(var_f20);
    }
    omDelPrcObj(NULL);
}

static void func_80049800_4A400(void) {
    f32 var_f20 = 127.0f;
    
    func_800794F0_7A0F0(0x7F);
    while (var_f20 > 96.0f) {
        HuPrcVSleep();
        var_f20 -= 1.9375f;
        if (var_f20 <= 96.0f) {
            var_f20 = 96.0f;
        }
        func_800794F0_7A0F0(var_f20);
    }
    omDelPrcObj(NULL);
}

void func_800498A0_4A4A0(void) {
    omAddPrcObj(func_80049800_4A400, 0xEFFF, 0, 0);
}

void func_800498CC_4A4CC(void) {
    omAddPrcObj(func_80049760_4A360, 0xEFFF, 0, 0);
}
