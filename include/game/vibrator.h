#ifndef _VIBRATOR_H_
#define _VIBRATOR_H_

#include "common.h"
#include "engine/siman.h"

extern void func_800882BC_88EBC();
extern s32 func_8008830C_88F0C();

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

void func_80088604_89204(s16 contId, s16 onTime, s16 offTime, s16 duration);
s32 func_800883B8_88FB8(s16* contId);

#endif
