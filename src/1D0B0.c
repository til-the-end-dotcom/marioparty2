/*
 * Boot process of the game with the reset of the players and records, the graphics task queue and
 * frame buffers (HuGfx), and the loader for HMF model files.
 *
 * Mario Party 3: src/gameman.c, src/graphics.c and src/hmfload.c.
 */
#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamework_data.h"
#include "gcc/string.h"
#include "game/wipe.h"
#include "game/hmfman.h"
#include "engine/debug.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "game/effect.h"
#include "game/save.h"
#include "rom.h"
#include "game/hmf.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

// ROM addresses of a sound bank: samples (mbf) and sequences (sbf).
// The macro and its name are inferred: the code only matches if these stores are a statement block of their own.
#define SND_BANK_SET(config, samples, sequences) \
    do {                                         \
        (config).mbf = (samples);                \
        (config).sbf = (sequences);              \
    } while (0)

#define GFX_MESG_MAX 0x40

// An HmfNodeData whose floats are written as the integers that the file has.
typedef struct {
    s16 childNum;
    char unk02[2];
    s32 basePosX;
    s32 basePosY;
    s32 basePosZ;
    s32 baseRotX;
    s32 baseRotY;
    s32 baseRotZ;
    s32 baseScaleX;
    s32 baseScaleY;
    s32 baseScaleZ;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 rotX;
    s32 rotY;
    s32 rotZ;
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    u8 posDirty;
    u8 rotDirty;
    u8 scaleDirty;
    char unk4F[1];
    void *children;
    void *hmf;
    char unk58[0x40];
} HmfNodeWords;

// An HmfHierNode whose floats are written as the integers that the file has.
typedef struct {
    s16 objNo;
    s16 next;
    s16 child;
    char unk06[2];
    s32 basePosX;
    s32 basePosY;
    s32 basePosZ;
    s32 baseRotX;
    s32 baseRotY;
    s32 baseRotZ;
    s32 baseScaleX;
    s32 baseScaleY;
    s32 baseScaleZ;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 rotX;
    s32 rotY;
    s32 rotZ;
    u8 posDirty;
    u8 rotDirty;
    char unk46[2];
    void *hmf;
    char unk4C[0x40];
} HmfHierWords;

typedef struct {
    u8 vtxNum;
    s8 normal[3];
    s16 vtxNo[4];
    s32 texS[4];
    s32 texT[4];
    u8 vtxMatNo[4];
    s16 matNo;
    s16 texNo;
} HmfFaceData;

extern u16 frameBufferCount;
extern void **frameBufferPool;
extern u16 frameBufferSegmentID;
extern u64 *gThreadOutStack;
extern u64 *gThreadOutStackSize;
extern u64 *gThreadYieldStack;
extern u8 *HmfStrgData;
extern s16 HmfModeApplyF;
extern u8 *HmfModeData;

extern u32 HuGfxMinRetraces; // minimum retraces per frame
extern s32 HuGfxThreadCnt;
extern OSMesgQueue gMesgQueue;
extern OSMesgQueue gSwapChainMesgQueue;
extern s16 gSwapChainMesgTotal;
extern Gfx gTaskDataPointers[];
extern void *nextFrameBuffer;
extern ScTask swapChainTask;
extern GraphicsMessage gMesgRingBuffer[GFX_MESG_MAX];
extern s16 ringBufferIndex;

extern void *gMesgQueueInitMesg;
extern void *gSwapChainInitMesg;
extern u8 swapChainStack[];
extern u8 *HmfVtx1Data;
extern u8 *HmfMaterialChunkP;
extern u8 *HmfColorChunkP;
extern u8 *HmfAttrChunkP;
extern u8 *HmfFac1Data;
extern Process *GameFrameDrawPrc;
extern Process *GameAnimPrc;

extern u8 *HmfObj1Data;
extern u8 *HmfMotionChunkP;

extern u8 GwPadMissingF[]; // 1 for a player without a controller

void HuGfxUcodeTableSet(s32 *uCodeAdresses);
void HmfPointLoad(HmfData *, void *, s16);
void HmfModeLoad(HmfData *hmf);

void *HuGfxFreeFrameBufferGet(void);
GraphicsMessage *HuGfxMesgNext(void);
void HmfFaceLoad(HmfFaceData *face, u8 *record, HmfData *hmf, u16 *flags);
void HmfFaceNormalMake(s8 *normal, u16 *vtx, u16 *v1, u16 *v2);
s32 HmfShapeMotionLoad(HmfData *hmf);
s32 HmfCameraLoad(HmfData *hmf, void *cameraData);

s16 HmfSkeletonLoad(HmfData *hmf, void *idPtr);
s16 HmfMaterialLoad(HmfData *hmf);
s16 HmfAttributeLoad(HmfData *hmf);
s16 HmfMotionLoad(HmfData *hmf, u16 motionIndex, void *motData);
s32 HmfShapeLoad(HmfData *hmf);
void HmfVtxLoad(HmfData *hmf);
void HmfFaceListLoad(HmfData *hmf, s16 objectIndex, s16 linkIndex, s16 faceCount);

// Boot process: sets the default cameras, starts the engine systems and main processes, enters the first overlay and configures sound.
void GameBootProc(void) {
    s32 i;
    s32 eepromStatus;

    HuPrcVSleep();

    CRot.x = 325.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;

    CZoom = 2250.0f;

    Center.x =
        Center.y =
            Center.z = CRot.y;

    for (i = 0; i < 4; i++) {
        CRotM[i].x = 325.0f;
        CRotM[i].y =
            CRotM[i].z = 0.0f;

        CZoomM[i] = 2250.0f;

        CenterM[i].x =
            CenterM[i].y =
                CenterM[i].z = 0.0f;
    }

    omVideoModeReq = 3;
    HuGfxVtxBufNum = 0x1000;
    HuGfxBufNum = 0x2004;
    HuGfxMtxBufNum = 0x180;
    WipeInit();
    Hu3DInit(&HuMemMemoryAllocPerm, &HuMemMemoryFreePerm, HuGfxVtxBufNum, HuGfxBufNum, HuGfxMtxBufNum, omVideoModeReq);
    Hu3DCamInit(1);
    pfInit();
    HuStrInit(strings_ROM_START);
    HuBootPadNo = 0;

    do {
        if (HuGetPadInserted(HuBootPadNo) != 0) {
            break;
        }
    } while (++HuBootPadNo < 4);

    if (HuBootPadNo == 4) {
        HuBootPadNo = -1;
    }

    HuMemHeapAllocPermSizeGet();
    GameFrameDrawPrc = HuPrcCreate(&GameFrameDrawProc, 0xF000, 0x3000, 0);
    HuPrcCreate(&GameObjProc, 0x4000, 0x3000, 0);
    GameAnimPrc = HuPrcCreate(&GameAnimProc, 0x1000, 0x3000, 0);

    eepromStatus = SLInit();
    GWPlayerInit();
    HuSndConfigCopy(&HuAudConfig);
    if (eepromStatus == 1) {
        omOvlCallEx(OVL_SAVE_ERROR, 0, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_FRAMEBUF_3);
    } else {
        omOvlCallEx(OVL_BOOT_LOGOS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_FRAMEBUF_3);
    }

    SND_BANK_SET(HuAudConfig, audio_mbf0_ROM_START, audio_sbf1_ROM_START);
    HuAudBank = 1;
    HuAudBankNext = 1;
    HuAudConfig.flags = SND_CFG_MBF | SND_CFG_SBF | SND_CFG_FXD | SND_CFG_HEAP | SND_CFG_REVERB_TYPE | SND_CFG_FX_PARAMS | SND_CFG_THREAD_PRI | SND_CFG_THREAD_ID | SND_CFG_SCHED_CLIENT;
    HuAudConfig.fxd = audio_fxd0_ROM_START;
    HuAudConfig.fxPresetNo = 1;
    HuAudConfig.fxParams = 0;
    HuAudConfig.heapStart = (void *)0x802E0000;
    HuAudConfig.heapSize = 0x80000;
    HuAudConfig.threadPriority = 0x6E;
    HuAudConfig.threadId = 0;
    HuAudConfig.schedClient = 0;
    HuAudConfig.piHandle = dmaPiHandle;
    HuSndSysInit(&HuAudConfig);

    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
    GwCommon.languageIndex = 2;

    HuPrcKill(HuPrcCurrentGet());

    while (TRUE) {
        HuPrcVSleep();
    }
}

