/*
 * Bowser Land, the last board.
 *
 * Some things work the other way round here: the bank takes the coins where it gives them on the other
 * boards, and in the shop the player has to buy what is offered. Other events of its own: the warp
 * pipes, the parade of Bowser, which comes every five turns and drives the players on its route away,
 * and the arrow signs, at which a player can change the route of the parade.
 *
 * The rest is the same on all boards and exists once in each overlay: the star and its guide, map,
 * branches, gates with keys, bank, item shop, Boo, items, and the choices of the computer players.
 * Functions with "ev" in the prefix are events of spaces.
 *
 * Mario Party 3 has its boards in src/overlays (ovl_48_ChillyWaters, w02 to w06) and shares most
 * of this code in ovl_80_shared_board.
 */
#include "common.h"
#include "enums.h"
#include "game/board.h"
#include "game/ovlno.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct ItemMoveWork {
    /* 0x00 */ s16 startX;
    /* 0x02 */ s16 startY;
    /* 0x04 */ s16 endX;
    /* 0x06 */ s16 endY;
    /* 0x08 */ s16 duration;
    /* 0x0A */ s16 spriteGroup;
} ItemMoveWork;

typedef struct PadMaskTbl {
    u8 mask[MAX_PLAYERS];
} PadMaskTbl;

/* sparkle particle flying away from its start point */
typedef struct SparkleWork {
    /* 0x00 */ Vec dir;
    /* 0x0C */ f32 alpha;
    /* 0x10 */ f32 scaleSpeed;
    /* 0x14 */ f32 speed;
    /* 0x18 */ Object *obj;
    /* 0x1C */ u16 life;
} SparkleWork;

typedef struct VecTbl8 {
    Vec v[8];
} VecTbl8;

/* two small models that fly up from a player and fall back */
typedef struct PlayerEffectWork {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ char unk_04[0x1C];
} PlayerEffectWork;

typedef struct IntTbl4 {
    s32 v[4];
} IntTbl4;

typedef struct StarPayWork {
    /* 0x00 */ Object *obj;
    /* 0x04 */ Vec *pos;
    /* 0x08 */ s32 unk_08[2];
} StarPayWork;

typedef struct FireworkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 index;
    /* 0x04 */ s32 unk_04[7];
} FireworkWork;

/* what the coin theft message says, by turn and by stolen coins */
typedef struct StealMessage {
    /* 0x00 */ u8 firstTurn;
    /* 0x01 */ u8 lastTurn;
    /* 0x02 */ u8 minCoins;
    /* 0x03 */ u8 maxCoins;
    /* 0x04 */ u8 message;
} StealMessage;

/* one player who runs away from the chain chomps */
typedef struct RunnerWork {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 route;
    /* 0x08 */ s32 section;
    /* 0x0C */ s32 place;
    /* 0x10 */ s16 *path;
    /* 0x14 */ s32 unk_14[3];
} RunnerWork;

extern s16 mb6_starFlags[]; // flag of each star place
extern s16 mb6_starEventSpaces[]; // space of the event of each star place
extern Object *mb6_star; // the star that is shown
extern Object *mb6_stars[]; // star of each place
extern s16 mb6_starShownFlags[]; // flag that hides the star of each place
extern s32 mb6_miniKoopaMapIcon; // picture of Baby Bowser or the false star on the map, -1 none
extern s32 mb6_keyGateSoundWaits[]; // pause before the second sound for each board
extern s32 mb6_keyGateStepSounds[]; // second sound of the opening gate for each board, -1 none
extern Object *mb6_keyGates[]; // the gates
extern s32 mb6_keyGateOpenSounds[]; // sound of the opening gate for each board, -1 none
extern s16 mb6_shopMapSpace; // space at the place of the item shop, for the map
extern s16 mb6_shopMapPos[][2]; // place of the item shop on the map
extern u8 *mb6_shopEnabled; // items of the shop that can be bought
extern s8 mb6_shopItems[][5]; // items of each shop, -1 none
extern s32 mb6_shopNo; // number of the shop
extern s32 mb6_isComShopNoItem; // the computer player found nothing to buy
extern DecisionTreeNonLeafNode mb6_comShopEnterTree[]; // decision of a computer player to enter the shop
extern s32 mb6_comStealType; // what a computer player lets Boo steal, 1 a star
extern DecisionTreeNonLeafNode mb6_comArrowSignTree1[]; // decision of a computer player at the first arrow sign
extern DecisionTreeNonLeafNode mb6_comArrowSignTree2[]; // decision of a computer player at the second arrow sign
extern DecisionTreeNonLeafNode mb6_comArrowSignTree3[]; // decision of a computer player at the third arrow sign
extern DecisionTreeNonLeafNode mb6_comKeyTree1[]; // decision of a computer player to use the key at the first gate
extern DecisionTreeNonLeafNode mb6_comKeyTree2[]; // decision of a computer player to use the key at the second gate
extern s16 mb6_starPosSpaces[]; // space at the place of each star
extern s16 mb6_starMapPos[][2]; // place of each star on the map
extern Object *mb6_keyGate; // the gate that was created last
extern u8 mb6_keyGateModels[][2]; // model of the gate for each board
extern s16 mb6_keyGatePosSpaces[]; // space at the place of each gate
extern s16 mb6_keyGateSpaces[][2]; // two spaces beside each gate
extern s16 mb6_keyGateMapPos[][2]; // place of each skeleton gate on the map
extern s16 mb6_forcedShopMapSpaces[]; // space at the place of the shop in which the player has to buy
extern s16 mb6_forcedShopMapPos[][2]; // its place on the map
extern s32 mb6_koopaMessages[]; // messages of Bowser on each board
extern s16 mb6_branch3Spaces[]; // spaces of the third branch
extern DecisionTreeNonLeafNode mb6_branch3ComTree[]; // decision of a computer player at the third branch
extern DecisionTreeNonLeafNode mb6_branch3KoopaTree[]; // decision of Baby Bowser at the third branch
extern s16 mb6_branch1Spaces[]; // spaces of the first branch
extern DecisionTreeNonLeafNode mb6_branch1ComTree[]; // decision of a computer player at the first branch
extern DecisionTreeNonLeafNode mb6_branch1KoopaTree[]; // decision of Baby Bowser at the first branch
extern s16 mb6_branch2Spaces[]; // spaces of the second branch
extern DecisionTreeNonLeafNode mb6_branch2ComTree[]; // decision of a computer player at the second branch
extern DecisionTreeNonLeafNode mb6_branch2KoopaTree[]; // decision of Baby Bowser at the second branch
extern s16 mb6_branch4Spaces[]; // spaces of the fourth branch
extern DecisionTreeNonLeafNode mb6_branch4ComTree[]; // decision of a computer player at the fourth branch
extern DecisionTreeNonLeafNode mb6_branch4KoopaTree[]; // decision of Baby Bowser at the fourth branch
extern s16 mb6_starSpaces[]; // space on which the star of each place stands
extern s16 mb6_earlyNoBlockSpaces[]; // spaces that never get one of the first five hidden blocks
extern s16 mb6_noBlockSpaces[]; // spaces that never get a hidden block
extern Vec2f mb6_booPos[]; // start places of Boo's picture for each player
extern s32 mb6_characterFiles[]; // picture of each character
extern Vec2f mb6_booSteps[]; // movement of Boo's picture per frame for each player
extern u8 mb6_stealTurnCoins[6][3]; // coins that Boo steals: first turn, last turn, coins
extern u8 mb6_stealPressCoins[14][3]; // coins saved by pressing A: fewest presses, most presses, coins
extern RectF mb6_mapScissor; // part of the screen that shows the map
extern s32 mb6_isFakeStar; // the star is the wrong one
extern MBHelpWin *mb6_branchHelp1; // first help text at a branch
extern MBHelpWin *mb6_branchHelp2; // second help text at a branch
extern MBHelpWin *mb6_branchHelp3; // third help text at a branch
extern MBHelpWin *mb6_branchHelp4; // fourth help text at a branch
extern MBHelpWin *mb6_branchHelp5; // fifth help text at a branch
extern Object *mb6_teresa; // the Boo that was created last
extern Object *mb6_teresas[]; // Boo of each place
extern Object *mb6_stolenCoin; // the coins that fly to Boo are copies of this one
extern Object *mb6_bankCoins[]; // coins of the bank
extern Object *mb6_bankCoin; // the coin of the bank that was created last
extern s16 mb6_bankSpaces[]; // space at the place of the bank
extern Vec mb6_bankCoinOfs[]; // places of the coins of the bank
extern Vec mb6_bankCoinRots[]; // rotations of the coins of the bank
extern s16 mb6_teresaSpaces[]; // space at the place of each Boo
extern s16 mb6_teresaMapPos[][2]; // place of each Boo on the map
extern s16 mb6_bankMapSpaces[]; // space at the place of each bank, for the map
extern s16 mb6_bankMapPos[][2]; // place of each bank on the map
extern Object *mb6_arrowSign; // the arrow sign that was created last
extern Object *mb6_arrowSigns[]; // the arrow signs
extern Vec2f mb6_itemChestPos[]; // places of the Plunder Chest, from which the player takes the item
extern Vec2f mb6_itemPlayerPos[]; // start places of the player's picture when an item is used
extern s32 mb6_isTeresaStar; // the star comes from Boo
extern Vec2f mb6_itemPos[]; // places of the item's picture for each player
extern s32 mb6_comCoinRanking[4]; // players sorted by their coins
extern s32 mb6_keyGateCloseSounds[]; // sound of the closing gate for each board, -1 none
extern u8 mb6_comTeresaRates[][4]; // chance that a computer player steals a star, by turns and coins
extern s32 mb6_comStealChoice; // entry in the list that the computer player picks
extern Process *mb6_starProcess; // process of the star that appears
extern DecisionTreeNonLeafNode mb6_comGoldMushroomTree[]; // decision of a computer player to use the Golden Mushroom
extern DecisionTreeNonLeafNode mb6_comKSuitTree[]; // decision of a computer player to use the Bowser Suit
extern DecisionTreeNonLeafNode mb6_comWarpBlockTree[]; // decision of a computer player to use the Warp Block
extern DecisionTreeNonLeafNode mb6_comMajinLampTree[]; // decision of a computer player to use the Magic Lamp
extern Vec2f mb6_itemUsePos[]; // places to which a used item moves
extern s16 mb6_koopaFaces[]; // speaker of the message on each board
extern s32 mb6_comStarRanking[4]; // players sorted by their place in the game
extern s32 mb6_comStealRank; // rank of the player from whom the computer player steals
extern u8 mb6_comShopItemNums[]; // number of items in comShopItems
extern u8 *mb6_comShopItems[]; // items that each character likes to buy
extern s8 *mb6_comShopRates[]; // chance to buy for the items in comShopItems
extern DecisionTreeNonLeafNode mb6_comBuyKeyTree[]; // decision of a computer player to buy a Skeleton Key
extern DecisionTreeNonLeafNode mb6_comShopTree[]; // item that a computer player buys otherwise
extern u8 mb6_miniKoopaGiveRates[]; // chance that Baby Bowser gives 5 coins instead of taking them, by place in the ranking
extern u8 mb6_shopTurns[][3]; // turns at which the assortment of the shop changes
extern u8 mb6_shopKinds[][4]; // shop by part of the game and place in the ranking
extern s32 mb6_shopMessages[]; // message with the list of items for each shop
extern s16 mb6_keyGate1Spaces[]; // spaces of the branch at the first gate
extern DecisionTreeNonLeafNode mb6_keyGateKoopaTree[]; // decision of Baby Bowser at the gates
extern DecisionTreeNonLeafNode mb6_keyGate1ComTree[]; // decision of a computer player at the first gate
extern s16 mb6_keyGate2Spaces[]; // spaces of the branch at the second gate
extern DecisionTreeNonLeafNode mb6_keyGate2ComTree[]; // decision of a computer player at the second gate
extern Object *mb6_paradeObjs[]; // members of the parade
extern event_table_entry mb6_spaceEvents1[]; // table of events of the spaces
extern event_table_entry mb6_spaceEvents2[]; // second table of events of the spaces
extern event_table_entry mb6_spaceEvents3[]; // third table of events of the spaces
extern s32 mb6_paradeHistoryNo; // next entry in paradePosHistory
extern Vec mb6_paradePosHistory[]; // last places of the leader, the others follow them
extern Vec mb6_paradeRotHistory[]; // last rotations of the leader
extern s16 mb6_arrowSignSpaces[]; // space at the place of each arrow sign
extern f32 mb6_arrowSignAngles[][3]; // direction of each arrow sign for its three settings
extern s32 mb6_paradeDelays2[]; // the same for the second kind of parade
extern s32 mb6_paradeDelays[]; // how far each member follows behind the leader
extern s16 *mb6_showEnterSpaces[]; // spaces on the way from each entrance into the show
extern s16 *mb6_showExitSpaces[]; // spaces on the way to each exit of the show
extern Vec mb6_paradePos[]; // place of each member of the parade
extern Vec mb6_paradeDirs[]; // direction of each member of the parade
extern Vec mb6_paradePlayerPos[]; // place of each player who runs from the parade
extern Vec mb6_paradePlayerDirs[]; // direction of each player who runs from the parade
extern Vec mb6_paradePlayerOfs[]; // places of the players in front of the parade
extern s16 mb6_starOrderMax[]; // last turn in which each entry of starOrder may be used
extern s16 mb6_starOrder[]; // order in which the star appears on its seven places
extern s16 mb6_noFakeStars[]; // places that never hold the wrong star, ends with -1

extern u8 mb6_otherPlayers[MAX_PLAYERS][3]; // numbers of the three other players, for the choice of one of them
extern StealMessage mb6_stealMessages[24]; // message for the number of stolen coins
extern s16 mb6_stealMessageNos[]; // message of each group in stealMessages

extern Object *mb6_paradeLeader; // the leader of the parade, NULL none
extern MBVibrateWork *mb6_paradeVibrations[MAX_PLAYERS]; // rumble of each player during the parade
extern s32 mb6_paradeHitCounts[MAX_PLAYERS]; // how often each player was hit by the parade
extern s16 *mb6_paradePaths[][3]; // ways of the parade
extern s16 mb6_paradeLastPath[]; // way after which the players have reached the end
extern s16 mb6_arrowSignLookSpaces[]; // space at which the player looks at each arrow sign
extern s16 mb6_paradeRouteSpaces[]; // spaces of the arrows for the choice of the route at the first sign
extern u8 mb6_forcedItems[5]; // items that Bowser sells
extern s16 mb6_forcedPrices[5]; // prices of these items
extern s16 mb6_forcedRates[5]; // chance of each of these items
extern s32 mb6_forcedNames[5]; // names of these items
extern u8 mb6_forcedItems2[4]; // items for a player whose turn_status is set
extern s16 mb6_forcedRates2[4]; // chance of each of these items
extern s32 mb6_forcedNames2[4]; // names of these items
extern s16 mb6_bankEventSpaces[]; // space of each bank
extern s16 mb6_pipeSpaces[]; // space of each warp pipe
extern s16 mb6_pipeTargetSpaces[]; // space to which each warp pipe leads
extern s32 mb6_pipeKinds[]; // kind of each warp pipe
extern u8 mb6_pipeModels[]; // model of each kind of warp pipe
extern s32 mb6_paradeLeaderMotions[]; // motions of the leader of the parade
extern u8 mb6_paradeModels1[]; // members of the parade, in random order
extern u8 mb6_paradeModels2[]; // members of the second kind of parade
extern u8 mb6_paradeModels3[]; // members of the third kind of parade

void mb6ev_StarPayMain(void);
void mb6ev_FireworkMain(void);
void mb6_StarCreate(s16 no);
void mb6ev_KeyGateSoundProc(void);
void mb6ev_ItemMove(void);
s32 mb6_ComShopItemCalc(void);
s32 mb6_ComShopEnterCalc(void);
void mb6_ComTeresaRankSet(void);
void mb6ev_SparkleMain(omObjData *omObj);
void mb6ev_ItemUseShow(void);
void mb6_MiniKoopaCreate(void);
void mb6_BranchHelpStart(void);
void mb6_BranchHelpEnd(void);
void mb6_StarOrderInit(void);
void mb6_StarMasuNext(void);
void mb6ev_StarMasuInit(void);
void mb6_StarCreateAll(void);
void mb6_TeresaGuideCreateAll(void);
void mb6_BankCoinCreateAll(void);
void mb6_KeyGateCreateAll(void);
void mb6_ShopMapIconCreate(void);
void mb6_BankMapIconCreate(void);
void mb6_ForcedShopMapIconCreate(void);
void mb6_ArrowSignCreateAll(void);
void mb6ev_TeresaEvent(void);
void mb6ev_ItemMajinLamp(void);
void mb6ev_ItemMajinLampStar(void);
void mb6ev_ItemWarpBlock(void);
void mb6ev_ItemEatShow(void);
void mb6ev_ItemBellShow(void);
void mb6ev_ItemPlunderChest(void);
void mb6ev_KSuitStart(void);
void mb6ev_KSuitEnd(void);
void mb6ev_ItemBombCreate(void);
void mb6ev_ItemBombMain(void);
void mb6ev_KoopaVanish(void);
void mb6ev_KSuitCoinSteal(void);
void mb6ev_ItemMasuEvent(void);
s32 mb6_ComItemUseCheck(void);
void mb6ev_MesWinCloseProc(void);
void mb6ev_KeyGateClose(s32);
void mb6ev_ArrowSignEvent(s32);
void mb6ev_ShowEnterWalk(s32);
void mb6ev_ShowExitWalk(s32);
void mb6ev_StarShow(void);
void mb6ev_WarpPipeEvent(s32, s32);
void mb6ev_StarGetMain(void);
void mb6_TeresaGuideCreate(s16 no);
void mb6ev_PlayerCoinLossMain(void);
void mb6_StarOrderShuffle(void);
void mb6_ArrowSignCreate(s16 index);
void mb6_ComTeresaPlanSet(void);
s32 mb6_PercentRandom(void);

// Space of the star now.
s16 mb6_StarMasuGet(void) {
    return mb6_starSpaces[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// GOTO-REVIEW: picks another star space when this one is blocked. About 7,300 combinations of loops, flags and orders were tried:
// an outer loop gives "system" another register in the whole function, and the closest one differs in 41 lines.
void mb6_StarOrderShuffle(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 a;
    s32 b;
    s32 i;
    s32 temp;

    for (i = 0; i < 60; i++) {
        a = rand8() % 7;
        b = rand8() % 7;
        if (a != b && a >= mb6_starOrderMax[b] && b >= mb6_starOrderMax[a]) {
            temp = mb6_starOrder[a];
            mb6_starOrder[a] = mb6_starOrder[b];
            mb6_starOrder[b] = temp;
            temp = mb6_starOrderMax[a];
            mb6_starOrderMax[a] = mb6_starOrderMax[b];
            mb6_starOrderMax[b] = temp;
        }
    }
    for (i = 0; i < 7; i++) {
        system->star_spawn_indices[i] = mb6_starOrder[i];
    }
    if (system->current_star_space == -1) {
        temp = 0;
retry:
        system->current_star_space = system->star_spawn_indices[6 - temp];
        for (i = 0; mb6_noFakeStars[i] != -1; i++) {
            if (system->current_star_space == mb6_noFakeStars[i]) {
                temp++;
                goto retry;
            }
        }
    }
}

// Sets a random order of the star spaces, for a star that can be false.
void mb6_StarOrderInit(void) {
    GW_SYSTEM *system = &GwSystem;
    u8 order[16];
    s32 i;

    MBArrayShuffle(order, 6);
    system->current_star_spawn = 0;
    for (i = 0; i < 7; i++) {
        system->star_spawn_indices[i] = order[i];
    }
    system->current_star_space = system->star_spawn_indices[6];
}

// Goes on to the next star space. Baby Bowser moves to the old one. After all seven spaces the order is made anew.
void mb6_StarMasuNext(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 index;

    system->current_star_space = system->star_spawn_indices[system->current_star_spawn];
    if (++system->current_star_spawn >= 7) {
        index = system->star_spawn_indices[6];
        system->current_star_spawn = 0;
        _SetFlag(FLAG_STAR_ROUND_DONE);
        mb6_StarOrderShuffle();
        if (index == system->star_spawn_indices[0]) {
            index = system->star_spawn_indices[0];
            system->star_spawn_indices[0] = system->star_spawn_indices[6];
            system->star_spawn_indices[6] = index;
        }
    }
}

// Sets the types and pictures of the space of the star and of the space of Baby Bowser or the false star.
void mb6ev_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(mb6_starFlags[i]);
    }
    MBMasuTypeSet(mb6_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], SPACE_STAR);
    _ClearFlag(mb6_starFlags[system->star_spawn_indices[system->current_star_spawn]]);
    if (system->current_star_space != -1) {
        MBMasuTypeSet(mb6_starEventSpaces[system->current_star_space], SPACE_GAME_GUY);
        MBKSuitMasuSet(mb6_starEventSpaces[system->current_star_space]);
    }
}

