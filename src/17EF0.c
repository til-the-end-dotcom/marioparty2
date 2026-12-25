/*
 * State of the controllers: held and newly pressed buttons, with the stick also counted as d-pad
 * presses.
 *
 * Mario Party 3: src/input.c.
 */
#include "common.h"

#define STICK_MIN 30 // the stick counts as pressed from here
#define REPEAT_DELAY 15 // frames until a held button repeats
#define REPEAT_INTERVAL 5

// Clears the button state of every controller.
void ContDataInit(void) {
    s16 i;
    for (i = 0; i < MAXCONTROLLERS; ++i) {
        ContBtn[i] =
            ContBtnPrev[i] =
                ContBtnDown[i] =
                    ContBtnRep[i] =
                        HuPadRepeatTimerTbl[i] = 0;
    }
}

// Reads each controller, treats the stick as d-pad presses, and works out new presses and the auto-repeat presses.
void ContDataUpdate(void) {
    s16 i;
    s32 signX;
    s32 signY;
    u16 buttons;
    s8 stickX;
    s8 stickY;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        ContBtnPrev[i] = ContBtn[i];
        buttons = HuPadBtn[i];
        stickX = HuPadStkX[i];
        signX = ((stickX >> 7) | 1);

        if (((stickX * signX) - STICK_MIN) > 0) {
            if (signX > 0) {
                buttons = (buttons & ~L_JPAD) | R_JPAD;
            } else {
                buttons = (buttons & ~R_JPAD) | L_JPAD;
            }
        }

        stickY = HuPadStkY[i];
        signY = ((stickY >> 7) | 1);

        if (((stickY * signY) - STICK_MIN) > 0) {
            if (signY > 0) {
                buttons = (buttons & ~D_JPAD) | U_JPAD;
            } else {
                buttons = (buttons & ~U_JPAD) | D_JPAD;
            }
        }

        ContBtn[i] = buttons;
        ContBtnDown[i] = buttons & (buttons ^ ContBtnPrev[i]);

        if ((buttons & 0xFFFF) != ContBtnPrev[i]) {
            HuPadRepeatTimerTbl[i] = REPEAT_DELAY;
            ContBtnRep[i] = ContBtnDown[i];
        } else {
            if (HuPadRepeatTimerTbl[i] > 0) {
                HuPadRepeatTimerTbl[i]--;
                ContBtnRep[i] = ContBtnDown[i];
            } else {
                HuPadRepeatTimerTbl[i] = REPEAT_INTERVAL;
                ContBtnRep[i] = buttons;
            }
        }
    }
}
