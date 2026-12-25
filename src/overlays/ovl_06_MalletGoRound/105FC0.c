/*
 * Mallet-Go-Round, an item minigame for one player. This file: entry, player, hammer and the rules.
 *
 * Six stacks of blocks turn in a circle, five with an item on top and one with Koopa Kid ("Baby Bowser"
 * in the text of the game). The player strikes them with a mallet. A stack of an item has two blocks and
 * that of Koopa Kid has one; the player gets the prize whose last block is broken. After each hit the
 * circle turns the other way. The time limit is ten seconds.
 *
 * Main runs the steps PHASE_... and leaves the result in malletGoRound_result (RESULT_...). 108DF0.c
 * has the disc and the prizes, 1088B0.c the helpers.
 */
#include "common.h"
#include "enums.h"
#include "game/mgplayer_defs.h"
#include "game/mgplayer.h"
#include "types.h"
#include "game/careffect.h"
#include "game/gamemes.h"
#include "game/mgitem.h"
#include "overlays/ovl_06.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "libfuncs.h"

/* keep an angle in the range 0 to 360 */
#define WRAP_NEGATIVE(angle) ((angle) < 0.0f ? (angle) + 360.0f : (angle))

/* does the slot that was hit have this many blocks */
#define SLOT_IS(count) (malletGoRound_slots[malletGoRound_hitSlot].level == (count))

/* let the pieces of the broken block fly from the slot; the upper and the lower block have models of their own */
#define UPDATE_PIECES(pieces, target)                                              \
    Hu3DModelExplodeSet(malletGoRound_discObj->model[pieces], malletGoRound_piecesFrame, malletGoRound_piecesScale, 1);     \
    Hu3DModelPosSet(malletGoRound_discObj->model[pieces],                                 \
        HmfModelData[malletGoRound_discObj->model[malletGoRound_hitSlot + (target)]].pos.x,         \
        HmfModelData[malletGoRound_discObj->model[malletGoRound_hitSlot + (target)]].pos.y,         \
        HmfModelData[malletGoRound_discObj->model[malletGoRound_hitSlot + (target)]].pos.z)

extern s8 malletGoRound_isGameOver; // the stack that was struck has sunk or the time is up
extern s8 malletGoRound_isPrizeDropStarted; // the items begin to fall on the stacks
extern s8 malletGoRound_isPrizeDropDone; // Koopa Kid stands on its stack too, the game can start
extern s8 malletGoRound_result; // RESULT_...
extern s8 malletGoRound_phase; // phase of the game (PHASE_...)
extern s8 malletGoRound_prizeItem; // prize that was won: PRIZE_KOOPA_KID or the item number plus 1, -1 none
extern s8 malletGoRound_isStopNext; // the disc stops at the next slot
extern s8 malletGoRound_discDir; // direction in which the disc turns, it changes with each hit
extern s8 malletGoRound_isHammerThrown; // the player lets go of the hammer
extern s8 malletGoRound_isPrizeFloating; // the item floats above the player
extern s8 malletGoRound_isDecided; // the last block of a stack was hit, the time stands still
extern s8 malletGoRound_isMusicDone; // the music has been faded out
extern f32 malletGoRound_playerShadowZ; // z offset of the player's shadow
extern s8 malletGoRound_isSwinging; // the player swings the hammer
extern s8 malletGoRound_isSwingEnd; // the swing has ended
extern s8 malletGoRound_missStep; // step of the motion after a hit that did not win yet
extern s32 malletGoRound_swingTimer; // frames since the swing began
extern s8 malletGoRound_isComReady; // the computer player has set its values
extern s8 malletGoRound_isComTargetSet; // the computer player has chosen a slot
extern s32 malletGoRound_comWaitTimer; // frames since the computer player acted
extern f32 malletGoRound_hammerSpeed; // speed of the hammer that was thrown
extern u32 malletGoRound_timeLeft; // frames left
extern f32 malletGoRound_bobAngle; // angle for the bobbing of the item
extern s8 malletGoRound_isPrizeWon; // an item was won; never read
extern f32 malletGoRound_discAngle; // angle of the disc
extern s8 malletGoRound_isDiscStopped; // the disc stands still after a hit
extern s8 malletGoRound_isKoopaKidLeaving; // an item was won, Koopa Kid leaves the disc
extern Vec malletGoRound_screenPos; // place of the screen picture
extern Vec malletGoRound_screenRot; // rotation of the screen picture
extern f32 malletGoRound_hitAngle; // angle of the disc when the hammer hits
extern f32 malletGoRound_piecesFrame; // how far the pieces of the broken block have flown
extern f32 malletGoRound_piecesScale; // size of the pieces
extern u16 malletGoRound_comLuck; // random number that decides if the computer player aims well
extern u16 malletGoRound_itemRateSum; // sum of the item rates up to now
extern u32 malletGoRound_itemRand; // random number for that item
extern s8 malletGoRound_comSlot; // slot at which the computer player aims
extern s8 malletGoRound_comItem; // slot of the item that the computer player wants
extern f32 malletGoRound_comAngle; // angle of the disc as the computer player sees it
extern s8 malletGoRound_introTimer; // frames before the start
extern s16 malletGoRound_endTimer; // frames since the result
extern s16 malletGoRound_endTime; // frames until the fade out
extern DiscSlot malletGoRound_slots[6]; // the six slots of the disc
extern omObjData *malletGoRound_hammerObj; // object of the hammer
extern omObjData *malletGoRound_sparkleObj; // object of the sparkles
extern omObjData *malletGoRound_prizeObj; // object of the items and Koopa Kid
extern omObjData *malletGoRound_playerObj; // object of the player
extern s8 malletGoRound_hitSlot; // slot that was hit last
extern s8 malletGoRound_playerNo; // number of the player who plays
extern omObjData *malletGoRound_discObj; // object of the disc

