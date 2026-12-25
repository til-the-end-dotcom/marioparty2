/* libultra: io/conteepread.c, os/setglobalintmask.c and os/resetglobalintmask.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "types.h"
#include "PR/controller.h"
#include "PR/siint.h"
#include "PR/os_internal_si.h"

void __osPackEepReadData(u8 address);

s32 osEepromRead(OSMesgQueue *mq, u8 address, u8 *buffer) {
    s32 ret = 0;
    int i = 0;
    u16 type;
    u8 *ptr = (u8 *)&__osEepPifRam;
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
    __osPackEepReadData(address);
    ret = __osSiRawStartDma(OS_WRITE, &__osEepPifRam);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    ret = __osSiRawStartDma(OS_READ, &__osEepPifRam);
    __osContLastCmd = 4;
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

// Libultra __osPackEepReadData.
void __osPackEepReadData(u8 address) {
    u8 *ptr = (u8 *)&__osEepPifRam;
    __OSContEepromFormat eepromformat;
    int i;

    __osEepPifRam.pifstatus = 1;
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

    __OSGlobalIntMask |= mask;
    __osRestoreInt(saveMask);
}

void __osResetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    __OSGlobalIntMask &= ~(mask & ~OS_IM_RCP);
    __osRestoreInt(saveMask);
}
