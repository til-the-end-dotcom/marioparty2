/*
 * Drawing of models: building the display lists, sorting the objects of a frame, render modes,
 * textures and lights. The second half loads and plays motions (Hu3DMotion) and vertex animations
 * (HuVtxAnm).
 *
 * Mario Party 3: src/22EB0.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "engine/debug.h"
#include "game/hmfman.h"
#include "game/hmf.h"
#include "gcc/string.h"

// How a value of a node was set by the motions (posDirty, rotDirty, scaleDirty).
#define NODE_SET 0x80 // written by the motion
#define NODE_BLEND 0x40 // blended with a second motion; bits 0 to 2 say which axes

#define RM_BLEND(m1b,m2a,m2b,flags,mode) ((GBL_c1(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)) | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))
#define RM_OPA(flags,mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)
#define RM_XLU(flags,mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)
#define RM_BLEND_FOG(m1b,m2a,m2b,flags,mode) (G_RM_FOG_SHADE_A | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))
#define RM_FOG_XLU(flags,mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)
#define RM_FOG_OPA(flags,mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)
#define RM_PASS(flags,mode) RM_BLEND(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)
#define RM_FOG_PASS(flags,mode) RM_BLEND_FOG(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)
// The two words of gDPSetCombineLERP in one value.
#define SET_COMBINE(a0, b0, c0, d0, Aa0, Ab0, Ac0, Ad0, a1, b1, c1, d1, Aa1, Ab1, Ac1, Ad1)                  \
    {                                                                                                         \
        cc = (u64)(_SHIFTL(G_SETCOMBINE, 24, 8) |                                                             \
                   GCCc0w0(G_CCMUX_##a0, G_CCMUX_##c0, G_ACMUX_##Aa0, G_ACMUX_##Ac0) |                        \
                   GCCc1w0(G_CCMUX_##a1, G_CCMUX_##c1))                                                       \
             << 32;                                                                                           \
        cc |= GCCc0w1(G_CCMUX_##b0, G_CCMUX_##d0, G_ACMUX_##Ab0, G_ACMUX_##Ad0) |                             \
              GCCc1w1(G_CCMUX_##b1, G_ACMUX_##Aa1, G_ACMUX_##Ac1, G_CCMUX_##d1, G_ACMUX_##Ab1, G_ACMUX_##Ad1); \
    }

// Segment 1 is the vertex buffer.
#define VTX_SEGMENT ((Vtx *)0x01000000)

#define VTXANM_MAX 16
#define SORT_ENTRY_MAX 384

#define TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 \
                               : (n) < 9   ? 3 \
                               : (n) < 17  ? 4 \
                               : (n) < 33  ? 5 \
                               : (n) < 65  ? 6 \
                               : (n) < 129 ? 7 \
                               : (n) < 257 ? 8 \
                                           : 9)

// Add one packed delta to dst. odd is set when src points into the middle of a byte.
#define DELTA_4BIT(dst)                                            \
    if (!odd) {                                                    \
        value = src[0] >> 4;                                       \
    } else {                                                       \
        value = (u8)(src[0] & 0xF);                                \
        src++;                                                     \
    }                                                              \
    odd ^= 1;                                                      \
    dst += (value & 8) ? (value | 0xFFF0) : value

#define DELTA_8BIT(dst)                                            \
    if (!odd) {                                                    \
        value = src[0];                                            \
    } else {                                                       \
        value = ((src[0] & 0xF) << 4) | (src[1] >> 4);             \
    }                                                              \
    src++;                                                         \
    dst += (value & 0x80) ? (value | 0xFF00) : value

#define DELTA_16BIT(dst)                                           \
    if (!odd) {                                                    \
        value = src[0] << 8;                                       \
    } else {                                                       \
        value = (((u8)(src[0] & 0xF) << 4) | (src[1] >> 4)) << 8;  \
    }                                                              \
    total = value;                                                 \
    src++;                                                         \
    if (!odd) {                                                    \
        total |= src[0];                                           \
        value = total;                                             \
    } else {                                                       \
        total |= ((src[0] & 0xF) * 16) | (src[1] >> 4);            \
        value = total;                                             \
    }                                                              \
    src++;                                                         \
    dst += value

#define DELTA_NORMAL(dst)                                           \
    do {                                                           \
        if (!odd) {                                                \
            value = src[0];                                        \
        } else {                                                   \
            value = ((src[0] & 0xF) << 4) | (src[1] >> 4);         \
        }                                                          \
        src++;                                                     \
        dst += value;                                              \
    } while (0)

typedef struct {
    /* 0x00 */ f32 v;
    /* 0x04 */ f32 t0;
    /* 0x08 */ f32 t1;
} HmfTangentKey;

typedef struct HmfVtxAnim {
    /* 0x00 */ void *file;
    /* 0x04 */ u8 *data;
    /* 0x08 */ u8 *keys;
    /* 0x0C */ s16 keyNum;
    /* 0x0E */ s16 keyLength;
} HmfVtxAnim;

typedef struct {
    /* 0x00 */ s16 vtxNum;
    /* 0x02 */ s16 vtxNo[4];
    /* 0x0A */ u8 lit;
    /* 0x0C */ HmfMaterial *mat;
    /* 0x10 */ HmfTexAttr *tex;
} HmfBatchPoly; // size: 0x14

typedef struct Hu3DHiliteWork {
    /* 0x00 */ Hilite hilite;
    /* 0x10 */ char unk10[0x30];
    /* 0x40 */ LookAt lookat;
} Hu3DHiliteWork; // sizeof 0x60

extern u8 Hu3DSortListSizeTbl[];
extern u16 Hu3DMtxBufNum;
extern void *Hu3DMtxBufTbl[];
extern Gfx *Hu3DGfxBufTbl[];
extern u16 Hu3DVtxBufNum;
extern u16 Hu3DGfxBufNum;
extern void *Hu3DVtxBufTbl[];
extern s16 Hu3DSortEntryNum;
extern s32 Hu3DClipRatioTbl[];
extern Gfx Hu3DObjStateDL[];
extern u32 Hu3DObjFlagsLast;
extern u16 Hu3DMotionTimeNum;
extern u16 Hu3DMotionValueNum;
extern s16 Hu3DMotionMemTag;
extern void *Hu3DVtxBuf;
extern s16 Hu3DVtxNum;
extern u16 Hu3DPolyInfoNo;
extern Gfx *Hu3DBuildGfxPos;
extern u8 Hu3DBuildDynamicF;
extern u16 Hu3DAmbColR;
extern u16 Hu3DAmbColG;
extern u16 Hu3DAmbColB;
extern u64 Hu3DCombineCur;
extern u64 Hu3DRenderModeLast;
extern s32 Hu3DTexLast;
extern u16 Hu3DLightColR;
extern u16 Hu3DLightColG;
extern u16 Hu3DLightColB;
extern s32 Hu3DBuildTexLast;
extern s16 Hu3DScaleMtxStackNo;
extern f32 Hu3DScaleMtxStack[][4][4];
extern s16 Hu3DVtxStart;
extern HmfObjData *Hu3DObjAttrCur;
extern HmfVtxAnim *HuVtxAnmTbl;

extern s16 Hu3DFilterModeTbl[];
extern u8 Hu3DFilterModeLast;
extern u8 Hu3DShadeModeCur;
extern u8 Hu3DShadeModeLast;
extern Hu3DHiliteWork Hu3DHiliteBuf[];
extern Hu3DHiliteWork *Hu3DFrameCur;
extern s16 totalMatCnt;
extern s16 D_800FCE00_FDA00;
extern s16 D_80102718_103318;
// Counted for each frame; nothing shows them.
extern s16 Hu3DStatTriNum;
extern s16 Hu3DStatVtxNum;
extern s16 Hu3DStatVtxShareNum; // corners that use a vertex another corner has made
extern s16 totalPolyCnt;
extern s16 Hu3DMotLoopF;
extern Gfx Hu3DHiliteDL[];
extern u8 *Hu3DHiliteTexTbl[];
extern s32 Hu3DTlutModeCur;
extern u8 Hu3DBatchVtxMaxTbl[];
extern s16 Hu3DBatchPolyNum;
extern HmfBatchPoly Hu3DPolyBatch[];

void HuVtxAnmInit(void);
void Hu3DClipRatioApply(void);
void Hu3DObjStateSet(HmfData *hmfAddr, u32 flags, s16 objIdx);
void Hu3DReflectSet(HmfData *, s16);
void Hu3DHiliteSet(HmfData *hmfAddr, s16 index);
void Hu3DObjReplace(HmfData *, s16, HmfData *);
f32 Hu3DCurveLinear(Hu3DMotionInfo *keys, HmfMotionCurve *track, f32 time);
void Hu3DMotionTrackSet(s16, s16, const char *, s16, s16, s16);
void Hu3DFaceGroupAlloc(HmfData *hmf);
void Hu3DTexSegmentAssign(HmfData *hmf);
void Hu3DLightColorApply(Gfx **gfx, s16 n, u32 col);
void Hu3DObjBuild(HmfData *hmf, s16 idx);
void Hu3DFaceGroupCenterCalc(HmfData *hmf);
void HuVtxAnmWorkCreate(HmfData *hmf);
s32 Hu3DBillboardMtxGet(HmfData *hmf, s16 objIdx, f32 mtx[4][4], f32 out[4][4]);
void Hu3DMotionBlendExec(HmfData *, f32, f32);
void Hu3DHierDraw(HmfData *, s16);
void Hu3DNodeDrawCached(HmfData *, s32);
void Hu3DNodeDraw(HmfData *, s32);
s32 Hu3DHierMtxSearch(HmfData *, s16, s16);
void Hu3DHierMtxUpdate(HmfData *, s16);
void Hu3DNodeMtxUpdate(HmfData *, s16);
s32 Hu3DMotionLoad(HmfData *hmfAddr, u8 *data, s16 slot);
s32 Hu3DMotionChunkRead(Hu3DMotionInfo *, HmfData *);
s32 Hu3DMotionColorRead(HmfData *, s16, u8 *);
s32 Hu3DMotionTrackRead(Hu3DMotionInfo *anim, s16 idx, u8 *data);
s32 Hu3DMotionFileRead(Hu3DMotionInfo *motion, void *data);
f32 Hu3DCurveBezier(Hu3DMotionInfo *data, HmfMotionCurve *track, f32 frame);
void HuVtxAnmShapeExec(HmfData *hmf, f32 frame);
void HuVtxAnmInterp(HmfData *, s16, f32);

void Hu3DFilterShadeSet(u32 flags);
void Hu3DTexLoad(HmfTexEntry *tex, u8 cms, u8 cmt);
void Hu3DMaterialSet(HmfData *hmf, s32 *flags);
void Hu3DObjBBoxVtxAdd(HmfData *hmf, s16 idx);
void Hu3DRenderModeSet(HmfMaterial *mat, HmfTexAttr *tex, u32 flags);

// Start the graphics memory: heap, per-frame buffers, sort lists, lights and defaults.
void Hu3DGfxInit(HuAllocFunc malloc, HuFreeFunc free, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum) {
    s16 i;

    Hu3DBufNum = frameNum;
    Hu3DBufNo = 0;
    HuMemInit(malloc, free);
    Hu3DVtxBufNum = vtxBufNum;
    Hu3DMtxBufNum = mtxBufNum;
    Hu3DGfxBufNum = gfxBufNum;
    for (i = 0; i < frameNum; i++) {
        Hu3DVtxBufTbl[i] = HuMemAlloc(vtxBufNum * sizeof(Vtx));
        Hu3DMtxBufTbl[i] = HuMemAlloc(mtxBufNum * sizeof(Mtx));
        Hu3DGfxBufTbl[i] = HuMemAlloc(gfxBufNum * sizeof(Gfx));
    }
    for (i = 0; i < HU3D_UCODE_MAX; i++) {
        Hu3DSortList[i] = HuMemAlloc(Hu3DSortListSizeTbl[i] * sizeof(HmfSortNode));
    }
    Hu3DSortEntryTbl = HuMemAlloc(SORT_ENTRY_MAX * sizeof(HmfSortEntry));
    Hu3DLightWork = 0;
    HmfLightInit();
    HuTexInit();
    HuVtxAnmInit();
    HmfLoadExtAttrF = 1;
    Hu3DFilterMode = 2;
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    Hu3DFogF = 0;
    Hu3DFogColB = 0xFF;
    Hu3DFogColG = 0xFF;
    Hu3DFogColR = 0xFF;
    Hu3DFogMin = 950;
    Hu3DFogMax = 1000;
    Hu3DClipRatioIdx = 1;
}

// Start a new frame: switch to the next set of vertex, matrix and command buffers.
void Hu3DFrameBufferSwap(void) {
    HuMemCleanUp();
    if (Hu3DInitF != 0) {
        Hu3DVtxBuf = Hu3DVtxBufTbl[Hu3DBufNo];
        MTXBuf = Hu3DMtxBufTbl[Hu3DBufNo];
        Hu3DGfxStart = gMainGfxPos = Hu3DGfxBufTbl[Hu3DBufNo];
        Hu3DFrameCur = &Hu3DHiliteBuf[Hu3DBufNo];
        if (++Hu3DBufNo >= Hu3DBufNum) {
            Hu3DBufNo = 0;
        }
        func_80026994_27594();
        Hu3DVtxNum = 0;
        MTXBufNum = 0;
        totalPolyCnt = 0;
        totalMatCnt = 0;
        Hu3DSortCameraNo = 0;
        D_800FCE00_FDA00 = 0;
        D_80102718_103318 = 0;
        Hu3DStatTriNum = 0;
        Hu3DStatVtxNum = 0;
        Hu3DStatVtxShareNum = 0;
        Hu3DCamBufSync();
        Hu3DFrameCnt++;
    }
}

// Empty the draw sort lists.
void Hu3DSortListInit(void) {
    s16 i;

    for (i = 0; i < HU3D_UCODE_MAX; i++) {
        Hu3DSortListNumTbl[i] = 2;
        Hu3DSortList[i][0].next = 1;
        Hu3DSortList[i][1].prev = 0;
        Hu3DSortList[i][1].next = 0;
        Hu3DSortList[i][1].dist = 200000.0f;
    }
    Hu3DSortEntryNum = 0;
}

