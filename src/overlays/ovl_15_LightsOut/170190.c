/*
 * Lights Out, one against three: the game itself.
 * One player has a hammer, the three others wear lamps and run away in the dark. The hammer hits with a swing from the
 * side or from above. The player with the hammer wins by hitting all three within 30 seconds.
 * lightsOut_Phase: phases of the game. Objects: backdrop, floor, lamps, the hammer and its hook, the players;
 * lightsOut_LightDraw draws the darkness and the light of the lamps over the picture. The computer players have four
 * levels.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgactor.h"
#include "game/mgitem.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_15.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/coaster.h"
#include "game/sysflag.h"

#define PLAYER_PORT(obj) gPlayers[(obj)->work[0]].port
#define ACTOR_HAMMER 6
#define ACTOR_LIGHT 7
#define ACTOR_BACKDROP 9
#define ACTOR_FLOOR 20
#define ACTOR_LAMP 30
#define VEL_Y_GROUNDED 1000.0f
#define STAGE_RADIUS 460.0
#define FLAG_HITTING 6
#define NO_TARGET 5
#define LIGHT_WIDTH 320
#define LIGHT_HEIGHT 240
#define LIGHT_SIZE 0x9600
#define LIGHT_RADIUS 32
#define CLEAR_PAD(obj)                             \
    HuPadBtn[PLAYER_PORT(obj)] = 0;        \
    HuPadBtnDown[PLAYER_PORT(obj)] = 0;       \
    HuPadStkX[PLAYER_PORT(obj)] = 0;        \
    HuPadStkY[PLAYER_PORT(obj)] = 0

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

/* lightsOut_Phase: phases of the game */
enum {
    LIGHTS_GAME_INTRO, // the player with the hammer shows both swings
    LIGHTS_GAME_START, // start message
    LIGHTS_GAME_PLAY,
    LIGHTS_GAME_FINISH,
    LIGHTS_GAME_RESULT,
    LIGHTS_GAME_EXIT
};

/* work[0] of a player */
enum { ROLE_LAMP, ROLE_HAMMER };

/* work[1] of the player with the hammer */
enum { SWING_NONE, SWING_SIDE, SWING_ABOVE };

/* work[2] of a player with a lamp: the swing that hit the player */
enum { HIT_NONE, HIT_ABOVE, HIT_SIDE };

/* work[3] of a player with a lamp */
enum { KNOCK_NONE, KNOCK_START, KNOCK_SLIDE, KNOCK_END };

/* lightsOut_LightState: light of a player */
enum { LIGHT_NONE = -1, LIGHT_ON, LIGHT_OFF };

/* motions that a player shows after winning and losing */
typedef struct LightsMotion {
    /* 0x00 */ u8 win;
    /* 0x01 */ u8 lose;
} LightsMotion; // sizeof 2

/* work of a lamp */
typedef struct LampWork {
    /* 0x00 */ u8 no;
    /* 0x01 */ u8 unk01[3];
    /* 0x04 */ u8 fallen;
} LampWork;

/* time until the hammer swing starts and until it hits */
typedef struct HammerTime {
    /* 0x00 */ u8 start;
    /* 0x01 */ u8 hit;
} HammerTime; // sizeof 2

/* matrix of the N64, whole parts and fractions apart */
typedef union LightsOutMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} LightsOutMtx;

extern s16 lightsOut_Timer;

extern const s16 lightsOut_StartText[];
extern HuSprRes *lightsOut_FloorPicture;
extern s32 lightsOut_IsDark;
extern u16 lightsOut_Darkness;
extern s32 lightsOut_LightTexNo;
extern u8 *lightsOut_LightTex[];
extern u8 lightsOut_LightTimes[]; // how long the lights stay as they are, step by step; 255 is the end
extern HammerTime lightsOut_HammerTimes[]; // start and hit of both swings, for each character
extern s16 lightsOut_StartPos[][4];
extern s32 lightsOut_VoiceFiles[];
extern u16 lightsOut_WinMotions[];
extern u8 lightsOut_IsHammerHeld;
extern s32 lightsOut_IsHunterWinner;
extern u8 lightsOut_PixelMask[];
extern s32 lightsOut_LastLampX[][4]; // place of the lamps on the screen in the last three pictures
extern s32 lightsOut_LastLampY[][4];
extern s16 lightsOut_HitNum; // players that were hit
extern s16 lightsOut_ComTurn;
extern s16 lightsOut_LightTimer;
extern s16 lightsOut_LightStep;
extern s16 lightsOut_IsLightStarted;
extern s16 lightsOut_IsLampHeld[];
extern s16 lightsOut_IsHammerDown;
extern s16 lightsOut_ComAimTimer;
extern s16 lightsOut_KnockTimer[]; // frames since the hammer has hit a player
extern s16 lightsOut_ReturnTimer[]; // frames until a player who fell off is back on the floor
extern s16 lightsOut_AirTimer[]; // frames that a player has been in the air
extern u8 lightsOut_IsHammerHit;
extern u8 lightsOut_IsRunnerThrough[]; // a player that was knocked away, others can walk through it
extern LightsMotion lightsOut_EndMotions[];
extern f32 lightsOut_LampY[];
extern f32 lightsOut_LampX[];
extern s16 lightsOut_LightState[];
extern s32 lightsOut_LightSprite;
extern u16 lightsOut_Phase;
extern u8 lightsOut_HunterNo;
extern s32 lightsOut_FloorSprite;

void lightsOut_StageInit(void);
f32 lightsOut_Atan(f32 x, f32 z);
s32 lightsOut_HunterHitCheck(void);
void lightsOut_GameExit(omObjData *);
void lightsOut_FadeOutWait(omObjData *obj);
void lightsOut_FloorInit(omObjData *obj);
void lightsOut_HammerInit(omObjData *obj);
void lightsOut_LightInit(omObjData *obj);
void lightsOut_BackdropInit(omObjData *obj);
void lightsOut_PlayMain(omObjData *obj);

void lightsOut_GameInit(omObjData *obj);
void lightsOut_StopCheck(omObjData *obj);
void lightsOut_ComPressA(omObjData *);
void lightsOut_ComPressB(omObjData *);
/* Empty in the game: the computer players call it where others would jump. */
void lightsOut_ComJump(omObjData *);
void lightsOut_ComStickSet(omObjData *);
void lightsOut_CameraInit(omObjData *);
void lightsOut_HammerCreate(void);
void lightsOut_TimeStart(omObjData *);
void lightsOut_ScreenPosGet(s16, f32, f32, f32, f32 *);
void lightsOut_LightMain(omObjData *);
void lightsOut_LightCreate(void);
int abs(int);
void lightsOut_OvlEntry(void);
void lightsOut_FloorDraw(Gfx **gfxp, s32, s32);
void lightsOut_FloorWait(omObjData *);
void lightsOut_BackdropMain(omObjData *obj);
s32 lightsOut_HammerReachCheck(f32 x, f32 y, f32 z, f32 radius);
void lightsOut_LightDraw(Gfx **gfxp, s32, s32);
/* arctangent in radians, as a continued fraction */
f32 lightsOut_AtanRad(f32 x);
void lightsOut_HunterLose(omObjData *obj);
void lightsOut_HunterWin(omObjData *obj);
void lightsOut_HunterMain(omObjData *obj);
s32 lightsOut_HunterSwingDown(omObjData *obj);
s32 lightsOut_HunterSwingSide(omObjData *obj);
s32 lightsOut_HammerHookReset(omObjData *obj);
void lightsOut_HunterInit(omObjData *obj);
void lightsOut_RunnerWin(omObjData *obj);
void lightsOut_RunnerMain(omObjData *obj);
void lightsOut_RunnerInit(omObjData *obj);
void lightsOut_HammerMain(omObjData *obj);
void lightsOut_LampMain(omObjData *obj);
void lightsOut_LampInit(omObjData *obj);
void lightsOut_EndWait(omObjData *obj);
void lightsOut_WinnerShow(omObjData *obj);
void lightsOut_StartWait(omObjData *obj);
void lightsOut_GameMain(omObjData *obj);

// Starts the minigame.
void lightsOut_OvlEntry(void) {
    lightsOut_StageInit();
}

// Draws the picture of the floor.
void lightsOut_FloorDraw(Gfx **gfxp, s32 camera, s32 layer) {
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
    gDPLoadTLUT_pal16(gfx++, 0, lightsOut_FloorPicture->palette);
    for (i = 0; i < 112; i += 8) {
        gDPLoadTextureTile_4b(gfx++, lightsOut_FloorPicture->firstPixels, G_IM_FMT_CI, 288, 0, 0, i, 287, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 288 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 17 << 2, (i + 120) << 2, 305 << 2, (i + 128) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// The floor does not change.
void lightsOut_FloorWait(omObjData *obj) {
}

// Loads the picture of the floor.
void lightsOut_FloorInit(omObjData *obj) {
    s32 model;

    lightsOut_Anims[7] = espFileLoad(0x250003);
    lightsOut_FloorPicture = SprAnimGet(lightsOut_Anims[7]);
    obj->func = lightsOut_FloorWait;
    model = Hu3DHookFuncCreate(0, lightsOut_FloorDraw, 2);
    Hu3DModelCameraSet(model, 1);
    lightsOut_FloorSprite = model;
}

// Adds the picture of the floor.
void lightsOut_FloorCreate(void) {
    lightsOut_Actors[ACTOR_FLOOR].obj = omAddObj(400, 0, 0, -1, lightsOut_FloorInit);
}

// Sets the start positions of both cameras.
void lightsOut_CameraInit(omObjData *obj) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 2120.0f;
        CRotM[i].x = 333.55f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 57.5f;
        CenterM[i].z = -105.0f;
    }
}

// Keeps the backdrop in the middle of the screen.
void lightsOut_BackdropMain(omObjData *obj) {
    SprPosSet(lightsOut_Actors[ACTOR_BACKDROP].sprite, 0, 160, 120);
}

// Loads the picture of the arena, which is also the floor of the game.
void lightsOut_BackdropInit(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[ACTOR_BACKDROP];
    MgObjWork *work;

    lightsOut_Anims[0] = espFileLoad(0x250002);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, lightsOut_Anims[0], 0);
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
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, MgAccelDiv);
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    obj->func = lightsOut_BackdropMain;
}

// Adds the backdrop.
void lightsOut_BackdropCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    lightsOut_Actors[ACTOR_BACKDROP].obj = omAddObj(10, 2, 0, -1, lightsOut_BackdropInit);
}

