/*
 * Effects of the ending of Space Land that draw their own polygons: the sparks of the swords, the force
 * field of Bowser and bolts of lightning.
 */
#include "common.h"
#include "types.h"
#include "PR/gbi.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "overlays/ovl_4F.h"
#include "libfuncs.h"

#define SQ(x) ((x) * (x))

typedef struct SparkWork {
    /* 0x00 */ u8 color[3][4];
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 length;
    /* 0x1C */ Vec dir;
    /* 0x28 */ f32 speed;
} SparkWork; // sizeof 0x2C

/* a disc of light: vertex 0 is the center, 1 to 16 are the edge */
typedef struct DiscWork {
    /* 0x000 */ f32 angle[16];
    /* 0x040 */ f32 phase[17][4]; /* angles of the three colors, then the alpha */
    /* 0x150 */ f32 phaseStep[17][4];
    /* 0x260 */ f32 radius;
} DiscWork; // sizeof 0x264

/* a bolt of lightning: a zigzag line with a bright core and a glow on both sides */
typedef struct BoltWork {
    /* 0x0000 */ Vec dir;
    /* 0x000C */ Vec edge[2][65];
    /* 0x0624 */ Vec center[65];
    /* 0x0930 */ Vec up;
    /* 0x093C */ Vec edgeDir[2];
    /* 0x0954 */ Vec edgeEnd[2];
    /* 0x096C */ Vec step;
    /* 0x0978 */ Vec glow[2][65];
    /* 0x0F90 */ Vec glowDir[2];
    /* 0x0FA8 */ Vec glowEnd[2];
    /* 0x0FC0 */ f32 width;
    /* 0x0FC4 */ f32 length[65];
    /* 0x10C8 */ f32 speed;
    /* 0x10CC */ f32 reach;
    /* 0x10D0 */ s16 count;
    /* 0x10D2 */ s16 side;
    /* 0x10D4 */ u16 mode; /* 0: turns at the end and goes on, 1: fades out */
    /* 0x10D6 */ u16 isDone;
    /* 0x10D8 */ u8 color[4];
    /* 0x10DC */ f32 colorStep[4];
    /* 0x10EC */ f32 colors[65][4];
} BoltWork; // sizeof 0x14FC

extern u8 boardEnding1_SparkColor[3][4]; // colors of the sparks
extern Vtx *boardEnding1_DrawVtx[4][8]; /* [effect][frame buffer] */
extern Gfx *boardEnding1_DrawGfx[4][8]; // drawing lists, by effect and frame
omObjData *boardEnding1_DrawCreate(omObjFunc init, omObjFunc update, s32 vtxCount, s32 gfxCount);
u16 boardEnding1_BoltGrow(BoltWork *work);
void boardEnding1_BoltMakeGfx(omObjData *obj, Gfx *gfx, Vtx *vtx);

void boardEnding1_DrawInit(void);
void boardEnding1_DrawKill(omObjData *obj);
omObjData *boardEnding1_SparkDrawCreate(void);
void boardEnding1_SparkDrawInit(omObjData *obj);
void boardEnding1_SparkDrawMain(omObjData *obj);
void boardEnding1_SparkDrawStart(omObjData *obj, f32 x, f32 y, f32 z, u8 time);
omObjData *boardEnding1_DiscCreate(void);
void boardEnding1_DiscInit(omObjData *obj);
void boardEnding1_DiscMain(omObjData *obj);
void boardEnding1_DiscStart(omObjData *obj, f32 x, f32 y, f32 z, f32 rotY);
void boardEnding1_DiscStop(omObjData *obj);
omObjData *boardEnding1_BoltCreate(void);
void boardEnding1_BoltInit(omObjData *obj);
void boardEnding1_BoltMain(omObjData *obj);
void boardEnding1_BoltStart(omObjData *obj, u8 *color, f32 *colorStep, Vec *dir, f32 width, f32 reach, f32 speed, u16 mode);
void boardEnding1_BoltUpSet(BoltWork *work);

// Clears the lists of drawn objects.
void boardEnding1_DrawInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        boardEnding1_DrawVtx[i][0] = NULL;
        boardEnding1_DrawGfx[i][0] = NULL;
    }
}

