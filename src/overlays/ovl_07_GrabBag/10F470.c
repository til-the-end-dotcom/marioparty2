/*
 * Grab Bag, the players: walking, grabbing (BAG_ROLE_THIEF and BAG_ROLE_VICTIM), stealing, the
 * computer players, the scene in which the mushrooms are counted at the end (BAG_END_...), and the
 * counters on the screen.
 */
#include "common.h"
#include "types.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_07.h"
#include "game/mgobj.h"
#include "libfuncs.h"
#include "game/save.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)

extern s16 grabBag_createNo; // number of the player that is created
extern s32 grabBag_playerOrder[]; // players in the order in which they are created
extern u8 grabBag_startSpots[]; // start places of the players for each plan
extern Vec grabBag_homePos[]; // places of the players at the start and at the end
extern s16 grabBag_scorePos[][2]; // places of the counters on the screen
extern s32 grabBag_scores[]; // mushrooms of each player
extern u8 grabBag_endSteps[]; // step of each player in the scene at the end
extern s8 grabBag_resultStep; // 0 before the end music, 1 it was requested, 2 it plays
extern s32 grabBag_resultTimer; // frames in the scene at the end
extern u16 grabBag_lastButtons[]; // buttons in the last frame
extern s32 grabBag_shownScores[]; // mushrooms that the counter shows
extern f32 grabBag_scoreAngles[]; // angle for the size of a counter that changes
extern f32 grabBag_scoreScales[]; // size of the counters
extern Vec grabBag_homeDist; // way of the player back to the start place
extern s8 grabBag_isResultReady; // the scene at the end has been set up
extern u16 grabBag_pressedButtons[]; // buttons that were pressed in this frame
extern BagItem *grabBag_releasedItem; // mushroom that is stolen
extern f32 grabBag_bagScale; // blend between the full bag (0) and the empty bag (1)
extern s32 grabBag_spotPlan; // number of the plan of start places
extern omObjData *grabBag_scoreObj; // object of the counters
extern s16 grabBag_iconSprites[]; // sprites of the mushrooms beside the numbers
extern s16 grabBag_crossSprites[]; // sprites of the multiplication signs before the numbers
extern s16 grabBag_scoreSprites[][3]; // sprites of the digits: ones, tens, hundreds
extern s16 grabBag_faceSprites[]; // sprites of the faces beside the counters
extern s8 grabBag_isEndScene; // the scene at the end runs
extern f32 grabBag_cameraZoom; // size of the background, falls when the camera moves away
extern s8 grabBag_resultCount; // mushrooms that have been counted out at the end
extern s8 grabBag_isWinnerShown; // the winner is shown
extern s8 grabBag_goldenOwner; // player who has the golden mushroom
extern s32 grabBag_stolenItem; // object number of the mushroom that was stolen
extern s8 grabBag_isCountDone; // all mushrooms have been counted out
extern s32 grabBag_isDraw; // the game ends in a draw
void grabBag_ItemMain(omObjData *obj);

void grabBag_PlayerCreate(void);
void grabBag_PlayerObjInit(omObjData *obj);
void grabBag_PlayerInit(omObjData *obj, u32 dir, s32 file, u16 playerNo, u16 attr);
void grabBag_PlayerMain(omObjData *obj);
void grabBag_DrawCheck(void);
s8 grabBag_RankGet(s8 no);
void grabBag_PlayerResult(omObjData *obj);
void grabBag_PlayerTurn(BagPlayer *player, f32 x, f32 z, f32 step);
void grabBag_CameraUpdate(void);
void grabBag_PlayerGrabCheck(omObjData *obj);
void grabBag_ButtonPressCount(BagPlayer *player, s32 buttons);
f32 grabBag_BackDistGet(omObjData *obj, omObjData *otherObj);
f32 grabBag_ComRichestDirGet(omObjData *obj);
f32 grabBag_ComFleeDirGet(omObjData *obj);
void grabBag_PlayerGrab(omObjData *obj, omObjData *otherObj);
void grabBag_GrabPosSet(omObjData *obj, omObjData *otherObj);
void grabBag_GrabEnd(omObjData *obj, omObjData *otherObj);
s32 grabBag_StealCheck(omObjData *obj, omObjData *otherObj);
s32 grabBag_ItemSteal(omObjData *obj, omObjData *otherObj);
void grabBag_BagScaleSet(omObjData *obj);
void grabBag_PlayerComMain(omObjData *obj);
f32 grabBag_AngleStep(f32 angle, f32 x, f32 z, f32 step);
void grabBag_ScoreInit(omObjData *obj);
void grabBag_ScoreMain(omObjData *obj);
void grabBag_ScoreShow(void);
void grabBag_ScoreHide(void);
void grabBag_ScoreSet(s32 no, s32 count);

// Adds the objects of the players.
void grabBag_PlayerCreate(void) {
    s32 i;

    grabBag_spotPlan = rand8() & 3;
    MgPhysicsInit();
    MgFriction = 0.2f;
    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 11, 50, -1, grabBag_PlayerObjInit);
        omSetStatBit(MgPlayerObjs[i], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
    omAddObj(2, 0, 0, -1, grabBag_ScoreInit);
}

