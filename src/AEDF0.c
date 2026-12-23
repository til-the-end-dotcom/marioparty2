#include "common.h"
#include "types.h"

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} UnkPfsPifRam;

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
    u8 dummy1;
} __OSContRequesFormat;

extern u8 D_800FA650_FB250;
extern UnkPfsPifRam D_80101680_102280;
extern u8 D_800FD830_FE430;
extern s32 D_801016BC_1022BC;

void func_800AE410_AF010(u8 *pattern, OSContStatus *data);
void func_800AE36C_AEF6C(u8 cmd);
void osSiGetAccess(void);
void __osSiRelAccess(void);

s32 osPfsIsPlug(OSMesgQueue *mq, u8 *pattern) {
    s32 ret = 0;
    OSContStatus data[4];
    OSMesg dummy;
    u8 bitpattern;
    int channel;
    u8 bits = 0;
    int crc_error_cnt = 3;

    osSiGetAccess();
    while (TRUE) {
        func_800AE36C_AEF6C(0);
        ret = __osSiRawStartDma(OS_WRITE, &D_80101680_102280);
        osRecvMesg(mq, &dummy, OS_MESG_BLOCK);
        ret = __osSiRawStartDma(OS_READ, &D_80101680_102280);
        osRecvMesg(mq, &dummy, OS_MESG_BLOCK);
        func_800AE410_AF010(&bitpattern, data);
        for (channel = 0; channel < D_800FA650_FB250; channel++) {
            if ((data[channel].status & 4) == 0) {
                crc_error_cnt--;
                break;
            }
        }
        if (channel == D_800FA650_FB250) {
            crc_error_cnt = 0;
        }
        if (crc_error_cnt < 1) {
            break;
        }
    }
    for (channel = 0; channel < D_800FA650_FB250; channel++) {
        if ((data[channel].errno == 0) && ((data[channel].status & 1) != 0)) {
            bits |= (1 << channel);
        }
    }
    __osSiRelAccess();
    *pattern = bits;
    return ret;
}

void func_800AE36C_AEF6C(u8 cmd) {
    u8 *ptr;
    __OSContRequesFormat requestformat;
    int i;

    D_800FD830_FE430 = cmd;
    D_801016BC_1022BC = 1;
    ptr = (u8 *)&D_80101680_102280;
    requestformat.dummy = 0xFF;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = cmd;
    requestformat.typeh = 0xFF;
    requestformat.typel = 0xFF;
    requestformat.status = 0xFF;
    requestformat.dummy1 = 0xFF;
    for (i = 0; i < D_800FA650_FB250; i++) {
        *(__OSContRequesFormat *)ptr = requestformat;
        ptr += sizeof(__OSContRequesFormat);
    }
    *ptr = 0xFE;
}

void func_800AE410_AF010(u8 *pattern, OSContStatus *data) {
    u8 *ptr;
    __OSContRequesFormat requestformat;
    int i;
    u8 bits = 0;

    ptr = (u8 *)&D_80101680_102280;
    for (i = 0; i < D_800FA650_FB250; i++, ptr += sizeof(requestformat), data++) {
        requestformat = *(__OSContRequesFormat *)ptr;
        data->errno = (requestformat.rxsize & 0xC0) >> 4;
        if (data->errno == 0) {
            data->type = (requestformat.typel << 8) | requestformat.typeh;
            data->status = requestformat.status;
            bits |= 1 << i;
        }
    }
    *pattern = bits;
}