// Build the display lists and vertex data for every object of a model.
void Hu3DModelBuild(HmfData *hmf) {
    s16 savedVtxNum;
    s16 maxGfx;
    Gfx *savedGfx;
    void *savedVtx;
    HmfObjData *obj;
    Gfx *gfxBuf;
    Gfx *subBuf;
    s32 size;
    s32 flags;
    s16 vtxNum;
    s16 i;
    s16 j;
    s32 gfxSize;
    Vtx *vtx;
    s16 *buf;

    maxGfx = 0;
    if (hmf->objNum == 0 || hmf->srcVtxNum == 0) {
        return;
    }
    savedGfx = gMainGfxPos;
    savedVtx = Hu3DVtxBuf;
    savedVtxNum = Hu3DVtxNum;
    hmf->dispList = HuMemAllocTag(hmf->objNum * 4, Hu3DMallocTag);
    subBuf = HuMemAlloc(200);
    size = hmf->faceVtxNum * 4 + hmf->objNum * 8;
    Hu3DVtxBuf = HuMemAlloc(size * 16);
    if (hmf->shapes != 0 || (Hu3DModelAttrCur & HU3D_ATTR_VTXANM)) {
        if (hmf->vtxMap != NULL) {
            HuMemFree(hmf->vtxMap);
        }
        hmf->vtxMap = HuMemAlloc(hmf->srcVtxNum * 2);
        hmf->unk26 = 0;
    }
    if (Hu3DVtxBuf == NULL) {
        Hu3DVtxBuf = hmf->vtx = (void *)(Hu3DVtxNum << 4);
    }
    gfxSize = hmf->faceVtxNum * 32;
    gfxBuf = HuMemAlloc(gfxSize + 4000);
    if (gfxBuf == NULL) {
        gfxBuf = gMainGfxPos;
    }
    if (hmf->objDl != NULL) {
        for (i = 0; i < hmf->objNum; i++) {
            if ((*hmf->objDl)[i] != NULL) {
                HuMemDelayedFree((*hmf->objDl)[i]);
            }
        }
        HuMemFree(*hmf->objDl);
        HuMemFree(hmf->objDl);
        hmf->objDl = NULL;
    }
    Hu3DFaceGroupAlloc(hmf);
    Hu3DVtxNum = 0;
    Hu3DPolyInfoNo = 0;
    HmfLightReset();
    Hu3DTexSegmentAssign(hmf);
    obj = hmf->objs;
    for (i = 0; i < hmf->objNum; i++, obj++) {
        gMainGfxPos = gfxBuf;
        Hu3DBuildGfxPos = subBuf;
        Hu3DBuildDynamicF = 0;
        vtxNum = Hu3DVtxNum;
        Hu3DAmbColR = Hu3DAmbColG = Hu3DAmbColB = 0;
        Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
        Hu3DTexLast = 0;
        Hu3DLightColorApply(&gMainGfxPos, 1, 0);
        if (Hu3DModelAttrCur & HU3D_ATTR_LIGHT) {
            gSPLight(gMainGfxPos++, Hu3DLightP, Hu3DLightWork->maxNo + 1);
            Hu3DLightColR = Hu3DLightP->l.col[0];
            Hu3DLightColG = Hu3DLightP->l.col[1];
            Hu3DLightColB = Hu3DLightP->l.col[2];
        }
        flags = obj->attr;
        obj->vtxStart = Hu3DVtxNum;
        obj->polyStart = Hu3DPolyInfoNo;
        obj->attr &= ~HMF_OBJATTR_HILITE;
        Hu3DObjBuild(hmf, i);
        flags &= HMF_OBJATTR_HILITE;
        if (flags) {
            obj->attr |= flags;
        }
        obj->vtxNum = Hu3DVtxNum - obj->vtxStart;
        obj->polyNum = Hu3DPolyInfoNo - obj->polyStart;
        gSPEndDisplayList(gMainGfxPos++);
        obj->lastTex = Hu3DTexLast;
        if (Hu3DBuildGfxPos == subBuf) {
            size = (gMainGfxPos - gfxBuf) * sizeof(Gfx);
            hmf->dispList[i] = HuMemAllocTag(size, Hu3DMallocTag);
            bcopy(gfxBuf, hmf->dispList[i], size);
            obj->firstTex = 0;
            obj->dl = NULL;
        } else {
            gSPEndDisplayList(Hu3DBuildGfxPos++);
            obj->firstTex = Hu3DBuildTexLast;
            hmf->dispList[i] = HuMemAllocTag((gMainGfxPos - gfxBuf + Hu3DBuildGfxPos - subBuf) * sizeof(Gfx), Hu3DMallocTag);
            bcopy(gfxBuf, hmf->dispList[i], (gMainGfxPos - gfxBuf) * sizeof(Gfx));
            obj->dl = hmf->dispList[i] + (gMainGfxPos - gfxBuf);
            bcopy(subBuf, obj->dl, (Hu3DBuildGfxPos - subBuf) * sizeof(Gfx));
        }
        if (maxGfx < gMainGfxPos - gfxBuf) {
            maxGfx = gMainGfxPos - gfxBuf;
        }
        if (obj->attr & HMF_OBJATTR_HILITE) {
            if (hmf->objDl == NULL) {
                hmf->objDl = HuMemAllocTag(4, Hu3DMallocTag);
                *hmf->objDl = HuMemAllocTag(hmf->objNum * 4, Hu3DMallocTag);
                for (j = 0; j < hmf->objNum; j++) {
                    (*hmf->objDl)[j] = NULL;
                }
            }
            gMainGfxPos = gfxBuf;
            Hu3DVtxNum = vtxNum;
            Hu3DLightColR = Hu3DLightColG = Hu3DLightColB = Hu3DAmbColR = Hu3DAmbColG = Hu3DAmbColB = 0;
            Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
            Hu3DTexLast = 0;
            Hu3DObjBuild(hmf, i);
            gSPEndDisplayList(gMainGfxPos++);
            (*hmf->objDl)[i] = HuMemAllocTag((gMainGfxPos - gfxBuf) * sizeof(Gfx), Hu3DMallocTag);
            bcopy(gfxBuf, (*hmf->objDl)[i], (gMainGfxPos - gfxBuf) * sizeof(Gfx));
        }
    }
    hmf->vtxNum = Hu3DVtxNum;
    hmf->polyNum = Hu3DPolyInfoNo;
    vtx = HuMemAllocTag(Hu3DVtxNum * sizeof(Vtx), Hu3DMallocTag);
    bcopy(Hu3DVtxBuf, vtx, Hu3DVtxNum * sizeof(Vtx));
    hmf->vtx = vtx;
    Hu3DFaceGroupCenterCalc(hmf);
    for (i = 0; i < ARRAY_COUNT(hmf->vtxBuf); i++) {
        hmf->vtxBuf[i] = vtx;
    }
    if (hmf->vtxMap != NULL) {
        buf = HuMemAllocTag(hmf->srcVtxNum * 2, Hu3DMallocTag);
        bcopy(hmf->vtxMap, buf, hmf->srcVtxNum * 2);
        HuMemFree(hmf->vtxMap);
        hmf->vtxMap = buf;
    }
    if (hmf->shapes != 0 || (Hu3DModelAttrCur & HU3D_ATTR_VTXANM)) {
        HuVtxAnmWorkCreate(hmf);
    }
    if (hmf->faceVtxNum * 4 + hmf->objNum * 8 < Hu3DVtxNum) {
        osSyncPrintf("Vertex Over!\n");
    }
    HuMemFree(Hu3DVtxBuf);
    HuMemFree(gfxBuf);
    HuMemFree(subBuf);
    Hu3DVtxNum = savedVtxNum;
    Hu3DVtxBuf = savedVtx;
    gMainGfxPos = savedGfx;
}

// Allocate the face group table if any object needs it.
void Hu3DFaceGroupAlloc(HmfData *hmf) {
    s16 flag;
    s16 i;
    u16 total;

    flag = 0;
    i = 0;
    total = 0;

    for (; i < hmf->objNum; i++) {
        if (hmf->objs[i].attr & HMF_OBJATTR_SPLIT) {
            flag = 1;
        }
        total += (u16)hmf->objs[i].faceNum;
    }
    if (flag && hmf->explodeGroups == NULL) {
        hmf->explodeGroups = HuMemAllocTag(total * sizeof(HmfExplodeGroup), Hu3DMallocTag);
    }
}

// Compute the center of each face group.
void Hu3DFaceGroupCenterCalc(HmfData *hmf) {
    HmfExplodeGroup *group;
    s16 *idx;
    Vtx *v;
    s16 i;
    s16 j;
    u16 n;
    f32 x;
    f32 y;
    f32 z;

    if (hmf->explodeGroups != NULL) {
        group = hmf->explodeGroups;
        for (i = 0; i < (s16)hmf->polyNum; i++, group++) {
            idx = group->vtxNo;
            n = group->vtxNum;
            x = y = z = 0.0f;
            for (j = 0; j < n; j++, idx++) {
                v = &((Vtx *)hmf->vtx)[*idx];
                x += v->v.ob[0];
                y += v->v.ob[1];
                z += v->v.ob[2];
            }
            group->x = x / n;
            group->y = y / n;
            group->z = z / n;
        }
    }
}

// Give each animated texture its segment slots. Entries with the same texture share them.
void Hu3DTexSegmentAssign(HmfData *hmf) {
    s16 textureIndex;
    s16 i, j;

    textureIndex = 4; // slots 0 to 3 are not used here; nothing seen that says why

    for (i = 0; i < hmf->texAttrNum; i++) {
        // Skip textures without an animation.
        if (hmf->texAttrs[i].animNo == 0xFF) {
            continue;
        }

        // Look for an earlier entry with the same texture.
        for (j = 0; j < i; j++) {
            if (hmf->texAttrs[i].tex == hmf->texAttrs[j].tex) {
                break;
            }
        }

        // Take its slots, or new ones.
        if (j != i) {
            hmf->texAttrs[i].imgSeg = hmf->texAttrs[j].imgSeg;
            hmf->texAttrs[i].palSeg = hmf->texAttrs[j].palSeg;
        } else {
            hmf->texAttrs[i].imgSeg = textureIndex++;
            if (hmf->texAttrs[i].tex->palette != NULL) {
                hmf->texAttrs[i].palSeg = textureIndex++;
            }

            if (textureIndex > 16) {
                osSyncPrintf("Texture Anime Over\n");
                return;
            }
        }
    }
}

// Free a model's vertices and display lists and build them again. Returns 1 if it had private vertex buffers.
s32 Hu3DModelRebuild(HmfData *hmf) {
    s32 hadPrivate;
    s16 i;

    hadPrivate = 0;
    if (hmf->vtx != NULL) {
        for (i = 0; i < ARRAY_COUNT(hmf->vtxBuf); i++) {
            if (hmf->vtx != hmf->vtxBuf[i]) {
                if (hmf->drawnF != 0) {
                    HuMemDelayedFree(hmf->vtxBuf[i]);
                } else {
                    HuMemFree(hmf->vtxBuf[i]);
                }
                hmf->vtxBuf[i] = hmf->vtx;
                hadPrivate = 1;
            }
        }

        if (hmf->drawnF != 0) {
            HuMemDelayedFree(hmf->vtx);
        } else {
            HuMemFree(hmf->vtx);
        }
    }
    if (hmf->dispList != NULL) {
        for (i = 0; i < hmf->objNum; i++) {
            if (hmf->drawnF != 0) {
                HuMemDelayedFree(hmf->dispList[i]);
            } else {
                HuMemFree(hmf->dispList[i]);
            }
        }

        if (hmf->drawnF != 0) {
            HuMemDelayedFree(hmf->dispList);
        } else {
            HuMemFree(hmf->dispList);
        }
    }
    Hu3DModelMemTag = hmf->memTag;
    Hu3DMallocTag = hmf->memTag + 1;
    Hu3DModelBuild(hmf);
    return hadPrivate;
}

// Compute the matrices of one model and queue its objects for drawing.
void Hu3DModelDraw(HmfData *hmf, f32 (*viewMtx)[4], f32 (*scaleMtx)[4]) {
    f32 mtx[4][4];

    if (hmf->srcVtxNum == 0) {
        return;
    }
    Hu3DMtxCopy(Hu3DMtxStack[0], viewMtx);
    Hu3DMtxStackNo = 1;
    guMtxIdentF(Hu3DMtxStack[1]);
    Hu3DScaleMtxStackNo = 0;
    Hu3DMtxCopy(Hu3DScaleMtxStack[0], scaleMtx);
    if (hmf->layer & 4) {
        if (hmf->objs->attr & HMF_OBJATTR_BILLBOARD) {
            Hu3DBillboardMtxGet(hmf, 0, viewMtx, mtx);
            Hu3DMtxCat(scaleMtx, mtx, viewMtx);
        }
        HuMtxF2L(viewMtx, MTXBuf + MTXBufNum);
        Hu3DObjQueue(hmf, 0, MTXBuf + MTXBufNum++, viewMtx);
        return;
    }
    if (hmf->nodes == (HmfNodeData *)-1) {
        if (hmf->motion != NULL) {
            Hu3DMotionExec(hmf, hmf->motionTime, hmf->motion, 1);
            if (hmf->nextMotion != NULL) {
                Hu3DMotionBlendExec(hmf, hmf->nextMotionTime, hmf->blendRate);
            }
            if (hmf->layerMotion != NULL) {
                Hu3DMotionExec(hmf, hmf->layerMotionTime, hmf->layerMotion, 0);
            }
        }
        if (hmf->hierNum == 0) {
            return;
        }
        Hu3DHierDraw(hmf, 0);
    } else {
        if (hmf->nodeNum == 0) {
            return;
        }
        if (Hu3DCameraNo != 0 && (u8)hmf->linkNum == 1 && (u8)hmf->drawNum != 0) {
            Hu3DNodeDrawCached(hmf, 0);
        } else {
            if (hmf->motion != NULL) {
                Hu3DMotionExec(hmf, hmf->motionTime, hmf->motion, 1);
                if (hmf->nextMotion != NULL) {
                    Hu3DMotionBlendExec(hmf, hmf->nextMotionTime, hmf->blendRate);
                }
                if (hmf->layerMotion != NULL) {
                    Hu3DMotionExec(hmf, hmf->layerMotionTime, hmf->layerMotion, 0);
                }
            }
            Hu3DNodeDraw(hmf, 0);
        }
    }
    if (Hu3DMtxBufNum <= MTXBufNum) {
        osSyncPrintf("Mtx Over\n");
    }
}

// Copy a 4x4 matrix.
void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = src[0][3];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = src[1][3];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = src[2][3];
    dst[3][0] = src[3][0];
    dst[3][1] = src[3][1];
    dst[3][2] = src[3][2];
    dst[3][3] = src[3][3];
}

