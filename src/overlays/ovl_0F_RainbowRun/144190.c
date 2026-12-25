/*
 * Rainbow Run, a minigame for one player against three. This file: rules and the runner.
 *
 * The single player runs along a rainbow to the goal, a ring. The three others fly on clouds and throw cannonballs.
 * The runner wins ten coins at the goal; the others win ten each when the runner falls or the 60
 * seconds are over (RESULT_...).
 *
 * Main follows the shared state of the minigame (0 before the start, 1 the run, 2 the end, 3 leaving).
 * 149120.c has the clouds and the cannonballs, 1479E0.c the rainbow and the wind, 147180.c the helpers.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "overlays/ovl_0F.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/mgplayer_defs.h"
#include "libfuncs.h"

/* where a computer player stands on the rainbow */
enum {
    SIDE_MIDDLE = 0,
    SIDE_FAR_RIGHT = 1,
    SIDE_RIGHT = 2,
    SIDE_FAR_LEFT = 3,
    SIDE_LEFT = 4
};

/* how a computer player runs */
enum {
    PACE_STOP = 0,
    PACE_FAST = 1,
    PACE_SLOW = 2,
    PACE_BACK_FAST = 3,
    PACE_BACK_SLOW = 4
};

extern s16 rainbowRun_isRunOver; // the run has ended
extern s8 rainbowRun_isRunStarted; // the players can act
extern s8 rainbowRun_isTimerStopped; // the time stands still
extern s8 rainbowRun_isScrolling; // the camera moves to the next part of the rainbow
extern f32 rainbowRun_scrollStep; // way of the camera in this frame, never read
extern s8 rainbowRun_isEndMessageShown; // the message for the end was shown
extern s8 rainbowRun_isGoalCameraDone; // the camera shows the runner at the goal
extern ScrollPos rainbowRun_backScroll; // how far the background has moved
extern s8 rainbowRun_isOnEdge; // the runner is on the edge of the rainbow and looks outwards
extern s8 rainbowRun_wasOnEdge; // isOnEdge in the last frame
extern s8 rainbowRun_isFellOff; // the runner has fallen off
extern s8 rainbowRun_isFallDone; // the runner has left the screen
extern s8 rainbowRun_isMusicFaded; // the music has been faded out
extern s8 rainbowRun_isGoalMoveDone; // the movement of the camera at the goal has ended
extern s8 rainbowRun_goalMoveTimer; // frames of the movement of the camera at the goal
extern s8 rainbowRun_isFallSoundPlayed; // the sound of the fall has been played
extern s8 rainbowRun_isStartJumpDone; // the runner has jumped onto the rainbow
extern s8 rainbowRun_startJumpTimer; // frames in which the button is held for the first jump
extern f32 rainbowRun_scrollZ; // z at which the camera moves on
extern s32 rainbowRun_scrollTimer; // frames of the movement of the camera
extern f32 rainbowRun_cloudPush; // how far the clouds are pushed back after the movement
extern s16 rainbowRun_scrollCount; // how often the camera has moved on
extern u32 rainbowRun_startTimer; // frames since the players appeared
extern s8 rainbowRun_isFadeStarted; // the last fade out has begun
extern s8 rainbowRun_isResultReady; // the coins have been given
extern s32 rainbowRun_timeLeft; // frames left
extern s32 rainbowRun_resultTimer; // frames until the sound of the winner
extern s8 rainbowRun_isResultSoundDone; // the sound of the winner has been played
extern s32 rainbowRun_endTime; // frames until the fade out
extern s32 rainbowRun_endTimer; // frames since the result
extern s16 rainbowRun_introTimer; // frames before the start
extern s8 rainbowRun_isEndTimerOn; // endTimer runs
extern s8 rainbowRun_isFinishShown; // the text at the end has been shown
extern Vec rainbowRun_backPos; // place of the background
extern Vec rainbowRun_backRot; // rotation of the background
extern f32 rainbowRun_goalMoveRotX; // way of the camera's rotation at the goal
extern f32 rainbowRun_goalMoveY; // way of the camera's y at the goal
extern f32 rainbowRun_goalMoveZ; // way of the camera's z at the goal
extern omObjData *rainbowRun_ballObjs[3]; // objects of the cannonballs
void rainbowRun_BackDraw(HuScrollBg *work);
void rainbowRun_RunnerWorkInit(omObjData *obj);
s32 rainbowRun_RunnerHit(omObjData *obj, omObjData *ballObj);
void rainbowRun_RunnerMain(omObjData *obj);
void rainbowRun_Main(omObjData *obj);
void rainbowRun_RunnerCreate(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z);

