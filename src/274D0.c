/*
 * Three parts: the lights of the 3D scene (HmfLight), the heap functions HuMem with tags and delayed
 * freeing, and the model manager (Hu3D), which creates, moves, animates and draws the models.
 *
 * Mario Party 3: src/hmflight.c, src/mallocblock.c and src/hmfman.c.
 */
#include "common.h"
#include "types.h"
#include "game/board.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "engine/debug.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "gcc/string.h"

#define PACK_FILL_COLOR(r, g, b, a) (GPACK_RGBA5551(r, g, b, a) << 0x10) | GPACK_RGBA5551(r, g, b, a)

extern u16 Hu3DSortNumTbl[];
extern HuCamMtxs *Hu3DCamMtxP;
extern u16 Hu3DLayerModelTbl[][128];
extern u8 Hu3DBGColorR;
extern u8 Hu3DBGColorG;
extern u8 Hu3DBGColorB;
extern Gfx Hu3DClearInitDL[];
extern Gfx Hu3DZBufClearDL[];
extern Gfx Hu3DBGClearDL[];
extern void (*Hu3DLayerHookTbl[2])(Gfx **gfx, HuCamMtxs *mtxs, s16 camNo);
extern HmfData Hu3DMotionHmf; // model data for a motion file that is loaded on its own
extern Gfx Hu3DCamInitDL[];

Gfx *Hu3DLayerDraw(Gfx *taskStart, s16 layer, u16 cameraMask);
void Hu3DObjVtxBlend(HmfData *hmf, HmfData *other, f32 t, s16 idx0, s16 idx1, s32 all);
void Hu3DExplodeSimple(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void Hu3DExplodeScatter(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void Hu3DExplodeSpin(HmfData *hmf, f32 progress, f32 distance, s32 first, u16 num);
void Hu3DFogClear(void);
void Hu3DModelLodUpdate(s16 modelId);
void Hu3DModelTexAnimSync(HmfModel *model);

// Allocates the light work and sets eight gray default lights.
void HmfLightInit(void) {
    s16 i;

    if (Hu3DLightWork == NULL) {
        Hu3DLightWork = HuMemAlloc(sizeof(HmfLightWork));
    }
    for (i = 0; i < 8; i++) {
        Hu3DLightWork->params[i].stat = 0;
        Hu3DLightWork->params[i].r =
            Hu3DLightWork->params[i].g =
                Hu3DLightWork->params[i].b = 0x40;
        Hu3DLightWork->params[i].dirX =
            Hu3DLightWork->params[i].dirY = 0;
        Hu3DLightWork->params[i].dirZ = 100;
    }
    Hu3DLightWork->maxNo = 1;
}

// Does nothing.
void func_80026994_27594(void) {
}

// Fills a camera's light list. Lights with stat & 1 have their direction turned into view space.
void HmfLightExec(s16 camNo) {
    s16 i;

    Hu3DLightP = Hu3DLightWork->lights[Hu3DBufNo][camNo];
    for (i = 0; i < Hu3DLightWork->maxNo + 1; i++) {
        Light *light = &Hu3DLightP[i];

        light->l.col[0] = light->l.colc[0] = Hu3DLightWork->params[i].r;
        light->l.col[1] = light->l.colc[1] = Hu3DLightWork->params[i].g;
        light->l.col[2] = light->l.colc[2] = Hu3DLightWork->params[i].b;
        if (Hu3DLightWork->params[i].stat & 1) {
            f32 viewMtx[4][4];
            f32 x = Hu3DLightWork->params[i].dirX;
            f32 y = Hu3DLightWork->params[i].dirY;
            f32 z = Hu3DLightWork->params[i].dirZ;
            f32 viewX;
            f32 viewY;
            f32 viewZ;
            f32 len;

            guMtxL2F(viewMtx, &Hu3DCamMtxP->lookAtMtx);
            viewX = x * viewMtx[0][0] + y * viewMtx[1][0] + z * viewMtx[2][0];
            viewY = x * viewMtx[0][1] + y * viewMtx[1][1] + z * viewMtx[2][1];
            viewZ = x * viewMtx[0][2] + y * viewMtx[1][2] + z * viewMtx[2][2];
            len = viewX * viewX + viewY * viewY + viewZ * viewZ;
            len = kmc_sqrtf(len);
            light->l.dir[0] = (viewX / len) * 120.0f;
            light->l.dir[1] = (viewY / len) * 120.0f;
            light->l.dir[2] = (viewZ / len) * 120.0f;
        } else {
            light->l.dir[0] = Hu3DLightWork->params[i].dirX;
            light->l.dir[1] = Hu3DLightWork->params[i].dirY;
            light->l.dir[2] = Hu3DLightWork->params[i].dirZ;
        }
    }
}

// Writes the light colors into camera 0's list.
void HmfLightReset(void) {
    s16 i;

    Hu3DLightP = Hu3DLightWork->lights[Hu3DBufNo][0];
    for (i = 0; i < Hu3DLightWork->maxNo + 1; i++) {
        Hu3DLightP[i].l.col[0] = Hu3DLightP[i].l.colc[0] = Hu3DLightWork->params[i].r;
        Hu3DLightP[i].l.col[1] = Hu3DLightP[i].l.colc[1] = Hu3DLightWork->params[i].g;
        Hu3DLightP[i].l.col[2] = Hu3DLightP[i].l.colc[2] = Hu3DLightWork->params[i].b;
    }
}

// Sets the number of directional lights (7 at most).
void HmfLightMaxSet(s16 num) {
    if (num >= 8) {
        num = 7;
    }
    Hu3DLightWork->maxNo = num;
}

// Clears then sets status bits of a light.
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set) {
    if (Hu3DLightWork->maxNo >= lightNo) {
        Hu3DLightWork->params[lightNo].stat &= ~clear;
        Hu3DLightWork->params[lightNo].stat |= set;
    }
}

// Sets a light's color.
void HmfLightColorSet(s16 lightNo, u8 r, u8 g, u8 b) {
    if (Hu3DLightWork->maxNo >= lightNo) {
        Hu3DLightWork->params[lightNo].r = r;
        Hu3DLightWork->params[lightNo].g = g;
        Hu3DLightWork->params[lightNo].b = b;
    }
}

// Sets a light's direction, scaled to length 120.
void HmfLightDirSet(s16 lightNo, f32 x, f32 y, f32 z) {
    if (Hu3DLightWork->maxNo >= lightNo) {
        f32 len = x * x + y * y + z * z;

        len = kmc_sqrtf(len);
        Hu3DLightWork->params[lightNo].dirX = (x / len) * 120.0f;
        Hu3DLightWork->params[lightNo].dirY = (y / len) * 120.0f;
        Hu3DLightWork->params[lightNo].dirZ = (z / len) * 120.0f;
    }
}

// Sets up the direction and color of one light that belongs to a model.
void HmfLightLocalExec(HmfLightData *modelLight) {
    Light *light = &modelLight->light[Hu3DBufNo];

    light->l.col[0] = light->l.colc[0] = modelLight->r;
    light->l.col[1] = light->l.colc[1] = modelLight->g;
    light->l.col[2] = light->l.colc[2] = modelLight->b;
    if (modelLight->stat & 1) {
        f32 viewMtx[4][4];
        f32 x = modelLight->dirX;
        f32 y = modelLight->dirY;
        f32 z = modelLight->dirZ;
        f32 viewX;
        f32 viewY;
        f32 viewZ;
        f32 len;

        guMtxL2F(viewMtx, &Hu3DCamMtxP->lookAtMtx);
        viewX = x * viewMtx[0][0] + y * viewMtx[1][0] + z * viewMtx[2][0];
        viewY = x * viewMtx[0][1] + y * viewMtx[1][1] + z * viewMtx[2][1];
        viewZ = x * viewMtx[0][2] + y * viewMtx[1][2] + z * viewMtx[2][2];
        len = viewX * viewX + viewY * viewY + viewZ * viewZ;
        len = kmc_sqrtf(len);
        light->l.dir[0] = (viewX / len) * 120.0f;
        light->l.dir[1] = (viewY / len) * 120.0f;
        light->l.dir[2] = (viewZ / len) * 120.0f;
    } else {
        light->l.dir[0] = modelLight->dirX;
        light->l.dir[1] = modelLight->dirY;
        light->l.dir[2] = modelLight->dirZ;
    }
}

// Set the low level malloc and free functions and create the sentinel of the block list, freeing the old blocks first if the heap is marked dirty.
void HuMemInit(HuAllocFunc malloc, HuFreeFunc free) {
    HuMallocHeader *newBlock;

    gMallocFunc = malloc;
    gFreeFunc = free;

    if (gHuMemIsDirty) {
        HuMemFreeAll();
    }

    newBlock = gMallocFunc(sizeof(HuMallocHeader));
    gLastMallocBlock = newBlock;
    gFirstMallocBlock = newBlock;

    newBlock->data = NULL;
    newBlock->tag = TAG_DELAYED_FREE;
    newBlock->prev = newBlock;
    newBlock->next = newBlock;

    HuMemDelayedFreeNum = 0;
}

// Allocate a block with tag 0.
void *HuMemAlloc(s32 size) {
    return HuMemAllocTag(size, 0);
}

// Allocate a block with a tag and link it into the block list. The block header sits after the data.
void *HuMemAllocTag(s32 size, s16 tag) {
    s32 alignedSize;
    void *data;
    HuMallocHeader *firstBlk;
    HuMallocHeader *newBlk;

    alignedSize = (size + 7) & ~7;
    data = gMallocFunc(alignedSize + sizeof(HuMallocHeader));
    newBlk = (HuMallocHeader *)((s32)data + alignedSize);

    firstBlk = gFirstMallocBlock;

    newBlk->prev = firstBlk;
    newBlk->next = firstBlk->next;
    firstBlk->next->prev = newBlk;
    firstBlk->next = newBlk;

    newBlk->tag = tag;
    newBlk->size = alignedSize;
    newBlk->data = data;
    newBlk->creationFrame = Hu3DFrameCnt;

    return newBlk->data;
}

// Free the block that holds this data pointer.
void HuMemFree(void *data) {
    HuMallocHeader *block = gFirstMallocBlock->next;
    while (data != block->data) {
        block = block->next;
        if (block == gLastMallocBlock) {
            return;
        }
    }
    HuMemBlockFree(block);
}

// Unlink a block header from the list and free its memory.
void HuMemBlockFree(HuMallocHeader *block) {
    gLastFreedBlock = block;

    block->next->prev = block->prev;
    block->prev->next = block->next;

    gFreeFunc(block->data);
}

// Free every block with this tag. Delayed-free blocks are counted down instead and freed when their frame count reaches zero.
void HuMemFreeAllWithTag(s16 tag) {
    HuMallocHeader *prevBlk;
    HuMallocHeader *block;

    for (block = gFirstMallocBlock->next; block != gLastMallocBlock; block = block->next) {
        if (block->tag == tag) {
            if (block->tag != TAG_DELAYED_FREE) {
                prevBlk = block->prev;
                HuMemBlockFree(block);
                block = prevBlk;
            } else {
                if (--block->framesLeft == 0) {
                    prevBlk = block->prev;
                    HuMemBlockFree(block);
                    block = prevBlk;

                    if (--HuMemDelayedFreeNum <= 0) {
                        break;
                    }
                }
            }
        }
    }
}

// Free a block once the frames being drawn no longer use it.
void HuMemDelayedFree(void *data) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (data != block->data) {
        block = block->next;
        if (block == gLastMallocBlock) {
            return;
        }
    }

    block->tag = TAG_DELAYED_FREE;
    block->framesLeft = Hu3DBufNum + 1;

    ++HuMemDelayedFreeNum;
}