// Walk a sibling/child hierarchy, computing matrices and queuing objects.
void Hu3DHierDraw(HmfData *hmf, s16 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    HmfHierNode *joint = &hmf->hier[idx];
    s16 objNo = joint->objNo;
    s8 scaled = 0;
    s8 pushed = 0;

    if (hmf->motion == NULL) {
        Hu3DMtxCat(joint->mtx, Hu3DMtxStack[0], mtx);
    } else {
        HuMtxIdentF(mtx);
        if (joint->pos.x != 0.0f || joint->pos.y != 0.0f || joint->pos.z != 0.0f) {
            Hu3DMtxTransApply(mtx, joint->pos.x, joint->pos.y, joint->pos.z);
            pushed = 1;
        }
        if (joint->rot.x != 0.0f || joint->rot.y != 0.0f || joint->rot.z != 0.0f) {
            hmf->rotApply(mtx, joint->rot.x, joint->rot.y, joint->rot.z);
            pushed = 1;
        }
        if (joint->baseScale.x != 1.0f || joint->baseScale.y != 1.0f || joint->baseScale.z != 1.0f) {
            Hu3DMtxScaleApply(mtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
            HuMtxIdentF(tmp);
            Hu3DMtxScaleApply(tmp, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed) {
            Hu3DMtxStackNo++;
            Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        Hu3DMtxCat(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }
    if (objNo >= 0) {
        if (joint->hmf->objs[objNo].attr & HMF_OBJATTR_BILLBOARD) {
            Hu3DBillboardMtxGet(joint->hmf, objNo, mtx, tmp);
            Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
        }
        HuMtxF2L(mtx, MTXBuf + MTXBufNum);
        Hu3DObjQueue(joint->hmf, objNo, MTXBuf + MTXBufNum, mtx);
        MTXBufNum++;
    }
    if (joint->child != 0) {
        Hu3DHierDraw(hmf, idx + joint->child);
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
    if (objNo >= 0 && joint->hmf == hmf && hmf->objs[objNo].linkHmf != NULL) {
        Hu3DHierDraw(hmf->objs[objNo].linkHmf, 0);
    }
    if (joint->next != 0) {
        Hu3DHierDraw(hmf, idx + joint->next);
    }
}

// Walk a node tree, computing matrices and queuing objects.
void Hu3DNodeDraw(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    HmfNodeData *node;
    s16 *children;
    s16 scaled;
    s16 pushed;
    s16 i;
    s16 child;
    s16 mtxIdx;
    s16 count;

    node = &hmf->nodes[idx & 0x7FFF];
    scaled = 0;
    pushed = 0;
    if (hmf->motion == NULL) {
        Hu3DMtxCat(node->mtx, Hu3DMtxStack[0], mtx);
        if (node->baseScale.x != 1.0f || node->baseScale.y != 1.0f || node->baseScale.z != 1.0f) {
            HuMtxScaleF(tmp, node->baseScale.x, node->baseScale.y, node->baseScale.z);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            scaled = 1;
        }
    } else {
        if (node->pos.x != 0.0f || node->pos.y != 0.0f || node->pos.z != 0.0f) {
            HuMtxTransF(mtx, node->pos.x, node->pos.y, node->pos.z);
            pushed = 1;
        }
        if (node->rot.x != 0.0f || node->rot.y != 0.0f || node->rot.z != 0.0f) {
            if (!pushed) {
                hmf->rotMake(mtx, node->rot.x, node->rot.y, node->rot.z);
            } else {
                hmf->rotApply(mtx, node->rot.x, node->rot.y, node->rot.z);
            }
            pushed = 1;
        }
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
            if (pushed) {
                Hu3DMtxScaleApply(mtx, node->scale.x, node->scale.y, node->scale.z);
            } else {
                HuMtxScaleF(mtx, node->scale.x, node->scale.y, node->scale.z);
            }
            HuMtxScaleF(tmp, node->scale.x, node->scale.y, node->scale.z);
            Hu3DScaleMtxStackNo++;
            Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed) {
            Hu3DMtxStackNo++;
            Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        if (Hu3DCamNum != 1 && hmf->linkNum == 1) {
            Hu3DMtxCopy(node->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);
        }
        Hu3DMtxCat(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }
    HuMtxF2L(mtx, MTXBuf + MTXBufNum);
    mtxIdx = MTXBufNum++;
    children = node->children;
    for (i = 0, count = node->childNum; i < count; i++) {
        child = *children++;
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeDraw(hmf, child & 0x7FFF);
            }
        } else {
            if (node->hmf->objs[child].attr & HMF_OBJATTR_BILLBOARD) {
                Hu3DBillboardMtxGet(node->hmf, child, mtx, tmp);
                Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
                HuMtxF2L(mtx, MTXBuf + MTXBufNum);
                mtxIdx = MTXBufNum++;
            }
            Hu3DObjQueue(node->hmf, child, MTXBuf + mtxIdx, mtx);
            if (hmf->objs[child].linkHmf != NULL && hmf == node->hmf) {
                Hu3DNodeDraw(hmf->objs[child].linkHmf, 0);
            }
        }
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

// As Hu3DNodeDraw, reusing the node matrices already computed this frame.
void Hu3DNodeDrawCached(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    HmfNodeData *node;
    s16 *children;
    s8 scaled;
    s16 i;
    s16 child;
    s16 mtxIdx;
    s16 count;

    node = &hmf->nodes[idx & 0x7FFF];
    scaled = 0;
    Hu3DMtxCat(node->mtx, Hu3DMtxStack[0], mtx);
    if (node->baseScale.x != 1.0f || node->baseScale.y != 1.0f || node->baseScale.z != 1.0f) {
        HuMtxScaleF(tmp, node->baseScale.x, node->baseScale.y, node->baseScale.z);
        Hu3DScaleMtxStackNo++;
        Hu3DMtxCat(tmp, Hu3DScaleMtxStack[Hu3DScaleMtxStackNo - 1], Hu3DScaleMtxStack[Hu3DScaleMtxStackNo]);
        scaled = 1;
    }
    HuMtxF2L(mtx, MTXBuf + MTXBufNum);
    mtxIdx = MTXBufNum++;
    children = node->children;
    count = node->childNum;
    for (i = 0; i < count; i++) {
        child = *children++;
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeDrawCached(hmf, child & 0x7FFF);
            }
        } else {
            if (node->hmf->objs[child].attr & HMF_OBJATTR_BILLBOARD) {
                Hu3DBillboardMtxGet(node->hmf, child, mtx, tmp);
                Hu3DMtxCat(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], tmp, mtx);
                HuMtxF2L(mtx, MTXBuf + MTXBufNum);
                mtxIdx = MTXBufNum++;
            }
            Hu3DObjQueue(node->hmf, child, MTXBuf + mtxIdx, mtx);
            if (hmf->objs[child].linkHmf != NULL && hmf == node->hmf) {
                Hu3DNodeDrawCached(hmf->objs[child].linkHmf, 0);
            }
        }
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

// Draw one queued object: render state, then its display list. Highlight objects are drawn twice: first plain, then with the highlight on top.
void Hu3DObjDraw(HmfData *hmf, s16 idx, HmfSortEntry *entry) {
    HmfObjData *obj;
    HmfMaterial *mat;
    s32 flags = hmf->objs[idx].attr;

    if (flags & HMF_OBJATTR_HILITE) {
        if (Hu3DModelAttrCur == 0) {
            hmf->objs[idx].attr = flags & ~HMF_OBJATTR_HILITE;
            gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(Hu3DVtxBuf));
            Hu3DObjDraw(hmf, idx, entry);
            hmf->objs[idx].attr = flags;
        } else {
            obj = &hmf->objs[idx];
            Hu3DObjStateSet(hmf, obj->attr & ~HMF_OBJATTR_HILITE, idx);
            gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(hmf->vtxBuf[Hu3DBufNo]));
            if (obj->firstTex) {
                if ((Hu3DTexLast != obj->firstTex && obj->firstTex != -1) || hmf->gridData != 0) {
                    gSPDisplayList(gMainGfxPos++, obj->dl);
                }
                Hu3DTexLast = obj->lastTex;
            } else {
                Hu3DTexLast = 0;
            }
            gSPDisplayList(gMainGfxPos++, hmf->dispList[idx]);
            Hu3DObjStateSet(hmf, obj->attr, idx);
            gSPMatrix(gMainGfxPos++, osVirtualToPhysical(entry->mtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(gMainGfxPos++, (*hmf->objDl)[idx]);
            return;
        }
    }
    obj = &hmf->objs[idx];
    Hu3DObjStateSet(hmf, obj->attr, idx);
    if (obj->attr & HMF_OBJATTR_TEXANM) {
        HmfAnimSetSegments(hmf);
    }
    if (obj->tpLvl != -1 || (hmf->colorMotion != NULL && (hmf->materials[obj->matNo].attr & 4))) {
        mat = &hmf->materials[obj->matNo];
        gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambR, mat->ambG, mat->ambB, obj->tpLvl);
    }
    if (Hu3DModelAttrCur & HU3D_ATTR_COLOR) {
        gDPSetEnvColor(gMainGfxPos++, hmf->primEnvCol[4], hmf->primEnvCol[5], hmf->primEnvCol[6], hmf->primEnvCol[7]);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, hmf->primEnvCol[0], hmf->primEnvCol[1], hmf->primEnvCol[2], hmf->primEnvCol[3]);
    }
    if (Hu3DModelAttrCur & HU3D_ATTR_STATIC) {
        if (hmf->dispList[idx] == NULL) {
            return;
        }
        if (obj->firstTex) {
            if ((Hu3DTexLast != obj->firstTex && obj->firstTex != -1) || hmf->gridData != 0) {
                gSPDisplayList(gMainGfxPos++, obj->dl);
            }
            Hu3DTexLast = obj->lastTex;
        } else {
            Hu3DTexLast = 0;
        }
        gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(hmf->vtxBuf[Hu3DBufNo]));
        gSPDisplayList(gMainGfxPos++, hmf->dispList[idx]);
    } else {
        gSPSegment(gMainGfxPos++, 1, osVirtualToPhysical(Hu3DVtxBuf));
        Hu3DObjBuild(hmf, idx);
    }
    if (gMainGfxPos >= Hu3DGfxStart + Hu3DGfxBufNum * 8) {
        osSyncPrintf("GfxMax Over\n");
    }
}

// Queue an object using a fixed point matrix only.
void Hu3DObjQueueMtx(HmfData *hmfAddr, s16 objIdx, Mtx *mtx) {
    f32 mtxCopy[4][4];

    HuMtxL2F(mtxCopy, mtx);
    Hu3DObjQueue(hmfAddr, objIdx, mtx, mtxCopy);
}

// Add an object to the draw list of its microcode. Flagged objects are sorted by distance.
void Hu3DObjQueue(HmfData *hmf, s16 objIdx, Mtx *mtx, f32 mf[4][4]) {
    HmfSortNode *nodes;
    HmfSortNode *node;
    HmfSortEntry *entry;
    s16 kind;
    s16 count;
    s16 i;
    s32 flags;
    f32 dist;
    f32 x, y, z;

    kind = hmf->sortNo;
    count = Hu3DSortListNumTbl[kind];
    if (count >= Hu3DSortListSizeTbl[kind]) {
        osSyncPrintf("Model Object Entry Over!! UCODE%d\n", kind);
        return;
    }
    nodes = Hu3DSortList[kind];
    if (hmf->objs[objIdx].attr & (HMF_OBJATTR_DECAL | HMF_OBJATTR_SORT_NEAR | HMF_OBJATTR_VTXCOLOR | HMF_OBJATTR_XLU)) {
        x = mf[3][0];
        y = mf[3][1];
        z = mf[3][2];
        dist = x * x + y * y + z * z;
        if (dist != 0.0f) {
            dist = kmc_sqrtf(dist);
        } else {
            dist = 0.0f;
        }
        flags = hmf->objs[objIdx].attr;
        if (flags & (HMF_OBJATTR_DECAL | HMF_OBJATTR_XLU)) {
            dist = 100000.0f - dist;
        } else if (!(flags & HMF_OBJATTR_SORT_NEAR)) {
            dist = -dist;
        }
        for (i = nodes[0].next; nodes[i].next != 0; i = nodes[i].next) {
            if (dist < nodes[i].dist) {
                break;
            }
        }
    } else {
        i = nodes[0].next;
        dist = 0.0f;
    }
    hmf->objs[objIdx].sortNo = count;
    i = nodes[i].prev;
    node = &nodes[count];
    node->prev = i;
    node->next = nodes[i].next;
    nodes[i].next = count;
    nodes[node->next].prev = count;
    Hu3DSortListNumTbl[kind]++;
    node->dist = dist;
    entry = &Hu3DSortEntryTbl[Hu3DSortEntryNum];
    node->idx = Hu3DSortEntryNum++;
    entry->mtx = mtx;
    entry->hmf = hmf;
    entry->objNo = objIdx;
    entry->modelAttr = Hu3DModelAttrCur;
    entry->objAttr = hmf->objs[objIdx].attr;
    entry->light = hmf->light;
}

// Draw the sorted lists for one camera. Returns where the last graphics task starts.
Gfx *Hu3DSortListDraw(s16 camera, Gfx *setup, Gfx *init) {
    s16 drawn;
    u8 r;
    u8 g;
    u8 b;
    Gfx *start;
    s32 flush;
    HmfSortNode *node;
    HmfSortEntry *entry;
    HmfData *hmf;
    s16 i;
    s16 j;
    s16 k;
    s16 prev;
    s16 proc;

    proc = HuProfGfxSampleStart(0, 0, 0xE6);
    start = gMainGfxPos;
    if (init != NULL) {
        gSPDisplayList(gMainGfxPos++, init);
    }
    flush = Hu3DSortCameraNo != 0;
    HmfLightExec(camera);
    r = Hu3DLightP->l.col[0];
    g = Hu3DLightP->l.col[1];
    b = Hu3DLightP->l.col[2];
    for (i = 0, drawn = 0; i < HU3D_UCODE_MAX; i++) {
        if (Hu3DSortListNumTbl[i] == 2) {
            continue;
        }
        if (flush) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(start, Hu3DSortCameraNo, 0, NULL, 0);
            start = gMainGfxPos;
        }
        Hu3DCamScissorApply(camera, &gMainGfxPos);
        drawn++;
        flush = 1;
        Hu3DSortCameraNo = i;
        gSPDisplayList(gMainGfxPos++, setup);
        Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
        Hu3DObjFlagsLast = -1;
        Hu3DTexLast = 0;
        gSPNumLights(gMainGfxPos++, Hu3DLightWork->maxNo);
        for (k = 1; k < Hu3DLightWork->maxNo + 1; k++) {
            gSPLight(gMainGfxPos++, &Hu3DLightP[k], k);
        }
        gSPLight(gMainGfxPos++, &Hu3DLightP[0], Hu3DLightWork->maxNo + 1);
        Hu3DFilterModeLast = Hu3DShadeModeLast = Hu3DObjDitherModeLast = 0xFF;
        Hu3DClipRatioApply();
        prev = -1;
        node = &Hu3DSortList[i][Hu3DSortList[i]->next];
        for (j = 2; j < Hu3DSortListNumTbl[i]; j++) {
            entry = &Hu3DSortEntryTbl[node->idx];
            hmf = entry->hmf;
            Hu3DLightColR = r;
            Hu3DLightColG = g;
            Hu3DLightColB = b;
            Hu3DAmbColR = Hu3DAmbColG = Hu3DAmbColB = 0;
            Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork->maxNo + 1, (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
            Hu3DLightColorApply(&gMainGfxPos, 1, 0);
            if (entry->light) {
                gSPLight(gMainGfxPos++, &((HmfLightData *)hmf->light)->light[Hu3DBufNo], 2);
            }
            if (prev != entry->objAttr) {
                prev = entry->objAttr;
                Hu3DFilterShadeSet((u16)prev);
            }
            gSPMatrix(gMainGfxPos++, osVirtualToPhysical(entry->mtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            Hu3DModelAttrCur = entry->modelAttr;
            Hu3DObjDraw(hmf, entry->objNo, entry);
            if (entry->light) {
                gSPLight(gMainGfxPos++, &Hu3DLightP[2], 2);
            }
            node = &Hu3DSortList[i][node->next];
            if (node->next == 0) {
                break;
            }
        }
    }
    if (drawn == 0) {
        gSPDisplayList(gMainGfxPos++, setup);
        gSPNumLights(gMainGfxPos++, Hu3DLightWork->maxNo);
        for (k = 1; k < Hu3DLightWork->maxNo + 1; k++) {
            gSPLight(gMainGfxPos++, &Hu3DLightP[k], k);
        }
        gSPLight(gMainGfxPos++, &Hu3DLightP[0], Hu3DLightWork->maxNo + 1);
    }
    HuProfGfxSampleEnd(proc);
    return start;
}

// Write the display list and vertices of one object from its faces.
void Hu3DObjBuild(HmfData *hmf, s16 idx) {
    s16 i;
    s16 count;
    u16 maxVtx;
    HmfMaterial *prevMat;
    HmfTexAttr *prevTex;
    HmfObjFace *face;
    HmfMaterial *mat;
    HmfTexAttr *tex;
    s32 flags;
    s16 hasInfo;
    s16 lit;
    s16 prevLit;
    HmfBatchPoly *poly;
    s16 n;
    s16 j;
    s16 *pos;
    s8 *normal;
    s16 tw;
    s16 th;
    s16 s;
    s16 t;
    Vtx *v;
    s16 vi;

    Hu3DObjAttrCur = &hmf->objs[idx];
    count = Hu3DObjAttrCur->faceNum;
    Hu3DBatchPolyNum = 0;
    Hu3DTlutModeCur = -1;
    Hu3DVtxStart = Hu3DVtxNum;
    face = Hu3DObjAttrCur->faces;
    prevMat = &hmf->materials[face->matNo];
    flags = Hu3DObjAttrCur->attr &= ~HMF_OBJATTR_TEXANM;
    hasInfo = (flags & (HMF_OBJATTR_HILITE | HMF_OBJATTR_SPLIT)) == HMF_OBJATTR_SPLIT;
    if ((Hu3DModelAttrCur & (HU3D_ATTR_CULL_BOX | HU3D_ATTR_STATIC)) == (HU3D_ATTR_CULL_BOX | HU3D_ATTR_STATIC)) {
        Hu3DObjBBoxVtxAdd(hmf, idx);
    }
    // Bit 7 of the number of corners marks a face with vertex colors in place of lighting.
    prevLit = lit = face->vtxNum & 0x80;
    if (lit) {
        gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
    } else {
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }
    if (face->texNo >= 0) {
        prevTex = &hmf->texAttrs[face->texNo];
    } else {
        prevTex = (HmfTexAttr *)-1;
    }
    maxVtx = Hu3DBatchVtxMaxTbl[(Hu3DModelAttrCur & HU3D_ATTR_UCODE_MASK) >> 10];
    for (i = 0; i < count; i++) {
        face = &hmf->objs[idx].faces[i];
        if (face->vtxNum < 3) {
            continue;
        }
        mat = &hmf->materials[face->matNo];
        if (face->texNo >= 0) {
            tex = &hmf->texAttrs[face->texNo];
        } else {
            tex = (HmfTexAttr *)-1;
        }
        lit = face->vtxNum & 0x80;
        // Draw what is collected when the vertex cache is full or the material changes.
        if (Hu3DVtxNum - Hu3DVtxStart > maxVtx || prevMat != mat || prevTex != tex || Hu3DBatchPolyNum >= 0x30 ||
            lit != prevLit) {
            prevMat = mat;
            prevTex = tex;
            Hu3DMaterialSet(hmf, &Hu3DObjAttrCur->attr);
            if (lit != prevLit) {
                if (lit) {
                    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
                } else {
                    gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
                }
                prevLit = lit;
            }
            Hu3DBatchPolyNum = 0;
        }
        poly = &Hu3DPolyBatch[Hu3DBatchPolyNum];
        n = poly->vtxNum = (u8)(face->vtxNum & 0x7F);
        if (n == 2) {
            continue;
        }
        poly->mat = mat;
        poly->tex = tex;
        if (tex != (HmfTexAttr *)-1) {
            // Texture coordinates have 5 fraction bits.
            tw = tex->tex->width << 5;
            th = tex->tex->height << 5;
        } else {
            tw = th = 0;
        }
        if (hasInfo) {
            hmf->explodeGroups[(s16)Hu3DPolyInfoNo].vtxNum = n;
        }
        for (j = 0; j < n; j++) {
            pos = (s16 *)hmf->srcVtx + face->vtxNo[j] * 3;
            if (lit) {
                normal = (s8 *)&hmf->materials[face->vtxMatNo[j]].ambR;
            } else {
                normal = (s8 *)hmf->srcNrm + face->vtxNo[j] * 3;
            }
            s = face->texS[j] * tw;
            t = face->texT[j] * th;
            vi = Hu3DVtxNum;
            v = &((Vtx *)Hu3DVtxBuf)[vi - 1];
            if (flags & HMF_OBJATTR_SPLIT) {
                if (hasInfo) {
                    hmf->explodeGroups[(s16)Hu3DPolyInfoNo].vtxNo[j] = vi;
                }
                vi = Hu3DVtxStart;
            } else {
                // Share the vertex with an earlier corner of this batch if all of it is the same.
                for (vi = Hu3DVtxNum - 1; vi >= Hu3DVtxStart; vi--, v--) {
                    if (v->n.ob[0] == pos[0] && v->n.ob[1] == pos[1] && v->n.ob[2] == pos[2] && v->n.n[0] == normal[0] &&
                        v->n.n[1] == normal[1] && v->n.n[2] == normal[2] && v->n.tc[0] == s && v->n.tc[1] == t) {
                        break;
                    }
                }
            }
            // Not found, or the first one, which is never shared.
            if (vi <= Hu3DVtxStart) {
                v = (Vtx *)Hu3DVtxBuf + Hu3DVtxNum;
                v->n.ob[0] = pos[0];
                v->n.ob[1] = pos[1];
                v->n.ob[2] = pos[2];
                v->n.n[0] = normal[0];
                v->n.n[1] = normal[1];
                v->n.n[2] = normal[2];
                v->n.tc[0] = s;
                v->n.tc[1] = t;
                v->n.a = 0xFF;
                poly->vtxNo[j] = Hu3DVtxNum - Hu3DVtxStart;
                poly->lit = lit;
                if (hmf->vtxMap != NULL) {
                    hmf->vtxMap[face->vtxNo[j]] = Hu3DVtxNum;
                }
                Hu3DVtxNum++;
                Hu3DStatVtxNum++;
            } else {
                Hu3DStatVtxShareNum++;
                poly->vtxNo[j] = vi - Hu3DVtxStart;
                if (hmf->vtxMap != NULL) {
                    hmf->vtxMap[face->vtxNo[j]] = vi;
                }
            }
        }
        if (hasInfo) {
            Hu3DPolyInfoNo++;
        }
        Hu3DBatchPolyNum++;
    }
    if (Hu3DVtxNum != Hu3DVtxStart) {
        if (lit != prevLit) {
            if (lit) {
                gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
            } else {
                gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
            }
        }
        Hu3DMaterialSet(hmf, &Hu3DObjAttrCur->attr);
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }
}

// Set up material and texture for the next batch of faces.
void Hu3DMaterialSet(HmfData *hmf, s32 *flags) {
    HmfMaterial *mat;
    HmfTexAttr *tex;
    HmfTexEntry *tex2;
    Gfx **gfx;
    void *img;
    void *pal;
    u16 r;
    u16 g;
    u16 b;
    s16 i;
    HmfBatchPoly *p;

    if (Hu3DBatchPolyNum == 0) {
        return;
    }
    mat = Hu3DPolyBatch[0].mat;
    tex = Hu3DPolyBatch[0].tex;
    if (!(*flags & HMF_OBJATTR_HILITE)) {
        Hu3DRenderModeSet(mat, tex, *flags);
        r = g = b = 0;
        if (tex == (HmfTexAttr *)-1) {
            if (Hu3DModelAttrCur & HU3D_ATTR_LIGHT) {
                r = mat->lightR * Hu3DMatColScale;
                if (r > 255) {
                    r = 255;
                }
                g = mat->lightG * Hu3DMatColScale;
                if (g > 255) {
                    g = 255;
                }
                b = mat->lightB * Hu3DMatColScale;
                if (b > 255) {
                    b = 255;
                }
                if (Hu3DLightColR != r || Hu3DLightColG != g || Hu3DLightColB != b) {
                    Hu3DLightColR = r;
                    Hu3DLightColG = g;
                    Hu3DLightColB = b;
                    Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork->maxNo + 1,
                                       (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
                }
            }
            r = mat->ambR * Hu3DAmbColScale;
            if (r > 255) {
                r = 255;
            }
            g = mat->ambG * Hu3DAmbColScale;
            if (g > 255) {
                g = 255;
            }
            b = mat->ambB * Hu3DAmbColScale;
            if (b > 255) {
                b = 255;
            }
            if (Hu3DAmbColR != r || Hu3DAmbColG != g || Hu3DAmbColB != b) {
                Hu3DAmbColR = r;
                Hu3DAmbColG = g;
                Hu3DAmbColB = b;
                Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
            }
        } else {
            switch ((s8)tex->type) {
                case HMF_TEX_MODULATE:
                case HMF_TEX_BLEND:
                    r = mat->lightR * Hu3DMatColScale;
                    if (r > 255) {
                        r = 255;
                    }
                    g = mat->lightG * Hu3DMatColScale;
                    if (g > 255) {
                        g = 255;
                    }
                    b = mat->lightB * Hu3DMatColScale;
                    if (b > 255) {
                        b = 255;
                    }
                    break;
                case HMF_TEX_DECAL:
                    r = Hu3DMatColScale * 255.0f;
                    if (r > 255) {
                        r = 255;
                    }
                    g = b = r;
                    break;
            }
            if ((Hu3DModelAttrCur & HU3D_ATTR_LIGHT) && (Hu3DLightColR != r || Hu3DLightColG != g || Hu3DLightColB != b)) {
                Hu3DLightColR = r;
                Hu3DLightColG = g;
                Hu3DLightColB = b;
                Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork->maxNo + 1,
                                   (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
            }
            switch ((s8)tex->type) {
                case HMF_TEX_BLEND:
                    r = tex->color[0] * Hu3DAmbColScale;
                    if (r > 255) {
                        r = 255;
                    }
                    g = tex->color[1] * Hu3DAmbColScale;
                    if (g > 255) {
                        g = 255;
                    }
                    b = tex->color[2] * Hu3DAmbColScale;
                    if (b > 255) {
                        b = 255;
                    }
                    break;
                case HMF_TEX_DECAL:
                    r = Hu3DAmbColScale * 255.0f;
                    if (r > 255) {
                        r = 255;
                    }
                    g = b = r;
                    break;
                default:
                    r = mat->ambR * Hu3DAmbColScale;
                    if (r > 255) {
                        r = 255;
                    }
                    g = mat->ambG * Hu3DAmbColScale;
                    if (g > 255) {
                        g = 255;
                    }
                    b = mat->ambB * Hu3DAmbColScale;
                    if (b > 255) {
                        b = 255;
                    }
                    break;
            }
            if (Hu3DAmbColR != r || Hu3DAmbColG != g || Hu3DAmbColB != b) {
                Hu3DAmbColR = r;
                Hu3DAmbColG = g;
                Hu3DAmbColB = b;
                Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
            }
            if (tex != (HmfTexAttr *)Hu3DTexLast && !(*flags & HMF_OBJATTR_REFLECT)) {
                totalMatCnt++;
                tex2 = tex->tex;
                Hu3DTexLast = (s32)tex;
                // An animated texture: the image is in a segment that changes, so the commands can't be kept.
                if ((s8)tex->imgSeg != -1) {
                    img = (void *)((s8)tex->imgSeg << 24);
                    *flags |= HMF_OBJATTR_TEXANM;
                    gfx = &gMainGfxPos;
                    Hu3DBuildDynamicF = 1;
                } else {
                    img = tex2->img;
                    if (Hu3DBuildDynamicF == 0) {
                        gfx = &Hu3DBuildGfxPos;
                        Hu3DBuildTexLast = Hu3DTexLast;
                    } else {
                        gfx = &gMainGfxPos;
                    }
                }
                // Without a palette.
                if (tex2->fmt != G_IM_FMT_CI) {
                    if (Hu3DTlutModeCur != G_TT_NONE) {
                        Hu3DTlutModeCur = G_TT_NONE;
                        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
                    }
                    if (tex2->siz != G_IM_SIZ_4b) {
                        switch (tex2->siz) {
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
                        gDPSetTextureImage((*gfx)++, tex2->fmt, Hu3DTexLoadSiz, 1, img);
                        gDPSetTile((*gfx)++, tex2->fmt, Hu3DTexLoadSiz, 0, 0, G_TX_LOADTILE, 0, tex->wrapT,
                                   TEX_MASK(tex2->height), 0, tex->wrapS, TEX_MASK(tex2->width), 0);
                        gDPLoadSync((*gfx)++);
                        gDPLoadBlock((*gfx)++, G_TX_LOADTILE, 0, 0,
                                     ((tex2->width * tex2->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                                     ((1 << G_TX_DXT_FRAC) + MAX(1, tex2->width * Hu3DTexSizBytes / 8) - 1) /
                                         MAX(1, tex2->width * Hu3DTexSizBytes / 8));
                        gDPPipeSync((*gfx)++);
                        gDPSetTile((*gfx)++, tex2->fmt, tex2->siz, ((tex2->width * Hu3DTexLineBytes) + 7) >> 3, 0,
                                   G_TX_RENDERTILE, 0, tex->wrapT, TEX_MASK(tex2->height), 0, tex->wrapS,
                                   TEX_MASK(tex2->width), 0);
                        gDPSetTileSize((*gfx)++, G_TX_RENDERTILE, 0, 0, (tex2->width - 1) << G_TEXTURE_IMAGE_FRAC,
                                       (tex2->height - 1) << G_TEXTURE_IMAGE_FRAC);
                    } else if (tex2->width < 16) {
                        gDPLoadTextureTile_4b((*gfx)++, img, tex2->fmt, tex2->width, tex2->height, 0, 0, tex2->width,
                                              tex2->height, 0, tex->wrapS, tex->wrapT, TEX_MASK(tex2->width),
                                              TEX_MASK(tex2->height), 0, 0);
                    } else {
                        gDPLoadTextureBlock_4b((*gfx)++, img, tex2->fmt, tex2->width, tex2->height, 0, tex->wrapS,
                                               tex->wrapT, TEX_MASK(tex2->width), TEX_MASK(tex2->height), 0, 0);
                    }
                } else {
                    if ((s8)tex->palSeg != -1) {
                        pal = (void *)((s8)tex->palSeg << 24);
                        *flags |= HMF_OBJATTR_TEXANM;
                        gfx = &gMainGfxPos;
                        Hu3DBuildDynamicF = 1;
                    } else {
                        pal = tex2->palette->img;
                        if (Hu3DBuildDynamicF == 0) {
                            gfx = &Hu3DBuildGfxPos;
                            Hu3DBuildTexLast = Hu3DTexLast;
                        } else {
                            gfx = &gMainGfxPos;
                        }
                    }
                    if (Hu3DTlutModeCur != G_TT_RGBA16) {
                        Hu3DTlutModeCur = G_TT_RGBA16;
                        gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
                    }
                    if (tex2->palette->numColors <= 16) {
                        gDPLoadTLUT_pal16((*gfx)++, 0, pal);
                        if (tex2->width < 16) {
                            gDPLoadTextureTile_4b((*gfx)++, img, tex2->fmt, tex2->width, tex2->height, 0, 0, tex2->width,
                                                  tex2->height, 0, tex->wrapS, tex->wrapT, TEX_MASK(tex2->width),
                                                  TEX_MASK(tex2->height), 0, 0);
                        } else {
                            gDPLoadTextureBlock_4b((*gfx)++, img, tex2->fmt, tex2->width, tex2->height, 0, tex->wrapS,
                                                   tex->wrapT, TEX_MASK(tex2->width), TEX_MASK(tex2->height), 0, 0);
                        }
                    } else {
                        gDPLoadTLUT_pal256((*gfx)++, pal);
                        if (tex2->width < 8) {
                            gDPLoadTextureTile((*gfx)++, img, tex2->fmt, G_IM_SIZ_8b, tex2->width, tex2->height, 0, 0,
                                               tex2->width, tex2->height, 0, tex->wrapS, tex->wrapT,
                                               TEX_MASK(tex2->width), TEX_MASK(tex2->height), 0, 0);
                        } else {
                            gDPLoadTextureBlock((*gfx)++, img, tex2->fmt, G_IM_SIZ_8b, tex2->width, tex2->height, 0,
                                                tex->wrapS, tex->wrapT, TEX_MASK(tex2->width), TEX_MASK(tex2->height),
                                                0, 0);
                        }
                    }
                }
                Hu3DBuildDynamicF = 1;
            }
        }
    }
    // More than 32 vertices need two loads.
    if (Hu3DVtxNum - Hu3DVtxStart > 32) {
        gSPVertex(gMainGfxPos++, VTX_SEGMENT + Hu3DVtxStart, 32, 0);
        gSPVertex(gMainGfxPos++, (Vtx *)(((Hu3DVtxStart + 32) << 4) + (s32)VTX_SEGMENT), Hu3DVtxNum - Hu3DVtxStart - 32, 32);
    } else {
        gSPVertex(gMainGfxPos++, VTX_SEGMENT + Hu3DVtxStart, Hu3DVtxNum - Hu3DVtxStart, 0);
    }
    for (i = 0; i < Hu3DBatchPolyNum; i++) {
        p = &Hu3DPolyBatch[i];
        // Triangles, otherwise quads.
        if (p->vtxNum == 3) {
            Hu3DStatTriNum++;
            gSP1Triangle(gMainGfxPos++, p->vtxNo[0], p->vtxNo[1], p->vtxNo[2], 0);
        } else {
            Hu3DStatTriNum += 2;
            gSP1Quadrangle(gMainGfxPos++, p->vtxNo[0], p->vtxNo[1], p->vtxNo[2], p->vtxNo[3], 0);
        }
    }
    Hu3DVtxStart = Hu3DVtxNum;
}

// Add the eight corners of the object's bounding box, used to cull it off screen.
void Hu3DObjBBoxVtxAdd(HmfData *hmf, s16 idx) {
    s16 *p;

    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].minX;
    *p++ = hmf->objs[idx].minY;
    *p = hmf->objs[idx].minZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].minX;
    *p++ = hmf->objs[idx].maxY;
    *p = hmf->objs[idx].minZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].maxX;
    *p++ = hmf->objs[idx].maxY;
    *p = hmf->objs[idx].minZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].maxX;
    *p++ = hmf->objs[idx].minY;
    *p = hmf->objs[idx].minZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].minX;
    *p++ = hmf->objs[idx].minY;
    *p = hmf->objs[idx].maxZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].minX;
    *p++ = hmf->objs[idx].maxY;
    *p = hmf->objs[idx].maxZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].maxX;
    *p++ = hmf->objs[idx].maxY;
    *p = hmf->objs[idx].maxZ;
    p = (s16 *)((Vtx *)Hu3DVtxBuf + Hu3DVtxNum++);
    *p++ = hmf->objs[idx].maxX;
    *p++ = hmf->objs[idx].minY;
    *p = hmf->objs[idx].maxZ;
    gSPVertex(gMainGfxPos++, VTX_SEGMENT + Hu3DVtxStart, Hu3DVtxNum - Hu3DVtxStart, 0);
    Hu3DVtxStart = Hu3DVtxNum;
    gSPCullDisplayList(gMainGfxPos++, 0, 7);
}

// Set the render mode for a material.
void Hu3DRenderModeSet(HmfMaterial *mat, HmfTexAttr *tex, u32 flags) {
    u8 mflags;
    s16 zbuf;
    u64 cc;
    u64 om;
    s16 cvg;
    s32 aa;
    Gfx *g;

    mflags = mat->attr;
    zbuf = 0;
    if ((Hu3DModelAttrCur & HU3D_ATTR_ZBUF_MASK) != 0x100) {
        zbuf = Hu3DModelAttrCur & HU3D_ATTR_ZBUF_MASK;
    }
    if (flags & HMF_OBJATTR_KEEP_MODE) {
        return;
    }
    if (Hu3DModelAttrCur & HU3D_ATTR_BLANK) {
        SET_COMBINE(0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0);
    } else if (Hu3DModelAttrCur & HU3D_ATTR_COLOR) {
        SET_COMBINE(TEXEL0, ENVIRONMENT, SHADE, PRIMITIVE, 0, 0, 0, TEXEL0,
                    TEXEL0, ENVIRONMENT, SHADE, PRIMITIVE, 0, 0, 0, TEXEL0);
    } else if (flags & HMF_OBJATTR_VTXCOLOR) {
        SET_COMBINE(0, 0, 0, SHADE, 0, 0, 0, SHADE,
                    0, 0, 0, SHADE, 0, 0, 0, SHADE);
    } else if (tex == (HmfTexAttr *)-1) {
        if (mat->attr & 1) {
            SET_COMBINE(PRIMITIVE, 0, SHADE, 0, 0, 0, 0, PRIMITIVE,
                        PRIMITIVE, 0, SHADE, 0, 0, 0, 0, PRIMITIVE);
        } else {
            if (!(mflags & 4)) {
                gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambR, mat->ambG, mat->ambB, 1);
            }
            if (!Hu3DFogF) {
                SET_COMBINE(PRIMITIVE, 0, SHADE, 0, 0, 0, 0, 1,
                            PRIMITIVE, 0, SHADE, 0, 0, 0, 0, 1);
            } else {
                SET_COMBINE(PRIMITIVE, 0, SHADE, 0, 0, 0, 0, 1,
                            0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
            }
        }
    } else if (tex->tex->fmt == G_IM_FMT_IA) {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
        mflags |= 1;
    } else if (tex->tex->fmt == G_IM_FMT_I) {
        if (!Hu3DFogF) {
            SET_COMBINE(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
        mflags |= 1;
    } else if (tex->tex->siz == G_IM_SIZ_32b) {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
        mflags |= 1;
    } else if (mflags & 1) {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
    } else {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0,
                        TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0);
        } else {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
    }
    // The level of antialiasing.
    aa = Hu3DModelAttrCur & HU3D_ATTR_AA_MASK;
    if (aa == HU3D_ATTR_AA_FULL) {
        cvg = IM_RD | AA_EN;
    } else if (aa == HU3D_ATTR_AA_EDGE) {
        cvg = AA_EN;
    } else {
        cvg = 0;
    }
    if (Hu3DModelAttrCur & HU3D_ATTR_BLANK) {
        om = RM_OPA(FORCE_BL | CVG_X_ALPHA | CVG_DST_SAVE | CLR_ON_CVG | IM_RD | Z_UPD | Z_CMP, 0);
    } else if (flags & HMF_OBJATTR_CUTOUT) {
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambR, mat->ambG, mat->ambB, mat->tpLvl);
        }
        om = tex == (HmfTexAttr *)-1 ? RM_XLU(IM_RD | Z_UPD | Z_CMP | AA_EN, G_AC_DITHER)
                                     : RM_XLU(ALPHA_CVG_SEL | CVG_X_ALPHA | IM_RD | Z_UPD | Z_CMP | AA_EN, G_AC_DITHER);
        Hu3DRenderModeLast = 0;
    } else if (flags & HMF_OBJATTR_VTXCOLOR) {
        om = RM_XLU(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_XLU | IM_RD | Z_CMP | AA_EN, 0);
    } else if ((s32)flags < 0) {
        if (mflags & 1) {
            gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            if (!(mflags & 4)) {
                gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambR, mat->ambG, mat->ambB, mat->tpLvl);
            }
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            }
        } else {
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
            if (!Hu3DFogF) {
                om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP, cvg);
            } else {
                om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP, cvg);
            }
        }
        Hu3DObjAttrCur->matNo = mat->no;
    } else if (mflags & 1) {
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambR, mat->ambG, mat->ambB, mat->tpLvl);
        }
        if (cvg != 0) {
            cvg |= CVG_DST_WRAP | CLR_ON_CVG;
        } else {
            cvg |= CVG_DST_FULL;
        }
        if (zbuf) {
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            }
        } else {
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | IM_RD, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | IM_RD, cvg);
            }
        }
        Hu3DObjAttrCur->matNo = mat->no;
    } else {
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
        if (tex == (HmfTexAttr *)-1) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (zbuf) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else if (Hu3DModelAttrCur & HU3D_ATTR_TEX_OPAQUE) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (zbuf) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else {
            if (zbuf) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                } else {
                    om = RM_FOG_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                }
            }
        }
    }
    // Only send what changed since the last material.
    if (Hu3DCombineCur != cc || Hu3DRenderModeLast != om) {
        gDPPipeSync(gMainGfxPos++);
        if (Hu3DCombineCur != cc) {
            Hu3DCombineCur = cc;
            g = gMainGfxPos++;
            g->words.w0 = cc >> 32;
            g->words.w1 = cc;
        }
        if (Hu3DRenderModeLast != om) {
            gSPSetOtherMode(gMainGfxPos++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, om);
            Hu3DRenderModeLast = om;
        }
    }
}

