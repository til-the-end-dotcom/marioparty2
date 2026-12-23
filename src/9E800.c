#include "common.h"

extern OSDevMgr D_800CDDF0_CE9F0;

OSMesgQueue *osPiGetCmdQueue(void);

s32 osEPiStartDma(OSPiHandle *pihandle, OSIoMesg *mb, s32 direction) {
    register s32 ret;

    if (!D_800CDDF0_CE9F0.active) {
        return -1;
    }
    mb->piHandle = pihandle;
    if (direction == OS_READ) {
        mb->hdr.type = 15;
    } else {
        mb->hdr.type = 16;
    }
    if (mb->hdr.pri == OS_MESG_PRI_HIGH) {
        ret = osJamMesg(osPiGetCmdQueue(), (OSMesg)mb, OS_MESG_NOBLOCK);
    } else {
        ret = osSendMesg(osPiGetCmdQueue(), (OSMesg)mb, OS_MESG_NOBLOCK);
    }
    return ret;
}
