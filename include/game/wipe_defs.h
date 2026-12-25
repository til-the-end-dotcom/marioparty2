#ifndef _GAME_WIPE_DEFS_H
#define _GAME_WIPE_DEFS_H

// Kinds of wipes for InitFadeIn, InitFadeOut and the functions of the board that take a wipe.
// Mario Party 3 has other numbers (WIPE_... in its include/wipe.h).
enum WIPE_TYPES {
    WIPE_FADE = 0,
    WIPE_CIRCLE = 1,
    WIPE_MASK22 = 2, // 2 to 7: through the shape of a picture, numbered like the pictures
    WIPE_MASK23 = 3,
    WIPE_MASK24 = 4,
    WIPE_MASK25 = 5,
    WIPE_MASK26 = 6,
    WIPE_MASK27 = 7,
    WIPE_SHAPE1C = 8, // 8 to 14: one more set of pictures, all drawn by the same function
    WIPE_SHAPE20 = 9,
    WIPE_SHAPE21 = 10,
    WIPE_SHAPE22 = 11,
    WIPE_SHAPE1D = 12,
    WIPE_SHAPE1E = 13,
    WIPE_SHAPE1F = 14,
    WIPE_SHRINK = 0xFC, // out only: the picture loses detail and gets darker
    WIPE_SQUARES = 0xFD, // the old screen falls apart into squares
    WIPE_CROSS_FADE = 0xFE, // from the old screen to the new one
    WIPE_LAST = 0xFF // the same as the last time
};

#endif