// What a space is for the star: 1 the star is there, 2 Baby Bowser or the false star, 3 the star has been there, 0 none of it.
s16 mb6_StarMasuTypeGet(s16 space) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 7; i++) {
        if (space == mb6_starEventSpaces[i]) {
            if (i == system->star_spawn_indices[system->current_star_spawn]) {
                system->star_flag = mb6_starFlags[i];
                return 1;
            }
            if (i == system->current_star_space) {
                return 2;
            }
            if (_CheckFlag(FLAG_STAR_ROUND_DONE)) {
                count = 7;
            } else {
                count = system->current_star_spawn;
            }
            for (j = 0; j < count; j++) {
                if (i == system->star_spawn_indices[j]) {
                    return 3;
                }
            }
            return 0;
        }
    }
    return 0;
}

// The star appears on its space.
void mb6ev_StarAppear(void) {
    SpaceData *space;
    Object *obj;
    MBTrail *follow;
    f32 scale;
    f32 angle;
    s32 i;

    space = HuPrcCurrentGet()->user_data;
    HuAudFXPlay(846);
    obj = MBModelCreate(25, NULL);
    obj->flags |= 4;
    MBModelCameraFace(obj);
    HuVecCopy3F(&obj->coords, &space->coords);
    obj->velocity.x = 50.0f;
    follow = MBTrailCreate(obj, 0);
    follow->scale = 0.1f;
    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    HuAudFXPlay(812);
    angle = 0.0f;
    while (1) {
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.04f;
        if (scale < 0.0f) {
            break;
        }
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        obj->velocity.x -= 1.2f;
        HuPrcVSleep();
    }
    MBTrailStop(follow);
    MBModelKill(obj);
    mb6_starProcess = NULL;
    omDelPrcObj(NULL);
}

// The guide jumps. Waits until it has landed.
void mb6ev_StarGuideJumpWait(MBGuide *guide) {
    Object *obj = guide->obj;

    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;
    HuPrcSleep(3);
    while (obj->velocity.z != 0.0f) {
        HuPrcVSleep();
    }
    MBMotionSet(guide->obj, 0, 2);
    sMBPauseGuideHeadSet(guide);
}

// The guide shows the place of the star and of Baby Bowser, or both stars if one is false. Runs at the start and after a star was handed out.
void mb6ev_StarShow(void) {
    GW_SYSTEM *system = &GwSystem;
    MBGuide *guide;
    SpaceData *space;
    s32 message;
    u8 swapped;

    swapped = 0;
    mbTurnVoiceOffF = 0;
    guide = MBGuideCreate(mbGuideMotionTblTbl[system->current_board_index], 0);
    guide->obj->rot.x = sindf(mbGuideRotXTbl[system->current_board_index]);
    guide->obj->rot.z = cosdf(mbGuideRotXTbl[system->current_board_index]);
    sMBPauseGuideHeadSet(guide);
    PlayMusic(17);
    MBPlayerMapModelSet();
    InitFadeIn(2, 16);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    mb6ev_StarGuideJumpWait(guide);
    if (system->current_star_spawn == 0 && !_CheckFlag(FLAG_STAR_ROUND_DONE)) {
        message = (mbBoardData.starModeF != 0) ? 0x6B4 : 0x6B2;
    } else {
        message = (mbBoardData.starModeF != 0) ? 0x6B4 : 0x6B3;
    }
    HuWinMesSet(guide->winId, message, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    HuAudFXPlay(867);
    MBPlayerChoiceExec(guide->winId);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    sMBPauseGuideHeadSet(guide);
    HuWinStyledClose(guide->winId, 1);
    Hu3DMotionClear(guide->obj->omObj1->model[0]);
    if (mbBoardData.starModeF != 0 && (swapped = rand8() & 1, swapped == 0)) {
        space = GetSpaceData(mb6_starSpaces[system->current_star_space]);
    } else {
        space = GetSpaceData(mb6_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
    }
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(3.5f);
    HuPrcSleep(5);
    while (MBCameraStopCheck()) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    MBMotionSet(guide->obj, 0, 2);
    sMBPauseGuideHeadSet(guide);
    if (mbBoardData.starModeF == 0) {
        mb6_starProcess = omAddPrcObj(mb6ev_StarAppear, 0x4800, 0, 0);
        mb6_starProcess->user_data = space;
        HuPrcSleep(30);
    } else {
        mb6_starProcess = NULL;
    }
    HuWinData[guide->winId].stat = 1;
    HuPrcVSleep();
    HuWinStyledOpen(guide->winId, 1);
    MBPlayerChoiceExec(guide->winId);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    sMBPauseGuideHeadSet(guide);
    HuWinStyledClose(guide->winId, 1);
    Hu3DMotionClear(guide->obj->omObj1->model[0]);
    if (system->current_star_space != -1) {
        while (mb6_starProcess != NULL) {
            HuPrcVSleep();
        }
        if (mbBoardData.starModeF != 0) {
            if (swapped == 0) {
                space = GetSpaceData(mb6_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
            } else {
                space = GetSpaceData(mb6_starSpaces[system->current_star_space]);
            }
        } else {
            space = GetSpaceData(mb6_starSpaces[system->current_star_space]);
        }
        MBCameraPos3DSet(&space->coords);
        MBCameraSpeedSet(3.5f);
        HuPrcSleep(5);
        while (MBCameraStopCheck()) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        MBMotionSet(guide->obj, 0, 2);
        Hu3DMotionSpeedSet(guide->obj->omObj1->model[0], 2.0f);
        sMBPauseGuideHeadSet(guide);
        HuWinData[guide->winId].stat = 1;
        HuPrcVSleep();
        HuWinStyledOpen(guide->winId, 1);
        MBPlayerChoiceExec(guide->winId);
        HuWinStyledClose(guide->winId, 1);
    }
    HuAudSeqFadeOut(90);
    HuPrcSleep(30);
    InitFadeOut(2, 16);
    HuPrcSleep(17);
    mbTurnVoiceOffF = 1;
    MBPlayerMapModelReset();
    MBGuideKill(guide);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// The player gets the star.
void mb6ev_StarGetMain(void) {
    Vec pos;
    Object *host;
    GW_PLAYER *player;
    Object *obj;
    MBTrail *follow;
    f32 scale;
    f32 angle;
    s32 i;

    host = HuPrcCurrentGet()->user_data;
    player = BoardPlayerGet(CUR_PLAYER);
    if (mb6_isTeresaStar == 0) {
        HuAudFXPlay(853);
    } else {
        HuAudFXPlay(846);
    }
    if (mb6_isFakeStar == 0) {
        obj = MBModelCreate(25, NULL);
    } else {
        obj = MBModelCreate(13, NULL);
    }
    obj->flags |= 4;
    MBModelCameraFace(obj);
    HuVecCopyXYZ(&obj->coords, host->coords.x, host->coords.y + 10.0f, host->coords.z);
    HuVecCopyXYZ(&pos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
    obj->velocity.x = 15.0f;
    follow = MBTrailCreate(obj, 0);
    follow->scale = 0.1f;
    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    HuAudFXPlay(812);
    angle = 0.0f;
    HuVecCopyXYZ(&pos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    MBPlayerPosMoveCreate(&obj->coords, &pos, &obj->coords, 40);
    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    MBModelKill(obj);
    MBTrailStop(follow);
    MBVecForwardSet(&player->player_obj->rot);
    if (mb6_isFakeStar == 0) {
        MBPlayerVibrate(CUR_PLAYER, 5);
        if (mb6_isTeresaStar != 0) {
            HuAudSubSeqPlay(92);
        } else {
            PlayMusic(92);
        }
        gPlayers[GwSystem.current_player_index].stars++;
        if (gPlayers[GwSystem.current_player_index].stars > STARS_MAX) {
            gPlayers[GwSystem.current_player_index].stars = STARS_MAX;
        }
        MBPlayerMotionSet(CUR_PLAYER, 6, 0);
        CharFXPlay(245, gPlayers[GwSystem.current_player_index].character);
    } else {
        MBPlayerVibrate(CUR_PLAYER, 5);
        HuAudSubSeqPlay(93);
        MBPlayerMotionSet(CUR_PLAYER, 3, 0);
        CharFXPlay(273, gPlayers[GwSystem.current_player_index].character);
        HuPrcSleep(30);
    }
    HuPrcSleep(60);
    omDelPrcObj(NULL);
}

// Starts the scene in which the player gets the star.
void mb6ev_StarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb6_isFakeStar = 0;
    process = omAddPrcObj(mb6ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// The same scene with the false star.
void mb6ev_FakeStarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb6_isFakeStar = 1;
    process = omAddPrcObj(mb6ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// The player gives a star to the bank.
void mb6ev_StarPayMain(void) {
    Vec pos;
    StarPayWork *work;
    Object *owner;
    Vec *target;
    GW_PLAYER *player;
    Object *obj;
    MBTrail *follow;
    f32 scale;
    f32 angle;
    s32 i;

    work = HuPrcCurrentGet()->user_data;
    player = BoardPlayerGet(CUR_PLAYER);
    owner = work->obj;
    target = work->pos;
    HuAudFXPlay(846);
    obj = MBModelCreate(25, NULL);
    obj->flags |= 4;
    MBModelCameraFace(obj);
    HuVecCopyXYZ(&obj->coords, owner->coords.x, owner->coords.y + 10.0f, owner->coords.z);
    HuVecCopyXYZ(&pos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
    obj->velocity.x = 15.0f;
    follow = MBTrailCreate(obj, 0);
    follow->scale = 0.1f;
    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    HuAudFXPlay(812);
    angle = 0.0f;
    MBPlayerPosMoveCreate(&obj->coords, target, &obj->coords, 40);
    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    MBModelKill(obj);
    MBTrailStop(follow);
    MBVecForwardSet(&player->player_obj->rot);
    gPlayers[GwSystem.current_player_index].stars--;
    HuAudSubSeqPlay(93);
    MBPlayerMotionSet(CUR_PLAYER, 3, 0);
    CharFXPlay(273, gPlayers[GwSystem.current_player_index].character);
    HuPrcSleep(60);
    omDelPrcObj(NULL);
}

// Starts the scene in which the player gives a star.
void mb6ev_StarPayStart(Object *owner, Vec *target) {
    Vec pos;
    Process *process;
    StarPayWork *work;

    mbItemBtnF = 0;
    HuVecCopy3F(&pos, target);
    process = omAddPrcObj(mb6ev_StarPayMain, 0x4800, 0, 0x40);
    work = process->user_data = HuMemMemoryAlloc(process->heap, sizeof(StarPayWork));
    work->obj = owner;
    work->pos = &pos;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// Shows the map and comes back.
void mb6_MapView(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// The same for Boo Bell, for which the board is paused: the caller pauses it again.
void mb6_MapViewNoReturn(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Random number from 0 to 99.
s32 mb6_PercentRandom(void) {
    return rand8() / 256.0f * 100.0f;
}

// Shows the help of the buttons at a branch.
void mb6_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb6_branchHelp1 = MBHelpWinCreate(0, 0x92, 1);
    mb6_branchHelp2 = MBHelpWinCreate(1, 0xA0, 1);
    mb6_branchHelp3 = MBHelpWinCreate(0xD, 0xAE, 1);
    mb6_branchHelp4 = MBHelpWinCreate(3, 0xBC, 1);
    mb6_branchHelp5 = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    mbBranchHelpF = 1;
}

// Removes the help of the buttons at a branch.
void mb6_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    mbBranchHelpF = 0;
    MBHelpWinKill(mb6_branchHelp1);
    MBHelpWinKill(mb6_branchHelp2);
    MBHelpWinKill(mb6_branchHelp3);
    MBHelpWinKill(mb6_branchHelp4);
    MBHelpWinKill(mb6_branchHelp5);
}

// Lets the player choose an item in the shop. For a computer player the buttons are pressed by the game; the other choices below work the same way.
s32 mb6_ComShopItemChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb6_ComShopItemCalc();
                keys[gPlayers[GwSystem.current_player_index].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = A_BUTTON;
            }
            if (j == 0) {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }

    for (i = 0; i < 2; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Asks if the player wants to enter the shop.
s32 mb6_ComShopEnterChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb6_ComShopEnterCalc();
                keys[gPlayers[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = A_BUTTON;
            }
            if (j == 0) {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }

    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Asks a question for which a computer player always takes the first answer.
s32 mb6_ComYesChoice(void) {
    s32 isCpu = FALSE;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                isCpu = TRUE;
                keys[gPlayers[i].port] = A_BUTTON;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }
    if (isCpu) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], MBWinComWaitGet());
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }
    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Computer: decides what Boo steals, 1 a star, 0 coins, 2 nothing.
// GOTO-REVIEW: a failed roll skips the test of the item and goes straight to the coin check. Without goto the test runs again (5 lines
// differ); returns after setting the item differ by one jump, and a second copy of the coin loop is not merged. The one form
// without goto that matches is a do { } while (0) with a break in place of the jump, which hides the goto but reads worse.
void mb6_ComTeresaTypeSet(void) {
    s32 i;
    s32 j;
    s32 turnRange;
    s32 coinRange;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && gPlayers[i].stars != 0) {
            break;
        }
    }
    if (i != MAX_PLAYERS && gPlayers[GwSystem.current_player_index].coins >= 50) {
        if (GwSystem.total_turns == GwSystem.current_turn) {
            mb6_comStealType = 1;
            return;
        }
        if (GwSystem.current_turn < 10) {
            turnRange = 0;
        } else if (GwSystem.current_turn < 30) {
            turnRange = 1;
        } else {
            turnRange = 2;
        }
        if (gPlayers[GwSystem.current_player_index].coins < 61) {
            coinRange = 0;
        } else if (gPlayers[GwSystem.current_player_index].coins < 71) {
            coinRange = 1;
        } else if (gPlayers[GwSystem.current_player_index].coins < 101) {
            coinRange = 2;
        } else {
            coinRange = 3;
        }
        if (mb6_PercentRandom() >= mb6_comTeresaRates[turnRange][coinRange]) {
            goto coins;
        }
        mb6_comStealType = 1;
    }
    if (mb6_comStealType != 1) {
coins:
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (j != GwSystem.current_player_index && gPlayers[j].coins != 0) {
                break;
            }
        }
        if (j != MAX_PLAYERS) {
            mb6_comStealType = 0;
        } else {
            mb6_comStealType = 2;
        }
    }
}

// Computer: the best place in the game among the richest of the other players (up to 5 coins behind the first one).
s32 mb6_ComRichestCheck(void) {
    IntTbl4 near = { { 0, 0, 0, 0 } };
    s32 coins;
    s32 i;
    s32 rank;

    if (GwSystem.current_player_index != mb6_comCoinRanking[0]) {
        coins = gPlayers[mb6_comCoinRanking[0]].coins;
        i = 1;
        near.v[0] = 1;
    } else {
        coins = gPlayers[mb6_comCoinRanking[1]].coins;
        i = 2;
        near.v[1] = 1;
    }
    for (; i < MAX_PLAYERS; i++) {
        if (GwSystem.current_player_index != mb6_comCoinRanking[i] && gPlayers[mb6_comCoinRanking[i]].coins + 5 >= coins) {
            near.v[i] = 1;
        }
    }
    rank = 4;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (near.v[i] != 0 && MBPlayerRankGet(mb6_comCoinRanking[i]) < rank) {
            rank = MBPlayerRankGet(mb6_comCoinRanking[i]);
        }
    }
    return rank;
}

// Computer: chooses the place in the ranking of the player who is robbed. counts and total are always 0, so the code that reads them does nothing.
void mb6_ComTeresaPlanSet(void) {
    s32 counts[MAX_PLAYERS];
    s32 chance;
    s32 total;
    s32 i;

    chance = mb6_PercentRandom();
    switch (mb6_comStealType) {
        case 1:
            if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 95 || gPlayers[mb6_comStarRanking[2]].stars >= 2) {
                            mb6_comStealRank = 1;
                        } else if (gPlayers[mb6_comStarRanking[2]].stars != 0) {
                            mb6_comStealRank = 2;
                        } else {
                            mb6_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 95 && gPlayers[mb6_comStarRanking[2]].stars != 0) {
                            mb6_comStealRank = 2;
                        } else {
                            mb6_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 95 && gPlayers[mb6_comStarRanking[1]].stars != 0) {
                            mb6_comStealRank = 1;
                        } else {
                            mb6_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb6_comStarRanking[1]].stars != 0) {
                            mb6_comStealRank = 1;
                        } else {
                            mb6_comStealRank = 0;
                        }
                        break;
                }
            } else {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 80 || gPlayers[mb6_comStarRanking[2]].stars >= 2) {
                            mb6_comStealRank = 1;
                        } else if (gPlayers[mb6_comStarRanking[2]].stars != 0) {
                            mb6_comStealRank = 2;
                        } else {
                            mb6_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 90 && gPlayers[mb6_comStarRanking[2]].stars != 0) {
                            mb6_comStealRank = 2;
                        } else {
                            mb6_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 90 && gPlayers[mb6_comStarRanking[1]].stars != 0) {
                            mb6_comStealRank = 1;
                        } else {
                            mb6_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb6_comStarRanking[1]].stars != 0) {
                            mb6_comStealRank = 1;
                        } else {
                            mb6_comStealRank = 0;
                        }
                        break;
                }
            }
            break;
        case 0:
            for (i = 0, total = 0; i < MAX_PLAYERS; i++) {
                counts[i] = 0;
            }
            if (total == 0 || GwSystem.total_turns == GwSystem.current_turn ||
                (GwSystem.total_turns < GwSystem.current_turn + 5 && mb6_PercentRandom() < 80) ||
                mb6_PercentRandom() < 40) {
                if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb6_comStarRanking[1]].coins == 0) {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        } else if (gPlayers[mb6_comStarRanking[0]].stars == gPlayers[mb6_comStarRanking[1]].stars) {
                            mb6_comStealRank = 1;
                        } else if (chance < 85) {
                            mb6_comStealRank = 1;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    } else if (gPlayers[mb6_comStarRanking[0]].coins == 0) {
                        mb6_comStealRank = mb6_ComRichestCheck();
                    } else if (gPlayers[mb6_comStarRanking[0]].stars - 1 <= gPlayers[mb6_comStarRanking[1]].stars) {
                        if (chance < 80) {
                            mb6_comStealRank = 0;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    } else if (gPlayers[mb6_comStarRanking[0]].stars - 2 == gPlayers[mb6_comStarRanking[1]].stars) {
                        if (chance < 85) {
                            mb6_comStealRank = 0;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    } else {
                        if (chance < 95) {
                            mb6_comStealRank = 0;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    }
                } else {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb6_comStarRanking[1]].coins == 0) {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        } else if (gPlayers[mb6_comStarRanking[0]].stars == gPlayers[mb6_comStarRanking[1]].stars) {
                            mb6_comStealRank = 1;
                        } else if (chance < 35) {
                            mb6_comStealRank = 1;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    } else if (gPlayers[mb6_comStarRanking[0]].coins == 0) {
                        mb6_comStealRank = mb6_ComRichestCheck();
                    } else if (gPlayers[mb6_comStarRanking[0]].stars - 1 <= gPlayers[mb6_comStarRanking[1]].stars) {
                        if (chance < 60) {
                            mb6_comStealRank = 0;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    } else if (gPlayers[mb6_comStarRanking[0]].stars - 2 == gPlayers[mb6_comStarRanking[1]].stars) {
                        if (chance < 75) {
                            mb6_comStealRank = 0;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    } else {
                        if (chance < 80) {
                            mb6_comStealRank = 0;
                        } else {
                            mb6_comStealRank = mb6_ComRichestCheck();
                        }
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (counts[mb6_comStarRanking[i]] != 0) {
                        if (--total == 0) {
                            mb6_comStealRank = i;
                            break;
                        }
                    }
                }
            }
            break;
    }
}

// Computer: sorts the players by stars and by coins and picks the one who is robbed.
void mb6_ComTeresaRankSet(void) {
    s32 starRanks[4];
    s32 coinRanks[4];
    s32 i;
    s32 j;
    s32 rank;
    s32 ownRank;

    for (i = 0; i < MAX_PLAYERS; i++) {
        starRanks[i] = 0;
        coinRanks[i] = 0;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        starRanks[MBPlayerRankGet(i)]++;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        coinRanks[rank]++;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        mb6_comStarRanking[i] = -1;
        mb6_comCoinRanking[i] = -1;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        j = MBPlayerRankGet(i);
        while (1) {
            if (mb6_comStarRanking[j] == -1) {
                break;
            }
            j++;
        }
        mb6_comStarRanking[j] = i;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        while (1) {
            if (mb6_comCoinRanking[rank] == -1) {
                break;
            }
            rank++;
        }
        mb6_comCoinRanking[rank] = i;
    }
    mb6_comStealRank = -1;
    mb6_comStealChoice = -1;
    mb6_comStealType = -1;
    mb6_ComTeresaTypeSet();
    if (mb6_comStealRank == -1) {
        mb6_ComTeresaPlanSet();
    }
    while (starRanks[mb6_comStealRank] == 0) {
        mb6_comStealRank--;
    }
    ownRank = MBPlayerRankGet(GwSystem.current_player_index);
    if (ownRank == mb6_comStealRank) {
        starRanks[ownRank]--;
    }
    rank = rand8() % starRanks[mb6_comStealRank];
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && mb6_comStealRank == MBPlayerRankGet(i)) {
            if (rank == 0) {
                mb6_comStealChoice = i;
                break;
            }
            rank--;
        }
    }
    if (mb6_comStealType == 0 && gPlayers[mb6_comStealChoice].coins == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != GwSystem.current_player_index && gPlayers[i].coins != 0) {
                mb6_comStealChoice = i;
                break;
            }
        }
    }
}

