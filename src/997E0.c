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

extern s32 D_800CDD20_CE920;
void func_80096EC4_97AC4(LEOCmd *);

s32 func_80098BE0_997E0(LEOCmd *cmd, u32 data, OSMesgQueue *mq) {
    if (!D_800CDD20_CE920) {
        return -1;
    }
    cmd->command = 12;
    cmd->reserved1 = 0;
    cmd->control = 0;
    cmd->reserved3 = 0;
    cmd->data0 = data;
    if (mq != NULL) {
        cmd->control |= 0x80;
        cmd->post = mq;
    }
    func_80096EC4_97AC4(cmd);
    return 0;
}

s32 func_80098C40_99840(LEOCmd *cmd, s32 direction, u32 lba, void *vaddr, u32 count, OSMesgQueue *mq) {
    if (!D_800CDD20_CE920) {
        return -1;
    }
    if (direction == 0) {
        cmd->command = 5;
    } else {
        cmd->command = 6;
    }
    cmd->reserved1 = 0;
    if (mq != NULL) {
        cmd->control = 0x80;
    } else {
        cmd->control = 0;
    }
    cmd->reserved3 = 0;
    cmd->post = mq;
    cmd->data0 = lba;
    cmd->data1 = count;
    cmd->data2 = (u32)vaddr;
    func_80096EC4_97AC4(cmd);
    return 0;
}