// A matrix times a position.
void lightsOut_MtxMulPos(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

/* whether the hammer reaches a player that is at this position */
s32 lightsOut_HammerReachCheck(f32 x, f32 y, f32 z, f32 radius) {
    MgLightActor *hammer = &lightsOut_Actors[ACTOR_HAMMER];
    Vec pos;
    f32 limit;
    f32 dist;

    lightsOut_MtxMulPos(hammer->mtx, x, y, z, &pos.x);
    hammer->x = pos.x;
    hammer->y = pos.y;
    hammer->z = pos.z;
    limit = radius * radius + 3600.0f;
    dist = pos.x * pos.x + pos.z * pos.z;
    if (limit < dist) {
        return FALSE;
    }
    if (radius + 30.0f < abs(pos.y)) {
        return FALSE;
    }
    limit = abs(pos.y) - 30;
    if (limit <= 0.0f) {
        return TRUE;
    }
    limit = kmc_sqrtf(limit * limit + radius * radius);
    limit = limit * limit + 3600.0f;
    if (limit < dist) {
        return FALSE;
    }
    return TRUE;
}

/* finds the players that are hit by the hammer */
void lightsOut_HammerHitCheck(void) {
    MgLightActor *hunter;
    MgLightActor *actor;
    omObjData *obj;
    MgPlayerData *data;
    Vec pos;
    Vec rot;
    s32 i;

    if (lightsOut_Actors[ACTOR_HAMMER].work[4] == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        hunter = &lightsOut_Actors[i];
        if (hunter->work[0] == ROLE_HAMMER) {
            break;
        }
    }
    if (i >= 4) {
        return;
    }
    for (i = 0; i < 4; i++) {
        actor = &lightsOut_Actors[i];
        if (actor->obj == NULL || actor->work[0] != ROLE_LAMP) {
            continue;
        }
        obj = actor->obj;
        data = obj->data;
        if (obj->work[2] != HIT_NONE) {
            continue;
        }
        if (lightsOut_HammerReachCheck(obj->trans.x, obj->trans.y + hunter->reachY, obj->trans.z, hunter->reachY) == 0) {
            continue;
        }
        if (hunter->work[1] == SWING_ABOVE && data->velY == VEL_Y_GROUNDED) {
            obj->work[2] = HIT_ABOVE;
            pos.x = obj->trans.x;
            pos.y = obj->trans.y + hunter->reachY;
            pos.z = obj->trans.z;
            rot.x = -90.0f;
            rot.y = rot.z = 0.0f;
            HuAudFXPlay(0x1CC);
            lightsOut_IsHammerHit = 1;
        } else if (hunter->work[1] == SWING_SIDE && data->velY == VEL_Y_GROUNDED) {
            obj->work[2] = HIT_SIDE;
            pos.x = obj->trans.x;
            pos.y = obj->trans.y + hunter->reachY;
            pos.z = obj->trans.z;
            rot.x = rot.z = 0.0f;
            rot.y = obj->rot.y;
            HuAudFXPlay(0x1CC);
            lightsOut_IsHammerHit = 1;
        } else {
            break;
        }
        MgPlayerEffectPlay(obj, 5, pos.x, pos.y, pos.z, rot.x, rot.y);
    }
}

// Draws the texture with the darkness and the light of the lamps over the screen.
void lightsOut_LightDraw(Gfx **gfxp, s32 camera, s32 layer) {
    Gfx *gfx;
    s32 i;
    s16 alpha;

    if (lightsOut_IsDark != 0) {
        alpha = (lightsOut_Darkness < 256) ? lightsOut_Darkness : 255;
        gfx = *gfxp;
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
        gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, alpha);
        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        for (i = 0; i < 240; i += 10) {
            gDPLoadTextureTile_4b(gfx++, lightsOut_LightTex[lightsOut_LightTexNo], G_IM_FMT_I, 320, 240, 0, i, 319, i + 9, 0,
                                  G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                                  G_TX_NOLOD, G_TX_NOLOD);
            gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 10 << 2);
            gSPTextureRectangle(gfx++, 0, i << 2, 320 << 2, (i + 10) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        *gfxp = gfx;
    }
}

// A computer player presses A.
void lightsOut_ComPressA(omObjData *obj) {
    MgPlayerData *data = obj->data;

    HuPadBtnDown[data->padNo] |= A_BUTTON;
}

// A computer player presses B.
void lightsOut_ComPressB(omObjData *obj) {
    MgPlayerData *data = obj->data;

    HuPadBtnDown[data->padNo] |= B_BUTTON;
}

/* Empty in the game: the computer players call it where others would jump. */
void lightsOut_ComJump(omObjData *obj) {
}

/* arctangent in radians, as a continued fraction */
f32 lightsOut_AtanRad(f32 x) {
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

/* a computer player pushes the stick towards its direction */
void lightsOut_ComStickSet(omObjData *obj) {
    MgPlayerData *data = obj->data;
    f32 dir = data->angle;
    f32 speed;

    if (lightsOut_Phase != LIGHTS_GAME_FINISH) {
        switch (gPlayers[data->playerNo].cpu_difficulty) {
        case 0:
            speed = (rand8() & 3) * 5 + 50;
            break;
        case 1:
            speed = (rand8() % 5) * 5 + 45;
            break;
        default:
            speed = (rand8() % 6) * 5 + 40;
            break;
        }
    } else {
        speed = 70.0f;
    }
    HuPadStkX[data->padNo] = speed * sindf(dir);
    HuPadStkY[data->padNo] = -speed * cosdf(dir);
}

/* distance (x) and direction (z) from one position to another */
void lightsOut_PolarGet(Vec *from, Vec *to, Vec *out) {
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
    len = kmc_sqrtf(d.x * d.x + d.z * d.z);
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = lightsOut_AtanRad(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = lightsOut_AtanRad(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = kmc_sqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

/* reads the path of the hammer during a motion */
void lightsOut_HammerPathRead(omObjData *obj, s16 motion, char *name) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];
    HmfBakedMotion *path;
    HuMtx4F *src;
    HuMtx4F *dst;
    s32 i;
    s32 j;

    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    path = Hu3DMotionObjBake(obj->model[0], 2, name);
    for (i = 0; i < 2; i++) {
        if (actor->pathNum[i] == 0) {
            break;
        }
    }
    if (i < 2) {
        actor->pathNum[i] = path->length;
        actor->path[i] = dst = HuMemAllocTag(actor->pathNum[i] * sizeof(HuMtx4F), OM_OBJ_TAG);
        src = path->mtx;
        for (j = 0; j < actor->pathNum[i]; j++) {
            Hu3DMtxCopy(*dst++, *src++);
        }
    }
    Hu3DMotionBakeKill(path);
}

// Direction of a vector in degrees, from 0 to 360.
f32 lightsOut_Atan(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

/* the computer player with the hammer chooses a target, difficulty 3 */
/* This and the three functions below choose and aim inside the loop, so they do it four times per frame. */
void lightsOut_HunterComAimLevel3(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    f32 nearest = 1000.0f;
    s16 anyNo;
    s16 humanNo;
    s16 closeNo;
    s16 i;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    anyNo = NO_TARGET;
    humanNo = NO_TARGET;
    closeNo = NO_TARGET;
    for (i = 0; i < 4; i++) {
        otherActor = &lightsOut_Actors[i];
        if (otherActor->obj != NULL && otherActor->work[0] == ROLE_LAMP) {
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < nearest && other->work[2] == HIT_NONE) {
                nearest = polar.x;
                if (nearest < 160.0f) {
                    closeNo = i;
                }
                if (otherActor->work[6] == 0) {
                    humanNo = i;
                }
                anyNo = i;
            }
        }
        if (humanNo != NO_TARGET) {
            anyNo = humanNo;
        }
        if (closeNo != NO_TARGET) {
            anyNo = closeNo;
        }
        if (lightsOut_ComAimTimer >= 150) {
            lightsOut_ComAimTimer = 0;
            if ((rand8() % 5) < 5) {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressB(obj);
                }
            } else {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressA(obj);
                }
            }
            if (!(data->stateFlags & FLAG_HITTING)) {
                actor->workS[3] = 20;
            }
        } else if (anyNo != NO_TARGET) {
            otherActor = &lightsOut_Actors[anyNo];
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            data->angle = ST_WRAP360(polar.z);
            if (polar.x < 160.0f) {
                if ((rand8() % 6) < 5) {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressB(obj);
                    }
                } else {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressA(obj);
                    }
                }
                if (!(data->stateFlags & FLAG_HITTING)) {
                    actor->workS[3] = 20;
                }
                lightsOut_ComAimTimer = 0;
            }
        }
        lightsOut_ComAimTimer++;
    }
}

/* the computer player with the hammer chooses a target, difficulty 2 */
void lightsOut_HunterComAimLevel2(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    f32 nearest = 1000.0f;
    s16 anyNo;
    s16 humanNo;
    s16 closeNo;
    s16 i;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    anyNo = NO_TARGET;
    humanNo = NO_TARGET;
    closeNo = NO_TARGET;
    for (i = 0; i < 4; i++) {
        otherActor = &lightsOut_Actors[i];
        if (otherActor->obj != NULL && otherActor->work[0] == ROLE_LAMP) {
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < nearest && other->work[2] == HIT_NONE) {
                nearest = polar.x;
                if (nearest < 160.0f) {
                    closeNo = i;
                }
                if (otherActor->work[6] == 0) {
                    humanNo = i;
                }
                anyNo = i;
            }
        }
        if (humanNo != NO_TARGET) {
            anyNo = humanNo;
        }
        if (closeNo != NO_TARGET) {
            anyNo = closeNo;
        }
        if (lightsOut_ComAimTimer >= 150) {
            lightsOut_ComAimTimer = 0;
            if ((rand8() % 5) < 5) {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressB(obj);
                }
            } else {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressA(obj);
                }
            }
            if (!(data->stateFlags & FLAG_HITTING)) {
                actor->workS[3] = 30;
            }
        } else if (anyNo != NO_TARGET) {
            otherActor = &lightsOut_Actors[anyNo];
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            data->angle = ST_WRAP360(polar.z);
            if (polar.x < 160.0f) {
                if ((rand8() % 6) < 5) {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressB(obj);
                    }
                } else {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressA(obj);
                    }
                }
                if (!(data->stateFlags & FLAG_HITTING)) {
                    actor->workS[3] = 30;
                }
                lightsOut_ComAimTimer = 0;
            }
        }
        lightsOut_ComAimTimer++;
    }
}