// Asks if Boo steals coins or a star.
s32 mb6_ComTeresaChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                mb6_ComTeresaRankSet();
                steps = mb6_comStealType + 1;
                keys[gPlayers[GwSystem.current_player_index].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = A_BUTTON;
            }
            if (j == 0) {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }

    for (i = 0; i < 2; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Asks which player is robbed.
s32 mb6_ComPlayerChoice(s32 choice, u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb6_comStealChoice;
                steps += (mb6_comStealChoice < i);
                keys[gPlayers[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }
    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        while (steps != 0) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = A_BUTTON;
            }
            HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0x10);
        }
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }
    for (i = 0; i < 3; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }
    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Starts the board with the opening scene.
void mb6_BoardInit(void) {
    GwSystem.current_board_index = 5;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_BOARD_START, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Clears the work of the board for a new game.
void mb6_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    _SetFlag(FLAG_STAR_MOVES);
    mb6_StarOrderShuffle();
    mbBoardData.unk_3C = 0;
    mbBoardData.bank_coins = 0;
    mbBoardData.miniKoopaCoins = 0;
    mbBoardData.koopaTalkF = 0;
    mbBoardData.starModeF = 0;
    mbBoardData.data[0] = 5;
    mbBoardData.data[1] = 0;
    mbBoardData.data[2] = 0;
    mbBoardData.data[3] = 0;
    mbBoardData.data[4] = 3;
    omOvlReturnEx(1);
}

// Loads the board and its events.
void mb6_ObjectSetup(void) {
    SpaceData *space;
    Vec dir;
    s32 i;

    omInitObjMan(160, 60);
    HmfLightColorSet(1, 100, 100, 100);
    HmfLightColorSet(2, 200, 200, 200);
    MBObjectSetup(37, 0x45, 42, 0);
    MBMasuBlockTblSet(mb6_earlyNoBlockSpaces);
    MBMasuBlockTblExtSet(mb6_noBlockSpaces);

    space = GetSpaceData(131);
    MBVecDirGet(&space->coords, &GetSpaceData(101)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    space = GetSpaceData(140);
    MBVecDirGet(&space->coords, &GetSpaceData(100)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);

    MBItemHookSet(MB_ITEM_HOOK_TERESA, mb6ev_TeresaEvent);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP, mb6ev_ItemMajinLamp);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP_STAR, mb6ev_ItemMajinLampStar);
    MBItemHookSet(MB_ITEM_HOOK_WARP_BLOCK, mb6ev_ItemWarpBlock);
    MBItemHookSet(MB_ITEM_HOOK_ROB_BOX, mb6ev_ItemPlunderChest);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_START, mb6ev_KSuitStart);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_END, mb6ev_KSuitEnd);
    MBItemHookSet(MB_ITEM_HOOK_EAT, mb6ev_ItemEatShow);
    MBItemHookSet(MB_ITEM_HOOK_BELL, mb6ev_ItemBellShow);
    MBItemHookSet(MB_ITEM_HOOK_BOMB_GET, mb6ev_ItemBombCreate);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_START, mb6ev_ItemBombMain);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_END, mb6ev_KoopaVanish);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_WALK, mb6ev_KSuitCoinSteal);
    MBItemHookSet(MB_ITEM_HOOK_RANDOM_ITEM, mb6ev_ItemMasuEvent);
    MBItemSelNoSet(mb6_ComItemUseCheck);

    for (i = 0; i < 7; i++) {
        MBMasuStarSet(i, mb6_starSpaces[i]);
    }

    if (_CheckFlag(FLAG_STAR_TAKEN)) {
        _ClearFlag(FLAG_STAR_TAKEN);
        if (mbBoardData.starModeF != 0) {
            mb6_StarOrderInit();
        } else {
            mb6_StarMasuNext();
        }
    }
    mb6ev_StarMasuInit();
    mb6_MiniKoopaCreate();
    mb6_StarCreateAll();
    mb6_TeresaGuideCreateAll();
    mb6_BankCoinCreateAll();
    mb6_KeyGateCreateAll();
    mb6_ShopMapIconCreate();
    mb6_BankMapIconCreate();
    mb6_ForcedShopMapIconCreate();
    mb6_ArrowSignCreateAll();
}

// Starts the board.
void mb6_BoardCreate(void) {
    s32 mode = mbBoardData.data[0];

    if (mode != 1 || GwSystem.save_mode[0] != 2 || GwSystem.current_player_index != 0 || (MBGameModeGet() != 0 && MBGameModeGet() != mode)) {
        PlayMusic(13);
    }
    MBBoardMusicNoSet(13);
    Hu3DCamInit(2);
    mb6_ObjectSetup();
    MBBackAnimCreate(4);
    MBMasuEventTblAdd(mb6_spaceEvents1);
    MBMasuEventTblAdd(mb6_spaceEvents3);
    MBMasuEventTblAdd(mb6_spaceEvents2);
    MBStart(0);
}

// Loads the board only to look at the map.
void mb6_BoardReload(void) {
    Hu3DCamInit(1);
    mb6_ObjectSetup();
    MBStart(1);
}

// Puts a star on the board and its picture on the map.
void mb6_StarCreate(s16 no) {
    Object *obj;

    if (mb6_stars[no] == NULL) {
        if (mb6_star == NULL) {
            obj = MBModelCreate(0x17, NULL);
            MBModelTempAllocFree(obj);
            mb6_star = obj;
        } else {
            obj = MBModelLinkCreate(mb6_star);
        }
        mb6_stars[no] = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb6_starPosSpaces[no])->coords);
        MBMapFullIconObjAdd(6, obj, mb6_starMapPos[no][0], mb6_starMapPos[no][1]);
    }
}

// Puts the star on the board: every place whose flag is not set gets one.
void mb6_StarCreateAll(void) {
    s32 i;

    mb6_star = NULL;
    for (i = 0; i < 7; i++) {
        mb6_stars[i] = NULL;
        if (_CheckFlag(mb6_starShownFlags[i]) == 0) {
            mb6_StarCreate(i);
        }
    }
}

// Puts Baby Bowser on the board, or the false star if there is one.
void mb6_MiniKoopaCreate(void) {
    GW_SYSTEM *system = &GwSystem;
    Object *obj;

    if (system->current_star_space != -1) {
        if (mbBoardData.starModeF != 0) {
            obj = MBModelCreate(23, NULL);
        } else {
            obj = MBModelCreate(29, NULL);
        }
        MBModelTempAllocFree(obj);
        mbStarGuideObj = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb6_starPosSpaces[system->current_star_space])->coords);
        mb6_miniKoopaMapIcon = MBMapFullIconObjAdd(11, obj, mb6_starMapPos[system->current_star_space][0], mb6_starMapPos[system->current_star_space][1]);
    } else {
        mbStarGuideObj = NULL;
    }
}

// Removes Baby Bowser or the false star.
void mb6_MiniKoopaKill(void) {
    if (mbStarGuideObj != NULL) {
        MBModelKill(mbStarGuideObj);
    }
    if (mb6_miniKoopaMapIcon != -1) {
        MBMapFullIconKill(mb6_miniKoopaMapIcon);
    }
}

// Puts a Boo on the board.
void mb6_TeresaGuideCreate(s16 no) {
    Object *obj;

    if (mb6_teresas[no] != NULL) {
        return;
    }
    if (mb6_teresa == NULL) {
        obj = MBModelCreate(8, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        mb6_teresa = obj;
    } else {
        obj = MBModelLinkCreate(mb6_teresa);
    }
    MBModelDispOff(obj);
    mb6_teresas[no] = obj;
    obj->flags |= 2;
    obj->velocity.x = 10.0f;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb6_teresaSpaces[no])->coords);
    MBMapFullIconObjAdd(8, obj, mb6_teresaMapPos[no][0], mb6_teresaMapPos[no][1]);
}

// Puts all Boos on the board.
void mb6_TeresaGuideCreateAll(void) {
    s32 i;

    mb6_teresa = NULL;
    for (i = 0; i < 2; i++) {
        mb6_teresas[i] = NULL;
        mb6_TeresaGuideCreate(i);
    }
}

// Shows as many coins at the bank as it holds.
void mb6_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 3; bank++) {
        count = 5 - (mbBoardData.bank_coins - 1) / 10;
        if (count < 1) {
            count = 1;
        }
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb6_bankCoins[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb6_bankCoins[(bank * 5) + i]);
        }
    }
}

// Puts a coin at the bank.
void mb6_BankCoinCreate(s16 no) {
    Object *obj;

    if (mb6_bankCoins[no] != NULL) {
        return;
    }
    if (mb6_bankCoin == NULL) {
        obj = MBModelCreate(0x6C, NULL);
        MBModelTempAllocFree(obj);
        mb6_bankCoin = obj;
    } else {
        obj = MBModelLinkCreate(mb6_bankCoin);
    }
    mb6_bankCoins[no] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb6_bankSpaces[no / 5])->coords);
    HuVecAdd(&obj->coords, &mb6_bankCoinOfs[no % 5], &obj->coords);
    obj->omObj1->rot.x = mb6_bankCoinRots[no % 5].x;
    obj->omObj1->rot.z = mb6_bankCoinRots[no % 5].z;
    MBModelDispOff(obj);
}

// Puts all coins at the banks.
void mb6_BankCoinCreateAll(void) {
    s32 i;

    mb6_bankCoin = NULL;
    for (i = 0; i < 15; i++) {
        mb6_bankCoins[i] = NULL;
        mb6_BankCoinCreate(i);
    }
    mb6_BankCoinUpdate();
}

// NO-EFFECT-REVIEW: pad is never used. The stack frame of the original has 8 more bytes than the other variables need, and
// no variable was found that would need them.
void mb6_KeyGateCreate(s16 no) {
    Object *obj;
    SpaceData *space;
    s32 pad[2];

    if (mb6_keyGates[no] == NULL) {
        if (mb6_keyGate == NULL) {
            obj = MBModelCreate(mb6_keyGateModels[GwSystem.current_board_index][0], NULL);
            MBModelTempAllocFree(obj);
            mb6_keyGate = obj;
        } else {
            obj = MBModelLinkCreate(mb6_keyGate);
        }
        mb6_keyGates[no] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb6_keyGatePosSpaces[no])->coords);

        space = GetSpaceData(mb6_keyGateSpaces[no][0]);
        MBVecDirGet(&GetSpaceData(mb6_keyGateSpaces[no][1])->coords, &space->coords, &obj->rot);
        MBMapFullIconObjAdd(12, obj, mb6_keyGateMapPos[no][0], mb6_keyGateMapPos[no][1]);
    }
}

// Puts all gates on the board.
void mb6_KeyGateCreateAll(void) {
    s32 i;

    mb6_keyGate = NULL;
    for (i = 0; i < 2; i++) {
        mb6_keyGates[i] = NULL;
        mb6_KeyGateCreate(i);
    }
}

// Plays the sound of a gate after a pause.
void mb6ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb6_keyGateSoundWaits[GwSystem.current_board_index]);
    HuAudFXPlay(mb6_keyGateStepSounds[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate.
void mb6ev_KeyGateOpen(s32 no) {
    Hu3DMotionAttrChange(mb6_keyGates[no]->omObj1->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
    if (mb6_keyGateOpenSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb6_keyGateOpenSounds[GwSystem.current_board_index]);
    }
    if (mb6_keyGateStepSounds[GwSystem.current_board_index] != -1) {
        omAddPrcObj(mb6ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Closes a gate.
void mb6ev_KeyGateClose(s32 index) {
    Hu3DMotionAttrChange(mb6_keyGates[index]->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
    if (mb6_keyGateCloseSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb6_keyGateCloseSounds[GwSystem.current_board_index]);
    }
}

// Puts the picture of the item shop on the map.
void mb6_ShopMapIconCreate(void) {
    MBMapFullIconPosAdd(9, &GetSpaceData(mb6_shopMapSpace)->coords, mb6_shopMapPos[0][0], mb6_shopMapPos[0][1]);
}

// Puts the pictures of the banks on the map.
void mb6_BankMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        MBMapFullIconPosAdd(13, &GetSpaceData(mb6_bankMapSpaces[i])->coords, mb6_bankMapPos[i][0], mb6_bankMapPos[i][1]);
    }
}

// Puts the picture of the shop in which the player has to buy on the map.
void mb6_ForcedShopMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        MBMapFullIconPosAdd(14, &GetSpaceData(mb6_forcedShopMapSpaces[i])->coords, mb6_forcedShopMapPos[i][0], mb6_forcedShopMapPos[i][1]);
    }
}

// Puts an arrow sign on the board.
void mb6_ArrowSignCreate(s16 index) {
    Object *obj;

    if (mb6_arrowSigns[index] == NULL) {
        if (mb6_arrowSign == NULL) {
            obj = MBModelCreate(0x90, NULL);
            MBModelTempAllocFree(obj);
            mb6_arrowSign = obj;
        } else {
            obj = MBModelLinkCreate(mb6_arrowSign);
        }
        mb6_arrowSigns[index] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb6_arrowSignSpaces[index])->coords);
        obj->rot.x = sindf(mb6_arrowSignAngles[index][mbBoardData.data[index + 1]]);
        obj->rot.z = cosdf(mb6_arrowSignAngles[index][mbBoardData.data[index + 1]]);
    } else {
        MBModelDispOn(mb6_arrowSigns[index]);
    }
}

// Puts all arrow signs on the board.
void mb6_ArrowSignCreateAll(void) {
    s32 i;

    mb6_arrowSign = NULL;
    for (i = 0; i < 3; i++) {
        mb6_arrowSigns[i] = NULL;
        mb6_ArrowSignCreate(i);
    }
}

// Branch 1: the player chooses the way.
void mb6ev_Branch1(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb6_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb6_branch1Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb6_branch1KoopaTree);
        } else {
            count = MBComTreeExec(mb6_branch1ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb6_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 6, 0);
    }
    omDelPrcObj(NULL);
}

// Branch 2: the player chooses the way.
void mb6ev_Branch2(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb6_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb6_branch2Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb6_branch2KoopaTree);
        } else {
            count = MBComTreeExec(mb6_branch2ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb6_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 12, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 7, 0);
    }
    omDelPrcObj(NULL);
}

// Branch 3: the player chooses the way.
void mb6ev_Branch3(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb6_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb6_branch3Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb6_branch3KoopaTree);
        } else {
            count = MBComTreeExec(mb6_branch3ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb6_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 13, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 15, 0);
    }
}

// Branch 4: the player chooses the way.
void mb6ev_Branch4(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb6_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb6_branch4Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb6_branch4KoopaTree);
        } else {
            count = MBComTreeExec(mb6_branch4ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb6_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 9, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 10, 0);
    }
    omDelPrcObj(NULL);
}

// Computer: chooses if it uses the key.
s32 mb6_ComKeyGateChoice(s32 no) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                if (no == 0) {
                    steps = MBComTreeExec(mb6_comKeyTree1) + 1;
                } else {
                    steps = MBComTreeExec(mb6_comKeyTree2) + 1;
                }
                keys[gPlayers[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = A_BUTTON;
            }
            if (j == 0) {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }

    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb6ev_KeyGate1Event(void) {
    GW_SYSTEM *system = &GwSystem;
    MBVibrateWork *vib;
    MBArrowSel *junction;
    s32 choice;
    s32 link;
    s32 i;
    s32 steps;

    if (gPlayers[system->current_player_index].item == ITEM_SKELETON_KEY) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, 113);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb6_ComKeyGateChoice(0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb6ev_KeyGateOpen(0);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb6_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb6_keyGate1Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb6_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb6_keyGate1ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb6_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
                    mb6ev_KeyGateClose(0);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
                break;
            case 2:
                mb6_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
    }
    omDelPrcObj(NULL);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb6ev_KeyGate2Event(void) {
    GW_SYSTEM *system = &GwSystem;
    MBVibrateWork *vib;
    MBArrowSel *junction;
    s32 choice;
    s32 link;
    s32 i;
    s32 steps;

    if (gPlayers[system->current_player_index].item == ITEM_SKELETON_KEY) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, 114);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb6_ComKeyGateChoice(1);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb6ev_KeyGateOpen(1);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb6_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb6_keyGate2Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb6_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb6_keyGate2ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb6_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 17, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 16, 0);
                    mb6ev_KeyGateClose(1);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 16, 0);
                break;
            case 2:
                mb6_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 16, 0);
    }
    omDelPrcObj(NULL);
}

