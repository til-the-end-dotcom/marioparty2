/*
 * Magnet Carta, two against two: the game itself.
 * Four cars with magnets pull things into the area of their team: small ones count 1, middle ones 5, the big one 10.
 * What hangs on a magnet makes the car slower. 30 seconds, or until nothing is left.
 * magnetCarta_Phase: phases of the game. Objects: backdrop, foreground, traffic light, cars, the three kinds of things,
 * smoke, glow and scores. magnetCarta_HitCheck and magnetCarta_WallCheck look for what touches.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/careffect.h"
#include "game/hmfman.h"
#include "game/mgactor.h"
#include "game/mgobj.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_20.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define SHADOW_SCALE 1.5f
#define PLAYER_PORT(obj) gPlayers[(obj)->work[0]].port
#define ACTOR_SCORE 30
#define ACTOR_SIGN 40
#define ACTOR_BACKDROP 45
#define ACTOR_FOREGROUND 46 // the bottom of the picture again, in front of the cars
#define ACTOR_BIG 4
#define ACTOR_MIDDLE 5
#define ACTOR_SMALL 9
#define ACTOR_MAX 14
#define HIT_MAX 18
#define TARGET_NONE 14
#define TARGET_GOAL 99
#define UPDATE_SPIN_SE(obj, car)                                               \
    do {                                                                       \
        (car)->count++;                                                        \
        if (magnetCarta_Phase != MAGNET_GAME_EXIT) {                              \
            if (magnetCarta_Timer == 167) {                        \
                (car)->forwardSe = HuAudFXPlayPlayerChecked(0x24A, (obj)->work[0]); \
            }                                                                  \
        } else if ((car)->forwardSe != -1) {                                   \
            HuAudFXStop((car)->forwardSe);                             \
            (car)->forwardSe = -1;                                             \
        }                                                                      \
    } while (0)

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

/* magnetCarta_Phase: phases of the game */
enum { MAGNET_GAME_INTRO, MAGNET_GAME_START, MAGNET_GAME_DRIVE, MAGNET_GAME_FINISH, MAGNET_GAME_RESULT, MAGNET_GAME_EXIT };

/* magnetCarta_SignalState: what the traffic light does */
enum { SIGN_COME_DOWN, SIGN_SWING, SIGN_WAIT, SIGN_GO_UP };

/* MagnetCar.hit: what touches the other thing */
enum { HIT_NONE, HIT_CAR, HIT_PULLED };

/* movement of a car or of a thing that the magnets pull */
typedef struct MagnetCar {
    /* 0x00 */ f32 pushDir;
    /* 0x04 */ f32 oldPushDir;
    /* 0x08 */ f32 spin;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 pushSpeed;
    /* 0x14 */ f32 oldSpeed;
    /* 0x18 */ f32 weight;
    /* 0x1C */ u16 hit[18];
    /* 0x40 */ u16 wall;
    /* 0x42 */ u16 count;
    /* 0x44 */ s16 forwardSe;
    /* 0x46 */ s16 backSe;
    /* 0x48 */ f32 aimRange;
    /* 0x4C */ u8 backRate; // chance out of 10 that a computer player without a target drives back
    /* 0x4D */ u8 wait;
} MagnetCar; // sizeof 0x50

typedef struct MagnetPlace {
    /* 0x00 */ f32 radius;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 angle;
} MagnetPlace; // sizeof 0x10

typedef struct MagnetPost {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} MagnetPost; // sizeof 0x8

extern omObjData *magnetCarta_GlowObj;
extern omObjData *magnetCarta_SmokeObj;
extern s16 magnetCarta_Timer;
extern HuSprRes *magnetCarta_ForegroundPicture;
extern const s16 magnetCarta_StartText[];
extern u16 magnetCarta_CharacterFiles[];
extern MagnetPost magnetCarta_Posts[];
extern s16 magnetCarta_CarFiles[];
extern s16 magnetCarta_StartPos1[][4];
extern s16 magnetCarta_StartPos2[][4];
extern s16 magnetCarta_BigItemPos[][4];
extern MagnetPlace magnetCarta_ItemPlaces[][9];
extern u16 magnetCarta_SignalFiles[];
extern char *magnetCarta_SignalNames[];
extern MagnetCar magnetCarta_Cars[];
extern s16 magnetCarta_ScoreAnim[];
extern s8 magnetCarta_ComStickY[];
extern s8 magnetCarta_ComStickX[];
extern s32 magnetCarta_ForegroundModel;
extern s8 magnetCarta_IsStart1Used[];
extern s8 magnetCarta_Score2Shown;
extern u8 magnetCarta_Phase;
extern s16 magnetCarta_SignalAnim[];
extern s8 magnetCarta_IsPlaceUsed[];
extern s8 magnetCarta_Score2;
extern void *magnetCarta_SignalData[];
extern s8 magnetCarta_Score1;
extern s8 magnetCarta_Team1Num;
extern s8 magnetCarta_IsPushed;
extern s16 magnetCarta_SignalState;
extern s16 magnetCarta_UnusedB4; // only set
extern u8 magnetCarta_PhaseStep; // is added to the phase at the end of the frame
extern u8 magnetCarta_Layout;
extern s8 magnetCarta_IsStart2Used[];
extern s8 magnetCarta_Score1Shown;
extern s8 magnetCarta_Team2Num;

void magnetCarta_StageInit(void);
void magnetCarta_GameExit(omObjData *);
void magnetCarta_FadeOutWait(omObjData *obj);
f32 magnetCarta_Atan(f32 x, f32 z);
f32 magnetCarta_AtanRad(f32 x);
void magnetCarta_PolarGet(Vec *from, Vec *to, Vec *out);
void magnetCarta_ForegroundInit(omObjData *obj);
void magnetCarta_GlowInit(omObjData *obj);
void magnetCarta_SmokeInit(omObjData *obj);
void magnetCarta_SignalInit(omObjData *obj);
void magnetCarta_BackdropInit(omObjData *obj);
void magnetCarta_ScoreInit(omObjData *obj);
void magnetCarta_TimeMain(omObjData *obj);
void magnetCarta_BigItemInit(omObjData *obj);
void magnetCarta_GameInit(omObjData *obj);
void magnetCarta_StopCheck(omObjData *obj);
void magnetCarta_CarMove(omObjData *);
void magnetCarta_CarSteer(omObjData *);
void magnetCarta_CarDrive(omObjData *);
void magnetCarta_ComMain(MgCarActor *);
void magnetCarta_GlowAdd(u8, f32, f32, f32, u16, MgCarActor *);
void magnetCarta_OvlEntry(void);
void magnetCarta_CameraInit(omObjData *);
void magnetCarta_BackdropMain(omObjData *obj);
void magnetCarta_ForegroundDraw(Gfx **gfxp, s32, s32);
void magnetCarta_ForegroundWait(omObjData *);
void magnetCarta_ScoreMain(omObjData *obj);
void magnetCarta_GlowMain(omObjData *obj);
void magnetCarta_SmokeMain(omObjData *obj);
void magnetCarta_SignalMain(omObjData *obj);
void magnetCarta_EndWait(omObjData *obj);
void magnetCarta_FinishWait(omObjData *obj);
void magnetCarta_TimeStart(omObjData *obj);
void magnetCarta_StartWait(omObjData *obj);
void magnetCarta_BigItemMain(omObjData *obj);
void magnetCarta_MiddleItemMain(omObjData *obj);
void magnetCarta_MiddleItemInit(omObjData *obj);
void magnetCarta_SmallItemMain(omObjData *obj);
void magnetCarta_SmallItemInit(omObjData *obj);
void magnetCarta_CarMain(omObjData *obj);
void magnetCarta_CarInit(omObjData *obj);
void magnetCarta_GameMain(omObjData *obj);

// Starts the minigame.
void magnetCarta_OvlEntry(void) {
    magnetCarta_StageInit();
}

// Sets the start positions of both cameras.
void magnetCarta_CameraInit(omObjData *obj) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 3037.9253f;
        CRotM[i].x = 317.74857f;
        CRotM[i].y = 0;
        CRotM[i].z = 0;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 52.65f;
        CenterM[i].z = -82.55f;
    }
}

// Keeps the backdrop in the middle of the screen.
void magnetCarta_BackdropMain(omObjData *obj) {
    SprPosSet(magnetCarta_Actors[ACTOR_BACKDROP].sprite, 0, 160, 120);
}

/* the picture of the whole room */
void magnetCarta_BackdropInit(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[ACTOR_BACKDROP];
    MgObjWork *work;

    magnetCarta_Anims[0] = espFileLoad(0x300000);
    actor->sprite = SprCreate(1, 0);
    SprAttrReset(actor->sprite, 0, -1);
    SprScaleSet(actor->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(actor->sprite, 0, magnetCarta_Anims[0], 0);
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
    obj->func = magnetCarta_BackdropMain;
}

// Adds the backdrop.
void magnetCarta_BackdropCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    magnetCarta_Actors[ACTOR_BACKDROP].obj = omAddObj(10, 2, 0, -1, magnetCarta_BackdropInit);
}

