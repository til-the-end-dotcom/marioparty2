/*
 * Board: dice blocks and the rolled number, and the hidden blocks with a star or coins, which use the
 * same model.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/EE660.c.
 */
#include "common.h"
#include "game/board.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

// What the block above the player is (mbDiceMode).
enum {
    DICE_MODE_NORMAL,
    DICE_MODE_TURN_ORDER, // all players roll at once and get different numbers
    DICE_MODE_EVENT,      // a block of an event with two faces
    DICE_MODE_TRAIN,      // the block of the train in Western Land: forward or back
    DICE_MODE_HIT,        // a plain block, also the hidden blocks with a star or coins
    DICE_MODE_STAR        // a block with a star on it, not used in the game
};

// Kinds of dice (MBDiceWork.type).
enum {
    DICE_TYPE_NORMAL,
    DICE_TYPE_1, // its use is not known
    DICE_TYPE_MUSHROOM,        // two rolls
    DICE_TYPE_SLOW,            // 1 to 3
    DICE_TYPE_GOLDEN_MUSHROOM, // three rolls
    DICE_TYPE_NONE             // no number
};

// States of a block, in work[0].
enum {
    DICE_BLOCK_APPEAR,
    DICE_BLOCK_WAIT,
    DICE_BLOCK_BREAK
};

typedef struct DiceRollData {
    s32 playerNo;
    s32 state;
    char unk_08[8];
} DiceRollData;

typedef struct MBKakusiWork {
    /* 0x00 */ s32  playerNo;
    /* 0x04 */ s32  state;
    /* 0x08 */ s32  itemId;    // item ID; also indexes D_8010197C texture table
    /* 0x0C */ char unk_0C[4];
} MBKakusiWork;

typedef struct MBKakusiPosWork {
    char unk_00[0xC];
    Vec pos;
} MBKakusiPosWork;

extern u8 mbDiceRolledF;
extern MBDiceWork MBDiceData[5];
extern u8 mbDiceDispF;
extern f32 mbDiceHeight;
extern u8 mbDiceEventType;
extern u8 mbDiceMode;
extern u8 mbHitBlockWaitF;
extern u8 mbDiceNum;
extern s8 mbDiceWork;
extern u8 mbDiceReverseSpinF;
extern s32 MBDiceBlockModelTbl[6];
extern s32 MBDiceBlockFaceTbl[6];
extern s16 mbDiceNumberPosTbl[3][2];

static void sMBDiceRollProc(void);
static void sMBDiceStarRollProc(void);
static void sMBKakusiStarProc(void);
static void sMBCoinPopMain(void);
static void sMBKakusiCoinProc(void);
static void sMBDiceNumberPosSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void sMBMusicFadeDownProc(void);
static void sMBMusicFadeUpProc(void);

static void sMBKakusiStarGetProc(void);
void sMBHitBlockCreate(s32 playerNo);
void sMBDiceNumberMain(omObjData *obj);
void sMBDiceNumberFollowMain(omObjData *obj);
void sMBDiceBlockMain(omObjData *obj);

// Start the player's block sound once the block is waiting.
void MBDiceSoundStart(s32 playerNo) {
    MBDiceWork* entry;

    entry = &MBDiceData[playerNo];
    if ((entry->se == -1) && (entry->dice->work[0] == DICE_BLOCK_WAIT)) {
        entry->se = HuAudFXPlay(788);
    }
}

// Move the block: it spins in, bobs while it waits and breaks apart when it is hit.
void sMBDiceBlockMain(omObjData *obj) {
    MBDiceWork *entry;
    f32 base;
    f32 scale;
    f32 decay;
    s32 i;

    entry = &MBDiceData[obj->work[3]];
    if (mbDiceMode == DICE_MODE_TURN_ORDER) {
        base = 1.0f;
    } else {
        base = 0.1f;
    }

    switch (obj->work[0]) {
        case DICE_BLOCK_APPEAR:
            if (HmfPauseF != 0) {
                return;
            }
            obj->trans.y = gPlayers[obj->work[3]].player_obj->coords.y + mbDiceHeight;

            scale = (sindf(obj->work[1] * 2) * entry->swing * base) + base;
            obj->scale.x = obj->scale.y = obj->scale.z = scale;

            if (mbDiceReverseSpinF == 0) {
                obj->rot.y += 22.5f;
            } else {
                obj->rot.y -= 22.5f;
            }
            obj->work[1] += 25;
            obj->work[1] %= 180;

            decay = entry->swing - 0.05;
            entry->swing = decay;
            if (decay <= 0.0f) {
                entry->swing = 0.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = base;
                obj->work[1] = 0;
                obj->work[0] = DICE_BLOCK_WAIT;

                if (mbDiceMode == DICE_MODE_TURN_ORDER) {
                    for (i = 0; i < 4; i++) {
                        if (MBDiceData[i].se != -1) {
                            break;
                        }
                    }
                    
                    if (i == 4) {
                        if (GwSystem.current_board_index == 8) {
                            entry->se = HuAudFXPlay(830);
                        } else {
                            entry->se = HuAudFXPlay(788);
                        }
                        return;
                    }
                    entry->se = MBDiceData[i].se;
                } else if ((entry->seStopF == 0) && (mbDiceMode != DICE_MODE_TRAIN) &&
                           (entry->type != DICE_TYPE_NONE) && (mbDiceMode != DICE_MODE_HIT) &&
                           (mbDiceDispF != 0)) {
                    entry->se = HuAudFXPlay(788);
                    return;
                }
            }
            break;

        case DICE_BLOCK_WAIT:
            if (HmfPauseF == 0) {
                obj->trans.y = gPlayers[obj->work[3]].player_obj->coords.y
                              + mbDiceHeight
                              + (sindf(obj->work[1] * 2) * 10.0f * base);
                obj->work[1] += 5;
                obj->work[1] %= 180;
                return;
            }
            break;

        case DICE_BLOCK_BREAK:
            Hu3DExplodeSpinAngle = entry->swing;
            HmfModelObjAttrSet(*obj->model, 0x22000, 0x20000);
            Hu3DModelExplodeSet(*obj->model, entry->explodeShrink, entry->explodeSpread, 2);
            if (HmfPauseF == 0) {
                entry->swing += 39.0f;
                entry->explodeShrink += 0.05f;
                entry->explodeSpread = ((10.0f - entry->explodeSpread) / 30.0f) + entry->explodeSpread;
                if (entry->explodeShrink > 1.0f) {
                    MBDiceBlockKill(obj->work[3]);
                }
            }
            break;
    }
}