// Sends the player on to another path.
void mb6ev_Redirect1(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect2(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect3(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 11, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect4(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 6, 3);
}

// Sends the player on to another path.
void mb6ev_Redirect5(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 11, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect6(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 8, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect7(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect8(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 6, 3);
}

// Sends the player on to another path.
void mb6ev_Redirect9(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect10(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 14, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect11(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 8, 0);
}

// Sends the player on to another path.
void mb6ev_Redirect12(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 12, 3);
}

// Sends the player on to another path.
void mb6ev_Redirect13(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 17, 4);
}

// The false star turns into Baby Bowser in a cloud of smoke.
void mb6ev_FakeStarVanish(void) {
    Object *smoke;
    f32 scale;
    f32 angle;

    HuAudFXPlay(0x36C);
    smoke = MBModelCreate(0x6F, NULL);
    HuVecCopy3F(&smoke->coords, &mbStarGuideObj->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    mb6_MiniKoopaKill();
    mbBoardData.starModeF = 0;
    MBMasuBmpChange(0);
    mb6_MiniKoopaCreate();

    for (; scale >= 1.0f; scale -= 1.0) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(smoke);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
// "star" lets the false star go through the same questions as the true one.
void mb6ev_StarMasuEvent(void) {
    GW_SYSTEM *system;
    char str[16];
    s16 space;
    s16 choice;
    s32 isFakeStar;
    s32 chance;

    space = MBMasuCurGet();
    system = &GwSystem;
    isFakeStar = FALSE;
    if (system->current_player_index == 4) {
        return;
    }
    if (mb6_StarMasuTypeGet(space) == 1) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb6_StarMasuGet());
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (gPlayers[system->current_player_index].turn_status != 0) {
            str[0] = 24;
            str[1] = gPlayers[system->current_player_index].character;
            str[2] = 0;
            MBDlgWinInsertCreate(CHAR_TOAD, 0x231, (s32)str, 0, 0, 0, 0);
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
star:
            if (mbBoardData.starModeF != 0) {
                MBDlgWinExec(CHAR_TOAD, 0x22C);
            }
        }
        if (gPlayers[system->current_player_index].stars >= STARS_MAX) {
            HuAudFXPlay(288);
            MBDlgWinExec(CHAR_TOAD, 0x22B);
            if (mbStarLampF != 0) {
                HuSndMusFadeOut(mbSubMusId, 60);
                mbSubMusId = -1;
            }
        } else if (gPlayers[system->current_player_index].coins >= 20) {
            HuAudFXPlay(286);
retry:
            MBDlgWinCreate(CHAR_TOAD, 0x227);
            choice = mb6_ComYesChoice();
            MBDlgWinClose();
            MBDlgWinKill();
            switch (choice) {
                case 0:
                    MBCoinChangeCreate(system->current_player_index, -20);
                    MBCoinTakeCreate(system->current_player_index, -20);
                    HuPrcSleep(30);
                    if (!isFakeStar) {
                        MBDlgWinExec(CHAR_TOAD, 0x229);
                        if (mbStarLampF != 0) {
                            HuAudSeqStop();
                            HuSndMusFadeOut(mbSubMusId, 60);
                            mbSubMusId = -1;
                        } else {
                            HuAudSeqFadeOut(90);
                        }
                        mb6ev_StarGetStart(mb6_star);
                        MBStarGetExitCheck();
                        MBExitReqSet(2);
                        return;
                    }
                    MBDlgWinExec(CHAR_TOAD, 0x22D);
                    mb6ev_FakeStarVanish();
                    HuPrcSleep(30);
                    mb6ev_FakeStarGetStart(mbStarGuideObj);
                    MBDlgWinExec(CHAR_BABY_BOWSER, 0x22E);
                    break;
                case 1:
                    if (mbStarLampF != 0) {
                        HuSndMusFadeOut(mbSubMusId, 60);
                        mbSubMusId = -1;
                    }
                    MBDlgWinExec(CHAR_TOAD, 0x22A);
                    break;
                case 2:
                    mb6_MapView();
                    goto retry;
                default:
                    return;
            }
        } else {
            HuAudFXPlay(288);
            MBDlgWinExec(CHAR_TOAD, 0x228);
            if (mbStarLampF != 0) {
                HuSndMusFadeOut(mbSubMusId, 60);
                mbSubMusId = -1;
            }
        }
    } else if (mb6_StarMasuTypeGet(space) == 2) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb6_starSpaces[system->current_star_space]);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (mbBoardData.starModeF == 0) {
            HuAudFXPlay(867);
        }
        if (gPlayers[system->current_player_index].turn_status != 0) {
            if (mbBoardData.starModeF != 0) {
                MBDlgWinExec(CHAR_TOAD, 0x22F);
                mb6ev_FakeStarVanish();
                HuPrcSleep(30);
                MBDlgWinExec(CHAR_BABY_BOWSER, 0x230);
                MBCoinChangeCreate(system->current_player_index, 20);
                MBCoinTakeCreate(system->current_player_index, 20);
                HuPrcSleep(30);
            } else if (mbBoardData.miniKoopaCoins == 0) {
                MBDlgWinExec(CHAR_BABY_BOWSER, 0x427);
                MBCoinChangeCreate(system->current_player_index, 20);
                MBCoinTakeCreate(system->current_player_index, 20);
                HuPrcSleep(30);
            } else {
                sprintf(str, "%d", mbBoardData.miniKoopaCoins);
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER, 0x426, (s32)str, 0, 0, 0, 0);
                MBDlgWinPromptWait();
                MBDlgWinClose();
                MBDlgWinKill();
                MBCoinChangeCreate(system->current_player_index, mbBoardData.miniKoopaCoins);
                MBCoinTakeCreate(system->current_player_index, mbBoardData.miniKoopaCoins);
                mbBoardData.miniKoopaCoins = 0;
                HuPrcSleep(30);
            }
        } else if (mbBoardData.starModeF == 0) {
            if (gPlayers[system->current_player_index].coins == 0) {
                MBDlgWinExec(CHAR_BABY_BOWSER, 0x422);
            } else {
                MBDlgWinExec(CHAR_BABY_BOWSER, 0x421);
                MBModelJumpSet(mbStarGuideObj, 2.0f, -0.5f);
                MBModelJumpWait(mbStarGuideObj);
                MBModelJumpSet(mbStarGuideObj, 2.0f, -0.5f);
                MBModelJumpWait(mbStarGuideObj);
                chance = mb6_PercentRandom();
                if (chance >= mb6_miniKoopaGiveRates[MBPlayerRankGet(system->current_player_index)]) {
                    if (gPlayers[system->current_player_index].coins >= 5) {
                        MBDlgWinExec(CHAR_BABY_BOWSER, 0x423);
                        mbBoardData.miniKoopaCoins += 5;
                        MBCoinChangeCreate(system->current_player_index, -5);
                        MBCoinTakeCreate(system->current_player_index, -5);
                    } else {
                        sprintf(str, "%d", gPlayers[system->current_player_index].coins);
                        MBDlgWinInsertCreate(CHAR_BABY_BOWSER, 0x425, (s32)str, 0, 0, 0, 0);
                        MBDlgWinClose();
                        MBDlgWinKill();
                        mbBoardData.miniKoopaCoins += gPlayers[system->current_player_index].coins;
                        MBCoinChangeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
                        MBCoinTakeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
                    }
                    HuPrcSleep(30);
                } else {
                    MBDlgWinInsertCreate(CHAR_BABY_BOWSER, 0x424, 0, 0, 0, 0, 0);
                    MBDlgWinClose();
                    MBCoinChangeCreate(system->current_player_index, 5);
                    MBCoinTakeCreate(system->current_player_index, 5);
                    HuPrcSleep(30);
                    MBDlgWinReopen();
                    MBDlgWinPromptWait();
                    MBDlgWinClose();
                    MBDlgWinKill();
                }
            }
        } else {
            isFakeStar = TRUE;
            goto star;
        }
    } else {
        return;
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
}

// Bowser Bank: lends the passing players coins, and the one who stops on it has to pay back all of them.
void mb6ev_BankEvent(void) {
    char str[16];
    GW_SYSTEM *system;
    SpaceData *space;
    s32 bank = 0;
    s16 spaceNo = MBMasuCurGet();

    system = &GwSystem;
    if (system->current_player_index == 4) {
        return;
    }
    if (MBDiceValGet(system->current_player_index) <= 0) {
        MBPlayerVibrate(CUR_PLAYER, 4);
    }
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    switch (spaceNo) {
        case 0x2C:
            bank = 0;
            break;
        case 0x44:
            bank = 1;
            break;
        case 0x31:
            bank = 2;
            break;
    }
    space = GetSpaceData(mb6_bankEventSpaces[bank]);
    MBPlayerTurnMasu(CUR_PLAYER, 8, mb6_bankEventSpaces[bank]);
    HuPrcSleep(8);
    HuAudFXPlay(0x363);
    if (MBDiceValGet(system->current_player_index) <= 0) {
        sprintf(str, "%d", mbBoardData.bank_coins);
        if (mbBoardData.bank_coins == 0) {
            MBDlgWinExec(CHAR_BABY_BOWSER_BANKER, 0x243);
        } else if (gPlayers[system->current_player_index].coins == 0) {
            if (gPlayers[system->current_player_index].stars != 0) {
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER_BANKER, 0x241, (s32)str, 0, 0, 0, 0);
                MBDlgWinPromptWait();
                MBDlgWinClose();
                MBDlgWinKill();
                mbBoardData.bank_coins = 0;
                mb6_BankCoinUpdate();
                mb6ev_StarPayStart(BoardPlayerGet(CUR_PLAYER)->player_obj, &space->coords);
            } else {
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER_BANKER, 0x242, (s32)str, 0, 0, 0, 0);
                MBDlgWinPromptWait();
                MBDlgWinClose();
                MBDlgWinKill();
                mbBoardData.bank_coins = 0;
                mb6_BankCoinUpdate();
                MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
                MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                CharFXPlay(0x103, gPlayers[system->current_player_index].character);
                HuPrcSleep(50);
            }
        } else {
            if (gPlayers[system->current_player_index].coins < mbBoardData.bank_coins) {
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER_BANKER, 0x240, (s32)str, 0, 0, 0, 0);
                MBDlgWinClose();
                mbBoardData.bank_coins = 0;
                MBPlayerMotionSet(CUR_PLAYER, 3, 0);
                mb6_BankCoinUpdate();
                MBCoinChangeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
                MBCoinTakeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
            } else {
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER_BANKER, 0x23F, (s32)str, 0, 0, 0, 0);
                MBDlgWinClose();
                MBCoinChangeCreate(system->current_player_index, -mbBoardData.bank_coins);
                MBCoinTakeCreate(system->current_player_index, -mbBoardData.bank_coins);
                mbBoardData.bank_coins = 0;
                MBPlayerMotionSet(CUR_PLAYER, 3, 0);
                mb6_BankCoinUpdate();
            }
            MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
            CharFXPlay(0xFC, gPlayers[system->current_player_index].character);
            HuPrcSleep(30);
            MBDlgWinReopen();
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        }
    } else {
        MBDiceNumberKill(system->current_player_index);
        if (gPlayers[system->current_player_index].turn_status == 0) {
            mbBoardData.bank_coins += 5;
            sprintf(str, "%d", mbBoardData.bank_coins);
            MBDlgWinInsertCreate(CHAR_BABY_BOWSER_BANKER, 0x23E, (s32)str, 0, 0, 0, 0);
            MBDlgWinClose();
            MBCoinChangeCreate(system->current_player_index, 5);
            MBCoinTakeCreate(system->current_player_index, 5);
            mb6_BankCoinUpdate();
            HuPrcSleep(30);
            MBDlgWinReopen();
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
            mbBoardData.bank_coins += 20;
            sprintf(str, "%d", mbBoardData.bank_coins);
            MBDlgWinInsertCreate(CHAR_BABY_BOWSER_BANKER, 0x244, (s32)str, 0, 0, 0, 0);
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
            MBCoinChangeCreate(system->current_player_index, 20);
            MBCoinTakeCreate(system->current_player_index, 20);
            mb6_BankCoinUpdate();
            HuPrcSleep(30);
        }
        MBDiceNumberDisp(system->current_player_index);
    }
}

// Place of an item in the shop.
s32 mb6ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb6_shopEnabled[i] != 0) {
            if (mb6_shopItems[mb6_shopNo][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Number of items in the shop.
s32 mb6ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb6_shopItems[mb6_shopNo][i] == -1) {
            break;
        }
    }
    return i;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb6ev_ShopEvent(void) {
    GW_SYSTEM *system = &GwSystem;
    u8 enabled[8];
    char texts[5][4];
    Vec rot;
    GW_PLAYER *player;
    void *data;

    s16 group;
    s16 anim;
    s32 shop;
    s32 count;
    s32 choice;
    s32 answer;
    s32 i;

    player = BoardPlayerGet(CUR_PLAYER);
    if (system->current_player_index == 4) {
        return;
    }
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    MBPlayerTurnMasu(CUR_PLAYER, 8, 100);
    HuPrcSleep(8);
    MBDiceNumberKill(system->current_player_index);
    HuAudFXPlay(230);
    if (system->current_turn == system->total_turns) {
        MBDlgWinExec(CHAR_KOOPA_RED, 0x1F9);
    } else if (gPlayers[system->current_player_index].item != ITEM_NONE) {
        MBDlgWinExec(CHAR_KOOPA_RED, 0x1F0);
    } else if (gPlayers[system->current_player_index].coins < 10) {
        MBDlgWinExec(CHAR_KOOPA_RED, 0x1EF);
    } else {
retry:
        MBDlgWinCreate(CHAR_KOOPA_RED, 0x1EE);
        answer = mb6_ComShopEnterChoice();
        MBDlgWinClose();
        MBDlgWinKill();
        switch (answer) {
            case 0:
shop:
                for (i = 0; i < 2; i++) {
                    if (system->current_turn >= mb6_shopTurns[system->current_game_length][i] && system->current_turn < mb6_shopTurns[system->current_game_length][i + 1]) {
                        break;
                    }
                }
                shop = mb6_shopKinds[i][MBPlayerRankGet(system->current_player_index)];
                count = 0;
                for (i = 0; i < 5; i++) {
                    enabled[i] = 1;
                    texts[i][0] = 0;
                    if (mb6_shopItems[shop][i] != -1) {
                        if (mbItemPriceTbl[mb6_shopItems[shop][i]] > gPlayers[system->current_player_index].coins) {
                            enabled[i] = 0;
                            texts[i][0] = 1;
                        }
                        texts[i][1] = 0;
                        count++;
                    }
                }
                for (; i < 8; i++) {
                    enabled[i] = 1;
                }
                HuWinSizeTabSet(40);
                MBDlgWinTabWidthSet(40);
                MBDlgWinInsertCreate(CHAR_KOOPA_RED, mb6_shopMessages[shop], (s32)texts[0], (s32)texts[1], (s32)texts[2], (s32)texts[3], (s32)texts[4]);
                MBDlgWinTabWidthSet(0);
                mb6_shopNo = shop;
                mb6_shopEnabled = enabled;
                choice = mb6_ComShopItemChoice(enabled);
                MBDlgWinClose();
                MBDlgWinKill();
                if (choice == count) {
                    mbItemBtnF = 0;
                    MBItemDescExec(system->current_player_index);
                    mbItemBtnF = 1;
                    goto shop;
                }
                if (choice == count + 1 || choice == -1) {
                    goto retry;
                }

                MBCoinChangeCreate(system->current_player_index, -mbItemPriceTbl[mb6_shopItems[shop][choice]]);
                MBCoinTakeCreate(system->current_player_index, -mbItemPriceTbl[mb6_shopItems[shop][choice]]);
                HuPrcSleep(30);
                gPlayers[system->current_player_index].item = mb6_shopItems[shop][choice];
                group = SprCreate(1, 5);
                data = DataRead(mbItemIconFileTbl[mb6_shopItems[shop][choice]]);
                anim = SprAnimRead(data);
                DataClose(data);
                SprAnimSet(group, 0, anim, 0);
                SprPrioSet(group, 0, 10);
                HuSprAnmModeSet(group, 0, HUSPR_ANM_STOP);
                SprAttrSet(group, 0, HUSPR_ATTR_XLU);
                SprPosSet(group, 0, 160, 90);
                HuSprAlphaSet(group, 0, 0);
                MBVecForwardSet(&rot);
                MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 10);
                HuAudFXPlay(25);
                for (i = 0; i < 10; i++) {
                    HuSprAlphaSet(group, 0, i * 25);
                    HuPrcVSleep();
                }
                HuSprAlphaSet(group, 0, 256);
                MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                HuPrcSleep(5);
                CharFXPlay(259, gPlayers[system->current_player_index].character);
                HuPrcSleep(45);
                MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                HuPrcSleep(10);
                SprAnimKill(anim);
                SprKill(group);
                break;
            case 1:
                MBDlgWinExec(CHAR_KOOPA_RED, 0x1F1);
                break;
            case 2:
                mb6_MapView();
                goto retry;
        }
    }
    MBDiceNumberDisp(system->current_player_index);
}

// A Boo appears.
void mb6ev_TeresaFadeIn(Object *obj) {
    s32 i;

    MBModelDispOn(obj);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], i);
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0xFF);
    Hu3DModelTPLvlSet(obj->omObj2->model[0], 0xFF);
}

// A Boo disappears.
void mb6ev_TeresaFadeOut(Object *obj) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], i);
    }

    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(obj->omObj2->model[0], 0);
    MBModelDispOff(obj);
}