// Sets the start values of a player object.
void grabBag_PlayerObjInit(omObjData *obj) {
    u32 model = CharFileNoTbl[(s8)gPlayers[grabBag_playerOrder[grabBag_createNo]].character].motionDir;
    s32 motion = CharFileNoTbl[(s8)gPlayers[grabBag_playerOrder[grabBag_createNo]].character].model[0];
    s32 spot = grabBag_startSpots[grabBag_spotPlan * BAG_PLAYER_MAX + grabBag_createNo];
    u16 attr;

    obj->trans.x = grabBag_homePos[spot].x;
    obj->trans.y = grabBag_homePos[spot].y;
    obj->trans.z = grabBag_homePos[spot].z;
    MgShadowTypeSet(1);
    grabBag_PlayerInit(obj, model, motion, grabBag_playerOrder[grabBag_createNo], 0x2D9);
    ((BagPlayer *)obj->data)->spot = spot;
    obj->rot.y = atan2df(-obj->trans.x, -obj->trans.z);
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    } else if (obj->rot.y > 360.0f) {
        obj->rot.y -= 360.0f;
    }
    obj->model[3] = ModelRead3(7, 0x2DD);
    obj->model[4] = ModelRead3(8, 0x2DD);
    obj->model[6] = ModelRead3(9, 0x2DD);
    obj->model[5] = ModelRead3(10, 0x2DD);
    obj->model[7] = ModelRead3(12, 0x2DD);
    obj->model[8] = ModelRead3(11, 0x2DD);
    attr = 0x2D9;
    switch (model >> 16) {
        case 2:
            obj->model[9] = ModelRead3(0x170000, attr);
            obj->model[10] = ModelRead3(0x170001, attr | 4);
            break;
        case 3:
            obj->model[9] = ModelRead3(0x170002, attr);
            obj->model[10] = ModelRead3(0x170003, attr | 4);
            break;
        case 7:
            obj->model[9] = ModelRead3(0x170004, attr);
            obj->model[10] = ModelRead3(0x170005, attr | 4);
            break;
        case 4:
            obj->model[9] = ModelRead3(0x170006, attr);
            obj->model[10] = ModelRead3(0x170007, attr | 4);
            break;
        case 5:
            obj->model[9] = ModelRead3(0x170008, attr);
            obj->model[10] = ModelRead3(0x170009, attr | 4);
            break;
        case 6:
            obj->model[9] = ModelRead3(0x17000A, attr);
            obj->model[10] = ModelRead3(0x17000B, attr | 4);
            break;
    }
    Hu3DModelVtxBufferCopy(obj->model[9]);
    Hu3DModelAttrChange(obj->model[9], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    switch (model >> 16) {
        case 2:
            Hu3DModelHookSet(obj->model[9], obj->model[0], "karada_2_1_1_1");
            Hu3DModelHookSet(obj->model[10], obj->model[0], "karada_2_1_1_1");
            break;
        case 3:
            Hu3DModelHookSet(obj->model[9], obj->model[0], "c001_000-karada_1");
            Hu3DModelHookSet(obj->model[10], obj->model[0], "c001_000-karada_1");
            break;
        case 7:
            Hu3DModelHookSet(obj->model[9], obj->model[0], "C002_000b-cone7_1_1_1_1_1");
            Hu3DModelHookSet(obj->model[10], obj->model[0], "C002_000b-cone7_1_1_1_1_1");
            break;
        case 4:
            Hu3DModelHookSet(obj->model[9], obj->model[0], "c003_000-yoshi_body_2_3");
            Hu3DModelHookSet(obj->model[10], obj->model[0], "c003_000-yoshi_body_2_3");
            break;
        case 5:
            Hu3DModelHookSet(obj->model[9], obj->model[0], "Luigi1-karada_2_1_1");
            Hu3DModelHookSet(obj->model[10], obj->model[0], "Luigi1-karada_2_1_1");
            break;
        case 6:
            Hu3DModelHookSet(obj->model[9], obj->model[0], "c005_000-cyl1_1_3");
            Hu3DModelHookSet(obj->model[10], obj->model[0], "c005_000-cyl1_1_3");
            break;
    }
    obj->func = grabBag_PlayerMain;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerMotionRegisterData(obj, MG_MOTION_IDLE, model, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_WALK, model | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RUN, model | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_PUNCH, model | 3, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_JUMP, model | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, MG_MOTION_BRAKE, model | 0xF, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_LAND, model | 0x2E, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIT_FRONT, model | 0x2F, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIT_BACK, model | 0x30, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_TURN, model | 0x31, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HURT_FRONT, model | 0x51, 0, 0);
    MgPlayerMotionRegisterData(obj, 12, model | 0x58, 0, 0);
    MgPlayerMotionRegisterData(obj, 13, model | 0x4E, 1, 120);
    MgPlayerMotionRegisterData(obj, 14, model | 0x55, 1, 120);
    MgPlayerMotionRegisterData(obj, 23, model | 0x38, 1, 0);
    MgPlayerMotionRegisterData(obj, 29, model | 0x24, 1, 0);
    MgPlayerMotionSet(obj, MG_MOTION_IDLE);
    grabBag_createNo++;
}

// Loads the model and motions of a player.
void grabBag_PlayerInit(omObjData *obj, u32 dir, s32 file, u16 playerNo, u16 attr) {
    BagPlayer *player;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(BagPlayer), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(BagPlayer));
    player = obj->data;
    player->base.motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    memset(player->base.motions, 0, obj->mtncnt * sizeof(MgPlayerMotion));
    obj->model[0] = ModelRead3(dir | file, attr);
    obj->model[1] = ModelRead2(13, attr);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        player->base.motions[i].attr = player->base.motions[i].loopStart = 0;
    }
    player->base.padNo = gPlayers[grabBag_playerOrder[grabBag_createNo]].port;
    if (gPlayers[grabBag_playerOrder[grabBag_createNo]].flags & PLAYER_IS_CPU) {
        player->control = -1;
    } else if (!(gPlayers[grabBag_playerOrder[grabBag_createNo]].flags & PLAYER_IS_CPU)) {
        player->control = 1;
    }
    player->base.motionLockF = 0;
    player->base.speedScale = 1.0f;
    player->base.loopCount = 0xFFFF;
    player->base.airSpeedScale = 0.5f;
    player->base.throwScale = 1.0f;
    player->base.tiltY = player->base.tiltX = player->base.tiltZ = 0.0f;
    player->base.playerNo = playerNo;
    player->base.angle = atan2df(-obj->trans.x, -obj->trans.z);
    player->presses = 0;
    player->unk165 = 0;
    player->role = BAG_ROLE_NONE;
    player->partner = -1;
    player->idleTime = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    player->startMushrooms = player->mushrooms = 5;
    if (grabBag_goldenOwner == player->base.playerNo) {
        player->golden = 1;
        player->score = player->startScore = player->mushrooms + 2;
    } else {
        player->golden = 0;
        player->score = player->startScore = player->mushrooms;
    }
    player->startCoins = player->coins = gPlayers[grabBag_playerOrder[grabBag_createNo]].coins;
    if (grabBag_resultCount > player->mushrooms) {
        grabBag_ScoreSet(player->base.playerNo, player->mushrooms);
    } else {
        grabBag_ScoreSet(player->base.playerNo, grabBag_resultCount);
    }
    player->grabTime = 0;
    player->unk166 = 0;
    player->grabbing = 0;
    player->isStealing = 0;
    player->unk160 = 0;
    switch (dir >> 16) {
        case 6:
            player->base.squashScale = 0.7f;
            break;
        case 4:
            player->base.squashScale = 0.9f;
            break;
        case 5:
            player->base.squashScale = 0.8f;
            break;
        default:
            player->base.squashScale = 1.0f;
            break;
    }
    i = (dir >> 16) - 1;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_WALK] = i + 0x33;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_RUN] = i + 0x3A;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_BRAKE] = i + 0x48;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_JUMP] = i + 0x41;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_LAND] = i + 0x4F;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_PUNCH] = i + 0x56;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_AIR_ATTACK] = i + 0x5D;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_BUMP] = 0xA4;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_HIT] = 0xA5;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_STOMP] = 0xA6;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_HIPDROP] = i + 0x64;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_HIPDROP_LAND] = i + 0x6B;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_THROW] = 0xAA;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_FALL] = 0xAC;
}

