/*
 * Audio thread (HuAudMgr), which builds one audio task per frame and loads samples from the cartridge,
 * and the reading of the controllers.
 *
 * Mario Party 3: src/8F20.c for audio, src/pad.c for the controllers.
 */
#include "common.h"
#include "types.h"
#include "libfuncs.h"
#include "engine/debug.h"

typedef struct AudioTask {
    /* 0x00 */ OSTask task;
    /* 0x40 */ OSMesgQueue *completionQueue;
    /* 0x44 */ OSMesg completionMessage;
} AudioTask;

// Message that comes back when the task of a frame is done.
typedef struct AudioFrameMsg {
    /* 0x00 */ s16 type;
    /* 0x04 */ struct AudioFrame *frame;
} AudioFrameMsg;

// Like AudioInfo of the libultra audio demos.
typedef struct AudioFrame {
    /* 0x00 */ void *data; // the samples that the task makes
    /* 0x04 */ s16 samples;
    /* 0x08 */ AudioTask task;
    /* 0x50 */ AudioFrameMsg msg;
} AudioFrame;

// Like AMAudioMgr of the libultra audio demos.
typedef struct AudioManager {
    /* 0x000 */ Acmd *commandLists[2];
    /* 0x008 */ AudioFrame *frames[3];
    /* 0x018 */ OSThread thread;
    /* 0x1C8 */ OSMesgQueue eventQueue;
    /* 0x1E0 */ OSMesg eventMessages[8];
    /* 0x200 */ OSMesgQueue replyQueue;
    /* 0x218 */ OSMesg replyMessages[8];
    /* 0x238 */ ALGlobals globals;
} AudioManager;

typedef struct DmaNode {
    /* 0x00 */ ALLink link;
    /* 0x08 */ u32 romAddress;
    /* 0x0C */ u32 lastUsedFrame;
    /* 0x10 */ u32 ramAddress;
} DmaNode;

typedef struct DmaState {
    /* 0x00 */ DmaNode *active;
    /* 0x04 */ DmaNode *free;
} DmaState;

extern AudioManager HuAudMgr;
extern u32 HuAudFrameSampleMax;
extern u32 HuAudDmaFrameCnt;
extern u32 HuAudDmaMesgNum;
extern u32 HuAudDmaBufSize;
extern u32 HuAudDmaLifetime;
extern u32 HuAudCmdListNo;

extern OSIoMesg HuAudDmaIoMesgBuf[];
extern OSMesgQueue HuAudDmaMesgQ;
extern void *HuAudPiHandle;
extern DmaState HuAudDmaState;
extern SchedClient HuAudSchedClient;
extern void *HuAudSchedTaskMesgQ;
extern void *HuPadSerialMesgBuf;
extern HuSiMessage HuPadReadSiMesgTbl[];
extern s8 HuPadStkXHist[][8];
extern s8 HuPadStkYHist[][8];
extern s16 HuPadReadCntLast;
extern u32 HuAudExtraSamples;
extern u32 HuAudFrameSampleNum;
extern u32 HuAudFrameSampleMin;
extern OSMesg HuAudDmaMesgBuf[];

void HuAudSchedClientSet(s32 unused, s32 removeClient);
void HuAudThreadProc(void *arg);
s32 HuAudFrameBuild(AudioFrame *frame, AudioFrame *prev);
void HuAudFrameDone(AudioFrame *frame);
s32 HuAudDmaCallback(s32 addr, s32 len, void *state);
void *HuAudDmaNew(void **state);
void HuAudDmaClean(void);
void HuAudTaskBuild(AudioTask *audioTask, OSMesg message, Acmd *commandEnd);