// Boo steals a star from a player, or from every other player for -1. Returns the number of stars.
s32 mb6ev_TeresaStarSteal(s32 playerNo) {
    s16 groups[MAX_PLAYERS];
    s16 anim;
    s16 playerAnim;
    s16 group;
    void *data;
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    if (playerNo == -1) {
        data = DataRead(0xA000B);
        anim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i == GwSystem.current_player_index || gPlayers[i].stars == 0) {
                groups[i] = -1;
            } else {
                groups[i] = SprCreate(1, 5);
                SprAnimSet(groups[i], 0, anim, 0);
                SprPrioSet(groups[i], 0, 10);
                HuSprAnmModeSet(groups[i], 0, HUSPR_ANM_STOP);
                SprAttrSet(groups[i], 0, HUSPR_ATTR_XLU);
                SprPosSet(groups[i], 0, mb6_booPos[i].x, mb6_booPos[i].y);
                HuSprAlphaSet(groups[i], 0, 0);
            }
        }
        HuAudFXPlay(887);
        for (j = 0; j < 17; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb6_booSteps[i].x + mb6_booPos[i].x,
                              j * mb6_booSteps[i].y + mb6_booPos[i].y);
                    HuSprAlphaSet(groups[i], 0, j * 16);
                }
            }
            HuPrcVSleep();
        }
        count = 0;
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (groups[i] != -1) {
                HuSprAlphaSet(groups[i], 0, 255);
                gPlayers[i].stars--;
                count++;
                MBPlayerVibrate(i, 5);
            }
        }
        HuAudFXPlay(228);
        for (j = 0; j < 30; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, mb6_booSteps[i].x * 16.0f + mb6_booPos[i].x,
                              mb6_booSteps[i].y * 16.0f + mb6_booPos[i].y +
                                  2.0f * sinf((j * 90) * 0.017453292519943295));
                }
            }
            HuPrcVSleep();
        }
        for (j = 16; j >= 0; j--) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb6_booSteps[i].x + mb6_booPos[i].x,
                              j * mb6_booSteps[i].y + mb6_booPos[i].y);
                    HuSprAlphaSet(groups[i], 0, j * 16);
                }
            }
            HuPrcVSleep();
        }
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (groups[i] != -1) {
                SprKill(groups[i]);
            }
        }
        SprAnimKill(anim);
        return count;
    } else {
        group = SprCreate(1, 5);
        data = DataRead(0xA000B);
        playerAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, 0, playerAnim, 0);
        SprPrioSet(group, 0, 10);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_STOP);
        SprAttrSet(group, 0, HUSPR_ATTR_XLU);
        SprPosSet(group, 0, mb6_booPos[playerNo].x, mb6_booPos[playerNo].y);
        HuSprAlphaSet(group, 0, 0);
        HuAudFXPlay(887);
        for (k = 0; k < 17; k++) {
            SprPosSet(group, 0, k * mb6_booSteps[playerNo].x + mb6_booPos[playerNo].x,
                      k * mb6_booSteps[playerNo].y + mb6_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 255);
        gPlayers[playerNo].stars--;
        MBPlayerVibrate(playerNo, 5);
        HuAudFXPlay(228);
        for (k = 0; k < 30; k++) {
            SprPosSet(group, 0, mb6_booSteps[playerNo].x * 16.0f + mb6_booPos[playerNo].x,
                      mb6_booSteps[playerNo].y * 16.0f + mb6_booPos[playerNo].y +
                          2.0f * sinf((k * 90) * 0.017453292519943295));
            HuPrcVSleep();
        }
        for (k = 16; k >= 0; k--) {
            SprPosSet(group, 0, k * mb6_booSteps[playerNo].x + mb6_booPos[playerNo].x,
                      k * mb6_booSteps[playerNo].y + mb6_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        SprKill(group);
        SprAnimKill(playerAnim);
        return 1;
    }
}

// Closes the message window.
void mb6ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// Boo steals coins from a player, who can save some by pressing A quickly. Returns the coins, -1 for all.
s32 mb6ev_TeresaCoinSteal(s32 playerIndex) {
    char name[16];
    s16 booGrp;
    s16 booAnim;
    s16 playerGrp;
    s16 playerAnim;
    void *data;
    s32 i;
    s32 state;
    s32 playerShown;
    s16 delay;
    s32 angle;
    s32 presses;
    MBVibrateWork *vib;

    booGrp = SprCreate(1, 5);
    data = DataRead(0xA000B);
    booAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(booGrp, 0, booAnim, 0);
    SprPrioSet(booGrp, 0, 10);
    HuSprAnmModeSet(booGrp, 0, HUSPR_ANM_STOP);
    SprAttrSet(booGrp, 0, HUSPR_ATTR_XLU);
    SprPosSet(booGrp, 0, mb6_booPos[playerIndex].x, mb6_booPos[playerIndex].y);
    HuSprAlphaSet(booGrp, 0, 0);

    playerGrp = SprCreate(1, 5);
    playerShown = 0;
    data = DataRead(mb6_characterFiles[gPlayers[playerIndex].character]);
    playerAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(playerGrp, 0, playerAnim, 0);
    SprPrioSet(playerGrp, 0, 10);
    HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
    if (playerIndex & 1) {
        SprAttrSet(playerGrp, 0, HUSPR_ATTR_FLIP_X | HUSPR_ATTR_XLU);
    } else {
        SprAttrSet(playerGrp, 0, HUSPR_ATTR_XLU);
    }
    SprPosSet(playerGrp, 0,
              mb6_booPos[playerIndex].x - (mb6_booSteps[playerIndex].x * 16.0f) - 8.0f,
              mb6_booPos[playerIndex].y + (mb6_booSteps[playerIndex].y * 16.0f));
    HuSprAlphaSet(playerGrp, 0, 0);

    for (i = 0; i < 17; i++) {
        SprPosSet(booGrp, 0, (i * mb6_booSteps[playerIndex].x) + mb6_booPos[playerIndex].x,
                  (i * mb6_booSteps[playerIndex].y) + mb6_booPos[playerIndex].y);
        HuSprAlphaSet(booGrp, 0, i << 4);
        HuSprAlphaSet(playerGrp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprAlphaSet(booGrp, 0, 255);
    HuSprAlphaSet(playerGrp, 0, 255);

    name[0] = 24;
    name[1] = gPlayers[playerIndex].character;
    name[2] = 0;
    MBWinInsertOpen(0x6BA, name, 0, 0, 0, 0);
    MBPlayerVibrate(playerIndex, 2);
    MBWinTextWait(playerIndex);

    presses = 0;
    state = 0;
    HuAudFXPlay(0x376);
    vib = MBPlayerVibrateObjCreate(playerIndex, 3, 5);
    delay = MBRand(10.0f) + 1;
    i = 0;
    angle = 0;

    for (; i < 150; i++, delay--) {
        if (delay == 0) {
            HuAudFXPlay(0xE4);
            delay = MBRand(15.0f) + 30;
        }
        state -= !(state < 2);
        if (state == 0) {
            SprPosSet(booGrp, 0,
                      (mb6_booSteps[playerIndex].x * 16.0f) + mb6_booPos[playerIndex].x,
                      (mb6_booSteps[playerIndex].y * 16.0f) + mb6_booPos[playerIndex].y +
                          (sinf((i * 90) * 0.017453292519943295) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (mb6_booSteps[playerIndex].x * 16.0f) + mb6_booPos[playerIndex].x +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb6_booSteps[playerIndex].y * 16.0f) + mb6_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      mb6_booPos[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb6_booSteps[playerIndex].y * 16.0f) + mb6_booPos[playerIndex].y);
            angle++;
        }

        if (gPlayers[playerIndex].flags & PLAYER_IS_CPU ? (state == 0 || (gPlayers[playerIndex].cpu_difficulty2 == 0 ? state < 7 : gPlayers[playerIndex].cpu_difficulty2 == 1 ? state < 8 : state < 10))
                                   : (ContBtnDown[gPlayers[playerIndex].port] & A_BUTTON)) {
            presses++;
            state = 10;
            if (!playerShown) {
                HuSprAnmSet(playerGrp, 0, 1, 0);
                HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
                playerShown = 1;
                SprPosSet(playerGrp, 0, mb6_booPos[playerIndex].x - 8.0f,
                          (mb6_booSteps[playerIndex].y * 16.0f) + mb6_booPos[playerIndex].y);
            }
        }
        if ((state == 0) && (playerShown == 1)) {
            HuSprAnmSet(playerGrp, 0, 0, 0);
            HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
            playerShown = 0;
            SprPosSet(playerGrp, 0,
                      mb6_booPos[playerIndex].x - (mb6_booSteps[playerIndex].x * 16.0f) - 8.0f,
                      (mb6_booSteps[playerIndex].y * 16.0f) + mb6_booPos[playerIndex].y);
        }
        HuPrcVSleep();
    }

    MBPlayerVibrateObjKill(vib);
    omAddPrcObj(mb6ev_MesWinCloseProc, 0x1000, 0, 0);

    if (presses == 0) {
        for (i = 16; i >= 0; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb6_booSteps[playerIndex].x) + mb6_booPos[playerIndex].x,
                      (i * mb6_booSteps[playerIndex].y) + mb6_booPos[playerIndex].y);
            HuSprAlphaSet(booGrp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 16; i >= -16; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb6_booSteps[playerIndex].x) + mb6_booPos[playerIndex].x,
                      (i * mb6_booSteps[playerIndex].y) + mb6_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      ((i - 16) * mb6_booSteps[playerIndex].x) + mb6_booPos[playerIndex].x - 8.0f,
                      (i * mb6_booSteps[playerIndex].y) + mb6_booPos[playerIndex].y);
            HuPrcVSleep();
        }
        HuSprAnmSet(playerGrp, 0, 0, 0);
        HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
        for (i = 16; i >= 0; i -= 2) {
            HuSprAlphaSet(booGrp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    SprKill(booGrp);
    SprAnimKill(booAnim);
    SprKill(playerGrp);
    SprAnimKill(playerAnim);

    // From here on playerShown holds the number of stolen coins.
    for (i = 0; i < sizeof(mb6_stealTurnCoins) / sizeof(mb6_stealTurnCoins[0]); i++) {
        if ((GwSystem.current_turn >= mb6_stealTurnCoins[i][0]) && (GwSystem.current_turn <= mb6_stealTurnCoins[i][1])) {
            break;
        }
    }
    playerShown = mb6_stealTurnCoins[i][2];
    for (i = 0; i < sizeof(mb6_stealPressCoins) / sizeof(mb6_stealPressCoins[0]); i++) {
        if ((presses >= mb6_stealPressCoins[i][0]) && (presses <= mb6_stealPressCoins[i][1])) {
            break;
        }
    }
    playerShown -= mb6_stealPressCoins[i][2];
    if (playerShown >= gPlayers[playerIndex].coins) {
        playerShown = -1;
    }
    return playerShown;
}

// A coin flies with the Boo.
void mb6ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb6_stolenCoin);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (1) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts a coin that flies with the Boo.
void mb6ev_TeresaCoinCreate(Object *boo) {
    Process *process = omAddPrcObj(mb6ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = boo;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
// "found" skips the lookup for the caller without a fixed space: the lookup in both cases or an if (kind != -1) adds loads
// (at least 8 lines differ).
void mb6ev_TeresaEvent(void) {
    GW_SYSTEM *system;
    char text[4][16];
    u8 enabled[4];
    s32 diceShown;
    s16 space;
    s16 lookSpace;
    s16 choice;
    s16 victim;
    SpaceData *spaceData;
    Object *boo;
    MBVibrateWork *vibrate;
    s32 kind;
    s32 coins;
    s32 i;
    s32 j;
    f32 step;
    f32 progress;

    space = MBMasuCurGet();
    system = &GwSystem;
    if (system->current_player_index == 4) {
        return;
    }
    kind = 0;
    diceShown = MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    choice = 0;
    switch (space) {
        case 149:
            lookSpace = 117;
            break;
        case 133:
            kind = 1;
            lookSpace = 116;
            break;
        default:
            kind = -1;
            lookSpace = -1;
            boo = MBModelLinkCreate(mb6_teresa);
            MBModelDispOff(boo);
            boo->velocity.x = 10.0f;
            spaceData = GetSpaceData(space);
            HuVecCopyXYZ(&boo->coords, spaceData->coords.x, spaceData->coords.y + 10.0f, spaceData->coords.z);
            goto found;
    }
    boo = mb6_teresas[kind];
found:
    HuAudFXPlay(0xEB);
    mb6ev_TeresaFadeIn(boo);
    spaceData = GetSpaceData(space);
    if (lookSpace != -1) {
        MBModelTurnCreate(boo, &spaceData->coords, 10);
        MBPlayerTurnMasu(CUR_PLAYER, 8, lookSpace);
        HuPrcSleep(10);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
    }
    if (gPlayers[system->current_player_index].coins < 5) {
        MBDlgWinExec(CHAR_BOO, 0x6B6);
    } else {
retry:
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != system->current_player_index && gPlayers[i].coins != 0) {
                break;
            }
        }
        if (i == MAX_PLAYERS) {
            text[0][0] = 1;
            enabled[0] = 0;
        } else {
            text[0][0] = 8;
            enabled[0] = 1;
        }
        text[0][1] = 0;
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != system->current_player_index && gPlayers[i].stars != 0) {
                break;
            }
        }
        if (i == MAX_PLAYERS || gPlayers[system->current_player_index].coins < 50 ||
            gPlayers[system->current_player_index].stars >= STARS_MAX) {
            text[1][0] = 1;
            enabled[1] = 0;
        } else {
            text[1][0] = 8;
            enabled[1] = 1;
        }
        text[1][1] = 0;
        enabled[2] = enabled[3] = 1;
        MBDlgWinInsertCreate(CHAR_BOO, 0x6B5, (s32)text[0], (s32)text[1], 0, 0, 0);
        choice = mb6_ComTeresaChoice(enabled);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
            case 1:
retryVictim:
                for (i = 0, j = 0; i < MAX_PLAYERS; i++) {
                    if (i != system->current_player_index) {
                        if (choice == 0) {
                            if (gPlayers[i].coins == 0) {
                                enabled[j] = 0;
                                text[j][0] = 1;
                            } else {
                                enabled[j] = 1;
                                text[j][0] = 8;
                            }
                        } else {
                            if (gPlayers[i].stars == 0) {
                                enabled[j] = 0;
                                text[j][0] = 1;
                            } else {
                                enabled[j] = 1;
                                text[j][0] = 8;
                            }
                        }
                        text[j][1] = 24;
                        text[j][2] = gPlayers[i].character;
                        text[j][3] = 0;
                        j++;
                    }
                }
                enabled[3] = 1;
                MBDlgWinInsertCreate(CHAR_BOO, 0x6B8, (s32)text[0], (s32)text[1], (s32)text[2], 0, 0);
                victim = mb6_ComPlayerChoice(choice, enabled);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (victim) {
                    case -1:
                        goto retry;
                    case 3:
                        if (kind == -1) {
                            mb6_MapViewNoReturn();
                            HuWinPauseF = 1;
                            omAllPause();
                        } else {
                            mb6_MapView();
                        }
                        goto retryVictim;
                }
                if (choice == 0) {
                    MBCoinChangeCreate(system->current_player_index, -5);
                    MBCoinTakeCreate(system->current_player_index, -5);
                } else {
                    MBCoinChangeCreate(system->current_player_index, -50);
                    MBCoinTakeCreate(system->current_player_index, -50);
                }
                HuPrcSleep(30);
                mb6ev_TeresaFadeOut(boo);
                if (choice == 0) {
                    coins = mb6ev_TeresaCoinSteal(mb6_otherPlayers[system->current_player_index][victim]);
                    mb6ev_TeresaFadeIn(boo);
                    if (coins == -1) {
                        coins = gPlayers[mb6_otherPlayers[system->current_player_index][victim]].coins;
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, 0x6BF, (s32)text[0], 0, 0, 0, 0);
                    } else {
                        for (i = 0; i < sizeof(mb6_stealMessages) / sizeof(mb6_stealMessages[0]); i++) {
                            if (system->current_turn >= mb6_stealMessages[i].firstTurn && system->current_turn <= mb6_stealMessages[i].lastTurn &&
                                coins >= mb6_stealMessages[i].minCoins && coins <= mb6_stealMessages[i].maxCoins) {
                                break;
                            }
                        }
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, mb6_stealMessageNos[mb6_stealMessages[i].message - 7], (s32)text[0], 0, 0, 0, 0);
                    }
                    MBDlgWinClose();
                    MBDlgWinKill();
                    step = coins / 90.0f;
                    progress = 0.0f;
                    mb6_stolenCoin = MBModelCreate(24, NULL);
                    MBModelTempAllocFree(mb6_stolenCoin);
                    MBModelDispOff(mb6_stolenCoin);
                    vibrate = MBPlayerVibrateObjCreate(mb6_otherPlayers[system->current_player_index][victim], 3, 5);
                    while (coins != 0) {
                        progress += step;
                        if (progress >= 1.0f) {
                            progress -= 1.0f;
                            mb6ev_TeresaCoinCreate(boo);
                            MBCoinTakeCreate(system->current_player_index, 1);
                            MBCoinTakeCreateSound(mb6_otherPlayers[system->current_player_index][victim], -1, 0);
                            coins--;
                        }
                        HuPrcVSleep();
                    }
                    MBPlayerVibrateObjKill(vibrate);
                    HuPrcSleep(20);
                    MBModelKill(mb6_stolenCoin);
                    MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
                    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                    HuPrcSleep(5);
                    CharFXPlay(0x103, gPlayers[system->current_player_index].character);
                    HuPrcSleep(45);
                } else {
                    mb6ev_TeresaStarSteal(mb6_otherPlayers[system->current_player_index][victim]);
                    mb6ev_TeresaFadeIn(boo);
                    mb6_isTeresaStar = 1;
                    mb6ev_StarGetStart(boo);
                    mb6_isTeresaStar = 0;
                }
                if (kind == -1) {
                    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                }
                break;
            case 2:
                mb6ev_TeresaFadeOut(boo);
                MBDlgWinExec(CHAR_BOO, 0x6B7);
                break;
            case 3:
                if (kind == -1) {
                    mb6_MapViewNoReturn();
                    HuWinPauseF = 1;
                    omAllPause();
                } else {
                    mb6_MapView();
                }
                goto retry;
        }
    }
    if (choice != 2) {
        mb6ev_TeresaFadeOut(boo);
    }
    MBVecForwardSet(&boo->rot);
    if (kind == -1) {
        MBModelKill(boo);
    }
    if (diceShown != 0) {
        MBDiceNumberDisp(system->current_player_index);
    }
    if (kind != -1) {
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    }
}

// Closes gate 1.
void mb6ev_KeyGate1Close(void) {
    mb6ev_KeyGateClose(0);
}

// Closes gate 2.
void mb6ev_KeyGate2Close(void) {
    mb6ev_KeyGateClose(1);
}

// Starts a sparkle.
omObjData *mb6ev_SparkleCreate(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, mb6ev_SparkleMain);
    work = omObj->data = HuMemAllocTag(sizeof(SparkleWork), OM_OBJ_TAG);
    work->alpha = 255.0f;
    work->scaleSpeed = scaleSpeed;
    work->speed = speed;
    HuVecCopy3F(&work->dir, dir);

    obj = MBModelFileCreate(0xA015C, 0, 1.0f, 0.0f, 0);
    Hu3DModelScaleSet(obj->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    obj->coords.x = pos->x;
    obj->coords.y = pos->y;
    obj->coords.z = pos->z;
    Hu3DModelColorChangeInit(obj->omObj1->model[0]);
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 255);
    work->obj = obj;
    work->life = life;
    return omObj;
}

// Runs a sparkle.
void mb6ev_SparkleMain(omObjData *omObj) {
    Object *obj;
    SparkleWork *work;
    f32 size;

    work = omObj->data;
    obj = work->obj;
    HuVecAdd(&obj->coords, &obj->coords, &work->dir);
    size = obj->scale.z + work->scaleSpeed;
    obj->scale.z = size;
    obj->scale.y = size;
    obj->scale.x = size;
    work->alpha = work->alpha - work->speed;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        if (work->life != 0) {
            MBModelKill(work->obj);
            omDelObj(omObj);
            return;
        }
        omSetStatBit(omObj, OM_STAT_NO_FUNC);
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], work->alpha);
}

// Item: the lamp calls the genie.
void mb6ev_ItemMajinLamp(void) {
    Vec pos;
    s16 link;
    s16 index;
    GW_PLAYER *player;
    Object *lamp;
    MBVibrateWork *vib;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = BoardPlayerGet(CUR_PLAYER);
    mb6ev_ItemUseShow();
    lamp = MBModelCreate(0x71, NULL);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x366);
    HuSndMusFadeOut(HuAudSeqId, 180);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 3, 5);

    angle = 180;
    i = 0;
    while (angle < 1080) {
        VecTbl8 sparkleDir = { {
                { 1.0f, 1.0f, 1.0f },
                { 1.0f, 2.0f, 1.0f },
                { 0.0f, 2.0f, 1.0f },
                { -1.0f, 1.0f, 1.0f },
                { -1.0f, -1.0f, 1.0f },
                { 0.0f, -1.0f, 1.0f },
                { -1.0f, 2.0f, 1.0f },
                { 1.0f, -1.0f, 1.0f },
            } };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            mb6ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        angle += 20;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(255, 255, 255);
    MBMasuLinkFind(mb6_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
    player->cur_chain_index = link;
    player->cur_space_index = index;
    player->next_chain_index = link;
    player->next_space_index = index + 1;
    MBGameModeMajinLampSet();
    omAllResume();

    while (1) {
        VecTbl8 sparkleDir = { {
                { 1.0f, 1.0f, 1.0f },
                { 1.0f, 2.0f, 1.0f },
                { 0.0f, 2.0f, 1.0f },
                { -1.0f, 1.0f, 1.0f },
                { -1.0f, -1.0f, 1.0f },
                { 0.0f, -1.0f, 1.0f },
                { -1.0f, 2.0f, 1.0f },
                { 1.0f, -1.0f, 1.0f },
            } };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            mb6ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        i++;
        HuPrcVSleep();
        angle += 20;
        if (angle == 1280) {
            HuSndMusPause(0);
        }
    }
}

// The genie brings the player to the star.
void mb6ev_ItemMajinLampStar(void) {
    GW_SYSTEM *system = &GwSystem;

    mbStarLampF = 1;
    MBMasuEventCall(mb6_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], 1);
    mbStarLampF = 0;
    if (MBExitTypeGet() >= 0) {
        HuPrcSleep(-1);
    }
}

// Item: the Warp Block. The player hits a block that picks another player and both change places. The space where the player lands works as if the player had walked there.
void mb6ev_ItemWarpBlock(void) {
    s32 playerNo;
    s16 space;
    GW_PLAYER *player;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    mb6ev_ItemUseShow();
    MBDiceBlockKill(playerNo);
    _SetFlag(FLAG_DICE_NONE);
    MBDiceBlockCreate(playerNo);
    omAllResume();
    MBHelpBoardKill();
    HuPrcSleep(5);
    MBPlayerVibrate(CUR_PLAYER, 3);
    HuPrcSleep(25);
    MBPlayerMotionSet(playerNo, 2, 0);
    MBModelJumpSet(gPlayers[playerNo].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    MBDiceBlockHit(playerNo);
    MBPlayerMotionShiftSet(playerNo, -1, 0, 10, 2);
    HuPrcSleep(20);
    MBBackAnimOff();
    MBItemWarpBlockSwapInit();
    sMBItemWarpBlockRivalGet();
    MBItemWarpBlockSwapCreate();
    MBBackAnimOn();
    _ClearFlag(FLAG_DICE_NONE);
    HuAudFXStop(MBDiceBlockCreate(playerNo));
    MBDiceBlockHide(playerNo);
    MBStatusDispMoveSet(25);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(0);
    MBStatusDispMoveSet(26);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    MBDiceValSet(playerNo, -1);
    space = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
    MBMasuCurSet(space);
    MBMasuEventCall(space, 1);
    if (MBExitTypeGet() >= 0) {
        HuPrcSleep(-1);
    }
    MBDiceSoundStart(playerNo);
}

// Process: moves the picture of the player and the item in the status box together.
void mb6ev_ItemMove(void) {
    Process *process = HuPrcCurrentGet();
    ItemMoveWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    MBStatusItemSprPosGet(GwSystem.current_player_index, &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            SprPosSet(work->spriteGroup, 0, work->startX + (deltaX * i), work->startY + (deltaY * i));
        }
        MBStatusItemPosSet(GwSystem.current_player_index, spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        SprPosSet(work->spriteGroup, 0, work->endX, work->endY);
    }
    MBStatusItemPosSet(GwSystem.current_player_index, work->endX + spriteX - work->startX, work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

// Starts the movement of the item, with the sprite of the player if spriteGroup is not -1.
Process *mb6ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    ItemMoveWork *work;

    process = omAddPrcObj(mb6ev_ItemMove, 0x4001, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;
    work->duration = duration;
    work->spriteGroup = spriteGroup;
    return process;
}

// The picture of the player brings the item to the middle, then the item fades and the player is glad. For the mushrooms and the Bowser Suit.
void mb6ev_ItemEatShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb6_characterFiles[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, HUSPR_ATTR_FLIP_X | HUSPR_ATTR_XLU);
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    }
    SprPosSet(group, 0, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y);
    HuSprAlphaSet(group, 0, 0);
    for (i = 0; i < 17; i++) {
        HuSprAlphaSet(group, 0, i * 16);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 255);
    HuSprAnmSet(group, 0, 1, 0);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    HuPrcSleep(20);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(group, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, 30));
    HuPrcChildWatch();
    HuPrcSleep(10);
    HuSprAnmSet(group, 0, 0, 0);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index, 255 - i * 25);
        MBStatusItemOfsApply(system->current_player_index, 0.0f, 2.0f);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 0);
    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
    CharFXPlay(259, gPlayers[system->current_player_index].character);
    HuPrcSleep(50);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    SprKill(group);
    SprAnimKill(anim);
}

// The picture of the player brings the item to the middle, then both fade.
void mb6ev_ItemUseShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    s32 alpha;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb6_characterFiles[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, HUSPR_ATTR_FLIP_X | HUSPR_ATTR_XLU);
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    }
    SprPosSet(group, 0, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y);
    HuSprAlphaSet(group, 0, 0);
    for (i = 0; i < 17; i++) {
        HuSprAlphaSet(group, 0, i * 16);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 255);
    HuSprAnmSet(group, 0, 1, 0);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    HuPrcSleep(20);
    HuAudFXPlay(885);
    mb6ev_ItemMoveCreate(group, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, mb6_itemUsePos[system->current_player_index].x, mb6_itemUsePos[system->current_player_index].y, 30);
    HuPrcSleep(20);
    for (i = 1; i < 10; i++) {
        alpha = 255 - i * 25;
        MBStatusItemTPLvlSet(system->current_player_index, alpha);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 0);
    HuSprAlphaSet(group, 0, 0);
    HuPrcSleep(2);
    SprKill(group);
    SprAnimKill(anim);
}

// The picture of the player takes the item from the Plunder Chest.
void mb6ev_ItemChestTake(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb6_characterFiles[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, HUSPR_ATTR_FLIP_X | HUSPR_ATTR_XLU);
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    }
    SprPosSet(group, 0, mb6_itemChestPos[system->current_player_index].x, mb6_itemChestPos[system->current_player_index].y);
    HuSprAlphaSet(group, 0, 0);
    for (i = 0; i < 17; i++) {
        HuSprAlphaSet(group, 0, i * 16);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 255);
    HuSprAnmSet(group, 0, 1, 0);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    HuPrcSleep(20);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(group, mb6_itemChestPos[system->current_player_index].x, mb6_itemChestPos[system->current_player_index].y, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, 30));
    HuPrcChildWatch();
    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(group, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 0);
    SprKill(group);
    SprAnimKill(anim);
}