// Draws the coins at the bottom of the picture again, in front of the cars.
void magnetCarta_ForegroundDraw(Gfx **gfxp, s32 camera, s32 layer) {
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
    gDPLoadTLUT_pal256(gfx++, magnetCarta_ForegroundPicture->palette);
    for (i = 0; i < 80; i += 4) {
        gDPLoadTextureTile(gfx++, magnetCarta_ForegroundPicture->firstPixels, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, i, 319, i + 3, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 160) << 2, 320 << 2, (i + 164) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// The foreground does not change.
void magnetCarta_ForegroundWait(omObjData *obj) {
}

// Loads the foreground.
void magnetCarta_ForegroundInit(omObjData *obj) {
    s32 model;

    magnetCarta_Anims[1] = espFileLoad(0x300001);
    magnetCarta_ForegroundPicture = SprAnimGet(magnetCarta_Anims[1]);
    obj->func = magnetCarta_ForegroundWait;
    model = Hu3DHookFuncCreate(0, magnetCarta_ForegroundDraw, 2);
    Hu3DModelCameraSet(model, 1);
    magnetCarta_ForegroundModel = model;
}

// Adds the foreground.
void magnetCarta_ForegroundCreate(void) {
    magnetCarta_Actors[ACTOR_FOREGROUND].obj = omAddObj(300, 0, 0, -1, magnetCarta_ForegroundInit);
}

/* counts the scores up and shows them */
void magnetCarta_ScoreMain(omObjData *obj) {
    s16 i;
    u8 tens;
    u8 ones;

    if (magnetCarta_Score1Shown != magnetCarta_Score1) {
        HuAudFXPlay(9);
        magnetCarta_Score1Shown++;
    }
    if (magnetCarta_Score2Shown != magnetCarta_Score2) {
        HuAudFXPlay(9);
        magnetCarta_Score2Shown++;
    }
    tens = magnetCarta_Score1Shown / 10;
    ones = magnetCarta_Score1Shown - tens * 10;
    HmfAnimFrameSet(magnetCarta_ScoreAnim[0], tens);
    HmfAnimFrameSet(magnetCarta_ScoreAnim[1], ones);
    tens = magnetCarta_Score2Shown / 10;
    ones = magnetCarta_Score2Shown - tens * 10;
    HmfAnimFrameSet(magnetCarta_ScoreAnim[2], tens);
    HmfAnimFrameSet(magnetCarta_ScoreAnim[3], ones);
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x, -10.0f, obj->trans.z);
    }
}

// Loads the four displays of the score.
void magnetCarta_ScoreInit(omObjData *obj) {
    u16 files[4] = {6, 7, 8, 9};
    void *data;
    s16 anim;
    s16 i;

    data = DataRead(0x300005);
    for (i = 0; i < 4; i++) {
        obj->model[i] = ModelRead3(files[i] | 0x300000, 0xA9);
        magnetCarta_ScoreAnim[i] = anim = HmfAnimCreate(HmfModelData[obj->model[i]].hmf, data, 0, "score_DEF");
        Hu3DModelRemakeStatic(obj->model[i]);
        HmfAnimFlagSet(anim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HmfAnimFrameSet(magnetCarta_ScoreAnim[i], 0);
        Hu3DModelDynamicFree(obj->model[i]);
    }
    HuMemMemoryFreePerm(data);
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = -5.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.07f;
    for (i = 0; i < 4; i++) {
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelCameraSet(obj->model[i], 1);
    }
    obj->func = magnetCarta_ScoreMain;
}

// Adds the displays of the score.
void magnetCarta_ScoreCreate(void) {
    omObjData *obj = omAddObj(500, 4, 1, -1, magnetCarta_ScoreInit);

    obj->work[0] = 30;
    magnetCarta_Actors[ACTOR_SCORE].obj = obj;
}

/* the light around things that a team has won */
void magnetCarta_GlowMain(omObjData *obj) {
    CarEffectWork *work = obj->data;
    CarEffect *effect;
    omObjData *owner;
    u16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (work->mode[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->sprite].model;
            switch (work->mode[i]) {
            case 1:
                break;
            case 2:
                owner = magnetCarta_Actors[effect->owner].obj;
                Hu3DModelPosSet(model, owner->trans.x, owner->trans.y + 60.0f, owner->trans.z);
                if (owner->scale.x <= 0.0f) {
                    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelScaleSet(model, 5.0f, 10.0f, 5.0f);
                }
                break;
            }
            HmfSprAlphaSet(effect->sprite, effect->alpha);
            if (HmfModelData[(s16)model].attr & 4) {
                work->mode[i] = 0;
            }
        }
    }
}

// Loads the pictures of the light.
void magnetCarta_GlowInit(omObjData *obj) {
    CarEffectWork *work = obj->data = HuMemAllocTag(sizeof(CarEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x30000A);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemMemoryFreePerm(data);
    for (i = 0; i < 20; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 63);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HOLD, 0);
        work->mode[i] = 0;
    }
    obj->func = magnetCarta_GlowMain;
}

// Adds the object of the light.
void magnetCarta_GlowCreate(void) {
    magnetCarta_GlowObj = omAddObj(600, 0, 0, -1, magnetCarta_GlowInit);
}

/* start a light around a thing */
void magnetCarta_GlowAdd(u8 no, f32 x, f32 y, f32 z, u16 mode, MgCarActor *actor) {
    CarEffectWork *work = magnetCarta_GlowObj->data;
    CarEffect *effect;
    omObjData *owner;
    s16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != 20) {
        effect = &work->effect[i];
        model = HmfSprData[effect->sprite].model;
        owner = actor->obj;
        effect->pos.x = owner->trans.x;
        effect->pos.y = owner->trans.y;
        effect->pos.z = owner->trans.z;
        effect->velY = 2.0f;
        effect->alpha = 255;
        work->mode[i] = mode;
        effect->unk02 = 1;
        effect->owner = owner->work[0];
        HmfSprAlphaSet(effect->sprite, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->sprite].frameNo = 0;
        Hu3DModelPosSet(model, owner->trans.x, owner->trans.y, owner->trans.z);
        Hu3DModelScaleSet(model, 5.0f, 10.0f, 5.0f);
        Hu3DModelCameraSet(model, 1);
    }
}

/* smoke of the cars */
void magnetCarta_SmokeMain(omObjData *obj) {
    CarEffectWork *work = obj->data;
    CarEffect *effect;
    u16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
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

// Loads the pictures of the smoke.
void magnetCarta_SmokeInit(omObjData *obj) {
    CarEffectWork *work = obj->data = HuMemAllocTag(sizeof(CarEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x40001C);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemMemoryFreePerm(data);
    for (i = 0; i < 20; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 190);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        work->mode[i] = 0;
    }
    obj->func = magnetCarta_SmokeMain;
}

// Adds the object of the smoke.
void magnetCarta_SmokeCreate(void) {
    magnetCarta_SmokeObj = omAddObj(600, 0, 0, -1, magnetCarta_SmokeInit);
}

/* start a cloud of smoke */
void magnetCarta_SmokeAdd(u8 no, f32 x, f32 y, f32 z, u16 mode) {
    CarEffectWork *work = magnetCarta_SmokeObj->data;
    CarEffect *effect;
    s16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != 20) {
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

const char magnetCarta_SignalName3[] = "signl_3x_DEF";
const char magnetCarta_SignalName2[] = "signl_2x_DEF";
const char magnetCarta_SignalName1[] = "signl_1x_DEF";
const char magnetCarta_SignalName0[] = "";

/* the traffic light at the start */
void magnetCarta_SignalMain(omObjData *obj) {
    MgCarActor *sign = &magnetCarta_Actors[ACTOR_SIGN];
    s16 i;

    switch ((u16)magnetCarta_SignalState) {
    case SIGN_COME_DOWN:
        obj->trans.y -= 6.0f;
        sign->workF[0] += 0.02;
        PlayMusic(29);
        if (obj->trans.y <= 360.0f) {
            obj->trans.y = 360.0f;
            magnetCarta_SignalState = SIGN_SWING;
        }
        Hu3DModelScaleSet(obj->model[1], sign->workF[0], 0.0f, sign->workF[0]);
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        break;
    case SIGN_SWING:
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
                HmfAnimFlagSet(magnetCarta_SignalAnim[i], HMFANIM_ATTR_STOP, 0);
            }
        } else if (sign->work[0] == 30) {
            HuAudFXPlay(0x2D9);
        } else if (sign->work[0] == 60) {
            HuAudFXPlay(0x2D9);
        } else if (sign->work[0] == 90) {
            magnetCarta_PhaseStep = 1;
            HuAudFXPlay(0x2DA);
        }
        sign->work[0]++;
        if (magnetCarta_Phase == MAGNET_GAME_DRIVE) {
            magnetCarta_SignalState = SIGN_GO_UP;
            sign->work[0] = 0;
        }
        break;
    case SIGN_WAIT:
        sign->work[0]++;
        if (sign->work[0] >= 10) {
            magnetCarta_SignalState = SIGN_GO_UP;
        }
        break;
    case SIGN_GO_UP:
        obj->trans.y += 20.0f;
        sign->workF[0] -= 0.05f;
        if (sign->workF[0] <= 0.0f) {
            sign->workF[0] = 0.0f;
            obj->trans.y = 1500.0f;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], sign->workF[0], 0.0f, sign->workF[0]);
        break;
    }
}

// Loads the traffic light and its texture animations.
void magnetCarta_SignalInit(omObjData *obj) {
    MgCarActor *sign = &magnetCarta_Actors[ACTOR_SIGN];
    s16 i;

    obj->model[0] = ModelRead3(0x190006, 0x2A9);
    for (i = 0; i < 3; i++) {
        magnetCarta_SignalData[i] = DataRead(magnetCarta_SignalFiles[i] | 0x190000);
        magnetCarta_SignalAnim[i] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, magnetCarta_SignalData[i], 0, magnetCarta_SignalNames[i]);
        HmfAnimFlagSet(magnetCarta_SignalAnim[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HuMemMemoryFreePerm(magnetCarta_SignalData[i]);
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
    magnetCarta_SignalState = SIGN_COME_DOWN;
    obj->func = magnetCarta_SignalMain;
}

// Adds the traffic light.
void magnetCarta_SignalCreate(void) {
    magnetCarta_Actors[ACTOR_SIGN].obj = omAddObj(600, 2, 1, -1, magnetCarta_SignalInit);
}

/* gives the players the coins of their team */
void magnetCarta_CoinGive(void) {
    MgCarActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL) {
            continue;
        }
        obj = actor->obj;
        if (obj->work[3] == 0) {
            gPlayers[obj->work[0]].coins_mg = magnetCarta_Score2;
        } else {
            gPlayers[obj->work[0]].coins_mg = magnetCarta_Score1;
        }
    }
}

/* wait, then leave */
void magnetCarta_EndWait(omObjData *obj) {
    if (magnetCarta_Timer > 0) {
        magnetCarta_Timer--;
        if (magnetCarta_Timer == 0) {
            magnetCarta_Timer = 0;
            magnetCarta_PhaseStep = 1;
        } else if (magnetCarta_Timer == 10) {
            HuAudFXFadeOutAll(40);
        }
    }
}