// Keep the rolled number above the player and move it toward its place on screen.
void sMBDiceNumberMain(omObjData *obj) {
    MBDiceWork *entry;
    Vec pos;
    Vec2f pos2d;
    u32 roll;

    entry = &MBDiceData[obj->work[3]];

    if ((obj->work[0] == 0) && (HmfPauseF == 0)) {
        obj->scale.x = (sindf(obj->rot.x) * obj->scale.z) + 1.0f;
        obj->rot.x += 20.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
        obj->scale.z -= 0.15;
        if (obj->scale.z <= 0.0f) {
            obj->scale.x = 1.0f;
            obj->work[0] = 1;
        }
    }

    SprScaleSet(entry->sprites[obj->work[1]], 0, obj->scale.x / 2.0f, obj->scale.x / 2.0f);
    SprScaleSet(entry->sprites[obj->work[1]], 1, obj->scale.x / 2.0f, obj->scale.x / 2.0f);

    if (entry->eventFace == 0) {
        roll = obj->work[1];
        HuSprAnmSet(entry->sprites[roll], 0, entry->rollValue[roll] % 10, 0);
        HuSprAnmModeSet(entry->sprites[obj->work[1]], 0, HUSPR_ANM_FRAMES);

        roll = obj->work[1];
        HuSprAnmSet(entry->sprites[roll], 1, entry->rollValue[roll] / 10, 0);
        HuSprAnmModeSet(entry->sprites[obj->work[1]], 1, HUSPR_ANM_FRAMES);
    }

    pos.x = gPlayers[obj->work[3]].player_obj->coords.x;
    pos.y = gPlayers[obj->work[3]].player_obj->coords.y + mbDiceHeight + obj->trans.y;
    pos.z = gPlayers[obj->work[3]].player_obj->coords.z;
    MBCamera3Dto2D(&pos, &pos2d);

    SprPosSet(entry->sprites[obj->work[1]], 0, pos2d.x, pos2d.y - 8.0f);

    if ((pos2d.x >= 0.0f) && (pos2d.x <= 320.0f) &&
        (pos2d.y >= 0.0f) && (pos2d.y <= 240.0f)) {
        sMBDiceNumberPosSet(obj->work[3], obj->work[1], 160,
                                         120 - (s32)(MBCameraZoomGet() * 24.0f));
    }
}

// Object function that keeps the rolled number on screen above the player. It first bounces the number's scale, which settles at 1.
void sMBDiceNumberFollowMain(omObjData *obj) {
    MBDiceWork *entry;
    Vec pos;
    Vec2f pos2d;
    s8 roll;

    entry = &MBDiceData[obj->work[3]];

    if ((obj->work[0] == 0) && (HmfPauseF == 0)) {
        obj->scale.x = (sindf(obj->rot.x) * obj->scale.z) + 1.0f;
        obj->rot.x += 20.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }

        obj->scale.z -= 0.05;
        if (obj->scale.z <= 0.0f) {
            obj->scale.x = 1.0f;
            obj->work[0] = 1;
        }
    }

    SprScaleSet(entry->sprites[entry->rollValueIdx], 0, obj->scale.x, obj->scale.x);

    if (entry->eventFace == 0) {
        roll = entry->rollValueIdx;
        HuSprAnmSet(entry->sprites[roll], 0, entry->rollValue[roll], 0);
        HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], 0, HUSPR_ANM_FRAMES);
    }

    pos.x = gPlayers[obj->work[3]].player_obj->coords.x;
    pos.y = gPlayers[obj->work[3]].player_obj->coords.y + mbDiceHeight + obj->trans.y;
    pos.z = gPlayers[obj->work[3]].player_obj->coords.z;
    MBCamera3Dto2D(&pos, &pos2d);

    SprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d.x, pos2d.y);
}

// Clear all rolled and forced numbers.
void MBDiceValInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < DICE_TOTAL; j++) {
            MBDiceData[i].rollValue[j] = 0;
            MBDiceData[i].predecidedRollValue[j] = 0;
        }
    }
    mbDiceRolledF = 0;
}

// Reset the dice state of every player.
void MBDiceInit(void) {
    MBDiceWork *entry;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        entry = &MBDiceData[i];

        for (j = 0; j < DICE_TOTAL; j++) {
            entry->sprites[j] = -1;
            entry->predecidedRollValue[j] = 0;
        }

        entry->rollValueIdx = 0;
        entry->blockModel = -1;
        entry->model2 = -1;
        entry->texFile2 = NULL;
        entry->texAnimData = -1;
        entry->numberAnim = -1;
        entry->numberAnimUse = 0;
        entry->dice = NULL;
        entry->obj2 = NULL;
        entry->omObj = NULL;
        entry->numberDispF = 0;
        entry->eventFace = 0;
        entry->se = -1;
        entry->seStopF = 0;
        entry->nextType = -1;
    }

    mbDiceMode = DICE_MODE_NORMAL;
    mbDiceWork = 1;
    mbDiceHeight = 25.0f;
    mbDiceDispF = 1;
    mbDiceNum = 1;
}

// Make the sprites for the player's current number.
void MBDiceNumberSprCreate(s32 diceNo) {
    s32 files[9] = { 0xA00DB, 0xA00DC, 0xA0199, 0xA0198, 0xA000B, 0xA000C, 0xA000D, 0xA00DD, 0xA00DC };
    MBDiceWork *dice = &MBDiceData[diceNo];
    void *data;
    s32 i;

    if (dice->eventFace != 0) {
        data = DataRead(files[dice->eventFace - 1]);
        dice->numberAnim = SprAnimRead(data);
        dice->numberAnimUse = 1;
        DataClose(data);
    } else if (diceNo != 0 && MBDiceData[0].numberAnim != -1) {
        dice->numberAnim = MBDiceData[0].numberAnim;
        MBDiceData[0].numberAnimUse++;
    } else if (dice->rollValueIdx == 0 || mbDiceNum == 1) {
        data = DataRead(0xA0008);
        dice->numberAnim = SprAnimRead(data);
        dice->numberAnimUse = 1;
        DataClose(data);
    }
    dice->sprites[dice->rollValueIdx] = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(dice->sprites[dice->rollValueIdx], i, dice->numberAnim, 0);
        SprPrioSet(dice->sprites[dice->rollValueIdx], i, 0x4000);
        SprAttrSet(dice->sprites[dice->rollValueIdx], i, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprAnmSpeedSet(dice->sprites[dice->rollValueIdx], i, 0.0f);
        SprScaleSet(dice->sprites[dice->rollValueIdx], i, 0.0f, 0.0f);
        if (dice->eventFace == 0) {
            HuSprAnmSet(dice->sprites[dice->rollValueIdx], i, 0, 0);
        }
        HuSprAnmModeSet(dice->sprites[dice->rollValueIdx], i, HUSPR_ANM_FRAMES);
    }
    dice->numberDispF = 1;
}

