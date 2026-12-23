#include "ultra64.h"

typedef struct LEOCmd {
    /* 0x00 */ u8 command;
    /* 0x01 */ u8 reserved1;
    /* 0x02 */ u8 control;
    /* 0x03 */ u8 reserved3;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 sense;
    /* 0x06 */ u8 reserved6;
    /* 0x07 */ u8 reserved7;
    /* 0x08 */ OSMesgQueue *post;
    /* 0x0C */ u32 data0;
    /* 0x10 */ u32 data1;
    /* 0x14 */ u32 data2;
} LEOCmd;

extern LEOCmd *D_800F2060_F2C60;
extern u16 D_800D3CC8_D48C8[];
extern OSThread D_800F1620_F2220;
extern OSMesgQueue D_800F2000_F2C00;
extern u16 D_800F206E_F2C6E;
extern u16 D_800F2070_F2C70;
extern u8 D_800F207C_F2C7C;

void func_8009B810_9C410(void) {
    OSMesg mesg;
    u32 lba;
    u32 count;
    u32 pad[2];

    lba = D_800F2060_F2C60->data0;
    count = D_800F2060_F2C60->data1;
    if ((lba | count) >> 16) {
        goto bad;
    }
    lba += 24;
    if (lba >= 0x10DC || lba + count >= 0x10DD) {
bad:
        D_800F2060_F2C60->sense = 0x20;
        D_800F2060_F2C60->status = 2;
        return;
    }
    if (lba < D_800D3CC8_D48C8[D_800F207C_F2C7C]) {
        D_800F2060_F2C60->sense = 0x21;
        D_800F2060_F2C60->status = 2;
        return;
    }
    if (count == 0) {
        D_800F2060_F2C60->sense = 0;
        D_800F2060_F2C60->status = 0;
        return;
    }
    D_800F206E_F2C6E = 0x8000;
    D_800F2070_F2C70 = lba;
    osStartThread(&D_800F1620_F2220);
    osRecvMesg(&D_800F2000_F2C00, &mesg, OS_MESG_BLOCK);
    if ((u32)mesg != 0x90000) {
        D_800F2060_F2C60->sense = (u8)(u32)mesg;
        D_800F2060_F2C60->status = 2;
        return;
    }
    D_800F2060_F2C60->sense = 0;
    D_800F2060_F2C60->status = 0;
}