/* wait for the text "finish", then play the music of the result */
void magnetCarta_FinishWait(omObjData *obj) {
    if (_CheckFlag(FLAG_COASTER) != 0) {
        if (magnetCarta_Timer > 0) {
            magnetCarta_Timer--;
            if (magnetCarta_Timer == 165) {
                GMesTimerEnd();
            }
            if (magnetCarta_Timer <= 120) {
                magnetCarta_Timer = 0;
                magnetCarta_PhaseStep = 2;
            }
        }
        return;
    }
    if (magnetCarta_Timer > 0) {
        magnetCarta_Timer--;
        if (magnetCarta_Timer == 165) {
            GMesTimerEnd();
        }
    }
    if (GMesStatGet() == 0) {
        magnetCarta_PhaseStep = 1;
        obj->func = magnetCarta_EndWait;
        if (magnetCarta_Score1Shown != 0 || magnetCarta_Score2Shown != 0) {
            PlayMusic(82);
            magnetCarta_Timer = 168;
        } else {
            PlayMusic(86);
            magnetCarta_Timer = 132;
        }
    }
}

/* returns whether there are things left that no team has won */
static inline s16 IsAnyLeft(void) {
    MgCarActor *actor;
    s32 left = 0;
    s16 i;

    for (i = ACTOR_BIG; i < ACTOR_MAX; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj != NULL && actor->work[1] == 0) {
            left = 1;
            break;
        }
    }
    return left;
}

/* count the time down */
void magnetCarta_TimeMain(omObjData *obj) {
    if (IsAnyLeft() == 0) {
        magnetCarta_PhaseStep = 1;
        GMesTimerEnd();
        GMesCreate(GMES_MES_FINISH_A);
        obj->func = magnetCarta_FinishWait;
        magnetCarta_Timer = 180;
        HuAudSeqFadeOut(40);
    } else if (magnetCarta_Timer > 0) {
        magnetCarta_Timer--;
        GMesTimerValueSet((magnetCarta_Timer + 29) / 30);
    } else {
        obj->func = magnetCarta_FinishWait;
        magnetCarta_PhaseStep = 1;
        GMesTimerValueSet(0);
        magnetCarta_Timer = 180;
        _CheckFlag(FLAG_COASTER);
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
    }
}

// Shows the clock and starts it.
void magnetCarta_TimeStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    magnetCarta_Timer = 901;
    obj->func = magnetCarta_TimeMain;
}

// Shows the start text and waits until it is gone.
void magnetCarta_StartWait(omObjData *obj) {
    if (magnetCarta_Phase == MAGNET_GAME_START) {
        if (magnetCarta_Timer == 0) {
            GMesCreate(GMES_MES_START_A);
            magnetCarta_Timer++;
        }
        if (GMesStatGet() == 0) {
            magnetCarta_PhaseStep = 1;
            magnetCarta_Timer = 0;
            obj->func = magnetCarta_TimeStart;
        }
    }
}

/* the biggest thing, worth 10 points */
void magnetCarta_BigItemMain(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    MgCarActor *otherActor;
    omObjData *owner;

    if (actor->work[1] == 0) {
        if (actor->work[3] == 1) {
            otherActor = &magnetCarta_Actors[actor->work[4]];
            owner = otherActor->obj;
            obj->trans.x = sindf(owner->rot.y) * 127.5f + owner->trans.x;
            obj->trans.z = cosdf(owner->rot.y) * 127.5f + owner->trans.z;
        }
    } else if (actor->work[1] == 1) {
        if (actor->work[2] == 0) {
            magnetCarta_GlowAdd(0, obj->trans.x, 0.0f, obj->trans.z, 2, actor);
            actor->work[2] = 3;
        }
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        if (car->pushSpeed <= 0.0f) {
            car->pushSpeed = 0.0f;
        } else {
            car->pushSpeed -= 1.0f;
        }
        if (obj->scale.x <= 0.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            actor->work[0] = 0;
            actor->work[1] = 2;
            if (obj->trans.x < 0.0f) {
                magnetCarta_Score1 += 10;
            } else {
                magnetCarta_Score2 += 10;
            }
        } else {
            obj->scale.x -= actor->workF[0];
            obj->scale.y -= actor->workF[0];
            obj->scale.z -= actor->workF[0];
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        }
        obj->trans.x -= sindf(car->pushDir + 180.0f) * car->pushSpeed;
        obj->trans.z = obj->trans.z - cosdf(car->pushDir + 180.0f) * car->pushSpeed + 10.0f;
    }
    actor->x = obj->trans.x;
    actor->y = obj->trans.y;
    actor->z = obj->trans.z;
}

// Loads the biggest thing.
void magnetCarta_BigItemInit(omObjData *obj) {
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];

    obj->model[0] = ModelRead3(0x300013, 0x2B9);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    obj->trans.x = magnetCarta_BigItemPos[magnetCarta_Layout][0];
    obj->trans.y = magnetCarta_BigItemPos[magnetCarta_Layout][1];
    obj->trans.z = magnetCarta_BigItemPos[magnetCarta_Layout][2];
    obj->rot.y = magnetCarta_BigItemPos[magnetCarta_Layout][3];
    obj->scale.x = obj->scale.y = obj->scale.z = 1.7f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], SHADOW_SCALE, obj->scale.y, SHADOW_SCALE);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    car->weight = 7.0f;
    obj->func = magnetCarta_BigItemMain;
}

// Adds the biggest thing.
void magnetCarta_BigItemCreate(void) {
    omObjData *obj = omAddObj(500, 2, 1, -1, magnetCarta_BigItemInit);

    obj->work[0] = 4;
    magnetCarta_Actors[ACTOR_BIG].obj = obj;
}

/* the middle things, worth 5 points */
void magnetCarta_MiddleItemMain(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    MgCarActor *otherActor;
    omObjData *owner;

    if (actor->work[1] == 0) {
        if (actor->work[3] == 1) {
            otherActor = &magnetCarta_Actors[actor->work[4]];
            owner = otherActor->obj;
            obj->trans.x = sindf(owner->rot.y) * 127.5f + owner->trans.x;
            obj->trans.z = cosdf(owner->rot.y) * 127.5f + owner->trans.z;
        }
    } else if (actor->work[1] == 1) {
        if (actor->work[2] == 0) {
            magnetCarta_GlowAdd(0, obj->trans.x, 0.0f, obj->trans.z, 2, actor);
            actor->work[2] = 3;
        }
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        if (car->pushSpeed <= 0.0f) {
            car->pushSpeed = 0.0f;
        } else {
            car->pushSpeed -= 1.0f;
        }
        if (obj->scale.x <= 0.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            actor->work[0] = 0;
            actor->work[1] = 2;
            if (obj->trans.x < 0.0f) {
                magnetCarta_Score1 += 5;
            } else {
                magnetCarta_Score2 += 5;
            }
        } else {
            obj->scale.x -= actor->workF[0];
            obj->scale.y -= actor->workF[0];
            obj->scale.z -= actor->workF[0];
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        }
        obj->trans.x -= sindf(car->pushDir + 180.0f) * car->pushSpeed;
        obj->trans.z = obj->trans.z - cosdf(car->pushDir + 180.0f) * car->pushSpeed + 10.0f;
    }
    actor->x = obj->trans.x;
    actor->y = obj->trans.y;
    actor->z = obj->trans.z;
}

// Loads a middle thing and picks a free place for it.
void magnetCarta_MiddleItemInit(omObjData *obj) {
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    u8 place;

    obj->model[0] = ModelRead3(0x300003, 0x2B9);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    place = rand8() % 9;
    while (magnetCarta_IsPlaceUsed[place] != 0) {
        place = rand8() % 9;
    }
    magnetCarta_IsPlaceUsed[place] = 1;
    obj->trans.x = sindf(magnetCarta_ItemPlaces[magnetCarta_Layout][place].angle) * magnetCarta_ItemPlaces[magnetCarta_Layout][place].radius;
    obj->trans.z = cosdf(magnetCarta_ItemPlaces[magnetCarta_Layout][place].angle) * magnetCarta_ItemPlaces[magnetCarta_Layout][place].radius;
    obj->trans.y = obj->rot.y = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.4f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.3f, obj->scale.y, 1.3f);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    car->weight = 5.0f;
    obj->func = magnetCarta_MiddleItemMain;
}

