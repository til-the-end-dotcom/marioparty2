/*
 * Archer-ival, one against three: the game itself.
 * One player shoots arrows at the three others, who ride on targets and dodge. The archer wins by hitting all three
 * within 30 seconds.
 * archerival_Phase: opening, start, play, finish, result, end. Objects: backdrop, the wall behind the targets, archer, arrow, targets with
 * their players, coins, and dummies.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "overlays/ovl_17.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

/* numbers in the table of actors, archerival_Actors */
#define ACTOR_ARCHER 0
#define ACTOR_PLAYER 1 /* 1 to 3 */
#define ACTOR_DUMMY 4  /* 4 and 5 */
#define ACTOR_BACKDROP 9
#define ACTOR_ARROW 11
#define ACTOR_COIN 12 /* 12 to 16 */
#define TARGET_END 6
#define TARGET_MAX 5
#define COIN_MAX 5
#define DUMMY_NUM 2

/* archerival_Phase: phases of the game */
enum { ARCHER_GAME_OPENING, ARCHER_GAME_START, ARCHER_GAME_PLAY, ARCHER_GAME_FINISH, ARCHER_GAME_RESULT, ARCHER_GAME_EXIT };

/* archerival_Winner */
enum { ARCHER_WINNER_NONE, ARCHER_WINNER_ARCHER, ARCHER_WINNER_TARGETS };

/* archerival_ArcherState: states of the player with the bow */
enum {
    ARCHER_WALK,
    ARCHER_DRAW_START,
    ARCHER_DRAW,
    ARCHER_AIM,
    ARCHER_SHOOT_START,
    ARCHER_SHOOT,
    ARCHER_SHOOT_END,
    ARCHER_TURN, // turns to the camera at the end
    ARCHER_WAIT,
    ARCHER_RESULT
};

/* steps of walking */
enum { WALK_STAND, WALK_START, WALK_MOVE };

/* states of the arrow */
enum { ARROW_NONE, ARROW_SHOT, ARROW_FLY };

/* unk26 of a target */
enum { TARGET_STAND, TARGET_FALL, TARGET_DOWN };

/* unk24 of a target: what a computer player does about the arrow */
enum { DODGE_NONE, DODGE_YES, DODGE_NO };

/* states of a coin */
enum { COIN_WAIT, COIN_RISE, COIN_STAY, COIN_END };

/* a coin that is waiting to appear */
typedef struct ArcherCoin {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u16 delay;
    /* 0x0E */ u8 active;
} ArcherCoin; // sizeof 0x10

/* starting place of a target */
typedef struct ArcherPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} ArcherPos;

/* sounds of the three dummies when they are hit */
typedef struct ArcherVoice {
    s16 seId[3];
} ArcherVoice;

/* model of a target */
typedef struct ArcherFile {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 no;
} ArcherFile;

typedef struct ArcherPlayerFiles {
    ArcherFile file[6];
} ArcherPlayerFiles;

typedef struct ArcherDummyFiles {
    ArcherFile file[3];
} ArcherDummyFiles;

/* speeds of the three dummies */
typedef struct ArcherSpeed {
    s16 speed[3];
} ArcherSpeed;

/* a target and how far away it is, nearest first */
typedef struct ArcherTarget {
    /* 0x00 */ u16 dist;
    /* 0x02 */ u16 no;
} ArcherTarget;

typedef struct ArcherMotionFile {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 unk04;
} ArcherMotionFile;

extern s16 archerival_WalkState;
extern u8 archerival_AimTargetNo;
extern u8 archerival_AimFakeNum; // how often a computer player aims somewhere else first
extern u8 archerival_AimNum;
extern u8 archerival_AimUsed;
extern s16 archerival_CheerTimer;
extern f32 archerival_ArcherOffsetX[]; // how far the arrow is from the middle of the archer, for each character
extern ArcherMotionFile archerival_ArcherMotions[][9];
extern char *archerival_BowNodes[][2];
extern char *archerival_HandNodes[][2];
extern s16 archerival_FaceDirs[];
extern u16 archerival_FaceFiles[];
extern u8 archerival_IsDonkeyKong;
extern u8 archerival_AimComRate[]; // how often a computer player aims at computer players, in percent
extern u8 archerival_AimPlayerRate[]; // how often a computer player aims at people, in percent
extern u8 archerival_AimRandomRate[];
extern s16 archerival_WalkSound;
extern s16 archerival_WalkSoundTimer;
extern ArcherTarget archerival_Targets[];
extern HuSprRes *archerival_BackPicture;

extern omObjData *archerival_ArrowObj;
extern omObjData *archerival_BackObj;
extern s16 archerival_BackAnim;
extern void *archerival_FaceData[];
extern s16 archerival_FaceAnim;
extern char *archerival_FaceNames[];

extern ArcherPos archerival_TargetPos[];
extern u8 archerival_DodgeRate[];
extern s32 archerival_IsCameraSet;
extern f32 archerival_ArrowSpeed;
extern f32 archerival_ArrowSpeedY;
extern s32 archerival_DummyCount;
extern s16 archerival_HideTimer;
extern ArcherCoin archerival_Coins[];
extern u8 archerival_PosUsed;
extern u16 archerival_Phase;
extern u16 archerival_Winner;
extern s16 archerival_Timer;
extern s16 archerival_EndTimer;
extern u8 archerival_ArcherState;
extern u16 archerival_HitNum;
extern u8 archerival_CoinNum;
extern u8 archerival_CoinShown;
extern f32 archerival_ArrowOffsetX;

int abs(int);

void archerival_StageInit(void);
void archerival_ArrowInit(omObjData *);
void archerival_BackgroundInit(omObjData *);
void archerival_TimeMain(omObjData *obj);
void archerival_FadeOutWait(omObjData *);
void archerival_ArrowMain(omObjData *obj);
void archerival_BackgroundDraw(Gfx **, s32, s32);
void archerival_GameInit(omObjData *obj);
u8 archerival_ArcherComTargetPick(omObjData *obj);
void archerival_ArcherMain(omObjData *obj);
void archerival_ArcherInit(omObjData *obj);
void archerival_TargetMove(omObjData *obj, MgActor *actor);

// Starts the minigame.
void archerival_OvlEntry(void) {
    archerival_StageInit();
}

