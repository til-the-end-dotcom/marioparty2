#include "common.h"
#include "types.h"

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} UnkEepPifRam;

typedef struct {
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 address;
    u8 data[8];
} __OSContEepromFormat;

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

extern UnkEepPifRam D_800FC8B0_FD4B0;
extern u8 D_800FD830_FE430;

void func_8009C888_9D488(u8 address, u8 *buffer);
s32 __osEepStatus(OSMesgQueue *mq, OSContStatus *data);
s32 __osSiRawStartDma(s32 direction, void *dramAddr);

INCLUDE_ASM("asm/nonmatchings/9D320", osEepromWrite);

void func_8009C888_9D488(u8 address, u8 *buffer) {
    u8 *ptr = (u8 *)&D_800FC8B0_FD4B0.ramarray;
    __OSContEepromFormat eepromformat;
    int i;

    D_800FC8B0_FD4B0.pifstatus = 1;
    eepromformat.txsize = 10;
    eepromformat.rxsize = 1;
    eepromformat.cmd = 5;
    eepromformat.address = address;
    for (i = 0; i < 8; i++) {
        eepromformat.data[i] = *buffer++;
    }
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    *(__OSContEepromFormat *)(ptr) = eepromformat;
    ptr += sizeof(__OSContEepromFormat);
    ptr[0] = 0xFE;
}

s32 __osEepStatus(OSMesgQueue *mq, OSContStatus *data) {
    s32 ret = 0;
    int i;
    u8 *ptr = (u8 *)D_800FC8B0_FD4B0.ramarray;
    __OSContRequesFormat requestformat;

    for (i = 0; i < 16; i++) {
        D_800FC8B0_FD4B0.ramarray[i] = 0;
    }
    D_800FC8B0_FD4B0.pifstatus = 1;
    ptr = (u8 *)D_800FC8B0_FD4B0.ramarray;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    requestformat.dummy = 0xFF;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = 0;
    requestformat.typeh = 0xFF;
    requestformat.typel = 0xFF;
    requestformat.status = 0xFF;
    requestformat.dummy1 = 0xFF;
    *(__OSContRequesFormat *)ptr = requestformat;
    ptr += sizeof(__OSContRequesFormat);
    *ptr = 0xFE;
    ret = __osSiRawStartDma(OS_WRITE, &D_800FC8B0_FD4B0);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    D_800FD830_FE430 = 0xFE;
    ret = __osSiRawStartDma(OS_READ, &D_800FC8B0_FD4B0);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    if (ret != 0) {
        return ret;
    }
    ptr = (u8 *)&D_800FC8B0_FD4B0;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    requestformat = *(__OSContRequesFormat *)ptr;
    data->errno = (requestformat.rxsize & 0xC0) >> 4;
    data->type = (requestformat.typel << 8) | requestformat.typeh;
    data->status = requestformat.status;
    if (data->errno != 0) {
        return data->errno;
    }
    return 0;
}
