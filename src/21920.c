/*
 * Additions to the model system: sprites placed in the 3D scene (HmfSpr), motions baked into matrices,
 * pools of short effects (HuEffPool), face animations of the characters, and the hit effects of the
 * minigames.
 *
 * Mario Party 3: src/14EA0.c.
 */
#include "common.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "game/hmfman.h"
#include "game/careffect.h"
#include "gcc/string.h"

#define HMFSPR_TAG 30000
#define EFFPOOL_TAG 31000

#define HMFSPR_TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 : (n) < 9 ? 3 : (n) < 17 ? 4 : (n) < 33 ? 5 : (n) < 65 ? 6 : (n) < 129 ? 7 : (n) < 257 ? 8 : 9)

typedef struct HmfBakedMtx {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 step;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 (*mtx)[4][4];
} HmfBakedMtx;

extern u8 HmfSprInitF;
extern Vtx *HmfSprBufTbl[];
extern u16 HmfSprMax;
extern Gfx *HmfSprGfxBufTbl[];
extern Vtx *HmfSprVtxP;
extern Gfx *HmfSprGfxP;
extern s16 HmfSprFilterTbl[];
extern u8 HuCharFaceMotLoadF[];
extern s16 HuCharFaceMotTbl[][3][13];
extern char *HuTexAnimNameTbl[];

extern s16 HuCharFaceDirTbl[]; // data directory of each character's face
extern char *HuCharFaceTexNameTbl[]; // name of the texture that the face animation replaces, by model type and character
extern s16 HuCharFaceFileTbl[];
extern s16 HuCharFaceFile2Tbl[];
// Color animations of the hit effects.
extern u8 MgHitEffColorKey1[];
extern u8 MgHitEffColorKey2[];
extern u8 MgHitEffColorKey3[];
extern u8 MgHitEffColorKey4[];
extern u8 MgHitEffColorKey5[];
extern HuEffPool *HuHitEffPool; // particles of the hit effect

void MgHitEffMain(void);
void Hu3DMotionBakeMain(s16, s16, HmfBakedMotion *, s16);
void HuEffPoolWaitSet(HuEffPool *, s16, s16);
s32 HuCharFaceDataNoGet(s16, s16, s16);

// Allocate room for count sprite models and their vertex and display list buffers.
void HmfSprInit(s32 max) {
    s16 count = max;
    s16 i;

    HmfSprMax = count;
    for (i = 0; i < Hu3DBufNum; i++) {
        HmfSprBufTbl[i] = HuMemAllocTag(count * 128, HMFSPR_TAG);
        HmfSprGfxBufTbl[i] = HuMemAllocTag(count * 256, HMFSPR_TAG);
    }
    HmfSprData = HuMemAllocTag(count * sizeof(HmfSprModel), HMFSPR_TAG);
    for (i = 0; i < count; i++) {
        HmfSprData[i].model = -1;
    }
    HmfSprInitF = 1;
    HmfSprBufferSet();
}

// Point at this frame's vertex and display list buffers.
void HmfSprBufferSet(void) {
    if (HmfSprInitF != 0) {
        HmfSprVtxP = HmfSprBufTbl[Hu3DBufNo];
        HmfSprGfxP = HmfSprGfxBufTbl[Hu3DBufNo];
    }
}

// Make a sprite model from sprite animation data (-1 for none). Returns 0xFFFF on failure.
u16 HmfSprModelCreate(void *data, s32 model, u8 attr) {
    s16 i;
    s16 id;

    for (i = 0; i < HmfSprMax; i++) {
        if (HmfSprData[i].model == -1) {
            break;
        }
    }
    if (i == HmfSprMax) {
        return 0xFFFF;
    }
    id = Hu3DDisplayListModelCreate(model, NULL, 4);
    if (id == -1) {
        return 0xFFFF;
    }
    HmfSprData[i].model = id;
    if (data != (void *)-1) {
        id = HuAnimDataRead(data);
        HuAnimDataTbl[id].refCount = 1;
        if (id == -1) {
            Hu3DModelKill(HmfSprData[i].model);
            HmfSprData[i].model = -1;
        }
    } else {
        id = -1;
    }
    HmfSprData[i].texture = id;
    HmfSprData[i].attr = attr;
    HmfSprData[i].alpha = HmfSprData[i].r = HmfSprData[i].g = HmfSprData[i].b = 0xFF;
    HmfSprData[i].time = HmfSprData[i].elapsed = 0;
    HmfSprData[i].frame = HmfSprData[i].frameNo = 0;
    HmfSprData[i].colorKeys = NULL;
    return (u16)i;
}

// Make a second sprite model that shares another's animation.
u16 HmfSprModelLink(s16 spr, u16 flags) {
    s16 id = HmfSprModelCreate((void *)-1, HmfModelData[HmfSprData[spr].model].attr, flags);

    HmfSprData[id].texture = HmfSprData[spr].texture;
    HuAnimDataTbl[(s16)HmfSprData[id].texture].refCount++;
    return id;
}

// Clear then set flags of a sprite model.
void HmfSprAttrChange(s16 spr, s32 clearBits, s32 setBits) {
    HmfSprModel *p = &HmfSprData[spr];

    p->attr = setBits | (p->attr & ~clearBits);
}

