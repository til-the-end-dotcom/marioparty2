/*
 * Bombs Away: the airship, the shells and the effects.
 * Objects: airship with its guns, shells, splashes, explosions, smoke, clouds and the water with its waves. Also the
 * opening and the cameras.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "engine/mallocblock.h"
#include "overlays/ovl_2B.h"
#include "libfuncs.h"

/* water that splashes up where a shell lands */
typedef struct Splash {
    /* 0x00 */ s16 isActive;
    /* 0x02 */ s16 frame;
    /* 0x04 */ s16 model;
    /* 0x06 */ s16 unk06; // only written
    /* 0x08 */ s32 unk08; // only written
    /* 0x0C */ s32 unk0C; // only written
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec pos;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C; // only written
} Splash; // sizeof 0x30

/* a sprite that is drawn for a short time, such as smoke */
typedef struct EffectSprite {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 time;
    /* 0x04 */ u8 type;
    /* 0x08 */ f32 scale;
} EffectSprite; // sizeof 0xC

typedef struct Airship {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 speed;
} Airship; // sizeof 0x1C

/* the places where the airship starts for the opening and for the game */
typedef struct AirshipStart {
    /* 0x00 */ Vec pos[2];
    /* 0x18 */ Vec rot[2];
} AirshipStart; // sizeof 0x30

/* what one gun of the airship has to fire next */
typedef struct GunOrder {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 type;
    /* 0x08 */ s32 isActive;
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 unk10; // only written
    /* 0x14 */ s32 unk14; // only written
    /* 0x18 */ f32 speed;
    /* 0x1C */ Vec target;
    /* 0x28 */ s32 unk28;
} GunOrder; // sizeof 0x2C

typedef struct Shell {
    /* 0x00 */ u16 isActive;
    /* 0x02 */ u16 type;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 length;
    /* 0x0C */ s32 model[4];
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 angleStep;
    /* 0x24 */ f32 firstRise;
    /* 0x28 */ f32 firstHeight;
    /* 0x2C */ f32 riseScale;
    /* 0x30 */ f32 rise;
    /* 0x34 */ Vec pos;
    /* 0x40 */ Vec move;
    /* 0x4C */ Vec target;
    /* 0x58 */ f32 speed;
    /* 0x5C */ f32 scale;
} Shell; // sizeof 0x60

/* place of a vertex in the grid of the water surface */
typedef struct WavePoint {
    /* 0x00 */ s16 isMoving;
    /* 0x02 */ s16 column;
    /* 0x04 */ s16 row;
} WavePoint; // sizeof 0x6

typedef struct WaveSize {
    /* 0x00 */ u32 width;
    /* 0x04 */ s32 depth;
} WaveSize; // sizeof 0x8

extern u16 bombsAway_IsCloudShown;
extern s16 bombsAway_WaterModel;
extern WavePoint *bombsAway_WavePoints;

extern s32 bombsAway_IntroStep;
extern s32 bombsAway_IntroTime;
extern Vec bombsAway_IntroSplashPos[2];
extern AirshipStart bombsAway_IntroAirshipStart;
extern s16 bombsAway_BackY;
extern Vtx_t bombsAway_SplashVtx[12];
extern Gfx bombsAway_SplashDl[];
extern f32 bombsAway_ExplosionScales[4]; // by type of shell
extern u16 bombsAway_WaterWaveTime;
extern f32 bombsAway_WaterTexX;
extern f32 bombsAway_WaterTexY;
extern u32 bombsAway_RandomSeed;
extern u16 bombsAway_AirshipSwayAngle;
extern u16 bombsAway_AirshipBobAngle;
extern f32 bombsAway_ShellRiseScales[4]; // by type of shell
extern f32 bombsAway_ShellAngles[4]; // by type of shell
extern s32 bombsAway_ShellBlastTimes[4]; // by type of shell
extern f32 bombsAway_ShellBlastRadii[4]; // by type of shell
extern s16 bombsAway_ShellBlastIsDome[4]; // by type of shell
extern f32 bombsAway_ShellPowers[4]; // how hard the shell tilts the island, by type of shell
extern f32 bombsAway_CloudY;
extern s16 bombsAway_Cloud1Angle;
extern s16 bombsAway_Cloud2Angle;
extern s16 bombsAway_Cloud1ScaleAngle;
extern s16 bombsAway_Cloud2ScaleAngle;
extern s16 bombsAway_Cloud2Dir;
extern s16 bombsAway_Cloud1Dir;
extern u8 bombsAway_UnusedFE0; // only set to 1
extern u16 bombsAway_GunOrderNo;
extern s16 bombsAway_Cloud1Sprite;
extern s16 bombsAway_Cloud2Sprite;
extern Airship bombsAway_Airship; // the airship
extern GunOrder bombsAway_GunOrders[3]; // what the guns have to fire next
extern Shell bombsAway_Shells[8]; // the shells
extern EffectSprite bombsAway_EffectSprites[32];
extern s16 bombsAway_EffectAnims[4];
extern WaveSize bombsAway_WaveGridSize;
extern s16 bombsAway_BackSprite;
extern s16 bombsAway_Unused532; // only cleared
extern s16 bombsAway_SplashAnim;
extern s32 bombsAway_ExplosionModels[3];
extern Splash bombsAway_Splashes[5]; // the splashes

int abs(int);
void bombsAway_EffectInit(omObjData *);
void bombsAway_EffectMain(omObjData *);
void bombsAway_CloudInit(void);
void bombsAway_WaterExit(void);
void bombsAway_ExplosionMain(void);
void bombsAway_ShellMain(void);
void bombsAway_CloudMain(void);
void bombsAway_EffectSpriteMain(void);
void bombsAway_SplashMain(void);
void bombsAway_CameraGameSet(void);
void bombsAway_CameraIntroSet(void);
void bombsAway_IntroMain(void);
void bombsAway_SplashInit(void);
void bombsAway_SplashStart(f32 x, f32 y, f32 z, f32 scale);
s16 bombsAway_SplashModelMake(s32 unused, HuSprRes *anim, s32 unused2);
void bombsAway_SplashFrameSet(s32 modelId, HuSprRes *anim, s32 frame);
void bombsAway_ExplosionInit(void);
void bombsAway_ExplosionStart(f32 x, f32 y, f32 z, s32 type);
void bombsAway_WaterInit(omObjData *obj);
void bombsAway_WaterMain(omObjData *obj);
void bombsAway_EffectSpriteInit(void);
s16 bombsAway_EffectSpriteAdd(s16 type, f32 x, f32 y, f32 z, f32 scale, s16 time, f32 speed);
u16 bombsAway_Random(u32 n);
void bombsAway_AirshipInit(omObjData *obj);
void bombsAway_AirshipMain(omObjData *obj);
void bombsAway_ShellStart(u16 gun, f32 x, f32 z, f32 speed, u16 type);
void bombsAway_ShellReset(u16 no, u16 gun);
void bombsAway_ShellInit(void);
void bombsAway_WaterGridInit(s16 model);
void bombsAway_WaterWave(s16 model, s32 angle);
void bombsAway_Sort(s16 *values, u16 count);