// Delayed free of every block with this tag.
void HuMemDelayedFreeAllWithTag(s16 tag) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            block->tag = TAG_DELAYED_FREE;
            block->framesLeft = Hu3DBufNum + 1;
            ++HuMemDelayedFreeNum;
        }
        block = block->next;
    }
}

// Mark the heap so that the next HuMemInit or HuMemCleanUp frees everything.
void HuMemSetDirty(void) {
    gHuMemIsDirty = TRUE;
}

// Free every block and the sentinel.
void HuMemFreeAll(void) {
    HuMallocHeader *prevBlk;
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (block != gLastMallocBlock) {
        prevBlk = block->prev;
        HuMemBlockFree(block);
        block = prevBlk->next;
    }

    gFreeFunc((void *)gLastMallocBlock);

    HuMemDelayedFreeNum = 0;
    gHuMemIsDirty = FALSE;
}

// Free everything if the heap is marked dirty, otherwise process the delayed-free blocks.
void HuMemCleanUp(void) {
    if (gHuMemIsDirty) {
        HuMemFreeAll();
    } else if (HuMemDelayedFreeNum != 0) {
        HuMemFreeAllWithTag(TAG_DELAYED_FREE);
    }
}

// Return the total size of the blocks with this tag.
s32 HuMemGetSizeTag(s16 tag) {
    HuMallocHeader *block;
    s32 size;

    block = gFirstMallocBlock->next;
    size = 0;
    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            size += block->size;
        }
        block = block->next;
    }
    return size;
}

// Return the total size of all blocks.
s32 HuMemGetSize(void) {
    HuMallocHeader *block;
    s32 size;

    block = gFirstMallocBlock->next;
    size = 0;
    while (block != gLastMallocBlock) {
        size += block->size;
        block = block->next;
    }
    return size;
}

// Change the tag of the block that holds this data pointer.
void HuMemSetTag(void *data, s16 tag) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (data != block->data) {
        block = block->next;
        if (block == gLastMallocBlock) {
            return;
        }
    }
    block->tag = tag;
}

// Return the total allocated size, and print blocks that were not there at the last check.
s32 HuMemDebugCheck(void) {
    HuMallocHeader *block;
    s16 i;
    s16 count;
    s16 j;
    s32 size;

    block = gFirstMallocBlock->next;
    size = 0;
    count = 0;
    while (block != gLastMallocBlock) {
        HuMemDebugTbl[count] = block->data;
        size += block->size;
        block = block->next;
        count++;
    }

    if ((HuMemDebugCnt != 0) && (HuMemDebugCnt != count)) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < HuMemDebugCnt; j++) {
                if (HuMemDebugPrevTbl[j] == HuMemDebugTbl[i])
                    break;
            }
            if (j == HuMemDebugCnt) {
                osSyncPrintf("%x\n", HuMemDebugTbl[i]);
            }
        }
    }

    HuMemDebugCnt = count;
    for (i = 0; i < count; i++) {
        HuMemDebugPrevTbl[i] = HuMemDebugTbl[i];
    }
    return size;
}

// Start the model manager: graphics setup, then an empty model table.
void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum) {
    s16 modelId;

    Hu3DGfxInit(allocFunc, freeFunc, vtxBufNum, gfxBufNum, mtxBufNum, frameNum);
    Hu3DMotionInit();
    HmfModelData = HuMemAlloc(HU3D_MODEL_MAX * sizeof(HmfModel));
    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        HmfModelData[modelId].hmf = NULL;
    }
    Hu3DFrameBufferSwap();
    Hu3DFrameCnt = 0;
    Hu3DModelFrameCnt = 0;
    Hu3DInitF = 1;
    HmfPauseF = 0;
    Hu3DBGColorF = 1;
    Hu3DLayerHookTbl[0] = Hu3DLayerHookTbl[1] = NULL;
}

// Load model data into a free slot. Returns the model id, or -1 if the table is full. Data starting "MT" is motion data rather than geometry.
s16 Hu3DModelCreate(u8 *data, u32 attr) {
    HmfModel *modelP;
    HmfData *hmf;
    void *motData;
    s16 modelId;
    s16 objIdx;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    Hu3DModelMemTag = HU3D_MODEL_TAG(modelId);
    Hu3DMallocTag = HU3D_MODEL_TAG(modelId) + 1;
    modelP = &HmfModelData[modelId];
    modelP->vtxAnmNo = 0xFF;
    hmf = modelP->hmf = HuMemAlloc(sizeof(HmfData));
    hmf->memTag = Hu3DModelMemTag;
    if (data[0] == 'M' && data[1] == 'T') {
        hmf->srcVtxNum = 0;
        hmf->texAttrs = 0;
        hmf->gridData = 0;
        hmf->texAnimNo = 0;
        if (data[2] == 'N' && data[3] == 'X') {
            modelP->motionNo = Hu3DMotionFileEntry(data);
            attr &= ~(HU3D_ATTR_FREE_SRC | HU3D_ATTR_STATIC);
        } else {
            motData = data + 8;
            if (data[8] == 'M') {
                if (data[9] == 'T' && data[10] == 'N' && data[11] == 'X') {
                    modelP->motionNo = Hu3DMotionFileEntry(motData);
                    attr &= ~(HU3D_ATTR_FREE_SRC | HU3D_ATTR_STATIC);
                    motData = HmfChunkNext(data + 12);
                } else {
                    modelP->motionNo = 0xFF;
                }
            } else {
                modelP->motionNo = 0xFF;
            }
            modelP->vtxAnmNo = HuVtxAnmCreate(data, motData);
        }
    } else {
        Hmfload(hmf, data, attr);
        if (hmf->gridData != 0) {
            HuMemSetTag(hmf->srcVtx, Hu3DMallocTag);
            modelP->gridNo = Hu3DGridCreate(modelId);
        } else {
            modelP->gridNo = -1;
        }
        hmf->sortNo = HU3D_ATTR_UCODE(attr);
        modelP->attr = attr;
        modelP->motionNo = Hu3DMotionEntry(data, hmf);
        if (modelP->motionNo != 0xFF && hmf->srcVtxNum == 0) {
            HmfFree(hmf);
        }
    }
    if (hmf->srcVtxNum == 0) {
        attr |= HU3D_ATTR_DISPOFF;
    }
    modelP->attr = attr;
    if (attr & HU3D_ATTR_FREE_FILE) {
        gFreeFunc(data);
    }
    if (attr & HU3D_ATTR_STATIC) {
        Hu3DModelAttrCur = modelP->attr;
        Hu3DModelBuild(hmf);
    }
    hmf->linkNum = 1;
    if (attr & HU3D_ATTR_FREE_SRC) {
        for (objIdx = 0; objIdx < hmf->objNum; objIdx++) {
            if (hmf->objs[objIdx].attr & HMF_OBJATTR_HILITE) {
                break;
            }
        }
        if (objIdx == hmf->objNum) {
            HuMemFreeAllWithTag(Hu3DModelMemTag);
        }
    }
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart =
                            modelP->layerMotionTime =
                                modelP->layerMotionAttr =
                                    modelP->layerMotionStart = 0;
    modelP->layerMotionSpeed = 1.0f;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->layerMotionNo = -1;
    modelP->nextMotionNo = -1;
    modelP->lodModelNo = -1;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->cameraMask = -1;
    modelP->layer = 0;
    modelP->light = 0;
    modelP->hookData = 0;
    HuMtxIdentF(modelP->mtx);
    return modelId;
}

