/*
 * Rainbow Run, the stage: the rainbow, which bends and sways under the runner, the wind and the
 * leaves.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "game/mgplayer_defs.h"
#include "overlays/ovl_0F.h"
#include "libfuncs.h"

extern s16 *rainbowRun_rainbowVtx; // copy of the vertices of the rainbow, never read
extern f32 rainbowRun_windPower; // strength of the wind
extern f32 rainbowRun_lastRailX; // railX in the last frame
extern f32 rainbowRun_railStep; // how far the rainbow has moved to the side
extern f32 rainbowRun_swayX; // how far the rainbow sways to the side
extern f32 rainbowRun_bounceTimer; // counts for the bouncing of the rainbow
extern s8 rainbowRun_swayDir; // 0 sways to the right, 1 to the left
extern s8 rainbowRun_isGoalMotionSet; // the motions for the goal are set
extern s8 rainbowRun_isWindFading; // the sound of the wind becomes quieter
extern s8 rainbowRun_windVolume; // volume of the wind
extern s8 rainbowRun_isWindBlowing; // the wind blows
extern s8 rainbowRun_isWindPaused; // pause between two winds
extern s8 rainbowRun_windDir; // wind direction, or WIND_NONE
extern s8 rainbowRun_lastWindDir; // last wind direction
extern s8 rainbowRun_isWindReady; // the wind has been set up
extern s32 rainbowRun_windTimer; // frames the wind has been blowing
extern s32 rainbowRun_windTime; // frames the wind blows
extern s32 rainbowRun_windPauseTimer; // frames of the pause between two winds
extern s32 rainbowRun_isStageReady; // the camera has passed the start
extern Vec2f rainbowRun_leafPos[4]; // place of the first leaves, and of the others from there
extern s8 rainbowRun_leafState; // 1 the leaves can be seen

void rainbowRun_RainbowBend(omObjData *obj);

// Copies the points of the rainbow.
void rainbowRun_RainbowVtxCopy(s16 model) {
    HmfData *hmf;
    s16 *src;
    s32 size;

    Hu3DModelVtxBufferCopy(model);
    hmf = HmfModelData[model].hmf;
    src = hmf->srcVtx;
    size = hmf->srcVtxNum * 6;
    rainbowRun_rainbowVtx = HuMemAllocTag(size, OM_OBJ_TAG);
    bcopy(src, rainbowRun_rainbowVtx, size);
}

/* sway the rainbow, and bend it down where the runner stands */
void rainbowRun_RainbowBend(omObjData *obj) {
    MgPlayerData *player = MgPlayerObjs[0]->data;
    HmfData *hmf;
    Vtx_tn *src;
    Vtx_tn *dst;
    s16 count;
    s16 i;
    f32 depth;
    f32 dist;
    f32 x;
    f32 railX;

    if (rainbowRun_swayDir == 1) {
        if (omPauseChk() + omAllPauseF == 0 && rainbowRun_isWindOff == 0) {
            rainbowRun_swayX -= 0.6;
        }
        if (rainbowRun_swayX <= -20.0f) {
            rainbowRun_swayDir = 0;
        }
    } else {
        if (omPauseChk() + omAllPauseF == 0 && rainbowRun_isWindOff == 0) {
            rainbowRun_swayX += 0.6;
        }
        if (rainbowRun_swayX >= 20.0f) {
            rainbowRun_swayDir = 1;
        }
    }
    if (player->speed > 0.0f) {
        depth = cosdf(rainbowRun_bounceTimer * 18.0) * 5.0f + 35.0f;
        if (omPauseChk() + omAllPauseF == 0) {
            rainbowRun_bounceTimer += 1.0f;
        }
        if (rainbowRun_bounceTimer >= 20.0f) {
            rainbowRun_bounceTimer = 0.0f;
        }
    } else {
        rainbowRun_bounceTimer = 0.0f;
        depth = 40.0f;
    }
    rainbowRun_railY = 0.0f;
    hmf = HmfModelData[obj->model[1]].hmf;
    src = (Vtx_tn *)hmf->vtx;
    dst = (Vtx_tn *)hmf->vtxBuf[Hu3DBufNo];
    count = hmf->vtxNum;
    for (i = 0; i < count; i++) {
        *dst = *src;
        if (MgPlayerObjs[0]->trans.y >= rainbowRun_railY + -50.0) {
            dist = src->ob[2] - MgPlayerObjs[0]->trans.z;
            if (dist > -500.0f && dist < 500.0f) {
                dst->ob[1] = src->ob[1] + cosdf((dist + 500.0f) * 0.36f) * depth - depth;
            } else {
                dst->ob[1] = src->ob[1];
            }
        }
        dst->ob[0] = src->ob[0] + rainbowRun_windForce.x * 70.0f * cosdf((src->ob[2] + 2500) / 5000.0 * 90.0) + rainbowRun_swayX;
        dst->ob[2] = src->ob[2];
        dst->n[0] = src->n[0];
        dst->n[1] = src->n[1];
        dst->n[2] = src->n[2];
        src++;
        dst++;
    }
    x = rainbowRun_windForce.x * 70.0f * cosdf((MgPlayerObjs[0]->trans.z + 2500.0f) / 5000.0 * 90.0) + rainbowRun_swayX;
    obj->trans.x = x;
    obj->trans.y = 0.0f;
    obj->trans.z = MgPlayerObjs[0]->trans.z;
    Hu3DModelPosSet(obj->model[0], x, 0.0f, MgPlayerObjs[0]->trans.z);
    if (MgPlayerObjs[0]->trans.z < -1150.0f && rainbowRun_isGoalMotionSet == 0) {
        MgPlayerMotionSwap(MgPlayerObjs[0], MG_MOTION_IDLE, MOTION_BALANCE_IDLE);
        MgPlayerMotionSwap(MgPlayerObjs[0], MG_MOTION_WALK, MOTION_BALANCE_WALK);
        MgPlayerMotionSwap(MgPlayerObjs[0], MG_MOTION_RUN, MOTION_BALANCE_RUN);
        MgPlayerMotionForce(MgPlayerObjs[0], MG_MOTION_WALK);
        MgPhysicsInit();
        player->hitFunc = NULL;
        rainbowRun_isGoalMotionSet = 1;
    }
    railX = rainbowRun_windForce.x * 70.0f * cosdf((MgPlayerObjs[0]->trans.z - 500.0f + 2500.0f) * 90.0 / 5000.0) + rainbowRun_swayX;
    rainbowRun_railX = railX;
    rainbowRun_railStep = railX - rainbowRun_lastRailX;
    rainbowRun_lastRailX = railX;
    Hu3DModelPosSet(MgFloorObjs[0]->model[2], rainbowRun_windForce.x * 70.0f * cosdf(15.3f) + rainbowRun_swayX, 0.0f, -1150.0f);
    rainbowRun_railSwayX = rainbowRun_swayX;
    if (MgPlayerObjs[0]->trans.y >= rainbowRun_railY + -100.0 && player->velY != -1.0f) {
        MgPlayerObjs[0]->trans.x += rainbowRun_railStep;
    }
}