// Set the current frame.
void HmfSprFrameSet(s16 spr, u16 frame) {
    HmfSprData[spr].frameNo = frame;
}

// Current frame.
u16 HmfSprFrameGet(s16 spr) {
    return HmfSprData[spr].frameNo;
}

// Set opacity (0xFF is solid).
void HmfSprAlphaSet(s16 spr, u8 alpha) {
    s32 flag;

    if (spr != -1) {
        HmfSprData[spr].alpha = alpha;
        flag = (alpha != 0xFF) ? HMF_OBJATTR_XLU : 0;
        HmfModelObjAttrSet(HmfSprData[spr].model, HMF_OBJATTR_XLU, flag);
    }
}

// Set the color used by intensity images.
void HmfSprColorSet(s16 spr, s32 r, s32 g, s32 b) {
    if (spr != -1) {
        HmfSprData[spr].r = r;
        HmfSprData[spr].g = g;
        HmfSprData[spr].b = b;
    }
}

// Restart the animation and show the model.
void HmfSprRestart(s16 spr) {
    HmfSprModel *p = &HmfSprData[spr];

    p->elapsed = 0;
    p->frameNo = 0;
    p->attr &= (u16)~HMFSPR_ATTR_ENDED;
    Hu3DModelAttrChange(p->model, HU3D_ATTR_DISPOFF, 0);
}

// Fade from one color and opacity to another over the length of the animation.
void HmfSprColorFadeSet(s16 spr, u8 r0, u8 g0, u8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1) {
    if (spr != -1) {
        HmfSprAttrChange(spr, HMFSPR_ATTR_COLOR, HMFSPR_ATTR_COLOR);
        HmfSprData[spr].startR = r0;
        HmfSprData[spr].startG = g0;
        HmfSprData[spr].startB = b0;
        HmfSprData[spr].startA = a0;
        HmfSprData[spr].endR = r1;
        HmfSprData[spr].endG = g1;
        HmfSprData[spr].endB = b1;
        HmfSprData[spr].endA = a1;
    }
}

// Drive color and opacity from a table of (time, r, g, b, a) bytes, ended by 0xFF.
void HmfSprColorKeySet(s16 spr, u8 *table) {
    if (spr != -1) {
        HmfSprAttrChange(spr, HMFSPR_ATTR_COLOR, HMFSPR_ATTR_COLOR);
        HmfSprData[spr].colorKeys = table;
        HmfSprData[spr].colorKeyTime = 0;
        HmfSprData[spr].colorKeyNo = 0;
    }
}

