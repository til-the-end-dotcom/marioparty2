/*
 * Hot Rope Jump, the rope and the stage: lights on the floor, torches, and the 13 flames of the rope.
 * The flames first hop in a circle around one that stands in the middle, then line up and turn
 * (FLAME_... in the segments).
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_0C.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "game/util.h"
#include "math.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "libfuncs.h"

#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)
#define ABS(x) ((x) < 0 ? -(x) : (x))

/* what the flames of the rope do */
enum {
    FLAME_HOP = 0, /* the flames hop in a circle around the first one */
    FLAME_JUMP_START = 1,
    FLAME_JUMP = 2, /* they jump to their places */
    FLAME_LINE_UP = 3,
    FLAME_TURN = 4, /* they turn as a rope */
    FLAME_GO_OUT = 5
};

/* steps of the torches */
enum {
    TORCH_OFF = 0, /* near view; the camera moves back at the end */
    TORCH_LIGHT_UP = 1,
    TORCH_BURN = 2, /* until the rope turns */
    TORCH_GAME = 3, /* until the rope stops */
    TORCH_ROOM_LIGHT = 4 /* the room gets bright */
};

extern f32 hotRopeJump_light; // brightness of the scene
extern f32 hotRopeJump_lightTarget; // brightness that light moves to
extern f32 hotRopeJump_lastLight; // brightness for which the colors were computed
extern f32 hotRopeJump_flameScale; // size of the flames, larger in the dark
extern Gfx hotRopeJump_floorSetupDl[]; // display list with the settings for the floor
extern u8 hotRopeJump_ambientDark[]; // ambient color in the dark
extern u8 hotRopeJump_ambientBright[]; // ambient color when it is bright
extern u8 hotRopeJump_diffuseDark[]; // diffuse color in the dark
extern u8 hotRopeJump_diffuseBright[]; // diffuse color when it is bright
extern u16 hotRopeJump_floorDark[]; // color of the floor in the dark
extern u16 hotRopeJump_floorBright[]; // color of the floor when it is bright
extern f32 hotRopeJump_floorLight; // brightness for which the floor was computed
extern Vtx hotRopeJump_torchVtx[]; // vertices of the flame of a torch
extern s16 hotRopeJump_torchStep; // step of the torches (TORCH_...)
extern s16 hotRopeJump_torchTimer; // frames in the step
extern s16 hotRopeJump_torchTimes[]; // length of each step, 0 the end
extern Vtx hotRopeJump_ropeVtx[]; // vertices of the flame of the rope
extern s16 hotRopeJump_ropeTimer; // frames for ropeStep
extern s16 hotRopeJump_ropeStep; // counts through ropeTimes, not used
extern s16 hotRopeJump_ropeTimes[]; // lengths for ropeStep, 0 the end
extern u8 hotRopeJump_paletteDark[][4]; // colors of the flames in the dark
extern u8 hotRopeJump_paletteBright[][4]; // colors of the flames when it is bright
extern RopePalette hotRopeJump_flamePalette; // current colors of the flames
extern u8 hotRopeJump_lightColors[]; // ambient and diffuse color of the scene
extern u16 hotRopeJump_floorColor[]; // color of the floor
extern s16 hotRopeJump_endLight; // number of the light in the middle after the game
extern RopeLight hotRopeJump_lights[ROPE_LIGHT_MAX]; // the lights on the floor
extern u16 hotRopeJump_lightNum; // number of lights
extern s16 hotRopeJump_floorModel; // model of the floor
extern s16 hotRopeJump_floorAnim; // picture of the floor
extern Gfx *hotRopeJump_floorDl; // display list of the floor
extern s16 hotRopeJump_isRopeTurning; // the rope turns
extern f32 hotRopeJump_ropeSpeed; // speed of the rope for the drawing
extern s16 hotRopeJump_torchShadowAnim; // picture of the shadow of a torch
extern s16 hotRopeJump_flameAnim; // pictures of the flames
extern s16 hotRopeJump_ropeShadowAnim; // picture of the shadow of the rope
extern s16 hotRopeJump_ropeFlameAnim; // pictures of the flames of the rope
extern f32 hotRopeJump_billMtx[4][4]; // matrix that turns the flames towards the camera
extern Vec hotRopeJump_startCenter; // place the camera looks at while the torches are lit
extern Vec hotRopeJump_endCenter; // place the camera looks at after that
extern Vec hotRopeJump_startRot; // rotation of the camera while the torches are lit
extern Vec hotRopeJump_endRot; // rotation of the camera after that
extern f32 hotRopeJump_startZoom; // distance of the camera while the torches are lit
extern f32 hotRopeJump_endZoom; // distance of the camera after that
extern RopePaletteBuffer hotRopeJump_paletteBuffers[]; // colors of the flames for each buffer
extern HmfBakedMotion *hotRopeJump_stageMotion; // motion of the stage that was computed ahead
extern RopeSegment *hotRopeJump_segments; // flames of the rope
extern RopeSegment *hotRopeJump_torches; // flames of the torches
extern s32 hotRopeJump_lightModel; // model of the player at the front, takes the color of the scene light

