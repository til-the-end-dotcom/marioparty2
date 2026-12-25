/*
 * Bumper Balls: helpers.
 * Camera, leaving the game, the moving water and the light of the lava.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_2A.h"
#include "game/mgobj.h"
#include "libfuncs.h"

#define WATER_COLS 6
#define WATER_ROWS 6
#define WATER_VTX_NUM 144
#define TEX_MASK(size) ((size) <= 2 ? 1 : (size) <= 4 ? 2 : (size) <= 8 ? 3 : (size) <= 16 ? 4 : (size) <= 32 ? 5 : (size) <= 64 ? 6 : (size) <= 128 ? 7 : 8)

extern f32 bumperBalls_WaterTexLeft;
extern f32 bumperBalls_WaterTexTop;
extern f32 bumperBalls_WaterTexRight;
extern f32 bumperBalls_WaterTexBottom;
extern f32 bumperBalls_WaterStepX;
extern f32 bumperBalls_WaterStepY;
extern f32 bumperBalls_WaterAngles[WATER_ROWS * 2][WATER_COLS][2];
extern HmfTexEntry *bumperBalls_WaterTex1;
extern HmfTexEntry *bumperBalls_WaterTex2;
extern Gfx *bumperBalls_WaterGfx[];
extern Vtx *bumperBalls_WaterVtx1[];
extern Vtx *bumperBalls_WaterVtx2[];
extern s32 bumperBalls_WaterModel;

int strcmp(const char *, const char *);
void bumperBalls_WaterGfxMake(void);

// Sets the camera.
void bumperBalls_CameraSet(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    omCameraViewAdd();
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

// Has no effect: a loop over the controllers without anything in it.
void bumperBalls_PadUnused(omObjData *obj) {
    s32 i;

    for (i = 0; i < gNumOfControllers; i++) {
    }
}

// Leaves the minigame.
void bumperBalls_GameExit(s32 unused) {
    omOvlReturnEx(1);
}

// Makes the water surface.
void bumperBalls_WaterInit(const char *name1, const char *name2, s32 unused) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *src;
    s32 row;
    s32 col;
    u16 i;
    u16 j;
    u16 id;
    f32 angle;
    f32 next;
    f32 below;
    f32 opposite;
    f32 rowAngle;

    for (i = 0; i < Hu3DBufNum; i++) {
        bumperBalls_WaterVtx1[i] = HuMemAllocTag(WATER_VTX_NUM * sizeof(Vtx), OM_OBJ_TAG);
        bumperBalls_WaterVtx2[i] = HuMemAllocTag(WATER_VTX_NUM * sizeof(Vtx), OM_OBJ_TAG);
        bumperBalls_WaterGfx[i] = HuMemAllocTag(0x4000, OM_OBJ_TAG);
    }
    rowAngle = 0.0f;
    for (row = 0; row < WATER_ROWS; row++) {
        angle = rowAngle;
        for (col = 0; col < WATER_COLS; col++) {
            f32 (*top)[2];
            f32 (*bottom)[2];

            next = angle + 90.0f;
            if (next >= 360.0f) {
                next -= 360.0f;
            }
            below = angle + 90.0f;
            if (below >= 360.0f) {
                below -= 360.0f;
            }
            opposite = angle + 180.0f;
            if (opposite >= 360.0f) {
                opposite -= 360.0f;
            }
            top = bumperBalls_WaterAngles[row * 2];
            top[col][0] = angle;
            top[col][1] = next;
            bottom = bumperBalls_WaterAngles[(row << 1) + 1];
            bottom[col][0] = below;
            bottom[col][1] = opposite;
            angle += 90.0f;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
        }
        rowAngle += 90.0f;
        if (rowAngle >= 360.0f) {
            rowAngle -= 360.0f;
        }
    }
    verts = bumperBalls_WaterVtx1[Hu3DBufNo];
    for (row = 0; row < WATER_ROWS; row++) {
        for (col = 0; col < WATER_COLS; col++) {
            s32 index = col * 2 + row * 2 * 12;
            f32 (*top)[2] = bumperBalls_WaterAngles[row * 2];
            f32 (*bottom)[2];

            vtx = &verts[index];
            vtx->n.ob[0] = col * 400.0f - 1200.0f;
            vtx->n.ob[1] = sindf(top[col][0]) * 40.0f;
            vtx->n.ob[2] = row * 400.0f - 1200.0f + -350.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0;
            vtx->n.a = 0x90;
            vtx = &verts[(col * 2 + 1) + row * 2 * 12];
            vtx->n.ob[0] = (col + 1) * 400.0f - 1200.0f;
            vtx->n.ob[1] = sindf(top[col][1]) * 40.0f;
            vtx->n.ob[2] = row * 400.0f - 1200.0f + -350.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0;
            vtx->n.a = 0x90;
            vtx = &verts[col * 2 + (row * 2 + 1) * 12];
            vtx->n.ob[0] = col * 400.0f - 1200.0f;
            bottom = bumperBalls_WaterAngles[(row << 1) + 1];
            vtx->n.ob[1] = sindf(bottom[col][0]) * 40.0f;
            vtx->n.ob[2] = (row + 1) * 400.0f - 1200.0f + -350.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0x400;
            vtx->n.a = 0x90;
            vtx = &verts[(col * 2 + 1) + (row * 2 + 1) * 12];
            vtx->n.ob[0] = (col + 1) * 400.0f - 1200.0f;
            vtx->n.ob[1] = sindf(bottom[col][1]) * 40.0f;
            vtx->n.ob[2] = (row + 1) * 400.0f - 1200.0f + -350.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0x400;
            vtx->n.a = 0x90;
        }
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        if (i != Hu3DBufNo) {
            src = verts;
            vtx = bumperBalls_WaterVtx1[i];
            for (j = 0; j < WATER_VTX_NUM; j++) {
                *vtx++ = *src++;
            }
        }
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        src = verts;
        vtx = bumperBalls_WaterVtx2[i];
        for (j = 0; j < WATER_VTX_NUM; j++) {
            *vtx++ = *src++;
        }
    }
    id = HmfStringHash("47mt003_DEF");
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, "47mt003_DEF") == 0) {
            break;
        }
    }
    bumperBalls_WaterTex1 = &HuTexTbl[i];
    id = HmfStringHash("47mt002_IA44");
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, "47mt002_IA44") == 0) {
            break;
        }
    }
    bumperBalls_WaterTex2 = &HuTexTbl[i];
    bumperBalls_WaterGfxMake();
    bumperBalls_WaterModel = Hu3DDisplayListModelCreate(0x681, bumperBalls_WaterGfx[Hu3DBufNo], 4);
}

// Makes the drawing commands of the water.
void bumperBalls_WaterGfxMake(void) {
    Gfx *gfx;
    s32 i;
    s32 row;
    s32 col;

    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = bumperBalls_WaterGfx[i];
        gDPPipeSync(gfx++);
        gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetTextureFilter(gfx++, G_TF_BILERP);
        gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
        gDPSetPrimColor(gfx++, 0, 0, 0x1E, 0x5E, 0xBC, 0xB0);
        gDPSetCombineMode(gfx++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        switch (bumperBalls_WaterTex2->siz) {
            case G_IM_SIZ_16b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b;
                Hu3DTexLoadIncr = 0;
                Hu3DTexSizBytes = 2;
                Hu3DTexLineBytes = 2;
                Hu3DTexLoadShift = 0;
                break;
            case G_IM_SIZ_8b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b;
                Hu3DTexLoadIncr = 1;
                Hu3DTexSizBytes = 1;
                Hu3DTexLineBytes = 1;
                Hu3DTexLoadShift = 1;
                break;
            case G_IM_SIZ_4b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b;
                Hu3DTexLoadIncr = 3;
                Hu3DTexSizBytes = 0;
                Hu3DTexLineBytes = 0;
                Hu3DTexLoadShift = 2;
                break;
            default:
                Hu3DTexLoadSiz = G_IM_SIZ_32b;
                Hu3DTexLoadIncr = 0;
                Hu3DTexSizBytes = 4;
                Hu3DTexLineBytes = 2;
                Hu3DTexLoadShift = 0;
                break;
        }
        gDPSetTextureImage(gfx++, bumperBalls_WaterTex2->fmt, Hu3DTexLoadSiz, 1, bumperBalls_WaterTex2->img);
        gDPSetTile(gfx++, bumperBalls_WaterTex2->fmt, Hu3DTexLoadSiz, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, TEX_MASK(bumperBalls_WaterTex2->height), 0,
                   G_TX_WRAP, TEX_MASK(bumperBalls_WaterTex2->width), 0);
        gDPLoadSync(gfx++);
        gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, ((bumperBalls_WaterTex2->width * bumperBalls_WaterTex2->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                     ((1 << G_TX_DXT_FRAC) + MAX(1, bumperBalls_WaterTex2->width * Hu3DTexSizBytes / 8) - 1) / MAX(1, bumperBalls_WaterTex2->width * Hu3DTexSizBytes / 8));
        gDPPipeSync(gfx++);
        gDPSetTile(gfx++, bumperBalls_WaterTex2->fmt, bumperBalls_WaterTex2->siz, ((bumperBalls_WaterTex2->width * Hu3DTexLineBytes) + 7) >> 3, 0, G_TX_RENDERTILE, 0,
                   G_TX_WRAP, TEX_MASK(bumperBalls_WaterTex2->height), 0, G_TX_WRAP, TEX_MASK(bumperBalls_WaterTex2->width), 0);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, (bumperBalls_WaterTex2->width - 1) << G_TEXTURE_IMAGE_FRAC,
                       (bumperBalls_WaterTex2->height - 1) << G_TEXTURE_IMAGE_FRAC);
        for (row = 0; row < WATER_ROWS; row++) {
            gSPVertex(gfx++, &bumperBalls_WaterVtx2[i][row * 24], 24, 0);
            for (col = 0; col < WATER_COLS; col++) {
                gSP2Triangles(gfx++, col * 2, col * 2 + 1, col * 2 + 12, 0, col * 2 + 1, col * 2 + 13, col * 2 + 12, 0);
            }
        }
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, 0xB2, 0xB2, 0xB2, 0xA0);
        gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, bumperBalls_WaterTex1->palette->img);
        gDPLoadTextureBlock_4b(gfx++, bumperBalls_WaterTex1->img, bumperBalls_WaterTex1->fmt, bumperBalls_WaterTex1->width, bumperBalls_WaterTex1->height, 0,
                               G_TX_WRAP, G_TX_WRAP, TEX_MASK(bumperBalls_WaterTex1->width), TEX_MASK(bumperBalls_WaterTex1->height), 0, 0);
        for (row = 0; row < WATER_ROWS; row++) {
            gSPVertex(gfx++, &bumperBalls_WaterVtx1[i][row * 24], 24, 0);
            for (col = 0; col < WATER_COLS; col++) {
                gSP2Triangles(gfx++, col * 2, col * 2 + 1, col * 2 + 12, 0, col * 2 + 1, col * 2 + 13, col * 2 + 12, 0);
            }
        }
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

// Moves the water surface.
void bumperBalls_WaterMain(omObjData *obj) {
    f32 normal[3];
    Vtx *verts;
    Vtx *vtx0;
    Vtx *vtx1;
    Vtx *vtx2;
    Vtx *vtx3;
    f32 *angle;
    s32 row;
    s32 col;
    s32 i;

    *(Gfx **)HmfModelData[bumperBalls_WaterModel].hmf->dispList = bumperBalls_WaterGfx[Hu3DBufNo];
    verts = bumperBalls_WaterVtx1[Hu3DBufNo];
    for (row = 0; row < WATER_ROWS; row++) {
        for (col = 0; col < WATER_COLS; col++) {
            angle = bumperBalls_WaterAngles[row * 2][col];
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx0 = &verts[col * 2 + row * 2 * 12];
            vtx0->n.ob[1] = sindf(*angle) * 40.0f;
            vtx0->n.tc[0] = bumperBalls_WaterTexLeft;
            vtx0->n.tc[1] = bumperBalls_WaterTexTop;
            angle++;
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx1 = vtx0 + 1;
            vtx1->n.ob[1] = sindf(*angle) * 40.0f;
            vtx1->n.tc[0] = bumperBalls_WaterTexRight;
            vtx1->n.tc[1] = bumperBalls_WaterTexTop;
            angle = bumperBalls_WaterAngles[row * 2 + 1][col];
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx2 = &verts[col * 2 + (row * 2 + 1) * 12];
            vtx2->n.ob[1] = sindf(*angle) * 40.0f;
            vtx2->n.tc[0] = bumperBalls_WaterTexLeft;
            vtx2->n.tc[1] = bumperBalls_WaterTexBottom;
            angle++;
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx3 = vtx2 + 1;
            vtx3->n.ob[1] = sindf(*angle) * 40.0f;
            vtx3->n.tc[0] = bumperBalls_WaterTexRight;
            vtx3->n.tc[1] = bumperBalls_WaterTexBottom;
            HuVecFaceNormal(vtx0->n.ob, vtx1->n.ob, vtx2->n.ob, (Vec *)normal);
            for (i = 0; i < 3; i++) {
                vtx0->n.n[i] = normal[i] * 127.0f;
                vtx1->n.n[i] = normal[i] * 127.0f;
                vtx2->n.n[i] = normal[i] * 127.0f;
                vtx3->n.n[i] = normal[i] * 127.0f;
            }
        }
    }
    bumperBalls_WaterTexLeft += bumperBalls_WaterStepX;
    bumperBalls_WaterTexTop += bumperBalls_WaterStepY;
    bumperBalls_WaterTexLeft = fmod(bumperBalls_WaterTexLeft, 1024.0);
    bumperBalls_WaterTexTop = fmod(bumperBalls_WaterTexTop, 1024.0);
    bumperBalls_WaterTexRight = bumperBalls_WaterTexLeft + 1024.0f;
    bumperBalls_WaterTexBottom = bumperBalls_WaterTexTop + 1024.0f;
    vtx0 = bumperBalls_WaterVtx1[Hu3DBufNo];
    vtx1 = bumperBalls_WaterVtx2[Hu3DBufNo];
    for (i = 0; i < WATER_VTX_NUM; i++) {
        vtx1->n.ob[1] = vtx0->n.ob[1];
        vtx1->n.n[0] = vtx0->n.n[0];
        vtx1->n.n[1] = vtx0->n.n[1];
        vtx1->n.n[2] = vtx0->n.n[2];
        vtx0++;
        vtx1++;
    }
}

// Light of the lava on a player.
void bumperBalls_LavaLightSet(omObjData *obj) {
    BallWork *work = obj->data;
    f32 dist = kmc_sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    f32 rate;

    work->lightPos.x = obj->trans.x;
    work->lightPos.z = obj->trans.z;
    dist -= 47.0f;
    rate = dist / 383.0f;
    if (dist <= 0.0f) {
        work->red = work->green = work->blue = 0;
    } else {
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        work->lightPos.y = -(70.0f - rate * 70.0f) - 57.0f;
        work->red = rate * 255.0f;
        work->green = rate * 95.0f;
        work->blue = rate * 0.0f;
    }
    Hu3DModelLightColorSet(obj->model[0], work->red, work->green, work->blue);
    Hu3DModelLightDirSet(obj->model[0], work->lightPos.x, work->lightPos.y, work->lightPos.z);
    Hu3DModelLightColorSet(obj->model[2], work->red, work->green, work->blue);
    Hu3DModelLightDirSet(obj->model[2], work->lightPos.x, work->lightPos.y, work->lightPos.z);
}