// Adds the middle things.
void magnetCarta_MiddleItemCreate(void) {
    MgCarActor *actor;
    omObjData *obj;
    s16 i;

    for (i = ACTOR_MIDDLE; i < ACTOR_SMALL; i++) {
        actor = &magnetCarta_Actors[i];
        obj = omAddObj(500, 2, 0, -1, magnetCarta_MiddleItemInit);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

/* the small things, worth 1 point */
void magnetCarta_SmallItemMain(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    MgCarActor *otherActor;
    omObjData *owner;

    if (actor->work[1] == 0) {
        if (actor->work[3] == 1) {
            otherActor = &magnetCarta_Actors[actor->work[4]];
            owner = otherActor->obj;
            obj->trans.x = sindf(owner->rot.y) * 127.5f + owner->trans.x;
            obj->trans.z = cosdf(owner->rot.y) * 127.5f + owner->trans.z;
        }
    } else if (actor->work[1] == 1) {
        if (actor->work[2] == 0) {
            magnetCarta_GlowAdd(0, obj->trans.x, 0.0f, obj->trans.z, 2, actor);
            actor->work[2] = 3;
        }
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        if (car->pushSpeed <= 0.0f) {
            car->pushSpeed = 0.0f;
        } else {
            car->pushSpeed -= 1.0f;
        }
        if (obj->scale.x <= 0.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            actor->work[0] = 0;
            actor->work[1] = 2;
            if (obj->trans.x < 0.0f) {
                magnetCarta_Score1 += 1;
            } else {
                magnetCarta_Score2 += 1;
            }
        } else {
            obj->scale.x -= actor->workF[0];
            obj->scale.y -= actor->workF[0];
            obj->scale.z -= actor->workF[0];
            Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        }
        obj->trans.x -= sindf(car->pushDir + 180.0f) * car->pushSpeed;
        obj->trans.z = obj->trans.z - cosdf(car->pushDir + 180.0f) * car->pushSpeed + 10.0f;
    }
    actor->x = obj->trans.x;
    actor->y = obj->trans.y;
    actor->z = obj->trans.z;
}

// Loads a small thing and picks a free place for it.
void magnetCarta_SmallItemInit(omObjData *obj) {
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    u8 place;

    obj->model[0] = ModelRead3(0x300004, 0x2B9);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    place = rand8() % 9;
    while (magnetCarta_IsPlaceUsed[place] != 0) {
        place = rand8() % 9;
    }
    magnetCarta_IsPlaceUsed[place] = 1;
    obj->trans.x = sindf(magnetCarta_ItemPlaces[magnetCarta_Layout][place].angle) * magnetCarta_ItemPlaces[magnetCarta_Layout][place].radius;
    obj->trans.z = cosdf(magnetCarta_ItemPlaces[magnetCarta_Layout][place].angle) * magnetCarta_ItemPlaces[magnetCarta_Layout][place].radius;
    obj->trans.y = 0.0f;
    obj->rot.y = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.2f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.2f, obj->scale.y, 1.2f);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    car->weight = 1.0f;
    obj->func = magnetCarta_SmallItemMain;
}

// Adds the small things.
void magnetCarta_SmallItemCreate(void) {
    MgCarActor *actor;
    omObjData *obj;
    s16 i;

    for (i = ACTOR_SMALL; i < ACTOR_MAX; i++) {
        actor = &magnetCarta_Actors[i];
        obj = omAddObj(500, 2, 0, -1, magnetCarta_SmallItemInit);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

/* moves a car: driving or being pushed away */
void magnetCarta_CarMove(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    MgCarActor *pulled;
    omObjData *other;
    f32 x;
    f32 z;

    if (actor->work[0] == 0) {
        car->spin = 0.0f;
        if (magnetCarta_Phase == MAGNET_GAME_RESULT) {
            if (actor->work[3] == 1) {
                pulled = &magnetCarta_Actors[actor->work[4]];
                actor->work[3] = 0;
                actor->work[4] = 0;
                pulled->work[3] = 0;
                pulled->work[4] = 0;
            }
            if (_CheckFlag(FLAG_COASTER) == 0) {
                if (obj->work[3] == 0) {
                    if (magnetCarta_Score2Shown != 0) {
                        obj->rot.y = ST_WRAP360(obj->rot.y - 15.0f);
                        if (actor->work[5] == 0) {
                            x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f;
                            z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f;
                            magnetCarta_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
                            actor->work[5]++;
                        } else if (actor->work[5] == 2) {
                            actor->work[5] = 0;
                        } else {
                            actor->work[5]++;
                        }
                        UPDATE_SPIN_SE(obj, car);
                    }
                } else if (magnetCarta_Score1Shown != 0) {
                    obj->rot.y = ST_WRAP360(obj->rot.y - 15.0f);
                    if (actor->work[5] == 0) {
                        x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f;
                        z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f;
                        magnetCarta_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
                        actor->work[5]++;
                    } else if (actor->work[5] == 2) {
                        actor->work[5] = 0;
                    } else {
                        actor->work[5]++;
                    }
                    UPDATE_SPIN_SE(obj, car);
                }
            }
        } else if (magnetCarta_Phase == MAGNET_GAME_DRIVE) {
            obj->trans.x = sindf(obj->rot.y) * car->speed + obj->trans.x;
            obj->trans.z = cosdf(obj->rot.y) * car->speed + obj->trans.z;
        } else if (magnetCarta_Phase == MAGNET_GAME_EXIT) {
            if (car->forwardSe != -1) {
                HuAudFXStop(car->forwardSe);
                car->forwardSe = -1;
            }
        }
    } else if (magnetCarta_Phase == MAGNET_GAME_DRIVE) {
        obj->rot.y = ST_WRAP360(obj->rot.y + actor->work[0] * car->spin);
        if (actor->work[3] == 1) {
            other = magnetCarta_Actors[actor->work[4]].obj;
            other->rot.y = ST_WRAP360(other->rot.y + actor->work[0] * car->spin);
        }
        if (car->speed != 0.0f) {
            car->speed = car->pushSpeed + (actor->work[0] * 0.1f) * (actor->work[0] * 0.1f) * 4.0f - 14.0f;
            if (car->speed <= 0.0f) {
                car->speed = 0.0f;
                actor->work[0] = 0;
            }
            obj->trans.x -= sindf(car->pushDir) * car->speed;
            obj->trans.z -= cosdf(car->pushDir) * car->speed;
        }
    }
}

/* steering; things that hang on the magnet make it slower */
void magnetCarta_CarSteer(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    s16 turn = 0;

    if (magnetCarta_Cars[obj->work[0]].speed == 0.0f) {
        if (HuPadStkX[PLAYER_PORT(obj)] > 0.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y - 6.0f);
            if (actor->work[3] == 1) {
                other = magnetCarta_Actors[actor->work[4]].obj;
                other->rot.y = ST_WRAP360(other->rot.y - 6.0f);
            }
            turn = 2;
        } else if (HuPadStkX[PLAYER_PORT(obj)] < 0.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y + 6.0f);
            if (actor->work[3] == 1) {
                other = magnetCarta_Actors[actor->work[4]].obj;
                other->rot.y = ST_WRAP360(other->rot.y + 6.0f);
            }
            turn = 1;
        }
    } else {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        to.x = HuPadStkX[PLAYER_PORT(obj)];
        to.y = 0.0f;
        to.z = HuPadStkY[PLAYER_PORT(obj)];
        magnetCarta_PolarGet(&from, &to, &polar);
        if (polar.z > 30.0f && polar.z < 84.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y - 6.0f);
            if (actor->work[3] == 1) {
                other = magnetCarta_Actors[actor->work[4]].obj;
                other->rot.y = ST_WRAP360(other->rot.y - 6.0f);
            }
            turn = 2;
        } else if (polar.z > 276.0f && polar.z < 330.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y + 6.0f);
            if (actor->work[3] == 1) {
                other = magnetCarta_Actors[actor->work[4]].obj;
                other->rot.y = ST_WRAP360(other->rot.y + 6.0f);
            }
            turn = 1;
        } else if (polar.z > 96.0f && polar.z < 150.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y + 6.0f);
            if (actor->work[3] == 1) {
                other = magnetCarta_Actors[actor->work[4]].obj;
                other->rot.y = ST_WRAP360(other->rot.y + 6.0f);
            }
            turn = 1;
        } else if (polar.z > 210.0f && polar.z < 264.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y - 6.0f);
            if (actor->work[3] == 1) {
                other = magnetCarta_Actors[actor->work[4]].obj;
                other->rot.y = ST_WRAP360(other->rot.y - 6.0f);
            }
            turn = 2;
        }
    }
    if (turn != 0) {
        switch (actor->work[4]) {
        case 4:
            switch (turn) {
            case 1:
                if (actor->work[3] == 1) {
                    obj->rot.y = ST_WRAP360(obj->rot.y - 3.5f);
                    other = magnetCarta_Actors[actor->work[4]].obj;
                    other->rot.y = ST_WRAP360(other->rot.y - 3.5f);
                }
                break;
            default:
                if (actor->work[3] == 1) {
                    obj->rot.y = ST_WRAP360(obj->rot.y + 3.5f);
                    other = magnetCarta_Actors[actor->work[4]].obj;
                    other->rot.y = ST_WRAP360(other->rot.y + 3.5f);
                }
                break;
            }
            break;
        case 5:
        case 6:
        case 7:
            switch (turn) {
            case 1:
                if (actor->work[3] == 1) {
                    obj->rot.y = ST_WRAP360(obj->rot.y - 2.5f);
                    other = magnetCarta_Actors[actor->work[4]].obj;
                    other->rot.y = ST_WRAP360(other->rot.y - 2.5f);
                }
                break;
            default:
                if (actor->work[3] == 1) {
                    obj->rot.y = ST_WRAP360(obj->rot.y + 2.5f);
                    other = magnetCarta_Actors[actor->work[4]].obj;
                    other->rot.y = ST_WRAP360(other->rot.y + 2.5f);
                }
                break;
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            switch (turn) {
            case 1:
                if (actor->work[3] == 1) {
                    obj->rot.y = ST_WRAP360(obj->rot.y - 1.0f);
                    other = magnetCarta_Actors[actor->work[4]].obj;
                    other->rot.y = ST_WRAP360(other->rot.y - 1.0f);
                }
                break;
            default:
                if (actor->work[3] == 1) {
                    obj->rot.y = ST_WRAP360(obj->rot.y + 1.0f);
                    other = magnetCarta_Actors[actor->work[4]].obj;
                    other->rot.y = ST_WRAP360(other->rot.y + 1.0f);
                }
                break;
            }
            break;
        }
    }
}