// Process run every frame for drawing setup and the debug font.
void GameFrameDrawProc(void) {
    while (TRUE) {
        HuPrcVSleep();
        Hu3DFrameBufferSwap();
        HmfSprBufferSet();
        Hu3DFrameBufferClear(0x2000000, 0x3D0800);
        pfClsScr();
    }
}

// Process that runs the object manager every frame.
void GameObjProc(void) {
    while (TRUE) {
        HuPrcVSleep();
        omMain();
    }
}

// Process that each frame stirs the random seed and updates sprites and models.
void GameAnimProc(void) {
    while (TRUE) {
        HuPrcVSleep();
        rand8();
        espMain(); // esprite
        HmfSprExec(2);
        Hu3DExec(&HuGameThreadMesgQ, 2); // hmfman
    }
}

// Resets all four players. A player without a controller is made a CPU.
void GWPlayerInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        memset(&gPlayers[i], 0, sizeof(gPlayers[i]));
        if (HuGetPadInserted(i) != 0) {
            GwPadMissingF[i] = 0;
            gPlayers[i].flags &= ~PLAYER_IS_CPU;
        } else {
            GwPadMissingF[i] = 1;
            gPlayers[i].flags |= PLAYER_IS_CPU;
        }
        gPlayers[i].port = i;
        gPlayers[i].coins = 10;
        gPlayers[i].coins_mg = 0;
        gPlayers[i].group = i;
        gPlayers[i].cpu_difficulty2 = 1;
        gPlayers[i].cpu_difficulty = 0;
        gPlayers[i].stars = 0;
    }
}

// Resets the players and sets the default minigame records.
void GWInitSaveData(void) {
    GWPlayerInit();
    GWMgRecordSet(0, 18000);
    GWMgRecordSet(1, 5400);
    GWMgRecordSet(2, 3600);
    GWMgRecordSet(3, 5400);
    GWMgRecordSet(4, 0);
    GWMgRecordSet(5, 1200);
    GWMgRecordSet(6, 1500);
    GWMgRecordSet(7, 1800);
    GWMgRecordSet(8, 0);
    GWMgRecordSet(9, 0);
    GWMgRecordSet(10, 0);
    GWMgRecordSet(11, 0);
    GWMgRecordSet(12, 0);
}

// Initialize the graphics swap chain
void HuGfxInit(void **frameBuffers, s32 bufferCount, s32 segment, u64 **stacks, s32 *ucodeTable) {
    HuGfxFrameBufferSet(frameBuffers, bufferCount, segment);
    HuGfxStackSet(stacks);
    HuGfxUcodeTableSet(ucodeTable);
    HuGfxFrameRetraceSet(0);

    swapChainTask.msgQ = &gMesgQueue;
    swapChainTask.list.t.type = M_GFXTASK;
    swapChainTask.list.t.flags = OS_TASK_DP_WAIT;
    swapChainTask.list.t.ucode_boot = (u64 *)rspbootTextStart;
    swapChainTask.list.t.ucode_boot_size = (u32)rspbootTextEnd - (u32)rspbootTextStart;
    swapChainTask.list.t.ucode_size = SP_UCODE_SIZE;
    swapChainTask.list.t.ucode_data_size = SP_UCODE_DATA_SIZE;
    swapChainTask.list.t.dram_stack_size = SP_DRAM_STACK_SIZE8;
    swapChainTask.list.t.data_ptr = (u64 *)&gTaskDataPointers;
    swapChainTask.list.t.data_size = 2;
    swapChainTask.list.t.yield_data_size = OS_YIELD_DATA_SIZE;

    gSwapChainMesgTotal = 0;
    ringBufferIndex = 0;
    HuGfxThreadCnt = 0;
    nextFrameBuffer = 0;
    currFrameBuffer = 0;
    osCreateMesgQueue(&gSwapChainMesgQueue, &gSwapChainInitMesg, GFX_MESG_MAX);
    osCreateMesgQueue(&gMesgQueue, &gMesgQueueInitMesg, 8);
    osCreateThread(&swapChainThread, 0x10, &HuGfxThreadProc, NULL, &swapChainStack, 0x64);
    osStartThread(&swapChainThread);
}

/* A frame buffer that is neither on the screen nor about to be, or NULL */
void *HuGfxFreeFrameBufferGet(void) {
    void *current;
    void *next;
    void *fBuffer;
    s16 i;

    current = osViGetCurrentFramebuffer();
    next = osViGetNextFramebuffer();

    for (i = 0; i < frameBufferCount; i++) {
        fBuffer = frameBufferPool[i];
        if (fBuffer != current) {
            if (fBuffer != next) {
                return fBuffer;
            }
        }
    }
    return NULL;
}

