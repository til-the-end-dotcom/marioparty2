/*
 * Crane Game, one against three: the game itself.
 * The first player steers the crane, the other three lie in the pile with the coins and the other items. The crane is
 * aimed, drops, grips the closest thing and carries it to the hole; how well it grips depends on how close it was. The
 * things in the pile push each other and tilt over their corners. 30 seconds.
 * Main parts: craneGame_GameMain (phases), craneGame_CraneMain (crane), craneGame_PrizeMain (one player or item),
 * craneGame_RopeDraw (decorations on ropes), and the work data of the objects.
 * Shadows are in 151A90.c, collision in 153590.c.
 */
#include "common.h"
#include "types.h"
#include "variables.h"
#include "math.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "overlays/ovl_10.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define PRIZE_NUM 6
#define CATCHER_NUM 3
#define ROPE_NUM 7
#define WORK_NUM 0x100
#define CRANE_WORK(obj) ((CraneWork *)craneGame_WorkGet(obj))
#define PRIZE_WORK(obj) ((PrizeWork *)craneGame_WorkGet(obj))
#define DIST2(x, y) (sqrtf((x) * (x) + (y) * (y)))
#define DIST3(x, y, z) (sqrtf((x) * (x) + (y) * (y) + (z) * (z)))
#define RANDOM(num) ((rand8() * (num)) >> 8)

typedef enum CraneGameState {
    CRANE_GAME_START,
    CRANE_GAME_WAIT,
    CRANE_GAME_PLAY,
    CRANE_GAME_RESULT,
    CRANE_GAME_END
} CraneGameState;

typedef enum CraneState {
    CRANE_START,
    CRANE_ENTER,
    CRANE_AIM,
    CRANE_DROP,
    CRANE_GRAB,
    CRANE_LIFT,
    CRANE_CARRY,
    CRANE_RELEASE,
    CRANE_RETURN,
    CRANE_WIN
} CraneState;

typedef enum PrizeState {
    PRIZE_WAIT,
    PRIZE_FALL,
    PRIZE_CAUGHT
} PrizeState;

/* a decoration that hangs from a rope */
typedef struct CraneRope {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 scale;
} CraneRope; // sizeof 0xC

/* a player or an item in the pile */
typedef struct CranePrize {
    /* 0x00 */ s16 file;
    /* 0x02 */ s16 shape;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
} CranePrize; // sizeof 0x8

extern s16 craneGame_BackAnim;
extern s16 craneGame_BackSprite;
extern CraneObjWork *craneGame_Works[];
extern s16 craneGame_WorkNum;
extern s16 craneGame_ExitState; // above 0: the game is over, below 0: the picture gets dark
extern s32 craneGame_RopeModel;
extern s32 craneGame_IsMusicOn; // the sound of the opening was played
extern CraneRope craneGame_RopeStart[ROPE_NUM]; // start place and size of the ropes
extern s32 craneGame_RopeModelFile[ROPE_NUM];
extern Gfx craneGame_RopeOpenDl[];
extern Gfx craneGame_RopeCloseDl[];
extern s16 craneGame_GripLimit[3]; // presses needed to break free, for each grip
extern f32 craneGame_GripHeight[6]; // how far the crane is above a character when it grips
extern Vec2f craneGame_PrizeCorner3[3];
extern Vec2f craneGame_PrizeCorner4[4];
extern omObjData *craneGame_TimerObj;
extern s16 craneGame_Phase;
extern s16 craneGame_IsCraneReady; // the crane has come down to its place at the start
extern s16 craneGame_IsStopped; // no player can do anything: before the start and after the end
extern s16 craneGame_Timer;
extern s16 craneGame_IntroTimer;
extern s16 craneGame_PrizeInitNo; // number of the prize that is loaded next
extern s16 craneGame_IsCoaster;
extern s16 craneGame_ResultPose; // 1 the crane has won, 2 it has lost, -1 when the pose was shown
extern s16 craneGame_HoleModel;
extern s16 craneGame_PrizeOrder[PRIZE_NUM];
extern s16 craneGame_CranePlayerNo;
extern s16 craneGame_CatcherPlayerNo[CATCHER_NUM];
extern s16 craneGame_HoleNum; // players that were dropped into the hole
extern Vec2f craneGame_RopeTop[ROPE_NUM];
extern f32 craneGame_RopeLength[ROPE_NUM];
extern Vec2f craneGame_RopeSpeed[ROPE_NUM];
extern f32 craneGame_RopeRotY[ROPE_NUM];
extern f32 craneGame_RopeWind;
extern s16 craneGame_LandNum; // prizes that have landed on the pile
extern omObjData *craneGame_MainObj;
void craneGame_MtxToRot(f32 (*mtx)[4], Vec *rot);

void craneGame_RopeKill(void);
void craneGame_WorkKill(void);
void craneGame_CraneMain(omObjData *obj);
void craneGame_PrizeMain(omObjData *obj);
void craneGame_ShadowSizeSet(f32 scale);
void craneGame_ShadowFade(s16 modelNo, f32 y);
void craneGame_ShadowSet(s16 modelNo, f32 y);
void craneGame_OvlEntry(void);
void craneGame_GameInit(omObjData *obj);
void craneGame_GameMain(omObjData *obj);
void craneGame_BackKill(void);
void craneGame_ExitAfterFade(void);
void craneGame_TimerInit(omObjData *obj);
void craneGame_TimerMain(omObjData *obj);
s16 craneGame_OverHoleCheck(omObjData *obj);
s16 craneGame_HoleStretch(f32 y);
s16 craneGame_FieldLimit(f32 *x, f32 *y, f32 *z, f32 velX, f32 velY, f32 velZ, f32 radius, s16 type);
void craneGame_RopePush(void);
void craneGame_StageInit(omObjData *obj);
void craneGame_StageMain(omObjData *obj);
void craneGame_RopeDraw(Gfx **gfx, s32, s32);
s16 craneGame_PrizeFind(f32 x, f32 y, f32 z, f32 radius);
s16 craneGame_GripGet(f32 x, f32 z, f32 radius, s16 no);
f32 craneGame_HeightGet(Vec *pos, Vec *hit);
s16 craneGame_ComChoose(omObjData *obj);
void craneGame_CraneInit(omObjData *obj);
s32 craneGame_CornerGet(omObjData *obj, Vec *points);
void craneGame_PointSort(s16 num, Vec *points);
s16 craneGame_FloorHit(omObjData *obj);
void craneGame_PrizePush(omObjData *obj);
f32 craneGame_Atan2Deg(f32 x, f32 y);
void craneGame_PrizeInit(omObjData *obj);
void craneGame_PrizeShake(omObjData *obj, s16 strength);
CraneObjWork *craneGame_WorkCreate(omObjData *obj);
CraneObjWork *craneGame_WorkGet(omObjData *obj);