// Make another slot that shares the geometry of linkMdlId, with its own transform.
s32 Hu3DModelLink(s16 linkMdlId) {
    HmfModel *modelP;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    modelP = &HmfModelData[modelId];
    modelP->hmf = HmfModelData[linkMdlId].hmf;
    modelP->attr = HmfModelData[linkMdlId].attr;
    modelP->layer = HmfModelData[linkMdlId].layer;
    modelP->gridNo = HmfModelData[linkMdlId].gridNo;
    modelP->motionNo = HmfModelData[linkMdlId].motionNo;
    modelP->hmf->linkNum++;
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart =
                            modelP->layerMotionTime =
                                modelP->layerMotionAttr =
                                    modelP->layerMotionStart = 0;
    modelP->layerMotionSpeed = 1.0f;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->layerMotionNo = -1;
    modelP->nextMotionNo = -1;
    modelP->lodModelNo = -1;
    modelP->vtxAnmNo = -1;
    modelP->light = 0;
    modelP->hookData = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    modelP->cameraMask = -1;
    HuMtxIdentF(modelP->mtx);
    return modelId;
}

// Make a model around a display list, or with no geometry for a draw hook. mode is the draw layer. HU3D_LAYER_SORT builds one object so it can be transformed.
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode) {
    HmfModel *modelP;
    HmfData *hmf;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    Hu3DModelMemTag = HU3D_MODEL_TAG(modelId);
    Hu3DMallocTag = HU3D_MODEL_TAG(modelId) + 1;
    modelP = &HmfModelData[modelId];
    hmf = modelP->hmf = HuMemAllocTag(sizeof(HmfData), Hu3DMallocTag);
    hmf->memTag = Hu3DModelMemTag;
    hmf->dispList = dl;
    hmf->linkNum = 1;
    hmf->sortNo = HU3D_ATTR_UCODE((u32)attr);
    modelP->drawHook = 0;
    modelP->hmf->colorMotion = NULL;
    modelP->vtxAnmNo = 0xFF;
    modelP->attr = attr | HU3D_ATTR_STATIC;
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart = 0;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->nextMotionNo = -1;
    modelP->motionNo = -1;
    modelP->lodModelNo = -1;
    modelP->light = 0;
    modelP->hookData = 0;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0.0f;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0.0f;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1.0f;
    switch (mode & HU3D_LAYER_MASK) {
        case HU3D_LAYER_SORT:
            HuMtxIdentF(modelP->mtx);
            hmf->dispList = HuMemAllocTag(sizeof(Gfx *), Hu3DMallocTag);
            hmf->dispList[0] = dl;
            hmf->objs = HuMemAllocTag(sizeof(HmfObjData), Hu3DMallocTag);
            hmf->objNum = 1;
            hmf->srcVtxNum = 1;
            hmf->gridData = 0;
            hmf->texAnimNo = NULL;
            hmf->objs->attr = 0;
            hmf->objs->tpLvl = -1;
            hmf->objs->firstTex = -1;
            hmf->objs->lastTex = 0;
            hmf->shapes = 0;
            hmf->drawnF = 0;
            hmf->rotApply = Hu3DMtxRotApply;
            hmf->rotMake = HuMtxRotXYZF;
            hmf->objs->minX = hmf->objs->minY = hmf->objs->minZ = -0x8000;
            hmf->objs->maxX = hmf->objs->maxY = hmf->objs->maxZ = -0x8000;
        case HU3D_LAYER_BACK:
        case HU3D_LAYER_FRONT:
            modelP->cameraMask = -1;
            break;
        case HU3D_LAYER_SCREEN:
            modelP->cameraMask = 0;
            break;
    }
    modelP->layer = mode | 1;
    return modelId;
}

// Link a model and set its type and layer bits.
s16 Hu3DModelLinkLayer(s16 linkMdlId, s8 typeBits) {
    s16 idx = Hu3DModelLink(linkMdlId);

    if (idx < 0) {
        return -1;
    }
    HmfModelData[idx].layer = typeBits;
    return idx;
}

// Change the draw layer. HU3D_LAYER_SCREEN is drawn once after all cameras, so its camera mask is 0.
void Hu3DModelLayerSet(s16 id, u8 layerBits) {
    HmfModel *model = &HmfModelData[id];

    u8 flags = (model->layer & (u8)~HU3D_LAYER_MASK) | 1;

    model->layer = layerBits | flags;
    if (layerBits == HU3D_LAYER_SCREEN) {
        model->cameraMask = 0;
    } else {
        model->cameraMask = 0xFF;
    }
}

// Make a model that calls hook to add its own drawing commands.
s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode) {
    s16 idx = Hu3DDisplayListModelCreate(attr, NULL, mode);
    HmfModel *model = &HmfModelData[idx];

    model->drawHook = hook;
    return idx;
}

// Delete a model. Shared data is freed only when its last user goes.
void Hu3DModelKill(s16 id) {
    HmfData *hmf;
    s16 i;

    if (HmfModelData[id].hmf == NULL) {
        return;
    }
    if (HmfModelData[id].lodModelNo != 0xFF && HmfModelData[id].lodDistance != 0.0f) {
        hmf = HmfModelData[id].lodHmf;
    } else {
        hmf = HmfModelData[id].hmf;
    }
    HmfModelData[id].hmf = NULL;
    if (HmfModelData[id].layer & 1) {
        if (--hmf->linkNum == 0) {
            HuMemDelayedFreeAllWithTag(hmf->memTag);
            HuMemDelayedFreeAllWithTag(hmf->memTag + 1);
        }
        return;
    }
    if ((u8)HmfModelData[id].layer != 0) {
        return;
    }
    if (--hmf->linkNum != 0) {
        return;
    }
    HuMemDelayedFreeAllWithTag(hmf->memTag);
    HuMemDelayedFreeAllWithTag(hmf->memTag + 1);
    HuTexRelease(hmf);
    if (hmf->gridData != 0) {
        Hu3DGridKill(HmfModelData[id].gridNo);
    }
    if (HmfModelData[id].vtxAnmNo != 0xFF) {
        HuVtxAnmKill(HmfModelData[id].vtxAnmNo);
    }
    if (hmf->texAnimNo != NULL) {
        for (i = 0; i < hmf->texAnimNum; i++) {
            HmfAnimKill(hmf->texAnimNo[i]);
        }
    }
    HuMemDelayedFree(hmf);
    if (HmfModelData[id].motionNo != 0xFF) {
        Hu3DMotionKill(HmfModelData[id].motionNo);
    }
}

// Delete every model and reset the systems that go with them.
void Hu3DModelAllKill(void) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (HmfModelData[i].hmf != NULL) {
            Hu3DModelKill(i);
        }
    }
    HuTexKillAll();
    HmfAnimKillAll();
    HuVtxAnmKillAll();
    Hu3DGridKillAll();
    Hu3DMotionAllKill();
    Hu3DFogClear();
    Hu3DLayerHookTbl[0] = Hu3DLayerHookTbl[1] = NULL;
}