// Starts the minigame and adds its objects.
void rainbowRun_OvlEntry(void) {
    s16 i;
    s16 no;
    s16 sprite;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            rainbowRun_playerNos[0] = 1;
            break;
        case 2:
            rainbowRun_playerNos[0] = 2;
            break;
        case 3:
            rainbowRun_playerNos[0] = 3;
            break;
        case 0:
        default:
            rainbowRun_playerNos[0] = 0;
            break;
    }
    for (i = 1, no = 0; i < 4; i++) {
        if (rainbowRun_playerNos[0] == no) {
            no++;
        }
        rainbowRun_playerNos[i] = no;
        no++;
    }
    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(30, 0);
    omSysObjInit();
    MgPhysicsInit();
    MgAirStickDiv = 100.0f;
    MgShadowTypeSet(1);
    Hu3DCamInit(1);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    Hu3DFogSet(0x800, 0x990, 0x40, 0x40, 0x40);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "START" in full width letters (Shift-JIS)
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 12, 46, -1, rainbowRun_RunnerWorkInit);
    MgStageObjSet(MgFloorObjNum);
    omSetStatBit(MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 6, 0, -1, rainbowRun_StageInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 6, 0, -1, rainbowRun_RainbowInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(0, 0, 0, -1, rainbowRun_ExitCheck);
    omAddObj(0, 0, 0, -1, rainbowRun_Main);
    rainbowRun_BallWorkInit();
    MgPlayerObjs[MgPlayerNum++] = rainbowRun_cloudObjs[0] = omAddObj(4, 6, 10, -1, rainbowRun_Cloud1Init);
    MgPlayerObjs[MgPlayerNum++] = rainbowRun_cloudObjs[1] = omAddObj(4, 6, 10, -1, rainbowRun_Cloud2Init);
    MgPlayerObjs[MgPlayerNum++] = rainbowRun_cloudObjs[2] = omAddObj(4, 6, 10, -1, rainbowRun_Cloud3Init);
    MgObjs[MgObjNum++] = rainbowRun_ballObjs[0] = omAddObj(20, 10, 0, -1, rainbowRun_Ball1Init);
    MgObjs[MgObjNum++] = rainbowRun_ballObjs[1] = omAddObj(20, 10, 0, -1, rainbowRun_Ball2Init);
    MgObjs[MgObjNum++] = rainbowRun_ballObjs[2] = omAddObj(20, 10, 0, -1, rainbowRun_Ball3Init);
    omAddObj(30, 10, 0, -1, rainbowRun_LeafInit);
    rainbowRun_backRot.x = 0.0f;
    rainbowRun_backRot.y = 320.0f;
    rainbowRun_backRot.z = 299.0f;
    rainbowRun_backPos.x = 0.0f;
    rainbowRun_backPos.y = 2276.52f;
    rainbowRun_backPos.z = 1835.286f;
    sprite = InitEspriteSlot(espFileLoad(0x1F0007), 0, 1);
    espDispOff(sprite);
    HuScrollBgCreate(0x7FDA, espData[sprite].sprGrp, rainbowRun_BackDraw, 30.0f, &rainbowRun_backPos, &rainbowRun_backRot);
    Hu3DCamSetPerspective(0, 28.0f, 80.0f, 8000.0f);
    Hu3DFogSet(0x800, 0x990, 0x40, 0x40, 0x40);
    rainbowRun_CameraSet(1900.0f, 370.0f, 0.0f, 0.0f, 0.0f, -590.0f, 1100.0f);
    HmfLightColorSet(1, 0x60, 0x40, 0x40);
    HmfLightDirSet(1, 54.0f, -44.0f, 97.0f);
    InitFadeIn(0, 16);
}

