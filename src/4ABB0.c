/*
 * Board: picking the minigame after a round, for a duel, for an item and for a battle, and the number
 * that rises when a player's coins change.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/F2910.c and F5070.c.
 */
#include "common.h"
#include "game/board.h"
#include "enums.h"
#include "game/save.h"
#include "game/mgno.h"

#define COIN_CHANGE_ANIM_MAX 2 // pictures of a number: the coin and the digits

typedef struct MgCallWin {
    /* 0x00 */ s16 obj;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} MgCallWin;

typedef struct MgCallRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MgCallRect;

typedef struct MgCallData {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 curPlayerNo;
    /* 0x08 */ s32 type;
    /* 0x0C */ char unk_0C[4];
} MgCallData;

extern MgCallWin mbMgCallWinTbl[5];
extern omObjData *mbMgCallListObj;
extern s16 mbMgCallListBgSprRes;
extern s16 mbMgCallListBgSprGrp;
extern s16 mbMgCallCursorSprRes;
extern s16 mbMgCallCursorSprGrp;
extern s16 mbCoinChangeSpr[4];
extern omObjData *mbCoinChangeObj[4];
extern s16 mbCoinChangeSprRes[4][2];
extern u8 mbCoinChangeOverPlayerF;
extern u32 mbMgCallCursorFXTime;
extern u8 mbMgCallCursorYTbl[];
extern s8 mbMgCallType; // 0 four players, 1 one against three, 2 two against two, 4 battle
extern u8 mbMgCallListCursorOfs[];
extern u8 mbMgCallListNumTbl[]; // minigames on the list, by minigame type
extern s8 mbMgCallList[]; // minigames on the list
extern s8 mbMgCallHis[][5]; // minigames that came up last, by minigame type
extern s8 mbMgCallHisPos[]; // next entry of mbMgCallHis to write, by minigame type
extern u8 mbMgList4P[];
extern u8 mbMgList1vs3[];
extern u8 mbMgList2vs2[];
extern u8 mbMgListBattle[];
extern u8 mbMgListNone1[];
extern u8 mbMgListNone2[];
extern MgCallRect mbMgCallWinRects3[3];
extern MgCallRect mbMgCallWinRects5[5];
extern u8 mbMgListNumTbl[]; // minigames in the lists of MBMgCallListCreate, by minigame type
extern u8 mbMgCallHisNumTbl[]; // minigames that are remembered so they don't come up again, by minigame type
extern s8 mbMgCallCursorSwingTbl[][2];

extern s8 mbMgCallHis2[]; // cleared with the history; nothing reads it
extern s8 mbMgCallHis2Pos; // cleared with the history; nothing reads it
extern Vec2f mbCoinChangePosTbl[]; // screen position of each player's number

void MBMgCallExec(void);
void sMBMgCallBattleExec(void);
void MBMgCallTutorialExec(void);
void sMBCoinChangeExec(s32 playerNo, s32 coins);
void MBMgCallCursorSprCreate(void);
void MBCoinChangeKill(s32 player);

// Tick sound, at most once every 4 frames.
void MBMgCallCursorFXPlay(void) {
    if (nnRetraceCount >= (mbMgCallCursorFXTime + 4)) {
        HuAudFXPlay(0x324);
        mbMgCallCursorFXTime = nnRetraceCount;
    }
}