// Each frame: build the display list and quad of every sprite model and advance it.
void HmfSprExec(s32 steps) {
    s16 i;
    s16 j;
    HmfSprModel *p;
    HmfData *hmf;
    HmfAnimData *anim;
    HmfAnimBank *entry;
    HmfAnimBmp *tex;
    u8 *key;
    u16 end;
    u8 *prev;
    s16 num;
    s16 den;
    f32 t;
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    s16 nh;

    if (HmfSprInitF == 0) {
        return;
    }
    for (i = 0; i < HmfSprMax; i++) {
        if (HmfSprData[i].model == -1) {
            continue;
        }
        p = &HmfSprData[i];
        if (HmfModelData[p->model].attr & HU3D_ATTR_DISPOFF) {
            continue;
        }
        if (p->texture == 0xFFFF) {
            continue;
        }
        // The animation ended with the last frame: hide the model.
        if (p->attr & HMFSPR_ATTR_ENDED) {
            Hu3DModelAttrChange(p->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            p->attr &= (u16)~HMFSPR_ATTR_ENDED;
            continue;
        }
        hmf = HmfModelData[p->model].hmf;
        *hmf->dispList = HmfSprGfxP;
        anim = &HuAnimDataTbl[p->texture];
        entry = &anim->banks[p->frame];
        gDPSetCycleType(HmfSprGfxP++, G_CYC_1CYCLE);
        if (p->attr & HMFSPR_ATTR_COLOR) {
            // Color keys: time, red, green, blue, alpha. The list ends with 0xFF.
            if (p->colorKeys != NULL) {
                key = p->colorKeys;
                for (; *key != 0xFF; key += 5) {
                    if (p->elapsed < *key) {
                        break;
                    }
                }
                if (*key == 0xFF) {
                    end = entry->totalTime;
                } else {
                    end = *key;
                }
                prev = key - 5;
                num = p->elapsed - prev[0];
                den = end - prev[0];
                t = (f32)num / (f32)den;
                p->r = prev[1] + (key[1] - prev[1]) * t;
                p->g = prev[2] + (key[2] - prev[2]) * t;
                p->b = prev[3] + (key[3] - prev[3]) * t;
                p->alpha = prev[4] + (key[4] - prev[4]) * t;
            } else {
                t = (f32)p->elapsed / (f32)entry->totalTime;
                p->r = p->startR + (p->endR - p->startR) * t;
                p->g = p->startG + (p->endG - p->startG) * t;
                p->b = p->startB + (p->endB - p->startB) * t;
                p->alpha = p->startA + (p->endA - p->startA) * t;
            }
        }
        if (anim->colorNum == 0) {
            if (anim->flags & 0x8000) {
                gDPSetCombineLERP(HmfSprGfxP++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            } else {
                gDPSetCombineMode(HmfSprGfxP++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
            }
            hmf->objs->attr |= HMF_OBJATTR_XLU;
            if (p->attr & HMFSPR_ATTR_NO_ZBUF) {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            }
            gDPSetAlphaCompare(HmfSprGfxP++, G_AC_THRESHOLD);
            gDPSetBlendColor(HmfSprGfxP++, 0, 0, 0, 1);
            gDPSetPrimColor(HmfSprGfxP++, 0, 0, p->r, p->g, p->b, p->alpha);
        } else if (p->alpha == 0xFF) {
            if (p->attr & HMFSPR_ATTR_NO_ZBUF) {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            }
            gDPSetCombineMode(HmfSprGfxP++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        } else {
            hmf->objs->attr |= HMF_OBJATTR_XLU;
            gDPSetAlphaCompare(HmfSprGfxP++, G_AC_THRESHOLD);
            gDPSetBlendColor(HmfSprGfxP++, 0, 0, 0, 1);
            gDPSetPrimColor(HmfSprGfxP++, 0, 0, 0, 0, 0, p->alpha);
            if (p->attr & HMFSPR_ATTR_NO_ZBUF) {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            }
            gDPSetCombineLERP(HmfSprGfxP++, TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetTextureFilter(HmfSprGfxP++, HmfSprFilterTbl[(p->attr & HMFSPR_ATTR_FILTER_MASK) >> 3]);
        gSPClearGeometryMode(HmfSprGfxP++, G_LIGHTING | G_CULL_BACK);
        gSPSetGeometryMode(HmfSprGfxP++, G_ZBUFFER);
        tex = &anim->images[entry->frames[p->frameNo].imageNo];
        w = tex->width;
        h = tex->height;
        if (anim->colorNum == 0) {
            gDPSetTextureLUT(HmfSprGfxP++, G_TT_NONE);
            if (anim->flags & 0x8000) {
                gDPLoadTextureBlock_4b(HmfSprGfxP++, tex->data, G_IM_FMT_I, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->width),
                                       HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(HmfSprGfxP++, tex->data, G_IM_FMT_IA, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->width), HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        } else {
            gDPSetTextureLUT(HmfSprGfxP++, G_TT_RGBA16);
            if (anim->colorNum < 17) {
                gDPLoadTLUT_pal16(HmfSprGfxP++, 0, anim->palette);
                gDPLoadTextureBlock_4b(HmfSprGfxP++, tex->data, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->width),
                                       HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(HmfSprGfxP++, anim->palette);
                gDPLoadTextureBlock(HmfSprGfxP++, tex->data, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->width), HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        }
        gSPVertex(HmfSprGfxP++, osVirtualToPhysical(HmfSprVtxP), 4, 0);
        gSP1Quadrangle(HmfSprGfxP++, 0, 1, 2, 3, 0);
        // Four corners around the center of the picture.
        nh = -h;
        x = -tex->centerX;
        y = tex->centerY;
        HmfSprVtxP->v.ob[0] = x;
        HmfSprVtxP->v.ob[1] = y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = 0;
        HmfSprVtxP->v.tc[1] = 0;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = x;
        HmfSprVtxP->v.ob[1] = nh + y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = 0;
        HmfSprVtxP->v.tc[1] = (-nh - 1) << 5;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = w + x;
        HmfSprVtxP->v.ob[1] = nh + y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = (w - 1) << 5;
        HmfSprVtxP->v.tc[1] = (-nh - 1) << 5;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = w + x;
        HmfSprVtxP->v.ob[1] = y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = (w - 1) << 5;
        HmfSprVtxP->v.tc[1] = 0;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        gSPEndDisplayList(HmfSprGfxP++);
        // The next frame, unless the animation is stopped.
        if (!(p->attr & HMFSPR_ATTR_STOP) && (HmfPauseF == 0 || (HmfModelData[p->model].attr & HU3D_ATTR_NOPAUSE))) {
            for (j = 0; j < steps; j++) {
                p->time++;
                p->elapsed++;
                if (p->time >= entry->frames[p->frameNo].time) {
                    p->frameNo++;
                    p->time = 0;
                    if (entry->frameNum <= p->frameNo) {
                        if (p->attr & HMFSPR_ATTR_HIDE_END) {
                            p->attr |= HMFSPR_ATTR_ENDED;
                        }
                        // Stay on the last frame. With a time of -1 the animation starts again.
                        if ((p->attr & HMFSPR_ATTR_HOLD) || entry->frames[p->frameNo - 1].time != -1) {
                            p->frameNo--;
                            p->elapsed--;
                            break;
                        }
                        p->frameNo = 0;
                        p->elapsed = 0;
                    }
                }
            }
        }
    }
}

// Delete a sprite model.
void HmfSprKill(s32 spr) {
    if (HmfSprInitF != 0) {
        if (HmfSprData[spr].texture != 0xFFFF) {
            HuAnimDataRelease(HmfSprData[spr].texture);
        }
        Hu3DModelKill(HmfSprData[spr].model);
        HmfSprData[spr].model = -1;
    }
}

// Delete all sprite models and free their memory.
void HmfSprClose(void) {
    s16 i;

    if (HmfSprInitF != 0) {
        for (i = 0; i < HmfSprMax; i++) {
            if (HmfSprData[i].model != -1) {
                HuAnimDataRelease(HmfSprData[i].texture);
            }
        }
        HuMemDelayedFreeAllWithTag(HMFSPR_TAG);
        HmfSprInitF = 0;
    }
}

// Bake the model's current motion into matrices, one set every step frames.
HmfBakedMotion *Hu3DMotionBake(s16 modelId, s16 step) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    HmfBakedMotion *p = HuMemMemoryAllocPerm(sizeof(HmfBakedMotion));

    p->mtx = HuMemMemoryAllocPerm(((s->length + step) / step) * (s32)sizeof(Mtx) * hmf->nodeNum);
    p->mtxNo = HuMemMemoryAllocPerm(hmf->nodeNum * sizeof(s16));
    p->length = s->length;
    p->step = step;
    Hu3DMotionBakeMain(modelId, step, p, -1);
    return p;
}

// Bake the motion for one named object only.
HmfBakedMotion *Hu3DMotionObjBake(s16 modelId, s16 step, const char *name) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s16 idx = Hu3DObjIndexGet(hmf, name);
    HmfBakedMotion *p = HuMemMemoryAllocPerm(sizeof(HmfBakedMotion));

    p->mtx = HuMemMemoryAllocPerm((s->length + step) / step * sizeof(Mtx));
    p->mtxNo = HuMemMemoryAllocPerm(hmf->nodeNum * sizeof(s16));
    p->length = s->length;
    p->step = step;
    Hu3DMotionBakeMain(modelId, step, p, idx);
    return p;
}

// Fill a baked table by stepping through the motion.
void Hu3DMotionBakeMain(s16 modelId, s16 step, HmfBakedMotion *bake, s16 objIdx) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s16 i;

    Hu3DMtxBakeBuf = bake->mtx;
    Hu3DMtxBakeIdx = bake->mtxNo;
    Hu3DMtxBakeNum = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    for (i = 0; i < s->length; i += step) {
        Hu3DMotionExec(hmf, i, s, 1);
        Hu3DMtxStackNo = 0;
        Hu3DNodeMtxWalk(hmf, 0, objIdx);
    }
}

// Get the matrix of one named object at one frame of the current motion.
void Hu3DMotionObjMtxGet(s16 modelId, s16 frame, const char *objName, void *out) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 idx = Hu3DObjIndexGet(hmf, objName);
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s16 buf[4];

    Hu3DMtxBakeBuf = out;
    Hu3DMtxBakeIdx = buf;
    Hu3DMtxBakeNum = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    Hu3DMotionExec(hmf, frame, s, 1);
    Hu3DMtxStackNo = 0;
    Hu3DNodeMtxWalk(hmf, 0, idx);
    if (Hu3DMtxBakeNum >= 2) {
        osSyncPrintf("Mtx Made Over\n");
    }
}

// Walk the model's node tree and write the matrix of each object, or only of objIdx.
void Hu3DNodeMtxWalk(HmfData *hmf, s16 nodeIdx, s16 objIdx) {
    HmfNodeData *node = &hmf->nodes[nodeIdx];
    f32 mtx[4][4];
    s8 changed;
    s16 i;

    changed = 0;
    HuMtxIdentF(mtx);
    if (node->pos.x != 0.0f || node->pos.y != 0.0f || node->pos.z != 0.0f) {
        Hu3DMtxTransApply(mtx, node->pos.x, node->pos.y, node->pos.z);
        changed = 1;
    }
    if (node->rot.x != 0.0f || node->rot.y != 0.0f || node->rot.z != 0.0f) {
        Hu3DMtxRotApply(mtx, node->rot.x, node->rot.y, node->rot.z);
        changed = 1;
    }
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, node->scale.x, node->scale.y, node->scale.z);
        changed = 1;
    }
    if (changed) {
        Hu3DMtxStackNo++;
        Hu3DMtxCat(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    for (i = 0; i < node->childNum; i++) {
        if (node->children[i] & 0x8000) {
            if (node->children[i] == -1) {
                if ((Hu3DMtxBakeNum < hmf->nodeNum) & (objIdx == -1)) {
                    Hu3DMtxBakeIdx[Hu3DMtxBakeNum] = nodeIdx;
                    Hu3DMtxCopy(Hu3DMtxBakeBuf[Hu3DMtxBakeNum++], Hu3DMtxStack[Hu3DMtxStackNo]);
                }
            } else {
                Hu3DNodeMtxWalk(hmf, node->children[i] & 0x7FFF, objIdx);
            }
        } else if (objIdx == -1 || objIdx == (node->children[i] & 0x7FFF)) {
            if (Hu3DMtxBakeNum < hmf->nodeNum) {
                Hu3DMtxBakeIdx[Hu3DMtxBakeNum] = nodeIdx;
            }
            Hu3DMtxCopy(Hu3DMtxBakeBuf[Hu3DMtxBakeNum++], Hu3DMtxStack[Hu3DMtxStackNo]);
        }
    }
    if (changed) {
        Hu3DMtxStackNo--;
    }
}

// Pose a model from a baked table at the given frame, and stop its own motion.
void Hu3DMotionBakeSet(s16 modelId, HmfBakedMotion *bake, s16 frame) {
    HmfData *hmf;
    s16 i;
    s16 idx;

    if (frame >= bake->length) {
        frame = bake->length - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    hmf = HmfModelData[modelId].hmf;
    HmfModelData[modelId].motionNo = 0xFF;
    idx = hmf->nodeNum * (frame / bake->step);
    Hu3DMtxBakeNum = 0;
    Hu3DMtxBakeBuf = &bake->mtx[idx];
    for (i = 0; i < hmf->nodeNum; i++) {
        Hu3DMtxCopy(hmf->nodes[i].mtx, Hu3DMtxBakeBuf[bake->mtxNo[i]]);
    }
}

// Build a world matrix from the model's transform and one baked matrix.
void Hu3DMotionBakeMtxGet(s16 model, HmfBakedMtx *anim, f32 mtx[4][4], s16 frame) {
    HmfModel *m = &HmfModelData[model];

    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    HuMtxIdentF(mtx);
    if (m->pos.x != 0.0f || m->pos.y != 0.0f || m->pos.z != 0.0f) {
        Hu3DMtxTransApply(mtx, m->pos.x, m->pos.y, m->pos.z);
    }
    if (m->rot.x != 0.0f || m->rot.y != 0.0f || m->rot.z != 0.0f) {
        Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    }
    if (m->scale.x != 1.0f || m->scale.y != 1.0f || m->scale.z != 1.0f) {
        Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    }
    guMtxCatF(anim->mtx[frame / anim->step], mtx, mtx);
}

// Free a baked table.
void Hu3DMotionBakeKill(HmfBakedMotion *bake) {
    HuMemMemoryFreePerm(bake->mtx);
    HuMemMemoryFreePerm(bake->mtxNo);
    HuMemMemoryFreePerm(bake);
}

// Lets an object of one model be drawn in the place of an object of another model.
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2) {
    HmfData *src;
    HmfData *dst;
    s16 key;
    s16 key2;
    s16 i;
    s16 j;
    s16 k;
    s16 m;
    HmfHierNode *entry;
    HmfNodeData *node;

    src = HmfModelData[srcModelId].hmf;
    dst = HmfModelData[dstModelId].hmf;
    key = HmfStringHash(name1);
    for (i = 0; i < src->objNum; i++) {
        if (src->objs[i].nameHash == key && strcmp(dst->objs[i].name, (char *)&name1) != 0) {
            break;
        }
    }
    if (i == src->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", name1);
        return;
    }
    key2 = HmfStringHash(name2);
    for (j = 0; j < dst->objNum; j++) {
        if (dst->objs[j].nameHash == key2 && strcmp(dst->objs[j].name, (char *)&name2) != 0) {
            break;
        }
    }
    if (j == dst->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", name2);
        return;
    }
    if (dst->nodes == (HmfNodeData *)-1) {
        for (k = 0; k < dst->hierNum; k++) {
            entry = &dst->hier[k];
            if (entry->objNo == j) {
                entry->hmf = src;
                entry->objNo = i;
                return;
            }
        }
    } else {
        for (k = 0; k < dst->nodeNum; k++) {
            node = &dst->nodes[k];
            for (m = 0; m < node->childNum; m++) {
                if (node->children[m] == j) {
                    node->hmf = src;
                    node->children[m] = i;
                    break;
                }
            }
        }
    }
}

// Creates a pool of count sprite models that all show the picture dataNum.
HuEffPool *HuEffPoolCreate(s32 dataNum, s16 count) {
    HuEffPool *pool;
    void *data;
    s16 anim;
    s16 model;
    s16 i;

    pool = HuMemAllocTag(sizeof(HuEffPool), EFFPOOL_TAG);
    pool->count = count;
    pool->particles = HuMemAllocTag(count * sizeof(HuEffParticle), EFFPOOL_TAG);
    pool->modes = HuMemAllocTag(count, EFFPOOL_TAG);
    data = DataReadTemp(dataNum);
    anim = HuAnimDataRead(data);
    DataCloseTemp(data);
    for (i = 0; i < count; i++) {
        model = HmfSprModelCreate((void *)-1, 0x284, 8);
        pool->particles[i].model = model;
        HmfSprData[model].texture = anim;
        HmfSprAttrChange(model, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        pool->modes[i] = 0;
    }
    pool->scale.x = pool->scale.y = pool->scale.z = 1.0f;
    pool->r = pool->g = pool->b = 0xFF;
    return pool;
}

// Removes every sprite model of the pool and frees it.
void HuEffPoolKill(HuEffPool *pool) {
    s16 i;

    for (i = 0; i < pool->count; i++) {
        HmfSprKill(pool->particles[i].model);
    }
    HuMemFree(pool->modes);
    HuMemFree(pool->particles);
    HuMemFree(pool);
}

// Moves and fades the effects of the pool. An effect is free again when its animation has ended.
void HuEffPoolUpdate(HuEffPool *pool) {
    HuEffParticle *particle;
    s16 model;
    s16 i;

    for (i = 0; i < pool->count; i++) {
        if (pool->modes[i] != 0) {
            particle = &pool->particles[i];
            model = HmfSprData[particle->model].model;
            if (particle->wait != 0) {
                particle->wait--;
                if (particle->wait != 0) {
                    continue;
                }
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                HmfSprData[pool->particles[i].model].frameNo = 0;
            }
            switch (pool->modes[i]) {
                case 2:
                    particle->pos.y += particle->speed;
                    particle->speed -= 0.3f;
                    Hu3DModelPosSet(model, particle->pos.x, particle->pos.y, particle->pos.z);
                case 1:
                    HmfSprAlphaSet(particle->model, ~particle->fade.b[1]);
                    break;
                case 3:
                    particle->pos.y += particle->speed;
                    particle->speed -= 0.3f;
                    Hu3DModelPosSet(model, particle->pos.x, particle->pos.y, particle->pos.z);
                    break;
            }
            particle->fade.h += 15;
            if (HmfModelData[model].attr & HU3D_ATTR_DISPOFF) {
                pool->modes[i] = 0;
            }
        }
    }
}

// Starts a free effect of the pool at a position. mode picks how it moves. Returns its number or -1.
s16 HuEffPoolStart(HuEffPool *pool, s16 camera, f32 x, f32 y, f32 z, s16 mode) {
    HmfSprModel *entry;
    s16 i;
    s16 model;

    for (i = 0; i < pool->count; i++) {
        if (pool->modes[i] == 0) {
            break;
        }
    }
    if (i == pool->count) {
        return -1;
    }
    model = HmfSprData[pool->particles[i].model].model;
    pool->particles[i].pos.x = x;
    pool->particles[i].pos.y = y;
    pool->particles[i].pos.z = z;
    pool->particles[i].speed = 0.0f;
    pool->particles[i].fade.h = 0;
    pool->modes[i] = mode;
    pool->particles[i].camera = camera;
    pool->particles[i].wait = 0;
    HmfSprAlphaSet(pool->particles[i].model, 0xFF);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    entry = &HmfSprData[pool->particles[i].model];
    entry->frameNo = entry->elapsed = 0;
    HmfSprColorSet(pool->particles[i].model, pool->r, pool->g, pool->b);
    Hu3DModelPosSet(model, x, y, z);
    Hu3DModelScaleSet(model, pool->scale.x, pool->scale.y, pool->scale.z);
    Hu3DModelCameraSet(model, 1 << camera);
    return i;
}

// Hides an effect for some frames before it starts.
void HuEffPoolWaitSet(HuEffPool *pool, s16 index, s16 wait) {
    s16 model;

    if (index != -1) {
        model = HmfSprData[pool->particles[index].model].model;
        if (wait == 0) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            HmfSprData[pool->particles[index].model].frameNo = 0;
            pool->particles[index].wait = 0;
        } else {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            pool->particles[index].wait = wait;
        }
    }
}

// Sets the size of the effects that are started next.
void HuEffPoolScaleSet(HuEffPool *pool, f32 x, f32 y, f32 z) {
    pool->scale.x = x;
    pool->scale.y = y;
    pool->scale.z = z;
}

// Sets the color of the effects that are started next.
void HuEffPoolColorSet(HuEffPool *pool, u8 r, u8 g, u8 b) {
    pool->r = r;
    pool->g = g;
    pool->b = b;
}

// Reset the character texture animation tables.
void HuCharTexAnimInit(void) {
    s16 i, j, k;

    for (i = 0; i < 6; i++) {
        HuCharFaceMotLoadF[i] = 0;
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 13; k++) {
                HuCharFaceMotTbl[i][j][k] = -1;
            }
        }
    }
    for (k = 0; k < 13; k++) {
        HuTexAnimCharSlot[k][0] = HuTexAnimCharSlot[k][1] = HuTexAnimCharSlot[k][2] = 0xFF;
    }
}

// Loads the face animation of a character for one motion.
void HuCharFaceMotionLoad(s16 model, s16 player, s16 motion) {
    void *data;
    s32 dataNum;
    u8 type = 0;

    HuCharFaceMotLoadF[player] = 1;
    switch (motion & 0xC0) {
        case 0:
            type = 2;
            break;
        case 0x40:
            type = 1;
            break;
        case 0x80:
            type = 0;
            break;
    }
    dataNum = HuCharFaceDataNoGet(player, type, motion & 0xF);
    if (dataNum != -1) {
        data = DataRead(dataNum);
        HuCharFaceMotTbl[player][type][motion & 0xF] = HmfAnimCreate(HmfModelData[model].hmf, data, 0, HuCharFaceTexNameTbl[type * 6 + player]);
        DataClose(data);
        Hu3DModelRemakeStatic(model);
    }
}

// File number of a character's face animation.
s32 HuCharFaceDataNoGet(s16 player, s16 type, s16 index) {
    return (HuCharFaceDirTbl[player] << 16) | HuCharFaceFileTbl[index * 3 + type];
}

// Loads a face animation, or links the one that is already loaded to another model.
void HuCharFaceMotionLink(s16 model, s16 player, s16 motion) {
    void *data;
    s32 dataNum;
    s16 index;
    s16 old;
    u8 type = 0;

    switch (motion & 0xC0) {
        case 0:
            type = 2;
            break;
        case 0x40:
            type = 1;
            break;
        case 0x80:
            type = 0;
            break;
    }
    index = motion & 0xF;
    if (HuCharFaceMotTbl[player][type][index] == -1) {
        dataNum = HuCharFaceDataNo2Get(player, type, index);
        if (dataNum != -1) {
            data = DataRead(dataNum);
            HuCharFaceMotTbl[player][type][index] = HmfAnimCreate(HmfModelData[model].hmf, data, 0, HuCharFaceTexNameTbl[type * 6 + player]);
            DataClose(data);
        }
    } else {
        old = HuCharFaceMotTbl[player][type][index];
        HuCharFaceMotTbl[player][type][index] = HmfAnimLink(HmfModelData[model].hmf, (u16)old, 0, HuCharFaceTexNameTbl[type * 6 + player]);
        HmfAnimKill(old);
    }
}

// Creates the pool of hit effects shared by the minigames.
void MgHitEffInit(void) {
    omAddObj(0x7F76, 0, 0, -1, (omObjFunc)MgHitEffMain);
    HuHitEffPool = HuEffPoolCreate(0x13, 10);
}

// Object function: updates the pool of hit effects.
void MgHitEffMain(void) {
    HuEffPoolUpdate(HuHitEffPool);
}

// Starts a hit effect at a position. type 0 and 1 are single flashes, the others are four flashes around the point.
void MgHitEffStart(s16 type, f32 x, f32 y, f32 z) {
    f32 posX;
    f32 posY;
    f32 posZ;
    s16 index;
    s16 slot;
    s16 model;
    s16 size;
    s16 i;

    if (type == 0) {
        HuEffPoolScaleSet(HuHitEffPool, 12.0f, 12.0f, 12.0f);
        index = HuEffPoolStart(HuHitEffPool, 0, x, y, z, 4);
        model = HuHitEffPool->particles[index].model;
        HmfModelObjAttrSet(HmfSprData[model].model, HMF_OBJATTR_BILLBOARD, HMF_OBJATTR_BILLBOARD);
        Hu3DModelTaskModeSet(HmfSprData[model].model, 0x1400);
        HmfSprColorKeySet(model, MgHitEffColorKey2);
        HmfSprData[model].attr |= HMFSPR_ATTR_NO_ZBUF;
    } else if (type == 1) {
        HuEffPoolScaleSet(HuHitEffPool, 12.0f, 12.0f, 12.0f);
        index = HuEffPoolStart(HuHitEffPool, 0, x, y, z, 4);
        model = HuHitEffPool->particles[index].model;
        HmfModelObjAttrSet(HmfSprData[model].model, HMF_OBJATTR_BILLBOARD, HMF_OBJATTR_BILLBOARD);
        Hu3DModelTaskModeSet(HmfSprData[model].model, 0x1400);
        HmfSprColorKeySet(model, MgHitEffColorKey5);
        HmfSprData[model].attr |= HMFSPR_ATTR_NO_ZBUF;
    } else {
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                posX = x;
                posY = y;
                posZ = z;
            } else {
                posX = x + ((rand8() & 0x1F) - 16) * 12.0f;
                posY = y + ((rand8() & 0x1F) - 16) * 12.0f;
                posZ = z + ((rand8() & 0x1F) - 16) * 1.2f;
            }
            size = i * 2.4f + 12.0f;
            HuEffPoolScaleSet(HuHitEffPool, size, size, size);
            slot = HuEffPoolStart(HuHitEffPool, 0, posX, posY, posZ, 4);
            if (slot == -1) {
                break;
            }
            model = HuHitEffPool->particles[slot].model;
            HmfModelObjAttrSet(HmfSprData[model].model, HMF_OBJATTR_BILLBOARD, HMF_OBJATTR_BILLBOARD);
            Hu3DModelTaskModeSet(HmfSprData[model].model, 0x1400);
            switch (i) {
                case 0:
                    HmfSprColorKeySet(model, MgHitEffColorKey1);
                    break;
                case 1:
                    HmfSprColorKeySet(model, MgHitEffColorKey2);
                    break;
                case 2:
                    HmfSprColorKeySet(model, MgHitEffColorKey3);
                    break;
                case 3:
                    HmfSprColorKeySet(model, MgHitEffColorKey4);
                    break;
            }
            HuEffPoolWaitSet(HuHitEffPool, slot, i * 4);
            HmfSprData[model].attr |= HMFSPR_ATTR_NO_ZBUF;
        }
    }
}