// Set up the synthesizer, the sample buffers and the audio frames. Returns 0 on success, or the number of the allocation step that failed.
s32 HuAudMgrInit(HuAudSettings *config, ALHeap *heap) {
    ALSynConfig synthConfig;
    DmaNode *dmaNodes;
    f32 sampleCount;
    s32 i;

    synthConfig.outputRate = osAiSetFrequency(config->outputFrequency);
    HuAudExtraSamples = config->synthFlags;

    sampleCount = (f32)config->frequencyFactor * (f32)synthConfig.outputRate /
                  (f32)config->frequencyDivisor;

    HuAudFrameSampleNum = (s32)sampleCount;
    if ((f32)HuAudFrameSampleNum < sampleCount) {
        HuAudFrameSampleNum++;
    }

    if (HuAudFrameSampleNum & 0xF) {
        HuAudFrameSampleNum = (HuAudFrameSampleNum & ~0xF) + 16;
    }
    HuAudFrameSampleMin = HuAudFrameSampleNum - 16;
    HuAudFrameSampleMax = HuAudFrameSampleNum + HuAudExtraSamples + 16;

    if (config->fxParams != NULL) {
        synthConfig.fxType = AL_FX_CUSTOM;
        synthConfig.params = config->fxParams;
    } else {
        synthConfig.fxType = AL_FX_NONE;
        synthConfig.params = NULL;
    }

    synthConfig.maxVVoices = synthConfig.maxPVoices = config->maxVoices;
    synthConfig.maxUpdates = config->maxUpdates;
    synthConfig.dmaproc = (void *)HuAudDmaNew;
    synthConfig.heap = heap;
    synthConfig.maxFXbusses = 0;
    alInit(&HuAudMgr.globals, &synthConfig);

    HuAudCmdListNo = 0;
    HuAudDmaMesgNum = 0;
    HuAudDmaFrameCnt = 0;
    HuAudDmaBufSize = config->dmaBufferSize;
    HuAudDmaLifetime = config->bufferLifetime;

    dmaNodes = HuSndAlloc(
        config->numDmaBuffers * sizeof(DmaNode));
    if (dmaNodes == NULL) {
        return 1;
    }

    dmaNodes[config->numDmaBuffers - 1].link.next = NULL;
    dmaNodes[0].link.next = NULL;
    dmaNodes[0].link.prev = NULL;

    for (i = 0; i < config->numDmaBuffers - 1; i++) {
        alLink(&dmaNodes[i + 1].link, &dmaNodes[i].link);

        dmaNodes[i].ramAddress =
            (u32)HuSndAlloc(HuAudDmaBufSize);

        if (dmaNodes[i].ramAddress == 0) {
            return 1;
        }
    }

    dmaNodes[i].ramAddress =
        (u32)HuSndAlloc(HuAudDmaBufSize);

    if (dmaNodes[i].ramAddress == 0) {
        return 1;
    }

    HuAudDmaState.active = NULL;
    HuAudDmaState.free = dmaNodes;
    HuAudPiHandle = config->piHandle;

    for (i = 0; i < 2; i++) {
        HuAudMgr.commandLists[i] = HuSndAlloc(config->numAiBuffers * sizeof(Acmd));

        if (HuAudMgr.commandLists[i] == NULL) {
            return 2;
        }
    }

    for (i = 0; i < 3; i++) {
        HuAudMgr.frames[i] = HuSndAlloc(
            sizeof(AudioFrame));

        if (HuAudMgr.frames[i] == NULL) {
            return 3;
        }

        HuAudMgr.frames[i]->msg.type = 0;
        HuAudMgr.frames[i]->msg.frame = HuAudMgr.frames[i];

        HuAudMgr.frames[i]->data =
            HuSndAlloc(HuAudFrameSampleMax * 4);

        if (HuAudMgr.frames[i]->data == NULL) {
            return 4;
        }
    }

    return 0;
}

// Create the queues and start the audio thread.
void HuAudMgrStart(HuAudSettings *config) {
    osCreateMesgQueue(&HuAudMgr.replyQueue, HuAudMgr.replyMessages, 8);
    osCreateMesgQueue(&HuAudDmaMesgQ, HuAudDmaMesgBuf, 40);
    HuAudSchedClientSet(config->schedClient, 0);
    osCreateThread(&HuAudMgr.thread, config->threadId, HuAudThreadProc, NULL, &HuAudSchedTaskMesgQ, config->threadPriority);
    osStartThread(&HuAudMgr.thread);
}