// The list of minigames slides in, the cursor runs over it and stops at one.
// MP3: func_800DED3C_F295C_shared_board
void MBMgCallListExec(omObjData *obj) {
    MgCallWin *slot;
    s32 i;

    // 0 slides in, 1 spins, 2 waits after the choice. work[1] is the cursor, work[2] the game to stop at.
    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                slot = &mbMgCallWinTbl[i];
                HuWinPosSet(slot->obj, slot->x + slot->w / 2, (s32)-obj->trans.y + slot->y + slot->h / 2);
            }
            SprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, (s32)-obj->trans.y + mbMgCallWinTbl[0].y + mbMgCallListCursorOfs[mbMgCallType]);
            if (obj->trans.y > 218.0f) {
                MBMgCallCursorFXPlay();
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = MBRand(mbMgCallListNumTbl[mbMgCallType]);
                obj->work[3] = 0;
                MBMgCallCursorSprCreate();
            }
            break;
        case 1:
            // scale.x is the speed of the cursor in lines per frame, scale.z the part of a line that is left over.
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] %= mbMgCallListNumTbl[mbMgCallType];
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = mbMgCallListNumTbl[mbMgCallType] - 1;
                    }
                }
                MBMgCallCursorFXPlay();
            }
            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                slot = &mbMgCallWinTbl[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(slot->obj, 0, 200, 0);
                    HuWinBGTPLvlSet(slot->obj, 0x100);
                    HuWinPriSet(slot->obj, 9000);
                } else {
                    HuWinBGColSet(slot->obj, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(slot->obj, 0);
                    HuWinPriSet(slot->obj, 10000);
                }
            }
            if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                obj->scale.x -= 0.02;
            }
            if (obj->scale.x <= 0.08f) {
                obj->scale.x = 0.08f;
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    // 1 time in 16 the cursor turns back and stops one game earlier.
                    if ((rand8() & 0xF) != 0 || obj->scale.y == 1.0f || obj->work[1] == 0) {
                        if (GwSystem.show_minigame_explanations == 0 || GwSystem.current_board_index == 8) {
                            HuAudFXPlay(0x325);
                        } else {
                            HuAudFXPlay(0x374);
                        }
                        obj->work[0] = 2;
                        obj->work[3] = 60;
                        HuWinSizeIgnoreBreaks();
                        HuWinMesClear(mbMgCallWinTbl[obj->work[1]].obj);
                        HuWinMesSet(mbMgCallWinTbl[obj->work[1]].obj, mbMgCallList[obj->work[1]] + 0x3D8, -2, 4);
                        switch (mbMgCallList[obj->work[1]]) {
                            case MG_UNUSED_24 + 1:
                            case MG_MAGNET_CARTA + 1:
                            case MG_UNUSED_55 + 1:
                            case MG_QUICKSAND_CACHE + 1:
                            case MG_DEEP_SEA_SALVAGE + 1:
                                HuWinMesColSet(mbMgCallWinTbl[obj->work[1]].obj, 4);
                                break;
                            default:
                                HuWinMesColSet(mbMgCallWinTbl[obj->work[1]].obj, 1);
                                break;
                        }
                        HuWinMesPalFirstSet(mbMgCallWinTbl[obj->work[1]].obj, 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(mbMgCallWinTbl[obj->work[1]].obj, 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(mbMgCallWinTbl[obj->work[1]].obj, 0);
                    } else {
                        obj->scale.y = 1.0f;
                        obj->work[2]--;
                        if (obj->work[2] >= 0x80) {
                            obj->work[2] = mbMgCallListNumTbl[mbMgCallType] - 1;
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                // Remember the game, so that it doesn't come up again soon.
                mbMgCallHis[mbMgCallType][mbMgCallHisPos[mbMgCallType]] = mbMgCallList[obj->work[2]];
                mbMgCallHisPos[mbMgCallType]++;
                mbMgCallHisPos[mbMgCallType] %= mbMgCallHisNumTbl[mbMgCallType];
                GWMgNoSet(mbMgCallList[obj->work[2]]);
                if (GwSystem.current_board_index != 8) {
                    MBTelopMgTypeKill();
                    MBMgCallClose();
                }
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
    }
    if (mbMgCallCursorSprGrp != -1) {
        for (i = 0; !(obj->rot.z < *mbMgCallCursorSwingTbl[i]); i++) {
        }
        SprPosSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorSwingTbl[i][1] + 0x32, mbMgCallCursorYTbl[mbMgCallType] + obj->work[1] * 0x14);
    }
}

// Forget which minigames were played recently.
void MBMgCallHisInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            mbMgCallHis[i][j] = -1;
        }
        mbMgCallHisPos[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mbMgCallHis2[i] = -1;
    }
    mbMgCallHis2Pos = 0;
}

