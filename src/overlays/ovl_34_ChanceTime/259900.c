/*
 * Chance Time: the event itself. In Mario Party 3: overlay "chancetime".
 * The player hits three wheels that choose two players and what they trade: coins or stars. The two hands explain the
 * game and tell the result, then the coins or stars fly from one to the other.
 * Bowser's Chance Time (chanceTime_IsKoopaTime) uses the same code with Bowser, other messages and another wheel on
 * the right.
 * Wheels are in 263050.c, the ground in 265540.c, the players in 2658C0.c.
 */
#include "common.h"
#include "engine/mallocblock.h"
#include "functions.h"
#include "game/audio.h"
#include "game/board.h"
#include "game/camera.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/util.h"
#include "game/window.h"
#include "game/wipe.h"
#include "types.h"
#include "overlays/ovl_34.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define RANDOM(num) ((rand8() * (num)) >> 8)
#define COIN_MAX 20
#define STAR_MAX 10
#define HAND_MODEL_NUM 14
#define PLAY_VOICE(player, motion, seNo, pan)                                                              \
    chanceTime_VoiceTime = CharVoiceDecode(CharFileNoTbl[gPlayers[(player)->playerNo].character].motionDir | (motion), NULL) / 2; \
    if (chanceTime_VoiceTime == chanceTime_TradeWait) {                                                                        \
        HuAudFXPanSet(CharFXPlayPlayer(seNo, (player)->playerNo), pan);                                          \
    }

/* a coin or a star that flies from one player to the other */
typedef struct FlyItem {
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 height;
    /* 0x14 */ f32 angle;
    /* 0x18 */ s8 active;
    /* 0x19 */ s8 done;
} FlyItem; // sizeof 0x1C

/* what the wheels decided: the amount and the message that tells it */
typedef struct TradeInfo {
    /* 0x00 */ s16 coins;
    /* 0x02 */ s16 stars;
    /* 0x04 */ s16 mess;
    /* 0x06 */ s16 unit;
    /* 0x08 */ s16 reverse;
} TradeInfo; // sizeof 0xA
extern s8 chanceTime_HandState; // 1 the opening, 2 the result
extern s8 chanceTime_KoopaState; // 1 the opening, 2 the result
extern s8 chanceTime_IsTitleOut;
extern s8 chanceTime_IsTradeOn;
extern s8 chanceTime_IsTradeDone;
extern s8 chanceTime_NothingKind;
extern s8 chanceTime_IsStarGiven;
extern MBTrail *chanceTime_StarObj;
extern s8 chanceTime_IsGiveDone;
extern Vec chanceTime_WalkPos[6];
extern s8 chanceTime_IsHandReady;
extern s16 chanceTime_CoinChanges[2];
extern s16 chanceTime_StarChanges[2];
extern char *chanceTime_CharacterNames[];
extern char *chanceTime_UnitNames[];
extern u32 chanceTime_IntroTime;
extern s32 chanceTime_IsLanded;
extern s8 chanceTime_IsResultStart;
extern s8 chanceTime_IsExitFadeOn;
extern s8 chanceTime_IsExitStart;
extern s8 chanceTime_IsTitleSoundOn;
extern s8 chanceTime_IsTitleGrown;
extern f32 chanceTime_TitleAngle;
extern s16 chanceTime_TitleAlpha;
extern GAMEMES *chanceTime_TitleMess;
extern s32 chanceTime_IntroStep;
extern s32 chanceTime_IntroRightStep;
extern s32 chanceTime_IntroTimer;
extern s32 chanceTime_IntroRightTime;
extern s16 chanceTime_IntroWheelDelay;
extern s32 chanceTime_ResultStep;
extern s32 chanceTime_ResultTime;
extern s8 chanceTime_IsLeftArrived;
extern s8 chanceTime_IsRightArrived;
extern s8 chanceTime_IsCoinGiveOn;
extern f32 chanceTime_CoinGiveRot;
extern s8 chanceTime_IsCoinSwapOn;
extern s8 chanceTime_IsRightCoinsAdded;
extern s8 chanceTime_IsLeftCoinsAdded;
extern f32 chanceTime_CoinSwapRot;
extern s16 chanceTime_TradeStep;
extern s16 chanceTime_IsTradeMotionDone;
extern s16 chanceTime_TradeMotionTime;
extern s32 chanceTime_TradeWait;
extern s8 chanceTime_IsTradeMusicOn;
extern s16 chanceTime_VoiceTime;
extern s8 chanceTime_IsStarGiveOn;
extern s8 chanceTime_IsStarSwapOn;
extern s16 chanceTime_PayVoiceTime;
extern const char chanceTime_UnitStarAndCoin[];
extern const char chanceTime_UnitEmpty[];
extern const char chanceTime_UnitStar[];
extern s16 chanceTime_TitleMessNo;
extern s16 chanceTime_IntroSound;
extern f32 chanceTime_IntroStarAngle;
extern f32 chanceTime_IntroStarSpread;
extern Vec chanceTime_IntroStarPos[STAR_MAX];
extern Vec chanceTime_IntroStarRot[STAR_MAX];
extern s16 chanceTime_ResultSound;
extern char chanceTime_MessUnit[];
extern char chanceTime_MessLeftName[];
extern char chanceTime_MessRightName[];
extern s8 chanceTime_CoinGiver;
extern s8 chanceTime_IsCoinPause;
extern s16 chanceTime_CoinGiveNum;
extern s16 chanceTime_CoinStartCount;
extern s16 chanceTime_CoinDoneCount;
extern f32 chanceTime_CoinRate;
extern s16 chanceTime_SwapCoinNums[2]; // at most 10 for each player
extern f32 chanceTime_SwapCoinRates[2];
extern s16 chanceTime_SwapCoins[2];
extern char chanceTime_ResultUnit[];
extern char chanceTime_ResultGiverName[];
extern char chanceTime_ResultTakerName[];
extern char chanceTime_PayName[];
extern char chanceTime_PayCoins[];
extern s8 chanceTime_IsNothingReverse;
extern s8 chanceTime_StarTaker;
extern s8 chanceTime_StarGiver;
extern Vec chanceTime_StarFrom;
extern Vec chanceTime_StarTo;
extern Vec chanceTime_StarPathUp[];
extern Vec chanceTime_StarPathDown[];
extern Object *chanceTime_StarModelObj;
extern s8 chanceTime_SwapStarNums[2];
extern omObjData *chanceTime_TradeObj;
extern omObjData *chanceTime_LeftHandObj;
extern omObjData *chanceTime_RightHandObj;
extern s16 chanceTime_HandModel1;
extern s16 chanceTime_HandModel2;
extern s16 chanceTime_HandModel3;
extern s8 chanceTime_IsCoinSwapDone;
extern FlyItem chanceTime_FlyStars[STAR_MAX];
extern FlyItem chanceTime_FlyCoins[COIN_MAX];
int abs(int);
s16 CharVoiceDecode(u32, void *);
void chanceTime_CameraMain(omObjData *);
void chanceTime_LeftWheelInit(omObjData *);
void chanceTime_MiddleWheelInit(omObjData *);
void chanceTime_RightWheelInit(omObjData *);
void chanceTime_KoopaWheelInit(omObjData *);
void chanceTime_WheelShadowInit(omObjData *);
void chanceTime_StageInit(omObjData *);
void chanceTime_GroundInit(omObjData *);
void chanceTime_PlayerInit(omObjData *);
void chanceTime_OtherPlayerCreate(s16);
void chanceTime_IntroMain(omObjData *obj, s8 hand);
void chanceTime_ResultMain(omObjData *obj);
s32 chanceTime_CoinSwapMain(omObjData *obj, s16 left, s16 right);
void chanceTime_TradeObjMain(omObjData *obj);
void chanceTime_StarSwapProc(void);
void chanceTime_OvlEntry(void);
void chanceTime_GameMain(omObjData *obj);
void chanceTime_RightHandInit(omObjData *obj);
void chanceTime_RightHandMain(omObjData *obj);
void chanceTime_LeftHandInit(omObjData *obj);
void chanceTime_LeftHandMain(omObjData *obj);
void chanceTime_NothingMessProc(void);
s16 chanceTime_CoinAdd(s8 no);
void chanceTime_CoinClear(omObjData *obj);
s32 chanceTime_CoinGiveMain(omObjData *obj, s8 from, s16 num);
s8 chanceTime_TradeMain(omObjData *obj);
void chanceTime_TradeInit(omObjData *obj);
void chanceTime_NothingMessStart(s8 kind, s8 reverse);
s8 chanceTime_StarGiveStart(s8 to, s8 from);
void chanceTime_StarGiveProc(void);
s8 chanceTime_StarSwapStart(s16 left, s16 right);
void chanceTime_KoopaInit(omObjData *obj);
void chanceTime_KoopaMain(omObjData *obj);
void chanceTime_IntroMessProc(void);
void chanceTime_KoopaIntroMessProc(void);
void chanceTime_TradeInfoGet(s32 num, TradeInfo *info);
void chanceTime_ResultMessProc(void);
void chanceTime_PriceGet(s32 num, s16 *price, s16 *paid);
void chanceTime_PayMessProc(void);

const char chanceTime_NameDonkey[] = "DK";
const char chanceTime_NameWario[] = "WARIO";
const char chanceTime_NameYoshi[] = "YOSHI";
const char chanceTime_NamePeach[] = "PEACH";
const char chanceTime_NameLuigi[] = "LUIGI";
const char chanceTime_NameMario[] = "MARIO";
const char chanceTime_UnitNothing[] = "\x82\xC8\x82\xB5"; // なし
const char chanceTime_UnitStarAndCoin[] = "\x83\x58\x83\x5E\x81\x5B\x82\xC6\x83\x52\x83\x43\x83\x93"; // スターとコイン
const char chanceTime_UnitEmpty[] = "";
const char chanceTime_UnitStar[] = "\x83\x58\x83\x5E\x81\x5B"; // スター