// Creates an object that draws its own polygons.
omObjData *boardEnding1_DrawCreate(omObjFunc init, omObjFunc update, s32 vtxCount, s32 gfxCount) {
    omObjData *obj = omAddObj(500, 1, 0, -1, update);
    s16 slot;
    s32 i;

    for (slot = 0; slot < 4; slot++) {
        if (boardEnding1_DrawGfx[slot][0] == NULL) {
            break;
        }
    }
    if (slot == 4) {
        return NULL;
    }
    obj->work[0] = 0;
    obj->work[1] = slot;
    for (i = 0; i < Hu3DBufNum; i++) {
        boardEnding1_DrawVtx[slot][i] = HuMemAllocTag(vtxCount * sizeof(Vtx), OM_OBJ_TAG);
        boardEnding1_DrawGfx[slot][i] = HuMemAllocTag(gfxCount * sizeof(Gfx), OM_OBJ_TAG);
    }
    if (init != NULL) {
        init(obj);
    }
    *obj->model = Hu3DDisplayListModelCreate(0x684, boardEnding1_DrawGfx[slot][Hu3DBufNo], 4);
    return obj;
}

// Removes such an object.
void boardEnding1_DrawKill(omObjData *obj) {
    s32 slot = obj->work[1];
    s16 i;

    Hu3DModelKill(*obj->model);
    for (i = 0; i < Hu3DBufNum; i++) {
        if (boardEnding1_DrawVtx[slot][i] != NULL) {
            HuMemFree(boardEnding1_DrawVtx[slot][i]);
            boardEnding1_DrawVtx[slot][i] = NULL;
        }
        if (boardEnding1_DrawGfx[slot][i] != NULL) {
            HuMemFree(boardEnding1_DrawGfx[slot][i]);
            boardEnding1_DrawGfx[slot][i] = NULL;
        }
    }
    omDelObj(obj);
}

// Creates the sparks of the swords.
omObjData *boardEnding1_SparkDrawCreate(void) {
    omObjData *obj = boardEnding1_DrawCreate(boardEnding1_SparkDrawInit, boardEnding1_SparkDrawMain, 48, 114);

    obj->data = HuMemAllocTag(16 * sizeof(SparkWork), OM_OBJ_TAG);
    return obj;
}

// Prepares the display list of the sparks.
void boardEnding1_SparkDrawInit(omObjData *obj) {
    Gfx *gfx;
    Vtx *vtx;
    s32 left;
    s32 first;
    s32 count;
    s32 i;
    s32 j;
    s32 slot = obj->work[1];

    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = boardEnding1_DrawGfx[slot][i];
        vtx = boardEnding1_DrawVtx[slot][i];
        left = 48;
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        first = 0;
        do {
            count = left;
            if (count >= 30) {
                count = 30;
            }
            left -= count;
            gSPVertex(gfx++, &vtx[first], count, 0);
            for (j = 0; j < count; j += 3) {
                gSP1Triangle(gfx++, j, j + 1, j + 2, 0);
            }
            first += count;
        } while (left != 0);
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

// Moves and draws the sparks.
void boardEnding1_SparkDrawMain(omObjData *obj) {
    Vec dir;
    Vtx *vtx;
    SparkWork *spark;
    s32 i;
    s32 j;
    s16 value;
    s32 slot;
    Gfx **gfx;

    gfx = HmfModelData[*obj->model].hmf->dispList;
    slot = obj->work[1];
    *gfx = boardEnding1_DrawGfx[slot][Hu3DBufNo];
    if (obj->work[0] != 0) {
        vtx = boardEnding1_DrawVtx[slot][Hu3DBufNo];
        spark = obj->data;
        for (i = 0; i < 16; i++, spark++) {
            dir.x = spark->dir.x;
            dir.y = spark->dir.y;
            dir.z = spark->dir.z;
            MBVecNormalize(&dir);
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[0][j];
            }
            vtx->v.ob[0] = spark->pos.x;
            vtx->v.ob[1] = spark->pos.y;
            vtx->v.ob[2] = spark->pos.z;
            vtx++;
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[1][j];
            }
            vtx->v.ob[0] = dir.x * spark->length + spark->pos.x;
            vtx->v.ob[1] = dir.y * spark->length + spark->pos.y;
            vtx->v.ob[2] = dir.z * spark->length + spark->pos.z;
            vtx++;
            for (j = 0; j < 4; j++) {
                vtx->v.cn[j] = spark->color[2][j];
            }
            vtx->v.ob[0] = (dir.x + 0.08f) * (spark->length - 15.0f) + spark->pos.x;
            vtx->v.ob[1] = (spark->length - 15.0f) * dir.y + spark->pos.y;
            vtx->v.ob[2] = (spark->length - 15.0f) * dir.z + spark->pos.z;
            vtx++;
            spark->pos.x = dir.x * spark->speed + spark->pos.x;
            spark->pos.y = dir.y * spark->speed + spark->pos.y;
            spark->pos.z = dir.z * spark->speed + spark->pos.z;
            for (j = 0; j < 3; j++) {
                value = spark->color[j][0];
                value -= 5;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][0] = value;
                value = spark->color[j][1];
                value -= 13;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][1] = value;
                value = spark->color[j][2];
                value -= 18;
                if (value < 0) {
                    value = 0;
                }
                spark->color[j][2] = value;
            }
        }
        if (++obj->work[2] >= obj->work[3]) {
            obj->work[0] = 0;
            Hu3DModelAttrChange(*obj->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Starts the sparks at a position.
void boardEnding1_SparkDrawStart(omObjData *obj, f32 x, f32 y, f32 z, u8 time) {
    SparkWork *spark;
    s32 i;
    s32 j;
    s32 k;

    omSetTra(obj, x, y, z);
    obj->work[3] = time;
    obj->work[0] = 1;
    obj->work[2] = 0;
    Hu3DModelAttrChange(*obj->model, HU3D_ATTR_DISPOFF, 0);
    spark = obj->data;
    for (i = 0; i < 16; i++, spark++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                spark->color[j][k] = boardEnding1_SparkColor[j][k];
            }
        }
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->length = rand8() % 120 - 40;
        spark->speed = rand8() % 110 - 50;
        spark->dir.x = sindf((rand8() + rand8()) % 360);
        spark->dir.y = sindf((rand8() + rand8()) % 360);
        spark->dir.z = sindf((rand8() + rand8()) % 360);
        if (spark->dir.x == 0.0f && spark->dir.y == 0.0f && spark->dir.z == 0.0f) {
            spark->dir.y = 1.0f;
        }
        MBVecNormalize(&spark->dir);
    }
}

