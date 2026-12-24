/* libleo (64DD disk drive): command that moves the head back to the first track. */
#include "ultra64.h"
#include "PR/leo_internal.h"

// Command: moves the head to the first track.
void leoRezero(void) {
    u8 sense;
    u8 retry = 8;

    do {
        if ((sense = leoRecal_w()) == 0) {
            LEOtgt_param.cylinder = 0;
            LEOtgt_param.head = 0;
            LEOtgt_param.zone = 0;
            LEOcur_command->status = LEO_STATUS_GOOD;
            return;
        }
        if (leoChk_err_retry(sense)) {
            break;
        }
    } while (retry--);
    LEOcur_command->sense = sense;
    LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
}