/* draws the background, land and clouds seen from above, that scrolls and wraps around */
void rainbowRun_BackDraw(HuScrollBg *work) {
    HuSprite *spr;
    u16 width;
    u16 height;
    u16 rows;
    s16 ulx;
    s16 uly;
    s16 lrx;
    s16 lry;
    s32 t;
    f32 x0;
    f32 y;
    f32 x1;
    f32 y1;
    f32 step;
    f32 yEnd;

    spr = HuSprGet(work->sprite, 0);
    width = spr->res->width;
    height = spr->res->height;
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    ulx = work->cam->screenLeft;
    uly = work->cam->screenTop;
    lrx = work->cam->screenRight;
    lry = work->cam->screenBottom;
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, ulx, uly, lrx, lry);
    while (rainbowRun_backScroll.x < 0) {
        rainbowRun_backScroll.x += 320;
    }
    while (rainbowRun_backScroll.x >= 320) {
        rainbowRun_backScroll.x -= 320;
    }
    while (rainbowRun_backScroll.y < 0) {
        rainbowRun_backScroll.y += 240;
    }
    while (rainbowRun_backScroll.y >= 240) {
        rainbowRun_backScroll.y -= 240;
    }
    x0 = rainbowRun_backScroll.x + 0.0f;
    y = rainbowRun_backScroll.y + 0.0f;
    x1 = width + rainbowRun_backScroll.x;
    y1 = height + rainbowRun_backScroll.y;
    rows = 0x800 / width - 1;
    x1 -= 1.0f;
    y1 -= 1.0f;
    step = ABS(y1 - y) / (u16)(height / rows);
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
            y -= lry;
        }
    }
}

// Loads the runner in front of the rainbow.
void rainbowRun_RunnerWorkInit(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[rainbowRun_playerNos[0]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[rainbowRun_playerNos[0]].character].model[2];

    rainbowRun_RunnerCreate(obj, dir, file, rainbowRun_playerNos[0], 0.0f, 0.0f, 1370.0f);
}

/* the runner is hit by a cannonball */
s32 rainbowRun_RunnerHit(omObjData *obj, omObjData *ballObj) {
    MgPlayerData *data = obj->data;
    CloudBall *ball = (CloudBall *)((MgItemWork *)ballObj->data)->work;
    s16 i;
    f32 dirX;

    if (data->blinkTime != 0) {
        return 1;
    }
    data->blinkTime = 60;
    data->stateFlags |= MG_PLAYER_STEADY;
    if (rainbowRun_isHitOff == 1) {
        return 1;
    }
    dirX = sindf(data->angle);
    if (MgDirDot(dirX, cosdf(data->angle), ballObj->trans.x - obj->trans.x, ballObj->trans.z - obj->trans.z) > 0.0f) {
        data->angle = atan2df(ballObj->trans.x - obj->trans.x, ballObj->trans.z - obj->trans.z);
        MgPlayerMotionSet(obj, MG_MOTION_HURT_FRONT);
        if (rainbowRun_isScrolling == 1) {
            data->speed = 0.0f;
        } else {
            data->speed = -4.55f;
        }
    } else {
        data->angle = atan2df(ballObj->trans.x - obj->trans.x, ballObj->trans.z - obj->trans.z);
        MgPlayerMotionSet(obj, MG_MOTION_HURT_BACK);
        if (rainbowRun_isScrolling == 1) {
            data->speed = 0.0f;
        } else {
            data->speed = 4.55f;
        }
    }
    omVibrate(data->playerNo, 30, 0, 30);
    HuAudFXPlayPlayerChecked(0x18B, ball->player);
    HuAudFXPlay(0x18D);
    ball->active = 0;
    ball->isFlying = 0;
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(ballObj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    HmfSprFrameSet(ball->effects[2], 0);
    Hu3DModelAttrChange(ballObj->model[5], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(ballObj->model[5], ballObj->trans.x, ballObj->trans.y - 50.0f, ballObj->trans.z);
    ballObj->trans.x = ballObj->trans.y = ballObj->trans.z = 1000.0f;
    return 1;
}

// Loads the model and motions of the runner. The usual sounds of a player are replaced by one number for all.
void rainbowRun_RunnerCreate(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *data;
    s16 i;

    MgPlayerCreate(obj, dir, file, player, 0x2A9, 0x2A9);
    data = obj->data;
    data->angle = 180.0f;
    data->radius = 60.0f;
    MgPlayerSeTbl[data->playerNo][MG_SE_WALK] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_RUN] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_BRAKE] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_JUMP] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_LAND] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_PUNCH] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_AIR_ATTACK] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_BUMP] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_HIT] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_STOMP] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_HIPDROP] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_HIPDROP_LAND] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_THROW] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][MG_SE_FALL] = 0x2D2;
    obj->func = rainbowRun_RunnerMain;
    data->hitFunc = rainbowRun_RunnerHit;
    MgPlayerMotionRegister(obj, MG_MOTION_IDLE, dir, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_WALK, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_RUN, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, MOTION_WOBBLE, dir | 0x21, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_JUMP, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, MOTION_BALANCE_IDLE, dir | 0x39, 1, 0);
    MgPlayerMotionRegisterData(obj, MOTION_BALANCE_WALK, dir | 0x20, 1, 0);
    MgPlayerMotionRegisterData(obj, MOTION_BALANCE_RUN, dir | 0x20, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HURT_FRONT, dir | 7, 1, 39);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HURT_BACK, dir | 0x12, 1, 39);
    MgPlayerMotionRegisterData(obj, MG_MOTION_SINK, dir | 0xE, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIPDROP_END, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RECOVER, dir | 0x11, 2, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_FACE, dir | 0x13, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_LAND, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_HIT_FRONT, dir | 0x2F, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_HIT_BACK, dir | 0x30, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_FRONT, dir | 0x32, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_BACK, dir | 0x33, 2, 0);
    MgPlayerMotionRegister(obj, MOTION_LOSE, dir | 0x56, 1, 120);
    MgPlayerTexAnimLoad(obj, obj->model[0], 1);
    MgPlayerMotionRegisterChrData(obj, MOTION_WIN, dir | 0x4F, 1, 120, 1);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    for (i = 2; i < 10; i++) {
        MgPlayerHitFlagSet(obj, i, 1);
    }
}

