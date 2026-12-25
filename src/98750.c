/* libleo (64DD disk drive): commands to the drive's controller chip and its status. */
#include "ultra64.h"
#include "PR/leo_internal.h"

/* bits of leoUnitAttention */
#define UNIT_ATTENTION_DISK_CHANGE 1
#define UNIT_ATTENTION_RESET 2

/* reads the status of the drive */
u32 leoAnalize_asic_status(void) {
    u32 status;

    osEPiReadIo(LEOPiInfo, ASIC_STATUS, &leoAsicStatus);
    status = leoAsicStatus ^ ASIC_STATUS_DISK;
    if (status & 0x01C3FFFF) {
        if (status & 0x01C1FFFF) {
            LEOdrive_flag = 0;
        }
        if (status & 0xFFFF) {
            return LEO_SENSE_DEVICE_COMMUNICATION_FAILURE;
        }
        if ((status & (ASIC_STATUS_BUSY | ASIC_STATUS_RESET)) == ASIC_STATUS_BUSY) {
            return LEO_SENSE_COMMAND_PHASE_ERROR;
        }
        if (status & ASIC_STATUS_RESET) {
            leoUnitAttention |= UNIT_ATTENTION_RESET;
            return LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED;
        }
        if (status & ASIC_STATUS_DISK) {
            return LEO_SENSE_EJECTED_ILLEGALLY_RESUME;
        }
        if (status & ASIC_STATUS_DISK_CHANGE) {
            leoUnitAttention |= UNIT_ATTENTION_DISK_CHANGE;
            return LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED;
        }
        if (status & ASIC_STATUS_MECHANIC_ERROR) {
            return LEO_SENSE_NO_SEEK_COMPLETE;
        }
    }
    return 0;
}

/* checks that the drive can take a command */
u8 leoChk_asic_ready(u32 cmd) {
    u32 sense;

    sense = leoAnalize_asic_status();
    switch (sense) {
        case LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED:
            if (cmd == ASIC_CMD_CLR_DISK_CHANGE) {
                return 0;
            }
        case LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED:
            if (leoAsicStatus & ASIC_STATUS_BUSY) {
                break;
            }
            if (cmd == ASIC_CMD_CLR_RESET) {
                return 0;
            }
            if (leoRecv_event_mesg(OS_MESG_NOBLOCK) != 0) {
                return LEO_SENSE_WAITING_NMI;
            }
            osEPiWriteIo(LEOPiInfo, ASIC_STATUS, ASIC_CMD_CLR_RESET);
            if (leoRecv_event_mesg(OS_MESG_BLOCK) != 0) {
                return LEO_SENSE_WAITING_NMI;
            }
            break;
        case LEO_SENSE_EJECTED_ILLEGALLY_RESUME:
            if (cmd & 1) {
                break;
            }
        case LEO_SENSE_NO_SEEK_COMPLETE:
            return 0;
    }
    return sense;
}

/* checks how a command ended */
u8 leoChk_done_status(u32 cmd) {
    u32 status;
    u32 sense;

    sense = leoAnalize_asic_status();
    switch (sense) {
        case LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED:
        case LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED:
            if (leoAsicStatus & ASIC_STATUS_BUSY) {
                break;
            }
            if (leoRecv_event_mesg(OS_MESG_NOBLOCK) != 0) {
                return LEO_SENSE_WAITING_NMI;
            }
            osEPiWriteIo(LEOPiInfo, ASIC_STATUS, ASIC_CMD_CLR_RESET);
            if (leoRecv_event_mesg(OS_MESG_BLOCK) != 0) {
                return LEO_SENSE_WAITING_NMI;
            }
            break;
        case LEO_SENSE_EJECTED_ILLEGALLY_RESUME:
            if (cmd & 1) {
                break;
            }
            return 0;
        case LEO_SENSE_NO_SEEK_COMPLETE:
            osEPiWriteIo(LEOPiInfo, ASIC_DATA, 0);
            if (leoRecv_event_mesg(OS_MESG_NOBLOCK) != 0) {
                return LEO_SENSE_WAITING_NMI;
            }
            osEPiWriteIo(LEOPiInfo, ASIC_STATUS, ASIC_CMD_REQ_STATUS);
            if (leoRecv_event_mesg(OS_MESG_BLOCK) != 0) {
                return LEO_SENSE_WAITING_NMI;
            }
            osEPiReadIo(LEOPiInfo, ASIC_DATA, &status);
            sense = leoChk_asic_ready(ASIC_CMD_REQ_STATUS);
            if (sense != 0) {
                return sense;
            }
            if (status & 0x10000) {
                return LEO_SENSE_DIAGNOSTIC_FAILURE;
            }
            if (status & 0x20000) {
                return LEO_SENSE_NO_REFERENCE_POSITION_FOUND;
            }
            if (status & 0x40000) {
                return LEO_SENSE_DRIVE_NOT_READY;
            }
            if (status & 0x80000) {
                return LEO_SENSE_NO_SEEK_COMPLETE;
            }
            if (status & 0x200000) {
                return LEO_SENSE_UNKNOWN_FORMAT;
            }
            return LEO_SENSE_DEVICE_COMMUNICATION_FAILURE;
    }
    return sense;
}