/* Graphics thread: waits for a free frame buffer and a frame, and passes the tasks to the scheduler */
void HuGfxThreadProc(void *unused) {
    SchedClient client;
    OSMesgQueue mesgQueue;
    OSMesg mesgBuf[8];
    SchedClient resetClient;
    OSMesgQueue mesgQueue2;
    OSMesg resetMesgBuf[8];
    GraphicsMessage *recvdMesg;
    void *pAvailableFrameBuffer;
    s32 lastRetrace;
    u32 i;
    ScTask *pSwapChain;
    OSTask *pTask;

    recvdMesg = NULL;
    pSwapChain = &swapChainTask;
    pTask = &swapChainTask.list;
    lastRetrace = 0;

    osCreateMesgQueue(&mesgQueue, mesgBuf, ARRAY_COUNT(mesgBuf));
    AddSchedulerClient(&client, &mesgQueue, SCHED_EVENT_RETRACE);
    osCreateMesgQueue(&mesgQueue2, resetMesgBuf, ARRAY_COUNT(resetMesgBuf));
    AddSchedulerClient(&resetClient, &mesgQueue2, SCHED_EVENT_RESET);

    while (TRUE) {
        while (TRUE) {
            osRecvMesg(&mesgQueue, NULL, OS_MESG_BLOCK);
            if (osRecvMesg(&mesgQueue2, NULL, OS_MESG_NOBLOCK) == 0) {
                // The reset button was pressed: draw nothing more.
                while (TRUE)
                    ;
            }
            if ((nnRetraceCount - lastRetrace) < HuGfxMinRetraces) {
                continue;
            }

            lastRetrace = nnRetraceCount;
            HuProfIntReset();
            pAvailableFrameBuffer = HuGfxFreeFrameBufferGet();
            if (pAvailableFrameBuffer != NULL) {
                break;
            }
        }

        currFrameBuffer = nextFrameBuffer;
        nextFrameBuffer = pAvailableFrameBuffer;

        // NO-EFFECT-REVIEW: the outer do has no effect of its own; without it the ROM's registers don't match.
        do {
            do {
                osRecvMesg(&gSwapChainMesgQueue, (OSMesg)&recvdMesg, OS_MESG_BLOCK);
                if (osRecvMesg(&mesgQueue2, NULL, OS_MESG_NOBLOCK) == 0) {
                    while (TRUE)
                        ;
                } else {
                    u32 intMask;
                    Gfx *dl = gTaskDataPointers;
                    gSPSegment(dl++, frameBufferSegmentID, pAvailableFrameBuffer);
                    gSPBranchList(dl++, recvdMesg->dispList);
                    pSwapChain->msg = (OSMesg)recvdMesg->flags;
                    pTask->t.dram_stack = gThread3Stack;
                    pTask->t.output_buff = gThreadOutStack;
                    pTask->t.output_buff_size = gThreadOutStackSize;
                    pTask->t.yield_data_ptr = gThreadYieldStack;
                    pTask->t.ucode = (u64 *)*((recvdMesg->ucode * 2) + gUCodeAddresses);
                    pTask->t.ucode_data = (u64 *)*(((recvdMesg->ucode * 2) | 1) + gUCodeAddresses);

                    osSendMesg(&HuSchedTaskMesgQ, (OSMesg)pSwapChain, OS_MESG_BLOCK);
                    osRecvMesg(&gMesgQueue, NULL, OS_MESG_BLOCK);

                    intMask = osSetIntMask(OS_IM_NONE);
                    gSwapChainMesgTotal -= 1;
                    osSetIntMask(intMask);

                    if (recvdMesg->doneQueue != NULL) {
                        osSendMesg(recvdMesg->doneQueue, (OSMesg)recvdMesg->doneMsg, OS_MESG_BLOCK);
                    }
                }

            } while (!(recvdMesg->flags & 1));
        } while (FALSE);

        for (i = 1; i < HuGfxMinRetraces; i++) {
            osRecvMesg(&mesgQueue, NULL, OS_MESG_BLOCK);
        }

        osViSwapBuffer(pAvailableFrameBuffer);
        if (HuGfxThreadCnt == 0) {
            if (osRecvMesg(&mesgQueue2, NULL, OS_MESG_NOBLOCK) == 0) {
                while (TRUE)
                    ;
            }
            osViSetYScale(1.0f);
            osViBlack(0);
        }
        HuGfxThreadCnt++;
        HuProfStub();
    }
}

/* Retrieve graphics OSMesg from ring buffer */
GraphicsMessage *HuGfxMesgNext(void) {
    if (ringBufferIndex >= GFX_MESG_MAX) {
        ringBufferIndex = 0;
    }
    return &gMesgRingBuffer[ringBufferIndex++];
}

/* Send graphics OSMesg */
u8 HuGfxTaskQueue(void *dispList, u16 ucode, s32 flags, OSMesgQueue *doneQueue, s32 doneMsg) {
    GraphicsMessage *mesg;
    u32 intMask;

    if (gSwapChainMesgTotal >= GFX_MESG_MAX) {
        return FALSE;
    }

    intMask = osSetIntMask(OS_IM_NONE);
    gSwapChainMesgTotal++;
    osSetIntMask(intMask);
    mesg = HuGfxMesgNext();

    /* Initialize message. */
    mesg->dispList = dispList;
    mesg->ucode = ucode;
    mesg->flags = flags;
    mesg->doneQueue = doneQueue;
    mesg->doneMsg = doneMsg;

    osSendMesg(&gSwapChainMesgQueue, mesg, OS_MESG_BLOCK);
    return TRUE;
}

/* Init graphics frame buffer pool */
void HuGfxFrameBufferSet(void **pool, u16 size, u16 segment) {
    frameBufferPool = pool;
    frameBufferCount = size;
    frameBufferSegmentID = segment;
}

/* Reset frame buffer pool size. (Switch between double and triple buffering) */
void HuGfxFrameBufferCountSet(u16 size) {
    frameBufferCount = size;
}

/* Initialize gThreadStacks */
void HuGfxStackSet(u64 **threadStacks) {
    gThread3Stack = *threadStacks++;
    gThreadOutStack = *threadStacks++;
    gThreadOutStackSize = *threadStacks++;
    gThreadYieldStack = *threadStacks;
}

/* Set pointer to swapchain task's ucode addresses */
void HuGfxUcodeTableSet(s32 *uCodeAdresses) {
    gUCodeAddresses = uCodeAdresses;
}

// Set how many retraces each frame lasts at least.
void HuGfxFrameRetraceSet(u32 minRetraces) {
    HuGfxMinRetraces = minRetraces;
}

