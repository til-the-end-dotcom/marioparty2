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
u8 func_80098028_98C28(u32, u32);
u8 func_80098280_98E80(s32);

void func_8009AEF0_9BAF0(void) {
    u8 sense;
    u8 retry = 8;
    u32 cmd;
    u32 data;

    do {
        data = 0;
        if (D_800F2060_F2C60->control & 1) {
            cmd = 0x50001;
        } else if (D_800F2060_F2C60->control & 2) {
            cmd = 0xD0000;
        } else {
            if (D_800F2060_F2C60->control & 4) {
                data = 0x10000;
            }
            cmd = 0x40000;
        }
        if ((sense = func_80098028_98C28(cmd, data)) == 0) {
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
