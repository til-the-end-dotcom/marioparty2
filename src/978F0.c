#include "ultra64.h"
#include "PR/os_internal.h"

typedef struct LEOCmd {
    /* 0x00 */ u8 command;
    /* 0x01 */ u8 reserved1;
    /* 0x02 */ u8 control;
    /* 0x03 */ u8 reserved3;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 sense;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ OSMesgQueue *post;
    /* 0x0C */ u32 data0;
    /* 0x10 */ u32 data1;
    /* 0x14 */ u32 data2;
    /* 0x18 */ u32 data3;
} LEOCmd;

typedef struct LEOCmdHeader {
    /* 0x00 */ u8 command;
    /* 0x01 */ u8 reserved1;
    /* 0x02 */ u8 control;
    /* 0x03 */ u8 reserved3;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 sense;
    /* 0x08 */ OSMesgQueue *post;
} LEOCmdHeader;

extern s32 D_800CDD10_CE910;
extern s32 D_800CDD14_CE914;
extern OSMesgQueue D_800F13E0_F1FE0;
extern OSMesg D_800F13F8_F1FF8[];
extern OSThread D_800F1470_F2070;
extern OSThread D_800F1620_F2220;
extern u64 D_800F1BD0_F27D0[];
extern OSMesgQueue D_800F1FD0_F2BD0;
extern OSMesgQueue D_800F1FE8_F2BE8;
extern OSMesgQueue D_800F2000_F2C00;
extern OSMesgQueue D_800F2018_F2C18;
extern OSMesgQueue D_800F2030_F2C30;
extern OSMesg D_800F2048_F2C48[];
extern OSMesg D_800F204C_F2C4C[];
extern OSMesg D_800F2050_F2C50[];
extern OSMesg D_800F2058_F2C58[];
extern vu8 D_800F206D_F2C6D;
/* empty command (command 0); IDO puts a const struct with a pointer in .data, so it is an array */
const u32 D_800D3A20_D4620[3] = { 0, 0, 0 };

void func_80097160_97D60(void *);
s32 func_800983D0_98FD0(void);
void func_80098650_99250(void);
void func_8009A700_9B300(void *);

void func_80096CF0_978F0(OSPri comPri, OSPri intPri, OSMesg *cmdBuf, s32 cmdMsgCnt) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;
    OSPri maxPri;

    maxPri = (comPri > intPri) ? comPri : intPri;
    oldPri = -1;
    myPri = osGetThreadPri(NULL);
    if (myPri < maxPri) {
        oldPri = myPri;
        osSetThreadPri(NULL, maxPri);
    }
    savedMask = __osDisableInt();
    D_800CDD14_CE914 = 1;
    osCreateMesgQueue(&D_800F1FD0_F2BD0, cmdBuf, cmdMsgCnt);
    osCreateMesgQueue(&D_800F2000_F2C00, D_800F204C_F2C4C, 1);
    osCreateMesgQueue(&D_800F1FE8_F2BE8, D_800F2048_F2C48, 1);
    osCreateMesgQueue(&D_800F2018_F2C18, D_800F2050_F2C50, 2);
    osCreateMesgQueue(&D_800F2030_F2C30, D_800F2058_F2C58, 1);
    osCreateMesgQueue(&D_800F13E0_F1FE0, D_800F13F8_F1FF8, 1);
    osCreateThread(&D_800F1470_F2070, 1, func_8009A700_9B300, NULL, D_800F1BD0_F27D0, comPri);
    osStartThread(&D_800F1470_F2070);
    osCreateThread(&D_800F1620_F2220, 1, func_80097160_97D60, NULL, &D_800F1FD0_F2BD0, intPri);
    osStartThread(&D_800F1620_F2220);
    osSetEventMesg(OS_EVENT_CART, &D_800F1FE8_F2BE8, (OSMesg)0x30000);
    osSendMesg(&D_800F2030_F2C30, NULL, OS_MESG_NOBLOCK);
    __osRestoreInt(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(NULL, oldPri);
    }
}

void func_80096EC4_97AC4(LEOCmd *cmd) {
    if (D_800CDD10_CE910 != 0) {
        cmd->status = 2;
        cmd->sense = 0x25;
        if (cmd->control & 0x80) {
            osSendMesg(cmd->post, (OSMesg)0x25, OS_MESG_BLOCK);
        }
        return;
    }
    osRecvMesg(&D_800F2030_F2C30, NULL, OS_MESG_BLOCK);
    cmd->status = 8;
    cmd->sense = 0;
    switch (cmd->command) {
        case 1:
            D_800F206D_F2C6D = 0xFF;
            func_80098650_99250();
            D_800F206D_F2C6D = 0;
            cmd->status = 0;
            if (cmd->control & 0x80) {
                osSendMesg(cmd->post, NULL, OS_MESG_BLOCK);
            }
            break;
        case 5:
        case 6:
            cmd->data3 = 0;
            goto send;
        default:
            if (cmd->command - 1U >= 14) {
                cmd->sense = 0x1F;
                cmd->status = 2;
                break;
            }
        send:
            if (osSendMesg(&D_800F1FD0_F2BD0, cmd, OS_MESG_NOBLOCK) != 0) {
                cmd->sense = 0x23;
                cmd->status = 2;
            }
            break;
    }
    osSendMesg(&D_800F2030_F2C30, NULL, OS_MESG_BLOCK);
}

void func_80097024_97C24(void) {
    D_800CDD10_CE910 = 1;
    if (D_800CDD14_CE914 != 0) {
        D_800F206D_F2C6D = 0xFF;
        func_80098650_99250();
        D_800F206D_F2C6D = 0;
        osRecvMesg(&D_800F1FE8_F2BE8, NULL, OS_MESG_NOBLOCK);
        osSendMesg(&D_800F1FE8_F2BE8, (OSMesg)0xA0000, OS_MESG_BLOCK);
        osSendMesg(&D_800F1FD0_F2BD0, (OSMesg)D_800D3A20_D4620, OS_MESG_BLOCK);
    }
}

s32 func_800970B4_97CB4(void) {
    func_800983D0_98FD0();
    return 0;
}

s32 func_800970D8_97CD8(void) {
    LEOCmdHeader cmd;

    cmd.command = 0xF;
    cmd.control = 0x80;
    cmd.status = 0;
    cmd.post = &D_800F13E0_F1FE0;
    if (osSendMesg(&D_800F1FD0_F2BD0, &cmd, OS_MESG_NOBLOCK) != 0) {
        return 0x23;
    }
    osRecvMesg(&D_800F13E0_F1FE0, NULL, OS_MESG_BLOCK);
    if (cmd.status == 0) {
        return 0;
    }
    return cmd.sense;
}