/* sets up the game */
void chanceTime_OvlEntry(void) {
    Vec pos;
    Vec at;
    Vec up;
    s32 i;
    s16 j;
    s16 no;

    for (j = 0; j < MAX_PLAYERS; j++) {
        if (gPlayers[j].group == 0) {
            break;
        }
    }
    switch (j) {
        case 1:
            chanceTime_OtherPlayers[0] = 1;
            break;
        case 2:
            chanceTime_OtherPlayers[0] = 2;
            break;
        case 3:
            chanceTime_OtherPlayers[0] = 3;
            break;
        case 0:
        default:
            chanceTime_OtherPlayers[0] = 0;
            break;
    }
    for (j = 1, no = 0; j < MAX_PLAYERS; j++, no++) {
        if (chanceTime_OtherPlayers[0] == no) {
            no++;
        }
        chanceTime_OtherPlayers[j] = no;
    }
    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(60);
    omInitObjMan(40, 60);
    HuWinInit();
    omSysObjInit();
    MBStatusDuelMapInit(-1, -1);
    omCameraInit(1);
    omPauseDisableF = 1;
    chanceTime_IsKoopaTime = _CheckFlag(FLAG_KOOPA_CHANCE_TIME);
    HmfLightColorSet(1, 64, 64, 64);
    HmfLightDirSet(1, 13.0f, -100.0f, 64.0f);
    ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 2800.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    for (i = 0; i < Hu3DBufNum; i++) {
        HuMtxIdent(&gCameraList->mtxs[i].perspMtx);
        HuMtxIdent(&gCameraList->mtxs[i].lookAtMtx);
    }
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    chanceTime_HandModel1 = ModelRead2(0x440009, 0xABD);
    chanceTime_HandModel2 = ModelRead2(0x44000A, 0xABD);
    chanceTime_HandModel3 = ModelRead2(0x44000B, 0xABD);
    MgPhysicsInit();
    MgShadowTypeSet(1);
    GMesPreload(chanceTime_IsKoopaTime != 0 ? (const s16 *)"\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x82\x73\x82\x68\x82\x6C\x82\x64\x81\x48" /* "CHANCETIME?" in Shift JIS */
                                  : (const s16 *)"\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x82\x73\x82\x68\x82\x6C\x82\x64" /* "CHANCETIME" */, 1);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    if (chanceTime_IsKoopaTime != 0) {
        omAddObj(1, 10, 10, -1, chanceTime_KoopaInit);
    } else {
        chanceTime_LeftHandObj = omAddObj(1, 16, 4, -1, chanceTime_LeftHandInit);
        chanceTime_RightHandObj = omAddObj(1, 16, 4, -1, chanceTime_RightHandInit);
    }
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 3, 0, -1, chanceTime_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(12, 0, 0, -1, chanceTime_GroundInit);
    chanceTime_WheelModelLoad();
    chanceTime_WheelObjs[0] = omAddObj(12, 3, 0, -1, chanceTime_LeftWheelInit);
    chanceTime_WheelObjs[1] = omAddObj(12, 3, 0, -1, chanceTime_MiddleWheelInit);
    if (chanceTime_IsKoopaTime != 0) {
        chanceTime_WheelObjs[2] = omAddObj(12, 3, 0, -1, chanceTime_KoopaWheelInit);
    } else {
        chanceTime_WheelObjs[2] = omAddObj(12, 3, 0, -1, chanceTime_RightWheelInit);
    }
    omAddObj(5, 3, 0, -1, chanceTime_WheelShadowInit);
    omAddObj(1, 0, 0, -1, chanceTime_GameMain);
    chanceTime_TradeObj = omAddObj(5, 33, 0, -1, chanceTime_TradeInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(10, 2, 60, -1, chanceTime_PlayerInit);
    omAddObj(1, 0, 0, -1, chanceTime_CameraMain);
    InitFadeIn(chanceTime_IsKoopaTime != 0 ? 3 : 5, 16);
}

/* one step of the game: shows the title and waits for the three wheels */
void chanceTime_GameMain(omObjData *obj) {
    MgPlayerData *player;

    MgPlayStatUpdate();
    player = MgPlayerObjs[0]->data;
    switch (mgPlayStat) {
        case 0:
            if (chanceTime_IntroTime == 0) {
                PlayMusic(35);
                if (chanceTime_IsKoopaTime == 0) {
                    HuAudFXPlay(0x4A3);
                }
                chanceTime_HandState = 1;
                chanceTime_KoopaState = 1;
                chanceTime_IntroTime++;
            }
            if (chanceTime_IsTitleOut == 1) {
                if (chanceTime_IntroTime == 10) {
                    if (chanceTime_IsKoopaTime != 0) {
                        chanceTime_TitleMessNo = GMesCreate(GMES_MES_TEXT, "\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x81\x40\x82\x73\x82\x68\x82\x6C\x82\x64\x81\xF3" /* "CHANCE TIME" and a heart */, 160, 100, 0.0, 0.0, 1);
                    } else {
                        chanceTime_TitleMessNo = GMesCreate(GMES_MES_TEXT, "\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x81\x40\x82\x73\x82\x68\x82\x6C\x82\x64" /* "CHANCE TIME" */, 160, 100, 0.0, 0.0, 1);
                    }
                    chanceTime_TitleMess = &gMesData[chanceTime_TitleMessNo];
                    chanceTime_TitleAngle = 0.0f;
                }
                if (chanceTime_IntroTime > 10 && GMesStatGet() != 0 && (GMesStatGet() & 2) == 0) {
                    if (chanceTime_IsTitleSoundOn == 0) {
                        if (chanceTime_IsKoopaTime != 0) {
                            HuAudFXPlay(0xF3);
                        } else {
                            HuAudFXPlay(0xF2);
                        }
                        chanceTime_IsTitleSoundOn = 1;
                    }
                    if (chanceTime_TitleMess->time + 40 < chanceTime_TitleMess->maxTime) {
                        if (chanceTime_IsTitleGrown == 0) {
                            chanceTime_TitleMess->scaleX += 0.3f;
                            chanceTime_TitleMess->scaleY += 0.3f;
                            if (chanceTime_TitleMess->scaleX > 1.2) {
                                chanceTime_TitleMess->scaleX += 1.0f;
                                chanceTime_TitleMess->scaleY += 1.0f;
                                chanceTime_IsTitleGrown = 1;
                            }
                        } else {
                            chanceTime_TitleMess->scaleX = cosdf(chanceTime_TitleAngle) * 0.3f + 1.0f;
                            chanceTime_TitleMess->scaleY = cosdf(chanceTime_TitleAngle) * 0.3f + 1.0f;
                            chanceTime_TitleAngle += 60.0f;
                        }
                    } else if (chanceTime_TitleMess->time + 20 > chanceTime_TitleMess->maxTime) {
                        chanceTime_TitleMess->scaleX = 1.0f;
                        chanceTime_TitleMess->scaleY = 1.0f;
                        chanceTime_TitleMess->alpha = chanceTime_TitleAlpha;
                        chanceTime_TitleAlpha -= 12;
                        if (chanceTime_TitleAlpha < 0) {
                            chanceTime_TitleAlpha = 0;
                        }
                    } else {
                        chanceTime_TitleMess->scaleX = 1.0f;
                        chanceTime_TitleMess->scaleY = 1.0f;
                    }
                }
                chanceTime_IntroTime++;
            }
            break;
        case 1:
            if (chanceTime_IsWheelStopped[0] != 0 && chanceTime_IsWheelStopped[1] != 0 && chanceTime_IsWheelStopped[2] != 0 && chanceTime_IsResultStart == 0) {
                if (player->velY == 1000.0f && (player->actionFlags & 6) && chanceTime_IsLanded == 0) {
                    chanceTime_IsAllHit = 1;
                    MgSeStopAll();
                    player->angle = player->speed = 0.0f;
                    chanceTime_IsLanded = 1;
                }
                if (chanceTime_IsLanded != 0) {
                    chanceTime_HandState = 2;
                    chanceTime_KoopaState = 2;
                    chanceTime_IsResultStart = 1;
                }
            }
            break;
        case 2:
            MgPlayStatExitSet();
            break;
        case 3:
            MgSeStopAll();
            if (chanceTime_IsExitStart == 0) {
                chanceTime_IsExitStart = 1;
            } else if (chanceTime_IsExitFadeOn == 0) {
                InitFadeOut(chanceTime_IsKoopaTime != 0 ? 3 : 5, 16);
                HuAudSeqFadeOut(40);
                chanceTime_IsExitFadeOn = 1;
            } else if (WipeStatGet() == 0) {
                GMesGlyphKill();
                HuWinAllKill();
                MBStatusDuelClose();
                omOvlReturnEx(1);
            }
            break;
    }
}

/* sets up the hand on the right */
void chanceTime_RightHandInit(omObjData *obj) {
    MgPlayerData *player;
    s16 rate;
    MgPlayerMotion *motion;
    s32 i;
    u32 dir = 0x80000;

    obj->model[0] = ModelRead3(dir, 0x8A9);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -69.0f, 100.0f);
    Hu3DModelLightColorSet(obj->model[0], 255, 255, 32);
    OBJ_WORK_ALLOC(obj, MgPlayerData);
    player = obj->data;
    player->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    player->texAnimModelNo = obj->model[0];
    player->texAnimMotionNo = 0;
    HuCharTexAnimLoad(obj->model[0], 0, 8, 0x80039);
    obj->model[1] = ModelRead3(0xD, 0x8A9);
    obj->model[2] = ModelRead3(0x440008, 0x8A9);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
    obj->model[3] = ModelRead3(0x8, 0x2CD);
    for (i = 4; i < HAND_MODEL_NUM; i++) {
        switch (RANDOM(3)) {
            case 0:
                obj->model[i] = Hu3DModelLink(chanceTime_HandModel1);
                break;
            case 1:
                obj->model[i] = Hu3DModelLink(chanceTime_HandModel2);
                break;
            default:
                obj->model[i] = Hu3DModelLink(chanceTime_HandModel3);
                break;
        }
    }
    MotionRead(obj, 0, dir | 0x1);
    motion = player->motions;
    motion->texAnimNo = rate = HuSprAnimDataLoad(dir | 0x3A);
    MotionRead(obj, 1, dir | 0x2);
    player->motions[1].texAnimNo = rate;
    MotionRead(obj, 2, dir | 0x2);
    player->motions[2].texAnimNo = rate;
    MotionRead(obj, 3, dir | 0xF);
    player->motions[3].texAnimNo = rate;
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = -chanceTime_WalkPos[2].x;
    obj->trans.y = chanceTime_WalkPos[2].y;
    obj->trans.z = chanceTime_WalkPos[2].z;
    obj->rot.y = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->rot.y, obj->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.9f;
    for (i = 4; i < HAND_MODEL_NUM; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x - 50.0f, obj->trans.y + 50.0f, obj->trans.z);
    }
    obj->func = chanceTime_RightHandMain;
}

/* one step of the hand on the right */
void chanceTime_RightHandMain(omObjData *obj) {
    if (chanceTime_HandState == 1) {
        chanceTime_IntroMain(obj, 1);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 5.0f, obj->trans.z);
}

/* sets up the hand on the left */
void chanceTime_LeftHandInit(omObjData *obj) {
    MgPlayerData *player;
    s16 rate;
    MgPlayerMotion *motion;
    s32 i;
    u32 dir = 0x80000;

    obj->model[0] = ModelRead3(dir, 0x8A9);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -69.0f, 100.0f);
    Hu3DModelLightColorSet(obj->model[0], 255, 255, 32);
    OBJ_WORK_ALLOC(obj, MgPlayerData);
    player = obj->data;
    player->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    player->texAnimModelNo = obj->model[0];
    player->texAnimMotionNo = 0;
    HuCharTexAnimLoad(obj->model[0], 0, 8, 0x8003A);
    obj->model[1] = ModelRead3(0xD, 0x8A9);
    obj->model[2] = ModelRead3(0x440008, 0x8B9);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
    obj->model[3] = ModelRead3(0x8, 0x8AD);
    for (i = 4; i < HAND_MODEL_NUM; i++) {
        switch (RANDOM(3)) {
            case 0:
                obj->model[i] = Hu3DModelLink(chanceTime_HandModel1);
                break;
            case 1:
                obj->model[i] = Hu3DModelLink(chanceTime_HandModel2);
                break;
            default:
                obj->model[i] = Hu3DModelLink(chanceTime_HandModel3);
                break;
        }
    }
    MotionRead(obj, 0, dir | 0x1);
    motion = player->motions;
    motion->texAnimNo = rate = HuSprAnimDataLoad(dir | 0x3A);
    MotionRead(obj, 1, dir | 0x2);
    player->motions[1].texAnimNo = rate;
    MotionRead(obj, 2, dir | 0x2);
    player->motions[2].texAnimNo = rate;
    MotionRead(obj, 3, dir | 0xF);
    player->motions[3].texAnimNo = rate;
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->scale.x = -0.9f;
    obj->scale.y = obj->scale.z = 0.9f;
    Hu3DModelFaceReverse(obj->model[0]);
    Hu3DModelRemakeStatic(obj->model[0]);
    obj->trans.x = chanceTime_WalkPos[2].x;
    obj->trans.y = chanceTime_WalkPos[2].y;
    obj->trans.z = chanceTime_WalkPos[2].z;
    obj->rot.y = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->rot.y, obj->trans.z);
    for (i = 4; i < HAND_MODEL_NUM; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x + 50.0f, obj->trans.y + 50.0f, obj->trans.z);
    }
    obj->func = chanceTime_LeftHandMain;
}

/* one step of the hand on the left */
void chanceTime_LeftHandMain(omObjData *obj) {
    switch (chanceTime_HandState) {
        case 1:
            chanceTime_IntroMain(obj, 0);
            break;
        case 2:
            chanceTime_ResultMain(obj);
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 5.0f, obj->trans.z);
}

