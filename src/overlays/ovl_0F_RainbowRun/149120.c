/*
 * Rainbow Run, the three players on the clouds: they fly along a path with six points and throw cannonballs.
 * The cannonballs are here too.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "game/pause.h"
#include "overlays/ovl_0F.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/mgplayer_defs.h"
#include "libfuncs.h"

/* motions of a player on a cloud */
enum {
    CLOUD_MOTION_IDLE = 0,
    CLOUD_MOTION_LOSE = 1,
    CLOUD_MOTION_WIN = 2,
    CLOUD_MOTION_THROW = 3
};

extern Vec rainbowRun_pathPoints[6]; // points on the paths of the clouds
extern s8 rainbowRun_isPointUsed[4][8]; // set for the first point of each path, never read
extern s8 rainbowRun_ballSoundDone[4]; // the sound of the throw has been played
extern s8 rainbowRun_paths[][4]; // points of each path of a cloud
extern f32 rainbowRun_curveValues[4]; // one coordinate of the points of a curve
extern f32 rainbowRun_curveTimes[4]; // times of the points of a curve
extern s16 rainbowRun_ballModels[8]; // models and effects of the first cannonball, the others use them too
extern s16 rainbowRun_cloudModels[3]; // models of the first cloud, the others copy them
extern CloudPlayer rainbowRun_clouds[3]; // the players on the clouds
extern s8 rainbowRun_pathOfs; // 0 or 3, picks one of the two sets of paths
extern s8 rainbowRun_cloudPaths[3]; // path of each cloud, in random order
void rainbowRun_BallMain(omObjData *obj);
void rainbowRun_CloudMain(omObjData *obj);

/* a cannonball hits one of the cloud players. obj is the cannonball, so the first test never skips a player. */
s8 rainbowRun_BallCloudHitCheck(omObjData *obj) {
    omObjData *other;
    CloudPlayer *cloud;
    f32 dx;
    f32 dy;
    f32 dz;
    s8 hit = 0;
    s8 i;

    for (i = 0; i < 3; i++) {
        other = rainbowRun_cloudObjs[i];
        if (other == obj) {
            continue;
        }
        if (other == NULL) {
            continue;
        }
        dx = obj->trans.x - other->trans.x;
        dy = obj->trans.y - other->trans.y;
        dz = obj->trans.z - other->trans.z;
        if (dx * dx + dy * dy + dz * dz < 12100.0f) {
            cloud = (CloudPlayer *)((MgPlayerData *)other->data)->gameWork;
            cloud->hitTime = 50;
            omVibrate(cloud->player, 30, 0, 30);
            hit = 1;
            break;
        }
    }
    return hit;
}