// Clears the buttons and the stick of a player.
void archerival_PadClear(u8 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

// Sets the start positions of both cameras, once.
void archerival_CameraSet(void) {
    s32 i;

    if (archerival_IsCameraSet == 0) {
        archerival_IsCameraSet = 1;
        for (i = 0; i < 2; i++) {
            Hu3DCamSetPerspective(i, 30.0f, 80.0f, 8000.0f);
            CZoomM[i] = 950.0f;
            CRotM[i].x = 339.0f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 160.0f;
            CenterM[i].z = 133.0f;
        }
    }
}

// The backdrop does not change by itself.
void archerival_BackdropMain(omObjData *obj) {
}

// Loads the backdrop.
void archerival_BackdropInit(omObjData *obj) {
    MgActor *actor = &archerival_Actors[ACTOR_BACKDROP];
    MgObjWork *work;

    archerival_Anims[0] = espFileLoad(0x27000C);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, archerival_Anims[0], 0);
    SprBankSet(actor->sprite, 0, 0);
    SprAttrSet(actor->sprite, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(actor->sprite, 0, 160, 120);
    HuSprAnmModeSet(actor->sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(actor->sprite, 0, 0xFFF0);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    obj->func = archerival_BackdropMain;
}

// Adds the backdrop.
void archerival_BackdropCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    archerival_Actors[ACTOR_BACKDROP].obj = omAddObj(10, 0, 0, -1, archerival_BackdropInit);
}

// Draws the picture behind the targets.
void archerival_BackgroundDraw(Gfx **gfxp, s32 camera, s32 layer) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, archerival_BackPicture->palette);
    for (i = 0; i < 40; i += 8) {
        gDPLoadTextureTile(gfx++, archerival_BackPicture->firstPixels, G_IM_FMT_RGBA, G_IM_SIZ_8b, 192, 0, 0, i, 191, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 192 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 64 << 2, (i + 114) << 2, 256 << 2, (i + 122) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// The picture behind the targets does not change.
void archerival_BackgroundWait(omObjData *obj) {
}

// Loads the picture behind the targets.
void archerival_BackgroundInit(omObjData *obj) {
    archerival_BackAnim = espFileLoad(0x27000D);
    archerival_BackPicture = SprAnimGet(archerival_BackAnim);
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, archerival_BackgroundDraw, 2), 1);
    obj->func = archerival_BackgroundWait;
}

// Adds the picture behind the targets.
void archerival_BackgroundCreate(void) {
    archerival_BackObj = omAddObj(10, 0, 0, -1, archerival_BackgroundInit);
}

// Arc tangent in radians.
f32 archerival_AtanRad(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

// Distance and directions from one place to another.
void archerival_PolarGet(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = kmc_sqrt(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = archerival_AtanRad(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = archerival_AtanRad(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = kmc_sqrt(d.y * d.y + len * len);
    out->x = len;
    out->y = pitch;
    out->z = yaw;
}

// The arrow: is shot, flies and disappears.
void archerival_ArrowMain(omObjData *obj) {
    MgActor *actor = &archerival_Actors[ACTOR_ARROW];
    Vec from;
    Vec to;
    Vec polar;

    switch ((u16)actor->unk20) {
        case ARROW_SHOT:
            obj->rot.x = 270.0f;
            obj->rot.z = 180.0f;
            actor->unk20 = ARROW_FLY;
            archerival_ArrowSpeed = 11.75f;
            archerival_ArrowSpeedY = 8.0f;
            break;
        case ARROW_FLY:
            from.x = obj->trans.x;
            from.y = obj->trans.y;
            from.z = obj->trans.z;
            to.x = obj->trans.x = obj->trans.x + archerival_ArrowSpeed * sind(obj->rot.y);
            to.z = obj->trans.z = obj->trans.z + archerival_ArrowSpeed * cosd(obj->rot.y);
            to.y = obj->trans.y = obj->trans.y + archerival_ArrowSpeedY;
            archerival_PolarGet(&from, &to, &polar);
            obj->rot.x = polar.y + 180.0f;
            archerival_ArrowSpeedY -= 0.53f;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            // The original sets the place a second time here, with the angles.
            Hu3DModelPosSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
            if (archerival_ArrowSpeedY < 0.0f) {
                Hu3DModelCameraSet(obj->model[0], 1);
                if (obj->trans.y < -50.0f) {
                    actor->unk20 = ARROW_NONE;
                }
            }
            break;
    }
}

// Loads the arrow.
void archerival_ArrowInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x27000A, 0x2B9);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = archerival_ArrowMain;
}

// Adds the arrow.
void archerival_ArrowCreate(void) {
    archerival_ArrowObj = omAddObj(200, 1, 0, -1, archerival_ArrowInit);
}

// Sets the face of the archer.
void archerival_ArcherFaceSet(omObjData *obj, u8 anim) {
    s8 character = gPlayers[obj->work[0]].character;

    HmfAnimKill(archerival_FaceAnim);
    archerival_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, archerival_FaceData[anim], 0, archerival_FaceNames[character]);
}

// Picks one of several numbers that was not used yet.
u8 archerival_RandomPick(u8 num, u8 *used) {
    u8 count = num;
    u8 i = count;
    u8 no;
    u8 bits;

    for (bits = *used; bits != 0; bits >>= 1) {
        if (bits & 1) {
            i--;
        }
    }
    no = rand8() % i;
    bits = *used;
    for (i = 0; i < count; bits >>= 1, i++) {
        if (bits & 1) {
            continue;
        }
        if (no-- == 0) {
            break;
        }
    }
    i = (i < count) ? i : 0;
    *used |= 1 << i;
    return i;
}

// A computer player with the bow chooses a target.
u8 archerival_ArcherComTargetPick(omObjData *obj) {
    u8 level = gPlayers[obj->work[0]].cpu_difficulty;
    u8 hitCom = rand8() % 100 < archerival_AimComRate[level];
    u8 hitPlayer = rand8() % 100 < archerival_AimPlayerRate[level];
    u8 random = rand8() % 100 < archerival_AimRandomRate[level];
    u8 comNum = 0;
    u8 playerNum = 0;
    u8 num = 0;
    u16 bestDist = 0xFFFF;
    u8 best = 0;
    ArcherTarget *target;
    MgActor *actor;
    u16 dist;
    u16 i;
    u16 j;
    u16 distTemp;
    u16 noTemp;
    u16 distNext;
    u16 noNext;

    target = archerival_Targets;
    for (i = 0; i < TARGET_MAX; i++, target++) {
        target->dist = bestDist;
        target->no = best;
    }
    for (i = ACTOR_PLAYER; i < TARGET_END; i++) {
        actor = &archerival_Actors[i];
        if (actor->unk26 == TARGET_STAND) {
            if (i < ACTOR_DUMMY) {
                if (actor->comF == 0) {
                    playerNum++;
                }
                comNum++;
            }
            num++;
        }
    }
    if (num == 0) {
        return 0;
    }
    hitPlayer = (playerNum != 0) ? hitPlayer : 0;
    hitCom = (comNum != 0) ? hitCom : 0;
    hitPlayer = (random == 1) ? 0 : hitPlayer;
    for (i = ACTOR_PLAYER; i < TARGET_END; i++) {
        actor = &archerival_Actors[i];
        if (actor->unk26 != TARGET_STAND) {
            continue;
        }
        if (hitPlayer) {
            if (actor->comF != 0) {
                continue;
            }
        } else if (hitCom) {
            if (i >= ACTOR_DUMMY) {
                continue;
            }
        }
        dist = abs(obj->trans.x + archerival_ArrowOffsetX - actor->obj->trans.x);
        if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
        target = archerival_Targets;
        for (j = 0; j < TARGET_MAX; j++, target++) {
            if (dist < target->dist) {
                distTemp = target->dist;
                noTemp = target->no;
                target->dist = dist;
                target->no = i;
                for (j++, target++; j < TARGET_MAX; j++, target++) {
                    distNext = target->dist;
                    noNext = target->no;
                    target->dist = distTemp;
                    target->no = noTemp;
                    distTemp = distNext;
                    noTemp = noNext;
                }
                break;
            }
        }
    }
    return best;
}

// A computer player with the bow walks in front of its target; TRUE when it can shoot.
s16 archerival_ArcherComAim(omObjData *obj, MgActor *actor, s16 *dir, u8 *targetNo) {
    MgActor *target;
    s16 result = FALSE;

    if (*targetNo != 0) {
        target = &archerival_Actors[*targetNo];
        if ((u16)abs(obj->trans.x + archerival_ArrowOffsetX - target->obj->trans.x) < 8) {
            result = TRUE;
        } else {
            *dir = (s32)(target->obj->trans.x - (obj->trans.x + archerival_ArrowOffsetX));
        }
    } else {
        *targetNo = archerival_ArcherComTargetPick(obj);
    }
    return result;
}

// Blends over to another motion.
void archerival_ArcherMotionChange(omObjData *obj, u16 motion, s16 start, s16 time, s16 attr) {
    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[motion]), start, time, attr);
}

