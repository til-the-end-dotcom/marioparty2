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
} ContRamWriteFmt_;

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
        ptr = D_80101680_102280;
        if (D_800FD830_FE430 != 3 || D_800CF090_CFC90 != channel) {
            D_800FD830_FE430 = 3;
            D_800CF090_CFC90 = channel;
            for (i = 0; i < channel; i++) {
                *ptr++ = 0;
            }
            D_801016BC_1022BC = 1;
            ((ContRamWriteFmt_ *)ptr)->dummy = 0xFF;
            ((ContRamWriteFmt_ *)ptr)->txsize = 0x23;
            ((ContRamWriteFmt_ *)ptr)->rxsize = 1;
            ((ContRamWriteFmt_ *)ptr)->cmd = 3;
            ((ContRamWriteFmt_ *)ptr)->datacrc = 0xFF;
            ptr[sizeof(ContRamWriteFmt_)] = 0xFE;
        } else {
            ptr += channel;
        }
        ((ContRamWriteFmt_ *)ptr)->addrh = address >> 3;
        ((ContRamWriteFmt_ *)ptr)->addrl = (u8)((address << 5) | __osContAddressCrc(address));
        bcopy(buffer, ((ContRamWriteFmt_ *)ptr)->data, 32);
        __osSiRawStartDma(1, D_80101680_102280);
        crc = __osContDataCrc(buffer);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        __osSiRawStartDma(0, D_80101680_102280);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        ret = (((ContRamWriteFmt_ *)ptr)->rxsize & 0xC0) >> 4;
        if (!ret) {
            if (crc != ((ContRamWriteFmt_ *)ptr)->datacrc) {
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