// Sets the start values of the cannonballs, and gives each cloud a path at random.
void rainbowRun_BallWorkInit(void) {
    s16 i;
    s16 a;
    s16 b;
    s8 temp;
    u32 seed;

    for (i = 0; i < 3; i++) {
        rainbowRun_balls[i].active = 0;
    }
    for (i = 0; i < 8; i++) {
        rainbowRun_ballModels[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        rainbowRun_cloudModels[i] = -1;
    }
    rainbowRun_RandNext();
    rainbowRun_RandNext();
    for (i = 0; i < 3; i++) {
        rainbowRun_cloudPaths[i] = i;
    }
    for (i = 0; i < 10; i++) {
        seed = rainbowRun_RandNext();
        a = seed % 3;
        b = (seed >> 16) % 3;
        temp = rainbowRun_cloudPaths[b];
        rainbowRun_cloudPaths[b] = rainbowRun_cloudPaths[a];
        rainbowRun_cloudPaths[a] = temp;
    }
    if (rainbowRun_RandNext() & 1) {
        rainbowRun_pathOfs = 0;
    } else {
        rainbowRun_pathOfs = 3;
    }
}

/* throw a cannonball in the direction that the cloud player looks, as far as the runner is away */
void rainbowRun_BallThrow(omObjData *obj) {
    CloudBall *ball = (CloudBall *)((MgItemWork *)obj->data)->work;
    omObjData *cloud = rainbowRun_cloudObjs[ball->no];
    f32 dx;
    f32 dz;
    s16 i;

    for (i = 0; i < 3; i++) {
        if (obj != NULL) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    ball->velY = 0.0f;
    ball->timer = 0;
    ball->angle = cloud->rot.y;
    ball->dir.x = sindf(ball->angle);
    ball->dir.y = 0.0f;
    ball->dir.z = cosdf(ball->angle);
    ball->pos.x = cloud->trans.x;
    ball->pos.y = cloud->trans.y;
    ball->pos.z = cloud->trans.z;
    ball->pos.x += ball->dir.x * 50.0f;
    ball->pos.y += 80.0f;
    ball->pos.z += ball->dir.z * 50.0f;
    obj->trans.x = ball->pos.x;
    obj->trans.y = ball->pos.y;
    obj->trans.z = ball->pos.z;
    dx = ball->pos.x - MgPlayerObjs[0]->trans.x;
    dz = ball->pos.z - MgPlayerObjs[0]->trans.z;
    ball->speed = sqrtf(dx * dx + dz * dz) / 16.0f;
    HmfSprFrameSet(ball->effects[0], 0);
    Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    ball->isFlying = 1;
}

/* move a cannonball until it hits the rainbow or a cloud player, or is far below */
void rainbowRun_BallFly(omObjData *obj) {
    MgPlayerData *player = MgPlayerObjs[0]->data;
    CloudBall *ball = (CloudBall *)((MgItemWork *)obj->data)->work;
    f32 x;
    s16 i;
    s8 hitRainbow;

    if (ball != NULL) {
        for (i = 0; i < 3; i++) {
            ((f32 *)&ball->pos)[i] += ((f32 *)&ball->dir)[i] * ball->speed;
        }
    }
    ball->pos.y += ball->velY + 108.0f;
    obj->trans.x = ball->pos.x;
    obj->trans.y = ball->pos.y;
    obj->trans.z = ball->pos.z;
    ball->velY -= 10.0f;
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(obj->model[i], ball->pos.x, ball->pos.y, ball->pos.z);
    }
    hitRainbow = 0;
    if (obj->trans.y < -650.0f) {
        HuAudFXPlayPlayerChecked(0x18B, ball->player);
        HuAudFXPlay(0x18D);
        ball->active = 0;
        ball->isFlying = 0;
        ball->timer = 0;
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        HmfSprFrameSet(ball->effects[2], 0);
        Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
        hitRainbow = 0;
        Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
        obj->trans.x = obj->trans.y = obj->trans.z = 1000.0f;
    }
    x = rainbowRun_windForce.x * 70.0f * cosdf((obj->trans.z - -1100.0f + 2500.0f) * 90.0 / 5000.0) + rainbowRun_railSwayX;
    if (obj->trans.x < x + 75.0f && obj->trans.x > x + -75.0f && obj->trans.y < -30.0f && obj->trans.y > -125.0) {
        hitRainbow = 1;
    }
    if (hitRainbow == 1 || rainbowRun_BallCloudHitCheck(obj) == 1) {
        HuAudFXPlayPlayerChecked(0x18B, ball->player);
        HuAudFXPlay(0x18D);
        ball->active = 0;
        ball->isFlying = 0;
        ball->timer = 0;
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        HmfSprFrameSet(ball->effects[2], 0);
        Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
        if (hitRainbow == 1) {
            if (rainbowRun_isRunnerFalling == 0) {
                omVibrate(player->playerNo, 2, 2, 20);
            }
            rainbowRun_isShaking = 1;
            rainbowRun_shakeTimer = 0;
        }
        obj->trans.x = obj->trans.y = obj->trans.z = 1000.0f;
    }
}

// Runs a cannonball each frame.
void rainbowRun_BallMain(omObjData *obj) {
    CloudBall *ball = (CloudBall *)((MgItemWork *)obj->data)->work;
    s32 no = ball->no;

    if (ball->active == 1) {
        if (ball->isFlying == 0) {
            if (ball->timer > 14) {
                rainbowRun_ballSoundDone[no] = 0;
                rainbowRun_BallThrow(obj);
                return;
            }
        } else {
            if (rainbowRun_ballSoundDone[ball->no] == 0) {
                HuAudFXPlayPlayerChecked(0x18A, ball->player);
                rainbowRun_ballSoundDone[ball->no] = 1;
            }
            rainbowRun_BallFly(obj);
        }
        ball->timer++;
    }
}

// Loads a cannonball and its effects.
void rainbowRun_BallCreate(omObjData *obj, s16 no, s16 player) {
    MgItemWork *work;
    s16 effects[3];
    void *file;
    u16 effect;
    s16 i;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgItemWork));
    work = obj->data;
    if (rainbowRun_ballModels[0] < 0) {
        obj->model[0] = ModelRead(0x1F0006, 0x2B9);
        rainbowRun_ballModels[0] = obj->model[0];
        obj->model[1] = ModelRead2(1, 0x6B9);
        rainbowRun_ballModels[1] = obj->model[1];
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        obj->model[0] = Hu3DModelLink(rainbowRun_ballModels[0]);
        obj->model[1] = Hu3DModelLink(rainbowRun_ballModels[1]);
    }
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    MgObjSpriteModelAdd(obj, 2, 0x10, 0x289, 8);
    if (rainbowRun_ballModels[2] < 0) {
        file = DataRead(0x11);
        effect = HmfSprModelCreate(file, 0x1EB9, 8);
        HuMemMemoryFreePerm(file);
        obj->model[3] = HmfSprData[effect].model;
        effects[0] = effect;
        rainbowRun_ballModels[2] = effect;
    } else {
        effect = HmfSprModelCreate((void *)-1, 0x1EB9, 8);
        HmfSprData[effect].texture = HmfSprData[rainbowRun_ballModels[2]].texture;
        obj->model[3] = HmfSprData[effect].model;
        effects[0] = effect;
    }
    HmfModelObjAttrSet(obj->model[3], 0x70000000, 0x70000000);
    HmfSprAttrChange(effects[0], HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    Hu3DModelScaleSet(obj->model[3], 3.5f, 3.5f, 3.5f);
    Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    if (rainbowRun_ballModels[3] < 0) {
        file = DataRead(0x10);
        effect = HmfSprModelCreate(file, 0x1EB9, 8);
        HuMemMemoryFreePerm(file);
        HmfSprAlphaSet(effect, 150);
        obj->model[4] = HmfSprData[effect].model;
        effects[1] = effect;
        rainbowRun_ballModels[3] = effect;
    } else {
        effect = HmfSprModelCreate((void *)-1, 0x1EB9, 8);
        HmfSprAlphaSet(effect, 150);
        HmfSprData[effect].texture = HmfSprData[rainbowRun_ballModels[3]].texture;
        obj->model[4] = HmfSprData[effect].model;
        effects[1] = effect;
    }
    HmfModelObjAttrSet(obj->model[4], 0x70000000, 0x70000000);
    HmfSprAttrChange(effects[1], HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    Hu3DModelScaleSet(obj->model[4], 11.0f, 11.0f, 11.0f);
    Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    if (rainbowRun_ballModels[4] < 0) {
        file = DataRead(0x11);
        effect = HmfSprModelCreate(file, 0x1EB9, 8);
        HuMemMemoryFreePerm(file);
        obj->model[5] = HmfSprData[effect].model;
        effects[2] = effect;
        rainbowRun_ballModels[4] = effect;
    } else {
        effect = HmfSprModelCreate((void *)-1, 0x1EB9, 8);
        HmfSprData[effect].texture = HmfSprData[rainbowRun_ballModels[4]].texture;
        obj->model[5] = HmfSprData[effect].model;
        effects[2] = effect;
    }
    HmfModelObjAttrSet(obj->model[5], 0x70000000, 0x70000000);
    HmfSprAttrChange(effects[2], HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    Hu3DModelScaleSet(obj->model[5], 5.0f, 5.0f, 5.0f);
    Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->trans.x = obj->trans.y = obj->trans.z = 1000.0f;
    }
    work->unk44 = 0.1f;
    work->radius = 18.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->type = 7;
    work->timer = 0;
    work->lifeTime = 0;
    work->active = 1;
    rainbowRun_balls[no].active = 0;
    rainbowRun_balls[no].no = no;
    rainbowRun_balls[no].player = player;
    rainbowRun_balls[no].isFlying = 0;
    rainbowRun_balls[no].timer = 0;
    for (i = 0; i < 3; i++) {
        rainbowRun_balls[no].effects[i] = effects[i];
    }
    work->work = (s32 *)&rainbowRun_balls[no];
    obj->func = rainbowRun_BallMain;
}

// Loads the cannonball of the first cloud.
void rainbowRun_Ball1Init(omObjData *obj) {
    rainbowRun_BallCreate(obj, 0, rainbowRun_playerNos[1]);
}

// Loads the cannonball of the second cloud.
void rainbowRun_Ball2Init(omObjData *obj) {
    rainbowRun_BallCreate(obj, 1, rainbowRun_playerNos[2]);
}

// Loads the cannonball of the third cloud.
void rainbowRun_Ball3Init(omObjData *obj) {
    rainbowRun_BallCreate(obj, 2, rainbowRun_playerNos[3]);
}

// Turns a player on a cloud with the stick, throws, and places the cloud.
void rainbowRun_CloudPlayerUpdate(omObjData *obj) {
    CloudPlayer *cloud = (CloudPlayer *)((MgPlayerData *)obj->data)->gameWork;
    f32 stickX = 0.0f;
    f32 stickY = 0.0f;
    f32 angle = 0.0f;
    f32 diff;
    f32 dx;
    f32 dz;

    cloud->isLocked = 0;
    if (cloud->hitTime != 0) {
        if (cloud->hitTime & 1) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        cloud->hitTime--;
        cloud->isLocked = 1;
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    }
    if (cloud->isBobbingUp == 1) {
        cloud->bob++;
        if (cloud->bob > 8) {
            cloud->isBobbingUp = 0;
        }
    } else {
        cloud->bob--;
        if (cloud->bob < -8) {
            cloud->isBobbingUp = 1;
        }
    }
    if (mgPlayStat != MG_PLAY_GAME) {
        cloud->isLocked = 1;
    }
    if (rainbowRun_isHitOff == 1) {
        cloud->isLocked = 1;
    }
    if (cloud->isLocked == 0) {
        stickX = HuPadStkX[cloud->port];
        stickY = HuPadStkY[cloud->port];
    }
    if (rainbowRun_isGoalReached == 0) {
        f32 squareX = stickX * stickX;

        diff = squareX + stickY * stickY;
        if (diff > 100.0f) {
            angle = atan2df(stickX, -stickY);
            if (cloud->direction < 0.0f) {
                cloud->direction += 360.0f;
            } else if (cloud->direction >= 360.0f) {
                cloud->direction -= 360.0f;
            }
            if (angle < 0.0f) {
                angle += 360.0f;
            } else if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            if (angle >= cloud->direction) {
                if (angle < cloud->direction + 180.0f) {
                    diff = angle - cloud->direction;
                    if (diff < 10.0f) {
                        cloud->direction += diff;
                    } else {
                        cloud->direction += 10.0f;
                    }
                } else {
                    diff = cloud->direction + 360.0f - angle;
                    if (diff < 10.0f) {
                        cloud->direction -= diff;
                    } else {
                        cloud->direction -= 10.0f;
                    }
                }
            } else {
                if (angle > cloud->direction - 180.0f) {
                    diff = cloud->direction - angle;
                    if (diff < 10.0f) {
                        cloud->direction -= diff;
                    } else {
                        cloud->direction -= 10.0f;
                    }
                } else {
                    diff = angle + 360.0f - cloud->direction;
                    if (diff < 10.0f) {
                        cloud->direction += diff;
                    } else {
                        cloud->direction += 10.0f;
                    }
                }
            }
        }
        if (cloud->direction < 0.0f) {
            cloud->direction += 360.0f;
        } else if (cloud->direction >= 360.0f) {
            cloud->direction -= 360.0f;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        obj->rot.y = cloud->direction;
    } else {
        cloud->direction = 0.0f;
        obj->rot.y = cloud->direction;
    }
    if (cloud->isDone != 1 && rainbowRun_isResultShown == 1) {
        switch (rainbowRun_result) {
            case RESULT_FELL:
                Hu3DMotionCopy(obj->model[0], obj->motion[CLOUD_MOTION_WIN]);
                CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x51);
                HuPadStkX[cloud->port] = 0;
                HuPadStkY[cloud->port] = 0;
                cloud->direction = 0.0f;
                cloud->spin = 0.0f;
                cloud->isDone = 1;
                obj->rot.y = 0.0f;
                break;
            case RESULT_TIME_UP:
                Hu3DMotionCopy(obj->model[0], obj->motion[CLOUD_MOTION_WIN]);
                CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x51);
                HuPadStkX[cloud->port] = 0;
                HuPadStkY[cloud->port] = 0;
                cloud->direction = 0.0f;
                cloud->spin = 0.0f;
                cloud->isDone = 1;
                obj->rot.y = 0.0f;
                break;
            case RESULT_GOAL:
                Hu3DMotionCopy(obj->model[0], obj->motion[CLOUD_MOTION_LOSE]);
                switch ((u32)CharFileNoTbl[gPlayers[cloud->player].character].motionDir) {
                    case 0x20000:
                        CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x56);
                        break;
                    case 0x30000:
                        CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x57);
                        break;
                    case 0x40000:
                        CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x56);
                        break;
                    case 0x50000:
                        CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x59);
                        break;
                    case 0x60000:
                        CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x57);
                        break;
                    default:
                        CharVoicePlay(CharFileNoTbl[gPlayers[cloud->player].character].motionDir | 0x55);
                        break;
                }
                HuPadStkX[cloud->port] = 0;
                HuPadStkY[cloud->port] = 0;
                cloud->direction = 0.0f;
                cloud->spin = 0.0f;
                cloud->isDone = 1;
                obj->rot.y = 0.0f;
                break;
        }
    }
    if (rainbowRun_isGoalReached == 1 || MgPlayerObjs[0]->trans.y <= -600.0f) {
        HuPadStkX[cloud->port] = 0;
        HuPadStkY[cloud->port] = 0;
        cloud->direction = 0.0f;
        cloud->spin = 0.0f;
        obj->rot.y = 0.0f;
    }
    obj->rot.y += cloud->spin;
    obj->rot.y -= (s32)(obj->rot.y / 360.0f) * 360.0f;
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    dx = sindf(obj->rot.y) * 30.0f;
    dz = cosdf(obj->rot.y) * 30.0f;
    obj->trans.x = cloud->offset.x + cloud->pos.x;
    obj->trans.y = cloud->offset.y + cloud->pos.y + cloud->bob / 2.0f;
    obj->trans.z = cloud->offset.z + cloud->pos.z;
    Hu3DModelPosSet(obj->model[1], dx + obj->trans.x, obj->trans.y - 80.0f + cloud->bob / 2.0f, dz + obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    if (cloud->isLocked == 0 && (HuPadBtnDown[cloud->port] & A_BUTTON)) {
        if (rainbowRun_balls[cloud->no].active == 0) {
            rainbowRun_balls[cloud->no].active = 1;
            Hu3DMotionCopy(obj->model[0], obj->motion[CLOUD_MOTION_THROW]);
        }
    }
}