// Show the player's current rolled number.
void MBDiceNumberDisp(s32 playerNo) {
    MBDiceWork *entry;
    omObjData *obj;
    Vec pos;
    Vec2f pos2d;
    s8 roll;

    entry = &MBDiceData[playerNo];

    if (entry->rollValue[entry->rollValueIdx] != 0 || entry->eventFace != 0) {
        if ((entry->dice == NULL) || (entry->dice->work[0] == DICE_BLOCK_BREAK)) {
            pos.x = gPlayers[playerNo].player_obj->coords.x;
            pos.y = gPlayers[playerNo].player_obj->coords.y + mbDiceHeight;
            pos.z = gPlayers[playerNo].player_obj->coords.z;
            MBCamera3Dto2D(&pos, &pos2d);

            if (entry->sprites[entry->rollValueIdx] == -1) {
                MBDiceNumberSprCreate(playerNo);
                entry->numberDispF = 0;
            } else {
                roll = entry->rollValueIdx;
                HuSprAnmSet(entry->sprites[roll], 0, entry->rollValue[roll], 0);
                SprPrioSet(entry->sprites[entry->rollValueIdx], 0, 0x4000);
                HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], 0, HUSPR_ANM_FRAMES);
            }

            if ((MBOvlReturnCheck() == 0) && (mbDiceMode == DICE_MODE_NORMAL)) {
                sMBDiceNumberPosSet(playerNo, entry->rollValueIdx, pos2d.x, pos2d.y - 8.0f);
            } else {
                SprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d.x, pos2d.y);
            }

            if ((pos2d.x >= 0.0f) && (pos2d.x <= 320.0f) &&
                (pos2d.y >= 0.0f) && (pos2d.y <= 240.0f)) {
                SprPosSet(entry->sprites[entry->rollValueIdx], 0, 160,
                                    120 - (s32)(MBCameraZoomGet() * 24.0f));
            }

            SprAttrReset(entry->sprites[entry->rollValueIdx], 0, HUSPR_ATTR_DISPOFF);

            if (entry->omObj == NULL) {
                if ((MBOvlReturnCheck() == 0) && (mbDiceMode == DICE_MODE_NORMAL)) {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberMain);
                    entry->omObj = obj;
                    obj->scale.z = 3.0f;
                    obj->work[1] = entry->rollValueIdx;
                } else {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberFollowMain);
                    entry->omObj = obj;
                    obj->scale.z = 1.0f;
                }
                obj->work[0] = 0;
                obj->work[3] = playerNo;
                obj->scale.x = 0.0f;
                obj->rot.x = 270.0f;
                obj->trans.y = 0.0f;
            }
        }
    }
}

// Choose the number: a forced value if one was set, otherwise random for the dice type.
void sMBDiceValDecide(s32 playerNo) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    s8 forcedRoll;
    s32 i;

    if (entry->numberDispF == 0) {
        if (entry->rollValueIdx == 0) {
            MBDiceNumberKill(playerNo);
        }
    }

    entry->numberDispF = 0;

    if (mbDiceMode == DICE_MODE_EVENT) {
        entry->eventFace = (rand8() % 3) + 1;
        if (entry->eventFace != 1) {
            entry->eventFace = 2;
        }
    } else if (mbDiceMode == DICE_MODE_STAR) {
        entry->eventFace = (rand8() % 3) + 8;
        if (entry->eventFace != 9) {
            entry->eventFace = 8;
        }
    } else if (mbDiceMode == DICE_MODE_TRAIN) {
        if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
            entry->eventResult = entry->eventFace = entry->predecidedRollValue[entry->rollValueIdx];
            entry->predecidedRollValue[entry->rollValueIdx] = 0;
        } else {
            entry->eventResult = entry->eventFace = (rand8() % 6) + 3;
            if (entry->eventFace != 3) {
                entry->eventResult = entry->eventFace = 4;
            }
        }
    } else if (mbDiceMode == DICE_MODE_HIT) {
        entry->eventResult = entry->eventFace = (rand8() % 3) + 5;
    } else if (mbDiceMode == DICE_MODE_TURN_ORDER) {
        do {
            if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
                entry->rollValue[entry->rollValueIdx] = entry->predecidedRollValue[entry->rollValueIdx];
                entry->predecidedRollValue[entry->rollValueIdx] = 0;
            } else {
                entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
            }

            for (i = 0; i < 5; i++) {
                if (i == playerNo) {
                    continue;
                }
                if (MBDiceData[i].rollValue[MBDiceData[i].rollValueIdx] == entry->rollValue[entry->rollValueIdx]) {
                    break;
                }
            }
        } while (i != 5);
    } else {
        switch (entry->type) {
            case DICE_TYPE_NORMAL:
            case DICE_TYPE_1:
            case DICE_TYPE_MUSHROOM:
            case DICE_TYPE_GOLDEN_MUSHROOM:
                forcedRoll = entry->predecidedRollValue[entry->rollValueIdx];
                if (forcedRoll != 0) {
                    entry->rollValue[entry->rollValueIdx] = forcedRoll;
                    entry->predecidedRollValue[entry->rollValueIdx] = 0;
                } else {
                    entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
                }
                break;

            case DICE_TYPE_SLOW:
                entry->rollValue[entry->rollValueIdx] = (rand8() % 3) + 1;
                break;

            case DICE_TYPE_NONE:
                entry->rollValue[entry->rollValueIdx] = 0;
                break;
        }
    }

    MBDiceNumberDisp(playerNo);
}

// Delete the player's rolled number object, if there is one.
void MBDiceNumberObjKill(s32 playerNo) {
    MBDiceWork* dice = &MBDiceData[playerNo];

    if (dice->omObj != NULL) {
        omDelObj(dice->omObj);
        dice->omObj = NULL;
    }
}

