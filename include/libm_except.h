#ifndef _LIBM_EXCEPT_H
#define _LIBM_EXCEPT_H

#include "common.h"

// Error types of the math library (System V matherr interface)
#define DOMAIN 1
#define SING 2
#define OVERFLOW 3
#define UNDERFLOW 4

typedef struct MathException {
    /* 0x00 */ s32 type;
    /* 0x04 */ char *name;
    /* 0x08 */ f64 arg1;
    /* 0x10 */ f64 arg2;
    /* 0x18 */ f64 retval;
} MathException; // sizeof 0x20

s32 _mathErrorHook(MathException *exception);

// Reports a math error to _mathErrorHook (matherr), sets errno and returns retval

#endif