// Runs the player each frame.
void grabBag_PlayerMain(omObjData *obj) {
    BagPlayer *player = obj->data;

    grabBag_BagScaleSet(obj);
    if (IS_PAUSED()) {
        return;
    }
    if (mgPlayStat == MG_PLAY_READY) {
        grabBag_ScoreHide();
        MgPlayerMotionSet(obj, MG_MOTION_IDLE);
        MgPlayerMotionUpdate(obj);
        return;
    }
    if (mgPlayStat == MG_PLAY_END || mgPlayStat == MG_PLAY_LEAVE) {
        if (grabBag_resultCount > player->score - player->golden * 2) {
            if (grabBag_goldenOwner == player->base.playerNo) {
                grabBag_ScoreSet(grabBag_goldenOwner, player->mushrooms + 2);
            } else {
                grabBag_ScoreSet(player->base.playerNo, player->mushrooms);
            }
        } else if (grabBag_goldenOwner == player->base.playerNo && grabBag_resultCount > 0) {
            grabBag_ScoreSet(grabBag_goldenOwner, grabBag_resultCount + 2);
        } else {
            grabBag_ScoreSet(player->base.playerNo, grabBag_resultCount);
        }
        grabBag_ScoreShow();
        if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
            grabBag_PlayerResult(obj);
        }
        MgPlayerMain(obj);
        if (player->base.padNo == 3) {
            grabBag_CameraUpdate();
        }
    } else if (mgPlayStat == MG_PLAY_GAME) {
        obj->rot.y = 0.0f;
        grabBag_PlayerGrabCheck(obj);
        if (player->base.padNo == 3) {
            grabBag_CameraUpdate();
        }
    }
}

// Checks if the game is a draw.
void grabBag_DrawCheck(void) {
    s32 winners = 0;
    s32 i;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        if (gPlayers[i].coins_mg_bonus == 0) {
            winners++;
        }
    }
    if (winners == 1) {
        grabBag_isDraw = 0;
    } else {
        grabBag_isDraw = 1;
    }
}

// Place of a player.
s8 grabBag_RankGet(s8 no) {
    s32 score[BAG_PLAYER_MAX];
    BagPlayer *player;
    s32 i;
    s32 rank;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        player = MgPlayerObjs[i]->data;
        score[i] = player->score;
    }
    if (score[0] == score[1] && score[0] == score[2] && score[0] == score[3]) {
        return 3;
    }
    player = MgPlayerObjs[no]->data;
    for (i = 0, rank = 0; i < BAG_PLAYER_MAX; i++) {
        if (i != no) {
            rank += player->score < score[i];
        }
    }
    return rank;
}

