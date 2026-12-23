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

typedef struct LEOSys {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[3];
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
} LEOSys;

extern LEOCmd *D_800F2060_F2C60;
extern LEOSys D_800F2070_F2C70;
u8 func_80098164_98D64(void);
u8 func_80098280_98E80(s32);

void func_8009B3D0_9BFD0(void) {
    u8 sense;
    u8 retry = 8;

    do {
        if ((sense = func_80098164_98D64()) == 0) {
            D_800F2070_F2C70.unk02 = 0;
            D_800F2070_F2C70.unk07 = 0;
            D_800F2070_F2C70.unk08 = 0;
            D_800F2060_F2C60->status = 0;
            return;
        }
        if (func_80098280_98E80(sense)) {
            break;
        }
    } while (retry--);
    D_800F2060_F2C60->sense = sense;
    D_800F2060_F2C60->status = 2;
}
