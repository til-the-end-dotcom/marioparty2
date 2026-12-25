/*
 * Grab Bag, the stage: its model, the background picture, and the foreground, a second picture that is
 * drawn with depth over the lower quarter of the screen, so that players can stand behind it.
 */
#include "common.h"
#include "types.h"
#include "PR/gbi.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "overlays/ovl_07.h"
#include "game/mgobj.h"
#include "libfuncs.h"

#define BAG_SCREEN_WIDTH 320
#define BAG_SCREEN_HEIGHT 240
/* rows of the background that are loaded at a time */
#define BAG_TILE_ROWS 5

extern Gfx grabBag_backSetupDl[]; // display list with the settings for the background
extern Gfx grabBag_frontDl[]; // display list with the settings for the foreground
extern s16 grabBag_backSprite; // sprite of the background
extern s16 grabBag_frontSprite; // sprite of the foreground
extern f32 grabBag_cameraZoom; // size of the background, falls when the camera moves away
void grabBag_Main(omObjData *obj);

void grabBag_StageCreate(void);
void grabBag_StageInit(omObjData *obj);
s16 grabBag_BackSpriteCreate(s32 file, s32 attr);
void grabBag_StageMain(omObjData *obj);
void grabBag_BackDraw(s16 spriteNo, f32 scale, s32 camera);
void grabBag_FrontDraw(s16 spriteNo, f32 scale, s32 camera);
void grabBag_ViewportSet(s32 camera);
void grabBag_MainInit(omObjData *obj);