static inline void PlayArcherWalkSe(omObjData *obj) {
    if (archerival_WalkSound >= 0) {
        HuAudFXStop(archerival_WalkSound);
    }
    archerival_WalkSound = HuAudFXPlayPlayerChecked(0x34, obj->work[0]);
    archerival_WalkSoundTimer = 21;
}

// Motions of walking: start, walk and stop.
void archerival_ArcherWalkMotion(omObjData *obj, s16 speed, s16 *state) {
    u16 motion = 4;
    u16 stopMotion;

    if (archerival_ArcherState == ARCHER_WALK) {
        motion = 1;
    }
    stopMotion = (archerival_ArcherState != ARCHER_WALK) ? 3 : 0;
    if (speed != 0) {
        switch (*state) {
            case WALK_STAND:
                archerival_ArcherMotionChange(obj, motion, 0, 7, 1);
                *state = WALK_START;
                PlayArcherWalkSe(obj);
                break;
            case WALK_START:
                if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
                    Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    if (speed > 0) {
                        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    } else {
                        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
                    }
                    *state = WALK_MOVE;
                }
                if (--archerival_WalkSoundTimer == 0) {
                    PlayArcherWalkSe(obj);
                }
                break;
            case WALK_MOVE:
                if (Hu3DMotionTimeGet(obj->model[0]) >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
                    Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    if (speed > 0) {
                        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    } else {
                        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
                    }
                }
                if (--archerival_WalkSoundTimer == 0) {
                    PlayArcherWalkSe(obj);
                }
                break;
        }
        obj->trans.x += (speed > 0) ? 4.0f : -4.0f;
        if (speed > 0 && obj->trans.x > 200.0f - archerival_ArrowOffsetX) {
            obj->trans.x = 200.0f - archerival_ArrowOffsetX;
        } else if (speed < 0 && obj->trans.x < -(archerival_ArrowOffsetX + 200.0f)) {
            obj->trans.x = -(archerival_ArrowOffsetX + 200.0f);
        }
    } else if (*state != WALK_STAND) {
        archerival_ArcherMotionChange(obj, stopMotion, 0, 7, 1);
        *state = WALK_STAND;
        if (archerival_WalkSound >= 0) {
            HuAudFXStop(archerival_WalkSound);
        }
    }
}

const char archerival_HandName5[] = "c005_000-bmerge6";
const char archerival_BodyName5[] = "c005_000-cyl1_1_3";
const char archerival_HandName4[] = "Luigi1-migi-te1_1";
const char archerival_BodyName4[] = "Luigi1-karada_2_1_1";
const char archerival_HandName3[] = "c003_000-bmerge1_8";
const char archerival_BodyName3[] = "c003_000-yoshi_body_2_3";
const char archerival_HandName2[] = "C002_000b-bmerge16";
const char archerival_BodyName2[] = "C002_000b-cone7_1_1_1_1_1";
const char archerival_HandName1[] = "c001_000-migi-te2_3";
const char archerival_BodyName1[] = "c001_000-karada_1";
const char archerival_HandName0[] = "migi-te3_2_1";
const char archerival_BodyName0[] = "karada_2_1_1_1";
const char archerival_FaceName5[] = "c005l_0_DEF";
const char archerival_FaceName4[] = "c004l_0_DEF";
const char archerival_FaceName3[] = "c003l_0_DEF";
const char archerival_FaceName2[] = "c002l_0_DEF";
const char archerival_FaceName1[] = "c001l_0_DEF";
const char archerival_FaceName0[] = "c000l_0_DEF";

