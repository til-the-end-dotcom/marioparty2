#include "common.h"
#include "types.h"

typedef struct {
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 address;
    u8 data[8];
} __OSContEepromFormat;

#define OS_IM_RCP 0x401

extern u8 D_800FC8B0_FD4B0[];
extern s32 D_800FC8EC_FD4EC;
extern u32 D_800CF0B0_CFCB0;

void func_800A81C8_A8DC8(u8 address);
void osSiGetAccess(void);
s32 __osEepStatus(OSMesgQueue *mq, OSContStatus *data);
void __osSiRelAccess(void);
extern u8 D_800FD830_FE430;

s32 osEepromRead(OSMesgQueue *mq, u8 address, u8 *buffer) {
    s32 ret = 0;
    int i = 0;
    u16 type;
    u8 *ptr = (u8 *)&D_800FC8B0_FD4B0;
    OSContStatus sdata;
    __OSContEepromFormat eepromformat;

    osSiGetAccess();
    ret = __osEepStatus(mq, &sdata);
    type = sdata.type & (0x8000 | 0x4000);
    if (ret == 0) {
        switch (type) {
            case 0x8000:
                if (address >= 64) {
                    ret = -1;
                }
                break;
            case 0x8000 | 0x4000:
                break;
            default:
                ret = 8;
        }
    }
    if (ret != 0) {
        __osSiRelAccess();
        return ret;
    }
    while (sdata.status & 0x80) {
        __osEepStatus(mq, &sdata);
    }
    func_800A81C8_A8DC8(address);
    ret = __osSiRawStartDma(OS_WRITE, &D_800FC8B0_FD4B0);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    ret = __osSiRawStartDma(OS_READ, &D_800FC8B0_FD4B0);
    D_800FD830_FE430 = 4;
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    for (i = 0; i < 4; i++) {
        ptr++;
    }
    eepromformat = *(__OSContEepromFormat *)ptr;
    ret = (eepromformat.rxsize & 0xC0) >> 4;
    if (ret == 0) {
        for (i = 0; i < 8; i++) {
            *buffer++ = eepromformat.data[i];
        }
    }
    __osSiRelAccess();
    return ret;
}

void func_800A81C8_A8DC8(u8 address) {
    u8 *ptr = (u8 *)&D_800FC8B0_FD4B0;
    __OSContEepromFormat eepromformat;
    int i;

    D_800FC8EC_FD4EC = 1;
    eepromformat.txsize = 2;
    eepromformat.rxsize = 8;
    eepromformat.cmd = 4;
    eepromformat.address = address;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    *(__OSContEepromFormat *)ptr = eepromformat;
    ptr += sizeof(__OSContEepromFormat);
    *ptr = 0xFE;
}

void __osSetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    D_800CF0B0_CFCB0 |= mask;
    __osRestoreInt(saveMask);
}

void __osResetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    D_800CF0B0_CFCB0 &= ~(mask & ~OS_IM_RCP);
    __osRestoreInt(saveMask);
}