void malletGoRound_PlayerObjInit(omObjData *obj);
void malletGoRound_HammerInit(omObjData *obj);
void malletGoRound_PlayerInit(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z);
void malletGoRound_Main(omObjData *obj);
void malletGoRound_ScreenDraw(HuScrollBg *bg);
s32 malletGoRound_HammerRelease(omObjData *obj, omObjData *other);
void malletGoRound_DiscInit(omObjData *obj);
void malletGoRound_PrizeInit(omObjData *obj);
void malletGoRound_SparkleInit(omObjData *obj);
void malletGoRound_SparkleStart(void);
void malletGoRound_ExitCheck(omObjData *obj);
s32 malletGoRound_HammerGrab(omObjData *obj, omObjData *other);

// "STARTITEMGET!?"
const s16 malletGoRound_startText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0x8268, 0x8273, 0x8264, 0x826C, 0x8266, 0x8264, 0x8273, 0x8149, 0x8148, 0 };

// Starts the minigame and adds its objects.
void malletGoRound_OvlEntry(void) {
    s16 i;
    s16 sprite;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            malletGoRound_playerNo = 1;
            break;
        case 2:
            malletGoRound_playerNo = 2;
            break;
        case 3:
            malletGoRound_playerNo = 3;
            break;
        case 0:
        default:
            malletGoRound_playerNo = 0;
            break;
    }
    Hu3DAnimInit(5);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(20, 0);
    omSysObjInit();
    MgPhysicsInit();
    MgShadowTypeSet(1);
    Hu3DCamInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 2.865f, 80.0f, 8000.0f);
    Hu3DFogSet(0x800, 0x990, 0x40, 0x40, 0x40);
    malletGoRound_screenPos.x = -1377.9f;
    malletGoRound_screenPos.y = 1228.16f;
    malletGoRound_screenPos.z = -1393.0f;
    malletGoRound_screenRot.x = -10.054f;
    malletGoRound_screenRot.y = 44.302f;
    malletGoRound_screenRot.z = -22.851f;
    sprite = InitEspriteSlot(espFileLoad(0x160000), 0, 1);
    espDispOff(sprite);
    HuScrollBgCreate(100, espData[sprite].sprGrp, malletGoRound_ScreenDraw, 28.65f, &malletGoRound_screenPos, &malletGoRound_screenRot);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload(malletGoRound_startText, 1);
    MgObjNum = 0;
    MgPlayerNum = 0;
    malletGoRound_playerObj = omAddObj(6, 5, 46, -1, malletGoRound_PlayerObjInit);
    omSetStatBit(malletGoRound_playerObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    malletGoRound_hammerObj = omAddObj(16, 2, 0, -1, malletGoRound_HammerInit);
    malletGoRound_sparkleObj = omAddObj(8, 11, 11, -1, malletGoRound_SparkleInit);
    malletGoRound_prizeObj = omAddObj(9, 20, 5, -1, malletGoRound_PrizeInit);
    malletGoRound_discObj = omAddObj(10, 30, 0, -1, malletGoRound_DiscInit);
    omAddObj(0, 0, 0, -1, malletGoRound_ExitCheck);
    omAddObj(15, 0, 0, -1, malletGoRound_Main);
    InitFadeIn(0, 16);
}