// The archer: walks, draws the bow, shoots; wins or loses.
void archerival_ArcherMain(omObjData *obj) {
    MgActor *actor = archerival_Actors;
    MgActor *arrowActor = &actor[ACTOR_ARROW];
    omObjData *arrow = arrowActor->obj;
    s16 dir = 0;
    s16 done = FALSE;
    s16 i;
    u8 used;
    u8 no;
    f32 offset;

    switch (archerival_ArcherState) {
        case ARCHER_WALK:
            if (archerival_Phase == ARCHER_GAME_PLAY) {
                if (actor->comF == 0) {
                    if ((u16)arrowActor->unk20 == ARROW_NONE && (HuPadBtnDown[gPlayers[obj->work[0]].port] & A_BUTTON)) {
                        done = TRUE;
                    } else {
                        dir = HuPadStkX[gPlayers[obj->work[0]].port];
                    }
                } else if ((u16)arrowActor->unk20 == ARROW_NONE) {
                    done = archerival_ArcherComAim(obj, actor, &dir, &archerival_AimTargetNo);
                }
                if (done) {
                    archerival_ArcherMotionChange(obj, 2, 0, 5, 1);
                    archerival_ArcherState = ARCHER_DRAW_START;
                } else {
                    archerival_ArcherWalkMotion(obj, dir, &archerival_WalkState);
                }
            } else if (archerival_Phase == ARCHER_GAME_FINISH) {
                archerival_ArcherMotionChange(obj, 0, 0, 5, 1);
                if (_CheckFlag(FLAG_COASTER)) {
                    archerival_ArcherState = ARCHER_RESULT;
                } else {
                    archerival_ArcherState = ARCHER_TURN;
                    actor->workS[0] = (obj->trans.x <= 0.0f) ? -20 : 20;
                }
            }
            break;
        case ARCHER_DRAW_START:
            if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                archerival_ArcherState = ARCHER_DRAW;
                if (arrow != NULL) {
                    Hu3DModelCameraSet(arrow->model[0], 2);
                    Hu3DModelAttrChange(arrow->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(arrow->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                    Hu3DModelHookSet(arrow->model[0], obj->model[0], "item_hook");
                }
            }
            break;
        case ARCHER_DRAW:
            if (Hu3DMotionTimeGet(obj->model[0]) == 56.0f) {
                HuAudFXPlay(0x1D7);
            }
            if (Hu3DMotionTimeGet(obj->model[0]) >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                archerival_ArcherState = ARCHER_AIM;
                archerival_WalkState = 0;
                archerival_AimFakeNum = 0;
                if (actor->comF != 0) {
                    if (rand8() % 100 < 50) {
                        archerival_AimTargetNo = 0;
                    }
                    if (gPlayers[obj->work[0]].cpu_difficulty == 0) {
                        for (i = 0; i < 5; i++) {
                            if (archerival_Targets[i].no == 0) {
                                break;
                            }
                        }
                        if (i >= 2) {
                            if (i < 3) {
                                archerival_AimNum = i;
                            } else {
                                archerival_AimNum = 3;
                            }
                            archerival_AimUsed = 0;
                            archerival_AimTargetNo = archerival_Targets[archerival_RandomPick(archerival_AimNum, &archerival_AimUsed)].no;
                            archerival_AimFakeNum = rand8() % 3;
                        }
                    }
                }
            }
            break;
        case ARCHER_AIM:
            if (archerival_Phase != ARCHER_GAME_FINISH) {
                if (actor->comF == 0) {
                    if (HuPadBtnDown[gPlayers[obj->work[0]].port] & A_BUTTON) {
                        done = TRUE;
                    } else {
                        dir = HuPadStkX[gPlayers[obj->work[0]].port];
                    }
                } else {
                    done = archerival_ArcherComAim(obj, actor, &dir, &archerival_AimTargetNo);
                    if (done && archerival_AimFakeNum != 0) {
                        used = archerival_AimUsed;
                        no = archerival_RandomPick(archerival_AimNum, &archerival_AimUsed);
                        archerival_AimUsed = used ^ archerival_AimUsed;
                        archerival_AimTargetNo = archerival_Targets[no].no;
                        archerival_AimFakeNum--;
                        done = FALSE;
                    }
                }
            } else {
                done = TRUE;
            }
            if (done) {
                archerival_ArcherMotionChange(obj, 3, 0, 1, 1);
                archerival_ArcherState = ARCHER_SHOOT_START;
            } else {
                archerival_ArcherWalkMotion(obj, dir, &archerival_WalkState);
            }
            break;
        case ARCHER_SHOOT_START:
            if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                HuAudFXPlayPlayerChecked(0x1D8, obj->work[0]);
                if (actor->comF == 0) {
                    omVibrate(obj->work[0], 20, 0, 20);
                }
                archerival_ArcherState = ARCHER_SHOOT;
                if (arrow != NULL) {
                    Hu3DModelAttrChange(arrow->model[0], HU3D_ATTR_HOOK, 0);
                    arrowActor->unk20 = ARROW_SHOT;
                    arrow->trans.x = obj->trans.x + archerival_ArrowOffsetX;
                    arrow->trans.y = obj->trans.y + 100.0f;
                    arrow->trans.z = obj->trans.z;
                    arrow->rot.y = obj->rot.y;
                }
            }
            break;
        case ARCHER_SHOOT:
            if (Hu3DMotionTimeGet(obj->model[0]) >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                archerival_ArcherMotionChange(obj, 0, 0, 20, 1);
                archerival_ArcherState = ARCHER_SHOOT_END;
            }
            break;
        case ARCHER_SHOOT_END:
            if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                archerival_ArcherState = ARCHER_WALK;
                archerival_WalkState = 0;
                archerival_AimTargetNo = 0;
            }
            break;
        case ARCHER_TURN:
            if (obj->rot.y == 0.0f) {
                done = TRUE;
            } else {
                obj->rot.y += actor->workS[0];
                if (obj->rot.y >= 360.0f || obj->rot.y <= 0.0f) {
                    obj->rot.y = 0.0f;
                    done = TRUE;
                }
            }
            if (done && Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
                archerival_ArcherState = ARCHER_WAIT;
            }
            break;
        case ARCHER_WAIT:
            if (archerival_Winner == ARCHER_WINNER_ARCHER) {
                Hu3DMotionCopy(obj->model[0], obj->motion[5]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                archerival_ArcherFaceSet(obj, 1);
                switch (gPlayers[obj->work[0]].character) {
                    case 0:
                        archerival_CheerTimer = 49;
                        break;
                    case 1:
                        archerival_CheerTimer = 58;
                        break;
                    case 2:
                        archerival_CheerTimer = 53;
                        break;
                    case 3:
                        archerival_CheerTimer = 38;
                        break;
                    case 4:
                        archerival_CheerTimer = 45;
                        break;
                    case 5:
                        archerival_CheerTimer = 27;
                        break;
                }
                PlayMusic(0x51);
                archerival_ArcherState = ARCHER_RESULT;
            } else if (archerival_Winner == ARCHER_WINNER_TARGETS) {
                Hu3DMotionCopy(obj->model[0], obj->motion[6]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                archerival_ArcherFaceSet(obj, 2);
                PlayMusic(0x52);
                archerival_ArcherState = ARCHER_RESULT;
            }
            break;
        case ARCHER_RESULT:
            if (archerival_Winner == ARCHER_WINNER_ARCHER && archerival_CheerTimer > 0) {
                if (--archerival_CheerTimer == 0) {
                    CharFXPlayPlayer(0x103, obj->work[0]);
                }
            }
            break;
    }
    if (archerival_IsDonkeyKong) {
        offset = (archerival_ArcherState < ARCHER_TURN) ? 50.0f : 0.0f;
    } else {
        offset = 15.0f;
    }
    offset += obj->trans.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, actor->workF[0], offset);
}