/* driving forwards and backwards; things that hang on the magnet make it slower */
void magnetCarta_CarDrive(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    f32 x;
    f32 z;

    if (HuPadStkY[PLAYER_PORT(obj)] > 20) {
        car->speed = 12.0f;
        if (actor->work[2] == 0) {
            x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            magnetCarta_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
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
            car->forwardSe = HuAudFXPlayPlayerChecked(0x243, obj->work[0]);
        }
    } else if (HuPadStkY[PLAYER_PORT(obj)] < -20) {
        car->speed = -12.0f;
        if (actor->work[2] == 0) {
            x = obj->trans.x - sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            z = obj->trans.z - cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            magnetCarta_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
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
            car->backSe = HuAudFXPlayPlayerChecked(0x244, obj->work[0]);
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
    if (actor->work[3] == 1 && car->speed != 0.0f) {
        switch (actor->work[4]) {
        case 4:
            if (car->speed > 0.0f) {
                car->speed -= 7.0f;
                if (car->forwardSe != -1) {
                    HuAudFXPitchSet(car->forwardSe, -600);
                }
            } else {
                car->speed += 7.0f;
                if (car->backSe != -1) {
                    HuAudFXPitchSet(car->backSe, 0);
                }
            }
            break;
        case 5:
        case 6:
        case 7:
            if (car->speed > 0.0f) {
                car->speed -= 5.0f;
                if (car->forwardSe != -1) {
                    HuAudFXPitchSet(car->forwardSe, -400);
                }
            } else {
                car->speed += 5.0f;
                // The original asks for the wrong sound and the wrong number here.
                if (car->forwardSe != -2) {
                    HuAudFXPitchSet(car->backSe, 200);
                }
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            if (car->speed > 0.0f) {
                car->speed -= 1.0f;
                if (car->forwardSe != -1) {
                    HuAudFXPitchSet(car->forwardSe, -200);
                }
            } else {
                car->speed += 1.0f;
                if (car->backSe != -1) {
                    HuAudFXPitchSet(car->backSe, 400);
                }
            }
            break;
        }
    } else {
        if (car->speed > 0.0f) {
            if (car->forwardSe != -1) {
                HuAudFXPitchSet(car->forwardSe, 0);
            }
        } else if (car->speed < 0.0f) {
            if (car->backSe != -1) {
                HuAudFXPitchSet(car->backSe, 600);
            }
        }
    }
}

/* computer players */
void magnetCarta_ComMain(MgCarActor *actor) {
    omObjData *obj = actor->obj;
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    MgCarActor *otherActor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    Vec near;
    s16 target = TARGET_NONE;
    s16 i;
    u8 chance;
    f32 diff;

    from.x = obj->trans.x;
    from.y = 0.0f;
    from.z = obj->trans.z;
    HuPadBtn[PLAYER_PORT(obj)] = 0;
    HuPadBtnDown[PLAYER_PORT(obj)] = 0;
    if (actor->comTimer != 0 && actor->work[0] == 0 && actor->work[6] == 0) {
        HuPadStkX[PLAYER_PORT(obj)] = magnetCarta_ComStickX[obj->work[0]];
        HuPadStkY[PLAYER_PORT(obj)] = magnetCarta_ComStickY[obj->work[0]];
    } else {
        HuPadStkX[PLAYER_PORT(obj)] = 0;
        HuPadStkY[PLAYER_PORT(obj)] = 0;
        magnetCarta_ComStickX[obj->work[0]] = 0;
        magnetCarta_ComStickY[obj->work[0]] = 0;
    }
    if (actor->work[0] == 0 && actor->work[6] == 0) {
        if (actor->work[3] == 0) {
            near.x = 5000.0f;
            for (i = ACTOR_BIG; i < ACTOR_MAX; i++) {
                otherActor = &magnetCarta_Actors[i];
                if (otherActor->obj == NULL || otherActor->work[1] != 0 || otherActor->work[3] != 0) {
                    continue;
                }
                other = otherActor->obj;
                to.x = other->trans.x;
                to.y = 0.0f;
                to.z = other->trans.z;
                magnetCarta_PolarGet(&from, &to, &polar);
                if (polar.x < near.x) {
                    near.x = polar.x;
                    near.z = polar.z;
                    near.y = polar.y;
                    target = i;
                }
            }
            if (target >= TARGET_NONE) {
                for (i = 0; i < 4; i++) {
                    otherActor = &magnetCarta_Actors[i];
                    if (otherActor->obj == NULL || otherActor->obj->work[0] == obj->work[0] ||
                        obj->work[3] == otherActor->obj->work[3] || otherActor->work[3] != 1) {
                        continue;
                    }
                    other = otherActor->obj;
                    to.x = other->trans.x;
                    to.y = 0.0f;
                    to.z = other->trans.z;
                    magnetCarta_PolarGet(&from, &to, &polar);
                    if (polar.x < near.x) {
                        near.x = polar.x;
                        near.z = polar.z;
                        near.y = polar.y;
                        target = i;
                    }
                }
            }
        } else {
            target = TARGET_GOAL;
        }
        if (actor->workS[2] == 1) {
            if (actor->comTimer == 0) {
                if (actor->work[3] == 0) {
                    HuPadStkY[PLAYER_PORT(obj)] = 0;
                    magnetCarta_ComStickY[obj->work[0]] = 0;
                    actor->comTimer = 20;
                }
                chance = rand8() & 1;
                if (chance == 0) {
                    HuPadStkX[PLAYER_PORT(obj)] = -70;
                } else if (chance == 1) {
                    HuPadStkX[PLAYER_PORT(obj)] = 70;
                }
                magnetCarta_ComStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = (rand8() % 3) * 12;
            } else {
                actor->workS[2] = 0;
                actor->comTimer--;
            }
        } else if (target < TARGET_NONE) {
            if (actor->comTimer == 0) {
                HuPadStkY[PLAYER_PORT(obj)] = 70;
                magnetCarta_ComStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                if (obj->rot.y >= 90.0f && obj->rot.y <= 270.0f) {
                    if (ST_WRAP360(obj->rot.y - near.z) > 180.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    }
                } else {
                    if (ST_WRAP360(obj->rot.y - near.z) > 180.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    }
                }
                magnetCarta_ComStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = 30;
            } else {
                actor->comTimer--;
            }
            diff = obj->rot.y - near.z;
            if (diff < 15.0f) {
                if (diff > -15.0f) {
                    magnetCarta_ComStickX[obj->work[0]] = 0;
                    HuPadStkX[PLAYER_PORT(obj)] = 0;
                }
            }
        } else if (target == TARGET_GOAL) {
            if (actor->comTimer == 0) {
                if (obj->work[3] == 0) {
                    if (obj->rot.y > 100.0f && obj->rot.y < 270.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    } else if (obj->rot.y > 80.0f || obj->rot.y >= 270.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    } else if (obj->rot.y >= 80.0f && obj->rot.y < 90.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    }
                    magnetCarta_ComStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                    rand8();
                    HuPadStkY[PLAYER_PORT(obj)] = 70;
                    magnetCarta_ComStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                    actor->comTimer = 100;
                } else {
                    if (obj->rot.y >= 90.0f && obj->rot.y < 260.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    } else if (obj->rot.y < 90.0f || obj->rot.y > 280.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    } else if (obj->rot.y > 270.0f && obj->rot.y <= 280.0f) {
                        HuPadStkX[PLAYER_PORT(obj)] = -70;
                    } else {
                        HuPadStkX[PLAYER_PORT(obj)] = 70;
                    }
                    magnetCarta_ComStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                    HuPadStkY[PLAYER_PORT(obj)] = 70;
                    magnetCarta_ComStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                    actor->comTimer = 100;
                }
            } else {
                actor->comTimer--;
            }
            if (obj->work[3] == 0) {
                if (obj->trans.z > 0.0f) {
                    if (obj->rot.y > 100.0f && obj->rot.y < 120.0f) {
                        magnetCarta_ComStickX[obj->work[0]] = 0;
                        HuPadStkX[PLAYER_PORT(obj)] = 0;
                    }
                } else {
                    if (obj->rot.y < 80.0f && obj->rot.y > 60.0f) {
                        magnetCarta_ComStickX[obj->work[0]] = 0;
                        HuPadStkX[PLAYER_PORT(obj)] = 0;
                    }
                }
            } else {
                if (obj->trans.z < 0.0f) {
                    if (obj->rot.y > 280.0f && obj->rot.y < 300.0f) {
                        magnetCarta_ComStickX[obj->work[0]] = 0;
                        HuPadStkX[PLAYER_PORT(obj)] = 0;
                    }
                } else {
                    if (obj->rot.y < 260.0f && obj->rot.y > 240.0f) {
                        magnetCarta_ComStickX[obj->work[0]] = 0;
                        HuPadStkX[PLAYER_PORT(obj)] = 0;
                    }
                }
            }
        } else if (actor->work[3] == 0) {
            if (actor->comTimer == 0) {
                chance = rand8() % 10;
                if (chance < car->backRate) {
                    HuPadStkY[PLAYER_PORT(obj)] = -70;
                } else if (chance > car->backRate / 2 && chance < car->backRate) {
                    HuPadStkY[PLAYER_PORT(obj)] = 0;
                } else {
                    HuPadStkY[PLAYER_PORT(obj)] = 70;
                }
                magnetCarta_ComStickY[obj->work[0]] = HuPadStkY[PLAYER_PORT(obj)];
                if ((rand8() & 1) == 0) {
                    HuPadStkX[PLAYER_PORT(obj)] = -70;
                } else {
                    HuPadStkX[PLAYER_PORT(obj)] = 70;
                }
                magnetCarta_ComStickX[obj->work[0]] = HuPadStkX[PLAYER_PORT(obj)];
                actor->comTimer = 30;
            } else {
                actor->comTimer--;
            }
        }
    } else {
        actor->comTimer = 0;
    }
}

/* one step of a car */
void magnetCarta_CarMain(omObjData *obj) {
    MgCarActor *actor = &magnetCarta_Actors[obj->work[0]];
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];

    switch (magnetCarta_Phase) {
    case MAGNET_GAME_DRIVE:
        if (actor->work[0] == 0 && actor->work[1] == 0) {
            if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
                magnetCarta_ComMain(actor);
            }
            magnetCarta_CarDrive(obj);
            magnetCarta_CarSteer(obj);
        }
        break;
    case MAGNET_GAME_FINISH:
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
    magnetCarta_CarMove(obj);
    if (actor->work[0] != 0) {
        actor->work[0]--;
    } else {
        actor->work[0] = 0;
    }
    if (actor->work[0] == 1 && (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
        actor->work[6] = (rand8() % 10) + car->wait;
    }
    if (actor->work[6] != 0) {
        actor->work[6]--;
    } else {
        actor->work[6] = 0;
    }
    actor->x = obj->trans.x;
    actor->y = obj->trans.y;
    actor->z = obj->trans.z;
}

/* make the car of a player */
void magnetCarta_CarInit(omObjData *obj) {
    MagnetCar *car = &magnetCarta_Cars[obj->work[0]];
    u8 no = obj->work[0];
    u8 start;

    obj->model[0] = ModelRead3(magnetCarta_CharacterFiles[gPlayers[no].character] | 0x300000, 0x2B9);
    obj->model[2] = ModelRead3(0x300002, 0x2B9);
    obj->model[3] = ModelRead3(magnetCarta_CarFiles[obj->work[3]] | 0x300000, 0x2B9);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    if (obj->work[3] == 0) {
        start = rand8() & 1;
        if (magnetCarta_IsStart1Used[start] == 0) {
            magnetCarta_IsStart1Used[start] = 1;
            obj->trans.x = magnetCarta_StartPos1[start][0];
            obj->trans.y = magnetCarta_StartPos1[start][1];
            obj->trans.z = magnetCarta_StartPos1[start][2];
            obj->rot.y = magnetCarta_StartPos1[start][3];
        } else if (start == 0) {
            magnetCarta_IsStart1Used[1] = 1;
            obj->trans.x = magnetCarta_StartPos1[1][0];
            obj->trans.y = magnetCarta_StartPos1[1][1];
            obj->trans.z = magnetCarta_StartPos1[1][2];
            obj->rot.y = magnetCarta_StartPos1[1][3];
        } else {
            magnetCarta_IsStart1Used[0] = 1;
            obj->trans.x = magnetCarta_StartPos1[0][0];
            obj->trans.y = magnetCarta_StartPos1[0][1];
            obj->trans.z = magnetCarta_StartPos1[0][2];
            obj->rot.y = magnetCarta_StartPos1[0][3];
        }
    } else {
        start = rand8() & 1;
        if (magnetCarta_IsStart2Used[start] == 0) {
            magnetCarta_IsStart2Used[start] = 1;
            obj->trans.x = magnetCarta_StartPos2[start][0];
            obj->trans.y = magnetCarta_StartPos2[start][1];
            obj->trans.z = magnetCarta_StartPos2[start][2];
            obj->rot.y = magnetCarta_StartPos2[start][3];
        } else if (start == 0) {
            magnetCarta_IsStart2Used[1] = 1;
            obj->trans.x = magnetCarta_StartPos2[1][0];
            obj->trans.y = magnetCarta_StartPos2[1][1];
            obj->trans.z = magnetCarta_StartPos2[1][2];
            obj->rot.y = magnetCarta_StartPos2[1][3];
        } else {
            magnetCarta_IsStart2Used[0] = 1;
            obj->trans.x = magnetCarta_StartPos2[0][0];
            obj->trans.y = magnetCarta_StartPos2[0][1];
            obj->trans.z = magnetCarta_StartPos2[0][2];
            obj->rot.y = magnetCarta_StartPos2[0][3];
        }
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], SHADOW_SCALE, obj->scale.y, SHADOW_SCALE);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        switch (gPlayers[obj->work[0]].cpu_difficulty) {
        case 0:
            car->aimRange = 60.0f;
            car->backRate = 2;
            car->wait = 20;
            break;
        case 1:
            car->aimRange = 90.0f;
            car->backRate = 4;
            car->wait = 10;
            break;
        case 2:
            car->aimRange = 120.0f;
            car->backRate = 6;
            car->wait = 0;
            break;
        default:
            car->aimRange = 150.0f;
            car->backRate = 7;
            car->wait = 0;
            break;
        }
    }
    car->weight = 4.0f;
    obj->func = magnetCarta_CarMain;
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

/* make the four cars, two in each team */
void magnetCarta_CarCreate(void) {
    omObjData *obj;
    MgCarActor *actor;
    s16 i;

    for (i = 0; i < 4; i++) {
        s32 no = i;

        actor = &magnetCarta_Actors[no];
        obj = omAddObj(100, 4, 0, -1, magnetCarta_CarInit);
        obj->work[0] = GetCarPlayerNo(no);
        if (gPlayers[obj->work[0]].group == 0) {
            if (magnetCarta_Team1Num < 2) {
                obj->work[3] = 0;
                magnetCarta_Team1Num++;
            } else {
                obj->work[3] = 1;
                magnetCarta_Team2Num++;
            }
        } else {
            if (magnetCarta_Team2Num < 2) {
                obj->work[3] = 1;
                magnetCarta_Team2Num++;
            } else {
                obj->work[3] = 0;
                magnetCarta_Team1Num++;
            }
        }
        actor->obj = obj;
        MgPlayerNum++;
    }
}

// Leaves the minigame.
void magnetCarta_GameExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leaves after the picture is dark.
void magnetCarta_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = magnetCarta_GameExit;
    }
}

