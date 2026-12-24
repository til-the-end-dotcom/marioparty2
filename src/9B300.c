/* libleo (64DD disk drive): main thread, which carries out the commands, and the check of the disk's system area. */
#include "ultra64.h"
#include "PR/leo_internal.h"

typedef void (*LEOCommand)(void);

extern const LEOCommand leoCmdTbl[]; // the commands
extern const LEOCmd leoReadSystemCmd;       // reads one block
extern vu8 LEOclr_que_flag;                // cancel the commands

const u8 leoSystemLbaTbl[8] = { 0, 1, 8, 9 }; // blocks with the disk's information

u8 leoRead_system_area(void);

// GOTO-REVIEW: the checks are left at many places, for "run", "error" and "done". The code for errors lies inside the block
// for "run" in the ROM: other block orders make the compiler keep the command from the switch for the call.
void leomain(void *arg) {
    u32 status;
    u32 unused; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    u32 sense;

    ((u8 *) &LEO_country_code)[0] = *(vu8 *) PHYS_TO_K1(0x10);
    ((u8 *) &LEO_country_code)[1] = *(vu8 *) PHYS_TO_K1(0x90);
    ((u8 *) &LEO_country_code)[2] = *(vu8 *) PHYS_TO_K1(0x110);
    ((u8 *) &LEO_country_code)[3] = *(vu8 *) PHYS_TO_K1(0x190);
    LEOasic_seq_ctl_shadow = 0;
    LEOasic_bm_ctl_shadow = 0;
    LEOdrive_flag = 0;
    LEOclr_que_flag = 0;
    leoInitUnit_atten();
    LEOPiInfo = osLeoDiskInit();
    LEOPiDmaParam.hdr.pri = OS_MESG_PRI_HIGH;
    LEOPiDmaParam.hdr.retQueue = &LEOdma_que;
    osEPiReadIo(LEOPiInfo, ASIC_STATUS, &status);
    if (!(status & ASIC_STATUS_RESET) && (status & 0x06800000)) {
        leoDrive_reset();
    }
    while (TRUE) {
        osRecvMesg(&LEOcommand_que, (OSMesg *) &LEOcur_command, OS_MESG_BLOCK);
        leoCommandNo = LEOcur_command->command;
        if (LEOcur_command->command == 0) {
            leoDrive_reset();
            osRecvMesg(&LEOevent_que, NULL, OS_MESG_NOBLOCK);
            continue;
        }
        sense = leoChk_asic_ready(ASIC_CMD_SEEK_READ);
        status = leoChkUnit_atten();
        if (status == 0) {
            if (sense == 0) {
                goto run;
            }
        } else {
            switch (sense) {
                case LEO_SENSE_COMMAND_PHASE_ERROR:
                case LEO_SENSE_WAITING_NMI:
                case LEO_SENSE_DEVICE_COMMUNICATION_FAILURE:
                case LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED:
                    break;
                case LEO_SENSE_EJECTED_ILLEGALLY_RESUME:
                    if (leoRetUnit_atten() == LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED) {
                        sense = LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED;
                    }
                    break;
                default:
                    sense = leoRetUnit_atten();
                    break;
            }
        }
        switch (sense) {
            case LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED:
                switch (LEOcur_command->command) {
                    case LEO_COMMAND_INQUIRY:
                    case LEO_COMMAND_START_STOP:
                    case LEO_COMMAND_MODE_SELECT:
                    case LEO_COMMAND_READ_DISK_ID:
                    case LEO_COMMAND_READ_TIMER:
                    case LEO_COMMAND_SET_TIMER:
                    case LEO_COMMAND_RESET_CLEAR:
                        goto run;
                }
                goto error;
            case LEO_SENSE_EJECTED_ILLEGALLY_RESUME:
                switch (LEOcur_command->command) {
                    case LEO_COMMAND_INQUIRY:
                    case LEO_COMMAND_MODE_SELECT:
                    case LEO_COMMAND_READ_TIMER:
                    case LEO_COMMAND_SET_TIMER:
                    case LEO_COMMAND_RESET_CLEAR:
                        goto run;
                }
                sense = LEO_SENSE_MEDIUM_NOT_PRESENT;
                goto error;
            case LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED:
                switch (LEOcur_command->command) {
                    case LEO_COMMAND_RESET_CLEAR:
                        leoClrUA_RESET();
                    case LEO_COMMAND_INQUIRY:
                    case LEO_COMMAND_READ_TIMER:
                    case LEO_COMMAND_SET_TIMER:
                        goto run;
                }
                goto error;
            run:
                if (LEOdrive_flag == 0) {
                    switch (LEOcur_command->command) {
                        case LEO_COMMAND_INQUIRY:
                        case LEO_COMMAND_TEST_UNIT_READY:
                        case LEO_COMMAND_START_STOP:
                        case LEO_COMMAND_MODE_SELECT:
                        case LEO_COMMAND_READ_TIMER:
                        case LEO_COMMAND_SET_TIMER:
                        case LEO_COMMAND_RESET_CLEAR:
                            goto ready;
                    }
                    goto mount;
            default:
            error:
                    if (LEOcur_command->command == LEO_COMMAND_TEST_UNIT_READY) {
                        ((LEOCmdTestUnitReady *)LEOcur_command)->test = leoChk_cur_drvmode();
                    }
                    LEOcur_command->sense = sense;
                    LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                    goto done;
                mount:
                    if (LEO_country_code == LEO_COUNTRY_NONE) {
                        osEPiReadIo(LEOPiInfo, ASIC_ID_REG, &status);
                        if ((status & 0x70000) != 0x40000) {
                            while (TRUE) {
                            }
                        }
                    }
                    if (leoRead_system_area() != 0) {
                        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                        goto done;
                    }
                    if ((LEOcur_command->sense =
                             leosend_asic_cmd_w(ASIC_CMD_SET_DISK_TYPE, LEO_sys_data.diskType << 16)) != 0) {
                        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                        goto done;
                    }
                    if ((LEO_sys_data.diskType & 0xF0) != 0x10 ||
                        (LEOdisk_type = LEO_sys_data.diskType & 0xF, LEOdisk_type >= 7)) {
                        LEOcur_command->sense = LEO_SENSE_UNKNOWN_FORMAT;
                        LEOcur_command->status = LEO_STATUS_CHECK_CONDITION;
                        goto done;
                    }
                    LEOdrive_flag = 0xFF;
                ready:;
                }
        }
        leoCmdTbl[LEOcur_command->command]();
    done:
        if (LEOcur_command->control & LEO_CONTROL_POST) {
            osSendMesg(LEOcur_command->post, (OSMesg) (u32) LEOcur_command->sense, OS_MESG_BLOCK);
        }
        if (LEOclr_que_flag != 0) {
            leoClr_queue();
        }
    }
}