// Creates the force field of Bowser, a disc of light.
omObjData *boardEnding1_DiscCreate(void) {
    omObjData *obj = boardEnding1_DrawCreate(boardEnding1_DiscInit, boardEnding1_DiscMain, 17, 114);

    obj->data = HuMemAllocTag(sizeof(DiscWork), OM_OBJ_TAG);
    return obj;
}

// Prepares the display list of the disc.
void boardEnding1_DiscInit(omObjData *obj) {
    Gfx *gfx;
    Vtx *vtx;
    s32 left;
    s32 first;
    s32 count;
    s32 i;
    s32 j;
    s32 slot = obj->work[1];

    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = boardEnding1_DrawGfx[slot][i];
        vtx = boardEnding1_DrawVtx[slot][i];
        left = 17;
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        first = 0;
        do {
            count = left;
            if (count >= 30) {
                count = 30;
            }
            left -= count;
            gSPVertex(gfx++, &vtx[first], count, 0);
            for (j = 1; j < count; j++) {
                if (j < count - 1) {
                    gSP1Triangle(gfx++, 0, j + 1, j, 0);
                } else {
                    gSP1Triangle(gfx++, 0, 1, j, 0);
                }
            }
            first += count;
        } while (left != 0);
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

// Moves and draws the disc.
void boardEnding1_DiscMain(omObjData *obj) {
    Vtx *vtx;
    DiscWork *work;
    f32 angle;
    Gfx **gfx;
    s32 slot;
    s32 i;
    s32 j;

    gfx = HmfModelData[*obj->model].hmf->dispList;
    slot = obj->work[1];
    *gfx = boardEnding1_DrawGfx[slot][Hu3DBufNo];
    if (obj->work[0] != 0) {
        vtx = boardEnding1_DrawVtx[slot][Hu3DBufNo];
        work = obj->data;
        vtx->v.ob[0] = 0;
        vtx->v.ob[1] = 0;
        vtx->v.ob[2] = 0;
        for (j = 0; j < 3; j++) {
            vtx->v.cn[j] = fabs(sindf(work->phase[0][j])) * 255.0;
            work->phase[0][j] += work->phaseStep[0][j];
            if (work->phase[0][j] >= 360.0f) {
                work->phase[0][j] -= 360.0f;
            }
        }
        vtx->v.cn[3] = work->phase[0][3];
        vtx++;
        angle = 0.0f;
        for (i = 1; i < 17; i++) {
            vtx->v.ob[0] = sindf(angle) * work->radius;
            vtx->v.ob[1] = cosdf(angle) * work->radius;
            vtx->v.ob[2] = 0;
            work->angle[i - 1] += 5.0f;
            if (work->angle[i - 1] >= 360.0f) {
                work->angle[i - 1] -= 360.0f;
            }
            for (j = 0; j < 3; j++) {
                vtx->v.cn[j] = fabs(sindf(work->phase[i][j])) * 255.0;
                work->phase[i][j] += work->phaseStep[i][j];
                if (work->phase[i][j] >= 360.0f) {
                    work->phase[i][j] -= 360.0f;
                }
            }
            vtx->v.cn[3] = work->phase[0][3];
            vtx++;
            angle += 22.5f;
        }
        if (work->radius < 180.0f) {
            work->radius += 30.0f;
        } else if (obj->work[2] == 1) {
            for (i = 0; i < 17; i++) {
                work->phase[i][3] -= work->phaseStep[i][3];
                if (work->phase[i][3] < 0.0f) {
                    work->phase[i][3] = 0.0f;
                }
            }
        }
    }
}

// Shows the disc at a position.
void boardEnding1_DiscStart(omObjData *obj, f32 x, f32 y, f32 z, f32 rotY) {
    DiscWork *work = obj->data;
    s32 i;

    Hu3DModelAttrChange(*obj->model, HU3D_ATTR_DISPOFF, 0);
    obj->work[0] = 1;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->rot.y = rotY;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    for (i = 0; i < 16; i++) {
        work->angle[i] = (i & 1) * 180.0f;
    }
    work->radius = 0.0f;
    work->phase[0][0] = 315.0f;
    work->phase[0][1] = 0.0f;
    work->phase[0][2] = 45.0f;
    work->phase[0][3] = 255.0f;
    work->phaseStep[0][0] = 4.0f;
    work->phaseStep[0][1] = 0.0f;
    work->phaseStep[0][2] = 4.0f;
    work->phaseStep[0][3] = 10.0f;
    for (i = 1; i < 17; i++) {
        work->phase[i][0] = 90.0f;
        work->phase[i][1] = 0.0f;
        work->phase[i][2] = 0.0f;
        work->phase[i][3] = 64.0f;
        work->phaseStep[i][0] = 4.0f;
        work->phaseStep[i][1] = 0.0f;
        work->phaseStep[i][2] = 4.0f;
        work->phaseStep[i][3] = 10.0f;
    }
}

// Hides the disc.
void boardEnding1_DiscStop(omObjData *obj) {
    Hu3DModelAttrChange(*obj->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->work[0] = 0;
}

// Creates a bolt of lightning.
omObjData *boardEnding1_BoltCreate(void) {
    omObjData *obj = boardEnding1_DrawCreate(boardEnding1_BoltInit, boardEnding1_BoltMain, 260, 690);

    obj->data = HuMemAllocTag(sizeof(BoltWork), OM_OBJ_TAG);
    return obj;
}

// Prepares the display lists of the bolt.
void boardEnding1_BoltInit(omObjData *obj) {
    s32 slot = obj->work[1];
    s16 i;

    for (i = 0; i < Hu3DBufNum; i++) {
        boardEnding1_BoltMakeGfx(obj, boardEnding1_DrawGfx[slot][i], boardEnding1_DrawVtx[slot][i]);
    }
}

// Writes the display list of the bolt.
void boardEnding1_BoltMakeGfx(omObjData *obj, Gfx *gfx, Vtx *vtx) {
    BoltWork *work = obj->data;
    s32 left;
    s32 first;
    s32 count;
    s32 i;

    if (obj->work[0] == 1) {
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        left = work->count * 4;
        first = 0;
        while (left > 4) {
            count = (left > 32) ? 32 : left;
            gSPVertex(gfx++, &vtx[first], count, 0);
            for (i = 4; i < count; i += 4) {
                gSP1Triangle(gfx++, i - 2, i - 1, i + 2, 0);
                gSP1Triangle(gfx++, i - 1, i + 3, i + 2, 0);
                gSP1Triangle(gfx++, i - 4, i - 3, i, 0);
                gSP1Triangle(gfx++, i - 3, i + 1, i, 0);
            }
            count -= 4;
            left -= count;
            first += count;
        }
        gDPPipeSync(gfx++);
    }
    gSPEndDisplayList(gfx++);
}

// Moves the bolt and its color.
void boardEnding1_BoltMain(omObjData *obj) {
    Vtx *vtx;
    BoltWork *work;
    s32 last;
    s32 i;
    s32 j;
    s32 k;
    s32 alpha;
    f32 step;

    *HmfModelData[*obj->model].hmf->dispList = boardEnding1_DrawGfx[obj->work[1]][Hu3DBufNo];
    if (obj->work[0] != 0) {
        vtx = boardEnding1_DrawVtx[obj->work[1]][Hu3DBufNo];
        work = obj->data;
        last = work->count - 1;
        step = work->speed;
        work->length[last] -= step;
        while (work->length[last] <= 0.0f && work->isDone == 0) {
            step = -work->length[last];
            for (i = 0; i < 2; i++) {
                work->edge[i][last].x = work->edgeEnd[i].x;
                work->edge[i][last].y = work->edgeEnd[i].y;
                work->edge[i][last].z = work->edgeEnd[i].z;
                work->glow[i][last].x = work->glowEnd[i].x;
                work->glow[i][last].y = work->glowEnd[i].y;
                work->glow[i][last].z = work->glowEnd[i].z;
            }
            if (boardEnding1_BoltGrow(work) != 0) {
                work->isDone = 1;
                break;
            }
            last = work->count - 1;
            work->length[last] -= step;
        }
        if (work->isDone == 0) {
            for (i = 0; i < 2; i++) {
                work->edge[i][last].x += step * work->edgeDir[i].x;
                work->edge[i][last].y += step * work->edgeDir[i].y;
                work->edge[i][last].z += step * work->edgeDir[i].z;
                work->glow[i][last].x += step * work->glowDir[i].x;
                work->glow[i][last].y += step * work->glowDir[i].y;
                work->glow[i][last].z += step * work->glowDir[i].z;
            }
        } else {
            switch (work->mode) {
                case 0:
                    work->dir.x = 1.0f - work->dir.x;
                    work->dir.z = 1.0f - work->dir.z;
                    work->dir.y += rand8() / 50.0f;
                    MBVecNormalize(&work->dir);
                    work->reach += 500.0f;
                    work->mode = 1;
                    boardEnding1_BoltUpSet(work);
                    work->isDone = 0;
                    break;
                case 1:
                    for (i = 0; i < work->count; i++) {
                        work->colors[i][3] -= 40.0f;
                        if (work->colors[i][3] < 0.0f) {
                            work->colors[i][3] = 0.0f;
                        }
                    }
                    break;
            }
        }
        for (i = 0; i < work->count; i++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    vtx->v.cn[k] = work->colors[i][k];
                }
                vtx->v.ob[0] = work->edge[j][i].x;
                vtx->v.ob[1] = work->edge[j][i].y;
                vtx->v.ob[2] = work->edge[j][i].z;
                vtx++;
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    vtx->v.cn[k] = work->colors[i][k];
                }
                alpha = work->colors[i][3];
                alpha -= 30.0f;
                if (alpha < 0.0f) {
                    alpha = 0;
                }
                vtx->v.cn[3] = alpha;
                vtx->v.ob[0] = work->glow[j][i].x;
                vtx->v.ob[1] = work->glow[j][i].y;
                vtx->v.ob[2] = work->glow[j][i].z;
                vtx++;
            }
        }
        boardEnding1_BoltMakeGfx(obj, boardEnding1_DrawGfx[obj->work[1]][Hu3DBufNo], boardEnding1_DrawVtx[obj->work[1]][Hu3DBufNo]);
    }
}

