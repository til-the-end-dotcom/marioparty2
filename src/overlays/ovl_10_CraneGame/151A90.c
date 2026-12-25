/*
 * Crane Game: shadows.
 * A list of round shadows. Each one is laid over the faces of the floor below its object, drawn with its own display
 * list, and can fade.
 */
#include "common.h"
#include "types.h"
#include "variables.h"
#include "engine/graphics.h"
#include "engine/mallocblock.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/sprite.h"
#include "overlays/ovl_10.h"
#include "game/matrix.h"
#include "libfuncs.h"

#define SHADOW_MAX 64
#define SHADOW_VTX_MAX 28

typedef struct ShadowVec {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} ShadowVec; // sizeof 0x6

typedef struct ShadowRate {
    /* 0x00 */ f32 now;
    /* 0x04 */ f32 target;
} ShadowRate; // sizeof 0x8

/* the vertices of a triangle or a square; bit 15 of the first one marks a square */
typedef s16 ShadowFace[4];

/* the display list and the vertices of one part of a model */
typedef struct ShadowPart {
    /* 0x00 */ Gfx *gfx;
    /* 0x04 */ u16 vtxStart;
    /* 0x06 */ u16 vtxNum;
} ShadowPart; // sizeof 0x8

typedef struct ShadowPartList {
    /* 0x000 */ ShadowPart part[64];
    /* 0x200 */ s16 gfxStart[64];
} ShadowPartList; // sizeof 0x280

typedef struct ShadowOrder {
    /* 0x00 */ s16 key;
    /* 0x02 */ s16 no;
} ShadowOrder; // sizeof 0x4

extern Vec craneGame_ShadowLightPos;
extern f32 craneGame_ShadowSize;
extern Gfx craneGame_ShadowDl[];
extern Vtx craneGame_ShadowFloorVtx[3];
extern s16 craneGame_ShadowSprite;
extern s16 craneGame_ShadowNum;
extern s16 craneGame_ShadowBuffer; // which of the three buffers is written
extern s16 craneGame_ShadowModel[SHADOW_MAX];
extern ShadowRate craneGame_ShadowAlpha[SHADOW_MAX];
extern Vtx *craneGame_ShadowVtx[SHADOW_MAX][3];
extern ShadowPart *craneGame_ShadowParts[SHADOW_MAX];
extern s16 craneGame_ShadowAnim;
extern void *craneGame_ShadowTexture;
extern s16 craneGame_ShadowNo; // shadow that is being made or drawn
extern f32 craneGame_ShadowNowAlpha;
extern s32 craneGame_ShadowFrame;
extern s16 craneGame_ShadowOnFloor;
extern f32 craneGame_ShadowFloorY;
extern Vtx craneGame_ShadowFloorVtxBuf[3][4];
extern Mtx craneGame_ShadowMtx[3];
extern ShadowVec *craneGame_ShadowVecBuf;
extern Vtx *craneGame_ShadowVtxBuf;
extern ShadowFace *craneGame_ShadowFaceBuf;
extern u16 *craneGame_ShadowCountBuf;
extern s16 craneGame_ShadowVtxNum;
extern s16 craneGame_ShadowFaceNum;
extern ShadowOrder *craneGame_ShadowOrderBuf;
extern s16 craneGame_ShadowVtxNo[33];
extern s16 craneGame_ShadowVtxNoNum;
extern s16 craneGame_ShadowVtxOut;

void craneGame_ShadowSizeSet(f32);
void craneGame_ShadowDraw(Gfx **gfx, s32 camera, s32);
void craneGame_ShadowFade(s16 modelNo, f32 rate);
void craneGame_ShadowSet(s16 modelNo, f32 rate);
Gfx *craneGame_ShadowModelDraw(Gfx *gfx, HmfData *hmf, f32 (*viewMtx)[4]);
void craneGame_ShadowModelInit(s16 modelNo);
void craneGame_ShadowVtxGet(HmfObjData *mesh, ShadowVec *vtx, s16 num);
void craneGame_ShadowFaceSort(void);
void craneGame_ShadowGfxMake(Gfx **gfx, HmfData *hmf);
Gfx *craneGame_ShadowGfxWrite(Gfx *gfx, u8 (*tris)[4], s16 triNum);
Gfx *craneGame_ShadowFloorDraw(Gfx *gfx, s32 camera);