/* computer player: stay on the middle of the rainbow and slow down for cannonballs */
void rainbowRun_RunnerComMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s16 side;
    s16 speed;
    s8 count;
    s16 i;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 railX;

    HuPadStkX[data->padNo] = 0;
    HuPadStkY[data->padNo] = 0;
    speed = PACE_STOP;
    railX = rainbowRun_railX;
    if (obj->trans.x >= railX + 40.0f) {
        side = SIDE_FAR_RIGHT;
    } else if (obj->trans.x >= railX + 15.0f) {
        side = SIDE_RIGHT;
    } else if (obj->trans.x >= railX + -15.0f) {
        side = SIDE_MIDDLE;
    } else if (obj->trans.x >= railX + -40.0f) {
        side = SIDE_LEFT;
    } else {
        side = SIDE_FAR_LEFT;
    }
    count = 0;
    for (i = 0; i < 3; i++) {
        dx = MgObjs[i]->trans.x;
        dy = MgObjs[i]->trans.y;
        dz = MgObjs[i]->trans.z;
        dx -= obj->trans.x;
        dy -= obj->trans.y;
        dz -= obj->trans.z;
        dist = sqrtf(dx * dx + dy * dy);
        if (dist * dist + dz * dz < 10000.0f) {
            count++;
        }
    }
    switch (count) {
        case 0:
            if (side == SIDE_FAR_RIGHT || side == SIDE_FAR_LEFT) {
                speed = PACE_SLOW;
            } else {
                speed = PACE_FAST;
            }
            break;
        case 1:
            speed = PACE_SLOW;
            break;
        case 2:
            speed = PACE_SLOW;
            break;
        case 3:
            speed = PACE_BACK_SLOW;
            break;
    }
    switch (side) {
        case SIDE_FAR_RIGHT:
            HuPadStkX[data->padNo] = -80;
            break;
        case SIDE_RIGHT:
            HuPadStkX[data->padNo] = -40;
            break;
        case SIDE_FAR_LEFT:
            HuPadStkX[data->padNo] = 80;
            break;
        case SIDE_LEFT:
            HuPadStkX[data->padNo] = 40;
            break;
        default:
            HuPadStkX[data->padNo] = 0;
            break;
    }
    switch (speed) {
        case PACE_FAST:
            HuPadStkY[data->padNo] = 80;
            break;
        case PACE_SLOW:
            HuPadStkY[data->padNo] = 40;
            break;
        case PACE_BACK_FAST:
            HuPadStkY[data->padNo] = -80;
            break;
        case PACE_BACK_SLOW:
            HuPadStkY[data->padNo] = -40;
            break;
        default:
            HuPadStkY[data->padNo] = 0;
            break;
    }
}