// Stores a value with a model, its data and its motion.
void Hu3DModelHookDataSet(s16 model, void *hookData) {
    HmfModel *entry = &HmfModelData[model];

    entry->hookData = hookData;
    if (entry->hmf != NULL) {
        entry->hmf->hookData = (s32)hookData;
    }
    if (entry->motionNo != 0xFF) {
        Hu3DMotionData[entry->motionNo].hookData = (s32)hookData;
    }
}

// Stores a value with a motion.
void Hu3DMotionHookDataSet(s16 motion, s32 hookData) {
    Hu3DMotionData[motion].hookData = hookData;
}

const char HuCharStr_c005n_0_DEF[] = "c005n_0_DEF";
const char HuCharStr_c004n_0_DEF[] = "c004n_0_DEF";
const char HuCharStr_c003n_0_DEF[] = "c003n_0_DEF";
const char HuCharStr_c002n_0_DEF[] = "c002n_0_DEF";
const char HuCharStr_c001n_0_DEF[] = "c001n_0_DEF";
const char HuCharStr_c000n_0_DEF[] = "c000n_0_DEF";
const char HuCharStr_c005l_0_DEF[] = "c005l_0_DEF";
const char HuCharStr_c004l_0_DEF[] = "c004l_0_DEF";
const char HuCharStr_c003l_0_DEF[] = "c003l_0_DEF";
const char HuCharStr_c002l_0_DEF[] = "c002l_0_DEF";
const char HuCharStr_c001l_0_DEF[] = "c001l_0_DEF";
const char HuCharStr_c000l_0_DEF[] = "c000l_0_DEF";