// Forget all minigame roulette windows, sprites and the list object. Run at board setup.
void MBMgCallInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        mbMgCallWinTbl[i].obj = -1;
    }

    mbMgCallListObj = NULL;
    mbMgCallListBgSprRes = -1;
    mbMgCallListBgSprGrp = -1;
    mbMgCallCursorSprRes = -1;
    mbMgCallCursorSprGrp = -1;
}

// Delete the roulette windows, the list object and the list and cursor sprites. Safe to call when some are already gone.
void MBMgCallClose(void) {
    MgCallWin *entry;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        entry = &mbMgCallWinTbl[i];
        if (entry->obj != -1) {
            HuWinKill(entry->obj);
            entry->obj = -1;
        }
    }

    if (mbMgCallListObj != NULL) {
        omDelObj(mbMgCallListObj);
        mbMgCallListObj = NULL;
    }

    if (mbMgCallListBgSprGrp != -1) {
        SprKill(mbMgCallListBgSprGrp);
        mbMgCallListBgSprGrp = -1;
    }

    if (mbMgCallListBgSprRes != -1) {
        SprAnimKill(mbMgCallListBgSprRes);
        mbMgCallListBgSprRes = -1;
    }
    if (mbMgCallCursorSprGrp != -1) {
        SprKill(mbMgCallCursorSprGrp);
        mbMgCallCursorSprGrp = -1;
    }

    if (mbMgCallCursorSprRes != -1) {
        SprAnimKill(mbMgCallCursorSprRes);
        mbMgCallCursorSprRes = -1;
    }
}

// Make the picture behind the minigame list, at the height for this list type, if not made yet.
void MBMgCallListBgSprCreate(void) {
    void *data;

    if (mbMgCallListBgSprGrp == -1) {
        mbMgCallListBgSprGrp = SprCreate(1, 5);
        data = DataRead(0xA0165);
        mbMgCallListBgSprRes = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbMgCallListBgSprGrp, 0, mbMgCallListBgSprRes, 0);
        SprPrioSet(mbMgCallListBgSprGrp, 0, 0x4770);
        SprAttrSet(mbMgCallListBgSprGrp, 0, HUSPR_ATTR_XLU);
        SprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, mbMgCallListCursorOfs[mbMgCallType] + mbMgCallWinTbl[0].y);
        if (rand8() & 1) {
            HuSprColorSet(mbMgCallListBgSprGrp, 0, 0x35, 0x9D, 0xE6);
        } else {
            HuSprColorSet(mbMgCallListBgSprGrp, 0, 0xAD, 0x71, 0xFE);
        }
    }
}

// Make the list cursor sprite if it does not exist yet.
void MBMgCallCursorSprCreate(void) {
    void *data;

    if (mbMgCallCursorSprGrp == -1) {
        mbMgCallCursorSprGrp = SprCreate(1, 5);
        data = DataRead(0xA001B);
        mbMgCallCursorSprRes = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorSprRes, 0);
        SprPrioSet(mbMgCallCursorSprGrp, 0, 0x100);
        SprAttrSet(mbMgCallCursorSprGrp, 0, HUSPR_ATTR_XLU);
        SprPosSet(mbMgCallCursorSprGrp, 0, 0x32, mbMgCallCursorYTbl[mbMgCallType]);
    }
}

