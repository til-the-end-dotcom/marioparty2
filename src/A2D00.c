#include "common.h"
#include "types.h"

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} UnkPifRam;

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
    u8 dummy1;
} __OSContRequesFormat;

extern s32 D_800CDE60_CEA60;
extern UnkPifRam D_800F8F90_F9B90;
extern u8 D_800FA650_FB250;
extern u8 D_800FD830_FE430;
extern OSMesg D_800FD844_FE444;
extern OSMesgQueue D_801026D8_1032D8;

void __osContGetInitData(u8 *pattern, OSContStatus *data);
void __osPackRequestData(u8 cmd);
s32 __osSiRawStartDma(s32 direction, void *dramAddr);
void __osSiCreateAccessQueue(void);

s32 osContInit(OSMesgQueue *mq, u8 *bitpattern, OSContStatus *data) {
    OSTimer mytimer;
    OSMesgQueue timerMesgQueue;
    OSMesg dummy;
    s32 ret = 0;
    OSTime t;

    if (D_800CDE60_CEA60) {
        return 0;
    }
    D_800CDE60_CEA60 = 1;
    t = osGetTime();
    if (t < 23437500) {
        osCreateMesgQueue(&timerMesgQueue, &dummy, 1);
        osSetTimer(&mytimer, 23437500 - t, 0, &timerMesgQueue, &dummy);
        osRecvMesg(&timerMesgQueue, &dummy, OS_MESG_BLOCK);
    }
    D_800FA650_FB250 = 4;
    __osPackRequestData(0);
    ret = __osSiRawStartDma(OS_WRITE, &D_800F8F90_F9B90);
    osRecvMesg(mq, &dummy, OS_MESG_BLOCK);
    ret = __osSiRawStartDma(OS_READ, &D_800F8F90_F9B90);
    osRecvMesg(mq, &dummy, OS_MESG_BLOCK);
    __osContGetInitData(bitpattern, data);
    D_800FD830_FE430 = 0;
    __osSiCreateAccessQueue();
    osCreateMesgQueue(&D_801026D8_1032D8, &D_800FD844_FE444, 1);
    return ret;
}

void __osContGetInitData(u8 *pattern, OSContStatus *data) {
    u8 *ptr;
    __OSContRequesFormat requestformat;
    int i;
    u8 bits = 0;

    ptr = (u8 *)D_800F8F90_F9B90.ramarray;
    for (i = 0; i < D_800FA650_FB250; i++, ptr += sizeof(requestformat), data++) {
        requestformat = *(__OSContRequesFormat *)ptr;
        data->errno = (requestformat.rxsize & 0xC0) >> 4;
        if (data->errno == 0) {
            data->type = (requestformat.typel << 8) | requestformat.typeh;
            data->status = requestformat.status;
            bits |= 1 << i;
        }
    }
    *pattern = bits;
}

void __osPackRequestData(u8 cmd) {
    u8 *ptr;
    __OSContRequesFormat requestformat;
    int i;

    for (i = 0; i < 15; i++) {
        D_800F8F90_F9B90.ramarray[i] = 0;
    }
    D_800F8F90_F9B90.pifstatus = 1;
    ptr = (u8 *)D_800F8F90_F9B90.ramarray;
    requestformat.dummy = 0xFF;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = cmd;
    requestformat.typeh = 0xFF;
    requestformat.typel = 0xFF;
    requestformat.status = 0xFF;
    requestformat.dummy1 = 0xFF;
    for (i = 0; i < D_800FA650_FB250; i++) {
        *(__OSContRequesFormat *)ptr = requestformat;
        ptr += sizeof(requestformat);
    }
    *ptr = 0xFE;
}