/* position on a closed path through four points */
Vec rainbowRun_CloudPathPosGet(s8 path, s16 point, f32 time) {
    s16 points[4];
    Vec pos;
    s8 i;

    points[0] = point - 1 >= 0 ? point - 1 : point + 3;
    points[1] = point;
    points[2] = point + 1 < 4 ? point + 1 : point - 3;
    points[3] = point + 2 < 4 ? point + 2 : point - 2;
    rainbowRun_curveTimes[0] = 0.0f;
    rainbowRun_curveTimes[1] = 240.0f;
    rainbowRun_curveTimes[2] = 480.0f;
    rainbowRun_curveTimes[3] = 720.0f;
    for (i = 0; i < 4; i++) {
        rainbowRun_curveValues[i] = rainbowRun_pathPoints[rainbowRun_paths[path][points[i]]].x;
    }
    pos.x = HuCurveInterp(rainbowRun_curveValues, rainbowRun_curveTimes, time + 240.0f);
    for (i = 0; i < 4; i++) {
        rainbowRun_curveValues[i] = rainbowRun_pathPoints[rainbowRun_paths[path][points[i]]].y;
    }
    pos.y = HuCurveInterp(rainbowRun_curveValues, rainbowRun_curveTimes, time + 240.0f);
    for (i = 0; i < 4; i++) {
        rainbowRun_curveValues[i] = rainbowRun_pathPoints[rainbowRun_paths[path][points[i]]].z;
    }
    pos.z = HuCurveInterp(rainbowRun_curveValues, rainbowRun_curveTimes, time + 240.0f);
    return pos;
}