/* sends a command to the drive */
u8 leosend_asic_cmd_i(u32 cmd, u32 data) {
    u8 sense;

    sense = leoChk_asic_ready(cmd);
    if (sense != 0) {
        return LEOcur_command->sense = sense;
    }
    osEPiWriteIo(LEOPiInfo, ASIC_DATA, data);
    if (leoRecv_event_mesg(OS_MESG_NOBLOCK) != 0) {
        return LEOcur_command->sense = LEO_SENSE_WAITING_NMI;
    }
    osEPiWriteIo(LEOPiInfo, ASIC_STATUS, cmd);
    return 0;
}

/* waits until the drive has done a command */
u8 leoWait_mecha_cmd_done(u32 cmd) {
    u32 sense;

    if (leoRecv_event_mesg(OS_MESG_BLOCK) != 0) {
        return LEO_SENSE_WAITING_NMI;
    }
    sense = leoChk_done_status(cmd);
    if (sense != 0) {
        return sense;
    }
    return 0;
}

// Sends a command to the drive and waits.
u8 leosend_asic_cmd_w(u32 cmd, u32 data) {
    u32 sense;

    sense = leosend_asic_cmd_i(cmd, data);
    if (sense != 0) {
        return sense;
    }
    return leoWait_mecha_cmd_done(cmd);
}

/* sends a command that also works after the disk was changed */
u8 leosend_asic_cmd_w_nochkDiskChange(u32 cmd, u32 data) {
    u8 sense;
    u32 result;

    sense = leoChk_asic_ready(cmd);
    if (sense != LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED && sense != 0) {
        return LEOcur_command->sense = sense;
    }
    osEPiWriteIo(LEOPiInfo, ASIC_DATA, data);
    if (leoRecv_event_mesg(OS_MESG_NOBLOCK) != 0) {
        return LEOcur_command->sense = LEO_SENSE_WAITING_NMI;
    }
    osEPiWriteIo(LEOPiInfo, ASIC_STATUS, cmd);
    if (leoRecv_event_mesg(OS_MESG_BLOCK) != 0) {
        return LEO_SENSE_WAITING_NMI;
    }
    result = leoChk_done_status(cmd);
    if (result != LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED && result != 0) {
        return result;
    }
    return 0;
}

// Looks for the index mark of the disk and waits.
u8 leoDetect_index_w(void) {
    return leosend_asic_cmd_w(ASIC_CMD_DETECT_INDEX, 0);
}

// Moves the head to the first track without waiting.
u8 leoRecal_i(void) {
    return leosend_asic_cmd_i(ASIC_CMD_RECALIBRATE, 0);
}

// Moves the head to the first track and waits.
u8 leoRecal_w(void) {
    return leosend_asic_cmd_w(ASIC_CMD_RECALIBRATE, 0);
}

/* moves the head to the target */
u8 leoSeek_i(u16 write) {
    u32 track;

    track = ((LEOtgt_param.head << 12) + LEOtgt_param.cylinder) << 16;
    if (write == 0) {
        return leosend_asic_cmd_i(ASIC_CMD_SEEK_READ, track);
    } else {
        return leosend_asic_cmd_i(ASIC_CMD_SEEK_WRITE, track);
    }
}

