/*
 * Honeycomb Havoc, everyone for themselves: the game itself.
 * The players stand in line under a tree. In each turn one hits a block that shows one or two, and takes that many
 * fruits from the row. Whoever gets a hive is chased away by the bees; the last player wins.
 * honeycombHavoc_TurnStep: phases of a turn; a thing in the row is a fruit, a coin or a hive. Objects: players, block,
 * row, sparks, bees, tree and leaves. The camera is in 22DD10.c.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_2D.h"
#include "engine/mallocblock.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/careffect.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/util.h"
#include "game/wipe.h"
#include "math.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

void honeycombHavoc_OvlEntry(void);
void honeycombHavoc_ShineInit(omObjData *obj);
void honeycombHavoc_GameMain(omObjData *obj);
void honeycombHavoc_Player1Init(omObjData *obj);
void honeycombHavoc_PlayerInit(s32 playerNo, omObjData *obj);
void honeycombHavoc_PlayerMain(omObjData *obj);
void honeycombHavoc_LineAdvance(void);
void honeycombHavoc_LineTurnAway(void);
void honeycombHavoc_LineReset(void);
void honeycombHavoc_ComChoiceSet(omObjData *obj);
s32 honeycombHavoc_ComChoiceCheck(omObjData *obj);
void honeycombHavoc_BlockInit(void);
void honeycombHavoc_BlockMain(omObjData *obj);
u8 honeycombHavoc_BlockStop(void);
u8 honeycombHavoc_BlockNumberGet(f32 angle, s32 *side);
void honeycombHavoc_RowInit(void);
void honeycombHavoc_RowItemMain(omObjData *obj);
void honeycombHavoc_FruitDrop(f32 angle, f32 speed);
void honeycombHavoc_FruitFall(omObjData *obj);
u16 honeycombHavoc_RowMoveCheck(void);
s32 honeycombHavoc_TypeNearCheck(s32 index, s32 type, s32 checkSelf);
void honeycombHavoc_SparkInit(void);
void honeycombHavoc_SparkMain(omObjData *obj);
void honeycombHavoc_SparkStart(f32 x, f32 y, f32 z);
void honeycombHavoc_ShakeInit(void);
void honeycombHavoc_ShakeMain(omObjData *obj);
void honeycombHavoc_ShakeStart(s16 time, s16 height);
u16 honeycombHavoc_ShakeCheck(void);
void honeycombHavoc_BeesInit(void);
void honeycombHavoc_BeesMain(omObjData *obj);
void honeycombHavoc_BeesStart(f32 x, f32 y);
void honeycombHavoc_SoundPan(void);
void honeycombHavoc_TreeInit(void);
void honeycombHavoc_TreeMain(omObjData *obj);
void honeycombHavoc_TreeShake(void);
void honeycombHavoc_LeafInit(f32 x, f32 y);
void honeycombHavoc_LeafMain(omObjData *obj);
void honeycombHavoc_IntroMain(omObjData *obj);
void honeycombHavoc_EndMain(omObjData *unused);
void honeycombHavoc_EndCameraMain(omObjData *obj);
void honeycombHavoc_GameInit(omObjData *obj);
void honeycombHavoc_Player2Init(omObjData *obj);
void honeycombHavoc_Player3Init(omObjData *obj);
void honeycombHavoc_Player4Init(omObjData *obj);
void honeycombHavoc_ExitWait(omObjData *);
void honeycombHavoc_StopCheck(omObjData *obj);

// Starts the minigame.
void honeycombHavoc_OvlEntry(void) {
    Vec eye;
    Vec target;

    omInitObjMan(60, 0);
    omSysObjInit();
    HmfSprInit(20);
    honeycombHavoc_BackSprite = InitEspriteSlot(espFileLoad(0x3D0000), 0, 1);
    espDispOff(honeycombHavoc_BackSprite);
    eye.x = 0.0f;
    eye.y = 410.0f;
    eye.z = 1200.0f;
    target.x = 0.0f;
    target.y = 400.0f;
    target.z = -100.0f;
    HuScrollBgWork.x = 0.0f;
    HuScrollBgWork.y = 0.0f;
    HuScrollBgWork.z = 1.0f;
    HuScrollBgCreateOnPlane(0x7FDA, espData[honeycombHavoc_BackSprite].sprGrp, HuScrollBgDraw, 45.0f, &eye, &target);
    omMakeGroup(0, 4);
    honeycombHavoc_PlayerObjs = omGetGroupMemberList(0);
    omMakeGroup(1, HONEY_ROW_MAX);
    honeycombHavoc_RowObjs = omGetGroupMemberList(1);
    omAddObj(0, 0, 0, -1, honeycombHavoc_GameInit);
    omAddObj(20, 3, 8, 0, honeycombHavoc_Player1Init);
    omAddObj(20, 3, 8, 0, honeycombHavoc_Player2Init);
    omAddObj(20, 3, 8, 0, honeycombHavoc_Player3Init);
    omAddObj(20, 3, 8, 0, honeycombHavoc_Player4Init);
    honeycombHavoc_RowInit();
    honeycombHavoc_SparkInit();
    honeycombHavoc_ShineObj = omAddObj(20, 2, 2, -1, honeycombHavoc_ShineInit);
    honeycombHavoc_BlockInit();
    honeycombHavoc_ShakeInit();
    honeycombHavoc_BeesInit();
    honeycombHavoc_LeafModel = ModelRead3(0x3D000A, 0x6BD);
    honeycombHavoc_TreeInit();
    omAddObj(10000, 0, 0, -1, honeycombHavoc_StopCheck);
    InitFadeIn(0, 16);
}

// Makes the shine of a coin.
void honeycombHavoc_ShineInit(omObjData *obj) {
    s16 model;

    honeycombHavoc_ShineSprite = SprModelRead(20, 0x289, 8);
    model = HmfSprData[honeycombHavoc_ShineSprite].model;
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, 0);
    obj->model[0] = model;
    obj->data = &honeycombHavoc_ShineSprite;
    obj->func = NULL;
}

// Clears the state of the game.
void honeycombHavoc_GameInit(omObjData *obj) {
    honeycombHavoc_TurnStep = HONEY_GAME_INTRO;
    honeycombHavoc_EndObj = NULL;
    honeycombHavoc_IntroObj = NULL;
    honeycombHavoc_IsStopped = 0;
    honeycombHavoc_Winner = -1;
    obj->func = honeycombHavoc_GameMain;
}

// Opening, game and end.
void honeycombHavoc_GameMain(omObjData *obj) {
    switch (honeycombHavoc_TurnStep) {
    case HONEY_GAME_INTRO:
        if (honeycombHavoc_IntroObj == NULL) {
            honeycombHavoc_IntroStep = 0;
            honeycombHavoc_IntroObj = omAddObj(4, 0, 0, -1, honeycombHavoc_IntroMain);
        }
        break;
    case HONEY_GAME_PLAY:
        if (honeycombHavoc_Winner != -1) {
            honeycombHavoc_TurnStep = HONEY_GAME_END;
        }
        break;
    case HONEY_GAME_END:
        if (honeycombHavoc_EndObj == NULL) {
            honeycombHavoc_EndObj = omAddObj(4, 0, 0, -1, honeycombHavoc_EndMain);
            honeycombHavoc_EndStep = 0;
        }
        break;
    }
}

// Makes the first player.
void honeycombHavoc_Player1Init(omObjData *obj) {
    honeycombHavoc_PlayerInit(0, obj);
}

// Makes the second player.
void honeycombHavoc_Player2Init(omObjData *obj) {
    honeycombHavoc_PlayerInit(1, obj);
}

// Makes the third player.
void honeycombHavoc_Player3Init(omObjData *obj) {
    honeycombHavoc_PlayerInit(2, obj);
}

// Makes the fourth player.
void honeycombHavoc_Player4Init(omObjData *obj) {
    honeycombHavoc_PlayerInit(3, obj);
}

// Makes a player.
void honeycombHavoc_PlayerInit(s32 playerNo, omObjData *obj) {
    HoneyPlayer *player;
    s32 dir;
    s32 file;
    s32 place;
    s8 character;
    s16 motion;

    obj->data = HuMemAllocTag(sizeof(HoneyPlayer), OM_OBJ_TAG);
    player = obj->data;
    character = gPlayers[playerNo].character;
    dir = CharFileNoTbl[character].motionDir;
    obj->model[0] = ModelRead3(dir | CharFileNoTbl[character].model[2], 0x206B9);
    obj->model[1] = ModelRead2(13, 0x689);
    obj->model[2] = ModelRead2(0x3D000C, 0x699);
    Hu3DModelScaleSet(obj->model[1], 1.2f, 1.0f, 1.2f);
    MotionRead(obj, 0, dir);
    MotionRead(obj, 1, dir | 1);
    MotionRead(obj, 2, dir | 2);
    MotionRead(obj, 3, dir | 0xA5);
    if (rand8() & 1) {
        file = dir | 0x4E;
    } else {
        file = dir | 0x4F;
    }
    MotionRead(obj, 4, file);
    honeycombHavoc_EndMotions[playerNo] = file;
    if (rand8() & 1) {
        MotionRead(obj, 5, dir | 0x55);
    } else {
        MotionRead(obj, 5, dir | 0x56);
    }
    MotionRead(obj, 6, dir | 0x13);
    MotionRead(obj, 7, dir | 0x6A);
    Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    motion = Hu3DModelMotionGet(obj->motion[6]);
    Hu3DMotionOverlaySet(obj->model[0], motion, 2);
    player->state = HONEY_PLAYER_MOVE_UP;
    do {
        place = rand8() & 3;
    } while (honeycombHavoc_IsPlaceTaken[place] != 0);
    honeycombHavoc_IsPlaceTaken[place] = 1;
    player->place = place;
    player->player = playerNo;
    player->choice = -1;
    player->walking = 0;
    player->isOut = 0;
    player->timerOn = 0;
    player->timeLeft = 0;
    omSetTra(obj, honeycombHavoc_PlayerXs[place], 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[2]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->func = honeycombHavoc_PlayerMain;
}

// Moves a player in the line and catches the fruit.
void honeycombHavoc_PlayerMain(omObjData *obj) {
    HoneyPlayer *player = obj->data;
    omObjData *fruitObj;
    HoneyFruit *fruit;
    s32 buttons;
    s32 count;
    s32 i;
    f32 move;
    f32 angle;

    if (player->isOut == 1) {
        return;
    }
    switch (player->state) {
    case HONEY_PLAYER_MOVE_UP:
        move = -15.6f;
        obj->trans.x += move;
        obj->rot.y = -90.0f;
        if (obj->trans.x < honeycombHavoc_CatchXs[player->place]) {
            obj->trans.x = honeycombHavoc_CatchXs[player->place];
            if (player->place != 0) {
                player->state = HONEY_PLAYER_IN_LINE;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 8, 2);
            } else {
                player->state = HONEY_PLAYER_TURN;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 2, 2);
            }
        }
        break;
    case HONEY_PLAYER_TURN:
        obj->rot.y += 10.0f;
        if (obj->rot.y > 0.0f) {
            obj->rot.y = 0.0f;
            player->state = HONEY_PLAYER_CHOOSE;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 2, 2);
            player->hitBlock = 0;
            honeycombHavoc_CatchY = honeycombHavoc_CatchHeight[gPlayers[player->player].character];
            honeycombHavoc_CatchReachNow = honeycombHavoc_CatchReach[gPlayers[player->player].character];
            if (honeycombHavoc_TurnStep == HONEY_GAME_PLAY) {
                honeycombHavoc_BlockObj->work[0] = 1;
            } else if (honeycombHavoc_TurnStep == HONEY_GAME_INTRO) {
                honeycombHavoc_IntroStep = 1;
                player->state = HONEY_PLAYER_WAIT_START;
            }
            if (honeycombHavoc_TurnStep != HONEY_GAME_INTRO) {
                GMesCreate(GMES_MES_TIMER, 60, 160, 24);
                GMesTimerValueSet(10);
                player->timeLeft = 329;
            }
        }
        break;
    case HONEY_PLAYER_WAIT_START:
        if (honeycombHavoc_TurnStep == HONEY_GAME_PLAY) {
            GMesCreate(GMES_MES_TIMER, 60, 160, 24);
            GMesTimerValueSet(10);
            player->timeLeft = 329;
            player->state = HONEY_PLAYER_CHOOSE;
        }
        break;
    case HONEY_PLAYER_CHOOSE:
        if (player->timeLeft > 0) {
            if (gPlayers[player->player].flags & PLAYER_IS_CPU) {
                if (player->choice == -1) {
                    honeycombHavoc_ComChoiceSet(obj);
                }
                buttons = honeycombHavoc_ComChoiceCheck(obj);
            } else {
                buttons = HuPadBtnDown[gPlayers[player->player].port];
            }
            if (honeycombHavoc_TurnStep != HONEY_GAME_PLAY) {
                break;
            }
            player->timerOn = 1;
            if (!(buttons & A_BUTTON)) {
                break;
            }
        }
        Hu3DMotionOverlayClear(obj->model[0]);
        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
        player->frame = 0.0f;
        player->state = HONEY_PLAYER_HIT_BLOCK;
        player->choice = -1;
        GMesTimerEnd();
        player->timerOn = 0;
        break;
    case HONEY_PLAYER_HIT_BLOCK:
        player->frame += 1.0f;
        if (player->frame >= 10.0f && player->hitBlock == 0) {
            HuAudFXPlay(0x297);
            HuAudFXPlayPlayerChecked(0xBA, player->player);
            player->hitBlock = 1;
            if (honeycombHavoc_BlockStop() == 1) {
                honeycombHavoc_ShakeStart(8, 8);
                count = rand8() % 3 + 1;
                for (i = 0; i < count; i++) {
                    honeycombHavoc_LeafInit(rand8() % 81 + -390.0f, 705.0f - i * 10 + rand8() % (i * 20 + 1));
                }
                count = rand8() % 3 + 1;
                for (i = 0; i < count; i++) {
                    honeycombHavoc_LeafInit(rand8() % 81 + 345.0f, 510.0f - i * 10 + rand8() % (i * 20 + 1));
                }
            } else {
                honeycombHavoc_ShakeStart(12, 10);
                count = rand8() % 3 + 2;
                for (i = 0; i < count; i++) {
                    honeycombHavoc_LeafInit(rand8() % 81 + -390.0f, 705.0f - i * 10 + rand8() % (i * 20 + 1));
                }
                count = rand8() % 3 + 2;
                for (i = 0; i < count; i++) {
                    honeycombHavoc_LeafInit(rand8() % 81 + 345.0f, 510.0f - i * 10 + rand8() % (i * 20 + 1));
                }
            }
        }
        if (player->frame >= 20.0f) {
            obj->trans.y = 0.0f;
            player->state = HONEY_PLAYER_AFTER_HIT;
            Hu3DMotionOverlaySet(obj->model[0], Hu3DModelMotionGet(obj->motion[6]), 2);
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 2, 2);
        }
        break;
    case HONEY_PLAYER_AFTER_HIT:
        if (honeycombHavoc_ShakeCheck() == 0) {
            angle = rand8() % 40 + 90.0f;
            honeycombHavoc_FruitDrop(angle + 30.0f, 40.0f);
            player->state = HONEY_PLAYER_CATCH;
            player->walking = 1;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 2, 2);
        }
        break;
    case HONEY_PLAYER_CATCH:
        fruitObj = honeycombHavoc_FallObj;
        fruit = fruitObj->data;
        if (fruitObj->trans.y < honeycombHavoc_CatchY) {
            if (fruit->type == HONEY_FRUIT_HIVE) {
                omVibrate(player->player, 20, 0, 20);
                for (i = 0; i < 4; i++) {
                    HoneyPlayer *other = honeycombHavoc_PlayerObjs[i]->data;

                    other->state = HONEY_PLAYER_WATCH_BEES;
                    other->walking = 0;
                    Hu3DMotionShiftSet(honeycombHavoc_PlayerObjs[i]->model[0], Hu3DModelMotionGet(honeycombHavoc_PlayerObjs[i]->motion[0]), 0, 2, 2);
                }
            } else {
                omVibrate(player->player, 2, 3, 10);
                if (fruit->type == HONEY_FRUIT_COIN) {
                    gPlayers[player->player].coins_mg++;
                    Hu3DModelAttrChange(honeycombHavoc_ShineObj->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(honeycombHavoc_ShineObj->model[0], 0.0f);
                    HmfSprData[*(s16 *)honeycombHavoc_ShineObj->data].frame = 0;
                    HmfSprData[*(s16 *)honeycombHavoc_ShineObj->data].frameNo = 0;
                    HmfSprData[*(s16 *)honeycombHavoc_ShineObj->data].time = 0;
                    HmfSprFrameSet(*(s16 *)honeycombHavoc_ShineObj->data, 0);
                    honeycombHavoc_ShineObj->trans.x = sindf(obj->rot.y) * 80.0f + obj->trans.x;
                    honeycombHavoc_ShineObj->trans.y = obj->trans.y + 160.0f;
                    honeycombHavoc_ShineObj->trans.z = cosdf(obj->rot.y) * 80.0f + obj->trans.z;
                    honeycombHavoc_ShineObj->scale.x = honeycombHavoc_ShineObj->scale.y = honeycombHavoc_ShineObj->scale.z = 6.0f;
                    HuAudFXPlay(9);
                } else {
                    HuAudFXPlay(0x296);
                }
                if (honeycombHavoc_BlockObj->work[1] == 2) {
                    if (honeycombHavoc_RowMoveCheck() == 0) {
                        angle = rand8() % 30 + 90.0f;
                        honeycombHavoc_FruitDrop(angle + 40.0f, 45.0f);
                        player->state = HONEY_PLAYER_CATCH;
                        player->walking = 1;
                        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 2, 2);
                        honeycombHavoc_BlockObj->work[1]--;
                    } else {
                        player->state = HONEY_PLAYER_WAIT_FRUIT;
                        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 2, 2);
                    }
                } else {
                    player->state = HONEY_PLAYER_LEAVE;
                    player->walking = 0;
                }
            }
        } else {
            move = (fruitObj->trans.x - (sindf(obj->rot.y) * honeycombHavoc_CatchReachNow + obj->trans.x)) * 0.15f;
            if (fabs(move) < 2.0) {
                move = 0.0f;
            }
            if (move > 22.0f) {
                move = 22.0f;
            }
            if (move < -22.0f) {
                move = -22.0f;
            }
            obj->trans.x += move;
            if (move != 0.0f) {
                if (move < 0.0f) {
                    obj->rot.y = -90.0f;
                } else {
                    obj->rot.y = 90.0f;
                }
                if (player->walking == 0) {
                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 2, 2);
                    player->walking = 1;
                }
            } else if (player->walking == 1) {
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 2, 2);
                player->walking = 0;
            }
        }
        break;
    case HONEY_PLAYER_WAIT_FRUIT:
        if (honeycombHavoc_RowMoveCheck() == 0) {
            angle = rand8() % 30 + 90.0f;
            honeycombHavoc_FruitDrop(angle + 40.0f, 45.0f);
            player->state = HONEY_PLAYER_CATCH;
            player->walking = 1;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 2, 2);
            honeycombHavoc_BlockObj->work[1]--;
        }
        break;
    case HONEY_PLAYER_LEAVE:
        move = -15.6f;
        obj->trans.x += move;
        obj->rot.y = -90.0f;
        if (obj->trans.x < -750.0f) {
            player->state = HONEY_PLAYER_MOVE_UP;
            omSetTra(obj, honeycombHavoc_PlayerXs[0], 0.0f, 0.0f);
            honeycombHavoc_LineAdvance();
        }
        break;
    case HONEY_PLAYER_WAIT_LINE:
        if (--player->time == 0) {
            player->state = HONEY_PLAYER_MOVE_UP;
        }
        break;
    case HONEY_PLAYER_WATCH_BEES:
        obj->rot.y = atan2df(honeycombHavoc_BeesObj->trans.y - obj->trans.y, honeycombHavoc_BeesObj->trans.x - obj->trans.x) + 90.0f;
        break;
    case HONEY_PLAYER_TURN_AWAY:
        obj->rot.y += player->turnSpeed;
        if (--player->turnTime == 0) {
            honeycombHavoc_RunSound = CharFXPlayPlayer(0x111, player->player);
            player->state = HONEY_PLAYER_RUN;
            Hu3DMotionOverlaySet(obj->model[0], Hu3DModelMotionGet(obj->motion[7]), 2);
        }
        break;
    case HONEY_PLAYER_RUN:
        obj->trans.x -= 24.0f;
        obj->rot.y = -90.0f;
        break;
    case HONEY_PLAYER_ALL_TURN_AWAY:
        obj->rot.y += player->turnSpeed;
        if (--player->turnTime == 0) {
            player->state = HONEY_PLAYER_ALL_RUN;
            Hu3DMotionOverlaySet(obj->model[0], Hu3DModelMotionGet(obj->motion[7]), 2);
        }
        break;
    case HONEY_PLAYER_ALL_RUN:
        obj->trans.x -= 24.0f;
        if (obj->trans.x < -800.0f) {
            honeycombHavoc_LineReset();
            obj->rot.y = -90.0f;
        }
        break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    if (player->timerOn == 1) {
        GMesTimerValueSet(player->timeLeft / 30);
        if (--player->timeLeft < 0) {
            player->timeLeft = 0;
        }
    }
}

// Every player moves up one place in the line.
void honeycombHavoc_LineAdvance(void) {
    HoneyPlayer *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = honeycombHavoc_PlayerObjs[i]->data;
        if (player->isOut != 1) {
            if (--player->place < 0) {
                player->place = honeycombHavoc_PlayersLeft - 1;
            }
            Hu3DMotionShiftSet(honeycombHavoc_PlayerObjs[i]->model[0], Hu3DModelMotionGet(honeycombHavoc_PlayerObjs[i]->motion[2]), 0, 2, 2);
            player->state = HONEY_PLAYER_MOVE_UP;
        }
    }
}

// The first player of the line turns to run away from the bees.
void honeycombHavoc_LineTurnAway(void) {
    HoneyPlayer *players[4];
    omObjData *obj;
    s32 i;
    f32 angle;

    for (i = 0; i < 4; i++) {
        obj = honeycombHavoc_PlayerObjs[i];
        players[i] = obj->data;
        if (players[i]->isOut != 1 && players[i]->place == 0) {
            players[i]->state = HONEY_PLAYER_TURN_AWAY;
            angle = obj->rot.y;
            angle += 360.0f;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            players[i]->turnTime = 8;
            players[i]->turnSpeed = (270.0f - angle) / 8.0f;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 2, 2);
        }
    }
}

// Puts the players back into the line.
void honeycombHavoc_LineReset(void) {
    omObjData *obj;
    HoneyPlayer *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = honeycombHavoc_PlayerObjs[i];
        player = obj->data;
        if (player->isOut == 1) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else {
            player->time = 30;
            player->state = HONEY_PLAYER_WAIT_LINE;
            omSetTra(honeycombHavoc_PlayerObjs[i], honeycombHavoc_PlayerXs[player->place], 0.0f, 0.0f);
            Hu3DMotionOverlaySet(obj->model[0], Hu3DModelMotionGet(obj->motion[6]), 2);
        }
    }
}

// A computer player decides whether to take one or two.
void honeycombHavoc_ComChoiceSet(omObjData *obj) {
    HoneyPlayer *player = obj->data;
    u16 difficulty;

    player->choice = (rand8() & 1) + 1;
    difficulty = gPlayers[player->player].cpu_difficulty;
    if (honeycombHavoc_NextFruit > 0 && ((HoneyFruit *)honeycombHavoc_RowObjs[honeycombHavoc_NextFruit - 1]->data)->type == HONEY_FRUIT_COIN) {
        switch (difficulty) {
        case 1:
            if (!(rand8() & 3)) {
                player->choice = 2;
            }
            break;
        case 2:
            if (rand8() & 1) {
                player->choice = 2;
            }
            break;
        case 3:
            player->choice = 2;
            break;
        }
    }
    if (honeycombHavoc_NextFruit >= 2 && ((HoneyFruit *)honeycombHavoc_RowObjs[honeycombHavoc_NextFruit - 2]->data)->type == HONEY_FRUIT_HIVE) {
        switch (difficulty) {
        case 1:
            if (!(rand8() & 3)) {
                player->choice = 2;
            }
            break;
        case 2:
            if (rand8() & 1) {
                player->choice = 2;
            }
            break;
        case 3:
            player->choice = 2;
            break;
        }
    }
    if (honeycombHavoc_NextFruit > 0 && ((HoneyFruit *)honeycombHavoc_RowObjs[honeycombHavoc_NextFruit - 1]->data)->type == HONEY_FRUIT_HIVE) {
        player->choice = 1;
    }
}

// Whether the block shows the number that the computer player wants.
s32 honeycombHavoc_ComChoiceCheck(omObjData *obj) {
    HoneyPlayer *player = obj->data;
    s32 side;
    f32 angle;

    angle = honeycombHavoc_BlockObj->rot.x;
    angle += honeycombHavoc_BlockSpeed * 10.0f;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return (honeycombHavoc_BlockNumberGet(angle, &side) == player->choice) << 15;
}

// Makes the block with the numbers.
void honeycombHavoc_BlockInit(void) {
    honeycombHavoc_BlockObj = omAddObj(10, 1, 0, -1, honeycombHavoc_BlockMain);
    honeycombHavoc_BlockObj->model[0] = ModelRead3(0x3D0008, 0x206B9);
    omSetTra(honeycombHavoc_BlockObj, 0.0f, 250.0f, 0.0f);
    honeycombHavoc_BlockObj->work[0] = 0;
    honeycombHavoc_BlockSpeed = 3.0f;
}

// Turns the block.
void honeycombHavoc_BlockMain(omObjData *obj) {
    if (obj->work[0] == 1) {
        obj->rot.x += honeycombHavoc_BlockSpeed;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
    }
}

// Stops the block and gives its number.
u8 honeycombHavoc_BlockStop(void) {
    s32 side;

    honeycombHavoc_BlockObj->work[0] = 0;
    honeycombHavoc_BlockObj->work[1] = honeycombHavoc_BlockNumberGet(honeycombHavoc_BlockObj->rot.x, &side);
    side *= 90;
    if (side >= 360) {
        side -= 360;
    }
    honeycombHavoc_BlockObj->rot.x = side;
    if (honeycombHavoc_NextFruit == 0) {
        honeycombHavoc_BlockObj->work[1] = 1;
    }
    return honeycombHavoc_BlockObj->work[1];
}

// Number that the block shows at an angle.
u8 honeycombHavoc_BlockNumberGet(f32 angle, s32 *side) {
    f32 rest;

    *side = (s32)angle / 90;
    rest = fmod(angle, 90.0);
    if (rest >= 45.0f) {
        (*side)++;
    }
    return (*side & 1) + 1;
}

/* the parts of the row: 0 a fruit, 1 a coin, 2 a hive, 3 the end */
const s8 honeycombHavoc_StartRows[8][13] = {
    { 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 2, 3 },
    { 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 2, 3 },
    { 0, 0, 0, 1, 0, 1, 1, 0, 0, 0, 2, 3, 3 },
    { 0, 0, 1, 0, 1, 1, 0, 0, 0, 2, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 2, 3 },
    { 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 2, 3 },
    { 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 2, 3 },
    { 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 2, 3, 3 },
};