/* the hands come in, explain the game and leave */
void chanceTime_IntroMain(omObjData *obj, s8 hand) {
    Vec dir[16] = {
        { 0.89443f, 0.44721f, 0.0f },
        { 0.81923f, 0.57346f, 0.0f },
        { 0.7071f, 0.7071f, 0.0f },
        { 0.57346f, 0.81923f, 0.0f },
        { 0.44721f, 0.89443f, 0.0f },
        { 0.89443f, 0.44721f, 1.0f },
        { 0.81923f, 0.57346f, 1.0f },
        { 0.7071f, 0.7071f, 1.0f },
        { 0.57346f, 0.81923f, 1.0f },
        { 0.44721f, 0.89443f, 1.0f },
        { 0.89443f, 0.44721f, -1.0f },
        { 0.81923f, 0.57346f, -1.0f },
        { 0.7071f, 0.7071f, -1.0f },
        { 0.57346f, 0.81923f, -1.0f },
        { 0.44721f, 0.89443f, -1.0f },
        { 0.89443f, 0.44721f, 0.5f },
    };
    s16 rate;
    s32 i;

    if (chanceTime_IsKoopaTime != 0) {
        switch (chanceTime_IntroStep) {
            case 0:
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                chanceTime_IntroTimer = 0;
                obj->rot.y = 0.0f;
                chanceTime_IntroStep++;
                break;
            case 1:
                if (chanceTime_IntroTimer > 10) {
                    chanceTime_IntroTimer = 0;
                    chanceTime_IntroStep++;
                } else {
                    chanceTime_IntroTimer++;
                }
                break;
            case 2:
                chanceTime_IsTitleOut = 1;
                chanceTime_IntroStep++;
                break;
            case 3:
                if (chanceTime_IntroTimer > 60) {
                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[3]), 0, 30, 2);
                    HuAudFXPlay(0x125);
                    omAddPrcObj(chanceTime_KoopaIntroMessProc, 0x3F00, 0x800, 0);
                    chanceTime_IntroTimer = 0;
                    chanceTime_IntroStep++;
                } else {
                    chanceTime_IntroTimer++;
                }
                break;
            case 4:
                if (chanceTime_IntroTimer > 30) {
                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
                    chanceTime_IntroTimer = 0;
                    chanceTime_IntroStep++;
                } else {
                    chanceTime_IntroTimer++;
                }
                break;
            case 5:
                if (chanceTime_IsHandReady == 1) {
                    chanceTime_IntroStep++;
                }
                break;
            case 6:
                if (obj->rot.y < 90.0f) {
                    obj->rot.y += 6.0f;
                    if (obj->rot.y >= 90.0f) {
                        obj->rot.y = 90.0f;
                        chanceTime_IntroStep++;
                    }
                }
                break;
            case 7:
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 30, 2);
                chanceTime_IntroTimer = 0;
                chanceTime_IntroStep++;
                break;
            case 8:
                if (chanceTime_IntroTimer < 30) {
                    chanceTime_IntroTimer++;
                    obj->trans.x -= (chanceTime_WalkPos[1].x - chanceTime_WalkPos[0].x) / 30.0f;
                    obj->trans.y -= (chanceTime_WalkPos[1].y - chanceTime_WalkPos[0].y) / 30.0f;
                    obj->trans.z -= (chanceTime_WalkPos[1].z - chanceTime_WalkPos[0].z) / 30.0f;
                } else {
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    chanceTime_IntroStep++;
                }
                break;
            case 9:
                chanceTime_IsWheelTurnOn = 1;
                chanceTime_IntroTimer = 0;
                chanceTime_IntroStep++;
                break;
            case 10:
                if (chanceTime_IntroTimer == 0) {
                    chanceTime_IntroWheelDelay = RANDOM(4) * 3;
                }
                if (chanceTime_IntroTimer >= chanceTime_IntroWheelDelay) {
                    MgPlayStatGameSet();
                    chanceTime_IntroStep = 0;
                    chanceTime_IntroTimer = 0;
                    chanceTime_KoopaState = 0;
                }
                chanceTime_IntroTimer++;
                break;
        }
    } else {
        switch (chanceTime_IntroStep) {
            case 0:
                if (hand == 0) {
                    Hu3DModelAttrChange(chanceTime_LeftHandObj->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(chanceTime_LeftHandObj->model[1], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionCopy(chanceTime_LeftHandObj->model[0], chanceTime_LeftHandObj->motion[2]);
                    Hu3DMotionAttrChange(chanceTime_LeftHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    chanceTime_LeftHandObj->rot.y = 90.0f;
                } else if (hand == 1) {
                    Hu3DModelAttrChange(chanceTime_RightHandObj->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(chanceTime_RightHandObj->model[1], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionCopy(chanceTime_RightHandObj->model[0], chanceTime_LeftHandObj->motion[2]);
                    Hu3DMotionAttrChange(chanceTime_RightHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    chanceTime_RightHandObj->rot.y = 270.0f;
                }
                if (hand == 1) {
                    chanceTime_IntroStep++;
                }
                break;
            case 1:
                if (chanceTime_IntroTimer < 32) {
                    chanceTime_IntroTimer++;
                    if (hand == 0) {
                        chanceTime_LeftHandObj->trans.x += (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                        chanceTime_LeftHandObj->trans.y += (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                        chanceTime_LeftHandObj->trans.z += (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
                    } else if (hand == 1) {
                        chanceTime_RightHandObj->trans.x += (-chanceTime_WalkPos[3].x + chanceTime_WalkPos[2].x) / 16.0f;
                        chanceTime_RightHandObj->trans.y += (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                        chanceTime_RightHandObj->trans.z += (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
                    }
                } else if (hand == 1) {
                    chanceTime_IntroStep++;
                    chanceTime_IntroTimer = 0;
                }
                break;
            case 2:
                if (hand == 0) {
                    if (chanceTime_LeftHandObj->rot.y > 14.0f) {
                        chanceTime_LeftHandObj->rot.y -= 6.0f;
                    } else {
                        chanceTime_LeftHandObj->rot.y = 14.0f;
                        if (hand == 1) {
                            chanceTime_IntroStep++;
                        }
                    }
                } else {
                    if (chanceTime_LeftHandObj->rot.y > 14.0f) {
                        chanceTime_RightHandObj->rot.y += 6.0f;
                    } else {
                        chanceTime_RightHandObj->rot.y = 346.0f;
                        if (hand == 1) {
                            chanceTime_IntroStep++;
                        }
                    }
                }
                break;
            case 3:
                if (hand == 0) {
                    HuAudFXStop(chanceTime_IntroSound);
                    Hu3DMotionCopy(chanceTime_LeftHandObj->model[0], chanceTime_LeftHandObj->motion[0]);
                    Hu3DMotionAttrChange(chanceTime_LeftHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    chanceTime_LeftHandObj->rot.y = 14.0f;
                } else {
                    Hu3DMotionCopy(chanceTime_RightHandObj->model[0], chanceTime_LeftHandObj->motion[0]);
                    Hu3DMotionAttrChange(chanceTime_RightHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    chanceTime_RightHandObj->rot.y = 346.0f;
                }
                if (hand == 1) {
                    chanceTime_IntroStep++;
                }
                break;
            case 4:
                if (chanceTime_IntroTimer > 200) {
                    chanceTime_IntroTimer = 0;
                    rate = HuSprAnimDataLoad(0x8003A);
                    HuCharTexAnimStart(chanceTime_LeftHandObj->model[0], 0, 8, rate);
                    HuCharTexAnimStart(chanceTime_RightHandObj->model[0], 0, 8, rate);
                    for (i = 4; i < HAND_MODEL_NUM; i++) {
                        Hu3DModelAttrChange(chanceTime_LeftHandObj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrChange(chanceTime_RightHandObj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                    if (hand == 1) {
                        chanceTime_IntroStep++;
                    }
                    break;
                }
                if (chanceTime_IntroTimer == 0) {
                    Hu3DMotionCopy(chanceTime_LeftHandObj->model[0], chanceTime_LeftHandObj->motion[3]);
                    Hu3DMotionCopy(chanceTime_RightHandObj->model[0], chanceTime_LeftHandObj->motion[3]);
                    for (i = 4; i < HAND_MODEL_NUM; i++) {
                        chanceTime_IntroStarPos[i - 4].x = chanceTime_LeftHandObj->trans.x + 50.0f;
                        chanceTime_IntroStarPos[i - 4].y = 50.0f;
                        chanceTime_IntroStarPos[i - 4].z = chanceTime_LeftHandObj->trans.z;
                        chanceTime_IntroStarRot[i - 4].x = chanceTime_IntroStarRot[i - 4].z = 0.0f;
                        chanceTime_IntroStarRot[i - 4].y = RANDOM(180);
                    }
                    chanceTime_IntroStarSpread = 0.0f;
                } else if (chanceTime_IntroTimer == 15) {
                    HuAudFXPlay(0x2DD);
                } else if (chanceTime_IntroTimer == Hu3DModelMotionMaxTimeGet(chanceTime_LeftHandObj->model[0])) {
                    Hu3DMotionCopy(chanceTime_LeftHandObj->model[0], chanceTime_LeftHandObj->motion[0]);
                    Hu3DMotionAttrChange(chanceTime_LeftHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    Hu3DMotionCopy(chanceTime_RightHandObj->model[0], chanceTime_LeftHandObj->motion[0]);
                    Hu3DMotionAttrChange(chanceTime_RightHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                } else if (chanceTime_IntroTimer == 28) {
                    MgPlayerEffectPlay(chanceTime_LeftHandObj, 3, chanceTime_LeftHandObj->trans.x + 50.0f, chanceTime_LeftHandObj->trans.y + 50.0f, chanceTime_LeftHandObj->trans.z, 0.0f, 0.0f);
                    MgPlayerEffectPlay(chanceTime_RightHandObj, 3, chanceTime_RightHandObj->trans.x - 50.0f, chanceTime_RightHandObj->trans.y + 50.0f, chanceTime_RightHandObj->trans.z, 0.0f, 0.0f);
                    for (i = 4; i < HAND_MODEL_NUM; i++) {
                        Hu3DModelAttrChange(chanceTime_LeftHandObj->model[i], HU3D_ATTR_DISPOFF, 0);
                        Hu3DModelAttrChange(chanceTime_RightHandObj->model[i], HU3D_ATTR_DISPOFF, 0);
                        Hu3DModelScaleSet(chanceTime_LeftHandObj->model[i], 2.0f, 2.0f, 2.0f);
                        Hu3DModelScaleSet(chanceTime_RightHandObj->model[i], 2.0f, 2.0f, 2.0f);
                    }
                } else if (chanceTime_IntroTimer >= 29 && chanceTime_IntroTimer < 58) {
                    if (chanceTime_IntroTimer == 32) {
                        chanceTime_IsTitleOut = 1;
                    }
                    for (i = 4; i < HAND_MODEL_NUM; i++) {
                        if (chanceTime_IntroTimer < 46) {
                            chanceTime_IntroStarPos[i - 4].x += dir[i - 4].x * (RANDOM(10) + 8.0f);
                            chanceTime_IntroStarPos[i - 4].y += dir[i - 4].y * (RANDOM(40) + 1.0f);
                            chanceTime_IntroStarPos[i - 4].z += dir[i - 4].z * (RANDOM(10) + 8.0f);
                        } else {
                            chanceTime_IntroStarPos[i - 4].x += dir[i - 4].x * (RANDOM(20) + 4.0f);
                            chanceTime_IntroStarPos[i - 4].y += dir[i - 4].y * (RANDOM(5) + 4.0f);
                            chanceTime_IntroStarPos[i - 4].z += dir[i - 4].z * (RANDOM(5) + 4.0f);
                        }
                        Hu3DModelRotSet(chanceTime_LeftHandObj->model[i], chanceTime_IntroStarRot[i - 4].x, chanceTime_IntroStarRot[i - 4].y += 15.0f, chanceTime_IntroStarRot[i - 4].z);
                        Hu3DModelPosSet(chanceTime_LeftHandObj->model[i], chanceTime_IntroStarPos[i - 4].x, chanceTime_IntroStarPos[i - 4].y, chanceTime_IntroStarPos[i - 4].z);
                        Hu3DModelRotSet(chanceTime_RightHandObj->model[i], chanceTime_IntroStarRot[i - 4].x, chanceTime_IntroStarRot[i - 4].y += 15.0f, chanceTime_IntroStarRot[i - 4].z);
                        Hu3DModelPosSet(chanceTime_RightHandObj->model[i], -chanceTime_IntroStarPos[i - 4].x, chanceTime_IntroStarPos[i - 4].y, chanceTime_IntroStarPos[i - 4].z);
                    }
                } else if (chanceTime_IntroTimer >= 58) {
                    if (chanceTime_IntroTimer >= 118 && hand == 1) {
                        switch (chanceTime_IntroRightStep) {
                            case 0:
                                if (chanceTime_RightHandObj->rot.y < 90.0f) {
                                    chanceTime_RightHandObj->rot.y += 6.0f;
                                    if (chanceTime_RightHandObj->rot.y > 0.0f) {
                                        chanceTime_RightHandObj->rot.y -= 360.0f;
                                    }
                                } else {
                                    chanceTime_RightHandObj->rot.y = 90.0f;
                                    chanceTime_IntroRightStep++;
                                }
                                break;
                            case 1:
                                Hu3DMotionCopy(chanceTime_RightHandObj->model[0], chanceTime_LeftHandObj->motion[2]);
                                Hu3DMotionAttrChange(chanceTime_RightHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                                chanceTime_RightHandObj->rot.y = 90.0f;
                                chanceTime_IntroRightStep++;
                                break;
                            case 2:
                                if (chanceTime_IntroRightTime < 32) {
                                    chanceTime_IntroRightTime++;
                                    chanceTime_RightHandObj->trans.x -= (-chanceTime_WalkPos[3].x + chanceTime_WalkPos[2].x) / 16.0f;
                                    chanceTime_RightHandObj->trans.y -= (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                                    chanceTime_RightHandObj->trans.z -= (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
                                } else {
                                    HuAudFXStop(chanceTime_IntroSound);
                                    Hu3DModelAttrChange(chanceTime_RightHandObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                                    Hu3DModelAttrChange(chanceTime_RightHandObj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                                    Hu3DModelAttrChange(chanceTime_RightHandObj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                                    Hu3DModelAttrChange(chanceTime_RightHandObj->model[2], HU3D_ATTR_HOOK, 0);
                                    chanceTime_IntroRightTime = 0;
                                    chanceTime_IntroRightStep++;
                                }
                                break;
                        }
                    }
                    for (i = 4; i < HAND_MODEL_NUM; i++) {
                        if ((i & 1) == 0) {
                            chanceTime_IntroStarPos[i - 4].x += sindf(chanceTime_IntroStarAngle) * (5.0f - chanceTime_IntroStarSpread);
                        } else {
                            chanceTime_IntroStarPos[i - 4].x -= sindf(chanceTime_IntroStarAngle) * (5.0f - chanceTime_IntroStarSpread);
                        }
                        chanceTime_IntroStarPos[i - 4].y -= 3.0f;
                        if (RANDOM(2) != 0) {
                            Hu3DModelRotSet(chanceTime_LeftHandObj->model[i], chanceTime_IntroStarRot[i - 4].x, chanceTime_IntroStarRot[i - 4].y += 15.0f, 0.0f);
                            Hu3DModelRotSet(chanceTime_RightHandObj->model[i], chanceTime_IntroStarRot[i - 4].x, chanceTime_IntroStarRot[i - 4].y += 15.0f, 0.0f);
                        } else {
                            Hu3DModelRotSet(chanceTime_LeftHandObj->model[i], chanceTime_IntroStarRot[i - 4].x -= 10.0f, chanceTime_IntroStarRot[i - 4].y += 15.0f, 0.0f);
                            Hu3DModelRotSet(chanceTime_RightHandObj->model[i], chanceTime_IntroStarRot[i - 4].x -= 10.0f, chanceTime_IntroStarRot[i - 4].y += 15.0f, 0.0f);
                        }
                        Hu3DModelPosSet(chanceTime_LeftHandObj->model[i], chanceTime_IntroStarPos[i - 4].x, chanceTime_IntroStarPos[i - 4].y, chanceTime_IntroStarPos[i - 4].z);
                        Hu3DModelPosSet(chanceTime_RightHandObj->model[i], -chanceTime_IntroStarPos[i - 4].x, chanceTime_IntroStarPos[i - 4].y, chanceTime_IntroStarPos[i - 4].z);
                    }
                    chanceTime_IntroStarAngle += 5.0f;
                    chanceTime_IntroStarSpread += 0.05f;
                }
                if (chanceTime_IntroTimer == 180 && hand == 0) {
                    omAddPrcObj(chanceTime_IntroMessProc, 0x3F00, 0x800, 0);
                }
                chanceTime_IntroTimer++;
                break;
            case 5:
                if (hand == 0 && chanceTime_IsHandReady == 1) {
                    chanceTime_IntroTimer = 0;
                    chanceTime_IntroStep++;
                }
                break;
            case 6:
                if (hand == 0) {
                    if (chanceTime_LeftHandObj->rot.y < 270.0f) {
                        chanceTime_LeftHandObj->rot.y -= 6.0f;
                        if (chanceTime_LeftHandObj->rot.y < 0.0f) {
                            chanceTime_LeftHandObj->rot.y += 360.0f;
                        }
                    } else {
                        chanceTime_LeftHandObj->rot.y = 270.0f;
                        chanceTime_IntroStep++;
                    }
                }
                break;
            case 7:
                if (hand == 0) {
                    Hu3DMotionCopy(chanceTime_LeftHandObj->model[0], chanceTime_LeftHandObj->motion[2]);
                    Hu3DMotionAttrChange(chanceTime_LeftHandObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    chanceTime_LeftHandObj->rot.y = 270.0f;
                    chanceTime_IntroStep++;
                }
                break;
            case 8:
                if (hand == 0) {
                    if (chanceTime_IntroTimer < 16) {
                        chanceTime_IntroTimer++;
                        chanceTime_LeftHandObj->trans.x -= (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                        chanceTime_LeftHandObj->trans.y -= (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                        chanceTime_LeftHandObj->trans.z -= (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
                    } else {
                        HuAudFXStop(chanceTime_IntroSound);
                        Hu3DModelAttrChange(chanceTime_LeftHandObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrChange(chanceTime_LeftHandObj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrChange(chanceTime_LeftHandObj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrChange(chanceTime_LeftHandObj->model[2], HU3D_ATTR_HOOK, 0);
                        chanceTime_IntroStep++;
                    }
                }
                break;
            case 9:
                if (hand == 0) {
                    chanceTime_HandState = 0;
                    chanceTime_IntroStep = 0;
                    chanceTime_IntroTimer = 0;
                    chanceTime_IsWheelTurnOn = 1;
                    MgPlayStatGameSet();
                }
                break;
        }
    }
}

/* the result: the hand tells what is traded and the players come */
void chanceTime_ResultMain(omObjData *obj) {
    MgPlayerData *player;
    f32 dx;
    f32 dz;
    f32 angle;

    switch (chanceTime_ResultStep) {
        case 0:
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            if (chanceTime_IsKoopaTime != 0) {
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                obj->rot.y = -90.0f;
                if (chanceTime_LeftPlayer == 0) {
                    MBStatusDuelPlayerSet(0, 1);
                } else {
                    MBStatusDuelPlayerSet(chanceTime_LeftPlayer, 0);
                }
                MBStatusShowAll();
                omAddPrcObj(chanceTime_WalkLeftProc, 0x3F00, 0x800, 0);
            } else {
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                obj->rot.y = 90.0f;
                omAddPrcObj(chanceTime_WalkMiddleProc, 0x3F00, 0x800, 0);
            }
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            chanceTime_ResultTime = 0;
            chanceTime_ResultStep++;
            break;
        case 1:
            if (chanceTime_IsKoopaTime != 0) {
                if (chanceTime_ResultTime > 30) {
                    chanceTime_ResultTime = 0;
                    chanceTime_ResultStep++;
                }
                chanceTime_ResultTime++;
            } else {
                if (chanceTime_ResultTime < 16) {
                    chanceTime_ResultTime++;
                    obj->trans.x += (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                    obj->trans.y += (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                    obj->trans.z += (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
                } else {
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 2:
            if (chanceTime_IsKoopaTime != 0) {
                if (chanceTime_ResultTime < 30) {
                    chanceTime_ResultTime++;
                    obj->trans.x += (chanceTime_WalkPos[1].x - chanceTime_WalkPos[0].x) / 30.0f;
                    obj->trans.y += (chanceTime_WalkPos[1].y - chanceTime_WalkPos[0].y) / 30.0f;
                    obj->trans.z += (chanceTime_WalkPos[1].z - chanceTime_WalkPos[0].z) / 30.0f;
                } else {
                    chanceTime_ResultStep++;
                }
            } else {
                if (obj->rot.y > 14.0f) {
                    obj->rot.y -= 6.0f;
                } else {
                    obj->rot.y = 14.0f;
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 3:
            if (chanceTime_IsKoopaTime != 0) {
                if (obj->rot.y < 0.0f) {
                    obj->rot.y += 6.0f;
                    if (obj->rot.y >= 0.0f) {
                        obj->rot.y = 0.0f;
                        chanceTime_ResultStep++;
                    }
                }
            } else {
                HuAudFXStop(chanceTime_ResultSound);
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                obj->rot.y = 14.0f;
                chanceTime_ResultStep++;
            }
            break;
        case 4:
            if (chanceTime_IsKoopaTime != 0) {
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
                MBStatusTradeFirstMove();
            } else {
                omAddPrcObj(chanceTime_ResultMessProc, 0x3F00, 0x800, 0);
            }
            chanceTime_ResultStep++;
            break;
        case 5:
            if (chanceTime_IsKoopaTime != 0) {
                omAddPrcObj(chanceTime_PayMessProc, 0x3F00, 0x800, 0);
                HuAudFXPlay(0x123);
                chanceTime_ResultStep++;
            } else if (chanceTime_IsHandReady == 1) {
                chanceTime_ResultStep++;
                chanceTime_ResultTime = 0;
            }
            break;
        case 6:
            if (chanceTime_IsKoopaTime != 0) {
                if (chanceTime_IsHandReady == 1) {
                    chanceTime_ResultStep++;
                    chanceTime_ResultTime = 0;
                }
            } else {
                if (chanceTime_LeftPlayer != chanceTime_OtherPlayers[0] && chanceTime_RightPlayer != chanceTime_OtherPlayers[0]) {
                    omAddPrcObj(chanceTime_WalkOutProc, 0x3F00, 0x800, 0);
                }
                chanceTime_ResultStep++;
            }
            break;
        case 7:
            if (chanceTime_IsKoopaTime != 0) {
                HuAudFXPlay(0x122);
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[3]), 0, 30, 2);
                chanceTime_ResultTime = 0;
                chanceTime_ResultStep++;
            } else {
                if (obj->rot.y < 270.0f) {
                    obj->rot.y -= 6.0f;
                    if (obj->rot.y < 0.0f) {
                        obj->rot.y += 360.0f;
                    }
                } else {
                    obj->rot.y = 270.0f;
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 8:
            if (chanceTime_IsKoopaTime != 0) {
                chanceTime_ResultTime++;
                if (chanceTime_ResultTime > 30) {
                    chanceTime_ResultStep++;
                }
            } else {
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                obj->rot.y = 270.0f;
                chanceTime_ResultTime = 0;
                chanceTime_ResultStep++;
            }
            break;
        case 9:
            if (chanceTime_IsKoopaTime != 0) {
                chanceTime_KoopaState = 0;
                chanceTime_ResultStep = 0;
                chanceTime_ResultTime = 0;
                MgPlayStatFinishSet();
            } else {
                if (chanceTime_ResultTime < 16) {
                    chanceTime_ResultTime++;
                    obj->trans.x -= (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                    obj->trans.y -= (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                    obj->trans.z -= (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
                } else {
                    HuAudFXStop(chanceTime_ResultSound);
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    if (chanceTime_LeftPlayer != chanceTime_OtherPlayers[0] && chanceTime_RightPlayer != chanceTime_OtherPlayers[0]) {
                        chanceTime_ResultTime = 0;
                    } else {
                        chanceTime_ResultTime = 30;
                    }
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 10:
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_ResultTime++;
                if (chanceTime_ResultTime > 20) {
                    if (chanceTime_TradePlayers[0] != 0) {
                        chanceTime_OtherPlayerCreate(chanceTime_TradePlayers[0]);
                    }
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 11:
            chanceTime_ResultStep++;
            break;
        case 12:
            if (chanceTime_IsKoopaTime == 0) {
                if (chanceTime_TradePlayers[1] != 0) {
                    chanceTime_OtherPlayerCreate(chanceTime_TradePlayers[1]);
                }
                chanceTime_ResultTime = 0;
                chanceTime_ResultStep++;
            }
            break;
        case 13:
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_ResultTime++;
                if (chanceTime_ResultTime > 0) {
                    MBStatusDuelPlayerSet(chanceTime_LeftPlayer, chanceTime_RightPlayer);
                    MBStatusShowAll();
                    if (chanceTime_TradePlayers[0] != 0) {
                        MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.x = chanceTime_WalkPos[4].x;
                        MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.y = chanceTime_WalkPos[4].y;
                        MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.z = chanceTime_WalkPos[4].z;
                        MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradePlayers[0]], 0, 2);
                        MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradePlayers[0]], 1, 1);
                        Hu3DModelAttrChange(MgPlayerObjs[chanceTime_TradePlayers[0]]->model[0], HU3D_ATTR_DISPOFF, 0);
                    }
                    if (chanceTime_TradePlayers[1] != 0) {
                        MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.x = -chanceTime_WalkPos[4].x;
                        MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.y = chanceTime_WalkPos[4].y;
                        MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.z = chanceTime_WalkPos[4].z;
                        MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradePlayers[1]], 0, 2);
                        MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradePlayers[1]], 1, 1);
                        Hu3DModelAttrChange(MgPlayerObjs[chanceTime_TradePlayers[1]]->model[0], HU3D_ATTR_DISPOFF, 0);
                    }
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 14:
            if (chanceTime_IsKoopaTime == 0) {
                player = MgPlayerObjs[chanceTime_TradePlayers[0]]->data;
                dx = chanceTime_WalkPos[5].x - MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.x;
                dz = chanceTime_WalkPos[5].z - MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.z;
                if (dx * dx + dz * dz > 400.0f) {
                    angle = atan2df(dz, dx);
                    chanceTime_WalkStickX[player->padNo] = cosdf(angle) * 60.0f;
                    chanceTime_WalkStickY[player->padNo] = -sindf(angle) * 60.0f;
                    chanceTime_WalkButtons[player->padNo] = 0;
                    chanceTime_WalkButtonsNew[player->padNo] = 0;
                } else {
                    chanceTime_WalkStickX[player->padNo] = 0;
                    chanceTime_WalkStickY[player->padNo] = 0;
                    chanceTime_WalkButtons[player->padNo] = 0;
                    chanceTime_WalkButtonsNew[player->padNo] = 0;
                    player->speed = 0.0f;
                    player->angle = 30.0f;
                    if (chanceTime_IsLeftArrived == 0) {
                        MBStatusTradeFirstMove();
                        chanceTime_IsLeftArrived = 1;
                    }
                }
                player = MgPlayerObjs[chanceTime_TradePlayers[1]]->data;
                dx = -chanceTime_WalkPos[5].x - MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.x;
                dz = chanceTime_WalkPos[5].z - MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.z;
                if (dx * dx + dz * dz > 400.0f) {
                    angle = atan2df(dz, dx);
                    chanceTime_WalkStickX[player->padNo] = cosdf(angle) * 60.0f;
                    chanceTime_WalkStickY[player->padNo] = -sindf(angle) * 60.0f;
                    chanceTime_WalkButtons[player->padNo] = 0;
                    chanceTime_WalkButtonsNew[player->padNo] = 0;
                } else {
                    chanceTime_WalkStickX[player->padNo] = 0;
                    chanceTime_WalkStickY[player->padNo] = 0;
                    chanceTime_WalkButtons[player->padNo] = 0;
                    chanceTime_WalkButtonsNew[player->padNo] = 0;
                    player->speed = 0.0f;
                    player->angle = 330.0f;
                    if (chanceTime_IsRightArrived == 0) {
                        MBStatusTradeSecondMove();
                        chanceTime_IsRightArrived = 1;
                    }
                }
                if (chanceTime_IsLeftArrived == 1 && chanceTime_IsRightArrived == 1) {
                    chanceTime_ResultTime = 0;
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 15:
            if (chanceTime_IsKoopaTime == 0) {
                player = MgPlayerObjs[chanceTime_TradePlayers[0]]->data;
                chanceTime_WalkStickX[player->padNo] = 0;
                chanceTime_WalkStickY[player->padNo] = 0;
                chanceTime_WalkButtons[player->padNo] = 0;
                chanceTime_WalkButtonsNew[player->padNo] = 0;
                player->angle = 30.0f;
                player->speed = 0.0f;
                player = MgPlayerObjs[chanceTime_TradePlayers[1]]->data;
                chanceTime_WalkStickX[player->padNo] = 0;
                chanceTime_WalkStickY[player->padNo] = 0;
                chanceTime_WalkButtons[player->padNo] = 0;
                chanceTime_WalkButtonsNew[player->padNo] = 0;
                player->angle = 330.0f;
                player->speed = 0.0f;
                if (chanceTime_ResultTime++ > 20) {
                    chanceTime_ResultTime = 0;
                    chanceTime_ResultStep++;
                }
            }
            break;
        case 16:
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_IsTradeOn = 1;
                chanceTime_ResultStep++;
            }
            break;
        case 17:
            if (chanceTime_IsKoopaTime == 0 && chanceTime_IsTradeDone == 1) {
                chanceTime_ResultStep++;
            }
            break;
        case 18:
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_HandState = 0;
                chanceTime_ResultStep = 0;
                chanceTime_ResultTime = 0;
                MgPlayStatFinishSet();
            }
            break;
    }
}

/* shows the message that there is nothing to trade */
void chanceTime_NothingMessProc(void) {
    s16 win = MBWinBlankCharCreate(70, 60, 16, 4);

    MBWinSpinOpen(win);
    if (chanceTime_IsNothingReverse == 0) {
        sprintf(chanceTime_MessLeftName, chanceTime_CharacterNames[gPlayers[chanceTime_LeftPlayer].character]);
        sprintf(chanceTime_MessRightName, chanceTime_CharacterNames[gPlayers[chanceTime_RightPlayer].character]);
    } else {
        sprintf(chanceTime_MessLeftName, chanceTime_CharacterNames[gPlayers[chanceTime_RightPlayer].character]);
        sprintf(chanceTime_MessRightName, chanceTime_CharacterNames[gPlayers[chanceTime_LeftPlayer].character]);
    }
    if (chanceTime_NothingKind == 0) {
        HuWinStrConvert(chanceTime_MessUnit, chanceTime_UnitEmpty);
    } else if (chanceTime_NothingKind == 1) {
        HuWinStrConvert(chanceTime_MessUnit, chanceTime_UnitStar);
    } else {
        HuWinStrConvert(chanceTime_MessUnit, chanceTime_UnitStarAndCoin);
    }
    HuWinInsertMesSet(win, (u32)chanceTime_MessLeftName, 0);
    HuWinInsertMesSet(win, (u32)chanceTime_MessRightName, 1);
    switch (chanceTime_TradeKind) {
        case TRADE_LEFT_3_COINS:
        case TRADE_RIGHT_3_COINS:
            sprintf(chanceTime_MessUnit, "%d", 3);
            break;
        case TRADE_LEFT_20_COINS:
        case TRADE_RIGHT_20_COINS:
            sprintf(chanceTime_MessUnit, "%d", 20);
            break;
        case TRADE_LEFT_30_COINS:
        case TRADE_RIGHT_30_COINS:
            sprintf(chanceTime_MessUnit, "%d", 30);
            break;
        case TRADE_LEFT_10_COINS:
            sprintf(chanceTime_MessUnit, "%d", 10);
            break;
        case TRADE_LEFT_40_COINS:
            sprintf(chanceTime_MessUnit, "%d", 40);
            break;
    }
    HuWinInsertMesSet(win, (u32)chanceTime_MessUnit, 2);
    switch (chanceTime_TradeKind) {
        case TRADE_ALL_COINS:
            HuWinMesSet(win, 14, -1, -1);
            break;
        case TRADE_ALL_STARS:
            HuWinMesSet(win, 16, -1, -1);
            break;
        case TRADE_LEFT_STAR:
        case TRADE_RIGHT_STAR:
            HuWinMesSet(win, 12, -1, -1);
            break;
        case TRADE_ALL:
            HuWinMesSet(win, 18, -1, -1);
            break;
        case TRADE_LEFT_3_COINS:
        case TRADE_RIGHT_3_COINS:
            HuWinMesSet(win, 8, -1, -1);
            break;
        case TRADE_LEFT_20_COINS:
        case TRADE_RIGHT_20_COINS:
        case TRADE_LEFT_30_COINS:
        case TRADE_RIGHT_30_COINS:
        default:
            HuWinMesSet(win, 10, -1, -1);
            break;
    }
    HuWinMesSpeedSet(win, 0);
    MBWinInputWait(win, chanceTime_OtherPlayers[0]);
    MBWinSpinClose(win);
    chanceTime_IsTradeDone = 1;
    while (1) {
        HuPrcVSleep();
    }
}

/* starts the next coin; returns its number or -1 */
s16 chanceTime_CoinAdd(s8 no) {
    s16 i;

    for (i = 0; i < COIN_MAX; i++) {
        if (chanceTime_FlyCoins[i].active == 0 && chanceTime_FlyCoins[i].done == 1) {
            chanceTime_FlyCoins[i].pos.x = MgPlayerObjs[chanceTime_TradePlayers[no]]->trans.x;
            chanceTime_FlyCoins[i].pos.y = 180.0f;
            chanceTime_FlyCoins[i].pos.z = MgPlayerObjs[chanceTime_TradePlayers[no]]->trans.z;
            chanceTime_FlyCoins[i].height = 0.0f;
            chanceTime_FlyCoins[i].angle = 0.0f;
            chanceTime_FlyCoins[i].active = 1;
            chanceTime_FlyCoins[i].done = 0;
            return i;
        }
    }
    return -1;
}

/* clears the coins */
void chanceTime_CoinClear(omObjData *obj) {
    s16 i;

    for (i = 0; i < COIN_MAX; i++) {
        chanceTime_FlyCoins[i].model = obj->model[i + 1];
        chanceTime_FlyCoins[i].pos.x = -500.0f;
        chanceTime_FlyCoins[i].pos.y = 0.0f;
        chanceTime_FlyCoins[i].pos.z = 0.0f;
        chanceTime_FlyCoins[i].height = 0.0f;
        chanceTime_FlyCoins[i].angle = 0.0f;
        chanceTime_FlyCoins[i].active = 0;
        chanceTime_FlyCoins[i].done = 1;
    }
}

/* coins fly from one player to the other; returns 1 at the end */
s32 chanceTime_CoinGiveMain(omObjData *obj, s8 from, s16 num) {
    s32 result = 0;
    s16 i;
    u8 player;

    if (chanceTime_IsCoinGiveOn == 0) {
        chanceTime_CoinClear(obj);
        chanceTime_CoinGiveNum = num;
        chanceTime_CoinStartCount = 0;
        chanceTime_CoinDoneCount = 0;
        chanceTime_CoinRate = 0.0f;
        chanceTime_CoinGiver = from;
        chanceTime_IsCoinPause = 0;
        if (from == 0) {
            player = chanceTime_LeftPlayer;
        } else {
            player = chanceTime_RightPlayer;
        }
        if (chanceTime_CoinGiveNum >= 30) {
            omVibrate(player, 20, 0, 20);
        } else if (chanceTime_CoinGiveNum >= 20) {
            omVibrate(player, 2, 2, 20);
        } else if (chanceTime_CoinGiveNum >= 10) {
            omVibrate(player, 10, 0, 10);
        } else {
            omVibrate(player, 2, 3, 10);
        }
        chanceTime_IsCoinGiveOn = 1;
        return result;
    }
    if (chanceTime_IsCoinPause == 0 && chanceTime_CoinStartCount < (s32)chanceTime_CoinRate) {
        chanceTime_CoinAdd(chanceTime_CoinGiver);
        chanceTime_CoinStartCount++;
        if (chanceTime_CoinStartCount >= chanceTime_CoinGiveNum) {
            chanceTime_IsCoinPause = 1;
        }
    }
    for (i = 0; i < COIN_MAX; i++) {
        if (chanceTime_FlyCoins[i].done == 0 && chanceTime_FlyCoins[i].active == 1) {
            Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, 0);
            if (chanceTime_CoinGiver == 0) {
                chanceTime_FlyCoins[i].pos.x += 13.0f;
                if (chanceTime_FlyCoins[i].pos.x > MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.x) {
                    chanceTime_FlyCoins[i].done = 1;
                    chanceTime_FlyCoins[i].active = 0;
                    MBCoinTakeCreateSound(chanceTime_LeftPlayer, -1, 0);
                    MBCoinTakeCreate(chanceTime_RightPlayer, 1);
                    Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    chanceTime_CoinDoneCount++;
                }
            } else {
                chanceTime_FlyCoins[i].pos.x -= 13.0f;
                if (chanceTime_FlyCoins[i].pos.x < MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.x) {
                    chanceTime_FlyCoins[i].done = 1;
                    chanceTime_FlyCoins[i].active = 0;
                    MBCoinTakeCreate(chanceTime_LeftPlayer, 1);
                    MBCoinTakeCreateSound(chanceTime_RightPlayer, -1, 0);
                    Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    chanceTime_CoinDoneCount++;
                }
            }
            chanceTime_FlyCoins[i].height = sindf(chanceTime_FlyCoins[i].angle) * 100.0f * 0.9;
            chanceTime_FlyCoins[i].angle += 13.0;
            Hu3DModelRotSet(chanceTime_FlyCoins[i].model, 0.0f, chanceTime_CoinGiveRot, 0.0f);
            Hu3DModelPosSet(chanceTime_FlyCoins[i].model, chanceTime_FlyCoins[i].pos.x, chanceTime_FlyCoins[i].pos.y + 10.0f + chanceTime_FlyCoins[i].height, chanceTime_FlyCoins[i].pos.z);
        }
    }
    chanceTime_CoinGiveRot += 50.0f;
    if (chanceTime_CoinGiveRot >= 360.0f) {
        chanceTime_CoinGiveRot -= 360.0f;
    }
    chanceTime_CoinRate += 0.2;
    if ((s32)chanceTime_CoinRate >= chanceTime_CoinGiveNum) {
        chanceTime_CoinRate = chanceTime_CoinGiveNum;
    }
    if (chanceTime_CoinDoneCount >= chanceTime_CoinGiveNum) {
        result = 1;
    }
    return result;
}

/* both players trade all their coins; returns 1 at the end */
s32 chanceTime_CoinSwapMain(omObjData *obj, s16 left, s16 right) {
    s32 result = 0;
    s16 count;
    s16 i;

    if (chanceTime_IsCoinSwapOn == 0) {
        if (left > 10) {
            chanceTime_SwapCoinNums[0] = 10;
        } else {
            chanceTime_SwapCoinNums[0] = left;
        }
        if (right > 10) {
            chanceTime_SwapCoinNums[1] = 10;
        } else {
            chanceTime_SwapCoinNums[1] = right;
        }
        chanceTime_SwapCoinRates[0] = chanceTime_SwapCoinRates[1] = 0.0f;
        for (i = 0; i < chanceTime_SwapCoinNums[0]; i++) {
            chanceTime_FlyCoins[i].model = obj->model[i + 1];
            chanceTime_FlyCoins[i].pos.x = MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.x;
            chanceTime_FlyCoins[i].pos.y = 180.0f;
            chanceTime_FlyCoins[i].pos.z = MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.z;
            chanceTime_FlyCoins[i].height = 0.0f;
            chanceTime_FlyCoins[i].angle = 0.0f;
            chanceTime_FlyCoins[i].active = 1;
            chanceTime_FlyCoins[i].done = 0;
        }
        for (i = chanceTime_SwapCoinNums[0]; i < chanceTime_SwapCoinNums[0] + chanceTime_SwapCoinNums[1]; i++) {
            chanceTime_FlyCoins[i].model = obj->model[i + 1];
            chanceTime_FlyCoins[i].pos.x = MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.x;
            chanceTime_FlyCoins[i].pos.y = 180.0f;
            chanceTime_FlyCoins[i].pos.z = MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.z;
            chanceTime_FlyCoins[i].height = 0.0f;
            chanceTime_FlyCoins[i].angle = 0.0f;
            chanceTime_FlyCoins[i].active = 1;
            chanceTime_FlyCoins[i].done = 0;
        }
        chanceTime_SwapCoins[0] = gPlayers[chanceTime_LeftPlayer].coins;
        chanceTime_SwapCoins[1] = gPlayers[chanceTime_RightPlayer].coins;
        if (chanceTime_SwapCoins[0] != chanceTime_SwapCoins[1]) {
            if (chanceTime_SwapCoins[0] > chanceTime_SwapCoins[1]) {
                omVibrate(chanceTime_LeftPlayer, 20, 0, 20);
            } else {
                omVibrate(chanceTime_RightPlayer, 20, 0, 20);
            }
        }
        gPlayers[chanceTime_LeftPlayer].coins = gPlayers[chanceTime_RightPlayer].coins = 0;
        chanceTime_IsCoinSwapOn = 1;
        return result;
    }
    count = 0;
    for (i = 0; i < (s32)chanceTime_SwapCoinRates[0]; i++) {
        if (chanceTime_FlyCoins[i].done == 0) {
            if (chanceTime_FlyCoins[i].active == 1) {
                Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, 0);
                chanceTime_FlyCoins[i].pos.x += 10.0f;
                if (chanceTime_FlyCoins[i].pos.x > MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.x) {
                    if (chanceTime_IsRightCoinsAdded == 0) {
                        if ((s16)(chanceTime_SwapCoins[0] - chanceTime_SwapCoins[1]) >= 0) {
                            MBCoinTakeCreate(chanceTime_RightPlayer, chanceTime_SwapCoins[0]);
                        } else {
                            MBCoinTakeCreateSound(chanceTime_RightPlayer, chanceTime_SwapCoins[0], 0);
                        }
                        chanceTime_IsRightCoinsAdded = 1;
                    }
                    chanceTime_FlyCoins[i].done = 1;
                    Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                chanceTime_FlyCoins[i].height = sindf(chanceTime_FlyCoins[i].angle) * 90.0;
                chanceTime_FlyCoins[i].angle += 10.0;
                Hu3DModelRotSet(chanceTime_FlyCoins[i].model, 0.0f, chanceTime_CoinSwapRot, 0.0f);
                Hu3DModelPosSet(chanceTime_FlyCoins[i].model, chanceTime_FlyCoins[i].pos.x, chanceTime_FlyCoins[i].pos.y + 10.0f + chanceTime_FlyCoins[i].height, chanceTime_FlyCoins[i].pos.z);
            }
        } else {
            count++;
        }
    }
    for (i = chanceTime_SwapCoinNums[0]; i < (s32)chanceTime_SwapCoinRates[1] + chanceTime_SwapCoinNums[0]; i++) {
        if (chanceTime_FlyCoins[i].done == 0) {
            if (chanceTime_FlyCoins[i].active == 1) {
                Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, 0);
                chanceTime_FlyCoins[i].pos.x -= 10.0f;
                if (chanceTime_FlyCoins[i].pos.x < MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.x) {
                    if (chanceTime_IsLeftCoinsAdded == 0) {
                        if ((s16)(chanceTime_SwapCoins[1] - chanceTime_SwapCoins[0]) > 0) {
                            MBCoinTakeCreate(chanceTime_LeftPlayer, chanceTime_SwapCoins[1]);
                        } else {
                            MBCoinTakeCreateSound(chanceTime_LeftPlayer, chanceTime_SwapCoins[1], 0);
                        }
                        chanceTime_IsLeftCoinsAdded = 1;
                    }
                    chanceTime_FlyCoins[i].done = 1;
                    Hu3DModelAttrChange(chanceTime_FlyCoins[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                chanceTime_FlyCoins[i].height = sindf(chanceTime_FlyCoins[i].angle) * 45.0;
                chanceTime_FlyCoins[i].angle += 10.0;
                Hu3DModelRotSet(chanceTime_FlyCoins[i].model, 0.0f, chanceTime_CoinSwapRot, 0.0f);
                Hu3DModelPosSet(chanceTime_FlyCoins[i].model, chanceTime_FlyCoins[i].pos.x, chanceTime_FlyCoins[i].pos.y + 10.0f + chanceTime_FlyCoins[i].height, chanceTime_FlyCoins[i].pos.z);
            }
        } else {
            count++;
        }
    }
    chanceTime_CoinSwapRot += 50.0f;
    if (chanceTime_CoinSwapRot >= 360.0f) {
        chanceTime_CoinSwapRot -= 360.0f;
    }
    chanceTime_SwapCoinRates[0] += 0.8 / (11 - chanceTime_SwapCoinNums[0]);
    if ((s32)chanceTime_SwapCoinRates[0] >= chanceTime_SwapCoinNums[0]) {
        chanceTime_SwapCoinRates[0] = chanceTime_SwapCoinNums[0];
    }
    chanceTime_SwapCoinRates[1] += 0.8 / (11 - chanceTime_SwapCoinNums[1]);
    if ((s32)chanceTime_SwapCoinRates[1] >= chanceTime_SwapCoinNums[1]) {
        chanceTime_SwapCoinRates[1] = chanceTime_SwapCoinNums[1];
    }
    if (count >= chanceTime_SwapCoinNums[0] + chanceTime_SwapCoinNums[1]) {
        result = 1;
    }
    return result;
}

/* runs the trade that the wheels decided; returns 1 at the end */
s8 chanceTime_TradeMain(omObjData *obj) {
    s16 coins[2];
    s16 stars[2];
    s8 result = 1;

    chanceTime_IsCoinSwapDone = 0;
    coins[0] = coins[1] = stars[0] = stars[1] = 0;
    switch (chanceTime_TradeKind) {
        case TRADE_LEFT_STAR:
            result = chanceTime_StarGiveStart(chanceTime_RightPlayer, chanceTime_LeftPlayer);
            break;
        case TRADE_RIGHT_STAR:
            result = chanceTime_StarGiveStart(chanceTime_LeftPlayer, chanceTime_RightPlayer);
            break;
        case TRADE_LEFT_3_COINS:
        case TRADE_LEFT_20_COINS:
        case TRADE_LEFT_30_COINS:
        case TRADE_LEFT_10_COINS:
        case TRADE_LEFT_40_COINS:
            chanceTime_IsGiveDone = 1;
            result = chanceTime_CoinGiveMain(obj, 0, chanceTime_CoinChanges[1]);
            break;
        case TRADE_RIGHT_3_COINS:
        case TRADE_RIGHT_20_COINS:
        case TRADE_RIGHT_30_COINS:
            chanceTime_IsGiveDone = 1;
            result = chanceTime_CoinGiveMain(obj, 1, chanceTime_CoinChanges[0]);
            break;
        case TRADE_ALL_COINS:
            chanceTime_IsGiveDone = 1;
            coins[0] = gPlayers[chanceTime_LeftPlayer].coins;
            coins[1] = gPlayers[chanceTime_RightPlayer].coins;
            result = chanceTime_CoinSwapMain(obj, coins[0], coins[1]);
            break;
        case TRADE_ALL:
            coins[0] = gPlayers[chanceTime_LeftPlayer].coins;
            coins[1] = gPlayers[chanceTime_RightPlayer].coins;
            chanceTime_IsCoinSwapDone = chanceTime_CoinSwapMain(obj, coins[0], coins[1]);
            /* fallthrough */
        case TRADE_ALL_STARS:
            stars[0] = gPlayers[chanceTime_LeftPlayer].stars;
            stars[1] = gPlayers[chanceTime_RightPlayer].stars;
            result = chanceTime_StarSwapStart(stars[0], stars[1]);
            break;
    }
    return result;
}

/* loads the coins, the stars and the rings */
void chanceTime_TradeInit(omObjData *obj) {
    s16 coinModel = 0;
    s16 starModel = 0;
    s16 ringModel = 0;
    s16 model;
    s8 loaded;
    s16 i;

    for (i = 0; i < COIN_MAX; i++) {
        // There are only STAR_MAX stars: the original also writes behind their list, into the coins.
        chanceTime_FlyCoins[i].model = chanceTime_FlyStars[i].model = -1;
        chanceTime_FlyCoins[i].pos.x = chanceTime_FlyStars[i].pos.x = 0.0f;
        chanceTime_FlyCoins[i].pos.y = chanceTime_FlyStars[i].pos.y = 0.0f;
        chanceTime_FlyCoins[i].pos.z = chanceTime_FlyStars[i].pos.z = 0.0f;
        chanceTime_FlyCoins[i].height = chanceTime_FlyStars[i].height = 0.0f;
        chanceTime_FlyCoins[i].angle = chanceTime_FlyStars[i].angle = 0.0f;
        chanceTime_FlyCoins[i].active = chanceTime_FlyStars[i].active = 0;
        chanceTime_FlyCoins[i].done = chanceTime_FlyStars[i].done = 0;
    }
    obj->model[0] = -1;
    loaded = 0;
    for (i = 1; i < COIN_MAX + 1; i++) {
        if (loaded == 0) {
            model = ModelRead3(0x330000, 0x6B9);
            coinModel = model;
            loaded = 1;
        } else {
            model = Hu3DModelLink(coinModel);
        }
        obj->model[i] = model;
        Hu3DModelScaleSet(obj->model[i], 0.135f, 0.135f, 0.135f);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    loaded = 0;
    for (i = COIN_MAX + 1; i < COIN_MAX + 1 + STAR_MAX; i++) {
        if (loaded == 0) {
            loaded = 1;
            obj->model[i] = starModel = MBStarModelCreate();
        } else {
            obj->model[i] = Hu3DModelLink(starModel);
        }
        Hu3DModelScaleSet(obj->model[i], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    loaded = 0;
    for (i = 31; i < 33; i++) {
        if (loaded == 0) {
            obj->model[i] = ringModel = ModelRead3(0xA00E3, 0x6BD);
            loaded = 1;
        } else {
            obj->model[i] = Hu3DModelLink(ringModel);
        }
    }
    obj->func = chanceTime_TradeObjMain;
}

/* the trade, then the motions and voices of the two players */
void chanceTime_TradeObjMain(omObjData *obj) {
    omObjData *leftObj;
    omObjData *rightObj;
    MgPlayerData *left;
    MgPlayerData *right;
    s16 diff;

    if (chanceTime_IsTradeOn == 0) {
        return;
    }
    leftObj = MgPlayerObjs[chanceTime_TradePlayers[0]];
    rightObj = MgPlayerObjs[chanceTime_TradePlayers[1]];
    left = leftObj->data;
    right = rightObj->data;
    switch (chanceTime_TradeStep) {
        case 0:
            switch (chanceTime_TradeKind) {
                case TRADE_LEFT_STAR:
                    if (gPlayers[chanceTime_LeftPlayer].stars == 0) {
                        chanceTime_NothingMessStart(1, 0);
                    }
                    break;
                case TRADE_RIGHT_STAR:
                    if (gPlayers[chanceTime_RightPlayer].stars == 0) {
                        chanceTime_NothingMessStart(1, 1);
                    }
                    break;
                case TRADE_LEFT_3_COINS:
                case TRADE_LEFT_20_COINS:
                case TRADE_LEFT_30_COINS:
                case TRADE_LEFT_10_COINS:
                case TRADE_LEFT_40_COINS:
                    if (gPlayers[chanceTime_LeftPlayer].coins == 0) {
                        chanceTime_NothingMessStart(0, 0);
                    }
                    break;
                case TRADE_RIGHT_3_COINS:
                case TRADE_RIGHT_20_COINS:
                case TRADE_RIGHT_30_COINS:
                    if (gPlayers[chanceTime_RightPlayer].coins == 0) {
                        chanceTime_NothingMessStart(0, 1);
                    }
                    break;
                case TRADE_ALL_COINS:
                    if (gPlayers[chanceTime_LeftPlayer].coins == 0 && gPlayers[chanceTime_RightPlayer].coins == 0) {
                        chanceTime_NothingMessStart(0, 0);
                    }
                    break;
                case TRADE_ALL_STARS:
                    if (gPlayers[chanceTime_LeftPlayer].stars == 0 && gPlayers[chanceTime_RightPlayer].stars == 0) {
                        chanceTime_NothingMessStart(1, 0);
                    }
                    break;
                case TRADE_ALL:
                    if (gPlayers[chanceTime_LeftPlayer].stars == 0 && gPlayers[chanceTime_RightPlayer].stars == 0 && gPlayers[chanceTime_LeftPlayer].coins == 0 && gPlayers[chanceTime_RightPlayer].coins == 0) {
                        chanceTime_NothingMessStart(2, 0);
                    }
                    break;
            }
            chanceTime_TradeStep++;
            break;
        case 1:
            if (chanceTime_TradeMain(obj) == 1) {
                chanceTime_TradeStep++;
            }
            break;
        case 2:
            chanceTime_TradeStep++;
            break;
        case 3:
            if (chanceTime_TradeWait++ > 30) {
                chanceTime_TradeWait = 0;
                chanceTime_TradeStep++;
            }
            break;
        case 4:
            left->angle = right->angle = 0.0f;
            leftObj->rot.y = rightObj->rot.y = 0.0f;
            left->speed = right->speed = 0.0f;
            switch (chanceTime_TradeKind) {
                case TRADE_LEFT_STAR:
                    MgPlayerMotionSet(leftObj, 42);
                    MgPlayerMotionSet(rightObj, 40);
                    if (chanceTime_IsTradeMusicOn == 0) {
                        PlayMusic(0x5C);
                        chanceTime_IsTradeMusicOn = 1;
                    }
                    PLAY_VOICE(left, 0x55, 0xFC, 44);
                    PLAY_VOICE(right, 0x4E, 0xF5, 84);
                    break;
                case TRADE_RIGHT_STAR:
                    MgPlayerMotionSet(leftObj, 40);
                    MgPlayerMotionSet(rightObj, 42);
                    if (chanceTime_IsTradeMusicOn == 0) {
                        PlayMusic(0x5C);
                        chanceTime_IsTradeMusicOn = 1;
                    }
                    PLAY_VOICE(left, 0x4E, 0xF5, 44);
                    PLAY_VOICE(right, 0x55, 0xFC, 84);
                    break;
                case TRADE_LEFT_3_COINS:
                    MgPlayerMotionSet(leftObj, 41);
                    MgPlayerMotionSet(rightObj, 41);
                    PLAY_VOICE(left, 0x58, 0xFC, 44);
                    PLAY_VOICE(right, 0x58, 0xFC, 84);
                    break;
                case TRADE_LEFT_20_COINS:
                    MgPlayerMotionSet(leftObj, 41);
                    MgPlayerMotionSet(rightObj, 38);
                    PLAY_VOICE(left, 0x58, 0xFC, 44);
                    PLAY_VOICE(right, 0x52, 0x103, 84);
                    break;
                case TRADE_LEFT_30_COINS:
                    MgPlayerMotionSet(leftObj, 41);
                    MgPlayerMotionSet(rightObj, 39);
                    PLAY_VOICE(left, 0x58, 0xFC, 44);
                    PLAY_VOICE(right, 0x50, 0x103, 84);
                    break;
                case TRADE_RIGHT_3_COINS:
                    MgPlayerMotionSet(leftObj, 41);
                    MgPlayerMotionSet(rightObj, 41);
                    PLAY_VOICE(left, 0x58, 0xFC, 44);
                    PLAY_VOICE(right, 0x58, 0xFC, 84);
                    break;
                case TRADE_RIGHT_20_COINS:
                    MgPlayerMotionSet(leftObj, 38);
                    MgPlayerMotionSet(rightObj, 41);
                    PLAY_VOICE(left, 0x52, 0x103, 44);
                    PLAY_VOICE(right, 0x58, 0xFC, 84);
                    break;
                case TRADE_RIGHT_30_COINS:
                    MgPlayerMotionSet(leftObj, 39);
                    MgPlayerMotionSet(rightObj, 41);
                    PLAY_VOICE(left, 0x50, 0x103, 44);
                    PLAY_VOICE(right, 0x58, 0xFC, 84);
                    break;
                case TRADE_ALL_COINS:
                    if (gPlayers[chanceTime_LeftPlayer].coins != gPlayers[chanceTime_RightPlayer].coins) {
                        diff = gPlayers[chanceTime_LeftPlayer].coins - gPlayers[chanceTime_RightPlayer].coins;
                        if (gPlayers[chanceTime_LeftPlayer].coins > gPlayers[chanceTime_RightPlayer].coins) {
                            MgPlayerMotionSet(rightObj, 41);
                            PLAY_VOICE(right, 0x58, 0xFC, 84);
                            if (abs(diff) < 4) {
                                MgPlayerMotionSet(leftObj, 41);
                                PLAY_VOICE(left, 0x58, 0xFC, 44);
                            } else if (abs(diff) <= 20) {
                                MgPlayerMotionSet(leftObj, 38);
                                PLAY_VOICE(left, 0x52, 0x103, 44);
                            } else {
                                MgPlayerMotionSet(leftObj, 39);
                                PLAY_VOICE(left, 0x50, 0x103, 44);
                            }
                        } else {
                            MgPlayerMotionSet(leftObj, 41);
                            PLAY_VOICE(left, 0x58, 0xFC, 44);
                            if (abs(diff) < 4) {
                                MgPlayerMotionSet(rightObj, 41);
                                PLAY_VOICE(right, 0x58, 0xFC, 84);
                            } else if (abs(diff) <= 20) {
                                MgPlayerMotionSet(rightObj, 38);
                                PLAY_VOICE(right, 0x52, 0x103, 84);
                            } else {
                                MgPlayerMotionSet(rightObj, 39);
                                PLAY_VOICE(right, 0x50, 0x103, 84);
                            }
                        }
                    } else {
                        MgPlayerMotionSet(leftObj, 0);
                        MgPlayerMotionSet(rightObj, 0);
                        chanceTime_IsTradeMotionDone = 1;
                    }
                    break;
                case TRADE_ALL_STARS:
                    if (gPlayers[chanceTime_LeftPlayer].stars != gPlayers[chanceTime_RightPlayer].stars) {
                        if (gPlayers[chanceTime_LeftPlayer].stars > gPlayers[chanceTime_RightPlayer].stars) {
                            MgPlayerMotionSet(leftObj, 40);
                            MgPlayerMotionSet(rightObj, 42);
                            if (chanceTime_IsTradeMusicOn == 0) {
                                PlayMusic(0x5C);
                                chanceTime_IsTradeMusicOn = 1;
                            }
                            PLAY_VOICE(right, 0x55, 0xFC, 84);
                            PLAY_VOICE(left, 0x4E, 0xF5, 44);
                        } else {
                            MgPlayerMotionSet(leftObj, 42);
                            MgPlayerMotionSet(rightObj, 40);
                            if (chanceTime_IsTradeMusicOn == 0) {
                                PlayMusic(0x5C);
                                chanceTime_IsTradeMusicOn = 1;
                            }
                            PLAY_VOICE(left, 0x55, 0xFC, 44);
                            PLAY_VOICE(right, 0x4E, 0xF5, 84);
                        }
                    } else {
                        MgPlayerMotionSet(leftObj, 0);
                        MgPlayerMotionSet(rightObj, 0);
                        chanceTime_IsTradeMotionDone = 1;
                    }
                    break;
                case TRADE_ALL:
                    if (gPlayers[chanceTime_LeftPlayer].stars > gPlayers[chanceTime_RightPlayer].stars) {
                        MgPlayerMotionSet(leftObj, 40);
                        MgPlayerMotionSet(rightObj, 42);
                        if (chanceTime_IsTradeMusicOn == 0) {
                            PlayMusic(0x5C);
                            chanceTime_IsTradeMusicOn = 1;
                        }
                        PLAY_VOICE(left, 0x4E, 0xF5, 44);
                        PLAY_VOICE(right, 0x55, 0xFC, 84);
                    } else if (gPlayers[chanceTime_LeftPlayer].stars < gPlayers[chanceTime_RightPlayer].stars) {
                        MgPlayerMotionSet(leftObj, 42);
                        MgPlayerMotionSet(rightObj, 40);
                        if (chanceTime_IsTradeMusicOn == 0) {
                            PlayMusic(0x5C);
                            chanceTime_IsTradeMusicOn = 1;
                        }
                        PLAY_VOICE(left, 0x55, 0xFC, 44);
                        PLAY_VOICE(right, 0x4E, 0xF5, 84);
                    } else if (gPlayers[chanceTime_LeftPlayer].coins > gPlayers[chanceTime_RightPlayer].coins) {
                        MgPlayerMotionSet(leftObj, 40);
                        MgPlayerMotionSet(rightObj, 42);
                        PLAY_VOICE(left, 0x4E, 0x103, 44);
                        PLAY_VOICE(right, 0x55, 0xFC, 84);
                    } else if (gPlayers[chanceTime_LeftPlayer].coins < gPlayers[chanceTime_RightPlayer].coins) {
                        MgPlayerMotionSet(leftObj, 42);
                        MgPlayerMotionSet(rightObj, 40);
                        PLAY_VOICE(left, 0x55, 0xFC, 44);
                        PLAY_VOICE(right, 0x4E, 0x103, 84);
                    } else {
                        MgPlayerMotionSet(leftObj, 0);
                        MgPlayerMotionSet(rightObj, 0);
                        chanceTime_IsTradeMotionDone = 1;
                    }
                    break;
            }
            if (chanceTime_IsGiveDone == 1) {
                if (chanceTime_IsTradeMotionDone == 1) {
                    if (chanceTime_TradeMotionTime >= 30) {
                        chanceTime_TradeMotionTime = 0;
                        chanceTime_TradeStep++;
                    }
                    chanceTime_TradeMotionTime++;
                } else if (chanceTime_TradeMotionTime >= Hu3DModelMotionMaxTimeGet(leftObj->model[0]) && chanceTime_TradeMotionTime >= Hu3DModelMotionMaxTimeGet(rightObj->model[0])) {
                    chanceTime_TradeMotionTime = 0;
                    chanceTime_TradeStep++;
                } else {
                    chanceTime_TradeMotionTime++;
                }
            }
            chanceTime_TradeWait++;
            break;
        case 5:
            chanceTime_IsTradeOn = 0;
            chanceTime_IsTradeDone = 1;
            chanceTime_TradeStep++;
            break;
    }
}

/* starts the message that there is nothing to trade */
void chanceTime_NothingMessStart(s8 kind, s8 reverse) {
    MgPlayerData *left = MgPlayerObjs[chanceTime_TradePlayers[0]]->data;
    MgPlayerData *right = MgPlayerObjs[chanceTime_TradePlayers[1]]->data;

    MgPlayerObjs[chanceTime_TradePlayers[0]]->rot.y = 0.0f;
    MgPlayerObjs[chanceTime_TradePlayers[1]]->rot.y = 0.0f;
    left->angle = 0.0f;
    right->angle = 0.0f;
    chanceTime_IsTradeOn = 0;
    chanceTime_NothingKind = kind;
    chanceTime_IsNothingReverse = reverse;
    MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradePlayers[0]], 0);
    MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradePlayers[1]], 0);
    omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
}

/* starts to give a star; returns 1 at the end */
s8 chanceTime_StarGiveStart(s8 to, s8 from) {
    if (chanceTime_IsStarGiveOn == 0) {
        chanceTime_StarTaker = to;
        chanceTime_StarGiver = from;
        chanceTime_IsGiveDone = 0;
        omAddPrcObj(chanceTime_StarGiveProc, 0x300, 0x800, 0);
        chanceTime_IsStarGiveOn = 1;
    }
    return chanceTime_IsStarGiven;
}

/* a star is taken from one player to the other */
void chanceTime_StarGiveProc(void) {
    s8 no[2];
    Vec mid;
    s32 i;
    f32 angle;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (chanceTime_StarTaker == chanceTime_OtherPlayers[i]) {
            break;
        }
    }
    no[0] = i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (chanceTime_StarGiver == chanceTime_OtherPlayers[i]) {
            break;
        }
    }
    no[1] = i;
    chanceTime_StarFrom.x = MgPlayerObjs[no[1]]->trans.x;
    chanceTime_StarFrom.y = MgPlayerObjs[no[1]]->trans.y;
    chanceTime_StarFrom.z = MgPlayerObjs[no[1]]->trans.z;
    chanceTime_StarTo.x = MgPlayerObjs[no[0]]->trans.x;
    chanceTime_StarTo.y = MgPlayerObjs[no[0]]->trans.y;
    chanceTime_StarTo.z = MgPlayerObjs[no[0]]->trans.z;
    chanceTime_StarPathUp[0].x = chanceTime_StarFrom.x;
    chanceTime_StarPathUp[0].y = chanceTime_StarFrom.y;
    chanceTime_StarPathUp[0].z = chanceTime_StarFrom.z;
    chanceTime_StarPathDown[0].x = chanceTime_StarTo.x;
    chanceTime_StarPathDown[0].y = chanceTime_StarTo.y;
    chanceTime_StarPathDown[0].z = chanceTime_StarTo.z;
    mid.x = (Hu3DCameraCur->pos.x + chanceTime_StarTo.x) / 2.0f;
    mid.y = (Hu3DCameraCur->pos.y + chanceTime_StarTo.y) / 2.0f;
    mid.z = (Hu3DCameraCur->pos.z + chanceTime_StarTo.z) / 2.0f;
    MBVecDirGet(&chanceTime_StarPathUp[0], &mid, &chanceTime_StarPathUp[1]);
    MBVecDirGet(&chanceTime_StarPathDown[0], &chanceTime_StarPathUp[0], &chanceTime_StarPathDown[1]);
    omVibrate(chanceTime_StarGiver, 20, 0, 20);
    MBMusicPauseFadeDown();
    HuAudFXPlay(0x34C);
    MBModelInit();
    chanceTime_StarModelObj = MBModelCreate(25, NULL);
    HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x, chanceTime_StarFrom.y + 200.0f, chanceTime_StarFrom.z);
    HuVecCopyXYZ(&chanceTime_StarModelObj->scale, 0.5f, 0.5f, 0.5f);
    chanceTime_StarObj = MBTrailCreate(chanceTime_StarModelObj, 0);
    for (i = 0; i < 181; i += 5) {
        angle = i;
        HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x + (chanceTime_StarTo.x - chanceTime_StarFrom.x) * angle / 180.0f, chanceTime_StarFrom.y + 200.0f + sindf(angle) * 100.0f, chanceTime_StarFrom.z + (chanceTime_StarTo.z - chanceTime_StarFrom.z) * angle / 180.0);
        angle = i * 10;
        chanceTime_StarModelObj->rot.x = sindf(angle);
        chanceTime_StarModelObj->rot.z = cosdf(angle);
        HuPrcVSleep();
    }
    omVibrate(chanceTime_StarTaker, 20, 0, 20);
    MBCoinTakeStop(chanceTime_StarTaker, 1);
    MBModelKill(chanceTime_StarModelObj);
    chanceTime_StarModelObj = NULL;
    MBTrailStop(chanceTime_StarObj);
    chanceTime_StarObj = NULL;
    MBVecDirGet(&chanceTime_StarPathDown[0], &Hu3DCameraCur->pos, &chanceTime_StarPathDown[1]);
    chanceTime_IsStarGiven = 1;
    gPlayers[chanceTime_StarTaker].stars++;
    gPlayers[chanceTime_StarGiver].stars--;
    chanceTime_IsGiveDone = 1;
    HuPrcSleep(36);
    while (1) {
        HuPrcVSleep();
    }
}

/* starts to trade all stars; returns 1 at the end */
s8 chanceTime_StarSwapStart(s16 left, s16 right) {
    if (chanceTime_TradeKind == TRADE_ALL && chanceTime_IsCoinSwapDone == 0) {
        return 0;
    }
    if (chanceTime_IsStarSwapOn == 0) {
        chanceTime_SwapStarNums[0] = left;
        if (chanceTime_SwapStarNums[0] > 5) {
            chanceTime_SwapStarNums[0] = 5;
        }
        chanceTime_SwapStarNums[1] = right;
        if (chanceTime_SwapStarNums[1] > 5) {
            chanceTime_SwapStarNums[1] = 5;
        }
        chanceTime_IsGiveDone = 0;
        omAddPrcObj(chanceTime_StarSwapProc, 0x300, 0x800, 0);
        chanceTime_IsStarSwapOn = 1;
    }
    return chanceTime_IsStarGiven;
}

/* both players trade all their stars */
void chanceTime_StarSwapProc(void) {
    s8 no[2];
    s8 player[2];
    Vec mid;
    f32 num[2];
    s16 stars[2];
    s16 step[2];
    FlyItem *items[2];
    FlyItem *item;
    s8 same;
    s16 count;
    s32 i;
    s32 j;
    f32 angle;
    f32 starAngle;
    f32 spin;

    if (chanceTime_TradeKind == TRADE_ALL) {
        HuPrcSleep(30);
        if (gPlayers[chanceTime_LeftPlayer].stars == 0 && gPlayers[chanceTime_RightPlayer].stars == 0) {
            chanceTime_IsGiveDone = 1;
            chanceTime_IsStarGiven = 1;
            return;
        }
    } else {
        HuPrcSleep(20);
    }
    if (gPlayers[chanceTime_LeftPlayer].stars == gPlayers[chanceTime_RightPlayer].stars) {
        same = 1;
        player[0] = chanceTime_LeftPlayer;
        player[1] = chanceTime_RightPlayer;
    } else {
        same = 0;
        if (gPlayers[chanceTime_LeftPlayer].stars < gPlayers[chanceTime_RightPlayer].stars) {
            player[0] = chanceTime_LeftPlayer;
            player[1] = chanceTime_RightPlayer;
        } else {
            player[0] = chanceTime_RightPlayer;
            player[1] = chanceTime_LeftPlayer;
        }
    }
    stars[0] = gPlayers[chanceTime_LeftPlayer].stars;
    stars[1] = gPlayers[chanceTime_RightPlayer].stars;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (player[0] == chanceTime_OtherPlayers[i]) {
            break;
        }
    }
    no[0] = i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (player[1] == chanceTime_OtherPlayers[i]) {
            break;
        }
    }
    no[1] = i;
    chanceTime_StarFrom.x = MgPlayerObjs[no[1]]->trans.x;
    chanceTime_StarFrom.y = MgPlayerObjs[no[1]]->trans.y;
    chanceTime_StarFrom.z = MgPlayerObjs[no[1]]->trans.z;
    chanceTime_StarTo.x = MgPlayerObjs[no[0]]->trans.x;
    chanceTime_StarTo.y = MgPlayerObjs[no[0]]->trans.y;
    chanceTime_StarTo.z = MgPlayerObjs[no[0]]->trans.z;
    chanceTime_StarPathUp[0].x = chanceTime_StarFrom.x;
    chanceTime_StarPathUp[0].y = chanceTime_StarFrom.y;
    chanceTime_StarPathUp[0].z = chanceTime_StarFrom.z;
    chanceTime_StarPathDown[0].x = chanceTime_StarTo.x;
    chanceTime_StarPathDown[0].y = chanceTime_StarTo.y;
    chanceTime_StarPathDown[0].z = chanceTime_StarTo.z;
    mid.x = (Hu3DCameraCur->pos.x + chanceTime_StarTo.x) / 2.0f;
    mid.y = (Hu3DCameraCur->pos.y + chanceTime_StarTo.y) / 2.0f;
    mid.z = (Hu3DCameraCur->pos.z + chanceTime_StarTo.z) / 2.0f;
    MBVecDirGet(&chanceTime_StarPathUp[0], &mid, &chanceTime_StarPathUp[1]);
    MBVecDirGet(&chanceTime_StarPathDown[0], &chanceTime_StarPathUp[0], &chanceTime_StarPathDown[1]);
    for (i = 0; i < chanceTime_SwapStarNums[0]; i++) {
        chanceTime_FlyStars[i].model = chanceTime_TradeObj->model[i + 21];
        chanceTime_FlyStars[i].pos.x = MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.x;
        chanceTime_FlyStars[i].pos.y = MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.y + 140.0f;
        chanceTime_FlyStars[i].pos.z = MgPlayerObjs[chanceTime_TradePlayers[0]]->trans.z;
        chanceTime_FlyStars[i].height = 0.0f;
        chanceTime_FlyStars[i].angle = 0.0f;
        chanceTime_FlyStars[i].active = 1;
        chanceTime_FlyStars[i].done = 0;
    }
    for (i = 0; i < chanceTime_SwapStarNums[1]; i++) {
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].model = chanceTime_TradeObj->model[chanceTime_SwapStarNums[0] + i + 21];
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].pos.x = MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.x;
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].pos.y = MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.y + 140.0f;
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].pos.z = MgPlayerObjs[chanceTime_TradePlayers[1]]->trans.z;
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].height = 0.0f;
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].angle = 0.0f;
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].active = 1;
        chanceTime_FlyStars[chanceTime_SwapStarNums[0] + i].done = 0;
    }
    num[0] = num[1] = 0.0f;
    if (gPlayers[chanceTime_LeftPlayer].stars <= chanceTime_SwapStarNums[0]) {
        step[0] = 1;
    } else {
        step[0] = gPlayers[chanceTime_LeftPlayer].stars / chanceTime_SwapStarNums[0];
    }
    if (gPlayers[chanceTime_RightPlayer].stars <= chanceTime_SwapStarNums[1]) {
        step[1] = 1;
    } else {
        step[1] = gPlayers[chanceTime_RightPlayer].stars / chanceTime_SwapStarNums[1];
    }
    if (same != 1) {
        omVibrate(player[1], 30, 0, 30);
    }
    items[0] = chanceTime_FlyStars;
    items[1] = &chanceTime_FlyStars[chanceTime_SwapStarNums[0]];
    do {
        count = 0;
        for (j = 0; j < 2; j++) {
            item = items[j];
            if (chanceTime_SwapStarNums[j] > 0) {
                for (i = 0; i < (s32)num[j]; i++) {
                    if (item[i].done == 0) {
                        if (item[i].active == 1) {
                            Hu3DModelAttrChange(item[i].model, HU3D_ATTR_DISPOFF, 0);
                            item[i].pos.y += 10.0f;
                            if (item[i].pos.y >= MgPlayerObjs[no[j]]->trans.y + 200.0f) {
                                item[i].done = 1;
                            }
                            Hu3DModelPosSet(item[i].model, item[i].pos.x, item[i].pos.y, item[i].pos.z);
                            Hu3DModelRotSet(item[i].model, 90.0f, 0.0f, 0.0f);
                        }
                    } else {
                        count++;
                    }
                }
            }
            gPlayers[chanceTime_LeftPlayer].stars -= step[0];
            gPlayers[chanceTime_RightPlayer].stars -= step[1];
            if (gPlayers[chanceTime_LeftPlayer].stars < 0) {
                gPlayers[chanceTime_LeftPlayer].stars = 0;
            }
            if (gPlayers[chanceTime_RightPlayer].stars < 0) {
                gPlayers[chanceTime_RightPlayer].stars = 0;
            }
            num[j] += 0.4;
            if ((s32)num[j] > chanceTime_SwapStarNums[j]) {
                num[j] = chanceTime_SwapStarNums[j];
            }
        }
        HuPrcVSleep();
    } while (count < chanceTime_SwapStarNums[0] + chanceTime_SwapStarNums[1]);
    gPlayers[chanceTime_LeftPlayer].stars = gPlayers[chanceTime_RightPlayer].stars = 0;
    HuPrcSleep(10);
    if (same == 0) {
        MBMusicPauseFadeDown();
        HuAudFXPlay(0x34C);
        MBModelInit();
        chanceTime_StarModelObj = MBModelCreate(25, NULL);
        HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x, chanceTime_StarFrom.y + 200.0f, chanceTime_StarFrom.z);
        HuVecCopyXYZ(&chanceTime_StarModelObj->scale, 0.5f, 0.5f, 0.5f);
        chanceTime_StarObj = MBTrailCreate(chanceTime_StarModelObj, 0);
        for (i = 0; i < chanceTime_SwapStarNums[0] + chanceTime_SwapStarNums[1]; i++) {
            Hu3DModelAttrChange(chanceTime_FlyStars[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (chanceTime_SwapStarNums[0] != 0 && chanceTime_SwapStarNums[1] != 0) {
            Hu3DModelAttrChange(chanceTime_FlyStars[0].model, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelRotSet(chanceTime_FlyStars[0].model, 90.0f, 0.0f, 0.0f);
        }
        spin = 0.0f;
        for (i = 0; i < 181; i += 5) {
            angle = i;
            HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x + (chanceTime_StarTo.x - chanceTime_StarFrom.x) * angle / 180.0f, chanceTime_StarFrom.y + 200.0f + sindf(angle) * 100.0f, chanceTime_StarFrom.z + (chanceTime_StarTo.z - chanceTime_StarFrom.z) * angle / 180.0);
            starAngle = i * 10;
            chanceTime_StarModelObj->rot.x = sindf(starAngle);
            chanceTime_StarModelObj->rot.z = cosdf(starAngle);
            Hu3DModelPosSet(chanceTime_FlyStars[0].model, chanceTime_StarTo.x + (chanceTime_StarFrom.x - chanceTime_StarTo.x) * angle / 180.0f, chanceTime_StarTo.y + 200.0f + sindf(angle) * 50.0f, chanceTime_StarTo.z + (chanceTime_StarFrom.z - chanceTime_StarTo.z) * angle / 180.0);
            spin += 20.0f;
            Hu3DModelRotSet(chanceTime_FlyStars[0].model, 90.0f, spin, 0.0f);
            HuPrcVSleep();
        }
        MBModelKill(chanceTime_StarModelObj);
        chanceTime_StarModelObj = NULL;
        MBTrailStop(chanceTime_StarObj);
        chanceTime_StarObj = NULL;
        if (chanceTime_SwapStarNums[0] != 0 && chanceTime_SwapStarNums[1] != 0) {
            Hu3DModelAttrChange(chanceTime_FlyStars[0].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        MBCoinTakeStop(player[0], 1);
        MBVecDirGet(&chanceTime_StarPathDown[0], &Hu3DCameraCur->pos, &chanceTime_StarPathDown[1]);
    } else {
        if (stars[0] > 0 || stars[1] > 0) {
            HuAudFXPlay(0x34C);
        }
        MBModelInit();
        chanceTime_StarModelObj = MBModelCreate(25, NULL);
        HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x, chanceTime_StarFrom.y + 200.0f, chanceTime_StarFrom.z);
        HuVecCopyXYZ(&chanceTime_StarModelObj->scale, 0.5f, 0.5f, 0.5f);
        chanceTime_StarObj = MBTrailCreate(chanceTime_StarModelObj, 0);
        for (i = 0; i < chanceTime_SwapStarNums[0] + chanceTime_SwapStarNums[1]; i++) {
            Hu3DModelAttrChange(chanceTime_FlyStars[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrChange(chanceTime_FlyStars[0].model, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelRotSet(chanceTime_FlyStars[0].model, 90.0f, 0.0f, 0.0f);
        spin = 0.0f;
        for (i = 0; i < 181; i += 5) {
            angle = i;
            HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x + (chanceTime_StarTo.x - chanceTime_StarFrom.x) * angle / 180.0f, chanceTime_StarFrom.y + 200.0f + sindf(angle) * 100.0f, chanceTime_StarFrom.z + (chanceTime_StarTo.z - chanceTime_StarFrom.z) * angle / 180.0);
            starAngle = i * 10;
            chanceTime_StarModelObj->rot.x = sindf(starAngle);
            chanceTime_StarModelObj->rot.z = cosdf(starAngle);
            Hu3DModelPosSet(chanceTime_FlyStars[0].model, chanceTime_StarTo.x + (chanceTime_StarFrom.x - chanceTime_StarTo.x) * angle / 180.0f, chanceTime_StarTo.y + 200.0f + sindf(angle) * 50.0f, chanceTime_StarTo.z + (chanceTime_StarFrom.z - chanceTime_StarTo.z) * angle / 180.0);
            spin += 20.0f;
            Hu3DModelRotSet(chanceTime_FlyStars[0].model, 90.0f, spin, 0.0f);
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(chanceTime_FlyStars[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelRotSet(chanceTime_FlyStars[i].model, 90.0f, 0.0f, 0.0f);
        }
        MBModelKill(chanceTime_StarModelObj);
        chanceTime_StarModelObj = NULL;
        MBTrailStop(chanceTime_StarObj);
        chanceTime_StarObj = NULL;
    }
    chanceTime_IsStarGiven = 1;
    gPlayers[chanceTime_LeftPlayer].stars = stars[1];
    gPlayers[chanceTime_RightPlayer].stars = stars[0];
    chanceTime_IsGiveDone = 1;
    HuPrcSleep(36);
    while (1) {
        HuPrcVSleep();
    }
}

/* sets up Bowser, who holds Bowser's Chance Time */
void chanceTime_KoopaInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0xA0067, 0x6A9);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -69.0f, 100.0f);
    Hu3DModelLightColorSet(obj->model[0], 32, 255, 255);
    obj->model[1] = ModelRead2(0xD, 0x2B9);
    Hu3DModelScaleSet(obj->model[1], 2.6999998f, 1.0f, 2.6999998f);
    MotionRead(obj, 0, 0xA0067);
    MotionRead(obj, 2, 0xA0068);
    MotionRead(obj, 3, 0xA0069);
    MotionRead(obj, 4, 0xA006A);
    MotionRead(obj, 5, 0xA006B);
    MotionRead(obj, 6, 0xA006C);
    MotionRead(obj, 1, 0xA006D);
    MotionRead(obj, 7, 0xA006E);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->trans.x = chanceTime_WalkPos[1].x;
    obj->trans.y = chanceTime_WalkPos[1].y;
    obj->trans.z = chanceTime_WalkPos[1].z;
    obj->rot.y = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->rot.y, obj->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3499999f;
    obj->func = chanceTime_KoopaMain;
}

/* one step of Bowser */
void chanceTime_KoopaMain(omObjData *obj) {
    switch (chanceTime_KoopaState) {
        case 1:
            chanceTime_IntroMain(obj, -1);
            break;
        case 2:
            chanceTime_ResultMain(obj);
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
}

/* shows the message before the start */
void chanceTime_IntroMessProc(void) {
    s16 win;

    chanceTime_IsHandReady = 0;
    win = MBWinBlankCharCreate(100, 140, 17, 4);
    MBWinSpinOpen(win);
    HuWinMesSet(win, 6, -1, -1);
    HuWinMesSpeedSet(win, 0);
    MBWinInputWait(win, chanceTime_OtherPlayers[0]);
    chanceTime_IsHandReady = 1;
    MBWinSpinClose(win);
    while (1) {
        HuPrcVSleep();
    }
}

/* shows the message before the start of Bowser's Chance Time */
void chanceTime_KoopaIntroMessProc(void) {
    s16 win;

    chanceTime_IsHandReady = 0;
    win = MBWinBlankCharCreate(30, 60, 18, 4);
    MBWinSpinOpen(win);
    HuWinMesSet(win, 0, -1, -1);
    HuWinMesSpeedSet(win, 0);
    MBWinInputWait(win, chanceTime_OtherPlayers[0]);
    chanceTime_IsHandReady = 1;
    MBWinSpinClose(win);
    while (1) {
        HuPrcVSleep();
    }
}

/* works out what each player gets and which message tells it */
void chanceTime_TradeInfoGet(s32 num, TradeInfo *info) {
    switch (chanceTime_TradeKind) {
        case TRADE_LEFT_3_COINS:
        case TRADE_LEFT_20_COINS:
        case TRADE_LEFT_30_COINS:
        case TRADE_LEFT_10_COINS:
        case TRADE_LEFT_40_COINS: {
            s16 coins = gPlayers[chanceTime_LeftPlayer].coins;

            if (coins != 0) {
                if (coins < num) {
                    info->coins = coins;
                } else {
                    info->coins = num;
                }
            }
            chanceTime_CoinChanges[0] -= info->coins;
            chanceTime_CoinChanges[1] += info->coins;
            info->reverse = 0;
            if (chanceTime_TradeKind == TRADE_LEFT_3_COINS) {
                info->mess = 7;
            } else {
                info->mess = 9;
            }
            info->unit = 1;
            break;
        }
        case TRADE_RIGHT_3_COINS:
        case TRADE_RIGHT_20_COINS:
        case TRADE_RIGHT_30_COINS: {
            s16 coins = gPlayers[chanceTime_RightPlayer].coins;

            if (coins != 0) {
                if (coins < num) {
                    info->coins = coins;
                } else {
                    info->coins = num;
                }
            }
            chanceTime_CoinChanges[0] += info->coins;
            chanceTime_CoinChanges[1] -= info->coins;
            info->reverse = 1;
            // Never true here: the original forgot TRADE_RIGHT_3_COINS, so it shows the other message.
            if (chanceTime_TradeKind == TRADE_LEFT_3_COINS) {
                info->mess = 7;
            } else {
                info->mess = 9;
            }
            info->unit = 1;
            break;
        }
        case TRADE_LEFT_STAR:
            if (gPlayers[chanceTime_LeftPlayer].stars != 0) {
                chanceTime_StarChanges[0]--;
                chanceTime_StarChanges[1]++;
            }
            info->reverse = 0;
            info->mess = 11;
            info->unit = 0;
            break;
        case TRADE_RIGHT_STAR:
            if (gPlayers[chanceTime_RightPlayer].stars != 0) {
                chanceTime_StarChanges[0]++;
                chanceTime_StarChanges[1]--;
            }
            info->reverse = 1;
            info->mess = 11;
            info->unit = 0;
            break;
        case TRADE_ALL_COINS:
            info->coins = gPlayers[chanceTime_LeftPlayer].coins;
            chanceTime_CoinChanges[0] = gPlayers[chanceTime_RightPlayer].coins - gPlayers[chanceTime_LeftPlayer].coins;
            chanceTime_CoinChanges[1] = info->coins - gPlayers[chanceTime_RightPlayer].coins;
            info->reverse = 0;
            info->mess = 13;
            info->unit = 1;
            break;
        case TRADE_ALL_STARS:
            info->stars = gPlayers[chanceTime_LeftPlayer].stars;
            chanceTime_StarChanges[0] = gPlayers[chanceTime_RightPlayer].stars - gPlayers[chanceTime_LeftPlayer].stars;
            chanceTime_StarChanges[1] = info->stars - gPlayers[chanceTime_RightPlayer].stars;
            info->reverse = 0;
            info->mess = 15;
            info->unit = 0;
            break;
        case TRADE_ALL:
            info->coins = gPlayers[chanceTime_LeftPlayer].coins;
            chanceTime_CoinChanges[0] = gPlayers[chanceTime_RightPlayer].coins - gPlayers[chanceTime_LeftPlayer].coins;
            chanceTime_CoinChanges[1] = info->coins - gPlayers[chanceTime_RightPlayer].coins;
            info->stars = gPlayers[chanceTime_LeftPlayer].stars;
            chanceTime_StarChanges[0] = gPlayers[chanceTime_RightPlayer].stars - gPlayers[chanceTime_LeftPlayer].stars;
            chanceTime_StarChanges[1] = info->stars - gPlayers[chanceTime_RightPlayer].stars;
            info->reverse = 0;
            info->mess = 17;
            info->unit = 2;
            break;
    }
}

/* shows the message that tells the trade */
void chanceTime_ResultMessProc(void) {
    TradeInfo info;
    s16 win;
    s32 giver;
    s32 taker;

    chanceTime_IsHandReady = 0;
    info.coins = info.mess = info.unit = info.reverse = 0;
    win = MBWinBlankCharCreate(100, 140, 17, 4);
    MBWinSpinOpen(win);
    switch (chanceTime_TradeKind) {
        case TRADE_LEFT_3_COINS:
        case TRADE_RIGHT_3_COINS:
            chanceTime_TradeInfoGet(3, &info);
            break;
        case TRADE_LEFT_20_COINS:
        case TRADE_RIGHT_20_COINS:
            chanceTime_TradeInfoGet(20, &info);
            break;
        case TRADE_LEFT_30_COINS:
        case TRADE_RIGHT_30_COINS:
            chanceTime_TradeInfoGet(30, &info);
            break;
        case TRADE_LEFT_STAR:
        case TRADE_RIGHT_STAR:
            chanceTime_TradeInfoGet(1, &info);
            break;
        case TRADE_ALL_COINS:
        case TRADE_ALL_STARS:
        case TRADE_ALL:
            chanceTime_TradeInfoGet(0, &info);
            break;
        case TRADE_LEFT_10_COINS:
            chanceTime_TradeInfoGet(10, &info);
            break;
        case TRADE_LEFT_40_COINS:
            chanceTime_TradeInfoGet(40, &info);
            break;
    }
    if (info.reverse == 0) {
        giver = gPlayers[chanceTime_LeftPlayer].character;
        taker = gPlayers[chanceTime_RightPlayer].character;
    } else {
        taker = gPlayers[chanceTime_LeftPlayer].character;
        giver = gPlayers[chanceTime_RightPlayer].character;
    }
    sprintf(chanceTime_ResultGiverName, chanceTime_CharacterNames[giver]);
    sprintf(chanceTime_ResultTakerName, chanceTime_CharacterNames[taker]);
    HuWinStrConvert(chanceTime_ResultUnit, chanceTime_UnitNames[info.unit]);
    HuWinInsertMesSet(win, (u32)chanceTime_ResultGiverName, 0);
    HuWinInsertMesSet(win, (u32)chanceTime_ResultTakerName, 1);
    switch (chanceTime_TradeKind) {
        case TRADE_LEFT_3_COINS:
        case TRADE_RIGHT_3_COINS:
            sprintf(chanceTime_ResultUnit, "%d", 3);
            break;
        case TRADE_LEFT_20_COINS:
        case TRADE_RIGHT_20_COINS:
            sprintf(chanceTime_ResultUnit, "%d", 20);
            break;
        case TRADE_LEFT_30_COINS:
        case TRADE_RIGHT_30_COINS:
            sprintf(chanceTime_ResultUnit, "%d", 30);
            break;
        case TRADE_LEFT_10_COINS:
            sprintf(chanceTime_ResultUnit, "%d", 10);
            break;
        case TRADE_LEFT_40_COINS:
            sprintf(chanceTime_ResultUnit, "%d", 40);
            break;
    }
    HuWinInsertMesSet(win, (u32)chanceTime_ResultUnit, 2);
    HuWinMesSet(win, info.mess, -1, -1);
    HuWinMesSpeedSet(win, 0);
    MBWinInputWait(win, chanceTime_OtherPlayers[0]);
    chanceTime_IsHandReady = 1;
    MBWinSpinClose(win);
    while (1) {
        HuPrcVSleep();
    }
}

/* works out how many coins the player can pay */
void chanceTime_PriceGet(s32 num, s16 *price, s16 *paid) {
    s16 coins = gPlayers[chanceTime_LeftPlayer].coins;

    if (coins != 0) {
        if (coins < num) {
            *paid = coins;
        } else {
            *paid = num;
        }
    }
    *price = num;
    chanceTime_CoinChanges[0] -= *paid;
}

/* the player pays coins; one without coins gets 10 */
void chanceTime_PayMessProc(void) {
    MgPlayerData *player;
    s16 price;
    s16 paid;
    s16 win;

    price = paid = 0;
    chanceTime_IsHandReady = 0;
    win = MBWinBlankCharCreate(30, 60, 19, 3);
    MBWinSpinOpen(win);
    switch (chanceTime_TradeKind) {
        case TRADE_LEFT_3_COINS:
            chanceTime_PriceGet(3, &price, &paid);
            break;
        case TRADE_LEFT_10_COINS:
            chanceTime_PriceGet(10, &price, &paid);
            break;
        case TRADE_LEFT_20_COINS:
            chanceTime_PriceGet(20, &price, &paid);
            break;
        case TRADE_LEFT_30_COINS:
            chanceTime_PriceGet(30, &price, &paid);
            break;
        case TRADE_LEFT_40_COINS:
            chanceTime_PriceGet(40, &price, &paid);
            break;
    }
    sprintf(chanceTime_PayName, chanceTime_CharacterNames[gPlayers[chanceTime_LeftPlayer].character]);
    HuWinInsertMesSet(win, (u32)chanceTime_PayName, 0);
    sprintf(chanceTime_PayCoins, "%d", paid);
    HuWinInsertMesSet(win, (u32)chanceTime_PayCoins, 1);
    HuWinMesSpeedSet(win, 0);
    if (paid >= price) {
        HuWinMesSet(win, 1, -1, -1);
    } else if (paid == 0) {
        HuWinMesSet(win, 3, -1, -1);
    } else {
        HuWinMesSet(win, 2, -1, -1);
    }
    MBWinInputWait(win, chanceTime_OtherPlayers[0]);
    if (paid == 0) {
        MBCoinTakeCreate(chanceTime_LeftPlayer, 10);
    } else {
        MBCoinTakeCreate(chanceTime_LeftPlayer, -paid);
    }
    if (paid != 0) {
        if (chanceTime_LeftPlayer == chanceTime_OtherPlayers[0]) {
            MgPlayerMotionSet(MgPlayerObjs[0], 42);
            player = MgPlayerObjs[0]->data;
            chanceTime_PayVoiceTime = CharVoiceDecode(CharFileNoTbl[gPlayers[player->playerNo].character].motionDir | 0x55, NULL) / 2;
            HuPrcSleep(chanceTime_PayVoiceTime);
            HuAudFXPanSet(CharFXPlayPlayer(0xFC, player->playerNo), 44);
        }
    } else {
        if (chanceTime_LeftPlayer == chanceTime_OtherPlayers[0]) {
            MgPlayerMotionSet(MgPlayerObjs[0], 38);
            player = MgPlayerObjs[0]->data;
            chanceTime_PayVoiceTime = CharVoiceDecode(CharFileNoTbl[gPlayers[player->playerNo].character].motionDir | 0x52, NULL) / 2;
            HuPrcSleep(chanceTime_PayVoiceTime);
            HuAudFXPanSet(CharFXPlayPlayer(0x103, player->playerNo), 44);
        }
    }
    HuWinMesClear(win);
    if (paid == 0) {
        HuWinMesSet(win, 5, -1, -1);
    } else {
        HuWinMesSet(win, 4, -1, -1);
    }
    MBWinInputWait(win, chanceTime_OtherPlayers[0]);
    chanceTime_IsHandReady = 1;
    MBWinSpinClose(win);
    while (1) {
        HuPrcVSleep();
    }
}

/* updates the matrices of the camera in every frame */
void chanceTime_CameraMain(omObjData *obj) {
    Hu3DCamUpdateMtx(0);
}