int abs(int);
HmfBakedMotion *hotRopeJump_MotionBake(s16 model, s16 step);
void hotRopeJump_StageCreate(void);
void hotRopeJump_StageKill(void);
void hotRopeJump_SceneLightSet(f32 angle);
void hotRopeJump_StageInit(omObjData *obj);
void hotRopeJump_StageMain(omObjData *obj);
s16 hotRopeJump_LightCreate(f32 x, f32 y, f32 z, f32 radius);
void hotRopeJump_LightPosSet(s16 no, f32 x, f32 y, f32 z);
void hotRopeJump_LightRadiusSet(s16 no, f32 radiusX, f32 radiusZ);
void hotRopeJump_LightOff(s16 no);
void hotRopeJump_LightFade(s16 no, s32 time);
void hotRopeJump_FloorDraw(Gfx **gfx, s32 unused1, s32 unused2);
s16 hotRopeJump_FloorModelCreate(void);
void hotRopeJump_TorchInit(omObjData *obj);
void hotRopeJump_TorchMain(omObjData *obj);
void hotRopeJump_RopeInit(omObjData *obj);
void hotRopeJump_RopeMain(omObjData *obj);
s32 hotRopeJump_FlameModelCreate(Vtx *vtx, HuSprRes *shadow, HuSprRes *sprite);
void hotRopeJump_FlameDraw(RopeSegment *segment, Vtx *src, HuSprRes *sprite);
void hotRopeJump_PaletteUpdate(f32 t);
f32 hotRopeJump_Lerp(f32 from, f32 to, f32 t);
void hotRopeJump_RopeStart(void);
void hotRopeJump_RopeStop(void);
void hotRopeJump_RopeSpeedSet(f32 speed);
void hotRopeJump_DarknessSet(f32 dark);
void hotRopeJump_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);

// Sets up the lights on the floor and adds the stage, the torches and the rope.
void hotRopeJump_StageCreate(void) {
    RopeLight *light = hotRopeJump_lights;
    s32 i;

    for (i = 0; i < ROPE_LIGHT_MAX; i++, light++) {
        light->active = 0;
        light->x = light->y = light->z = 0;
        light->radius = light->scale = light->radiusSquare = 0;
        light->radiusStart = light->time = light->timeMax = 0;
    }
    hotRopeJump_isRopeTurning = 0;
    hotRopeJump_ropeSpeed = 1.0f;
    omAddObj(10, 3, 0, -1, hotRopeJump_StageInit);
    omAddObj(8, 2, 0, -1, hotRopeJump_TorchInit);
    omAddObj(9, 13, 0, -1, hotRopeJump_RopeInit);
    HmfLightMaxSet(4);
    HmfLightColorSet(4, 0, 0, 0);
}

// Frees the memory of the rope, the torches and the stage.
void hotRopeJump_StageKill(void) {
    HuMemFree(hotRopeJump_segments);
    HuMemFree(hotRopeJump_torches);
    Hu3DMotionBakeKill(hotRopeJump_stageMotion);
}

// Sets the lights of the scene. The brightness changes the colors; one light shines from the side of the rope.
void hotRopeJump_SceneLightSet(f32 angle) {
    HuCamera *camera = gCameraList;
    f32 mtx[4][4];
    f32 dir[3];

    if (hotRopeJump_lastLight != hotRopeJump_light) {
        hotRopeJump_lightColors[0] = hotRopeJump_Lerp(hotRopeJump_ambientDark[0], hotRopeJump_ambientBright[0], hotRopeJump_light);
        hotRopeJump_lightColors[1] = hotRopeJump_Lerp(hotRopeJump_ambientDark[1], hotRopeJump_ambientBright[1], hotRopeJump_light);
        hotRopeJump_lightColors[2] = hotRopeJump_Lerp(hotRopeJump_ambientDark[2], hotRopeJump_ambientBright[2], hotRopeJump_light);
        hotRopeJump_lightColors[3] = hotRopeJump_Lerp(hotRopeJump_diffuseDark[0], hotRopeJump_diffuseBright[0], hotRopeJump_light);
        hotRopeJump_lightColors[4] = hotRopeJump_Lerp(hotRopeJump_diffuseDark[1], hotRopeJump_diffuseBright[1], hotRopeJump_light);
        hotRopeJump_lightColors[5] = hotRopeJump_Lerp(hotRopeJump_diffuseDark[2], hotRopeJump_diffuseBright[2], hotRopeJump_light);
        HmfLightColorSet(0, hotRopeJump_lightColors[0], hotRopeJump_lightColors[1], hotRopeJump_lightColors[2]);
        HmfLightColorSet(3, hotRopeJump_lightColors[3], hotRopeJump_lightColors[4], hotRopeJump_lightColors[5]);
        if (hotRopeJump_lightModel != -1) {
            Hu3DModelLightColorSet(hotRopeJump_lightModel, hotRopeJump_lightColors[3], hotRopeJump_lightColors[4], hotRopeJump_lightColors[5]);
        }
    }
    HmfLightColorSet(2, 0, 0, 0);
    HuMtxLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    hotRopeJump_MtxVecApply(mtx, cosdf(angle) * 100.0, sindf(angle) * 100.0, 0.0f, dir);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 0.0f, 0.0f, -100.0f);
    HmfLightDirSet(3, dir[0], dir[1], dir[2]);
}

// Loads the stage.
void hotRopeJump_StageInit(omObjData *obj) {
    obj->func = hotRopeJump_StageMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    hotRopeJump_floorAnim = espFileLoad(0x1D0002);
    obj->model[0] = hotRopeJump_FloorModelCreate();
    obj->model[1] = ModelRead3(0x1D0000, 0x219);
    HmfModelData[obj->model[1]].motionSpeed = 0.5f;
    obj->model[2] = ModelRead3(0x1D0001, 0x219);
    HmfModelData[obj->model[2]].motionSpeed = 1.5f;
    hotRopeJump_stageMotion = hotRopeJump_MotionBake(obj->model[2], 2);
}

// Moves the stage and brings the brightness to its target.
void hotRopeJump_StageMain(omObjData *obj) {
    if (!IS_PAUSED()) {
        HmfModel *model = &HmfModelData[obj->model[2]];

        model->motionTime += model->motionSpeed;
        if (model->motionTime >= 20.0) {
            model->motionTime = 0.0f;
        }
        Hu3DMotionBakeSet(obj->model[2], hotRopeJump_stageMotion, model->motionTime);
        if (hotRopeJump_light > hotRopeJump_lightTarget) {
            hotRopeJump_light -= 0.05;
        } else if (hotRopeJump_lightTarget > hotRopeJump_light) {
            hotRopeJump_light += 0.05;
        }
        if (hotRopeJump_lastLight != hotRopeJump_light) {
            hotRopeJump_flameScale = 0.9 - hotRopeJump_light * 0.4;
        }
        hotRopeJump_SceneLightSet(hotRopeJump_segments[6].swing);
    }
    hotRopeJump_PaletteUpdate(hotRopeJump_light);
    if (hotRopeJump_lastLight != hotRopeJump_light) {
        hotRopeJump_lastLight = hotRopeJump_light;
    }
}