/* the computer player with the hammer chooses a target, difficulty 1 */
void lightsOut_HunterComAimLevel1(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    f32 nearest = 1000.0f;
    s16 anyNo;
    s16 humanNo;
    s16 closeNo;
    s16 i;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    anyNo = NO_TARGET;
    humanNo = NO_TARGET;
    closeNo = NO_TARGET;
    for (i = 0; i < 4; i++) {
        otherActor = &lightsOut_Actors[i];
        if (otherActor->obj != NULL && otherActor->work[0] == ROLE_LAMP) {
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < nearest && other->work[2] == HIT_NONE) {
                nearest = polar.x;
                if (nearest < 140.0f) {
                    closeNo = i;
                }
                if (otherActor->work[6] == 0) {
                    humanNo = i;
                }
                anyNo = i;
            }
        }
        if (humanNo != NO_TARGET) {
            anyNo = humanNo;
        }
        if (closeNo != NO_TARGET) {
            anyNo = closeNo;
        }
        if (lightsOut_ComAimTimer >= 120) {
            lightsOut_ComAimTimer = 0;
            if ((rand8() % 6) < 3) {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressB(obj);
                }
            } else {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressA(obj);
                }
            }
            if (!(data->stateFlags & FLAG_HITTING)) {
                actor->workS[3] = 45;
            }
        } else if (anyNo != NO_TARGET) {
            otherActor = &lightsOut_Actors[anyNo];
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            data->angle = ST_WRAP360(polar.z);
            if (polar.x < 140.0f) {
                if ((rand8() % 5) < 3) {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressB(obj);
                    }
                } else {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressA(obj);
                    }
                }
                if (!(data->stateFlags & FLAG_HITTING)) {
                    actor->workS[3] = 45;
                }
                lightsOut_ComAimTimer = 0;
            }
        }
        lightsOut_ComAimTimer++;
    }
}

/* the computer player with the hammer chooses a target, difficulty 0 */
void lightsOut_HunterComAimLevel0(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    f32 nearest = 1000.0f;
    s16 anyNo;
    s16 humanNo;
    s16 closeNo;
    s16 i;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    anyNo = NO_TARGET;
    humanNo = NO_TARGET;
    closeNo = NO_TARGET;
    for (i = 0; i < 4; i++) {
        otherActor = &lightsOut_Actors[i];
        if (otherActor->obj != NULL && otherActor->work[0] == ROLE_LAMP) {
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < nearest && other->work[2] == HIT_NONE) {
                nearest = polar.x;
                if (nearest < 140.0f) {
                    closeNo = i;
                }
                if (otherActor->work[6] == 0) {
                    humanNo = i;
                }
                anyNo = i;
            }
        }
        if (humanNo != NO_TARGET) {
            anyNo = humanNo;
        }
        if (closeNo != NO_TARGET) {
            anyNo = closeNo;
        }
        if (lightsOut_ComAimTimer >= 105) {
            lightsOut_ComAimTimer = 0;
            if ((rand8() % 5) < 2) {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressB(obj);
                }
            } else {
                if (!(data->stateFlags & FLAG_HITTING)) {
                    lightsOut_ComPressA(obj);
                }
            }
            if (!(data->stateFlags & FLAG_HITTING)) {
                actor->workS[3] = 53;
            }
        } else if (anyNo != NO_TARGET) {
            otherActor = &lightsOut_Actors[anyNo];
            other = otherActor->obj;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            data->angle = ST_WRAP360(polar.z);
            if (polar.x < 120.0f) {
                if ((rand8() % 5) < 2) {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressB(obj);
                    }
                } else {
                    if (!(data->stateFlags & FLAG_HITTING)) {
                        lightsOut_ComPressA(obj);
                    }
                }
                if (!(data->stateFlags & FLAG_HITTING)) {
                    actor->workS[3] = 53;
                }
                lightsOut_ComAimTimer = 0;
            }
        }
        lightsOut_ComAimTimer++;
    }
}

/* the computer player with the hammer */
void lightsOut_HunterComMain(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;

    CLEAR_PAD(obj);
    if (actor->workS[3] <= 0) {
        switch (gPlayers[data->playerNo].cpu_difficulty) {
        case 0:
            lightsOut_HunterComAimLevel0(actor);
            break;
        case 1:
            lightsOut_HunterComAimLevel1(actor);
            break;
        case 2:
            lightsOut_HunterComAimLevel2(actor);
            break;
        default:
            lightsOut_HunterComAimLevel3(actor);
            break;
        }
        lightsOut_ComStickSet(actor->obj);
    }
    actor->workS[3]--;
}

/* the player with the hammer lost */
void lightsOut_HunterLose(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];
    MgPlayerData *data = obj->data;
    f32 dir;

    if (lightsOut_Phase == LIGHTS_GAME_RESULT && actor->workF[0] == 0.0f) {
        MgPlayerMotionSet(obj, 14);
        actor->workF[0] = 1.0f;
    }
    CLEAR_PAD(obj);
    data->speed = 0.0f;
    data->angle = 0.0f;
    MgPlayerMain(obj);
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        dir = lightsOut_Atan(obj->trans.x, obj->trans.z);
        obj->trans.x = sindf(dir) * STAGE_RADIUS;
        obj->trans.z = cosdf(dir) * STAGE_RADIUS;
    }
}

/* the player with the hammer won */
void lightsOut_HunterWin(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];
    MgPlayerData *data = obj->data;
    f32 dir;

    if (lightsOut_Phase == LIGHTS_GAME_RESULT && actor->workF[0] == 0.0f) {
        MgPlayerMotionSet(obj, 13);
        CharVoicePlay(lightsOut_VoiceFiles[gPlayers[obj->work[0]].character] | lightsOut_WinMotions[lightsOut_EndMotions[obj->work[0]].win]);
        actor->workF[0] = 1.0f;
    }
    CLEAR_PAD(obj);
    data->speed = 0.0f;
    data->angle = 0.0f;
    MgPlayerMain(obj);
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        dir = lightsOut_Atan(obj->trans.x, obj->trans.z);
        obj->trans.x = sindf(dir) * STAGE_RADIUS;
        obj->trans.z = cosdf(dir) * STAGE_RADIUS;
    }
}

/* the player with the hammer shows both swings before the start */
void lightsOut_HunterIntro(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];

    if (actor->workS[3] == 0 && obj->work[1] == 0) {
        lightsOut_ComPressA(obj);
        actor->workS[3] = 1;
    } else if (actor->workS[3] == 1 && obj->work[1] == 0) {
        lightsOut_ComPressA(obj);
        actor->workS[3] = 2;
        PlayMusic(30);
    } else if (actor->workS[3] == 2 && obj->work[1] == 0) {
        lightsOut_ComPressB(obj);
        actor->workS[3] = 3;
    } else if (actor->workS[3] == 3 && obj->work[1] == 0) {
        lightsOut_Phase = LIGHTS_GAME_START;
        actor->workS[3] = 0;
    }
}

// The player with the hammer: phases, swings and moving.
void lightsOut_HunterMain(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *hammer = lightsOut_Actors[ACTOR_HAMMER].obj;
    f32 dir;
    s16 num;
    s16 i;

    if (lightsOut_IsHammerHeld == 0) {
        MgPlayerGrab(obj, hammer);
        lightsOut_IsHammerHeld = 1;
    }
    switch (lightsOut_Phase) {
    case LIGHTS_GAME_INTRO:
        CLEAR_PAD(obj);
        data->speed = 0.0f;
        lightsOut_HunterIntro(obj);
        break;
    case LIGHTS_GAME_START:
    case LIGHTS_GAME_EXIT:
        CLEAR_PAD(obj);
        data->speed = 0.0f;
        break;
    case LIGHTS_GAME_PLAY:
        if (obj->work[3] == 0) {
            data->angle = obj->rot.y;
            obj->rot.y = 0.0f;
            obj->work[3] = 1;
        }
        if (actor->work[6] == 1) {
            lightsOut_HunterComMain(actor);
        }
        break;
    case LIGHTS_GAME_FINISH:
        Hu3DMotionOverlayClear(obj->model[0]);
        Hu3DModelAttrChange(hammer->model[0], HU3D_ATTR_HOOK, 0);
        MgPlayerMotionSet(obj, 0);
        data->stateFlags &= ~0x150;
        obj->work[1] = 0;
        actor->workF[0] = 0.0f;
        CLEAR_PAD(obj);
        data->speed = 0.0f;
        data->angle = 0.0f;
        num = 0;
        for (i = 0; i < 4; i++) {
            otherActor = &lightsOut_Actors[i];
            if (otherActor->obj->work[2] != HIT_NONE && otherActor->work[0] == ROLE_LAMP) {
                num++;
            }
        }
        if (_CheckFlag(FLAG_COASTER) == 0) {
            if (num >= 3) {
                obj->func = lightsOut_HunterWin;
            } else {
                obj->func = lightsOut_HunterLose;
            }
        }
        break;
    }
    actor->work[2]++;
    if (!(MgPlayerStateGet(obj) & 0xC0000)) {
        actor->work[1] = SWING_NONE;
        actor->work[2] = 0;
        obj->work[1] = 0;
    }
    if (obj->work[1] != 0 && actor->work[1] == SWING_ABOVE && lightsOut_IsHammerDown == 1) {
        if (lightsOut_IsHammerHit == 0) {
            HuAudFXPlay(0x1CB);
        }
        MgPlayerEffectPlay(obj, 5, sindf(data->angle) * 70.0f + obj->trans.x, 0.0f, cosdf(data->angle) * 70.0f + obj->trans.z, 0.0f, 0.0f);
    }
    if (HuPadStkX[PLAYER_PORT(obj)] >= 50) {
        HuPadStkX[PLAYER_PORT(obj)] = 50;
    }
    if (HuPadStkY[PLAYER_PORT(obj)] >= 50) {
        HuPadStkY[PLAYER_PORT(obj)] = 50;
    }
    if (HuPadStkX[PLAYER_PORT(obj)] <= -50) {
        HuPadStkX[PLAYER_PORT(obj)] = -50;
    }
    if (HuPadStkY[PLAYER_PORT(obj)] <= -50) {
        HuPadStkY[PLAYER_PORT(obj)] = -50;
    }
    MgPlayerMain(obj);
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        dir = lightsOut_Atan(obj->trans.x, obj->trans.z);
        obj->trans.x = sindf(dir) * STAGE_RADIUS;
        obj->trans.z = cosdf(dir) * STAGE_RADIUS;
    }
}

// Returns always the same: nothing can hit the player with the hammer.
s32 lightsOut_HunterHitCheck(void) {
    return 1;
}

/* starts a swing from above */
s32 lightsOut_HunterSwingDown(omObjData *obj) {
    MgPlayerData *data = obj->data;
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];

    actor->work[1] = SWING_ABOVE;
    actor->work[2] = 0;
    obj->work[1] = 1;
    data->speed = MgSpeedStop;
    HuAudFXPlayPlayerChecked(0x1CD, obj->work[0]);
    lightsOut_IsHammerHit = 0;
    return 0;
}

/* starts a swing from the side */
s32 lightsOut_HunterSwingSide(omObjData *obj) {
    MgPlayerData *data = obj->data;
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];

    actor->work[1] = SWING_SIDE;
    actor->work[2] = 0;
    obj->work[1] = 1;
    data->speed = MgSpeedStop;
    HuAudFXPlayPlayerChecked(0x1CD, obj->work[0]);
    lightsOut_IsHammerHit = 0;
    return 0;
}

