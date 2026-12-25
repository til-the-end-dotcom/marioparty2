/* libultra: io/contramwrite.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/os_internal_si.h"
#include "PR/siint.h"
#include "PR/controller.h"

extern s32 __osPfsLastChannel;


s32 __osContRamWrite(OSMesgQueue *mq, int channel, u16 address, u8 *buffer, int force) {
    s32 ret = 0;
    int i;
    u8 *ptr;
    int retry = 2;
    u8 crc;

    if ((force != TRUE) && (address < 7) && (address != 0)) {
        return 0;
    }
    osSiGetAccess();
    do {
        ptr = (u8 *)&__osPfsPifRam;
        if (__osContLastCmd != 3 || __osPfsLastChannel != channel) {
            __osContLastCmd = 3;
            __osPfsLastChannel = channel;
            for (i = 0; i < channel; i++) {
                *ptr++ = 0;
            }
            __osPfsPifRam.pifstatus = 1;
            ((__OSContRamReadFormat *)ptr)->dummy = 0xFF;
            ((__OSContRamReadFormat *)ptr)->txsize = 0x23;
            ((__OSContRamReadFormat *)ptr)->rxsize = 1;
            ((__OSContRamReadFormat *)ptr)->cmd = 3;
            ((__OSContRamReadFormat *)ptr)->datacrc = 0xFF;
            ptr[sizeof(__OSContRamReadFormat)] = 0xFE;
        } else {
            ptr += channel;
        }
        ((__OSContRamReadFormat *)ptr)->addrh = address >> 3;
        ((__OSContRamReadFormat *)ptr)->addrl = (u8)((address << 5) | __osContAddressCrc(address));
        bcopy(buffer, ((__OSContRamReadFormat *)ptr)->data, 32);
        __osSiRawStartDma(OS_WRITE, &__osPfsPifRam);
        crc = __osContDataCrc(buffer);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        __osSiRawStartDma(OS_READ, &__osPfsPifRam);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        ret = (((__OSContRamReadFormat *)ptr)->rxsize & 0xC0) >> 4;
        if (!ret) {
            if (crc != ((__OSContRamReadFormat *)ptr)->datacrc) {
                if ((ret = __osPfsGetStatus(mq, channel))) {
                    break;
                } else {
                    ret = 4;
                }
            }
        } else {
            ret = 1;
        }
    } while ((ret == 4) && (retry-- >= 0));
    __osSiRelAccess();
    return ret;
}
