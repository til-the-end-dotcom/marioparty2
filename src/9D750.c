#include "common.h"
#include "types.h"

extern OSMesg D_800FD844_FE444;
extern OSTimer D_80100030_100C30;
extern OSMesgQueue D_801026D8_1032D8;

s32 osEepromLongWrite(OSMesgQueue *mq, u8 address, u8 *buffer, int nbytes) {
    s32 ret = 0;

    while (nbytes > 0) {
        ret = osEepromWrite(mq, address, buffer);
        if (ret != 0) {
            return ret;
        }
        nbytes -= 8;
        address++;
        buffer += 8;
        osSetTimer(&D_80100030_100C30, 562500, 0, &D_801026D8_1032D8, &D_800FD844_FE444);
        osRecvMesg(&D_801026D8_1032D8, NULL, OS_MESG_BLOCK);
    }
    return ret;
}