/* the wind: when it blows, from where and how strong */
void rainbowRun_WindMain(void) {
    if (rainbowRun_isWindOff == 1) {
        rainbowRun_isWindBlowing = 0;
        rainbowRun_isWindPaused = 0;
        rainbowRun_isWindFading = 1;
        rainbowRun_isWindReady = 0;
    } else if (rainbowRun_isWindReady == 0) {
        rainbowRun_isWindBlowing = 1;
        rainbowRun_isWindPaused = 0;
        rainbowRun_isWindFading = 0;
        rainbowRun_windTimer = 0;
        rainbowRun_windTime = 0;
        rainbowRun_windPauseTimer = 0;
        rainbowRun_isWindReady = 1;
    }
    if (rainbowRun_isWindPaused == 1) {
        if (rainbowRun_windPauseTimer++ > 90) {
            rainbowRun_windTime = guRandom() % 120 / 2 + 30;
            rainbowRun_leafDir = rainbowRun_windDir = guRandom() % 5;
            rainbowRun_windTimer = 0;
            rainbowRun_isWindPaused = 0;
            rainbowRun_isWindBlowing = 1;
        } else {
            rainbowRun_leafDir = rainbowRun_windDir = WIND_NONE;
        }
    }
    if (rainbowRun_isWindBlowing == 1) {
        if (rainbowRun_windTimer++ < rainbowRun_windTime) {
            if (rainbowRun_isWindSound == 0) {
                rainbowRun_windSound = HuAudFXPlay(0x18C);
                rainbowRun_isWindSound = 1;
                rainbowRun_windVolume = 0x60;
                HuAudFXVolSet(rainbowRun_windSound, rainbowRun_windVolume);
                rainbowRun_isWindFading = 0;
            }
            rainbowRun_windPower += 0.012f;
            if (rainbowRun_windPower > 0.4f) {
                rainbowRun_windPower = 0.4f;
            }
        } else {
            rainbowRun_isWindBlowing = 0;
            rainbowRun_isWindPaused = 1;
            rainbowRun_windPauseTimer = 0;
            rainbowRun_leafDir = rainbowRun_windDir = WIND_NONE;
            rainbowRun_isWindFading = 1;
        }
    }
    if (rainbowRun_isWindFading == 1 && rainbowRun_isWindSound == 1) {
        rainbowRun_windVolume -= 3;
        if (rainbowRun_windVolume > 0) {
            HuAudFXVolSet(rainbowRun_windSound, rainbowRun_windVolume);
        } else {
            rainbowRun_windVolume = 0x7F;
            HuAudFXStop(rainbowRun_windSound);
            rainbowRun_windSound = -2;
            rainbowRun_isWindSound = 0;
            rainbowRun_isWindFading = 0;
        }
    }
    rainbowRun_windPower -= 0.006666667f;
    if (rainbowRun_windPower < 0.0f) {
        rainbowRun_windPower = 0.0f;
    }
    if (rainbowRun_windDir != WIND_NONE) {
        rainbowRun_windForce.x = sindf(rainbowRun_windAngles[rainbowRun_windDir]) * rainbowRun_windPower * 5.0f;
        rainbowRun_windForce.y = cosdf(rainbowRun_windAngles[rainbowRun_windDir]) * rainbowRun_windPower * 5.0f;
        rainbowRun_lastWindDir = rainbowRun_windDir;
    } else {
        rainbowRun_windForce.x = sindf(rainbowRun_windAngles[rainbowRun_lastWindDir]) * rainbowRun_windPower * 5.0f;
        rainbowRun_windForce.y = cosdf(rainbowRun_windAngles[rainbowRun_lastWindDir]) * rainbowRun_windPower * 5.0f;
    }
}