// Loads the archer and the bow.
void archerival_ArcherInit(omObjData *obj) {
    s8 character;
    s32 dir;
    s32 file;
    s32 bowDir = 0x270000;
    MgPlayerData *data;
    s16 i;

    archerival_Actors[ACTOR_ARCHER].comF = gPlayers[obj->work[0]].flags & PLAYER_IS_CPU;
    character = gPlayers[obj->work[0]].character;
    archerival_IsDonkeyKong = (character == 5);
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[1];
    archerival_ArrowOffsetX = archerival_ArcherOffsetX[character];
    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * 12, OM_OBJ_TAG);
    data->padNo = gPlayers[obj->work[0]].port;
    obj->model[0] = ModelRead3(dir | file, 0x6A9);
    for (i = 0; i < 3; i++) {
        dir = archerival_FaceDirs[character] << 16;
        archerival_FaceData[i] = DataRead(dir | archerival_FaceFiles[i]);
    }
    archerival_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, archerival_FaceData[0], 0, archerival_FaceNames[character]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->model[1] = ModelRead(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_AA_MASK, HU3D_ATTR_AA_FULL);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_ZBUF_MASK, 0);
    MotionRead(obj, 0, dir | archerival_ArcherMotions[character][0].no);
    MotionRead(obj, 1, dir | archerival_ArcherMotions[character][1].no);
    MotionRead(obj, 2, dir | archerival_ArcherMotions[character][2].no);
    MotionRead(obj, 3, dir | archerival_ArcherMotions[character][3].no);
    MotionRead(obj, 4, dir | archerival_ArcherMotions[character][4].no);
    MotionRead(obj, 5, dir | archerival_ArcherMotions[character][7].no);
    MotionRead(obj, 6, dir | archerival_ArcherMotions[character][8].no);
    data->motionLockF = 0;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->velY = 1000.0f;
    data->stateFlags = 0;
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    MgPlayerHitFlagSet(obj, 0, 2);
    obj->model[9] = ModelRead3(archerival_ArcherMotions[character][5].no | bowDir, 0xAAD);
    Hu3DModelObjLink(obj->model[9], archerival_BowNodes[character][0], obj->model[0], archerival_HandNodes[character][0]);
    Hu3DModelRemakeStatic(obj->model[9]);
    obj->model[10] = ModelRead3(archerival_ArcherMotions[character][6].no | bowDir, 0xAAD);
    Hu3DModelObjLink(obj->model[10], archerival_BowNodes[character][1], obj->model[0], archerival_HandNodes[character][1]);
    Hu3DModelRemakeStatic(obj->model[10]);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 225.0f;
    obj->rot.y = 180.0f;
    archerival_Actors[ACTOR_ARCHER].workF[0] = obj->trans.y;
    archerival_PadClear(obj->work[0]);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[9], 2);
    Hu3DModelCameraSet(obj->model[10], 2);
    obj->func = archerival_ArcherMain;
}

static inline MgActor *GetArcherActor(s32 actorNo) {
    MgActor *actor = archerival_Actors;

    return &actor[actorNo];
}

static inline s32 GetPlayerArcherNo(s32 playerNo) {
    switch (playerNo) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
        case 0:
            return 0;
    }
}

// Adds the player who plays alone as the archer.
void archerival_ArcherCreate(void) {
    MgActor *actor = archerival_Actors;
    omObjData *obj;
    u16 no;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    no = GetPlayerArcherNo(i);
    obj = omAddObj(100, 11, 60, -1, archerival_ArcherInit);
    obj->work[0] = actor->no = no;
    actor->obj = obj;
    MgPlayerObjs[MgPlayerNum] = obj;
    MgPlayerNum++;
}

// Lets coins fly out of a place.
void archerival_CoinAdd(f32 x, f32 y, f32 z, u8 num) {
    ArcherCoin *coin;
    u16 i;

    for (i = 0; i < num; i++) {
        if (archerival_CoinShown >= COIN_MAX) {
            break;
        }
        coin = &archerival_Coins[archerival_CoinShown++];
        coin->pos.x = x;
        coin->pos.y = y;
        coin->pos.z = z;
        coin->active = 1;
        coin->delay = i * 5;
    }
}