// Gives the hands of the player with the hammer free.
s32 lightsOut_HammerHookReset(omObjData *obj) {
    Hu3DMotionOverlayClear(obj->model[0]);
    return 1;
}

/* the player with the hammer */
void lightsOut_HunterInit(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];
    MgPlayerData *data;
    u16 character = gPlayers[obj->work[0]].character;
    s32 dir;
    s32 file;
    u8 start;

    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        actor->work[6] = 1;
    } else {
        actor->work[6] = 0;
    }
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    MgPhysicsInit();
    MgPlayerCreate(obj, dir, file, obj->work[0], 0x699, 0x689);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    data = obj->data;
    data->hitFunc = NULL;
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_AA_MASK, HU3D_ATTR_AA_FULL);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_ZBUF_MASK, 0);
    obj->model[3] = ModelRead3(7, 0x2BD);
    obj->model[4] = ModelRead3(8, 0x2BD);
    obj->model[6] = ModelRead3(9, 0x2BD);
    obj->model[5] = ModelRead3(10, 0x2BD);
    obj->model[7] = ModelRead3(12, 0x2BD);
    obj->model[8] = ModelRead3(11, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 0, 0);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x2C, 0, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, 32, dir | 0x31, 0, 0);
    if ((rand8() & 3) < 3) {
        MgPlayerMotionRegister(obj, 13, dir | 0x4E, 1, 140);
        lightsOut_EndMotions[obj->work[0]].win = 0;
    } else {
        MgPlayerMotionRegister(obj, 13, dir | 0x4F, 1, 140);
        lightsOut_EndMotions[obj->work[0]].win = 1;
    }
    if ((rand8() & 3) < 3) {
        MgPlayerMotionRegister(obj, 14, dir | 0x55, 1, 140);
        lightsOut_EndMotions[obj->work[0]].lose = 2;
    } else {
        MgPlayerMotionRegister(obj, 14, dir | 0x56, 1, 140);
        lightsOut_EndMotions[obj->work[0]].lose = 3;
    }
    MgPlayerMotionRegister(obj, 35, dir | 0x1A, 0, 0);
    MgPlayerMotionRegister(obj, 36, dir | 0x1B, 0, 0);
    MgPlayerMotionRegister(obj, 22, dir | 0x19, 1, 0);
    start = rand8() & 3;
    lightsOut_IsStartUsed[start] = 1;
    obj->trans.x = lightsOut_StartPos[start][0];
    obj->trans.y = lightsOut_StartPos[start][1];
    obj->trans.z = lightsOut_StartPos[start][2];
    obj->rot.y = lightsOut_StartPos[start][3];
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    lightsOut_HammerPathRead(obj, 36, "item_hook");
    lightsOut_HammerPathRead(obj, 35, "item_hook");
    MgPlayerMotionSet(obj, 0);
    mgPlayStat = 1;
    obj->work[1] = 0;
    actor->work[0] = ROLE_HAMMER;
    actor->work[1] = SWING_NONE;
    actor->work[2] = 0;
    actor->reachY = 60.0f;
    lightsOut_ComAimTimer = 0;
    CLEAR_PAD(obj);
    data->speed = 0.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelCameraSet(obj->model[6], 1);
    Hu3DModelCameraSet(obj->model[5], 2);
    Hu3DModelCameraSet(obj->model[7], 1);
    Hu3DModelCameraSet(obj->model[8], 1);
    obj->func = lightsOut_HunterMain;
    MgPlayerMotionParamSet(data, MG_CB_RELEASE, lightsOut_HunterHitCheck);
    MgPlayerMotionParamSet(data, MG_CB_BUTTON_A, lightsOut_HunterSwingDown);
    MgPlayerMotionParamSet(data, MG_CB_BUTTON_B, lightsOut_HunterSwingSide);
    MgPlayerMotionParamSet(data, MG_CB_SWING_DOWN, lightsOut_HammerHookReset);
    MgPlayerMotionParamSet(data, MG_CB_SWING_ROUND, lightsOut_HammerHookReset);
}

static inline s32 GetLightsPlayerNo(s16 no) {
    u8 playerNo;

    switch (no) {
    case 1:
        playerNo = 1;
        break;
    case 2:
        playerNo = 2;
        break;
    case 3:
        playerNo = 3;
        break;
    default:
    case 0:
        playerNo = 0;
        break;
    }
    return playerNo;
}

// Adds the player who plays alone, with the hammer.
void lightsOut_HunterCreate(void) {
    MgLightActor *actor;
    omObjData *obj;
    s16 i;
    s32 no;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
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
    actor = &lightsOut_Actors[i];
    obj = omAddObj(100, 9, 60, -1, lightsOut_HunterInit);
    actor->no = no;
    lightsOut_HunterNo = obj->work[0] = no;
    actor->obj = obj;
    MgPlayerObjs[MgPlayerNum] = obj;
    MgPlayerNum++;
}

/* a computer player runs away from the hammer, difficulty 3 */
void lightsOut_RunnerComLevel3(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *hunter;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;
    u8 chance;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    hunter = lightsOut_Actors[lightsOut_HunterNo].obj;
    if (hunter == NULL) {
        return;
    }
    to.x = hunter->trans.x;
    to.y = 0.0f;
    to.z = hunter->trans.z;
    lightsOut_PolarGet(&from, &to, &polar);
    if (polar.x < 200.0f) {
        if (data->velY == VEL_Y_GROUNDED) {
            data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 24 - 12));
            lightsOut_ComTurn = (rand8() & 1) * 16 - 8;
            actor->work[4] = 60;
            chance = rand8() % 10;
            if (chance == 1 || chance == 2 || chance == 3) {
                lightsOut_ComJump(obj);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            otherActor = &lightsOut_Actors[i];
            if (otherActor->obj == NULL || otherActor->work[0] != ROLE_LAMP) {
                continue;
            }
            other = otherActor->obj;
            if (obj->work[0] == other->work[0]) {
                continue;
            }
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < 100.0f) {
                data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 24 - 12));
                lightsOut_ComTurn = (rand8() & 1) * 16 - 8;
                actor->work[4] = 60;
                if ((rand8() % 5) < 2) {
                    lightsOut_ComJump(obj);
                }
                break;
            }
        }
    }
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 0.0f;
        lightsOut_PolarGet(&from, &to, &polar);
        data->angle = ST_WRAP360(polar.z - ((rand8() & 1) * 120 - 60));
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    } else if (actor->work[4] == 0) {
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    }
    if (lightsOut_ComTurn > 360) {
        lightsOut_ComTurn -= 360;
    } else if (lightsOut_ComTurn < 0) {
        lightsOut_ComTurn += 360;
    }
    if (actor->work[4] > 25 && data->velY != VEL_Y_GROUNDED) {
        lightsOut_ComJump(obj);
    }
    if (actor->work[4] > 100) {
        actor->work[4] = 0;
    } else {
        actor->work[4]--;
        if (actor->work[4] >= 16 && actor->work[4] <= 60) {
            data->angle = ST_WRAP360(data->angle + lightsOut_ComTurn);
        }
    }
}

/* a computer player runs away from the hammer, difficulty 2 */
void lightsOut_RunnerComLevel2(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *hunter;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;
    u8 chance;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    hunter = lightsOut_Actors[lightsOut_HunterNo].obj;
    if (hunter == NULL) {
        return;
    }
    to.x = hunter->trans.x;
    to.y = 0.0f;
    to.z = hunter->trans.z;
    lightsOut_PolarGet(&from, &to, &polar);
    if (polar.x < 180.0f) {
        if (data->velY == VEL_Y_GROUNDED) {
            data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 24 - 12));
            lightsOut_ComTurn = (rand8() & 1) * 16 - 8;
            actor->work[4] = 60;
            chance = rand8() % 10;
            if (chance == 1 || chance == 2 || chance == 3) {
                lightsOut_ComJump(obj);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            otherActor = &lightsOut_Actors[i];
            if (otherActor->obj == NULL || otherActor->work[0] != ROLE_LAMP) {
                continue;
            }
            other = otherActor->obj;
            if (obj->work[0] == other->work[0]) {
                continue;
            }
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < 100.0f) {
                data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 24 - 12));
                lightsOut_ComTurn = (rand8() & 1) * 16 - 8;
                actor->work[4] = 60;
                if ((rand8() % 5) < 2) {
                    lightsOut_ComJump(obj);
                }
                break;
            }
        }
    }
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 0.0f;
        lightsOut_PolarGet(&from, &to, &polar);
        data->angle = ST_WRAP360(polar.z - ((rand8() & 1) * 120 - 60));
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    } else if (actor->work[4] == 0) {
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    }
    if (lightsOut_ComTurn > 360) {
        lightsOut_ComTurn -= 360;
    } else if (lightsOut_ComTurn < 0) {
        lightsOut_ComTurn += 360;
    }
    if (actor->work[4] > 25 && data->velY != VEL_Y_GROUNDED) {
        lightsOut_ComJump(obj);
    }
    if (actor->work[4] > 100) {
        actor->work[4] = 0;
    } else {
        actor->work[4]--;
        if (actor->work[4] >= 16 && actor->work[4] <= 60) {
            data->angle = ST_WRAP360(data->angle + lightsOut_ComTurn);
        }
    }
}

/* a computer player runs away from the hammer, difficulty 1 */
void lightsOut_RunnerComLevel1(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *hunter;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    hunter = lightsOut_Actors[lightsOut_HunterNo].obj;
    if (hunter == NULL) {
        return;
    }
    to.x = hunter->trans.x;
    to.y = 0.0f;
    to.z = hunter->trans.z;
    lightsOut_PolarGet(&from, &to, &polar);
    if (polar.x < 160.0f) {
        if (data->velY == VEL_Y_GROUNDED) {
            data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 30 - 15));
            lightsOut_ComTurn = (rand8() & 1) * 12 - 6;
            actor->work[4] = 60;
            if ((u8)(rand8() % 10 - 2) < 2) {
                lightsOut_ComJump(obj);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            otherActor = &lightsOut_Actors[i];
            if (otherActor->obj == NULL || otherActor->work[0] != ROLE_LAMP) {
                continue;
            }
            other = otherActor->obj;
            if (obj->work[0] == other->work[0]) {
                continue;
            }
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < 100.0f) {
                rand8();
                data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 30 - 15));
                lightsOut_ComTurn = (rand8() & 1) * 12 - 6;
                actor->work[4] = 60;
                if ((rand8() % 10) < 2) {
                    lightsOut_ComJump(obj);
                }
                break;
            }
        }
    }
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 0.0f;
        lightsOut_PolarGet(&from, &to, &polar);
        data->angle = ST_WRAP360(polar.z - ((rand8() & 1) * 90 - 45));
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    } else if (actor->work[4] == 0) {
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    }
    if (lightsOut_ComTurn > 360) {
        lightsOut_ComTurn -= 360;
    } else if (lightsOut_ComTurn < 0) {
        lightsOut_ComTurn += 360;
    }
    if (actor->work[4] > 25 && data->velY != VEL_Y_GROUNDED) {
        lightsOut_ComJump(obj);
    }
    if (actor->work[4] > 100) {
        actor->work[4] = 0;
    } else {
        actor->work[4]--;
        if (actor->work[4] >= 16 && actor->work[4] <= 60) {
            data->angle = ST_WRAP360(data->angle + lightsOut_ComTurn);
        }
    }
}