// Adds a light on the floor.
s16 hotRopeJump_LightCreate(f32 x, f32 y, f32 z, f32 radius) {
    RopeLight *light = hotRopeJump_lights;
    s32 i;

    for (i = 0; i < ROPE_LIGHT_MAX; i++, light++) {
        if (light->active == 0) {
            break;
        }
    }
    if (i < ROPE_LIGHT_MAX) {
        light->active = 1;
        hotRopeJump_LightPosSet(i, x, y, z);
        hotRopeJump_LightRadiusSet(i, radius, radius);
        hotRopeJump_lightNum++;
    } else {
        i = -1;
    }
    return i;
}

// Sets the position of a light.
void hotRopeJump_LightPosSet(s16 no, f32 x, f32 y, f32 z) {
    hotRopeJump_lights[no].x = x;
    hotRopeJump_lights[no].y = y;
    hotRopeJump_lights[no].z = z;
}

// Sets the radius of a light.
void hotRopeJump_LightRadiusSet(s16 no, f32 radiusX, f32 radiusZ) {
    hotRopeJump_lights[no].radius = radiusX;
    hotRopeJump_lights[no].scale = radiusX / radiusZ;
    hotRopeJump_lights[no].radiusSquare = radiusX * radiusX;
    hotRopeJump_lights[no].active = 1;
}

// Switches a light off.
void hotRopeJump_LightOff(s16 no) {
    hotRopeJump_lights[no].active = 0;
}

// Lets a light on the floor go out. The division in FloorDraw gives 0, so it goes out at once.
void hotRopeJump_LightFade(s16 no, s32 time) {
    if (hotRopeJump_lights[no].timeMax == 0) {
        hotRopeJump_lights[no].time = time;
        hotRopeJump_lights[no].timeMax = time;
        hotRopeJump_lights[no].radiusStart = hotRopeJump_lights[no].radius;
    }
}

// Draws the floor with its light.
void hotRopeJump_FloorDraw(Gfx **gfx, s32 unused1, s32 unused2) {
    RopeLight *lights[ROPE_LIGHT_MAX + 1];
    RopeLight *light;
    RopeLight **lightPtr;
    HmfData *hmf;
    Vtx *vtx;
    f32 inner;
    f32 ratio;
    f32 total;
    s32 count;
    s32 range;
    s32 dx;
    s32 dz;
    s32 dist;
    s16 vtxCount;
    s32 i;

    if (hotRopeJump_floorLight != hotRopeJump_light) {
        for (i = 0; i < 3; i++) {
            hotRopeJump_floorColor[i] = (u8)hotRopeJump_Lerp(hotRopeJump_floorDark[i], hotRopeJump_floorBright[i], hotRopeJump_light);
        }
        hotRopeJump_floorLight = hotRopeJump_light;
    }
    for (i = 0, light = hotRopeJump_lights; i < ROPE_LIGHT_MAX; i++, light++) {
        if (light->active != 0 && light->time != 0) {
            light->time--;
            if (light->time <= 0) {
                light->time = 0;
                light->timeMax = 0;
                light->active = 0;
            } else {
                light->radius = light->time / light->timeMax * light->radiusStart;
            }
        }
    }
    count = 0;
    for (i = 0; i < ROPE_LIGHT_MAX; i++) {
        light = &hotRopeJump_lights[i];
        if (light->active != 0 && light->radius > 10.0) {
            lights[count++] = light;
        }
    }
    lights[count] = NULL;
    hmf = HmfModelData[hotRopeJump_floorModel].hmf;
    vtx = hmf->vtxBuf[Hu3DBufNo];
    vtxCount = ROPE_FLOOR_VTX_MAX;
    for (i = 0; i < vtxCount; i++, vtx++) {
        total = 0.0f;
        if (vtx->v.flag != 0) {
            lightPtr = lights;
            while ((light = *lightPtr++) != NULL) {
                range = abs(light->y + 50) * 0.75 + light->radius;
                dx = abs(vtx->v.ob[0] - light->x);
                if (dx < range) {
                    dz = abs((s32)((vtx->v.ob[2] - light->z) * light->scale));
                    if (dz < range) {
                        dist = dx * dx + dz * dz;
                        if (dist < range * range) {
                            inner = light->radius - range * 2;
                            ratio = 1.0f;
                            if (inner <= 0.0f || inner * inner < dist) {
                                ratio -= (sqrtf(dist) - inner) / (range - inner);
                            }
                            total += ratio;
                        }
                    }
                }
            }
        }
        if (total > 1.0) {
            total = 1.0f;
        }
        vtx->v.cn[0] = hotRopeJump_floorColor[0] * total;
        vtx->v.cn[1] = hotRopeJump_floorColor[1] * total;
        vtx->v.cn[2] = hotRopeJump_floorColor[2] * total;
    }
    gSPDisplayList((*gfx)++, osVirtualToPhysical(hotRopeJump_floorSetupDl));
    Hu3DCamDisplayListSet(0, gfx);
    gSPSegment((*gfx)++, 1, osVirtualToPhysical(hmf->vtxBuf[Hu3DBufNo]));
    gSPDisplayList((*gfx)++, osVirtualToPhysical(hotRopeJump_floorDl));
    gDPPipeSync((*gfx)++);
}

