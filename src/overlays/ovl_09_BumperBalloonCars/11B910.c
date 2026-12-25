/*
 * Bumper Balloon Cars, a battle minigame for four players.
 *
 * Each player drives a car with a balloon at the back. The spike at the front bursts the balloon of
 * another car, and that player is out. The last one wins. The time limit is 30 seconds.
 *
 * bumperBalloonCars_state holds the state (GAME_...). It goes on when something sets stateRequest. The
 * traffic light counts from 3 to 1 (SIGN_...). Each frame Main checks the balloons, the fence and the
 * cars against each other and works out how the cars push each other. In the actors of the cars
 * work[0] counts the frames after a push, work[1] is set when the balloon has burst, and work[6]
 * counts the frames that a computer player waits.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"
#include "game/mgactor.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/careffect.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/effect.h"
#include "libfuncs.h"

#define SHADOW_SCALE 1.5f
#define PLAYER_PORT(obj) gPlayers[(obj)->work[0]].port
#define ACTOR_SIGN 5
#define ACTOR_STAGE 10
#define ACTOR_FOREGROUND 15
// distance of the fence from the center
#define FENCE_RADIUS 460.0
#define SMOKE_MAX 20
#define BURST_MAX 4

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

/* steps of the start sign */
enum {
    SIGN_DOWN = 0,
    SIGN_COUNT = 1, /* 3, 2, 1 */
    SIGN_WAIT = 2,
    SIGN_UP = 3
};

/* state of the game */
enum {
    GAME_SIGN = 0, /* the start sign comes down */
    GAME_START_MESSAGE = 1,
    GAME_PLAY = 2,
    GAME_FINISH_MESSAGE = 3,
    GAME_RESULT = 4,
    GAME_LEAVE = 5
};

/* driving data of a player */
typedef struct BalloonCar {
    /* 0x00 */ f32 pushDir; /* direction in which the car is pushed */
    /* 0x04 */ f32 oldPushDir;
    /* 0x08 */ f32 spin; /* which way it turns while it is pushed, 1 or -1 */
    /* 0x0C */ f32 speed; /* 18 forwards, -18 backwards */
    /* 0x10 */ f32 pushSpeed;
    /* 0x14 */ f32 oldSpeed;
    /* 0x18 */ u16 hit[5]; /* touches car 0 to 3, and the fence */
    /* 0x22 */ u16 count; /* frames since the balloon burst */
    /* 0x24 */ u16 burst; /* step of the burst: the balloon grows twice, then it is gone */
    /* 0x26 */ s16 forwardSe; /* sound of driving forwards, -1 none */
    /* 0x28 */ s16 backSe; /* sound of driving backwards, -1 none */
    /* 0x2C */ f32 aimRange; /* the computer sees a car within this angle ahead */
    /* 0x30 */ u16 mistakes; /* how often the computer drives the wrong way */
    /* 0x32 */ u16 wait; /* frames that the computer waits after a push */
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
} BalloonCar; // sizeof 0x3C

extern omObjData *bumperBalloonCars_smokeObj; // object of the smoke and of the bursts
extern omObjData *bumperBalloonCars_burstObj; // object of the pictures of a burst, never seen, see BurstCreate
extern s16 bumperBalloonCars_waitTimer; // frames left of the game, or of the current wait

extern const s16 bumperBalloonCars_abcText[]; // text "ABC", never shown
extern HuSprRes *bumperBalloonCars_frontAnim; // picture of the foreground
extern MgCarActor bumperBalloonCars_actors[]; // cars and other objects
extern s16 bumperBalloonCars_anims[]; // pictures of the overlay
extern u16 bumperBalloonCars_carFiles[]; // model of each character
extern u16 bumperBalloonCars_balloonFiles[]; // texture of the balloon of each character
extern s16 bumperBalloonCars_startPos[][4]; // start places and directions
extern u16 bumperBalloonCars_signFiles[]; // textures of the traffic light
extern char *bumperBalloonCars_signTexNames[]; // names of the textures in the model of the traffic light
extern s8 bumperBalloonCars_comStickY[]; // last y of the stick of each computer player
extern s8 bumperBalloonCars_comStickX[]; // last x of the stick of each computer player
extern f32 bumperBalloonCars_burstX; // x of a balloon that bursts
extern f32 bumperBalloonCars_burstY; // y of a balloon that bursts
extern f32 bumperBalloonCars_burstZ; // z of a balloon that bursts
extern s16 bumperBalloonCars_balloonTex; // texture of the balloon in the model
extern s16 bumperBalloonCars_stateRequest; // 1 the next state begins
extern s16 bumperBalloonCars_signTex[]; // textures in the model of the traffic light
extern s32 bumperBalloonCars_frontModel; // model that draws the foreground
extern s16 bumperBalloonCars_startTimer; // frames in which the computer players drive at random; over before the game starts
extern u16 bumperBalloonCars_state; // state of the game
extern BalloonCar bumperBalloonCars_cars[]; // the cars
extern s16 bumperBalloonCars_isStartUsed[]; // the start place is taken
extern s16 bumperBalloonCars_signStep; // step of the traffic light
extern s16 bumperBalloonCars_outNum; // number of players whose balloon has burst
extern void *bumperBalloonCars_signTexData[]; // data of the textures of the traffic light

void bumperBalloonCars_Init(void);
void bumperBalloonCars_ExitOverlay(omObjData *obj);
void bumperBalloonCars_ExitWait(omObjData *obj);
f32 bumperBalloonCars_Atan(f32 x);
void bumperBalloonCars_VecToPolar(Vec *from, Vec *to, Vec *out);
f32 bumperBalloonCars_AngleGet(f32 x, f32 z);
void bumperBalloonCars_ForegroundInit(omObjData *obj);
void bumperBalloonCars_SmokeInit(omObjData *obj);
void bumperBalloonCars_SignInit(omObjData *obj);
void bumperBalloonCars_BurstInit(omObjData *obj);
void bumperBalloonCars_StageInit(omObjData *obj);
void bumperBalloonCars_TimerMain(omObjData *obj);

void bumperBalloonCars_MainInit(omObjData *obj);
void bumperBalloonCars_ExitCheck(omObjData *obj);
void bumperBalloonCars_CarMove(omObjData *);
void bumperBalloonCars_CarSteer(omObjData *);
void bumperBalloonCars_CarDrive(omObjData *);
void bumperBalloonCars_ComMain(MgCarActor *);
void bumperBalloonCars_OvlEntry(void);
void bumperBalloonCars_CameraInit(omObjData *obj);
void bumperBalloonCars_StageMain(omObjData *obj);
void bumperBalloonCars_ForegroundDraw(Gfx **gfxp, s32 unused1, s32 unused2);
void bumperBalloonCars_ForegroundNop(omObjData *obj);
void bumperBalloonCars_SmokeMain(omObjData *obj);
void bumperBalloonCars_SignMain(omObjData *obj);
void bumperBalloonCars_TimerEndWait(omObjData *obj);
void bumperBalloonCars_TimerFinishWait(omObjData *obj);
void bumperBalloonCars_TimerStart(omObjData *obj);
void bumperBalloonCars_TimerStartWait(omObjData *obj);
void bumperBalloonCars_BurstMain(omObjData *obj);
void bumperBalloonCars_CarMain(omObjData *obj);
void bumperBalloonCars_CarInit(omObjData *obj);
void bumperBalloonCars_ActorInit(void);
void bumperBalloonCars_AnimInit(void);
void bumperBalloonCars_Main(omObjData *obj);