// Moves a cloud along its path. A computer player aims at the runner and throws.
void rainbowRun_CloudMain(omObjData *obj) {
    CloudPlayer *cloud = (CloudPlayer *)((MgPlayerData *)obj->data)->gameWork;
    f32 angle;
    f32 direction;
    s8 canShoot;
    s32 isOutside;
    f32 dx;
    f32 dz;
    Vec pos;

    pos = rainbowRun_CloudPathPosGet(rainbowRun_cloudPaths[cloud->no] + rainbowRun_pathOfs, cloud->pathPoint, cloud->pathTime);
    cloud->pos.x = pos.x;
    cloud->pos.y = pos.y;
    cloud->pos.z = pos.z;
    if (rainbowRun_isGoalReached == 0 && MgPlayerObjs[0]->trans.y > -600.0f && rainbowRun_isRunnerReady == 1 && rainbowRun_isCloudPushed == 0) {
        if (cloud->waitTime > 45) {
            cloud->pathTime += 1.5f;
        } else {
            cloud->waitTime++;
        }
        if (cloud->pathTime > 240.0f) {
            cloud->pathTime = 0.0f;
            cloud->waitTime = 0;
            cloud->pathPoint += 1.0f;
            if (cloud->pathPoint >= 4.0f) {
                cloud->pathPoint = 0.0f;
            }
        }
    }
    cloud->spin = 0.0f;
    cloud->spin += 0.0f;
    if (cloud->spin < 0.0f) {
        cloud->spin += 360.0f;
    }

    if (gPlayers[cloud->player].flags & PLAYER_IS_CPU) {
        cloud->buttons = 0;
        dx = MgPlayerObjs[0]->trans.x - obj->trans.x;
        dz = MgPlayerObjs[0]->trans.z - obj->trans.z;
        angle = atan2df(dz, dx);
        angle -= (s32)(angle / 360.0f) * 360.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (cloud->aimTimer++ > cloud->aimDelay) {
            cloud->aimDelay = guRandom() % 30;
            switch (gPlayers[cloud->player].cpu_difficulty) {
                case 0:
                    cloud->cpuError = guRandom() % 52 - 26;
                    break;
                case 1:
                    cloud->cpuError = guRandom() % 44 - 22;
                    break;
                case 2:
                    cloud->cpuError = guRandom() % 36 - 18;
                    break;
                case 3:
                    cloud->cpuError = guRandom() % 30 - 15;
                    break;
            }
            cloud->aimTimer = 0;
        }
        if (rainbowRun_isGoalReached == 0) {
            direction = angle + cloud->spin + cloud->cpuError;
            direction -= (s32)(direction / 360.0f) * 360.0f;
            if (direction < 0.0f) {
                direction += 360.0f;
            }
            cloud->cpuDirection = direction;
        } else {
            cloud->cpuDirection = 0.0f;
        }
        isOutside = 0;
        if (obj->trans.x > 50.0f) {
            isOutside = 1;
        } else if (obj->trans.x < -50.0f) {
            isOutside = 1;
        }
        canShoot = isOutside;
        if (canShoot == 1 && cloud->shotTimer > cloud->shotDelay) {
            cloud->buttons |= A_BUTTON;
            cloud->shotTimer = 0;
            switch (gPlayers[cloud->player].cpu_difficulty) {
                case 0:
                    cloud->shotDelay = guRandom() % 160 + 160;
                    break;
                case 1:
                    cloud->shotDelay = guRandom() % 120 + 120;
                    break;
                case 2:
                    cloud->shotDelay = guRandom() % 100 + 100;
                    break;
                case 3:
                    cloud->shotDelay = guRandom() % 60 + 60;
                    break;
            }
        }
        cloud->shotTimer++;
        if (HuPadBtn[cloud->port] & START_BUTTON) {
            cloud->buttons |= START_BUTTON;
        }
        HuPadBtn[cloud->port] = cloud->buttons;
        HuPadBtnDown[cloud->port] = cloud->buttons & (cloud->buttons ^ cloud->oldButtons);
        cloud->oldButtons = cloud->buttons;
        if (cloud->cpuDirection < 0.0f) {
            HuPadStkX[cloud->port] = 0;
            HuPadStkY[cloud->port] = 0;
        } else {
            HuPadStkX[cloud->port] = cosdf(cloud->cpuDirection) * 80.0f;
            HuPadStkY[cloud->port] = -sindf(cloud->cpuDirection) * 80.0f;
        }
    }
    rainbowRun_CloudPlayerUpdate(obj);
}