// Set texture filter and shading when they change.
void Hu3DFilterShadeSet(u32 flags) {
    u8 mode;

    mode = (flags >> 7) & 3;
    if (mode != Hu3DFilterModeLast) {
        Hu3DFilterModeLast = mode;
        gDPSetTextureFilter(gMainGfxPos++, Hu3DFilterModeTbl[mode]);
    }
    if (Hu3DShadeModeCur != Hu3DShadeModeLast) {
        Hu3DShadeModeLast = Hu3DShadeModeCur;
        if (Hu3DShadeModeCur == 0) {
            gSPSetGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        } else {
            gSPClearGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        }
    }
    mode = (flags >> 9) & 3;
    if (mode != Hu3DObjDitherModeLast) {
        Hu3DObjDitherModeLast = mode;
        switch (mode) {
            case 0:
                gDPSetColorDither(gMainGfxPos++, G_CD_DISABLE);
                break;
            case 1:
                gDPSetColorDither(gMainGfxPos++, G_CD_NOISE);
                break;
            case 2:
                gDPSetColorDither(gMainGfxPos++, G_CD_BAYER);
                break;
            case 3:
                gDPSetColorDither(gMainGfxPos++, G_CD_MAGICSQ);
                break;
        }
    }
    if (Hu3DFogF != 0) {
        gSPFogPosition(gMainGfxPos++, Hu3DFogMin, Hu3DFogMax);
        gDPSetFogColor(gMainGfxPos++, Hu3DFogColR, Hu3DFogColG, Hu3DFogColB, 0xFF);
    }
}