// Whether the arrow hits a target.
void archerival_TargetHitCheck(omObjData *obj, MgActor *actor, s16 dir) {
    ArcherVoice voice = { { 0x1DB, 0x1DD, 0x1DA } };
    MgActor *arrowActor = &archerival_Actors[ACTOR_ARROW];
    omObjData *arrow = arrowActor->obj;
    s16 left = obj->trans.x - 27.0f;
    s16 right = obj->trans.x + 27.0f;
    s16 z = obj->trans.z;
    s16 arrowX = arrow->trans.x;
    f32 arrowZ = arrow->trans.z - 84.0f;
    s16 front = arrowZ + 11.75f + 1.0f;
    s16 back = arrowZ;
    u8 num;

    if ((u16)arrowActor->unk20 == ARROW_FLY) {
        if (front > z && back < z) {
            if (left <= arrowX && right >= arrowX) {
                arrowActor->unk20 = ARROW_NONE;
                Hu3DModelAttrChange(arrow->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                HuAudFXPlay(0x1D9);
                if (archerival_Phase == ARCHER_GAME_PLAY) {
                    if (obj->work[0] < ACTOR_DUMMY) {
                        archerival_HitNum++;
                        CharFXPlayPlayer(0x1DF, obj->work[0]);
                        actor->unk26 = TARGET_FALL;
                        if (actor->comF == 0) {
                            omVibrate(obj->work[0], 20, 0, 20);
                        }
                    } else {
                        // the coins of a dummy (number 4 to 6) come after the four rates of the computer players
                        num = archerival_DodgeRate[obj->work[0]];
                        HuAudFXPlay(voice.seId[obj->work[0] - ACTOR_DUMMY]);
                        actor->unk26 = TARGET_FALL;
                        archerival_CoinAdd(obj->trans.x, obj->trans.y + 50.0f, obj->trans.z + 30.0f, num);
                        archerival_CoinNum += num;
                    }
                }
                Hu3DModelPosSet(obj->model[1], arrow->trans.x, arrow->trans.y, obj->trans.z + 30.0f);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            }
        }
    }
}

// How far a target can move before it touches the wall or another one.
s16 archerival_TargetMoveLimit(omObjData *obj, MgActor *actor, s16 speed) {
    s16 left = obj->trans.x + speed - 27.0f;
    s16 right = obj->trans.x + speed + 27.0f;
    s16 blocked = 0;
    s16 moved = speed;
    MgActor *arrowActor;
    omObjData *other;
    s16 otherLeft;
    s16 otherRight;
    s16 front;
    s16 back;
    f32 arrowZ;
    s16 i;

    if (speed > 0 && obj->trans.x >= 200.0f) {
        obj->trans.x = 200.0f;
        blocked = speed;
        speed = 0;
        moved = 0;
    } else if (speed < 0 && obj->trans.x <= -200.0f) {
        obj->trans.x = -200.0f;
        blocked = speed;
        speed = 0;
        moved = 0;
    } else if (speed != 0) {
        for (i = ACTOR_PLAYER; i < TARGET_END; i++) {
            actor = &archerival_Actors[i];
            if (actor->no == obj->work[0] || actor->unk26 != TARGET_STAND) {
                continue;
            }
            other = actor->obj;
            otherLeft = other->trans.x - 27.0f;
            otherRight = other->trans.x + 27.0f;
            if (speed > 0) {
                if (right >= otherLeft && left < otherRight) {
                    obj->trans.x = otherLeft - 27;
                    blocked = speed;
                    speed = 0;
                    break;
                }
            } else {
                if (otherRight >= left && otherLeft < right) {
                    obj->trans.x = otherRight + 27;
                    blocked = speed;
                    speed = 0;
                    break;
                }
            }
        }
        arrowActor = &archerival_Actors[ACTOR_ARROW];
        other = arrowActor->obj;
        arrowZ = other->trans.z - 84.0f;
        front = arrowZ + 11.75f + 1.0f;
        back = arrowZ;
        if (speed != 0) {
            if ((u16)arrowActor->unk20 == ARROW_FLY) {
                if ((!(obj->trans.z < front) || !(obj->trans.z > back)) && obj->trans.z >= back && obj->trans.z < other->trans.z + 10.0f) {
                    if (other->trans.x >= left && other->trans.x <= right) {
                        if (speed > 0) {
                            if (obj->trans.x < other->trans.x) {
                                speed = 0;
                            }
                        } else if (obj->trans.x > other->trans.x) {
                            speed = 0;
                        }
                    }
                }
            }
        }
    }
    if (speed != 0) {
        obj->trans.x += speed;
        if (speed <= 0) {
            obj->rot.y = 180.0f;
        } else {
            obj->rot.y = 0.0f;
        }
    }
    if (blocked != 0) {
        if (blocked <= 0) {
            obj->rot.y = 180.0f;
        } else {
            obj->rot.y = 0.0f;
        }
    }
    return moved;
}

// Moves a target: a person, or a computer player that gets out of the way.
void archerival_TargetMove(omObjData *obj, MgActor *actor) {
    ArcherSpeed speeds = { { 1, 2, 3 } };
    MgActor *arrowActor = &archerival_Actors[ACTOR_ARROW];
    omObjData *arrow = arrowActor->obj;
    s16 front = arrow->trans.z - 84.0f + 11.75f + 1.0f;
    s16 speed;
    s16 left;
    s16 right;
    s16 dir;
    s16 dodge;
    s8 stick;
    u8 level;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 3 plain rewrites do not match either.
    // Mark accepted this one for the review.
    s32 pad[2];

    if (obj->work[0] < ACTOR_DUMMY) {
        level = gPlayers[obj->work[0]].cpu_difficulty;
    } else {
        level = 3;
    }
    if ((u16)arrowActor->unk20 == ARROW_NONE) {
        actor->unk24 = DODGE_NONE;
    } else if (actor->unk24 == DODGE_NONE) {
        actor->unk24 = (rand8() % 100 < archerival_DodgeRate[level]) ? DODGE_YES : DODGE_NO;
    }
    speed = 0;
    dodge = FALSE;
    if (archerival_Phase == ARCHER_GAME_PLAY) {
        if (actor->comF == 0) {
            stick = HuPadStkX[gPlayers[obj->work[0]].port];
            speed = stick;
            if (stick != 0) {
                speed = (stick > 0) ? 2 : -2;
                archerival_TargetMoveLimit(obj, actor, speed);
            }
        } else {
            if (actor->unk24 & DODGE_YES) {
                if (obj->trans.z <= front) {
                    left = obj->trans.x - 27.0f;
                    right = obj->trans.x + 27.0f;
                    if (left <= arrow->trans.x && arrow->trans.x <= right) {
                        if (arrow->trans.x - 27.0f <= -196.0f) {
                            dir = 1;
                        } else if (arrow->trans.x + 27.0f >= 196.0f) {
                            dir = -1;
                        } else {
                            dir = obj->trans.x - arrow->trans.x;
                        }
                        speed = speeds.speed[actor->unk28];
                        if (dir < 0) {
                            speed = ~speed + 1;
                        }
                        dodge = TRUE;
                    }
                }
            }
            if (!dodge) {
                if (--actor->unk2A != 0) {
                    speed = actor->workS[0];
                } else {
                    speed = speeds.speed[actor->unk28];
                    if (rand8() & 1) {
                        speed = ~speed + 1;
                    }
                    actor->unk2A = (rand8() % 5 + 1) * 15;
                }
            }
            if (archerival_TargetMoveLimit(obj, actor, speed) == 0) {
                speed = ~speed + 1;
            }
            if (speed != 0) {
                actor->workS[0] = speed;
            }
        }
    }
    archerival_TargetHitCheck(obj, actor, speed);
}

// A target: stands, or falls over after a hit.
void archerival_TargetMain(omObjData *obj, MgActor *actor) {
    switch (actor->unk26) {
        case TARGET_STAND:
            archerival_TargetMove(obj, actor);
            break;
        case TARGET_FALL:
            if (obj->rot.y != 0.0f) {
                obj->rot.x += 4.0f;
                if (obj->rot.x >= 120.0f) {
                    obj->rot.x = 120.0f;
                }
            } else {
                if (obj->rot.x == 0.0f) {
                    obj->rot.x = 360.0f;
                }
                obj->rot.x -= 4.0f;
                if (obj->rot.x <= 240.0f) {
                    obj->rot.x = 240.0f;
                }
            }
            obj->trans.y -= 1.3f;
            obj->trans.z += 0.4f;
            if (obj->trans.y < 0.0f) {
                actor->unk26 = TARGET_DOWN;
            }
            break;
        case TARGET_DOWN:
            break;
    }
}

// A player as a target.
void archerival_PlayerMain(omObjData *obj) {
    MgActor *actor;
    s16 i;

    for (i = ACTOR_PLAYER; i < ACTOR_DUMMY; i++) {
        actor = &archerival_Actors[i];
        if (actor->no == obj->work[0]) {
            break;
        }
    }
    archerival_TargetMain(obj, actor);
}

// Loads a player as a target.
void archerival_PlayerInit(omObjData *obj) {
    ArcherPlayerFiles files = { {
        { 0, 0 },
        { 0, 1 },
        { 0, 2 },
        { 0, 3 },
        { 0, 4 },
        { 0, 5 },
    } };
    MgActor *actor;
    u8 character;
    u8 posNo;
    s16 i;

    for (i = ACTOR_PLAYER; i < ACTOR_DUMMY; i++) {
        actor = &archerival_Actors[i];
        if (actor->no == obj->work[0]) {
            break;
        }
    }
    character = gPlayers[obj->work[0]].character;
    posNo = archerival_RandomPick(5, &archerival_PosUsed);
    obj->trans.x = archerival_TargetPos[posNo].x;
    obj->trans.y = archerival_TargetPos[posNo].y;
    obj->trans.z = archerival_TargetPos[posNo].z;
    obj->model[0] = ModelRead3(files.file[character].no | 0x270000, 0x2B9);
    obj->model[1] = ModelRead3(10, 0x28D);
    Hu3DModelScaleSet(obj->model[1], 0.4f, 0.4f, 0.4f);
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        actor->comF = 1;
    } else {
        actor->comF = 0;
        archerival_PadClear(obj->work[0]);
    }
    actor->workS[0] = 0;
    actor->unk28 = actor->unk2A = 1;
    actor->unk26 = TARGET_STAND;
    actor->unk24 = DODGE_NONE;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = archerival_PlayerMain;
}