// Stop the audio thread and unregister it.
void HuAudMgrStop(HuAudSettings *config) {
    osDestroyThread(&HuAudMgr.thread);
    alClose(&HuAudMgr.globals);
    HuAudSchedClientSet(config->schedClient, 1);
}

// Audio thread. Message 1 is a retrace, 2 the reset button, 10 quit.
void HuAudThreadProc(void *arg) {
    OSMesg msg;
    AudioFrameMsg *frameMsg;
    s32 done = 0;
    AudioFrame *frame = NULL;

    while (!done) {
        osRecvMesg(&HuAudMgr.eventQueue, &msg, OS_MESG_BLOCK);
        switch ((u32)msg) {
            case SCHED_EVENT_RETRACE:
                if (HuAudFrameBuild(HuAudMgr.frames[HuAudDmaFrameCnt % 3], frame)) {
                    osRecvMesg(&HuAudMgr.replyQueue, (OSMesg *)&frameMsg, OS_MESG_BLOCK);
                    HuAudFrameDone(frameMsg->frame);
                    frame = frameMsg->frame;
                    HuSndMusUpdate();
                    HuSndSeUpdate();
                }
                break;
            case SCHED_EVENT_RESET:
                HuSndMusPlayersKill();
                done = 1;
                HuSndSeVoicesStop();
                break;
            case 10:
                done = 1;
                break;
        }
    }
    alClose(&HuAudMgr.globals);
}

// Build and send one audio frame and queue the previous one for playback. A slightly shorter frame is made when the audio output is running ahead.
s32 HuAudFrameBuild(AudioFrame *frame, AudioFrame *prev) {
    s32 cmdLen;
    s16 *outBuf;
    Acmd *cmdEnd;

    HuAudDmaClean();
    outBuf = (s16 *)osVirtualToPhysical(frame->data);
    if (prev != NULL) {
        osAiSetNextBuffer(prev->data, prev->samples << 2);
    }
    frame->samples = ((HuAudFrameSampleNum - (osAiGetLength() >> 2) + HuAudExtraSamples) & ~0xF) + 16;
    if (frame->samples < HuAudFrameSampleMin) {
        frame->samples = HuAudFrameSampleMin;
    }
    cmdEnd = alAudioFrame(HuAudMgr.commandLists[HuAudCmdListNo], &cmdLen, outBuf, frame->samples);
    if (cmdLen == 0) {
        return 0;
    }
    HuAudTaskBuild(&frame->task, &frame->msg, cmdEnd);
    osSendMesg(HuAudSchedTaskMesgQ, &frame->task, OS_MESG_BLOCK);
    HuAudCmdListNo ^= 1;
    return 1;
}

// Does nothing.
void HuAudFrameDone(AudioFrame *frame) {
}