// Builds the model of the floor.
s16 hotRopeJump_FloorModelCreate(void) {
    s32 step = 60;
    HuSprRes *sprite = SprAnimGet(hotRopeJump_floorAnim);
    Gfx *gfx;
    Gfx *gfxStart;
    HmfData *hmf;
    Vtx *vtx;
    Vtx *src;
    s32 model;
    s32 size;
    s32 vtxNo;
    s32 xStart;
    s32 x;
    s32 y;
    s32 zStart;
    s32 z;
    s32 sStart;
    s32 s;
    s32 t;
    s32 no;
    s32 row;
    s32 col;
    s32 cur;
    s32 prev;

    gfxStart = gfx = HuMemAlloc(0x10000);
    model = hotRopeJump_floorModel = Hu3DHookFuncCreate(0x80, hotRopeJump_FloorDraw, 0);
    hmf = HmfModelData[model].hmf;
    vtx = hmf->vtxBuf[0] = hmf->vtx = HuMemAllocTag(0x3640, hmf->memTag);
    y = 0;
    xStart = -720;
    sStart = 0;

    for (no = 0; no < 2; no++, sStart += 11 * 512) {
        zStart = step * -16.0;
        z = zStart;
        t = 0;
        for (row = 0; row < 32; row++, t += 512) {
            x = xStart;
            s = sStart;
            for (col = 0; col < 12; col++, vtx++) {
                vtx->v.ob[0] = x;
                vtx->v.ob[1] = y;
                vtx->v.ob[2] = z;
                vtx->v.tc[0] = s;
                vtx->v.tc[1] = t;
                vtx->v.cn[0] = vtx->v.cn[1] = vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = 0xFF;
                x += step;
                s += 512;
                if (row == 0 || row == 31 || row == 1 || row == 30 || (no == 0 && (col == 0 || col == 1)) || (no == 1 && col == 11)) {
                    vtx->v.flag = 0;
                } else {
                    vtx->v.flag = 1;
                }
            }
            z += step;
        }
        xStart += step * 11;
    }
    for (row = 1; row < Hu3DBufNum; row++) {
        vtx = hmf->vtxBuf[row] = HuMemAllocTag(0x3640, hmf->memTag);
        src = hmf->vtxBuf[0];
        for (col = 0; col < ROPE_FLOOR_VTX_MAX; col++, vtx++) {
            vtx->v = src->v;
            src++;
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING | G_TEXTURE_GEN);
    gSPSetGeometryMode(gfx++, G_SHADE | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetRenderMode(gfx++, G_RM_OPA_SURF, G_RM_NOOP2);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI, G_CC_MODULATEI);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, sprite->palette);
    gDPLoadTextureBlock_4b(gfx++, sprite->firstPixels, G_IM_FMT_CI, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    vtxNo = 0;
    for (no = 0; no < 2; no++) {
        gSPVertex(gfx++, 0x01000000 | (s16)vtxNo * sizeof(Vtx), 12, 0);
        vtxNo += 12;
        for (row = 1; row < 32; row++) {
            prev = (row - 1) & 1;
            cur = row & 1;
            gSPVertex(gfx++, 0x01000000 | (s16)vtxNo * sizeof(Vtx), 12, cur * 16);
            vtxNo += 12;
            for (col = 1; col < 12; col++) {
                gSP2Triangles(gfx++, cur * 16 + col, prev * 16 + col - 1, cur * 16 + col - 1, 0, prev * 16 + col, prev * 16 + col - 1, cur * 16 + col, 0);
            }
        }
    }
    gSPEndDisplayList(gfx++);
    size = (u8 *)gfx - (u8 *)gfxStart;
    hotRopeJump_floorDl = HuMemAllocTag(size, hmf->memTag);
    bcopy(gfxStart, hotRopeJump_floorDl, size);
    HuMemFree(gfxStart);
    return model;
}

// Loads the torches.
void hotRopeJump_TorchInit(omObjData *obj) {
    s16 torchPos[ROPE_TORCH_MAX][4] = { { 0, 150, -600, 0 }, { 0, 150, 600, 180 } };
    RopeSegment *torch;
    HmfModel *model;
    HuSprRes *shadow;
    s32 i;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->func = hotRopeJump_TorchMain;
    hotRopeJump_torchShadowAnim = espFileLoad(0x1D0003);
    hotRopeJump_flameAnim = espFileLoad(0x1D0004);
    torch = HuMemAllocTag(sizeof(RopeSegment) * ROPE_SEGMENT_MAX, OM_OBJ_TAG);
    obj->data = torch;
    hotRopeJump_torches = torch;
    memset(torch, 0, sizeof(RopeSegment) * ROPE_SEGMENT_MAX);
    for (i = 0; i < ROPE_TORCH_MAX; i++, torch++) {
        shadow = SprAnimGet(hotRopeJump_torchShadowAnim);
        obj->model[i] = torch->model = hotRopeJump_FlameModelCreate(hotRopeJump_torchVtx, shadow, SprAnimGet(hotRopeJump_flameAnim));
        model = &HmfModelData[torch->model];
        torch->pos.x = torch->trail.x = torchPos[i][0];
        torch->pos.y = torch->trail.y = torchPos[i][1];
        torch->pos.z = torch->trail.z = torchPos[i][2];
        model->rot.y = torchPos[i][3];
        model->scale.x = model->scale.y = model->scale.z = 0.0f;
        torch->frame = (rand16() / 1024) & 0x3C;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        if (i == 0) {
            omSetTra(obj, torch->pos.x, torch->pos.y, torch->pos.z);
            omSetRot(obj, model->rot.x, model->rot.y, model->rot.z);
            omSetSca(obj, model->scale.x, model->scale.y, model->scale.z);
        }
        torch->light = hotRopeJump_LightCreate(torch->pos.x, torch->pos.y - 50.0, torch->pos.z, 10.0f);
    }
    hotRopeJump_endCenter.x = Center.x;
    hotRopeJump_endCenter.y = Center.y;
    hotRopeJump_endCenter.z = Center.z;
    hotRopeJump_endRot.x = CRot.x;
    hotRopeJump_endRot.y = CRot.y;
    hotRopeJump_endRot.z = CRot.z;
    hotRopeJump_endZoom = CZoom;
    hotRopeJump_startCenter.x = Center.x = 0.0f;
    hotRopeJump_startCenter.y = Center.y = 100.0f;
    hotRopeJump_startCenter.z = Center.z = 0.0f;
    hotRopeJump_startRot.x = CRot.x = -15.0f;
    hotRopeJump_startRot.y = CRot.y = 0.0f;
    hotRopeJump_startRot.z = CRot.z = 0.0f;
    hotRopeJump_startZoom = CZoom = 1000.0f;
}

// Runs the torches and the camera at the start.
void hotRopeJump_TorchMain(omObjData *obj) {
    HuCamera *camera = gCameraList;
    HuSprRes *sprite;
    RopeSegment *torch;
    HmfModel *model;
    f32 t;
    f32 radius;
    s32 i;

    HuMtxLookAtF(hotRopeJump_billMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    sprite = SprAnimGet(hotRopeJump_flameAnim);
    if (!IS_PAUSED() && hotRopeJump_torchTimes[hotRopeJump_torchStep] != 0) {
        switch (hotRopeJump_torchStep) {
            case TORCH_OFF:
                t = (f32)(hotRopeJump_torchTimer - 40) * 0.05;
                if (t > 0.0) {
                    Center.x = (hotRopeJump_endCenter.x - hotRopeJump_startCenter.x) * t + hotRopeJump_startCenter.x;
                    Center.y = (hotRopeJump_endCenter.y - hotRopeJump_startCenter.y) * t + hotRopeJump_startCenter.y;
                    Center.z = (hotRopeJump_endCenter.z - hotRopeJump_startCenter.z) * t + hotRopeJump_startCenter.z;
                    CRot.x = (hotRopeJump_endRot.x - hotRopeJump_startRot.x) * t + hotRopeJump_startRot.x;
                    CRot.y = (hotRopeJump_endRot.y - hotRopeJump_startRot.y) * t + hotRopeJump_startRot.y;
                    CRot.z = (hotRopeJump_endRot.z - hotRopeJump_startRot.z) * t + hotRopeJump_startRot.z;
                    CZoom = (hotRopeJump_endZoom - hotRopeJump_startZoom) * t + hotRopeJump_startZoom;
                }
                break;
            case TORCH_BURN:
                if (hotRopeJump_isRopeTurning != 0) {
                    hotRopeJump_torchStep++;
                    hotRopeJump_torchTimer = 0;
                }
                break;
            case TORCH_GAME:
                if (hotRopeJump_isRopeTurning == 0) {
                    hotRopeJump_torchStep++;
                    hotRopeJump_torchTimer = 0;
                    hotRopeJump_endLight = hotRopeJump_LightCreate(0.0f, 100.0f, 0.0f, 10.0f);
                }
                break;
            case TORCH_ROOM_LIGHT:
                t = (f32)hotRopeJump_torchTimer * (1.0 / 30.0);
                hotRopeJump_LightRadiusSet(hotRopeJump_endLight, t * 400.0, t * 500.0);
                HmfLightMaxSet(3);
                HmfLightColorSet(4, t * 255.0f, t * 160.0f, t * 64.0f);
                HmfLightDirSet(4, 0.0f, 100.0f, 0.0f);
                break;
        }
        if (++hotRopeJump_torchTimer >= hotRopeJump_torchTimes[hotRopeJump_torchStep]) {
            hotRopeJump_torchTimer = 0;
            hotRopeJump_torchStep++;
            if (hotRopeJump_torchStep == TORCH_LIGHT_UP) {
                HuAudFXPlay(0x16F);
            }
        }
    }
    torch = obj->data;
    for (i = 0; i < ROPE_TORCH_MAX; i++, torch++) {
        model = &HmfModelData[torch->model];
        if (!IS_PAUSED()) {
            if (hotRopeJump_torchStep == TORCH_LIGHT_UP) {
                if (model->scale.x < 1.0) {
                    model->scale.z = model->scale.x = model->scale.x + 0.1;
                    model->scale.y = model->scale.x * 1.4;
                } else if (model->scale.y > 1.0) {
                    model->scale.y -= 0.1;
                }
            }
            if (hotRopeJump_torchStep > TORCH_OFF) {
                radius = (sindf((torch->frame & 0xF) * 11.25) * 0.4 * 100.0 + 180.0) * model->scale.x;
                hotRopeJump_LightRadiusSet(torch->light, radius, radius);
                torch->frame = (torch->frame + 2) & 0x3F;
                if (++torch->time >= 0x7800) {
                    torch->time -= 0x800;
                }
            }
        }
        if (i == 0) {
            omSetSca(obj, model->scale.x, model->scale.y, model->scale.z);
        }
        hotRopeJump_FlameDraw(torch, hotRopeJump_torchVtx, sprite);
    }
}

// NO-EFFECT-REVIEW: unused is never used. The stack frame of the original has 24 more bytes than the other variables need, and
// no variable was found that would need them.
void hotRopeJump_RopeInit(omObjData *obj) {
    RopeSegment *segment;
    HmfModel *model;
    HuSprRes *shadow;
    f32 angle;
    f32 t;
    f32 unused[6];
    s32 i;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->func = hotRopeJump_RopeMain;
    hotRopeJump_segments = HuMemAllocTag(sizeof(RopeSegment) * ROPE_SEGMENT_MAX, OM_OBJ_TAG);
    memset(hotRopeJump_segments, 0, sizeof(RopeSegment) * ROPE_SEGMENT_MAX);
    hotRopeJump_ropeShadowAnim = espFileLoad(0x1D0003);
    hotRopeJump_ropeFlameAnim = espFileLoad(0x1D0004);
    segment = hotRopeJump_segments;
    for (i = 0; i < ROPE_SEGMENT_MAX; i++, segment++) {
        shadow = SprAnimGet(hotRopeJump_ropeShadowAnim);
        obj->model[i] = segment->model = hotRopeJump_FlameModelCreate(hotRopeJump_ropeVtx, shadow, SprAnimGet(hotRopeJump_ropeFlameAnim));
        model = &HmfModelData[segment->model];
        model->hmf->objs->attr |= 0x71010000;
        model->hmf->objs->attr &= ~0x2000;
        angle = 360.0 - i * 30.0;
        segment->angle = angle + 210.0;
        segment->angle = fmod(segment->angle, 360.0);
        segment->pos.x = segment->trail.x = sindf(segment->angle) * 100.0 * 3.5;
        segment->pos.z = segment->trail.z = cosdf(segment->angle) * 100.0 * 3.5;
        segment->pos.y = segment->trail.y = 50.0f;
        segment->radius = 150.0f;
        segment->frame = (rand16() / 2048) & 0x3C;
        t = i - 6;
        t /= 6.0f;
        segment->swing = t * t * 30.0 - 15.0;
        segment->state = FLAME_HOP;
        segment->wait = i * 4 + 75;
        model->scale.x = model->scale.y = model->scale.z = 0.0f;
        t = rand16() * 160 / 65536 - 80;
        model->rot.y = t + 270.0f;
        if (i == 0) {
            segment->pos.x = segment->pos.z = 0.0f;
            model->rot.y = 0.0f;
        } else {
            segment->move.y = 7.5f;
        }
        Hu3DModelPosSet(segment->model, segment->pos.x, segment->pos.y, segment->pos.z);
        if (i == 0) {
            model = &HmfModelData[segment->model];
            omSetTra(obj, segment->pos.x, segment->pos.y, segment->pos.z);
            omSetRot(obj, model->rot.x, model->rot.y, model->rot.z);
            omSetSca(obj, model->scale.x, model->scale.y, model->scale.z);
        }
        segment->light = hotRopeJump_LightCreate(segment->pos.x, segment->pos.y, segment->pos.z, 10.0f);
        rand16();
    }
    HuAudFXPlay(0x174);
}

// NO-EFFECT-REVIEW: unused is never used. The stack frame of the original has 4 more bytes than the other variables need, and
// no variable was found that would need them.
void hotRopeJump_RopeMain(omObjData *obj) {
    HuCamera *camera = gCameraList;
    f32 mtx[4][4];
    s32 unused[1];
    HuSprRes *sprite;
    RopeSegment *segment;
    HmfModel *model;
    f32 radius;
    f32 ratio;
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    if (!IS_PAUSED()) {
        hotRopeJump_ropeTimer++;
        if (hotRopeJump_ropeTimes[hotRopeJump_ropeStep] != 0 && hotRopeJump_ropeTimer >= hotRopeJump_ropeTimes[hotRopeJump_ropeStep]) {
            hotRopeJump_ropeTimer = 0;
            hotRopeJump_ropeStep++;
        }
    }
    HuMtxLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    sprite = SprAnimGet(hotRopeJump_flameAnim);
    if (!IS_PAUSED()) {
        for (i = 0, segment = hotRopeJump_segments; i < ROPE_SEGMENT_MAX; segment++, i++) {
            model = &HmfModelData[segment->model];
            ratio = (i - 6) / 6.0f;
            ratio = (1.0 - ratio * ratio) * 200.0 + 100.0;
            x = cosdf(segment->swing) * ratio;
            y = sindf(segment->swing) * ratio + 150.0;
            if (y < 50.0) {
                y = 50.0f;
            }
            z = (i - 6) * 80.0;
            switch (segment->state) {
                case FLAME_HOP:
                    if (i != 0) {
                        segment->angle += 2.0;
                        if (segment->angle >= 360.0) {
                            segment->angle -= 360.0;
                        }
                        model->rot.y = segment->angle + 180.0;
                        segment->pos.x = segment->trail.x = sindf(segment->angle) * 100.0 * 3.5;
                        segment->pos.z = segment->trail.z = cosdf(segment->angle) * 100.0 * 3.5;
                        segment->pos.y += segment->move.y;
                        if (segment->pos.y <= 50.0) {
                            segment->pos.y = 50.0f;
                            segment->move.y = 7.5f;
                        } else {
                            segment->move.y -= 2.0;
                        }
                    }
                    model->scale.z = model->scale.x = hotRopeJump_flameScale;
                    model->scale.y = model->scale.x * 1.4;
                    radius = segment->radius;
                    radius *= model->scale.x;
                    hotRopeJump_LightRadiusSet(segment->light, radius, radius);
                    if (segment->wait != 0) {
                        segment->wait--;
                    } else {
                        segment->pos.y = 50.0f;
                        segment->wait = 2;
                        segment->state++;
                    }
                    break;
                case FLAME_JUMP_START:
                    segment->state = FLAME_JUMP;
                    segment->time = 0;
                    segment->move.x = (x - segment->pos.x) * 0.05;
                    segment->move.z = (z - segment->pos.z) * 0.05;
                    segment->move.y = 50.0f;
                    if (segment->wait >= 2) {
                        segment->wait--;
                    }
                    break;
                case FLAME_JUMP:
                    model->scale.z = model->scale.x = hotRopeJump_flameScale;
                    model->scale.y = model->scale.x * 1.4;
                    if (segment->wait != 0) {
                        if (--segment->wait == 0) {
                            segment->time = 0;
                            if (i == 0) {
                                HuAudFXPlayPlayerChecked(0x170, 3);
                            }
                        }
                    } else {
                        segment->pos.x += segment->move.x;
                        segment->pos.y += segment->move.y;
                        segment->pos.z += segment->move.z;
                        segment->move.y -= 5.0;
                        if (segment->time > 20) {
                            segment->pos.y = 50.0f;
                            segment->state = FLAME_LINE_UP;
                            segment->time = 0;
                        }
                    }
                    break;
                case FLAME_LINE_UP:
                    model->scale.z = model->scale.x = hotRopeJump_flameScale;
                    model->scale.y = model->scale.x * 1.4;
                    ratio = segment->time < 31 ? (f32)segment->time / 30.0 : 1.0f;
                    segment->pos.x += (x - segment->pos.x) * ratio * 0.2;
                    segment->pos.y += (y - segment->pos.y) * ratio * 0.2;
                    segment->pos.z += (z - segment->pos.z) * ratio * 0.2;
                    angle = 270.0 - model->rot.y;
                    if (angle <= -180.0) {
                        angle += 360.0;
                    } else if (angle > 180.0) {
                        angle -= 360.0;
                    }
                    model->rot.y += angle * ratio * 0.2;
                    if (model->rot.y >= 360.0) {
                        model->rot.y -= 360.0;
                    } else if (model->rot.y < 0.0) {
                        model->rot.y += 360.0;
                    }
                    if (segment->light >= 0 && !(i & 1) && segment->time == 1) {
                        hotRopeJump_LightFade(segment->light, 30);
                    }
                    if (hotRopeJump_isRopeTurning != 0) {
                        segment->state = FLAME_TURN;
                    }
                    break;
                case FLAME_TURN:
                    model->scale.z = model->scale.x = hotRopeJump_flameScale;
                    model->scale.y = model->scale.x * 1.4;
                    segment->swing += hotRopeJump_ropeSpeed * 10.0;
                    if (segment->swing >= 360.0) {
                        segment->swing -= 360.0;
                    }
                    if (segment->swing < 0.0) {
                        segment->swing += 360.0;
                    }
                    segment->move.x = x - segment->pos.x;
                    segment->move.y = y - segment->pos.y;
                    segment->move.z = z - segment->pos.z;
                    segment->pos.x = x;
                    segment->pos.y = y;
                    segment->pos.z = z;
                    if (hotRopeJump_isRopeTurning == 0) {
                        segment->state = FLAME_GO_OUT;
                        segment->wait = 4;
                    }
                    break;
                case FLAME_GO_OUT:
                    if (i == 0 && segment->wait != 0) {
                        if (--segment->wait == 0) {
                            HuAudFXPlay(0x171);
                        }
                    }
                    if (model->scale.x > 0.0) {
                        segment->move.x *= 0.9;
                        segment->pos.x = segment->move.x + segment->pos.x;
                        segment->move.y *= 0.9;
                        segment->pos.y = segment->move.y + segment->pos.y;
                        segment->move.z *= 0.9;
                        segment->pos.z = segment->move.z + segment->pos.z;
                        model->scale.z = model->scale.y = model->scale.x = model->scale.x - 0.15;
                        if (model->scale.x > 0.05) {
                            if (segment->light >= 0) {
                                hotRopeJump_LightRadiusSet(segment->light, segment->radius * model->scale.x, segment->radius * model->scale.x);
                            }
                        } else {
                            if (segment->light >= 0) {
                                hotRopeJump_LightOff(segment->light);
                                segment->light = -1;
                            }
                            Hu3DModelAttrChange(segment->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        }
                    }
                    break;
            }
        }
    }
    segment = hotRopeJump_segments;
    for (i = 0; i < ROPE_SEGMENT_MAX; i++, segment++) {
        if (!IS_PAUSED()) {
            segment->trail.x -= (segment->trail.x - segment->pos.x) * 0.5;
            segment->trail.y -= (segment->trail.y - segment->pos.y) * 0.5;
            segment->trail.z -= (segment->trail.z - segment->pos.z) * 0.5;
            segment->frame = (segment->frame + 4) & 0x3F;
            if (++segment->time >= 0x7800) {
                segment->time -= 0x800;
            }
        }
        hotRopeJump_FlameDraw(segment, hotRopeJump_ropeVtx, sprite);
        Hu3DModelPosSet(segment->model, segment->pos.x, segment->pos.y, segment->pos.z);
        if (i == 0) {
            model = &HmfModelData[segment->model];
            omSetTra(obj, segment->pos.x, segment->pos.y, segment->pos.z);
            omSetRot(obj, model->rot.x, model->rot.y, model->rot.z);
            omSetSca(obj, model->scale.x, model->scale.y, model->scale.z);
        }
        if (segment->light >= 0) {
            if (segment->state < FLAME_GO_OUT) {
                hotRopeJump_LightPosSet(segment->light, segment->pos.x, segment->pos.y, segment->pos.z);
            } else {
                hotRopeJump_LightPosSet(segment->light, segment->pos.x, 50.0f, segment->pos.z);
            }
        }
    }
    segment = hotRopeJump_segments;
    for (i = 0; i < ROPE_SEGMENT_MAX - 1; i++, segment++) {
        segment->dir.x = segment[1].pos.x - segment->pos.x;
        segment->dir.y = segment[1].pos.y - segment->pos.y;
        segment->dir.z = segment[1].pos.z - segment->pos.z;
    }
}

// Builds the model of a flame.
s32 hotRopeJump_FlameModelCreate(Vtx *vtx, HuSprRes *shadow, HuSprRes *sprite) {
    Gfx *gfxStart;
    Gfx *gfx;
    HmfData *hmf;
    Vtx *dst;
    Vtx *src;
    s32 model;
    s32 size;
    s32 i;
    s32 j;

    gfxStart = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x480, gfxStart, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr |= 0x71010000;
    hmf->objs->attr &= ~0x2000;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x20, Hu3DMallocTag);
    for (i = 0; i < Hu3DBufNum; i++) {
        dst = hmf->vtxBuf[i] = HuMemAllocTag(sizeof(Vtx) * 10, hmf->memTag);
        src = vtx;
        for (j = 0; j < 10; j++, dst++) {
            dst->v = src->v;
            src++;
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, 0x0F000000);
    gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_CI, 32, 64, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 6, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, 0x01000000, 5, 0);
    gSP2Triangles(gfx++, 0, 1, 4, 0, 1, 2, 4, 0);
    gSP2Triangles(gfx++, 0, 4, 3, 0, 4, 2, 3, 0);
    gSPEndDisplayList(gfx++);
    size = (u8 *)gfx - (u8 *)gfxStart;
    hmf->dispList[0] = hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    bcopy(gfxStart, hmf->dispList[4], size);
    gfx = gfxStart;
    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_NOOP2);
    gDPLoadTLUT_pal16(gfx++, 0, shadow->palette);
    gDPLoadTextureBlock_4b(gfx++, shadow->firstPixels, G_IM_FMT_CI, 32, 32, 0, G_TX_MIRROR, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, 0x01000050, 4, 5);
    gSP2Triangles(gfx++, 5, 6, 7, 0, 5, 7, 8, 0);
    gSPEndDisplayList(gfx++);
    size = (u8 *)gfx - (u8 *)gfxStart;
    hmf->dispList[5] = HuMemAllocTag(size, hmf->memTag);
    bcopy(gfxStart, hmf->dispList[5], size);
    HuMemFree(gfxStart);
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->dispList[i + 1] = HuMemAllocTag(sizeof(Gfx) * 32, hmf->memTag);
    }
    return model;
}