// Runs the runner: jumps onto the rainbow, runs with the wind, falls off or reaches the goal. The camera moves on in
// six steps.
void rainbowRun_RunnerMain(omObjData *obj) {
    MgPlayerData *data;
    CloudPlayer *cloud;
    s16 i;

    rainbowRun_scrollStep = 0.0f;
    data = obj->data;
    HuPadBtn[data->padNo] &= ~A_BUTTON;
    HuPadBtnDown[data->padNo] &= ~A_BUTTON;
    HuPadBtnRep[data->padNo] &= ~A_BUTTON;
    if (rainbowRun_isFellOff == 1) {
        rainbowRun_isRunOver = 1;
        rainbowRun_result = RESULT_FELL;
        rainbowRun_isTimerStopped = 1;
    }
    if (rainbowRun_isRunStarted == 1) {
        if (rainbowRun_isRunOver != 1 && data->blinkTime == 0 && obj->trans.y >= rainbowRun_railY + -50.0) {
            rainbowRun_isOnEdge = 0;
            if (obj->trans.x < rainbowRun_railX + -12.0f) {
                if (data->angle < -45.0 && data->angle > -135.0f) {
                    rainbowRun_isOnEdge = 1;
                }
            }
            if (obj->trans.x > rainbowRun_railX + 12.0f) {
                if (data->angle > 45.0f && data->angle < 135.0f) {
                    rainbowRun_isOnEdge = 1;
                }
            }
            if (rainbowRun_wasOnEdge != rainbowRun_isOnEdge) {
                MgPlayerMotionSwap(obj, MG_MOTION_IDLE, MOTION_WOBBLE);
                MgPlayerMotionForce(obj, MG_MOTION_IDLE);
            }
            rainbowRun_wasOnEdge = rainbowRun_isOnEdge;
        }
        if (rainbowRun_isFellOff != 1 && rainbowRun_isGoalReached != 1) {
            if (rainbowRun_isScrolling == 0) {
                if (obj->trans.z + 120.0f < rainbowRun_scrollZ) {
                    if (rainbowRun_scrollCount++ < 6) {
                        rainbowRun_scrollZ -= 350.0f;
                        rainbowRun_isScrolling = 1;
                        rainbowRun_scrollTimer = 0;
                    }
                }
                if (rainbowRun_isRunOver != 1) {
                    obj->trans.x += rainbowRun_windForce.x / 8.0f;
                    obj->trans.z += rainbowRun_windForce.y / 8.0f;
                }
            } else {
                if (rainbowRun_scrollTimer++ >= 15.0f) {
                    rainbowRun_BoxMove(MgFloorObjs[0], 350.0f);
                    rainbowRun_isScrolling = 0;
                    rainbowRun_isCloudPushed = 1;
                    rainbowRun_scrollTimer = 0;
                    rainbowRun_cloudPush = 5.0f;
                } else {
                    rainbowRun_cameraZ -= 23.333334f;
                    rainbowRun_scrollStep = 23.333334f;
                    rainbowRun_backScroll.y += 4;
                }
            }
        }
        if (rainbowRun_isCloudPushed == 1) {
            if (rainbowRun_scrollTimer++ < 15.0f) {
                rainbowRun_cloudPush -= 0.22222f;
                for (i = 0; i < 3; i++) {
                    if (rainbowRun_cloudObjs[i] != NULL) {
                        cloud = (CloudPlayer *)((MgPlayerData *)rainbowRun_cloudObjs[i]->data)->gameWork;
                        cloud->offset.z -= rainbowRun_cloudPush + 20.0f;
                    }
                }
            } else {
                rainbowRun_isCloudPushed = 0;
            }
        }
        if (gPlayers[data->playerNo].flags & PLAYER_IS_CPU) {
            rainbowRun_RunnerComMain(obj);
        }
        if (rainbowRun_isFellOff == 1) {
            rainbowRun_PadClear(obj->data);
        }
    } else {
        if (obj->trans.z < 1100.0f) {
            rainbowRun_isRunnerReady = 1;
            HuPadStkY[data->padNo] = 0;
            MgPlayerHitFlagSet(obj, 0, 2);
        } else {
            if (rainbowRun_isStartJumpDone == 0) {
                if (obj->trans.z <= 1310.0f && rainbowRun_startJumpTimer < 10) {
                    HuPadBtn[data->padNo] |= A_BUTTON;
                    HuPadBtnDown[data->padNo] |= A_BUTTON;
                    HuPadBtnRep[data->padNo] |= A_BUTTON;
                    rainbowRun_startJumpTimer++;
                }
                if (obj->trans.z <= 1180.0f) {
                    MgPlayerMotionSwap(obj, MG_MOTION_IDLE, MOTION_BALANCE_IDLE);
                    MgPlayerMotionSwap(obj, MG_MOTION_WALK, MOTION_BALANCE_WALK);
                    MgPlayerMotionSwap(obj, MG_MOTION_RUN, MOTION_BALANCE_RUN);
                    MgPlayerMotionForce(obj, MG_MOTION_RUN);
                    MgStickSpeedDiv = 26.666666f;
                    MgAccelDiv = 1.0f;
                    MgJumpSpeed = 0.65333337f;
                    MgGravity = 0.06666667f;
                    MgFriction = 0.25f;
                    MgSpeedMax = 2.25f;
                    MgSpeedRun = 1.6875f;
                    MgSpeedWalk = 1.125f;
                    MgSpeedSlow = 0.5625f;
                    MgTurnDiv = 30.0f;
                    rainbowRun_isStartJumpDone = 1;
                    rainbowRun_isWindOff = 0;
                }
            }
            rainbowRun_isHitOff = 1;
            HuPadStkY[data->padNo] = 50;
            MgPlayerHitFlagSet(obj, 0, 1);
        }
        HuPadStkX[data->padNo] = 0;
    }
    if (rainbowRun_result != RESULT_TIME_UP && ((obj->trans.z <= -1100.0f && obj->trans.y >= rainbowRun_railY + -20.0 && obj->trans.x < rainbowRun_railX + 60.0f && obj->trans.x > rainbowRun_railX + -60.0f) || rainbowRun_isGoalReached == 1)) {
        if (rainbowRun_isWindOff == 0) {
            if (rainbowRun_isMusicFaded == 0) {
                HuAudSeqFadeOut(40);
                rainbowRun_isMusicFaded = 1;
            }
            rainbowRun_isTimerStopped = 1;
            rainbowRun_isHitOff = 1;
            rainbowRun_isGoalReached = 1;
            atan2df(-50.0f, -obj->trans.x + rainbowRun_railX);
            MgObjBoxSet(MgFloorObjs[1], rainbowRun_railY, -4000.0f, -4000.0f, 4000.0f, 4000.0f);
            MgObjNoBounceSet(MgFloorObjs[1]);
            MgPlayerHitFlagSet(obj, 0, 1);
            MgPlayerHitFlagSet(obj, 1, 2);
            HmfModelData[MgPlayerObjs[0]->model[1]].pos.x = rainbowRun_railX;
            HuPadStkX[data->padNo] = 0;
            HuPadStkY[data->padNo] = 0;
            rainbowRun_isWindOff = 1;
        } else if (obj->trans.z > -1400.0f) {
            HuPadStkX[data->padNo] = 0;
            HuPadStkY[data->padNo] = 40;
            rainbowRun_isTimerStopped = 1;
            rainbowRun_isRunnerReady = 0;
        } else {
            HuPadStkX[data->padNo] = 0;
            HuPadStkY[data->padNo] = 0;
            data->angle = 0.0f;
            data->speed = 0.0f;
            rainbowRun_isRunOver = 1;
            rainbowRun_result = RESULT_GOAL;
            if (rainbowRun_isEndMessageShown == 1) {
                if (rainbowRun_isGoalMoveDone == 0) {
                    if (rainbowRun_goalMoveTimer == 0) {
                        rainbowRun_goalMoveRotX = 324.0f - rainbowRun_cameraRotX;
                        rainbowRun_goalMoveY = -580.0f - rainbowRun_cameraY;
                        rainbowRun_goalMoveZ = -2154.0f - rainbowRun_cameraZ;
                    }
                    if (rainbowRun_goalMoveTimer++ < 20) {
                        rainbowRun_cameraRotX += rainbowRun_goalMoveRotX / 20.0f;
                        rainbowRun_cameraY += rainbowRun_goalMoveY / 20.0f;
                        rainbowRun_cameraZ += rainbowRun_goalMoveZ / 20.0f;
                    } else {
                        rainbowRun_isGoalMoveDone = 1;
                        rainbowRun_isGoalCameraDone = 1;
                    }
                } else {
                    MgPlayerMotionSet(MgPlayerObjs[0], MOTION_WIN);
                    MgPlayerMotionUpdate(MgPlayerObjs[0]);
                    CharVoicePlay(CharFileNoTbl[gPlayers[rainbowRun_playerNos[0]].character].motionDir | 0x4F);
                    data->angle = 0.0f;
                    data->speed = 0.0f;
                }
            }
        }
    }
    if (data->blinkTime == 0) {
        if (data->speed >= MgSpeedMax) {
            data->speed = MgSpeedMax;
        }
    } else if (rainbowRun_isGoalReached != 1) {
        HuPadStkX[data->padNo] = 0;
    }
    MgPlayerMain(obj);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    if (rainbowRun_isGoalReached != 1 && obj->trans.y < rainbowRun_railY + -50.0) {
        if (rainbowRun_isMusicFaded == 0) {
            HuAudSeqFadeOut(40);
            rainbowRun_isMusicFaded = 1;
        }
        if (rainbowRun_isFallSoundPlayed == 0) {
            CharFXPlayPlayer(0x111, rainbowRun_playerNos[0]);
            rainbowRun_isFellOff = 1;
            rainbowRun_isRunnerFalling = 1;
            rainbowRun_isTimerStopped = 1;
            rainbowRun_isHitOff = 1;
            rainbowRun_isFallSoundPlayed = 1;
            MgAirStickDiv = 7.0f;
        }
        if (obj->trans.x > 0.0f) {
            HuPadStkX[data->padNo] = 60;
        } else {
            HuPadStkX[data->padNo] = -60;
        }
    }
    if (rainbowRun_isFallDone == 0 && obj->trans.y <= -600.0f) {
        rainbowRun_result = RESULT_FELL;
        rainbowRun_isFallDone = 1;
    }
}

