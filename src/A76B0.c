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

INCLUDE_ASM("asm/nonmatchings/A76B0", osCreateViManager);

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
