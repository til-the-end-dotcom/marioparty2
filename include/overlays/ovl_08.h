#ifndef _OVL_08_H
#define _OVL_08_H

#include "ultra64.h"
#include "common_structs.h"
#include "game/object.h"

#define CELL_SIZE 240.0f
#define CELL_HALF 120.0f
#define TILE_HEIGHT -120.0f
#define EDGE_SIZE 30.0f
#define LAVA_HEIGHT -600.0f
#define TILE_A_NUM 3
#define TILE_B_NUM 4
/* the floor: 3 x 3 cells, row by row from the back left, with the center in cell 4 */
#define CELL_NUM 9

/* state of the group of tiles, in work[0] of the object */
typedef enum LavaTileState {
    LAVA_TILE_WAIT,
    LAVA_TILE_SHAKE_START,
    LAVA_TILE_MOVE,
    LAVA_TILE_SHAKE_END,
    LAVA_TILE_NEXT
} LavaTileState;

/* a cell of the floor that is free while its tile is away */
typedef struct LavaRect {
    /* 0x00 */ s8 no;
    /* 0x04 */ f32 minX;
    /* 0x08 */ f32 minZ;
    /* 0x0C */ f32 maxX;
    /* 0x10 */ f32 maxZ;
} LavaRect; // sizeof 0x14

extern Vec lavaTileIsle_tileBPos[TILE_B_NUM]; // places of the tiles of group B
extern LavaRect lavaTileIsle_tileARects[4]; // the four gaps that tiles of group A move into
extern Vec lavaTileIsle_tileAPos[TILE_A_NUM]; // places of the tiles of group A
extern LavaRect lavaTileIsle_tileBRects[5]; // the five gaps that tiles of group B move into
extern s8 lavaTileIsle_tileANo; // number of the tile of group A that moves next
extern omObjData *lavaTileIsle_tileBObj; // object of the tiles B
extern omObjData *lavaTileIsle_tileAObj; // object of the tiles A
extern s8 lavaTileIsle_tileBNo; // number of the tile of group B that moves next
extern s8 lavaTileIsle_result; // -1 not yet, 0 one player has won, 1 nobody

#endif