/* a computer player runs away from the hammer, difficulty 0 */
void lightsOut_RunnerComLevel0(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;
    MgLightActor *otherActor;
    omObjData *hunter;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;
    u8 chance;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    hunter = lightsOut_Actors[lightsOut_HunterNo].obj;
    if (hunter == NULL) {
        return;
    }
    to.x = hunter->trans.x;
    to.y = 0.0f;
    to.z = hunter->trans.z;
    lightsOut_PolarGet(&from, &to, &polar);
    if (polar.x < 140.0f) {
        if (data->velY == VEL_Y_GROUNDED) {
            data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 36 - 18));
            lightsOut_ComTurn = (rand8() & 1) * 12 - 6;
            actor->work[4] = 60;
            chance = rand8() % 10;
            if (chance == 2) {
                lightsOut_ComJump(obj);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            otherActor = &lightsOut_Actors[i];
            if (otherActor->obj == NULL || otherActor->work[0] != ROLE_LAMP) {
                continue;
            }
            other = otherActor->obj;
            if (obj->work[0] == other->work[0]) {
                continue;
            }
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            lightsOut_PolarGet(&from, &to, &polar);
            if (polar.x < 100.0f) {
                chance = rand8() % 10;
                data->angle = ST_WRAP360(data->angle + ((rand8() & 1) * 36 - 18));
                lightsOut_ComTurn = (rand8() & 1) * 12 - 6;
                actor->work[4] = 60;
                chance = rand8() % 10;
                if (chance == 0) {
                    lightsOut_ComJump(obj);
                }
                break;
            }
        }
    }
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 0.0f;
        lightsOut_PolarGet(&from, &to, &polar);
        data->angle = ST_WRAP360(polar.z - ((rand8() & 1) * 120 - 60));
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    } else if (actor->work[4] == 0) {
        lightsOut_ComTurn = (rand8() & 1) * 6 - 3;
        actor->work[4] = 60;
    }
    if (lightsOut_ComTurn > 360) {
        lightsOut_ComTurn -= 360;
    } else if (lightsOut_ComTurn < 0) {
        lightsOut_ComTurn += 360;
    }
    if (actor->work[4] > 25 && data->velY != VEL_Y_GROUNDED) {
        lightsOut_ComJump(obj);
    }
    if (actor->work[4] > 100) {
        actor->work[4] = 0;
    } else {
        actor->work[4]--;
        if (actor->work[4] >= 16 && actor->work[4] <= 60) {
            data->angle = ST_WRAP360(data->angle + lightsOut_ComTurn);
        }
    }
}

/* a computer player without the hammer */
void lightsOut_RunnerComMain(MgLightActor *actor) {
    omObjData *obj = actor->obj;
    MgPlayerData *data = obj->data;

    CLEAR_PAD(obj);
    switch (gPlayers[data->playerNo].cpu_difficulty) {
    case 0:
        lightsOut_RunnerComLevel0(actor);
        break;
    case 1:
        lightsOut_RunnerComLevel1(actor);
        break;
    case 2:
        lightsOut_RunnerComLevel2(actor);
        break;
    default:
        lightsOut_RunnerComLevel3(actor);
        break;
    }
    lightsOut_ComStickSet(actor->obj);
}

/* a player who wasn't hit at the end */
void lightsOut_RunnerWin(omObjData *obj) {
    MgPlayerData *data = obj->data;
    f32 dir;

    CLEAR_PAD(obj);
    data->speed = 0.0f;
    data->angle = 0.0f;
    if (lightsOut_Phase == LIGHTS_GAME_RESULT && data->velY == VEL_Y_GROUNDED && obj->work[1] == 0) {
        MgPlayerMotionSet(obj, 13);
        CharVoicePlay(lightsOut_VoiceFiles[gPlayers[obj->work[0]].character] | lightsOut_WinMotions[lightsOut_EndMotions[obj->work[0]].win]);
        obj->work[1] = 1;
    }
    MgPlayerMain(obj);
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        dir = lightsOut_Atan(obj->trans.x, obj->trans.z);
        obj->trans.x = sindf(dir) * STAGE_RADIUS;
        obj->trans.z = cosdf(dir) * STAGE_RADIUS;
    }
}

// A player without the hammer: phases, moving, and being hit.
void lightsOut_RunnerMain(omObjData *obj) {
    MgLightActor *actor;
    MgLightActor *lampActor;
    MgLightActor *hunterActor;
    MgLightActor *hammer;
    MgPlayerData *data;
    omObjData *hunter;
    omObjData *lamp;
    Vec from;
    Vec to;
    Vec polar;
    f32 dir;

    HuPadBtnDown[PLAYER_PORT(obj)] = 0;
    actor = &lightsOut_Actors[obj->work[0]];
    data = obj->data;
    hunterActor = &lightsOut_Actors[lightsOut_HunterNo];
    if (hunterActor->obj == NULL) {
        return;
    }
    hunter = hunterActor->obj;
    lampActor = &lightsOut_Actors[obj->work[0] + ACTOR_LAMP];
    lamp = lampActor->obj;
    if (lightsOut_IsLampHeld[obj->work[0]] == 0) {
        Hu3DModelAttrChange(lamp->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
        Hu3DModelHookSet(lamp->model[0], obj->model[0], "item_hook");
        Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[22]].motionNo, 1);
        lightsOut_IsLampHeld[obj->work[0]] = 1;
    }
    switch (lightsOut_Phase) {
    case LIGHTS_GAME_INTRO:
    case LIGHTS_GAME_START:
    case LIGHTS_GAME_EXIT:
        CLEAR_PAD(obj);
        data->speed = 0.0f;
        break;
    case LIGHTS_GAME_PLAY:
        if (obj->work[3] == 0) {
            data->angle = obj->rot.y;
            obj->rot.y = 0.0f;
            obj->work[3] = 1;
        }
        if (obj->work[2] == HIT_NONE) {
            if (actor->work[6] == 1) {
                lightsOut_RunnerComMain(actor);
            }
        }
        break;
    case LIGHTS_GAME_FINISH:
        obj->work[1] = 0;
        CLEAR_PAD(obj);
        if (data->velY == VEL_Y_GROUNDED) {
            if (obj->work[2] == HIT_NONE) {
                data->speed = 0.0f;
                data->angle = 0.0f;
                Hu3DMotionOverlayClear(obj->model[0]);
                Hu3DModelAttrChange(lamp->model[0], HU3D_ATTR_HOOK, 0);
                MgPlayerMotionSet(obj, 0);
                if (_CheckFlag(FLAG_COASTER) == 0) {
                    obj->func = lightsOut_RunnerWin;
                }
            }
        } else {
            if (obj->work[2] == HIT_NONE && actor->workF[0] == 0.0f) {
                from.x = obj->trans.x;
                from.y = obj->trans.y;
                from.z = obj->trans.z;
                to.x = 0.0f;
                to.y = 0.0f;
                to.z = 0.0f;
                lightsOut_PolarGet(&from, &to, &polar);
                data->angle = polar.z;
                actor->workF[0] = 1.0f;
                if (obj->trans.x == 0.0f) {
                    if (obj->trans.z < 0.0f) {
                        data->angle = 0.0f;
                    } else {
                        data->angle = 180.0f;
                    }
                }
                if (obj->trans.z == 0.0f) {
                    if (obj->trans.x < 0.0f) {
                        data->angle = 90.0f;
                    } else {
                        data->angle = 270.0f;
                    }
                }
            }
            lightsOut_ComStickSet(obj);
        }
        break;
    }
    if (obj->work[2] != HIT_NONE) {
        CLEAR_PAD(obj);
        data->speed = 0.0f;
        if (obj->work[2] == HIT_ABOVE) {
            if (actor->work[3] == KNOCK_NONE) {
                obj->trans.y = 0.0f;
                data->velY = VEL_Y_GROUNDED;
                Hu3DMotionOverlayClear(obj->model[0]);
                Hu3DModelAttrChange(lamp->model[0], HU3D_ATTR_HOOK, 0);
                OM_GET_WORK_PTR(lamp, LampWork)->fallen = 1;
                MgPlayerMotionSet(obj, 0);
                lampActor->work[1] = 1;
                obj->scale.x = 1.2f;
                obj->scale.y = 0.1f;
                obj->scale.z = 1.2f;
                data->stateFlags |= 0x400;
                CharFXPlayPlayer(0x111, obj->work[0]);
                actor->work[3] = KNOCK_END;
                if (!(gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
                    omVibrate(data->playerNo, 30, 0, 30);
                }
            }
        } else if (obj->work[2] == HIT_SIDE) {
            if (actor->work[3] == KNOCK_NONE) {
                obj->trans.y = 0.0f;
                data->velY = VEL_Y_GROUNDED;
                Hu3DMotionOverlayClear(obj->model[0]);
                Hu3DModelAttrChange(lamp->model[0], HU3D_ATTR_HOOK, 0);
                OM_GET_WORK_PTR(lamp, LampWork)->fallen = 1;
                MgPlayerMotionSet(obj, 42);
                lampActor->work[1] = 1;
                CharFXPlayPlayer(0x111, obj->work[0]);
                actor->work[3] = KNOCK_START;
                if (!(gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
                    omVibrate(data->playerNo, 30, 0, 30);
                }
            }
        }
    }
    if (obj->work[2] == HIT_SIDE && actor->work[3] == KNOCK_START) {
        from.x = obj->trans.x;
        from.y = 0.0f;
        from.z = obj->trans.z;
        hammer = &lightsOut_Actors[ACTOR_HAMMER];
        to.x = hammer->x;
        to.y = 0.0f;
        to.z = hammer->z;
        lightsOut_PolarGet(&from, &to, &polar);
        data->angle = ST_WRAP360(polar.z + 180.0f);
        if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z - (hunter->trans.x * hunter->trans.x + hunter->trans.z * hunter->trans.z) < 0.0f) {
            data->angle = polar.z;
        } else {
            data->angle = ST_WRAP360(polar.z + 180.0f);
        }
        actor->work[3] = KNOCK_SLIDE;
        data->speed = 40.0f;
    } else if (actor->work[3] == KNOCK_SLIDE) {
        data->speed = 40.0f;
        obj->rot.y += 60.0f;
        MgPlayerEffectPlay(obj, 4, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
        lightsOut_KnockTimer[obj->work[0]]++;
    }
    if (lightsOut_ReturnTimer[obj->work[0]] > 0) {
        CLEAR_PAD(obj);
        if (lightsOut_ReturnTimer[obj->work[0]] == 30) {
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = 0.0f;
            to.y = 0.0f;
            to.z = 0.0f;
            lightsOut_PolarGet(&from, &to, &polar);
            data->angle = polar.z;
        }
        lightsOut_ReturnTimer[obj->work[0]]--;
    } else {
        lightsOut_ReturnTimer[obj->work[0]] = 0;
    }
    if (data->velY != VEL_Y_GROUNDED) {
        lightsOut_AirTimer[obj->work[0]]++;
    } else {
        lightsOut_AirTimer[obj->work[0]] = 0;
    }
    if (lightsOut_AirTimer[obj->work[0]] > 90) {
        lightsOut_ReturnTimer[obj->work[0]] = 30;
        data->speed = 18.0f;
    }
    MgPlayerMain(obj);
    if (obj->work[2] != HIT_NONE) {
        if (obj->work[2] == HIT_ABOVE) {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    }
    if (obj->work[2] == HIT_ABOVE) {
        obj->scale.x = 1.2f;
        obj->scale.y = 0.1f;
        obj->scale.z = 1.2f;
    }
    if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > STAGE_RADIUS * STAGE_RADIUS) {
        dir = lightsOut_Atan(obj->trans.x, obj->trans.z);
        obj->trans.x = sindf(dir) * STAGE_RADIUS;
        obj->trans.z = cosdf(dir) * STAGE_RADIUS;
        if (obj->work[2] != HIT_NONE && actor->work[3] != KNOCK_END) {
            if (lightsOut_KnockTimer[obj->work[0]] < 10) {
                data->angle = ST_WRAP360(data->angle - 180.0f);
            } else if (obj->work[2] == HIT_SIDE) {
                data->speed = 0.0f;
                actor->work[3] = KNOCK_END;
            }
        }
    }
}

// Loads a player without the hammer.
void lightsOut_RunnerInit(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0]];
    MgPlayerData *data;
    u16 character = gPlayers[obj->work[0]].character;
    s32 dir;
    s32 file;
    u8 start;

    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        actor->work[6] = 1;
    } else {
        actor->work[6] = 0;
    }
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    MgPhysicsInit();
    MgPlayerCreate(obj, dir, file, obj->work[0], 0x699, 0x689);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    data = obj->data;
    data->hitFunc = NULL;
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_AA_MASK, HU3D_ATTR_AA_FULL);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_ZBUF_MASK, 0);
    obj->model[3] = ModelRead3(7, 0x2BD);
    obj->model[4] = ModelRead3(8, 0x2BD);
    obj->model[6] = ModelRead3(9, 0x2BD);
    obj->model[5] = ModelRead3(10, 0x2BD);
    obj->model[7] = ModelRead3(12, 0x2BD);
    obj->model[8] = ModelRead3(11, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 0, 0);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x2C, 0, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, 32, dir | 0x31, 0, 0);
    MgPlayerMotionRegister(obj, 22, dir | 0x13, 1, 0);
    if ((rand8() & 3) < 3) {
        MgPlayerMotionRegister(obj, 13, dir | 0x4E, 1, 140);
        lightsOut_EndMotions[obj->work[0]].win = 0;
    } else {
        MgPlayerMotionRegister(obj, 13, dir | 0x4F, 1, 140);
        lightsOut_EndMotions[obj->work[0]].win = 1;
    }
    MgPlayerMotionRegisterData(obj, 41, dir | 7, 1, 40);
    MgPlayerMotionRegisterData(obj, 42, dir | 0x16, 1, 0);
    do {
        start = rand8() & 3;
    } while (lightsOut_IsStartUsed[start] != 0);
    lightsOut_IsStartUsed[start] = 1;
    obj->trans.x = lightsOut_StartPos[start][0];
    obj->trans.y = lightsOut_StartPos[start][1];
    obj->trans.z = lightsOut_StartPos[start][2];
    obj->rot.y = lightsOut_StartPos[start][3];
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerMotionSet(obj, 0);
    mgPlayStat = 1;
    obj->work[2] = HIT_NONE;
    obj->work[3] = 0;
    actor->work[0] = ROLE_LAMP;
    lightsOut_IsLampHeld[obj->work[0]] = 0;
    lightsOut_ReturnTimer[obj->work[0]] = 0;
    lightsOut_AirTimer[obj->work[0]] = 0;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelCameraSet(obj->model[6], 1);
    Hu3DModelCameraSet(obj->model[5], 2);
    Hu3DModelCameraSet(obj->model[7], 1);
    Hu3DModelCameraSet(obj->model[8], 1);
    lightsOut_KnockTimer[obj->work[0]] = 0;
    obj->func = lightsOut_RunnerMain;
}