// Darkens the picture when the game is asked to stop.
void magnetCarta_StopCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = magnetCarta_FadeOutWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

/* finds what the cars touch, and what their magnets catch */
void magnetCarta_HitCheck(void) {
    MgCarActor *actor;
    MgCarActor *otherActor;
    omObjData *obj;
    omObjData *other;
    MagnetCar *cars;
    MagnetCar *car;
    MagnetCar *otherCar;
    Vec from;
    Vec to;
    Vec polar;
    s16 i;
    s16 j;
    s16 post;

    for (i = 0; i < 4; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        cars = magnetCarta_Cars;
        car = &cars[obj->work[0]];
        for (j = 0; j < 4; j++) {
            car->hit[j] = HIT_NONE;
            if (i == j) {
                continue;
            }
            otherActor = &magnetCarta_Actors[j];
            if (otherActor->obj == NULL || otherActor->work[1] != 0) {
                continue;
            }
            other = otherActor->obj;
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            magnetCarta_PolarGet(&from, &to, &polar);
            if (polar.x < 127.5f) {
                actor->workS[3] = 2;
                if (car->forwardSe != -1) {
                    HuAudFXStop(car->forwardSe);
                    car->forwardSe = -1;
                }
                if (car->backSe != -1) {
                    HuAudFXStop(car->backSe);
                    car->backSe = -1;
                }
                HuAudFXPlay(0x245);
                actor->workS[2] = 1;
                car->hit[j] = HIT_CAR;
                if (actor->work[0] == 0) {
                    actor->work[0] = 20;
                }
            }
        }
        for (j = ACTOR_BIG; j < ACTOR_MAX; j++) {
            car->hit[j] = HIT_NONE;
            otherActor = &magnetCarta_Actors[j];
            if (otherActor->obj == NULL || otherActor->work[1] != 0) {
                continue;
            }
            other = otherActor->obj;
            otherCar = &magnetCarta_Cars[other->work[0]];
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = other->trans.x;
            to.y = 0.0f;
            to.z = other->trans.z;
            magnetCarta_PolarGet(&from, &to, &polar);
            if (!(polar.x < 127.5f)) {
                continue;
            }
            if (actor->work[3] == 0 && otherActor->work[3] == 0 &&
                (ST_WRAP360(obj->rot.y - polar.z) < 20.0f || ST_WRAP360(obj->rot.y - polar.z) > 340.0f)) {
                actor->work[3] = 1;
                actor->work[4] = j;
                otherActor->work[3] = 1;
                otherActor->work[4] = i;
                otherCar->pushDir = obj->rot.y;
                if (car->forwardSe != -1) {
                    HuAudFXStop(car->forwardSe);
                    car->forwardSe = -1;
                }
                if (car->backSe != -1) {
                    HuAudFXStop(car->backSe);
                    car->backSe = -1;
                }
                HuAudFXPlayPlayerChecked(0x248, obj->work[0]);
                HuAudFXPlayPlayerChecked(0x249, obj->work[0]);
                if (!(gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
                    switch (other->work[0]) {
                    case 4:
                        omVibrate(obj->work[0], 2, 2, 20);
                        break;
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        omVibrate(obj->work[0], 10, 0, 10);
                        break;
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                        omVibrate(obj->work[0], 2, 3, 10);
                        break;
                    }
                }
            } else if (actor->work[3] == 1) {
                if (actor->work[4] != j) {
                    if (otherActor->work[3] == 1) {
                        car->hit[j] = HIT_CAR;
                        if (actor->work[0] == 0) {
                            actor->work[0] = 20;
                            actor->workS[3] = 2;
                            if (car->forwardSe != -1) {
                                HuAudFXStop(car->forwardSe);
                                car->forwardSe = -1;
                            }
                            if (car->backSe != -1) {
                                HuAudFXStop(car->backSe);
                                car->backSe = -1;
                            }
                            HuAudFXPlay(0x245);
                        }
                    } else {
                        car->hit[j] = HIT_CAR;
                    }
                }
            } else {
                if (otherActor->work[3] == 1) {
                    car->hit[j] = HIT_CAR;
                    if (actor->work[0] == 0) {
                        actor->work[0] = 20;
                        actor->workS[3] = 2;
                        if (car->forwardSe != -1) {
                            HuAudFXStop(car->forwardSe);
                            car->forwardSe = -1;
                        }
                        if (car->backSe != -1) {
                            HuAudFXStop(car->backSe);
                            car->backSe = -1;
                        }
                        HuAudFXPlay(0x245);
                    }
                } else {
                    car->hit[j] = HIT_CAR;
                }
            }
        }
        if (actor->work[3] == 1) {
            for (j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                otherActor = &magnetCarta_Actors[j];
                if (otherActor->obj == NULL || otherActor->work[1] != 0) {
                    continue;
                }
                other = otherActor->obj;
                from.x = sindf(obj->rot.y) * 127.5f + obj->trans.x;
                from.y = 0.0f;
                from.z = cosdf(obj->rot.y) * 127.5f + obj->trans.z;
                to.x = other->trans.x;
                to.y = 0.0f;
                to.z = other->trans.z;
                magnetCarta_PolarGet(&from, &to, &polar);
                if (polar.x < 127.5f) {
                    if (car->hit[j] == HIT_NONE) {
                        actor->workS[2] = 1;
                        car->hit[j] = HIT_PULLED;
                        if (actor->work[0] == 0) {
                            actor->workS[3] = 2;
                            if (car->forwardSe != -1) {
                                HuAudFXStop(car->forwardSe);
                                car->forwardSe = -1;
                            }
                            if (car->backSe != -1) {
                                HuAudFXStop(car->backSe);
                                car->backSe = -1;
                            }
                            HuAudFXPlay(0x245);
                            actor->work[0] = 20;
                        }
                    }
                }
            }
            for (j = ACTOR_BIG; j < ACTOR_MAX; j++) {
                if (j == actor->work[4]) {
                    continue;
                }
                otherActor = &magnetCarta_Actors[j];
                if (otherActor->obj == NULL || otherActor->work[1] != 0) {
                    continue;
                }
                other = otherActor->obj;
                from.x = sindf(obj->rot.y) * 127.5f + obj->trans.x;
                from.y = 0.0f;
                from.z = cosdf(obj->rot.y) * 127.5f + obj->trans.z;
                to.x = other->trans.x;
                to.y = 0.0f;
                to.z = other->trans.z;
                magnetCarta_PolarGet(&from, &to, &polar);
                if (polar.x < 127.5f) {
                    if (car->hit[j] == HIT_NONE) {
                        actor->workS[2] = 1;
                        car->hit[j] = HIT_PULLED;
                        if (otherActor->work[3] == 1) {
                            if (actor->work[0] == 0) {
                                actor->workS[3] = 2;
                                if (car->forwardSe != -1) {
                                    HuAudFXStop(car->forwardSe);
                                    car->forwardSe = -1;
                                }
                                if (car->backSe != -1) {
                                    HuAudFXStop(car->backSe);
                                    car->backSe = -1;
                                }
                                HuAudFXPlay(0x245);
                                actor->work[0] = 20;
                            }
                        }
                    }
                }
            }
            for (j = ACTOR_MAX; j < HIT_MAX; j++) {
                car->hit[j] = HIT_NONE;
                post = j - ACTOR_MAX;
                from.x = sindf(obj->rot.y) * 127.5f + obj->trans.x;
                from.y = 0.0f;
                from.z = cosdf(obj->rot.y) * 127.5f + obj->trans.z;
                to.x = magnetCarta_Posts[post].x;
                to.y = 0.0f;
                to.z = magnetCarta_Posts[post].z;
                magnetCarta_PolarGet(&from, &to, &polar);
                if (polar.x < 127.5f) {
                    if (car->hit[j] == HIT_NONE) {
                        car->hit[j] = HIT_PULLED;
                    }
                }
            }
        }
    }
}

/* finds the cars that touch the fence, themselves or with what they pull */
void magnetCarta_WallCheck(void) {
    MgCarActor *actor;
    omObjData *obj;
    MagnetCar *car;
    f32 x;
    f32 z;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &magnetCarta_Cars[obj->work[0]];
        car->wall = HIT_NONE;
        if (obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z > 211600.0) {
            car->wall = HIT_CAR;
            if (actor->work[3] == 0) {
                actor->workS[2] = 1;
            }
        }
        if (actor->work[3] == 1) {
            x = obj->trans.x + sindf(obj->rot.y) * 127.5f;
            z = obj->trans.z + cosdf(obj->rot.y) * 127.5f;
            if (x * x + z * z > 211600.0) {
                car->wall = HIT_PULLED;
            }
        }
    }
}

