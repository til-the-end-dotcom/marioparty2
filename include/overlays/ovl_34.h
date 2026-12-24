#ifndef _OVERLAYS_OVL_34_H
#define _OVERLAYS_OVL_34_H

#include "types.h"
#include "game/object.h"
#include "game/mgplayer.h"

#define WHEEL_NUM 3

/* chanceTime_TradeKind: what the two players trade; "left" and "right" are the outer wheels */
enum {
    TRADE_LEFT_3_COINS, TRADE_RIGHT_3_COINS, TRADE_LEFT_20_COINS, TRADE_RIGHT_20_COINS,
    TRADE_LEFT_30_COINS, TRADE_RIGHT_30_COINS, TRADE_LEFT_STAR, TRADE_RIGHT_STAR,
    TRADE_ALL_COINS, TRADE_ALL_STARS, TRADE_ALL, TRADE_LEFT_10_COINS, TRADE_LEFT_40_COINS
};

extern s8 chanceTime_IsKoopaTime;
extern s8 chanceTime_IsPlayerOnGround;
extern s8 chanceTime_IsAllHit;
extern u16 chanceTime_IsWheelStopped[WHEEL_NUM];
extern s8 chanceTime_IsWheelTurnOn;
extern u8 chanceTime_LeftPlayer;
extern u8 chanceTime_RightPlayer;
extern u8 chanceTime_TradeKind;
extern u16 chanceTime_WalkButtonsNew[MAX_PLAYERS];
extern s8 chanceTime_WalkStickX[MAX_PLAYERS];
extern s8 chanceTime_TradePlayers[2];
extern s8 chanceTime_OtherPlayers[MAX_PLAYERS];
extern s8 chanceTime_WalkStickY[MAX_PLAYERS];
extern u16 chanceTime_WalkButtons[MAX_PLAYERS];
extern omObjData *chanceTime_WheelObjs[WHEEL_NUM];

void chanceTime_WheelModelLoad(void);
void chanceTime_WalkMiddleProc(void);
void chanceTime_WalkOutProc(void);
void chanceTime_WalkLeftProc(void);

#endif
