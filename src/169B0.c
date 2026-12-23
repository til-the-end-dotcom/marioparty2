#include "common.h"
#include "types.h"

typedef struct AudioTask {
    /* 0x00 */ OSTask task;
    /* 0x40 */ OSMesgQueue *completionQueue;
    /* 0x44 */ OSMesg completionMessage;
} AudioTask;

typedef struct AudioFrame {
    /* 0x00 */ void *commandList;
    /* 0x04 */ s16 samples;
    /* 0x08 */ AudioTask task;
    /* 0x50 */ s16 pendingCount;
    /* 0x54 */ struct AudioFrame *self;
} AudioFrame;

typedef struct AudioFrameMsg {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ AudioFrame *frame;
} AudioFrameMsg;

/// Like AMAudioMgr of the libultra audio demos.
typedef struct AudioManager {
    /* 0x000 */ u32 commandLists[2];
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

#define MAX_CONTROLLERS 4

extern AudioManager D_800D7908_D8508;
extern u32 D_800D7BB0_D87B0;
extern u32 D_800D7B98_D8798;
extern u32 D_800D7B9C_D879C;
extern u32 D_800D7BA0_D87A0;
extern u32 D_800D7BA4_D87A4;
extern u32 D_800D7BA8_D87A8;
extern u64 D_800B8590_B9190[];
extern u64 D_800B8660_B9260[];
extern u64 D_800D1480_D2080[];

void func_8009EB1C_9F71C(ALLink *link, ALLink *after);
void func_8009EB3C_9F73C(ALLink *link);
extern OSIoMesg D_800D7BC0_D87C0[];
extern OSMesgQueue D_800D7F80_D8B80;
extern void *D_800D8038_D8C38;
extern DmaState D_800D7B90_D8790;
extern SchedClient D_800D58F0_D64F0;
extern void *D_800D7900_D8500;
extern u8 D_800F8F40_F9B40[];
extern u16 D_8010163C_10223C[4];
extern void* D_800D81B8_D8DB8;
extern unkMesg D_800D8100_D8D00[];
extern s8 D_800FA700_FB300[][8];
extern s8 D_80101310_101F10[][8];
extern s16 D_80101500_102100;

void func_80016734_17334(void *unused, s32 removeClient);
void func_8009EAEC_9F6EC(ALGlobals *);
void func_8000FEFC_10AFC(void);
void func_80010070_10C70(void);
void func_800148C4_154C4(void);
void func_80014A60_15660(void);
void func_800161D4_16DD4(void *arg);
s32 func_80016320_16F20(AudioFrame *entry, AudioFrame *prev);
void func_8001644C_1704C(AudioFrame *frame);
s32 func_80016454_17054(s32 addr, s32 len, void *state);
void *func_80016608_17208(void **arg0);
typedef struct AudioInitConfig {
    u8 padding00[0x1C];
    u32 outputFrequency;
    s32 maxVoices;
    s32 maxUpdates;
    u32 padding28;
    s32 *fxParams;
    s32 numAiBuffers;
    s32 numDmaBuffers;
    s32 dmaBufferSize;
    s32 bufferLifetime;
    s32 frequencyFactor;
    s32 frequencyDivisor;
    u32 flags;
    u8 padding4C[0x10];
    /* 0x5C */ s32 threadPriority;
    /* 0x60 */ s32 threadId;
    /* 0x64 */ void *unk64;
    /* 0x68 */ void *piHandle;
} AudioInitConfig;
extern u32 D_800D7BB8_D87B8;
extern u32 D_800D7BB4_D87B4;
extern u32 D_800D7BAC_D87AC;
void func_8009EAC0_9F6C0(ALGlobals *globals, ALSynConfig *config);
void *func_8000EC10_F810(s32 size);
extern OSMesg D_800D7F98_D8B98[];

s32 func_80015DB0_169B0(AudioInitConfig *config, ALHeap *heap) {
    ALSynConfig synthConfig;
    DmaNode *dmaNodes;
    f32 sampleCount;
    s32 i;

    synthConfig.outputRate = osAiSetFrequency(config->outputFrequency);
    D_800D7BB8_D87B8 = config->flags;

    sampleCount = (f32)config->frequencyFactor * (f32)synthConfig.outputRate /
                  (f32)config->frequencyDivisor;

    D_800D7BB4_D87B4 = (s32)sampleCount;
    if ((f32)D_800D7BB4_D87B4 < sampleCount) {
        D_800D7BB4_D87B4++;
    }

    if (D_800D7BB4_D87B4 & 0xF) {
        D_800D7BB4_D87B4 = (D_800D7BB4_D87B4 & ~0xF) + 16;
    }
    D_800D7BAC_D87AC = D_800D7BB4_D87B4 - 16;
    D_800D7BB0_D87B0 = D_800D7BB4_D87B4 + D_800D7BB8_D87B8 + 16;

    if (config->fxParams != NULL) {
        synthConfig.fxType = AL_FX_CUSTOM;
        synthConfig.params = config->fxParams;
    } else {
        synthConfig.fxType = AL_FX_NONE;
        synthConfig.params = NULL;
    }

    synthConfig.maxVVoices = synthConfig.maxPVoices = config->maxVoices;
    synthConfig.maxUpdates = config->maxUpdates;
    synthConfig.dmaproc = (void *)func_80016608_17208;
    synthConfig.heap = heap;
    synthConfig.maxFXbusses = 0;
    func_8009EAC0_9F6C0(&D_800D7908_D8508.globals, &synthConfig);

    D_800D7BA8_D87A8 = 0;
    D_800D7B9C_D879C = 0;
    D_800D7B98_D8798 = 0;
    D_800D7BA0_D87A0 = config->dmaBufferSize;
    D_800D7BA4_D87A4 = config->bufferLifetime;

    dmaNodes = func_8000EC10_F810(
        config->numDmaBuffers * sizeof(DmaNode));
    if (dmaNodes == NULL) {
        return 1;
    }

    dmaNodes[config->numDmaBuffers - 1].link.next = NULL;
    dmaNodes[0].link.next = NULL;
    dmaNodes[0].link.prev = NULL;

    for (i = 0; i < config->numDmaBuffers - 1; i++) {
        func_8009EB1C_9F71C(&dmaNodes[i + 1].link, &dmaNodes[i].link);

        dmaNodes[i].ramAddress =
            (u32)func_8000EC10_F810(D_800D7BA0_D87A0);

        if (dmaNodes[i].ramAddress == 0) {
            return 1;
        }
    }

    dmaNodes[i].ramAddress =
        (u32)func_8000EC10_F810(D_800D7BA0_D87A0);

    if (dmaNodes[i].ramAddress == 0) {
        return 1;
    }

    D_800D7B90_D8790.active = NULL;
    D_800D7B90_D8790.free = dmaNodes;
    D_800D8038_D8C38 = config->piHandle;

    for (i = 0; i < 2; i++) {
        D_800D7908_D8508.commandLists[i] =
            (u32)func_8000EC10_F810(config->numAiBuffers * 8);

        if (D_800D7908_D8508.commandLists[i] == 0) {
            return 2;
        }
    }

    for (i = 0; i < 3; i++) {
        D_800D7908_D8508.frames[i] = func_8000EC10_F810(
            sizeof(AudioFrame));

        if (D_800D7908_D8508.frames[i] == NULL) {
            return 3;
        }

        D_800D7908_D8508.frames[i]->pendingCount = 0;
        D_800D7908_D8508.frames[i]->self = D_800D7908_D8508.frames[i];

        D_800D7908_D8508.frames[i]->commandList =
            func_8000EC10_F810(D_800D7BB0_D87B0 * 4);

        if (D_800D7908_D8508.frames[i]->commandList == NULL) {
            return 4;
        }
    }

    return 0;
}

void func_800160FC_16CFC(AudioInitConfig *config) {
    osCreateMesgQueue(&D_800D7908_D8508.replyQueue, D_800D7908_D8508.replyMessages, 8);
    osCreateMesgQueue(&D_800D7F80_D8B80, D_800D7F98_D8B98, 40);
    func_80016734_17334(config->unk64, 0);
    osCreateThread(&D_800D7908_D8508.thread, config->threadId, func_800161D4_16DD4, NULL, &D_800D7900_D8500, config->threadPriority);
    osStartThread(&D_800D7908_D8508.thread);
}

void func_80016190_16D90(str800D5298 *arg0) {
    osDestroyThread(&D_800D7908_D8508.thread);
    func_8009EAEC_9F6EC(&D_800D7908_D8508.globals);
    func_80016734_17334((void *)arg0->unk64, 1);
}

void func_800161D4_16DD4(void *arg) {
    OSMesg msg;
    AudioFrameMsg *frameMsg;
    s32 done = 0;
    AudioFrame *frame = NULL;

    while (!done) {
        osRecvMesg(&D_800D7908_D8508.eventQueue, &msg, OS_MESG_BLOCK);
        switch ((u32)msg) {
            case 1:
                if (func_80016320_16F20(D_800D7908_D8508.frames[D_800D7B98_D8798 % 3], frame)) {
                    osRecvMesg(&D_800D7908_D8508.replyQueue, (OSMesg *)&frameMsg, OS_MESG_BLOCK);
                    func_8001644C_1704C(frameMsg->frame);
                    frame = frameMsg->frame;
                    func_8000FEFC_10AFC();
                    func_800148C4_154C4();
                }
                break;
            case 2:
                func_80010070_10C70();
                done = 1;
                func_80014A60_15660();
                break;
            case 10:
                done = 1;
                break;
        }
    }
    func_8009EAEC_9F6EC(&D_800D7908_D8508.globals);
}

s32 func_80016320_16F20(AudioFrame *frame, AudioFrame *prev) {
    s32 cmdLen;
    s16 *outBuf;
    Acmd *cmdEnd;

    func_80016620_17220();
    outBuf = (s16 *)osVirtualToPhysical(frame->commandList);
    if (prev != NULL) {
        osAiSetNextBuffer(prev->commandList, prev->samples << 2);
    }
    frame->samples = ((D_800D7BB4_D87B4 - (osAiGetLength() >> 2) + D_800D7BB8_D87B8) & ~0xF) + 16;
    if (frame->samples < D_800D7BAC_D87AC) {
        frame->samples = D_800D7BAC_D87AC;
    }
    cmdEnd = func_800A123C_A1E3C((Acmd *)D_800D7908_D8508.commandLists[D_800D7BA8_D87A8], &cmdLen, outBuf, frame->samples);
    if (cmdLen == 0) {
        return 0;
    }
    func_8001679C_1739C(&frame->task, &frame->pendingCount, (u32)cmdEnd);
    osSendMesg(D_800D7900_D8500, &frame->task, OS_MESG_BLOCK);
    D_800D7BA8_D87A8 ^= 1;
    return 1;
}

void func_8001644C_1704C(AudioFrame *frame) {
}

s32 func_80016454_17054(s32 addr, s32 len, void *state) {
    void *foundBuffer;
    s32 delta, addrEnd, buffEnd;
    DmaNode *dmaPtr, *lastDmaPtr;
    OSIoMesg *mesg;

    lastDmaPtr = NULL;
    dmaPtr = D_800D7B90_D8790.active;
    addrEnd = addr + len;

    while (dmaPtr != NULL) {
        buffEnd = dmaPtr->romAddress + D_800D7BA0_D87A0;
        if (dmaPtr->romAddress > addr) {
            break;
        } else if (addrEnd <= buffEnd) {
            dmaPtr->lastUsedFrame = D_800D7B98_D8798;
            foundBuffer = (u8 *)dmaPtr->ramAddress + addr - dmaPtr->romAddress;
            return osVirtualToPhysical(foundBuffer);
        }
        lastDmaPtr = dmaPtr;
        dmaPtr = (DmaNode *)dmaPtr->link.next;
    }

    dmaPtr = D_800D7B90_D8790.free;
    if (dmaPtr == NULL) {
        return osVirtualToPhysical(D_800D7B90_D8790.active);
    }

    D_800D7B90_D8790.free = (DmaNode *)dmaPtr->link.next;
    func_8009EB3C_9F73C(&dmaPtr->link);

    if (lastDmaPtr != NULL) {
        func_8009EB1C_9F71C(&dmaPtr->link, &lastDmaPtr->link);
    } else if (D_800D7B90_D8790.active != NULL) {
        lastDmaPtr = D_800D7B90_D8790.active;
        D_800D7B90_D8790.active = dmaPtr;
        dmaPtr->link.next = &lastDmaPtr->link;
        dmaPtr->link.prev = NULL;
        lastDmaPtr->link.prev = &dmaPtr->link;
    } else {
        D_800D7B90_D8790.active = dmaPtr;
        dmaPtr->link.next = NULL;
        dmaPtr->link.prev = NULL;
    }

    foundBuffer = (void *)dmaPtr->ramAddress;
    delta = addr & 1;
    addr -= delta;
    dmaPtr->romAddress = addr;
    dmaPtr->lastUsedFrame = D_800D7B98_D8798;

    mesg = &D_800D7BC0_D87C0[D_800D7B9C_D879C++];
    mesg->hdr.pri = OS_MESG_PRI_NORMAL;
    mesg->hdr.retQueue = &D_800D7F80_D8B80;
    mesg->dramAddr = foundBuffer;
    mesg->devAddr = addr;
    mesg->size = D_800D7BA0_D87A0;
    osEPiStartDma((OSPiHandle *)D_800D8038_D8C38, mesg, OS_READ);

    return osVirtualToPhysical(foundBuffer) + delta;
}

void *func_80016608_17208(void **arg0) {
    *arg0 = &D_800D7B90_D8790;
    return (void *)func_80016454_17054;
}

void func_80016620_17220(void) {
    s32 i;
    OSMesg message;
    DmaNode *node;
    DmaNode *next;

    for (i = 0; (u32)i < D_800D7B9C_D879C; i++) {
        osRecvMesg(&D_800D7F80_D8B80, &message, OS_MESG_NOBLOCK);
    }
    node = D_800D7B90_D8790.active;
    while (node != NULL) {
        next = (DmaNode *)node->link.next;
        if (node->lastUsedFrame + D_800D7BA4_D87A4 < D_800D7B98_D8798) {
            if (D_800D7B90_D8790.active == node) {
                D_800D7B90_D8790.active = next;
            }
            func_8009EB3C_9F73C(&node->link);
            if (D_800D7B90_D8790.free != NULL) {
                func_8009EB1C_9F71C(&node->link, &D_800D7B90_D8790.free->link);
            } else {
                D_800D7B90_D8790.free = node;
                node->link.next = NULL;
                node->link.prev = NULL;
            }
        }
        node = next;
    }
    D_800D7B9C_D879C = 0;
    D_800D7B98_D8798++;
}

void func_80016734_17334(void *unused, s32 removeClient) {
    if (removeClient != 0) {
        func_8007E560_7F160(&D_800D58F0_D64F0);
    } else {
        osCreateMesgQueue(&D_800D7908_D8508.eventQueue, D_800D7908_D8508.eventMessages, 8);
        D_800D7900_D8500 = D_800F8F40_F9B40;
        func_8007E4D4_7F0D4(&D_800D58F0_D64F0, &D_800D7908_D8508.eventQueue, 3);
    }
}

void func_8001679C_1739C(AudioTask *audioTask, OSMesg message, u32 commandEnd) {
    audioTask->completionQueue = &D_800D7908_D8508.replyQueue;
    audioTask->completionMessage = message;
    audioTask->task.t.data_ptr = (u64 *)D_800D7908_D8508.commandLists[D_800D7BA8_D87A8];
    audioTask->task.t.data_size = ((s32)(commandEnd - D_800D7908_D8508.commandLists[D_800D7BA8_D87A8]) >> 3) * sizeof(Acmd);
    audioTask->task.t.type = M_AUDTASK;
    audioTask->task.t.ucode_boot = (u64 *)D_800B8590_B9190;
    audioTask->task.t.ucode_boot_size = (u32)D_800B8660_B9260 - (u32)D_800B8590_B9190;
    audioTask->task.t.flags = 0;
    audioTask->task.t.ucode = (u64 *)aspMainTextStart;
    audioTask->task.t.ucode_data = D_800D1480_D2080;
    audioTask->task.t.ucode_data_size = SP_UCODE_DATA_SIZE;
    audioTask->task.t.dram_stack = NULL;
    audioTask->task.t.dram_stack_size = 0;
    audioTask->task.t.output_buff = NULL;
    audioTask->task.t.output_buff_size = NULL;
    audioTask->task.t.yield_data_ptr = NULL;
    audioTask->task.t.yield_data_size = 0;
}

s32 func_80016840_17440(u16 *channel) {
    OSContStatus contStat[MAXCONTROLLERS];
    u8 pattern;
    s16 i;

    osContInit(&D_800FA5E0_FB1E0, &pattern, contStat);

    D_800D8180_D8D80 = D_800D8182_D8D82 = D_800D8184_D8D84 = 0;
    gNumOfControllers = 0;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        if (((pattern >> i) & 1) && ((contStat[i].errno & CONT_NO_RESPONSE_ERROR) == 0)) {
            if (++gNumOfControllers == *channel) {
                break;
            }
        }

        D_800F9D24_FA924[i] =
            D_8010163C_10223C[i] =
                D_800F8700_F9300[i] =
                    D_800FD410_FE010[i] =
                        0;
        D_800FC9BE_FD5BE[i] =
            D_800FD468_FE068[i] =
                0;
        D_800FDC94_FE894[i] = 0;
        D_800F870C_F930C[i] = 0;
        D_800D818A_D8D8A[i] = 0;
    }

    osContSetCh(*channel);
    return 0;
}