static inline void SetArcherPlayer(MgActor *actor, omObjData *obj, s32 playerNo) {
    u16 no;

    switch ((s16)playerNo) {
        case 1:
            no = 1;
            break;
        case 2:
            no = 2;
            break;
        case 3:
            no = 3;
            break;
        default:
        case 0:
            no = 0;
            break;
    }
    obj->work[0] = actor->no = no;
    actor->obj = obj;
}

// Adds the three other players as targets.
void archerival_PlayerCreate(void) {
    MgActor *actor;
    omObjData *obj;
    s32 playerNo;
    s32 actorNo;
    s16 i;

    archerival_PosUsed = 4;
    actorNo = ACTOR_PLAYER;
    for (i = 0; i < 4; i++) {
        if (archerival_Actors[ACTOR_ARCHER].no == i) {
            continue;
        }
        actor = (MgActor *)(actorNo * sizeof(MgActor) + (u32)archerival_Actors);
        obj = omAddObj(300, 2, 1, -1, archerival_PlayerInit);
        playerNo = i;
        SetArcherPlayer(actor, obj, playerNo);
        actorNo++;
    }
}

// A target that nobody plays.
void archerival_DummyMain(omObjData *obj) {
    MgActor *actor;
    s16 i;

    for (i = ACTOR_DUMMY; i < TARGET_END; i++) {
        actor = &archerival_Actors[i];
        if (actor->no == obj->work[0]) {
            break;
        }
    }
    archerival_TargetMain(obj, actor);
}

// Loads a target that nobody plays.
void archerival_DummyInit(omObjData *obj) {
    ArcherDummyFiles files = { {
        { 0, 6 },
        { 0, 7 },
        { 0, 8 },
    } };
    MgActor *actor;
    u8 type;
    u8 posNo;
    s16 i;

    for (i = ACTOR_DUMMY; i < TARGET_END; i++) {
        actor = &archerival_Actors[i];
        if (actor->no == obj->work[0]) {
            break;
        }
    }
    type = actor->no - ACTOR_DUMMY;
    if (++archerival_DummyCount == 1) {
        archerival_PosUsed ^= 4;
    }
    posNo = archerival_RandomPick(5, &archerival_PosUsed);
    obj->trans.x = archerival_TargetPos[posNo].x;
    obj->trans.y = archerival_TargetPos[posNo].y;
    obj->trans.z = archerival_TargetPos[posNo].z;
    obj->model[0] = ModelRead3(files.file[type].no | 0x270000, 0x2B9);
    obj->model[1] = ModelRead3(10, 0x28D);
    Hu3DModelScaleSet(obj->model[1], 0.4f, 0.4f, 0.4f);
    actor->comF = 1;
    actor->workS[0] = 0;
    actor->unk2A = 1;
    actor->unk28 = actor->no - ACTOR_DUMMY;
    actor->unk26 = TARGET_STAND;
    actor->unk24 = DODGE_NONE;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = archerival_DummyMain;
}

// Adds two targets that nobody plays.
void archerival_DummyCreate(void) {
    MgActor *actor;
    omObjData *obj;
    u8 used;
    s16 i;

    i = 0;
    used = 0;
    for (; i < 2; i++) {
        actor = &archerival_Actors[ACTOR_DUMMY + i];
        obj = omAddObj(400, 2, 1, -1, archerival_DummyInit);
        obj->work[0] = actor->no = archerival_RandomPick(3, &used) + ACTOR_DUMMY;
        actor->obj = obj;
    }
}

// A coin flies away.
void archerival_CoinMain(omObjData *obj) {
    MgActor *actor;
    ArcherCoin *coin;
    s16 i;

    for (i = ACTOR_COIN; i < ACTOR_COIN + COIN_MAX; i++) {
        actor = &archerival_Actors[i];
        if (actor->no == obj->work[0]) {
            break;
        }
    }
    coin = &archerival_Coins[i - ACTOR_COIN];
    switch ((u16)actor->unk20) {
        case COIN_WAIT:
            if (coin->active) {
                if (coin->delay == 0) {
                    obj->trans.x = coin->pos.x;
                    obj->trans.y = coin->pos.y;
                    obj->trans.z = coin->pos.z;
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    actor->unk20 = COIN_RISE;
                    actor->workF[0] = 15.0f;
                    HuAudFXPlay(9);
                } else {
                    coin->delay--;
                }
            }
            break;
        case COIN_RISE:
            obj->trans.y += actor->workF[0];
            actor->workF[0] += -1.5f;
            if (actor->workF[0] <= 0.0f) {
                actor->unk22 = 8;
                actor->unk20 = COIN_STAY;
            }
            break;
        case COIN_STAY:
            if (actor->unk22-- == 0) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z + 20.0f);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                actor->unk20 = COIN_END;
            }
            break;
    }
}

// Loads a coin and its shadow.
void archerival_CoinInit(omObjData *obj) {
    u16 id;
    u32 time;

    obj->model[0] = ModelRead3(7, 0x68D);
    id = SprModelRead(14, 0xA89, 8);
    obj->model[0] = HmfSprData[id].model;
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    time = (u32)guRandom() / 16 % 300;
    time /= 100;
    HmfAnimSpeedSet(HmfSprData[id].texture, time);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->model[1] = ModelRead3(8, 0x68D);
    Hu3DModelScaleSet(obj->model[1], 0.6f, 0.6f, 0.6f);
    Hu3DModelColorSet(obj->model[1], 0x3F, 0x1F, 0, 0x3F);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = archerival_CoinMain;
}

// Adds five coins, which are hidden at first.
void archerival_CoinCreate(void) {
    MgActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 5; i++) {
        actor = &archerival_Actors[ACTOR_COIN + i];
        obj = omAddObj(600, 2, 2, -1, archerival_CoinInit);
        obj->work[0] = actor->no = i;
        actor->obj = obj;
    }
}