// The players at the end.
void grabBag_PlayerResult(omObjData *obj) {
    BagPlayer *player;
    f32 dist;
    f32 x;
    f32 z;
    s32 i;
    s16 near;
    s32 best;

    near = 0;
    if (grabBag_resultStep == 0) {
        PlayMusic(0x39);
        grabBag_resultStep = 1;
    }
    player = obj->data;
    Hu3DModelAttrChange(MgObjs[grabBag_stolenItem]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(MgObjs[grabBag_stolenItem]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    if (obj->trans.y > 2.0f) {
        obj->trans.y -= 25.0f;
        if (obj->trans.y < 2.0f) {
            obj->trans.y = 2.0f;
        }
        return;
    }
    switch (grabBag_endSteps[player->base.playerNo]) {
        case BAG_END_STOP:
            player->base.speed = 0.0f;
            MgPlayerMotionSet(obj, MG_MOTION_IDLE);
            grabBag_endSteps[player->base.playerNo] = BAG_END_TURN_HOME;
            break;
        case BAG_END_TURN_HOME:
            grabBag_homeDist.x = grabBag_homePos[player->spot].x - obj->trans.x;
            grabBag_homeDist.z = grabBag_homePos[player->spot].z - obj->trans.z;
            dist = kmc_sqrtf(grabBag_homeDist.x * grabBag_homeDist.x + grabBag_homeDist.z * grabBag_homeDist.z);
            if (dist == 0.0f) {
                grabBag_endSteps[player->base.playerNo]++;
            } else {
                grabBag_homeDist.x /= dist;
                grabBag_homeDist.z /= dist;
                grabBag_PlayerTurn(player, grabBag_homeDist.x, grabBag_homeDist.z, 20.0f);
            }
            break;
        case BAG_END_START_WALK:
            MgPlayerMotionSet(obj, MG_MOTION_RUN);
            grabBag_endSteps[player->base.playerNo] = BAG_END_WALK_HOME;
            break;
        case BAG_END_WALK_HOME:
            grabBag_homeDist.x = grabBag_homePos[player->spot].x - obj->trans.x;
            grabBag_homeDist.z = grabBag_homePos[player->spot].z - obj->trans.z;
            dist = kmc_sqrtf(grabBag_homeDist.x * grabBag_homeDist.x + grabBag_homeDist.z * grabBag_homeDist.z);
            if (dist > player->base.speed + 5.0f) {
                grabBag_homeDist.x /= dist;
                grabBag_homeDist.z /= dist;
                x = obj->trans.x + sindf(player->base.angle) * player->base.radius * 2.0f;
                z = obj->trans.z + cosdf(player->base.angle) * player->base.radius * 2.0f;
                for (i = 0; i < BAG_PLAYER_MAX; i++) {
                    if (MgPlayerObjs[i] != obj) {
                        f32 dx = MgPlayerObjs[i]->trans.x - x;
                        f32 dz = MgPlayerObjs[i]->trans.z - z;
                        f32 range = player->base.radius * 2.0f;

                        if (kmc_sqrtf(dx * dx + dz * dz) <= range) {
                            near = 1;
                            break;
                        } else {
                            near = 0;
                        }
                    }
                }
                switch (near) {
                    case 1:
                        player->base.angle += 2.0f;
                        break;
                    default:
                        player->base.angle = grabBag_AngleStep(player->base.angle, grabBag_homeDist.x, grabBag_homeDist.z, 20.0f);
                        break;
                }
                player->base.speed = 5.0f;
                obj->trans.x += sindf(player->base.angle) * player->base.speed;
                obj->trans.z += cosdf(player->base.angle) * player->base.speed;
                HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, player->base.angle, 0.0f);
                MgObjTransSet(obj, obj->trans.x, obj->trans.y, obj->trans.z);
                MgPlayerMotionUpdate(obj);
            } else {
                player->base.speed = 0.0f;
                MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                MgPlayerMotionUpdate(obj);
                grabBag_endSteps[player->base.playerNo] = BAG_END_TURN_CENTER;
            }
            if (grabBag_resultTimer >= 960) {
                player->base.speed = 0.0f;
                MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                MgPlayerMotionUpdate(obj);
                grabBag_endSteps[player->base.playerNo] = BAG_END_TURN_CENTER;
            }
            grabBag_resultTimer++;
            break;
        case BAG_END_TURN_CENTER:
            grabBag_PlayerTurn(player, -obj->trans.x, -obj->trans.z, 20.0f);
            break;
        case BAG_END_WAIT:
            if (grabBag_endSteps[0] == BAG_END_WAIT && grabBag_endSteps[1] == BAG_END_WAIT && grabBag_endSteps[2] == BAG_END_WAIT && grabBag_endSteps[3] == BAG_END_WAIT) {
                grabBag_endSteps[0] = grabBag_endSteps[1] = grabBag_endSteps[2] = grabBag_endSteps[3] = BAG_END_COUNT;
                grabBag_isEndScene = 1;
            }
            break;
        case BAG_END_COUNT:
            if (grabBag_isCountDone != 0) {
                grabBag_endSteps[player->base.playerNo] = BAG_END_WINNER;
            }
            break;
        case BAG_END_WINNER:
            if (_CheckFlag(FLAG_COASTER) == 0) {
                for (i = 0, best = 0; i < BAG_PLAYER_MAX; i++) {
                    BagPlayer *other = MgPlayerObjs[i]->data;

                    if (best < other->score) {
                        best = other->score;
                    }
                }
                if (best == player->score) {
                    MgPlayerMotionSet(obj, 13);
                    CharVoicePlay(CharFileNoTbl[gPlayers[player->base.playerNo].character].motionDir | 0x4E);
                } else {
                    MgPlayerMotionSet(obj, 14);
                }
            }
            grabBag_endSteps[player->base.playerNo] = BAG_END_RESULT;
            break;
        case BAG_END_RESULT:
            if (_CheckFlag(FLAG_COASTER) == 0) {
                MgPlayerMotionUpdate(obj);
            }
            grabBag_isWinnerShown = 1;
            if (grabBag_isResultReady == 0) {
                for (i = 0; i < BAG_PLAYER_MAX; i++) {
                    gPlayers[i].coins_mg_bonus = grabBag_RankGet(i);
                }
                grabBag_DrawCheck();
                if (grabBag_resultStep == 1 && _CheckFlag(FLAG_COASTER) == 0) {
                    switch (grabBag_isDraw) {
                        case 0:
                            PlayMusic(0x51);
                            break;
                        case 1:
                            PlayMusic(0x52);
                            break;
                    }
                    grabBag_resultStep = 2;
                }
                grabBag_isResultReady = 1;
            }
            break;
    }
}

// Turns a player to a direction.
void grabBag_PlayerTurn(BagPlayer *player, f32 x, f32 z, f32 step) {
    f32 angle = atan2df(x, z);
    f32 diff = player->base.angle - angle;

    if (diff > 360.0f) {
        diff -= 360.0f;
    } else if (diff < 0.0f) {
        diff += 360.0f;
    }
    if ((diff > 0.0f ? diff : 0.0f - diff) > step + 10.0f) {
        if (diff > 180.0f) {
            player->base.angle += step;
        } else {
            player->base.angle -= step;
        }
    } else {
        player->base.angle = angle;
        grabBag_endSteps[player->base.playerNo]++;
    }
}

// Keeps all players in view.
void grabBag_CameraUpdate(void) {
    HuCamera *camera = &gCameraList[0];
    Vec pos;
    Vec2f screen;
    f32 center[2];
    f32 min[2];
    f32 max[2];
    f32 dir[2];
    f32 dist;
    f32 low;
    f32 high;

    s32 i;
    s32 zoom;

    if (mgPlayStat == MG_PLAY_END || mgPlayStat == MG_PLAY_LEAVE) {
        grabBag_cameraZoom -= 0.01f;
        if (grabBag_cameraZoom < 1.0f) {
            grabBag_cameraZoom = 1.0f;
        }
        dir[0] = 640.0f - camera->screenPos.x;
        dir[1] = 480.0f - camera->screenPos.y;
        dist = kmc_sqrtf(dir[0] * dir[0] + dir[1] * dir[1]);
        if (dist <= 0.0f) {
            return;
        }
        dir[0] /= dist;
        dir[1] /= dist;
        low = 640.0f - (grabBag_cameraZoom - 1.0f) * 420.0f;
        high = (grabBag_cameraZoom - 1.0f) * 420.0f + 640.0f;
        camera->screenPos.x += dir[0] * 8.0f * (grabBag_cameraZoom - 1.0f);
        if (camera->screenPos.x < low) {
            camera->screenPos.x = low;
        } else if (camera->screenPos.x > high) {
            camera->screenPos.x = high;
        }
        low = 480.0f - (grabBag_cameraZoom - 1.0f) * 480.0f;
        high = (grabBag_cameraZoom - 1.0f) * 480.0f + 480.0f;
        camera->screenPos.y += dir[1] * 8.0f * (grabBag_cameraZoom - 1.0f);
        if (camera->screenPos.y < low) {
            camera->screenPos.y = low;
        } else if (camera->screenPos.y > high) {
            camera->screenPos.y = high;
        }
        return;
    }
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        pos.x = MgPlayerObjs[i]->trans.x;
        pos.y = MgPlayerObjs[i]->trans.y;
        pos.z = MgPlayerObjs[i]->trans.z;
        Hu3DCam3DToViewport(0, &pos, &screen);
        if (screen.x < grabBag_cameraZoom * 60.0f || screen.x > 320.0f - grabBag_cameraZoom * 60.0f || screen.y < grabBag_cameraZoom * 45.0f || screen.y > 240.0f - grabBag_cameraZoom * 45.0f) {
            zoom = 0;
            break;
        }
        if (screen.x > grabBag_cameraZoom * 64.0f && screen.x < 320.0f - grabBag_cameraZoom * 64.0f && screen.y > grabBag_cameraZoom * 48.0f && screen.y < 240.0f - grabBag_cameraZoom * 48.0f) {
            zoom = 1;
        } else {
            zoom = 2;
            break;
        }
    }
    if (zoom == 1) {
        grabBag_cameraZoom += 0.01f;
        if (grabBag_cameraZoom > 2.5f) {
            grabBag_cameraZoom = 2.5f;
        }
    } else if (zoom == 0) {
        grabBag_cameraZoom -= 0.01f;
        if (grabBag_cameraZoom < 1.0f) {
            grabBag_cameraZoom = 1.0f;
        }
    }
    center[0] = center[1] = 0.0f;
    min[0] = min[1] = 128000.0f;
    max[0] = max[1] = 0.0f;
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        pos.x = MgPlayerObjs[i]->trans.x;
        pos.y = MgPlayerObjs[i]->trans.y;
        pos.z = MgPlayerObjs[i]->trans.z;
        Hu3DCam3DToViewport(0, &pos, &screen);
        if (screen.x < min[0]) {
            min[0] = screen.x;
        }
        if (screen.y < min[1]) {
            min[1] = screen.y;
        }
        if (screen.x > max[0]) {
            max[0] = screen.x;
        }
        if (screen.y > max[1]) {
            max[1] = screen.y;
        }
    }
    center[0] = (min[0] + max[0]) / 2.0f;
    center[1] = (min[1] + max[1]) / 2.0f;
    low = 640.0f - (grabBag_cameraZoom - 1.0f) * 420.0f;
    high = (grabBag_cameraZoom - 1.0f) * 420.0f + 640.0f;
    if (center[0] < 150.0f) {
        camera->screenPos.x += (grabBag_cameraZoom - 1.0f) * 8.0f;
    } else if (center[0] > 170.0f) {
        camera->screenPos.x -= (grabBag_cameraZoom - 1.0f) * 8.0f;
    }
    if (camera->screenPos.x < low) {
        camera->screenPos.x = low;
    } else if (camera->screenPos.x > high) {
        camera->screenPos.x = high;
    }
    low = 480.0f - (grabBag_cameraZoom - 1.0f) * 480.0f;
    high = (grabBag_cameraZoom - 1.0f) * 480.0f + 480.0f;
    if (center[1] < 130.0f) {
        camera->screenPos.y += (grabBag_cameraZoom - 1.0f) * 8.0f;
    } else if (center[1] > 150.0f) {
        camera->screenPos.y -= (grabBag_cameraZoom - 1.0f) * 8.0f;
    }
    if (camera->screenPos.y < low) {
        camera->screenPos.y = low;
    } else if (camera->screenPos.y > high) {
        camera->screenPos.y = high;
    }
}