s16 func_800169AC_175AC(s16 ch, s32 arg1) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, (void *)&func_80016840_17440, &ch, 1);

    D_800D819C_D8D9C = 0;

    if (arg1 & 1) {
        func_80017244_17E44();
    }

    func_80016BBC_177BC(0x46, 0x46);
    osCreateMesgQueue(&D_800D81A0_D8DA0, &D_800D81B8_D8DB8, 1);
    osSendMesg(&D_800D81A0_D8DA0, 0, 1);

    return gNumOfControllers;
}

s32 func_80016A44_17644(s32 arg0) {
    osRecvMesg(&D_800D81A0_D8DA0, 0, 1);

    if (D_800D8180_D8D80 < 8) {
        osSendMesg(&D_800D81A0_D8DA0, 0, 1);
        osContStartReadData(&D_800FA5E0_FB1E0);
        osRecvMesg(&D_800FA5E0_FB1E0, 0, 1);
        osContGetReadData(&D_800D8040_D8C40[D_800D8184_D8D84 * 4]); //?
        osRecvMesg(&D_800D81A0_D8DA0, 0, 1);

        ++D_800D8180_D8D80;

        if (++D_800D8184_D8D84 >= 8) {
            D_800D8184_D8D84 = 0;
        }
    }

    osSendMesg(&D_800D81A0_D8DA0, 0, 1);
    return 0;
}