// The rules: start, time limit, winner and end.
void rainbowRun_Main(omObjData *obj) {
    MgPlayerData *data;
    s8 i;
    s8 isReady;

    MgPlayStatUpdate();
    data = MgPlayerObjs[0]->data;
    switch (mgPlayStat) {
        case MG_PLAY_READY:
            if (rainbowRun_introTimer < 60) {
                if (rainbowRun_introTimer == 12) {
                    HuAudFXPlay(0x4B0);
                }
                rainbowRun_cameraRotX -= 0.9916666666666667;
                rainbowRun_cameraZ -= 1.6666666666666667;
            } else {
                PlayMusic(42);
                MgPlayStatGameSet();
            }
            rainbowRun_introTimer++;
            break;
        case MG_PLAY_GAME:
            if (rainbowRun_isRunOver == 0) {
                if (rainbowRun_isRunStarted == 0) {
                    if (rainbowRun_startTimer == 63) {
                        GMesCreate(GMES_MES_START_A);
                    }
                    if (rainbowRun_startTimer < 63) {
                        rainbowRun_cameraZ -= 8.492063492063492;
                    }
                    if (rainbowRun_startTimer > 63 && rainbowRun_isRunnerReady == 1 && (GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE))) {
                        rainbowRun_isRunStarted = 1;
                        rainbowRun_isHitOff = 0;
                        GMesCreate(GMES_MES_TIMER, 60, 160, 24);
                        GMesTimerValueSet(60);
                    }
                    rainbowRun_startTimer++;
                } else if (rainbowRun_isTimerStopped == 0) {
                    GMesTimerValueSet(rainbowRun_timeLeft / 30);
                    if (--rainbowRun_timeLeft == 0 && rainbowRun_isRunOver != 1) {
                        rainbowRun_isHitOff = 1;
                        rainbowRun_result = RESULT_TIME_UP;
                        rainbowRun_isRunOver = 1;
                        HuAudSeqFadeOut(40);
                    }
                }
            }
            if (rainbowRun_isFinishShown == 0 && rainbowRun_isGoalReached == 1) {
                switch (rainbowRun_result) {
                    case RESULT_FELL:
                    case RESULT_TIME_UP:
                        HuAudSeqFadeOut(45);
                        break;
                    case RESULT_GOAL:
                        HuAudSeqFadeOut(60);
                        break;
                }
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                rainbowRun_isFinishShown = 1;
            }
            if (rainbowRun_isRunOver == 1) {
                MgPlayStatFinishSet();
            }
            break;
        case MG_PLAY_END:
            if (rainbowRun_isResultReady == 0) {
                if (rainbowRun_result == RESULT_GOAL) {
                    gPlayers[rainbowRun_playerNos[0]].coins_mg_bonus += 10;
                } else {
                    for (i = 1; i < 4; i++) {
                        gPlayers[rainbowRun_playerNos[i]].coins_mg_bonus += 10;
                    }
                }
                rainbowRun_isWindOff = 1;
                if (rainbowRun_isWindSound == 1) {
                    HuAudFXStop(rainbowRun_windSound);
                }
                if (rainbowRun_isGoalReached != 1) {
                    GMesCreate(GMES_MES_FINISH_A);
                    GMesTimerEnd();
                }
                rainbowRun_isResultReady = 1;
            } else {
                rainbowRun_isEndMessageShown = 1;
                isReady = (rainbowRun_isGoalReached != 1) ? 1 : (rainbowRun_isGoalCameraDone == 1);
                if (isReady == 1 && (GMesStatGet() == 0 || (GMesStatGet() & GMES_STAT_DONE))) {
                    rainbowRun_isResultShown = 1;
                    switch (rainbowRun_result) {
                        case RESULT_FELL:
                            GMesCreate(GMES_MES_WINNERS_3, gPlayers[rainbowRun_playerNos[1]].character, gPlayers[rainbowRun_playerNos[2]].character, gPlayers[rainbowRun_playerNos[3]].character);
                            rainbowRun_endTime = 168;
                            PlayMusic(82);
                            break;
                        case RESULT_TIME_UP:
                            GMesCreate(GMES_MES_WINNERS_3, gPlayers[rainbowRun_playerNos[1]].character, gPlayers[rainbowRun_playerNos[2]].character, gPlayers[rainbowRun_playerNos[3]].character);
                            rainbowRun_endTime = 168;
                            PlayMusic(82);
                            MgPlayerMotionForce(MgPlayerObjs[0], MOTION_LOSE);
                            MgPlayerMotionUpdate(MgPlayerObjs[0]);
                            CharVoicePlay(CharFileNoTbl[gPlayers[rainbowRun_playerNos[0]].character].motionDir | 0x56);
                            data->angle = 0.0f;
                            data->speed = 0.0f;
                            break;
                        case RESULT_GOAL:
                            GMesCreate(GMES_MES_WINNER, gPlayers[rainbowRun_playerNos[0]].character);
                            rainbowRun_endTime = 120;
                            PlayMusic(81);
                            break;
                    }
                    MgPlayStatExitSet();
                    rainbowRun_endTimer = 0;
                    rainbowRun_isEndTimerOn = 1;
                    rainbowRun_resultTimer = 0;
                }
            }
            break;
        case MG_PLAY_LEAVE:
            if (rainbowRun_isResultSoundDone == 0) {
                switch (rainbowRun_result) {
                    case RESULT_FELL:
                    case RESULT_TIME_UP:
                        if (rainbowRun_resultTimer > 90) {
                            rainbowRun_isResultSoundDone = 1;
                        }
                        break;
                    case RESULT_GOAL:
                        if (rainbowRun_resultTimer == 56) {
                            CharFXPlayPlayer(0x103, rainbowRun_playerNos[0]);
                        }
                        if (rainbowRun_resultTimer > 77) {
                            rainbowRun_isResultSoundDone = 1;
                        }
                        break;
                }
                rainbowRun_resultTimer++;
            }
            if (rainbowRun_isFadeStarted != 1) {
                if (rainbowRun_endTimer > rainbowRun_endTime) {
                    InitFadeOut(0, 20);
                    rainbowRun_isFadeStarted = 1;
                }
            } else if (WipeStatGet() == 0) {
                HuAudSeqFadeOut(40);
                GMesGlyphKill();
                omOvlReturnEx(1);
            }
            break;
    }
    if (rainbowRun_isEndTimerOn == 1) {
        rainbowRun_endTimer++;
    }
}
