#include "ultra64.h"
#include "PR/os_internal.h"

typedef struct LEOClock {
    /* 0x00 */ u8 year;
    /* 0x01 */ u8 month;
    /* 0x02 */ u8 day;
    /* 0x03 */ u8 hour;
    /* 0x04 */ u8 minute;
    /* 0x05 */ u8 second;
    /* 0x06 */ u8 unk06[6];
} LEOClock;

typedef struct LEOCmdRtc {
    /* 0x00 */ u8 command;
    /* 0x01 */ u8 reserved1;
    /* 0x02 */ u8 control;
    /* 0x03 */ u8 reserved3;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 sense;
    /* 0x08 */ OSMesgQueue *post;
    /* 0x0C */ u8 unk0C;
    /* 0x0D */ u8 yearHi;
    /* 0x0E */ u8 yearLo;
    /* 0x0F */ u8 month;
    /* 0x10 */ u8 day;
    /* 0x11 */ u8 hour;
    /* 0x12 */ u8 minute;
    /* 0x13 */ u8 second;
} LEOCmdRtc;

const u8 D_800D41E0_D4DE0[] = { 0x63, 12, 31, 23, 59, 59 };
const u8 D_800D41E8_D4DE8[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
extern LEOCmdRtc *D_800F2060_F2C60;
extern OSPiHandle *D_800F28E0_F34E0;

u8 func_80098028_98C28(u32 cmd, u32 data);
u8 func_8009BC34_9C834(LEOClock *clock);
u8 func_8009BDA4_9C9A4(LEOClock *clock);

void func_8009B940_9C540(void) {
    u8 sense;
    LEOClock clock;

    sense = func_8009BC34_9C834(&clock);
    D_800F2060_F2C60->yearLo = clock.year;
    D_800F2060_F2C60->month = clock.month;
    D_800F2060_F2C60->day = clock.day;
    D_800F2060_F2C60->hour = clock.hour;
    D_800F2060_F2C60->minute = clock.minute;
    D_800F2060_F2C60->second = clock.second;
    if (sense != 0) {
        D_800F2060_F2C60->sense = sense;
        D_800F2060_F2C60->status = 2;
        return;
    }
    if (D_800F2060_F2C60->yearLo >= 0x96U) {
        D_800F2060_F2C60->yearHi = 0x19;
    } else {
        D_800F2060_F2C60->yearHi = 0x20;
    }
    D_800F2060_F2C60->status = 0;
}

void func_8009B9FC_9C5FC(void) {
    u8 *p;
    u32 value;
    u32 i;
    u32 tmp;
    u32 pad[2];
    u32 year;
    u32 month;
    u8 sense;
    LEOClock clock;

    p = &D_800F2060_F2C60->yearLo;
    for (i = 0; i < 6;) {
        value = p[i];
        if ((value & 0xF) >= 10) {
            D_800F2060_F2C60->sense = 0x24;
            D_800F2060_F2C60->status = 2;
            return;
        }
        value -= (value >> 4) * 6;
        switch (i) {
            case 2:
                if (D_800D41E8_D4DE8[month] < value && (value != 29 || (year & 3) != 0)) {
            D_800F2060_F2C60->sense = 0x24;
            D_800F2060_F2C60->status = 2;
            return;
                }
                /* fallthrough */
            case 1:
                if (value == 0) {
            D_800F2060_F2C60->sense = 0x24;
            D_800F2060_F2C60->status = 2;
            return;
                }
                break;
        }
        if (D_800D41E0_D4DE0[i] < value) {
            D_800F2060_F2C60->sense = 0x24;
            D_800F2060_F2C60->status = 2;
            return;
        }
        i++;
        year = month;
        month = value;
    }
    clock.year = D_800F2060_F2C60->yearLo;
    clock.month = D_800F2060_F2C60->month;
    clock.day = D_800F2060_F2C60->day;
    clock.hour = D_800F2060_F2C60->hour;
    clock.minute = D_800F2060_F2C60->minute;
    clock.second = D_800F2060_F2C60->second;
    if ((sense = func_8009BDA4_9C9A4(&clock)) != 0) {
        D_800F2060_F2C60->sense = sense;
        D_800F2060_F2C60->status = 2;
        return;
    }
    if ((sense = func_8009BC34_9C834(&clock)) != 0) {
        D_800F2060_F2C60->sense = sense;
        D_800F2060_F2C60->status = 2;
        return;
    }
    if (clock.year != D_800F2060_F2C60->yearLo || clock.month != D_800F2060_F2C60->month ||
        clock.day != D_800F2060_F2C60->day || clock.hour != D_800F2060_F2C60->hour ||
        clock.minute != D_800F2060_F2C60->minute || clock.second != D_800F2060_F2C60->second) {
        D_800F2060_F2C60->sense = 0x24;
        D_800F2060_F2C60->status = 2;
        return;
    }
    D_800F2060_F2C60->status = 0;
}

u8 func_8009BC34_9C834(LEOClock *clock) {
    u32 data;
    u8 sense;

    if ((sense = func_80098028_98C28(0x140000, 0)) != 0) {
        return sense;
    }
    osEPiReadIo(D_800F28E0_F34E0, 0x5000500, &data);
    clock->minute = (data & 0xFF000000) >> 24;
    clock->second = (data & 0xFF0000) >> 16;
    if ((sense = func_80098028_98C28(0x130000, 0)) != 0) {
        clock->minute &= 0xFF7F;
        return sense;
    }
    osEPiReadIo(D_800F28E0_F34E0, 0x5000500, &data);
    clock->day = (data & 0xFF000000) >> 24;
    clock->hour = (data & 0xFF0000) >> 16;
    if ((sense = func_80098028_98C28(0x120000, 0)) != 0) {
        clock->minute &= 0xFF7F;
        return sense;
    }
    osEPiReadIo(D_800F28E0_F34E0, 0x5000500, &data);
    clock->year = (data & 0xFF000000) >> 24;
    clock->month = (data & 0xFF0000) >> 16;
    if (clock->minute & 0x80) {
        clock->minute &= 0xFF7F;
        return 5;
    }
    return 0;
}

u8 func_8009BDA4_9C9A4(LEOClock *clock) {
    u32 date;
    u32 dayHour;
    u32 minSec;
    u8 sense;

    date = (clock->year << 24) + (clock->month << 16);
    dayHour = (clock->day << 24) + (clock->hour << 16);
    minSec = (clock->minute << 24) + (clock->second << 16);
    if ((sense = func_80098028_98C28(0xF0000, date)) != 0 ||
        (sense = func_80098028_98C28(0x100000, dayHour)) != 0 ||
        (sense = func_80098028_98C28(0x110000, minSec)) != 0) {
        return sense;
    }
    return 0;
}