// Parse an HMF model file into an HmfData: find its sections, allocate the object, motion, map and camera data and read every record.
void Hmfload(HmfData *hmf, void *fileData, s32 flags) {
    s16 i;
    s16 recordCount;
    s16 motionCount;
    s16 mapCount;
    s16 recordSize;
    s16 modelCount;
    s16 extraCount;
    u8 *file;
    char *fileHeader;
    u8 *record;
    u8 *recordStart;
    s16 objectIndex;
    HmfObjData *data;

    file = fileData;
    fileHeader = (char *)file;
    if (fileHeader[0] != 'F' || fileHeader[1] != 'O') {
        osSyncPrintf("Unknown Hmf Format!\n");
    }
    hmf->file = file;
    hmf->chunks = file + 0xC;
    // The file has the layout of an IFF file: FORM, a size (its top byte is taken as 0), the type, and the chunks from byte 12 on.
    hmf->fileEnd = hmf->file + (hmf->file[5] << 0x10) + (hmf->file[6] << 8) + hmf->file[7] + 8;

    HmfVtx1Data = HmfChunkFind(HMF_TAG_VTX1, hmf->chunks, hmf->fileEnd);
    HmfFac1Data = HmfChunkFind(HMF_TAG_FAC1, hmf->chunks, hmf->fileEnd);
    HmfObj1Data = HmfChunkFind(HMF_TAG_OBJ1, hmf->chunks, hmf->fileEnd);
    HmfMaterialChunkP = HmfChunkFind(HMF_TAG_MAT1, hmf->chunks, hmf->fileEnd);
    HmfColorChunkP = HmfChunkFind(HMF_TAG_COL1, hmf->chunks, hmf->fileEnd);
    HmfAttrChunkP = HmfChunkFind(HMF_TAG_ATR1, hmf->chunks, hmf->fileEnd);
    HmfMotionChunkP = HmfChunkFind(HMF_TAG_MTN1, hmf->chunks, hmf->fileEnd);
    HmfStrgData = HmfChunkFind(HMF_TAG_STRG, hmf->chunks, hmf->fileEnd);
    hmf->gridData = HmfChunkFind(HMF_TAG_MAP1, hmf->chunks, hmf->fileEnd);

    hmf->nodeNum = 0;
    hmf->srcVtxNum = 0;
    hmf->texAttrNum = 0;
    hmf->objNum = 0;
    hmf->vtx = NULL;
    hmf->dispList = NULL;
    hmf->explodeGroups = NULL;
    hmf->reflectTex = NULL;
    hmf->drawnF = 0;
    hmf->camera = NULL;
    hmf->vtxMap = NULL;
    hmf->vtxAnmWork = NULL;
    hmf->objDl = NULL;
    hmf->light = NULL;

    HmfModeData = HmfChunkFind(HMF_TAG_MODE, hmf->chunks, hmf->fileEnd);
    HmfModeLoad(hmf);
    if (HmfVtx1Data != NULL) {
        HmfVtxLoad(hmf);
    }
    if (HmfMaterialChunkP != NULL) {
        HmfMaterialLoad(hmf);
    }
    HmfLoadFlags = flags;
    HuTexLoadBmp(hmf);
    if (HmfAttrChunkP != NULL) {
        HmfAttributeLoad(hmf);
    }
    hmf->nextMotion = NULL;
    hmf->motion = NULL;
    hmf->colorMotion = NULL;

    record = HmfObj1Data + 8;
    recordCount = record[0];
    recordCount = (recordCount << 8) + record[1];
    hmf->hierNum = 0;
    hmf->nodes = (HmfNodeData *)-1;
    if ((recordCount << 0x10) == 0) {
        hmf->nodeNum = 0;
        hmf->objNum = 0;
        return;
    }

    record += 4;
    recordStart = record;
    i = 0;
    mapCount = 0;
    modelCount = 0;
    motionCount = 0;
    extraCount = 0;
    // First count the records of each type, so that the arrays can be allocated.
    for (; i < recordCount; i++) {
        switch (record[2]) {
            case HMF_OBJ_MESH:
                modelCount++;
                break;

            case HMF_OBJ_GROUP:
                motionCount++;
                break;

            case HMF_OBJ_POINT:
                mapCount++;
                break;

            case HMF_OBJ_CAMERA:
                extraCount++;
                break;
        }
        record += ((record[0] << 8) + record[1]) + 2;
    }

    if (motionCount != 0) {
        hmf->nodes = HuMemAllocTag(recordCount * sizeof(HmfNodeData), Hu3DMallocTag);
    }

    if (flags & HU3D_ATTR_LOAD_POINTS) {
        if (mapCount != 0) {
            hmf->points = HuMemAllocTag(mapCount * sizeof(HmfMapData), Hu3DMallocTag);
            hmf->pointNum = mapCount;
        }
        if (extraCount != 0) {
            hmf->camera = HuMemAllocTag(sizeof(HmfCameraData), Hu3DMallocTag);
        } else {
            hmf->camera = NULL;
        }
    } else {
        hmf->points = NULL;
        hmf->camera = NULL;
    }

    hmf->objs = HuMemAllocTag(modelCount * sizeof(HmfObjData), Hu3DMallocTag);
    record = recordStart;
    hmf->faceVtxNum = 0;
    i = 0;
    objectIndex = 0;
    mapCount = 0;
    motionCount = 0;
    for (; i < recordCount; i++) {
        switch (record[2]) {
            case HMF_OBJ_MESH: {
                s16 linkIndex;
                s16 vertexCount;
                s32 attrMask;

                recordStart = record + 5;
                recordSize = (record[0] << 8) + record[1];
                linkIndex = (record[6] << 8) + record[7];
                hmf->objs[objectIndex].nameHash = HmfStringGet(hmf, hmf->objs[objectIndex].name, (record[3] << 8) + record[4]);
                data = &hmf->objs[objectIndex];
                vertexCount = (record[8] << 8) + record[9];
                data->faceNum = vertexCount;
                hmf->faceVtxNum += vertexCount;
                hmf->objs[objectIndex].attr = 0x2B00;
                hmf->objs[objectIndex].linkHmf = NULL;
                hmf->objs[objectIndex].tpLvl = -1;
                if (hmf->srcVtxNum != 0) {
                    HmfFaceListLoad(hmf, objectIndex, linkIndex, vertexCount);
                    if (vertexCount != 0) {
                        hmf->objs[objectIndex].texNo = hmf->objs[objectIndex].faces->texNo;
                    } else {
                        hmf->objs[objectIndex].texNo = 0xFF;
                    }
                }
                attrMask = hmf->objs[objectIndex].attr & 0x10000;
                // Longer records carry the drawing attributes.
                if (((HmfLoadExtAttrF != 0) & (recordSize >= 0x3A)) && recordStart[0x35] != 0 && recordStart[0x36] == 0) {
                    if (recordSize == 0x3E) {
                        hmf->objs[objectIndex].attr = (recordStart[0x37] << 0x18) | (recordStart[0x39] << 8) | recordStart[0x3A] | attrMask;
                    } else {
                        hmf->objs[objectIndex].attr = (recordStart[0x37] << 0x18) | attrMask;
                    }
                    hmf->objs[objectIndex].unk06 = recordStart[0x38];
                }
                objectIndex++;
                break;
            }

            case HMF_OBJ_SKELETON:
                HmfSkeletonLoad(hmf, record + 5);
                break;

            case HMF_OBJ_GROUP:
                HmfMotionLoad(hmf, motionCount, record + 5);
                motionCount++;
                break;

            case HMF_OBJ_POINT: {
                if (flags & HU3D_ATTR_LOAD_POINTS) {
                    hmf->points[mapCount].nameHash = HmfStringGet(hmf, &hmf->points[mapCount], (record[3] << 8) + record[4]);
                    HmfPointLoad(hmf, record + 5, mapCount);
                    mapCount++;
                }
                break;
            }

            case HMF_OBJ_CAMERA:
                if (flags & HU3D_ATTR_LOAD_POINTS) {
                    HmfCameraLoad(hmf, record + 5);
                }
                break;
        }
        record += ((record[0] << 8) + record[1]) + 2;
    }

    hmf->objNum = objectIndex;
    hmf->nodeNum = motionCount;
    Hu3DModelMtxUpdate(hmf);
    HmfMotionTexSetup(hmf);
    HmfShapeLoad(hmf);
}

// Free the arrays that loading a model allocated.
void HmfFree(HmfData *hmf) {
    s16 i;

    if (hmf->nodes != (HmfNodeData *)-1) {
        if (hmf->nodeNum > 0) {
            i = 0;
            do {
                HuMemFree(hmf->nodes[i].children);
                i++;
            } while (i < hmf->nodeNum);
        }
        HuMemFree(hmf->nodes);

    } else if (hmf->hierNum != 0) {
        HuMemFree(hmf->hier);
    }
    HuMemFree(hmf->objs);
}

// Load the skeleton with the number at idPtr from the SKL1 chunks.
s16 HmfSkeletonLoad(HmfData *hmf, void *idPtr) {
    u8 *data;
    u8 *argData;
    HmfHierWords *entry;
    s16 target;
    s16 count;
    s16 i;
    s32 value;
    s32 value2;
    s32 value3;

    argData = idPtr;
    target = (argData[0] << 8) + argData[1];
    data = hmf->chunks;
    while (data < hmf->fileEnd) {
        data = HmfChunkFind(HMF_TAG_SKL1, data, hmf->fileEnd);
        if (data == NULL) {
            return 0;
        }
        if (((data[8] << 8) + data[9]) == target) {
            break;
        }
        data = HmfChunkNext(data + 4);
    }

    count = data[0xA];
    hmf->hierNum = count;
    hmf->hier = HuMemAllocTag(count * sizeof(HmfHierNode), Hu3DMallocTag);
    data += 0xB;
    for (i = 0; i < count; i++) {
        entry = (HmfHierWords *)&hmf->hier[i];
        entry->objNo = HmfRecordIndexFind(hmf, (data[1] << 8) + data[2]);
        entry->hmf = hmf;
        data += (data[0] << 1) + 1;
        value = data[0];
        value <<= 0x18;
        value += data[1] << 0x10;
        value += data[2] << 8;
        entry->basePosX = value + data[3];
        value = data[4];
        value <<= 0x18;
        value += data[5] << 0x10;
        value += data[6] << 8;
        entry->basePosY = value + data[7];
        value = data[8];
        value <<= 0x18;
        value += data[9] << 0x10;
        value += data[0xA] << 8;
        entry->basePosZ = value + data[0xB];
        data += 0xC;
        value = data[0];
        value <<= 0x18;
        value += data[1] << 0x10;
        value += data[2] << 8;
        entry->baseRotX = value + data[3];
        value = data[4];
        value <<= 0x18;
        value += data[5] << 0x10;
        value += data[6] << 8;
        entry->baseRotY = value + data[7];
        value = data[8];
        value <<= 0x18;
        value += data[9] << 0x10;
        value += data[0xA] << 8;
        entry->baseRotZ = value + data[0xB];
        data += 0xC;
        value = data[0];
        value <<= 0x18;
        value += data[1] << 0x10;
        value += data[2] << 8;
        entry->baseScaleX = value + data[3];
        value = data[4];
        value <<= 0x18;
        value += data[5] << 0x10;
        value += data[6] << 8;
        entry->baseScaleY = value + data[7];
        value = data[8];
        value <<= 0x18;
        value += data[9] << 0x10;
        value += data[0xA] << 8;
        entry->baseScaleZ = value + data[0xB];
        data += 0x18;
        entry->next = (data[0] << 8) + data[1];
        entry->child = (data[2] << 8) + data[3];
        value2 = entry->basePosX;
        value = entry->basePosY;
        value3 = entry->basePosZ;
        entry->posX = value2;
        entry->posY = value;
        entry->posZ = value3;
        value2 = entry->baseRotX;
        value = entry->baseRotY;
        value3 = entry->baseRotZ;
        entry->rotX = value2;
        entry->rotY = value;
        entry->rotZ = value3;
        entry->rotDirty = 0;
        entry->posDirty = 0;
        data += 5;
    }
    return count;
}