// Builds the list of minigames that the roulette runs through for the type shown by the status boxes. type -1 finds the type from the box colors.
void MBMgCallListCreate(s32 type) {
    MgCallRect *rects[6] = {mbMgCallWinRects5, mbMgCallWinRects3, mbMgCallWinRects3, mbMgCallWinRects5, mbMgCallWinRects3, mbMgCallWinRects3};
    u8 *lists[6] = {mbMgList4P, mbMgList1vs3, mbMgList2vs2, mbMgListNone1, mbMgListBattle, mbMgListNone2};
    MgCallWin *entry;
    omObjData *obj;
    s32 category;
    s32 i;
    s32 j;
    s32 k;

    switch (type) {
        case -1:
            category = MBStatusMgTypeGet();
            if (category == -1) {
                category = 3;
            }
            break;
        case 0:
        default:
            category = 3;
            break;
        case 1:
            category = 4;
            break;
        case 2:
            category = 5;
            break;
    }

    mbMgCallType = category;

    for (i = 0; i < mbMgCallListNumTbl[category]; i++) {
        entry = &mbMgCallWinTbl[i];
        entry->x = rects[category][i].x;
        entry->y = rects[category][i].y;
        entry->w = rects[category][i].w;
        entry->h = rects[category][i].h;
        entry->obj = HuWinCreate(entry->x + entry->w / 2, entry->y + entry->h / 2, entry->w, entry->h, 0, WIN_CREATE_FREE);
        HuWinPriSet(entry->obj, 0x2328);
        HuWinStub(entry->obj);
        HuWinCenterPointSet(entry->obj, entry->w / 2, entry->h / 2);
        HuWinBGTPLvlSet(entry->obj, 0);

        while (1) {
            mbMgCallList[i] = lists[category][MBRand(mbMgListNumTbl[category])];

            for (j = 0; j < i; j++) {
                if (j == i) {
                    continue;
                }
                if (mbMgCallList[j] == mbMgCallList[i]) {
                    break;
                }
            }
            // Already on the list.
            if (j != i) {
                continue;
            }

            for (k = 0; k < mbMgCallHisNumTbl[category]; k++) {
                if (mbMgCallList[i] == mbMgCallHis[category][k]) {
                    break;
                }
            }
            // Played a short while ago.
            if (k != mbMgCallHisNumTbl[category]) {
                continue;
            }

            // The minigames for collecting coins only come after turn 5, 20 or 35, by the length of the game.
            switch (GwSystem.current_game_length) {
                case 0:
                    if (GwSystem.current_turn > 5) {
                        break;
                    }
                case 1:
                    if (GwSystem.current_turn > 20) {
                        break;
                    }
                case 2:
                    if (GwSystem.current_turn > 35) {
                        break;
                    }
                    switch (mbMgCallList[i]) {
                        case MG_UNUSED_24 + 1:
                        case MG_MAGNET_CARTA + 1:
                        case MG_UNUSED_55 + 1:
                        case MG_QUICKSAND_CACHE + 1:
                        case MG_DEEP_SEA_SALVAGE + 1:
                            continue;
                    }
                    break;
            }

            switch (mbMgCallList[i]) {
                case MG_RAINBOW_RUN + 1:
                case MG_DUNGEON_DASH + 1:
                    if (GWMgPlayedCheck(mbMgCallList[i] - 1) == 0) {
                        continue;
                    }
                    break;
            }
            break;
        }

        HuWinSizeIgnoreBreaks();
        HuWinMesSet(entry->obj, mbMgCallList[i] + 0x3D8, -2, 4);
        HuWinMesColSet(entry->obj, mbMgColorTbl[mbMgCallList[i]]);
        HuWinMesSpeedSet(entry->obj, 0);
    }

    obj = omAddObj(-0x8000, 0, 0, -1, MBMgCallListExec);
    mbMgCallListObj = obj;
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    MBMgCallListBgSprCreate();
}

// Start the list opening.
void MBMgCallListStart(void) {
    mbMgCallListObj->work[0] = 0;
}

// Write the numbers 0..count in random order (Fisher-Yates shuffle).
void MBArrayShuffle(u8 *output, s32 count) {
    s8 pool[256];
    s32 i;
    s32 j;
    s32 randIndex;

    for (i = 0; i <= count; i++) {
        pool[i] = i;
    }

    for (i = 0; i <= count; i++) {
        randIndex = MBRand((f32)(count - i + 1));
        output[i] = pool[randIndex];

        // Close the gap that the picked number leaves
        for (j = randIndex; j < count; j++) {
            pool[j] = pool[j + 1];
        }
    }
}

