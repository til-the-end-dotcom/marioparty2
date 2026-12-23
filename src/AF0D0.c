#include "common.h"
#include "types.h"

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} UnkPfsPifRam;

typedef struct {
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
} __OSContRequesFormatShort;

extern u8 D_800CF524_D0124;
extern UnkPfsPifRam D_80101680_102280;
extern u8 D_800FD830_FE430;

void func_800AE654_AF254(int channel, OSContStatus *data);
void func_800AE5C0_AF1C0(int channel, u8 cmd);

s32 __osPfsGetStatus(OSMesgQueue *queue, int channel) {
    s32 ret = 0;
    OSContStatus data;
    OSMesg dummy;

    D_800CF524_D0124 = 250;
    func_800AE5C0_AF1C0(channel, 0);
    ret = __osSiRawStartDma(OS_WRITE, &D_80101680_102280);
    osRecvMesg(queue, &dummy, OS_MESG_BLOCK);
    ret = __osSiRawStartDma(OS_READ, &D_80101680_102280);
    osRecvMesg(queue, &dummy, OS_MESG_BLOCK);
    func_800AE654_AF254(channel, &data);
    if (((data.status & 1) != 0) && ((data.status & 2) != 0)) {
        return 2;
    } else if ((data.errno != 0) || ((data.status & 1) == 0)) {
        return 1;
    } else if ((data.status & 4) != 0) {
        return 4;
    }
    return ret;
}

void func_800AE5C0_AF1C0(int channel, u8 cmd) {
    u8 *ptr;
    __OSContRequesFormatShort requestformat;
    int i;

    D_800FD830_FE430 = 0xFE;
    D_80101680_102280.pifstatus = 1;
    ptr = (u8 *)&D_80101680_102280;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = cmd;
    requestformat.typeh = 0xFF;
    requestformat.typel = 0xFF;
    requestformat.status = 0xFF;
    for (i = 0; i < channel; i++) {
        *ptr++ = 0;
    }
    *(__OSContRequesFormatShort *)ptr = requestformat;
    ptr += sizeof(__OSContRequesFormatShort);
    *ptr = 0xFE;
}

void func_800AE654_AF254(int channel, OSContStatus *data) {
    u8 *ptr = (u8 *)&D_80101680_102280;
    __OSContRequesFormatShort requestformat;
    int i;

    for (i = 0; i < channel; i++) {
        ptr++;
    }
    requestformat = *(__OSContRequesFormatShort *)ptr;
    data->errno = (requestformat.rxsize & 0xC0) >> 4;
    if (data->errno == 0) {
        data->type = (requestformat.typel << 8) | requestformat.typeh;
        data->status = requestformat.status;
    }
}