// Set the clip ratio.
void Hu3DClipRatioApply(void) {
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNX, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2]);
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNY, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2]);
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPX, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2 + 1]);
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPY, Hu3DClipRatioTbl[Hu3DClipRatioIdx * 2 + 1]);
}

// Set the render state for an object's flags, if they changed.
void Hu3DObjStateSet(HmfData *hmfAddr, u32 flags, s16 objIdx) {
    if (Hu3DObjFlagsLast != flags || (flags & (HMF_OBJATTR_HILITE | HMF_OBJATTR_REFLECT))) {
        Hu3DObjFlagsLast = flags;
        gSPDisplayList(gMainGfxPos++, Hu3DObjStateDL);
        if (flags & HMF_OBJATTR_CULL_BACK) {
            gSPSetGeometryMode(gMainGfxPos++, G_CULL_BACK);
        }
        if (Hu3DFogF) {
            gDPSetCycleType(gMainGfxPos++, G_CYC_2CYCLE);
            gSPSetGeometryMode(gMainGfxPos++, G_FOG);
        }
        if (flags & HMF_OBJATTR_HILITE) {
            Hu3DHiliteSet(hmfAddr, objIdx);
        } else if (flags & HMF_OBJATTR_REFLECT) {
            Hu3DReflectSet(hmfAddr, objIdx);
        }
    }
}

// Set up reflection mapping with the object's or model's texture.
void Hu3DReflectSet(HmfData *hmf, s16 index) {
    Mtx mtx;

    if (hmf->objs[index].texNo != 0xFF) {
        gDPPipeSync(gMainGfxPos++);
        guLookAtReflect(&mtx, &Hu3DFrameCur->lookat, 0.0f, 40.0f, 200.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f);
        gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->lookat);
        gSPTexture(gMainGfxPos++, 0x07C0, 0x07C0, 0, G_TX_RENDERTILE, G_ON);
        if (hmf->reflectTex == NULL) {
            Hu3DTexLoad(hmf->texAttrs[hmf->objs[index].texNo].tex, 0, 0);
        } else {
            Hu3DTexLoad(hmf->reflectTex, 0, 0);
        }
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING | G_TEXTURE_GEN);
    }
}