void func_80016B44_17744(void) {
    osRecvMesg(&D_800D81A0_D8DA0, NULL, 1);
    if (D_800D8180_D8D80 < 8) {
        func_8007EE0C_7FA0C(&D_800D8100_D8D00[D_800D8184_D8D84], &func_80016A44_17644, 0, 0);
    }
    osSendMesg(&D_800D81A0_D8DA0, NULL, 1);
}

void func_80016BBC_177BC(s8 arg0, s8 arg1) {
    D_800D818E_D8D8E = arg0;
    D_800D818F_D8D8F = arg1;
}

s16 func_80016BD0_177D0(void) {
    s16 i;
    s16 temp_s0;
    u16 temp_v0_3;
    OSContPad *pads;
    u8 temp;

    osRecvMesg(&D_800D81A0_D8DA0, 0, 1);
    temp_s0 = D_800D8180_D8D80;

    if (temp_s0 != 0) {
        --D_800D8180_D8D80;

        pads = &D_800D8040_D8C40[D_800D8182_D8D82 * 4];
        ++D_800D8182_D8D82;
        if (D_800D8182_D8D82 >= 8) {
            D_800D8182_D8D82 = 0;
        }

        for (i = 0; i < MAX_CONTROLLERS; i++) {
            D_800D818A_D8D8A[i] = pads[i].errno != 8;
            temp_v0_3 =
                D_800F9D24_FA924[i] = pads[i].button;
            D_800F870C_F930C[i] = pads[i].stick_x;
            D_800FC9BE_FD5BE[i] = D_800F870C_F930C[i];
            D_800FD468_FE068[i] =
                D_800FDC94_FE894[i] = pads[i].stick_y;
            D_8010163C_10223C[i] = temp_v0_3 & (temp_v0_3 ^ D_800F8700_F9300[i]);
            if (D_800F8700_F9300[i] == temp_v0_3) {
                if (!(--D_800D8186_D8D86[i] & 0xFF)) {
                    D_800FD410_FE010[i] = temp_v0_3;
                    D_800D8186_D8D86[i] = 0xA;
                } else {
                    D_800FD410_FE010[i] = 0;
                }
            } else {
                D_800FD410_FE010[i] = D_8010163C_10223C[i];
                D_800D8186_D8D86[i] = 0x1E;
            }

            temp = D_800F870C_F930C[i] + 9;

            if (temp < 0x13) {
                D_800F870C_F930C[i] = 0;
            } else if (D_800F870C_F930C[i] > D_800D818E_D8D8E) {
                D_800F870C_F930C[i] = D_800D818E_D8D8E;
            } else if (D_800F870C_F930C[i] < -D_800D818E_D8D8E) {
                D_800F870C_F930C[i] = -D_800D818E_D8D8E;
            }

            temp = D_800FDC94_FE894[i] + 9;

            if (temp < 0x13) {
                D_800FDC94_FE894[i] = 0;
            } else if (D_800FDC94_FE894[i] > D_800D818F_D8D8F) {
                D_800FDC94_FE894[i] = D_800D818F_D8D8F;
            } else {
                if (D_800FDC94_FE894[i] < -D_800D818F_D8D8F) {
                    D_800FDC94_FE894[i] = -D_800D818F_D8D8F;
                }
            }
            D_800F8700_F9300[i] = temp_v0_3;
        }
    }
    osSendMesg(&D_800D81A0_D8DA0, 0, 1);
    return temp_s0;
}