// Find the OBJ1 record with id recordId and return its index among records of its own kind.
s16 HmfRecordIndexFind(void *unused, s16 recordId) {
    u8 *base;
    u8 *data;
    s16 recordCount;
    s16 i;
    s32 modelCount;
    s32 motionCount;
    s32 id;

    base = HmfObj1Data;
    recordCount = (base[8] << 8) + base[9];
    data = base + 0xC;
    i = 0;
    modelCount = 0;
    motionCount = 0;
    if (recordCount > 0) {
        do {
            switch (data[2]) {
                case HMF_OBJ_MESH:
                    id = (data[3] << 8) + data[4];
                    if (recordId == id) {
                        return modelCount;
                    }
                    modelCount++;
                    break;

                case HMF_OBJ_GROUP:
                    id = (data[3] << 8) + data[4];
                    if (recordId == id) {
                        // Bit 15 tells a group from an object.
                        return motionCount | 0x8000;
                    }
                    motionCount++;
                    break;
            }
            data += ((data[0] << 8) + data[1]) + 2;
            i++;
        } while (i < recordCount);
    }
    return -1;
}

// Load vertex positions and normals from VTX1.
void HmfVtxLoad(HmfData *hmf) {
    u8 *data;
    s16 count;
    s16 count2;
    s16 *coords;
    u8 *normals;
    s32 coordBytes;
    HmfFloatBits scale;
    s32 value;
    s16 i;

    data = HmfVtx1Data;
    count = (data[8] << 8) + data[9];
    hmf->srcVtxNum = count;
    count2 = count;
    if (count2 != 0) {
        coordBytes = count2 << 1;
        coordBytes += count2;
        hmf->srcVtx = HuMemAllocTag(coordBytes * 2, Hu3DModelMemTag);
        coords = hmf->srcVtx;
        hmf->srcNrm = HuMemAllocTag(coordBytes, Hu3DModelMemTag);
        normals = hmf->srcNrm;
        value = data[0xC] << 0x18;
        value += data[0xD] << 0x10;
        value += data[0xE] << 8;
        scale.word = value + data[0xF];
        data += 0x10;
        i = 0;
        if (count2 > 0) {
            do {
                *coords++ = (s16)((f32)(s16)((data[0] << 8) + data[1]) * scale.single);
                data += 2;
                *coords++ = (s16)((f32)(s16)((data[0] << 8) + data[1]) * scale.single);
                data += 2;
                *coords++ = (s16)((f32)(s16)((data[0] << 8) + data[1]) * scale.single);
                data += 2;
                *normals++ = *data++;
                *normals++ = *data++;
                *normals++ = *data++;
                i++;
            } while (i < count);
        }
    }
}

// Load the materials from MAT1, taking their colors from COL1.
s16 HmfMaterialLoad(HmfData *hmf) {
    u8 *records;
    u8 *src;
    HmfMaterial *entry;
    s16 count;
    s16 i;

    count = (HmfMaterialChunkP[8] << 8) + HmfMaterialChunkP[9];
    if (count == 0) {
        HmfMaterialChunkP = 0;
        return 0;
    }
    hmf->matNum = count;
    hmf->materials = HuMemAllocTag(count * sizeof(HmfMaterial), Hu3DMallocTag);
    records = HmfMaterialChunkP + 0xA;
    for (i = 0; i < count; ++i) {
        entry = &hmf->materials[i];
        entry->no = i;
        entry->attr = 0;
        src = HmfColorChunkP + (((records[0] << 8) + records[1]) * 4 + 0xA);
        entry->lightR = ((f32)src[0] > 255.0f) ? 255 : (u32)(f32)src[0];
        entry->lightG = ((f32)src[1] > 255.0f) ? 255 : (u32)(f32)src[1];
        entry->lightB = ((f32)src[2] > 255.0f) ? 255 : (u32)(f32)src[2];
        entry->lightA = src[3];
        src = HmfColorChunkP + (((records[2] << 8) + records[3]) * 4 + 0xA);
        entry->ambR = ((f32)src[0] > 255.0f) ? 255 : (u32)(f32)src[0];
        entry->ambG = ((f32)src[1] > 255.0f) ? 255 : (u32)(f32)src[1];
        entry->ambB = ((f32)src[2] > 255.0f) ? 255 : (u32)(f32)src[2];
        entry->ambA = src[3];
        if (entry->ambA != 255) {
            entry->attr |= 1;
            entry->tpLvl = entry->ambA;
        } else {
            entry->tpLvl = 255;
        }
        src = HmfColorChunkP + (((records[4] << 8) + records[5]) * 4 + 0xA);
        entry->hiliteCol[0] = src[0];
        entry->hiliteCol[1] = src[1];
        entry->hiliteCol[2] = src[2];
        records += 0xC;
    }
    return count;
}

// Load the texture attributes from ATR1.
s16 HmfAttributeLoad(HmfData *hmf) {
    u8 *data;
    u8 *colorData;
    HmfTexAttr *entry;
    void *temp;
    s16 count;
    s16 i;
    s8 type;

    count = (HmfAttrChunkP[8] << 8) + HmfAttrChunkP[9];
    hmf->texAttrs = HuMemAllocTag(count * sizeof(HmfTexAttr), Hu3DMallocTag);
    temp = HuMemAlloc(count * sizeof(s16));
    data = HmfAttrChunkP + 0xA;
    hmf->texAttrNum = count;
    for (i = 0; i < count; i++) {
        s8 fill;

        entry = &hmf->texAttrs[i];
        type = data[2];
        entry->type = type;
        colorData = HmfColorChunkP + (((data[3] << 8) + data[4]) * 4 + 0xA);
        if (type == HMF_TEX_BLEND) {
            entry->color[0] = colorData[0];
            entry->color[1] = colorData[1];
            entry->color[2] = colorData[2];
            entry->color[3] = colorData[3];
        } else {
            entry->color[3] = 0;
            entry->color[2] = 0;
            entry->color[1] = 0;
            entry->color[0] = 0;
        }
        switch (data[5]) {
            case HMF_WRAP_REPEAT:
                entry->wrapS = G_TX_WRAP;
                break;

            case HMF_WRAP_CLAMP:
                entry->wrapS = G_TX_CLAMP;
                break;
            default:
                entry->wrapS = G_TX_MIRROR;
                break;
        }
        switch (data[6]) {
            case HMF_WRAP_REPEAT:
                entry->wrapT = G_TX_WRAP;
                break;

            case HMF_WRAP_CLAMP:
                entry->wrapT = G_TX_CLAMP;
                break;
            default:
                entry->wrapT = G_TX_MIRROR;
                break;
        }
        entry->tex = HuTexSearchByNum(hmf, (data[0xA] << 8) + data[0xB]);
        fill = -1;
        entry->imgSeg = fill;
        entry->palSeg = fill;
        entry->animNo = 0xFF;
        data += ((data[0] << 8) + data[1]) + 2;
    }
    HuMemFree(temp);
    return count;
}