// Remove the number sprites. Returns how many things were removed.
s32 MBDiceNumberKill(s32 playerNo) {
    s32 count = 0;
    MBDiceWork *entry = &MBDiceData[playerNo];
    s32 i;

    entry->eventFace = 0;
    for (i = 0; i < DICE_TOTAL; i++) {
        if (entry->sprites[i] != -1) {
            count++;
            SprKill(entry->sprites[i]);
            entry->sprites[i] = -1;
        }
    }

    if (entry->numberAnim != -1) {
        if (entry->numberAnimUse != 0) {
            entry->numberAnimUse--;
            if (entry->numberAnimUse == 0) {
                SprAnimKill(entry->numberAnim);
                entry->numberAnim = -1;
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

// Count the number down by one (one step of movement), removing it at zero.
void MBDiceNumberDec(s32 playerNo) {
    MBDiceWork* dice = &MBDiceData[playerNo];

    dice->rollValue[dice->rollValueIdx]--;
    if (dice->rollValue[dice->rollValueIdx] <= 0) {
        MBDiceNumberKill(playerNo);
    }
}

// Hide the player's dice block model, if there is one.
void MBDiceBlockDispOff(s32 playerNo) {
    if (MBDiceData[playerNo].blockModel != -1) {
        Hu3DModelAttrChange(MBDiceData[playerNo].blockModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Hides the player's dice block and keeps it hidden.
void MBDiceBlockHide(s32 playerNo) {
    mbDiceDispF = 0;
    MBDiceBlockDispOff(playerNo);
}

// Show the player's dice block model, unless dice display has been turned off.
void MBDiceBlockDispOn(s32 playerNo) {
    if (mbDiceDispF != 0) {
        if (MBDiceData[playerNo].blockModel != -1) {
            Hu3DModelAttrChange(MBDiceData[playerNo].blockModel, HU3D_ATTR_DISPOFF, 0);
        }
    }
}

// Turn dice display back on and show the player's dice block.
void MBDiceBlockShow(s32 playerNo) {
    mbDiceDispF = 1;
    MBDiceBlockDispOn(playerNo);
}

// Force the type of the player's next block.
void MBDiceTypeNextSet(s32 playerNo, s8 type) {
    MBDiceData[playerNo].nextType = type;
}

// Make the player's dice block with the texture for its type. Returns the sound handle.
s16 MBDiceBlockCreate(s32 playerNo) {
    MBDiceWork *entry;
    omObjData *dice;
    f32 chance;
    s8 val;
    s32 rot;
    s32 tile;
    s32 i;
    s16 ret;

    mbDiceReverseSpinF = 0;
    entry = &MBDiceData[playerNo];
    
    if (entry->blockModel != -1) {
        return -1;
    }
    
    if (entry->rollValueIdx == 0) {
        MBDiceNumberKill(playerNo);
    }

    if (entry->nextType != -1) {
        entry->type = entry->nextType;
        entry->nextType = -1;
    } else {
        entry->type = DICE_TYPE_NORMAL;
        if (_CheckFlag(FLAG_DICE_SLOW) != 0) {
            entry->type = DICE_TYPE_SLOW;
            _ClearFlag(FLAG_DICE_SLOW);
        }
        if (mbDiceNum == 2) {
            entry->type = DICE_TYPE_MUSHROOM;
        } else if (mbDiceNum == 3) {
            entry->type = DICE_TYPE_GOLDEN_MUSHROOM;
            if (entry->rollValueIdx == 0) {
                if (playerNo != 4) {
                    if (mbDiceRolledF != 0) {
                        // With three blocks the first two are now and then made the same: 1 in 30, or 1 in 6 after three sevens.
                        chance = 6.0f;
                    } else {
                        chance = 30.0f;
                    }
                    if (MBRand(chance) == 0) {
                        val = (rand8() % 10) + 1;
                        entry->predecidedRollValue[1] = val;
                        entry->predecidedRollValue[0] = val;
                        mbDiceReverseSpinF = 1;
                    }
                }
            }
        }
        if (_CheckFlag(FLAG_DICE_NONE) != 0) {
            entry->type = DICE_TYPE_NONE;
        }
    }

    entry->blockModel = Hu3DModelCreate(DataRead(MBDiceBlockModelTbl[entry->type]), 0x6A9);
    Hu3DModelCameraSet(entry->blockModel, 1);
    Hu3DModelScaleSet(entry->blockModel, 0.0f, 0.0f, 0.0f);
    HmfModelObjAttrSet(entry->blockModel, 0x20000, 0x20000);

    if (entry->type != DICE_TYPE_NONE) {
        entry->texFile = DataRead(MBDiceBlockFaceTbl[entry->type]);
        entry->texAnim[0] = HmfAnimCreate(HmfModelData[entry->blockModel].hmf, entry->texFile, 0, "tile01_DEF");
        entry->texAnim[1] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile02_DEF");
        entry->texAnim[2] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile03_DEF");
        entry->texAnim[3] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile04_DEF");
        entry->texAnim[4] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile06_DEF");
        entry->texAnim[5] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile10_DEF");

        tile = rand8() % 10;
        rot = rand8() & 3;
        for (i = 0; i < 6; i++) {
            if ((entry->type < DICE_TYPE_SLOW)) {
                if ((entry->type >= 0)) {
                    HmfAnimBankSet(entry->texAnim[i], rot);
                }
            }
            HmfAnimFrameSet(entry->texAnim[i], tile);
        }
    } else {
        entry->texFile = NULL;
        for (i = 0; i < 6; i++) {
            entry->texAnim[i] = -1;
        }
        Hu3DMotionAttrChange(entry->blockModel, 0, HU3D_MOTATTR_LOOP);
    }

    Hu3DModelRemakeStatic(entry->blockModel);
    Hu3DModelVtxBufferCopy(entry->blockModel);

    dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
    entry->dice = dice;
    *dice->model = entry->blockModel;
    omSetStatBit(dice, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);

    dice->trans.x = gPlayers[playerNo].player_obj->coords.x;
    dice->trans.y = gPlayers[playerNo].player_obj->coords.y + mbDiceHeight;
    dice->trans.z = gPlayers[playerNo].player_obj->coords.z;

    if (mbDiceReverseSpinF == 0) {
        dice->rot.y = -90.0f;
    } else {
        dice->rot.y = 90.0f;
    }
    dice->scale.z =
    dice->scale.y =
    dice->scale.x =
    dice->rot.x =
    dice->rot.z = 0.0f;
    dice->work[0] = DICE_BLOCK_APPEAR;
    dice->work[1] = 135;
    dice->work[2] = 0;
    dice->work[3] = playerNo;

    entry->swing = 1.0f;
    entry->explodeShrink = 0.0f;
    entry->explodeSpread = 1.0f;

    mbDiceMode = DICE_MODE_NORMAL;
    ret = -1;
    switch (entry->type) {
        case DICE_TYPE_NORMAL:
            if (mbDiceMode != DICE_MODE_HIT) {
                ret = HuAudFXPlay(0x31A);
            } else {
                HuAudFXPlay(0x34B);
            }
            break;
        case DICE_TYPE_1:
            HuAudFXPlay(0x31A);
            break;
        case DICE_TYPE_MUSHROOM:
            HuAudFXPlay(0x357);
            break;
        case DICE_TYPE_SLOW:
            HuAudFXPlay(0x31A);
            break;
        case DICE_TYPE_GOLDEN_MUSHROOM:
            HuAudFXPlay(0x358);
            break;
        case DICE_TYPE_NONE:
            HuAudFXPlay(0x356);
            break;
        default:
            HuAudFXPlay(0x34B);
            break;
    }

    return ret;
}

// Create the player's block model above the player, with up to six face animations, and the object that runs it. Does nothing if the player already has a block.
void sMBDiceBlockFileCreate(s32 playerNo, s32 modelDataNum, s32 texDataNum, char *nameTbl[]) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    omObjData *dice;
    s32 i;

    if (entry->blockModel == -1) {
        if (mbDiceMode == DICE_MODE_TURN_ORDER) {
            mbDiceHeight = 250.0f;
        } else {
            mbDiceHeight = 25.0f;
        }

        MBDiceNumberKill(playerNo);
        entry->type = DICE_TYPE_NORMAL;

        entry->blockModel = Hu3DModelCreate(DataRead(modelDataNum), 0x6A9);
        Hu3DModelCameraSet(entry->blockModel, 1);
        Hu3DModelScaleSet(entry->blockModel, 0.0f, 0.0f, 0.0f);
        HmfModelObjAttrSet(entry->blockModel, 0x20000, 0x20000);
        
        
        if (texDataNum != -1) {
            entry->texFile = DataRead(texDataNum);
        } else {
            entry->texFile = NULL;
        }

        for (i = 0; i < 6; i++) {
            if (nameTbl[i] != NULL) {
                if (i == 0) {
                    entry->texAnim[0] = HmfAnimCreate(HmfModelData[entry->blockModel].hmf, entry->texFile, 0, nameTbl[0]);
                } else {
                    entry->texAnim[1] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, nameTbl[i]); // always 1, not i
                }
            } else {
                entry->texAnim[i] = -1;
            }
        }

        Hu3DModelRemakeStatic(entry->blockModel);
        Hu3DModelVtxBufferCopy(entry->blockModel);
        mbDiceReverseSpinF = 0;

        dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
        entry->dice = dice;
        dice->model[0] = entry->blockModel;
        omSetStatBit(dice, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        dice->trans.x = gPlayers[playerNo].player_obj->coords.x;
        dice->trans.y = gPlayers[playerNo].player_obj->coords.y + mbDiceHeight;
        dice->trans.z = gPlayers[playerNo].player_obj->coords.z;
        dice->rot.y = -90.0f;
        dice->scale.z =
        dice->scale.y =
        dice->scale.x =
        dice->rot.x =
        dice->rot.z = 0.0f;
        dice->work[0] = DICE_BLOCK_APPEAR;
        dice->work[1] = 135;
        dice->work[2] = 0;
        dice->work[3] = playerNo;

        entry->swing = 1.0f;
        entry->explodeShrink = 0.0f;
        entry->explodeSpread = 1.0f;

        HuAudFXPlay(0x34B);
    }
}

// Unused in the game: creates an event block with two faces. type picks the face pictures.
void sMBDiceBlockEventCreate(s32 diceNo, s32 type) {
    char* anims[6] =  {"donkeyxi_DEF", "starxi_DEF", NULL, NULL, NULL, NULL};
    s32 files[2];

    files[0] = 0xA00D8;
    files[1] = 0xA00D9;
    sMBDiceBlockFileCreate(diceNo, 0xA00D7, files[type], anims);
    mbDiceMode = DICE_MODE_EVENT;
    mbDiceEventType = type;
}

// Unused in the game: creates a block with a star face.
void sMBKakusiStarBlockCreate(s32 playerNo) {
    char* anims[6] =  {"donkeyxi_DEF", "starxi_DEF", NULL, NULL, NULL, NULL};

    sMBDiceBlockFileCreate(playerNo, 0xA00D7, 0xA00DA, anims);
    mbDiceMode = DICE_MODE_STAR;
}

// Creates the block of the train in Western Land (no face animations).
void sMBKakusiCoinBlockCreate(s32 playerNo) {
    char* anims[6] =  {NULL, NULL, NULL, NULL, NULL, NULL};

    sMBDiceBlockFileCreate(playerNo, 0xA0193, -1, anims);
    mbDiceMode = DICE_MODE_TRAIN;
}

// Creates the plain hit block (no face animations).
void sMBHitBlockCreate(s32 playerNo) {
    char* anims[6] =  {NULL, NULL, NULL, NULL, NULL, NULL};

    sMBDiceBlockFileCreate(playerNo, 0xA0003, -1, anims);
    mbDiceMode = DICE_MODE_HIT;
}

// Free the player's dice or hit block: its models, face animations, data and objects.
void MBDiceBlockKill(s32 playerNo) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    s32 i;

    if (entry->blockModel != -1) {
        Hu3DModelKill(entry->blockModel);
        for (i = 0; i < 6; i++) {
            if (entry->texAnim[i] != -1) {
                HmfAnimKill2(entry->texAnim[i]);
            }
        }
        if (entry->texFile != NULL) {
            DataClose(entry->texFile);
        }
        omDelObj(entry->dice);
        entry->dice = NULL;
        entry->blockModel = -1;
    }

    if (entry->model2 != -1) {
        Hu3DModelKill(entry->model2);
        entry->model2 = -1;
        if (entry->obj2 != NULL) {
            omDelObj(entry->obj2);
            entry->obj2 = NULL;
        }
    }

    if (entry->texAnimData != -1) {
        HmfAnimKill2(entry->texAnimData);
        entry->texAnimData = -1;
    }

    if (entry->texFile2 != NULL) {
        DataClose(entry->texFile2);
        entry->texFile2 = NULL;
    }
}

// Free the blocks and rolled numbers of all five dice work entries.
void MBDiceKillAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MBDiceBlockKill(i);
        MBDiceNumberKill(i);
    }
}

// The player hits the block: roll the number and break the block.
void MBDiceBlockHit(s32 diceNo) {
    MBDiceWork *dice = &MBDiceData[diceNo];
    s32 count;
    s32 i;

    if (dice->blockModel == -1) {
        return;
    }
    dice->dice->work[0] = DICE_BLOCK_BREAK;
    if (mbDiceMode != DICE_MODE_HIT) {
        sMBDiceValDecide(diceNo);
    }
    if (mbDiceMode == DICE_MODE_TURN_ORDER) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (MBDiceData[i].se != -1) {
                count++;
            }
        }
    } else {
        count = 1;
    }
    if (count == 1) {
        HuAudFXStop(dice->se);
    }
    dice->se = -1;
    dice->seStopF = 0;
    switch (mbDiceMode) {
        case DICE_MODE_TRAIN:
            if (sMBDiceValEventGet(diceNo) == 0) {
                HuAudFXPlay(0xD);
            } else {
                HuAudFXPlay(0xC);
            }
            break;
        case DICE_MODE_EVENT:
            break;
        case DICE_MODE_HIT:
        case DICE_MODE_STAR:
            HuAudFXPlay(0x342);
            break;
        default:
            if (dice->type == DICE_TYPE_NONE) {
                HuAudFXPlay(0x342);
            } else {
                HuAudFXPlay(0x31B);
            }
            break;
    }
}

// The next blocks decide the turn order. They hang higher above the players.
void MBDiceTurnOrderSet(void) {
    mbDiceMode = DICE_MODE_TURN_ORDER;
    mbDiceHeight = 250.0f;
}

// Return 1 if the player has a dice block model, 0 if not.
s32 MBDiceBlockCheck(s32 playerNo) {
    if (~MBDiceData[playerNo].blockModel) {
        return 1;
    } else {
        return 0;
    }
}

// Set the value of the player's current roll.
void MBDiceValSet(s32 playerNo, s32 val) {
    MBDiceData[playerNo].rollValue[MBDiceData[playerNo].rollValueIdx] = val;
}

// Decides what the next roll will be.
void MBDiceValForceSet(s32 playerNo, s32 val) {
    MBDiceData[playerNo].predecidedRollValue[MBDiceData[playerNo].rollValueIdx] = val;
}

// Return the value of the player's current roll.
s32 MBDiceValGet(s32 playerNo) {
    return MBDiceData[playerNo].rollValue[MBDiceData[playerNo].rollValueIdx];
}

// Unused in the game: face rolled on an event block, counted from 0.
s32 sMBDiceTypeEventGet(s32 diceNo) {
    return MBDiceData[diceNo].eventFace - 1;
}

// Unused in the game: face rolled on a block with a star, counted from 0.
s32 sMBDiceTypeHitGet(s32 diceNo) {
    return MBDiceData[diceNo].eventFace - 8;
}

// Face rolled on the block of the train: 0 is back, 1 is forward.
s32 sMBDiceValEventGet(s32 diceNo) {
    return MBDiceData[diceNo].eventResult - 3;
}

// Unused in the game: face of a plain block, counted from 0.
s32 sMBDiceValHitGet(s32 diceNo) {
    return MBDiceData[diceNo].eventResult - 5;
}

// Run the rolls for a turn, including the doubles and triples coin bonuses when more than one block is used.
void sMBDiceRollProc(void) {
    f32 angle;
    f32 angle2;
    s32 step;
    s32 timer;
    s32 rolls;
    s32 i;
    s32 j;
    s16 *posX;
    s16 *posY;
    DiceRollData *work;
    MBDiceWork *dice;

    timer = 0;
    work = HuPrcCurrentGet()->user_data;
    dice = &MBDiceData[work->playerNo];
    rolls = 0;
    while (TRUE) {
        // 0 a new block, 1 waiting for the jump, 2 the jump, 3 the block is hit.
        switch (work->state) {
            case 0:
                mbDiceWork = 0;
                MBDiceBlockCreate(work->playerNo);
                mbDiceWork = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if (((gPlayers[work->playerNo].flags & PLAYER_IS_CPU) || (HuPadBtnDown[gPlayers[work->playerNo].port] & A_BUTTON)) && !(HmfModelData[MBDiceData[work->playerNo].blockModel].attr & 4) && (_CheckFlag(FLAG_DICE_NONE) == 0)) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(gPlayers[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;
            case 2:
                if (++timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBPlayerMotionShiftSet(work->playerNo, -1, 0, 0xA, 2);
                    work->state++;
                }
                break;
            case 3:
                HuPrcSleep(20);
                rolls++;
                // One more block: move this number aside.
                if (rolls != mbDiceNum) {
                    HuPrcSleep(10);
                    timer = 0;
                    MBDiceNumberObjKill(work->playerNo);
                    posX = &mbDiceNumberPosTbl[rolls - 1][0];
                    posY = &mbDiceNumberPosTbl[rolls - 1][1];
                    sMBDiceNumberPosSet(work->playerNo, dice->rollValueIdx, *posX, *posY);
                    dice->rollValueIdx++;
                    work->state = 0;
                } else {
                    if (mbDiceNum != 1) {
                        HuPrcSleep(10);
                        MBDiceNumberObjKill(work->playerNo);
                        posX = &mbDiceNumberPosTbl[rolls - 1][0];
                        posY = &mbDiceNumberPosTbl[rolls - 1][1];
                        sMBDiceNumberPosSet(work->playerNo, dice->rollValueIdx, *posX, *posY);
                        HuPrcSleep(20);
                        // Two or three of the same win coins: 10, or 20 for two sevens; 20, or 50 for three sevens.
                        if (mbDiceNum == 2) {
                            if (dice->rollValue[0] == dice->rollValue[1]) {
                                HuAudFXPlay(0x378);
                                if (dice->rollValue[0] == 7) {
                                    MBPlayerVibrate(-1, 3);
                                } else {
                                    MBPlayerVibrate(-1, 2);
                                }
                                for (j = 0; j < 37; j++) {
                                    angle = j * 5 * 4;
                                    SprScaleSet(dice->sprites[0], 0, sindf(angle) * 0.5f + 1.0f, sindf(angle) * 0.5f + 1.0f);
                                    SprScaleSet(dice->sprites[1], 0, sindf(angle) * 0.5f + 1.0f, sindf(angle) * 0.5f + 1.0f);
                                    if (dice->rollValue[0] == 0xA) {
                                        SprScaleSet(dice->sprites[0], 1, sindf(angle) * 0.5f + 1.0f, sindf(angle) * 0.5f + 1.0f);
                                        SprScaleSet(dice->sprites[1], 1, sindf(angle) * 0.5f + 1.0f, sindf(angle) * 0.5f + 1.0f);
                                    }
                                    HuPrcVSleep();
                                }
                                HuAudFXPlay(0x11F);
                                if (dice->rollValue[0] == 7) {
                                    MBDlgWinExec(3, 0x232);
                                    MBCoinChangeCreate(work->playerNo, 20);
                                    MBCoinTakeCreate(work->playerNo, 20);
                                } else {
                                    MBDlgWinExec(3, 0x234);
                                    MBCoinChangeCreate(work->playerNo, 10);
                                    MBCoinTakeCreate(work->playerNo, 10);
                                }
                                CharFXPlay(0x103, gPlayers[work->playerNo].character);
                                MBPlayerMotionSet(work->playerNo, 5, 0);
                                HuPrcSleep(30);
                                MBPlayerMotionSet(work->playerNo, -1, 2);
                            }
                        } else {
                            if ((mbDiceNum == 3) && (work->playerNo != 4)) {
                                if ((dice->rollValue[0] == dice->rollValue[1]) && (dice->rollValue[0] == dice->rollValue[2])) {
                                    if (dice->rollValue[0] == 7) {
                                        mbItemBtnF = 0;
                                        HuAudSubSeqPlay(0x60);
                                        MBPlayerVibrate(-1, 4);
                                    } else {
                                        HuAudFXPlay(0x378);
                                        MBPlayerVibrate(-1, 3);
                                    }
                                    for (i = 0; i < 73; i++, HuPrcVSleep()) {
                                        timer = i;
                                        step = i * 4 + timer;
                                        angle2 = step * 4;
                                        SprScaleSet(dice->sprites[0], 0, sindf(angle2) * 0.5f + 1.0f, sindf(step) * 0.5f + 1.0f);
                                        SprScaleSet(dice->sprites[1], 0, sindf(angle2) * 0.5f + 1.0f, sindf(step) * 0.5f + 1.0f);
                                        SprScaleSet(dice->sprites[2], 0, sindf(angle2) * 0.5f + 1.0f, sindf(step) * 0.5f + 1.0f);
                                        if (dice->rollValue[0] == 0xA) {
                                            SprScaleSet(dice->sprites[0], 1, sindf(angle2) * 0.5f + 1.0f, sindf(step) * 0.5f + 1.0f);
                                            SprScaleSet(dice->sprites[1], 1, sindf(angle2) * 0.5f + 1.0f, sindf(step) * 0.5f + 1.0f);
                                            SprScaleSet(dice->sprites[2], 1, sindf(angle2) * 0.5f + 1.0f, sindf(step) * 0.5f + 1.0f);
                                        }
                                    }
                                    HuAudFXPlay(0x11F);
                                    if (dice->rollValue[0] == 7) {
                                        MBDlgWinExec(3, 0x233);
                                        MBCoinChangeCreate(work->playerNo, 50);
                                        MBCoinTakeCreate(work->playerNo, 50);
                                        mbDiceRolledF = 1;
                                    } else {
                                        MBDlgWinExec(3, 0x232);
                                        MBCoinChangeCreate(work->playerNo, 20);
                                        MBCoinTakeCreate(work->playerNo, 20);
                                    }
                                    CharFXPlay(0x103, gPlayers[work->playerNo].character);
                                    MBPlayerMotionSet(work->playerNo, 5, 0);
                                    HuPrcSleep(30);
                                    if (dice->rollValue[0] == 7) {
                                        mbItemBtnF = 1;
                                    }
                                    MBPlayerMotionSet(work->playerNo, -1, 2);
                                }
                            }
                        }
                        // The numbers move together and become their sum.
                        for (timer = 0; timer < 50; HuPrcVSleep(), timer += 2) {
                            sMBDiceNumberPosSet(work->playerNo, 0, mbDiceNumberPosTbl[0][0] + timer, mbDiceNumberPosTbl[0][1] + (timer / 2));
                            sMBDiceNumberPosSet(work->playerNo, 1, mbDiceNumberPosTbl[1][0] - timer, mbDiceNumberPosTbl[1][1] + (timer / 2));
                            if (mbDiceNum == 3) {
                                sMBDiceNumberPosSet(work->playerNo, 2, mbDiceNumberPosTbl[2][0], mbDiceNumberPosTbl[2][1] + (timer / 2));
                            }
                        }
                        if (mbDiceNum == 2) {
                            HuAudFXPlay(0x368);
                        } else if (mbDiceNum == 3) {
                            HuAudFXPlay(0x346);
                        }
                        mbDiceNum = 1;
                        dice->rollValueIdx = 0;
                        dice->rollValue[0] += dice->rollValue[1] + dice->rollValue[2];
                        dice->rollValue[2] = 0;
                        dice->rollValue[1] = 0;
                        MBDiceNumberKill(work->playerNo);
                        MBDiceNumberDisp(work->playerNo);
                        HuPrcSleep(20);
                    }
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Start the dice roll process for a player and return it.
Process* MBDiceRollCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceRollProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// Process for the block that sends the train in Western Land forward or back.
void sMBDiceStarRollProc(void) {
    DiceRollData *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                mbDiceWork = 0;
                sMBKakusiCoinBlockCreate(work->playerNo);
                mbDiceWork = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if ((gPlayers[work->playerNo].flags & PLAYER_IS_CPU) || (HuPadBtnDown[gPlayers[work->playerNo].port] & A_BUTTON)) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(gPlayers[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;
            case 2:
                timer++;
                if (timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBPlayerMotionShiftSet(work->playerNo, -1, 0, 10, 2);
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

// Starts the process for the block of the train in Western Land.
Process* MBDiceStarRollCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceStarRollProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// The star comes out of the hidden block and goes to the player.
void sMBKakusiStarGetProc(void) {
    Vec target;
    GW_PLAYER *player;
    Object *star;
    Object *playerObj;
    MBTrail *glow;
    Object *block;
    f32 scale;
    f32 angle;
    s32 i;

    block = HuPrcCurrentGet()->user_data;
    player = BoardPlayerGet(CUR_PLAYER);
    HuAudFXPlay(844);
    star = MBModelCreate(25, NULL);
    star->flags |= 4;
    MBModelCameraFace(star);
    HuVecCopyXYZ(&star->coords, block->coords.x, block->coords.y + 10.0f, block->coords.z - 10.0f);
    HuVecCopyXYZ(&target, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
    star->velocity.x = 15.0f;
    glow = MBTrailCreate(star, 0);
    glow->scale = 0.1f;

    for (scale = 0.0f, i = 0; i < 6; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }

    HuPrcSleep(20);
    MBHitBlockWaitSet();

    while (TRUE) {
        if (mbHitBlockWaitF != 0) {
            HuPrcVSleep();
        } else {
            break;
        }
    }

    HuAudFXPlay(812);
    angle = 0.0f;
    playerObj = player->player_obj;
    HuVecCopyXYZ(&target, playerObj->coords.x, playerObj->coords.y - 10.0f, playerObj->coords.z);
    MBPlayerPosMoveCreate(&star->coords, &target, &star->coords, 40);

    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[star->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        HuPrcVSleep();
    }

    MBModelKill(star);
    MBTrailStop(glow);
    MBPlayerVibrate(-1, 5);
    HuAudSubSeqPlay(92);
    gPlayers[GwSystem.current_player_index].stars++;
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerMotionSet(-1, 6, 0);
    CharFXPlay(245, gPlayers[GwSystem.current_player_index].character);
    HuPrcSleep(60);
    omDelPrcObj(NULL);
}

// Runs the scene where the player gets the star and waits for its end.
static void sMBKakusiStarGet(Object* playerObj) {
    Process* proc;

    mbItemBtnF = 0;
    proc = omAddPrcObj(sMBKakusiStarGetProc, 0x4800U, 0, 0);
    proc->user_data = playerObj;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// Process for a hidden Star block: the block appears, the player jumps into it and then the Star is awarded.
void sMBKakusiStarProc(void) {
    DiceRollData *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                mbDiceWork = 0;
                sMBHitBlockCreate(work->playerNo);
                mbDiceWork = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if (mbHitBlockWaitF == 0) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(gPlayers[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;
            case 2:
                timer++;
                if (timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBPlayerMotionShiftSet(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;
            case 3:
                sMBKakusiStarGet(gPlayers[work->playerNo].player_obj);
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the hidden star block for a player and returns the process.
Process* MBKakusiStarCreate(s32 playerNo) {
    Process* proc;
    DiceRollData* work;

    proc = omAddPrcObj(sMBKakusiStarProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    mbHitBlockWaitF = 0;
    return proc;
}

// Process that shows a coin model at an object's x and z for five frames, turning it, then deletes it.
void sMBCoinPopMain(void) {
    Object* coin;
    Object* object;
    f32 angle;
    s32 i;
    
    object = HuPrcCurrentGet()->user_data;
    coin = MBModelCreate(0x18U, NULL);
    HuVecCopyXYZ(&coin->coords, object->coords.x, 0.0f, object->coords.z);
    HuVecCopyXYZ(&coin->scale, 2.0f, 2.0f, 2.0f);
    coin->velocity.x = 35.0f;
    angle = (f32) MBRand(360.0f);

    for (i = 0; i < 5; i++) {
        HuPrcVSleep();
        coin->velocity.x += 3.0f;
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[coin->omObj1->model[0]].mtx, angle);
    }

    MBModelKill(coin);
    omDelPrcObj(NULL);
}

// Start the coin effect over an object.
static void sMBCoinPopCreate(Object* object) {
    omAddPrcObj(sMBCoinPopMain, 0x4800, 0, 0)->user_data = object;
}

// Hidden coin block: 20 coins, one at a time.
void sMBKakusiCoinProc(void) {
    DiceRollData *work;
    s32 i;

    work = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        switch (work->state) {
            case 0:
                mbDiceWork = 0;
                sMBHitBlockCreate(work->playerNo);
                mbDiceWork = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if (mbHitBlockWaitF == 0) {
                    work->state++;
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;
            case 2:
                MBHitBlockWaitSet();
                for (i = 0; i < 20; i++) {
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(gPlayers[work->playerNo].player_obj, 8.0f, -2.4f);
                    HuPrcSleep(2);
                    sMBCoinPopCreate(gPlayers[work->playerNo].player_obj);
                    MBCoinTakeCreate(work->playerNo, 1);
                    if (i == 19) {
                        MBDiceBlockHit(work->playerNo);
                    }
                    MBModelJumpWait(gPlayers[work->playerNo].player_obj);
                }
                CharFXPlay(259, gPlayers[work->playerNo].character);
                MBPlayerMotionSet(work->playerNo, 5, 0);
                work->state++;
                break;
            case 3:
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the hidden coin block for a player and returns the process.
Process* MBKakusiCoinCreate(s32 playerNo) {
    Process* proc;
    DiceRollData* work;

    proc = omAddPrcObj(sMBKakusiCoinProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    mbHitBlockWaitF = 0;
    return proc;
}

// Return the hit block wait flag.
u8 MBHitBlockWaitGet(void) {
    return mbHitBlockWaitF;
}

// Set the hit block wait flag, which holds a hidden block process back.
void MBHitBlockWaitSet(void) {
    mbHitBlockWaitF = 1;
}

// Clear the hit block wait flag.
void MBHitBlockWaitReset(void) {
    mbHitBlockWaitF = 0;
}

// Stop the player's dice sound and remember that it was paused.
void MBDiceSoundStop(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];

    if (entry->se != -1) {
        HuAudFXStop(entry->se);
        entry->se = -1;
    }
    entry->seStopF = 1;
}

// Starts the sound of the dice block again if the block still rolls.
void MBDiceSoundResume(s32 playerNo) {
    MBDiceWork* entry;
    
    entry = &MBDiceData[playerNo];
    if ((entry->seStopF == 1) && (entry->blockModel != -1)) {
        if ((entry->dice != NULL) && (entry->dice->work[0] != DICE_BLOCK_BREAK) && (mbDiceMode != DICE_MODE_TRAIN) && (entry->type != DICE_TYPE_NONE) && (mbDiceMode != DICE_MODE_HIT)) {
            entry->se = HuAudFXPlay(788);
        }
    }
    entry->seStopF = 0;
}

// Set the dice mode.
void MBDiceModeSet(s8 mode) {
    mbDiceMode = mode;
}

// Picks the roll (0 to 2) whose value is set or read next.
void MBDiceValIdxSet(s32 playerNo, s8 idx) {
    MBDiceData[playerNo].rollValueIdx = idx;
}

// Set how many dice blocks the next roll uses. The number is kept once for all players.
void MBDiceNumSet(s32 playerNo, s32 num) {
    mbDiceNum = num;
}

// Place a number, showing the second digit when it is 10 or more.
static void sMBDiceNumberPosSet(s32 playerNo, s32 idx, s32 x, s32 y) {
    MBDiceWork *entry;

    entry = &MBDiceData[playerNo];

    if (entry->rollValue[idx] >= 10) {
        SprAttrReset(entry->sprites[idx], 1, HUSPR_ATTR_DISPOFF);
        SprPosSet(entry->sprites[idx], 0, x + 10, y);
        SprPosSet(entry->sprites[idx], 1, -0x1C, 0);
    } else {
        SprAttrSet(entry->sprites[idx], 1, HUSPR_ATTR_DISPOFF);
        SprPosSet(entry->sprites[idx], 0, x, y);
    }
}

// Move the player's dice block back above the player.
void MBDiceBlockPosReset(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];
    
    if (entry->dice != NULL) {
        entry->dice->trans.x = gPlayers[playerNo].player_obj->coords.x;
        entry->dice->trans.y = gPlayers[playerNo].player_obj->coords.y + mbDiceHeight;
        entry->dice->trans.z = gPlayers[playerNo].player_obj->coords.z;
    }
}

// Process that raises the music volume from 96 to 127 in steps, then ends.
static void sMBMusicFadeUpProc(void) {
    f32 volume = 96.0f;

    HuAudSeqVolSet(96);

    while (volume < 127.0f) {
        HuPrcVSleep();
        volume += 1.9375f;
        if (volume >= 127.0f) {
            volume = 127.0f;
        }
        HuAudSeqVolSet(volume);
    }
    omDelPrcObj(NULL);
}

// Process that lowers the music volume from 127 to 96 in steps, then ends.
static void sMBMusicFadeDownProc(void) {
    f32 volume = 127.0f;
    
    HuAudSeqVolSet(127);
    while (volume > 96.0f) {
        HuPrcVSleep();
        volume -= 1.9375f;
        if (volume <= 96.0f) {
            volume = 96.0f;
        }
        HuAudSeqVolSet(volume);
    }
    omDelPrcObj(NULL);
}

// Starts lowering the music from full volume (127) to 96.
void MBMusicFadeDown(void) {
    omAddPrcObj(sMBMusicFadeDownProc, 0xEFFF, 0, 0);
}

// Starts raising the music from volume 96 back to 127.
void MBMusicFadeUp(void) {
    omAddPrcObj(sMBMusicFadeUpProc, 0xEFFF, 0, 0);
}