// Sample read callback: the address of the data in RAM, loading it from ROM if needed.
s32 HuAudDmaCallback(s32 addr, s32 len, void *state) {
    void *foundBuffer;
    s32 delta, addrEnd, buffEnd;
    DmaNode *dmaPtr, *lastDmaPtr;
    OSIoMesg *mesg;

    lastDmaPtr = NULL;
    dmaPtr = HuAudDmaState.active;
    addrEnd = addr + len;

    while (dmaPtr != NULL) {
        buffEnd = dmaPtr->romAddress + HuAudDmaBufSize;
        if (dmaPtr->romAddress > addr) {
            break;
        } else if (addrEnd <= buffEnd) {
            dmaPtr->lastUsedFrame = HuAudDmaFrameCnt;
            foundBuffer = (u8 *)dmaPtr->ramAddress + addr - dmaPtr->romAddress;
            return osVirtualToPhysical(foundBuffer);
        }
        lastDmaPtr = dmaPtr;
        dmaPtr = (DmaNode *)dmaPtr->link.next;
    }

    dmaPtr = HuAudDmaState.free;
    if (dmaPtr == NULL) {
        return osVirtualToPhysical(HuAudDmaState.active);
    }

    HuAudDmaState.free = (DmaNode *)dmaPtr->link.next;
    alUnlink(&dmaPtr->link);

    if (lastDmaPtr != NULL) {
        alLink(&dmaPtr->link, &lastDmaPtr->link);
    } else if (HuAudDmaState.active != NULL) {
        lastDmaPtr = HuAudDmaState.active;
        HuAudDmaState.active = dmaPtr;
        dmaPtr->link.next = &lastDmaPtr->link;
        dmaPtr->link.prev = NULL;
        lastDmaPtr->link.prev = &dmaPtr->link;
    } else {
        HuAudDmaState.active = dmaPtr;
        dmaPtr->link.next = NULL;
        dmaPtr->link.prev = NULL;
    }

    foundBuffer = (void *)dmaPtr->ramAddress;
    delta = addr & 1;
    addr -= delta;
    dmaPtr->romAddress = addr;
    dmaPtr->lastUsedFrame = HuAudDmaFrameCnt;

    mesg = &HuAudDmaIoMesgBuf[HuAudDmaMesgNum++];
    mesg->hdr.pri = OS_MESG_PRI_NORMAL;
    mesg->hdr.retQueue = &HuAudDmaMesgQ;
    mesg->dramAddr = foundBuffer;
    mesg->devAddr = addr;
    mesg->size = HuAudDmaBufSize;
    osEPiStartDma((OSPiHandle *)HuAudPiHandle, mesg, OS_READ);

    return osVirtualToPhysical(foundBuffer) + delta;
}

// Gives the synthesizer the sample read callback and its state.
void *HuAudDmaNew(void **state) {
    *state = &HuAudDmaState;
    return (void *)HuAudDmaCallback;
}

// Clear finished ROM reads and free sample buffers that have gone unused.
void HuAudDmaClean(void) {
    s32 i;
    OSMesg message;
    DmaNode *node;
    DmaNode *next;

    for (i = 0; (u32)i < HuAudDmaMesgNum; i++) {
        osRecvMesg(&HuAudDmaMesgQ, &message, OS_MESG_NOBLOCK);
    }
    node = HuAudDmaState.active;
    while (node != NULL) {
        next = (DmaNode *)node->link.next;
        if (node->lastUsedFrame + HuAudDmaLifetime < HuAudDmaFrameCnt) {
            if (HuAudDmaState.active == node) {
                HuAudDmaState.active = next;
            }
            alUnlink(&node->link);
            if (HuAudDmaState.free != NULL) {
                alLink(&node->link, &HuAudDmaState.free->link);
            } else {
                HuAudDmaState.free = node;
                node->link.next = NULL;
                node->link.prev = NULL;
            }
        }
        node = next;
    }
    HuAudDmaMesgNum = 0;
    HuAudDmaFrameCnt++;
}

// Register the audio thread with the scheduler (retrace and reset), or remove it.
void HuAudSchedClientSet(s32 unused, s32 removeClient) {
    if (removeClient != 0) {
        RemoveSchedulerClient(&HuAudSchedClient);
    } else {
        osCreateMesgQueue(&HuAudMgr.eventQueue, HuAudMgr.eventMessages, 8);
        HuAudSchedTaskMesgQ = &nnAudioTaskMesgQ;
        AddSchedulerClient(&HuAudSchedClient, &HuAudMgr.eventQueue, SCHED_EVENT_RETRACE | SCHED_EVENT_RESET);
    }
}

