#ifndef _OVERLAYS_OVL_06_H
#define _OVERLAYS_OVL_06_H

#include "types.h"

#define PRIZE_KOOPA_KID 0
#define PRIZE_BOWSER_BOMB (ITEM_BOWSER_BOMB + 1)

/* what the player has hit */
enum {
    RESULT_NONE = -1, /* not yet */
    RESULT_NOTHING = 0, /* Koopa Kid, or the time is up */
    RESULT_BOWSER_BOMB = 1, /* an item that nobody wants */
    RESULT_ITEM = 2
};

/* steps of the game */
enum {
    PHASE_START = 0,
    PHASE_WALK_IN = 1, /* the player walks to the disc */
    PHASE_STAND = 2, /* the player gets ready, only the shadow moves */
    PHASE_PRIZE_DROP = 3, /* the items fall on the stacks and Koopa Kid jumps on its own */
    PHASE_START_MESSAGE = 4,
    PHASE_PLAY = 5, /* the player can strike until the time is up */
    PHASE_FINISH_MESSAGE = 6,
    PHASE_PRIZE_RISE = 7, /* the prize that was hit comes to the player */
    PHASE_RESULT = 8,
    PHASE_RESULT_WAIT = 9,
    PHASE_EXIT = 10
};

/* one of the six stacks on the disc and the prize on top of it */
typedef struct DiscSlot {
    /* 0x00 */ u8 item; // PRIZE_KOOPA_KID, or the item number plus 1
    /* 0x01 */ s8 level; // blocks that are left
    /* 0x02 */ s8 hit;
    /* 0x04 */ u16 timer;
    /* 0x08 */ f32 y; // height of the prize
    /* 0x0C */ f32 baseY; // height of the stack
    /* 0x10 */ f32 offsetZ;
    /* 0x14 */ f32 rise;
    /* 0x18 */ f32 height;
    /* 0x1C */ f32 bob;
} DiscSlot; // sizeof 0x20

#endif
