/* libultra: io/conteepprobe.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "PR/siint.h"
#include "PR/controller.h"

s32 osEepromProbe(OSMesgQueue *mq) {
    s32 ret;
    u16 type;
    OSContStatus sdata;

    osSiGetAccess();
    ret = __osEepStatus(mq, &sdata);
    type = sdata.type & (0x8000 | 0x4000);
    if (ret == 0) {
        switch (type) {
            case 0x8000:
                ret = 1;
                break;
            case 0x8000 | 0x4000:
                ret = 2;
                break;
            default:
                ret = 0;
                break;
        }
    } else {
        ret = 0;
    }
    __osSiRelAccess();
    return ret;
}