// Starts the minigame.
void bumperBalloonCars_OvlEntry(void) {
    bumperBalloonCars_Init();
}

// Sets the start position of both cameras.
void bumperBalloonCars_CameraInit(omObjData *obj) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 2300.0f;
        CRotM[i].x = 325.06723f;
        CRotM[i].y = 0;
        CRotM[i].z = 0;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 76.375f;
        CenterM[i].z = 62.166f;
    }
}

// Keeps the picture of the stage in its place.
void bumperBalloonCars_StageMain(omObjData *obj) {
    SprPosSet(bumperBalloonCars_actors[ACTOR_STAGE].sprite, 0, 160, 120);
}

// Loads the picture of the stage and creates the floor.
void bumperBalloonCars_StageInit(omObjData *obj) {
    MgCarActor *actor = &bumperBalloonCars_actors[ACTOR_STAGE];
    MgObjWork *work;

    bumperBalloonCars_anims[0] = espFileLoad(0x19000A);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, bumperBalloonCars_anims[0], 0);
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
    obj->func = bumperBalloonCars_StageMain;
}

// Adds the stage object.
void bumperBalloonCars_StageCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    bumperBalloonCars_actors[ACTOR_STAGE].obj = omAddObj(10, 2, 0, -1, bumperBalloonCars_StageInit);
}