// The picture of the player brings the item to the middle, then the item swings like a bell. For the Boo Bell and the Dueling Glove.
void mb6ev_ItemBellShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 j;

    group = SprCreate(1, 5);
    data = DataRead(mb6_characterFiles[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, HUSPR_ATTR_FLIP_X | HUSPR_ATTR_XLU);
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    }
    SprPosSet(group, 0, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y);
    HuSprAlphaSet(group, 0, 0);
    for (i = 0; i < 17; i++) {
        HuSprAlphaSet(group, 0, i * 16);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 255);
    HuSprAnmSet(group, 0, 1, 0);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    HuPrcSleep(20);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(group, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, 30));
    HuPrcChildWatch();
    HuPrcSleep(10);
    HuSprAnmSet(group, 0, 0, 0);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(group, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 0);
    if (gPlayers[system->current_player_index].item == ITEM_BOO_BELL) {
        HuAudFXPlay(873);
    }
    for (i = 0; i < 1081; i += 30) {
        MBStatusItemRotSet(system->current_player_index, sindf(i) * 30.0f);
        HuPrcVSleep();
    }
    for (j = 1; j < 10; j++) {
        MBStatusItemTPLvlSet(system->current_player_index, 255 - j * 25);
        MBStatusItemRotSet(system->current_player_index, sindf(i) * 30.0f);
        i += 30;
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 0);
    SprKill(group);
    SprAnimKill(anim);
}

// Item: the plunder chest takes an item from another player.
void mb6ev_ItemPlunderChest(void) {
    GW_SYSTEM *system = &GwSystem;
    s8 players[MAX_PLAYERS];
    char loser[16];
    char taker[16];
    Object *obj;
    s32 count;
    s32 i;

    count = 0;
    mb6ev_ItemUseShow();
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(-1, mb6_itemUsePos[system->current_player_index].x, mb6_itemUsePos[system->current_player_index].y, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, 1));
    HuPrcChildWatch();
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != system->current_player_index && gPlayers[i].item != ITEM_NONE) {
            players[count] = i;
            count++;
        }
    }
    obj = MBModelCreate(110, NULL);
    Hu3DModelScaleSet(obj->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&obj->coords, &BoardPlayerGet(CUR_PLAYER)->player_obj->coords);
    Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    obj->velocity.x = 100.0f;
    do {
        obj->velocity.x -= 1.0f;
        HuPrcVSleep();
    } while (obj->velocity.x > 30.0f);
    if (count != 0) {
        HuAudFXPlay(875);
        for (i = 0; i < 1081; i += 30) {
            HuVecCopyXYZ(&obj->scale, sindf(i) / 2.0f + 1.0f, sindf(i) / 2.0f + 1.0f, sindf(i) / 2.0f + 1.0f);
            HuPrcVSleep();
        }
    }
    Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_PAUSE, 0);
    HuPrcSleep(20);
    if (count == 0) {
        MBPlayerMotionSet(CUR_PLAYER, 3, 0);
        HuPrcSleep(20);
        MBDlgResultWinExec(0x1E3);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBModelKill(obj);
        gPlayers[system->current_player_index].item = ITEM_NONE;
        return;
    }
    count = players[MBRand(count)];
    gPlayers[system->current_player_index].item = gPlayers[count].item;
    gPlayers[count].item = ITEM_NONE;
    MBPlayerVibrate(count, 3);
    MBStatusItemTPLvlSet(count, 0);
    MBStatusItemSprReinit(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, 256);
    HuAudFXPlay(25);
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(-1, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, mb6_itemChestPos[system->current_player_index].x, mb6_itemChestPos[system->current_player_index].y, 5));
    HuPrcChildWatch();
    CharFXPlay(245, gPlayers[system->current_player_index].character);
    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
    HuPrcSleep(50);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    MBModelKill(obj);
    loser[0] = 24;
    loser[1] = gPlayers[count].character;
    loser[2] = 0;
    taker[0] = 24;
    taker[1] = gPlayers[system->current_player_index].character;
    taker[2] = 0;
    MBDlgWinInsertCreate(CHAR_NONE, 0x1E2, (s32)loser, (s32)taker, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    mb6ev_ItemChestTake();
}

// The player turns into Bowser.
void mb6ev_KSuitStart(void) {
    GW_PLAYER *player;
    Object *smoke;
    f32 scale;
    f32 angle;

    player = BoardPlayerGet(CUR_PLAYER);
    MBKSuitCreate();
    MBModelDispOff(mbKSuitModel);
    mbKSuitModel->omObj1->scale.x = 0.0f;
    mbKSuitModel->omObj1->scale.y = 0.0f;
    mbKSuitModel->omObj1->scale.z = 0.0f;
    MBPlayerVibrate(CUR_PLAYER, 3);
    HuAudFXPlay(0x36C);

    smoke = MBModelCreate(0x6F, NULL);
    HuVecCopy3F(&smoke->coords, &player->player_obj->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 0.5) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(mbKSuitModel);

    for (; scale >= 1.0f; scale -= 0.5) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(smoke);
    HuPrcSleep(20);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(40);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x1E6);
}

// The player turns back.
void mb6ev_KSuitEnd(void) {
    Vec forward;
    GW_PLAYER *player;
    Object *smoke;
    f32 scale;
    f32 angle;

    player = BoardPlayerGet(CUR_PLAYER);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&forward);
    MBVecTurnCreate(&player->player_obj->rot, &forward, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x36C);

    smoke = MBModelCreate(0x6F, NULL);
    HuVecCopy3F(&smoke->coords, &player->player_obj->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 0.5) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; scale -= 0.5) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(smoke);
}

// The player gets the Bowser Bomb.
void mb6ev_ItemBombCreate(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    gPlayers[system->current_player_index].item = ITEM_BOWSER_BOMB;
    MBStatusDispMoveSet(25);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(1);
    MBStatusItemTPLvlSet(system->current_player_index, 0);
    MBStatusDispMoveSet(26);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(-1, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, 1));
    HuPrcChildWatch();
    HuAudFXPlay(25);
    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index, i * 25);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 256);
    MBPlayerMotionSet(CUR_PLAYER, 3, 0);
    HuPrcSleep(30);
    MBDlgResultWinExec(mb6_koopaMessages[system->current_board_index]);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(-1, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, 30));
    HuPrcChildWatch();
    HuPrcSleep(10);
    MBStatusDispMoveSet(25);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(0);
    MBStatusDispMoveSet(26);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
}

// The Bowser Bomb turns into Bowser at the end of the turn.
void mb6ev_ItemBombMain(void) {
    GW_SYSTEM *system;
    Vec rot;
    SpaceData *space;
    GW_PLAYER *player;
    Object *obj;
    f32 scale;
    f32 angle;
    s32 savedPlayer;
    s32 i;
    s32 j;

    player = BoardPlayerGet(CUR_PLAYER);
    system = &GwSystem;
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].item == ITEM_BOWSER_BOMB) {
            MBStatusDispMoveSet(25);
            while (MBStatusMoveCheck()) {
                HuPrcVSleep();
            }
            MBStatusItemDispSetAll(1);
            MBStatusItemTPLvlSet(i, 256);
            MBStatusDispMoveSet(26);
            while (MBStatusMoveCheck()) {
                HuPrcVSleep();
            }
            HuPrcSleep(20);
            MBCameraFocusModeSet(3);
            savedPlayer = system->current_player_index;
            system->current_player_index = i;
            HuAudFXPlay(885);
            HuPrcChildLink(HuPrcCurrentGet(), mb6ev_ItemMoveCreate(-1, mb6_itemPlayerPos[system->current_player_index].x, mb6_itemPlayerPos[system->current_player_index].y, mb6_itemPos[system->current_player_index].x, mb6_itemPos[system->current_player_index].y, 30));
            HuPrcChildWatch();
            HuPrcSleep(20);
            for (j = 1; j < 10; j++) {
                MBStatusItemTPLvlSet(i, 255 - j * 25);
                MBStatusItemOfsApply(i, 0.0f, 2.0f);
                HuPrcVSleep();
            }
            MBStatusItemTPLvlSet(i, 0);
            gPlayers[i].item = ITEM_NONE;
            system->current_player_index = savedPlayer;
            MBCameraFocusModeSet(1);
            break;
        }
    }
    if (mbBoardData.starModeF != 0) {
        mb6ev_FakeStarVanish();
        HuPrcSleep(30);
    }
    MBPlayerVibrate(0, 4);
    MBPlayerVibrate(1, 4);
    MBPlayerVibrate(2, 4);
    MBPlayerVibrate(3, 4);
    HuAudFXPlay(876);
    obj = MBModelCreate(111, NULL);
    HuVecCopy3F(&obj->coords, &mbStarGuideObj->coords);
    obj->coords.z += 20.0f;
    obj->coords.y += 30.0f;
    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    MBKSuitDispOn();
    MBModelDispOff(mbStarGuideObj);
    for (; scale >= 1.0f; scale -= 1.0) {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    MBModelKill(obj);
    MBMasuLinkFind(mb6_starEventSpaces[system->current_star_space], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    space = GetSpaceData(mb6_starEventSpaces[system->current_star_space]);
    MBVecDirGet(&player->player_obj->coords, &space->coords, &rot);
    MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    MBKSuitMotionSet(0, 2);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 10);
    HuPrcSleep(10);
    MBKSuitMotionSet(-1, 2);
    if (MBStatusItemDispGet(0)) {
        MBStatusDispMoveSet(25);
        while (MBStatusMoveCheck()) {
            HuPrcVSleep();
        }
        MBStatusItemDispSetAll(0);
        MBStatusDispMoveSet(26);
        while (MBStatusMoveCheck()) {
            HuPrcVSleep();
        }
    }
    MBVecForwardSet(&rot);
    MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(30);
    HuAudFXPlay(291);
    MBDlgWinExec(mb6_koopaFaces[system->current_board_index], mb6_koopaMessages[system->current_board_index] + 1);
    MBKSuitMotionSet(-1, 2);
    HuPrcVSleep();
    MBDiceNumSet(system->current_player_index, 3);
}

// Bowser disappears in smoke.
void mb6ev_KoopaVanish(void) {
    Object *smoke;
    f32 scale;
    f32 angle;

    HuAudSeqFadeOut(60);
    HuAudFXPlay(0x36C);
    smoke = MBModelCreate(0x6F, NULL);
    HuVecCopy3F(&smoke->coords, &mbKSuitModel->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBCameraFocusModeSet(3);
    MBKSuitKill();

    for (; scale >= 1.0f; scale -= 1.0) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(smoke);
    PlayMusic(MBBoardMusicNoGet());
    MBDlgResultWinExec(mb6_koopaMessages[GwSystem.current_board_index] + 8);
    mbBoardData.koopaTalkF = 0;
}

// Bowser takes the coins of the players on his space.
void mb6ev_KSuitCoinSteal(void) {
    GW_SYSTEM *system;
    s8 players[MAX_PLAYERS];
    Vec rot;
    char names[4][4];
    GW_PLAYER *player;
    s32 playerNo;
    s32 count;
    s32 i;
    s32 total;
    s32 max;
    s32 richest;
    s32 diceShown;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    system = &GwSystem;
    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (MBMasuLinkMasuIdGet(gPlayers[playerNo].cur_chain_index, gPlayers[playerNo].cur_space_index) == MBMasuLinkMasuIdGet(gPlayers[i].cur_chain_index, gPlayers[i].cur_space_index)) {
            players[count] = i;
            count++;
            MBPlayerVibrate(i, 4);
        }
    }
    if (count == 0) {
        return;
    }
    diceShown = MBDiceNumberKill(playerNo);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&rot);
    MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(291);
    total = 0;
    for (i = 0; i < count; i++) {
        total += gPlayers[players[i]].coins;
    }
    if (total == 0) {
        if (count == 1) {
            names[0][0] = 24;
            names[0][1] = gPlayers[players[0]].character;
            names[0][2] = 0;
            MBDlgWinInsertCreate(mb6_koopaFaces[system->current_board_index], mb6_koopaMessages[system->current_board_index] + 6, (s32)names[0], 0, 0, 0, 0);
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
            MBDlgWinExec(mb6_koopaFaces[system->current_board_index], mb6_koopaMessages[system->current_board_index] + 7);
        }
    } else {
        names[0][0] = names[1][0] = names[2][0] = names[3][0] = 0;
        for (i = 0; i < count; i++) {
            names[i][0] = 24;
            names[i][1] = gPlayers[players[i]].character;
            names[i][2] = 0;
        }
        MBDlgWinInsertCreate(mb6_koopaFaces[system->current_board_index], mb6_koopaMessages[system->current_board_index] + 1 + count, (s32)names[0], (s32)names[1], (s32)names[2], (s32)names[3], 0);
        MBDlgWinPromptWait();
        if (system->current_board_index == 4) {
            MBDlgWinPromptWait();
        }
        MBDlgWinClose();
        MBDlgWinKill();
        richest = -1;
        max = 0;
        for (i = 0; i < count; i++) {
            if (max < gPlayers[players[i]].coins) {
                richest = players[i];
                max = gPlayers[players[i]].coins;
            }
        }
        for (i = 0; i < count; i++) {
            if (gPlayers[players[i]].coins >= 5) {
                CharFXPlayPlayer(252, players[i]);
            }
            MBPlayerVibrate(players[i], 3);
            MBCoinChangeStatusCreate(players[i], -gPlayers[players[i]].coins);
            if (richest == players[i]) {
                MBCoinTakeCreateSound(richest, -gPlayers[richest].coins, 1);
            } else {
                MBCoinTakeCreateSound(players[i], -gPlayers[players[i]].coins, 0);
            }
        }
        MBKSuitMotionSet(5, 2);
        HuPrcSleep(30);
    }
    if (diceShown != 0) {
        MBDiceNumberDisp(GwSystem.current_player_index);
    }
    MBKSuitMotionSet(0, 2);
}

// Unused in the game: the player gets a random item, or nothing.
void mb6ev_ItemMasuEvent(void) {
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 result;

    result = MBRand(6.0f);
    if (result >= 5) {
        result = -1;
    }
    if (result != -1) {
        group = SprCreate(1, 5);
        data = DataRead(mbItemIconFileTbl[mgItemTbl[result]]);
        anim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, 0, anim, 0);
        SprPrioSet(group, 0, 10);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_STOP);
        SprAttrSet(group, 0, HUSPR_ATTR_XLU);
        SprPosSet(group, 0, 160, 90);
        HuSprAlphaSet(group, 0, 0);
        for (i = 0; i < 10; i++) {
            HuSprAlphaSet(group, 0, i * 25);
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 256);
        MBPlayerMotionSet(CUR_PLAYER, 5, 0);
        HuPrcSleep(50);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        HuPrcSleep(10);
        SprAnimKill(anim);
        SprKill(group);
        gPlayers[GwSystem.current_player_index].item = mgItemTbl[result];
    } else {
        MBPlayerMotionSet(CUR_PLAYER, 3, 0);
        HuPrcSleep(50);
    }
}