// Loads a player on a cloud.
void rainbowRun_CloudCreate(omObjData *obj, u32 dir, s32 file, u16 player, f32 x, f32 y, f32 z, u16 no) {
    MgPlayerData *data;
    CloudPlayer *cloud;
    s16 i;

    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->gameWork = (s32)&rainbowRun_clouds[no];
    cloud = (CloudPlayer *)data->gameWork;
    data->motionLockF = 0;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->airSpeedScale = 0.5f;
    data->throwScale = 1.0f;
    data->cameraYaw = 0;
    MgPlayerRadiusSet(obj, 70.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    cloud->port = gPlayers[player].port;
    cloud->player = player;
    cloud->unk20 = cloud->unk24 = 0.0f;
    cloud->no = no;
    cloud->bob = guRandom() % 8;
    cloud->isBobbingUp = 1;
    cloud->isLocked = 0;
    cloud->unk97 = 0;
    cloud->path = 0;
    cloud->shotTimer = 0;
    cloud->unk99 = 0;
    cloud->unk70 = 0;
    cloud->isDone = 0;
    cloud->spin = 0.0f;
    cloud->pathPoint = 0.0f;
    cloud->pathTime = 0.0f;
    cloud->pos.x = 0.0f;
    cloud->pos.y = 0.0f;
    cloud->pos.z = 0.0f;
    cloud->cpuError = 0.0f;
    cloud->aimTimer = 0;
    cloud->aimDelay = guRandom() % 30;
    if (gPlayers[cloud->player].flags & PLAYER_IS_CPU) {
        switch (gPlayers[cloud->player].cpu_difficulty) {
            case 0:
                cloud->cpuError = guRandom() % 52 - 26;
                break;
            case 1:
                cloud->cpuError = guRandom() % 44 - 22;
                break;
            case 2:
                cloud->cpuError = guRandom() % 36 - 18;
                break;
            case 3:
                cloud->cpuError = guRandom() % 30 - 15;
                break;
        }
        switch (gPlayers[cloud->player].cpu_difficulty) {
            case 0:
                cloud->shotDelay = guRandom() % 180 + 200;
                break;
            case 1:
                cloud->shotDelay = guRandom() % 160 + 180;
                break;
            case 2:
                cloud->shotDelay = guRandom() % 120 + 160;
                break;
            case 3:
                cloud->shotDelay = guRandom() % 100 + 140;
                break;
        }
    }
    cloud->unk97 = 1;
    cloud->path = rainbowRun_cloudPaths[no];
    rainbowRun_isPointUsed[cloud->path][0] = 1;
    obj->model[0] = ModelRead3(dir | file, 0x2B9);
    if (rainbowRun_cloudModels[0] < 0) {
        obj->model[1] = ModelRead3(0x1F0001, 0x2B9);
        rainbowRun_cloudModels[0] = obj->model[1];
    } else {
        obj->model[1] = Hu3DModelLink(rainbowRun_cloudModels[0]);
    }
    MotionRead(obj, CLOUD_MOTION_IDLE, dir | 0x5E);
    MotionRead(obj, CLOUD_MOTION_THROW, dir | 0x5F);
    MotionRead(obj, CLOUD_MOTION_WIN, dir | 0x51);
    switch (dir) {
        case 0x20000:
            MotionRead(obj, CLOUD_MOTION_LOSE, dir | 0x56);
            break;
        case 0x30000:
            MotionRead(obj, CLOUD_MOTION_LOSE, dir | 0x57);
            break;
        case 0x40000:
            MotionRead(obj, CLOUD_MOTION_LOSE, dir | 0x56);
            break;
        case 0x50000:
            MotionRead(obj, CLOUD_MOTION_LOSE, dir | 0x59);
            break;
        case 0x60000:
            MotionRead(obj, CLOUD_MOTION_LOSE, dir | 0x57);
            break;
        default:
            MotionRead(obj, CLOUD_MOTION_LOSE, dir | 0x55);
            break;
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[CLOUD_MOTION_IDLE]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    cloud->direction = 0.0f;
    cloud->unk92 = 0;
    for (i = 0; i < 8; i++) {
        cloud->unk80[i] = 0;
        cloud->unk88[i] = 0;
    }
    cloud->cpuDirection = -1.0f;
    cloud->buttons = 0;
    cloud->oldButtons = 0;
    cloud->hitTime = 0;
    cloud->pos.x = x;
    cloud->pos.y = y;
    cloud->pos.z = z;
    cloud->offset.x = 0.0f;
    cloud->offset.y = 0.0f;
    cloud->offset.z = 0.0f;
    cloud->waitTime = 0;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], x, y + 80.0f, z + 30.0f);
    obj->func = rainbowRun_CloudMain;
}

