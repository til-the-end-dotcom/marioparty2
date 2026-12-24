#ifndef _OVERLAYS_OVL_27_H
#define _OVERLAYS_OVL_27_H

#include "common_structs.h"
#include "game/hmfman.h"
#include "game/mgitem.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"

#define MAST_NUM 4       // one mast for each player
#define MAST_SPAR_NUM 8  // cross spars of a mast
#define MAST_COIN_NUM 5  // coins of a mast

/* abandonShip_Phase: what happens to the ship */
enum { SHIP_SAIL, SHIP_HIT_ROCK, SHIP_BREAK, SHIP_BARREL, SHIP_READY, SHIP_SINK, SHIP_FINISH, SHIP_RESULT, SHIP_WINNER };

/* abandonShip_Result: result of the game */
enum { ABANDON_NOBODY, ABANDON_WINNER, ABANDON_COASTER_OVER };

/* work[1] of a player */
enum {
    CLIMBER_START, CLIMBER_RUN, CLIMBER_AT_MAST, CLIMBER_HOLD, CLIMBER_CLIMB, CLIMBER_TO_LEFT, CLIMBER_TO_RIGHT,
    CLIMBER_SWIM, CLIMBER_FETCHED, CLIMBER_RIDE, CLIMBER_GONE, CLIMBER_WIN, CLIMBER_CHEER
};

extern s8 abandonShip_Result;
extern s8 abandonShip_Leader;
extern s8 abandonShip_Phase;
extern f32 abandonShip_MastX[MAST_NUM];
extern f32 abandonShip_SeaHeight;
extern f32 abandonShip_DeckHeight;
extern s8 abandonShip_SparSides[][MAST_SPAR_NUM];
extern s8 abandonShip_CoinSpars[][MAST_COIN_NUM];
extern s8 abandonShip_CameraState;
extern Vec2f abandonShip_CoinPos[MAST_NUM][MAST_COIN_NUM];
extern s8 abandonShip_Layout;
extern f32 abandonShip_SparY[MAST_SPAR_NUM];
extern omObjData *abandonShip_MastObjs[MAST_NUM];

void abandonShip_DirectionGet(Vec *out, Vec *from, Vec *to);

void abandonShip_PlayerCreate(void);

#endif