// Checks if a player can grab the bag of another.
void grabBag_PlayerGrabCheck(omObjData *obj) {
    BagPlayer *player = obj->data;
    omObjData *otherObj;
    BagPlayer *other;
    BagPlayer *thief;
    BagPlayer *victim;
    f32 dist;
    f32 range;
    f32 angle;
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 dot;
    s32 i;
    s32 start;
    s32 held;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        otherObj = MgPlayerObjs[i];
        other = otherObj->data;
        if (player == other) {
            continue;
        }
        if (player->control == -1) {
            HuPadBtnDown[player->base.padNo] &= ~A_BUTTON;
            HuPadBtnDown[player->base.padNo] &= ~L_TRIG;
            dist = grabBag_BackDistGet(obj, otherObj);
            range = other->base.radius + other->base.punchReach + 50.0f;
            sinA = sindf(player->base.angle);
            cosA = cosdf(player->base.angle);
            sinB = sindf(other->base.angle);
            dot = MgDirDot(sinA, cosA, sinB, cosdf(other->base.angle));
            if (dist < range && obj->trans.y <= 2.0f && otherObj->trans.y <= 2.0f && dot > 0.5f) {
                HuPadBtnDown[player->base.padNo] |= B_BUTTON;
            } else {
                HuPadBtnDown[player->base.padNo] &= ~B_BUTTON;
            }
        }
        grabBag_PlayerGrab(obj, otherObj);
        if (player->grabbing == 1) {
            HuPadBtnDown[player->base.padNo] &= ~A_BUTTON;
        }
        if (other->grabbing == 1) {
            HuPadBtnDown[other->base.padNo] &= ~A_BUTTON;
        }
        if (player->role == BAG_ROLE_THIEF && other->role == BAG_ROLE_VICTIM) {
            thief = player;
            victim = other;
            if (other->grabTime < 60 || player->grabTime < 60) {
                grabBag_PlayerComMain(obj);
                grabBag_PlayerComMain(otherObj);
            }
        } else if (player->role == BAG_ROLE_VICTIM && other->role == BAG_ROLE_THIEF) {
            if (player->grabbing == 1 && other->grabbing == 1 && (player->grabTime < 60 || other->grabTime < 60)) {
                grabBag_PlayerComMain(obj);
                grabBag_PlayerComMain(otherObj);
            }
            continue;
        } else {
            if (player->control == -1 && player->role == BAG_ROLE_NONE && other->role == BAG_ROLE_NONE) {
                if (player->idleTime > 60) {
                    angle = grabBag_ComFleeDirGet(obj);
                } else {
                    angle = grabBag_ComRichestDirGet(obj);
                }
                if (grabBag_BackDistGet(obj, otherObj) > 300.0f) {
                    HuPadStkX[player->base.padNo] = sindf(angle) * 60.0f;
                    HuPadStkY[player->base.padNo] = -cosdf(angle) * 60.0f;
                } else {
                    HuPadStkX[player->base.padNo] = sindf(angle) * 32.0f;
                    HuPadStkY[player->base.padNo] = -cosdf(angle) * 32.0f;
                }
            }
            continue;
        }
        if (player->grabTime == other->grabTime && player->grabbing == 1 && other->grabbing == 1 && player->partner == other->base.playerNo) {
            if (victim->grabTime < 60 || thief->grabTime < 60) {
                grabBag_PlayerComMain(obj);
                grabBag_PlayerComMain(otherObj);
            }
            if ((thief->grabTime < 30 || victim->grabTime < 30) && thief->grabTime % 10 == 0) {
                if (thief == player) {
                    omVibrate(player->base.playerNo, 2, 3, 10);
                } else if (thief == other) {
                    omVibrate(other->base.playerNo, 2, 3, 10);
                }
            }
            start = player->grabTime == 1;
            if (start) {
                if (thief == player) {
                    player->base.speed = 0.0f;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, 2.0f, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                }
                if (victim == other) {
                    other->base.speed = 0.0f;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, 2.0f, obj->trans.z);
                    Hu3DModelPosSet(otherObj->model[1], otherObj->trans.x, otherObj->trans.y, otherObj->trans.z);
                }
                MgPlayerEffectPlay(obj, MG_EFFECT_POUND, (obj->trans.x + otherObj->trans.x) / 2.0f, obj->trans.y, (obj->trans.z + otherObj->trans.z) / 2.0f, 0.0f, 0.0f);
                HuAudFXVolSet(HuAudFXPlayPlayerChecked(0x148, victim->base.playerNo), 127);
            }
            held = player->grabTime != 0;
            if (held && victim->grabTime < 30) {
                if (thief == player) {
                    MgPlayerMotionSet(obj, 23);
                }
                if (victim == other) {
                    MgPlayerMotionSet(otherObj, 29);
                }
            }
            if (player->grabTime != 0 && other->grabTime != 0) {
                if (player->grabTime < 30) {
                    grabBag_GrabPosSet(obj, otherObj);
                }
                if (victim->grabTime == 30) {
                    grabBag_GrabEnd(obj, otherObj);
                } else {
                    grabBag_ButtonPressCount(thief, B_BUTTON);
                    grabBag_ButtonPressCount(victim, B_BUTTON);
                }
            }
            if (victim->grabTime >= 75 || thief->grabTime >= 75) {
                thief->grabTime = victim->grabTime = 0;
                thief->grabbing = victim->grabbing = 0;
                thief->unk160 = victim->unk160 = 0;
                thief->isStealing = victim->isStealing = 0;
                player->partner = other->partner = -1;
                player->base.stateFlags &= ~MG_PLAYER_STEADY;
                other->base.stateFlags &= ~MG_PLAYER_STEADY;
            } else {
                player->grabTime++;
                other->grabTime++;
            }
        }
    }
    MgPlayerMain(obj);
}