// Draw one frame: for each camera, place and animate every visible model and build its display list. Then advance motion times and add the wipe and debug text.
void Hu3DExec(OSMesgQueue *doneQueue, u16 frames) {
    f32 mtx[4][4];
    f32 scaleMtx[4][4];
    f32 mf[4][4];
    HmfModel *model;
    HmfData *hmf;
    Gfx *gfx;
    Gfx *gfx2;
    Gfx *dl;
    s16 i;
    s16 mask;
    HmfSortNode **nodes;
    s16 sample;
    s16 type;
    u8 linkIdx;
    u8 objIdx;

    nodes = Hu3DSortList;
    mask = 1;
    gfx = NULL;
    if (Hu3DInitF != 0) {
        gSPEndDisplayList(gMainGfxPos++);
        Hu3DSortNumTbl[0] = Hu3DSortNumTbl[1] = Hu3DSortNumTbl[2] = Hu3DSortNumTbl[3] = 0;
        for (i = 0; i < HU3D_MODEL_MAX; i++) {
            model = &HmfModelData[i];
            if (model->hmf != NULL && !(model->attr & HU3D_ATTR_DISPOFF) && (u8)model->layer != 0) {
                type = 0;
                // Sort the models that were made from a display list or a hook by layer.
                switch ((u8)model->layer & HU3D_LAYER_MASK) {
                    case HU3D_LAYER_SCREEN:
                        type++;
                    case HU3D_LAYER_SORT:
                        type++;
                    case HU3D_LAYER_FRONT:
                        type++;
                    case HU3D_LAYER_BACK:
                        Hu3DLayerModelTbl[type][Hu3DSortNumTbl[type]] = i;
                        Hu3DSortNumTbl[type]++;
                        break;
                }
            }
        }
        dl = Hu3DGfxStart;
        Hu3DCameraNo = Hu3DSortCameraNo = 0;
        for (; Hu3DCameraNo < Hu3DCamNum; Hu3DCameraNo++) {
            if (dl == NULL) {
                gfx = Hu3DLayerDraw(gfx, 1, mask);
                gDPFullSync(gMainGfxPos++);
                gSPEndDisplayList(gMainGfxPos++);
                HuGfxTaskQueue(gfx, Hu3DSortCameraNo, 0, NULL, 0);
            }
            Hu3DSortListInit();
            Hu3DCameraCur = &gCameraList[Hu3DCameraNo];
            Hu3DCamMtxP = &Hu3DCameraCur->mtxs[Hu3DCamBufNo];
            gfx = gMainGfxPos;
            Hu3DCamDisplayListSet(Hu3DCameraNo, &gMainGfxPos);
            Hu3DCamScissorApply(Hu3DCameraNo, &gMainGfxPos);
            mask = 1 << Hu3DCameraNo;
            gSPDisplayList(gMainGfxPos++, Hu3DCamInitDL);
            gSPEndDisplayList(gMainGfxPos++);
            gfx2 = gMainGfxPos;
            if (dl != NULL) {
                gSPDisplayList(gMainGfxPos++, dl);
            }
            Hu3DCamScissorApply(Hu3DCameraNo, &gMainGfxPos);
            if (Hu3DCameraCur->preDrawHook != NULL) {
                Hu3DCameraCur->preDrawHook(Hu3DCameraNo);
            }
            if (Hu3DLayerHookTbl[0] != NULL) {
                Hu3DLayerHookTbl[0](&gMainGfxPos, Hu3DCamMtxP, Hu3DCameraNo);
            }
            if (Hu3DLayerHookTbl[1] != NULL) {
                Hu3DLayerHookTbl[1](&gMainGfxPos, Hu3DCamMtxP, Hu3DCameraNo);
            }
            gfx2 = Hu3DLayerDraw(gfx2, 0, mask);
            gSPEndDisplayList(gMainGfxPos++);
            sample = HuProfGfxSampleStart(0, 200, 0);
            for (i = 0; i < HU3D_MODEL_MAX; i++) {
                model = &HmfModelData[i];
                if (model->hmf == NULL) {
                    continue;
                }
                hmf = model->hmf;
                if (Hu3DCameraNo == 0) {
                    hmf->drawNum = 0;
                }
                if ((model->attr & HU3D_ATTR_DISPOFF) || !(model->cameraMask & mask)) {
                    continue;
                }
                if ((u8)model->layer != 0 && ((u8)model->layer & HU3D_LAYER_MASK) != HU3D_LAYER_SORT) {
                    continue;
                }
                // The camera's own way to draw this model.
                if (hmf->gridData != 0 && Hu3DCameraCur->modelHook != NULL) {
                    Hu3DCameraCur->modelHook(Hu3DCameraCur->modelHookData, model);
                    continue;
                }
                // A simpler model takes over far away.
                if (model->lodModelNo != 0xFF) {
                    Hu3DModelLodUpdate(i);
                }
                hmf->drawnF = 1;
                hmf->layer = model->layer;
                Hu3DModelAttrCur = model->attr;
                if (!(model->attr & HU3D_ATTR_NOCAMERA)) {
                    guMtxL2F(mf, &Hu3DCamMtxP->lookAtMtx);
                    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
                        Hu3DMtxTransApply(mf, model->pos.x, model->pos.y, model->pos.z);
                    }
                    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
                        Hu3DMtxRotApply(mf, model->rot.x, model->rot.y, model->rot.z);
                    }
                    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
                        Hu3DMtxScaleApply(mf, model->scale.x, model->scale.y, model->scale.z);
                        scaleMtx[0][0] = model->scale.x;
                        scaleMtx[1][1] = model->scale.y;
                        scaleMtx[2][2] = model->scale.z;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        HuMtxIdentF(scaleMtx);
                    }
                    Hu3DMtxCat(model->mtx, mf, mtx);
                } else {
                    Hu3DMtxCopy(mtx, model->mtx);
                    if (model->pos.x != 0.0f || model->pos.y != 0.0f || model->pos.z != 0.0f) {
                        Hu3DMtxTransApply(mtx, model->pos.x, model->pos.y, model->pos.z);
                    }
                    if (model->rot.x != 0.0f || model->rot.y != 0.0f || model->rot.z != 0.0f) {
                        Hu3DMtxRotApply(mtx, model->rot.x, model->rot.y, model->rot.z);
                    }
                    if (model->scale.x != 1.0f || model->scale.y != 1.0f || model->scale.z != 1.0f) {
                        Hu3DMtxScaleApply(mtx, model->scale.x, model->scale.y, model->scale.z);
                        scaleMtx[0][0] = model->scale.x;
                        scaleMtx[1][1] = model->scale.y;
                        scaleMtx[2][2] = model->scale.z;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        HuMtxIdentF(scaleMtx);
                    }
                }
                hmf->light = model->light;
                if (model->light != NULL) {
                    HmfLightLocalExec(model->light);
                }
                if (model->motionNo != 0xFF) {
                    hmf->motion = &Hu3DMotionData[model->motionNo];
                    hmf->motionTime = model->motionTime;
                    if (model->layerMotionNo != 0xFF) {
                        hmf->layerMotion = &Hu3DMotionData[model->layerMotionNo];
                        hmf->layerMotionTime = model->layerMotionTime;
                    } else {
                        hmf->layerMotion = NULL;
                    }
                    if (model->nextMotionNo != 0xFF) {
                        if (model->blendLength != 0) {
                            hmf->nextMotion = &Hu3DMotionData[model->nextMotionNo];
                            hmf->nextMotionTime = model->nextMotionTime;
                            hmf->blendRate = (f32)model->blendTime / (f32)model->blendLength;
                            if (HmfPauseF == 0) {
                                model->blendTime += frames;
                            }
                            // The blend is over: the next motion is the motion now.
                            if (model->blendTime >= model->blendLength) {
                                model->motionNo = model->nextMotionNo;
                                model->motionTime = model->nextMotionTime;
                                model->motionAttr = model->nextMotionAttr;
                                model->motionStart = model->nextMotionStart;
                                model->nextMotionNo = 0xFF;
                            }
                        } else {
                            hmf->nextMotion = NULL;
                        }
                    } else {
                        hmf->nextMotion = NULL;
                    }
                } else {
                    hmf->motion = hmf->nextMotion = hmf->layerMotion = NULL;
                }
                // Attached to a part of another model: take that part's matrix.
                if (Hu3DModelAttrCur & HU3D_ATTR_HOOK) {
                    linkIdx = model->hookHmf->sortNo;
                    objIdx = model->hookObjNo;
                    HuMtxL2F(mtx, Hu3DSortEntryTbl[nodes[linkIdx][model->hookHmf->objs[objIdx].sortNo].idx].mtx);
                }
                Hu3DModelDraw(hmf, mtx, scaleMtx);
                hmf->drawNum++;
                if (model->vtxAnmNo != 0xFF || hmf->shapes != 0) {
                    HuVtxAnmExec(model, model->motionTime);
                }
                if (hmf->colorMotion != NULL) {
                    Hu3DMotionColorExec(hmf);
                }
                if (hmf->texAnimNo != NULL) {
                    Hu3DModelTexAnimSync(model);
                }
            }
            HuProfGfxSampleEnd(sample);
            gfx = Hu3DSortListDraw(Hu3DCameraNo, gfx, gfx2);
            dl = NULL;
            if (Hu3DCameraCur->postDrawHook != NULL) {
                Hu3DCameraCur->postDrawHook(Hu3DCameraNo);
            }
        }
        for (i = 0; i < HU3D_MODEL_MAX; i++) {
            model = &HmfModelData[i];
            if (model->hmf == NULL || (model->attr & HU3D_ATTR_DISPOFF)) {
                continue;
            }
            if (HmfPauseF != 0) {
                if (!(model->attr & HU3D_ATTR_NOPAUSE) || model->motionNo == 0xFF) {
                    continue;
                }
                Hu3DMotionNext(model, frames);
            } else {
                if (model->motionNo == 0xFF) {
                    continue;
                }
                Hu3DMotionNext(model, frames);
            }
            if (model->hmf->colorMotion != NULL && (u8)model->layer == 0) {
                model->hmf->colorMotion->time = model->motionTime;
            }
        }
        if (HmfPauseF == 0) {
            HmfAnimExec(frames);
        }
        gfx = Hu3DLayerDraw(gfx, 1, mask);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gfx = Hu3DLayerDraw(gfx, 3, 0);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        WipeExecAlways(&gMainGfxPos);
        gMainGfxPos = pfDrawFonts(gMainGfxPos);
        gDPFullSync(gMainGfxPos++);
        gSPEndDisplayList(gMainGfxPos++);
        HuGfxTaskQueue(gfx, Hu3DSortCameraNo, 1, doneQueue, GFX_MESG_FRAME_DONE);
        Hu3DDrawCnt++;
    }
}