// Draws the two posts in front of the fence over the lower part of the screen.
void bumperBalloonCars_ForegroundDraw(Gfx **gfxp, s32 unused1, s32 unused2) {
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
    gDPLoadTLUT_pal16(gfx++, 0, bumperBalloonCars_frontAnim->palette);
    for (i = 0; i < 72; i += 8) {
        gDPLoadTextureTile_4b(gfx++, bumperBalloonCars_frontAnim->firstPixels, G_IM_FMT_CI, 320, 0, 0, i, 319, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 168) << 2, 320 << 2, (i + 176) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Does nothing.
void bumperBalloonCars_ForegroundNop(omObjData *obj) {
}

// Loads the foreground.
void bumperBalloonCars_ForegroundInit(omObjData *obj) {
    u32 model;

    bumperBalloonCars_anims[3] = espFileLoad(0x19000B);
    bumperBalloonCars_frontAnim = SprAnimGet(bumperBalloonCars_anims[3]);
    obj->func = bumperBalloonCars_ForegroundNop;
    model = Hu3DHookFuncCreate(0, bumperBalloonCars_ForegroundDraw, 2);
    Hu3DModelCameraSet(model, 1);
    bumperBalloonCars_frontModel = model;
}

// Adds the foreground.
void bumperBalloonCars_ForegroundCreate(void) {
    bumperBalloonCars_actors[ACTOR_FOREGROUND].obj = omAddObj(400, 0, 0, -1, bumperBalloonCars_ForegroundInit);
}

/* smoke of the cars */
void bumperBalloonCars_SmokeMain(omObjData *obj) {
    CarEffectWork *work = obj->data;
    CarEffect *effect;
    u16 model;
    s16 i;

    for (i = 0; i < SMOKE_MAX; i++) {
        if (work->mode[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->sprite].model;
            switch (work->mode[i]) {
                case 1:
                    break;
                case 2:
                    effect->pos.y += effect->velY;
                    effect->velY += 0.3f;
                    Hu3DModelPosSet(model, effect->pos.x, effect->pos.y, effect->pos.z);
                    break;
            }
            HmfSprAlphaSet(effect->sprite, effect->alpha);
            if (HmfModelData[(s16)model].attr & 4) {
                work->mode[i] = 0;
            }
        }
    }
}

// Loads the smoke.
void bumperBalloonCars_SmokeInit(omObjData *obj) {
    CarEffectWork *work = obj->data = HuMemAllocTag(sizeof(CarEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x40001C);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemMemoryFreePerm(data);
    for (i = 0; i < SMOKE_MAX; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 190);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        work->mode[i] = 0;
    }
    obj->func = bumperBalloonCars_SmokeMain;
}

// Adds the smoke object.
void bumperBalloonCars_SmokeCreateObj(void) {
    bumperBalloonCars_smokeObj = omAddObj(600, 0, 0, -1, bumperBalloonCars_SmokeInit);
}

// Starts a cloud of smoke.
void bumperBalloonCars_SmokeCreate(u8 no, f32 x, f32 y, f32 z, u16 mode) {
    CarEffectWork *work = bumperBalloonCars_smokeObj->data;
    CarEffect *effect;
    s16 model;
    s16 i;

    for (i = 0; i < SMOKE_MAX; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != SMOKE_MAX) {
        effect = &work->effect[i];
        model = HmfSprData[effect->sprite].model;
        effect->pos.x = x;
        effect->pos.y = y;
        effect->pos.z = z;
        effect->velY = 2.0f;
        effect->alpha = 255;
        work->mode[i] = mode;
        effect->unk02 = 1;
        HmfSprAlphaSet(effect->sprite, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->sprite].frameNo = 0;
        Hu3DModelPosSet(model, x, y, z);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        Hu3DModelCameraSet(model, 1);
    }
}

// Unused in the game: names of the parts of the traffic light
const char bumperBalloonCars_signTexName3[] = "signl_3x_DEF";
const char bumperBalloonCars_signTexName2[] = "signl_2x_DEF";
const char bumperBalloonCars_signTexName1[] = "signl_1x_DEF";

/* the traffic light at the start */
void bumperBalloonCars_SignMain(omObjData *obj) {
    MgCarActor *sign = &bumperBalloonCars_actors[ACTOR_SIGN];
    s16 i;

    switch ((u16)bumperBalloonCars_signStep) {
        case SIGN_DOWN:
            HuAudFXPlay(0x4A3);
            obj->trans.y -= 6.0f;
            sign->workF[0] += 0.02;
            if (obj->trans.y <= 360.0f) {
                obj->trans.y = 360.0f;
                bumperBalloonCars_signStep = SIGN_COUNT;
            }
            Hu3DModelScaleSet(obj->model[1], sign->workF[0], 0.0f, sign->workF[0]);
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            break;
        case SIGN_COUNT:
            obj->trans.y = sign->workS[0] * 0.1f + obj->trans.y;
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelScaleSet(obj->model[1], SHADOW_SCALE, 0.0f, SHADOW_SCALE);
            HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
            if (sign->work[1] == 0) {
                if (++sign->workS[0] > 10) {
                    sign->work[1] ^= 1;
                }
            } else {
                if (--sign->workS[0] < -10) {
                    sign->work[1] ^= 1;
                }
            }
            if (sign->work[0] == 0) {
                for (i = 0; i < 3; i++) {
                    HmfAnimFlagSet(bumperBalloonCars_signTex[i], HMFANIM_ATTR_STOP, 0);
                }
            } else if (sign->work[0] == 30) {
                HuAudFXPlay(0x2D9);
            } else if (sign->work[0] == 60) {
                HuAudFXPlay(0x2D9);
            } else if (sign->work[0] == 90) {
                bumperBalloonCars_stateRequest = 1;
                HuAudFXPlay(0x2DA);
                PlayMusic(28);
            }
            sign->work[0]++;
            if (bumperBalloonCars_state == GAME_PLAY) {
                bumperBalloonCars_signStep = SIGN_UP;
                sign->work[0] = 0;
            }
            break;
        case SIGN_WAIT:
            sign->work[0]++;
            if (sign->work[0] >= 10) {
                bumperBalloonCars_signStep = SIGN_UP;
            }
            break;
        case SIGN_UP:
            obj->trans.y += 15.0f;
            sign->workF[0] -= 0.05f;
            if (sign->workF[0] <= 0.0f) {
                sign->workF[0] = 0.0f;
                obj->trans.y = 900.0f;
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelScaleSet(obj->model[1], sign->workF[0], 0.0f, sign->workF[0]);
            break;
    }
}

// Loads the traffic light.
void bumperBalloonCars_SignInit(omObjData *obj) {
    MgCarActor *sign = &bumperBalloonCars_actors[ACTOR_SIGN];
    s16 i;

    obj->model[0] = ModelRead3(0x190006, 0x2A9);
    for (i = 0; i < 3; i++) {
        bumperBalloonCars_signTexData[i] = DataRead(bumperBalloonCars_signFiles[i] | 0x190000);
        bumperBalloonCars_signTex[i] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, bumperBalloonCars_signTexData[i], 0, bumperBalloonCars_signTexNames[i]);
        HmfAnimFlagSet(bumperBalloonCars_signTex[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HuMemMemoryFreePerm(bumperBalloonCars_signTexData[i]);
    }
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 600.0f;
    obj->trans.z = 0.0f;
    obj->rot.y = 15.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.7f, 0.0f, 0.7f);
    sign->workF[0] = 0.7f;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    bumperBalloonCars_signStep = SIGN_DOWN;
    obj->func = bumperBalloonCars_SignMain;
}

// Adds the traffic light.
void bumperBalloonCars_SignCreate(void) {
    bumperBalloonCars_actors[ACTOR_SIGN].obj = omAddObj(600, 2, 1, -1, bumperBalloonCars_SignInit);
}

// Step: waits for the end.
void bumperBalloonCars_TimerEndWait(omObjData *obj) {
    if (bumperBalloonCars_waitTimer > 0) {
        bumperBalloonCars_waitTimer--;
        if (bumperBalloonCars_waitTimer == 0) {
            bumperBalloonCars_waitTimer = 0;
            bumperBalloonCars_stateRequest = 1;
        } else if (bumperBalloonCars_waitTimer == 10) {
            HuAudFXFadeOutAll(40);
        }
    }
}

// Step: waits for the finish message.
void bumperBalloonCars_TimerFinishWait(omObjData *obj) {
    if (bumperBalloonCars_waitTimer > 0) {
        bumperBalloonCars_waitTimer--;
        if (bumperBalloonCars_waitTimer == 165) {
            GMesTimerEnd();
        }
    }
    if (GMesStatGet() == 0) {
        bumperBalloonCars_stateRequest = 1;
        obj->func = bumperBalloonCars_TimerEndWait;
        if (bumperBalloonCars_outNum != 0) {
            if (bumperBalloonCars_outNum >= 3) {
                PlayMusic(81);
                bumperBalloonCars_waitTimer = 120;
            } else {
                PlayMusic(82);
                bumperBalloonCars_waitTimer = 168;
            }
        } else {
            PlayMusic(82);
            bumperBalloonCars_waitTimer = 168;
        }
    }
}

// Stores the places of the players, 0 for the winner. If nobody is out, all get the last place.
void bumperBalloonCars_ResultSet(void) {
    MgCarActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &bumperBalloonCars_actors[i];
        if (actor->obj == NULL) {
            continue;
        }
        obj = actor->obj;
        if (obj->work[3] == 0) {
            if (bumperBalloonCars_outNum == 0) {
                gPlayers[obj->work[0]].coins_mg_bonus = 3;
            } else {
                gPlayers[obj->work[0]].coins_mg_bonus = 0;
            }
        } else {
            gPlayers[obj->work[0]].coins_mg_bonus = obj->work[3] - 4 + bumperBalloonCars_outNum;
        }
    }
}

// Step: counts the time down and the players who are out. Ends when three are out.
void bumperBalloonCars_TimerMain(omObjData *obj) {
    MgCarActor *actor;
    s16 i;

    bumperBalloonCars_outNum = 0;
    for (i = 0; i < 4; i++) {
        actor = &bumperBalloonCars_actors[i];
        if (actor->obj != NULL && actor->work[1] != 0) {
            bumperBalloonCars_outNum++;
        }
    }
    if (bumperBalloonCars_outNum >= 3) {
        bumperBalloonCars_stateRequest = 1;
        GMesTimerEnd();
        GMesCreate(GMES_MES_FINISH_A);
        bumperBalloonCars_ResultSet();
        obj->func = bumperBalloonCars_TimerFinishWait;
        bumperBalloonCars_waitTimer = 180;
        HuAudSeqFadeOut(40);
    } else if (bumperBalloonCars_waitTimer > 0) {
        bumperBalloonCars_waitTimer--;
        GMesTimerValueSet((bumperBalloonCars_waitTimer + 29) / 30);
    } else {
        bumperBalloonCars_ResultSet();
        obj->func = bumperBalloonCars_TimerFinishWait;
        bumperBalloonCars_stateRequest = 1;
        GMesTimerValueSet(0);
        bumperBalloonCars_waitTimer = 180;
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
    }
}

// Step: starts the clock.
void bumperBalloonCars_TimerStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    bumperBalloonCars_waitTimer = 901;
    obj->func = bumperBalloonCars_TimerMain;
}

// Step: waits for the start message.
void bumperBalloonCars_TimerStartWait(omObjData *obj) {
    if (bumperBalloonCars_state == GAME_START_MESSAGE) {
        if (bumperBalloonCars_waitTimer == 0) {
            GMesCreate(GMES_MES_START_A);
            bumperBalloonCars_waitTimer++;
        }
        if (GMesStatGet() == 0) {
            bumperBalloonCars_stateRequest = 1;
            bumperBalloonCars_waitTimer = 0;
            obj->func = bumperBalloonCars_TimerStart;
        }
    }
}

/* bursting balloons */
void bumperBalloonCars_BurstMain(omObjData *obj) {
    CarEffectWork *work = obj->data;
    CarEffect *effect;
    u16 model;
    s16 i;

    for (i = 0; i < BURST_MAX; i++) {
        if (work->mode[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->sprite].model;
            switch (work->mode[i]) {
                case 1:
                    break;
                case 2:
                    effect->pos.y += effect->velY;
                    effect->velY += 0.3f;
                    Hu3DModelPosSet(model, effect->pos.x, effect->pos.y, effect->pos.z);
                    break;
            }
            HmfSprAlphaSet(effect->sprite, effect->alpha);
            if (HmfModelData[(s16)model].attr & 4) {
                work->mode[i] = 0;
            }
        }
    }
}

// Loads the effect of a bursting balloon.
void bumperBalloonCars_BurstInit(omObjData *obj) {
    CarEffectWork *work = obj->data = HuMemAllocTag(sizeof(CarEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x190013);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemMemoryFreePerm(data);
    for (i = 0; i < BURST_MAX; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 255);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        work->mode[i] = 0;
    }
    obj->func = bumperBalloonCars_BurstMain;
}

// Adds the effect object.
void bumperBalloonCars_BurstCreateObj(void) {
    bumperBalloonCars_burstObj = omAddObj(600, 0, 0, -1, bumperBalloonCars_BurstInit);
}

// Starts the cloud of a bursting balloon. It takes a smoke puff instead of the picture of the burst, because it
// uses the wrong object (a mistake in the game).
void bumperBalloonCars_BurstCreate(u8 no, f32 x, f32 y, f32 z, u16 mode) {
    CarEffectWork *work = bumperBalloonCars_smokeObj->data;
    CarEffect *effect;
    s16 model;
    s16 i;

    for (i = 0; i < BURST_MAX; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != BURST_MAX) {
        effect = &work->effect[i];
        model = HmfSprData[effect->sprite].model;
        effect->pos.x = x;
        effect->pos.y = y;
        effect->pos.z = z;
        effect->velY = 2.0f;
        effect->alpha = 255;
        work->mode[i] = mode;
        effect->unk02 = 1;
        HmfSprAlphaSet(effect->sprite, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->sprite].frameNo = 0;
        Hu3DModelPosSet(model, x, y, z);
        Hu3DModelScaleSet(model, 3.0f, 3.0f, 3.0f);
        Hu3DModelCameraSet(model, 1);
        HuAudFXPlay(0x14F);
    }
}

/* moves a car: driving, being pushed away, or flying off after its balloon burst */
void bumperBalloonCars_CarMove(omObjData *obj) {
    MgCarActor *actor = &bumperBalloonCars_actors[obj->work[0]];
    BalloonCar *car = &bumperBalloonCars_cars[obj->work[0]];
    f32 x;
    f32 z;
    f32 height;
    s16 rise;

    if (actor->work[1] == 0) {
        if (actor->work[0] == 0) {
            car->spin = 0.0f;
            if (bumperBalloonCars_state >= GAME_RESULT) {
                obj->rot.y = ST_WRAP360(obj->rot.y - 15.0f);
                if (actor->work[5] == 0) {
                    x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f;
                    z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f;
                    bumperBalloonCars_SmokeCreate(obj->work[0], x, obj->trans.y, z, 2);
                    actor->work[5]++;
                } else if (actor->work[5] == 2) {
                    actor->work[5] = 0;
                } else {
                    actor->work[5]++;
                }
                car->count++;
                if (bumperBalloonCars_state != GAME_LEAVE) {
                    if (bumperBalloonCars_outNum < 3) {
                        if (bumperBalloonCars_waitTimer == 167) {
                            car->forwardSe = HuAudFXPlayPlayerChecked(0x155, obj->work[0]);
                        }
                    } else {
                        if (bumperBalloonCars_waitTimer == 119) {
                            car->forwardSe = HuAudFXPlayPlayerChecked(0x155, obj->work[0]);
                        }
                    }
                } else if (car->forwardSe != -1) {
                    HuAudFXStop(car->forwardSe);
                    car->forwardSe = -1;
                }
            } else if (bumperBalloonCars_state == GAME_PLAY) {
                obj->trans.x = sindf(obj->rot.y) * car->speed + obj->trans.x;
                obj->trans.z = cosdf(obj->rot.y) * car->speed + obj->trans.z;
            }
        } else {
            obj->rot.y = ST_WRAP360(obj->rot.y + actor->work[0] * car->spin);
            if (car->speed != 0.0f) {
                car->speed = car->pushSpeed + (f32)actor->work[0] * 0.1 * ((f32)actor->work[0] * 0.1) * 4.0 - 18.0;
                if (car->speed <= 0.0f) {
                    car->speed = 0.0f;
                    actor->work[0] = 0;
                }
                obj->trans.x -= sindf(car->pushDir) * car->speed;
                obj->trans.z -= cosdf(car->pushDir) * car->speed;
                rise = actor->work[0] - 17;
                if (car->pushSpeed > 14.0f || car->pushSpeed < -14.0f) {
                    if (rise < 0) {
                        obj->trans.y -= (rise * 0.6f) * car->pushSpeed * (rise * 0.6f);
                    } else {
                        obj->trans.y += (rise * 0.45f) * car->pushSpeed * (rise * 0.45f);
                    }
                    if (obj->trans.y < 0.0f) {
                        obj->trans.y = 0.0f;
                    }
                } else {
                    obj->trans.y = 0.0f;
                }
            }
        }
    } else if (car->burst >= 3) {
        if (actor->work[3] == 0) {
            if (car->count == 0) {
                if (car->forwardSe != -1) {
                    HuAudFXStop(car->forwardSe);
                    car->forwardSe = -1;
                }
                if (car->backSe != -1) {
                    HuAudFXStop(car->backSe);
                    car->backSe = -1;
                }
                CharFXPlayPlayer(0x111, obj->work[0]);
                HuAudFXPlayPlayerChecked(0x154, obj->work[0]);
                car->count++;
            } else if (car->count < 100) {
                car->count++;
            }
            obj->rot.x = ST_WRAP360(obj->rot.x + 30.0f);
            obj->rot.y = ST_WRAP360(obj->rot.y + 30.0f);
            obj->trans.x = sindf(car->pushDir) * 30.0f + obj->trans.x;
            height = actor->workS[0] * 2.0f;
            obj->trans.y = kmc_sqrtf(height * height) + obj->trans.y;
            obj->trans.z = cosdf(car->pushDir) * 30.0f + obj->trans.z;
            actor->workS[0]--;
            if (actor->work[5] == 0) {
                x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
                z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
                bumperBalloonCars_SmokeCreate(obj->work[0], x, obj->trans.y, z, 2);
                actor->work[5]++;
            } else if (actor->work[5] == 2) {
                actor->work[5] = 0;
            } else {
                actor->work[5]++;
            }
        }
        if (obj->trans.y >= 900.0f) {
            actor->work[3] = 1;
            obj->trans.y = 900.0f;
        }
    }
}

/* steering */
void bumperBalloonCars_CarSteer(omObjData *obj) {
    Vec from;
    Vec to;
    Vec polar;

    if (bumperBalloonCars_cars[obj->work[0]].speed == 0.0f) {
        if (HuPadStkX[PLAYER_PORT(obj)] > 0.0f) {
            obj->rot.y -= 7.0f;
        } else if (HuPadStkX[PLAYER_PORT(obj)] < 0.0f) {
            obj->rot.y += 7.0f;
        }
    } else {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        to.x = HuPadStkX[PLAYER_PORT(obj)];
        to.y = 0.0f;
        to.z = HuPadStkY[PLAYER_PORT(obj)];
        bumperBalloonCars_VecToPolar(&from, &to, &polar);
        if (polar.z > 30.0f && polar.z < 84.0f) {
            obj->rot.y -= 7.0f;
        } else if (polar.z > 276.0f && polar.z < 330.0f) {
            obj->rot.y += 7.0f;
        } else if (polar.z > 96.0f && polar.z < 150.0f) {
            obj->rot.y += 7.0f;
        } else if (polar.z > 210.0f && polar.z < 264.0f) {
            obj->rot.y -= 7.0f;
        }
    }
    if (obj->rot.y > 360.0f) {
        obj->rot.y -= 360.0f;
    } else if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
}

/* driving forwards and backwards */
void bumperBalloonCars_CarDrive(omObjData *obj) {
    MgCarActor *actor = &bumperBalloonCars_actors[obj->work[0]];
    BalloonCar *car = &bumperBalloonCars_cars[obj->work[0]];
    f32 x;
    f32 z;

    if (HuPadStkY[PLAYER_PORT(obj)] > 20) {
        car->speed = 18.0f;
        if (actor->work[2] == 0) {
            x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            bumperBalloonCars_SmokeCreate(obj->work[0], x, obj->trans.y, z, 2);
            actor->work[2]++;
        } else if (actor->work[2] == 2) {
            actor->work[2] = 0;
        } else {
            actor->work[2]++;
        }
        if (car->forwardSe == -1) {
            if (car->backSe != -1) {
                HuAudFXStop(car->backSe);
                car->backSe = -1;
            }
            car->forwardSe = HuAudFXPlayPlayerChecked(0x152, obj->work[0]);
        }
    } else if (HuPadStkY[PLAYER_PORT(obj)] < -20) {
        car->speed = -18.0f;
        if (actor->work[2] == 0) {
            x = obj->trans.x - sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            z = obj->trans.z - cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            bumperBalloonCars_SmokeCreate(obj->work[0], x, obj->trans.y, z, 2);
            actor->work[2]++;
        } else if (actor->work[2] == 2) {
            actor->work[2] = 0;
        } else {
            actor->work[2]++;
        }
        if (car->backSe == -1) {
            if (car->forwardSe != -1) {
                HuAudFXStop(car->forwardSe);
                car->forwardSe = -1;
            }
            car->backSe = HuAudFXPlayPlayerChecked(0x150, obj->work[0]);
        }
    } else {
        car->speed = 0.0f;
        actor->work[2] = 0;
        if (car->forwardSe != -1) {
            HuAudFXStop(car->forwardSe);
            car->forwardSe = -1;
        }
        if (car->backSe != -1) {
            HuAudFXStop(car->backSe);
            car->backSe = -1;
        }
    }
    obj->trans.y = 0.0f;
}

// Computer: drives at a car ahead, else at the nearest car, else at random. The steering uses the direction to
// the car checked last, not to the chosen one (a mistake in the game).
void bumperBalloonCars_ComMain(MgCarActor *actor) {
    omObjData *obj = actor->obj;
    MgCarActor *otherActor;
    omObjData *other;
    BalloonCar *car;
    Vec from;
    Vec to;
    Vec polar;
    Vec front;
    Vec any;
    s16 anyNo = 5;
    s16 frontNo = 5;
    s16 i;
    u8 chance;
    f32 diff;

    HuPadBtn[PLAYER_PORT(obj)] = 0;
    HuPadBtnDown[PLAYER_PORT(obj)] = 0;
    if (actor->comTimer != 0 && actor->work[0] == 0 && actor->work[6] == 0) {
        HuPadStkX[PLAYER_PORT(obj)] = bumperBalloonCars_comStickX[obj->work[0]];
        HuPadStkY[PLAYER_PORT(obj)] = bumperBalloonCars_comStickY[obj->work[0]];
    } else {
        HuPadStkX[PLAYER_PORT(obj)] = 0;
        HuPadStkY[PLAYER_PORT(obj)] = 0;
        bumperBalloonCars_comStickX[obj->work[0]] = 0;
        bumperBalloonCars_comStickY[obj->work[0]] = 0;
    }
    if (actor->work[0] == 0 && actor->work[6] == 0) {
        car = &bumperBalloonCars_cars[obj->work[0]];
        front.x = 5000.0f;
        any.x = 5000.0f;
        from.x = obj->trans.x;
        from.y = 0.0f;
        from.z = obj->trans.z;
        for (i = 0; i < 4; i++) {
            otherActor = &bumperBalloonCars_actors[i];
            other = otherActor->obj;
            if (other == NULL) {
                continue;
            }
            if (other->work[0] == obj->work[0]) {
                continue;
            }
            if (otherActor->work[1] != 0) {
                continue;
            }
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            bumperBalloonCars_VecToPolar(&from, &to, &polar);
            if (polar.z < ST_WRAP360(obj->rot.y + car->aimRange) && ST_WRAP360(obj->rot.y - car->aimRange) < polar.z) {
                if (polar.x < front.x) {
                    front.x = polar.x;
                    front.z = polar.z;
                    front.y = polar.y;
                    frontNo = i;
                }
            } else {
                if (polar.x < any.x) {
                    any.x = polar.x;
                    any.z = polar.z;
                    any.y = polar.y;
                    anyNo = i;
                }
            }
        }
        if (bumperBalloonCars_startTimer > 0 || actor->workS[2] == 1) {
            if (actor->comTimer == 0) {
                chance = rand8() % 10;
                if (chance < car->mistakes / 2) {
                    HuPadStkY[PLAYER_PORT(obj)] = -70;
                } else {
                    HuPadStkY[PLAYER_PORT(obj)] = 70;
                }
                bumperBalloonCars_comStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                if ((rand8() & 1) == 0) {
                    HuPadStkX[PLAYER_PORT(obj)] = -70;
                } else {
                    HuPadStkX[PLAYER_PORT(obj)] = 70;
                }
                bumperBalloonCars_comStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = 10;
            } else {
                actor->comTimer--;
            }
            actor->workS[2] = 0;
        } else if (frontNo != 5) {
            if (actor->comTimer == 0) {
                HuPadStkY[PLAYER_PORT(obj)] = 70;
                bumperBalloonCars_comStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                if (obj->rot.y >= 90.0f && obj->rot.y <= 270.0f) {
                    if (ST_WRAP360(obj->rot.y - polar.z) > 180.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    }
                } else {
                    if (ST_WRAP360(obj->rot.y - polar.z) > 180.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    }
                }
                bumperBalloonCars_comStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = 30;
            } else {
                actor->comTimer--;
            }
            diff = obj->rot.y - polar.z;
            if (diff < 15.0f) {
                if (diff > -15.0f) {
                    bumperBalloonCars_comStickX[obj->work[0]] = 0;
                    HuPadStkX[PLAYER_PORT(obj)] = 0;
                }
            }
        } else if (anyNo != 5) {
            if (actor->comTimer == 0) {
                chance = rand8() % 10;
                if (chance < car->mistakes / 2) {
                    HuPadStkY[PLAYER_PORT(obj)] = -70;
                } else if (chance > car->mistakes / 2 && chance < car->mistakes) {
                    HuPadStkY[PLAYER_PORT(obj)] = 0;
                } else {
                    HuPadStkY[PLAYER_PORT(obj)] = 70;
                }
                bumperBalloonCars_comStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                if (obj->rot.y >= 90.0f && obj->rot.y <= 270.0f) {
                    if (ST_WRAP360(obj->rot.y - polar.z) > 180.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    }
                } else {
                    if (ST_WRAP360(obj->rot.y - polar.z) > 180.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    }
                }
                bumperBalloonCars_comStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = 30;
            } else {
                actor->comTimer--;
            }
            diff = obj->rot.y - polar.z;
            if (diff < 15.0f) {
                if (diff > -15.0f) {
                    bumperBalloonCars_comStickX[obj->work[0]] = 0;
                    HuPadStkX[PLAYER_PORT(obj)] = 0;
                }
            }
        } else {
            if (actor->comTimer == 0) {
                chance = rand8() % 10;
                if (chance < car->mistakes) {
                    HuPadStkY[PLAYER_PORT(obj)] = -70;
                } else if (chance > car->mistakes / 2 && chance < car->mistakes) {
                    HuPadStkY[PLAYER_PORT(obj)] = 0;
                } else {
                    HuPadStkY[PLAYER_PORT(obj)] = 70;
                }
                bumperBalloonCars_comStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                if ((rand8() & 1) == 0) {
                    HuPadStkX[PLAYER_PORT(obj)] = -70;
                } else {
                    HuPadStkX[PLAYER_PORT(obj)] = 70;
                }
                bumperBalloonCars_comStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = 30;
            } else {
                actor->comTimer--;
            }
        }
    } else {
        actor->comTimer = 0;
    }
}

// Runs a car each frame.
void bumperBalloonCars_CarMain(omObjData *obj) {
    MgCarActor *actor = &bumperBalloonCars_actors[obj->work[0]];
    BalloonCar *car = &bumperBalloonCars_cars[obj->work[0]];
    f32 x;
    f32 y;
    f32 z;

    switch (bumperBalloonCars_state) {
        case GAME_PLAY:
            if (actor->work[0] == 0 && actor->work[1] == 0) {
                if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
                    bumperBalloonCars_ComMain(actor);
                }
                bumperBalloonCars_CarDrive(obj);
                bumperBalloonCars_CarSteer(obj);
                break;
            }
        case GAME_FINISH_MESSAGE:
            if (car->forwardSe != -1) {
                HuAudFXStop(car->forwardSe);
                car->forwardSe = -1;
            }
            if (car->backSe != -1) {
                HuAudFXStop(car->backSe);
                car->backSe = -1;
            }
            break;
    }
    bumperBalloonCars_CarMove(obj);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    if (actor->work[1] == 0) {
        Hu3DModelScaleSet(obj->model[1], SHADOW_SCALE, obj->scale.y, SHADOW_SCALE);
    } else if (actor->work[4] * 0.06f < SHADOW_SCALE) {
        Hu3DModelScaleSet(obj->model[1], SHADOW_SCALE - actor->work[4] * 0.06f, obj->scale.y, SHADOW_SCALE - actor->work[4] * 0.06f);
        actor->work[4]++;
        if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > FENCE_RADIUS * FENCE_RADIUS) {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    } else {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    if (actor->work[1] == 1) {
        if (car->burst == 2) {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            bumperBalloonCars_burstX = sindf(obj->rot.y + 180.0f) * 92.875f + obj->trans.x;
            bumperBalloonCars_burstY = obj->trans.y + 64.3175f;
            bumperBalloonCars_burstZ = cosdf(obj->rot.y + 180.0f) * 92.875f + obj->trans.z;
            bumperBalloonCars_BurstCreate(obj->work[0], bumperBalloonCars_burstX, bumperBalloonCars_burstY, bumperBalloonCars_burstZ, 2);
            car->burst++;
        } else if (car->burst < 2) {
            if (car->burst == 0) {
                Hu3DModelScaleSet(obj->model[3], 1.5f, 1.5f, 1.5f);
            } else {
                Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
            }
            x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 92.875f;
            y = obj->trans.y + 64.3175f;
            z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 92.875f;
            Hu3DModelPosSet(obj->model[3], x, y, z);
            car->burst++;
        }
    } else {
        x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 92.875f;
        y = obj->trans.y + 64.3175f;
        z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 92.875f;
        Hu3DModelPosSet(obj->model[3], x, y, z);
    }
    if (actor->work[0] != 0) {
        actor->work[0]--;
    } else {
        actor->work[0] = 0;
    }
    if (actor->work[0] == 1 && (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
        actor->work[6] = (u8)(rand8() % 10) + car->wait;
    }
    if (actor->work[6] != 0) {
        actor->work[6]--;
    } else {
        actor->work[6] = 0;
    }
    if (actor->workS[3] > 0) {
        omVibrate(obj->work[0], 2, 2, 20);
        actor->workS[3]--;
    } else {
        actor->workS[3] = 0;
    }
    actor->x = obj->trans.x;
    actor->y = obj->trans.y;
    actor->z = obj->trans.z;
    if (actor->work[3] != 0) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Loads a car and its driver.
void bumperBalloonCars_CarInit(omObjData *obj) {
    BalloonCar *car = &bumperBalloonCars_cars[obj->work[0]];
    u8 no = obj->work[0];
    u8 character = gPlayers[no].character;
    void *data;
    f32 x;
    f32 y;
    f32 z;
    u8 start;

    obj->model[0] = ModelRead3(bumperBalloonCars_carFiles[character] | 0x190000, 0x299);
    obj->model[2] = ModelRead3(0x190009, 0x299);
    obj->model[3] = ModelRead3(0x19000C, 0x289);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    data = DataRead(bumperBalloonCars_balloonFiles[character] | 0x190000);
    bumperBalloonCars_balloonTex = HmfAnimCreate(HmfModelData[obj->model[3]].hmf, data, 0, "baln_tex_mario_00_DEF");
    HmfAnimFlagSet(bumperBalloonCars_balloonTex, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelDynamicFree(obj->model[3]);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    start = rand8() & 3;
    while (bumperBalloonCars_isStartUsed[start] != 0) {
        start = rand8() & 3;
    }
    bumperBalloonCars_isStartUsed[start] = 1;
    obj->trans.x = bumperBalloonCars_startPos[start][0];
    obj->trans.y = bumperBalloonCars_startPos[start][1];
    obj->trans.z = bumperBalloonCars_startPos[start][2];
    obj->rot.y = bumperBalloonCars_startPos[start][3];
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], SHADOW_SCALE, obj->scale.y, SHADOW_SCALE);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 92.875f;
    y = obj->trans.y + 64.3175f;
    z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 92.875f;
    Hu3DModelPosSet(obj->model[3], x, y, z);
    Hu3DModelRotSet(obj->model[3], x, y, z);
    x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 92.875f;
    y = obj->trans.y + 64.3175f;
    z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 92.875f;
    Hu3DModelPosSet(obj->model[3], x, y, z);
    Hu3DModelRotSet(obj->model[3], x, y, z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    obj->func = bumperBalloonCars_CarMain;
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        switch (gPlayers[obj->work[0]].cpu_difficulty) {
            case 0:
                car->aimRange = 30.0f;
                car->mistakes = 4;
                car->wait = 20;
                break;
            case 1:
                car->aimRange = 45.0f;
                car->mistakes = 2;
                car->wait = 10;
                break;
            case 2:
                car->aimRange = 60.0f;
                car->mistakes = 1;
                car->wait = 0;
                break;
            default:
                car->aimRange = 75.0f;
                car->mistakes = 1;
                car->wait = 0;
                break;
        }
    }
}

static inline u8 GetCarPlayerNo(s16 no) {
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

// Adds the cars.
void bumperBalloonCars_CarCreate(void) {
    omObjData *obj;
    MgCarActor *actor;
    s16 i;

    for (i = 0; i < 4; i++) {
        s32 no = i;

        actor = &bumperBalloonCars_actors[no];
        obj = omAddObj(100, 4, 0, -1, bumperBalloonCars_CarInit);
        obj->work[0] = GetCarPlayerNo(no);
        actor->obj = obj;
        MgPlayerNum++;
    }
}

// Leaves the minigame.
void bumperBalloonCars_ExitOverlay(omObjData *obj) {
    osViBlack(0);
    omOvlReturnEx(1);
}

// Waits for the end of the fade.
void bumperBalloonCars_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = bumperBalloonCars_ExitOverlay;
    }
}

// Waits for the end and starts the fade.
void bumperBalloonCars_ExitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = bumperBalloonCars_ExitWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

/* finds the cars that touch each other */
void bumperBalloonCars_CarHitCheck(void) {
    MgCarActor *actor;
    MgCarActor *otherActor;
    omObjData *obj;
    omObjData *other;
    BalloonCar *car;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        actor = &bumperBalloonCars_actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &bumperBalloonCars_cars[obj->work[0]];
        for (j = 0; j < 4; j++) {
            car->hit[j] = 0;
        }
        if (actor->work[0] < 16) {
            for (j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                otherActor = &bumperBalloonCars_actors[j];
                if (otherActor->obj != NULL && otherActor->work[1] == 0) {
                    other = otherActor->obj;
                    from.x = obj->trans.x;
                    from.y = 0.0f;
                    from.z = obj->trans.z;
                    to.x = other->trans.x;
                    to.y = 0.0f;
                    to.z = other->trans.z;
                    bumperBalloonCars_VecToPolar(&from, &to, &polar);
                    if (polar.x < 112.5f) {
                        if (car->forwardSe != -1) {
                            HuAudFXStop(car->forwardSe);
                            car->forwardSe = -1;
                        }
                        if (car->backSe != -1) {
                            HuAudFXStop(car->backSe);
                            car->backSe = -1;
                        }
                        HuAudFXPlayPlayerChecked(0x151, obj->work[0]);
                        if (actor->work[0] == 0) {
                            actor->work[0] = 20;
                            actor->workS[2] = 1;
                        }
                        car->hit[j] = 1;
                        continue;
                    }
                }
                car->hit[j] = 0;
            }
        }
    }
}