// Warp pipe: the player comes out somewhere else.
void mb6ev_WarpPipeEvent(s32 from, s32 warp) {
    struct {
        Vec front;
        Vec pos;
        char name[0]; /* the original leaves no room for the name */
    } work;
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    GW_SYSTEM *system = &GwSystem;
    MBVibrateWork *vibrate;
    SpaceData *space;
    SpaceData *exit;
    Object *pipe;
    s32 to;
    f32 zoom;
    f32 speed;

    work.name[0] = 24;
    work.name[1] = gPlayers[system->current_player_index].character;
    work.name[2] = 0;
    MBWinInsertOpen(0x356, work.name, 0, 0, 0, 0);
    MBWinTextWait(system->current_player_index);
    MBWinCloseKill();
    pipe = MBModelCreate(mb6_pipeModels[mb6_pipeKinds[warp]], NULL);
    Hu3DModelAttrChange(pipe->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
    Hu3DModelRemakeStatic(pipe->omObj1->model[0]);
    space = GetSpaceData(mb6_pipeSpaces[warp]);
    HuVecCopy3F(&pipe->coords, &space->coords);
    MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
    HuVecCopy3F(&work.pos, &space->coords);
    work.pos.y += (mb6_pipeKinds[warp] * 10.0f + 40.0f) / 2.0f;
    MBPlayerPosMoveCreate(&player->player_obj->coords, &work.pos, &player->player_obj->coords, 20);
    player->player_obj->velocity.y = 5.5f;
    player->player_obj->velocity.z = -0.5f;
    MBPlayerMotionSet(CUR_PLAYER, 2, 0);
    CharFXPlayPlayer(0x42, system->current_player_index);
    HuPrcSleep(20);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    player->player_obj->flags |= 1;
    MBCameraFocusModeSet(0);
    HuAudFXPlay(0x408);
    MBVecForwardSet(&work.front);
    MBVecTurnCreate(&player->player_obj->rot, &work.front, &player->player_obj->rot, 10);
    work.pos.y = 0.0f;
    MBPlayerPosMoveCreate(&player->player_obj->coords, &work.pos, &player->player_obj->coords, 20);
    vibrate = MBPlayerVibrateObjCreate(system->current_player_index, 2, 5);
    HuPrcSleep(20);
    MBPlayerVibrateObjKill(vibrate);
    player->player_obj->flags &= ~2;
    MBModelDispOff(player->player_obj);
    do {
        to = MBRand(5.0f);
    } while (to == from);
    MBMasuLinkFind(mb6_pipeTargetSpaces[to], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    InitFadeOut(6, 16);
    HuPrcSleep(16);
    MBModelKill(pipe);
    space = GetSpaceData(mb6_pipeSpaces[to]);
    exit = GetSpaceData(mb6_pipeTargetSpaces[to]);
    HuVecCopy3F(&player->player_obj->coords, &space->coords);
    player->player_obj->coords.y += (mb6_pipeKinds[to] * 10.0f + 40.0f) / 2.0f;
    MBVecForwardSet(&player->player_obj->rot);
    pipe = MBModelCreate(mb6_pipeModels[mb6_pipeKinds[to]], NULL);
    Hu3DModelAttrChange(pipe->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
    Hu3DModelRemakeStatic(pipe->omObj1->model[0]);
    HuVecCopy3F(&pipe->coords, &space->coords);
    MBBackDecodeStop();
    MBBackDecodeStart();
    speed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    zoom = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos3DSet(&player->player_obj->coords);
    HuPrcVSleep();
    MBCameraScrollDivSet(zoom);
    MBCameraSpeedSet(speed);
    MBPlayerPosFixSet(0, 1);
    MBPlayerPosFixSet(1, 1);
    MBPlayerPosFixSet(2, 1);
    MBPlayerPosFixSet(3, 1);
    HuVecCopy3F(&player->player_obj->coords, &space->coords);
    InitFadeIn(6, 16);
    HuPrcSleep(16);
    player->player_obj->flags |= 2;
    MBModelDispOn(player->player_obj);
    HuAudFXPlay(0x408);
    HuVecCopy3F(&work.pos, &space->coords);
    work.pos.y += (mb6_pipeKinds[to] * 10.0f + 40.0f) / 2.0f;
    MBPlayerPosMoveCreate(&player->player_obj->coords, &work.pos, &player->player_obj->coords, 20);
    vibrate = MBPlayerVibrateObjCreate(system->current_player_index, 2, 5);
    HuPrcSleep(20);
    MBPlayerVibrateObjKill(vibrate);
    player->player_obj->flags &= ~1;
    MBModelKill(pipe);
    MBCameraFocusModeSet(1);
    MBVecDirGet(&space->coords, &exit->coords, &player->player_obj->rot);
    HuVecCopy3F(&work.pos, &exit->coords);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &work.pos, &player->player_obj->coords, 20);
    player->player_obj->velocity.y = 5.5f;
    player->player_obj->velocity.z = -0.5f;
    MBPlayerMotionSet(CUR_PLAYER, 2, 0);
    CharFXPlayPlayer(0x42, system->current_player_index);
    HuPrcSleep(20);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcSleep(5);
    omDelPrcObj(NULL);
}

// Warp pipe 1.
void mb6ev_WarpPipe1(void) {
    mb6ev_WarpPipeEvent(0, 0);
}

// Warp pipe 2.
void mb6ev_WarpPipe2(void) {
    mb6ev_WarpPipeEvent(1, 1);
}

// Warp pipe 3.
void mb6ev_WarpPipe3(void) {
    mb6ev_WarpPipeEvent(2, 2);
}

// Warp pipe 4.
void mb6ev_WarpPipe4(void) {
    mb6ev_WarpPipeEvent(4, 4);
}

// Warp pipe 5.
void mb6ev_WarpPipe5(void) {
    mb6ev_WarpPipeEvent(-1, 5);
}

// Warp pipe 6.
void mb6ev_WarpPipe6(void) {
    mb6ev_WarpPipeEvent(-1, 6);
}

// Warp pipe 7.
void mb6ev_WarpPipe7(void) {
    mb6ev_WarpPipeEvent(-1, 7);
}

// One rocket of the fireworks before the parade.
void mb6ev_FireworkMain(void) {
    FireworkWork *work = HuPrcCurrentGet()->user_data;
    Vec coords[5] = { { -50.0f, 200.0f, -40.0f }, { 0.0f, 200.0f, -20.0f }, { 50.0f, 200.0f, 0.0f }, { -30.0f, 200.0f, -10.0f }, { 30.0f, 200.0f, -30.0f } };
    Vec scales[5] = { { 20.0f, 20.0f, 20.0f }, { 10.0f, 10.0f, 10.0f }, { 20.0f, 20.0f, 20.0f }, { 15.0f, 15.0f, 15.0f }, { 10.0f, 10.0f, 10.0f } };
    u8 models[6] = { 0x9C, 0x9D, 0x9E, 0x9C, 0x9D, 0x9E };
    Object *obj;
    s32 index;

    HuAudFXPlay(0x409);
    index = work->index;
    obj = MBModelCreate(models[index], NULL);
    HuVecCopy3F(&obj->coords, &coords[index]);
    HuVecCopy3F(&obj->scale, &scales[index]);
    HuPrcSleep(30);
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Fireworks and a picture announce the parade.
void mb6ev_FireworksShow(void) {
    s16 group;
    s16 anim;
    void *data;
    Process *process;
    FireworkWork *work;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(0xA0220);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 16);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(group, 0, 160, 120);
    for (i = 0; i < 5; i++) {
        process = omAddPrcObj(mb6ev_FireworkMain, 0x4800, 0, 0x40);
        work = process->user_data = HuMemMemoryAlloc(process->heap, sizeof(FireworkWork));
        work->index = i;
        HuPrcSleep(5);
    }
    HuPrcSleep(20);
    SprKill(group);
    SprAnimKill(anim);
}

// Fills the way of the parade with its start.
void mb6ev_ParadePosInit(void) {
    s32 i;

    mb6_paradeHistoryNo = 0;
    for (i = 0; i < 128; i++) {
        mb6_paradePosHistory[i].x = mb6_paradeObjs[0]->coords.x;
        mb6_paradePosHistory[i].y = mb6_paradeObjs[0]->coords.y;
        mb6_paradePosHistory[i].z = mb6_paradeObjs[0]->coords.z;
        mb6_paradeRotHistory[i].x = mb6_paradeObjs[0]->rot.x;
        mb6_paradeRotHistory[i].y = mb6_paradeObjs[0]->rot.y;
        mb6_paradeRotHistory[i].z = mb6_paradeObjs[0]->rot.z;
    }
}

// Stores the way of the first Koopa; the others follow it.
void mb6ev_ParadePosAdd(void) {
    s32 i;
    s32 index;

    mb6_paradePosHistory[mb6_paradeHistoryNo].x = mb6_paradeObjs[0]->coords.x;
    mb6_paradePosHistory[mb6_paradeHistoryNo].y = mb6_paradeObjs[0]->coords.y;
    mb6_paradePosHistory[mb6_paradeHistoryNo].z = mb6_paradeObjs[0]->coords.z;
    mb6_paradeRotHistory[mb6_paradeHistoryNo].x = mb6_paradeObjs[0]->rot.x;
    mb6_paradeRotHistory[mb6_paradeHistoryNo].y = mb6_paradeObjs[0]->rot.y;
    mb6_paradeRotHistory[mb6_paradeHistoryNo].z = mb6_paradeObjs[0]->rot.z;
    if (++mb6_paradeHistoryNo >= 128) {
        mb6_paradeHistoryNo = 0;
    }
    for (i = 1; i < 7; i++) {
        if (mbBoardData.data[4] == 2) {
            index = mb6_paradeHistoryNo - mb6_paradeDelays2[i];
        } else {
            index = mb6_paradeHistoryNo - mb6_paradeDelays[i];
        }
        if (index < 0) {
            index += 128;
        }
        HuVecCopy3F(&mb6_paradeObjs[i]->coords, &mb6_paradePosHistory[index]);
        HuVecCopy3F(&mb6_paradeObjs[i]->rot, &mb6_paradeRotHistory[index]);
    }
}

// Puts the parade on a space.
void mb6ev_ParadePosSet(s16 spaceNo) {
    SpaceData *space = GetSpaceData(spaceNo);
    s32 i;
    Object *obj;

    for (i = 0; i < 7; i++) {
        obj = mb6_paradeObjs[i];
        MBVecAngleGet(&obj->rot);
        HuVecCopy3F(&obj->coords, &space->coords);
    }
    mb6ev_ParadePosInit();
}

// The parade walks to a space while a player runs ahead.
void mb6ev_ParadePlayerMove(s16 fromNo, s16 toNo, f32 speed, s32 isLast, s32 playerNo, s32 place) {
    Vec rot;
    SpaceData *from;
    SpaceData *to;
    Object *obj;
    Process *process;
    f32 angle;

    from = GetSpaceData(fromNo);
    to = GetSpaceData(toNo);
    MBVecDirGet(&from->coords, &to->coords, &rot);
    angle = MBVecAngleGet(&rot);
    if ((angle >= 70.0f && angle <= 110.0f) || (angle >= 250.0f && angle <= 290.0f)) {
        speed /= 1.3f;
    }
    obj = gPlayers[playerNo].player_obj;
    HuVecCopy3F(&mb6_paradePlayerPos[playerNo], &to->coords);
    mb6_paradePlayerPos[playerNo].x += mb6_paradePlayerOfs[place].x;
    mb6_paradePlayerPos[playerNo].z += mb6_paradePlayerOfs[place].z;
    if (isLast) {
        process = MBPosStepCreate(&obj->coords, &mb6_paradePlayerPos[playerNo], &obj->coords, speed);
    } else {
        process = MBPosStepEndCreate(&obj->coords, &mb6_paradePlayerPos[playerNo], &obj->coords, speed);
    }
    HuPrcChildLink(HuPrcCurrentGet(), process);
    MBVecDirGet(&from->coords, &to->coords, &mb6_paradePlayerDirs[playerNo]);
    MBVecTurnCreate(&obj->rot, &mb6_paradePlayerDirs[playerNo], &obj->rot, 5);
}

// The parade walks to a space.
void mb6ev_ParadeMove(s16 fromNo, s16 toNo, f32 speed, s32 isLast) {
    Vec rot;
    SpaceData *from;
    SpaceData *to;
    Object *obj;
    Process *process;
    f32 angle;
    s32 i;

    from = GetSpaceData(fromNo);
    to = GetSpaceData(toNo);
    MBVecDirGet(&from->coords, &to->coords, &rot);
    angle = MBVecAngleGet(&rot);
    if ((angle >= 70.0f && angle <= 110.0f) || (angle >= 250.0f && angle <= 290.0f)) {
        speed /= 1.3f;
    }
    for (i = 0; i < 1; i++) {
        obj = mb6_paradeObjs[i];
        HuVecCopy3F(&mb6_paradePos[i], &to->coords);
        if (isLast) {
            process = MBPosStepCreate(&obj->coords, &mb6_paradePos[i], &obj->coords, speed);
        } else {
            process = MBPosStepEndCreate(&obj->coords, &mb6_paradePos[i], &obj->coords, speed);
        }
        if (i == 0) {
            HuPrcChildLink(HuPrcCurrentGet(), process);
        }
        MBVecDirGet(&from->coords, &to->coords, &mb6_paradeDirs[i]);
        MBVecTurnCreate(&obj->rot, &mb6_paradeDirs[i], &obj->rot, 5);
    }
}

// The camera follows the parade.
void mb6ev_ParadeCameraMain(void) {
    Vec center;
    s32 i;

    while (TRUE) {
        HuVecCopyXYZ(&center, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < 1; i++) {
            HuVecAdd(&center, &center, &mb6_paradeObjs[i]->coords);
        }
        center.x /= 1.0f;
        center.y /= 1.0f;
        center.z /= 1.0f;
        MBCameraPos3DSet(&center);
        HuPrcVSleep();
    }
}

// Coins fly away from a player.
void mb6ev_PlayerCoinLossMain(void) {
    PlayerEffectWork *work = HuPrcCurrentGet()->user_data;
    Object *objs[2];
    Vec pos[2];
    f32 speeds[2] = { -1.0f, 1.0f };
    GW_PLAYER *player;
    s32 i;
    s32 time;

    player = BoardPlayerGet(work->playerNo);
    for (i = 0; i < 2; i++) {
        objs[i] = MBModelLinkCreate(mb6_bankCoin);
        HuVecCopyXYZ(&objs[i]->scale, 0.25f, 0.25f, 0.25f);
        HuVecCopy3F(&pos[i], &player->player_obj->coords);
        pos[i].y += 12.0f;
        HuVecCopy3F(&objs[i]->coords, &pos[i]);
        MBModelCameraFace(objs[i]);
        objs[i]->omObj1->rot.x += 90.0f;
        objs[i]->omObj1->rot.y += MBRand(360.0f);
        objs[i]->velocity.y = 5.0f;
        objs[i]->velocity.z = -0.4f;
        objs[i]->flags |= 4;
    }
    for (time = 0; time < 20; time++) {
        for (i = 0; i < 2; i++) {
            pos[i].x += speeds[i];
            HuVecCopy3F(&objs[i]->coords, &pos[i]);
            objs[i]->omObj1->rot.y += 20.0f;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        MBModelKill(objs[i]);
    }
    omDelPrcObj(NULL);
}

// Starts the coins that fly away from a player.
void mb6ev_PlayerCoinLossStart(s32 playerNo) {
    Process *process;
    PlayerEffectWork *work;

    process = omAddPrcObj(mb6ev_PlayerCoinLossMain, 0x4800, 0, 0x40);
    work = process->user_data = HuMemMemoryAlloc(process->heap, sizeof(PlayerEffectWork));
    work->playerNo = playerNo;
}

// A player runs from the parade.
void mb6ev_ParadePlayerRun(void) {
    RunnerWork *work = HuPrcCurrentGet()->user_data;
    s32 playerNo = work->playerNo;
    GW_PLAYER *player = BoardPlayerGet(playerNo);
    Object *obj = player->player_obj;
    s32 route = work->route;
    s32 section = work->section;
    s32 place = work->place;
    s16 *path = work->path;
    Process *process;
    Object *chaser;
    Vec pos;

    while (mb6_paradeLeader == NULL) {
        HuPrcVSleep();
    }
    chaser = mb6_paradeLeader;
    process = HuPrcCurrentGet();
    while (TRUE) {
        if (HuVecDistance(&GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index))->coords, &chaser->coords) < 20.0f) {
            break;
        }
        MBVecDirGet(&obj->coords, &chaser->coords, &obj->rot);
        HuPrcVSleep();
    }
    MBPlayerVibrateObjKill(mb6_paradeVibrations[playerNo]);
    mb6_paradeVibrations[playerNo] = MBPlayerVibrateObjCreate(playerNo, 3, 5);
    CharFXPlayPlayer(0x111, playerNo);
    MBMotionSet(obj, 2, 2);
    while (section < 3) {
        while (path[1] != -1) {
            switch (GetSpaceData(path[1])->space_type) {
                case SPACE_BLUE:
                case SPACE_RED:
                case SPACE_HAPPENING:
                case SPACE_CHANCE_TIME:
                case SPACE_ITEM:
                case SPACE_BANK:
                case SPACE_BATTLE:
                case SPACE_BOWSER:
                    mb6_paradeHitCounts[playerNo]++;
                    mb6ev_PlayerCoinLossStart(playerNo);
                    break;
            }
            mb6ev_ParadePlayerMove(path[0], path[1], 2.0f, 1, playerNo, place);
            HuPrcChildWatch();
            path++;
        }
        path = mb6_paradePaths[route][++section];
        if (path == mb6_paradeLastPath) {
            break;
        }
    }
    mb6ev_PlayerCoinLossStart(playerNo);
    mb6_paradeHitCounts[playerNo]++;
    HuVecCopy3F(&pos, &GetSpaceData(0x80)->coords);
    pos.x += mb6_paradePlayerOfs[place].x;
    pos.z += mb6_paradePlayerOfs[place].z;
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(process, MBPosStepCreate(&obj->coords, &pos, &obj->coords, 2.0f));
    HuPrcChildWatch();
    MBVecForwardSet(&pos);
    MBVecTurnCreate(&obj->rot, &pos, &obj->rot, 5);
    MBMotionSet(obj, 4, 2);
    CharFXPlayPlayer(0xFC, playerNo);
    MBMasuLinkFind(0x80, &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    omDelPrcObj(NULL);
}

// The Bowser parade drives the players away.
void mb6ev_ParadeEvent(void) {
    Object *objs[2];
    u8 order[16];
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    SpaceData *from;
    SpaceData *to;
    Process *process;
    RunnerWork *work;
    s16 *path;
    s32 route;
    s32 section;
    s32 count;
    s32 weight;
    s32 best;
    s32 most;
    s32 i;
    f32 zoom;
    f32 speed;
    Process *camera;

    if (--mbBoardData.data[0] == 0) {
        mbBoardData.data[0] = 5;
        if (mbBoardData.data[1] == 0) {
            route = 0;
        } else if (mbBoardData.data[1] == 1) {
            if (mbBoardData.data[2] == 0) {
                route = 1;
            } else {
                route = 2;
            }
        } else {
            if (mbBoardData.data[3] == 0) {
                route = 3;
            } else {
                route = 4;
            }
        }
        mb6_paradeLeader = NULL;
        count = 0;
        for (section = 0; section < 3; section++) {
            path = mb6_paradePaths[route][section];
            if (path == NULL) {
                break;
            }
            do {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    mb6_paradeHitCounts[i] = 0;
                    player = BoardPlayerGet(i);
                    if (*path == MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index)) {
                        process = omAddPrcObj(mb6ev_ParadePlayerRun, 0x4800, 0, 0x40);
                        work = process->user_data = HuMemMemoryAlloc(process->heap, sizeof(RunnerWork));
                        work->playerNo = i;
                        work->route = route;
                        work->section = section;
                        work->place = count;
                        work->path = path;
                        count++;
                    }
                }
                path++;
            } while (*path != -1);
        }
        for (i = 0; i < MAX_PLAYERS; i++) {
            MBPlayerPosFixSet(i, 1);
        }
        MBCameraFocusModeSet(0);
        MBBackDecodeStop();
        MBBackDecodeStart();
        speed = MBCameraSpeedGet();
        MBCameraSpeedSet(-1.0f);
        zoom = MBCameraScrollDivGet();
        MBCameraScrollDivSet(1.0f);
        MBBackDecodeFast();
        MBCameraPos3DSet(&GetSpaceData(0x73)->coords);
        HuPrcVSleep();
        MBCameraScrollDivSet(zoom);
        MBCameraSpeedSet(speed);
        InitFadeOut(255, 1);
        HuPrcSleep(2);
        MBScissorFullSet();
        HuAudSeqFadeOut(32);
        MBStatusHideAll();
        InitFadeIn(3, 16);
        HuPrcSleep(16);
        HuAudFXPlay(0x40F);
        MBBackAnimOff();
        MBPlayerVibrate(0, 3);
        MBPlayerVibrate(1, 3);
        MBPlayerVibrate(2, 3);
        MBPlayerVibrate(3, 3);
        mb6ev_FireworksShow();
        MBBackAnimOn();
        if (count == 0) {
            if (system->total_turns == system->current_turn) {
                MBDlgWinExecAny(CHAR_BABY_BOWSER, 0x507);
            } else {
                MBDlgWinExecAny(CHAR_BABY_BOWSER, 0x506);
            }
        } else {
            MBDlgWinExecAny(CHAR_BABY_BOWSER, 0x503);
            PlayMusic(62);
            HuPrcVSleep();
            from = GetSpaceData(0x92);
            to = GetSpaceData(0x82);
            mb6_paradeObjs[0] = mb6_paradeLeader = MBModelCreate(0x7B, mb6_paradeLeaderMotions);
            HuVecCopyXYZ(&mb6_paradeObjs[0]->scale, 1.2f, 1.2f, 1.2f);
            MBMotionSet(mb6_paradeObjs[0], 1, 2);
            MBModelTempAllocFree(mb6_paradeObjs[0]);
            MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[0]->rot);
            mb6_paradeObjs[0]->flags |= 1;
            if (++mbBoardData.data[4] >= 4) {
                mbBoardData.data[4] = 0;
            }
            switch (mbBoardData.data[4]) {
                case 1:
                    MBArrayShuffle(order, 5);
                    for (i = 1; i < 7; i++) {
                        if (i == 6) {
                            mb6_paradeObjs[i] = MBModelLinkCreate(mb6_paradeObjs[0]);
                            MBMotionSet(mb6_paradeObjs[i], 1, 2);
                            mb6_paradeObjs[i]->flags |= 1;
                        } else {
                            mb6_paradeObjs[i] = MBModelCreate(mb6_paradeModels1[order[i - 1]], NULL);
                            MBModelTempAllocFree(mb6_paradeObjs[i]);
                        }
                        MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[i]->rot);
                    }
                    break;
                case 2:
                    MBArrayShuffle(order, 5);
                    mb6_paradeObjs[1] = MBModelCreate(mb6_paradeModels1[order[0]], NULL);
                    MBModelTempAllocFree(mb6_paradeObjs[1]);
                    MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[1]->rot);
                    for (i = 2; i < 6; i++) {
                        mb6_paradeObjs[i] = MBModelCreate(mb6_paradeModels2[i], NULL);
                        MBModelTempAllocFree(mb6_paradeObjs[i]);
                        MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[i]->rot);
                        if (i == 4) {
                            Hu3DMotionTimeSet(mb6_paradeObjs[i]->omObj1->model[0], 15.0f);
                        }
                    }
                    mb6_paradeObjs[i] = MBModelLinkCreate(mb6_paradeObjs[0]);
                    MBMotionSet(mb6_paradeObjs[i], 1, 2);
                    mb6_paradeObjs[i]->flags |= 1;
                    MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[i]->rot);
                    break;
                case 0:
                    MBArrayShuffle(order, 5);
                    for (i = 1; i < 3; i++) {
                        mb6_paradeObjs[i] = MBModelCreate(mb6_paradeModels3[i], NULL);
                        MBModelTempAllocFree(mb6_paradeObjs[i]);
                        MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[i]->rot);
                    }
                    for (; i < 7; i++) {
                        if (i == 6) {
                            mb6_paradeObjs[i] = MBModelLinkCreate(mb6_paradeObjs[0]);
                            MBMotionSet(mb6_paradeObjs[i], 1, 2);
                            mb6_paradeObjs[i]->flags |= 1;
                        } else {
                            mb6_paradeObjs[i] = MBModelCreate(mb6_paradeModels1[order[i - 1]], NULL);
                            MBModelTempAllocFree(mb6_paradeObjs[i]);
                        }
                        MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[i]->rot);
                    }
                    break;
                case 3:
                    weight = 5;
                    for (i = 1; i < 7; i++) {
                        if (i == 6) {
                            mb6_paradeObjs[i] = MBModelLinkCreate(mb6_paradeObjs[0]);
                            MBMotionSet(mb6_paradeObjs[i], 1, 2);
                            mb6_paradeObjs[i]->flags |= 1;
                        } else {
                            mb6_paradeObjs[i] = MBModelCreate(0x99, NULL);
                            MBModelTempAllocFree(mb6_paradeObjs[i]);
                            Hu3DMotionTimeSet(mb6_paradeObjs[i]->omObj1->model[0], weight * 15.0f);
                            weight--;
                        }
                        MBVecDirGet(&from->coords, &to->coords, &mb6_paradeObjs[i]->rot);
                    }
                    break;
            }
            mb6ev_ParadePosSet(0x92);
            from = GetSpaceData(0x91);
            objs[0] = MBModelCreate(0x8E, NULL);
            Hu3DModelAttrChange(objs[0]->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
            Hu3DModelRemakeStatic(objs[0]->omObj1->model[0]);
            HuVecCopy3F(&objs[0]->coords, &from->coords);
            from = GetSpaceData(0x68);
            objs[1] = MBModelCreate(0x8F, NULL);
            Hu3DModelAttrChange(objs[1]->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
            Hu3DModelRemakeStatic(objs[1]->omObj1->model[0]);
            HuVecCopy3F(&objs[1]->coords, &from->coords);
            mb6_paradeVibrations[0] = MBPlayerVibrateObjCreate(0, 2, 5);
            mb6_paradeVibrations[1] = MBPlayerVibrateObjCreate(1, 2, 5);
            mb6_paradeVibrations[2] = MBPlayerVibrateObjCreate(2, 2, 5);
            mb6_paradeVibrations[3] = MBPlayerVibrateObjCreate(3, 2, 5);
            mb6ev_ParadeMove(0x92, 0x82, 2.0f, 0);
            while (HuPrcCurrentGet()->oldest_child != NULL) {
                mb6ev_ParadePosAdd();
                HuPrcVSleep();
            }
            mb6_paradeObjs[0]->flags &= ~1;
            MBCameraSpeedSet(3.0f);
            camera = omAddPrcObj(mb6ev_ParadeCameraMain, 0x1005, 0, 0);
            for (section = 0; section < 3; section++) {
                if (section == 1) {
                    mb6_paradeObjs[6]->flags &= ~1;
                }
                path = mb6_paradePaths[route][section];
                if (path == NULL) {
                    break;
                }
                do {
                    mb6ev_ParadeMove(path[0], path[1], 2.0f, 0);
                    while (HuPrcCurrentGet()->oldest_child != NULL) {
                        mb6ev_ParadePosAdd();
                        HuPrcVSleep();
                    }
                    HuPrcVSleep();
                    path++;
                    if (*path == 0) {
                        omDelPrcObj(camera);
                        MBCameraPos3DSet(&GetSpaceData(0x80)->coords);
                    }
                } while (path[1] != -1);
            }
            HuAudSeqFadeOut(196);
            for (i = 0; i < 98; i++) {
                mb6ev_ParadePosAdd();
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(mb6_paradeVibrations[0]);
            MBPlayerVibrateObjKill(mb6_paradeVibrations[1]);
            MBPlayerVibrateObjKill(mb6_paradeVibrations[2]);
            MBPlayerVibrateObjKill(mb6_paradeVibrations[3]);
            best = -1;
            most = 0;
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (mb6_paradeHitCounts[i] != 0) {
                    if (mb6_paradeHitCounts[i] * 2 > gPlayers[i].coins) {
                        if (most < gPlayers[i].coins) {
                            best = i;
                            most = gPlayers[i].coins;
                        }
                    } else if (most < mb6_paradeHitCounts[i] * 2) {
                        best = i;
                        most = mb6_paradeHitCounts[i] * 2;
                    }
                }
            }
            MBStatusShowAll();
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (mb6_paradeHitCounts[i] != 0) {
                    if (mb6_paradeHitCounts[i] * 2 > gPlayers[i].coins) {
                        MBCoinChangeStatusCreate(i, -gPlayers[i].coins);
                        if (best == i) {
                            MBCoinTakeCreateSound(i, -gPlayers[i].coins, 1);
                        } else {
                            MBCoinTakeCreateSound(i, -gPlayers[i].coins, 0);
                        }
                    } else {
                        MBCoinChangeStatusCreate(i, -mb6_paradeHitCounts[i] * 2);
                        if (best == i) {
                            MBCoinTakeCreateSound(i, -mb6_paradeHitCounts[i] * 2, 1);
                        } else {
                            MBCoinTakeCreateSound(i, -mb6_paradeHitCounts[i] * 2, 0);
                        }
                    }
                }
            }
            HuPrcSleep(30);
            if (system->total_turns == system->current_turn) {
                MBDlgWinExecAny(CHAR_BABY_BOWSER, 0x505);
            } else {
                MBDlgWinExecAny(CHAR_BABY_BOWSER, 0x504);
            }
            MBModelKill(objs[0]);
            MBModelKill(objs[1]);
            for (i = 0; i < 7; i++) {
                MBModelKill(mb6_paradeObjs[i]);
            }
        }
        HuSndSeFadeOutAll(30);
        InitFadeOut(3, 16);
        HuPrcSleep(16);
        MBStatusShowAll();
        for (i = 0; i < MAX_PLAYERS; i++) {
            MBMotionSet(gPlayers[i].player_obj, -1, 2);
        }
        MBScissorClosedSet();
        InitFadeIn(255, 1);
        HuPrcSleep(2);
        MBCameraSpeedSet(-1.0f);
        MBCameraFocusModeSet(1);
        HuPrcSleep(5);
        PlayMusic(13);
    }
    MBStatusShowAll();
}