// Fill in the RSP task for a finished command list.
void HuAudTaskBuild(AudioTask *audioTask, OSMesg message, Acmd *commandEnd) {
    audioTask->completionQueue = &HuAudMgr.replyQueue;
    audioTask->completionMessage = message;
    audioTask->task.t.data_ptr = (u64 *)HuAudMgr.commandLists[HuAudCmdListNo];
    audioTask->task.t.data_size = (commandEnd - HuAudMgr.commandLists[HuAudCmdListNo]) * sizeof(Acmd);
    audioTask->task.t.type = M_AUDTASK;
    audioTask->task.t.ucode_boot = (u64 *)rspbootTextStart;
    audioTask->task.t.ucode_boot_size = (u32)rspbootTextEnd - (u32)rspbootTextStart;
    audioTask->task.t.flags = 0;
    audioTask->task.t.ucode = (u64 *)aspMainTextStart;
    audioTask->task.t.ucode_data = (u64 *)aspMainDataStart;
    audioTask->task.t.ucode_data_size = SP_UCODE_DATA_SIZE;
    audioTask->task.t.dram_stack = NULL;
    audioTask->task.t.dram_stack_size = 0;
    audioTask->task.t.output_buff = NULL;
    audioTask->task.t.output_buff_size = NULL;
    audioTask->task.t.yield_data_ptr = NULL;
    audioTask->task.t.yield_data_size = 0;
}

// Count the connected controllers, up to *channel, and clear their state.
s32 _InitController(u16 *channel) {
    OSContStatus contStat[MAXCONTROLLERS];
    u8 pattern;
    s16 i;

    osContInit(&siEventMesgQ, &pattern, contStat);

    HuPadReadCnt = HuPadTakeNo = HuPadReadNo = 0;
    gNumOfControllers = 0;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        if (((pattern >> i) & 1) && ((contStat[i].errno & CONT_NO_RESPONSE_ERROR) == 0)) {
            if (++gNumOfControllers == *channel) {
                break;
            }
        }

        HuPadBtn[i] =
            HuPadBtnDown[i] =
                HuPadBtnPrev[i] =
                    HuPadBtnRep[i] =
                        0;
        HuPadStkXAccum[i] =
            HuPadStkYAccum[i] =
                0;
        HuPadStkY[i] = 0;
        HuPadStkX[i] = 0;
        HuPadConnectedF[i] = 0;
    }

    osContSetCh(*channel);
    return 0;
}

// Set up controller reading. Bit 0 of flags reads automatically every retrace. Returns the number of controllers.
s16 InitController(s16 ch, s32 flags) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, (void *)&_InitController, &ch, SI_WAIT_BLOCK);

    HuPadAutoReadF = 0;

    if (flags & 1) {
        SetAutoReadController();
    }

    SetStickValueLimit(0x46, 0x46);
    osCreateMesgQueue(&HuPadSerialMesgQ, &HuPadSerialMesgBuf, 1);
    osSendMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);

    return gNumOfControllers;
}

// Read the pads into the ring. Runs on the SI thread. Skipped if the ring is full.
s32 _ReadController(s32 unused) {
    osRecvMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);

    if (HuPadReadCnt < 8) {
        osSendMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
        osContStartReadData(&siEventMesgQ);
        osRecvMesg(&siEventMesgQ, NULL, OS_MESG_BLOCK);
        osContGetReadData(&HuPadContData[HuPadReadNo * MAXCONTROLLERS]);
        osRecvMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);

        ++HuPadReadCnt;

        if (++HuPadReadNo >= 8) {
            HuPadReadNo = 0;
        }
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
    return 0;
}