const s8 honeycombHavoc_MiddleRows[6][12] = {
    { 0, 0, 0, 0, 0, 0, 1, 1, 0, 2, 3, 3 },
    { 0, 0, 1, 0, 0, 0, 0, 1, 0, 2, 3, 3 },
    { 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 2, 3 },
    { 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 3, 3 },
    { 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 3, 3 },
    { 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 2, 3 },
};

const s8 honeycombHavoc_LateRows[6][11] = {
    { 0, 0, 0, 0, 1, 0, 0, 0, 2, 3, 0 },
    { 0, 0, 0, 0, 0, 1, 0, 0, 2, 3, 0 },
    { 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 0, 2, 3 },
};

// Makes the row of fruits, coins and hives.
void honeycombHavoc_RowInit(void) {
    s8 base[2];
    omObjData *obj;
    HoneyFruit *fruit;
    u32 seed;
    s32 i;
    s8 row;
    s8 type;
    s8 last;
    s8 done;
    s16 model;
    u16 temp;

    type = 0;
    for (i = 0; i < HONEY_ROW_MAX; i++) {
        honeycombHavoc_RowTypes[i] = 0;
    }
    seed = guRandom();
    if (seed & 1) {
        base[0] = 0;
        base[1] = 0;
    } else {
        base[0] = 4;
        base[1] = 3;
    }
    seed >>= 1;
    row = seed & 3;
    i = 0;
    honeycombHavoc_RowCount = 0;
    done = 0;
    while (TRUE) {
        switch (honeycombHavoc_StartRows[row + base[0]][i]) {
        case 0:
            last = guRandom() % 5;
            type = last;
            if (honeycombHavoc_RowCount > 0 && honeycombHavoc_RowTypes[honeycombHavoc_RowCount - 1] == last) {
                type = (s8)(last + 1 + guRandom() % 4) % 5;
            }
            break;
        case 1:
            type = HONEY_FRUIT_COIN;
            break;
        case 2:
            type = HONEY_FRUIT_HIVE;
            break;
        case 3:
            done = 1;
            break;
        }
        if (done == 1) {
            break;
        }
        honeycombHavoc_RowTypes[honeycombHavoc_RowCount] = type;
        honeycombHavoc_RowCount++;
        i++;
    }
    seed >>= 2;
    row = seed % 3;
    i = 0;
    done = 0;
    while (TRUE) {
        switch (honeycombHavoc_MiddleRows[row + base[1]][i]) {
        case 0:
            last = guRandom() % 5;
            type = last;
            if (honeycombHavoc_RowCount > 0 && honeycombHavoc_RowTypes[honeycombHavoc_RowCount - 1] == last) {
                type = (s8)(last + 1 + guRandom() % 4) % 5;
            }
            break;
        case 1:
            type = HONEY_FRUIT_COIN;
            break;
        case 2:
            type = HONEY_FRUIT_HIVE;
            break;
        case 3:
            done = 1;
            break;
        }
        if (done == 1) {
            break;
        }
        honeycombHavoc_RowTypes[honeycombHavoc_RowCount] = type;
        honeycombHavoc_RowCount++;
        i++;
    }
    seed >>= 3;
    row = seed & 3;
    i = 0;
    done = 0;
    while (TRUE) {
        switch (honeycombHavoc_LateRows[row][i]) {
        case 0:
            last = guRandom() % 5;
            type = last;
            if (honeycombHavoc_RowCount > 0 && honeycombHavoc_RowTypes[honeycombHavoc_RowCount - 1] == last) {
                type = (s8)(last + 1 + guRandom() % 4) % 5;
            }
            break;
        case 1:
            type = HONEY_FRUIT_COIN;
            break;
        case 2:
            type = HONEY_FRUIT_HIVE;
            break;
        case 3:
            done = 1;
            break;
        }
        if (done == 1) {
            break;
        }
        honeycombHavoc_RowTypes[honeycombHavoc_RowCount] = type;
        honeycombHavoc_RowCount++;
        i++;
    }
    for (i = 0; i < honeycombHavoc_RowCount / 2; i++) {
        s32 j;

        temp = honeycombHavoc_RowTypes[i];
        honeycombHavoc_RowTypes[i] = honeycombHavoc_RowTypes[honeycombHavoc_RowCount - (j = i + 1)];
        honeycombHavoc_RowTypes[honeycombHavoc_RowCount - j] = temp;
    }
    for (i = 0; i < 5; i++) {
        honeycombHavoc_RowModels[i] = ModelRead3(honeycombHavoc_RowFiles[i] | 0x3D0000, 0x6B9);
    }
    honeycombHavoc_RowModels[5] = 0xFFFF;
    for (i = 5; i < 7; i++) {
        honeycombHavoc_RowModels[i + 1] = ModelRead3(honeycombHavoc_RowFiles[i] | 0x3D0000, 0x6B9);
    }
    for (i = 0; i < 8; i++) {
        if (honeycombHavoc_RowModels[i] != 0xFFFF) {
            Hu3DModelAttrChange(honeycombHavoc_RowModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    for (i = 0; i < honeycombHavoc_RowCount; i++) {

        obj = omAddObj(30, 1, 0, 1, honeycombHavoc_RowItemMain);
        fruit = obj->data = HuMemAllocTag(sizeof(HoneyFruit), OM_OBJ_TAG);
        fruit->type = honeycombHavoc_RowTypes[i];
        fruit->place = i - (honeycombHavoc_RowCount - HONEY_ROW_MAX);
        obj->work[0] = 0;
        if (honeycombHavoc_RowModels[honeycombHavoc_RowTypes[i]] != 0xFFFF) {
            model = Hu3DModelLink(honeycombHavoc_RowModels[honeycombHavoc_RowTypes[i]]);
        } else {
            model = HmfSprData[SprModelRead(14, 0x289, 8)].model;
            HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
        }
        obj->model[0] = model;

        if (honeycombHavoc_RowModels[honeycombHavoc_RowTypes[i]] == 0xFFFF) {
            s32 place = i + HONEY_ROW_MAX;

            obj->scale.x = obj->scale.y = obj->scale.z = 2.5f;
            place -= honeycombHavoc_RowCount;
            omSetTra(obj, honeycombHavoc_RowPoints[place].x, honeycombHavoc_RowPoints[place].y - 40.0f, -8.0f);
        } else {
            s32 place = i + HONEY_ROW_MAX;

            place -= honeycombHavoc_RowCount;
            omSetTra(obj, honeycombHavoc_RowPoints[place].x, honeycombHavoc_RowPoints[place].y, -8.0f);
        }
        if (honeycombHavoc_RowTypes[i] == HONEY_FRUIT_HIVE) {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.2f;
        }
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        if (honeycombHavoc_RowTypes[i] == HONEY_FRUIT_FALLING) {
            fruit->sparkModel = ModelRead3(0x3D000D, 0x6B9);
            Hu3DMotionAttrChange(fruit->sparkModel, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            Hu3DModelPosSet(fruit->sparkModel, obj->trans.x, obj->trans.y, obj->trans.z);
        }
        obj->func = honeycombHavoc_RowItemMain;
    }
    honeycombHavoc_NextFruit = honeycombHavoc_RowCount - 1;
}

// Moves a thing of the row one place on.
void honeycombHavoc_RowItemMain(omObjData *obj) {
    HoneyFruit *fruit = obj->data;

    obj->trans.z = fruit->place;
    if (fruit->place < 18) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    }
    switch (obj->work[0]) {
    case 0:
        if (fruit->type == HONEY_FRUIT_FALLING) {
            Hu3DModelPosSet(fruit->sparkModel, obj->trans.x, obj->trans.y, obj->trans.z);
        }
        break;
    case 1:
        if (fruit->type == HONEY_FRUIT_FALLING) {
            Hu3DModelPosSet(fruit->sparkModel, obj->trans.x, obj->trans.y, obj->trans.z);
        }
        obj->trans.x += fruit->speedX;
        obj->trans.y += fruit->speedY;
        if (fruit->type != HONEY_FRUIT_FALLING) {
            if (fruit->place < 27) {
                obj->rot.z -= 12.0f;
            } else {
                obj->rot.z += 12.0f;
            }
        }
        if (obj->rot.z >= 360.0f) {
            obj->rot.z -= 360.0f;
        }
        if (--fruit->time == 0) {
            obj->work[0] = 0;
        }
        break;
    }
}

// Lets the next fruit fall and moves the row on.
void honeycombHavoc_FruitDrop(f32 angle, f32 speed) {
    omObjData *obj;
    HoneyFruit *fruit;
    s32 i;

    obj = honeycombHavoc_RowObjs[honeycombHavoc_NextFruit];
    honeycombHavoc_FallObj = obj;
    obj->func = honeycombHavoc_FruitFall;
    obj->work[0] = 2;
    fruit = obj->data;
    fruit->targetX = obj->trans.x - 200.0f - rand8() % 150;
    fruit->targetY = honeycombHavoc_CatchY;
    fruit->angle = angle;
    fruit->speed = speed;
    fruit->startX = obj->trans.x;
    fruit->startY = obj->trans.y;
    fruit->time = 120;
    fruit->sparkTime = 6;
    honeycombHavoc_NextFruit--;
    if (fruit->type == HONEY_FRUIT_FALLING) {
        Hu3DModelAttrChange(fruit->sparkModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i <= honeycombHavoc_NextFruit; i++) {
        obj = honeycombHavoc_RowObjs[i];
        fruit = obj->data;
        obj->work[0] = 1;
        fruit->speedX = (honeycombHavoc_RowPoints[fruit->place + 1].x - obj->trans.x) / 30.0f;
        if (fruit->type == HONEY_FRUIT_COIN) {
            fruit->speedY = (honeycombHavoc_RowPoints[fruit->place + 1].y - 40.0f - obj->trans.y) / 30.0f;
        } else {
            fruit->speedY = (honeycombHavoc_RowPoints[fruit->place + 1].y - obj->trans.y) / 30.0f;
        }
        fruit->time = 30;
        fruit->place++;
        fruit->sparkTime = 6;
    }
}

// Flight of a fruit that was let go.
void honeycombHavoc_FruitFall(omObjData *obj) {
    HoneyFruit *fruit = obj->data;
    f32 time;
    f32 x;
    f32 y;

    fruit->time--;
    time = 120 - fruit->time;
    x = cosdf(fruit->angle) * (fruit->speed / 7.0f) * time;
    y = sindf(fruit->angle) * fruit->speed * time - time * 1.3f * time;
    if (fruit->sparkTime != 0 && fruit->type == HONEY_FRUIT_FALLING) {
        if (--fruit->sparkTime == 0) {
            fruit->sparkTime = 6;
            honeycombHavoc_SparkStart(obj->trans.x, obj->trans.y, obj->trans.z);
        }
    }
    obj->trans.x = x + fruit->startX;
    obj->trans.y = y + fruit->startY;
    obj->trans.z = 2.0f;
    if (obj->trans.y <= honeycombHavoc_CatchY + 20.0f && fruit->type == HONEY_FRUIT_HIVE) {
        honeycombHavoc_BeesStart(obj->trans.x, 110.0f);
    }
    if (fruit->time == 0 || obj->trans.y <= honeycombHavoc_CatchY) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = NULL;
    }
}

// Whether the row still moves.
u16 honeycombHavoc_RowMoveCheck(void) {
    return honeycombHavoc_RowObjs[honeycombHavoc_NextFruit]->work[0] != 0;
}

// Whether a thing of a kind lies next to a place of the row.
s32 honeycombHavoc_TypeNearCheck(s32 index, s32 type, s32 checkSelf) {
    if (index > 0 && honeycombHavoc_RowTypes[index - 1] == type) {
        return 1;
    }
    if (index < HONEY_ROW_MAX - 1 && honeycombHavoc_RowTypes[index + 1] == type) {
        return 1;
    }
    if (checkSelf == 1 && honeycombHavoc_RowTypes[index] == type) {
        return 1;
    }
    return 0;
}

// Makes the sparks.
void honeycombHavoc_SparkInit(void) {
    HoneySparks *sparks;
    s32 i;

    honeycombHavoc_SparkObj = omAddObj(40, 0, 0, -1, honeycombHavoc_SparkMain);
    sparks = honeycombHavoc_SparkObj->data = HuMemAllocTag(sizeof(HoneySparks), OM_OBJ_TAG);
    for (i = 0; i < 6; i++) {
        sparks->active[i] = 0;
        sparks->model[i] = ModelRead3(0x3D000D, 0x6B9);
        Hu3DModelAttrChange(sparks->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Lets the sparks fall.
void honeycombHavoc_SparkMain(omObjData *obj) {
    HoneySparks *sparks = obj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (sparks->active[i] != 0) {
            if (Hu3DMotionTimeGet(sparks->model[i]) >= Hu3DModelMotionMaxTimeGet(sparks->model[i])) {
                sparks->active[i] = 0;
                Hu3DModelAttrChange(sparks->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            sparks->pos[i].y += -3.0f;
            Hu3DModelPosSet(sparks->model[i], sparks->pos[i].x, sparks->pos[i].y, sparks->pos[i].z);
        }
    }
}

// Starts a spark.
void honeycombHavoc_SparkStart(f32 x, f32 y, f32 z) {
    HoneySparks *sparks = honeycombHavoc_SparkObj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (sparks->active[i] == 0) {
            break;
        }
    }
    if (i != 6) {
        sparks->active[i] = 1;
        Hu3DMotionTimeSet(sparks->model[i], 0.0f);
        Hu3DModelAttrChange(sparks->model[i], HU3D_ATTR_DISPOFF, 0);
        sparks->pos[i].x = x;
        sparks->pos[i].y = y;
        sparks->pos[i].z = z;
        Hu3DModelPosSet(sparks->model[i], x, y, z);
    }
}

// Makes the object that shakes the camera and the tree.
void honeycombHavoc_ShakeInit(void) {
    HoneyShake *shake;

    honeycombHavoc_ShakeObj = omAddObj(40, 0, 0, -1, honeycombHavoc_ShakeMain);
    shake = honeycombHavoc_ShakeObj->data = HuMemAllocTag(sizeof(HoneyShake), OM_OBJ_TAG);
    shake->time = 0;
}

// Shakes the camera and the tree.
void honeycombHavoc_ShakeMain(omObjData *obj) {
    HoneyShake *shake = obj->data;

    if (shake->time != 0) {
        Center.y = shake->height + 400.0f;
        honeycombHavoc_TreeObj->trans.x += shake->height;
        shake->height = -shake->height;
        if (--shake->time == 0) {
            Center.y = 400.0f;
        }
        if (shake->time == 2) {
            honeycombHavoc_TreeShake();
        }
    }
}

// Starts a shake.
void honeycombHavoc_ShakeStart(s16 time, s16 height) {
    HoneyShake *shake = honeycombHavoc_ShakeObj->data;

    shake->time = time;
    shake->height = height;
}

// Whether the shake still goes on.
u16 honeycombHavoc_ShakeCheck(void) {
    HoneyShake *shake = honeycombHavoc_ShakeObj->data;

    return shake->time != 0;
}

// Makes the bees.
void honeycombHavoc_BeesInit(void) {
    HoneyBees *bees;

    honeycombHavoc_BeesObj = omAddObj(40, 1, 0, -1, honeycombHavoc_BeesMain);
    bees = honeycombHavoc_BeesObj->data = HuMemAllocTag(sizeof(HoneyBees), OM_OBJ_TAG);
    bees->isChasing = 0;
    honeycombHavoc_BeesObj->work[0] = HONEY_BEES_HIDDEN;
    honeycombHavoc_BeesObj->model[0] = ModelRead3(0x3D0009, 0x6B9);
    Hu3DModelAttrChange(honeycombHavoc_BeesObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DMotionAttrChange(honeycombHavoc_BeesObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

// The bees come out of the hive and chase the first player away.
void honeycombHavoc_BeesMain(omObjData *obj) {
    HoneyBees *bees = obj->data;
    HoneyPlayer *player;
    omObjData *other;
    s32 i;
    s32 j;

    honeycombHavoc_SoundPan();
    switch (obj->work[0]) {
    case HONEY_BEES_HIDDEN:
        break;
    case HONEY_BEES_APPEAR:
        bees->scale += 0.1f;
        omSetSca(obj, bees->scale, bees->scale, bees->scale);
        if (bees->scale >= 1.0f) {
            obj->work[0] = HONEY_BEES_CIRCLE;
            bees->angle = 270.0f;
            bees->speed = 12.0f;
            obj->trans.z = 40.0f;
            bees->turnSpeed = -15.0f;
        }
        break;
    case HONEY_BEES_CIRCLE:
        obj->trans.x += cosdf(bees->angle) * bees->speed;
        obj->trans.y += sindf(bees->angle) * bees->speed;
        bees->speed += 1.0f;
        bees->angle += bees->turnSpeed;
        bees->turnSpeed += 0.2f;
        if (bees->angle < -90.0f) {
            obj->work[0] = HONEY_BEES_ATTACK;
            bees->time = 15;
            bees->angle = 0.0f;
        }
        break;
    case HONEY_BEES_SHAKE:
        if (--bees->time == 0) {
            obj->work[0] = HONEY_BEES_ATTACK;
            bees->angle = 70.0f;
            bees->turnSpeed = -4.0f;
            bees->speed = 30.0f;
        } else {
            obj->trans.y += sindf(bees->angle) * 5.0f;
            bees->angle += 30.0f;
            if (bees->angle >= 360.0f) {
                bees->angle -= 360.0f;
            }
        }
        break;
    case HONEY_BEES_ATTACK:
        if (bees->isChasing == 0) {
            honeycombHavoc_LineTurnAway();
            bees->isChasing = 1;
        }
        obj->work[0] = HONEY_BEES_CHASE;
        bees->angle = 0.0f;
        bees->turnSpeed = 0.0f;
        bees->speed = 0.0f;
        break;
    case HONEY_BEES_CHASE:
        obj->trans.x -= 24.0f;
        obj->trans.y += sindf(bees->angle) * bees->speed;
        bees->angle += bees->turnSpeed;
        if (bees->angle >= 360.0f) {
            bees->angle -= 360.0f;
        }
        if (obj->trans.x < -700.0f) {
            HuAudFXFadeOut(honeycombHavoc_BeesSound, 5);
        }
        if (obj->trans.x < -850.0f) {
            Hu3DModelAttrChange(honeycombHavoc_BeesObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->work[0] = HONEY_BEES_GONE;
            for (i = 0; i < 4; i++) {
                other = honeycombHavoc_PlayerObjs[i];
                player = other->data;
                if (player->place == 0) {
                    player->isOut = 1;
                }
            }
            honeycombHavoc_PlayersLeft--;
            honeycombHavoc_LineAdvance();
            honeycombHavoc_BeesSoundTime = 0;
            if (_CheckFlag(FLAG_COASTER) == 0) {
                if (honeycombHavoc_PlayersLeft < 2) {
                    HuAudSeqFadeOut(40);
                    for (i = 0; i < 4; i++) {
                        player = honeycombHavoc_PlayerObjs[i]->data;
                        if (player->isOut == 0) {
                            honeycombHavoc_Winner = player->player;
                            player->state = HONEY_PLAYER_WON;
                        } else {
                            player->state = HONEY_PLAYER_LOST;
                        }
                    }
                }
            } else if (honeycombHavoc_PlayersLeft < 2) {
                HuAudSeqFadeOut(40);
                for (i = 0; i < 4; i++) {
                    player = honeycombHavoc_PlayerObjs[i]->data;
                    if (player->isOut == 0) {
                        honeycombHavoc_Winner = player->player;
                        player->state = HONEY_PLAYER_WON;
                    } else {
                        player->state = HONEY_PLAYER_LOST;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    player = honeycombHavoc_PlayerObjs[i]->data;
                    if (!(gPlayers[player->player].flags & PLAYER_IS_CPU) && player->isOut == 1) {
                        honeycombHavoc_Winner = 5;
                        HuAudSeqFadeOut(40);
                        GMesTimerEnd();
                        player->timerOn = 0;
                        player->state = HONEY_PLAYER_LOST;
                        for (j = 0; j < 4; j++) {
                            if (i != j) {
                                other = honeycombHavoc_PlayerObjs[j];
                                player = other->data;
                                player->state = HONEY_PLAYER_WON;
                            }
                        }
                        break;
                    }
                }
            }
            HuAudFXStop(honeycombHavoc_BeesSound);
            honeycombHavoc_BeesSound = -1;
            bees->isChasing = 0;
        }
        break;
    case HONEY_BEES_GONE:
        if (honeycombHavoc_BeesSoundTime++ > 120) {
            obj->work[0] = HONEY_BEES_HIDDEN;
        }
        break;
    }
}

// Lets the bees come out at a place.
void honeycombHavoc_BeesStart(f32 x, f32 y) {
    HoneyBees *bees = honeycombHavoc_BeesObj->data;

    honeycombHavoc_BeesObj->work[0] = HONEY_BEES_APPEAR;
    omSetTra(honeycombHavoc_BeesObj, x, y, 30.0f);
    Hu3DModelAttrChange(honeycombHavoc_BeesObj->model[0], HU3D_ATTR_DISPOFF, 0);
    bees->scale = 0.0f;
    honeycombHavoc_BeesSound = HuAudFXPlay(0x298);
    honeycombHavoc_SoundPan();
}

// Moves the sounds of the bees and of the player who runs away to the side where they are.
void honeycombHavoc_SoundPan(void) {
    omObjData *bees = honeycombHavoc_BeesObj;
    f32 pan;

    if (honeycombHavoc_BeesSound != -1) {
        pan = (bees->trans.x + 600.0f) / 1200.0f * 64.0f + 32.0f;
        if (pan < 32.0f) {
            pan = 32.0f;
        }
        if (pan > 64.0f) {
            pan = 64.0f;
        }
        HuAudFXPanSet(honeycombHavoc_BeesSound, (s16)pan);
        if (honeycombHavoc_RunSound != -1) {
            pan = (honeycombHavoc_BeesObj->trans.x + 600.0f) / 1200.0f * 64.0f + 32.0f;
            if (pan < 32.0f) {
                pan = 32.0f;
            }
            if (pan > 64.0f) {
                pan = 64.0f;
            }
            HuAudFXPanSet(honeycombHavoc_RunSound, (s16)pan);
        }
    }
}

// Makes the tree.
void honeycombHavoc_TreeInit(void) {
    omObjData *obj;

    honeycombHavoc_TreeObj = obj = omAddObj(40, 1, 0, -1, honeycombHavoc_TreeMain);
    obj->model[0] = ModelRead3(0x3D000B, 0x6B9);
    omSetTra(obj, -50.0f, 40.0f, 0.0f);
    obj->work[0] = 0;
    obj->trans.y += 30.0f;
    obj->trans.z = 40.0f;
}

// Shakes the tree.
void honeycombHavoc_TreeMain(omObjData *obj) {
    f32 move;

    if (obj->work[0] != 0) {
        if (obj->work[1] & 1) {
            move = 12.0f;
        } else {
            move = -12.0f;
        }
        obj->trans.x += move;
        if (--obj->work[1] == 0) {
            obj->work[0] = 0;
        }
    }
}

// Starts to shake the tree.
void honeycombHavoc_TreeShake(void) {
    honeycombHavoc_TreeObj->work[0] = 1;
    honeycombHavoc_TreeObj->work[1] = 14;
}

// Makes a leaf that falls.
void honeycombHavoc_LeafInit(f32 x, f32 y) {
    omObjData *obj;
    HoneyLeaf *leaf;

    obj = omAddObj(40, 1, 0, -1, honeycombHavoc_LeafMain);
    leaf = obj->data = HuMemAllocTag(sizeof(HoneyLeaf), OM_OBJ_TAG);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = -50.0f;
    leaf->length = 15;
    leaf->angle = 0.0f;
    if (rand8() & 1) {
        leaf->angle += 180.0f;
    }
    leaf->speedX = sindf(leaf->angle) * 8.0f;
    leaf->speedY = -sindf(leaf->angle / 2.0f) * 8.0f;
    leaf->time = leaf->length + (u16)(rand8() % 7 - 3);
    leaf->turnSpeed = 180.0f / leaf->time;
    leaf->width = rand8() % 7 + 8;
    leaf->fallSpeed = (rand8() % 20 + 10) / 10.0f;
    obj->model[0] = Hu3DModelLink(honeycombHavoc_LeafModel);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
}

// Lets a leaf fall from side to side.
void honeycombHavoc_LeafMain(omObjData *obj) {
    HoneyLeaf *leaf = obj->data;

    obj->trans.x += leaf->speedX;
    obj->trans.y += leaf->speedY - leaf->fallSpeed;
    leaf->angle += leaf->turnSpeed;
    if (leaf->angle >= 360.0f) {
        leaf->angle -= 360.0f;
    }
    leaf->speedX = sindf(leaf->angle) * leaf->width;
    leaf->speedY = -sindf(leaf->angle / 2.0f) * 8.0f;
    if (--leaf->time == 0) {
        leaf->width = rand8() % 7 + 8;
        leaf->time = leaf->length + (u16)(rand8() % 7 - 3);
        leaf->turnSpeed = 180.0f / leaf->time;
    }
    if (obj->trans.y < -100.0f) {
        Hu3DModelKill(obj->model[0]);
        omDelObj(obj);
    }
}

// Start message and start of the music.
void honeycombHavoc_IntroMain(omObjData *obj) {
    switch (honeycombHavoc_IntroStep) {
    case 0:
        if (honeycombHavoc_IntroDelay-- == 16) {
            HuAudFXPlay(0x4A6);
        }
        break;
    case 1:
        GMesCreate(GMES_MES_START_A);
        honeycombHavoc_IntroStep = 2;
        break;
    case 2:
        if (honeycombHavoc_IntroMusicTime++ > 60) {
            PlayMusic(0x47);
            honeycombHavoc_TurnStep = HONEY_GAME_PLAY;
            omDelObj(obj);
            honeycombHavoc_IntroObj = NULL;
            honeycombHavoc_BlockObj->work[0] = 1;
        }
        break;
    }
}

// The players turn around and the winner is shown.
void honeycombHavoc_EndMain(omObjData *unused) {
    omObjData *obj;
    HmfNodeData *node;
    s32 turned;
    s32 i;

    switch (honeycombHavoc_EndStep) {
    case 0:
        GMesCreate(GMES_MES_FINISH_A);
        honeycombHavoc_EndStep = 1;
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            obj = honeycombHavoc_PlayerObjs[i];
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 2, 2);
        }
        honeycombHavoc_EndStep = 2;
        honeycombHavoc_EndCameraObj = omAddObj(40, 0, 0, -1, honeycombHavoc_EndCameraMain);
        honeycombHavoc_EndCameraObj->work[0] = 0;
        honeycombHavoc_EndCameraObj->work[0] = 1;
        honeycombHavoc_EndCameraObj->work[1] = 0;
        break;
    case 2:
        turned = 0;
        for (i = 0; i < 4; i++) {
            obj = honeycombHavoc_PlayerObjs[i];
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            } else if (obj->rot.y < 0.0f) {
                obj->rot.y += 360.0f;
            }
            if (obj->rot.y > 0.0f) {
                obj->rot.y -= 10.0f;
            }
            if (obj->rot.y < 0.0f) {
                obj->rot.y = 0.0f;
            }
            if (obj->rot.y == 0.0f) {
                turned++;
            }
        }
        if (turned == 4) {
            for (i = 0; i < 4; i++) {
                obj = honeycombHavoc_PlayerObjs[i];
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 2, 2);
            }
            honeycombHavoc_HeldItemScale = 1.0f;
            honeycombHavoc_EndStep = 4;
        }
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            obj = honeycombHavoc_PlayerObjs[i];
            node = Hu3DModelObjGroupGet(obj->model[0], "item_hook");
            node->scale.x = honeycombHavoc_HeldItemScale;
            node->scale.y = honeycombHavoc_HeldItemScale;
            node->scale.z = honeycombHavoc_HeldItemScale;
        }
        honeycombHavoc_HeldItemScale -= 0.06f;
        if (honeycombHavoc_HeldItemScale <= 0.1f) {
            for (i = 0; i < 4; i++) {
                obj = honeycombHavoc_PlayerObjs[i];
                Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_HOOK, 0);
                Hu3DMotionOverlayClear(obj->model[0]);
                Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            honeycombHavoc_EndStep = 5;
        }
        break;
    case 5:
        honeycombHavoc_EndStep = 6;
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            obj = honeycombHavoc_PlayerObjs[i];
            if (i == honeycombHavoc_Winner) {
                gPlayers[i].coins_mg_bonus += 10;
                if (_CheckFlag(FLAG_COASTER) == 0) {
                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[4]), 0, 2, 0);
                    CharVoicePlay(honeycombHavoc_EndMotions[((HoneyPlayer *)obj->data)->player]);
                }
            } else if (_CheckFlag(FLAG_COASTER) == 0) {
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[5]), 0, 2, 0);
            }
        }
        if (_CheckFlag(FLAG_COASTER) == 0) {
            honeycombHavoc_EndStep = 7;
            PlayMusic(0x51);
            honeycombHavoc_EndDelay = 1;
        } else {
            honeycombHavoc_EndStep = 8;
            honeycombHavoc_EndDelay = 30;
        }
        break;
    case 7:
        if (--honeycombHavoc_EndDelay == 0) {
            GMesCreate(GMES_MES_WINNER, gPlayers[honeycombHavoc_Winner].character);
            honeycombHavoc_EndDelay = 90;
            honeycombHavoc_EndStep = 8;
        }
        break;
    case 8:
        if (--honeycombHavoc_EndDelay == 0) {
            InitFadeOut(0, 20);
            honeycombHavoc_EndStep = 9;
            HuAudSeqFadeOut(40);
        }
        break;
    case 9:
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
        break;
    }
}

// Moves the camera to the players at the end. It never moves in the game: work[0] is 1 from the start.
void honeycombHavoc_EndCameraMain(omObjData *obj) {
    Vec eye;
    Vec target;

    if (obj->work[0] != 1) {
        eye.x = obj->work[1] * ((-100.0f - 0.0f) / 30.0f) + 0.0f;
        eye.y = obj->work[1] * ((320.0f - 410.0f) / 30.0f) + 410.0f;
        eye.z = obj->work[1] * ((900.0f - 1200.0f) / 30.0f) + 1200.0f;
        target.x = obj->work[1] * ((-100.0f - 0.0f) / 30.0f) + 0.0f;
        target.y = obj->work[1] * ((310.0f - 400.0f) / 30.0f) + 400.0f;
        target.z = obj->work[1] * ((-100.0f - -100.0f) / 30.0f) + -100.0f;
        HuCamOrbitFromEye(&eye, &target, &CZoom, &CRot, &Center);
        if (++obj->work[1] >= 30) {
            obj->work[0] = 1;
        }
    }
}

// Leaves the minigame after the picture is dark.
void honeycombHavoc_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Darkens the picture when the game is over or asked to stop.
void honeycombHavoc_StopCheck(omObjData *obj) {
    if (honeycombHavoc_IsStopped != 0 || omSysExitReq != 0) {
        HuAudSeqFadeOut(40);
        InitFadeOut(0, 20);
        obj->func = honeycombHavoc_ExitWait;
    }
}