// Loads the first cloud player.
void rainbowRun_Cloud1Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[rainbowRun_playerNos[1]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[rainbowRun_playerNos[1]].character].model[0];

    rainbowRun_CloudCreate(obj, dir, file, rainbowRun_playerNos[1], rainbowRun_pathPoints[rainbowRun_cloudPaths[0] + rainbowRun_pathOfs].x, rainbowRun_pathPoints[rainbowRun_cloudPaths[0] + rainbowRun_pathOfs].y, rainbowRun_pathPoints[rainbowRun_cloudPaths[0] + rainbowRun_pathOfs].z, 0);
}

// Loads the second cloud player.
void rainbowRun_Cloud2Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[rainbowRun_playerNos[2]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[rainbowRun_playerNos[2]].character].model[0];

    rainbowRun_CloudCreate(obj, dir, file, rainbowRun_playerNos[2], rainbowRun_pathPoints[rainbowRun_cloudPaths[1] + rainbowRun_pathOfs].x, rainbowRun_pathPoints[rainbowRun_cloudPaths[1] + rainbowRun_pathOfs].y, rainbowRun_pathPoints[rainbowRun_cloudPaths[1] + rainbowRun_pathOfs].z, 1);
}

// Loads the third cloud player.
void rainbowRun_Cloud3Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[rainbowRun_playerNos[3]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[rainbowRun_playerNos[3]].character].model[0];

    rainbowRun_CloudCreate(obj, dir, file, rainbowRun_playerNos[3], rainbowRun_pathPoints[rainbowRun_cloudPaths[2] + rainbowRun_pathOfs].x, rainbowRun_pathPoints[rainbowRun_cloudPaths[2] + rainbowRun_pathOfs].y, rainbowRun_pathPoints[rainbowRun_cloudPaths[2] + rainbowRun_pathOfs].z, 2);
}