/* finds the cars that touch the fence */
void bumperBalloonCars_FenceHitCheck(void) {
    MgCarActor *actor;
    omObjData *obj;
    BalloonCar *car;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &bumperBalloonCars_actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &bumperBalloonCars_cars[obj->work[0]];
        if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > FENCE_RADIUS * FENCE_RADIUS) {
            if (car->forwardSe != -1) {
                HuAudFXStop(car->forwardSe);
                car->forwardSe = -1;
            }
            if (car->backSe != -1) {
                HuAudFXStop(car->backSe);
                car->backSe = -1;
            }
            HuAudFXPlayPlayerChecked(0x156, obj->work[0]);
            car->hit[4] = 1;
            if (actor->work[0] == 0) {
                actor->work[0] = 20;
            }
        } else {
            car->hit[4] = 0;
        }
    }
}

/* works out where the cars are pushed */
void bumperBalloonCars_CarPushCalc(void) {
    MgCarActor *actor;
    MgCarActor *other;
    omObjData *obj;
    BalloonCar *car;
    BalloonCar *otherCar;
    Vec from;
    Vec to;
    Vec polar;
    f32 turn;
    f32 diff;
    u16 hitNum;
    s32 facing;
    s32 above;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        hitNum = 0;
        facing = 0;
        actor = &bumperBalloonCars_actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &bumperBalloonCars_cars[obj->work[0]];
        for (j = 0; j < 4; j++) {
            if (car->hit[j] == 0) {
                continue;
            }
            other = &bumperBalloonCars_actors[j];
            otherCar = &bumperBalloonCars_cars[other->obj->work[0]];
            car->oldSpeed = car->speed;
            if (car->speed == 0.0f) {
                car->speed = 13.0f;
            } else if (otherCar->speed == 0.0f) {
                car->speed = 15.0f;
            }
            car->pushSpeed = kmc_sqrtf(car->speed * car->speed);
            car->oldPushDir = car->pushDir;
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = other->x;
            to.y = 0.0f;
            to.z = other->z;
            bumperBalloonCars_VecToPolar(&from, &to, &polar);
            if (hitNum == 0) {
                car->pushDir = polar.z;
                if (polar.z == 0.0f) {
                    facing = 1;
                }
            } else {
                if (polar.z == 0.0f) {
                    facing = 1;
                }
                car->pushDir = ST_WRAP360((car->pushDir + polar.z) / 2.0f);
            }
            hitNum++;
            if (car->oldSpeed == 0.0f) {
                turn = polar.z - obj->rot.y;
                diff = kmc_sqrtf(turn * turn);
                if (((diff >= 0.0f) & (diff < 36.5f)) || ((diff >= 90.0f) & (diff < 145.5f)) ||
                    ((diff >= 180.0f) & (diff < 214.5f)) || ((diff >= 270.0f) & (diff < 323.5f))) {
                    car->spin = 1.0f;
                } else {
                    car->spin = -1.0f;
                }
            }
        }
        if (hitNum != 0 && car->pushDir < 180.0f) {
            above = car->pushDir > 90.0f;
            if (facing & above) {
                car->pushDir = ST_WRAP360(car->pushDir + 180.0f);
            }
        }
        if (car->hit[4] != 0) {
            car->pushSpeed = kmc_sqrtf(car->speed * car->speed);
            car->pushDir = bumperBalloonCars_AngleGet(obj->trans.x, obj->trans.z);
            obj->trans.x = sindf(car->pushDir) * (FENCE_RADIUS - 1.0);
            obj->trans.z = cosdf(car->pushDir) * (FENCE_RADIUS - 1.0);
        }
    }
}

