#include "common.h"
extern OSPiHandle *D_800CDE10_CEA10[];
typedef struct {
    /* 0x00 */ s32 (*handler)(void);
    /* 0x04 */ void *sp;
} __osHwInt;

extern __osHwInt D_800CDDC0_CE9C0[];
extern OSDevMgr D_800CDDF0_CE9F0;
extern u32 D_800CDE30_CEA30;
extern OSThread D_800F3B00_F4700;
extern u8 D_800F3CB0_F48B0[OS_PIM_STACKSIZE];
extern OSMesgQueue D_800F4CB0_F58B0;
extern OSMesg D_800F4CC8_F58C8[];
extern OSMesgQueue D_800FC9A0_FD5A0;

u32 __osDisableInt(void);
void __osRestoreInt(u32);
void __osDevMgrMain(void *);
void __osPiCreateAccessQueue(void);
s32 osPiRawStartDma(s32, u32, void *, u32);
s32 osEPiRawStartDma(OSPiHandle *, s32, u32, void *, u32);

INCLUDE_ASM("asm/nonmatchings/9E2C0", osSetIntMask);

void __osSetHWIntrRoutine(OSHWIntr interrupt, s32 (*handler)(void), void *sp) {
    register u32 saveMask = __osDisableInt();

    D_800CDDC0_CE9C0[interrupt].handler = handler;
    D_800CDDC0_CE9C0[interrupt].sp = sp;
    __osRestoreInt(saveMask);
}

void osCreatePiManager(OSPri pri, OSMesgQueue *cmdQ, OSMesg *cmdBuf, s32 cmdMsgCnt) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;

    if (!D_800CDDF0_CE9F0.active) {
        osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
        osCreateMesgQueue(&D_800F4CB0_F58B0, D_800F4CC8_F58C8, 1);
        if (!D_800CDE30_CEA30) {
            __osPiCreateAccessQueue();
        }
        osSetEventMesg(OS_EVENT_PI, &D_800F4CB0_F58B0, (OSMesg)0x22222222);
        oldPri = -1;
        myPri = osGetThreadPri(NULL);
        if (myPri < pri) {
            oldPri = myPri;
            osSetThreadPri(NULL, pri);
        }
        savedMask = __osDisableInt();
        D_800CDDF0_CE9F0.active = 1;
        D_800CDDF0_CE9F0.thread = &D_800F3B00_F4700;
        D_800CDDF0_CE9F0.cmdQueue = cmdQ;
        D_800CDDF0_CE9F0.evtQueue = &D_800F4CB0_F58B0;
        D_800CDDF0_CE9F0.acsQueue = &D_800FC9A0_FD5A0;
        D_800CDDF0_CE9F0.dma = osPiRawStartDma;
        D_800CDDF0_CE9F0.edma = osEPiRawStartDma;
        osCreateThread(&D_800F3B00_F4700, 0, __osDevMgrMain, &D_800CDDF0_CE9F0,
                       &D_800F3CB0_F48B0[OS_PIM_STACKSIZE], pri);
        osStartThread(&D_800F3B00_F4700);
        __osRestoreInt(savedMask);
        if (oldPri != -1) {
            osSetThreadPri(NULL, oldPri);
        }
    }
}

s32 osEPiRawStartDma(OSPiHandle *pihandle, s32 direction, u32 devAddr, void *dramAddr, u32 size) {
    register u32 stat;
    register u32 domain;

    stat = *(vu32 *)0xA4600010;
    while (stat & 3) {
        stat = *(vu32 *)0xA4600010;
    }
    domain = pihandle->domain;
    if (D_800CDE10_CEA10[domain]->type != pihandle->type) {
        OSPiHandle *cHandle = D_800CDE10_CEA10[domain];

        if (domain == 0) {
            if (cHandle->latency != pihandle->latency) {
                *(vu32 *)0xA4600014 = pihandle->latency;
            }
            if (cHandle->pageSize != pihandle->pageSize) {
                *(vu32 *)0xA460001C = pihandle->pageSize;
            }
            if (cHandle->relDuration != pihandle->relDuration) {
                *(vu32 *)0xA4600020 = pihandle->relDuration;
            }
            if (cHandle->pulse != pihandle->pulse) {
                *(vu32 *)0xA4600018 = pihandle->pulse;
            }
        } else {
            if (cHandle->latency != pihandle->latency) {
                *(vu32 *)0xA4600024 = pihandle->latency;
            }
            if (cHandle->pageSize != pihandle->pageSize) {
                *(vu32 *)0xA460002C = pihandle->pageSize;
            }
            if (cHandle->relDuration != pihandle->relDuration) {
                *(vu32 *)0xA4600030 = pihandle->relDuration;
            }
            if (cHandle->pulse != pihandle->pulse) {
                *(vu32 *)0xA4600028 = pihandle->pulse;
            }
        }
        cHandle->type = pihandle->type;
        cHandle->latency = pihandle->latency;
        cHandle->pageSize = pihandle->pageSize;
        cHandle->relDuration = pihandle->relDuration;
        cHandle->pulse = pihandle->pulse;
    }
    *(vu32 *)0xA4600000 = osVirtualToPhysical(dramAddr);
    *(vu32 *)0xA4600004 = (pihandle->baseAddress | devAddr) & 0x1FFFFFFF;
    switch (direction) {
        case 0:
            *(vu32 *)0xA460000C = size - 1;
            break;
        case 1:
            *(vu32 *)0xA4600008 = size - 1;
            break;
        default:
            return -1;
    }
    return 0;
}
