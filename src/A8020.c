/* libultra: io/motor.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "game/vibrator.h"
#include "types.h"
#include "PR/siint.h"
#include "PR/controller.h"

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} MotorPifRam;

extern MotorPifRam __osMotorDataBuf[];


s32 __osMotorAccess(OSPfs *pfs, s32 flag) {
    int i;
    s32 ret;
    u8 *ptr = (u8 *)&__osMotorDataBuf[pfs->channel];

    if (!(pfs->status & 8)) {
        return 5;
    }
    osSiGetAccess();
    __osMotorDataBuf[pfs->channel].pifstatus = 1;
    ptr += pfs->channel;
    for (i = 0; i < 32; i++) {
        ((__OSContRamReadFormat *)ptr)->data[i] = flag;
    }
    __osContLastCmd = 0xFE;
    __osSiRawStartDma(OS_WRITE, &__osMotorDataBuf[pfs->channel]);
    osRecvMesg(pfs->queue, NULL, OS_MESG_BLOCK);
    __osSiRawStartDma(OS_READ, &__osMotorDataBuf[pfs->channel]);
    osRecvMesg(pfs->queue, NULL, OS_MESG_BLOCK);
    ret = ((__OSContRamReadFormat *)ptr)->rxsize & 0xC0;
    if (!ret) {
        if (!flag) {
            if (((__OSContRamReadFormat *)ptr)->datacrc != 0) {
                ret = 4;
            }
        } else {
            if (((__OSContRamReadFormat *)ptr)->datacrc != 0xEB) {
                ret = 4;
            }
        }
    }
    __osSiRelAccess();
    return ret;
}

static void _MakeMotorData(int channel, u16 address, u8 *buffer, MotorPifRam *mdata) {
    u8 *ptr = (u8 *)mdata->ramarray;
    __OSContRamReadFormat ramreadformat;
    int i;

    ramreadformat.dummy = 0xFF;
    ramreadformat.txsize = 0x23;
    ramreadformat.rxsize = 1;
    ramreadformat.cmd = 3;
    ramreadformat.addrh = address >> 3;
    ramreadformat.addrl = (u8)(__osContAddressCrc(address) | (address << 5));
    if (channel != 0) {
        for (i = 0; i < channel; i++) {
            *ptr++ = 0;
        }
    }
    *(__OSContRamReadFormat *)ptr = ramreadformat;
    ptr += sizeof(ramreadformat);
    ptr[0] = 0xFE;
}

s32 osMotorInit(OSMesgQueue *mq, OSPfs *pfs, int channel) {
    s32 ret;
    u8 temp[32];

    pfs->queue = mq;
    pfs->channel = channel;
    pfs->activebank = 0xFF;
    pfs->status = 0;
    ret = __osPfsSelectBank(pfs, 0xFE);
    if (ret == 2) {
        ret = __osPfsSelectBank(pfs, 0x80);
    }
    if (ret != 0) {
        return ret;
    }
    ret = __osContRamRead(mq, channel, 0x400, temp);
    if (ret == 2) {
        ret = 4;
    }
    if (ret != 0) {
        return ret;
    }
    if (temp[31] == 0xFE) {
        return 11;
    }
    ret = __osPfsSelectBank(pfs, 0x80);
    if (ret == 2) {
        ret = 4;
    }
    if (ret != 0) {
        return ret;
    }
    ret = __osContRamRead(mq, channel, 0x400, temp);
    if (ret == 2) {
        ret = 4;
    }
    if (ret != 0) {
        return ret;
    }
    if (temp[31] != 0x80) {
        return 11;
    }
    if (!(pfs->status & 8)) {
        _MakeMotorData(channel, 0x600, temp, &__osMotorDataBuf[channel]);
    }
    pfs->status = 8;
    return 0;
}