// Adds the three players without the hammer.
void lightsOut_RunnerCreate(void) {
    MgLightActor *actor;
    omObjData *obj;
    s16 i;
    s32 no;

    for (i = 0; i < 4; i++) {
        if (lightsOut_HunterNo == i) {
            continue;
        }
        no = i;
        actor = &lightsOut_Actors[no];
        obj = omAddObj(300, 9, 60, -1, lightsOut_RunnerInit);
        obj->work[0] = actor->no = GetLightsPlayerNo(no);
        actor->obj = obj;
        MgPlayerObjs[MgPlayerNum] = obj;
        MgPlayerNum++;
    }
}

/* computes the matrix from the stage to the hammer */
void lightsOut_HammerMtxGet(omObjData *obj, f32 (*hook)[4]) {
    MgPlayerData *data = obj->data;
    MgLightActor *hammer;
    f32 (*hammerMtx)[4];
    HuMtx4F mtx;

    guMtxIdentF(mtx);
    Hu3DMtxTransApply(mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMtxRotApply(mtx, obj->rot.x, data->angle, obj->rot.z);
    Hu3DMtxScaleApply(mtx, obj->scale.x, obj->scale.y, obj->scale.z);
    guMtxCatF(hook, mtx, mtx);
    hammer = &lightsOut_Actors[ACTOR_HAMMER];
    hammerMtx = hammer->mtx;
    guMtxIdentF(hammerMtx);
    Hu3DMtxInverse33(mtx, hammerMtx);
    HuMtxTransF(mtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
    guMtxCatF(mtx, hammerMtx, hammerMtx);
    hammer->mtx[3][2] += -70.0f;
}

/* the hammer */
void lightsOut_HammerMain(omObjData *obj) {
    MgLightActor *hammer = &lightsOut_Actors[ACTOR_HAMMER];
    MgLightActor *hunter;
    omObjData *player;
    u8 character = 0;
    u16 i;

    switch (lightsOut_Phase) {
    case LIGHTS_GAME_INTRO:
    case LIGHTS_GAME_START:
    case LIGHTS_GAME_RESULT:
    case LIGHTS_GAME_EXIT:
        break;
    case LIGHTS_GAME_PLAY:
        for (i = 0; i < 4; i++) {
            hunter = &lightsOut_Actors[i];
            player = hunter->obj;
            if (hunter->work[0] == ROLE_HAMMER) {
                character = gPlayers[player->work[0]].character;
                break;
            }
        }
        if (i >= 4) {
            break;
        }
        if (hunter->work[1] == SWING_NONE) {
            hammer->work[1] = 0;
        } else if (hammer->work[1] == 0) {
            if (hunter->work[1] == SWING_SIDE) {
                hammer->workS[0] = lightsOut_HammerTimes[character * 2 + 1].start;
                hammer->workS[1] = lightsOut_HammerTimes[character * 2 + 1].hit;
                hammer->work[1] = 1;
            } else if (hunter->work[1] == SWING_ABOVE) {
                hammer->workS[0] = lightsOut_HammerTimes[character * 2].start;
                hammer->workS[1] = lightsOut_HammerTimes[character * 2].hit;
                hammer->work[1] = 1;
            }
        } else {
            if (hammer->workS[0] > 0) {
                hammer->workS[0]--;
            } else if (hammer->workS[0] == 0) {
                hammer->work[4] = 1;
                hammer->workS[0] = -1;
            }
            if (hammer->workS[1] > 0) {
                hammer->workS[1]--;
                lightsOut_IsHammerDown = 0;
                if (hammer->workS[1] == 5) {
                    lightsOut_IsHammerDown = 1;
                }
            } else if (hammer->workS[1] == 0) {
                lightsOut_IsHammerDown = 0;
                hammer->work[4] = 0;
                hammer->workS[1] = -1;
            }
        }
        if (hammer->work[4] != 0) {
            lightsOut_HammerMtxGet(hunter->obj, hunter->path[hunter->work[1] - 1][hunter->work[2]]);
        }
        break;
    case LIGHTS_GAME_FINISH:
        hunter = &lightsOut_Actors[lightsOut_HunterNo];
        player = hunter->obj;
        if (hammer->no == 0) {
            obj->trans.x = player->trans.x;
            obj->trans.y = player->trans.y + 150.0f;
            obj->trans.z = player->trans.z;
            hammer->no = 1;
        } else {
            obj->trans.y += 8.0f;
            obj->rot.x += 60.0f;
        }
        if (obj->trans.y >= 310.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->trans.y = 310.0f;
        } else {
            MgPlayerEffectPlay(player, 4, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        }
        break;
    }
}

// Loads the hammer.
void lightsOut_HammerInit(omObjData *obj) {
    MgLightActor *hammer = &lightsOut_Actors[ACTOR_HAMMER];
    MgItemWork *work;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgItemWork));
    work = obj->data;
    work->unk44 = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->timer = 0;
    work->velY = VEL_Y_GROUNDED;
    work->type = 3;
    work->lifeTime = 0;
    work->unk4C = 0.5f;
    work->flags = 0x60;
    work->holdSpeedScale = 0.8f;
    obj->model[0] = ModelRead3(0x10012, 0x299);
    hammer->work[0] = 0;
    hammer->work[1] = 0;
    hammer->workS[0] = -1;
    hammer->workS[1] = -1;
    hammer->work[4] = 0;
    lightsOut_IsHammerHit = 0;
    lightsOut_IsHammerDown = 0;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = lightsOut_HammerMain;
}

// Adds the hammer.
void lightsOut_HammerCreate(void) {
    lightsOut_Actors[ACTOR_HAMMER].obj = omAddObj(200, 1, 0, -1, lightsOut_HammerInit);
}

/* the lamp on the head of a player */
void lightsOut_LampMain(omObjData *obj) {
    MgLightActor *actor;
    MgLightActor *lamp = &lightsOut_Actors[obj->work[0] + ACTOR_LAMP];
    omObjData *player;

    switch (lightsOut_Phase) {
    case LIGHTS_GAME_INTRO:
    case LIGHTS_GAME_START:
    case LIGHTS_GAME_RESULT:
    case LIGHTS_GAME_EXIT:
        break;
    case LIGHTS_GAME_PLAY:
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_DISPOFF);
        if (lightsOut_IsDark != 0) {
            obj->model[0] = obj->model[1];
        } else {
            obj->model[0] = obj->model[2];
        }
        actor = &lightsOut_Actors[obj->work[0]];
        if (OM_GET_WORK_PTR(obj, LampWork)->fallen == 0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
            Hu3DModelHookSet(obj->model[0], actor->obj->model[0], "item_hook");
        } else {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, 0);
        }
        if (lamp->work[1] == 1) {
            actor = &lightsOut_Actors[obj->work[0]];
            player = actor->obj;
            if (player != NULL) {
                if (lamp->work[0] == 0) {
                    obj->trans.x = player->trans.x;
                    obj->trans.y = player->trans.y + 150.0f;
                    obj->trans.z = player->trans.z;
                    lamp->work[0] = 1;
                } else if (lamp->work[0] == 1) {
                    obj->trans.y += 8.0f;
                    obj->rot.x += 60.0f;
                }
                if (obj->trans.y >= 310.0f) {
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    obj->trans.y = 310.0f;
                    lamp->work[0] = 2;
                } else {
                    MgPlayerEffectPlay(player, 4, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
                }
            }
        }
        break;
    case LIGHTS_GAME_FINISH:
        player = lightsOut_Actors[obj->work[0]].obj;
        if (player != NULL) {
            if (lamp->work[0] == 0) {
                obj->trans.x = player->trans.x;
                obj->trans.y = player->trans.y + 150.0f;
                obj->trans.z = player->trans.z;
                lamp->work[0] = 1;
            } else {
                obj->trans.y += 8.0f;
                obj->rot.x += 60.0f;
            }
            if (obj->trans.y >= 310.0f) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                obj->trans.y = 310.0f;
                lamp->work[0] = 2;
            } else {
                MgPlayerEffectPlay(player, 4, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            }
        }
        break;
    }
}