// Draws a flame: it always faces the camera, and its tip bends away from the movement.
void hotRopeJump_FlameDraw(RopeSegment *segment, Vtx *src, HuSprRes *sprite) {
    f32 mtx[4][4];
    Vec offset;
    HmfModel *model = &HmfModelData[segment->model];
    HmfData *hmf = model->hmf;
    Gfx *gfx;
    Vtx *vtx;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 radius;
    s32 i;

    x = segment->trail.x - segment->pos.x;
    y = segment->trail.y - segment->pos.y;
    z = segment->trail.z - segment->pos.z;
    offset.x = x * hotRopeJump_billMtx[0][0] + y * hotRopeJump_billMtx[1][0] + z * hotRopeJump_billMtx[2][0];
    offset.y = x * hotRopeJump_billMtx[0][1] + y * hotRopeJump_billMtx[1][1] + z * hotRopeJump_billMtx[2][1];
    offset.z = x * hotRopeJump_billMtx[0][2] + y * hotRopeJump_billMtx[1][2] + z * hotRopeJump_billMtx[2][2];
    HuMtxTransF(mtx, segment->pos.x, segment->pos.y, segment->pos.z);
    Hu3DMtxRotApply(mtx, model->rot.x, model->rot.y, model->rot.z);
    Hu3DMtxScaleApply(mtx, model->scale.x, model->scale.y, model->scale.z);
    guMtxCatF(mtx, hotRopeJump_billMtx, mtx);
    HuMtxF2L(mtx, &segment->mtx[Hu3DBufNo]);
    gfx = *hmf->dispList = hmf->dispList[Hu3DBufNo + 1];
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 15, osVirtualToPhysical(&hotRopeJump_paletteBuffers[Hu3DBufNo]));
    gSPSegment(gfx++, 2, osVirtualToPhysical(sprite->images[segment->frame >> 2].pixels));
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
    gSPMatrix(gfx++, osVirtualToPhysical(&segment->mtx[Hu3DBufNo]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    vtx = hmf->vtxBuf[Hu3DBufNo];
    angle = (f32)((segment->frame & 0x3F) * 360) * 0.015625 + 90.0;
    radius = ABS(src->v.ob[0] * 0.4);
    for (i = 0; i < 2; i++, src++) {
        vtx->v.ob[0] = src->v.ob[0] + cosdf(angle) * radius + offset.x;
        vtx->v.ob[1] = src->v.ob[1] + sindf(angle) * radius + offset.y;
        angle += 180.0;
        if (angle >= 360.0) {
            angle -= 360.0;
        }
        vtx++;
    }
}

// Works out the colors of the flames for the brightness.
void hotRopeJump_PaletteUpdate(f32 t) {
    u16 color[4];
    u16 i;

    if (hotRopeJump_lastLight != hotRopeJump_light) {
        for (i = 0; i < 12; i++) {
            color[0] = hotRopeJump_Lerp(hotRopeJump_paletteDark[i][0], hotRopeJump_paletteBright[i][0], t);
            color[1] = hotRopeJump_Lerp(hotRopeJump_paletteDark[i][1], hotRopeJump_paletteBright[i][1], t);
            color[2] = hotRopeJump_Lerp(hotRopeJump_paletteDark[i][2], hotRopeJump_paletteBright[i][2], t);
            color[3] = hotRopeJump_Lerp(hotRopeJump_paletteDark[i][3], hotRopeJump_paletteBright[i][3], t);
            color[0] = (color[0] << 8) & 0xE800;
            color[1] = (color[1] << 3) & 0x7C0;
            color[2] = (color[2] >> 2) & 0x3E;
            color[3] &= 1;
            hotRopeJump_flamePalette.color[i] = color[0] | color[1] | color[2] | color[3];
        }
    }
    hotRopeJump_paletteBuffers[Hu3DBufNo].palette = hotRopeJump_flamePalette;
}

// Value between two values.
f32 hotRopeJump_Lerp(f32 from, f32 to, f32 t) {
    if (t < 0.0) {
        t = 0.0f;
    } else if (t > 1.0) {
        t = 1.0f;
    }
    return from + t * (to - from);
}

// The rope starts to turn.
void hotRopeJump_RopeStart(void) {
    hotRopeJump_isRopeTurning = 1;
}

// The rope stops, and the flames go out.
void hotRopeJump_RopeStop(void) {
    hotRopeJump_isRopeTurning = 0;
}

// Sets the speed of the rope.
void hotRopeJump_RopeSpeedSet(f32 speed) {
    hotRopeJump_ropeSpeed = speed;
}

// Sets how dark the scene shall be, 1 the light is off.
void hotRopeJump_DarknessSet(f32 dark) {
    if (hotRopeJump_lightTarget == 1.0 && dark == 1.0) {
        HuAudFXPlay(0x173);
    }
    if (dark > 1.0) {
        dark = 1.0f;
    } else if (dark < 0.0) {
        dark = 0.0f;
    }
    hotRopeJump_lightTarget = 1.0 - dark;
}

// Applies a matrix to a point.
void hotRopeJump_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}