// Turns the file number of a character motion into the number of the motion slot, or -1.
s16 HuCharMotionIdGet(s32 dataNum) {
    s16 ret = -1;
    s16 index;

    switch ((s16)(dataNum >> 16)) {
        case 6:
            ret = 0x500;
            break;
        case 5:
            ret = 0x400;
            break;
        case 4:
            ret = 0x300;
            break;
        case 7:
            ret = 0x200;
            break;
        case 3:
            ret = 0x100;
            break;
        case 2:
            ret = 0;
            break;
    }
    if (ret == -1) {
        return -1;
    }
    index = dataNum;
    if (index != 0xD3) {
        if (index == 0xD2) {
            ret |= 1;
        } else if (index == 0xD1) {
            ret |= 2;
        }
    }
    return ret;
}

// Load a character's texture animation (from data dataNum) onto a model.
s16 HuCharTexAnimLoad(s16 model, s16 motion, s16 chr, s32 dataNum) {
    void *data;
    s32 anim;
    u16 frame;

    if (HuTexAnimCharSlot[chr][motion] != 0xFF) {
        HmfAnimKill(HuTexAnimCharSlot[chr][motion]);
        HmfAnimKill(HuCharTexAnimTbl[chr][motion]);
    }
    data = DataRead(dataNum);
    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, HuTexAnimNameTbl[chr + motion * 13]);
    HuCharTexAnimTbl[chr][motion] = anim;
    HmfAnimFlagSet((s16)anim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    DataClose(data);
    frame = HmfAnimTbl[(s16)anim].dataNo;
    HuTexAnimCharSlot[chr][motion] = HmfAnimLink(HmfModelData[model].hmf, anim, 0, HuTexAnimNameTbl[chr + motion * 13]);
    Hu3DModelRemakeStatic(model);
    return frame;
}