// Asks if the player wants to change the route of the parade; a computer player decides with a tree.
s32 mb6ev_ComArrowSignChoice(s32 arrow) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                switch (arrow) {
                    case 0:
                        steps = MBComTreeExec(mb6_comArrowSignTree1) + 1;
                        break;
                    case 1:
                        steps = MBComTreeExec(mb6_comArrowSignTree2) + 1;
                        break;
                    case 2:
                    default:
                        steps = MBComTreeExec(mb6_comArrowSignTree3) + 1;
                        break;
                }
                keys[gPlayers[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(mbDlgWinId, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        HuWinAttrChange(mbDlgWinId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = A_BUTTON;
            }
            if (j == 0) {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
    }

    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Parade Planning Office: for 5 coins the player turns an arrow sign and so changes the route of the parade.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb6ev_ArrowSignEvent(s32 arrow) {
    char str[8];
    Vec rot;
    GW_SYSTEM *system = &GwSystem;
    MBArrowSel *menu;
    s32 steps;
    s32 direction;
    s32 i;

    if (system->current_player_index == 4) {
        if (arrow == 0) {
            mb6ev_Branch3();
        }
        omDelPrcObj(NULL);
        return;
    }
    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    MBPlayerTurnMasu(CUR_PLAYER, 8, mb6_arrowSignLookSpaces[arrow]);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
    HuPrcChildWatch();
    HuAudFXPlay(0x363);
    sprintf(str, "%d", mbBoardData.data[0]);
    if (system->current_turn == system->total_turns) {
        if (gPlayers[system->current_player_index].turn_status == 0) {
            MBDlgWinExec(CHAR_BABY_BOWSER, 0x20A);
        } else {
            MBDlgWinExec(CHAR_BABY_BOWSER, 0x20B);
        }
    } else if (gPlayers[system->current_player_index].coins < 5 && gPlayers[system->current_player_index].turn_status == 0) {
        MBDlgWinInsertCreate(CHAR_BABY_BOWSER, 0x206, (s32)str, 0, 0, 0, 0);
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
    } else {
retry:
        if (gPlayers[system->current_player_index].turn_status == 0) {
            MBDlgWinCreate(CHAR_BABY_BOWSER, 0x205);
        } else {
            MBDlgWinCreate(CHAR_BABY_BOWSER, 0x209);
        }
        i = mb6ev_ComArrowSignChoice(arrow);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (i) {
            case 0:
                if (gPlayers[system->current_player_index].turn_status == 0) {
                    MBCoinChangeCreate(system->current_player_index, -5);
                    MBCoinTakeCreate(system->current_player_index, -5);
                    HuPrcSleep(30);
                }
                if (arrow != 0) {
                    mbBoardData.data[arrow + 1] ^= 1;
                    rot.x = sindf(mb6_arrowSignAngles[arrow][mbBoardData.data[arrow + 1]]);
                    rot.z = cosdf(mb6_arrowSignAngles[arrow][mbBoardData.data[arrow + 1]]);
                } else {
                    MBDlgWinExec(CHAR_BABY_BOWSER, 0x208);
                    mb6_BranchHelpStart();
                    menu = sMBArrowSelSpacesCreate(system->current_player_index, mb6_paradeRouteSpaces, 1);
                    MBArrowSelStart(menu, system->current_player_index, 0);
                    if (MBPlayerComCheck(CUR_PLAYER) != 0) {
                        steps = MBRand(2.0f);
                        switch (mbBoardData.data[1]) {
                            case 0:
                                steps++;
                                break;
                            case 1:
                                if (steps == 1) {
                                    steps++;
                                }
                                break;
                            case 2:
                                break;
                        }
                        for (i = 0; i < steps; i++) {
                            MBArrowSelMesgSend(menu, MB_ARROW_NEXT);
                        }
                        MBArrowSelMesgSend(menu, MB_ARROW_CONFIRM);
                    }
                    direction = MBArrowSelWait(menu);
                    MBArrowSelKill(menu);
                    mb6_BranchHelpEnd();
                    mbBoardData.data[arrow + 1] = direction;
                    rot.x = sindf(mb6_arrowSignAngles[arrow][mbBoardData.data[arrow + 1]]);
                    rot.z = cosdf(mb6_arrowSignAngles[arrow][mbBoardData.data[arrow + 1]]);
                }
                MBPlayerVibrate(system->current_player_index, 2);
                MBVecTurnCreate(&mb6_arrowSigns[arrow]->rot, &rot, &mb6_arrowSigns[arrow]->rot, 20);
                HuAudFXPlay(0x404);
                HuPrcSleep(20);
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER, 0x207, (s32)str, 0, 0, 0, 0);
                break;
            case 2:
                mb6_MapView();
                goto retry;
            case 1:
            default:
                MBDlgWinInsertCreate(CHAR_BABY_BOWSER, 0x207, (s32)str, 0, 0, 0, 0);
                break;
        }
        MBDlgWinClose();
        MBDlgWinKill();
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
    if (arrow == 0) {
        mb6ev_Branch3();
    }
    omDelPrcObj(NULL);
}

// Arrow sign 1.
void mb6ev_ArrowSign1Event(void) {
    mb6ev_ArrowSignEvent(0);
}

// Arrow sign 2.
void mb6ev_ArrowSign2Event(void) {
    mb6ev_ArrowSignEvent(1);
}

// Arrow sign 3.
void mb6ev_ArrowSign3Event(void) {
    mb6ev_ArrowSignEvent(2);
}

// The player goes into the show.
void mb6ev_ShowEnterWalk(s32 no) {
    Vec rot;
    s16 *path = mb6_showEnterSpaces[no];
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    SpaceData *space;
    s32 i;

    MBVecForwardSet(&rot);
    MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    MBDlgWinExec(CHAR_METALLIC_BLOOPER, 0x354);
    MBPlayerMotionSet(CUR_PLAYER, 0, 2);
    while (path[0] != -1) {
        space = GetSpaceData(path[0]);
        MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
        if (path[1] == -1) {
            MBMasuLinkFind(0x59, &player->cur_chain_index, &player->cur_space_index);
            player->next_chain_index = player->cur_chain_index;
            player->next_space_index = player->cur_space_index + 1;
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (i != GwSystem.current_player_index) {
                    MBPlayerPosFixSet(i, 10);
                }
            }
        }
        path++;
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 10));
        HuPrcChildWatch();
    }
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    omDelPrcObj(NULL);
}

// Entrance 1 of the show.
void mb6ev_ShowEnter1Event(void) {
    mb6ev_ShowEnterWalk(0);
}

// Entrance 2 of the show.
void mb6ev_ShowEnter2Event(void) {
    mb6ev_ShowEnterWalk(1);
}

// Entrance 3 of the show.
void mb6ev_ShowEnter3Event(void) {
    mb6ev_ShowEnterWalk(2);
}

// The player leaves the show.
void mb6ev_ShowExitWalk(s32 no) {
    Vec rot;
    s16 *path = mb6_showExitSpaces[no];
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    SpaceData *space;
    s32 i;

    MBVecForwardSet(&rot);
    MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    MBDlgWinExec(CHAR_METALLIC_BLOOPER, 0x355);
    MBPlayerMotionSet(CUR_PLAYER, 0, 2);
    while (path[0] != -1) {
        space = GetSpaceData(path[0]);
        MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
        if (path[1] == -1) {
            MBMasuLinkFind(0x3F, &player->cur_chain_index, &player->cur_space_index);
            player->next_chain_index = player->cur_chain_index;
            player->next_space_index = player->cur_space_index + 1;
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (i != GwSystem.current_player_index) {
                    MBPlayerPosFixSet(i, 10);
                }
            }
        }
        path++;
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 10));
        HuPrcChildWatch();
    }
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    omDelPrcObj(NULL);
}

// Exit 1 of the show.
void mb6ev_ShowExit1Event(void) {
    mb6ev_ShowExitWalk(0);
}

// Exit 2 of the show.
void mb6ev_ShowExit2Event(void) {
    mb6ev_ShowExitWalk(1);
}

// Exit 3 of the show.
void mb6ev_ShowExit3Event(void) {
    mb6ev_ShowExitWalk(2);
}

// Exit 4 of the show.
void mb6ev_ShowExit4Event(void) {
    mb6ev_ShowExitWalk(3);
}

// Exit 5 of the show.
void mb6ev_ShowExit5Event(void) {
    mb6ev_ShowExitWalk(4);
}

// Shop: the player has to buy an item.
void mb6ev_ForcedShopEvent(void) {
    Vec front;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s16 group;
    s16 anim;
    void *data;
    s32 hasBowserBomb = FALSE;
    s32 choice;
    s32 roll;
    s32 i;

    if (system->current_player_index == 4) {
        omDelPrcObj(NULL);
        return;
    }
    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    MBPlayerTurnMasu(CUR_PLAYER, 8, 0x65);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
    HuPrcChildWatch();
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].item == ITEM_BOWSER_BOMB) {
            hasBowserBomb = TRUE;
        }
    }
    do {
        roll = MBRand(100.0f);
        for (i = 0; i < sizeof(mb6_forcedRates) / sizeof(mb6_forcedRates[0]); i++) {
            if (roll < mb6_forcedRates[i]) {
                break;
            }
        }
        choice = i;
    } while (hasBowserBomb && mb6_forcedItems[choice] == ITEM_BOWSER_BOMB);
    HuAudFXPlay(0x363);
    if (gPlayers[system->current_player_index].turn_status != 0) {
        roll = MBRand(100.0f);
        for (i = 0; i < sizeof(mb6_forcedRates2) / sizeof(mb6_forcedRates2[0]); i++) {
            if (roll < mb6_forcedRates2[i]) {
                break;
            }
        }
        choice = i;
        MBDlgWinInsertCreate(CHAR_BABY_BOWSER_SHOPKEEPER, 0x24E, mb6_forcedNames2[choice], 0, 0, 0, 0);
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
    } else if (gPlayers[system->current_player_index].item != ITEM_NONE) {
        MBDlgWinExec(CHAR_BABY_BOWSER_SHOPKEEPER, 0x248);
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
        omDelPrcObj(NULL);
        return;
    } else if (gPlayers[system->current_player_index].coins == 0) {
        MBDlgWinInsertCreate(CHAR_BABY_BOWSER_SHOPKEEPER, 0x247, mb6_forcedNames[choice], 0, 0, 0, 0);
        MBDlgWinPromptWait();
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
    } else if (gPlayers[system->current_player_index].coins < mb6_forcedPrices[choice]) {
        MBDlgWinInsertCreate(CHAR_BABY_BOWSER_SHOPKEEPER, 0x246, mb6_forcedNames[choice], 0, 0, 0, 0);
        MBDlgWinPromptWait();
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
        MBCoinChangeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
        MBCoinTakeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
        HuPrcSleep(30);
    } else {
        MBDlgWinInsertCreate(CHAR_BABY_BOWSER_SHOPKEEPER, 0x245, mb6_forcedNames[choice], 0, 0, 0, 0);
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
        MBCoinChangeCreate(system->current_player_index, -mb6_forcedPrices[choice]);
        MBCoinTakeCreate(system->current_player_index, -mb6_forcedPrices[choice]);
        HuPrcSleep(30);
    }
    if (gPlayers[system->current_player_index].turn_status == 0) {
        gPlayers[system->current_player_index].item = mb6_forcedItems[choice];
    } else {
        gPlayers[system->current_player_index].item = mb6_forcedItems2[choice];
    }
    player = BoardPlayerGet(CUR_PLAYER);
    group = SprCreate(1, 5);
    if (gPlayers[system->current_player_index].turn_status == 0) {
        data = DataRead(mbItemIconFileTbl[mb6_forcedItems[choice]]);
    } else {
        data = DataRead(mbItemIconFileTbl[mb6_forcedItems2[choice]]);
    }
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_STOP);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    SprPosSet(group, 0, 160, 90);
    HuSprAlphaSet(group, 0, 0);
    MBVecForwardSet(&front);
    MBVecTurnCreate(&player->player_obj->rot, &front, &player->player_obj->rot, 10);
    HuAudFXPlay(25);
    for (i = 0; i < 10; i++) {
        HuSprAlphaSet(group, 0, i * 25);
        HuPrcVSleep();
    }
    HuSprAlphaSet(group, 0, 256);
    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
    HuPrcSleep(5);
    CharFXPlay(0x103, gPlayers[system->current_player_index].character);
    HuPrcSleep(45);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcSleep(10);
    SprAnimKill(anim);
    SprKill(group);
    MBDiceNumberDisp(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
    omDelPrcObj(NULL);
}

// Shows the board and the first star in the opening.
void mb6ev_OpStarMapView(void) {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb6_mapScissor);
    mb6_ObjectSetup();
    MBStart(2);
    omAddPrcObj(mb6ev_StarShow, 0x1005, 0x1000, 0);
}

// Computer: checks if it uses its item now.
s32 mb6_ComItemUseCheck(void) {
    GW_SYSTEM *system;
    s32 playerNo;
    s32 i;

    playerNo = GetCurrentPlayerIndex();
    system = &GwSystem;
    switch (gPlayers[playerNo].item) {
        case ITEM_MUSHROOM:
            if (system->total_turns != system->current_turn && MBRandCheck100(80) == 0) {
                return FALSE;
            }
            break;

        case ITEM_NONE:
        case ITEM_SKELETON_KEY:
        case ITEM_BOWSER_BOMB:
            return FALSE;
        case ITEM_GOLDEN_MUSHROOM:
            if (system->total_turns != system->current_turn) {
                if (MBComTreeExec(mb6_comGoldMushroomTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_BOWSER_SUIT:
            if (system->total_turns != system->current_turn) {
                if (MBComTreeExec(mb6_comKSuitTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_WARP_BLOCK:
            if (MBComTreeExec(mb6_comWarpBlockTree) != 0) {
                return FALSE;
            }
            break;
        case ITEM_PLUNDER_CHEST:
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (i != playerNo && gPlayers[i].item != ITEM_NONE && gPlayers[i].item != ITEM_BOWSER_BOMB) {
                    break;
                }
            }
            if (i == MAX_PLAYERS) {
                return FALSE;
            }
            break;
        case ITEM_BOO_BELL:
            if (gPlayers[playerNo].coins < 5) {
                return FALSE;
            }
            break;
        case ITEM_MAGIC_LAMP:
            if (MBComTreeExec(mb6_comMajinLampTree) != 0 || gPlayers[playerNo].coins < 20) {
                return FALSE;
            }
            break;
        case ITEM_DUELING_GLOVE:
            if (gPlayers[playerNo].coins < 10 && GwSystem.total_turns != GwSystem.current_turn) {
                return FALSE;
            }
            break;
    }
    return TRUE;
}

// Computer: finds the item it wants in the shop.
s32 mb6_ComShopItemCalc(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s32 slot;
    s32 i;
    s32 item;
    s32 otherSlot;

    player = BoardPlayerGet(CUR_PLAYER);
    slot = -1;
    for (i = 0; i < mb6_comShopItemNums[player->character]; i++) {
        item = mb6_comShopItems[player->character][i];
        slot = mb6ev_ShopItemIndexGet(item);
        if (slot != -1 && mbItemPriceTbl[item] + 20 <= gPlayers[system->current_player_index].coins) {
            if (MBRandCheck100(mb6_comShopRates[player->character][i]) != 0) {
                break;
            }
        }
    }
    if (i == mb6_comShopItemNums[player->character]) {
        slot = -1;
    }
    if (slot != -1) {
        if (mb6ev_ShopItemIndexGet(ITEM_MAGIC_LAMP) == slot) {
            return slot + 1;
        }
        if (mb6ev_ShopItemIndexGet(ITEM_BOO_BELL) == slot && mbItemPriceTbl[ITEM_BOO_BELL] + 50 <= gPlayers[system->current_player_index].coins) {
            return slot + 1;
        }
    }
    if (MBComTreeExec(mb6_comBuyKeyTree) == 0 && gPlayers[system->current_player_index].coins >= mbItemPriceTbl[ITEM_SKELETON_KEY]) {
        otherSlot = mb6ev_ShopItemIndexGet(ITEM_SKELETON_KEY);
        if (otherSlot != -1) {
            return otherSlot + 1;
        }
    }
    if (slot != -1) {
        return slot + 1;
    }
    i = MBComTreeExec(mb6_comShopTree);
    if (i == 0) {
        for (; i < mb6_comShopItemNums[player->character]; i++) {
            item = mb6_comShopItems[player->character][i];
            slot = mb6ev_ShopItemIndexGet(item);
            if (slot != -1 && mbItemPriceTbl[item] <= gPlayers[system->current_player_index].coins) {
                if (MBRandCheck100(mb6_comShopRates[player->character][i]) != 0) {
                    return slot + 1;
                }
            }
        }
    }
    if (system->current_board_index == 4) {
        mb6_isComShopNoItem = 1;
        return mb6ev_ShopItemCountGet() + 2;
    }
    slot = mb6ev_ShopItemIndexGet(ITEM_MUSHROOM);
    if (slot != -1) {
        return slot + 1;
    }
    return 1;
}

// Computer: works out if it enters the shop.
s32 mb6_ComShopEnterCalc(void) {
    if (mb6_isComShopNoItem != 0) {
        mb6_isComShopNoItem = 0;
        return 2;
    }
    return MBComTreeExec(mb6_comShopEnterTree) + 1;
}