/* reads the first block of the disk, and checks that the disk is for this console */
// GOTO-REVIEW: leaves the loops for retries when the read failed for good; break only leaves the inner one. Tried: a return in the loop,
// other loop conditions, and a flag that ends the outer loop.
u8 leoRead_system_area(void) {
    LEOCmd cmd;
    LEOCmd *caller;
    LEODiskInfo *info;
    u32 retry;
    u32 checked;

    caller = LEOcur_command;
    info = &LEO_sys_data;
    LEOcur_command = &cmd;
    checked = 0;
    retry = 0;
    while (TRUE) {
        LEOdisk_type = 0;
        LEO_sys_data.defectEnd[0] = 0;
        LEOrw_flags = LEO_RW_NO_RETRY | LEO_RW_ONE_BLOCK;
        cmd = leoReadSystemCmd;
        cmd.data2 = (u32) info;
        if (checked == 0) {
            leoRead_common(0);
            switch (cmd.sense) {
                case 0:
                    do {
                    } while (LEO_country_code != LEO_COUNTRY_NONE);
                    retry = 0;
                    checked--;
                    continue;
                case LEO_SENSE_UNRECOVERED_READ_ERROR:
                    do {
                    } while (LEO_country_code == LEO_COUNTRY_NONE);
                    retry = 0;
                    checked--;
                    continue;
            }
        } else {
            cmd.data0 = leoSystemLbaTbl[retry & 3];
            if (LEO_country_code == LEO_COUNTRY_NONE) {
                cmd.data0 += 2;
            }
            leoRead_common(0);
            if (cmd.status == LEO_STATUS_GOOD) {
                do {
                } while (LEO_sys_data.id != LEO_country_code);
                break;
            }
        }
        do {
            if (leoChk_err_retry(cmd.sense) != 0 || retry++ >= 64) {
                goto done;
            }
            if ((retry & 7) != 0) {
                break;
            }
        } while ((cmd.sense = leosend_asic_cmd_w(ASIC_CMD_RECALIBRATE, 0)) != 0);
    }
done:
    LEOcur_command = caller;
    return caller->sense = cmd.sense;
}
