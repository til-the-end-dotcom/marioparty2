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
extern u8 D_800F207C_F2C7C;
extern u16 D_800D3CC8_D48C8[];
extern u32 D_800D3CD8_D48D8[];

void func_8009AFE0_9BBE0(void) {
    if (D_800F2060_F2C60->control & 1) {
        D_800F2060_F2C60->data0 = D_800D3CC8_D48C8[D_800F207C_F2C7C] - 24;
        D_800F2060_F2C60->data1 = 0x10C3;
        D_800F2060_F2C60->data2 = D_800D3CD8_D48D8[D_800F207C_F2C7C];
    } else {
        D_800F2060_F2C60->data0 = 0;
        D_800F2060_F2C60->data1 = 0x10C3;
        D_800F2060_F2C60->data2 = 0x3D78F40;
    }
    D_800F2060_F2C60->status = 0;
}
