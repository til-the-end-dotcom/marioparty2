/* libleo (64DD disk drive): command that starts or stops the motor. */
#include "ultra64.h"
#include "PR/leo_internal.h"


// Command: starts or stops the motor.
void leoStart_stop(void) {
    u8 sense;
    u8 retry = 8;
    u32 cmd;
    u32 data;

    do {
        data = 0;
        if (LEOcur_command->control & LEO_CONTROL_START) {
            cmd = ASIC_CMD_START;
        } else if (LEOcur_command->control & LEO_CONTROL_STBY) {
            cmd = ASIC_CMD_STANDBY;
        } else {
            if (LEOcur_command->control & LEO_CONTROL_BRAKE) {
                data = 0x10000;
            }
            cmd = ASIC_CMD_SLEEP;
        }
        if ((sense = leosend_asic_cmd_w_nochkDiskChange(cmd, data)) == 0) {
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