// Runs the wind and the camera. Model 0, which is switched off behind the start, does not exist.
void rainbowRun_StageMain(omObjData *obj) {
    if (rainbowRun_isStageReady == 0 && Center.z < 350.0f) {
        rainbowRun_isStageReady = 1;
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (omPauseChk() + omAllPauseF == 0) {
        if (mgPlayStat == MG_PLAY_GAME) {
            rainbowRun_WindMain();
        }
        rainbowRun_CameraUpdate();
    }
}

// Loads the tower at the start and the ring at the goal.
void rainbowRun_StageInit(omObjData *obj) {
    MgObjWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    obj->model[0] = -1;
    obj->model[1] = ModelRead3(0x1F0003, 0x16B9);
    obj->model[2] = ModelRead3(0x1F0004, 0x2B9);
    obj->trans.x = 0.0f;
    obj->trans.y = -1100.0f;
    obj->trans.z = 1450.0f;
    Hu3DModelPosSet(obj->model[1], 0.0f, -1100.0f, 1500.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 50.0f, -1150.0f);
    rainbowRun_BoxMove(obj, 0.0f);
    obj->func = rainbowRun_StageMain;
}

// Runs the rainbow each frame.
void rainbowRun_RainbowMain(omObjData *obj) {
    rainbowRun_RainbowBend(obj);
}

// Loads the rainbow.
void rainbowRun_RainbowInit(omObjData *obj) {
    MgObjWork *work;
    Hu3DGrid *anim;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    obj->model[0] = ModelRead(0x1F0005, 0x6B9);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->model[1] = ModelRead3(0x1F0000, 0x6B9);
    rainbowRun_RainbowVtxCopy(obj->model[1]);
    MgFloorTiltScaleSet(obj, 25.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = MgPlayerObjs[0]->trans.z;
    obj->scale.y = obj->scale.z = 0.0f;
    obj->scale.x = 1.2f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 50.0f, 0.0f);
    anim = &Hu3DGridTbl[HmfModelData[obj->model[0]].gridNo];
    anim->cellW = 500.0f;
    obj->func = rainbowRun_RainbowMain;
}

/* leaves that fly with the wind */
void rainbowRun_LeafMain(omObjData *obj) {
    s16 i;
    f32 alpha;
    u8 opacity;

    if (rainbowRun_leafDir == WIND_NONE) {
        if (rainbowRun_leafState == 1) {
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            rainbowRun_leafState = 0;
        }
        for (i = 0; i < 4; i++) {
            rainbowRun_leafPos[i].x = rainbowRun_leafPos[i].y = 0.0f;
        }
    } else {
        if (rainbowRun_leafState == 0) {
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
            }
            rainbowRun_leafPos[0].x = sindf(rainbowRun_windAngles[rainbowRun_leafDir]) * -1200.0f;
            rainbowRun_leafPos[0].y = cosdf(rainbowRun_windAngles[rainbowRun_leafDir]) * -1200.0f;
            for (i = 1; i < 4; i++) {
                rainbowRun_leafPos[i].x = i * 800.0f * sindf(rainbowRun_windAngles[rainbowRun_leafDir]) + guRandom() % 600 - 300.0f;
                rainbowRun_leafPos[i].y = i * 800.0f * cosdf(rainbowRun_windAngles[rainbowRun_leafDir]) + guRandom() % 600 - 300.0f;
            }
            rainbowRun_leafState = 1;
        }
        rainbowRun_leafPos[0].x += sindf(rainbowRun_windAngles[rainbowRun_leafDir]) * 50.0f;
        rainbowRun_leafPos[0].y += cosdf(rainbowRun_windAngles[rainbowRun_leafDir]) * 50.0f;
        alpha = (ABS(rainbowRun_windForce.x) + ABS(rainbowRun_windForce.y)) * 255.0f;
        alpha = alpha >= 255.0f ? 255.0f : alpha;
        opacity = alpha;
        for (i = 0; i < 4; i++) {
            Hu3DModelTPLvlSet(obj->model[i], opacity);
        }
        obj->trans.x = rainbowRun_leafPos[0].x;
        obj->trans.y = 200.0f;
        obj->trans.z = (rainbowRun_cameraZ + MgPlayerObjs[0]->trans.z) / 2.0f + rainbowRun_leafPos[0].y + 100.0f;
        obj->rot.y = rainbowRun_windAngles[rainbowRun_leafDir];
        for (i = 1; i < 4; i++) {
            Hu3DModelPosSet(obj->model[i], rainbowRun_leafPos[0].x + rainbowRun_leafPos[i].x, 200.0f, rainbowRun_leafPos[0].y + rainbowRun_leafPos[i].y + (rainbowRun_cameraZ + MgPlayerObjs[0]->trans.z) / 2.0f + 100.0f);
            Hu3DModelRotSet(obj->model[i], obj->rot.x, obj->rot.y, obj->rot.z);
        }
    }
}

// Loads the leaves.
void rainbowRun_LeafInit(omObjData *obj) {
    MgItemWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgItemWork));
    obj->model[0] = ModelRead2(0x1F0002, 0x1AA9);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    obj->model[2] = Hu3DModelLink(obj->model[0]);
    obj->model[3] = Hu3DModelLink(obj->model[0]);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelColorChangeInit(obj->model[1]);
    Hu3DModelColorChangeInit(obj->model[2]);
    Hu3DModelColorChangeInit(obj->model[3]);
    Hu3DModelTPLvlSet(obj->model[0], 0);
    Hu3DModelTPLvlSet(obj->model[1], 0);
    Hu3DModelTPLvlSet(obj->model[2], 0);
    Hu3DModelTPLvlSet(obj->model[3], 0);
    obj->trans.x = 0.0f;
    obj->trans.y = 200.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, 400.0f);
    obj->func = rainbowRun_LeafMain;
}