/* works out where the cars are pushed */
void magnetCarta_PushSet(void) {
    MgCarActor *actor;
    MgCarActor *otherActor;
    MgCarActor *pulled;
    omObjData *obj;
    omObjData *other;
    MagnetCar *cars;
    MagnetCar *car;
    MagnetCar *otherCar;
    Vec from;
    Vec to;
    Vec polar;
    f32 angle;
    f32 x;
    f32 z;
    s16 i;
    s16 j;
    s16 post;

    for (i = 0; i < 4; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        cars = magnetCarta_Cars;
        car = &cars[obj->work[0]];
        car->oldPushDir = 0.0f;
        for (j = 0; j < HIT_MAX; j++) {
            if (car->hit[j] != HIT_NONE) {
                break;
            }
        }
        // Never true: the loop ends at HIT_MAX.
        if (j > HIT_MAX) {
            continue;
        }
        for (j = 0; j < ACTOR_MAX; j++) {
            if (car->hit[j] == HIT_CAR) {
                otherActor = &magnetCarta_Actors[j];
                other = otherActor->obj;
                otherCar = &magnetCarta_Cars[other->work[0]];
                car->oldSpeed = car->speed;
                if (car->speed == 0.0f) {
                    car->speed = 10.0f;
                } else if (otherCar->speed == 0.0f) {
                    car->speed = 10.0f;
                }
                car->pushSpeed = kmc_sqrtf(car->speed * car->speed);
                from.x = obj->trans.x;
                from.y = 0.0f;
                from.z = obj->trans.z;
                to.x = other->trans.x;
                to.y = 0.0f;
                to.z = other->trans.z;
                magnetCarta_PolarGet(&from, &to, &polar);
                car->pushDir = polar.z;
                if (j < 4 || otherActor->work[3] == 0) {
                    if (polar.x < 127.5f) {
                        obj->trans.x = sindf(car->pushDir + 180.0f) * 128.25f + other->trans.x;
                        obj->trans.z = cosdf(car->pushDir + 180.0f) * 128.25f + other->trans.z;
                        magnetCarta_IsPushed = 1;
                    }
                } else if (otherActor->work[4] != i) {
                    if (polar.x < 127.5f) {
                        obj->trans.x = sindf(car->pushDir + 180.0f) * 128.25f + other->trans.x;
                        obj->trans.z = cosdf(car->pushDir + 180.0f) * 128.25f + other->trans.z;
                        magnetCarta_IsPushed = 1;
                    }
                }
                if (car->oldSpeed == 0.0f && actor->work[3] == 0) {
                    angle = ST_WRAP360(polar.z - obj->rot.y);
                    if (((angle >= 0.0f) & (angle < 36.5f)) || ((angle >= 90.0f) & (angle < 145.5f)) ||
                        ((angle >= 180.0f) & (angle < 214.5f)) || ((angle >= 270.0f) & (angle < 323.5f))) {
                        car->spin = 1.0f;
                    } else {
                        car->spin = -1.0f;
                    }
                }
            } else if (car->hit[j] == HIT_PULLED) {
                otherActor = &magnetCarta_Actors[j];
                other = otherActor->obj;
                otherCar = &magnetCarta_Cars[other->work[0]];
                car->oldSpeed = car->speed;
                if (car->speed == 0.0f) {
                    car->speed = 5.0f;
                } else if (otherCar->speed == 0.0f) {
                    car->speed = 10.0f;
                }
                car->pushSpeed = kmc_sqrtf(car->speed * car->speed);
                from.x = sindf(obj->rot.y) * 127.5f + obj->trans.x;
                from.y = 0.0f;
                from.z = cosdf(obj->rot.y) * 127.5f + obj->trans.z;
                to.x = other->trans.x;
                to.y = 0.0f;
                to.z = other->trans.z;
                magnetCarta_PolarGet(&from, &to, &polar);
                car->pushDir = polar.z;
                if (j < 4 || otherActor->work[3] == 0) {
                    if (polar.x < 127.5f) {
                        obj->trans.x = sindf(car->pushDir + 180.0f) * 128.25f + other->trans.x;
                        obj->trans.z = cosdf(car->pushDir + 180.0f) * 128.25f + other->trans.z;
                        obj->trans.x = sindf(obj->rot.y + 180.0f) * 127.5f + obj->trans.x;
                        obj->trans.z = cosdf(obj->rot.y + 180.0f) * 127.5f + obj->trans.z;
                        magnetCarta_IsPushed = 1;
                    }
                } else if (otherActor->work[4] != i) {
                    if (polar.x < 127.5f) {
                        obj->trans.x = sindf(car->pushDir + 180.0f) * 128.25f + other->trans.x;
                        obj->trans.z = cosdf(car->pushDir + 180.0f) * 128.25f + other->trans.z;
                        obj->trans.x = sindf(obj->rot.y + 180.0f) * 127.5f + obj->trans.x;
                        obj->trans.z = cosdf(obj->rot.y + 180.0f) * 127.5f + obj->trans.z;
                        magnetCarta_IsPushed = 1;
                    }
                }
                if (car->oldSpeed == 0.0f) {
                    angle = ST_WRAP360(polar.z - obj->rot.y);
                    if (((angle >= 0.0f) & (angle < 36.5f)) || ((angle >= 90.0f) & (angle < 145.5f)) ||
                        ((angle >= 180.0f) & (angle < 214.5f)) || ((angle >= 270.0f) & (angle < 323.5f))) {
                        car->spin = 0.5f;
                    } else {
                        car->spin = -0.5f;
                    }
                }
            }
        }
        if (car->wall == HIT_CAR) {
            car->pushSpeed = kmc_sqrtf(car->speed * car->speed);
            car->pushDir = magnetCarta_Atan(obj->trans.x, obj->trans.z);
            obj->trans.x = sindf(car->pushDir) * 459.0;
            obj->trans.z = cosdf(car->pushDir) * 459.0;
        } else if (car->wall == HIT_PULLED) {
            pulled = &magnetCarta_Actors[actor->work[4]];
            other = pulled->obj;
            car->pushSpeed = kmc_sqrtf(car->speed * car->speed);
            car->pushDir = magnetCarta_Atan(other->trans.x, other->trans.z);
            if (other->trans.z > 225.0f || other->trans.z < -225.0f) {
                if (other->trans.x * other->trans.x + other->trans.z * other->trans.z > 211600.0) {
                    other->trans.x = sindf(car->pushDir) * 459.0;
                    other->trans.z = cosdf(car->pushDir) * 459.0;
                    obj->trans.x = sindf(obj->rot.y + 180.0f) * 127.5f + other->trans.x;
                    obj->trans.z = cosdf(obj->rot.y + 180.0f) * 127.5f + other->trans.z;
                    magnetCarta_IsPushed = 1;
                } else {
                    x = obj->trans.x + sindf(obj->rot.y) * 127.5f;
                    z = obj->trans.z + cosdf(obj->rot.y) * 127.5f;
                    if (x * x + z * z > 313600.0) {
                        actor->work[3] = 0;
                        actor->work[4] = 0;
                        actor->comTimer = 0;
                    }
                }
            } else {
                x = obj->trans.x + sindf(obj->rot.y) * 127.5f;
                z = obj->trans.z + cosdf(obj->rot.y) * 127.5f;
                if (x * x + z * z > 313600.0) {
                    actor->work[3] = 0;
                    actor->work[4] = 0;
                    actor->comTimer = 0;
                }
            }
        }
        for (j = ACTOR_MAX; j < HIT_MAX; j++) {
            if (car->hit[j] == HIT_NONE) {
                continue;
            }
            post = j - ACTOR_MAX;
            from.x = sindf(obj->rot.y) * 127.5f + obj->trans.x;
            from.y = 0.0f;
            from.z = cosdf(obj->rot.y) * 127.5f + obj->trans.z;
            to.x = magnetCarta_Posts[post].x;
            to.y = 0.0f;
            to.z = magnetCarta_Posts[post].z;
            magnetCarta_PolarGet(&from, &to, &polar);
            car->pushDir = polar.z;
            if (polar.x < 127.5f) {
                obj->trans.x = sindf(car->pushDir + 180.0f) * 128.25f + magnetCarta_Posts[post].x;
                obj->trans.z = cosdf(car->pushDir + 180.0f) * 128.25f + magnetCarta_Posts[post].z;
                obj->trans.x = sindf(obj->rot.y + 180.0f) * 127.5f + obj->trans.x;
                obj->trans.z = cosdf(obj->rot.y + 180.0f) * 127.5f + obj->trans.z;
                magnetCarta_IsPushed = 1;
            }
        }
    }
}

