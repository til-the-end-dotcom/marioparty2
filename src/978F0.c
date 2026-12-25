/* libleo (64DD disk drive): start of the library, entry point for commands and reset. */
#include "ultra64.h"
#include "PR/os_internal.h"
#include "PR/leo_internal.h"

extern s32 __leoResetCalled;
extern s32 __leoActive;
extern OSMesgQueue LEOpost_que;
extern OSMesg LEOpost_que_buf[];
extern OSThread LEOcommandThread;
extern OSThread LEOinterruptThread;
extern u64 LEOcommandThreadStack[];
extern OSMesgQueue LEOblock_que;
extern OSMesg LEOevent_que_buf[];
extern OSMesg LEOcontrol_que_buf[];
extern OSMesg LEOdma_que_buf[];
extern OSMesg LEOblock_que_buf[];
extern vu8 LEOclr_que_flag;
/* empty command (command 0); IDO puts a const struct with a pointer in .data, so it is an array */
const u32 leoClearQueueCmd[3] = { 0, 0, 0 };

// Creates the queues and starts the threads of the disk drive library.
void leoInitialize(OSPri comPri, OSPri intPri, OSMesg *cmdBuf, u32 cmdMsgCnt) {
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
    __leoActive = 1;
    osCreateMesgQueue(&LEOcommand_que, cmdBuf, cmdMsgCnt);
    osCreateMesgQueue(&LEOcontrol_que, LEOcontrol_que_buf, 1);
    osCreateMesgQueue(&LEOevent_que, LEOevent_que_buf, 1);
    osCreateMesgQueue(&LEOdma_que, LEOdma_que_buf, 2);
    osCreateMesgQueue(&LEOblock_que, LEOblock_que_buf, 1);
    osCreateMesgQueue(&LEOpost_que, LEOpost_que_buf, 1);
    osCreateThread(&LEOcommandThread, 1, leomain, NULL, LEOcommandThreadStack, comPri);
    osStartThread(&LEOcommandThread);
    osCreateThread(&LEOinterruptThread, 1, leointerrupt, NULL, &LEOcommand_que, intPri);
    osStartThread(&LEOinterruptThread);
    osSetEventMesg(OS_EVENT_CART, &LEOevent_que, (OSMesg)LEO_MESG_DRIVE);
    osSendMesg(&LEOblock_que, NULL, OS_MESG_NOBLOCK);
    __osRestoreInt(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(NULL, oldPri);
    }
}

// GOTO-REVIEW: the commands for reading and writing skip the range check of the default case. Tried: falling through into the check, all
// commands as cases, the send written out twice, and the two commands excluded in the condition.
void leoCommand(void *arg) {
    LEOCmd *cmd = arg;

    if (__leoResetCalled != 0) {
        cmd->status = LEO_STATUS_CHECK_CONDITION;
        cmd->sense = LEO_SENSE_WAITING_NMI;
        if (cmd->control & LEO_CONTROL_POST) {
            osSendMesg(cmd->post, (OSMesg)LEO_SENSE_WAITING_NMI, OS_MESG_BLOCK);
        }
        return;
    }
    osRecvMesg(&LEOblock_que, NULL, OS_MESG_BLOCK);
    cmd->status = LEO_STATUS_BUSY;
    cmd->sense = 0;
    switch (cmd->command) {
        case LEO_COMMAND_CLEAR_QUE:
            LEOclr_que_flag = 0xFF;
            leoClr_queue();
            LEOclr_que_flag = 0;
            cmd->status = LEO_STATUS_GOOD;
            if (cmd->control & LEO_CONTROL_POST) {
                osSendMesg(cmd->post, NULL, OS_MESG_BLOCK);
            }
            break;
        case LEO_COMMAND_READ:
        case LEO_COMMAND_WRITE:
            cmd->data3 = 0;
            goto send;
        default:
            if (cmd->command - 1U >= LEO_COMMAND_SET_TIMER) {
                cmd->sense = LEO_SENSE_INVALID_COMMAND_OPERATION_CODE;
                cmd->status = LEO_STATUS_CHECK_CONDITION;
                break;
            }
        send:
            if (osSendMesg(&LEOcommand_que, cmd, OS_MESG_NOBLOCK) != 0) {
                cmd->sense = LEO_SENSE_QUEUE_FULL;
                cmd->status = LEO_STATUS_CHECK_CONDITION;
            }
            break;
    }
    osSendMesg(&LEOblock_que, NULL, OS_MESG_BLOCK);
}

// Stops the drive before the console is reset.
void LeoReset(void) {
    __leoResetCalled = 1;
    if (__leoActive != 0) {
        LEOclr_que_flag = 0xFF;
        leoClr_queue();
        LEOclr_que_flag = 0;
        osRecvMesg(&LEOevent_que, NULL, OS_MESG_NOBLOCK);
        osSendMesg(&LEOevent_que, (OSMesg)LEO_MESG_RESET, OS_MESG_BLOCK);
        osSendMesg(&LEOcommand_que, (OSMesg)leoClearQueueCmd, OS_MESG_BLOCK);
    }
}

// Resets the drive.
s32 __leoSetReset(void) {
    leoDrive_reset();
    return 0;
}

// Clears the reset state of the drive.
s32 LeoResetClear(void) {
    LEOCmdHeader cmd;

    cmd.command = LEO_COMMAND_RESET_CLEAR;
    cmd.control = LEO_CONTROL_POST;
    cmd.status = LEO_STATUS_GOOD;
    cmd.post = &LEOpost_que;
    if (osSendMesg(&LEOcommand_que, &cmd, OS_MESG_NOBLOCK) != 0) {
        return LEO_SENSE_QUEUE_FULL;
    }
    osRecvMesg(&LEOpost_que, NULL, OS_MESG_BLOCK);
    if (cmd.status == LEO_STATUS_GOOD) {
        return 0;
    }
    return cmd.sense;
}