/* finds the balloons that burst, and gives places to the players that lost */
void bumperBalloonCars_BalloonHitCheck(void) {
    MgCarActor *actor;
    MgCarActor *otherActor;
    omObjData *obj;
    omObjData *other;
    BalloonCar *car;
    Vec from;
    Vec to;
    Vec polar;
    u16 lost[4];
    u16 rank = 0;
    u16 lostNum = 0;
    s16 i;
    s16 j;
    u8 no;

    for (i = 0; i < 4; i++) {
        lost[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        actor = &bumperBalloonCars_actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &bumperBalloonCars_cars[obj->work[0]];
        for (j = 0; j < 4; j++) {
            if (i == j) {
                continue;
            }
            otherActor = &bumperBalloonCars_actors[j];
            if (otherActor->obj != NULL && otherActor->work[1] == 0 && actor->work[1] == 0) {
                other = otherActor->obj;
                from.x = sindf(obj->rot.y) * -90.0f + obj->trans.x;
                from.y = 0.0f;
                from.z = cosdf(obj->rot.y) * -90.0f + obj->trans.z;
                to.x = sindf(other->rot.y) * 70.0f + other->trans.x;
                to.y = 0.0f;
                to.z = cosdf(other->rot.y) * 70.0f + other->trans.z;
                bumperBalloonCars_VecToPolar(&from, &to, &polar);
                if (polar.x < 56.25f) {
                    if (!(gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
                        actor->workS[3] = 15;
                    }
                    actor->workS[0] = 30;
                    actor->work[1] = 1;
                    car->pushDir = obj->rot.y;
                    lostNum++;
                    lost[i] = 1;
                }
            }
        }
    }
    while (lostNum != 0) {
        no = rand8() & 3;
        if (lost[no] == 1) {
            otherActor = &bumperBalloonCars_actors[no];
            other = otherActor->obj;
            other->work[3] = 4 - bumperBalloonCars_outNum - rank;
            lostNum--;
            rank++;
            lost[no] = 0;
        }
    }
}

// Updates the state of the game.
void bumperBalloonCars_StateUpdate(void) {
    bumperBalloonCars_state += bumperBalloonCars_stateRequest;
    bumperBalloonCars_stateRequest = 0;
}

// Runs the game each frame.
void bumperBalloonCars_Main(omObjData *obj) {
    bumperBalloonCars_StateUpdate();
    if (bumperBalloonCars_state == GAME_LEAVE) {
        InitFadeOut(0, 20);
        obj->func = bumperBalloonCars_ExitWait;
        return;
    }
    if (bumperBalloonCars_state == GAME_PLAY) {
        bumperBalloonCars_BalloonHitCheck();
    }
    bumperBalloonCars_FenceHitCheck();
    bumperBalloonCars_CarHitCheck();
    bumperBalloonCars_CarPushCalc();
    if (bumperBalloonCars_startTimer > 0) {
        bumperBalloonCars_startTimer--;
    } else {
        bumperBalloonCars_startTimer = 0;
    }
}

// Sets the start values of the cars.
void bumperBalloonCars_CarWorkInit(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        bumperBalloonCars_cars[i].pushDir = 0.0f;
        bumperBalloonCars_cars[i].oldPushDir = 0.0f;
        bumperBalloonCars_cars[i].spin = 0.0f;
        bumperBalloonCars_cars[i].speed = 0.0f;
        bumperBalloonCars_cars[i].pushSpeed = 0.0f;
        bumperBalloonCars_cars[i].oldSpeed = 0.0f;
        bumperBalloonCars_cars[i].aimRange = 0.0f;
        bumperBalloonCars_cars[i].mistakes = 0;
        bumperBalloonCars_cars[i].wait = 0;
        bumperBalloonCars_cars[i].count = 0;
        bumperBalloonCars_cars[i].burst = 0;
        bumperBalloonCars_cars[i].forwardSe = -1;
        bumperBalloonCars_cars[i].backSe = -1;
        bumperBalloonCars_cars[i].unk34 = 0.0f;
        bumperBalloonCars_cars[i].unk38 = 0.0f;
        for (j = 0; j < 5; j++) {
            bumperBalloonCars_cars[i].hit[j] = 0;
        }
    }
}

// Sets the start values of the game.
void bumperBalloonCars_MainInit(omObjData *obj) {
    s16 i;

    bumperBalloonCars_ActorInit();
    bumperBalloonCars_AnimInit();
    bumperBalloonCars_CarWorkInit();
    bumperBalloonCars_state = GAME_SIGN;
    bumperBalloonCars_SignCreate();
    omAddObj(600, 0, 0, -1, bumperBalloonCars_TimerStartWait);
    bumperBalloonCars_waitTimer = 0;
    bumperBalloonCars_startTimer = 10;
    bumperBalloonCars_stateRequest = 0;
    for (i = 0; i < 4; i++) {
        bumperBalloonCars_isStartUsed[i] = 0;
    }
    bumperBalloonCars_StageCreate();
    bumperBalloonCars_CarCreate();
    bumperBalloonCars_SmokeCreateObj();
    bumperBalloonCars_BurstCreateObj();
    bumperBalloonCars_ForegroundCreate();
    InitFadeIn(0, 16);
    obj->func = bumperBalloonCars_Main;
    omAddObj(50, 0, 0, -1, bumperBalloonCars_CameraInit);
}

const s16 bumperBalloonCars_abcText[] = { 0x8260, 0x8261, 0x8262, 0 }; // "ABC"

// Creates all objects.
void bumperBalloonCars_Init(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(70);
    omInitObjMan(50, 0);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 22.386f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 22.386f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, bumperBalloonCars_MainInit);
    omAddObj(1000, 0, 0, -1, bumperBalloonCars_ExitCheck);
    GMesPreload(bumperBalloonCars_abcText, 0);
    GMesPreload(bumperBalloonCars_abcText, 1);
}