/* places the models; things that a car has let go of fly into the goal */
void magnetCarta_ModelPosUpdate(void) {
    MgCarActor *actor;
    MgCarActor *otherActor;
    omObjData *obj;
    omObjData *other;
    MagnetCar *car;
    MagnetCar *otherCar;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 1.7f, obj->scale.y, 1.7f);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
    }
    actor = &magnetCarta_Actors[ACTOR_BIG];
    if (actor->obj != NULL && actor->work[1] == 0) {
        obj = actor->obj;
        car = &magnetCarta_Cars[obj->work[0]];
        if (actor->work[3] == 1) {
            otherActor = &magnetCarta_Actors[actor->work[4]];
            if (otherActor->obj != NULL && otherActor->work[1] == 0) {
                other = otherActor->obj;
                otherCar = &magnetCarta_Cars[other->work[0]];
                obj->trans.x = sindf(other->rot.y) * 127.5f + other->trans.x;
                obj->trans.z = cosdf(other->rot.y) * 127.5f + other->trans.z;
                if (otherActor->work[3] == 0) {
                    car->pushSpeed = 8.0f;
                    car->pushDir = other->rot.y;
                    actor->work[0] = 20;
                    actor->work[1] = 1;
                    actor->work[3] = 0;
                    actor->work[4] = 0;
                    actor->workF[0] = obj->scale.x * 0.05f;
                    if (otherCar->forwardSe != -1) {
                        HuAudFXStop(otherCar->forwardSe);
                        otherCar->forwardSe = -1;
                    }
                    if (otherCar->backSe != -1) {
                        HuAudFXStop(otherCar->backSe);
                        otherCar->backSe = -1;
                    }
                    HuAudFXPlayPlayerChecked(0x24B, other->work[0]);
                }
            }
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 2.0f, obj->scale.y, 2.0f);
    }
    for (i = ACTOR_MIDDLE; i < ACTOR_SMALL; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &magnetCarta_Cars[obj->work[0]];
        if (actor->work[3] == 1) {
            otherActor = &magnetCarta_Actors[actor->work[4]];
            if (otherActor->obj != NULL && otherActor->work[1] == 0) {
                other = otherActor->obj;
                otherCar = &magnetCarta_Cars[other->work[0]];
                obj->trans.x = sindf(other->rot.y) * 127.5f + other->trans.x;
                obj->trans.z = cosdf(other->rot.y) * 127.5f + other->trans.z;
                if (otherActor->work[3] == 0) {
                    car->pushSpeed = 8.0f;
                    car->pushDir = other->rot.y;
                    actor->work[0] = 20;
                    actor->work[1] = 1;
                    actor->work[3] = 0;
                    actor->work[4] = 0;
                    actor->workF[0] = obj->scale.x * 0.05f;
                    if (otherCar->forwardSe != -1) {
                        HuAudFXStop(otherCar->forwardSe);
                        otherCar->forwardSe = -1;
                    }
                    if (otherCar->backSe != -1) {
                        HuAudFXStop(otherCar->backSe);
                        otherCar->backSe = -1;
                    }
                    HuAudFXPlayPlayerChecked(0x24B, other->work[0]);
                }
            }
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 1.3f, obj->scale.y, 1.3f);
    }
    for (i = ACTOR_SMALL; i < ACTOR_MAX; i++) {
        actor = &magnetCarta_Actors[i];
        if (actor->obj == NULL || actor->work[1] != 0) {
            continue;
        }
        obj = actor->obj;
        car = &magnetCarta_Cars[obj->work[0]];
        if (actor->work[3] == 1) {
            otherActor = &magnetCarta_Actors[actor->work[4]];
            if (otherActor->obj != NULL && otherActor->work[1] == 0) {
                other = otherActor->obj;
                otherCar = &magnetCarta_Cars[other->work[0]];
                obj->trans.x = sindf(other->rot.y) * 127.5f + other->trans.x;
                obj->trans.z = cosdf(other->rot.y) * 127.5f + other->trans.z;
                if (otherActor->work[3] == 0) {
                    car->pushSpeed = 8.0f;
                    car->pushDir = other->rot.y;
                    actor->work[0] = 20;
                    actor->work[1] = 1;
                    actor->work[3] = 0;
                    actor->work[4] = 0;
                    actor->workF[0] = obj->scale.x * 0.05f;
                    if (otherCar->forwardSe != -1) {
                        HuAudFXStop(otherCar->forwardSe);
                        otherCar->forwardSe = -1;
                    }
                    if (otherCar->backSe != -1) {
                        HuAudFXStop(otherCar->backSe);
                        otherCar->backSe = -1;
                    }
                    HuAudFXPlayPlayerChecked(0x1FE, other->work[0]);
                }
            }
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 1.3f, obj->scale.y, 1.3f);
    }
}

// Goes on to the next phase when one was asked for.
void magnetCarta_PhaseUpdate(void) {
    magnetCarta_Phase += magnetCarta_PhaseStep;
    magnetCarta_PhaseStep = 0;
}

// Phases of the game; while driving, moves everything until nothing touches any more.
void magnetCarta_GameMain(omObjData *obj) {
    s16 i;

    magnetCarta_PhaseUpdate();
    if (magnetCarta_Phase == MAGNET_GAME_EXIT) {
        magnetCarta_CoinGive();
        InitFadeOut(0, 20);
        obj->func = magnetCarta_FadeOutWait;
        return;
    }
    if (magnetCarta_Phase == MAGNET_GAME_DRIVE) {
        magnetCarta_IsPushed = 1;
        i = 0;
        while (magnetCarta_IsPushed != 0) {
            magnetCarta_IsPushed = 0;
            i++;
            if (i > 10) {
                break;
            }
            magnetCarta_WallCheck();
            magnetCarta_HitCheck();
            magnetCarta_PushSet();
        }
    }
    magnetCarta_ModelPosUpdate();
}

// Clears the state of the game.
void magnetCarta_GameClear(void) {
    s16 i;
    s16 j;

    magnetCarta_Team1Num = 0;
    magnetCarta_Team2Num = 0;
    magnetCarta_Layout = 0;
    magnetCarta_Score1Shown = 0;
    magnetCarta_Score1 = 0;
    magnetCarta_Score2Shown = 0;
    magnetCarta_Score2 = 0;
    for (i = 0; i < 18; i++) {
        magnetCarta_Cars[i].pushDir = 0.0f;
        magnetCarta_Cars[i].oldPushDir = 0.0f;
        magnetCarta_Cars[i].spin = 0.0f;
        magnetCarta_Cars[i].speed = 0.0f;
        magnetCarta_Cars[i].pushSpeed = 0.0f;
        magnetCarta_Cars[i].oldSpeed = 0.0f;
        magnetCarta_Cars[i].aimRange = 0.0f;
        magnetCarta_Cars[i].weight = 0.0f;
        magnetCarta_Cars[i].backRate = 0;
        magnetCarta_Cars[i].wait = 0;
        magnetCarta_Cars[i].count = 0;
        magnetCarta_Cars[i].forwardSe = -1;
        magnetCarta_Cars[i].backSe = -1;
        for (j = 0; j < 19; j++) { // one too many: clears wall as well
            magnetCarta_Cars[i].hit[j] = 0;
        }
    }
}

// Clears everything and adds the objects of the start.
void magnetCarta_GameInit(omObjData *obj) {
    s16 i;

    magnetCarta_ActorClear();
    magnetCarta_AnimClear();
    magnetCarta_GameClear();
    magnetCarta_Timer = 0;
    magnetCarta_UnusedB4 = 10;
    magnetCarta_PhaseStep = 0;
    for (i = 0; i < 2; i++) {
        magnetCarta_IsStart1Used[i] = 0;
        magnetCarta_IsStart2Used[i] = 0;
    }
    for (i = 0; i < 17; i++) {
        magnetCarta_IsPlaceUsed[i] = 0;
    }
    magnetCarta_BackdropCreate();
    magnetCarta_ForegroundCreate();
    magnetCarta_ScoreCreate();
    magnetCarta_CarCreate();
    magnetCarta_SmokeCreate();
    magnetCarta_GlowCreate();
    magnetCarta_BigItemCreate();
    magnetCarta_MiddleItemCreate();
    magnetCarta_SmallItemCreate();
    InitFadeIn(0, 16);
    obj->func = magnetCarta_GameMain;
    omAddObj(50, 0, 0, -1, magnetCarta_CameraInit);
    magnetCarta_Phase = MAGNET_GAME_INTRO;
    magnetCarta_SignalCreate();
    omAddObj(600, 0, 0, -1, magnetCarta_StartWait);
}

const s16 magnetCarta_StartText[] = {0x8260, 0x8261, 0x8262, 0};

// Sets up lights, cameras and the objects of the minigame.
void magnetCarta_StageInit(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(0x46);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfLightColorSet(0, 0x40, 0x40, 0x60);
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 21.176f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 21.176f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, magnetCarta_GameInit);
    omAddObj(1000, 0, 0, -1, magnetCarta_StopCheck);
    GMesPreload(magnetCarta_StartText, 0);
    GMesPreload(magnetCarta_StartText, 1);
}

// Direction of a vector in degrees, from 0 to 360.
f32 magnetCarta_Atan(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

/* arc tangent, in radians */
f32 magnetCarta_AtanRad(f32 x) {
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

/* from one place to another: x of the result is the distance, z the direction (0 to 360) */
void magnetCarta_PolarGet(Vec *from, Vec *to, Vec *out) {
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
            yaw = magnetCarta_AtanRad(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = magnetCarta_AtanRad(d.y / len) * 57.29577951308232;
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