// Ask the SI thread for one read, without waiting.
void ReadController(void) {
    osRecvMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
    if (HuPadReadCnt < 8) {
        RequestSIFunction(&HuPadReadSiMesgTbl[HuPadReadNo], &_ReadController, NULL, SI_WAIT_NONE);
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
}

// Set the largest stick value reported on each axis.
void SetStickValueLimit(s8 limitX, s8 limitY) {
    HuPadStkLimitX = limitX;
    HuPadStkLimitY = limitY;
}

// Take one read from the ring. Stick values within 9 of center become 0. Returns the number of reads that were waiting.
s16 UpdateController(void) {
    s16 i;
    s16 waiting;
    u16 buttons;
    OSContPad *pads;
    u8 temp;

    osRecvMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
    waiting = HuPadReadCnt;

    if (waiting != 0) {
        --HuPadReadCnt;

        pads = &HuPadContData[HuPadTakeNo * MAXCONTROLLERS];
        ++HuPadTakeNo;
        if (HuPadTakeNo >= 8) {
            HuPadTakeNo = 0;
        }

        for (i = 0; i < MAXCONTROLLERS; i++) {
            HuPadConnectedF[i] = pads[i].errno != CONT_NO_RESPONSE_ERROR;
            buttons =
                HuPadBtn[i] = pads[i].button;
            HuPadStkX[i] = pads[i].stick_x;
            HuPadStkXAccum[i] = HuPadStkX[i];
            HuPadStkYAccum[i] =
                HuPadStkY[i] = pads[i].stick_y;
            HuPadBtnDown[i] = buttons & (buttons ^ HuPadBtnPrev[i]);
            if (HuPadBtnPrev[i] == buttons) {
                if (!(--HuPadRepTimer[i] & 0xFF)) {
                    HuPadBtnRep[i] = buttons;
                    HuPadRepTimer[i] = 0xA;
                } else {
                    HuPadBtnRep[i] = 0;
                }
            } else {
                HuPadBtnRep[i] = HuPadBtnDown[i];
                HuPadRepTimer[i] = 0x1E;
            }

            temp = HuPadStkX[i] + 9;

            if (temp < 0x13) {
                HuPadStkX[i] = 0;
            } else if (HuPadStkX[i] > HuPadStkLimitX) {
                HuPadStkX[i] = HuPadStkLimitX;
            } else if (HuPadStkX[i] < -HuPadStkLimitX) {
                HuPadStkX[i] = -HuPadStkLimitX;
            }

            temp = HuPadStkY[i] + 9;

            if (temp < 0x13) {
                HuPadStkY[i] = 0;
            } else if (HuPadStkY[i] > HuPadStkLimitY) {
                HuPadStkY[i] = HuPadStkLimitY;
            } else {
                if (HuPadStkY[i] < -HuPadStkLimitY) {
                    HuPadStkY[i] = -HuPadStkLimitY;
                }
            }
            HuPadBtnPrev[i] = buttons;
        }
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
    return waiting;
}

// Take all waiting reads: presses are combined and stick values summed.
s16 FlushController(void) {
    u16 buttons[2][MAXCONTROLLERS];
    s16 count;
    s16 i;

    count = 0;
    if (UpdateController() > 0) {
        for (i = 0; i < MAXCONTROLLERS; i++) {
            buttons[0][i] = HuPadBtnDown[i];
            buttons[1][i] = HuPadBtnRep[i];
            HuPadStkXAccum[i] = HuPadStkX[i];
            HuPadStkYAccum[i] = HuPadStkY[i];
            HuPadStkXHist[i][count] = HuPadStkX[i];
            HuPadStkYHist[i][count] = HuPadStkY[i];
        }
        count++;
        while (UpdateController() != 0) {
            for (i = 0; i < MAXCONTROLLERS; i++) {
                buttons[0][i] |= HuPadBtnDown[i];
                buttons[1][i] |= HuPadBtnRep[i];
                HuPadStkXAccum[i] += HuPadStkX[i];
                HuPadStkYAccum[i] += HuPadStkY[i];
                HuPadStkXHist[i][count] = HuPadStkX[i];
                HuPadStkYHist[i][count] = HuPadStkY[i];
            }
            count++;
        }
        for (i = 0; i < MAXCONTROLLERS; i++) {
            HuPadBtnDown[i] = buttons[0][i];
            HuPadBtnRep[i] = buttons[1][i];
        }
    }
    HuPadReadCntLast = count;
    return count;
}

// SI client that reads the pads every retrace.
void _AutoReadController(void) {
    _ReadController(0);
}

// Start automatic reading.
void SetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        ResetAutoReadController();
    }
    AddSIClient(&HuPadAutoReadClient, SI_CLIENT_RETRACE, &_AutoReadController);
    HuPadAutoReadF = 1;
}

// Stop automatic reading.
void ResetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        RemoveSIClient(&HuPadAutoReadClient);
    }
    HuPadAutoReadF = 0;
}

// TRUE if the controller answered the last read. Mario Party 3: CheckControllerRead
s32 HuGetPadInserted(s16 padNum) {
    return HuPadConnectedF[padNum];
}