// Angle of a direction.
f32 bumperBalloonCars_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

// Arc tangent.
f32 bumperBalloonCars_Atan(f32 x) {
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

// Distance (x) and direction (z) from one point to another. The y of the result is not set.
void bumperBalloonCars_VecToPolar(Vec *from, Vec *to, Vec *out) {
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
            yaw = bumperBalloonCars_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = bumperBalloonCars_Atan(d.y / len) * 57.29577951308232;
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

// Clears the actors.
void bumperBalloonCars_ActorInit(void) {
    MgCarActor *actor = bumperBalloonCars_actors;
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 50; i++, actor++) {
        actor->obj = NULL;
        actor->sprite = 0;
        actor->x = 0.0f;
        actor->y = 0.0f;
        actor->z = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->work[0] = 0;
        actor->work[1] = 0;
        actor->work[2] = 0;
        actor->work[3] = 0;
        actor->work[4] = 0;
        actor->work[5] = 0;
        actor->work[6] = 0;
        actor->comTimer = 0;
        actor->workS[0] = 0;
        actor->workS[1] = 0;
        actor->workS[2] = 0;
        actor->workS[3] = 0;
        actor->workF[0] = 0;
        actor->workF[1] = 0;
        actor->workF[2] = 0;
        actor->workF[3] = 0;
        actor->unk2C = 0;
        for (j = 0; j < 2; j++) {
            actor->unk20[j] = 0;
            actor->unk24[j] = 0;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                actor->unk30[j][k] = 0.0f;
            }
        }
    }
}

// Clears the numbers of the pictures.
void bumperBalloonCars_AnimInit(void) {
    s16 *anim = bumperBalloonCars_anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