// Starts the minigame.
void craneGame_OvlEntry(void) {
    s16 camNo;
    s16 num;
    s16 i;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    i = 0;
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camNo = omCameraViewAdd();
    ScissorSet(camNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 1000.0f, 4000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    craneGame_Phase = CRANE_GAME_START;
    craneGame_IsCraneReady = 0;
    craneGame_Timer = 900;
    craneGame_IntroTimer = 120;
    craneGame_ExitState = 0;
    craneGame_IsStopped = 1;
    craneGame_IsCoaster = _CheckFlag(FLAG_COASTER);
    craneGame_PrizeInitNo = 0;
    craneGame_ResultPose = 0;
    craneGame_LandNum = 0;
    craneGame_WorkNum = 0;
    for (; i < WORK_NUM; i++) {
        craneGame_Works[i] = NULL;
    }
    craneGame_MainObj = omAddObj(3, 0, 0, -1, craneGame_GameInit);
    omSetStatBit(MgFloorObjs[MgFloorObjNum] = omAddObj(8, 1, 0, -1, craneGame_StageInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgFloorObjNum++;
    MgPlayerObjs[MgPlayerNum++] = omAddObj(4, 2, 50, -1, craneGame_CraneInit);
    for (i = 0; i < PRIZE_NUM; i++) {
        omSetStatBit(MgObjs[MgObjNum] = omAddObj(5, 1, 0, -1, craneGame_PrizeInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        MgObjNum++;
    }
    for (i = 0; i < PRIZE_NUM; i++) {
        craneGame_PrizeOrder[i] = i;
    }
    for (i = 0; i < PRIZE_NUM * PRIZE_NUM; i++) {
        s16 a = RANDOM(PRIZE_NUM);
        s16 b = RANDOM(PRIZE_NUM);
        s16 temp = craneGame_PrizeOrder[a];

        craneGame_PrizeOrder[a] = craneGame_PrizeOrder[b];
        craneGame_PrizeOrder[b] = temp;
    }
    HmfLightColorSet(0, 128, 128, 128);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    CZoom = 2200.0f;
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 420.0f;
    Center.z = 300.0f;
    craneGame_HitInit();
    craneGame_ShadowInit();
    craneGame_ShadowFloorSet(0.0f);
    for (i = 0, num = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            craneGame_CranePlayerNo = i;
        } else {
            craneGame_CatcherPlayerNo[num++] = i;
        }
    }
    craneGame_HoleNum = 0;
}

// First step of the game: fades in.
void craneGame_GameInit(omObjData *obj) {
    obj->func = craneGame_GameMain;
    InitFadeIn(0, 16);
}

// The phases of the game.
void craneGame_GameMain(omObjData *obj) {
    s16 i;

    switch (craneGame_Phase) {
        case CRANE_GAME_START:
            if (craneGame_IsCraneReady != 0) {
                if (--craneGame_IntroTimer == 0) {
                    craneGame_Phase++;
                    craneGame_IntroTimer = 60;
                    GMesCreate(GMES_MES_START_A);
                }
            }
            if (craneGame_LandNum >= 4 && craneGame_IsMusicOn == 0) {
                PlayMusic(0x29);
                craneGame_IsMusicOn++;
            }
            break;
        case CRANE_GAME_WAIT:
            if (--craneGame_IntroTimer == 0) {
                craneGame_Phase++;
                craneGame_IsStopped = 0;
                craneGame_TimerObj = omAddObj(7, 0, 0, -1, craneGame_TimerInit);
                craneGame_IntroTimer = 16;
            }
            break;
        case CRANE_GAME_PLAY:
            if (craneGame_IsStopped == 0 && craneGame_Timer != 0) {
                craneGame_Timer--;
            }
            if (craneGame_ExitState != 0) {
                craneGame_IsStopped = 1;
                if (--craneGame_IntroTimer == 0) {
                    if (craneGame_HoleNum == CATCHER_NUM) {
                        gPlayers[craneGame_CranePlayerNo].coins_mg_bonus += 10;
                    } else {
                        for (i = 0; i < CATCHER_NUM; i++) {
                            gPlayers[craneGame_CatcherPlayerNo[i]].coins_mg_bonus += 10;
                        }
                    }
                    if (craneGame_IsCoaster == 0) {
                        craneGame_Phase++;
                    } else {
                        craneGame_Phase = CRANE_GAME_END;
                        craneGame_IntroTimer = 60;
                    }
                    GMesCreate(GMES_MES_FINISH_A);
                    HuAudSeqFadeOut(40);
                }
            }
            break;
        case CRANE_GAME_RESULT:
            if (GMesStatGet() == 2) {
                craneGame_Phase++;
                if (craneGame_HoleNum == CATCHER_NUM) {
                    GMesCreate(GMES_MES_WINNER, gPlayers[craneGame_CranePlayerNo].character);
                    PlayMusic(0x51);
                    craneGame_IntroTimer = 120;
                    craneGame_ResultPose = 1;
                } else {
                    GMesCreate(GMES_MES_WINNERS_3, gPlayers[craneGame_CatcherPlayerNo[0]].character, gPlayers[craneGame_CatcherPlayerNo[1]].character,
                                  gPlayers[craneGame_CatcherPlayerNo[2]].character);
                    PlayMusic(0x52);
                    craneGame_IntroTimer = 168;
                    craneGame_ResultPose = 2;
                }
            }
            break;
        case CRANE_GAME_END:
            if (--craneGame_IntroTimer == 0) {
                craneGame_Phase = -1;
                craneGame_ExitState = -1;
                if (craneGame_IsCoaster == 0) {
                    HuAudFXFadeOutAll(40);
                    HuAudSeqFadeOut(40);
                }
                InitFadeOut(0, 20);
            }
            break;
    }
    if (craneGame_ExitState >= 0 && omSysExitReq != 0) {
        craneGame_ExitState = -1;
        craneGame_Phase = -1;
        InitFadeOut(0, 20);
        HuAudFXFadeOutAll(40);
        HuAudSeqFadeOut(40);
    }
    craneGame_ExitAfterFade();
}

// Removes the picture behind the machine and the decorations.
void craneGame_BackKill(void) {
    SprAnimKill(craneGame_BackAnim);
    SprKill(craneGame_BackSprite);
    craneGame_RopeKill();
}

// Leaves the minigame after the fade.
void craneGame_ExitAfterFade(void) {
    if (craneGame_ExitState < 0 && WipeStatGet() == 0) {
        craneGame_HitKill();
        craneGame_ShadowKill();
        craneGame_WorkKill();
        craneGame_BackKill();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

// Shows the clock.
void craneGame_TimerInit(omObjData *obj) {
    obj->work[0] = GMesCreate(GMES_MES_TIMER, craneGame_Timer / 30, 160, 24);
    obj->func = craneGame_TimerMain;
}

// Keeps the clock up to date.
void craneGame_TimerMain(omObjData *obj) {
    GMesTimerValueSet((craneGame_Timer + 29) / 30);
    if (craneGame_ExitState != 0) {
        obj->func = NULL;
        GMesTimerEnd();
    }
}

/* returns 1 when the object is over the hole */
s16 craneGame_OverHoleCheck(omObjData *obj) {
    HmfNodeData *hole = HmfModelData[craneGame_HoleModel].hmf->nodes;
    s16 result = 0;

    if (DIST2(hole->basePos.x - obj->trans.x, hole->basePos.z - obj->trans.z) < 180.0) {
        result = 1;
    }
    return result;
}

/* stretches the hole while something falls through it */
s16 craneGame_HoleStretch(f32 y) {
    s16 result = 0;
    HmfData *hmf = HmfModelData[craneGame_HoleModel].hmf;
    Vtx *pos = hmf->vtx;
    Vtx *vtx = hmf->vtxBuf[Hu3DBufNo];
    f32 angle;
    f32 rate;
    s16 i;

    for (i = 0; i < hmf->vtxNum; i++) {
        angle = (hmf->nodes->basePos.y + vtx->v.ob[1] - y) / 4.0;
        if (angle < -90.0) {
            angle = -90.0f;
        }
        if (angle > 90.0) {
            angle = 90.0f;
        }
        rate = cosdf(angle);
        if (rate != 0.0) {
            result = 1;
        }
        vtx->v.ob[0] = pos->v.ob[0] + pos->v.ob[0] * 0.8 * rate;
        vtx->v.ob[2] = pos->v.ob[2] + pos->v.ob[2] * 0.8 * rate;
        pos++;
        vtx++;
    }
    return result;
}

/* keeps a position on the field and out of the wall of the hole */
s16 craneGame_FieldLimit(f32 *x, f32 *y, f32 *z, f32 velX, f32 velY, f32 velZ, f32 radius, s16 type) {
    s16 result = 0;
    HmfData *hmf;
    Vec dir;
    f32 dist;
    f32 depth;
    f32 push;

    if (type != 2) {
        hmf = HmfModelData[craneGame_HoleModel].hmf;
        dir.x = hmf->nodes->basePos.x - *x;
        dir.z = hmf->nodes->basePos.z - *z;
        dist = DIST2(dir.x, dir.z);
        if (dist < radius + 280.0 && *y - radius < 300.0) {
            if (type == 0 && *y - radius - velY >= 300.0) {
                *y = radius + 300.0;
            } else {
                depth = 300.0 - (*y - radius);
                if (depth > radius) {
                    depth = radius;
                }
                push = sindf(depth / radius * 90.0) * radius + 280.0;
                if (dist != 0.0) {
                    dir.x /= dist;
                    dir.z /= dist;
                    *x = hmf->nodes->basePos.x + -dir.x * push;
                    *z = hmf->nodes->basePos.z + -dir.z * push;
                }
            }
            result = 2;
        }
    }
    if (*x < -360.0) {
        *x = -360.0f;
        result |= 1;
    }
    if (*x > 420.0) {
        *x = 420.0f;
        result |= 1;
    }
    if (*z < -360.0) {
        *z = -360.0f;
        result |= 1;
    }
    if (*z > 640.0) {
        *z = 640.0f;
        result |= 1;
    }
    return result;
}

/* pushes the decorations a little */
void craneGame_RopePush(void) {
    craneGame_RopeWind = (rand8() * 0.5f / 256.0f - 0.25f) * 10.0;
}

// Loads the machine and the decorations.
void craneGame_StageInit(omObjData *obj) {
    HmfData *hmf;
    s32 i;

    obj->func = craneGame_StageMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->model[0] = craneGame_HoleModel = ModelRead(0x200001, 0xA9);
    Hu3DModelPosSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    craneGame_ShadowAdd(obj->model[0]);
    craneGame_ShadowSizeSet(1.75f);
    craneGame_BackAnim = espFileLoad(0x200011);
    craneGame_BackSprite = SprCreate(1, 0);
    SprAnimSet(craneGame_BackSprite, 0, craneGame_BackAnim, 0);
    SprAttrSet(craneGame_BackSprite, 0, HUSPR_ATTR_BACK);
    SprPosSet(craneGame_BackSprite, 0, 160, 120);
    for (i = 0; i < ROPE_NUM; i++) {
        obj->model[i + 1] = ModelRead(craneGame_RopeModelFile[i], 0xA9);
        Hu3DModelPosSet(obj->model[i + 1], craneGame_RopeStart[i].x, craneGame_RopeStart[i].y, -600.0f);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 1], craneGame_RopeStart[i].scale, craneGame_RopeStart[i].scale, 1.0f);
        craneGame_RopeTop[i].x = craneGame_RopeStart[i].x;
        craneGame_RopeTop[i].y = 1000.0f;
        craneGame_RopeLength[i] = 1000.0f - craneGame_RopeStart[i].y;
        craneGame_RopeSpeed[i].x = craneGame_RopeSpeed[i].y = 0.0f;
        craneGame_RopeRotY[i] = 0.0f;
    }
    craneGame_RopeModel = Hu3DHookFuncCreate(0x1080, craneGame_RopeDraw, 2);
    hmf = HmfModelData[craneGame_RopeModel].hmf;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->vtxBuf[i] = HuMemAlloc(sizeof(Vtx) * 2 * ROPE_NUM);
    }
    craneGame_RopeWind = 0.0f;
}

/* swings the decorations */
void craneGame_StageMain(omObjData *obj) {
    HmfModel *model;
    f32 length;
    f32 rate;
    f32 dx;
    f32 dy;
    f32 x;
    f32 y;
    s16 i;

    for (i = 0; i < ROPE_NUM; i++) {
        model = &HmfModelData[obj->model[i + 1]];
        length = craneGame_RopeLength[i];
        x = model->pos.x;
        y = model->pos.y;
        x += craneGame_RopeSpeed[i].x + craneGame_RopeWind;
        y += craneGame_RopeSpeed[i].y + -4.0;
        dx = x - craneGame_RopeTop[i].x;
        dy = y - craneGame_RopeTop[i].y;
        rate = length / DIST2(dx, dy);
        dx *= rate;
        dy *= rate;
        x = dx + craneGame_RopeTop[i].x;
        y = dy + craneGame_RopeTop[i].y;
        craneGame_RopeSpeed[i].x = x - model->pos.x;
        craneGame_RopeSpeed[i].y = y - model->pos.y;
        model->pos.x = x;
        model->pos.y = y;
        craneGame_RopeRotY[i] = craneGame_RopeSpeed[i].x * 4.0f;
        if (model->rot.y != craneGame_RopeRotY[i]) {
            if (model->rot.y > craneGame_RopeRotY[i]) {
                model->rot.y -= 1.0f;
                if (model->rot.y < craneGame_RopeRotY[i]) {
                    model->rot.y = craneGame_RopeRotY[i];
                }
            } else {
                model->rot.y += 1.0f;
                if (model->rot.y > craneGame_RopeRotY[i]) {
                    model->rot.y = craneGame_RopeRotY[i];
                }
            }
        }
    }
    craneGame_RopeWind = 0.0f;
}

// Frees the ropes.
void craneGame_RopeKill(void) {
    HmfData *hmf = HmfModelData[craneGame_RopeModel].hmf;
    s16 i;

    for (i = 0; i < Hu3DBufNum; i++) {
        HuMemFree(hmf->vtxBuf[i]);
    }
}

/* draws the ropes */
void craneGame_RopeDraw(Gfx **gfx, s32 camera, s32 layer) {
    omObjData *obj = MgFloorObjs[0];
    HmfData *hmf = HmfModelData[Hu3DLayerModelCur].hmf;
    HmfModel *model;
    Vtx *vtxs;
    Vtx *vtx;
    s16 i;

    gSPDisplayList((*gfx)++, osVirtualToPhysical(craneGame_RopeOpenDl));
    Hu3DCamDisplayListSet(0, gfx);
    gSPDisplayList((*gfx)++, osVirtualToPhysical(craneGame_RopeCloseDl));
    vtxs = hmf->vtxBuf[Hu3DBufNo];
    vtx = vtxs;
    for (i = 0; i < ROPE_NUM; i++) {
        model = &HmfModelData[obj->model[i + 1]];
        vtx->v.ob[0] = craneGame_RopeTop[i].x;
        vtx->v.ob[1] = craneGame_RopeTop[i].y;
        vtx->v.ob[2] = model->pos.z;
        vtx->v.tc[0] = vtx->v.tc[1] = 0;
        vtx->v.cn[0] = vtx->v.cn[1] = vtx->v.cn[2] = 32;
        vtx->v.cn[3] = 255;
        vtx++;
        vtx->v.ob[0] = model->pos.x;
        vtx->v.ob[1] = model->pos.y;
        vtx->v.ob[2] = model->pos.z;
        vtx->v.tc[0] = vtx->v.tc[1] = 0;
        vtx->v.cn[0] = vtx->v.cn[1] = vtx->v.cn[2] = 32;
        vtx->v.cn[3] = 255;
        vtx++;
    }
    for (i = 0; i < ROPE_NUM; i++) {
        gSPVertex((*gfx)++, &vtxs[i * 2], 2, 0);
        gSPLine3D((*gfx)++, 0, 1, 0);
    }
    gDPPipeSync((*gfx)++);
}

/* returns the number of the closest thing that the crane can take, or -1 */
s16 craneGame_PrizeFind(f32 x, f32 y, f32 z, f32 radius) {
    s16 result = -1;
    f32 best = 9999.0f;
    MgPlayerData *data;
    omObjData *obj;
    f32 size;
    f32 dist;
    f32 dx;
    f32 dz;
    s16 i;

    for (i = 0; i < MgObjNum; i++) {
        obj = MgObjs[i];
        data = obj->data;
        size = data->height > data->velY ? data->height : data->velY;
        if ((s16)data->stateFlags >= 0) {
            dx = obj->trans.x - x;
            if (__builtin_fabs(dx) < size + radius) {
                dz = obj->trans.z - z;
                if (__builtin_fabs(dz) < size + radius) {
                    dist = DIST2(dx, dz);
                    if (dist < best && dist < 120.0) {
                        best = dist;
                        result = i;
                    }
                }
            }
        }
    }
    return result;
}

/* returns how well the crane has taken a thing: 0 is the best grip, -1 is a miss */
s16 craneGame_GripGet(f32 x, f32 z, f32 radius, s16 no) {
    omObjData *obj = MgObjs[no];
    f32 dist = DIST2(obj->trans.x - x, obj->trans.z - z) - radius;
    s16 type;

    if (dist < 0.0) {
        dist = 0.0f;
    }
    if (dist < 40.0) {
        type = 0;
    } else if (dist < 80.0) {
        type = 1;
    } else if (dist < 120.0) {
        type = 2;
    } else {
        type = -1;
    }
    return type;
}

// Height of the pile under a place, not called in these files.
f32 craneGame_HeightGet(Vec *pos, Vec *hit) {
    f32 height = 0.0f;
    s16 i;

    for (i = 0; i < 33; i++) {
        if (i == 0) {
            hit->x = pos->x;
            hit->z = pos->z;
        } else if (i < 17) {
            f32 angle = (f32)(i - 1) * 22.5;

            hit->x = pos->x + cosdf(angle) * 10.0 * 10.0;
            hit->z = pos->z + sindf(angle) * 10.0 * 10.0;
        } else {
            f32 angle = (f32)(i - 17) * 22.5;

            hit->x = pos->x + cosdf(angle) * 5.0 * 10.0;
            hit->z = pos->z + sindf(angle) * 5.0 * 10.0;
        }
        hit->y = 600.0f;
        if (craneGame_HitMove(&hit->x, 0.0f, -800.0f, 0.0f, -1) != 0 && height < hit->y) {
            height = hit->y;
            if (i == 0) {
                break;
            }
        }
    }
    return height;
}

/* chooses what a computer player goes for */
s16 craneGame_ComChoose(omObjData *obj) {
    s16 prizes[4];
    s16 items[4];
    s16 itemNum = 0;
    s16 prizeNum = 0;
    s16 i;
    s16 no;

    for (i = 0; i < MgObjNum; i++) {
        if (PRIZE_WORK(MgObjs[i])->flags & 4) {
            prizes[prizeNum++] = i;
            if (i >= CATCHER_NUM) {
                items[itemNum++] = i;
            }
        }
    }
    if (craneGame_Timer < 450 && itemNum != 0) {
        no = items[RANDOM(itemNum)];
    } else {
        no = prizes[RANDOM(prizeNum)];
    }
    return no;
}

// Loads the crane and its player.
void craneGame_CraneInit(omObjData *obj) {
    CraneObjWork *work;
    MgPlayerData *player;
    s32 motion;
    u8 chr = gPlayers[craneGame_CranePlayerNo].character;

    obj->model[0] = ModelRead3(CharFileNoTbl[chr].motionDir | CharFileNoTbl[chr].model[1], 0x2B9);
    player = obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(player, 0, sizeof(MgPlayerData));
    player->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(player->motions, 0, obj->mtncnt * sizeof(MgPlayerData));
    MgPlayerMotionRegister(obj, 0, CharFileNoTbl[gPlayers[craneGame_CranePlayerNo].character].motionDir | 0x26, 1, 0);
    MgPlayerMotionRegister(obj, 1, CharFileNoTbl[gPlayers[craneGame_CranePlayerNo].character].motionDir | 0x27, 2, 0);
    MgPlayerMotionRegister(obj, 2, CharFileNoTbl[gPlayers[craneGame_CranePlayerNo].character].motionDir | 0x28, 0, 0);
    MgPlayerMotionRegister(obj, 3, CharFileNoTbl[gPlayers[craneGame_CranePlayerNo].character].motionDir | 0x92, 1, 0);
    MgPlayerMotionRegister(obj, 4, CharFileNoTbl[gPlayers[craneGame_CranePlayerNo].character].motionDir | 0x93, 0, 0);
    obj->model[1] = ModelRead(0x200000, 0xD9);
    obj->model[2] = ModelRead(0x20000F, 0xDD);
    obj->model[3] = ModelRead(0x200010, 0xDD);
    obj->func = craneGame_CraneMain;
    MgObjTransSet(obj, -360.0f, 1240.0f, 640.0f);
    MgObjRotSet(obj, 0.0f, -30.0f, 0.0f);
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    player = obj->data;
    player->stateFlags = 0;
    player->motionLockF = 0;
    player->playerNo = craneGame_CranePlayerNo;
    player->padNo = gPlayers[craneGame_CranePlayerNo].port;
    player->loopCount = 0xFFFF;
    player->angle = -1.0f;
    work = craneGame_WorkCreate(obj);
    work->pos.x = obj->trans.x;
    work->pos.y = obj->trans.y + 1700.0;
    work->pos.z = obj->trans.z;
    Hu3DModelPosSet(obj->model[1], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    motion = Hu3DModelMotionGet(obj->motion[1]);
    Hu3DMotionShiftSet(obj->model[0], motion, 40, Hu3DModelMotionMaxTimeGet(obj->motion[1]), 1);
}

/* the crane: aiming, dropping, pulling something up and carrying it to the hole */
void craneGame_CraneMain(omObjData *obj) {
    Vec pos;
    Vec dir;
    Vec rot;
    MgPlayerData *data = obj->data;
    s16 moved = 0;
    CraneWork *work = CRANE_WORK(obj);
    PrizeWork *otherWork;
    omObjData *other;
    HmfModel *model;
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    f32 angle;
    f32 dist;
    f32 length;
    s16 stickX;
    s16 stickY;
    s16 limit;
    u16 buttons;

    if (work->isInit == 0) {
        work->isInit |= 1;
        work->flags = 0;
        work->radius[0] = work->radius[1] = 100;
        work->state = CRANE_START;
        work->goal.x = work->goal.z = 0.0f;
        work->timer = 32;
        work->moveTime = 0;
        work->grip = 0;
        work->moveSe = -1;
        work->moveSeVol = 0;
        work->ropeSe = -1;
        work->pressNum = 0;
        work->pressTime = 0;
        work->pressRate = 0;
        work->sparkTimer = 0;
        work->comGoal = -1;
        work->prize = -1;
    }
    oldX = obj->trans.x;
    oldY = obj->trans.y;
    oldZ = obj->trans.z;
    pos.x = work->pos.x;
    pos.y = work->pos.y;
    pos.z = work->pos.z;
    buttons = 0;
    if (craneGame_IsStopped != 0 && (work->state < 0 || (work->state >= CRANE_AIM && work->state <= CRANE_RETURN))) {
        if (work->moveSe >= 0) {
            HuAudFXStop(work->moveSe);
            work->moveSe = -1;
        }
        if (work->ropeSe >= 0) {
            HuAudFXStop(work->ropeSe);
            work->ropeSe = -1;
        }
        if (craneGame_ResultPose > 0) {
            if (craneGame_ResultPose == 1) {
                MgPlayerMotionSet(obj, 3);
                CharFXPlay(0x103, gPlayers[data->playerNo].character);
                work->state = CRANE_WIN;
            } else {
                MgPlayerMotionSet(obj, 4);
                work->state = -1;
            }
            craneGame_ResultPose = -1;
        }
    } else {
        switch (work->state) {
        case CRANE_START:
            if (--work->timer == 0) {
                work->state++;
                work->timer = 64;
                work->ropeSe = HuAudFXPlay(0x191);
            }
            craneGame_ShadowPosSet(obj->trans.x, obj->trans.y, obj->trans.z);
            return;
        case CRANE_ENTER:
            obj->trans.y -= 10.0;
            obj->rot.y = fmod(obj->rot.y + 5.625f, 360.0);
            if (--work->timer == 0) {
                work->state++;
                HuAudFXStop(work->ropeSe);
                work->ropeSe = -1;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
                craneGame_IsCraneReady = 1;
                work->pos.y = obj->trans.y + 1700.0;
            }
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 1700.0, obj->trans.z);
            Hu3DModelRotSet(obj->model[1], 0.0f, obj->rot.y + 30.0f, 0.0f);
            craneGame_ShadowPosSet(obj->trans.x, obj->trans.y, obj->trans.z);
            return;
        case CRANE_AIM:
            MgPlayerMotionSet(obj, 0);
            if (craneGame_Timer == 0) {
                craneGame_ExitState = 1;
                work->state = -1;
                return;
            }
            if (!(gPlayers[craneGame_CranePlayerNo].flags & PLAYER_IS_CPU)) {
                stickX = HuPadStkX[data->padNo];
                stickY = HuPadStkY[data->padNo];
                buttons = HuPadBtnDown[data->padNo];
            } else {
                if (work->comGoal < 0) {
                    work->comGoal = craneGame_ComChoose(obj);
                }
                other = MgObjs[work->comGoal];
                stickX = stickY = 0;
                // "buttons" has no value yet here, as in the game
                if (__builtin_fabs(pos.x - other->trans.x) >= 10.0) {
                    stickX = pos.x < other->trans.x ? 1 : -1;
                } else if (__builtin_fabs(pos.z - other->trans.z) >= 10.0) {
                    stickY = pos.z < other->trans.z ? -1 : 1;
                } else {
                    buttons |= A_BUTTON;
                }
            }
            angle = fmod(atan2df(stickX, stickY) + 180.0, 360.0);
            if (stickX | stickY) {
                if (work->moveSe < 0 && data->angle == -1.0) {
                    work->moveSe = HuAudFXPlay(0x18F);
                }
                angle = (s16)(fmod(angle + 45.0, 360.0) / 90.0) * 90.0;
                if (angle != data->angle) {
                    work->moveTime = 0;
                    data->angle = angle;
                    craneGame_RopePush();
                    moved = 1;
                } else {
                    data->speed = work->moveTime < 4 ? work->moveTime / 4.0f * 1.5 * 10.0 : 15.0;
                    pos.x -= sindf(angle) * data->speed;
                    pos.z += cosdf(angle) * data->speed;
                    work->moveTime++;
                    moved = 1;
                }
            } else {
                data->angle = -1.0f;
            }
            if (buttons & A_BUTTON) {
                work->flags &= ~4;
                work->state = CRANE_DROP;
                work->goal.y = craneGame_HighestGet(pos.x - 72.0, pos.z - 72.0, pos.x + 72.0f, pos.z + 72.0f) - 100.0;
                work->ropeSe = HuAudFXPlay(0x191);
                dist = pos.y - 1700.0 + craneGame_GripHeight[gPlayers[data->playerNo].character] - work->goal.y;
                dist = dist / 20.0;
                work->timer = (s32)dist - 15;
                if (work->timer <= 0) {
                    work->timer = 1;
                }
            }
            break;
        case CRANE_DROP:
            pos.y -= 20.0;
            if ((work->flags & 2) || pos.y - 1700.0 <= work->goal.y - craneGame_GripHeight[gPlayers[data->playerNo].character]) {
                if (!(work->flags & 2)) {
                    pos.y = work->goal.y + 1700.0 - craneGame_GripHeight[gPlayers[data->playerNo].character];
                }
                work->state++;
                work->timer = 32;
                if ((work->flags & 2) || pos.y - 1700.0 <= -100.0) {
                    work->flags |= 4;
                }
                HuAudFXStop(work->ropeSe);
                work->ropeSe = -1;
            }
            if (work->timer != 0 && --work->timer == 0) {
                MgPlayerMotionSet(obj, 1);
            }
            break;
        case CRANE_GRAB:
            if (--work->timer == 0) {
                work->state++;
                if ((s8)work->prize >= 0) {
                    if ((s8)(work->grip = (s8)craneGame_GripGet(obj->trans.x, obj->trans.z, 0.0f, work->prize)) >= 0) {
                        otherWork = PRIZE_WORK(MgObjs[work->prize]);
                        otherWork->state = PRIZE_CAUGHT;
                        otherWork->pressTime = 0;
                        otherWork->pressNum = 0;
                        otherWork->rumbleTimer = 0;
                        work->pressNum = 0;
                        work->pressTime = 0;
                    } else {
                        work->prize = -1;
                    }
                }
                work->ropeSe = HuAudFXPlay(0x191);
            } else {
                if ((s8)work->prize >= 0 && work->timer == 24) {
                    HuAudFXPlay(0x192);
                }
                if (!(work->flags & 4)) {
                    work->prize = craneGame_PrizeFind(obj->trans.x, obj->trans.y, obj->trans.z, work->radius[0]);
                }
            }
            break;
        case CRANE_LIFT:
            pos.y += 20.0;
            if (pos.y >= 2300.0) {
                pos.y = 2300.0f;
                HuAudFXStop(work->ropeSe);
                work->ropeSe = -1;
                if ((s8)work->prize < 0 && craneGame_Timer == 0) {
                    craneGame_ExitState = 1;
                } else {
                    work->state++;
                    work->timer = 8;
                    if (work->moveSe < 0) {
                        work->moveSe = HuAudFXPlay(0x18F);
                    }
                    craneGame_RopePush();
                }
            }
            break;
        case CRANE_CARRY:
            moved = 1;
            if (pos.z != 640.0) {
                if (work->timer == 0) {
                    if (pos.z > 640.0) {
                        pos.z -= 15.0;
                        if (pos.z <= 640.0) {
                            pos.z = 640.0f;
                            work->timer = 16;
                        }
                    } else {
                        pos.z += 15.0;
                        if (pos.z >= 640.0) {
                            pos.z = 640.0f;
                            work->timer = 16;
                        }
                    }
                } else {
                    work->timer--;
                }
            } else if (pos.x != -360.0) {
                if (work->timer == 0) {
                    if (pos.x > -360.0) {
                        pos.x -= 15.0;
                        if (pos.x < -360.0) {
                            pos.x = -360.0f;
                        }
                    } else {
                        pos.x += 15.0;
                        if (pos.x > -360.0) {
                            pos.x = -360.0f;
                        }
                    }
                } else {
                    work->timer--;
                }
            } else {
                work->state++;
                work->timer = 32;
            }
            break;
        case CRANE_RELEASE:
            if (work->timer == 24) {
                MgPlayerMotionSet(obj, 1);
            }
            if (work->timer == 16 && (s8)work->prize >= 0) {
                PRIZE_WORK(MgObjs[work->prize])->letGo = TRUE;
                work->prize = -1;
            }
            if (--work->timer == 0) {
                if (craneGame_Timer != 0) {
                    work->state++;
                    work->timer = 30;
                } else {
                    craneGame_ExitState = craneGame_IsStopped = 1;
                }
            }
            break;
        case CRANE_RETURN:
            MgPlayerMotionSet(obj, 0);
            if (--work->timer == 0) {
                work->state = CRANE_AIM;
                work->moveTime = 0;
                data->angle = -1.0f;
                work->comGoal = -1;
            }
            break;
        case CRANE_WIN:
            obj->rot.y = fmod(obj->rot.y + 4.0f, 360.0);
            Hu3DModelRotSet(obj->model[1], 0.0f, obj->rot.y + 30.0f, 0.0f);
            return;
        }
    }

    craneGame_FieldLimit(&pos.x, &pos.y, &pos.z, 0.0f, 0.0f, 0.0f, 50.0f, 2);
    dir.x = obj->trans.x - pos.x;
    dir.y = obj->trans.y - pos.y + -256.0;
    dir.z = obj->trans.z - pos.z;
    rot.x = fmod(atan2df(dir.z, dir.y) + 180.0, 360.0);
    rot.y = fmod(atan2df(dir.y, dir.x) + 90.0, 360.0);
    Hu3DModelRotSet(obj->model[1], rot.x, 0.0f, rot.y);
    length = DIST3(dir.x, dir.y, dir.z);
    if (length != 0.0) {
        dir.x /= length;
        dir.y /= length;
        dir.z /= length;
        obj->trans.x = pos.x + dir.x * 1700.0;
        obj->trans.y = pos.y + dir.y * 1700.0;
        obj->trans.z = pos.z + dir.z * 1700.0;
    }
    work->flags = craneGame_FieldLimit(&obj->trans.x, &obj->trans.y, &obj->trans.z, obj->trans.x - oldX, obj->trans.y - oldY, obj->trans.z - oldZ, 50.0f, 0) | (work->flags & ~3);
    if (work->state >= CRANE_LIFT && work->state <= CRANE_RELEASE) {
        if ((s8)work->prize >= 0) {
            other = MgObjs[work->prize];
            if (PRIZE_WORK(other)->state == PRIZE_CAUGHT) {
                other->trans.x += obj->trans.x - oldX;
                other->trans.y += obj->trans.y - oldY;
                other->trans.z += obj->trans.z - oldZ;
            }
        }
        if (gPlayers[craneGame_CranePlayerNo].flags & PLAYER_IS_CPU) {
            if (rand8() < gPlayers[craneGame_CranePlayerNo].cpu_difficulty * 8 + 64) {
                buttons |= A_BUTTON;
            }
        } else {
            buttons = HuPadBtnDown[data->padNo];
        }
        work->pressTime++;
        if (craneGame_IsStopped == 0 && work->grip < 3 && (buttons & A_BUTTON)) {
            work->pressNum++;
            MgPlayerMotionSet(obj, 2);
        }
        work->pressRate = work->pressNum / (f32)work->pressTime * 30.0;
        if ((s8)work->prize >= 0) {
            if (craneGame_Timer == 0) {
                PRIZE_WORK(MgObjs[work->prize])->letGo = TRUE;
                work->prize = work->comGoal = -1;
            }
            if ((s8)work->prize >= 0 && work->pressTime >= 16) {
                otherWork = PRIZE_WORK(MgObjs[work->prize]);
                if (otherWork->no < CATCHER_NUM) {
                    limit = craneGame_GripLimit[work->grip] + otherWork->pressRate / 2;
                    if (limit > 15) {
                        limit = 15;
                    }
                    if (work->pressRate < limit) {
                        work->grip++;
                        if (work->grip < 3) {
                            work->pressNum = work->pressTime = 0;
                            otherWork->pressNum = otherWork->pressTime = 0;
                        } else {
                            PRIZE_WORK(MgObjs[work->prize])->letGo = TRUE;
                            work->prize = work->comGoal = -1;
                        }
                    }
                }
            }
        }
    }
    work->pos.x = pos.x;
    work->pos.y = pos.y;
    work->pos.z = pos.z;
    Hu3DModelPosSet(obj->model[1], work->pos.x, work->pos.y, work->pos.z);
    if (moved != 0) {
        if (work->moveSeVol < 6) {
            work->moveSeVol++;
            if (work->moveSe >= 0) {
                HuAudFXVolSet(work->moveSe, work->moveSeVol * 10 + 67);
                HuAudFXPitchSet(work->moveSe, (s16)(work->moveSeVol * 100 - 600));
            }
        }
    } else if (work->moveSeVol != 0) {
        if (--work->moveSeVol == 0) {
            if (work->moveSe >= 0) {
                HuAudFXStop(work->moveSe);
                work->moveSe = -1;
            }
        } else if (work->moveSe >= 0) {
            HuAudFXVolSet(work->moveSe, work->moveSeVol * 10 + 67);
            HuAudFXPitchSet(work->moveSe, (s16)(work->moveSeVol * 100 - 600));
        }
    }
    if (work->sparkTimer != 0) {
        model = &HmfModelData[obj->model[1]];
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        if (--work->sparkTimer == 0) {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else if (work->sparkTimer & 4) {
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(obj->model[2], model->pos.x, model->pos.y, model->pos.z);
            Hu3DModelRotSet(obj->model[2], model->rot.x, model->rot.y, model->rot.z);
        } else {
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(obj->model[3], model->pos.x, model->pos.y, model->pos.z);
            Hu3DModelRotSet(obj->model[3], model->rot.x, model->rot.y, model->rot.z);
        }
    }
    dist = (0.0f - pos.y) / dir.y;
    craneGame_ShadowPosSet(dist * dir.x + pos.x, obj->trans.y, dist * dir.z + pos.z);
    MgPlayerMotionUpdate(obj);
}

/* finds the corners of an object that are under the floor */
s32 craneGame_CornerGet(omObjData *obj, Vec *points) {
    s32 num = 0;
    MgPlayerData *data = obj->data;
    f32 mtx[4][4];
    f32 pointMtx[4][4];
    Vec rot;
    s32 cornerNum;
    s32 i;

    guRotateRPYF(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DMtxTransApply(mtx, 0.0f, 1.0f, 0.0f);
    rot.x = -atan2df(DIST2(mtx[3][0], mtx[3][2]), mtx[3][1]);
    rot.y = -(atan2df(mtx[3][2], mtx[3][0]) + 90.0f);
    guTranslateF(mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMtxRotApply(mtx, rot.x, rot.y, 0.0f);
    cornerNum = 4;
    if (data->floorNo == 0) {
        cornerNum = 3;
    }
    for (i = 0; i < cornerNum; i++) {
        if (data->floorNo == 0) {
            guTranslateF(pointMtx, 0.0f, craneGame_PrizeCorner3[i].x * data->height, craneGame_PrizeCorner3[i].y * data->velY);
        } else {
            guTranslateF(pointMtx, 0.0f, craneGame_PrizeCorner4[i].x * data->height, craneGame_PrizeCorner4[i].y * data->velY);
        }
        guMtxCatF(pointMtx, mtx, pointMtx);
        if (pointMtx[3][1] < 0.0f) {
            points[num].x = pointMtx[3][0];
            points[num].y = pointMtx[3][1];
            points[num].z = pointMtx[3][2];
            num++;
        }
    }
    return num;
}

/* sorts points by their height */
void craneGame_PointSort(s16 num, Vec *points) {
    f32 x;
    f32 y;
    f32 z;
    s16 i;
    s16 j;

    for (i = 0; i < num - 1; i++) {
        for (j = num - 1; j > i; j--) {
            if (points[i].y > points[j].y) {
                x = points[i].x;
                y = points[i].y;
                z = points[i].z;
                points[i].x = points[j].x;
                points[i].y = points[j].y;
                points[i].z = points[j].z;
                points[j].x = x;
                points[j].y = y;
                points[j].z = z;
            }
        }
    }
}

/* keeps an object above the floor and tilts it over its lowest corner */
s16 craneGame_FloorHit(omObjData *obj) {
    f32 mtx[4][4];
    f32 tiltMtx[4][4];
    Vec rot;
    Vec points[64];
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 length;
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    f32 newX;
    f32 newY;
    f32 newZ;
    f32 tilt;
    s32 num = craneGame_CornerGet(obj, points);
    s32 newNum;

    if (num != 0) {
        if (num > 1) {
            craneGame_PointSort(num, points);
            dist = 0.0 - points[1].y;
            obj->trans.y += dist;
            points[0].y += dist;
        }
        if (obj->trans.y < 0.0) {
            dist = 0.0 - points[0].y;
            obj->trans.y += dist;
            points[0].y += dist;
        } else {
            x = points[0].x;
            y = points[0].y;
            z = points[0].z;
            dx = obj->trans.x - x;
            dy = obj->trans.y - y;
            dz = obj->trans.z - z;
            if (num == 1 && dx == 0.0 && dz == 0.0) {
                if (obj->trans.x > 0.0f) {
                    obj->trans.x -= 1.0;
                } else {
                    obj->trans.x += 1.0;
                }
            }
            length = DIST3(dx, dy, dz);
            oldX = obj->trans.x;
            oldY = obj->trans.y;
            oldZ = obj->trans.z;
            dist = 0.0 - y;
            obj->trans.y += dist;
            y += dist;
            dx = oldX - x;
            dy = oldY - y;
            dz = oldZ - z;
            dist = DIST3(dx, dy, dz);
            if (dist != 0.0) {
                newX = x + dx / dist * length;
                newY = y + dy / dist * length;
                newZ = z + dz / dist * length;
                tilt = 90.0 - atan2df(y - obj->trans.y, DIST2(x - obj->trans.x, z - obj->trans.z));
                tilt -= (f32)(90.0 - atan2df(y - newY, DIST2(x - newX, z - newZ)));
                obj->trans.x = newX;
                obj->trans.y = newY;
                obj->trans.z = newZ;
                guRotateRPYF(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
                x -= obj->trans.x;
                z -= obj->trans.z;
                dist = DIST2(x, z);
                if (dist != 0.0) {
                    x /= dist;
                    z /= dist;
                    guRotateF(tiltMtx, -tilt, z, 0.0f, -x);
                    guMtxCatF(mtx, tiltMtx, tiltMtx);
                    craneGame_MtxToRot(tiltMtx, &rot);
                    obj->rot.x = rot.x;
                    obj->rot.y = rot.y;
                    obj->rot.z = rot.z;
                }
            }
            newNum = craneGame_CornerGet(obj, points);
            if (newNum != 0) {
                craneGame_PointSort(newNum, points);
                obj->trans.y -= points[newNum - 1].y;
            }
        }
    }
    return num;
}

/* pushes an object out of the others in the pile */
void craneGame_PrizePush(omObjData *obj) {
    MgPlayerData *data = obj->data;
    PrizeWork *work = PRIZE_WORK(obj);
    omObjData *other;
    f32 radius = data->velY > data->height ? data->velY : data->height;
    f32 otherRadius;
    f32 sum;
    f32 range;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    s16 i;

    for (i = 0; i < MgObjNum; i++) {
        other = MgObjs[i];
        work = PRIZE_WORK(other);
        data = other->data;
        if (obj != other && !(work->flags & 1) && work->timer == 0) {
            otherRadius = data->velY > data->height ? data->velY : data->height;
            dy = __builtin_fabsf(other->trans.y - obj->trans.y);
            sum = radius + otherRadius;
            if (dy < sum) {
                range = cosdf(dy / sum * 90.0) * sum;
                dx = other->trans.x - obj->trans.x;
                dz = other->trans.z - obj->trans.z;
                dist = DIST2(dx, dz);
                if (dist < range) {
                    if (dist != 0.0) {
                        dx /= dist;
                        dz /= dist;
                    } else {
                        angle = RANDOM(360);
                        dx = cosdf(angle);
                        dz = sindf(angle);
                    }
                    dist = range - dist;
                    obj->trans.x += -dx * dist;
                    obj->trans.z += -dz * dist;
                }
            }
        }
    }
}

// Angle of a direction, 0 to 360.
f32 craneGame_Atan2Deg(f32 x, f32 y) {
    f32 angle;

    if (x == 0.0 && y == 0.0) {
        angle = 0.0f;
    } else {
        angle = atan2df(y, x);
        if (angle < 0.0) {
            angle += 360.0;
        } else if (angle >= 360.0) {
            angle -= 360.0;
        }
    }
    return angle;
}

/* gets the angles of a rotation matrix */
void craneGame_MtxToRot(f32 (*mtx)[4], Vec *rot) {
    f32 sinY;
    f32 cosY;
    f64 square;

    rot->x = craneGame_Atan2Deg(mtx[2][2], mtx[1][2]);
    rot->z = craneGame_Atan2Deg(mtx[0][0], mtx[0][1]);
    sinY = -mtx[0][2];
    square = 1.0 - sinY * sinY;
    if (square < 0.0) {
        square = -square;
    }
    cosY = sqrtf(square);
    if (rot->x > 90.0 && rot->x < 270.0 && rot->z > 90.0 && rot->z < 270.0) {
        rot->x += 180.0;
        if (rot->x >= 360.0) {
            rot->x -= 360.0;
        }
        rot->z += 180.0;
        if (rot->z >= 360.0) {
            rot->z -= 360.0;
        }
        cosY = -cosY;
    }
    rot->y = craneGame_Atan2Deg(cosY, sinY);
}

// Loads one of the things in the pile. The fields height, velY and floorNo of the player data hold its width, height
// and shape here.
void craneGame_PrizeInit(omObjData *obj) {
    CranePrize prizes[] = {
        { 0x2, 0, 15, 14 },
        { 0x3, 0, 16, 12 },
        { 0x4, 0, 16, 12 },
        { 0x5, 0, 16, 12 },
        { 0x6, 0, 17, 16 },
        { 0x7, 0, 19, 19 },
        { 0x8, 1, 4, 15 },
        { 0x9, 1, 4, 15 },
        { 0xA, 1, 4, 15 }
    };
    MgPlayerData *data;
    s16 no;

    obj->data = data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(data, 0, sizeof(MgPlayerData));
    if (craneGame_PrizeInitNo < CATCHER_NUM) {
        no = gPlayers[craneGame_CatcherPlayerNo[craneGame_PrizeInitNo]].character;
        data->padNo = gPlayers[craneGame_CatcherPlayerNo[craneGame_PrizeInitNo]].port;
    } else {
        no = craneGame_PrizeInitNo + 3;
    }
    obj->model[0] = ModelRead(prizes[no].file | 0x200000, 0xA9);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    HmfModelData[obj->model[0]].motionTime = Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].length;
    obj->func = craneGame_PrizeMain;
    MgObjTransSet(obj, ((f32)(craneGame_PrizeOrder[craneGame_PrizeInitNo] % 3) * 40.0 + ((f32)RANDOM(20) + -10.0) - 45.0) * 10.0, 1500.0f,
                  ((f32)(craneGame_PrizeOrder[craneGame_PrizeInitNo] / 3) * 50.0 + ((f32)RANDOM(20) + -10.0) - 45.0) * 10.0);
    if (craneGame_PrizeInitNo < CATCHER_NUM) {
        obj->rot.x = RANDOM(360);
        obj->rot.y = RANDOM(360);
        obj->rot.z = RANDOM(360);
    } else {
        obj->rot.x = RANDOM(90) - 45.0f;
        obj->rot.y = RANDOM(360);
        obj->rot.z = 0.0f;
    }
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    data->floorNo = prizes[no].shape;
    data->height = prizes[no].width * 10.0;
    data->velY = prizes[no].height * 10.0;
    data->angle = -1.0f;
    craneGame_HitAdd(obj->model[0]);
    craneGame_ShadowAdd(obj->model[0]);
    ((PrizeWork *)craneGame_WorkCreate(obj))->no = craneGame_PrizeInitNo;
    craneGame_PrizeInitNo++;
}

/* shakes a thing that struggles in the crane */
void craneGame_PrizeShake(omObjData *obj, s16 strength) {
    PrizeWork *work = PRIZE_WORK(obj);
    f32 mtx[4][4];
    f32 shakeMtx[4][4];
    Vec rot;

    guRotateRPYF(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    guRotateF(shakeMtx, sindf((f32)work->shakeTime * 11.25) * (2.0 * strength), 1.0f, 0.0f, 0.0f);
    guMtxCatF(mtx, shakeMtx, shakeMtx);
    craneGame_MtxToRot(shakeMtx, &rot);
    obj->rot.x = rot.x;
    obj->rot.y = rot.y;
    obj->rot.z = rot.z;
    work->shakeTime = (work->shakeTime + 1) & 0x1F;
}

/* one of the things in the pile: it lies there, hangs from the crane or falls */
void craneGame_PrizeMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    u16 buttons = 0;
    CraneWork *craneWork = CRANE_WORK(MgPlayerObjs[0]);
    PrizeWork *work = PRIZE_WORK(obj);
    HmfData *hmf;
    GAMEMES *timer;
    f32 size;

    if (work->isInit == 0) {
        work->isInit |= 1;
        work->flags = 6;
        work->state = PRIZE_WAIT;
        work->timer = work->no * 8 + 96;
        work->letGo = 0;
        work->shakeTime = 0;
        work->pressNum = 0;
        work->pressTime = 0;
        work->pressRate = 0;
        work->rumbleTimer = 0;
        work->shrinkTime = 0;
    }
    if (work->no < CATCHER_NUM && craneGame_IsStopped == 0) {
        if (!(gPlayers[craneGame_CatcherPlayerNo[work->no]].flags & PLAYER_IS_CPU)) {
            buttons = HuPadBtnDown[data->padNo];
        } else {
            buttons = 0;
            if (rand8() < gPlayers[craneGame_CatcherPlayerNo[work->no]].cpu_difficulty * 12 + 8) {
                buttons |= A_BUTTON;
            }
        }
        if (buttons & A_BUTTON) {
            if (HmfModelData[obj->model[0]].motionTime == Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].length) {
                HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                HmfModelData[obj->model[0]].motionTime = 0.0f;
            }
        }
    }
    switch (work->state) {
    case PRIZE_WAIT:
        if (omPauseChk() + omAllPauseF == 0) {
            if (--work->timer == 0) {
                work->state++;
            }
        }
        break;
    case PRIZE_FALL:
        if (omPauseChk() + omAllPauseF == 0) {
            size = obj->trans.y;
            work->speed.y += -4.0;
            obj->trans.y += work->speed.y;
            if (!(work->flags & 1)) {
                if (craneGame_FloorHit(obj) != 0) {
                    work->speed.y = -16.0f;
                    if (work->flags & 2) {
                        work->flags &= ~2;
                        HuAudFXPlay(0x193);
                        if (craneGame_Timer == 0) {
                            craneGame_ExitState = 1;
                        }
                        craneGame_LandNum++;
                    }
                } else {
                    work->flags |= 2;
                }
            } else {
                if (work->shrinkTime < 48) {
                    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f - work->shrinkTime / 48.0f;
                    work->shrinkTime++;
                }
                if (obj->trans.y < 300.0) {
                    hmf = HmfModelData[craneGame_HoleModel].hmf;
                    if (obj->trans.x != hmf->nodes->basePos.x) {
                        if (obj->trans.x > hmf->nodes->basePos.x) {
                            obj->trans.x -= 20.0;
                            if (obj->trans.x < hmf->nodes->basePos.x) {
                                obj->trans.x = hmf->nodes->basePos.x;
                            }
                        } else {
                            obj->trans.x += 20.0;
                            if (obj->trans.x > hmf->nodes->basePos.x) {
                                obj->trans.x = hmf->nodes->basePos.x;
                            }
                        }
                    }
                    if (obj->trans.z != hmf->nodes->basePos.z) {
                        if (obj->trans.z > hmf->nodes->basePos.z) {
                            obj->trans.z -= 20.0;
                            if (obj->trans.z < hmf->nodes->basePos.z) {
                                obj->trans.z = hmf->nodes->basePos.z;
                            }
                        } else {
                            obj->trans.z += 20.0;
                            if (obj->trans.z > hmf->nodes->basePos.z) {
                                obj->trans.z = hmf->nodes->basePos.z;
                            }
                        }
                    }
                }
                if (size >= 300.0 && obj->trans.y < 300.0) {
                    HuAudFXPlay(0x194);
                    omVibrate(craneGame_CranePlayerNo, 2, 2, 20);
                    timer = &gMesData[craneGame_TimerObj->work[0]];
                    switch (work->no) {
                    default:
                        craneGame_HoleNum++;
                        break;
                    case 3:
                        craneGame_Timer += 600;
                        timer->angle = 0;
                        timer->time = 2;
                        break;
                    case 4:
                        craneGame_Timer += 450;
                        timer->angle = 0;
                        timer->time = 2;
                        break;
                    case 5:
                        craneGame_Timer += 900;
                        timer->angle = 0;
                        timer->time = 2;
                        break;
                    }
                    if (craneGame_HoleNum == CATCHER_NUM) {
                        craneGame_ExitState = 1;
                    }
                    craneWork->sparkTimer = 32;
                }
                if (obj->trans.y < -2000.0) {
                    work->state = -1;
                    work->flags &= ~4;
                    if (craneGame_Timer == 0) {
                        craneGame_ExitState = 1;
                    }
                }
            }
        }
        if ((work->flags & 1) && craneGame_HoleStretch(obj->trans.y) != 0) {
            craneGame_ShadowSet(craneGame_HoleModel, 0.0f);
        }
        craneGame_PrizePush(obj);
        size = data->height > data->velY ? data->height : data->velY;
        craneGame_FieldLimit(&obj->trans.x, &obj->trans.y, &obj->trans.z, 0.0f, 0.0f, 0.0f, size, (work->flags & 1) + 1);
        break;
    case PRIZE_CAUGHT:
        if (omPauseChk() + omAllPauseF == 0) {
            if (work->letGo != 0) {
                work->state = PRIZE_FALL;
                work->flags |= 2;
                if (craneGame_OverHoleCheck(obj) != 0) {
                    work->flags |= 1;
                } else {
                    work->flags &= ~1;
                }
                work->letGo = 0;
                work->speed.y = 0.0f;
                work->pressNum = work->pressTime = 0;
            } else {
                craneGame_ShadowFade(obj->model[0], 0.0f);
                work->pressTime++;
                if (buttons & A_BUTTON) {
                    work->pressNum++;
                    if (work->rumbleTimer == 0) {
                        omVibrate(craneGame_CranePlayerNo, 5, 0, 5);
                        work->rumbleTimer = 4;
                    }
                }
                work->pressRate = work->pressNum / (f32)work->pressTime * 30.0;
                if (work->rumbleTimer != 0) {
                    work->rumbleTimer--;
                }
                craneGame_PrizeShake(obj, craneWork->grip);
            }
        }
        break;
    }
}

// Gives an object its work data.
CraneObjWork *craneGame_WorkCreate(omObjData *obj) {
    CraneObjWork *work = craneGame_Works[craneGame_WorkNum] = HuMemMemoryAllocPerm(sizeof(CraneObjWork));

    obj->work[0] = (u32)work >> 24;
    obj->work[1] = (u32)work >> 16;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->isInit = 0;
    work->flags = 0;
    work->state = 0;
    work->workNo = craneGame_WorkNum;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->unk18.x = work->unk18.y = work->unk18.z = 0.0f;
    work->unk24.x = work->unk24.y = work->unk24.z = 0.0f;
    work->unk3C[0] = work->unk3C[1] = work->unk3C[2] = work->unk3C[3] = 0;
    work->unk44[0] = work->unk44[1] = work->unk44[2] = work->unk44[3] = 0;
    work->unk4C[0] = work->unk4C[1] = work->unk4C[2] = work->unk4C[3] = 0;
    work->unk54[0] = work->unk54[1] = work->unk54[2] = work->unk54[3] = 0;
    craneGame_WorkNum++;
    return work;
}

// Frees all work data.
void craneGame_WorkKill(void) {
    s16 i;

    for (i = 0; i < craneGame_WorkNum; i++) {
        if (craneGame_Works[i] != NULL) {
            HuMemMemoryFreePerm(craneGame_Works[i]);
        }
    }
}

// Work data of an object.
CraneObjWork *craneGame_WorkGet(omObjData *obj) {
    return (CraneObjWork *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}
