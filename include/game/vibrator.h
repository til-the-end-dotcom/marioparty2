#ifndef _VIBRATOR_H_
#define _VIBRATOR_H_

#include "common.h"
#include "engine/siman.h"

// VibratorState.stat
enum {
    VIB_STAT_NONE, // no Rumble Pak
    VIB_STAT_OFF,
    VIB_STAT_ON
};

// VibratorState.mode: what the next retrace does.
enum {
    VIB_MODE_NONE,
    VIB_MODE_STOP,
    VIB_MODE_START,
    VIB_MODE_REPEAT // on and off, RepeatVibrator
};

typedef struct {
    s16 stat;
    s16 mode;
    s16 onTime;
    s16 offTime;
    s16 timer;
    s16 duration;
} VibratorState; // 0xC

typedef struct {
    s16 stateIdx;
    s16 onTime;
    s16 offTime;
    s16 duration;
} VibratorSetting;

#define MOTOR_START		1
#define MOTOR_STOP		0
#define	osMotorStart(x)		__osMotorAccess((x), MOTOR_START)
#define	osMotorStop(x)		__osMotorAccess((x), MOTOR_STOP)
extern s32 __osMotorAccess(OSPfs *, s32);

#endif