// Add the models of one draw layer that the camera mask can see. A mask of 0 takes them all. Ends the graphics task first when a model needs another task type.
Gfx *Hu3DLayerDraw(Gfx *taskStart, s16 layer, u16 cameraMask) {
    s16 i;

    for (i = 0; i < Hu3DSortNumTbl[layer]; i++) {
        HmfModel *model = &HmfModelData[Hu3DLayerModelTbl[layer][i]];

        if (!(model->cameraMask & cameraMask) && cameraMask != 0) {
            continue;
        }
        Hu3DLayerModelCur = Hu3DLayerModelTbl[layer][i];
        if (model->hmf->sortNo != Hu3DSortCameraNo) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(taskStart, Hu3DSortCameraNo, 0, NULL, 0);
            Hu3DSortCameraNo = model->hmf->sortNo;
            taskStart = gMainGfxPos;
        }
        if (model->drawHook != NULL) {
            model->drawHook(&gMainGfxPos, (s32)Hu3DCamMtxP, (s32)Hu3DCameraCur);
        } else if (model->hmf->dispList != NULL) {
            gSPDisplayList(gMainGfxPos++, model->hmf->dispList);
        }
    }
    return taskStart;
}

// Forget all models and cameras without freeing them one by one.
void Hu3DReset(void) {
    s16 i;

    HuMemSetDirty();
    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModelData[i].hmf = NULL;
    }
    gCameraList = NULL;
    Hu3DCamNum = 0;
    Hu3DBufNo = 0;
    Hu3DInitF = 0;
}

// Clear the depth buffer and set up the color buffer for a new frame.
void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer) {
    gSPSegment(gMainGfxPos++, 0x00, 0x00000000);
    gSPDisplayList(gMainGfxPos++, Hu3DClearInitDL);
    gDPSetDepthImage(gMainGfxPos++, depthBuffer);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, depthBuffer);
    gSPDisplayList(gMainGfxPos++, Hu3DZBufClearDL);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, colorBuffer);
    if (Hu3DBGColorF != 0) {
        gDPSetFillColor(gMainGfxPos++, PACK_FILL_COLOR(Hu3DBGColorR, Hu3DBGColorG, Hu3DBGColorB, 1));
        gSPDisplayList(gMainGfxPos++, Hu3DBGClearDL);
    }
}

// Sets whether the screen is filled with the background color at the start of each frame.
void Hu3DBackClearSet(u8 index) {
    Hu3DBGColorF = index;
}

// Set a model position.
void Hu3DModelPosSet(s16 idx, f32 x, f32 y, f32 z) {
    if (HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].pos.x = x;
        HmfModelData[idx].pos.y = y;
        HmfModelData[idx].pos.z = z;
    }
}

// Read a model position.
void Hu3DModelPosGet(s16 idx, Vec *pos) {
    pos->x = HmfModelData[idx].pos.x;
    pos->y = HmfModelData[idx].pos.y;
    pos->z = HmfModelData[idx].pos.z;
}

// Set a model rotation.
void Hu3DModelRotSet(s16 idx, f32 x, f32 y, f32 z) {
    if (HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].rot.x = x;
        HmfModelData[idx].rot.y = y;
        HmfModelData[idx].rot.z = z;
    }
}

// Set a model scale.
void Hu3DModelScaleSet(s16 idx, f32 x, f32 y, f32 z) {
    if (HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].scale.x = x;
        HmfModelData[idx].scale.y = y;
        HmfModelData[idx].scale.z = z;
    }
}

// Change attribute bits on every model.
void Hu3DModelAllAttrChange(s16 mask, s32 attr) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModel *model = &HmfModelData[i];

        if (model->hmf != NULL) {
            model->attr = attr | (model->attr & ~mask);
        }
    }
}

// Clear then set attribute bits on one model.
void Hu3DModelAttrChange(s16 modelId, s32 mask, s32 attr) {
    HmfModel *model = &HmfModelData[modelId];

    if (model->hmf != NULL) {
        model->attr = attr | (model->attr & ~mask);
    }
}

// Clear then set flag bits on every object in a model. Mario Party 3: Hu3DModelObjAllAttrChange
void HmfModelObjAttrSet(s16 idx, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[idx].hmf;
    s16 i;

    for (i = 0; i < hmf->objNum; i++) {
        hmf->objs[i].attr &= ~clearBits;
        hmf->objs[i].attr |= setBits;
    }
}

// Clear then set flag bits on one object, found by name.
void Hu3DModelObjAttrChange(s16 idx, const char *objName, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[idx].hmf;
    s16 objIdx = Hu3DObjIndexGet(hmf, objName);

    if (objIdx >= 0) {
        hmf->objs[objIdx].attr &= ~clearBits;
        hmf->objs[objIdx].attr |= setBits;
    }
}

// Replaces the named object of a model with another model.
void Hu3DModelObjReplace(s16 modelId, const char *name, s16 modelId2) {
    Hu3DObjReplaceByName(HmfModelData[modelId].hmf, name, HmfModelData[modelId2].hmf);
}

// Rebuild a model's static vertices and display lists from its loaded data. If it had private vertex buffers, they are made again too.
void Hu3DModelRemakeStatic(s16 modelId) {
    Hu3DModelAttrChange(modelId, HU3D_ATTR_STATIC, HU3D_ATTR_STATIC);
    Hu3DModelAttrCur = HmfModelData[modelId].attr;
    if (Hu3DModelRebuild(HmfModelData[modelId].hmf) != 0) {
        Hu3DModelVtxBufferCopy(modelId);
    }
}

// Free the loaded coordinates and face lists, which only a rebuild needs.
s32 Hu3DModelDynamicFree(s16 modelId) {
    if (HmfModelData[modelId].hmf->drawnF != 0) {
        HuMemDelayedFreeAllWithTag(HmfModelData[modelId].hmf->memTag);
    } else {
        HuMemFreeAllWithTag(HmfModelData[modelId].hmf->memTag);
    }
}

// Play the motion that another model is using, from the start.
void Hu3DMotionCopy(s16 modelId, s16 srcId) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionNo = HmfModelData[srcId].motionNo;
    model->motionAttr = 0;
    model->motionStart = model->motionTime = 0.0f;
    model->motionSpeed = 1.0f;
    model->nextMotionNo = 0xFF;
}

// Blend to another motion over blendTime. A blend already running is finished first.
void Hu3DMotionShiftSet(s16 modelId, s16 motion, s16 start, s16 blendTime, s16 attr) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    if (model->nextMotionNo != 0xFF) {
        model->motionNo = model->nextMotionNo;
        model->motionTime = model->nextMotionTime;
        model->motionAttr = model->nextMotionAttr;
        model->motionStart = model->nextMotionStart;
    }
    model->nextMotionNo = (u8)motion;
    model->nextMotionTime = start;
    model->blendTime = (u16)0;
    model->blendLength = blendTime;
    model->nextMotionAttr = (u8)attr;
    model->nextMotionStart = 0.0f;
}

// Set the motion time, capped at the motion length.
void Hu3DMotionTimeSet(s16 modelId, f32 time) {
    HmfModel *model = &HmfModelData[modelId];
    f32 max = Hu3DMotionData[model->motionNo].length;

    if (max < time) {
        model->motionTime = max;
    } else {
        model->motionTime = time;
    }
}

// Current frame of the model's motion.
f32 Hu3DMotionTimeGet(s16 modelId) {
    return HmfModelData[modelId].motionTime;
}

// Number of frames of the model's motion.
f32 Hu3DModelMotionMaxTimeGet(s16 modelId) {
    return Hu3DMotionData[HmfModelData[modelId].motionNo].length;
}

// Time of the overlay motion, never below 0.
f32 Hu3DMotionOverlayTimeGet(s16 model) {
    if (HmfModelData[model].layerMotionTime < 0.0f) {
        return 0.0f;
    }
    return HmfModelData[model].layerMotionTime;
}

// Length of the overlay motion.
f32 Hu3DMotionOverlayMaxTimeGet(s16 modelId) {
    if (HmfModelData[modelId].layerMotionTime < 0.0f) {
        return 0.0f;
    }
    return Hu3DMotionData[HmfModelData[modelId].layerMotionNo].length;
}

// Number of the motion that the model plays.
s16 Hu3DModelMotionGet(s16 modelId) {
    return HmfModelData[modelId].motionNo;
}

