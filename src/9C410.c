/* libleo (64DD disk drive): command that writes blocks. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern u16 LEORAM_START_LBA[]; // first block that can be written, by disk type
extern OSThread LEOinterruptThread;

// Command: writes blocks.
void leoWrite(void) {
    OSMesg mesg;
    u32 lba;
    u32 count;
    u32 pad[2]; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.

    // on one line, because this compiler orders the two loads by line number
    count = LEOcur_command->data1; lba = LEOcur_command->data0;
    if (((lba | count) >> 16) || (lba += LEO_SYSTEM_BLOCKS, lba >= LEO_BLOCKS) || lba + count > LEO_BLOCKS) {
        LEOcur_command->sense = LEO_SENSE_LBA_OUT_OF_RANGE;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    if (lba < LEORAM_START_LBA[LEOdisk_type]) {
        LEOcur_command->sense = LEO_SENSE_WRITE_PROTECT_ERROR;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    if (count == 0) {
        LEOcur_command->sense = 0;
        LEOcur_command->status = LEO_STATUS_GOOD;
        return;
    }
    *(u16 *)&LEOrw_flags = LEO_RW_WRITE; // not volatile: the interrupt thread is not running yet
    LEOtgt_param.lba = lba;
    osStartThread(&LEOinterruptThread);
    osRecvMesg(&LEOcontrol_que, &mesg, OS_MESG_BLOCK);
    if ((u32)mesg != LEO_MESG_DONE) {
        LEOcur_command->sense = (u8)(u32)mesg;
        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    LEOcur_command->sense = 0;
    LEOcur_command->status = LEO_STATUS_GOOD;
}