// Counts how often B was pressed.
void grabBag_ButtonPressCount(BagPlayer *player, s32 buttons) {
    grabBag_pressedButtons[player->base.padNo] = HuPadBtn[player->base.padNo] & ~grabBag_lastButtons[player->base.padNo];
    grabBag_lastButtons[player->base.padNo] = HuPadBtn[player->base.padNo];
    if (grabBag_pressedButtons[player->base.padNo] & buttons) {
        player->presses++;
    }
}

// Distance to the back of another player.
f32 grabBag_BackDistGet(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;
    f32 range = player->base.radius + player->base.punchReach;
    f32 x = otherObj->trans.x - sindf(other->base.angle) * range;
    f32 y = otherObj->trans.y;
    f32 z = otherObj->trans.z - cosdf(other->base.angle) * range;
    f32 dx = obj->trans.x - x;
    f32 dy = obj->trans.y - y;
    f32 dz = obj->trans.z - z;

    return kmc_sqrtf(dx * dx + dy * dy + dz * dz);
}

// Computer: direction to the back of the player with the most mushrooms. The last test looks at the
// last player and not at the chosen one.
f32 grabBag_ComRichestDirGet(omObjData *obj) {
    f32 x = 0.0f;
    f32 z = 0.0f;
    BagPlayer *player = obj->data;
    omObjData *otherObj;
    BagPlayer *other;
    f32 angle;
    f32 dist;
    f32 sinA;
    f32 cosA;
    f32 sinB;
    u8 best = 0;
    s32 i;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        otherObj = MgPlayerObjs[i];
        other = otherObj->data;
        if (obj != otherObj && other->role == BAG_ROLE_NONE && best < other->score) {
            best = other->score;
            x = otherObj->trans.x - sindf(other->base.angle) * 60.0f;
            z = otherObj->trans.z - cosdf(other->base.angle) * 60.0f;
        }
    }
    angle = grabBag_AngleStep(player->base.angle, x - obj->trans.x, z - obj->trans.z, 15.0f);
    dist = grabBag_BackDistGet(obj, otherObj);
    sinA = sindf(other->base.angle);
    cosA = cosdf(other->base.angle);
    sinB = sindf(player->base.angle);
    if (MgDirDot(sinA, cosA, sinB, cosdf(player->base.angle)) > 0.5f && dist < other->base.radius + other->base.punchReach) {
        angle += 45.0f;
    }
    if (angle > 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Computer: direction away from the nearest player. Never used in the game, because idleTime stays 0.
f32 grabBag_ComFleeDirGet(omObjData *obj) {
    f32 x = 0.0f;
    f32 z = 0.0f;
    BagPlayer *player = obj->data;
    omObjData *otherObj;
    BagPlayer *other;
    f32 distSquare;
    f32 dist = 128000.0f;
    f32 angle;
    f32 dx;
    f32 dz;
    f32 sinA;
    f32 cosA;
    f32 sinB;
    s32 i;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        otherObj = MgPlayerObjs[i];
        other = otherObj->data;
        if (obj != otherObj && other->role == BAG_ROLE_NONE) {
            dx = obj->trans.x - otherObj->trans.x;
            dz = obj->trans.z - otherObj->trans.z;
            distSquare = dx * dx + dz * dz;
            if (distSquare < dist) {
                dist = distSquare;
                x = otherObj->trans.x - sindf(other->base.angle) * 60.0f;
                z = otherObj->trans.z - cosdf(other->base.angle) * 60.0f;
            }
        }
    }
    dx = x - obj->trans.x;
    dz = z - obj->trans.z;
    angle = grabBag_AngleStep(player->base.angle, dx, dz, 15.0f);
    dist = grabBag_BackDistGet(obj, otherObj);
    sinA = sindf(other->base.angle);
    cosA = cosdf(other->base.angle);
    sinB = sindf(player->base.angle);
    if (MgDirDot(sinA, cosA, sinB, cosdf(player->base.angle)) > 0.5f && dist < other->base.radius + other->base.punchReach) {
        angle += 45.0f;
    }
    angle += 180.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Starts a grab when B is pressed behind another player.
void grabBag_PlayerGrab(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 dot;
    f32 dist;

    if (player->grabbing == 1) {
        player->base.stateFlags |= MG_PLAYER_STEADY;
    } else {
        player->base.stateFlags &= ~MG_PLAYER_STEADY;
    }
    if (other->grabbing == 1) {
        other->base.stateFlags |= MG_PLAYER_STEADY;
    } else {
        other->base.stateFlags &= ~MG_PLAYER_STEADY;
    }
    if (player->grabbing == 1 || other->grabbing == 1) {
        return;
    }
    sinA = sindf(player->base.angle);
    cosA = cosdf(player->base.angle);
    sinB = sindf(other->base.angle);
    dot = MgDirDot(sinA, cosA, sinB, cosdf(other->base.angle));
    dist = grabBag_BackDistGet(obj, otherObj);
    if (dist < player->base.radius + player->base.punchReach + 50.0f && dot > 0.5f && !(player->base.actionFlags & MG_STATE_JUMP) && !(other->base.actionFlags & MG_STATE_JUMP) && player->partner == -1 && other->partner == -1) {
        if (player->grabTime == 0 && other->grabTime == 0 && (HuPadBtnDown[player->base.padNo] & B_BUTTON) && !(HuPadBtnDown[player->base.padNo] & A_BUTTON)) {
            player->grabbing = other->grabbing = 1;
            player->partner = other->base.playerNo;
            other->partner = player->base.playerNo;
            player->grabTime++;
            other->grabTime++;
            player->role = BAG_ROLE_THIEF;
            other->role = BAG_ROLE_VICTIM;
            player->idleTime = other->idleTime = 0;
        }
    } else {
        player->role = other->role = BAG_ROLE_NONE;
        player->partner = other->partner = -1;
        player->grabTime = other->grabTime = 0;
    }
}

// Pulls the victim along with the thief.
void grabBag_GrabPosSet(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;
    f32 dx;
    f32 dz;
    f32 z;

    sindf(other->base.angle);
    cosdf(other->base.angle);
    z = obj->trans.z;
    dx = otherObj->trans.x - obj->trans.x;
    dz = otherObj->trans.z - z;
    if (dx * dx + dz * dz > MgSpeedRun * MgSpeedRun) {
        other->base.angle = atan2df(dx, dz);
        other->base.speed = -MgSpeedRun;
    }
    player->base.angle = other->base.angle;
    player->base.velY = other->base.velY = VEL_Y_GROUNDED;
    Hu3DModelPosSet(otherObj->model[0], otherObj->trans.x, 2.0f, otherObj->trans.z);
}

// Ends a grab: the mushroom is stolen, or both are pushed apart.
void grabBag_GrabEnd(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;

    MgPlayerEffectPlay(obj, MG_EFFECT_LAND, (obj->trans.x + otherObj->trans.x) / 2.0f, (obj->trans.y + otherObj->trans.y) / 2.0f, (obj->trans.z + otherObj->trans.z) / 2.0f, 0.0f, 0.0f);
    if (grabBag_StealCheck(obj, otherObj) == 1) {
        player->isStealing = other->isStealing = 1;
        other->base.speed = MgSpeedWalk;
        MgPlayerMotionSet(otherObj, 12);
        player->base.speed = -MgSpeedWalk;
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        MgPlayerMotionSet(obj, MG_MOTION_HURT_FRONT);
        grabBag_stolenItem = grabBag_ItemSteal(obj, otherObj);
        grabBag_releasedItem = MgObjs[grabBag_stolenItem]->data;
        grabBag_releasedItem->from = player->partner;
        grabBag_releasedItem->to = player->base.playerNo;
        if (!(grabBag_stolenItem & 1)) {
            grabBag_releasedItem->type = 0;
        } else if (grabBag_stolenItem / 2 * 2 == grabBag_stolenItem - 1) {
            grabBag_releasedItem->type = 1;
            CharFXPlayPlayer(0x111, other->base.playerNo);
        }
        MgObjs[grabBag_stolenItem]->trans.x = otherObj->trans.x;
        MgObjs[grabBag_stolenItem]->trans.y = otherObj->trans.y;
        MgObjs[grabBag_stolenItem]->trans.z = otherObj->trans.z;
        Hu3DModelAttrChange(MgObjs[grabBag_stolenItem]->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(MgObjs[grabBag_stolenItem]->model[1], HU3D_ATTR_DISPOFF, 0);
        grabBag_ItemMain(MgObjs[grabBag_stolenItem]);
    } else {
        player->base.speed = -MgSpeedWalk;
        MgPlayerMotionSet(obj, MG_MOTION_HIT_FRONT);
        other->base.speed = MgSpeedWalk;
        MgPlayerMotionSet(otherObj, MG_MOTION_HIT_BACK);
    }
    player->presses = other->presses = 0;
    player->unk160 = other->unk160 = 1;
}

// Checks if a mushroom is stolen: the thief needs at least as many presses as the victim. A computer
// player succeeds by chance.
s32 grabBag_StealCheck(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;

    if (other->score <= 0) {
        return -1;
    }
    if (player->control == -1) {
        if (gPlayers[player->base.playerNo].cpu_difficulty == 0) {
            return rand8() >> 6 ? -1 : 1;
        } else if (gPlayers[player->base.playerNo].cpu_difficulty == 1) {
            return rand8() >> 7 ? -1 : 1;
        } else if (gPlayers[player->base.playerNo].cpu_difficulty == 2) {
            return (s32)((rand8() * 5U) >> 7) < 8 ? 1 : -1;
        } else if (gPlayers[player->base.playerNo].cpu_difficulty == 3) {
            return (rand8() * 255) >> 8 < 254 ? 1 : -1;
        }
    }
    return player->presses < other->presses ? -1 : 1;
}

// Moves a mushroom to the thief, the golden one first. Returns the object that shows it.
s32 grabBag_ItemSteal(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;
    omObjData *itemObj;
    HmfModel *model;
    BagItem *item;
    u8 no;

    if (other->golden > 0) {
        no = 1;
        player->golden++;
        other->golden--;
        player->score += 3;
        other->score -= 3;
        grabBag_goldenOwner = player->base.playerNo;
    } else {
        no = 0;
        player->score++;
        other->score--;
    }
    player->mushrooms++;
    other->mushrooms--;
    itemObj = MgObjs[no];
    model = &HmfModelData[itemObj->model[0]];
    item = itemObj->data;
    if (!(model->attr & 4) || item->base.timer != 0) {
        no += 2;
    }
    return no;
}

// Sets how full the bag of a player looks.
void grabBag_BagScaleSet(omObjData *obj) {
    BagPlayer *player = obj->data;

    if (player->isStealing == 1 && mgPlayStat == MG_PLAY_GAME && player->grabTime != 0 && (player->score == 0 || player->score == 1 || player->score == 4)) {
        if (!IS_PAUSED()) {
            grabBag_bagScale = sindf(player->grabTime * 10);
        }
        if (grabBag_bagScale < 0.0f) {
            grabBag_bagScale = -grabBag_bagScale;
        }
    } else if (player->score <= 0) {
        grabBag_bagScale = 1.0f;
    } else if (player->score > 3) {
        grabBag_bagScale = 0.0f;
    } else if (player->score > 0) {
        grabBag_bagScale = 0.5f;
    }
    Hu3DModelVtxBlend(obj->model[9], obj->model[10], grabBag_bagScale);
}

// Steers a computer player.
void grabBag_PlayerComMain(omObjData *obj) {
    BagPlayer *player = obj->data;
    f32 angle;

    if (player->grabTime < 30) {
        HuPadStkX[player->base.padNo] = HuPadStkY[player->base.padNo] = 0;
    } else if (player->control == -1) {
        if (player->idleTime > 60) {
            angle = grabBag_ComFleeDirGet(obj);
        } else {
            angle = grabBag_ComRichestDirGet(obj);
        }
        HuPadStkX[player->base.padNo] = sindf(angle) * 32.0f;
        HuPadStkY[player->base.padNo] = -cosdf(angle) * 32.0f;
    }
    HuPadBtnDown[player->base.padNo] &= ~A_BUTTON;
    HuPadBtnDown[player->base.padNo] &= ~B_BUTTON;
}

// Turns an angle one step to a target.
f32 grabBag_AngleStep(f32 angle, f32 x, f32 z, f32 step) {
    f32 goal = atan2df(x, z);
    f32 diff;

    while (goal < 0.0f) {
        goal += 360.0f;
    }
    while (goal >= 360.0f) {
        goal -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    diff = goal - angle;
    if (diff > -step && diff < step) {
        return goal;
    }
    if (diff <= -180.0f) {
        goal = angle + step;
    } else if (diff <= 180.0f && diff >= 0.0f) {
        goal = angle + step;
    } else if (diff > 180.0f) {
        goal = angle - step;
    } else if (diff > -180.0f && diff < 0.0f) {
        goal = angle - step;
    }
    return goal;
}

// Creates the score display.
void grabBag_ScoreInit(omObjData *obj) {
    s16 facePos[BAG_PLAYER_MAX][2] = { { 56, 24 }, { 264, 24 }, { 56, 202 }, { 264, 202 } };
    s16 countPos[BAG_PLAYER_MAX][2] = { { 35, 38 }, { 243, 38 }, { 35, 216 }, { 243, 216 } };
    s16 anim;
    s16 i;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        grabBag_faceSprites[i] = InitEspriteSlot(espFileLoad(gPlayers[i].character + 0x28), 0, 1);
        espPosSet(grabBag_faceSprites[i], facePos[i][0], facePos[i][1]);
    }
    anim = espFileLoad(0x17000F);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        grabBag_iconSprites[i] = InitEspriteSlot(anim, 0, 1);
        espPosSet(grabBag_iconSprites[i], countPos[i][0], countPos[i][1]);
    }
    anim = espFileLoad(0x170010);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        grabBag_crossSprites[i] = InitEspriteSlot(anim, 0, 1);
        espPosSet(grabBag_crossSprites[i], countPos[i][0] + 12, countPos[i][1]);
    }
    anim = espFileLoad(0x43);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        grabBag_scoreSprites[i][0] = InitEspriteSlot(anim, 0, 1);
        espPosSet(grabBag_scoreSprites[i][0], grabBag_scorePos[i][0], grabBag_scorePos[i][1]);
        grabBag_scoreSprites[i][1] = InitEspriteSlot(anim, 0, 1);
        espPosSet(grabBag_scoreSprites[i][1], grabBag_scorePos[i][0] + 12, grabBag_scorePos[i][1]);
        grabBag_scoreSprites[i][2] = InitEspriteSlot(anim, 0, 1);
        espPosSet(grabBag_scoreSprites[i][2], grabBag_scorePos[i][0] + 24, grabBag_scorePos[i][1]);
    }
    obj->work[1] = 0;
    grabBag_scoreObj = obj;
    obj->func = grabBag_ScoreMain;
}