// Adds the objects of the stage.
void grabBag_StageCreate(void) {
    omObjData *obj;

    MgFloorObjNum = 0;
    MgStageObjSet(0);
    obj = omAddObj(5, 1, 0, -1, grabBag_StageInit);
    MgFloorObjs[(u16)MgFloorObjNum++] = obj;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(omAddObj(1, 1, 0, -1, grabBag_MainInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Loads the stage.
void grabBag_StageInit(omObjData *obj) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x17000C, 0x29D);
    grabBag_backSprite = grabBag_BackSpriteCreate(0x17000D, 0x4000);
    grabBag_frontSprite = grabBag_BackSpriteCreate(0x17000E, 0);
    grabBag_cameraZoom = 1.0f;
    obj->func = grabBag_StageMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->slowdown = 0.5f;
    work->no = 0;
}

// Creates the sprite of the background or the foreground.
s16 grabBag_BackSpriteCreate(s32 file, s32 attr) {
    void *data;
    s16 anim;
    s16 sprite;

    data = DataReadTemp(file);
    anim = SprAnimRead(data);
    HuMemMemoryFreeTemp(data);
    sprite = InitEspriteSlot(anim, 0, 1);
    SprAttrSet(sprite, 0, attr);
    espDispOff(sprite);
    return sprite;
}

// Runs the stage each frame.
void grabBag_StageMain(omObjData *obj) {
    grabBag_BackDraw(grabBag_backSprite, grabBag_cameraZoom, 0);
    grabBag_FrontDraw(grabBag_frontSprite, grabBag_cameraZoom, 0);
    grabBag_ViewportSet(0);
}

// Draws the background.
void grabBag_BackDraw(s16 spriteNo, f32 scale, s32 camera) {
    HuCamera *cam;
    HuSprite *sprite;
    HuSprBitmap *frame;
    f32 zoom;
    f32 left;
    f32 top;
    f32 step;
    f32 scrollX;
    f32 scrollY;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s16 i;
    s16 row;
    s16 col;

    if (scale < 1.0f) {
        scale = 1.0f;
    } else if (scale > 5.0f) {
        scale = 5.0f;
    }
    sprite = HuSprGet(espData[spriteNo].sprGrp, 0);
    frame = &sprite->res->images[sprite->imageNo];
    gSPDisplayList(gMainGfxPos++, grabBag_backSetupDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, sprite->res->palette);
    zoom = (scale - 1.0f) / 2.0f;
    left = zoom * 320.0f;
    top = zoom * 240.0f;
    step = scale * 240.0f / 48.0f;
    cam = &gCameraList[camera];
    scrollX = cam->screenPos.x - 640.0f;
    scrollY = cam->screenPos.y - 480.0f;
    for (i = 0, y1 = 0; i < 48; i++) {
        if (y1 + scrollY >= 960.0f) {
            break;
        }
        HuGfxLoadTile(&gMainGfxPos, frame->pixels + i * (BAG_SCREEN_WIDTH * BAG_TILE_ROWS), G_IM_FMT_CI, G_IM_SIZ_8b, BAG_SCREEN_WIDTH, BAG_SCREEN_HEIGHT, 0, 0, BAG_SCREEN_WIDTH, BAG_TILE_ROWS, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (row = i * BAG_TILE_ROWS; row < BAG_SCREEN_HEIGHT; row += BAG_SCREEN_HEIGHT) {
            for (col = 0; col < BAG_SCREEN_WIDTH; col += BAG_SCREEN_WIDTH) {
                x0 = -left * 4.0f;
                y0 = (-top + i * step) * 4.0f;
                x1 = (left + 320.0f) * 4.0f;
                y1 = (-top + (i + 1) * step) * 4.0f;
                gSPScisTextureRectangle(gMainGfxPos++, x0 + scrollX, y0 + scrollY, x1 + scrollX, y1 + scrollY, G_TX_RENDERTILE, 0, 0, (s32)(1024.0f / scale), (s32)(1024.0f / scale));
            }
        }
    }
}

// Draws the foreground at the bottom of the screen.
void grabBag_FrontDraw(s16 spriteNo, f32 scale, s32 camera) {
    HuCamera *cam;
    HuSprite *sprite;
    HuSprBitmap *frame;
    f32 zoom;
    f32 left;
    f32 top;
    f32 step;
    f32 bottom;
    f32 scrollX;
    f32 scrollY;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s16 i;
    s16 row;
    s16 col;

    if (scale < 1.0f) {
        scale = 1.0f;
    } else if (scale > 5.0f) {
        scale = 5.0f;
    }
    sprite = HuSprGet(espData[spriteNo].sprGrp, 0);
    frame = &sprite->res->images[sprite->imageNo];
    gSPDisplayList(gMainGfxPos++, grabBag_frontDl);
    cam = &gCameraList[camera];
    gDPSetDepthSource(gMainGfxPos++, G_ZS_PRIM);
    gDPSetPrimDepth(gMainGfxPos++, cam->screenScale.z * 32.0 * cam->screenPos.z, 0);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, sprite->res->palette);
    zoom = (scale - 1.0f) / 2.0f;
    left = zoom * 320.0f;
    top = zoom * 240.0f;
    step = scale * 240.0f / 48.0f;
    bottom = scale * 240.0f * 3.0f / 4.0f * 4.0f;
    cam = &gCameraList[camera];
    scrollX = cam->screenPos.x - 640.0f;
    scrollY = cam->screenPos.y - 480.0f;
    for (i = 0, y1 = 0; i < 12; i++) {
        if (y1 + scrollY >= 960.0f) {
            break;
        }
        HuGfxLoadTile(&gMainGfxPos, frame->pixels + i * (BAG_SCREEN_WIDTH * BAG_TILE_ROWS), G_IM_FMT_CI, G_IM_SIZ_8b, BAG_SCREEN_WIDTH, BAG_SCREEN_HEIGHT, 0, 0, BAG_SCREEN_WIDTH, BAG_TILE_ROWS, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (row = i * BAG_TILE_ROWS + 180; row < BAG_SCREEN_HEIGHT; row += BAG_SCREEN_HEIGHT) {
            for (col = 0; col < BAG_SCREEN_WIDTH; col += BAG_SCREEN_WIDTH) {
                x0 = -left * 4.0f;
                y0 = (-top + i * step) * 4.0f + bottom;
                x1 = (left + 320.0f) * 4.0f;
                y1 = (-top + (i + 1) * step) * 4.0f + bottom;
                gSPScisTextureRectangle(gMainGfxPos++, x0 + scrollX, y0 + scrollY, x1 + scrollX, y1 + scrollY, G_TX_RENDERTILE, 0, 0, (s32)(1024.0f / scale), (s32)(1024.0f / scale));
            }
        }
    }
}

// Sets the size and place of the picture of the 3D camera.
void grabBag_ViewportSet(s32 camera) {
    HuCamera *cam = &gCameraList[camera];
    Vec scale;
    Vec pos;

    scale.x = grabBag_cameraZoom * 640.0f;
    scale.y = grabBag_cameraZoom * 480.0f;
    scale.z = 511.0f;
    pos.x = cam->screenPos.x;
    pos.y = cam->screenPos.y;
    pos.z = cam->screenPos.z;
    CameraViewportSet(0, &scale, &pos);
}

// Creates the object that runs the rules.
void grabBag_MainInit(omObjData *obj) {
    MgObjWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    obj->model[0] = -1;
    obj->func = grabBag_Main;
}
