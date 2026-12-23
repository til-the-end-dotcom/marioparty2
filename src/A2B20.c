#include "common.h"
#include "types.h"

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 button;
    s8 stick_x;
    s8 stick_y;
} __OSContReadFormat;

extern u32 D_800F8F90_F9B90[];
extern u8 D_800FD830_FE430;
extern u8 D_800FA650_FB250;
extern u32 D_800F8FCC_F9BCC;

void __osPackReadData(void);
void osSiGetAccess(void);
s32 __osSiRawStartDma(s32 direction, void *dramAddr);
void __osSiRelAccess(void);

s32 osContStartReadData(OSMesgQueue *mq) {
    s32 ret = 0;

    osSiGetAccess();
    if (D_800FD830_FE430 != 1) {
        __osPackReadData();
        ret = __osSiRawStartDma(OS_WRITE, D_800F8F90_F9B90);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    }
    ret = __osSiRawStartDma(OS_READ, D_800F8F90_F9B90);
    D_800FD830_FE430 = 1;
    __osSiRelAccess();
    return ret;
}

void osContGetReadData(OSContPad *data) {
    u8 *ptr;
    __OSContReadFormat readformat;
    int i;

    ptr = (u8 *)D_800F8F90_F9B90;
    for (i = 0; i < D_800FA650_FB250; i++, ptr += sizeof(__OSContReadFormat), data++) {
        readformat = *(__OSContReadFormat *)ptr;
        data->errno = (readformat.rxsize & 0xC0) >> 4;
        if (data->errno == 0) {
            data->button = readformat.button;
            data->stick_x = readformat.stick_x;
            data->stick_y = readformat.stick_y;
        }
    }
}

void __osPackReadData(void) {
    u8 *ptr;
    __OSContReadFormat readformat;
    int i;

    ptr = (u8 *)D_800F8F90_F9B90;
    for (i = 0; i < 15; i++) {
        D_800F8F90_F9B90[i] = 0;
    }
    D_800F8FCC_F9BCC = 1;
    readformat.dummy = 0xFF;
    readformat.txsize = 1;
    readformat.rxsize = 4;
    readformat.cmd = 1;
    readformat.button = 0xFFFF;
    readformat.stick_x = -1;
    readformat.stick_y = -1;
    for (i = 0; i < D_800FA650_FB250; i++) {
        *(__OSContReadFormat *)ptr = readformat;
        ptr += sizeof(readformat);
    }
    *ptr = 0xFE;
}