// Sets the start values of a player object.
void malletGoRound_PlayerObjInit(omObjData *obj) {
    u8 character = gPlayers[malletGoRound_playerNo].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 file = CharFileNoTbl[character].model[0];

    malletGoRound_PlayerInit(obj, dir, file, malletGoRound_playerNo, -80.0f, -115.0f, -900.0f);
}

// Runs the player each frame.
void malletGoRound_PlayerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s16 *sprite = (s16 *)data->gameWork;
    s8 slot;
    s8 i;

    if (omPauseChk() + omAllPauseF == 0) {
        if (malletGoRound_isSwingEnd == 1) {
            malletGoRound_isSwinging = 0;
        }
        if (malletGoRound_isSwinging == 1) {
            if (malletGoRound_swingTimer == 0) {
                malletGoRound_hitAngle = malletGoRound_discAngle;
                malletGoRound_hitAngle = WRAP_NEGATIVE(malletGoRound_hitAngle);
                if (malletGoRound_discDir == 0) {
                    malletGoRound_hitAngle += 60.0f;
                    if (malletGoRound_hitAngle >= 360.0f) {
                        malletGoRound_hitAngle -= 360.0f;
                    }
                } else if (malletGoRound_hitAngle < 0.0f) {
                    malletGoRound_hitAngle += 360.0f;
                }
                slot = (s8)(malletGoRound_hitAngle / 60.0f) % 6;
                malletGoRound_hitSlot = slot;
                malletGoRound_isStopNext = 1;
                if (malletGoRound_slots[slot].level > 0) {
                    malletGoRound_slots[slot].timer = 40;
                    malletGoRound_slots[slot].hit = 1;
                }
                if (malletGoRound_slots[slot].level < 2 && malletGoRound_result == RESULT_NONE) {
                    malletGoRound_prizeItem = malletGoRound_slots[slot].item;
                    malletGoRound_isDecided = 1;
                    if (malletGoRound_prizeItem == PRIZE_KOOPA_KID) {
                        malletGoRound_result = RESULT_NOTHING;
                    } else {
                        if (malletGoRound_prizeItem == PRIZE_BOWSER_BOMB) {
                            malletGoRound_result = RESULT_BOWSER_BOMB;
                        } else {
                            malletGoRound_result = RESULT_ITEM;
                        }
                    }
                }
            }
            if (malletGoRound_swingTimer == 20) {
                HuAudFXPlay(0x142);
            }
            if (malletGoRound_swingTimer == 30) {
                HuAudFXPlay(0x143);
                if (malletGoRound_hitSlot == 0) {
                    HuAudFXPlay(0x140);
                }
                if (malletGoRound_result != RESULT_NONE && malletGoRound_isMusicDone == 0) {
                    HuAudSeqFadeOut(60);
                    malletGoRound_isMusicDone = 1;
                }
                HmfSprFrameSet(*sprite, 0);
                Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
                if (malletGoRound_slots[malletGoRound_hitSlot].level < 2) {
                    omVibrate(data->playerNo, 2, 2, 20);
                }
                Hu3DModelPosSet(obj->model[2], obj->trans.x - 200.0f, obj->trans.y + 40.0f, obj->trans.z);
                malletGoRound_piecesFrame = 0.0f;
                malletGoRound_piecesScale = 1.0f;
                if (SLOT_IS(2)) {
                    Hu3DModelAttrChange(malletGoRound_discObj->model[malletGoRound_hitSlot + 1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelRemakeStatic(malletGoRound_discObj->model[13]);
                    Hu3DModelVtxBufferCopy(malletGoRound_discObj->model[13]);
                    Hu3DModelAttrChange(malletGoRound_discObj->model[13], HU3D_ATTR_DISPOFF, 0);
                } else if (SLOT_IS(1)) {
                    if (malletGoRound_hitSlot != 0) {
                        Hu3DModelAttrChange(malletGoRound_discObj->model[malletGoRound_hitSlot + 7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelRemakeStatic(malletGoRound_discObj->model[14]);
                        Hu3DModelVtxBufferCopy(malletGoRound_discObj->model[14]);
                        Hu3DModelAttrChange(malletGoRound_discObj->model[14], HU3D_ATTR_DISPOFF, 0);
                    } else {
                        Hu3DModelAttrChange(malletGoRound_discObj->model[malletGoRound_hitSlot + 1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelRemakeStatic(malletGoRound_discObj->model[13]);
                        Hu3DModelVtxBufferCopy(malletGoRound_discObj->model[13]);
                        Hu3DModelAttrChange(malletGoRound_discObj->model[13], HU3D_ATTR_DISPOFF, 0);
                    }
                }
            }
            if (SLOT_IS(2)) {
                UPDATE_PIECES(13, 1);
            } else if (SLOT_IS(1)) {
                if (malletGoRound_hitSlot != 0) {
                    UPDATE_PIECES(14, 7);
                } else {
                    UPDATE_PIECES(13, 1);
                }
            }
            malletGoRound_piecesFrame += 0.05f;
            if (malletGoRound_piecesFrame >= 0.5f) {
                Hu3DModelAttrChange(malletGoRound_discObj->model[13], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(malletGoRound_discObj->model[14], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                malletGoRound_piecesFrame = 0.5f;
            } else {
                malletGoRound_piecesScale += 0.3f;
            }
            if (malletGoRound_result != RESULT_NOTHING && malletGoRound_prizeItem == -1) {
                switch (malletGoRound_missStep) {
                    case 0:
                        if (Hu3DMotionTimeGet(malletGoRound_playerObj->model[0]) >= Hu3DModelMotionMaxTimeGet(malletGoRound_playerObj->model[0])) {
                            Hu3DMotionCopy(malletGoRound_playerObj->model[0], malletGoRound_playerObj->motion[40]);
                            Hu3DMotionAttrChange(malletGoRound_playerObj->model[0], HU3D_MOTATTR_LOOP, 0);
                            Hu3DMotionOverlayClear(malletGoRound_playerObj->model[0]);
                            malletGoRound_missStep++;
                        }
                        break;
                    case 1:
                        if (Hu3DMotionTimeGet(malletGoRound_playerObj->model[0]) >= Hu3DModelMotionMaxTimeGet(malletGoRound_playerObj->model[0])) {
                            malletGoRound_isSwinging = 0;
                            if (malletGoRound_prizeItem != -1) {
                                malletGoRound_isSwingEnd = 1;
                            }
                            Hu3DMotionCopy(malletGoRound_playerObj->model[0], malletGoRound_playerObj->motion[0]);
                            Hu3DMotionAttrChange(malletGoRound_playerObj->model[0], HU3D_MOTATTR_LOOP, 0);
                            Hu3DMotionOverlayClear(malletGoRound_playerObj->model[0]);
                            malletGoRound_missStep = 0;
                        }
                        break;
                }
            }
            malletGoRound_swingTimer++;
        } else if (malletGoRound_isDiscStopped == 0 && malletGoRound_phase == PHASE_PLAY && (HuPadBtnDown[data->padNo] & A_BUTTON)) {
            Hu3DMotionCopy(obj->model[0], obj->motion[38]);
            Hu3DMotionAttrChange(malletGoRound_playerObj->model[0], HU3D_MOTATTR_LOOP, 0);
            Hu3DMotionOverlayClear(obj->model[0]);
            malletGoRound_swingTimer = 0;
            malletGoRound_isSwinging = 1;
        }
        for (i = 0; i < 6; i++) {
            if (malletGoRound_slots[i].hit == 1 && malletGoRound_slots[i].timer-- == 0) {
                if (malletGoRound_slots[i].level-- < 0) {
                    malletGoRound_slots[i].level = 0;
                }
                malletGoRound_slots[i].hit = 0;
            }
        }
    } else if (malletGoRound_isSwinging == 1) {
        if (SLOT_IS(2)) {
            UPDATE_PIECES(13, 1);
        } else if (SLOT_IS(1)) {
            if (malletGoRound_hitSlot != 0) {
                UPDATE_PIECES(14, 7);
            } else {
                UPDATE_PIECES(13, 1);
            }
        }
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z + malletGoRound_playerShadowZ);
}

// Steers a computer player.
void malletGoRound_PlayerComMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s8 sector;
    s8 i;

    if (omPauseChk() + omAllPauseF == 0) {
        if (malletGoRound_isComReady == 0) {
            malletGoRound_comItem = 1;
            malletGoRound_itemRateSum = 0;
            malletGoRound_itemRand = guRandom() % 101;
            for (i = 0; i < 5; i++) {
                malletGoRound_itemRateSum += mgItemOddsTbl[i];
                if (malletGoRound_itemRateSum >= malletGoRound_itemRand) {
                    malletGoRound_comItem = i + 1;
                    break;
                }
            }
            malletGoRound_comLuck = guRandom() % 100;
            malletGoRound_isComReady = 1;
        }
        if (malletGoRound_isComTargetSet == 0) {
            switch (gPlayers[data->playerNo].cpu_difficulty) {
                case 0:
                    if (malletGoRound_comLuck >= 30) {
                        malletGoRound_comSlot = (s8)(malletGoRound_comItem + guRandom() % 3 - 2) % 5;
                        if (malletGoRound_comSlot == 0) {
                            malletGoRound_comSlot = guRandom() % 3 + 1;
                        }
                    } else {
                        malletGoRound_comSlot = 0;
                    }
                    break;
                case 1:
                    if (malletGoRound_comLuck >= 20) {
                        malletGoRound_comSlot = (s8)(malletGoRound_comItem + guRandom() % 2 - 1) % 5;
                        if (malletGoRound_comSlot == 0) {
                            malletGoRound_comSlot = guRandom() % 3 + 1;
                        }
                    } else {
                        malletGoRound_comSlot = 0;
                    }
                    break;
                case 2:
                    if (malletGoRound_comLuck >= 10) {
                        malletGoRound_comSlot = (s8)(malletGoRound_comItem + guRandom() % 1) % 5;
                        if (malletGoRound_comSlot == 0) {
                            malletGoRound_comSlot = guRandom() % 3 + 1;
                        }
                    } else {
                        malletGoRound_comSlot = 0;
                    }
                    break;
                case 3:
                    if (malletGoRound_comLuck >= 5) {
                        malletGoRound_comSlot = malletGoRound_comItem;
                    } else {
                        malletGoRound_comSlot = 0;
                    }
                    break;
            }
            malletGoRound_isComTargetSet = 1;
        }
        if (malletGoRound_phase == PHASE_PLAY && (gPlayers[data->playerNo].flags & PLAYER_IS_CPU)) {
            malletGoRound_comAngle = malletGoRound_discAngle;
            malletGoRound_comAngle = WRAP_NEGATIVE(malletGoRound_comAngle);
            if (malletGoRound_discDir == 0) {
                malletGoRound_comAngle += 60.0f;
                if (malletGoRound_comAngle >= 360.0f) {
                    malletGoRound_comAngle -= 360.0f;
                }
            } else if (malletGoRound_comAngle < 0.0f) {
                malletGoRound_comAngle += 360.0f;
            }
            sector = (s8)(malletGoRound_comAngle / 60.0f) % 6;
            if (malletGoRound_comWaitTimer++ > 20) {
                if (malletGoRound_comSlot == sector) {
                    HuPadBtnDown[data->padNo] = A_BUTTON;
                    malletGoRound_isComTargetSet = 0;
                    malletGoRound_comWaitTimer = 0;
                } else {
                    HuPadBtnDown[data->padNo] = 0;
                }
            }
            HuPadBtn[data->padNo] = 0;
            HuPadStkX[data->padNo] = 0;
            HuPadStkY[data->padNo] = 0;
        }
    }
    malletGoRound_PlayerMain(obj);
}

// Moves the hammer.
void malletGoRound_HammerMain(omObjData *obj) {
    if (malletGoRound_isHammerThrown == 1) {
        if (obj->trans.y > -50.0f) {
            obj->rot.x -= 12.0f;
            if (obj->rot.x < 0.0f) {
                obj->rot.x += 360.0f;
            }
            obj->trans.z -= 10.0f;
            obj->trans.y += malletGoRound_hammerSpeed;
            malletGoRound_hammerSpeed -= 8.0f;
        } else {
            obj->trans.y = -50.0f;
        }
    }
}

// Loads the hammer.
void malletGoRound_HammerInit(omObjData *obj) {
    MgItemWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgItemWork));
    work->lifeTime = 0;
    work->active = 1;
    work->unk44 = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->timer = 0;
    work->velY = 1000.0f;
    work->type = 3;
    work->holdSpeedScale = 0.5f;
    work->flags = MG_ITEM_CARRY;
    obj->model[0] = ModelRead2(0x160003, 0x2B9);
    malletGoRound_HammerGrab(malletGoRound_playerObj, malletGoRound_hammerObj);
    obj->func = malletGoRound_HammerMain;
}

// Loads the model and motions of a player.
void malletGoRound_PlayerInit(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *data;
    s16 *sprite;
    void *anim;
    u16 id;

    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->gameWork = (s32)HuMemAllocTag(sizeof(s16), OM_OBJ_TAG);
    memset((void *)data->gameWork, 0, sizeof(s16));
    sprite = (s16 *)data->gameWork;
    obj->model[0] = ModelRead3(dir | file, 0x2B9);
    obj->model[1] = ModelRead3(0xD, 0x6B9);
    anim = DataRead(0x11);
    id = HmfSprModelCreate(anim, 0xAB9, 8);
    HuMemMemoryFreePerm(anim);
    obj->model[2] = HmfSprData[id].model;
    *sprite = id;
    data->playerNo = player;
    data->padNo = gPlayers[player].port;
    data->motionLockF = 0;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->velY = 1000.0f;
    data->stateFlags = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MotionRead(obj, 0, dir | 0xAF);
    MotionRead(obj, 1, dir | 1);
    MotionRead(obj, 13, dir | 0x54);
    MotionRead(obj, 14, dir | 0x57);
    MotionRead(obj, 38, dir | 0xB0);
    MotionRead(obj, 39, dir | 0x19);
    MotionRead(obj, 40, dir | 0xB1);
    MotionRead(obj, 41, dir | 0x56);
    obj->motion[39] = Hu3DModelMotionGet(obj->motion[39]);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgObjRotSet(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HmfModelObjAttrSet(obj->model[2], 0x70000000, 0x70000000);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], 6.0f, 6.0f, 6.0f);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionOverlaySet(obj->model[0], obj->motion[39], 2);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->func = malletGoRound_PlayerComMain;
}

// Unused in the game: "ITEM GET?"
const s16 malletGoRound_itemGetText[] = { 0x8268, 0x8273, 0x8264, 0x826C, 0x8140, 0x8266, 0x8264, 0x8273, 0x8148, 0 };

// Unused in the game: "ITEM GET!"
const s16 malletGoRound_itemGetText2[] = { 0x8268, 0x8273, 0x8264, 0x826C, 0x8140, 0x8266, 0x8264, 0x8273, 0x8149, 0 };

/* number for the board of each prize */
const s8 malletGoRound_prizeItems[] = { -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };

// The rules: start, time limit, winner and end.
void malletGoRound_Main(omObjData *obj) {
    s8 item;

    MgPlayStatUpdate();
    switch (malletGoRound_phase) {
        case PHASE_START:
            MgPlayStatInitSet();
            malletGoRound_introTimer = 0;
            PlayMusic(0x28);
            malletGoRound_phase++;
            break;
        case PHASE_WALK_IN:
            malletGoRound_playerObj->trans.z += 4.7777777f;
            if (malletGoRound_playerObj->trans.z < -550.0f) {
                malletGoRound_playerObj->trans.y += 1.0f;
            }
            if (malletGoRound_introTimer++ > 90) {
                Hu3DMotionCopy(malletGoRound_playerObj->model[0], malletGoRound_playerObj->motion[0]);
                Hu3DMotionAttrChange(malletGoRound_playerObj->model[0], HU3D_MOTATTR_LOOP, 0);
                Hu3DMotionOverlayClear(malletGoRound_playerObj->model[0]);
                malletGoRound_phase++;
            }
            break;
        case PHASE_STAND:
            malletGoRound_playerShadowZ -= 5.0f;
            if (malletGoRound_playerShadowZ <= -25.0f) {
                malletGoRound_isPrizeDropStarted = 1;
                MgPlayStatGameSet();
                malletGoRound_playerShadowZ = -25.0f;
                malletGoRound_phase++;
            }
            break;
        case PHASE_PRIZE_DROP:
            if (malletGoRound_isPrizeDropDone == 1) {
                GMesCreate(GMES_MES_START_A);
                malletGoRound_phase++;
            }
            break;
        case PHASE_START_MESSAGE:
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                GMesCreate(GMES_MES_TIMER, 30, 160, 24);
                GMesTimerValueSet(10);
                malletGoRound_phase++;
            }
            break;
        case PHASE_PLAY:
            if (malletGoRound_isGameOver == 1) {
                if (malletGoRound_result != RESULT_NOTHING && malletGoRound_prizeItem != PRIZE_KOOPA_KID) {
                    malletGoRound_isKoopaKidLeaving = 1;
                }
                MgPlayStatFinishSet();
                malletGoRound_phase++;
            } else {
                GMesTimerValueSet(malletGoRound_timeLeft / 30);
                if (malletGoRound_isDecided == 0) {
                    if (malletGoRound_timeLeft == 0) {
                        if (malletGoRound_result == RESULT_NONE) {
                            malletGoRound_isGameOver = 1;
                            malletGoRound_result = RESULT_NOTHING;
                        }
                        GMesTimerEnd();
                    } else {
                        malletGoRound_timeLeft--;
                    }
                }
            }
            break;
        case PHASE_FINISH_MESSAGE:
            GMesCreate(GMES_MES_FINISH_A);
            if (malletGoRound_timeLeft != 0) {
                GMesTimerEnd();
            }
            if (malletGoRound_isMusicDone == 0) {
                HuAudSeqFadeOut(45);
                malletGoRound_isMusicDone = 1;
            }
            if (malletGoRound_result == RESULT_NOTHING) {
                if (malletGoRound_prizeItem != PRIZE_KOOPA_KID) {
                    malletGoRound_phase += 2;
                } else {
                    malletGoRound_phase++;
                }
            } else {
                malletGoRound_phase++;
                if (malletGoRound_prizeItem != PRIZE_KOOPA_KID) {
                    malletGoRound_SparkleStart();
                    HuAudFXPlay(0x12E);
                }
            }
            break;
        case PHASE_PRIZE_RISE:
            if (malletGoRound_prizeItem != PRIZE_KOOPA_KID) {
                if (malletGoRound_prizeItem != PRIZE_KOOPA_KID) {
                    malletGoRound_isPrizeWon = 1;
                } else {
                    malletGoRound_isPrizeWon = 0;
                }
                malletGoRound_slots[malletGoRound_hitSlot].rise += 10.0f;
                malletGoRound_slots[malletGoRound_hitSlot].offsetZ -= 9.0f;
                if (malletGoRound_slots[malletGoRound_hitSlot].rise >= 220.0f) {
                    malletGoRound_isPrizeFloating = 1;
                    malletGoRound_slots[malletGoRound_hitSlot].rise = 220.0f;
                    malletGoRound_phase++;
                }
            } else {
                Hu3DMotionCopy(malletGoRound_prizeObj->model[1], malletGoRound_prizeObj->motion[2]);
                Hu3DMotionAttrChange(malletGoRound_prizeObj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                malletGoRound_phase++;
            }
            break;
        case PHASE_RESULT:
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                MgPlayStatExitSet();
                switch (malletGoRound_result) {
                    case RESULT_ITEM:
                        PlayMusic(0x53);
                        GMesCreate(GMES_MES_GOT_ITEM_A);
                        Hu3DMotionOverlayClear(malletGoRound_playerObj->model[0]);
                        malletGoRound_HammerRelease(malletGoRound_playerObj, malletGoRound_hammerObj);
                        malletGoRound_hammerObj->trans.x = malletGoRound_playerObj->trans.x - 50.0f;
                        malletGoRound_hammerObj->trans.y = malletGoRound_playerObj->trans.y + 10.0f;
                        malletGoRound_hammerObj->trans.z = malletGoRound_playerObj->trans.z;
                        malletGoRound_isHammerThrown = 1;
                        Hu3DMotionCopy(malletGoRound_playerObj->model[0], malletGoRound_playerObj->motion[13]);
                        CharVoicePlay(CharFileNoTbl[gPlayers[malletGoRound_playerNo].character].motionDir | 0x54);
                        malletGoRound_playerObj->rot.y = 228.0f;
                        malletGoRound_endTime = 135;
                        break;
                    case RESULT_NOTHING:
                        PlayMusic(0x56);
                        GMesCreate(GMES_MES_GAME_OVER);
                        Hu3DMotionOverlayClear(malletGoRound_playerObj->model[0]);
                        malletGoRound_HammerRelease(malletGoRound_playerObj, malletGoRound_hammerObj);
                        malletGoRound_hammerObj->trans.x = malletGoRound_playerObj->trans.x - 50.0f;
                        malletGoRound_hammerObj->trans.y = malletGoRound_playerObj->trans.y + 10.0f;
                        malletGoRound_hammerObj->trans.z = malletGoRound_playerObj->trans.z;
                        malletGoRound_isHammerThrown = 1;
                        Hu3DMotionCopy(malletGoRound_playerObj->model[0], malletGoRound_playerObj->motion[14]);
                        malletGoRound_endTime = 133;
                        break;
                    case RESULT_BOWSER_BOMB:
                        PlayMusic(0x54);
                        GMesCreate(GMES_MES_GOT_ITEM_B);
                        Hu3DMotionOverlayClear(malletGoRound_playerObj->model[0]);
                        malletGoRound_HammerRelease(malletGoRound_playerObj, malletGoRound_hammerObj);
                        malletGoRound_hammerObj->trans.x = malletGoRound_playerObj->trans.x - 50.0f;
                        malletGoRound_hammerObj->trans.y = malletGoRound_playerObj->trans.y + 10.0f;
                        malletGoRound_hammerObj->trans.z = malletGoRound_playerObj->trans.z;
                        malletGoRound_isHammerThrown = 1;
                        Hu3DMotionCopy(malletGoRound_playerObj->model[0], malletGoRound_playerObj->motion[41]);
                        CharVoicePlay(CharFileNoTbl[gPlayers[malletGoRound_playerNo].character].motionDir | 0x56);
                        malletGoRound_endTime = 133;
                        break;
                }
                malletGoRound_endTimer = 0;
                item = -1;
                if (malletGoRound_prizeItem >= 0) {
                    item = malletGoRound_prizeItems[malletGoRound_prizeItem];
                }
                gPlayers[malletGoRound_playerNo].coins_mg_bonus = item;
                malletGoRound_phase++;
            }
            break;
        case PHASE_RESULT_WAIT:
            if (malletGoRound_endTimer++ > malletGoRound_endTime) {
                HuAudSeqFadeOut(40);
                InitFadeOut(0, 20);
                HuAudFXStopAll();
                MgPlayStatFinishSet();
                malletGoRound_phase++;
            }
            break;
        case PHASE_EXIT:
            if (WipeStatGet() == 0) {
                GMesGlyphKill();
                omOvlReturnEx(1);
            }
            break;
    }
    if (malletGoRound_isPrizeFloating == 1) {
        malletGoRound_slots[malletGoRound_hitSlot].bob = sindf(malletGoRound_bobAngle) * 20.0f;
        malletGoRound_bobAngle += 5.0f;
        if (malletGoRound_bobAngle >= 360.0f) {
            malletGoRound_bobAngle -= 360.0f;
        }
    }
}

/* draw a full screen picture in strips that fit in the texture memory */
void malletGoRound_ScreenDraw(HuScrollBg *bg) {
    HuSprite *spr;
    u16 width;
    u16 height;
    u16 rows;
    s16 uly;
    s16 lry;
    s32 t;
    f32 x0;
    f32 y;
    f32 x1;
    f32 y1;
    f32 step;
    f32 yEnd;

    spr = HuSprGet(bg->sprite, 0);
    width = spr->res->width;
    height = spr->res->height;
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    uly = 0;
    lry = 239;
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 319, 239);
    x0 = 0.0f;
    y = 0.0f;
    rows = 0x800 / width - 1;
    x1 = 318.0f;
    y1 = 238.0f;
    step = (y1 >= y ? y1 - y : y - y1) / (u16)(height / rows);
    for (t = 0; t < height - 1; t += rows) {
        if (t + rows >= height - 1) {
            rows = height - t - 1;
        }
        yEnd = y + step;
        if (uly <= yEnd) {
            if (y1 < yEnd) {
                step = y1 - y;
            }
            gDPLoadTextureTile(gMainGfxPos++, spr->res->firstPixels, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, t, width,
                               t + rows, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, (s32)(x0 * 4.0f), (s32)(y * 4.0f), (s32)(x1 * 4.0f),
                                    (s32)((y + step) * 4.0f), G_TX_RENDERTILE, 0, t << 5, 1024, 1024);
        }
        y += step;
        if (lry <= y) {
            break;
        }
    }
}

// Sets the camera, unused in the game.
void malletGoRound_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
}
