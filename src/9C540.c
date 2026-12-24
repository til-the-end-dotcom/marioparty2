/* libleo (64DD disk drive): commands that read and set the drive's clock. */
#include "ultra64.h"
#include "PR/os_internal.h"
#include "PR/leo_internal.h"

#define LEO_CLOCK_CMD ((LEOCmdRtc *)LEOcur_command)

typedef struct LEOClock {
    /* 0x00 */ u8 year;
    /* 0x01 */ u8 month;
    /* 0x02 */ u8 day;
    /* 0x03 */ u8 hour;
    /* 0x04 */ u8 minute;
    /* 0x05 */ u8 second;
    /* 0x06 */ u8 pad[6];
} LEOClock;

const u8 leoTimeMaxTbl[] = { 0x63, 12, 31, 23, 59, 59 };
const u8 leoMonthDayTbl[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

u8 __locReadTimer(LEOClock *clock);
u8 __locSetTimer(LEOClock *clock);

// Command: reads the clock.
void leoReadTimer(void) {
    u8 sense;
    LEOClock clock;

    sense = __locReadTimer(&clock);
    LEO_CLOCK_CMD->yearLo = clock.year;
    LEO_CLOCK_CMD->month = clock.month;
    LEO_CLOCK_CMD->day = clock.day;
    LEO_CLOCK_CMD->hour = clock.hour;
    LEO_CLOCK_CMD->minute = clock.minute;
    LEO_CLOCK_CMD->second = clock.second;
    if (sense != 0) {
        LEO_CLOCK_CMD->sense = sense;
        LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    if (LEO_CLOCK_CMD->yearLo >= 0x96U) {
        LEO_CLOCK_CMD->yearHi = 0x19;
    } else {
        LEO_CLOCK_CMD->yearHi = 0x20;
    }
    LEO_CLOCK_CMD->status = LEO_STATUS_GOOD;
}

// Command: sets the clock.
void leoSetTimer(void) {
    u8 *p;
    u32 value;
    u32 i;
    u32 tmp; // NO-EFFECT-REVIEW: tmp and pad are never used. Only the size of the stack frame in the ROM asks for them.
    u32 pad[2];
    u32 year;
    u32 month;
    u8 sense;
    LEOClock clock;

    p = &LEO_CLOCK_CMD->yearLo;
    for (i = 0; i < 6;) {
        value = p[i];
        if ((value & 0xF) >= 10) {
            LEO_CLOCK_CMD->sense = LEO_SENSE_ILLEGAL_TIMER_VALUE;
            LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
            return;
        }
        value -= (value >> 4) * 6;
        switch (i) {
            case 2:
                if (leoMonthDayTbl[month] < value && (value != 29 || (year & 3) != 0)) {
                    LEO_CLOCK_CMD->sense = LEO_SENSE_ILLEGAL_TIMER_VALUE;
                    LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
                    return;
                }
                /* fallthrough */
            case 1:
                if (value == 0) {
                    LEO_CLOCK_CMD->sense = LEO_SENSE_ILLEGAL_TIMER_VALUE;
                    LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
                    return;
                }
                break;
        }
        if (leoTimeMaxTbl[i] < value) {
            LEO_CLOCK_CMD->sense = LEO_SENSE_ILLEGAL_TIMER_VALUE;
            LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
            return;
        }
        i++;
        year = month;
        month = value;
    }
    clock.year = LEO_CLOCK_CMD->yearLo;
    clock.month = LEO_CLOCK_CMD->month;
    clock.day = LEO_CLOCK_CMD->day;
    clock.hour = LEO_CLOCK_CMD->hour;
    clock.minute = LEO_CLOCK_CMD->minute;
    clock.second = LEO_CLOCK_CMD->second;
    if ((sense = __locSetTimer(&clock)) != 0) {
        LEO_CLOCK_CMD->sense = sense;
        LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    if ((sense = __locReadTimer(&clock)) != 0) {
        LEO_CLOCK_CMD->sense = sense;
        LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    if (clock.year != LEO_CLOCK_CMD->yearLo || clock.month != LEO_CLOCK_CMD->month ||
        clock.day != LEO_CLOCK_CMD->day || clock.hour != LEO_CLOCK_CMD->hour ||
        clock.minute != LEO_CLOCK_CMD->minute || clock.second != LEO_CLOCK_CMD->second) {
        LEO_CLOCK_CMD->sense = LEO_SENSE_ILLEGAL_TIMER_VALUE;
        LEO_CLOCK_CMD->status = LEO_STATUS_CHECK_CONDITION;
        return;
    }
    LEO_CLOCK_CMD->status = LEO_STATUS_GOOD;
}

// Reads the clock of the drive.
u8 __locReadTimer(LEOClock *clock) {
    u32 data;
    u8 sense;

    if ((sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_GET_MIN_SEC, 0)) != 0) {
        return sense;
    }
    osEPiReadIo(LEOPiInfo, ASIC_DATA, &data);
    clock->minute = (data & 0xFF000000) >> 24;
    clock->second = (data & 0xFF0000) >> 16;
    if ((sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_GET_DAY_HOUR, 0)) != 0) {
        clock->minute &= 0xFF7F;
        return sense;
    }
    osEPiReadIo(LEOPiInfo, ASIC_DATA, &data);
    clock->day = (data & 0xFF000000) >> 24;
    clock->hour = (data & 0xFF0000) >> 16;
    if ((sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_GET_YEAR_MONTH, 0)) != 0) {
        clock->minute &= 0xFF7F;
        return sense;
    }
    osEPiReadIo(LEOPiInfo, ASIC_DATA, &data);
    clock->year = (data & 0xFF000000) >> 24;
    clock->month = (data & 0xFF0000) >> 16;
    if (clock->minute & 0x80) {
        clock->minute &= 0xFF7F;
        return LEO_SENSE_REAL_TIME_CLOCK_FAILURE;
    }
    return 0;
}

// Sets the clock of the drive.
u8 __locSetTimer(LEOClock *clock) {
    u32 date;
    u32 dayHour;
    u32 minSec;
    u8 sense;

    date = (clock->year << 24) + (clock->month << 16);
    dayHour = (clock->day << 24) + (clock->hour << 16);
    minSec = (clock->minute << 24) + (clock->second << 16);
    if ((sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_SET_YEAR_MONTH, date)) != 0 ||
        (sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_SET_DAY_HOUR, dayHour)) != 0 ||
        (sense = leosend_asic_cmd_w_nochkDiskChange(ASIC_CMD_SET_MIN_SEC, minSec)) != 0) {
        return sense;
    }
    return 0;
}
