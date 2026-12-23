#include "common.h"
#include "types.h"

typedef struct {
    u16 state;
    u16 retraceCount;
    void *framep;
    void *modep;
    u32 control;
    OSMesgQueue *msgq;
    OSMesg msg;
} ViCtxVM_;

typedef struct {
    u32 active;
    OSThread *thread;
    OSMesgQueue *cmdQueue;
    OSMesgQueue *evtQueue;
    OSMesgQueue *acsQueue;
    s32 (*dma)(s32, u32, void *, u32);
    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);
} ViDevMgr_;

extern u16 D_800F4D30_F5930;
extern u32 D_800F8414_F9014;
extern u32 D_800F93F8_F9FF8;
extern u64 D_800FA6E8_FB2E8;

void __osTimerInterrupt(void);
ViCtxVM_ *__osViGetCurrentContext(void);
void __osViSwapContext(void);
void viMgrMain(void *arg);

extern u32 D_800CDF0C_CEB0C;
extern ViDevMgr_ D_800CDEF0_CEAF0;
extern OSIoMesg D_800F5F38_F6B38;
extern OSMesg D_800F5F08_F6B08[];
extern OSMesgQueue D_800F5EF0_F6AF0;
extern OSIoMesg D_800F5F20_F6B20;
extern OSThread D_800F4D38_F5938;
extern u64 D_800F4EF0_F5AF0[];

void __osTimerServicesInit(void);
void __osViInit(void);

void osCreateViManager(OSPri pri) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;

    if (D_800CDEF0_CEAF0.active) {
        return;
    }
    __osTimerServicesInit();
    D_800CDF0C_CEB0C = 0;
    osCreateMesgQueue(&D_800F5EF0_F6AF0, D_800F5F08_F6B08, 5);
    D_800F5F20_F6B20.hdr.type = 13;
    D_800F5F20_F6B20.hdr.pri = 0;
    D_800F5F20_F6B20.hdr.retQueue = NULL;
    D_800F5F38_F6B38.hdr.type = 14;
    D_800F5F38_F6B38.hdr.pri = 0;
    D_800F5F38_F6B38.hdr.retQueue = NULL;
    osSetEventMesg(7, &D_800F5EF0_F6AF0, &D_800F5F20_F6B20);
    osSetEventMesg(3, &D_800F5EF0_F6AF0, &D_800F5F38_F6B38);
    oldPri = -1;
    myPri = osGetThreadPri(NULL);
    if (myPri < pri) {
        oldPri = myPri;
        osSetThreadPri(NULL, pri);
    }
    savedMask = __osDisableInt();
    D_800CDEF0_CEAF0.active = 1;
    D_800CDEF0_CEAF0.thread = &D_800F4D38_F5938;
    D_800CDEF0_CEAF0.cmdQueue = &D_800F5EF0_F6AF0;
    D_800CDEF0_CEAF0.evtQueue = &D_800F5EF0_F6AF0;
    D_800CDEF0_CEAF0.acsQueue = NULL;
    D_800CDEF0_CEAF0.dma = NULL;
    D_800CDEF0_CEAF0.edma = NULL;
    osCreateThread(&D_800F4D38_F5938, 0, viMgrMain, &D_800CDEF0_CEAF0, &D_800F4EF0_F5AF0[0x200], pri);
    __osViInit();
    osStartThread(&D_800F4D38_F5938);
    __osRestoreInt(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(NULL, oldPri);
    }
}

void viMgrMain(void *arg) {
    ViCtxVM_ *vc;
    ViDevMgr_ *dm;
    OSIoMesg *mb = NULL;
    s32 first = 0;
    u32 count;

    vc = __osViGetCurrentContext();
    D_800F4D30_F5930 = vc->retraceCount;
    if (D_800F4D30_F5930 == 0) {
        D_800F4D30_F5930 = 1;
    }
    dm = (ViDevMgr_ *)arg;
    while (TRUE) {
        osRecvMesg(dm->evtQueue, (OSMesg *)&mb, OS_MESG_BLOCK);
        switch (mb->hdr.type) {
            case 13:
                __osViSwapContext();
                D_800F4D30_F5930--;
                if (!D_800F4D30_F5930) {
                    vc = __osViGetCurrentContext();
                    if (vc->msgq != NULL) {
                        osSendMesg(vc->msgq, vc->msg, OS_MESG_NOBLOCK);
                    }
                    D_800F4D30_F5930 = vc->retraceCount;
                }
                D_800F93F8_F9FF8++;
                if (first) {
                    count = osGetCount();
                    D_800FA6E8_FB2E8 = count;
                    first = 0;
                }
                count = D_800F8414_F9014;
                D_800F8414_F9014 = osGetCount();
                count = D_800F8414_F9014 - count;
                D_800FA6E8_FB2E8 = D_800FA6E8_FB2E8 + count;
                break;
            case 14:
                __osTimerInterrupt();
                break;
        }
    }
}
