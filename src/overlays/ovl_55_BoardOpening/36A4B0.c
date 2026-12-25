/*
 * Figures and costumes of Rules Land for the opening.
 */
#include "common.h"
#include "types.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_55.h"

extern s32 *opBoard_RulesMotionTbl[]; // motions of each character
extern s32 opBoard_RulesGuideMotions[]; // motions of the guide

void opBoard_RulesInit(void);
void opBoard_RulesPlayer(s32 player);

// Loads the figures of Rules Land.
void opBoard_RulesInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj = MBModelCreate(gPlayers[i].character + 15, opBoard_RulesMotionTbl[gPlayers[i].character]);
        MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
        MBModelDispOff(gPlayers[i].player_obj);
    }
    opBoard_GuideObj = MBModelFileCreate(0x80035, 13, 1.0f, 0.7f, opBoard_RulesGuideMotions);
    MBModelDispOff(opBoard_GuideObj);
}

// Dresses a player for Rules Land.
void opBoard_RulesPlayer(s32 player) {
    MBPlayerModelCreate(player, opBoard_RulesMotionTbl[gPlayers[player].character], 2);
    gPlayers[player].flags |= 2;
    MBPlayerEyeMotionCreate(&gPlayers[player], 2, 0);
}