// Load a texture and its palette.
void Hu3DTexLoad(HmfTexEntry *tex, u8 cms, u8 cmt) {
    if (tex->fmt != G_IM_FMT_CI) {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
        switch (tex->siz) {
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
        gDPSetTextureImage(gMainGfxPos++, tex->fmt, Hu3DTexLoadSiz, 1, tex->img);
        gDPSetTile(gMainGfxPos++, tex->fmt, Hu3DTexLoadSiz, 0, 0, G_TX_LOADTILE, 0, cmt, TEX_MASK(tex->height), 0, cms,
                   TEX_MASK(tex->width), 0);
        gDPLoadSync(gMainGfxPos++);
        gDPLoadBlock(gMainGfxPos++, G_TX_LOADTILE, 0, 0, ((tex->width * tex->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                     ((1 << G_TX_DXT_FRAC) + MAX(1, tex->width * Hu3DTexSizBytes / 8) - 1) / MAX(1, tex->width * Hu3DTexSizBytes / 8));
        gDPPipeSync(gMainGfxPos++);
        gDPSetTile(gMainGfxPos++, tex->fmt, tex->siz, ((tex->width * Hu3DTexLineBytes) + 7) >> 3, 0, G_TX_RENDERTILE, 0, cmt,
                   TEX_MASK(tex->height), 0, cms, TEX_MASK(tex->width), 0);
        gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, 0, 0, (tex->width - 1) << G_TEXTURE_IMAGE_FRAC,
                       (tex->height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
        if (tex->palette->numColors <= 16) {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, tex->palette->img);
            gDPLoadTextureBlock_4b(gMainGfxPos++, tex->img, tex->fmt, tex->width, tex->height, 0, cms, cmt,
                                   TEX_MASK(tex->width), TEX_MASK(tex->height), 0, 0);
        } else {
            gDPLoadTLUT_pal256(gMainGfxPos++, tex->palette->img);
            gDPLoadTextureBlock(gMainGfxPos++, tex->img, tex->fmt, G_IM_SIZ_8b, tex->width, tex->height, 0, cms, cmt,
                                TEX_MASK(tex->width), TEX_MASK(tex->height), 0, 0);
        }
    }
}

// Set up a highlight from the current light and camera.
void Hu3DHiliteSet(HmfData *hmfAddr, s16 index) {
    HmfData *hmf = hmfAddr;
    Mtx mtx;
    HmfMaterial *mat;
    u8 *timg;

    gSPDisplayList(gMainGfxPos++, Hu3DHiliteDL);
    guLookAtHilite(&mtx, &Hu3DFrameCur->lookat, &Hu3DFrameCur->hilite,
                        Hu3DCameraCur->pos.x, Hu3DCameraCur->pos.y, Hu3DCameraCur->pos.z,
                        Hu3DCameraCur->at.x, Hu3DCameraCur->at.y, Hu3DCameraCur->at.z,
                        Hu3DCameraCur->up.x, Hu3DCameraCur->up.y, Hu3DCameraCur->up.z,
                        0.0f, 0.0f, 115.0f, 0.0f, 0.0f, 115.0f, 32, 32);
    gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->lookat);
    mat = &hmf->materials[hmf->objs[index].faces->matNo];
    gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->hiliteCol[0], mat->hiliteCol[1], mat->hiliteCol[2], 0xFF);
    gDPSetEnvColor(gMainGfxPos++, 0x40, 0x40, 0x40, 0x80);
    timg = Hu3DHiliteTexTbl[((u32)hmf->objs[index].attr >> 25) & 3];
    gDPLoadTextureBlock(gMainGfxPos++, timg, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetHilite1Tile(gMainGfxPos++, G_TX_RENDERTILE, &Hu3DFrameCur->hilite, 32, 32);
    if (hmf->objs[index].attr & HMF_OBJATTR_XLU) {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    } else {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_OVL_SURF, G_RM_ZB_OVL_SURF2);
    }
    Hu3DTexLast = 0;
    Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
}

// For a billboard object, give the matrix that keeps only the translation. Returns 0 for other objects.
s32 Hu3DBillboardMtxGet(HmfData *hmf, s16 objIdx, f32 mtx[4][4], f32 out[4][4]) {
    if (!(hmf->objs[objIdx].attr & HMF_OBJATTR_BILLBOARD)) {
        return 0;
    }
    Hu3DMtxRotCancel(mtx, out);
    return 1;
}

// Matrix of one entry in a sibling/child hierarchy.
void Hu3DHierMtxGet(HmfData *hmf, s16 target, f32 (*out)[4]) {
    Hu3DMtxStackNo = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    if (hmf->nodes == (HmfNodeData *)-1 && hmf->hierNum != 0) {
        Hu3DHierMtxSearch(hmf, 0, target);
        Hu3DMtxCopy(out, Hu3DMtxStack[Hu3DMtxStackNo]);
    }
}

// Search for Hu3DHierMtxGet. Returns 0 when the target was reached.
s32 Hu3DHierMtxSearch(HmfData *hmf, s16 idx, s16 target) {
    f32 mtx[4][4];
    HmfHierNode *joint = &hmf->hier[idx];
    s8 pushed = 0;

    guMtxIdentF(mtx);
    if (joint->basePos.x != 0.0f || joint->basePos.y != 0.0f || joint->basePos.z != 0.0f) {
        Hu3DMtxTransApply(mtx, joint->basePos.x, joint->basePos.y, joint->basePos.z);
        pushed = 1;
    }
    if (joint->baseRot.x != 0.0f || joint->baseRot.y != 0.0f || joint->baseRot.z != 0.0f) {
        hmf->rotApply(mtx, joint->baseRot.x, joint->baseRot.y, joint->baseRot.z);
        pushed = 1;
    }
    if (joint->baseScale.x != 1.0f || joint->baseScale.y != 1.0f || joint->baseScale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    if (target == idx) {
        return 0;
    }
    if (joint->child != 0 && Hu3DHierMtxSearch(hmf, idx + joint->child, target) == 0) {
        return 0;
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (joint->next != 0 && Hu3DHierMtxSearch(hmf, idx + joint->next, target) == 0) {
        return 0;
    }
    return 1;
}

// Index of the object with this name, or -1.
s16 Hu3DObjIndexGet(HmfData *hmf, const char *name) {
    s16 id = HmfStringHash(name);
    s16 i;

    for (i = 0; i < hmf->objNum; i++) {
        if (hmf->objs[i].nameHash == id && strcmp(hmf->objs[i].name, name) == 0) {
            break;
        }
    }
    if (i == hmf->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", name);
        return -1;
    }
    return i;
}

// Hu3DObjReplace with the object given by name.
void Hu3DObjReplaceByName(HmfData *hmf, const char *name, HmfData *other) {
    s16 index = Hu3DObjIndexGet(hmf, name);

    if (index != -1) {
        Hu3DObjReplace(hmf, index, other);
    }
}

// Point the hierarchy at the object of the same name in another model's data.
void Hu3DObjReplace(HmfData *hmf, s16 index, HmfData *other) {
    s16 key = hmf->objs[index].nameHash;
    s16 i;
    s16 j;
    HmfHierNode *entry;

    for (i = 0; i < other->objNum; i++) {
        if (other->objs[i].nameHash == key && strcmp(other->objs[i].name, hmf->objs[index].name) == 0) {
            break;
        }
    }
    if (i != other->objNum) {
        for (j = 0; j < hmf->hierNum; j++) {
            entry = &hmf->hier[j];
            if (entry->objNo == index) {
                entry->hmf = other;
                entry->objNo = i;
            }
        }
    }
}

// Update the node matrices without drawing.
void Hu3DModelMtxUpdate(HmfData *hmf) {
    if (hmf->srcVtxNum != 0) {
        Hu3DScaleMtxStackNo = 0;
        Hu3DMtxStackNo = 0;
        HuMtxIdentF(Hu3DMtxStack[0]);
        if (hmf->nodes == (HmfNodeData *)-1) {
            if (hmf->hierNum != 0) {
                Hu3DHierMtxUpdate(hmf, 0);
            }
        } else if (hmf->nodeNum != 0) {
            Hu3DNodeMtxUpdate(hmf, 0);
        }
    }
}

// Matrix walk of a sibling/child hierarchy, without drawing.
void Hu3DHierMtxUpdate(HmfData *hmf, s16 idx) {
    f32 mtx[4][4];
    HmfHierNode *joint = &hmf->hier[idx];
    s8 scaled = 0;
    s8 pushed = 0;

    HuMtxIdentF(mtx);
    if (hmf->motion == 0) {
        if (joint->basePos.x != 0.0f || joint->basePos.y != 0.0f || joint->basePos.z != 0.0f) {
            Hu3DMtxTransApply(mtx, joint->basePos.x, joint->basePos.y, joint->basePos.z);
            pushed = 1;
        }
        if (joint->baseRot.x != 0.0f || joint->baseRot.y != 0.0f || joint->baseRot.z != 0.0f) {
            hmf->rotApply(mtx, joint->baseRot.x, joint->baseRot.y, joint->baseRot.z);
            pushed = 1;
        }
    }
    if (joint->baseScale.x != 1.0f || joint->baseScale.y != 1.0f || joint->baseScale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
        scaled = 1;
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    Hu3DMtxCopy(joint->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);
    if (joint->child != 0) {
        Hu3DHierMtxUpdate(hmf, idx + joint->child);
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
    if (joint->next != 0) {
        Hu3DHierMtxUpdate(hmf, idx + joint->next);
    }
}

// Matrix walk of a node tree, without drawing.
void Hu3DNodeMtxUpdate(HmfData *hmf, s16 idx) {
    f32 mtx[4][4];
    HmfNodeData *node = &hmf->nodes[idx];
    s8 scaled = 0;
    s8 pushed = 0;
    s16 i;
    s16 child;

    HuMtxIdentF(mtx);
    if (node->basePos.x != 0.0f || node->basePos.y != 0.0f || node->basePos.z != 0.0f) {
        Hu3DMtxTransApply(mtx, node->basePos.x, node->basePos.y, node->basePos.z);
        pushed = 1;
    }
    if (node->baseRot.x != 0.0f || node->baseRot.y != 0.0f || node->baseRot.z != 0.0f) {
        hmf->rotApply(mtx, node->baseRot.x, node->baseRot.y, node->baseRot.z);
        pushed = 1;
    }
    if (node->baseScale.x != 1.0f || node->baseScale.y != 1.0f || node->baseScale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, node->baseScale.x, node->baseScale.y, node->baseScale.z);
        scaled = 1;
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    Hu3DMtxCopy(node->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);
    for (i = 0; i < node->childNum; i++) {
        child = node->children[i];
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeMtxUpdate(hmf, child & 0x7FFF);
            }
        }
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

// Set the color of light n.
void Hu3DLightColorApply(Gfx **gfx, s16 n, u32 col) {
    switch (n) {
        case 0:
        case 1:
            gSPLightColor((*gfx)++, LIGHT_1, col);
            break;
        case 2:
            gSPLightColor((*gfx)++, LIGHT_2, col);
            break;
        case 3:
            gSPLightColor((*gfx)++, LIGHT_3, col);
            break;
        case 4:
            gSPLightColor((*gfx)++, LIGHT_4, col);
            break;
        case 5:
            gSPLightColor((*gfx)++, LIGHT_5, col);
            break;
        case 6:
            gSPLightColor((*gfx)++, LIGHT_6, col);
            break;
        case 7:
            gSPLightColor((*gfx)++, LIGHT_7, col);
            break;
        default:
            gSPLightColor((*gfx)++, LIGHT_8, col);
            break;
    }
}

// Reset the motion table.
void Hu3DMotionInit(void) {
    s16 i;

    Hu3DMotionData = HuMemAlloc(HU3D_MOTION_MAX * sizeof(Hu3DMotionInfo));
    for (i = 0; i < HU3D_MOTION_MAX; i++) {
        Hu3DMotionData[i].length = -1;
    }
}

// Load a motion into a free entry. Returns its id or -1.
s32 Hu3DMotionEntry(void *data, HmfData *hmf) {
    s16 i;
    s32 slot;

    for (i = 0; i < HU3D_MOTION_MAX; i++) {
        if (Hu3DMotionData[i].length == -1) {
            break;
        }
    }
    if (i == HU3D_MOTION_MAX) {
        return -1;
    }
    slot = i;
    if ((s16)Hu3DMotionLoad(hmf, data, slot) != 0) {
        if (hmf == NULL) {
            return slot;
        }
        hmf->motionTime = 0.0f;
        return i;
    }
    return -1;
}

// Load a motion file. Returns its id.
s32 Hu3DMotionFileEntry(void *data) {
    return (s16)Hu3DMotionEntry(data, NULL);
}

// Fill a motion entry, from a model's own data or from a prepared motion file.
s32 Hu3DMotionLoad(HmfData *hmfAddr, u8 *data, s16 slot) {
    s32 size;
    void *buf;

    Hu3DMotionMemTag = HU3D_MOTION_TAG(slot);
    Hu3DMotionData[slot].trackNum = 0;
    if (hmfAddr != 0) {
        return Hu3DMotionChunkRead(&Hu3DMotionData[slot], hmfAddr) != 0;
    }
    size = ((Hu3DMotionFile *)data)->size + 8;
    buf = HuMemAllocTag(size, Hu3DMotionMemTag);
    bcopy(data, buf, size);
    Hu3DMotionFileRead(&Hu3DMotionData[slot], buf);
    return 1;
}

// Free a motion.
void Hu3DMotionKill(s16 motion) {
    if (motion != 0xFF) {
        HuMemFreeAllWithTag((s16)HU3D_MOTION_TAG(motion));
        Hu3DMotionData[motion].length = -1;
    }
}

// Free all motions.
void Hu3DMotionAllKill(void) {
    s16 i;

    for (i = 0; i < HU3D_MOTION_MAX; i++) {
        if (Hu3DMotionData[i].length != -1) {
            HuMemFreeAllWithTag(HU3D_MOTION_TAG(i));
            Hu3DMotionData[i].length = -1;
        }
    }
}

// Read the motion chunks ("MTN1") of model data into a motion entry.
s32 Hu3DMotionChunkRead(Hu3DMotionInfo *motion, HmfData *data) {
    HmfData *hmf = data;
    u8 *chunk;
    u8 *p;
    s16 total;
    HmfMotionCurve *tracks;
    s16 i;
    s16 id;
    s16 nchunks;
    s16 maxLen;
    void *buf2;
    void *buf1;
    s16 j;
    s16 k;
    s16 nAnim;
    s16 n;
    s16 type;

    chunk = hmf->chunks;
    total = 0;
    nchunks = 0;
    while ((chunk = HmfChunkFind(HMF_TAG_MTN1, chunk, hmf->fileEnd)) != NULL) {
        // This is the N of the tag MTN1, so every chunk is counted.
        type = chunk[2];
        if (type == HMF_TRACK_SKELETON || type == HMF_TRACK_GROUP || type == HMF_TRACK_COLOR) {
            total += chunk[10];
        }
        nchunks++;
        chunk = HmfChunkNext(chunk + 4);
    }
    if (total == 0) {
        return 0;
    }
    motion->tracks = HuMemAllocTag(total * 4, Hu3DMotionMemTag);
    motion->trackTypes = HuMemAllocTag(total, Hu3DMotionMemTag);
    // Read into large buffers first; the exact sizes are known only at the end.
    buf1 = motion->times = HuMemAllocTag(0x2000, Hu3DMotionMemTag);
    buf2 = motion->values = HuMemAllocTag(0x4000, Hu3DMotionMemTag);
    Hu3DMotionValueNum = 0;
    Hu3DMotionTimeNum = 0;
    maxLen = 0;
    chunk = hmf->chunks;
    for (i = 0, k = 0, nAnim = 0; i < nchunks; i++) {
        chunk = HmfChunkFind(HMF_TAG_MTN1, chunk, hmf->fileEnd);
        p = chunk;
        id = HmfRecordIndexFind(hmf, (chunk[8] << 8) + chunk[9]);
        n = chunk[10];
        if (n != 0) {
            if ((chunk[11] << 8) + chunk[12] > maxLen) {
                maxLen = (chunk[11] << 8) + chunk[12];
            }
            p += 13;
            tracks = HuMemAllocTag(n * 16, Hu3DMotionMemTag);
            for (j = 0; j < n; j++) {
                type = p[2];
                motion->trackTypes[k] = type;
                motion->tracks[k] = &tracks[j];
                switch (type) {
                    case HMF_TRACK_SKELETON:
                        if (Hu3DMotionTrackRead(motion, k, p + 2)) {
                            k++;
                        }
                        break;
                    case HMF_TRACK_GROUP:
                        if (Hu3DMotionTrackRead(motion, k, p + 2)) {
                            motion->tracks[k]->target = id;
                            if (id == -1) {
                                motion->trackTypes[k] = HMF_TRACK_SKELETON;
                            }
                            k++;
                        }
                        break;
                    case HMF_TRACK_COLOR:
                        if (nAnim == 0) {
                            hmf->colorMotion = HuMemAllocTag(sizeof(HmfColorMotion), hmf->memTag + 1);
                        }
                        if (Hu3DMotionColorRead(hmf, nAnim, p + 4)) {
                            nAnim++;
                        }
                        break;
                }
                p += (p[0] << 8) + p[1] + 2;
            }
            chunk = HmfChunkNext(chunk + 4);
        }
    }
    if (nAnim != 0) {
        hmf->colorMotion->count = nAnim;
        hmf->colorMotion->time = 0.0f;
        for (j = 0, i = 0; j < nAnim; j++) {
            if ((hmf->colorMotion->entries + j)->length > i) {
                i = (hmf->colorMotion->entries + j)->length;
            }
        }
        hmf->colorMotion->length = i;
        hmf->colorMotion->attr = 0;
    }
    motion->times = HuMemAllocTag(Hu3DMotionTimeNum * 2, Hu3DMotionMemTag);
    bcopy(buf1, motion->times, Hu3DMotionTimeNum * 2);
    HuMemFree(buf1);
    motion->values = HuMemAllocTag(Hu3DMotionValueNum * 4, Hu3DMotionMemTag);
    bcopy(buf2, motion->values, Hu3DMotionValueNum * 4);
    HuMemFree(buf2);
    motion->length = maxLen;
    motion->trackNum = k;
    return 1;
}

// Read one curve, linear or with tangents.
s32 Hu3DMotionTrackRead(Hu3DMotionInfo *anim, s16 idx, u8 *data) {
    HmfMotionCurve *track;
    u16 temp; // holds the chunk type first, then the key time index
    s16 i;
    f32 scale;
    f32 *val;
    union {
        s32 i;
        f32 f;
    } u;

    track = anim->tracks[idx];
    temp = *data++;
    track->type = data[0];
    scale = 1.0f;
    track->flags = (data[1] << 8) + data[2];
    track->unk06 = (data[3] << 8) + data[4];
    track->axis = data[5];
    if ((s16)temp == HMF_TRACK_SKELETON) {
        track->target = data[6];
        data++;
    }
    track->interp = data[6];
    data += 7;
    if (track->interp == HMF_INTERP_LINEAR) {
        track->attr = data[0];
        track->count = data[1];
        data += 2;
        track->timeIdx = Hu3DMotionTimeNum;
        track->valueIdx = Hu3DMotionValueNum;
        for (i = 0; i < track->count; i++) {
            temp = Hu3DMotionTimeNum++;
            ((u16 *)anim->times)[temp] = (data[0] << 8) + data[1];
            u.i = (data[2] << 24) + (data[3] << 16) + (data[4] << 8) + data[5];
            ((f32 *)anim->values)[Hu3DMotionValueNum++] = scale * u.f;
            data += 6;
        }
    } else if (track->interp == HMF_INTERP_BEZIER) {
        data++;
        track->count = data[0];
        data++;
        track->timeIdx = Hu3DMotionTimeNum;
        track->valueIdx = Hu3DMotionValueNum;
        val = &((f32 *)anim->values)[Hu3DMotionValueNum];
        for (i = 0; i < track->count; i++) {
            temp = Hu3DMotionTimeNum++;
            ((u16 *)anim->times)[temp] = (data[0] << 8) + data[1];
            ((u8 *)val)[0] = data[2];
            ((u8 *)val)[1] = data[3];
            ((u8 *)val)[2] = data[4];
            ((u8 *)val)[3] = data[5];
            ((u8 *)val)[4] = data[6];
            ((u8 *)val)[5] = data[7];
            ((u8 *)val)[6] = data[8];
            ((u8 *)val)[7] = data[9];
            ((u8 *)val)[8] = data[10];
            ((u8 *)val)[9] = data[11];
            ((u8 *)val)[10] = data[12];
            ((u8 *)val)[11] = data[13];
            val[0] = scale * val[0];
            val += 3;
            Hu3DMotionValueNum += 3;
            data += 14;
        }
    }
    return 1;
}

// Read one material color animation.
s32 Hu3DMotionColorRead(HmfData *hmf, s16 idx, u8 *data) {
    HmfColorAnim *ent = &hmf->colorMotion->entries[idx];
    s16 count;
    s16 i;
    u16 total;

    ent->unk04 = (data[0] << 8) + data[1];
    ent->materialNo = (data[2] << 8) + data[3];
    hmf->materials[ent->materialNo].attr |= 5;
    count = ent->keyNum = (data[6] << 8) + data[7];
    ent->times = HuMemAllocTag(count * 2, hmf->memTag + 1);
    ent->colors = HuMemAllocTag(count * 4, hmf->memTag + 1);
    data += 8;
    for (i = 0, total = 0; i < count; i++) {
        ent->colors[i][0] = data[0];
        ent->colors[i][1] = data[1];
        ent->colors[i][2] = data[2];
        ent->colors[i][3] = data[3];
        ent->times[i] = (data[4] << 8) + data[5];
        total += ent->times[i];
        data += 6;
    }
    ent->times[i - 1]++;
    ent->length = total + 1;
    return 1;
}

// Set up a motion entry that points into a prepared motion file.
s32 Hu3DMotionFileRead(Hu3DMotionInfo *motion, void *data) {
    Hu3DMotionFile *file = data;
    s16 count;
    HmfMotionCurve **tbl;
    s32 *offs;
    s16 i;

    count = motion->trackNum = file->trackNum;
    motion->length = file->length;
    motion->trackTypes = (u8 *)file + file->trackTypesOfs;
    motion->times = (s16 *)((u8 *)file + file->timesOfs);
    motion->values = (f32 *)((u8 *)file + file->valuesOfs);
    motion->tracks = HuMemAllocTag(count * 4, Hu3DMotionMemTag);
    offs = file->trackOfs;
    tbl = motion->tracks;
    for (i = 0; i < count; i++) {
        *tbl = (HmfMotionCurve *)((u8 *)file + *offs);
        tbl++;
        offs++;
    }
    return 1;
}

// Apply a motion at a time to the model. With reset, moved values go back to rest first.
void Hu3DMotionExec(HmfData *hmf, f32 time, Hu3DMotionInfo *anim, s32 reset) {
    HmfMotionCurve *track;
    HmfHierNode *obj;
    HmfHierNode *target;
    HmfNodeData *node;
    f32 *dst;
    s16 i;
    s16 idx;
    s16 count;
    s32 v;

    // First puts back what the last motion changed.
    if (reset) {
        if (hmf->nodes == (HmfNodeData *)-1) {
            obj = hmf->hier;
            idx = hmf->hierNum;
            for (i = 0; i < idx; i++, obj++) {
                if (obj->posDirty) {
                    obj->pos = obj->basePos;
                }
                if (obj->rotDirty) {
                    obj->rot = obj->baseRot;
                }
                obj->posDirty = 0;
                obj->rotDirty = 0;
            }
        } else {
            node = hmf->nodes;
            count = hmf->nodeNum;
            for (i = 0; i < count; i++, node++) {
                if (node->posDirty) {
                    node->pos = node->basePos;
                }
                if (node->rotDirty) {
                    node->rot = node->baseRot;
                }
                if (node->scaleDirty) {
                    node->scale = node->baseScale;
                }
                node->posDirty = node->rotDirty = node->scaleDirty = 0;
            }
        }
    }
    if (anim != (Hu3DMotionInfo *)-1) {
        count = anim->trackNum;
        for (i = 0; i < count; i++) {
            track = anim->tracks[i];
            if (!(track->flags & HMF_CURVE_OFF)) {
                // 0x7FFF is the root.
                v = track->target & 0x7FFF;
                idx = (v != 0x7FFF) ? v : 0;
                if (!(time < anim->times[track->timeIdx])) {
                    switch (anim->trackTypes[i]) {
                        case HMF_TRACK_SKELETON:
                            switch (track->type) {
                                case HMF_CHANNEL_ROT:
                                    target = &hmf->hier[idx];
                                    dst = &target->rot.x;
                                    if (track->axis != HMF_AXIS_X) {
                                        if (track->axis == HMF_AXIS_Y) {
                                            dst = &target->rot.y;
                                        } else {
                                            dst += 2;
                                        }
                                    }
                                    if (track->interp == HMF_INTERP_LINEAR) {
                                        *dst = Hu3DCurveLinear(anim, track, time);
                                    } else {
                                        *dst = Hu3DCurveBezier(anim, track, time);
                                    }
                                    hmf->hier[idx].rotDirty = NODE_SET;
                                    break;
                                case HMF_CHANNEL_SKL_POS:
                                    target = &hmf->hier[idx];
                                    dst = &target->pos.x;
                                    if (track->axis != HMF_AXIS_X) {
                                        if (track->axis == HMF_AXIS_Y) {
                                            dst = &target->pos.y;
                                        } else {
                                            dst += 2;
                                        }
                                    }
                                    if (track->interp == HMF_INTERP_LINEAR) {
                                        *dst = Hu3DCurveLinear(anim, track, time);
                                    } else {
                                        *dst = Hu3DCurveBezier(anim, track, time);
                                    }
                                    hmf->hier[idx].posDirty = NODE_SET;
                                    break;
                                case HMF_CHANNEL_POS:
                                    dst = &hmf->hier[idx].pos.x;
                                    if (track->axis != HMF_AXIS_X) {
                                        if (track->axis == HMF_AXIS_Y) {
                                            dst += 1;
                                        } else {
                                            dst += 2;
                                        }
                                    }
                                    if (track->interp == HMF_INTERP_LINEAR) {
                                        *dst = Hu3DCurveLinear(anim, track, time);
                                    } else {
                                        *dst = Hu3DCurveBezier(anim, track, time);
                                    }
                                    hmf->hier[idx].posDirty = NODE_SET;
                                    break;
                            }
                            break;
                        case HMF_TRACK_GROUP:
                            node = &hmf->nodes[idx];
                            switch (track->type) {
                                case HMF_CHANNEL_POS:
                                    dst = &node->pos.x;
                                    if (track->axis == HMF_AXIS_Y) {
                                        dst = &node->pos.y;
                                    } else if (track->axis == HMF_AXIS_Z) {
                                        dst += 2;
                                    }
                                    if (track->interp == HMF_INTERP_LINEAR) {
                                        *dst = Hu3DCurveLinear(anim, track, time);
                                    } else {
                                        *dst = Hu3DCurveBezier(anim, track, time);
                                    }
                                    node->posDirty = NODE_SET;
                                    break;
                                case HMF_CHANNEL_ROT:
                                    dst = &node->rot.x;
                                    if (track->axis == HMF_AXIS_Y) {
                                        dst = &node->rot.y;
                                    } else if (track->axis == HMF_AXIS_Z) {
                                        dst += 2;
                                    }
                                    if (track->interp == HMF_INTERP_LINEAR) {
                                        *dst = Hu3DCurveLinear(anim, track, time);
                                    } else {
                                        *dst = Hu3DCurveBezier(anim, track, time);
                                    }
                                    node->rotDirty = NODE_SET;
                                    break;
                                case HMF_CHANNEL_SCALE:
                                    dst = &node->scale.x;
                                    if (track->axis == HMF_AXIS_Y) {
                                        dst = &node->scale.y;
                                    } else if (track->axis == HMF_AXIS_Z) {
                                        dst += 2;
                                    }
                                    if (track->interp == HMF_INTERP_LINEAR) {
                                        *dst = Hu3DCurveLinear(anim, track, time);
                                    } else {
                                        *dst = Hu3DCurveBezier(anim, track, time);
                                    }
                                    node->scaleDirty = NODE_SET;
                                    break;
                            }
                            break;
                    }
                }
            }
        }
    }
}

// Value of a linear curve at a time.
f32 Hu3DCurveLinear(Hu3DMotionInfo *keys, HmfMotionCurve *track, f32 time) {
    f32 *values = &keys->values[track->valueIdx];
    s16 *times;
    s16 i;
    s16 j;
    s16 dt;

    if (time == 0.0f || track->count == 1) {
        return values[0];
    }
    times = &keys->times[track->timeIdx];
    for (i = 0; i < track->count; i++) {
        if (time < times[i]) {
            break;
        }
    }
    if (i == track->count) {
        return values[track->count - 1];
    }
    j = i - 1;
    dt = times[i] - times[j];
    return (values[i] - values[j]) / dt * (time - times[j]) + values[j];
}

// Value of a curve with tangents at a time.
f32 Hu3DCurveBezier(Hu3DMotionInfo *data, HmfMotionCurve *track, f32 frame) {
    HmfTangentKey *keys;
    HmfTangentKey *p0;
    HmfTangentKey *p1;
    s16 *frames;
    s16 *fp;
    s16 f0;
    s16 f1;
    s16 n;
    s16 i;
    f32 t;
    f32 inv;
    f32 inv2;
    f32 t2;
    f32 a;
    f32 b;
    f32 h;
    f32 g;

    keys = (HmfTangentKey *)&data->values[track->valueIdx];
    if (frame == 0.0f || track->count == 1) {
        return keys->v;
    }
    frames = &data->times[track->timeIdx];
    n = track->count;
    for (fp = frames, i = 0; i < n; i++) {
        if (frame < *fp++) {
            break;
        }
    }
    if (i == n) {
        return keys[track->count - 1].v;
    }
    p1 = &keys[i];
    f1 = frames[i];
    i--;
    p0 = &keys[i];
    f0 = frames[i];
    t = frame - f0;
    inv = 1.0 / (f1 - f0);
    inv2 = inv * inv;
    t2 = t * t;
    a = t2 * inv;
    b = t2 * t * inv2;
    h = 2.0 * b * inv;
    g = t2 * 3.0 * inv2;
    return (h - g + 1.0f) * p0->v + (-h + g) * p1->v + (b - a - a + t) * p0->t0 + (b - a) * p0->t1;
}

// Blend a second motion into the current pose: 0 keeps the pose, 1 takes the new motion.
void Hu3DMotionBlendExec(HmfData *hmf, f32 time, f32 t) {
    Hu3DMotionInfo *keys = (Hu3DMotionInfo *)hmf->nextMotion;
    HmfMotionCurve *track;
    HmfHierNode *obj;
    HmfNodeData *node;
    f32 *dst;
    f32 inv;
    f32 val;
    s16 i;
    s16 idx;
    s32 c;
    u8 flags;
    s32 v;

    inv = 1.0f - t;
    for (i = 0; i < keys->trackNum; i++) {
        track = keys->tracks[i];
        if (!(track->flags & HMF_CURVE_OFF)) {
            v = track->target & 0x7FFF;
            if (v == 0x7FFF) {
                v = 0;
            }
            idx = v;
            if (!(time < keys->times[track->timeIdx])) {
                c = (track->axis != HMF_AXIS_X) ? ((track->axis == HMF_AXIS_Y) ? 1 : 2) : 0;
                switch (keys->trackTypes[i]) {
                    case HMF_TRACK_SKELETON:
                        switch (track->type) {
                            case HMF_CHANNEL_ROT:
                                dst = &hmf->hier[idx].rot.x + c;
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                // Keep both angles within half a turn, so that the blend goes the short way.
                                if (val < -180.0f) {
                                    val += 360.0f;
                                }
                                if (*dst < -180.0f) {
                                    *dst += 360.0f;
                                }
                                if (val > 180.0f) {
                                    val -= 360.0f;
                                }
                                if (*dst > 180.0f) {
                                    *dst -= 360.0f;
                                }
                                *dst = inv * *dst + val * t;
                                hmf->hier[idx].rotDirty |= (1 << c) | NODE_BLEND;
                                break;
                            case HMF_CHANNEL_SKL_POS:
                                dst = &hmf->hier[idx].pos.x + c;
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                *dst = inv * *dst + val * t;
                                hmf->hier[idx].posDirty |= (1 << c) | NODE_BLEND;
                                break;
                        }
                        break;
                    case HMF_TRACK_GROUP:
                        switch (track->type) {
                            case HMF_CHANNEL_POS:
                                dst = &hmf->nodes[idx].pos.x + c;
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                *dst = inv * *dst + val * t;
                                hmf->nodes[idx].posDirty |= (1 << c) | NODE_BLEND;
                                break;
                            case HMF_CHANNEL_ROT:
                                dst = &hmf->nodes[idx].rot.x + c;
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                if (val < 0.0f) {
                                    val += 360.0f;
                                }
                                if (*dst < 0.0f) {
                                    *dst += 360.0f;
                                }
                                // The short way round between the two angles.
                                if (val < 180.0f) {
                                    if (val + 180.0f < *dst) {
                                        *dst -= 360.0f;
                                    }
                                } else if (*dst < val - 180.0f) {
                                    val -= 360.0f;
                                }
                                *dst = inv * *dst + val * t;
                                hmf->nodes[idx].rotDirty |= (1 << c) | NODE_BLEND;
                                break;
                            case HMF_CHANNEL_SCALE:
                                dst = &hmf->nodes[idx].scale.x + c;
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    val = Hu3DCurveLinear(keys, track, time);
                                } else {
                                    val = Hu3DCurveBezier(keys, track, time);
                                }
                                *dst = inv * *dst + val * t;
                                hmf->nodes[idx].scaleDirty |= (1 << c) | NODE_BLEND;
                                break;
                        }
                        break;
                }
            }
        }
    }
    if (hmf->nodes == (HmfNodeData *)-1) {
        obj = hmf->hier;
        idx = hmf->hierNum;
        for (i = 0; i < idx; i++, obj++) {
            if (obj->posDirty) {
                flags = obj->posDirty;
                dst = &obj->pos.x;
                if (!(flags & NODE_BLEND)) {
                    obj->pos.x = inv * obj->pos.x + t * obj->basePos.x;
                    obj->pos.y = inv * obj->pos.y + t * obj->basePos.y;
                    obj->pos.z = inv * obj->pos.z + t * obj->basePos.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * obj->basePos.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * obj->basePos.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * obj->basePos.z;
                    }
                }
            }
            if (obj->rotDirty) {
                flags = obj->rotDirty;
                dst = &obj->rot.x;
                if (!(flags & NODE_BLEND)) {
                    obj->rot.x = inv * obj->rot.x + t * obj->baseRot.x;
                    obj->rot.y = inv * obj->rot.y + t * obj->baseRot.y;
                    obj->rot.z = inv * obj->rot.z + t * obj->baseRot.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * obj->baseRot.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * obj->baseRot.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * obj->baseRot.z;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < hmf->nodeNum; i++) {
            node = &hmf->nodes[i];
            if (node->posDirty) {
                flags = node->posDirty;
                dst = &node->pos.x;
                if (!(flags & NODE_BLEND)) {
                    node->pos.x = inv * node->pos.x + t * node->basePos.x;
                    node->pos.y = inv * node->pos.y + t * node->basePos.y;
                    node->pos.z = inv * node->pos.z + t * node->basePos.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->basePos.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->basePos.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->basePos.z;
                    }
                }
            }
            if (node->rotDirty) {
                flags = node->rotDirty;
                dst = &node->rot.x;
                if (!(flags & NODE_BLEND)) {
                    node->rot.x = inv * node->rot.x + t * node->baseRot.x;
                    node->rot.y = inv * node->rot.y + t * node->baseRot.y;
                    node->rot.z = inv * node->rot.z + t * node->baseRot.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->baseRot.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->baseRot.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->baseRot.z;
                    }
                }
            }
            if (node->scaleDirty) {
                flags = node->scaleDirty;
                dst = &node->scale.x;
                if (!(flags & NODE_BLEND)) {
                    node->scale.x = inv * node->scale.x + t * node->baseScale.x;
                    node->scale.y = inv * node->scale.y + t * node->baseScale.y;
                    node->scale.z = inv * node->scale.z + t * node->baseScale.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->baseScale.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->baseScale.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->baseScale.z;
                    }
                }
            }
        }
    }
}

// Set material colors from the color animation.
s32 Hu3DMotionColorExec(HmfData *hmf) {
    HmfColorAnim *ent;
    s16 i;
    s16 j;
    s16 k;
    s16 frame;
    s16 sum;
    s16 t;
    f32 value;

    for (i = 0; i < hmf->colorMotion->count; i++) {
        ent = &hmf->colorMotion->entries[i];
        frame = hmf->colorMotion->time;
        sum = 0;
        for (j = 0; j < ent->keyNum; j++) {
            sum += ent->times[j];
            if (!(sum < frame)) {
                break;
            }
        }
        if (j < ent->keyNum - 1) {
            sum -= ent->times[j];
            t = frame - sum;
            value = ent->colors[j + 1][0] - ent->colors[j][0];
            hmf->materials[ent->materialNo].ambR = ent->colors[j][0] + value / (s16)ent->times[j] * t;
            value = ent->colors[j + 1][1] - ent->colors[j][1];
            hmf->materials[ent->materialNo].ambG = ent->colors[j][1] + value / (s16)ent->times[j] * t;
            value = ent->colors[j + 1][2] - ent->colors[j][2];
            hmf->materials[ent->materialNo].ambB = ent->colors[j][2] + value / (s16)ent->times[j] * t;
            value = ent->colors[j + 1][3] - ent->colors[j][3];
            value = ent->colors[j][3] + value / (s16)ent->times[j] * t;
        } else {
            hmf->materials[ent->materialNo].ambR = ent->colors[j][0];
            hmf->materials[ent->materialNo].ambG = ent->colors[j][1];
            hmf->materials[ent->materialNo].ambB = ent->colors[j][2];
            value = ent->colors[j][3];
        }
        for (k = 0; k < hmf->objNum; k++) {
            if (hmf->objs[k].matNo == ent->materialNo) {
                hmf->objs[k].tpLvl = value;
            }
        }
    }
    return 1;
}

// Advance the color animation.
void Hu3DMotionColorNext(HmfData *hmf, f32 speed) {
    if (!(hmf->colorMotion->attr & 1)) {
        hmf->colorMotion->time += speed;
        if (hmf->colorMotion->length <= hmf->colorMotion->time) {
            if (hmf->colorMotion->attr & 2) {
                hmf->colorMotion->time = 0.0f;
            } else {
                hmf->colorMotion->time = hmf->colorMotion->length;
            }
        }
    }
}

// Advance the motion time forward, wrapping or stopping at the end.
void Hu3DMotionTimeForward(HmfData *hmf, f32 speed) {
    hmf->motionTime += speed;
    if (hmf->motionTime >= hmf->motion->length) {
        if (Hu3DMotLoopF != 0) {
            hmf->motionTime = 0.0f;
        } else {
            hmf->motionTime = hmf->motion->length;
        }
    }
}

// Advance the motion time backward.
void Hu3DMotionTimeBack(HmfData *hmf, f32 speed) {
    hmf->motionTime -= speed;
    if (hmf->motionTime < 0.0f) {
        if (Hu3DMotLoopF != 0) {
            hmf->motionTime = hmf->motion->length;
        } else {
            hmf->motionTime = 0.0f;
        }
    }
}

// Next time of a motion for its attributes. Returns the new time.
f32 Hu3DMotionTimeNext(Hu3DMotionInfo *motion, u16 flags, f32 cur, f32 start, f32 speed) {
    speed *= Hu3DMotSpeedScale;
    if (!(flags & (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_STOP))) {
        if (!(flags & HU3D_MOTATTR_REV)) {
            cur += speed;
            if (motion->length <= cur) {
                if (flags & HU3D_MOTATTR_LOOP) {
                    return start;
                }
                return motion->length;
            }
        } else {
            cur -= speed;
            if (cur < start) {
                if (flags & HU3D_MOTATTR_LOOP) {
                    return motion->length - speed;
                }
                return start;
            }
        }
    }
    return cur;
}

// Set the motion time to the first frame.
void Hu3DMotionTimeReset(HmfData *hmf) {
    hmf->motionTime = 0;
}

// Set the motion time to one before the end.
void Hu3DMotionTimeEnd(HmfData *hmf) {
    hmf->motionTime = hmf->motion->length - 1;
}

// Motion time as an integer.
s16 Hu3DMotionTimeGetInt(HmfData *hmf) {
    return hmf->motionTime;
}

// Disable one curve of a motion.
void Hu3DMotionTrackOff(s16 modelId, s16 motion, const char *objName, s16 type, s16 axis) {
    Hu3DMotionTrackSet(modelId, motion, objName, type, axis, -HMF_CURVE_OFF);
}

// Enable one curve of a motion again.
void Hu3DMotionTrackOn(s16 modelId, s16 motion, const char *objName, s16 type, s16 axis) {
    Hu3DMotionTrackSet(modelId, motion, objName, type, axis, 0);
}

// Set or clear the disable bit of the curve matching object, type and axis.
void Hu3DMotionTrackSet(s16 modelId, s16 motion, const char *objName, s16 type, s16 axis, s16 disable) {
    Hu3DMotionInfo *motionP;
    HmfData *hmf;
    HmfMotionCurve *curve;
    s16 id;
    s16 i;
    s16 j;

    motionP = &Hu3DMotionData[motion];
    hmf = HmfModelData[modelId].hmf;
    id = Hu3DObjIndexGet(hmf, objName);
    for (i = 0; i < hmf->nodeNum; i++) {
        for (j = 0; j < hmf->nodes[i].childNum; j++) {
            if (hmf->nodes[i].children[j] == id) {
                break;
            }
        }
        if (j != hmf->nodes[i].childNum) {
            break;
        }
    }
    for (j = 0; j < motionP->trackNum; j++) {
        curve = motionP->tracks[j];
        if ((curve->target & 0x7FFF) == i && curve->type == type && curve->axis == axis) {
            curve->flags = disable | (curve->flags & 0x7FFF);
            return;
        }
    }
}

// Allocates the table of vertex animations.
void HuVtxAnmInit(void) {
    s16 i;

    HuVtxAnmTbl = HuMemAlloc(VTXANM_MAX * sizeof(HmfVtxAnim));
    for (i = 0; i < VTXANM_MAX; i++) {
        HuVtxAnmTbl[i].keys = NULL;
    }
}

// Registers vertex animation data: the number of key frames and how long each one lasts. Returns its id, or -1.
s32 HuVtxAnmCreate(void *file, u8 *data) {
    HmfVtxAnim *entry;
    s16 i;

    for (i = 0; i < VTXANM_MAX; i++) {
        if (HuVtxAnmTbl[i].keys == NULL) {
            break;
        }
    }
    if (i == VTXANM_MAX) {
        return -1;
    }
    entry = &HuVtxAnmTbl[i];
    entry->file = file;
    entry->data = data;
    entry->keyNum = (data[8] << 8) + data[9];
    entry->keyLength = (data[10] << 8) + data[11];
    entry->keys = data + 12;
    return i;
}

// Frees one table entry.
void HuVtxAnmKill(s32 no) {
    HuVtxAnmTbl[no].keys = NULL;
}

// Frees every entry.
void HuVtxAnmKillAll(void) {
    s16 i;

    for (i = 0; i < VTXANM_MAX; i++) {
        if (HuVtxAnmTbl[i].keys != 0) {
            HuVtxAnmKill(i);
        }
    }
}

// Gives a model work buffers holding two decoded key frames, starting from its current vertices.
void HuVtxAnmWorkCreate(HmfData *hmf) {
    HmfVtxAnimWork *work;
    Vtx *vtx;
    s16 *pos;
    u8 *normal;
    s16 count;
    s16 i;

    if (hmf->vtxAnmWork != NULL) {
        work = hmf->vtxAnmWork;
        HuMemFree(work->pos);
        HuMemFree(work->normal);
        HuMemFree(work->flags);
        HuMemFree(work);
    }
    count = hmf->vtxNum;
    work = HuMemAllocTag(sizeof(HmfVtxAnimWork), Hu3DMallocTag);
    hmf->vtxAnmWork = work;
    work->count = count;
    work->pos = pos = HuMemAllocTag(count * 6, Hu3DMallocTag);
    work->normal = normal = HuMemAllocTag(count * 3, Hu3DMallocTag);
    work->flags = HuMemAllocTag((count + 7) / 8, Hu3DMallocTag);
    vtx = hmf->vtx;
    for (i = 0; i < count; i++) {
        pos[0] = vtx->v.ob[0];
        pos[1] = vtx->v.ob[1];
        pos[2] = vtx->v.ob[2];
        normal[0] = vtx->v.cn[0];
        normal[1] = vtx->v.cn[1];
        normal[2] = vtx->v.cn[2];
        vtx++;
        pos += 3;
        normal += 3;
    }
}

// Applies a model's vertex animation at `frame`, using whichever of the two formats it has.
void HuVtxAnmExec(HmfModel *model, f32 frame) {
    if (model->hmf->shapes != NULL) {
        HuVtxAnmShapeExec(model->hmf, frame);
    } else {
        HuVtxAnmInterp(model->hmf, model->vtxAnmNo, frame);
    }
}

// Finds the two key frames around a time in a vertex animation and blends the vertices of the model.
void HuVtxAnmInterp(HmfData *hmf, s16 no, f32 time) {
    HmfVtxAnim *anim = &HuVtxAnmTbl[no];
    HmfVtxAnimWork *work = hmf->vtxAnmWork;
    Vtx_t *vtx;
    s16 *pos;
    s8 *normal;
    s16 *posDst;
    s8 *normalDst;
    u8 *data;
    u8 *src;
    u8 *codes;
    s16 frame;
    s16 num;
    s16 count;
    s16 i;
    s16 value;
    s32 total;
    u16 code;
    s32 idx;
    u16 vtxNo;
    u8 bit;
    u8 byte;
    u8 odd;

    time = time / anim->keyLength;
    if (time >= anim->keyNum - 1) {
        time = anim->keyNum - 1;
    }
    frame = time;
    data = &anim->keys[frame * 4];
    num = (data[0] << 8) + data[1];
    src = &anim->keys[anim->keyNum * 4];
    data = anim->keys;
    for (i = 0; i < frame; i++) {
        src += ((data[0] << 8) + data[1]) * 2 + (data[2] << 8) + data[3];
        data += 4;
    }
    codes = src;
    src = codes + num * 2;
    if (frame != hmf->vtxAnmWork->frame) {
        pos = work->pos;
        normal = (s8 *)work->normal;
        count = work->count;
        if (frame == 0) {
            vtx = hmf->vtx;
            for (i = 0; i < count; i++) {
                pos[0] = vtx->ob[0];
                pos[1] = vtx->ob[1];
                pos[2] = vtx->ob[2];
                normal[0] = vtx->cn[0];
                normal[1] = vtx->cn[1];
                normal[2] = vtx->cn[2];
                vtx++;
                pos += 3;
                normal += 3;
            }
        }
        for (i = 0; i < (count + 7) / 8; i++) {
            work->flags[i] = 0;
        }
        pos = work->pos;
        normal = (s8 *)work->normal;
        odd = 0;
        for (i = 0; i < num; i++) {
            code = (codes[0] << 8) + codes[1];
            idx = code & 0xFFF;
            vtxNo = hmf->vtxMap[idx];
            bit = 1 << (vtxNo & 7);
            byte = vtxNo >> 3;
            if (work->flags[byte] & bit) {
                if ((code & 0xC000) != 0xC000) {
                    if ((code & 0xC000) == 0x8000) {
                        src++;
                        if (odd) {
                            src++;
                        }
                        odd ^= 1;
                    } else if ((code & 0xC000) == 0x4000) {
                        src += 3;
                    } else {
                        src += 6;
                    }
                }
                if ((code & 0x3000) != 0x2000) {
                    if ((code & 0x3000) == 0x1000) {
                        src++;
                        if (odd) {
                            src++;
                        }
                        odd ^= 1;
                    } else {
                        src += 3;
                    }
                }
            } else {
                work->flags[byte] |= bit;
                posDst = &pos[hmf->vtxMap[idx] * 3];
                if ((code & 0xC000) != 0xC000) {
                    if ((code & 0xC000) == 0x8000) {
                        DELTA_4BIT(posDst[0]);
                        DELTA_4BIT(posDst[1]);
                        DELTA_4BIT(posDst[2]);
                    } else if ((code & 0xC000) == 0x4000) {
                        DELTA_8BIT(posDst[0]);
                        DELTA_8BIT(posDst[1]);
                        DELTA_8BIT(posDst[2]);
                    } else {
                        DELTA_16BIT(posDst[0]);
                        DELTA_16BIT(posDst[1]);
                        DELTA_16BIT(posDst[2]);
                    }
                }
                normalDst = &normal[hmf->vtxMap[idx] * 3];
                if ((code & 0x3000) != 0x2000) {
                    if ((code & 0x3000) == 0x1000) {
                        DELTA_4BIT(normalDst[0]);
                        DELTA_4BIT(normalDst[1]);
                        DELTA_4BIT(normalDst[2]);
                    } else {
                        DELTA_NORMAL(normalDst[0]);
                        DELTA_NORMAL(normalDst[1]);
                        DELTA_NORMAL(normalDst[2]);
                    }
                }
            }
            codes++;
            codes++;
        }
    }
    pos = work->pos;
    normal = (s8 *)work->normal;
    vtx = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
    count = hmf->vtxNum;
    for (i = 0; i < count; i++) {
        vtx->ob[0] = pos[0];
        vtx->ob[1] = pos[1];
        vtx->ob[2] = pos[2];
        // normal only moves on when it isn't zero, so after a zero one the other vertices don't get theirs.
        if (normal[0] != 0 || normal[1] != 0 || normal[2] != 0) {
            vtx->cn[0] = normal[0];
            vtx->cn[1] = normal[1];
            vtx->cn[2] = normal[2];
            normal += 3;
        }
        vtx++;
        pos += 3;
    }
    hmf->vtxAnmWork->frame = frame;
}

// The other format: copies the listed vertices of the shape chosen for this frame over the model's.
void HuVtxAnmShapeExec(HmfData *hmf, f32 frame) {
    HmfDispData *shape;
    Vtx_t *src;
    Vtx_t *dst;
    s16 *idx;
    s16 *pos;
    s8 *normal;
    s16 i;
    s16 j;
    s16 n;

    if (hmf->shapes == NULL || hmf->shapeMotions == NULL) {
        return;
    }
    src = hmf->vtx;
    dst = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
    n = hmf->vtxNum;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    src = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
    if (frame >= hmf->shapeMotions->frameNum - 1) {
        frame = hmf->shapeMotions->frameNum - 1;
    }
    for (j = 0; j < hmf->shapeMtnNum; j++) {
        shape = &hmf->shapes[hmf->shapeMotions[j].shapeNo[(s16)frame]];
        idx = shape->vtxNo;
        pos = shape->pos;
        normal = (s8 *)shape->normal;
        n = shape->vtxNum;
        for (i = 0; i < n; i++) {
            dst = &src[hmf->vtxMap[*idx]];
            dst->ob[0] = pos[0];
            dst->ob[1] = pos[1];
            dst->ob[2] = pos[2];
            if (normal[0] != 0 || normal[1] != 0 || normal[2] != 0) {
                dst->cn[0] = normal[0];
                dst->cn[1] = normal[1];
                dst->cn[2] = normal[2];
            }
            idx++;
            pos += 3;
            normal += 3;
        }
    }
}