// Load a group object: its children, its position, rotation and scale.
s16 HmfMotionLoad(HmfData *hmf, u16 motionIndex, void *motData) {
    u8 *data;
    HmfNodeWords *entry;
    s16 count;
    s16 count2;
    s32 value;
    s32 value2;
    s32 value3;
    s16 i;

    data = motData;
    entry = (HmfNodeWords *)&hmf->nodes[motionIndex];
    entry->childNum = count2 = (data[0] << 8) + data[1];
    count = count2;
    entry->children = HuMemAllocTag(count2 * sizeof(s16), Hu3DMallocTag);
    data += 2;
    for (i = 0; i < count; i++) {
        ((s16 *)entry->children)[i] = HmfRecordIndexFind(hmf, (data[0] << 8) + data[1]);
        data += 2;
    }
    entry->hmf = hmf;
    value = data[0];
    value <<= 0x18;
    value += data[1] << 0x10;
    value += data[2] << 8;
    entry->basePosX = value + data[3];
    value = data[4];
    value <<= 0x18;
    value += data[5] << 0x10;
    value += data[6] << 8;
    entry->basePosY = value + data[7];
    value = data[8];
    value <<= 0x18;
    value += data[9] << 0x10;
    value += data[0xA] << 8;
    entry->basePosZ = value + data[0xB];
    data += 0xC;
    value = data[0];
    value <<= 0x18;
    value += data[1] << 0x10;
    value += data[2] << 8;
    entry->baseRotX = value + data[3];
    value = data[4];
    value <<= 0x18;
    value += data[5] << 0x10;
    value += data[6] << 8;
    entry->baseRotY = value + data[7];
    value = data[8];
    value <<= 0x18;
    value += data[9] << 0x10;
    value += data[0xA] << 8;
    entry->baseRotZ = value + data[0xB];
    data += 0xC;
    value = data[0];
    value <<= 0x18;
    value += data[1] << 0x10;
    value += data[2] << 8;
    entry->baseScaleX = value + data[3];
    value = data[4];
    value <<= 0x18;
    value += data[5] << 0x10;
    value += data[6] << 8;
    entry->baseScaleY = value + data[7];
    value = data[8];
    value <<= 0x18;
    value += data[9] << 0x10;
    value += data[0xA] << 8;
    entry->baseScaleZ = value + data[0xB];
    value2 = entry->basePosX;
    value = entry->basePosY;
    value3 = entry->basePosZ;
    entry->posX = value2;
    entry->posY = value;
    entry->posZ = value3;
    value2 = entry->baseRotX;
    value = entry->baseRotY;
    value3 = entry->baseRotZ;
    entry->rotX = value2;
    entry->rotY = value;
    entry->rotZ = value3;
    value2 = entry->baseScaleX;
    value = entry->baseScaleY;
    value3 = entry->baseScaleZ;
    entry->scaleX = value2;
    entry->scaleY = value;
    entry->scaleZ = value3;
    entry->scaleDirty = 0;
    entry->rotDirty = 0;
    entry->posDirty = 0;
    return count;
}

// Find the next chunk with this tag between start and end, or NULL.
u8 *HmfChunkFind(s32 tag, void *start, void *end) {
    u8 *cur;
    u8 *endPtr;
    s32 value;

    cur = start;
    endPtr = end;
    if (cur < endPtr) {
        do {
            value = cur[0];
            value <<= 0x18;
            value += cur[1] << 0x10;
            value += cur[2] << 8;
            value += cur[3];
            if (tag == value) {
                return cur;
            }
            cur += 4;
            value = cur[0];
            value <<= 0x18;
            value += cur[1] << 0x10;
            value += cur[2] << 8;
            value += cur[3];
            value += 4;
            cur += value;
            cur += (u32)cur & 1;
        } while (cur < endPtr);
    }
    return NULL;
}

// Return the address after the chunk whose size field starts at sizePtr.
u8 *HmfChunkNext(void *sizePtr) {
    u8 *data;
    s32 value;

    data = sizePtr;
    value = data[1] << 0x10;
    value += data[2] << 8;
    value += data[3];
    value += 4;
    data += value;
    return data + ((u32)data & 1);
}

// Unpack an object's faces from FAC1 and work out its bounding box.
void HmfFaceListLoad(HmfData *hmf, s16 objectIndex, s16 linkIndex, s16 faceCount) {
    u8 *record;
    u8 *next;
    HmfFaceData *faces;
    s16 *p;
    s16 *bounds;
    s16 pointCount;
    u16 flags;
    s16 v;
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    s16 i;
    s16 j;

    if (hmf->srcVtxNum == 0) {
        return;
    }

    hmf->objs[objectIndex].faces = HuMemAllocTag(faceCount * sizeof(HmfObjFace), Hu3DModelMemTag);
    faces = (HmfFaceData *)hmf->objs[objectIndex].faces;
    record = HmfFac1Data + 0x10;
    // Skip the faces of the objects before this one. A record's size depends on its type.
    for (i = 0; i < linkIndex; i++) {
        if (record[0] == HMF_FACE_TRIANGLE) {
            next = record + 0x2A;
        } else if (record[0] != HMF_FACE_QUAD) {
            next = record + 0xC;
        } else {
            next = record + 0x36;
        }
        record = next;
    }

    minX = minY = minZ = 0x7FFF;
    maxX = maxY = maxZ = -0x8000;
    flags = 0;

    for (i = 0; i < faceCount; i++) {
        HmfFaceLoad(&faces[i], record, hmf, &flags);
        if (record[0] == HMF_FACE_TRIANGLE) {
            pointCount = 3;
        } else if (record[0] == HMF_FACE_QUAD) {
            pointCount = 4;
        } else {
            pointCount = 2;
        }

        for (j = 0; j < pointCount; j++) {
            p = &((s16 *)hmf->srcVtx)[faces[i].vtxNo[j] * 3];
            v = p[0];
            if (minX > v) {
                minX = v;
            }
            if (maxX < v) {
                maxX = v;
            }
            v = p[1];
            if (minY > v) {
                minY = v;
            }
            if (maxY < v) {
                maxY = v;
            }
            v = p[2];
            if (minZ > v) {
                minZ = v;
            }
            if (maxZ < v) {
                maxZ = v;
            }
        }
        switch (record[0]) {
            case HMF_FACE_QUAD:
                next = record + 0x36;
                break;
            case HMF_FACE_TRIANGLE:
                next = record + 0x2A;
                break;
            default:
                next = record + 0xC;
                break;
        }
        record = next;
    }

    hmf->objs[objectIndex].attr =
        (flags & 1) ? (hmf->objs[objectIndex].attr | 0x10000) : hmf->objs[objectIndex].attr;
    // Smallest and largest corner of the box around the object.
    bounds = &hmf->objs[objectIndex].minX;
    bounds[0] = minX;
    bounds[1] = minY;
    bounds[2] = minZ;
    bounds = &hmf->objs[objectIndex].maxX;
    bounds[0] = maxX;
    bounds[1] = maxY;
    bounds[2] = maxZ;
}

