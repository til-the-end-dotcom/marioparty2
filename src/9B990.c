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
extern OSPiHandle *D_800F28E0_F34E0;
u8 func_80097FF0_98BF0(u32, u32);
u8 func_80098028_98C28(u32, u32);

void func_8009AD90_9B990(void) {
    u32 data;
    u32 status;

    osEPiReadIo(D_800F28E0_F34E0, 0x05000540, &data);
    if (func_80097FF0_98BF0(0x1B0000, 0) == 0) {
        osEPiReadIo(D_800F28E0_F34E0, 0x05000500, &status);
        if (status & 0x10000) {
            data |= 0x100000;
        }
    }
    ((u8 *)&D_800F2060_F2C60->data0)[0] = 0;
    ((u8 *)&D_800F2060_F2C60->data0)[1] = data >> 16;
    ((u8 *)&D_800F2060_F2C60->data0)[2] = 1;
    ((u8 *)&D_800F2060_F2C60->data0)[3] = 0;
    D_800F2060_F2C60->status = 0;
}

void func_8009AE40_9BA40(void) {
    u8 sense;

    if ((sense = func_80098028_98C28(0x60000, ((u8 *)&D_800F2060_F2C60->data0)[2] << 16)) != 0 ||
        (sense = func_80098028_98C28(0x70000, ((u8 *)&D_800F2060_F2C60->data0)[3] << 16)) != 0 ||
        (sense = func_80098028_98C28(0x150000, D_800F2060_F2C60->data1)) != 0) {
        D_800F2060_F2C60->sense = sense;
        D_800F2060_F2C60->status = 2;
        return;
    }
    D_800F2060_F2C60->sense = sense;
    D_800F2060_F2C60->status = 0;
}
