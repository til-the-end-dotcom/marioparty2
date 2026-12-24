#ifndef _OVERLAYS_OVL_0E_H
#define _OVERLAYS_OVL_0E_H

#include "common_structs.h"
#include "game/object.h"

/* state of a pin; the players are pins 0 to 2 */
typedef struct BowlPin {
    /* 0x00 */ f32 tilt;
    /* 0x04 */ f32 direction; // in which it falls
    /* 0x08 */ f32 maxTilt;
    /* 0x0C */ f32 coinHeight;
    /* 0x10 */ f32 coinSpeed;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s8 blinkTime; // frames of blinking before it is gone
    /* 0x17 */ u8 isDown;
    /* 0x18 */ u8 isGone;
} BowlPin; // sizeof 0x1C

/* motion of a player that is dressed as a pin */
typedef struct BowlPinMotion {
    /* 0x00 */ f32 speedY;
    /* 0x04 */ f32 wobbleSpeed;
    /* 0x08 */ f32 direction;
    /* 0x0C */ f32 oldX; // where a computer player chose last
    /* 0x10 */ f32 oldZ;
    /* 0x14 */ s16 isJumping;
    /* 0x16 */ s16 wobbleTime;
    /* 0x18 */ s16 onGround;
    /* 0x1A */ s16 isWobbling;
    /* 0x1C */ s16 wobbleSide; // -1 or 0, changes at each turn
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s8 stickPos;
    /* 0x21 */ s8 stickX[8];
    /* 0x29 */ s8 stickY[8];
    /* 0x31 */ s8 cpuJump; // jump in the next frame
    /* 0x32 */ s8 unk32;
    /* 0x33 */ s8 lastX; // last position of the stick
    /* 0x34 */ s8 lastY;
    /* 0x35 */ u8 cpuMode; // how a computer player runs away (0 to 3)
} BowlPinMotion; // sizeof 0x38

/* files and attachment points for the head of a character */
typedef struct BowlHead {
    /* 0x00 */ s32 character;
    /* 0x04 */ s32 file;
    /* 0x08 */ char headName[0x20];
    /* 0x28 */ char pinName[0x20];
} BowlHead; // sizeof 0x48

typedef struct BowlRange {
    /* 0x00 */ f32 min;
    /* 0x04 */ f32 max;
} BowlRange;

extern u8 bowlOver_lane; // number of the lane (0 to 2)
extern s8 bowlOver_ballNum; // number of balls that are left
extern BowlPin bowlOver_pins[6]; // state of the pins
extern BowlPinMotion bowlOver_pinMotions[6]; // movement of the pins
extern s16 bowlOver_ballIcons[2]; // sprites of the balls that are left
extern omObjData *bowlOver_pinObjs[6]; // objects of the pins, first the three players

#endif