// Counts the time after the end.
void archerival_FinishWait(omObjData *obj) {
    if (archerival_HideTimer != 0) {
        archerival_HideTimer--;
        if (archerival_HideTimer == 0) {
            GMesTimerEnd();
        }
    }
    if (archerival_EndTimer != 0) {
        archerival_EndTimer--;
    }
}

// Counts the time down and shows it.
void archerival_TimeMain(omObjData *obj) {
    if (archerival_Timer != 0) {
        archerival_Timer--;
    }
    GMesTimerValueSet((archerival_Timer + 29) / 30);
    if (archerival_Phase == ARCHER_GAME_FINISH) {
        archerival_EndTimer = 60;
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        obj->func = archerival_FinishWait;
        archerival_Timer = 0;
    }
}

// Shows the clock.
void archerival_TimeStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    obj->func = archerival_TimeMain;
}

// Shows the start text and waits for the game to begin.
void archerival_StartWait(omObjData *obj) {
    switch (archerival_Phase) {
        case ARCHER_GAME_START:
            if (archerival_Timer == 0) {
                GMesCreate(GMES_MES_START_A);
                archerival_Timer++;
            }
            break;
        case ARCHER_GAME_PLAY:
            obj->func = archerival_TimeStart;
            break;
    }
}

static inline s16 IsArcherWinner(omObjData *obj) {
    s16 win = FALSE;

    if (archerival_Winner == ARCHER_WINNER_ARCHER) {
        if (gPlayers[obj->work[0]].group == 0) {
            win = TRUE;
        }
    } else {
        if (gPlayers[obj->work[0]].group != 0) {
            win = TRUE;
        }
    }
    return win;
}

// Gives the winners their coins.
void archerival_CoinGive(void) {
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        obj = GetArcherActor(i)->obj;
        if (obj != NULL) {
            if (IsArcherWinner(obj)) {
                gPlayers[obj->work[0]].coins_mg_bonus = 10;
            }
        }
    }
}

// Leaves the minigame.
void archerival_GameExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Frees the faces after the picture is dark, then leaves.
void archerival_FadeOutWait(omObjData *obj) {
    s16 i;

    if (WipeStatGet() == 0) {
        for (i = 0; i < 3; i++) {
            DataClose(archerival_FaceData[i]);
        }
        obj->func = archerival_GameExit;
    }
}

// Darkens the picture when the game is asked to stop.
void archerival_StopCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = archerival_FadeOutWait;
    }
}

// Phases of the game: opening, start, play, finish, result and exit.
void archerival_GameMain(omObjData *obj) {
    u8 character[4];
    omObjData *playerObj;
    GW_PLAYER *player;
    s16 no;
    s16 i;

    switch (archerival_Phase) {
        case ARCHER_GAME_OPENING:
            if (archerival_Timer == 0) {
                PlayMusic(0x20);
            }
            if (archerival_Timer++ > 30) {
                archerival_Phase = ARCHER_GAME_START;
                archerival_Timer = 0;
            }
            break;
        case ARCHER_GAME_START:
            if (GMesStatGet() == 0) {
                archerival_Phase = ARCHER_GAME_PLAY;
                archerival_Timer = 901;
            }
            break;
        case ARCHER_GAME_PLAY:
            if (archerival_Timer == 0 || archerival_HitNum >= 3) {
                archerival_Phase = ARCHER_GAME_FINISH;
            }
            break;
        case ARCHER_GAME_FINISH:
            if (GMesStatGet() == 0 && archerival_ArcherState >= ARCHER_TURN) {
                archerival_Winner = (archerival_HitNum == 3) ? ARCHER_WINNER_ARCHER : ARCHER_WINNER_TARGETS;
                archerival_Phase = ARCHER_GAME_RESULT;
                archerival_Timer = 0;
                if (!_CheckFlag(FLAG_COASTER)) {
                    if (archerival_Winner == ARCHER_WINNER_ARCHER) {
                        character[0] = gPlayers[archerival_Actors[ACTOR_ARCHER].obj->work[0]].character;
                        GMesCreate(GMES_MES_WINNER, character[0]);
                        archerival_Timer = 120;
                    } else {
                        no = 0;
                        for (i = ACTOR_PLAYER; i < ACTOR_DUMMY; i++) {
                            playerObj = GetArcherActor(i)->obj;
                            character[no++] = gPlayers[playerObj->work[0]].character;
                        }
                        GMesCreate(GMES_MES_WINNERS_3, character[0], character[1], character[2]);
                        archerival_Timer = 168;
                    }
                }
                archerival_CoinGive();
                playerObj = archerival_Actors[ACTOR_ARCHER].obj;
                player = &gPlayers[playerObj->work[0]];
                player->coins_mg = archerival_CoinNum;
            }
            break;
        case ARCHER_GAME_RESULT:
            if (_CheckFlag(FLAG_COASTER)) {
                if (archerival_EndTimer == 0) {
                    archerival_Phase = ARCHER_GAME_EXIT;
                }
            } else {
                archerival_Timer--;
                if (archerival_Timer == 0) {
                    archerival_Phase = ARCHER_GAME_EXIT;
                }
            }
            break;
        case ARCHER_GAME_EXIT:
            InitFadeOut(0, 20);
            obj->func = archerival_FadeOutWait;
            break;
    }
    archerival_CameraSet();
}

// Clears everything and adds the objects of the start.
void archerival_GameInit(omObjData *obj) {
    archerival_ActorClear();
    archerival_AnimClear();
    archerival_BackdropCreate();
    archerival_BackgroundCreate();
    archerival_ArrowCreate();
    archerival_ArcherCreate();
    archerival_PlayerCreate();
    archerival_DummyCreate();
    archerival_CoinCreate();
    InitFadeIn(0, 16);
    obj->func = archerival_GameMain;
    archerival_Phase = ARCHER_GAME_OPENING;
    archerival_Timer = 0;
    archerival_EndTimer = 0;
    archerival_HitNum = 0;
    archerival_CoinNum = 0;
    archerival_Winner = ARCHER_WINNER_NONE;
    archerival_CoinShown = 0;
    archerival_ArcherState = ARCHER_WALK;
    omAddObj(900, 0, 0, -1, archerival_StartWait);
}

const s16 archerival_StartText[] = { 0x8260, 0x8261, 0x8262, 0 };

// Sets up lights, cameras and the objects of the minigame.
void archerival_StageInit(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfLightColorSet(0, 64, 64, 64);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, 0.0f, 100.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 26.2f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 26.2f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, archerival_GameInit);
    omAddObj(1000, 0, 0, -1, archerival_StopCheck);
    GMesPreload(archerival_StartText, 0);
    GMesPreload(archerival_StartText, 1);
}