// Starts a bolt.
void boardEnding1_BoltStart(omObjData *obj, u8 *color, f32 *colorStep, Vec *dir, f32 width, f32 reach, f32 speed, u16 mode) {
    BoltWork *work = obj->data;
    s32 i;

    obj->work[0] = 1;
    Hu3DModelAttrChange(*obj->model, HU3D_ATTR_DISPOFF, 0);
    work->dir = *dir;
    boardEnding1_BoltUpSet(work);
    for (i = 0; i < 4; i++) {
        work->color[i] = color[i];
        work->colorStep[i] = colorStep[i];
    }
    work->reach = reach;
    work->speed = speed;
    work->mode = mode;
    work->width = width;
    work->isDone = 0;
    work->count = work->side = 1;
    for (i = 0; i < 2; i++) {
        work->edge[i][0].x = 0.0f;
        work->edge[i][0].y = 0.0f;
        work->edge[i][0].z = 0.0f;
        work->glow[i][0].x = 0.0f;
        work->glow[i][0].y = 0.0f;
        work->glow[i][0].z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        work->colors[0][i] = color[i];
    }
    work->center[0].x = 0.0f;
    work->center[0].y = 0.0f;
    work->center[0].z = 0.0f;
    boardEnding1_BoltGrow(work);
}