// Decide each player's final panel color: green ones are turned into blue or red, with odds that depend on how the others are split.
void MBMgCallColorGet(u8 *outSpaceTypes) {
    s32 redAssignmentFlags[MB_MAX_PLAYERS];
    u8 shuffledOrder[MB_MAX_PLAYERS];
    s32 greenCount;
    s32 blueCount;
    s32 i;
    s32 greenIndex;
    s32 randPercent;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        redAssignmentFlags[i] = 0;
    }

    greenCount = 0;
    blueCount = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (MBStatusColorGet(i) == SPACE_BLUE) {
            blueCount++;
        } else if (MBStatusColorGet(i) != SPACE_RED) {
            greenCount += MBStatusColorGet(i) == SPACE_GREEN;
        }
    }

    randPercent = MBRand(100.0f);

    // How many of the green players become red
    switch (greenCount) {
        case 1:
            switch (blueCount) {
                case 3:
                    if (randPercent < 20) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 2:
                    if (randPercent < 60) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 1:
                    if (randPercent < 50) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
            }
            break;
        case 2:
            switch (blueCount) {
                case 2:
                    if (randPercent < 15) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 1:
                    if (randPercent < 20) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 80) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 85) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
            }
            break;

        case 3:
            switch (blueCount) {
                case 1:
                    if (randPercent < 10) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 40) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 60) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 70) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 90) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
            }
            break;

        case 4:
            if (randPercent < 25) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
                redAssignmentFlags[0] = 1;
            } else if (randPercent < 35) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
            } else if (randPercent < 60) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
            } else if (randPercent < 75) {
                redAssignmentFlags[3] = 1;
            }
            break;
    }

    // Which of the green players those are
    MBArrayShuffle(shuffledOrder, greenCount - 1);

    greenIndex = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (MBStatusColorGet(i)) {
            case SPACE_RED:
                outSpaceTypes[i] = SPACE_RED;
                break;
            case SPACE_BLUE:
                outSpaceTypes[i] = SPACE_BLUE;
                break;
            case SPACE_GREEN:
                if (redAssignmentFlags[shuffledOrder[greenIndex++]] == FALSE) {
                    outSpaceTypes[i] = SPACE_BLUE;
                } else {
                    outSpaceTypes[i] = SPACE_RED;
                }
                break;
        }
    }
}