// Starts the shadows.
void craneGame_ShadowInit(void) {
    void *data;

    craneGame_ShadowNum = craneGame_ShadowBuffer = 0;
    craneGame_ShadowFrame = 0;
    craneGame_ShadowSprite = Hu3DHookFuncCreate(0, craneGame_ShadowDraw, 2);
    craneGame_ShadowLightPos.x = craneGame_ShadowLightPos.y = craneGame_ShadowLightPos.z = 0.0f;
    craneGame_ShadowSize = 1.0f;
    craneGame_ShadowOnFloor = 0;
    data = DataRead(0x200012);
    craneGame_ShadowAnim = SprAnimRead(data);
    DataClose(data);
    craneGame_ShadowTexture = *(void **)SprAnimGet(craneGame_ShadowAnim)->images;
}

// Removes the shadows.
void craneGame_ShadowKill(void) {
    s32 i;

    if (craneGame_ShadowNum != 0) {
        for (i = 0; i < craneGame_ShadowNum; i++) {
            HuMemFree(craneGame_ShadowVtx[i][0]);
            HuMemFree(craneGame_ShadowVtx[i][1]);
            HuMemFree(craneGame_ShadowVtx[i][2]);
            HuMemFree(craneGame_ShadowParts[i]->gfx);
            HuMemFree(craneGame_ShadowParts[i]);
        }
    }
    Hu3DModelKill(craneGame_ShadowSprite);
    craneGame_ShadowBuffer = 0;
    craneGame_ShadowNum = 0;
}

/* gives a model a shadow */
void craneGame_ShadowAdd(s16 modelNo) {
    craneGame_ShadowModel[craneGame_ShadowNum] = modelNo;
    craneGame_ShadowAlpha[craneGame_ShadowNum].now = 1.0f;
    craneGame_ShadowAlpha[craneGame_ShadowNum].target = 1.0f;
    craneGame_ShadowVtx[craneGame_ShadowNum][0] = NULL;
    craneGame_ShadowVtx[craneGame_ShadowNum][1] = NULL;
    craneGame_ShadowVtx[craneGame_ShadowNum][2] = NULL;
    craneGame_ShadowParts[craneGame_ShadowNum] = NULL;
    craneGame_ShadowNo = craneGame_ShadowNum;
    craneGame_ShadowModelInit(modelNo);
    craneGame_ShadowNum++;
}

/* fades the shadow of a model */
void craneGame_ShadowFade(s16 modelNo, f32 rate) {
    s32 i;

    for (i = 0; i < craneGame_ShadowNum; i++) {
        if (craneGame_ShadowModel[i] == modelNo) {
            craneGame_ShadowAlpha[i].target = rate;
            break;
        }
    }
}

/* sets the shadow of a model at once */
void craneGame_ShadowSet(s16 modelNo, f32 rate) {
    s32 i;

    for (i = 0; i < craneGame_ShadowNum; i++) {
        if (craneGame_ShadowModel[i] == modelNo) {
            craneGame_ShadowAlpha[i].now = craneGame_ShadowAlpha[i].target = rate;
            break;
        }
    }
}

// Turns on the round shadow on a flat floor.
void craneGame_ShadowFloorSet(f32 y) {
    craneGame_ShadowOnFloor = 1;
    craneGame_ShadowFloorY = y;
}

