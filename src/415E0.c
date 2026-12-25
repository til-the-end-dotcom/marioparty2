/*
 * Game thread: starts every system, then runs the processes on every other retrace.
 *
 * Mario Party 3: src/main.c.
 */
#include "common.h"
#include "engine/sched.h"
#include "engine/debug.h"
#include "rom.h"
#include "libfuncs.h"

#define INTR_MESG_BUF_SIZE 256
#define OTHER_MESG_BUF_SIZE 8

#define FRAME_BUFFER_MAX 3
#define FRAME_BUFFER_SIZE (320 * 240 * sizeof(u16))
#define FRAME_BUFFER_SEGMENT 2

extern u64 *HuGfxStackTbl[4]; // buffers for HuGfxStackSet
extern s32 HuGfxUcodeTbl[]; // graphics microcodes for HuGfxUcodeTableSet
extern s32 HuGfxPendingFrameCnt;
extern OSMesgQueue gameThreadMesgQ;

void HuFrameBufferClear(s16 count);

// The game thread: set everything up, then run the processes every other retrace. No more than 3 frames are left waiting to be drawn. Stops at the reset button. PAL consoles hang here.
void HuMainThread(void) {
    s32 lastTick;
    s32 done;
    SchedClient intrClient;
    OSMesg intrMesgBuf[INTR_MESG_BUF_SIZE];
    SchedClient otherClient;
    OSMesg otherMesgBuf[OTHER_MESG_BUF_SIZE];
    OSMesg msg;

    lastTick = 0;
    done = FALSE;

    HuMemHeapInitPerm((void *)0x80140000, 0x1A0000);
    HuMemHeapInitTemp((void *)0x80128000, 0x18000);

    if (osTvType == OS_TV_NTSC) {
        InitScheduler(2, 1);
    } else {
        InitScheduler(0x1E, 1);
    }

    HuFrameBufferClear(FRAME_BUFFER_MAX);
    if (osTvType == OS_TV_PAL) {
        while (TRUE) {}
    }

    omVideoModeCur = 3;
    HuGfxInit(HuFrameBufTbl, FRAME_BUFFER_MAX, FRAME_BUFFER_SEGMENT, HuGfxStackTbl, HuGfxUcodeTbl);
    HuProfInit(0, 0x20, 0xD2, 0x20, 0xD4);
    InitSI();
    InitController(MAX_PLAYERS, 1);
    InitVibrator();
    ContDataInit();
    dmaInit();
    DataInit(mainfs_ROM_START);
    HuPrcInit();

    osCreateMesgQueue(&HuGameThreadMesgQ, intrMesgBuf, INTR_MESG_BUF_SIZE);
    AddSchedulerClient(&intrClient, &HuGameThreadMesgQ, SCHED_EVENT_RETRACE);
    osCreateMesgQueue(&gameThreadMesgQ, otherMesgBuf, OTHER_MESG_BUF_SIZE);
    AddSchedulerClient(&otherClient, &gameThreadMesgQ, SCHED_EVENT_RESET);

    FlushController();
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    HuGfxFrameRetraceSet(2);
    HuPrcCreate(GameBootProc, 1, 0, 0);

    while (!done) {
        if (osRecvMesg(&gameThreadMesgQ, &msg, OS_MESG_NOBLOCK) != -1) {
            done = TRUE;
            break;
        }

        osRecvMesg(&HuGameThreadMesgQ, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case SCHED_EVENT_RETRACE: {
                s32 count;
                s16 profile;

                HuProfGfxReset();
                profile = HuProfGfxSampleStart(0xC8, 0, 0);
                if (nnRetraceCount - lastTick >= 2) {
                    lastTick = nnRetraceCount;
                    if (HuGfxPendingFrameCnt < omVideoModeCur) {
                        FlushController();
                        ContDataUpdate();
                        count = Hu3DDrawCnt;
                        HuPrcCall(1);
                        if (count != Hu3DDrawCnt) {
                            HuGfxPendingFrameCnt++;
                        }
                        HuProfGfxSampleEnd(profile);
                        HuProfGfxCopy();
                    }
                }
                break;
            }

            case GFX_MESG_FRAME_DONE:
                HuGfxPendingFrameCnt--;
                Hu3DModelFrameCnt++;
                break;

            case SCHED_EVENT_RESET:
                done = TRUE;
                break;
        }
    }

    while (TRUE) {}
}

// Clear the frame buffers.
void HuFrameBufferClear(s16 count) {
    s16 i;

    for (i = 0; i < count; i++) {
        memset(HuFrameBufTbl[i], 0, FRAME_BUFFER_SIZE);
    }
}