// Moves the head to the track of the current block and waits.
u8 leoSeek_w(void) {
    u8 sense;

    sense = leoSeek_i(0);
    if (sense != 0) {
        return sense;
    }
    return leoWait_mecha_cmd_done(ASIC_CMD_SEEK_READ);
}

/* waits for the drive. Returns nonzero when LeoReset was called */
u8 leoRecv_event_mesg(s32 flag) {
    OSMesg mesg;

    if (osRecvMesg(&LEOevent_que, &mesg, flag) == 0 && mesg == (OSMesg)LEO_MESG_RESET) {
        leoDrive_reset();
        return 0xFF;
    }
    return 0;
}

/* returns nonzero when it makes no sense to try the command again */
s32 leoChk_err_retry(u32 sense) {
    if (leoCommandNo == LEO_COMMAND_READ_DISK_ID || leoCommandNo == LEO_COMMAND_START_STOP) {
        switch (sense) {
            case LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED:
                leoUnitAttention |= UNIT_ATTENTION_RESET;
            case LEO_SENSE_DIAGNOSTIC_FAILURE:
            case LEO_SENSE_COMMAND_PHASE_ERROR:
            case LEO_SENSE_WAITING_NMI:
            case LEO_SENSE_DEVICE_COMMUNICATION_FAILURE:
            case LEO_SENSE_MEDIUM_NOT_PRESENT:
            case LEO_SENSE_EJECTED_ILLEGALLY_RESUME:
                LEOdrive_flag = 0;
                return -1;
        }
    } else {
        switch (sense) {
            case LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED:
                leoUnitAttention |= UNIT_ATTENTION_RESET;
            case LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED:
                leoUnitAttention |= UNIT_ATTENTION_DISK_CHANGE;
            case LEO_SENSE_DIAGNOSTIC_FAILURE:
            case LEO_SENSE_COMMAND_PHASE_ERROR:
            case LEO_SENSE_WAITING_NMI:
            case LEO_SENSE_DEVICE_COMMUNICATION_FAILURE:
            case LEO_SENSE_MEDIUM_NOT_PRESENT:
            case LEO_SENSE_EJECTED_ILLEGALLY_RESUME:
                LEOdrive_flag = 0;
                return -1;
        }
    }
    return 0;
}

// State of the drive: disk inserted, motor and head.
u8 leoChk_cur_drvmode(void) {
    u8 result;

    result = 0;
    if (!(leoAsicStatus & ASIC_STATUS_DISK)) {
        result = LEO_TEST_UNIT_MR;
    }
    if (leoAsicStatus & ASIC_STATUS_HEAD_RETRACTED) {
        result |= LEO_TEST_UNIT_RE;
    }
    if (leoAsicStatus & ASIC_STATUS_MOTOR_STOPPED) {
        result |= LEO_TEST_UNIT_SS;
    }
    return result;
}

// Resets the drive.
void leoDrive_reset(void) {
    osEPiWriteIo(LEOPiInfo, ASIC_HARD_RESET, 0xAAAA0000);
}

// State bits for a changed disk and a reset.
u32 leoChkUnit_atten(void) {
    return leoUnitAttention;
}

// Error code for a changed disk or a reset.
u32 leoRetUnit_atten(void) {
    if (leoUnitAttention & UNIT_ATTENTION_RESET) {
        return LEO_SENSE_POWERONRESET_DEVICERESET_OCCURED;
    }
    if (leoUnitAttention & UNIT_ATTENTION_DISK_CHANGE) {
        return LEO_SENSE_MEDIUM_MAY_HAVE_CHANGED;
    }
    return 0;
}

// Clears the reset bit.
void leoClrUA_RESET(void) {
    leoUnitAttention &= ~UNIT_ATTENTION_RESET;
}

// Clears the bit for a changed disk.
void leoClrUA_MEDIUM_CHANGED(void) {
    leoUnitAttention &= ~UNIT_ATTENTION_DISK_CHANGE;
}

// Sets the bit for a changed disk.
void leoSetUA_MEDIUM_CHANGED(void) {
    leoUnitAttention |= UNIT_ATTENTION_DISK_CHANGE;
}

// Sets only the bit for a changed disk.
void leoInitUnit_atten(void) {
    leoUnitAttention = UNIT_ATTENTION_DISK_CHANGE;
}