// Place of the thing that throws the shadow.
void craneGame_ShadowPosSet(f32 x, f32 y, f32 z) {
    craneGame_ShadowLightPos.x = x;
    craneGame_ShadowLightPos.y = y;
    craneGame_ShadowLightPos.z = z;
}

// Size of the shadow.
void craneGame_ShadowSizeSet(f32 value) {
    craneGame_ShadowSize = value;
}

/* draws all the shadows, seen from the light at craneGame_ShadowLightPos */
void craneGame_ShadowDraw(Gfx **gfx, s32 camera, s32 layer) {
    f32 mtx[4][4];
    f32 transMtx[4][4];
    f32 viewMtx[4][4];
    HmfModel *model;
    HmfData *hmf;
    s32 i;

    if (++craneGame_ShadowBuffer > 2) {
        craneGame_ShadowBuffer = 0;
    }
    craneGame_ShadowFrame = (craneGame_ShadowFrame + 1) & 0xF;
    gDPPipeSync((*gfx)++);
    gSPDisplayList((*gfx)++, craneGame_ShadowDl);
    gDPPipeSync((*gfx)++);
    gDPSetCycleType((*gfx)++, G_CYC_1CYCLE);
    gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_CULL_BACK | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetRenderMode((*gfx)++, G_RM_AA_ZB_XLU_DECAL, G_RM_NOOP2);
    gDPSetCombineLERP((*gfx)++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, SHADE, 0);
    gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*gfx)++, 8, 8, 8, 8);
    gDPSetColorDither((*gfx)++, G_CD_NOISE);
    gDPSetAlphaDither((*gfx)++, G_AD_PATTERN);
    gDPSetTexturePersp((*gfx)++, G_TP_PERSP);
    gDPSetPrimColor((*gfx)++, 0, 0, 255, 255, 255, 176);
    gDPLoadTextureBlock_4b((*gfx)++, craneGame_ShadowTexture, G_IM_FMT_I, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPTexture((*gfx)++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    Hu3DCamDisplayListSet(0, gfx);
    HuMtxL2F(mtx, &((HuCamMtxs *)camera)->lookAtMtx);
    Hu3DMtxTransApply(mtx, craneGame_ShadowLightPos.x, craneGame_ShadowLightPos.y, craneGame_ShadowLightPos.z);
    HuMtxTransF(transMtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
    Hu3DMtxInverse33(mtx, viewMtx);
    HuMtxCatF(transMtx, viewMtx, viewMtx);
    for (i = 0; i < craneGame_ShadowNum; i++) {
        craneGame_ShadowNo = i;
        if (omPauseChk() + omAllPauseF == 0) {
            if (craneGame_ShadowAlpha[i].now < craneGame_ShadowAlpha[i].target) {
                craneGame_ShadowAlpha[i].now += 0.1;
                if (craneGame_ShadowAlpha[i].now > craneGame_ShadowAlpha[i].target) {
                    craneGame_ShadowAlpha[i].now = craneGame_ShadowAlpha[i].target;
                }
            } else {
                craneGame_ShadowAlpha[i].now -= 0.1;
                if (craneGame_ShadowAlpha[i].now < craneGame_ShadowAlpha[i].target) {
                    craneGame_ShadowAlpha[i].now = craneGame_ShadowAlpha[i].target;
                }
            }
            craneGame_ShadowAlpha[i].target = 1.0f;
        }
        craneGame_ShadowNowAlpha = craneGame_ShadowAlpha[i].now;
        if (craneGame_ShadowModel[i] >= 0) {
            model = &HmfModelData[craneGame_ShadowModel[i]];
            hmf = model->hmf;
            if (hmf != NULL && !(model->attr & HU3D_ATTR_DISPOFF) && craneGame_ShadowNowAlpha != 0.0f) {
                *gfx = craneGame_ShadowModelDraw(*gfx, hmf, viewMtx);
            }
        }
    }
    gDPPipeSync((*gfx)++);
    gDPSetRenderMode((*gfx)++, G_RM_AA_ZB_XLU_SURF | CVG_DST_SAVE, G_RM_NOOP2);
    *gfx = craneGame_ShadowFloorDraw(*gfx, camera);
    gDPPipeSync((*gfx)++);
}

/* projects the shadow texture on one model */
Gfx *craneGame_ShadowModelDraw(Gfx *gfx, HmfData *hmf, f32 (*viewMtx)[4]) {
    f32 mtx[4][4];
    f32 lightMtx[4][4];
    Vtx *vtxs = craneGame_ShadowVtx[craneGame_ShadowNo][craneGame_ShadowBuffer];
    ShadowPart *part;
    HmfObjData *mesh;
    Mtx *partMtx;
    Vtx *vtx;
    f32 lightX;
    f32 lightZ;
    f32 rate;
    s32 tex;
    s32 i;
    s32 j;

    gSPSegment(gfx++, 0x01, osVirtualToPhysical(vtxs));
    part = craneGame_ShadowParts[craneGame_ShadowNo];
    for (i = 0; i < (hmf->objNum & 0x3F); i++, part++) {
        mesh = &hmf->objs[i];
        partMtx = Hu3DSortEntryTbl[Hu3DSortList[hmf->sortNo][mesh->sortNo].idx].mtx;
        HuMtxL2F(mtx, partMtx);
        gSPMatrix(gfx++, osVirtualToPhysical(partMtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        HuMtxCatF(mtx, viewMtx, lightMtx);
        if (ABS(lightMtx[3][0]) > 300.0 || ABS(lightMtx[3][2]) > 300.0) {
            continue;
        }
        vtx = &vtxs[part->vtxStart];
        for (j = 0; j < part->vtxNum; j++, vtx++) {
            lightX = vtx->v.ob[0] * lightMtx[0][0] + vtx->v.ob[1] * lightMtx[1][0] + vtx->v.ob[2] * lightMtx[2][0] + lightMtx[3][0];
            lightZ = vtx->v.ob[0] * lightMtx[0][2] + vtx->v.ob[1] * lightMtx[1][2] + vtx->v.ob[2] * lightMtx[2][2] + lightMtx[3][2];
            rate = vtx->v.ob[0] * lightMtx[0][1] + vtx->v.ob[1] * lightMtx[1][1] + vtx->v.ob[2] * lightMtx[2][1] + lightMtx[3][1];
            rate = -rate / 1200.0;
            if (rate < 0.0) {
                rate = 0.0f;
            } else if (rate > 1.0) {
                rate = 1.0f;
            }
            tex = (s16)(lightX * 16.0f / ((rate + 1.0) * craneGame_ShadowSize * 120.0)) << 5;
            vtx->v.tc[0] = tex + 0x200;
            tex = (s16)(lightZ * 16.0f / ((rate + 1.0) * craneGame_ShadowSize * 120.0)) << 5;
            vtx->v.tc[1] = tex + 0x200;
            if (rate > 1.0) {
                rate = 1.0f;
            }
            vtx->v.cn[3] = (208.0 - rate * 208.0f * 0.5) * craneGame_ShadowNowAlpha;
        }
        gSPDisplayList(gfx++, part->gfx);
    }
    return gfx;
}

/* makes the shadow's vertices and display lists for a model */
void craneGame_ShadowModelInit(s16 modelNo) {
    ShadowPartList list;
    Gfx *gfx;
    Gfx *gfxStart;
    Gfx *gfxCopy;
    ShadowPart *part;
    Vtx *vtxs;
    HmfData *hmf = HmfModelData[modelNo].hmf;
    s32 size;
    s32 i;

    craneGame_ShadowParts[craneGame_ShadowNo] = HuMemAllocTag((hmf->objNum & 0x3F) * sizeof(ShadowPart), hmf->memTag);
    gfxStart = gfx = HuMemAllocTag(0x10000, hmf->memTag);
    craneGame_ShadowVtxBuf = HuMemAllocTag(0x10000, hmf->memTag);
    craneGame_ShadowVecBuf = HuMemAllocTag(hmf->srcVtxNum * sizeof(ShadowVec), hmf->memTag);
    craneGame_ShadowFaceBuf = HuMemAllocTag(0x8000, hmf->memTag);
    craneGame_ShadowCountBuf = HuMemAllocTag(hmf->srcVtxNum * sizeof(u16), hmf->memTag);
    craneGame_ShadowOrderBuf = HuMemAllocTag(0x4000, hmf->memTag);
    craneGame_ShadowVtxOut = 0;
    for (i = 0; i < (hmf->objNum & 0x3F); i++) {
        list.gfxStart[i] = ((u32)gfx - (u32)gfxStart) / sizeof(Gfx);
        list.part[i].vtxStart = craneGame_ShadowVtxOut;
        craneGame_ShadowVtxGet(&hmf->objs[i], hmf->srcVtx, hmf->srcVtxNum);
        craneGame_ShadowFaceSort();
        craneGame_ShadowGfxMake(&gfx, hmf);
        list.part[i].vtxNum = craneGame_ShadowVtxOut - list.part[i].vtxStart;
    }
    HuMemFree(craneGame_ShadowVecBuf);
    HuMemFree(craneGame_ShadowFaceBuf);
    HuMemFree(craneGame_ShadowCountBuf);
    HuMemFree(craneGame_ShadowOrderBuf);
    size = (u8 *)gfx - (u8 *)gfxStart;
    gfxCopy = HuMemAllocTag(size, hmf->memTag);
    bcopy(gfxStart, gfxCopy, size);
    part = craneGame_ShadowParts[craneGame_ShadowNo];
    for (i = 0; i < (hmf->objNum & 0x3F); i++) {
        part[i].gfx = &gfxCopy[list.gfxStart[i]];
        part[i].vtxStart = list.part[i].vtxStart;
        part[i].vtxNum = list.part[i].vtxNum;
    }
    HuMemFree(gfxStart);
    for (i = 0; i < 3; i++) {
        size = craneGame_ShadowVtxOut * sizeof(Vtx);
        vtxs = HuMemAllocTag(size, hmf->memTag);
        craneGame_ShadowVtx[craneGame_ShadowNo][i] = vtxs;
        bcopy(craneGame_ShadowVtxBuf, vtxs, size);
    }
    HuMemFree(craneGame_ShadowVtxBuf);
}

/* collects the different vertices of the triangles and squares of a mesh */
void craneGame_ShadowVtxGet(HmfObjData *mesh, ShadowVec *vtx, s16 num) {
    u16 *count = craneGame_ShadowCountBuf;
    ShadowOrder *order;
    HmfObjFace *face;
    ShadowVec *src;
    ShadowVec *dst;
    s16 *idx;
    s32 vtxNum;
    s32 faceNum;
    s32 idxNum;
    s32 i;
    s32 j;
    s32 k;

    memset(count, 0, num * sizeof(u16));
    order = craneGame_ShadowOrderBuf;
    face = mesh->faces;
    vtxNum = 0;
    faceNum = 0;
    for (i = 0; i < (mesh->faceNum & 0x7FFF); i++, face++) {
        idxNum = face->vtxNum & 7;
        // can never be true, as in the game
        if (idxNum < 3 && idxNum > 4) {
            continue;
        }
        idx = craneGame_ShadowFaceBuf[i];
        for (j = 0; j < idxNum; j++) {
            src = &vtx[face->vtxNo[j]];
            dst = craneGame_ShadowVecBuf;
            dst[vtxNum].x = src->x;
            dst[vtxNum].y = src->y;
            dst[vtxNum].z = src->z;
            for (k = 0; src->x != dst->x || src->y != dst->y || src->z != dst->z; k++, dst++) {
            }
            vtxNum += k >= vtxNum;
            count[k]++;
            if (j == 0) {
                if (idxNum > 3) {
                    k |= 0x8000;
                }
            }
            *idx++ = k;
        }
        order->key = 0;
        order->no = faceNum;
        order++;
        faceNum++;
    }
    craneGame_ShadowVtxNum = vtxNum;
    craneGame_ShadowFaceNum = faceNum;
}

/* puts the faces with the most shared vertices first */
void craneGame_ShadowFaceSort(void) {
    ShadowOrder *order;
    ShadowOrder *best;
    ShadowOrder *other;
    s16 *idx;
    s16 rank;
    s32 idxNum;
    s16 sum;
    s16 temp;
    s32 i;
    s32 j;

    if (craneGame_ShadowVtxNum > SHADOW_VTX_MAX) {
        rank = craneGame_ShadowVtxNum;
        order = craneGame_ShadowOrderBuf;
        for (i = 0; i < craneGame_ShadowFaceNum; i++, order++) {
            idx = craneGame_ShadowFaceBuf[i];
            idxNum = 3;
            if (idx[0] & 0x8000) {
                idxNum = 4;
            }
            sum = 0;
            for (j = 0; j < idxNum; j++) {
                sum += craneGame_ShadowCountBuf[*idx++ & 0x7FFF];
            }
            order->key = sum * 100 / idxNum + rank--;
        }
        order = craneGame_ShadowOrderBuf;
        for (i = 0; i < craneGame_ShadowFaceNum - 1; i++, order++) {
            best = order;
            other = order + 1;
            for (j = i; j < craneGame_ShadowFaceNum - 1; j++, other++) {
                if (best->key < other->key) {
                    best = other;
                }
            }
            temp = order->key;
            order->key = best->key;
            best->key = temp;
            temp = order->no;
            order->no = best->no;
            best->no = temp;
        }
    }
}

/* turns the sorted faces into display lists of at most 32 vertices */
void craneGame_ShadowGfxMake(Gfx **gfx, HmfData *hmf) {
    u8 (*tris)[4];
    u8 (*start)[4];
    ShadowOrder *order;
    s16 *idx;
    u8 *out;
    s16 triNum;
    s16 no;
    s16 *vtxNo;
    s16 flag;
    s32 idxNum;
    s32 i;
    s32 j;

    start = tris = HuMemAllocTag(craneGame_ShadowFaceNum * 4, hmf->memTag);
    triNum = 0;
    craneGame_ShadowVtxNoNum = 0;
    order = craneGame_ShadowOrderBuf;
    for (i = 0; i < craneGame_ShadowFaceNum; i++) {
        idx = craneGame_ShadowFaceBuf[order->no];
        out = start[i];
        flag = (idx[0] & 0x8000) ? 0x80 : 0;
        idxNum = 3;
        if (flag != 0) {
            idxNum = 4;
        }
        for (; idxNum > 0; idxNum--) {
            no = *idx++ & 0x7FFF;
            j = 0;
            vtxNo = craneGame_ShadowVtxNo;
            craneGame_ShadowVtxNo[craneGame_ShadowVtxNoNum] = no;
            while (no != *vtxNo++) {
                j++;
            }
            *out++ = flag | j;
            flag = 0;
            if (j >= craneGame_ShadowVtxNoNum) {
                craneGame_ShadowVtxNoNum++;
            }
        }
        triNum++;
        order++;
        if (craneGame_ShadowVtxNoNum > SHADOW_VTX_MAX) {
            *gfx = craneGame_ShadowGfxWrite(*gfx, tris, triNum);
            tris += triNum;
            triNum = 0;
        }
    }
    if (craneGame_ShadowVtxNoNum != 0 && triNum != 0) {
        *gfx = craneGame_ShadowGfxWrite(*gfx, tris, triNum);
    }
    gSPEndDisplayList((*gfx)++);
    HuMemFree(start);
}

/* writes the collected vertices and the faces that use them */
Gfx *craneGame_ShadowGfxWrite(Gfx *gfx, u8 (*tris)[4], s16 triNum) {
    Vtx *vtx = &craneGame_ShadowVtxBuf[craneGame_ShadowVtxOut];
    s16 *idx = craneGame_ShadowVtxNo;
    s16 *src;
    u8 (*tri)[4];
    s32 i;

    for (i = 0; i < craneGame_ShadowVtxNoNum; i++, idx++) {
        src = &craneGame_ShadowVecBuf[*idx].x;
        vtx->v.ob[0] = *src++;
        vtx->v.ob[1] = *src++;
        vtx->v.ob[2] = *src;
        vtx->v.tc[0] = vtx->v.tc[1] = 0;
        vtx->v.cn[0] = vtx->v.cn[1] = vtx->v.cn[2] = 255;
        vtx->v.cn[3] = 160;
        vtx++;
    }
    gSPVertex(gfx++, craneGame_ShadowVtxOut * sizeof(Vtx) | 0x01000000, craneGame_ShadowVtxNoNum, 0);
    craneGame_ShadowVtxOut += craneGame_ShadowVtxNoNum;
    craneGame_ShadowVtxNoNum = 0;
    tri = tris;
    for (i = 0; i < triNum; i++, tri++) {
        if ((*tri)[0] & 0x80) {
            gSP1Quadrangle(gfx++, (*tri)[0] & 0x7F, (*tri)[1], (*tri)[2], (*tri)[3], 0);
        } else {
            gSP1Triangle(gfx++, (*tri)[0] & 0x7F, (*tri)[1], (*tri)[2], 0);
        }
    }
    return gfx;
}

/* draws the round shadow of the crane on a flat floor */
Gfx *craneGame_ShadowFloorDraw(Gfx *gfx, s32 camera) {
    f32 mtx[4][4];
    f32 transMtx[4][4];
    Vtx *vtx;
    Vtx *src;
    f32 rate;
    s32 i;

    if (craneGame_ShadowOnFloor == 0) {
        return gfx;
    }
    HuMtxL2F(mtx, &((HuCamMtxs *)camera)->lookAtMtx);
    HuMtxTransF(transMtx, craneGame_ShadowLightPos.x, craneGame_ShadowFloorY, craneGame_ShadowLightPos.z);
    HuMtxCatF(transMtx, mtx, mtx);
    HuMtxF2L(mtx, &craneGame_ShadowMtx[craneGame_ShadowBuffer]);
    gSPMatrix(gfx++, osVirtualToPhysical(&craneGame_ShadowMtx[craneGame_ShadowBuffer]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    vtx = craneGame_ShadowFloorVtxBuf[craneGame_ShadowBuffer];
    src = craneGame_ShadowFloorVtx;
    gSPVertex(gfx++, osVirtualToPhysical(vtx), 3, 0);
    rate = (craneGame_ShadowLightPos.y - craneGame_ShadowFloorY) / 1200.0;
    if (rate < 0.0) {
        rate = 0.0f;
    } else if (rate > 1.0) {
        rate = 1.0f;
    }
    for (i = 0; i < 3; i++, src++) {
        vtx->v.ob[0] = src->v.ob[0] * ((rate + 1.0) * craneGame_ShadowSize);
        vtx->v.ob[1] = src->v.ob[1];
        vtx->v.ob[2] = src->v.ob[2] * ((rate + 1.0) * craneGame_ShadowSize);
        vtx->v.cn[3] = 176.0 - rate * 176.0f * 0.5;
        vtx->v.tc[0] = src->v.tc[0];
        vtx->v.tc[1] = src->v.tc[1];
        vtx->v.cn[0] = vtx->v.cn[1] = vtx->v.cn[2] = 0;
        vtx++;
    }
    gSP1Triangle(gfx++, 0, 1, 2, 0);
    return gfx;
}