// The whole end-of-turn sequence: colors, roulette and the VS screen.
void MBMgCallExec(void) {
    u8 isActive[4];
    u8 status[4];
    s32 *state = HuPrcCurrentGet()->user_data;
    s32 i;
    s32 j;

    while (TRUE) {
        switch (*state) {
            case 0:
                MBStatusDispMoveSet(4);
                *state = 10;
                break;
            case 10:
                if (MBStatusMoveCheck() == 0) {
                    *state = 11;
                }
                break;
            case 11:
                j = FALSE;
                for (i = 0; i < 4; i++) {
                    if (MBStatusColorGet(i) == SPACE_GREEN) {
                        j = TRUE;
                        isActive[i] = TRUE;
                    } else {
                        isActive[i] = FALSE;
                    }
                }
                if (j) {
                    *state = 12;
                } else {
                    *state = 1;
                }
                break;
            case 12:
                MBMgCallColorGet(status);
                HuAudFXPlay(0x353);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < 4; j++) {
                        if (isActive[j]) {
                            MBStatusColorSet(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < 4; i++) {
                    if (MBStatusColorGet(i) != status[i]) {
                        MBStatusColorSet(i, status[i]);
                    }
                }
                *state = 1;
                break;
            case 1:
                if (MBStatusMoveCheck() == 0) {
                    HuPrcSleep(1);
                    MBTelopMgTypeCreate(0);
                    HuPrcSleep(5);
                    (*state)++;
                }
                break;
            case 2:
                MBStatusDispMoveSet(2);
                MBVsSprCreate();
                (*state)++;
                break;
            case 3:
                if (MBStatusMoveCheck() != 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if ((HuPadBtnDown[gPlayers[i].port] & A_BUTTON) && !(gPlayers[i].flags & PLAYER_IS_CPU)) {
                            break;
                        }
                    }
                    if (i == 4) {
                        break;
                    }
                }
                if (MBStatusMgTypeGet() != -1) {
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                } else {
                    GWMgNoSet(-1);
                }
                (*state)++;
                break;
            case 4:
                if (MBStatusMgTypeGet() == -1 || MBTelopMgTypeStatGet() == 0) {
                    MBVsSprKill();
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the end-of-turn sequence that picks the minigame.
Process *MBMgCallCreate(void) {
    Process *proc;
    MgCallData *data;

    proc = omAddPrcObj(MBMgCallExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallData));
    proc->user_data = data;
    data->state = 0;
    return proc;
}

// Roulette for a duel between two players.
void sMBMgCallDuelExec(void) {
    MgCallData *work = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (work->state) {
            case 0:
                MBStatusDispMoveSet(work->curPlayerNo + 6);
                MBTelopMgTypeCreate(work->type);
                work->state++;
                break;
            case 1:
                if (MBStatusMoveCheck() == 0 &&
                    (((HuPadBtnDown[gPlayers[work->curPlayerNo].port] & A_BUTTON) && !(gPlayers[work->curPlayerNo].flags & PLAYER_IS_CPU)) ||
                     (gPlayers[work->curPlayerNo].flags & PLAYER_IS_CPU))) {
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                    work->state++;
                }
                break;
            case 2:
                if (mbMgCallListBgSprGrp == -1) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the roulette for a duel.
Process *MBMgCallDuelCreate(s32 playerNo) {
    Process *process = omAddPrcObj(sMBMgCallDuelExec, 0, 0x2000, 0x40);
    MgCallData *work = HuMemMemoryAlloc(process->heap, sizeof(MgCallData));

    process->user_data = work;
    work->state = 0;
    work->curPlayerNo = playerNo;
    work->type = 1;
    return process;
}

// Starts the roulette for an item minigame.
Process *MBMgCallItemCreate(s32 playerNo) {
    Process *process = omAddPrcObj(sMBMgCallDuelExec, 0, 0x2000, 0x40);
    MgCallData *work = HuMemMemoryAlloc(process->heap, sizeof(MgCallData));

    process->user_data = work;
    work->state = 0;
    work->curPlayerNo = playerNo;
    work->type = 3;
    return process;
}

// Battle minigame sequence: shows the banner of the type, waits for a button and runs the roulette.
void sMBMgCallBattleExec(void) {
    MgCallData *work = HuPrcCurrentGet()->user_data;
    s32 i;

    while (1) {
        switch (work->state) {
            case 0:
                MBStatusDispMoveSet(4);
                HuPrcSleep(20);
                work->state++;
                break;
            case 1:
                if (MBStatusMoveCheck() == 0) {
                    HuPrcSleep(1);
                    MBTelopMgTypeCreate(work->type);
                    HuPrcSleep(5);
                    work->state++;
                }
                /* fallthrough */
            case 2:
                MBStatusDispMoveSet(2);
                MBVsSprCreate();
                work->state++;
                break;
            case 3:
                if (MBStatusMoveCheck() == 0) {
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                            break;
                        }
                    }
                    if (i == MB_MAX_PLAYERS) {
                        MBMgCallListStart();
                        MBStatusDispMoveSet(5);
                        work->state++;
                        break;
                    }
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if ((HuPadBtnDown[gPlayers[i].port] & A_BUTTON) && !(gPlayers[i].flags & PLAYER_IS_CPU)) {
                            break;
                        }
                    }
                    if (i != MB_MAX_PLAYERS) {
                        MBMgCallListStart();
                        MBStatusDispMoveSet(5);
                        work->state++;
                        break;
                    }
                }
                break;
            case 4:
                if (mbMgCallListBgSprGrp == -1) {
                    MBVsSprKill();
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the battle minigame sequence for a player.
Process *MBMgCallBattleCreate(s32 playerNo) {
    Process *process = omAddPrcObj(sMBMgCallBattleExec, 0, 0x2000, 0x40);
    MgCallData *work = HuMemMemoryAlloc(process->heap, sizeof(MgCallData));

    process->user_data = work;
    work->state = 0;
    work->curPlayerNo = playerNo;
    work->type = 2;
    return process;
}

// Tutorial version of the panel colors: if any panel is green, run those panels through colors for 24 frames, then set the final ones.
void MBMgCallTutorialExec(void) {
    u8 greenPlayers[MB_MAX_PLAYERS];
    u8 spaceTypes[MB_MAX_PLAYERS];
    s32 i;
    s32 j;
    s32 *state;

    state = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (*state) {
            case 10:
                if (MBStatusMoveCheck() == 0) {
                    *state = 11;
                }
                break;
            case 11:
                for (j = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (MBStatusColorGet(i) == SPACE_GREEN) {
                        j = 1;
                        greenPlayers[i] = 1;
                    } else {
                        greenPlayers[i] = 0;
                    }
                }
                if (j == 0) {
                    *state = 1;
                } else {
                    *state = 12;
                }
                break;
            case 12:
                MBMgCallColorGet(spaceTypes);
                HuAudFXPlay(0x353);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < MB_MAX_PLAYERS; j++) {
                        if (greenPlayers[j] != 0) {
                            MBStatusColorSet(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (MBStatusColorGet(i) != spaceTypes[i]) {
                        MBStatusColorSet(i, spaceTypes[i]);
                    }
                }
                *state = 1;
                break;
            case 1:
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the tutorial version of the end-of-turn sequence.
Process *MBMgCallTutorialCreate(void) {
    Process *proc;
    MgCallData *data;

    proc = omAddPrcObj(MBMgCallTutorialExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallData));
    proc->user_data = data;
    data->state = 10;
    return proc;
}

// Bob the number up or down, then squash it flat and remove it after 30 frames.
void sMBCoinChangeMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;

    if (mbCoinChangeOverPlayerF != 0) {
        pos.x = gPlayers[obj->work[3]].player_obj->coords.x;
        pos.y = gPlayers[obj->work[3]].player_obj->coords.y + 30.0f;
        pos.z = gPlayers[obj->work[3]].player_obj->coords.z;
        MBCamera3Dto2D(&pos, &screen);
    } else {
        screen.x = mbCoinChangePosTbl[obj->work[3]].x;
        screen.y = mbCoinChangePosTbl[obj->work[3]].y;
    }
    if (obj->work[0] < 30) {
        if (obj->rot.x > 0.0f) {
            obj->trans.y -= 0.5f;
        } else {
            obj->trans.y += 0.5f;
        }
        SprPosSet(mbCoinChangeSpr[obj->work[3]], 0, screen.x - 16.0f, screen.y + obj->trans.y);
    } else {
        MBCoinChangeKill(obj->work[3]);
        return;
    }
    obj->work[0]++;
}

// Mark every player's coin change display as unused. Run at board setup.
void MBCoinChangeInit(void) {
    s32 i, j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        mbCoinChangeSpr[i] = -1;
        mbCoinChangeObj[i] = NULL;
        for (j = 0; j < COIN_CHANGE_ANIM_MAX; j++) {
            mbCoinChangeSprRes[i][j] = -1;
        }
    }
}

// Delete one player's coin change sprites and object, if any.
void MBCoinChangeKill(s32 player) {
    s32 i;

    if (mbCoinChangeSpr[player] != -1) {
        SprKill(mbCoinChangeSpr[player]);
        mbCoinChangeSpr[player] = -1;
    }
    if (mbCoinChangeObj[player] != NULL) {
        omDelObj(mbCoinChangeObj[player]);
        mbCoinChangeObj[player] = NULL;
    }

    for (i = 0; i < COIN_CHANGE_ANIM_MAX; i++) {
        if (mbCoinChangeSprRes[player][i] != -1) {
            SprAnimKill(mbCoinChangeSprRes[player][i]);
            mbCoinChangeSprRes[player][i] = -1;
        }
    }
}

// Delete every coin change display. Run when the board closes.
void MBCoinChangeKillAll(void) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBCoinChangeKill(i);
    }
}

// Build the sprites: coin icon, sign and up to three digits (amount limited to +-999).
void sMBCoinChangeExec(s32 playerNo, s32 coins) {
    Vec pos;
    Vec2f screen;
    void *data;
    s16 group;
    s32 member = 0;

    if (mbCoinChangeSpr[playerNo] != -1) {
        return;
    }
    if (coins < -999) {
        coins = -999;
    }
    if (coins > 999) {
        coins = 999;
    }
    pos.x = gPlayers[playerNo].player_obj->coords.x;
    pos.y = gPlayers[playerNo].player_obj->coords.y + 30.0f;
    pos.z = gPlayers[playerNo].player_obj->coords.z;
    MBCamera3Dto2D(&pos, &screen);
    mbCoinChangeObj[playerNo] = omAddObj(-0x8000, 0, 0, -1, sMBCoinChangeMain);
    mbCoinChangeObj[playerNo]->work[0] = 0;
    mbCoinChangeObj[playerNo]->rot.x = coins;
    mbCoinChangeObj[playerNo]->trans.x = screen.x - 16.0f;
    mbCoinChangeObj[playerNo]->trans.y = 0.0f;
    mbCoinChangeObj[playerNo]->work[3] = playerNo;
    mbCoinChangeSpr[playerNo] = group = SprCreate(5, 5);
    data = DataRead(0xA0010);
    mbCoinChangeSprRes[playerNo][0] = SprAnimRead(data);
    DataClose(data);
    if (coins > 0) {
        data = DataRead(0xA002B);
    } else {
        data = DataRead(0xA002C);
    }
    mbCoinChangeSprRes[playerNo][1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, member, mbCoinChangeSprRes[playerNo][0], 0);
    SprPrioSet(group, member, 0x2010);
    SprAttrSet(group, member, HUSPR_ATTR_XLU);
    if (mbCoinChangeOverPlayerF != 0) {
        SprPosSet(group, member, screen.x - 16.0f, screen.y);
    } else {
        SprPosSet(group, member, mbCoinChangePosTbl[playerNo].x, mbCoinChangePosTbl[playerNo].y);
    }
    SprScaleSet(group, member, 0.5f, 0.5f);
    member++;
    SprAnimSet(group, member, mbCoinChangeSprRes[playerNo][1], 0);
    HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
    if (coins > 0) {
        HuSprAnmSet(group, member, 10, 0);
    } else {
        HuSprAnmSet(group, member, 11, 0);
    }
    SprPrioSet(group, member, 0x2010);
    SprAttrSet(group, member, HUSPR_ATTR_XLU);
    SprPosSet(group, member, 16, 0);
    member++;
    coins = ABS(coins);
    if (coins >= 100) {
        SprAnimSet(group, member, mbCoinChangeSprRes[playerNo][1], 0);
        HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
        HuSprAnmSet(group, member, coins / 100, 0);
        SprPrioSet(group, member, 0x2010);
        SprAttrSet(group, member, HUSPR_ATTR_XLU);
        SprPosSet(group, member, 32, 0);
        member++;
    }
    if (coins >= 10) {
        SprAnimSet(group, member, mbCoinChangeSprRes[playerNo][1], 0);
        HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
        HuSprAnmSet(group, member, coins / 10 % 10, 0);
        SprPrioSet(group, member, 0x2010);
        SprAttrSet(group, member, HUSPR_ATTR_XLU);
        SprPosSet(group, member, member * 16, 0);
        member++;
    }
    coins %= 10;
    SprAnimSet(group, member, mbCoinChangeSprRes[playerNo][1], 0);
    HuSprAnmModeSet(group, member, HUSPR_ANM_FRAMES);
    HuSprAnmSet(group, member, coins, 0);
    SprPrioSet(group, member, 0x2010);
    SprAttrSet(group, member, HUSPR_ATTR_XLU);
    SprPosSet(group, member, member * 16, 0);
    for (member++; member < 5; member++) {
        SprAttrSet(group, member, HUSPR_ATTR_DISPOFF);
    }
}

// Show it over the player's status box.
void MBCoinChangeStatusCreate(s32 player, s32 coins) {
    mbCoinChangeOverPlayerF = 0;
    sMBCoinChangeExec(player, coins);
}

// Show it over the player on the board.
void MBCoinChangeCreate(s32 player, s32 coins) {
    mbCoinChangeOverPlayerF = 1;
    sMBCoinChangeExec(player, coins);
}