// Time of the motion being blended to, or -1 if there is no blend.
f32 Hu3DMotionShiftTimeGet(s16 idx) {
    if (HmfModelData[idx].nextMotionNo == 0xFF) {
        return -1.0f;
    }
    return HmfModelData[idx].nextMotionTime;
}

// Clear then set motion attribute bits.
void Hu3DMotionAttrChange(s16 modelId, s16 mask, s16 attr) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionAttr = (model->motionAttr & ~mask) | attr;
    if (model->nextMotionNo != 0xFF) {
        model->nextMotionAttr = (model->nextMotionAttr & ~mask) | attr;
    }
}

// Set which cameras draw the model, one bit for each.
void Hu3DModelCameraSet(s16 modelId, s16 mask) {
    HmfModelData[modelId].cameraMask = mask;
}

// Which cameras draw the model.
s16 Hu3DModelCameraGet(s16 modelId) {
    return HmfModelData[modelId].cameraMask;
}

// Choose the microcode that draws the model, as attribute bits (HU3D_ATTR_UCODE_MASK).
void Hu3DModelTaskModeSet(s16 modelId, u32 attr) {
    Hu3DModelAttrChange(modelId, HU3D_ATTR_UCODE_MASK, attr);
    HmfModelData[modelId].hmf->sortNo = HU3D_ATTR_UCODE(attr);
}

// Sets the frame that the model's motion goes on from when it starts again.
void Hu3DMotionStartSet(s16 modelId, f32 start) {
    HmfModelData[modelId].motionStart = start;
}

// The same for the motion that the model changes to.
void Hu3DMotionShiftStartSet(s16 modelId, f32 start) {
    HmfModelData[modelId].nextMotionStart = start;
}

// Set the motion speed.
void Hu3DMotionSpeedSet(s16 modelId, f32 speed) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionSpeed = speed;
}

// Give a model vertex buffers of its own, one for each frame buffer, so that its vertices can be moved.
void Hu3DModelVtxBufferCopy(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < Hu3DBufNum; i++) {
        src = hmf->vtx;
        if ((Vtx_t *)hmf->vtxBuf[i] == src) {
            count = hmf->vtxNum;
            hmf->vtxBuf[i] = HuMemAllocTag(count * sizeof(Vtx_t), hmf->memTag + 1);
            dst = (Vtx_t *)hmf->vtxBuf[i];
            for (j = 0; j < count; j++) {
                *dst++ = *src++;
            }
        }
    }
}

// Blend all vertices with another model's: t of this one and 1 - t of the other.
void Hu3DModelVtxBlend(s16 idx, s16 other, f32 t) {
    HmfData *hmf = HmfModelData[idx].hmf;
    Vtx_tn *src = hmf->vtx;
    Vtx_tn *src2 = HmfModelData[other].hmf->vtx;
    Vtx_tn *dst = (Vtx_tn *)hmf->vtxBuf[Hu3DBufNo];
    s16 count;
    s16 i;

    count = hmf->vtxNum;
    for (i = 0; i < count; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
}

// Vertex blend for the object with the same name in two models.
void Hu3DModelObjVtxBlend(s16 modelId, s16 otherId, f32 t, const char *name, s32 copyRest) {
    HmfData *hmf0 = HmfModelData[modelId].hmf;
    HmfData *hmf1 = HmfModelData[otherId].hmf;
    s16 idx0 = Hu3DObjIndexGet(hmf0, name);
    s16 idx1 = Hu3DObjIndexGet(hmf1, name);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    Hu3DObjVtxBlend(hmf0, hmf1, t, idx0, idx1, copyRest);
}

// Vertex blend between a named object in each of two models.
void Hu3DModelObjVtxBlendEx(s16 modelId, s16 otherId, f32 t, const char *name0, const char *name1, s32 copyRest) {
    HmfData *hmf0 = HmfModelData[modelId].hmf;
    HmfData *hmf1 = HmfModelData[otherId].hmf;
    s16 idx0 = Hu3DObjIndexGet(hmf0, name0);
    s16 idx1 = Hu3DObjIndexGet(hmf1, name1);

    if (idx0 == -1 || idx1 == -1) {
        return;
    }
    Hu3DObjVtxBlend(hmf0, hmf1, t, idx0, idx1, copyRest);
}

// Blend one object's vertices. If all is set, the other vertices are copied across.
void Hu3DObjVtxBlend(HmfData *hmf, HmfData *other, f32 t, s16 idx0, s16 idx1, s32 all) {
    Vtx_tn *src;
    Vtx_tn *src2;
    Vtx_tn *dst;
    s16 start;
    s16 count;
    s16 i;

    start = 0;
    if (all) {
        src = hmf->vtx;
        dst = (Vtx_tn *)hmf->vtxBuf[Hu3DBufNo];
        start = hmf->objs[idx0].vtxStart;
        for (i = 0; i < start; i++) {
            *dst++ = *src++;
        }
    }
    src = (Vtx_tn *)hmf->vtx + hmf->objs[idx0].vtxStart;
    src2 = (Vtx_tn *)other->vtx + other->objs[idx1].vtxStart;
    dst = (Vtx_tn *)hmf->vtxBuf[Hu3DBufNo] + hmf->objs[idx0].vtxStart;
    count = hmf->objs[idx0].vtxNum;
    for (i = 0; i < count; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
    if (all) {
        start += count;
        count = hmf->vtxNum;
        for (i = start; i < count; i++) {
            *dst++ = *src++;
        }
    }
}

// Set a speed factor applied to all motions.
void Hu3DMotionSpeedScaleSet(s16 scale) {
    Hu3DMotSpeedScale = scale;
}

// Find the group entry (nodes or hier) that contains an object, or -1.
void *Hu3DModelObjGroupGet(s16 model, const char *name) {
    HmfData *hmf = HmfModelData[model].hmf;
    s16 obj = Hu3DObjIndexGet(hmf, name);
    s16 i;
    s16 j;
    s16 cnt;

    if (hmf->nodes != (HmfNodeData *)-1) {
        for (i = 0; i < hmf->nodeNum; i++) {
            cnt = hmf->nodes[i].childNum;
            for (j = 0; j < cnt; j++) {
                if (hmf->nodes[i].children[j] == obj) {
                    break;
                }
            }
            if (j != cnt) {
                break;
            }
        }
        if (i == hmf->nodeNum) {
            return (void *)-1;
        }
        return &hmf->nodes[i];
    }
    for (i = 0; i < hmf->hierNum; i++) {
        if (hmf->hier[i].objNo == obj) {
            break;
        }
    }
    if (i == hmf->hierNum) {
        return (void *)-1;
    }
    return &hmf->hier[i];
}

// Break a whole model into its face groups. shrink 0 to 1 shrinks each group, spread scales its center away from the origin.
void Hu3DModelExplodeSet(s16 modelId, f32 shrink, f32 spread, s32 type) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    if (hmf != NULL) {
        switch (type & 0xF) {
            case 0:
                Hu3DExplodeSimple(hmf, shrink, spread, 0, hmf->polyNum);
                break;
            case 1:
                Hu3DExplodeScatter(hmf, shrink, spread, 0, hmf->polyNum);
                break;
            case 2:
                Hu3DExplodeSpin(hmf, shrink, spread, 0, hmf->polyNum);
                break;
        }
    }
}

// Moves the groups of faces of one named object apart.
void Hu3DModelObjExplodeSet(s16 modelId, f32 shrink, f32 spread, const char *name, s32 flags) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 i;
    s16 n;
    u8 mode = flags;

    if (hmf == NULL) {
        return;
    }
    idx = Hu3DObjIndexGet(hmf, name);
    if (idx == -1) {
        return;
    }
    if (flags & 0x80) {
        src = hmf->vtx;
        dst = &hmf->vtxBuf[Hu3DBufNo]->v;
        n = (u16)hmf->vtxNum;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    switch (mode & 0xF) {
        case 0:
            Hu3DExplodeSimple(hmf, shrink, spread, hmf->objs[idx].polyStart, hmf->objs[idx].polyNum);
            break;
        case 1:
            Hu3DExplodeScatter(hmf, shrink, spread, hmf->objs[idx].polyStart, hmf->objs[idx].polyNum);
            break;
        case 2:
            Hu3DExplodeSpin(hmf, shrink, spread, hmf->objs[idx].polyStart, hmf->objs[idx].polyNum);
            break;
    }
}

// Face-group effect, type 0: shrink each group and scale its center.
void Hu3DExplodeSimple(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    HmfExplodeGroup *grp = hmf->explodeGroups + (u16)firstGroup;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - shrink;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < groupNum; i++) {
        cx = grp->x;
        cy = grp->y;
        cz = grp->z;
        ox = cx * spread;
        oy = cy * spread;
        oz = cz * spread;
        n = grp->vtxNum & 0x7F;
        p = grp->vtxNo;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->vtx + idx;
            dst = &hmf->vtxBuf[Hu3DBufNo][idx].v;
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

// Face-group effect, type 1: as type 0 with an uneven spread from a fixed table.
void Hu3DExplodeScatter(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    f32 jitter[8] = {1.0f, 0.8f, 1.1f, 1.3f, 0.5f, 1.2f, 0.9f, 1.5f};
    HmfExplodeGroup *grp = hmf->explodeGroups + (u16)firstGroup;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - shrink;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < groupNum; i++) {
        cx = grp->x;
        cy = grp->y;
        cz = grp->z;
        if (spread == 1.0f) {
            ox = cx * spread;
            oy = cy * spread;
            oz = cz * spread;
        } else {
            ox = cx * spread * jitter[i & 7];
            oy = cy * spread * jitter[i & 7];
            oz = cz * spread * jitter[i & 7];
        }
        n = grp->vtxNum & 0x7F;
        p = grp->vtxNo;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->vtx + idx;
            dst = &hmf->vtxBuf[Hu3DBufNo][idx].v;
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

// Moves groups of faces apart and turns each group as it flies. num groups starting at first are moved.
void Hu3DExplodeSpin(HmfData *hmf, f32 progress, f32 distance, s32 first, u16 num) {
    f32 jitter[8] = {1.0f, 0.8f, 1.1f, 1.3f, 0.5f, 1.2f, 0.9f, 1.5f};
    HmfExplodeGroup *grp = hmf->explodeGroups + (u16)first;
    f32 scale = 1.0f - progress;
    f32 sin = sindf(Hu3DExplodeSpinAngle);
    f32 cos = cosdf(Hu3DExplodeSpinAngle);
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 *p;
    f32 vx;
    f32 vy;
    f32 vz;
    s16 x;
    s16 y;
    s16 z;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < num; i++) {
        x = grp->x;
        y = grp->y;
        z = grp->z;
        if (distance == 1.0f) {
            dx = x * distance;
            dy = y * distance;
            dz = z * distance;
        } else {
            dx = x * distance * jitter[i & 7];
            dy = y * distance * jitter[i & 7];
            dz = z * distance * jitter[i & 7];
        }
        count = grp->vtxNum & 0x7F;
        p = grp->vtxNo;
        switch (i & 3) {
            case 0:
            case 2:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->vtx + idx;
                    dst = &hmf->vtxBuf[Hu3DBufNo][idx].v;
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = vx * scale + dx;
                    dst->ob[1] = (vy * cos + vz * sin) * scale + dy;
                    dst->ob[2] = (-vy * sin + vz * cos) * scale + dz;
                    p++;
                }
                break;
            case 1:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->vtx + idx;
                    dst = &hmf->vtxBuf[Hu3DBufNo][idx].v;
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = (vx * cos - vz * sin) * scale + dx;
                    dst->ob[1] = vy * scale + dy;
                    dst->ob[2] = (vx * sin + vz * cos) * scale + dz;
                    p++;
                }
                break;
            case 3:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->vtx + idx;
                    dst = &hmf->vtxBuf[Hu3DBufNo][idx].v;
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = (vx * cos + vy * sin) * scale + dx;
                    dst->ob[1] = (-vx * sin + vy * cos) * scale + dy;
                    dst->ob[2] = vz * scale + dz;
                    p++;
                }
                break;
        }
        grp++;
    }
}

