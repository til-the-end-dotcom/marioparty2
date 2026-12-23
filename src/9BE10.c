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
extern OSMesgQueue D_800F1408_F2008;
extern OSThread D_800F1620_F2220;
extern OSMesgQueue D_800F2000_F2C00;
extern vu16 D_800F206E_F2C6E;
extern u16 D_800F2070_F2C70;
void func_8009B23C_9BE3C(u32);
void func_80099610_9A210(void);

void func_8009B210_9BE10(void) {
    D_800F206E_F2C6E = 0;
    func_8009B23C_9BE3C(24);
}

void func_8009B23C_9BE3C(u32 offset) {
    u32 lba;
    u32 count;
    OSMesg mesg;

    lba = D_800F2060_F2C60->data0;
    count = D_800F2060_F2C60->data1;
    if (((lba | count) >> 16) || (lba += offset, lba + count >= 0x10DD)) {
bad:
        D_800F2060_F2C60->sense = 0x20;
        D_800F2060_F2C60->status = 2;
        return;
    }
    if (count == 0) {
        if (lba >= 0x10DC) {
            goto bad;
        }
        D_800F2060_F2C60->sense = 0;
        D_800F2060_F2C60->status = 0;
        return;
    }
    D_800F2070_F2C70 = lba;
    D_800F206E_F2C6E &= 0x3FFF;
    osSendMesg(&D_800F1408_F2008, NULL, OS_MESG_NOBLOCK);
    osStartThread(&D_800F1620_F2220);
    while (TRUE) {
        osRecvMesg(&D_800F2000_F2C00, &mesg, OS_MESG_BLOCK);
        switch ((u32)mesg) {
            case 0x80000:
                func_80099610_9A210();
                D_800F206E_F2C6E &= ~0x4000;
                osSendMesg(&D_800F1408_F2008, NULL, OS_MESG_NOBLOCK);
                break;
            default:
                D_800F2060_F2C60->sense = (u8)(u32)mesg;
                D_800F2060_F2C60->status = 2;
                return;
            case 0x90000:
                D_800F2060_F2C60->sense = 0;
                D_800F2060_F2C60->status = 0;
                return;
        }
    }
}
