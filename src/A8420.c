#include "common.h"
#include "types.h"

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 addrh;
    u8 addrl;
    u8 data[32];
    u8 datacrc;
} ContRamReadFmt_;

extern s32 D_800CF090_CFC90;
extern u8 D_800FD830_FE430;
extern s32 D_801016BC_1022BC;
extern u8 D_80101680_102280[];

u8 __osContAddressCrc(u16 addr);
u8 __osContDataCrc(u8 *data);
s32 __osPfsGetStatus(OSMesgQueue *queue, int channel);
void osSiGetAccess(void);
s32 __osSiRawStartDma(s32 direction, void *dramAddr);
void __osSiRelAccess(void);

s32 __osContRamRead(OSMesgQueue *mq, int channel, u16 address, u8 *buffer) {
    s32 ret;
    int i;
    u8 *ptr;
    int retry = 2;

    osSiGetAccess();
    do {
        ptr = D_80101680_102280;
        if (D_800FD830_FE430 != 2 || D_800CF090_CFC90 != channel) {
            D_800FD830_FE430 = 2;
            D_800CF090_CFC90 = channel;
            for (i = 0; i < channel; i++) {
                *ptr++ = 0;
            }
            D_801016BC_1022BC = 1;
            ((ContRamReadFmt_ *)ptr)->dummy = 0xFF;
            ((ContRamReadFmt_ *)ptr)->txsize = 3;
            ((ContRamReadFmt_ *)ptr)->rxsize = 0x21;
            ((ContRamReadFmt_ *)ptr)->cmd = 2;
            ((ContRamReadFmt_ *)ptr)->datacrc = 0xFF;
            ptr[sizeof(ContRamReadFmt_)] = 0xFE;
        } else {
            ptr += channel;
        }
        ((ContRamReadFmt_ *)ptr)->addrh = address >> 3;
        ((ContRamReadFmt_ *)ptr)->addrl = (u8)((address << 5) | __osContAddressCrc(address));
        __osSiRawStartDma(1, D_80101680_102280);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        __osSiRawStartDma(0, D_80101680_102280);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        ret = (((ContRamReadFmt_ *)ptr)->rxsize & 0xC0) >> 4;
        if (!ret) {
            if (__osContDataCrc(((ContRamReadFmt_ *)ptr)->data) != ((ContRamReadFmt_ *)ptr)->datacrc) {
                ret = __osPfsGetStatus(mq, channel);
                if (ret) {
                    break;
                }
                ret = 4;
            } else {
                bcopy(((ContRamReadFmt_ *)ptr)->data, buffer, 32);
            }
        } else {
            ret = 1;
        }
    } while ((ret == 4) && (retry-- >= 0));
    __osSiRelAccess();
    return ret;
}