// Make every use of one texture in the model point at another, both found by name.
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName) {
    HmfTexEntry *found = NULL;
    HmfData *hmf = HmfModelData[modelId].hmf;
    u16 hash;
    s16 i;

    hash = HmfStringHash(newName);
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash != 0 && HuTexTbl[i].nameHash == hash && strcmp(HuTexTbl[i].name, newName) == 0) {
            found = &HuTexTbl[i];
            break;
        }
    }
    hash = HmfStringHash(oldName);
    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].tex->nameHash == hash) {
            hmf->texAttrs[i].tex = found;
        }
    }
}

// Offset the texture coordinates of all vertices, wrapping at the texture size.
void Hu3DModelTexScrollSet(s16 modelId, f32 du, f32 dv, s32 w, s32 h) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    u16 ws;
    u16 hs;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    src = hmf->vtx;
    dst = &hmf->vtxBuf[Hu3DBufNo]->v;
    n = (u16)hmf->vtxNum;
    ws = w << 5;
    hs = h << 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > ws) {
        u %= ws;
    }
    if (dv * 32.0f > hs) {
        v %= hs;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

// Offset the texture coordinates of one named object.
void Hu3DModelObjTexScrollSet(s16 modelId, f32 du, f32 dv, u16 w, u16 h, const char *name, u8 reset) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    s16 i;
    s16 n;
    s16 idx;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->vtx;
        dst = &hmf->vtxBuf[Hu3DBufNo]->v;
        n = (u16)hmf->vtxNum;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    idx = Hu3DObjIndexGet(hmf, name);
    n = (u16)hmf->objs[idx].vtxNum;
    src = (Vtx_t *)hmf->vtx + hmf->objs[idx].vtxStart;
    dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[idx].vtxStart].v;
    w <<= 5;
    h <<= 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > w) {
        u %= w;
    }
    if (dv * 32.0f > h) {
        v %= h;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

// Set the vertex colors of one named object.
void Hu3DModelObjVtxColorSet(s16 modelId, const char *objName, u8 r, u8 g, u8 b, u8 reset) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->vtx;
        dst = &hmf->vtxBuf[Hu3DBufNo]->v;
        n = (u16)hmf->vtxNum;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    i = Hu3DObjIndexGet(hmf, objName);
    n = (u16)hmf->objs[i].vtxNum;
    src = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[i].vtxStart].v;
    for (i = 0; i < n; i++) {
        src->cn[0] = r;
        src->cn[1] = g;
        src->cn[2] = b;
        src++;
    }
}

// Reverse the vertex order of every face.
void Hu3DModelFaceReverse(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfObjData *obj;
    HmfObjFace *entry;
    s16 i, j, k;
    s16 n;
    u16 tmp16;
    f32 tmpf;

    for (i = 0; i < hmf->objNum; i++) {
        obj = &hmf->objs[i];
        for (j = 0; j < obj->faceNum; j++) {
            entry = &obj->faces[j];
            n = entry->vtxNum & 0x7F;
            for (k = 0; k < n / 2; k++) {
                tmp16 = entry->vtxNo[k];
                entry->vtxNo[k] = entry->vtxNo[n - k - 1];
                entry->vtxNo[n - k - 1] = tmp16;
                tmpf = entry->texS[k];
                entry->texS[k] = entry->texS[n - k - 1];
                entry->texS[n - k - 1] = tmpf;
                tmpf = entry->texT[k];
                entry->texT[k] = entry->texT[n - k - 1];
                entry->texT[n - k - 1] = tmpf;
            }
        }
    }
}

// Start an overlay motion at time 0 and speed 1.
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr) {
    HmfModel *model = &HmfModelData[modelId];

    model->layerMotionNo = motion;
    model->layerMotionStart = model->layerMotionTime = 0.0f;
    model->layerMotionAttr = attr;
    model->layerMotionSpeed = 1.0f;
}

// Takes the second motion off a model.
void Hu3DMotionOverlayClear(s16 modelId) {
    HmfModelData[modelId].layerMotionNo = 0xFF;
}

// Turn fog on with a range and color.
void Hu3DFogSet(s32 fogMin, s32 fogMax, s32 r, s32 g, u8 b) {
    Hu3DFogF = 1;
    Hu3DFogMin = fogMin;
    Hu3DFogMax = fogMax;
    Hu3DFogColR = r;
    Hu3DFogColG = g;
    Hu3DFogColB = b;
}

// Turn fog off.
void Hu3DFogClear(void) {
    Hu3DFogF = 0;
}

// Lets one model draw the data of another.
void Hu3DModelDataShare(s16 dst, s16 src) {
    HmfModelData[dst].hmf = HmfModelData[src].hmf;
}

// Choose the object of another model to attach to. Only used while HU3D_ATTR_HOOK is set.
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name) {
    HmfData *hmf = HmfModelData[parentId].hmf;
    s16 index = Hu3DObjIndexGet(hmf, name);

    HmfModelData[modelId].hookHmf = hmf;
    HmfModelData[modelId].hookObjNo = index;
}

// Set the texture for the model's reflection mapping by name.
void Hu3DModelExtraTexSet(s16 modelId, char *name) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    hmf->reflectTex = HuTexSearchByName(hmf, name);
}

// Advance the motion, blend target and overlay motion times.
void Hu3DMotionNext(HmfModel *model, u16 speed) {
    model->motionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->motionNo], model->motionAttr, model->motionTime, model->motionStart, speed * model->motionSpeed);
    if (model->nextMotionNo != 0xFF) {
        model->nextMotionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->nextMotionNo], model->nextMotionAttr, model->nextMotionTime, model->nextMotionStart, speed * model->nextMotionSpeed);
    }
    if (model->layerMotionNo != 0xFF) {
        model->layerMotionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->layerMotionNo], (u8)model->layerMotionAttr, model->layerMotionTime, model->layerMotionStart, (f32)speed * model->layerMotionSpeed);
    }
}