// Makes the water, the airship and the effects.
void bombsAway_SeaInit(void) {
    void *data;
    s16 anim;

    bombsAway_EffectSpriteInit();
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 0.0f, 1000.0f, 5000.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 6000.0f);
    omAddObj(19, 0, 0, -1, bombsAway_EffectInit);
    omAddObj(12, 2, 0, -1, bombsAway_AirshipInit);
    omSetStatBit(omAddObj(12, 1, 0, -1, bombsAway_WaterInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    bombsAway_CloudInit();
    bombsAway_ShellInit();
    bombsAway_SplashInit();
    bombsAway_ExplosionInit();
    bombsAway_CameraIntroSet();
    data = DataRead(0x3B000F);
    anim = SprAnimRead(data);
    DataClose(data);
    bombsAway_BackSprite = SprCreate(1, 0);
    SprAnimSet(bombsAway_BackSprite, 0, anim, 0);
    SprAttrSet(bombsAway_BackSprite, 0, HUSPR_ATTR_BACK);
    SprPosSet(bombsAway_BackSprite, 0, 160, 120);
    SprScaleSet(bombsAway_BackSprite, 0, 2.0f, 2.2f);
    SprAttrSet(bombsAway_BackSprite, 0, 0x503C);
    bombsAway_UnusedFE0 = 1;
    bombsAway_Unused532 = 0;
}

// Starts the control of the effects.
void bombsAway_EffectInit(omObjData *obj) {
    obj->func = bombsAway_EffectMain;
}

// Moves the effects and the shells.
void bombsAway_EffectMain(omObjData *obj) {
    bombsAway_SplashMain();
    bombsAway_ExplosionMain();
    bombsAway_CloudMain();
    bombsAway_ShellMain();
    bombsAway_EffectSpriteMain();
}

// Hides the water and frees its data.
void bombsAway_SeaExit(void) {
    bombsAway_WaterExit();
}

// Camera of the game.
void bombsAway_CameraGameSet(void) {
    CRot.x = -22.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = -5.0f;
    Center.y = 254.5f;
    Center.z = 1.0f;
    CZoom = 1378.0f;
}

// Camera of the opening.
void bombsAway_CameraIntroSet(void) {
    CRot.x = 3.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = -5.0f;
    Center.y = 133.2f;
    Center.z = -1000.0f;
    CZoom = 1200.0f;
}

/* the opening, where the airship fires two shells and flies away */
void bombsAway_IntroMain(void) {
    f32 rate;

    switch (bombsAway_IntroStep) {
        case 0:
            bombsAway_Airship.pos.x = bombsAway_IntroAirshipStart.pos[0].x;
            bombsAway_Airship.rot.x = bombsAway_IntroAirshipStart.rot[0].x;
            bombsAway_Airship.pos.y = bombsAway_IntroAirshipStart.pos[0].y;
            bombsAway_Airship.rot.y = bombsAway_IntroAirshipStart.rot[0].y;
            bombsAway_Airship.pos.z = bombsAway_IntroAirshipStart.pos[0].z;
            bombsAway_Airship.rot.z = bombsAway_IntroAirshipStart.rot[0].z;
            bombsAway_BackY = 147;
            bombsAway_IntroTime = 0;
            bombsAway_IntroStep++;
            break;
        case 1:
            bombsAway_Airship.pos.x -= 15.0;
            if (bombsAway_IntroTime == 25) {
                bombsAway_AirshipFire(700.0f, 500.0f, 1.0f, 0);
            }
            if (bombsAway_IntroTime == 34) {
                bombsAway_AirshipFire(700.0f, 500.0f, 1.0f, 0);
            }
            Center.z = bombsAway_Airship.pos.z;
            if (bombsAway_IntroTime > 30) {
                rate = (f32)(bombsAway_IntroTime - 30) / 20.0;
                if (rate > 1.0) {
                    rate = 1.0f;
                }
                CRot.y -= rate * 1.1 * rate;
                CZoom -= rate * 7.000000000000001;
                bombsAway_BackY = (f32)(bombsAway_IntroTime - 30) / 30.0 * 5.0 + 147.0;
            }
            if (bombsAway_IntroTime < 60) {
                rate = 1.0 - (f32)bombsAway_IntroTime / 60.0;
                if (rate < 0.0) {
                    rate = 0.0f;
                }
                Center.x = bombsAway_Airship.pos.x + rate * 300.0 * rate;
            } else {
                Center.x = bombsAway_Airship.pos.x;
            }
            if (bombsAway_IntroTime > 92) {
                bombsAway_Airship.pos.x = bombsAway_IntroAirshipStart.pos[1].x;
                bombsAway_Airship.rot.x = bombsAway_IntroAirshipStart.rot[1].x;
                bombsAway_Airship.pos.y = bombsAway_IntroAirshipStart.pos[1].y;
                bombsAway_Airship.rot.y = bombsAway_IntroAirshipStart.rot[1].y;
                bombsAway_Airship.pos.z = bombsAway_IntroAirshipStart.pos[1].z;
                bombsAway_Airship.rot.z = bombsAway_IntroAirshipStart.rot[1].z;
                bombsAway_CameraGameSet();
                CZoom = 1000.0f;
                bombsAway_BackY = 58;
                bombsAway_IntroTime = 0;
                bombsAway_IntroStep++;
            }
            break;
        case 2:
            if (bombsAway_IntroTime == 18) {
                bombsAway_SplashAdd(bombsAway_IntroSplashPos[0].x, bombsAway_IntroSplashPos[0].y, bombsAway_IntroSplashPos[0].z, 1.0f);
                if (bombsAway_IsSoundOn != 0) {
                    bombsAway_SoundPan(HuAudFXPlay(0x28D), &bombsAway_IntroSplashPos[1]);
                }
            }
            if (bombsAway_IntroTime == 27) {
                bombsAway_SplashAdd(bombsAway_IntroSplashPos[1].x, bombsAway_IntroSplashPos[1].y, bombsAway_IntroSplashPos[1].z, 1.0f);
                if (bombsAway_IsSoundOn != 0) {
                    bombsAway_SoundPan(HuAudFXPlay(0x28D), &bombsAway_IntroSplashPos[1]);
                }
            }
            bombsAway_BackY = (CZoom - 1000.0) / 378.0 * 9.0 / 1.5 + 58.0;
            if (bombsAway_BackY > 64) {
                bombsAway_BackY = 64;
            }
            if (CZoom < 1378.0) {
                CZoom += 12.5;
            }
            if (bombsAway_IntroTime >= 30) {
                bombsAway_BackY = 64;
                bombsAway_IntroTime = 0;
                bombsAway_IntroStep++;
            }
            break;
    }
    bombsAway_IntroTime++;
    if (bombsAway_Airship.pos.x > 0.0) {
        if (bombsAway_Airship.pos.x < 250.0) {
            bombsAway_Airship.speed += 0.05;
        }
        if (bombsAway_Airship.speed < 0.0f) {
            bombsAway_Airship.pos.x += bombsAway_Airship.speed;
        }
    }
    SprPosSet(bombsAway_BackSprite, 0, 160, bombsAway_BackY + 8);
}

// Makes the splashes.
void bombsAway_SplashInit(void) {
    Splash *splash = bombsAway_Splashes;
    void *data;
    s16 anim;
    u16 i;

    data = DataRead(0x3B0012);
    bombsAway_SplashAnim = SprAnimRead(data);
    anim = bombsAway_SplashAnim;
    DataClose(data);
    for (i = 0; i < 5; i++, splash++) {
        splash->isActive = 0;
        splash->frame = 0;
        splash->unk08 = 0;
        splash->unk2C = 0;
        splash->unk0C = 0;
        splash->unk06 = 0;
        splash->scale.x = splash->scale.y = splash->scale.z = 1.0f;
        splash->pos.x = splash->pos.y = splash->pos.z = 0.0f;
        splash->model = bombsAway_SplashModelMake(0, SprAnimGet(anim), 0);
        Hu3DModelAttrChange(splash->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Animates the splashes.
void bombsAway_SplashMain(void) {
    Splash *splash = bombsAway_Splashes;
    HuSprRes *anim = SprAnimGet(bombsAway_SplashAnim);
    u16 i;

    for (i = 0; i < 5; i++, splash++) {
        bombsAway_SplashFrameSet(splash->model, anim, splash->frame);
        if (splash->isActive != 0) {
            Hu3DModelAttrChange(splash->model, HU3D_ATTR_DISPOFF, 0);
            splash->frame++;
            if (splash->frame < 16) {
                continue;
            }
            splash->frame = 0;
            splash->isActive = 0;
        }
        Hu3DModelAttrChange(splash->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Starts a splash.
void bombsAway_SplashStart(f32 x, f32 y, f32 z, f32 scale) {
    Splash *splash = bombsAway_Splashes;
    u16 i;

    for (i = 0; i < 5; i++, splash++) {
        if (splash->isActive == 0) {
            splash->isActive = 1;
            splash->pos.x = x;
            splash->pos.y = y;
            splash->pos.z = z;
            splash->scale.x = scale;
            splash->scale.y = scale;
            splash->scale.z = 1.0f;
            Hu3DModelPosSet(splash->model, splash->pos.x, splash->pos.y, splash->pos.z);
            Hu3DModelScaleSet(splash->model, splash->scale.x, splash->scale.y, splash->scale.z);
            break;
        }
    }
}

// Makes the model of a splash.
s16 bombsAway_SplashModelMake(s32 unused, HuSprRes *anim, s32 unused2) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    Vtx *vtx;
    Vtx_t *src;
    s32 model;
    s32 size;
    s32 i;
    s32 j;

    start = gfx = HuMemAlloc(0x200);
    model = Hu3DDisplayListModelCreate(0x8A0, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr |= 0x71010000;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x14, Hu3DMallocTag);
    for (i = 0; i < Hu3DBufNum; i++) {
        vtx = hmf->vtxBuf[i] = HuMemAllocTag(12 * sizeof(Vtx), hmf->memTag);
        src = bombsAway_SplashVtx;
        for (j = 0; j < 12; j++, vtx++) {
            vtx->v = *src++;
        }
    }
    gSPDisplayList(gfx++, osVirtualToPhysical(bombsAway_SplashDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_I,
                           anim->images->width, anim->images->height, 0,
                           G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                           G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    gDPPipeSync(gfx++);
    gSPVertex(gfx++, 0x01000000, 12, 0);
    for (i = 0; i < 3; i++) {
        switch (i) {
            case 0:
                gDPSetPrimColor(gfx++, 0, 0, 0x7E, 0xFF, 0xFF, 0x40);
                break;
            case 1:
                gDPSetPrimColor(gfx++, 0, 0, 0xC8, 0xFF, 0xFF, 0x40);
                break;
            default:
                gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0x40);
                break;
        }
        gDPPipeSync(gfx++);
        gSP2Triangles(gfx++, i * 4, i * 4 + 1, i * 4 + 2, 0, i * 4 + 1, i * 4 + 3, i * 4 + 2, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[0] = hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[0], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->dispList[i + 1] = HuMemAllocTag(0x80, hmf->memTag);
    }
    return model;
}

// Picture of a splash.
void bombsAway_SplashFrameSet(s32 modelId, HuSprRes *anim, s32 frame) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    Gfx **dispList = hmf->dispList;
    Gfx *gfx = dispList[Hu3DBufNo + 1];

    hmf->dispList[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(anim->images[frame].pixels));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->dispList[4]));
    gDPPipeSync(&gfx[3]);
    gSPEndDisplayList(&gfx[4]);
}

/* make a splash that is as large as its distance needs */
void bombsAway_SplashAdd(f32 x, f32 y, f32 z, f32 scale) {
    f32 rate = (z + 2250.0) / 1500.0;

    bombsAway_SplashStart(x, y, z, rate * scale);
}

// Makes the explosions.
void bombsAway_ExplosionInit(void) {
    HmfModel *model;
    s32 i;

    for (i = 0; i < 3; i++) {
        bombsAway_ExplosionModels[i] = ModelRead(0x10013, 0x99);
        Hu3DModelAttrChange(bombsAway_ExplosionModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        model = &HmfModelData[bombsAway_ExplosionModels[i]];
        model->motionTime = 0.0f;
        model->motionSpeed = 0.0f;
        if (model->hmf->colorMotion != NULL) {
            model->hmf->colorMotion->time = 0.0f;
        }
    }
}

// Hides the explosions that are over.
void bombsAway_ExplosionMain(void) {
    HmfModel *model;
    s32 i;

    for (i = 0; i < 3; i++) {
        model = &HmfModelData[bombsAway_ExplosionModels[i]];
        if (model->motionTime >= Hu3DModelMotionMaxTimeGet(bombsAway_ExplosionModels[i])) {
            Hu3DModelAttrChange(bombsAway_ExplosionModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            model->motionTime = 0.0f;
            model->motionSpeed = 0.0f;
            if (model->hmf->colorMotion != NULL) {
                model->hmf->colorMotion->time = 0.0f;
            }
        }
    }
}

/* make an explosion */
void bombsAway_ExplosionStart(f32 x, f32 y, f32 z, s32 type) {
    HmfModel *model;
    f32 scale;
    s32 i;

    for (i = 0; i < 3; i++) {
        model = &HmfModelData[bombsAway_ExplosionModels[i]];
        if (model->attr & 4) {
            if (y < 0.0) {
                y = 0.0f;
            }
            scale = bombsAway_ExplosionScales[type];
            scale = scale * ((z + 2250.0) / 1500.0);
            Hu3DModelAttrChange(bombsAway_ExplosionModels[i], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(bombsAway_ExplosionModels[i], x, y + 20.0, z);
            Hu3DModelScaleSet(bombsAway_ExplosionModels[i], scale, scale, scale);
            model->motionSpeed = 1.0f;
            break;
        }
    }
}

// Asks for the clouds.
void bombsAway_CloudInit(void) {
    bombsAway_IsCloudShown = TRUE;
}

/* the two clouds that drift over the screen */
void bombsAway_CloudMain(void) {
    if (bombsAway_IsCloudShown == 1) {
        if (bombsAway_IntroStep < 2) {
            return;
        }
        bombsAway_Cloud1Sprite = bombsAway_EffectSpriteAdd(3, 0.0f, 1200.0f, 0.0f, 0.5f, -1, 0.5f);
        bombsAway_Cloud2Sprite = bombsAway_EffectSpriteAdd(3, -500.0f, 1000.0f, 0.0f, 0.5f, -1, 0.5f);
        bombsAway_Cloud1Angle = 90;
        bombsAway_Cloud2Angle = 270;
        bombsAway_Cloud1ScaleAngle = bombsAway_Random(360);
        bombsAway_Cloud2ScaleAngle = bombsAway_Random(360);
        if (bombsAway_Cloud2Angle >= 180) {
            bombsAway_Cloud2Dir = 1;
        } else {
            bombsAway_Cloud2Dir = -1;
        }
        if (bombsAway_Cloud1Angle >= 180) {
            bombsAway_Cloud1Dir = 1;
        } else {
            bombsAway_Cloud1Dir = -1;
        }
        bombsAway_CloudY = 0.0f;
        bombsAway_IsCloudShown = 0;
    }
    if (bombsAway_IntroStep == 2) {
        bombsAway_CloudY += 0.5;
    } else {
        bombsAway_Cloud1Angle += bombsAway_Random(5);
        if (bombsAway_Cloud1Angle > 360) {
            bombsAway_Cloud1Angle -= 360;
        }
        bombsAway_Cloud2Angle += bombsAway_Random(5);
        if (bombsAway_Cloud2Angle > 360) {
            bombsAway_Cloud2Angle -= 360;
        }
        bombsAway_Cloud1ScaleAngle += bombsAway_Random(2);
        if (bombsAway_Cloud1ScaleAngle > 360) {
            bombsAway_Cloud1ScaleAngle -= 360;
        }
        bombsAway_Cloud2ScaleAngle += bombsAway_Random(2);
        if (bombsAway_Cloud2ScaleAngle > 360) {
            bombsAway_Cloud2ScaleAngle -= 360;
        }
    }
    if (bombsAway_Cloud2Dir > 0 && bombsAway_Cloud2Angle < 180) {
        bombsAway_Cloud2Dir = -1;
        HuSprAnmModeSet(bombsAway_Cloud1Sprite, 0, HUSPR_ANM_STOP);
        SprBankSet(bombsAway_Cloud1Sprite, 0, 3);
    } else if (bombsAway_Cloud2Dir < 0 && bombsAway_Cloud2Angle > 180) {
        bombsAway_Cloud2Dir = 1;
        HuSprAnmModeSet(bombsAway_Cloud1Sprite, 0, HUSPR_ANM_PINGPONG);
    }
    if (bombsAway_Cloud1Dir > 0 && bombsAway_Cloud1Angle < 180) {
        bombsAway_Cloud1Dir = -1;
        HuSprAnmModeSet(bombsAway_Cloud2Sprite, 0, HUSPR_ANM_STOP);
        SprBankSet(bombsAway_Cloud2Sprite, 0, 3);
    } else if (bombsAway_Cloud1Dir < 0 && bombsAway_Cloud1Angle > 180) {
        bombsAway_Cloud1Dir = 1;
        HuSprAnmModeSet(bombsAway_Cloud2Sprite, 0, HUSPR_ANM_PINGPONG);
    }
    SprPosSet(bombsAway_Cloud1Sprite, 0, sindf(bombsAway_Cloud1Angle * 2) * 10.0f + 130.0f,
              0.0f - cosdf(bombsAway_Cloud2Angle) * 6.0f + bombsAway_CloudY);
    SprPosSet(bombsAway_Cloud2Sprite, 0, sindf(bombsAway_Cloud2Angle * 2) * 10.0f + 170.0f,
              10.0f - cosdf(bombsAway_Cloud1Angle) * 6.0f + bombsAway_CloudY);
    SprScaleSet(bombsAway_Cloud1Sprite, 0, sindf(bombsAway_Cloud1ScaleAngle) / 8.0f + 0.625, sindf(bombsAway_Cloud1ScaleAngle) / 8.0f + 0.625);
    SprScaleSet(bombsAway_Cloud2Sprite, 0, sindf(bombsAway_Cloud2ScaleAngle) / 8.0f + 0.625, sindf(bombsAway_Cloud2ScaleAngle) / 8.0f + 0.625);
}

// Makes the water surface.
void bombsAway_WaterInit(omObjData *obj) {
    obj->func = bombsAway_WaterMain;
    obj->model[0] = ModelRead(0x3B0003, 0x99);
    bombsAway_WaterModel = obj->model[0];
    Hu3DModelVtxBufferCopy(obj->model[0]);
    bombsAway_WaterGridInit(obj->model[0]);
}

// Moves the water surface.
void bombsAway_WaterMain(omObjData *obj) {
    bombsAway_WaterWave(obj->model[0], bombsAway_WaterWaveTime % 361U);
    Hu3DModelTexScrollSet(obj->model[0], bombsAway_WaterTexX, bombsAway_WaterTexY, 32, 32);
    if (omPauseChk() + omAllPauseF == 0) {
        bombsAway_WaterWaveTime++;
        if (bombsAway_IntroStep >= 2) {
            bombsAway_WaterTexX += 0.3;
        } else {
            bombsAway_WaterTexX -= 0.3;
        }
    }
}

// Hides the water surface and frees its data.
void bombsAway_WaterExit(void) {
    Hu3DModelAttrChange(bombsAway_WaterModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuMemFree(bombsAway_WavePoints);
}

// Loads the pictures of the smoke and the clouds.
void bombsAway_EffectSpriteInit(void) {
    void *data;
    u16 i;

    for (i = 0; i < 32; i++) {
        bombsAway_EffectSprites[i].group = -1;
        bombsAway_EffectSprites[i].time = 0;
    }
    data = DataRead(0x3B0011);
    bombsAway_EffectAnims[1] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x3B0010);
    bombsAway_EffectAnims[3] = SprAnimRead(data);
    DataClose(data);
}

// Removes the sprites whose time is over.
void bombsAway_EffectSpriteMain(void) {
    u16 i;

    for (i = 0; i < 32; i++) {
        if (bombsAway_EffectSprites[i].type <= 32) {
            if (bombsAway_EffectSprites[i].time == 1) {
                SprKill(bombsAway_EffectSprites[i].group);
                bombsAway_EffectSprites[i].group = -1;
            }
            if (bombsAway_EffectSprites[i].time > 0) {
                bombsAway_EffectSprites[i].time -= 1;
            }
        }
    }
}

// Makes smoke or a cloud.
s16 bombsAway_EffectSpriteAdd(s16 type, f32 x, f32 y, f32 z, f32 scale, s16 time, f32 speed) {
    u16 i;

    if ((type & 0xFFFF) > 32U) {
        return 0;
    }
    if (speed <= 0.0f) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        if (bombsAway_EffectSprites[i].time == 0 && bombsAway_EffectSprites[i].group == -1) {
            bombsAway_EffectSprites[i].time = time;
            bombsAway_EffectSprites[i].type = type;
            bombsAway_EffectSprites[i].group = SprCreate(1, 0);
            SprAnimSet(bombsAway_EffectSprites[i].group, 0, bombsAway_EffectAnims[type], 0);
            HuSprAnmSpeedSet(bombsAway_EffectSprites[i].group, 0, speed);
            if (type != 3) {
                HuSprAnmModeSet(bombsAway_EffectSprites[i].group, 0, HUSPR_ANM_LOOP);
            } else {
                HuSprAnmModeSet(bombsAway_EffectSprites[i].group, 0, HUSPR_ANM_PINGPONG);
            }
            if (type != 3) {
                SprAttrSet(bombsAway_EffectSprites[i].group, 0, 0x100C);
            } else {
                SprAttrSet(bombsAway_EffectSprites[i].group, 0, 0x503C);
            }
            if ((u16)type < 2) {
                HuSprColorAlphaSet(bombsAway_EffectSprites[i].group, 0, 255, 255, 255, 255);
            }
            SprPos3DSet(bombsAway_EffectSprites[i].group, 0, 0, x, y, z);
            switch (type) {
                case 0:
                    bombsAway_EffectSprites[i].scale = scale * 0.6;
                    break;
                case 1:
                    bombsAway_EffectSprites[i].scale = scale * 0.5;
                    break;
                case 2:
                    bombsAway_EffectSprites[i].scale = scale * 0.08;
                    break;
                case 3:
                    bombsAway_EffectSprites[i].scale = scale;
                    break;
            }
            SprScaleSet(bombsAway_EffectSprites[i].group, 0, bombsAway_EffectSprites[i].scale, bombsAway_EffectSprites[i].scale);
            break;
        }
    }
    return bombsAway_EffectSprites[i].group;
}

/* random number below n */
u16 bombsAway_Random(u32 n) {
    bombsAway_RandomSeed = (bombsAway_RandomSeed * 0x19971204 + 0x19760831) >> 16;
    return (n != 0) ? bombsAway_RandomSeed % n : bombsAway_RandomSeed;
}

// Makes the airship.
void bombsAway_AirshipInit(omObjData *obj) {
    GunOrder *order;
    u16 i;

    obj->func = bombsAway_AirshipMain;
    obj->model[0] = ModelRead(0x3B0004, 0x99);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    HmfModelData[obj->model[0]].motionTime = 0.0f;
    obj->model[1] = ModelRead(0x3B000C, 0x499);
    HmfModelData[obj->model[1]].motionSpeed = 0.0f;
    HmfModelData[obj->model[1]].motionTime = 0.0f;
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = -30.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    bombsAway_Airship.pos.x = 150.0f;
    bombsAway_Airship.pos.y = -50.0f;
    bombsAway_Airship.pos.z = -2250.0f;
    bombsAway_Airship.speed = -3.5f;
    bombsAway_Airship.rot.x = 0.0f;
    bombsAway_Airship.rot.y = 50.0f;
    bombsAway_Airship.rot.z = 0.0f;
    order = bombsAway_GunOrders;
    for (i = 0; i < 3; i++, order++) {
        order->unk14 = 0;
        order->unk10 = 0;
        order->isActive = 0;
        order->type = 0;
    }
}

// Moves the airship and fires its guns.
void bombsAway_AirshipMain(omObjData *obj) {
    HmfModel *gunModel;
    HmfModel *bigGunModel;
    GunOrder *order;
    f32 sway;
    u16 i;

    bombsAway_IntroMain();
    if ((bombsAway_AirshipSwayAngle += 2) >= 360) {
        bombsAway_AirshipSwayAngle -= 360;
    }
    if ((bombsAway_AirshipBobAngle += 4) >= 360) {
        bombsAway_AirshipBobAngle -= 360;
    }
    sway = sindf(bombsAway_AirshipSwayAngle) * 10.0 + 50.0;
    bombsAway_Airship.rot.z = sindf(bombsAway_AirshipSwayAngle) * 3.0f;
    omSetRot(obj, bombsAway_Airship.rot.x, bombsAway_Airship.rot.y, bombsAway_Airship.rot.z);
    omSetTra(obj, bombsAway_Airship.pos.x, bombsAway_Airship.pos.y - 75.0 + sway, bombsAway_Airship.pos.z);
    Hu3DModelRotSet(obj->model[1], bombsAway_Airship.rot.x, bombsAway_Airship.rot.y, bombsAway_Airship.rot.z);
    Hu3DModelPosSet(obj->model[1], bombsAway_Airship.pos.x, bombsAway_Airship.pos.y - 75.0, bombsAway_Airship.pos.z);
    gunModel = &HmfModelData[obj->model[0]];
    bigGunModel = &HmfModelData[obj->model[1]];
    order = bombsAway_GunOrders;
    for (i = 0; i < 3; i++, order++) {
        if (order->isActive) {
            if (i < 2) {
                bombsAway_ShellStart(i, order->target.x, order->target.z, order->speed, order->type);
                order->isActive = 0;
            } else if (gunModel->motionTime == 0.0) {
                gunModel->motionSpeed = 0.5f;
                order->time = 0;
                if (bombsAway_IsSoundOn != 0) {
                    HuAudFXPlay(0x292);
                }
            } else if (gunModel->motionTime >= 5.0 && bigGunModel->motionTime == 0.0) {
                bigGunModel->motionSpeed = 0.5f;
            } else if (gunModel->motionTime >= 90.0) {
                if (order->time == 0) {
                    if (bombsAway_IsSoundOn != 0) {
                        HuAudFXPlay(0x293);
                    }
                } else if (order->time > 10) {
                    bombsAway_ShellStart(i, order->target.x, order->target.z, order->speed, order->type);
                    order->isActive = 0;
                }
                order->time++;
            }
        }
    }
}

/* tell the airship to fire a shell */
s32 bombsAway_AirshipFire(f32 x, f32 z, f32 speed, u16 type) {
    GunOrder *order;
    s32 i;

    if (type == 3) {
        order = &bombsAway_GunOrders[2];
        if (order->isActive) {
            return FALSE;
        }
        order->isActive = TRUE;
        order->time = 0;
        order->type = type;
        order->speed = speed;
        order->target.x = x;
        order->target.z = z;
        return TRUE;
    }
    for (i = 0; i < 2; i++) {
        if (++bombsAway_GunOrderNo >= 2) {
            bombsAway_GunOrderNo = 0;
        }
        order = &bombsAway_GunOrders[bombsAway_GunOrderNo];
        if (!order->isActive) {
            order->isActive = TRUE;
            order->time = 0;
            order->type = type;
            order->speed = speed;
            order->target.x = x;
            order->target.z = z;
            return TRUE;
        }
    }
    return FALSE;
}

/* fire a shell from a gun of the airship */
void bombsAway_ShellStart(u16 gun, f32 x, f32 z, f32 speed, u16 type) {
    Shell *shell = bombsAway_Shells;
    f32 dx;
    f32 dz;
    u16 i;

    for (i = 0; i < 8; i++, shell++) {
        if (!shell->isActive) {
            break;
        }
    }
    if (i >= 8) {
        return;
    }
    bombsAway_ShellReset(i, gun);
    shell->target.x = x;
    shell->target.y = 0.0f;
    shell->target.z = z;
    switch (type) {
        case 2:
            shell->target.z += 120.0;
            break;
        case 3:
            shell->target.z += 100.0;
            break;
    }
    shell->speed = speed;
    shell->type = type;
    shell->pos.x += bombsAway_Airship.pos.x;
    shell->pos.y += bombsAway_Airship.pos.y;
    shell->pos.z += bombsAway_Airship.pos.z;
    dx = shell->pos.x - shell->target.x;
    dz = shell->pos.z - shell->target.z;
    if (dx != 0.0f) {
        shell->move.x = -(dx / 30.0 * shell->speed);
    } else {
        shell->move.x = 0.0f;
    }
    if (dz != 0.0f) {
        shell->move.z = -(dz / 30.0 * shell->speed);
    } else {
        shell->move.z = 0.0f;
    }
    shell->move.y = 0.0f;
    shell->length = 30.0f / shell->speed;
    shell->rise = shell->firstHeight = shell->pos.y;
    shell->riseScale = bombsAway_ShellRiseScales[shell->type];
    shell->angle = bombsAway_ShellAngles[shell->type];
    shell->firstRise = sindf(shell->angle) * shell->riseScale;
    shell->angleStep = (180.0 - shell->angle) / (f32)shell->length;
    shell->isActive = TRUE;
    switch (type) {
        case 0:
        case 1:
            Hu3DModelAttrChange(shell->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(shell->model[0], shell->pos.x, shell->pos.y, shell->pos.z);
            if (bombsAway_IsSoundOn != 0) {
                HuAudFXPlay(0x28C);
            }
            break;
        case 2:
            Hu3DModelAttrChange(shell->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(shell->model[1], shell->pos.x, shell->pos.y, shell->pos.z);
            if (bombsAway_IsSoundOn != 0) {
                HuAudFXPlay(0x28C);
            }
            break;
        case 3:
            Hu3DModelAttrChange(shell->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(shell->model[2], shell->pos.x, shell->pos.y, shell->pos.z);
            break;
    }
    Hu3DModelAttrChange(shell->model[3], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(shell->model[3], shell->pos.x, 0.0f, shell->pos.z);
    switch (shell->type) {
        case 0:
            if (gun == 0) {
                bombsAway_EffectSpriteAdd(1, shell->pos.x, shell->pos.y, bombsAway_Airship.pos.z, 2.0f, 16, 1.0f);
            } else {
                bombsAway_EffectSpriteAdd(1, shell->pos.x + 70.0, shell->pos.y + 30.0, bombsAway_Airship.pos.z, 2.0f, 16, 1.0f);
            }
            break;
        case 1:
        case 2:
            bombsAway_EffectSpriteAdd(1, shell->pos.x, shell->pos.y, shell->pos.z, 1.0f, 16, 1.0f);
            break;
        case 3:
            bombsAway_EffectSpriteAdd(1, shell->pos.x + 50.0, shell->pos.y + 50.0, shell->pos.z, 1.5f, 16, 1.0f);
            bombsAway_EffectSpriteAdd(1, shell->pos.x - 50.0, shell->pos.y + 50.0, shell->pos.z, 1.5f, 16, 1.0f);
            bombsAway_EffectSpriteAdd(1, shell->pos.x + 50.0, shell->pos.y - 50.0, shell->pos.z, 1.5f, 16, 1.0f);
            bombsAway_EffectSpriteAdd(1, shell->pos.x - 50.0, shell->pos.y - 50.0, shell->pos.z, 1.5f, 16, 1.0f);
            bombsAway_EffectSpriteAdd(1, shell->pos.x, shell->pos.y, shell->pos.z, 1.0f, 16, 1.0f);
            break;
    }
}

/* put a shell back into a gun */
void bombsAway_ShellReset(u16 no, u16 gun) {
    Shell *shell = &bombsAway_Shells[no];

    shell->isActive = FALSE;
    shell->scale = 1.0f;
    shell->time = 0;
    switch (gun) {
        case 0:
            shell->pos.x = -200.0f;
            shell->pos.y = 200.0f;
            shell->pos.z = 200.0f;
            break;
        case 1:
            shell->pos.x = 200.0f;
            shell->pos.y = 200.0f;
            shell->pos.z = 200.0f;
            break;
        case 2:
            shell->pos.x = 50.0f;
            shell->pos.y = 300.0f;
            shell->pos.z = 300.0f;
            break;
    }
    Hu3DModelAttrChange(shell->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(shell->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(shell->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(shell->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    shell->move.x = shell->move.y = shell->move.z = 0.0f;
}

// Makes the shells.
void bombsAway_ShellInit(void) {
    Shell *shell = bombsAway_Shells;
    u16 i;

    for (i = 0; i < 8; i++, shell++) {
        if (i == 0) {
            shell->model[0] = ModelRead(0x3B0000, 0x99);
            shell->model[1] = ModelRead(0x3B000D, 0x99);
            shell->model[2] = ModelRead(0x3B0001, 0x99);
            shell->model[3] = ModelRead(0x3B0005, 0x99);
            HmfModelData[shell->model[0]].hmf->nodes->mtx[3][2] = -5.0f;
        } else {
            shell->model[0] = Hu3DModelLink(bombsAway_Shells[0].model[0]);
            shell->model[1] = Hu3DModelLink(bombsAway_Shells[0].model[1]);
            shell->model[2] = Hu3DModelLink(bombsAway_Shells[0].model[2]);
            shell->model[3] = Hu3DModelLink(bombsAway_Shells[0].model[3]);
        }
        bombsAway_ShellReset(i, 0);
    }
}

/* move the shells */
void bombsAway_ShellMain(void) {
    Shell *shell;
    IslandPoint point;
    Vec dir;
    f32 rise;
    f32 size;
    f32 scale;
    s32 hit;
    s16 model;
    u16 i;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 6 plain rewrites do not match either.
    // Mark accepted this one for the review.
    s32 unused[4];

    for (i = 0; i < 8; i++) {
        shell = &bombsAway_Shells[i];
        if (shell->isActive) {
            if (shell->pos.x > 2500.0) {
                bombsAway_ShellReset(i, 0);
                continue;
            }
            if (shell->type == 0 && shell->move.y < 0.0f) {
                bombsAway_ShellReset(i, 0);
                continue;
            }
            hit = bombsAway_ShellMoveHit(&shell->pos, &shell->move, &shell->pos);
            if (hit != 0) {
                size = (shell->pos.z + 2250.0) / 150.0;
                if (hit > 0) {
                    if (bombsAway_IsSoundOn != 0) {
                        HuAudFXPlay((shell->type == 3) ? 0x294 : 0x28E);
                    }
                    if (size < 0.0f) {
                        size = 0.0f;
                    }
                    bombsAway_ExplosionStart(shell->pos.x, shell->pos.y, shell->pos.z, shell->type);
                    bombsAway_IslandHit(shell->pos.x, shell->pos.z, bombsAway_ShellPowers[shell->type]);
                    bombsAway_BlastAdd(bombsAway_ShellBlastTimes[shell->type], shell->pos.x, shell->pos.y, shell->pos.z,
                                  bombsAway_ShellBlastRadii[shell->type] * 100.0, bombsAway_ShellBlastIsDome[shell->type]);
                } else {
                    if (bombsAway_IsSoundOn != 0) {
                        bombsAway_SoundPan(HuAudFXPlay(0x28D), &shell->pos);
                    }
                    bombsAway_IslandHit(shell->pos.x, shell->pos.z, -1.0f);
                    bombsAway_SplashAdd(shell->pos.x, 0.0f, shell->pos.z, 1.0f);
                }
                bombsAway_ShellReset(i, 0);
            } else {
                shell->pos.x += shell->move.x;
                shell->pos.z += shell->move.z;
                if (shell->time >= shell->length) {
                    rise = shell->rise - 30.0;
                } else {
                    shell->angle += shell->angleStep;
                    rise = sindf(shell->angle) * shell->riseScale;
                }
                shell->pos.y = rise + shell->firstHeight - shell->firstRise;
                shell->move.y = rise - shell->rise;
                shell->rise = rise;
                shell->time++;
                bombsAway_BlastAdd(1, shell->pos.x, shell->pos.y, shell->pos.z, 50.0f, 0);
                if (shell->pos.z <= -750.0) {
                    shell->scale = -(750.0 / shell->pos.z);
                }
            }
        }
        switch (shell->type) {
            case 2:
            case 3:
                model = shell->model[shell->type - 1];
                dir.x = shell->move.x;
                dir.y = shell->move.y;
                dir.z = shell->move.z;
                bombsAway_VecNormalize(&dir.x);
                bombsAway_DirToAngles(&dir.x, &point.pos.x);
                Hu3DModelRotSet(model, point.pos.x, point.pos.y, point.pos.z);
                break;
            default:
                model = shell->model[0];
                Hu3DModelRotSet(shell->model[0], 0.0f, 0.0f, 0.0f);
                break;
        }
        scale = shell->scale * 1.1 * 0.2 * 5.0;
        Hu3DModelScaleSet(model, scale, scale, scale);
        Hu3DModelScaleSet(shell->model[3], scale, scale, scale);
        Hu3DModelPosSet(model, shell->pos.x, shell->pos.y, shell->pos.z);
        if (bombsAway_IslandPointGet(&shell->pos, &point)) {
            Hu3DModelPosSet(shell->model[3], shell->pos.x, point.pos.y, shell->pos.z);
            Hu3DModelRotSet(shell->model[3], point.rot.x, point.rot.y, point.rot.z);
        } else {
            Hu3DModelPosSet(shell->model[3], shell->pos.x, 100.0f, shell->pos.z);
            Hu3DModelRotSet(shell->model[3], 0.0f, 0.0f, 0.0f);
        }
    }
}

/* find the column and row of every vertex of the water surface */
void bombsAway_WaterGridInit(s16 model) {
    s16 xs[32];
    s16 zs[32];
    HmfData *hmf = HmfModelData[model].hmf;
    Vtx *vtx = hmf->vtx;
    s16 rows = 0;
    s16 columns = 0;
    s16 count = hmf->vtxNum;
    s16 i;
    s16 j;

    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columns; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= columns) {
            xs[columns] = vtx->v.ob[0];
            columns++;
        }
        for (j = 0; j < rows; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= rows) {
            zs[rows] = vtx->v.ob[2];
            rows++;
        }
    }
    bombsAway_Sort(xs, columns);
    bombsAway_Sort(zs, rows);
    bombsAway_WavePoints = HuMemAllocTag(count * sizeof(WavePoint), OM_OBJ_TAG);
    for (i = 0; i < count; i++) {
        bombsAway_WavePoints[i].isMoving = TRUE;
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columns; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= columns) {
            j = columns - 1;
        }
        bombsAway_WavePoints[i].column = j;
        if (j == 0 || j == columns - 1) {
            bombsAway_WavePoints[i].isMoving = FALSE;
        }
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < rows; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= rows) {
            j = rows - 1;
        }
        bombsAway_WavePoints[i].row = j;
        if (j == 0 || j == rows - 1) {
            bombsAway_WavePoints[i].isMoving = FALSE;
        }
    }
    bombsAway_WaveGridSize.width = abs(xs[0] - xs[1]);
    bombsAway_WaveGridSize.depth = abs(zs[0] - zs[1]);
}

/* let the water surface wave */
void bombsAway_WaterWave(s16 model, s32 angle) {
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 1 plain rewrite does not match either.
    // Mark accepted this one for the review.
    s32 unused[4];
    u16 isStart = 0;
    HmfData *hmf = HmfModelData[model].hmf;
    WavePoint *point = bombsAway_WavePoints;
    Vtx *src = hmf->vtx;
    Vtx *dst = hmf->vtxBuf[Hu3DBufNo];
    u16 count = hmf->vtxNum;
    f32 slide = sindf(angle);
    f32 lift = sindf(angle * 2);
    // Unused in the game: never read, but the ROM makes this call.
    f32 rest = sindf(angle);
    f32 width = bombsAway_WaveGridSize.width / 6 * HmfModelData[model].scale.x;
    f32 height = bombsAway_WaveGridSize.width / 10 * HmfModelData[model].scale.y;
    u16 i;

    if (angle == 0) {
        isStart++;
    }
    for (i = 0; i < count; i++) {
        if (point->isMoving) {
            if (point->row & 1) {
                dst->v.ob[0] = src->v.ob[0] + slide * width;
            } else {
                dst->v.ob[0] = src->v.ob[0] - slide * width;
            }
            if (isStart & 1) {
                if ((point->column & 1) && (point->row & 1)) {
                    dst->v.ob[1] = src->v.ob[1] + lift * height;
                } else if ((point->column + point->row) & 1) {
                    dst->v.ob[1] = src->v.ob[1] - lift * height;
                } else {
                    dst->v.ob[1] = src->v.ob[1];
                }
            } else {
                if (!(point->column & 1) && !(point->row & 1)) {
                    dst->v.ob[1] = src->v.ob[1] + lift * height;
                } else if ((point->column & 1) && (point->row & 1)) {
                    dst->v.ob[1] = src->v.ob[1] - lift * height;
                } else {
                    dst->v.ob[1] = src->v.ob[1];
                }
            }
        } else {
            dst->v.ob[0] = src->v.ob[0];
            dst->v.ob[1] = src->v.ob[1];
            dst->v.ob[2] = src->v.ob[2];
        }
        src++;
        dst++;
        point++;
    }
}

/* sort numbers from small to large */
void bombsAway_Sort(s16 *values, u16 count) {
    s16 temp;
    u16 i;
    u16 j;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (values[i] > values[j]) {
                temp = values[i];
                values[i] = values[j];
                values[j] = temp;
            }
        }
    }
}