// Updates the score display.
void grabBag_ScoreMain(omObjData *obj) {
    s32 count;
    s32 digit;
    s32 x;
    s32 i;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            for (i = 0; i < BAG_PLAYER_MAX; i++) {
                count = grabBag_scores[i];
                if (count > 999) {
                    count = 999;
                }
                espDispOn(grabBag_scoreSprites[i][2]);
                x = 0;
                digit = count / 100;
                if (digit == 0) {
                    espDispOff(grabBag_scoreSprites[i][2]);
                }
                espImageSet(grabBag_scoreSprites[i][2], digit);
                espPosSet(grabBag_scoreSprites[i][2], grabBag_scorePos[i][0] + x, grabBag_scorePos[i][1]);
                if (digit != 0) {
                    x += 12;
                }
                espDispOn(grabBag_scoreSprites[i][1]);
                digit = count % 100 / 10;
                if (digit == 0 && count / 100 == 0) {
                    espDispOff(grabBag_scoreSprites[i][1]);
                }
                espImageSet(grabBag_scoreSprites[i][1], digit);
                espPosSet(grabBag_scoreSprites[i][1], grabBag_scorePos[i][0] + x, grabBag_scorePos[i][1]);
                if (digit != 0 || count / 100 != 0) {
                    x += 12;
                }
                espImageSet(grabBag_scoreSprites[i][0], count % 10);
                espPosSet(grabBag_scoreSprites[i][0], grabBag_scorePos[i][0] + x, grabBag_scorePos[i][1]);
                if (!IS_PAUSED()) {
                    if (grabBag_scores[i] != grabBag_shownScores[i] || grabBag_scoreAngles[i] != 0.0f) {
                        grabBag_scoreAngles[i] += 20.0f;
                        if (grabBag_scoreAngles[i] > 180.0f) {
                            grabBag_scoreAngles[i] = 0.0f;
                        }
                        grabBag_scoreScales[i] = sindf(grabBag_scoreAngles[i]) + 1.0f;
                    } else {
                        grabBag_scoreScales[i] = 1.0f;
                        grabBag_scoreAngles[i] = 0.0f;
                    }
                    espScaleSet(grabBag_iconSprites[i], grabBag_scoreScales[i], grabBag_scoreScales[i]);
                }
                grabBag_shownScores[i] = grabBag_scores[i];
            }
            break;
    }
}

// Shows the score display.
void grabBag_ScoreShow(void) {
    s32 i;

    grabBag_scoreObj->work[1] = 1;
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        espDispOn(grabBag_scoreSprites[i][0]);
        espDispOn(grabBag_scoreSprites[i][1]);
        espDispOn(grabBag_scoreSprites[i][2]);
        espDispOn(grabBag_iconSprites[i]);
        espDispOn(grabBag_crossSprites[i]);
        espDispOn(grabBag_faceSprites[i]);
    }
}

// Hides the score display.
void grabBag_ScoreHide(void) {
    s32 i;

    grabBag_scoreObj->work[1] = 0;
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        espDispOff(grabBag_scoreSprites[i][0]);
        espDispOff(grabBag_scoreSprites[i][1]);
        espDispOff(grabBag_scoreSprites[i][2]);
        espDispOff(grabBag_iconSprites[i]);
        espDispOff(grabBag_crossSprites[i]);
        espDispOff(grabBag_faceSprites[i]);
    }
}

// Sets a number of the score display.
void grabBag_ScoreSet(s32 no, s32 count) {
    count = count < 0 ? 0 : count;
    if (count > 999) {
        count = 999;
    }
    grabBag_scores[no] = count;
}
