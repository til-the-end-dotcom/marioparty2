#ifndef _OVERLAYS_OVL_2E_H
#define _OVERLAYS_OVL_2E_H

#include "common_structs.h"
#include "game/mgplayer.h"

/* Hexagon Heat: the players must reach the panel in the color of the flag before the others sink in the lava */

#define HEX_PLAYER_MAX 4
#define HEX_PANEL_MAX 7
/* the panel in the middle and the ones around it */
#define HEX_OUTER_PANEL_MAX 6

#define HEX_PANEL_TOP 550.0f
#define HEX_PANEL_BOTTOM 50.0f

/* velY of a player who stands on something */
#define HEX_ON_GROUND 1000.0f

enum {
    HEX_PANELS_WAIT_TOP = 0,
    HEX_PANELS_RISE = 1,
    HEX_PANELS_SINK = 2,
    HEX_PANELS_WAIT_BOTTOM = 3
};

enum {
    HEX_RESULT_NONE = 0,
    HEX_RESULT_WINNER = 1,
    HEX_RESULT_DRAW = 2
};

typedef struct HexPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} HexPoint;

/* data of the objects that are no players */
typedef struct HexWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ s8 unk03; // only written
    /* 0x04 */ u8 no; /* 1 to 7 for the panels */
    /* 0x05 */ char unk05[0xAF];
} HexWork; // size: 0xB4

typedef struct HexModelVertex {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ char unk06[0xA];
} HexModelVertex; // size: 0x10

typedef struct HexModelFace {
    /* 0x00 */ u8 count;
    /* 0x02 */ s16 vertex[11];
} HexModelFace; // size: 0x18

#endif