s16 func_80016F54_17B54(void) {
    u16 buttons[2][4];
    s16 count;
    s16 i;

    count = 0;
    if (func_80016BD0_177D0() > 0) {
        for (i = 0; i < 4; i++) {
            buttons[0][i] = D_8010163C_10223C[i];
            buttons[1][i] = D_800FD410_FE010[i];
            D_800FC9BE_FD5BE[i] = D_800F870C_F930C[i];
            D_800FD468_FE068[i] = D_800FDC94_FE894[i];
            D_800FA700_FB300[i][count] = D_800F870C_F930C[i];
            D_80101310_101F10[i][count] = D_800FDC94_FE894[i];
        }
        count++;
        while (func_80016BD0_177D0() != 0) {
            for (i = 0; i < 4; i++) {
                buttons[0][i] |= D_8010163C_10223C[i];
                buttons[1][i] |= D_800FD410_FE010[i];
                D_800FC9BE_FD5BE[i] += D_800F870C_F930C[i];
                D_800FD468_FE068[i] += D_800FDC94_FE894[i];
                D_800FA700_FB300[i][count] = D_800F870C_F930C[i];
                D_80101310_101F10[i][count] = D_800FDC94_FE894[i];
            }
            count++;
        }
        for (i = 0; i < 4; i++) {
            D_8010163C_10223C[i] = buttons[0][i];
            D_800FD410_FE010[i] = buttons[1][i];
        }
    }
    D_80101500_102100 = count;
    return count;
}

void func_80017228_17E28(void) {
    func_80016A44_17644(0);
}

void func_80017244_17E44(void) {
    if (D_800D819C_D8D9C != 0) {
        func_80017294_17E94();
    }
    func_8007EB8C_7F78C(&D_800D8190_D8D90, 0, &func_80017228_17E28);
    D_800D819C_D8D9C = 1;
}

void func_80017294_17E94(void) {
    if (D_800D819C_D8D9C != 0) {
        func_8007EC68_7F868(&D_800D8190_D8D90);
    }
    D_800D819C_D8D9C = 0;
}

s32 HuGetPadInserted(s16 padNum) {
    return D_800D818A_D8D8A[padNum];
}