// Loads the lamp of a player, lit and dark.
void lightsOut_LampInit(omObjData *obj) {
    MgLightActor *actor = &lightsOut_Actors[obj->work[0] + ACTOR_LAMP];
    omObjData *lamp = actor->obj;

    lamp->model[1] = ModelRead3(0x250000, 0x689);
    lamp->model[2] = ModelRead3(0x250001, 0x689);
    Hu3DModelAttrChange(lamp->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    lamp->model[0] = lamp->model[2];
    lamp->trans.x = lamp->work[0] * 200 - 200;
    lamp->trans.y = 200.0f;
    lamp->trans.z = lamp->work[0] * 200 - 200;
    Hu3DModelCameraSet(lamp->model[0], 1);
    lamp->func = lightsOut_LampMain;
}

// Adds the three lamps.
void lightsOut_LampCreate(void) {
    MgLightActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lightsOut_HunterNo == i) {
            continue;
        }
        actor = &lightsOut_Actors[i + ACTOR_LAMP];
        obj = omAddObj(400, 4, 0, -1, lightsOut_LampInit);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

// Waits, then ends the game.
void lightsOut_EndWait(omObjData *obj) {
    if (lightsOut_Timer > 0) {
        lightsOut_Timer--;
        if (lightsOut_Timer == 0) {
            lightsOut_Timer = 0;
            lightsOut_Phase = LIGHTS_GAME_EXIT;
        }
    }
}

/* shows the winners */
void lightsOut_WinnerShow(omObjData *obj) {
    MgLightActor *actor;
    u8 winners[4];
    s16 num;
    s16 i;

    if (_CheckFlag(FLAG_COASTER) != 0) {
        if (lightsOut_Timer > 0) {
            lightsOut_Timer--;
            if (lightsOut_Timer == 165) {
                GMesTimerEnd();
            }
            if (lightsOut_Timer == 120) {
                lightsOut_Timer = 0;
                lightsOut_Phase = LIGHTS_GAME_EXIT;
            }
        }
        return;
    }
    if (lightsOut_Timer > 0) {
        lightsOut_Timer--;
        if (lightsOut_Timer == 165) {
            GMesTimerEnd();
        }
    }
    if (GMesStatGet() == 0) {
        lightsOut_Phase = LIGHTS_GAME_RESULT;
        obj->func = lightsOut_EndWait;
        if (lightsOut_HitNum < 3) {
            PlayMusic(82);
            lightsOut_Timer = 168;
            num = 0;
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group != 0) {
                    actor = &lightsOut_Actors[i];
                    if (actor->obj != NULL) {
                        winners[num] = gPlayers[actor->obj->work[0]].character;
                        num++;
                    }
                }
            }
            GMesCreate(GMES_MES_WINNERS_3, winners[0], winners[1], winners[2]);
        } else {
            PlayMusic(81);
            lightsOut_Timer = 120;
            num = 0;
            for (i = 0; i < 4; i++) {
                if (gPlayers[i].group == 0) {
                    actor = &lightsOut_Actors[i];
                    if (actor->obj != NULL) {
                        winners[num] = gPlayers[actor->obj->work[0]].character;
                        break;
                    }
                }
            }
            GMesCreate(GMES_MES_WINNER, winners[0]);
        }
    }
}

/* gives the coins to the winners */
void lightsOut_CoinGive(void) {
    MgLightActor *actor;
    omObjData *obj;
    s16 i;

    if (lightsOut_IsHunterWinner == 1) {
        if (lightsOut_Actors[0].obj != NULL) {
            gPlayers[lightsOut_Actors[0].obj->work[0]].coins_mg_bonus = 0;
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        actor = &lightsOut_Actors[i];
        if (actor->obj == NULL) {
            continue;
        }
        obj = actor->obj;
        if (actor->work[0] == ROLE_HAMMER) {
            if (lightsOut_HitNum < 3) {
                gPlayers[obj->work[0]].coins_mg_bonus = 0;
            } else {
                gPlayers[obj->work[0]].coins_mg_bonus = 10;
            }
        } else {
            if (lightsOut_HitNum < 3) {
                gPlayers[obj->work[0]].coins_mg_bonus = 10;
            } else {
                gPlayers[obj->work[0]].coins_mg_bonus = 0;
            }
        }
    }
}

/* checks for the end of the game */
void lightsOut_PlayMain(omObjData *obj) {
    MgLightActor *actor;
    omObjData *player;
    s16 i;

    lightsOut_HitNum = 0;
    for (i = 0; i < 4; i++) {
        actor = &lightsOut_Actors[i];
        player = actor->obj;
        if (actor->work[0] == ROLE_LAMP && player->work[2] != HIT_NONE && actor->work[3] != KNOCK_NONE) {
            lightsOut_HitNum++;
        }
    }
    if (lightsOut_HitNum >= 3) {
        lightsOut_Phase = LIGHTS_GAME_FINISH;
        GMesTimerEnd();
        GMesCreate(GMES_MES_FINISH_A);
        obj->func = lightsOut_WinnerShow;
        lightsOut_Timer = 180;
        HuAudSeqFadeOut(40);
        lightsOut_CoinGive();
        return;
    }
    if (_CheckFlag(FLAG_COASTER) != 0 && coasterWork.difficulty == 2) {
        actor = &lightsOut_Actors[0];
        player = actor->obj;
        if (actor->work[0] == ROLE_LAMP && player->work[2] != HIT_NONE && actor->work[3] != KNOCK_NONE) {
            lightsOut_Phase = LIGHTS_GAME_FINISH;
            GMesTimerEnd();
            GMesCreate(GMES_MES_FINISH_A);
            obj->func = lightsOut_WinnerShow;
            lightsOut_Timer = 180;
            HuAudSeqFadeOut(40);
            lightsOut_IsHunterWinner = 1;
            lightsOut_CoinGive();
            return;
        }
    }
    if (lightsOut_Timer > 0) {
        lightsOut_Timer--;
        GMesTimerValueSet((lightsOut_Timer + 29) / 30);
    } else {
        obj->func = lightsOut_WinnerShow;
        lightsOut_Phase = LIGHTS_GAME_FINISH;
        _CheckFlag(FLAG_COASTER);
        GMesCreate(GMES_MES_FINISH_A);
        GMesTimerValueSet(0);
        lightsOut_Timer = 180;
        HuAudSeqFadeOut(40);
        lightsOut_CoinGive();
    }
}

// Shows the clock and starts it.
void lightsOut_TimeStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    lightsOut_Timer = 901;
    obj->func = lightsOut_PlayMain;
}

// Shows the start text and waits until it is gone.
void lightsOut_StartWait(omObjData *obj) {
    if (lightsOut_Phase == LIGHTS_GAME_START) {
        if (lightsOut_Timer == 0) {
            GMesCreate(GMES_MES_START_A);
            lightsOut_Timer++;
        }
        if (GMesStatGet() == 0) {
            lightsOut_Phase = LIGHTS_GAME_PLAY;
            lightsOut_Timer = 0;
            obj->func = lightsOut_TimeStart;
        }
    }
}

// Leaves the minigame.
void lightsOut_GameExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leaves after the picture is dark.
void lightsOut_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = lightsOut_GameExit;
    }
}

// Darkens the picture when the game is asked to stop.
void lightsOut_StopCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = lightsOut_FadeOutWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

/* players that were knocked away become solid again once nobody is near */
void lightsOut_RunnerSolidCheck(void) {
    MgLightActor *actor;
    MgLightActor *otherActor;
    omObjData *obj;
    omObjData *other;
    MgPlayerData *data;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        if (lightsOut_IsRunnerThrough[i] != 0) {
            continue;
        }
        actor = &lightsOut_Actors[i];
        if (actor->obj == NULL) {
            continue;
        }
        obj = actor->obj;
        data = obj->data;
        if (obj->work[2] == HIT_ABOVE) {
            lightsOut_IsRunnerThrough[i] = 1;
        } else if (obj->work[2] == HIT_SIDE && actor->work[3] == KNOCK_END) {
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            for (j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                otherActor = &lightsOut_Actors[j];
                other = otherActor->obj;
                if (other != NULL && other->work[2] == HIT_NONE) {
                    to.x = other->trans.x;
                    to.y = 0.0f;
                    to.z = other->trans.z;
                    lightsOut_PolarGet(&from, &to, &polar);
                    if (polar.x < 100.0f) {
                        data->stateFlags |= 0x400;
                        break;
                    }
                }
            }
            if (j >= 4) {
                lightsOut_IsRunnerThrough[i] = 1;
                data->stateFlags &= ~0x400;
            }
        }
    }
}