// Direction across the bolt.
void boardEnding1_BoltUpSet(BoltWork *work) {
    f32 angle = MBVecAngleGet(&work->dir) + 90.0f;

    work->up.x = sindf(angle);
    work->up.y = 0.0f;
    work->up.z = cosdf(angle);
    MBVecNormalize(&work->up);
}

/* add a corner to the bolt; returns 1 when the bolt is complete */
u16 boardEnding1_BoltGrow(BoltWork *work) {
    s32 last;
    s32 i;
    s32 j;
    s32 bend;
    f32 dist;
    f32 width;

    if (work->count == 64) {
        return 1;
    }
    last = work->count - 1;
    dist = kmc_sqrtf(SQ(work->center[last].x) + SQ(work->center[last].z));
    if (dist >= work->reach) {
        return 1;
    }
    width = work->width;
    for (i = 0; i < 2; i++) {
        work->edge[i][last + 1] = work->edge[i][last];
        work->glow[i][last + 1] = work->glow[i][last];
    }
    work->count++;
    last = work->count - 1;
    for (i = 0; i < 4; i++) {
        work->colors[last][i] = work->color[i];
    }
    for (i = 0; i < last; i++) {
        for (j = 0; j < 4; j++) {
            work->colors[i][j] += work->colorStep[j];
            if (work->colors[i][j] < 0.0f) {
                work->colors[i][j] = 0.0f;
            }
        }
    }
    work->length[last] = rand8() % 20 + 20;
    if (rand8() % 10 < 4 && work->count > 4) {
        work->length[last] += 50.0f;
    }
    if (dist + work->length[last] >= work->reach) {
        work->length[last] = dist + work->length[last] - work->reach;
    }
    bend = (rand8() % 20 + 5) * work->side;
    work->step = work->dir;
    work->step.y += sindf(bend) * 3.0f;
    MBVecNormalize(&work->step);
    if (work->side > 0) {
        work->side = -1;
    } else {
        work->side = 1;
    }
    work->edgeDir[0].x = work->step.y * work->up.z - work->step.z * work->up.y;
    work->edgeDir[0].y = work->step.z * work->up.x - work->step.x * work->up.z;
    work->edgeDir[0].z = work->step.x * work->up.y - work->step.y * work->up.x;
    MBVecNormalize(&work->edgeDir[0]);
    work->edgeDir[1].x = -work->edgeDir[0].x;
    work->edgeDir[1].y = -work->edgeDir[0].y;
    work->edgeDir[1].z = -work->edgeDir[0].z;
    work->center[last].x = work->center[last - 1].x + work->step.x * work->length[last];
    work->center[last].y = work->center[last - 1].y + work->step.y * work->length[last];
    work->center[last].z = work->center[last - 1].z + work->step.z * work->length[last];
    for (i = 0; i < 2; i++) {
        work->glowEnd[i].x = work->center[last].x + (width + 5.0f) * work->edgeDir[i].x;
        work->glowEnd[i].y = work->center[last].y + (width + 5.0f) * work->edgeDir[i].y;
        work->glowEnd[i].z = work->center[last].z + (width + 5.0f) * work->edgeDir[i].z;
        work->glowDir[i].x = work->glowEnd[i].x - work->glow[i][last].x;
        work->glowDir[i].y = work->glowEnd[i].y - work->glow[i][last].y;
        work->glowDir[i].z = work->glowEnd[i].z - work->glow[i][last].z;
        MBVecNormalize(&work->glowDir[i]);
        work->edgeEnd[i].x = width * work->edgeDir[i].x + work->center[last].x;
        work->edgeEnd[i].y = width * work->edgeDir[i].y + work->center[last].y;
        work->edgeEnd[i].z = width * work->edgeDir[i].z + work->center[last].z;
        work->edgeDir[i].x = work->edgeEnd[i].x - work->edge[i][last].x;
        work->edgeDir[i].y = work->edgeEnd[i].y - work->edge[i][last].y;
        work->edgeDir[i].z = work->edgeEnd[i].z - work->edge[i][last].z;
        MBVecNormalize(&work->edgeDir[i]);
    }
    return 0;
}