// Set the model's texture animations to the current motion frame.
void Hu3DModelTexAnimSync(HmfModel *model) {
    HmfData *hmf = model->hmf;
    s16 frame = model->motionTime;
    s16 i;

    for (i = 0; i < hmf->texAnimNum; i++) {
        HmfAnimFlagSet(hmf->texAnimNo[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HmfAnimTimeSet(hmf->texAnimNo[i], frame);
    }
}

// Load motion data, from a motion file or from inside a model file. Returns the motion id. HU3D_ATTR_FREE_FILE frees the data afterward.
s32 Hu3DMotionCreate(void *data, s32 flags) {
    s16 ret;

    if (((u8 *)data)[0] != 'M' || ((u8 *)data)[1] != 'T' || ((u8 *)data)[2] != 'N' || ((u8 *)data)[3] != 'X') {
        Hu3DModelMemTag = HU3D_MODEL_TAG(HU3D_MODEL_MAX);
        Hu3DMallocTag = HU3D_MODEL_TAG(HU3D_MODEL_MAX) + 1;
        Hu3DMotionHmf.memTag = HU3D_MODEL_TAG(HU3D_MODEL_MAX);
        Hmfload(&Hu3DMotionHmf, data, (s16)flags);
        ret = Hu3DMotionEntry(data, &Hu3DMotionHmf);
        HuMemFreeAllWithTag(Hu3DModelMemTag);
        HuMemFreeAllWithTag(Hu3DMallocTag);
    } else {
        ret = Hu3DMotionFileEntry(data);
    }
    if (flags & HU3D_ATTR_FREE_FILE) {
        gFreeFunc(data);
    }
    return ret;
}

// Switch to a motion at once, from time 0.
void Hu3DMotionSet(s16 modelId, s16 motion) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    model->motionNo = motion;
    model->motionAttr = 0;
    model->motionStart =
        model->motionTime = 0.0f;
    model->motionSpeed = 1.0f;
    model->nextMotionNo = 0xFF;
}

// Length of a motion.
f32 Hu3DMotionMaxTimeGet(s16 motion) {
    return Hu3DMotionData[motion].length;
}

// Set the color that the screen is cleared to.
void Hu3DBGColorSet(s32 r, s32 g, s32 b) {
    Hu3DBGColorR = (u8)r;
    Hu3DBGColorG = (u8)g;
    Hu3DBGColorB = (u8)b;
}

// Change motion attributes. flags: 1 main motion, plus 2 for the blend target and 4 for the overlay motion.
void Hu3DMotionAttrSetMulti(s16 modelId, s16 flags, s32 mask, s16 value) {
    HmfModel *model = &HmfModelData[modelId];

    if ((flags & 1) && model->motionNo != 0xFF) {
        model->motionAttr = (model->motionAttr & ~mask) | value;
        if ((flags & 2) && model->nextMotionNo != 0xFF) {
            model->nextMotionAttr = (model->nextMotionAttr & ~mask) | value;
        }
        if ((flags & 4) && model->layerMotionNo != 0xFF) {
            model->layerMotionAttr = value | (model->layerMotionAttr & ~mask);
        }
    }
}

// Pair two models for level of detail. The second is hidden and supplies the near geometry.
void Hu3DModelLodSet(s16 modelId, s16 nearId, f32 distance) {
    HmfModel *model = &HmfModelData[modelId];

    model->lodModelNo = nearId;
    model->lodHmf = model->hmf;
    model->lodDistance = distance;
    model = &HmfModelData[nearId];
    model->lodModelNo = modelId;
    model->lodHmf = NULL;
    model->lodDistance = 0;
    model->attr |= HU3D_ATTR_DISPOFF;
}

// Pick the geometry by distance from the camera: the model's own when far, the paired one when near.
void Hu3DModelLodUpdate(s16 modelId) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf;
    s16 i;
    f32 dx, dy, dz;

    dx = Hu3DCameraCur->pos.x - model->pos.x;
    dy = Hu3DCameraCur->pos.y - model->pos.y;
    dz = Hu3DCameraCur->pos.z - model->pos.z;
    if (model->lodDistance < kmc_sqrtf(dx * dx + dy * dy + dz * dz)) {
        hmf = model->lodHmf;
    } else {
        hmf = HmfModelData[model->lodModelNo].hmf;
    }
    if (hmf != model->hmf) {
        model->hmf = hmf;
        for (i = 0; i < HU3D_MODEL_MAX; i++) {
            if (HmfModelData[i].hmf == NULL && !(HmfModelData[i].attr & HU3D_ATTR_DISPOFF)) {
                if (HmfModelData[i].attr & HU3D_ATTR_HOOK) {
                    if (model->hmf == HmfModelData[i].hookHmf || HmfModelData[model->lodModelNo].hmf == HmfModelData[i].hookHmf) {
                        HmfModelData[i].hookHmf = hmf;
                    }
                }
            }
        }
    }
    HmfModelData[model->lodModelNo].attr |= HU3D_ATTR_DISPOFF;
}

// True while the model is using the near geometry.
s32 Hu3DModelLodNearCheck(s16 modelId) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    return (s32)model->hmf == (s32)HmfModelData[model->lodModelNo].hmf;
}

// Choose which clip ratio setting is used.
void Hu3DClipRatioSet(s32 index) {
    Hu3DClipRatioIdx = index;
}

// Set the model's primitive color.
void Hu3DModelPrimColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->primEnvCol[0] = r;
    hmf->primEnvCol[1] = g;
    hmf->primEnvCol[2] = b;
    hmf->primEnvCol[3] = (s8)a;
}

// Set the model's environment color.
void Hu3DModelEnvColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->primEnvCol[4] = r;
    hmf->primEnvCol[5] = g;
    hmf->primEnvCol[6] = b;
    hmf->primEnvCol[7] = (s8)a;
}

// Set the primitive color, and the environment color to half of it.
void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    Hu3DModelPrimColorSet(modelId, r, g, b, a);
    Hu3DModelEnvColorSet(modelId, (u8)(r * 0.5f), (u8)(g * 0.5f), (u8)(b * 0.5f), (u8)(a * 0.5f));
}

// Set one of the two extra draw callbacks run for each camera.
void Hu3DLayerHookSet(s16 slot, void *func) {
    Hu3DLayerHookTbl[slot] = func;
}

// Copy another model's motion and vertex animation.
void Hu3DMotionCopyAll(s16 modelId, s16 srcId) {
    Hu3DMotionCopy(modelId, srcId);
    HmfModelData[modelId].vtxAnmNo = HmfModelData[srcId].vtxAnmNo;
}

// Set the opacity of every object in the model.
void Hu3DModelTPLvlSet(s16 modelId, u8 alpha) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    for (i = 0; i < hmf->objNum; i++) {
        hmf->objs[i].tpLvl = alpha;
    }
}

// Prepare all objects and materials so their colors can be changed.
void Hu3DModelColorChangeInit(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    s16 i;

    HmfModelObjAttrSet(modelId, HMF_OBJATTR_XLU | 0x100000, HMF_OBJATTR_XLU | 0x100000);
    for (i = 0; i < hmf->matNum; i++) {
        hmf->materials[i].tpLvl = 0xFF;
        hmf->materials[i].attr |= 5;
    }
    Hu3DModelRemakeStatic(modelId);
}

// Give a model its own light, if it has none.
void Hu3DModelLightCreate(s16 modelId, u8 type) {
    HmfModel *model;
    HmfLightData *light;

    model = &HmfModelData[modelId];
    if (model->light == NULL) {
        light = HuMemAllocTag(0x48, Hu3DMallocTag);
        model->light = light;
        light->stat = type;
        light->b = 0x40;
        light->g = 0x40;
        light->r = 0x40;
        light->dirZ = 100;
        light->dirY = 100;
        light->dirX = 100;
    }
}

// Set the color of a model's light.
void Hu3DModelLightColorSet(s16 modelId, u8 r, u8 g, u8 b) {
    HmfLightData *light;

    light = HmfModelData[modelId].light;
    if (light != NULL) {
        light->r = r;
        light->g = g;
        light->b = b;
    }
}

// Set the direction of a model's light.
void Hu3DModelLightDirSet(s16 modelId, f32 x, f32 y, f32 z) {
    HmfLightData *light;
    f32 mag;

    if (HmfModelData[modelId].light != NULL) {
        light = HmfModelData[modelId].light;
        mag = kmc_sqrtf(x * x + y * y + z * z);
        if (mag != 0.0f) {
            light->dirX = (s32)(x / mag * 120.0f);
            light->dirY = (s32)(y / mag * 120.0f);
            light->dirZ = (s32)(z / mag * 120.0f);
        } else {
            light->dirX = 0;
            light->dirY = 120;
            light->dirZ = 0;
        }
    }
}

// Make every face of the model take vertex colors from its materials in place of lighting.
void Hu3DModelFaceFlagSet(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfObjData *obj;
    s16 i;
    s16 j;

    for (i = 0; i < hmf->objNum; i++) {
        obj = &hmf->objs[i];
        for (j = 0; j < obj->faceNum; j++) {
            obj->faces[j].vtxNum |= 0x80;
        }
    }
}

// Stop using a motion.
void Hu3DMotionClear(s16 modelId) {
    HmfModelData[modelId].motionNo = 0xFF;
}