// Unpack one face record (line, triangle or quad): vertex numbers, texture coordinates and material.
void HmfFaceLoad(HmfFaceData *face, u8 *record, HmfData *hmf, u16 *flags) {
    s32 *values1;
    s32 *values2;
    u8 *normals;
    HmfTexEntry *tex;
    u16 *coords1;
    u16 *coords2;
    u16 *coords3;
    s16 count;
    s16 i;
    s16 hasColor;
    s16 step;
    s32 temp;
    s32 value;

    switch (record[0]) {
        case HMF_FACE_QUAD:
            count = 4;
            step = 0xC;
            break;
        case HMF_FACE_TRIANGLE:
            count = 3;
            step = 0xC;
            break;
        default:
            count = 2;
            step = 4;
            break;
    }
    face->vtxNum = count;
    record++;
    values1 = &face->texS[0];
    values2 = &face->texT[0];
    i = 0;
    hasColor = 0;
    while (i < count) {
        face->vtxNo[i] = (record[0] << 8) + record[1];
        face->vtxMatNo[i] = record[3];
        value = record[4];
        value <<= 0x18;
        value += record[5] << 0x10;
        value += record[6] << 8;
        *values1++ = value + record[7];
        value = record[8];
        value <<= 0x18;
        value += record[9] << 0x10;
        value += record[0xA] << 8;
        *values2++ = value + record[0xB];
        face->vtxNo[i] = (record[0] << 8) + record[1];
        if (record[3] != 0xFF) {
            temp = face->vtxNo[i];
            normals = hmf->srcNrm;
            normals[temp * 3 + 0] = normals[temp * 3 + 1] = normals[temp * 3 + 2] = 0;
            hasColor = -1;
        }
        record += step;
        i++;
    }
    face->matNo = (record[0] << 8) + record[1];
    if (hasColor != 0) {
        face->vtxNum |= 0x80;
    }
    coords1 = &((u16 *)hmf->srcVtx)[face->vtxNo[0] * 3];
    coords2 = &((u16 *)hmf->srcVtx)[face->vtxNo[1] * 3];
    coords3 = &((u16 *)hmf->srcVtx)[face->vtxNo[2] * 3];
    HmfFaceNormalMake(face->normal, coords1, coords2, coords3);
    if (HmfMaterialChunkP != NULL) {
        *flags |= hmf->materials[face->matNo].attr;
        if (count == 2) {
            face->texNo = -1;
        } else {
            face->texNo = (record[2] << 8) + record[3];
            if (face->texNo != -1) {
                tex = hmf->texAttrs[face->texNo].tex;
                if (tex->fmt == G_IM_FMT_IA || tex->fmt == G_IM_FMT_I || tex->siz == G_IM_SIZ_32b) {
                    *flags |= 1;
                }
            }
        }
    }
}

// Face normal of three points, scaled to signed bytes.
void HmfFaceNormalMake(s8 *normal, u16 *vtx, u16 *v1, u16 *v2) {
    s32 diffX1;
    s32 diffX2;
    s32 diffY1;
    s32 diffY2;
    s32 diffZ1;
    s32 diffZ2;
    f32 crossX;
    f32 crossY;
    f32 crossZ;
    f32 scale;
    s32 a;

    a = vtx[0];
    diffX1 = a - v1[0];
    diffX2 = v2[0] - a;
    a = vtx[1];
    diffY1 = a - v1[1];
    diffY2 = v2[1] - a;
    a = vtx[2];
    diffZ1 = a - v1[2];
    diffZ2 = v2[2] - a;

    crossX = (s16)diffX1 * (s16)diffY2 - (s16)diffY1 * (s16)diffX2;
    crossY = (s16)diffY1 * (s16)diffZ2 - (s16)diffZ1 * (s16)diffY2;
    crossZ = (s16)diffZ1 * (s16)diffX2 - (s16)diffX1 * (s16)diffZ2;

    scale = 127.0f / kmc_sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ);

    normal[0] = (crossX != 0.0f) ? (crossX * scale) : 0;
    normal[1] = (crossY != 0.0f) ? (crossY * scale) : 0;
    normal[2] = (crossZ != 0.0f) ? (crossZ * scale) : 0.0f;
}

// Copy the name with this index from STRG into out, keeping only the part after the last '/' and at most 27 characters. Returns the name's hash.
s16 HmfStringGet(HmfData *hmf, void *out, s16 index) {
    u8 *data;
    u8 *src;
    u8 *dst;
    s16 sum;
    s16 i;
    s16 j;
    s16 len;

    data = HmfStrgData;
    sum = data[8];
    sum = (sum << 8) + data[9];
    if (sum == 0) {
        ((u8 *)out)[0] = 0;
        return 0;
    }
    data += 0xA;
    src = data + sum;
    for (i = 0; i < index; i++) {
        src += data[0];
        data++;
    }
    len = data[0];
    dst = out;
    i = 0;
    sum = 0;
    j = 0;
    for (; i < len; i++) {
        if (j >= 0x1B) {
            *dst = 0;
            return sum;
        }
        if (src[0] == 0x2F) {
            dst = out;
            sum = 0;
            j = 0;
            src++;
        } else {
            *dst = src[0];
            src++;
            sum += (j + 1) * *dst;
            dst++;
            j++;
        }
    }
    *dst = 0;
    return sum;
}

// Hash of a name: the sum of each character times its position.
s16 HmfStringHash(const char *name) {
    s32 sum = 0;
    s16 i = 1;
    u8 c = *(u8 *)name;

    while (c != 0 && i < 28) {
        sum += i * c;
        name++;
        i++;
        c = *(u8 *)name;
    }
    return sum;
}

// Load the shape targets from the DISP chunks: vertex numbers, offsets and normals.
s32 HmfShapeLoad(HmfData *hmf) {
    u8 *data;
    u8 *src;
    HmfDispData *entry;
    s16 *indices;
    s16 *coords;
    u8 *colors;
    HmfFloatBits scale;
    s32 size;
    s16 dispCount;
    s16 dispIndex;
    s16 vtxCount;
    s16 count;
    s16 j;

    data = hmf->chunks;
    dispCount = 0;

    while (1) {
        data = HmfChunkFind(HMF_TAG_DISP, data, hmf->fileEnd);
        if (data == NULL) {
            break;
        }
        data = HmfChunkNext(data + 4);
        dispCount++;
    }

    if (dispCount == 0) {
        hmf->shapeNum = 0;
        hmf->shapes = NULL;
        return 0;
    }

    hmf->shapes = HuMemAllocTag(dispCount * sizeof(HmfDispData), Hu3DMallocTag);
    hmf->shapeNum = dispCount;
    data = hmf->chunks;
    dispIndex = 0;

    while (1) {
        data = HmfChunkFind(HMF_TAG_DISP, data, hmf->fileEnd);
        if (data == NULL) {
            break;
        }

        if (data[0xC] == HMF_DISP_SHAPE) {
            entry = &hmf->shapes[dispIndex];
            entry->nameHash = HmfStringGet(hmf, entry, (data[8] << 8) + data[9]);
            vtxCount = (data[0xA] << 8) + data[0xB];
            count = vtxCount;
            entry->vtxNum = count;
            size = vtxCount * 2;
            indices = HuMemAllocTag(size, Hu3DMallocTag);
            entry->vtxNo = indices;
            size += vtxCount;
            coords = HuMemAllocTag(size * 2, Hu3DMallocTag);
            entry->pos = coords;
            colors = HuMemAllocTag(size, Hu3DMallocTag);
            entry->normal = colors;
            entry->unk20 = (data[0xD] << 8) + data[0xE];
            scale.word = (data[0xF] << 0x18) + (data[0x10] << 0x10) + (data[0x11] << 8) + data[0x12];
            scale.single *= 5.0f;
            entry->scale = scale.single;
            src = data + 0x13;
            for (j = 0; j < count; j++) {
                indices[0] = (src[0] << 8) + src[1];
                coords[0] = (s16)((src[2] << 8) + src[3]) * scale.single;
                coords[1] = (s16)((src[4] << 8) + src[5]) * scale.single;
                coords[2] = (s16)((src[6] << 8) + src[7]) * scale.single;
                if (((s8 *)hmf->srcNrm)[indices[0] * 3 + 0] == 0 && ((s8 *)hmf->srcNrm)[indices[0] * 3 + 1] == 0 && ((s8 *)hmf->srcNrm)[indices[0] * 3 + 2] == 0) {
                    colors[0] = colors[1] = colors[2] = 0;
                } else {
                    colors[0] = src[8];
                    colors[1] = src[9];
                    colors[2] = src[0xA];
                }
                indices++;
                coords += 3;
                colors += 3;
                src += 0xB;
            }
        }
        data = HmfChunkNext(data + 4);
        dispIndex++;
    }
    HmfShapeMotionLoad(hmf);
    return 1;
}