// Checks the hammer while the game runs, and leaves at the end.
void lightsOut_GameMain(omObjData *obj) {
    if (lightsOut_Phase == LIGHTS_GAME_EXIT) {
        InitFadeOut(0, 20);
        obj->func = lightsOut_FadeOutWait;
    }
    if (lightsOut_Phase == LIGHTS_GAME_PLAY && lightsOut_Timer >= 3) {
        lightsOut_HammerHitCheck();
    }
    lightsOut_RunnerSolidCheck();
}

// Clears everything and adds the objects of the start.
void lightsOut_GameInit(omObjData *obj) {
    s16 i;

    lightsOut_ActorClear();
    lightsOut_AnimClear();
    lightsOut_Phase = LIGHTS_GAME_INTRO;
    lightsOut_BackdropCreate();
    lightsOut_HunterCreate();
    lightsOut_RunnerCreate();
    lightsOut_HammerCreate();
    lightsOut_LampCreate();
    lightsOut_FloorCreate();
    lightsOut_LightCreate();
    InitFadeIn(0, 16);
    obj->func = lightsOut_GameMain;
    lightsOut_Timer = 0;
    omAddObj(50, 0, 0, -1, lightsOut_CameraInit);
    omAddObj(600, 0, 0, -1, lightsOut_StartWait);
    for (i = 0; i < 4; i++) {
        lightsOut_IsRunnerThrough[i] = 0;
    }
}

const s16 lightsOut_StartText[] = {0x8260, 0x8261, 0x8262, 0};

// Sets up the cameras and the objects of the minigame.
void lightsOut_StageInit(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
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
    omAddObj(1000, 0, 0, -1, lightsOut_GameInit);
    omAddObj(1000, 0, 0, -1, lightsOut_StopCheck);
    GMesPreload(lightsOut_StartText, 0);
    GMesPreload(lightsOut_StartText, 1);
}

// Place on the screen of a position on the stage.
void lightsOut_ScreenPosGet(s16 index, f32 x, f32 y, f32 z, f32 *pos) {
    HuCamera *camera = &gCameraList[index];
    Mtx *lookAt = &camera->mtxs[Hu3DCamBufNo].lookAtMtx;
    LightsOutMtx mtx;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;
    s16 screen;

    HuMtxTrans(m, x, y, z);
    guMtxCatL(m, lookAt, m);
    viewX = ((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = ((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = ((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    depth = fabs(viewZ * sind(gCameraList[index].fov / 2.0) / cosdf(gCameraList[index].fov / 2.0));
    if (depth != 0.0) {
        screen = Hu3DCamBufNo;
        pos[0] = (s16)(camera->viewports[screen].vp.vscale[0] / 4.0 * viewX / depth / 1.33333337306976318) + camera->viewports[screen].vp.vtrans[0] / 4.0;
        pos[1] = (s16)(camera->viewports[screen].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[screen].vp.vtrans[1] / 4.0;
    }
}

/* draws the light of the lamps into a texture and lets the lights go on and off */
void lightsOut_LightTexMake(void) {
    MgLightActor *actor;
    omObjData *obj;
    s32 line[4];
    f32 pos[2];
    s32 i;
    s32 x;
    s32 y;
    s32 n;
    s32 row;
    s32 pixel;
    s32 oldRadius;
    s32 oldSize;
    f32 scaleY;
    f32 scaleX;
    s32 radius;
    s32 size;

    for (i = 0; i < 4; i++) {
        actor = &lightsOut_Actors[i];
        if (actor->obj != NULL && actor->work[0] == ROLE_LAMP) {
            obj = actor->obj;
            lightsOut_ScreenPosGet(0, obj->trans.x, obj->trans.y + 75.0f, obj->trans.z, pos);
            lightsOut_LampX[i] = pos[0];
            lightsOut_LampY[i] = pos[1];
            if (lightsOut_LampX[i] < 0.0f || lightsOut_LampX[i] > 319.0f || lightsOut_LampY[i] < 0.0f || lightsOut_LampY[i] > 239.0f) {
                lightsOut_LightState[i] = LIGHT_OFF;
            } else if (obj->work[2] == HIT_NONE) {
                lightsOut_LightState[i] = LIGHT_ON;
            } else {
                lightsOut_LightState[i] = LIGHT_OFF;
            }
        } else {
            lightsOut_LightState[i] = LIGHT_NONE;
        }
    }
    oldRadius = LIGHT_RADIUS;
    oldSize = LIGHT_RADIUS * 2;
    scaleY = 1.0f;
    scaleX = 0.5f;
    radius = LIGHT_RADIUS;
    size = LIGHT_RADIUS * 2;
    if (lightsOut_IsLightStarted == 0) {
        for (i = 0; i < 3; i++) {
            for (y = 0, n = 0; y < LIGHT_HEIGHT; y++) {
                for (x = 0; x < LIGHT_WIDTH; x += 2) {
                    lightsOut_LightTex[i][n] = 255;
                    n++;
                }
            }
            for (y = 0; y < 4; y++) {
                if (lightsOut_LightState[y] != LIGHT_NONE) {
                    lightsOut_LastLampX[i][y] = lightsOut_LampX[y];
                    lightsOut_LastLampY[i][y] = lightsOut_LampY[y];
                }
            }
        }
        lightsOut_IsLightStarted = 1;
    } else {
        for (i = 0; i < 4; i++) {
            if (lightsOut_LightState[i] != LIGHT_NONE) {
                line[i] = (lightsOut_LastLampY[lightsOut_LightTexNo][i] - oldRadius) * LIGHT_WIDTH;
                for (y = 0; y < oldSize; y++) {
                    n = (lightsOut_LastLampX[lightsOut_LightTexNo][i] - oldRadius + line[i]) * 0.5;
                    for (x = 0; x < oldSize; x += 2) {
                        if (n >= 0 && n < LIGHT_SIZE) {
                            lightsOut_LightTex[lightsOut_LightTexNo][n] = 255;
                        }
                        n++;
                    }
                    line[i] += LIGHT_WIDTH;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lightsOut_LightState[i] == LIGHT_ON) {
            line[i] = (lightsOut_LampY[i] - radius) * 320.0f;
            for (y = 0; y < size; y++) {
                row = (s32)(y * scaleY) * oldRadius;
                n = (line[i] + (lightsOut_LampX[i] - radius)) * 0.5;
                for (x = 0; x < size; x += 2) {
                    pixel = row + x * scaleX;
                    if (n >= 0 && n < LIGHT_SIZE) {
                        lightsOut_LightTex[lightsOut_LightTexNo][n] &= lightsOut_PixelMask[pixel];
                    }
                    n++;
                }
                line[i] += LIGHT_WIDTH;
            }
        }
        if (lightsOut_LightState[i] != LIGHT_NONE) {
            lightsOut_LastLampX[lightsOut_LightTexNo][i] = lightsOut_LampX[i];
            lightsOut_LastLampY[lightsOut_LightTexNo][i] = lightsOut_LampY[i];
        }
    }
    if (lightsOut_LightTimes[lightsOut_LightStep] == 255) {
        if (lightsOut_LightTimer == 0) {
            lightsOut_Darkness = 256;
        }
        return;
    }
    if (lightsOut_LightTimer >= lightsOut_LightTimes[lightsOut_LightStep]) {
        lightsOut_LightStep += 2;
        lightsOut_LightTimer = 0;
    }
    if (lightsOut_LightTimes[lightsOut_LightStep + 1] == 0) {
        if (lightsOut_LightTimer == 0 && lightsOut_LightStep != 0) {
            lightsOut_Darkness = 256;
            HuAudFXPlay(0x1CF);
        }
        if (lightsOut_Darkness <= 20) {
            lightsOut_IsDark = 0;
        } else {
            lightsOut_IsDark = 1;
            lightsOut_Darkness -= 20;
        }
    } else {
        lightsOut_IsDark = 1;
        if (lightsOut_LightTimer == 0) {
            lightsOut_Darkness = 0;
            HuAudFXPlay(0x1CE);
        } else {
            switch (lightsOut_LightTimes[lightsOut_LightStep] - lightsOut_LightTimer) {
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
            case 13:
            case 14:
            case 15:
                lightsOut_Darkness = 125;
                break;
            default:
                lightsOut_Darkness = 256;
                break;
            }
        }
        if (lightsOut_Darkness >= 230) {
            lightsOut_Darkness = 256;
        } else {
            lightsOut_Darkness += 20;
        }
    }
    lightsOut_LightTimer++;
}

// Makes the light while the game runs, and brightens the picture at the end.
void lightsOut_LightMain(omObjData *obj) {
    switch (lightsOut_Phase) {
    case LIGHTS_GAME_INTRO:
    case LIGHTS_GAME_START:
    case LIGHTS_GAME_RESULT:
    case LIGHTS_GAME_EXIT:
        break;
    case LIGHTS_GAME_PLAY:
        lightsOut_LightTexNo = (lightsOut_LightTexNo + 1) % 3;
        lightsOut_LightTexMake();
        break;
    case LIGHTS_GAME_FINISH:
        if (lightsOut_Darkness <= 20) {
            lightsOut_IsDark = 0;
        } else {
            lightsOut_IsDark = 1;
            lightsOut_Darkness -= 20;
        }
        break;
    }
}

// Gets the memory for the light textures.
void lightsOut_LightInit(omObjData *obj) {
    MgLightActor *light;
    s32 model;
    s32 i;

    for (i = 0; i < 3; i++) {
        lightsOut_LightTex[i] = HuMemAllocTag(LIGHT_SIZE, OM_OBJ_TAG);
    }
    lightsOut_Anims[2] = espFileLoad(0x10018);
    light = &lightsOut_Actors[ACTOR_LIGHT];
    light->sprite = SprCreate(1, 0);
    SprAttrReset(light->sprite, 0, HUSPR_ATTR_DISPOFF);
    SprScaleSet(light->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(light->sprite, 0, lightsOut_Anims[2], 0);
    SprBankSet(light->sprite, 0, 0);
    SprAttrSet(light->sprite, 0, 0x180C);
    light->x = 160.0f;
    light->y = 120.0f;
    SprPosSet(light->sprite, 0, 160, 120);
    HuSprAnmModeSet(light->sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(light->sprite, 0, 0xFFF0);
    HuSprAlphaSet(light->sprite, 0, 0);
    lightsOut_LightTimer = 0;
    lightsOut_LightStep = 0;
    lightsOut_IsDark = 0;
    lightsOut_IsLightStarted = 0;
    obj->func = lightsOut_LightMain;
    model = Hu3DHookFuncCreate(0, lightsOut_LightDraw, 2);
    Hu3DModelCameraSet(model, 1);
    lightsOut_LightSprite = model;
}

// Adds the object of the light.
void lightsOut_LightCreate(void) {
    lightsOut_Actors[ACTOR_LIGHT].obj = omAddObj(500, 0, 0, -1, lightsOut_LightInit);
}
