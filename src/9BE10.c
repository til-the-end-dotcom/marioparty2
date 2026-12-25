/* libleo (64DD disk drive): command that reads blocks. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern OSThread LEOinterruptThread;

// Command: reads blocks.
void leoRead(void) {
    LEOrw_flags = 0;
    leoRead_common(LEO_SYSTEM_BLOCKS);
}

// GOTO-REVIEW: the check for an empty range jumps back to the error code. Tried: one combined condition (moves the check in front of the error
// code) and the error code written out twice (longer).
void leoRead_common(u32 offset) {
    u32 lba;
    u32 count;
    OSMesg mesg;

    lba = LEOcur_command->data0;
    count = LEOcur_command->data1;
    if (((lba | count) >> 16) || (lba += offset, lba + count > LEO_BLOCKS)) {
bad:
        LEOcur_command->sense = LEO_SENSE_LBA_OUT_OF_RANGE;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    if (count == 0) {
        if (lba >= LEO_BLOCKS) {
            goto bad;
        }
        LEOcur_command->sense = 0;
        LEOcur_command->status = LEO_STATUS_GOOD;
        return;
    }
    LEOtgt_param.lba = lba;
    LEOrw_flags &= ~(LEO_RW_WRITE | LEO_RW_C2_BUSY);
    osSendMesg(&LEOc2ctrl_que, NULL, OS_MESG_NOBLOCK);
    osStartThread(&LEOinterruptThread);
    while (TRUE) {
        osRecvMesg(&LEOcontrol_que, &mesg, OS_MESG_BLOCK);
        switch ((u32)mesg) {
            case LEO_MESG_CORRECT:
                leoC2_Correction();
                LEOrw_flags &= ~LEO_RW_C2_BUSY;
                osSendMesg(&LEOc2ctrl_que, NULL, OS_MESG_NOBLOCK);
                break;
            default:
                LEOcur_command->sense = (u8)(u32)mesg;
                LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                return;
            case LEO_MESG_DONE:
                LEOcur_command->sense = 0;
                LEOcur_command->status = LEO_STATUS_GOOD;
                return;
        }
    }
}