// Load the MTN1 tracks that change the shape, turning their target names into shape numbers.
s32 HmfShapeMotionLoad(HmfData *hmf) {
    char buf[0x20];
    u8 *data;
    u8 *sub2;
    u8 *cur;
    HmfMtnData *entry;
    s16 id;
    s16 cnt;
    s16 count2;
    s16 mtnCount;
    s16 subCount;
    s32 subCount1;
    s16 i;
    s16 k;
    s16 m;

    data = hmf->chunks;
    mtnCount = 0;
    while (1) {
        data = HmfChunkFind(HMF_TAG_MTN1, data, hmf->fileEnd);
        if (data == NULL) {
            break;
        }
        cur = data + 0xD;
        subCount1 = data[0xA];
        for (i = 0; i < subCount1; i++) {
            if (cur[2] == HMF_TRACK_SHAPE) {
                mtnCount++;
            }
            cur += ((cur[0] << 8) + cur[1]) + 2;
        }
        data = HmfChunkNext(data + 4);
    }
    if (mtnCount == 0) {
        hmf->shapeMotions = NULL;
        return 0;
    }
    hmf->shapeMotions = HuMemAllocTag(mtnCount * sizeof(HmfMtnData), Hu3DMallocTag);
    hmf->shapeMtnNum = mtnCount;
    data = hmf->chunks;
    mtnCount = 0;
    while (1) {
        data = HmfChunkFind(HMF_TAG_MTN1, data, hmf->fileEnd);
        if (data == NULL) {
            break;
        }
        subCount = data[0xA];
        sub2 = data + 0xD;
        entry = &hmf->shapeMotions[mtnCount];
        for (i = 0; i < subCount; i++) {
            cur = sub2;
            sub2 += ((cur[0] << 8) + cur[1]) + 2;
            if (cur[2] == HMF_TRACK_SHAPE) {
                cur += 3;
                entry->unk00 = (cur[0] << 8) + cur[1];
                cnt = (cur[2] << 8) + cur[3];
                count2 = cnt;
                entry->frameNum = count2;
                entry->shapeNo = HuMemAllocTag(cnt * 2, Hu3DMallocTag);
                cur += 4;
                for (k = 0; k < count2; k++) {
                    id = HmfStringGet(hmf, buf, (cur[0] << 8) + cur[1]);
                    for (m = 0; m < hmf->shapeNum; m++) {
                        if (id == hmf->shapes[m].nameHash && strcmp(hmf->shapes[m].name, buf) == 0) {
                            break;
                        }
                    }
                    if (m == hmf->shapeNum) {
                        entry->shapeNo[k] = 0;
                    } else {
                        entry->shapeNo[k] = m;
                    }
                    cur += 2;
                }
                mtnCount++;
            }
        }
        data = HmfChunkNext(data + 4);
    }
    return 1;
}

// Read the position of a named point (record type 0x61).
void HmfPointLoad(HmfData *hmf, void *record, s16 index) {
    u8 *data;
    HmfMapData *entry;
    s32 value;

    data = record;
    entry = &hmf->points[index];
    value = ((data[0] << 0x18) + (data[1] << 0x10)) + (data[2] << 8);
    entry->x.word = value + data[3];
    // NO-EFFECT-REVIEW: the shift only goes through a variable because the ROM's registers don't match without it.
    value = 0x10;
    value = ((data[4] << 0x18) + (data[5] << value)) + (data[6] << 8);
    entry->y.word = value + data[7];
    value = ((data[8] << 0x18) + (data[9] << 0x10)) + (data[10] << 8);
    entry->z.word = value + data[11];
}

// Load the camera: the points it stands at and looks at, the one above it, and its angle.
s32 HmfCameraLoad(HmfData *hmf, void *cameraData) {
    char name[0x20];
    u8 *data = cameraData;
    HmfCameraData *view = hmf->camera;
    s32 value;
    s16 id;
    s16 i;

    value = HmfStringGet(hmf, name, (data[0] << 8) + data[1]);
    id = value;
    for (i = 0; i < hmf->pointNum; i++) {
        if (id == hmf->points[i].nameHash) {
            break;
        }
    }
    if (i == hmf->pointNum) {
        return 0;
    }
    view->pos.x = hmf->points[i].x.single;
    view->pos.y = hmf->points[i].y.single;
    view->pos.z = hmf->points[i].z.single;
    view->posNo = i;
    id = HmfStringGet(hmf, name, (data[2] << 8) + data[3]);
    for (i = 0; i < hmf->pointNum; i++) {
        if (id == hmf->points[i].nameHash) {
            break;
        }
    }
    if (i == hmf->pointNum) {
        return 0;
    }
    view->at.x = hmf->points[i].x.single;
    view->at.y = hmf->points[i].y.single;
    view->at.z = hmf->points[i].z.single;
    view->atNo = i;
    id = HmfStringGet(hmf, name, (data[4] << 8) + data[5]);
    for (i = 0; i < hmf->pointNum; i++) {
        if (id == hmf->points[i].nameHash) {
            break;
        }
    }
    if (i == hmf->pointNum) {
        return 0;
    }
    view->up.x = hmf->points[i].x.single;
    view->up.y = hmf->points[i].y.single;
    view->up.z = hmf->points[i].z.single;
    view->upNo = i;
    value = (data[6] << 24) + (data[7] << 16) + (data[8] << 8);
    view->fov = value + data[9];
    return 1;
}

// Apply the MODE chunk's settings, such as the rotation order.
void HmfModeLoad(HmfData *hmf) {
    u8 *data;
    s32 value;

    data = HmfModeData;
    value = data[0xC];
    value <<= 0x18;
    value += data[0xD] << 0x10;
    value += data[0xE] << 8;
    value += data[0xF];
    if (value & 2) {
        HmfModeApplyF = 1;
    } else {
        HmfModeApplyF = 0;
    }
    // The order of the three rotations: 'E' means X, Y, Z.
    if (HmfModeData[0x1C] == 'E') {
        hmf->rotApply = Hu3DMtxRotApply;
        hmf->rotMake = HuMtxRotXYZF;
    } else {
        hmf->rotApply = Hu3DMtxRotApplyZXY;
        hmf->rotMake = Hu3DMtxRotMake;
    }
}