// Start a character's texture animation at entry anim, or turn it off with -1.
void HuCharTexAnimStart(s16 modelId, s16 variant, s16 chr, s16 anim) {
    HmfAnimPlayer *p;

    if (HuTexAnimCharSlot[chr][variant] != 0xFF) {
        if (anim == -1) {
            HmfAnimHide(HmfModelData[modelId].hmf);
        } else {
            HmfAnimShow(HmfModelData[modelId].hmf);
            p = &HmfAnimTbl[HuTexAnimCharSlot[chr][variant]];
            p->dataNo = anim;
            p->bankNo = 0;
            p->attr = 0;
            p->time = 0;
            p->frameNo = 0;
        }
    }
}

// Load sprite animation data. Returns its index.
s16 HuSprAnimDataLoad(s32 id) {
    void *data = DataRead(id);
    s16 ret = HuAnimDataRead(data);

    DataClose(data);
    return ret;
}

// Change flags of a character's texture animation.
void HuCharTexAnimAttrChange(s16 variant, s16 chr, u8 clearBits, u8 setBits) {
    HmfAnimFlagSet(HuTexAnimCharSlot[chr][variant], clearBits, setBits);
}

// File number of a character's face animation, from the second table.
s32 HuCharFaceDataNo2Get(s16 player, s16 type, s16 index) {
    return (HuCharFaceDirTbl[player] << 16) | HuCharFaceFile2Tbl[index * 3 + type];
}

const char HuCharStr_c164m_0_DEF[] = "c164m_0_DEF";
const char HuCharStr_c162n_0_DEF[] = "c162n_0_DEF";
const char HuCharStr_c161n_0_DEF[] = "c161n_0_DEF";
const char HuCharStr_c160n_0_DEF[] = "c160n_0_DEF";
const char HuCharStr_c103m_0_DEF[] = "c103m_0_DEF";
const char HuCharStrNone[] = "";
