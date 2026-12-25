/*
 * Pirate Land, the second board.
 *
 * Events of its own: the toll, at which a player has to pay more than the one before, the cannons,
 * which shoot at a group of spaces, and the dolphin, which carries a player over the water.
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
#include "game/effect.h"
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

typedef struct IntTbl4 {
    s32 v[4];
} IntTbl4;

/* what the coin theft message says, by turn and by stolen coins */
typedef struct StealMessage {
    /* 0x00 */ u8 firstTurn;
    /* 0x01 */ u8 lastTurn;
    /* 0x02 */ u8 minCoins;
    /* 0x03 */ u8 maxCoins;
    /* 0x04 */ u8 message;
} StealMessage;

typedef struct VecTbl4 {
    Vec v[4];
} VecTbl4;

extern s16 mb2_starFlags[]; // flag of each star place
extern s16 mb2_starEventSpaces[]; // space of the event of each star place
extern Object *mb2_star; // the star that is shown
extern Object *mb2_stars[]; // star of each place
extern s16 mb2_starShownFlags[]; // flag that hides the star of each place
extern s32 mb2_miniKoopaMapIcon; // picture of Baby Bowser or the false star on the map, -1 none
extern s32 mb2_keyGateSoundWaits[]; // pause before the second sound for each board
extern s32 mb2_keyGateStepSounds[]; // second sound of the opening gate for each board, -1 none
extern Object *mb2_keyGates[]; // the gates
extern s32 mb2_keyGateOpenSounds[]; // sound of the opening gate for each board, -1 none
extern s16 mb2_shopMapSpace; // space at the place of the item shop, for the map
extern s16 mb2_shopMapPos[][2]; // place of the item shop on the map
extern u8 *mb2_shopEnabled; // items of the shop that can be bought
extern s8 mb2_shopItems[][5]; // items of each shop, -1 none
extern s32 mb2_shopNo; // number of the shop
extern s32 mb2_isComShopNoItem; // the computer player found nothing to buy
extern DecisionTreeNonLeafNode mb2_comShopEnterTree[]; // decision of a computer player to enter the shop
extern s32 mb2_comStealType; // what a computer player lets Boo steal, 1 a star
extern DecisionTreeNonLeafNode mb2_comKeyTree[]; // decision of a computer player to use the key
extern s16 mb2_starPosSpaces[]; // space at the place of each star
extern s16 mb2_starMapPos[][2]; // place of each star on the map
extern Object *mb2_keyGate; // the gate that was created last
extern u8 mb2_keyGateModels[][2]; // model of the gate for each board
extern s16 mb2_keyGatePosSpaces[]; // space at the place of each gate
extern s16 mb2_keyGateSpaces[][2]; // two spaces beside each gate
extern s16 mb2_keyGateMapPos[][2]; // place of each skeleton gate on the map
extern s32 mb2_koopaMessages[]; // messages of Bowser on each board
extern Object *mb2_dolphin; // the dolphin
extern event_table_entry mb2_spaceEvents1[]; // table of events of the spaces
extern event_table_entry mb2_spaceEvents3[]; // third table of events of the spaces
extern event_table_entry mb2_spaceEvents2[]; // second table of events of the spaces
extern s16 mb2_starSpaces[]; // space on which the star of each place stands
extern s16 mb2_earlyNoBlockSpaces[]; // spaces that never get one of the first five hidden blocks
extern s16 mb2_noBlockSpaces[]; // spaces that never get a hidden block
extern Vec2f mb2_booPos[]; // start places of Boo's picture for each player
extern s32 mb2_characterFiles[]; // picture of each character
extern Vec2f mb2_booSteps[]; // movement of Boo's picture per frame for each player
extern u8 mb2_stealTurnCoins[6][3]; // coins that Boo steals: first turn, last turn, coins
extern u8 mb2_stealPressCoins[14][3]; // coins saved by pressing A: fewest presses, most presses, coins
extern RectF mb2_mapScissor; // part of the screen that shows the map
extern s32 mb2_isFakeStar; // the star is the wrong one
extern MBHelpWin *mb2_branchHelp1; // first help text at a branch
extern MBHelpWin *mb2_branchHelp2; // second help text at a branch
extern MBHelpWin *mb2_branchHelp3; // third help text at a branch
extern MBHelpWin *mb2_branchHelp4; // fourth help text at a branch
extern MBHelpWin *mb2_branchHelp5; // fifth help text at a branch
extern s16 mb2_bankMapSpaces[]; // space at the place of each bank, for the map
extern s16 mb2_bankMapPos[][2]; // place of each bank on the map
extern Object *mb2_tollGuide; // the guide who was created last
extern Object *mb2_tollGuides[]; // the guides who take the toll
extern Object *mb2_stolenCoin; // the coins that fly to Boo are copies of this one
extern Object *mb2_bankCoins[10]; // coins of the bank
extern Object *mb2_bankCoin; // the coin of the bank that was created last
extern s16 mb2_bankSpaces[]; // space at the place of the bank
extern Vec mb2_bankCoinOfs[]; // places of the coins of the bank
extern Vec mb2_bankCoinRots[]; // rotations of the coins of the bank
extern Object *mb2_teresas[]; // Boo of each place
extern Object *mb2_teresa; // the Boo that was created last
extern s16 mb2_teresaSpaces[]; // space at the place of each Boo
extern s16 mb2_teresaMapPos[][2]; // place of each Boo on the map
extern Vec2f mb2_itemChestPos[]; // places of the Plunder Chest, from which the player takes the item
extern Vec2f mb2_itemPlayerPos[]; // start places of the player's picture when an item is used
extern s32 mb2_isTeresaStar; // the star comes from Boo
extern Vec2f mb2_itemPos[]; // places of the item's picture for each player
extern s32 mb2_comCoinRanking[4]; // players sorted by their coins
extern s32 mb2_keyGateCloseSounds[]; // sound of the closing gate for each board, -1 none
extern u8 mb2_comTeresaRates[][4]; // chance that a computer player steals a star, by turns and coins
extern s32 mb2_comStealChoice; // entry in the list that the computer player picks
extern Process *mb2_starProcess; // process of the star that appears
extern DecisionTreeNonLeafNode mb2_comGoldMushroomTree[]; // decision of a computer player to use the Golden Mushroom
extern DecisionTreeNonLeafNode mb2_comKSuitTree[]; // decision of a computer player to use the Bowser Suit
extern DecisionTreeNonLeafNode mb2_comWarpBlockTree[]; // decision of a computer player to use the Warp Block
extern DecisionTreeNonLeafNode mb2_comMajinLampTree[]; // decision of a computer player to use the Magic Lamp
extern Vec2f mb2_itemUsePos[]; // places to which a used item moves
extern s16 mb2_koopaFaces[]; // speaker of the message on each board
extern s32 mb2_comStarRanking[4]; // players sorted by their place in the game
extern s32 mb2_comStealRank; // rank of the player from whom the computer player steals
extern u8 mb2_comShopItemNums[]; // number of items in comShopItems
extern u8 *mb2_comShopItems[]; // items that each character likes to buy
extern s8 *mb2_comShopRates[]; // chance to buy for the items in comShopItems
extern DecisionTreeNonLeafNode mb2_comBuyKeyTree[]; // decision of a computer player to buy a Skeleton Key
extern DecisionTreeNonLeafNode mb2_comShopTree[]; // item that a computer player buys otherwise
extern u8 mb2_miniKoopaGiveRates[]; // chance that Baby Bowser gives 5 coins instead of taking them, by place in the ranking
extern s32 mb2_guideMotionFile; // file of the motion of the star's guide
extern f32 mb2_guideRates[]; // motion speed of the star's guide on each board
extern s32 mb2_guideMotionFile2; // file of the second motion of the star's guide
extern s16 mb2_keyGate1Spaces[]; // spaces of the branch at the first gate
extern DecisionTreeNonLeafNode mb2_keyGateKoopaTree[]; // decision of Baby Bowser at the gates
extern DecisionTreeNonLeafNode mb2_keyGate1ComTree[]; // decision of a computer player at the first gate
extern s16 mb2_keyGate2Spaces[]; // spaces of the branch at the second gate
extern DecisionTreeNonLeafNode mb2_keyGate2ComTree[]; // decision of a computer player at the second gate
extern u8 mb2_shopTurns[][3]; // turns at which the assortment of the shop changes
extern u8 mb2_shopKinds[][4]; // shop by part of the game and place in the ranking
extern s32 mb2_shopMessages[]; // message with the list of items for each shop
extern s32 mb2_isDolphinRide; // the player rides the dolphin
extern DecisionTreeNonLeafNode mb2_comTollTree1[]; // decision of a computer player at the first toll
extern DecisionTreeNonLeafNode mb2_comTollTree2[]; // decision of a computer player at the second toll
extern s16 mb2_tollGuideSpaces[]; // space at the place of each guide who takes the toll
extern s16 mb2_tollGuideLookSpaces[][2]; // spaces beside each guide, for the direction
extern u8 mb2_otherPlayers[MAX_PLAYERS][3]; // numbers of the three other players, for the choice of one of them
extern StealMessage mb2_stealMessages[24]; // message for the number of stolen coins
extern s16 mb2_stealMessageNos[]; // message of each group in stealMessages
extern DecisionTreeNonLeafNode mb2_comGoldMushroomTree[]; // decision of a computer player to use the Golden Mushroom
extern DecisionTreeNonLeafNode mb2_comKSuitTree[]; // decision of a computer player to use the Bowser Suit
extern DecisionTreeNonLeafNode mb2_comWarpBlockTree[]; // decision of a computer player to use the Warp Block
extern DecisionTreeNonLeafNode mb2_comMajinLampTree[]; // decision of a computer player to use the Magic Lamp
extern s16 mb2_starOrderMax[]; // last turn in which each entry of starOrder may be used
extern s16 mb2_starOrder[]; // order in which the star appears on its seven places
extern s16 mb2_noFakeStars[]; // places that never hold the wrong star, ends with -1

/* spaces of the three boat rides, in pairs: where the player gets on and off, and where the boat waits and lands */
extern s16 mb2_dolphinPierSpaces[]; // for each ride of the dolphin the space where the player gets on and the one where the player gets off
extern s16 mb2_dolphinStartSpaces[]; // for each ride the space where the dolphin appears and the one where it lands
extern s16 mb2_dolphinEndSpaces[]; // space on which the player stands after each ride
extern s16 *mb2_cannonPaths[]; // spaces on the way to each cannon
extern s16 mb2_cannonSpaces[]; // space of each cannon
extern Vec2f mb2_cannonPlayerOfs[]; // places of the players at the start, where they land after a hit
extern Vec2f mb2_cannonTargetOfs[]; // added to the target of each cannon

void mb2_StarCreate(s16 no);
void mb2ev_KeyGateSoundProc(void);
void mb2ev_ItemMove(void);
s32 mb2_ComShopItemCalc(void);
s32 mb2_ComShopEnterCalc(void);
void mb2_ComTeresaRankSet(void);
s32 mb2ev_ComTollChoiceCalc(s32 kind);
void mb2ev_SparkleMain(omObjData *omObj);
void mb2ev_ItemUseShow(void);
void mb2_MiniKoopaCreate(void);
void mb2_ObjectSetup(void);
void mb2ev_DolphinRideMain(omObjData *obj);
void mb2_StarOrderInit(void);
void mb2_StarMasuNext(void);
void mb2ev_StarMasuInit(void);
void mb2_StarCreateAll(void);
void mb2_TeresaGuideCreateAll(void);
void mb2_BankCoinCreateAll(void);
void mb2_KeyGateCreateAll(void);
void mb2_BankMapIconCreate(void);
void mb2_ShopMapIconCreate(void);
void mb2_TollGuideCreateAll(void);
void mb2ev_TeresaEvent(void);
void mb2ev_ItemMajinLamp(void);
void mb2ev_ItemMajinLampStar(void);
void mb2ev_ItemWarpBlock(void);
void mb2ev_ItemEatShow(void);
void mb2ev_ItemBellShow(void);
void mb2ev_ItemPlunderChest(void);
void mb2ev_KSuitStart(void);
void mb2ev_KSuitEnd(void);
void mb2ev_ItemBombCreate(void);
void mb2ev_ItemBombMain(void);
void mb2ev_KoopaVanish(void);
void mb2ev_KSuitCoinSteal(void);
void mb2ev_ItemMasuEvent(void);
s32 mb2_ComItemUseCheck(void);
void mb2ev_MesWinCloseProc(void);
void mb2ev_KeyGateClose(s32);
void mb2ev_CannonShot(s32);
void mb2ev_StarShow(void);
s32 mb2ev_TollEnoughCheck(s16 index, s16 offset);
void mb2ev_TollGuideHide(s32);
void mb2ev_StarGetMain(void);
void mb2_TollGuideCreate(s16 index);
void mb2_StarOrderShuffle(void);
void mb2_ComTeresaPlanSet(void);
s32 mb2_PercentRandom(void);

// Space of the star now.
s16 mb2_StarMasuGet(void) {
    return mb2_starSpaces[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// GOTO-REVIEW: picks another star space when this one is blocked. About 7,300 combinations of loops, flags and orders were tried:
// an outer loop gives "system" another register in the whole function, and the closest one differs in 41 lines.
void mb2_StarOrderShuffle(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 a;
    s32 b;
    s32 i;
    s32 temp;

    for (i = 0; i < 60; i++) {
        a = rand8() % 7;
        b = rand8() % 7;
        if (a != b && a >= mb2_starOrderMax[b] && b >= mb2_starOrderMax[a]) {
            temp = mb2_starOrder[a];
            mb2_starOrder[a] = mb2_starOrder[b];
            mb2_starOrder[b] = temp;
            temp = mb2_starOrderMax[a];
            mb2_starOrderMax[a] = mb2_starOrderMax[b];
            mb2_starOrderMax[b] = temp;
        }
    }
    for (i = 0; i < 7; i++) {
        system->star_spawn_indices[i] = mb2_starOrder[i];
    }
    if (system->current_star_space == -1) {
        temp = 0;
retry:
        system->current_star_space = system->star_spawn_indices[6 - temp];
        for (i = 0; mb2_noFakeStars[i] != -1; i++) {
            if (system->current_star_space == mb2_noFakeStars[i]) {
                temp++;
                goto retry;
            }
        }
    }
}

// Sets a random order of the star spaces, for a star that can be false.
void mb2_StarOrderInit(void) {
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
void mb2_StarMasuNext(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 index;

    system->current_star_space = system->star_spawn_indices[system->current_star_spawn];
    if (++system->current_star_spawn >= 7) {
        index = system->star_spawn_indices[6];
        system->current_star_spawn = 0;
        _SetFlag(FLAG_STAR_ROUND_DONE);
        mb2_StarOrderShuffle();
        if (index == system->star_spawn_indices[0]) {
            index = system->star_spawn_indices[0];
            system->star_spawn_indices[0] = system->star_spawn_indices[6];
            system->star_spawn_indices[6] = index;
        }
    }
}

// Sets the types and pictures of the space of the star and of the space of Baby Bowser or the false star.
void mb2ev_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(mb2_starFlags[i]);
    }
    MBMasuTypeSet(mb2_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], SPACE_STAR);
    _ClearFlag(mb2_starFlags[system->star_spawn_indices[system->current_star_spawn]]);
    if (system->current_star_space != -1) {
        MBMasuTypeSet(mb2_starEventSpaces[system->current_star_space], SPACE_GAME_GUY);
        MBKSuitMasuSet(mb2_starEventSpaces[system->current_star_space]);
    }
}

// What a space is for the star: 1 the star is there, 2 Baby Bowser or the false star, 3 the star has been there, 0 none of it.
s16 mb2_StarMasuTypeGet(s16 space) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 7; i++) {
        if (space == mb2_starEventSpaces[i]) {
            if (i == system->star_spawn_indices[system->current_star_spawn]) {
                system->star_flag = mb2_starFlags[i];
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
void mb2ev_StarAppear(void) {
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
    mb2_starProcess = NULL;
    omDelPrcObj(NULL);
}

// The guide jumps. Waits until it has landed.
void mb2ev_StarGuideJumpWait(MBGuide *guide) {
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
void mb2ev_StarShow(void) {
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
    MBGuideFaceCreate(guide->obj, 2, 8, mb2_guideMotionFile);
    MBPlayerMapModelSet();
    InitFadeIn(2, 16);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    mb2ev_StarGuideJumpWait(guide);
    if (system->current_star_spawn == 0 && !_CheckFlag(FLAG_STAR_ROUND_DONE)) {
        message = 0x6AF;
        if (mbBoardData.starModeF != 0) {
            message = 0x6B1;
        }
    } else {
        message = (mbBoardData.starModeF != 0) ? 0x6B1 : 0x6B0;
    }
    HuWinMesSet(guide->winId, message, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    HuAudFXPlay(286);
    MBPlayerChoiceExec(guide->winId);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    sMBPauseGuideHeadSet(guide);
    HuWinStyledClose(guide->winId, 1);
    Hu3DMotionClear(guide->obj->omObj1->model[0]);
    if (mbBoardData.starModeF != 0 && (swapped = rand8() & 1, swapped == 0)) {
        space = GetSpaceData(mb2_starSpaces[system->current_star_space]);
    } else {
        space = GetSpaceData(mb2_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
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
        mb2_starProcess = omAddPrcObj(mb2ev_StarAppear, 0x4800, 0, 0);
        mb2_starProcess->user_data = space;
        HuPrcSleep(30);
    } else {
        mb2_starProcess = NULL;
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
        while (mb2_starProcess != NULL) {
            HuPrcVSleep();
        }
        if (mbBoardData.starModeF != 0) {
            if (swapped == 0) {
                space = GetSpaceData(mb2_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
            } else {
                space = GetSpaceData(mb2_starSpaces[system->current_star_space]);
            }
        } else {
            space = GetSpaceData(mb2_starSpaces[system->current_star_space]);
        }
        MBCameraPos3DSet(&space->coords);
        MBCameraSpeedSet(3.5f);
        HuPrcSleep(5);
        while (MBCameraStopCheck()) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        MBMotionSet(guide->obj, 0, 2);
        Hu3DMotionSpeedSet(guide->obj->omObj1->model[0], mb2_guideRates[system->current_board_index]);
        sMBPauseGuideHeadSet(guide);
        MBGuideFaceSet(guide->obj, mb2_guideMotionFile2);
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
void mb2ev_StarGetMain(void) {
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
    if (mb2_isTeresaStar == 0) {
        HuAudFXPlay(853);
    } else {
        HuAudFXPlay(846);
    }
    if (mb2_isFakeStar == 0) {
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
    if (mb2_isFakeStar == 0) {
        MBPlayerVibrate(CUR_PLAYER, 5);
        if (mb2_isTeresaStar != 0) {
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
void mb2ev_StarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb2_isFakeStar = 0;
    process = omAddPrcObj(mb2ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// The same scene with the false star.
void mb2ev_FakeStarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb2_isFakeStar = 1;
    process = omAddPrcObj(mb2ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// Shows the map and comes back.
void mb2_MapView(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// The same for Boo Bell, for which the board is paused: the caller pauses it again.
void mb2_MapViewNoReturn(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Random number from 0 to 99.
s32 mb2_PercentRandom(void) {
    return rand8() / 256.0f * 100.0f;
}

// Shows the help of the buttons at a branch.
void mb2_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb2_branchHelp1 = MBHelpWinCreate(0, 0x92, 1);
    mb2_branchHelp2 = MBHelpWinCreate(1, 0xA0, 1);
    mb2_branchHelp3 = MBHelpWinCreate(0xD, 0xAE, 1);
    mb2_branchHelp4 = MBHelpWinCreate(3, 0xBC, 1);
    mb2_branchHelp5 = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    mbBranchHelpF = 1;
}

// Removes the help of the buttons at a branch.
void mb2_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    mbBranchHelpF = 0;
    MBHelpWinKill(mb2_branchHelp1);
    MBHelpWinKill(mb2_branchHelp2);
    MBHelpWinKill(mb2_branchHelp3);
    MBHelpWinKill(mb2_branchHelp4);
    MBHelpWinKill(mb2_branchHelp5);
}

// Lets the player choose an item in the shop. For a computer player the buttons are pressed by the game; the other choices below work the same way.
s32 mb2_ComShopItemChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb2_ComShopItemCalc();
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
s32 mb2_ComShopEnterChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb2_ComShopEnterCalc();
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
s32 mb2_ComYesChoice(void) {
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
void mb2_ComTeresaTypeSet(void) {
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
            mb2_comStealType = 1;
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
        if (mb2_PercentRandom() >= mb2_comTeresaRates[turnRange][coinRange]) {
            goto coins;
        }
        mb2_comStealType = 1;
    }
    if (mb2_comStealType != 1) {
coins:
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (j != GwSystem.current_player_index && gPlayers[j].coins != 0) {
                break;
            }
        }
        if (j != MAX_PLAYERS) {
            mb2_comStealType = 0;
        } else {
            mb2_comStealType = 2;
        }
    }
}

// Computer: the best place in the game among the richest of the other players (up to 5 coins behind the first one).
s32 mb2_ComRichestCheck(void) {
    IntTbl4 near = { { 0, 0, 0, 0 } };
    s32 coins;
    s32 i;
    s32 rank;

    if (GwSystem.current_player_index != mb2_comCoinRanking[0]) {
        coins = gPlayers[mb2_comCoinRanking[0]].coins;
        i = 1;
        near.v[0] = 1;
    } else {
        coins = gPlayers[mb2_comCoinRanking[1]].coins;
        i = 2;
        near.v[1] = 1;
    }
    for (; i < MAX_PLAYERS; i++) {
        if (GwSystem.current_player_index != mb2_comCoinRanking[i] && gPlayers[mb2_comCoinRanking[i]].coins + 5 >= coins) {
            near.v[i] = 1;
        }
    }
    rank = 4;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (near.v[i] != 0 && MBPlayerRankGet(mb2_comCoinRanking[i]) < rank) {
            rank = MBPlayerRankGet(mb2_comCoinRanking[i]);
        }
    }
    return rank;
}

// Computer: chooses the place in the ranking of the player who is robbed. counts and total are always 0, so the code that reads them does nothing.
void mb2_ComTeresaPlanSet(void) {
    s32 counts[MAX_PLAYERS];
    s32 chance;
    s32 total;
    s32 i;

    chance = mb2_PercentRandom();
    switch (mb2_comStealType) {
        case 1:
            if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 95 || gPlayers[mb2_comStarRanking[2]].stars >= 2) {
                            mb2_comStealRank = 1;
                        } else if (gPlayers[mb2_comStarRanking[2]].stars != 0) {
                            mb2_comStealRank = 2;
                        } else {
                            mb2_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 95 && gPlayers[mb2_comStarRanking[2]].stars != 0) {
                            mb2_comStealRank = 2;
                        } else {
                            mb2_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 95 && gPlayers[mb2_comStarRanking[1]].stars != 0) {
                            mb2_comStealRank = 1;
                        } else {
                            mb2_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb2_comStarRanking[1]].stars != 0) {
                            mb2_comStealRank = 1;
                        } else {
                            mb2_comStealRank = 0;
                        }
                        break;
                }
            } else {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 80 || gPlayers[mb2_comStarRanking[2]].stars >= 2) {
                            mb2_comStealRank = 1;
                        } else if (gPlayers[mb2_comStarRanking[2]].stars != 0) {
                            mb2_comStealRank = 2;
                        } else {
                            mb2_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 90 && gPlayers[mb2_comStarRanking[2]].stars != 0) {
                            mb2_comStealRank = 2;
                        } else {
                            mb2_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 90 && gPlayers[mb2_comStarRanking[1]].stars != 0) {
                            mb2_comStealRank = 1;
                        } else {
                            mb2_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb2_comStarRanking[1]].stars != 0) {
                            mb2_comStealRank = 1;
                        } else {
                            mb2_comStealRank = 0;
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
                (GwSystem.total_turns < GwSystem.current_turn + 5 && mb2_PercentRandom() < 80) ||
                mb2_PercentRandom() < 40) {
                if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb2_comStarRanking[1]].coins == 0) {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        } else if (gPlayers[mb2_comStarRanking[0]].stars == gPlayers[mb2_comStarRanking[1]].stars) {
                            mb2_comStealRank = 1;
                        } else if (chance < 85) {
                            mb2_comStealRank = 1;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    } else if (gPlayers[mb2_comStarRanking[0]].coins == 0) {
                        mb2_comStealRank = mb2_ComRichestCheck();
                    } else if (gPlayers[mb2_comStarRanking[0]].stars - 1 <= gPlayers[mb2_comStarRanking[1]].stars) {
                        if (chance < 80) {
                            mb2_comStealRank = 0;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    } else if (gPlayers[mb2_comStarRanking[0]].stars - 2 == gPlayers[mb2_comStarRanking[1]].stars) {
                        if (chance < 85) {
                            mb2_comStealRank = 0;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    } else {
                        if (chance < 95) {
                            mb2_comStealRank = 0;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    }
                } else {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb2_comStarRanking[1]].coins == 0) {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        } else if (gPlayers[mb2_comStarRanking[0]].stars == gPlayers[mb2_comStarRanking[1]].stars) {
                            mb2_comStealRank = 1;
                        } else if (chance < 35) {
                            mb2_comStealRank = 1;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    } else if (gPlayers[mb2_comStarRanking[0]].coins == 0) {
                        mb2_comStealRank = mb2_ComRichestCheck();
                    } else if (gPlayers[mb2_comStarRanking[0]].stars - 1 <= gPlayers[mb2_comStarRanking[1]].stars) {
                        if (chance < 60) {
                            mb2_comStealRank = 0;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    } else if (gPlayers[mb2_comStarRanking[0]].stars - 2 == gPlayers[mb2_comStarRanking[1]].stars) {
                        if (chance < 75) {
                            mb2_comStealRank = 0;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    } else {
                        if (chance < 80) {
                            mb2_comStealRank = 0;
                        } else {
                            mb2_comStealRank = mb2_ComRichestCheck();
                        }
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (counts[mb2_comStarRanking[i]] != 0) {
                        if (--total == 0) {
                            mb2_comStealRank = i;
                            break;
                        }
                    }
                }
            }
            break;
    }
}

// Computer: sorts the players by stars and by coins and picks the one who is robbed.
void mb2_ComTeresaRankSet(void) {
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
        mb2_comStarRanking[i] = -1;
        mb2_comCoinRanking[i] = -1;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        j = MBPlayerRankGet(i);
        while (1) {
            if (mb2_comStarRanking[j] == -1) {
                break;
            }
            j++;
        }
        mb2_comStarRanking[j] = i;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        while (1) {
            if (mb2_comCoinRanking[rank] == -1) {
                break;
            }
            rank++;
        }
        mb2_comCoinRanking[rank] = i;
    }
    mb2_comStealRank = -1;
    mb2_comStealChoice = -1;
    mb2_comStealType = -1;
    mb2_ComTeresaTypeSet();
    if (mb2_comStealRank == -1) {
        mb2_ComTeresaPlanSet();
    }
    while (starRanks[mb2_comStealRank] == 0) {
        mb2_comStealRank--;
    }
    ownRank = MBPlayerRankGet(GwSystem.current_player_index);
    if (ownRank == mb2_comStealRank) {
        starRanks[ownRank]--;
    }
    rank = rand8() % starRanks[mb2_comStealRank];
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && mb2_comStealRank == MBPlayerRankGet(i)) {
            if (rank == 0) {
                mb2_comStealChoice = i;
                break;
            }
            rank--;
        }
    }
    if (mb2_comStealType == 0 && gPlayers[mb2_comStealChoice].coins == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != GwSystem.current_player_index && gPlayers[i].coins != 0) {
                mb2_comStealChoice = i;
                break;
            }
        }
    }
}

// Asks if Boo steals coins or a star.
s32 mb2_ComTeresaChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                mb2_ComTeresaRankSet();
                steps = mb2_comStealType + 1;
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
s32 mb2_ComPlayerChoice(s32 choice, u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb2_comStealChoice;
                steps += (mb2_comStealChoice < i);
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
void mb2_BoardInit(void) {
    GwSystem.current_board_index = 1;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_BOARD_START, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Clears the work of the board for a new game.
void mb2_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    _SetFlag(FLAG_STAR_MOVES);
    mb2_StarOrderShuffle();
    mbBoardData.data[0] = 0;
    mbBoardData.data[1] = 0;
    mbBoardData.data[2] = 0;
    mbBoardData.unk_3C = 0;
    mbBoardData.bank_coins = 0;
    mbBoardData.miniKoopaCoins = 0;
    mbBoardData.koopaTalkF = 0;
    mbBoardData.starModeF = 0;
    omOvlReturnEx(1);
}

// Loads the board and its events.
void mb2_ObjectSetup(void) {
    SpaceData *space;
    Vec dir;
    s32 i;

    omInitObjMan(160, 40);
    HmfLightColorSet(1, 100, 100, 100);
    HmfLightColorSet(2, 200, 200, 200);
    MBObjectSetup(10, 0x41, 15, 0);
    MBMasuBlockTblSet(mb2_earlyNoBlockSpaces);
    MBMasuBlockTblExtSet(mb2_noBlockSpaces);

    space = GetSpaceData(115);
    MBVecDirGet(&space->coords, &GetSpaceData(96)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);

    MBItemHookSet(MB_ITEM_HOOK_TERESA, mb2ev_TeresaEvent);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP, mb2ev_ItemMajinLamp);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP_STAR, mb2ev_ItemMajinLampStar);
    MBItemHookSet(MB_ITEM_HOOK_WARP_BLOCK, mb2ev_ItemWarpBlock);
    MBItemHookSet(MB_ITEM_HOOK_ROB_BOX, mb2ev_ItemPlunderChest);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_START, mb2ev_KSuitStart);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_END, mb2ev_KSuitEnd);
    MBItemHookSet(MB_ITEM_HOOK_EAT, mb2ev_ItemEatShow);
    MBItemHookSet(MB_ITEM_HOOK_BELL, mb2ev_ItemBellShow);
    MBItemHookSet(MB_ITEM_HOOK_BOMB_GET, mb2ev_ItemBombCreate);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_START, mb2ev_ItemBombMain);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_END, mb2ev_KoopaVanish);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_WALK, mb2ev_KSuitCoinSteal);
    MBItemHookSet(MB_ITEM_HOOK_RANDOM_ITEM, mb2ev_ItemMasuEvent);
    MBItemSelNoSet(mb2_ComItemUseCheck);

    for (i = 0; i < 7; i++) {
        MBMasuStarSet(i, mb2_starSpaces[i]);
    }

    if (_CheckFlag(FLAG_STAR_TAKEN)) {
        _ClearFlag(FLAG_STAR_TAKEN);
        if (mbBoardData.starModeF != 0) {
            mb2_StarOrderInit();
        } else {
            mb2_StarMasuNext();
        }
    }
    mb2ev_StarMasuInit();
    mb2_MiniKoopaCreate();
    mb2_StarCreateAll();
    mb2_TeresaGuideCreateAll();
    mb2_BankCoinCreateAll();
    mb2_KeyGateCreateAll();
    mb2_BankMapIconCreate();
    mb2_ShopMapIconCreate();
    mb2_TollGuideCreateAll();
}

// Starts the board.
void mb2_BoardCreate(void) {
    PlayMusic(9);
    MBBoardMusicNoSet(9);
    Hu3DCamInit(2);
    mb2_ObjectSetup();
    omAddObj(1000, 0, 0, -1, mb2ev_DolphinRideMain);
    MBBackAnimCreate(1);
    MBMasuEventTblAdd(mb2_spaceEvents1);
    MBMasuEventTblAdd(mb2_spaceEvents3);
    MBMasuEventTblAdd(mb2_spaceEvents2);
    MBStart(0);
}

// Loads the board only to look at the map.
void mb2_BoardReload(void) {
    Hu3DCamInit(1);
    mb2_ObjectSetup();
    MBStart(1);
}

// Puts a star on the board and its picture on the map.
void mb2_StarCreate(s16 no) {
    Object *obj;

    if (mb2_stars[no] == NULL) {
        if (mb2_star == NULL) {
            obj = MBModelCreate(0x17, NULL);
            MBModelTempAllocFree(obj);
            mb2_star = obj;
        } else {
            obj = MBModelLinkCreate(mb2_star);
        }
        mb2_stars[no] = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb2_starPosSpaces[no])->coords);
        MBMapFullIconObjAdd(6, obj, mb2_starMapPos[no][0], mb2_starMapPos[no][1]);
    }
}

// Puts the star on the board: every place whose flag is not set gets one.
void mb2_StarCreateAll(void) {
    s32 i;

    mb2_star = NULL;
    for (i = 0; i < 7; i++) {
        mb2_stars[i] = NULL;
        if (_CheckFlag(mb2_starShownFlags[i]) == 0) {
            mb2_StarCreate(i);
        }
    }
}

// Puts Baby Bowser on the board, or the false star if there is one.
void mb2_MiniKoopaCreate(void) {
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
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb2_starPosSpaces[system->current_star_space])->coords);
        mb2_miniKoopaMapIcon = MBMapFullIconObjAdd(11, obj, mb2_starMapPos[system->current_star_space][0], mb2_starMapPos[system->current_star_space][1]);
    } else {
        mbStarGuideObj = NULL;
    }
}

// Removes Baby Bowser or the false star.
void mb2_MiniKoopaKill(void) {
    if (mbStarGuideObj != NULL) {
        MBModelKill(mbStarGuideObj);
    }
    if (mb2_miniKoopaMapIcon != -1) {
        MBMapFullIconKill(mb2_miniKoopaMapIcon);
    }
}

// Puts a Boo on the board.
void mb2_TeresaGuideCreate(s16 no) {
    Object *obj;

    if (mb2_teresas[no] != NULL) {
        return;
    }
    if (mb2_teresa == NULL) {
        obj = MBModelCreate(8, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        mb2_teresa = obj;
    } else {
        obj = MBModelLinkCreate(mb2_teresa);
    }
    MBModelDispOff(obj);
    mb2_teresas[no] = obj;
    obj->flags |= 2;
    obj->velocity.x = 10.0f;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb2_teresaSpaces[no])->coords);
    MBMapFullIconObjAdd(8, obj, mb2_teresaMapPos[no][0], mb2_teresaMapPos[no][1]);
}

// Puts all Boos on the board.
void mb2_TeresaGuideCreateAll(void) {
    s32 i;

    mb2_teresa = NULL;
    for (i = 0; i < 1; i++) {
        mb2_teresas[i] = NULL;
        mb2_TeresaGuideCreate(i);
    }
}

// Shows as many coins at the bank as it holds.
void mb2_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (mbBoardData.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb2_bankCoins[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb2_bankCoins[(bank * 5) + i]);
        }
    }
}

// Puts a coin at the bank.
void mb2_BankCoinCreate(s16 no) {
    Object *obj;

    if (mb2_bankCoins[no] != NULL) {
        return;
    }
    if (mb2_bankCoin == NULL) {
        obj = MBModelCreate(0x6C, NULL);
        MBModelTempAllocFree(obj);
        mb2_bankCoin = obj;
    } else {
        obj = MBModelLinkCreate(mb2_bankCoin);
    }
    mb2_bankCoins[no] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb2_bankSpaces[no / 5])->coords);
    HuVecAdd(&obj->coords, &mb2_bankCoinOfs[no % 5], &obj->coords);
    obj->omObj1->rot.x = mb2_bankCoinRots[no % 5].x;
    obj->omObj1->rot.z = mb2_bankCoinRots[no % 5].z;
    MBModelDispOff(obj);
}

// Puts all coins at the banks.
void mb2_BankCoinCreateAll(void) {
    s32 i;

    mb2_bankCoin = NULL;
    for (i = 0; i < 10; i++) {
        mb2_bankCoins[i] = NULL;
        mb2_BankCoinCreate(i);
    }
    mb2_BankCoinUpdate();
}

// NO-EFFECT-REVIEW: pad is never used. The stack frame of the original has 8 more bytes than the other variables need, and
// no variable was found that would need them.
void mb2_KeyGateCreate(s16 no) {
    Object *obj;
    SpaceData *space;
    s32 pad[2];

    if (mb2_keyGates[no] == NULL) {
        if (mb2_keyGate == NULL) {
            obj = MBModelCreate(mb2_keyGateModels[GwSystem.current_board_index][0], NULL);
            MBModelTempAllocFree(obj);
            mb2_keyGate = obj;
        } else {
            obj = MBModelLinkCreate(mb2_keyGate);
        }
        mb2_keyGates[no] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb2_keyGatePosSpaces[no])->coords);

        space = GetSpaceData(mb2_keyGateSpaces[no][0]);
        MBVecDirGet(&GetSpaceData(mb2_keyGateSpaces[no][1])->coords, &space->coords, &obj->rot);
        MBMapFullIconObjAdd(12, obj, mb2_keyGateMapPos[no][0], mb2_keyGateMapPos[no][1]);
    }
}

// Puts all gates on the board.
void mb2_KeyGateCreateAll(void) {
    s32 i;

    mb2_keyGate = NULL;
    for (i = 0; i < 2; i++) {
        mb2_keyGates[i] = NULL;
        mb2_KeyGateCreate(i);
    }
}

// Plays the sound of a gate after a pause.
void mb2ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb2_keyGateSoundWaits[GwSystem.current_board_index]);
    HuAudFXPlay(mb2_keyGateStepSounds[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate.
void mb2ev_KeyGateOpen(s32 no) {
    Hu3DMotionAttrChange(mb2_keyGates[no]->omObj1->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
    if (mb2_keyGateOpenSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb2_keyGateOpenSounds[GwSystem.current_board_index]);
    }
    if (mb2_keyGateStepSounds[GwSystem.current_board_index] != -1) {
        omAddPrcObj(mb2ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Closes a gate.
void mb2ev_KeyGateClose(s32 index) {
    Hu3DMotionAttrChange(mb2_keyGates[index]->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
    if (mb2_keyGateCloseSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb2_keyGateCloseSounds[GwSystem.current_board_index]);
    }
}

// Puts the pictures of the banks on the map.
void mb2_BankMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(10, &GetSpaceData(mb2_bankMapSpaces[i])->coords, mb2_bankMapPos[i][0], mb2_bankMapPos[i][1]);
    }
}

// Puts the picture of the item shop on the map.
void mb2_ShopMapIconCreate(void) {
    MBMapFullIconPosAdd(9, &GetSpaceData(mb2_shopMapSpace)->coords, mb2_shopMapPos[0][0], mb2_shopMapPos[0][1]);
}

// NO-EFFECT-REVIEW: pad is never used. The stack frame of the original has 8 more bytes than the other variables need, and
// no variable was found that would need them.
void mb2_TollGuideCreate(s16 index) {
    Object *obj;
    SpaceData *space;
    f32 size;
    s32 pad[2];

    if (mb2_tollGuides[index] == NULL) {
        if (mb2_tollGuide == NULL) {
            obj = MBModelCreate(11, NULL);
            MBModelTempAllocFree(obj);
            mb2_tollGuide = obj;
        } else {
            obj = MBModelLinkCreate(mb2_tollGuide);
        }
        MBModelDispOff(obj);
        mb2_tollGuides[index] = obj;
        obj->flags |= 2;
        size = (mbBoardData.data[index + 1] + 50.0f) / 50.0f;
        if (size > 2.0f) {
            size = 2.0f;
        }
        HuVecCopyXYZ(&obj->scale, size, size, size);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb2_tollGuideSpaces[index])->coords);
        space = GetSpaceData(mb2_tollGuideLookSpaces[index][0]);
        MBVecDirGet(&GetSpaceData(mb2_tollGuideLookSpaces[index][1])->coords, &space->coords, &obj->rot);
    }
}

// Puts all toll guides on the board.
void mb2_TollGuideCreateAll(void) {
    s32 i;

    mb2_tollGuide = NULL;
    for (i = 0; i < 2; i++) {
        mb2_tollGuides[i] = NULL;
        mb2_TollGuideCreate(i);
    }
}

// Keeps the player on the back of the dolphin during the ride.
void mb2ev_DolphinRideMain(omObjData *obj) {
    GW_PLAYER *player;

    player = BoardPlayerGet(CUR_PLAYER);
    if (mb2_isDolphinRide != 0) {
        HuVecCopy3F(&player->player_obj->coords, &mb2_dolphin->coords);
        player->player_obj->velocity.x = mb2_dolphin->velocity.x + 7.0f;
        HuVecCopy3F(&player->player_obj->rot, &mb2_dolphin->rot);
    }
}

// Computer: chooses if it uses the key.
s32 mb2_ComKeyGateChoice(s32 no) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = 1;
                if (no == 0) {
                    steps = MBComTreeExec(mb2_comKeyTree) + 1;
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
void mb2ev_KeyGate1Event(void) {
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
        MBPlayerTurnMasu(CUR_PLAYER, 8, 93);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb2_ComKeyGateChoice(0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb2ev_KeyGateOpen(0);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb2_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb2_keyGate1Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb2_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb2_keyGate1ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb2_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 12, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
                    mb2ev_KeyGateClose(0);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
                break;
            case 2:
                mb2_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
    }
    omDelPrcObj(NULL);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb2ev_KeyGate2Event(void) {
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
        MBPlayerTurnMasu(CUR_PLAYER, 8, 94);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb2_ComKeyGateChoice(1);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb2ev_KeyGateOpen(1);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb2_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb2_keyGate2Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb2_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb2_keyGate2ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb2_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 8, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
                    mb2ev_KeyGateClose(1);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
                break;
            case 2:
                mb2_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
    }
    omDelPrcObj(NULL);
}

// Sends the player on to another path.
void mb2ev_Redirect1(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect2(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 7, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect3(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 7, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect4(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 9, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect5(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 9, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect6(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 11, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect7(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 11, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect8(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb2ev_Redirect9(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 11, 13);
}

// The false star turns into Baby Bowser in a cloud of smoke.
void mb2ev_FakeStarVanish(void) {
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

    mb2_MiniKoopaKill();
    mbBoardData.starModeF = 0;
    MBMasuBmpChange(0);
    mb2_MiniKoopaCreate();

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
void mb2ev_StarMasuEvent(void) {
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
    if (mb2_StarMasuTypeGet(space) == 1) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb2_StarMasuGet());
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
            choice = mb2_ComYesChoice();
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
                        mb2ev_StarGetStart(mb2_star);
                        MBStarGetExitCheck();
                        MBExitReqSet(2);
                        return;
                    }
                    MBDlgWinExec(CHAR_TOAD, 0x22D);
                    mb2ev_FakeStarVanish();
                    HuPrcSleep(30);
                    mb2ev_FakeStarGetStart(mbStarGuideObj);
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
                    mb2_MapView();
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
    } else if (mb2_StarMasuTypeGet(space) == 2) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb2_starSpaces[system->current_star_space]);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (mbBoardData.starModeF == 0) {
            HuAudFXPlay(867);
        }
        if (gPlayers[system->current_player_index].turn_status != 0) {
            if (mbBoardData.starModeF != 0) {
                MBDlgWinExec(CHAR_TOAD, 0x22F);
                mb2ev_FakeStarVanish();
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
                chance = mb2_PercentRandom();
                if (chance >= mb2_miniKoopaGiveRates[MBPlayerRankGet(system->current_player_index)]) {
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

// Bank: the player pays or gets the coins.
void mb2ev_BankEvent(void) {
    char paid[16];
    char total[16];
    s16 space;
    GW_SYSTEM *system;

    space = MBMasuCurGet();
    system = &GwSystem;
    if (system->current_player_index == 4) {
        return;
    }
    if (MBDiceValGet(system->current_player_index) <= 0) {
        MBPlayerVibrate(CUR_PLAYER, 3);
    }
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    switch (space) {
        case 77:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 95);
            break;
        case 37:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 97);
            break;
    }
    HuPrcSleep(8);
    HuAudFXPlay(230);
    if (MBDiceValGet(system->current_player_index) > 0) {
        MBDiceNumberKill(system->current_player_index);
        if (gPlayers[system->current_player_index].coins != 0 && gPlayers[system->current_player_index].coins < 5) {
            sprintf(paid, "%d", gPlayers[system->current_player_index].coins);
            sprintf(total, "%d", mbBoardData.bank_coins + gPlayers[system->current_player_index].coins);
            MBDlgWinInsertCreate(CHAR_KOOPA_GREEN, 0x17, (s32)paid, (s32)total, 0, 0, 0);
            MBDlgWinClose();
            mbBoardData.bank_coins += gPlayers[system->current_player_index].coins;
            mb2_BankCoinUpdate();
            MBCoinChangeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
            MBCoinTakeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
            HuPrcSleep(30);
            MBDlgWinReopen();
        } else if (gPlayers[system->current_player_index].coins == 0) {
            sprintf(paid, "%d", mbBoardData.bank_coins);
            MBDlgWinInsertCreate(CHAR_KOOPA_GREEN, 0x18, (s32)paid, 0, 0, 0, 0);
        } else {
            sprintf(paid, "%d", mbBoardData.bank_coins + 5);
            MBDlgWinInsertCreate(CHAR_KOOPA_GREEN, 0x16, (s32)paid, 0, 0, 0, 0);
            MBDlgWinClose();
            mbBoardData.bank_coins += 5;
            mb2_BankCoinUpdate();
            MBCoinChangeCreate(system->current_player_index, -5);
            MBCoinTakeCreate(system->current_player_index, -5);
            HuPrcSleep(30);
            MBDlgWinReopen();
        }
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
        MBDiceNumberDisp(system->current_player_index);
    } else if (mbBoardData.bank_coins != 0) {
        sprintf(paid, "%d", mbBoardData.bank_coins);
        MBDlgWinInsertCreate(CHAR_KOOPA_GREEN, 0x19, (s32)paid, 0, 0, 0, 0);
        MBDlgWinClose();
        MBCoinChangeCreate(system->current_player_index, mbBoardData.bank_coins);
        MBCoinTakeCreate(system->current_player_index, mbBoardData.bank_coins);
        mbBoardData.bank_coins = 0;
        mb2_BankCoinUpdate();
        MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
        MBPlayerMotionSet(CUR_PLAYER, 5, 0);
        CharFXPlay(259, gPlayers[system->current_player_index].character);
        HuPrcSleep(30);
        MBDlgWinReopen();
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
    } else {
        MBDlgWinExec(CHAR_KOOPA_GREEN, 0x1A);
    }
}

// Place of an item in the shop.
s32 mb2ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb2_shopEnabled[i] != 0) {
            if (mb2_shopItems[mb2_shopNo][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Number of items in the shop.
s32 mb2ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb2_shopItems[mb2_shopNo][i] == -1) {
            break;
        }
    }
    return i;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb2ev_ShopEvent(void) {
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
    MBPlayerTurnMasu(CUR_PLAYER, 8, 96);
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
        answer = mb2_ComShopEnterChoice();
        MBDlgWinClose();
        MBDlgWinKill();
        switch (answer) {
            case 0:
shop:
                for (i = 0; i < 2; i++) {
                    if (system->current_turn >= mb2_shopTurns[system->current_game_length][i] && system->current_turn < mb2_shopTurns[system->current_game_length][i + 1]) {
                        break;
                    }
                }
                shop = mb2_shopKinds[i][MBPlayerRankGet(system->current_player_index)];
                count = 0;
                for (i = 0; i < 5; i++) {
                    enabled[i] = 1;
                    texts[i][0] = 0;
                    if (mb2_shopItems[shop][i] != -1) {
                        if (mbItemPriceTbl[mb2_shopItems[shop][i]] > gPlayers[system->current_player_index].coins) {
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
                MBDlgWinInsertCreate(CHAR_KOOPA_RED, mb2_shopMessages[shop], (s32)texts[0], (s32)texts[1], (s32)texts[2], (s32)texts[3], (s32)texts[4]);
                MBDlgWinTabWidthSet(0);
                mb2_shopNo = shop;
                mb2_shopEnabled = enabled;
                choice = mb2_ComShopItemChoice(enabled);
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

                MBCoinChangeCreate(system->current_player_index, -mbItemPriceTbl[mb2_shopItems[shop][choice]]);
                MBCoinTakeCreate(system->current_player_index, -mbItemPriceTbl[mb2_shopItems[shop][choice]]);
                HuPrcSleep(30);
                gPlayers[system->current_player_index].item = mb2_shopItems[shop][choice];
                group = SprCreate(1, 5);
                data = DataRead(mbItemIconFileTbl[mb2_shopItems[shop][choice]]);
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
                mb2_MapView();
                goto retry;
        }
    }
    MBDiceNumberDisp(system->current_player_index);
}

// A Boo appears.
void mb2ev_TeresaFadeIn(Object *obj) {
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
void mb2ev_TeresaFadeOut(Object *obj) {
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
s32 mb2ev_TeresaStarSteal(s32 playerNo) {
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
                SprPosSet(groups[i], 0, mb2_booPos[i].x, mb2_booPos[i].y);
                HuSprAlphaSet(groups[i], 0, 0);
            }
        }
        HuAudFXPlay(887);
        for (j = 0; j < 17; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb2_booSteps[i].x + mb2_booPos[i].x,
                              j * mb2_booSteps[i].y + mb2_booPos[i].y);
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
                    SprPosSet(groups[i], 0, mb2_booSteps[i].x * 16.0f + mb2_booPos[i].x,
                              mb2_booSteps[i].y * 16.0f + mb2_booPos[i].y +
                                  2.0f * sinf((j * 90) * 0.017453292519943295));
                }
            }
            HuPrcVSleep();
        }
        for (j = 16; j >= 0; j--) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb2_booSteps[i].x + mb2_booPos[i].x,
                              j * mb2_booSteps[i].y + mb2_booPos[i].y);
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
        SprPosSet(group, 0, mb2_booPos[playerNo].x, mb2_booPos[playerNo].y);
        HuSprAlphaSet(group, 0, 0);
        HuAudFXPlay(887);
        for (k = 0; k < 17; k++) {
            SprPosSet(group, 0, k * mb2_booSteps[playerNo].x + mb2_booPos[playerNo].x,
                      k * mb2_booSteps[playerNo].y + mb2_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 255);
        gPlayers[playerNo].stars--;
        MBPlayerVibrate(playerNo, 5);
        HuAudFXPlay(228);
        for (k = 0; k < 30; k++) {
            SprPosSet(group, 0, mb2_booSteps[playerNo].x * 16.0f + mb2_booPos[playerNo].x,
                      mb2_booSteps[playerNo].y * 16.0f + mb2_booPos[playerNo].y +
                          2.0f * sinf((k * 90) * 0.017453292519943295));
            HuPrcVSleep();
        }
        for (k = 16; k >= 0; k--) {
            SprPosSet(group, 0, k * mb2_booSteps[playerNo].x + mb2_booPos[playerNo].x,
                      k * mb2_booSteps[playerNo].y + mb2_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        SprKill(group);
        SprAnimKill(playerAnim);
        return 1;
    }
}

// Closes the message window.
void mb2ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// Boo steals coins from a player, who can save some by pressing A quickly. Returns the coins, -1 for all.
s32 mb2ev_TeresaCoinSteal(s32 playerIndex) {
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
    SprPosSet(booGrp, 0, mb2_booPos[playerIndex].x, mb2_booPos[playerIndex].y);
    HuSprAlphaSet(booGrp, 0, 0);

    playerGrp = SprCreate(1, 5);
    playerShown = 0;
    data = DataRead(mb2_characterFiles[gPlayers[playerIndex].character]);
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
              mb2_booPos[playerIndex].x - (mb2_booSteps[playerIndex].x * 16.0f) - 8.0f,
              mb2_booPos[playerIndex].y + (mb2_booSteps[playerIndex].y * 16.0f));
    HuSprAlphaSet(playerGrp, 0, 0);

    for (i = 0; i < 17; i++) {
        SprPosSet(booGrp, 0, (i * mb2_booSteps[playerIndex].x) + mb2_booPos[playerIndex].x,
                  (i * mb2_booSteps[playerIndex].y) + mb2_booPos[playerIndex].y);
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
                      (mb2_booSteps[playerIndex].x * 16.0f) + mb2_booPos[playerIndex].x,
                      (mb2_booSteps[playerIndex].y * 16.0f) + mb2_booPos[playerIndex].y +
                          (sinf((i * 90) * 0.017453292519943295) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (mb2_booSteps[playerIndex].x * 16.0f) + mb2_booPos[playerIndex].x +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb2_booSteps[playerIndex].y * 16.0f) + mb2_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      mb2_booPos[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb2_booSteps[playerIndex].y * 16.0f) + mb2_booPos[playerIndex].y);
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
                SprPosSet(playerGrp, 0, mb2_booPos[playerIndex].x - 8.0f,
                          (mb2_booSteps[playerIndex].y * 16.0f) + mb2_booPos[playerIndex].y);
            }
        }
        if ((state == 0) && (playerShown == 1)) {
            HuSprAnmSet(playerGrp, 0, 0, 0);
            HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
            playerShown = 0;
            SprPosSet(playerGrp, 0,
                      mb2_booPos[playerIndex].x - (mb2_booSteps[playerIndex].x * 16.0f) - 8.0f,
                      (mb2_booSteps[playerIndex].y * 16.0f) + mb2_booPos[playerIndex].y);
        }
        HuPrcVSleep();
    }

    MBPlayerVibrateObjKill(vib);
    omAddPrcObj(mb2ev_MesWinCloseProc, 0x1000, 0, 0);

    if (presses == 0) {
        for (i = 16; i >= 0; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb2_booSteps[playerIndex].x) + mb2_booPos[playerIndex].x,
                      (i * mb2_booSteps[playerIndex].y) + mb2_booPos[playerIndex].y);
            HuSprAlphaSet(booGrp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 16; i >= -16; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb2_booSteps[playerIndex].x) + mb2_booPos[playerIndex].x,
                      (i * mb2_booSteps[playerIndex].y) + mb2_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      ((i - 16) * mb2_booSteps[playerIndex].x) + mb2_booPos[playerIndex].x - 8.0f,
                      (i * mb2_booSteps[playerIndex].y) + mb2_booPos[playerIndex].y);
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
    for (i = 0; i < sizeof(mb2_stealTurnCoins) / sizeof(mb2_stealTurnCoins[0]); i++) {
        if ((GwSystem.current_turn >= mb2_stealTurnCoins[i][0]) && (GwSystem.current_turn <= mb2_stealTurnCoins[i][1])) {
            break;
        }
    }
    playerShown = mb2_stealTurnCoins[i][2];
    for (i = 0; i < sizeof(mb2_stealPressCoins) / sizeof(mb2_stealPressCoins[0]); i++) {
        if ((presses >= mb2_stealPressCoins[i][0]) && (presses <= mb2_stealPressCoins[i][1])) {
            break;
        }
    }
    playerShown -= mb2_stealPressCoins[i][2];
    if (playerShown >= gPlayers[playerIndex].coins) {
        playerShown = -1;
    }
    return playerShown;
}

// A coin flies with the Boo.
void mb2ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb2_stolenCoin);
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
void mb2ev_TeresaCoinCreate(Object *boo) {
    Process *process = omAddPrcObj(mb2ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = boo;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb2ev_TeresaEvent(void) {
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
    choice = 0;
    diceShown = MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    kind = -1;
    if (space != 0x7D) {
        lookSpace = -1;
        boo = MBModelLinkCreate(mb2_teresa);
        MBModelDispOff(boo);
        boo->velocity.x = 10.0f;
        spaceData = GetSpaceData(space);
        HuVecCopyXYZ(&boo->coords, spaceData->coords.x, spaceData->coords.y + 10.0f, spaceData->coords.z);
    } else {
        kind = 0;
        lookSpace = 0x5C;
        boo = mb2_teresas[0];
    }
    HuAudFXPlay(0xEB);
    mb2ev_TeresaFadeIn(boo);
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
        choice = mb2_ComTeresaChoice(enabled);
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
                victim = mb2_ComPlayerChoice(choice, enabled);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (victim) {
                    case -1:
                        goto retry;
                    case 3:
                        if (kind == -1) {
                            mb2_MapViewNoReturn();
                            HuWinPauseF = 1;
                            omAllPause();
                        } else {
                            mb2_MapView();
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
                mb2ev_TeresaFadeOut(boo);
                if (choice == 0) {
                    coins = mb2ev_TeresaCoinSteal(mb2_otherPlayers[system->current_player_index][victim]);
                    mb2ev_TeresaFadeIn(boo);
                    if (coins == -1) {
                        coins = gPlayers[mb2_otherPlayers[system->current_player_index][victim]].coins;
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, 0x6BF, (s32)text[0], 0, 0, 0, 0);
                    } else {
                        for (i = 0; i < sizeof(mb2_stealMessages) / sizeof(mb2_stealMessages[0]); i++) {
                            if (system->current_turn >= mb2_stealMessages[i].firstTurn && system->current_turn <= mb2_stealMessages[i].lastTurn &&
                                coins >= mb2_stealMessages[i].minCoins && coins <= mb2_stealMessages[i].maxCoins) {
                                break;
                            }
                        }
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, mb2_stealMessageNos[mb2_stealMessages[i].message - 7], (s32)text[0], 0, 0, 0, 0);
                    }
                    MBDlgWinClose();
                    MBDlgWinKill();
                    step = coins / 90.0f;
                    progress = 0.0f;
                    mb2_stolenCoin = MBModelCreate(24, NULL);
                    MBModelTempAllocFree(mb2_stolenCoin);
                    MBModelDispOff(mb2_stolenCoin);
                    vibrate = MBPlayerVibrateObjCreate(mb2_otherPlayers[system->current_player_index][victim], 3, 5);
                    while (coins != 0) {
                        progress += step;
                        if (progress >= 1.0f) {
                            progress -= 1.0f;
                            mb2ev_TeresaCoinCreate(boo);
                            MBCoinTakeCreate(system->current_player_index, 1);
                            MBCoinTakeCreateSound(mb2_otherPlayers[system->current_player_index][victim], -1, 0);
                            coins--;
                        }
                        HuPrcVSleep();
                    }
                    MBPlayerVibrateObjKill(vibrate);
                    HuPrcSleep(20);
                    MBModelKill(mb2_stolenCoin);
                    MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
                    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                    HuPrcSleep(5);
                    CharFXPlay(0x103, gPlayers[system->current_player_index].character);
                    HuPrcSleep(45);
                } else {
                    mb2ev_TeresaStarSteal(mb2_otherPlayers[system->current_player_index][victim]);
                    mb2ev_TeresaFadeIn(boo);
                    mb2_isTeresaStar = 1;
                    mb2ev_StarGetStart(boo);
                    mb2_isTeresaStar = 0;
                }
                if (kind == -1) {
                    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                }
                break;
            case 2:
                mb2ev_TeresaFadeOut(boo);
                MBDlgWinExec(CHAR_BOO, 0x6B7);
                break;
            case 3:
                if (kind == -1) {
                    mb2_MapViewNoReturn();
                    HuWinPauseF = 1;
                    omAllPause();
                } else {
                    mb2_MapView();
                }
                goto retry;
        }
    }
    if (choice != 2) {
        mb2ev_TeresaFadeOut(boo);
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
void mb2ev_KeyGate1Close(void) {
    mb2ev_KeyGateClose(0);
}

// Closes gate 2.
void mb2ev_KeyGate2Close(void) {
    mb2ev_KeyGateClose(1);
}

// Starts a sparkle.
omObjData *mb2ev_SparkleCreate(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, mb2ev_SparkleMain);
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
void mb2ev_SparkleMain(omObjData *omObj) {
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
void mb2ev_ItemMajinLamp(void) {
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
    mb2ev_ItemUseShow();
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
            mb2ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        angle += 20;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(255, 255, 255);
    MBMasuLinkFind(mb2_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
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
            mb2ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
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
void mb2ev_ItemMajinLampStar(void) {
    GW_SYSTEM *system = &GwSystem;

    mbStarLampF = 1;
    MBMasuEventCall(mb2_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], 1);
    mbStarLampF = 0;
    if (MBExitTypeGet() >= 0) {
        HuPrcSleep(-1);
    }
}

// Item: the Warp Block. The player hits a block that picks another player and both change places. The space where the player lands works as if the player had walked there.
void mb2ev_ItemWarpBlock(void) {
    s32 playerNo;
    s16 space;
    GW_PLAYER *player;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    mb2ev_ItemUseShow();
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
void mb2ev_ItemMove(void) {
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
Process *mb2ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    ItemMoveWork *work;

    process = omAddPrcObj(mb2ev_ItemMove, 0x4001, 0, 0x40);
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
void mb2ev_ItemEatShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb2_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(group, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, 30));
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
void mb2ev_ItemUseShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    s32 alpha;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb2_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y);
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
    mb2ev_ItemMoveCreate(group, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, mb2_itemUsePos[system->current_player_index].x, mb2_itemUsePos[system->current_player_index].y, 30);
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
void mb2ev_ItemChestTake(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb2_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb2_itemChestPos[system->current_player_index].x, mb2_itemChestPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(group, mb2_itemChestPos[system->current_player_index].x, mb2_itemChestPos[system->current_player_index].y, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, 30));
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
void mb2ev_ItemBellShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 j;

    group = SprCreate(1, 5);
    data = DataRead(mb2_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(group, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, 30));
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
void mb2ev_ItemPlunderChest(void) {
    GW_SYSTEM *system = &GwSystem;
    s8 players[MAX_PLAYERS];
    char loser[16];
    char taker[16];
    Object *obj;
    s32 count;
    s32 i;

    count = 0;
    mb2ev_ItemUseShow();
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(-1, mb2_itemUsePos[system->current_player_index].x, mb2_itemUsePos[system->current_player_index].y, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, 1));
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
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(-1, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, mb2_itemChestPos[system->current_player_index].x, mb2_itemChestPos[system->current_player_index].y, 5));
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
    mb2ev_ItemChestTake();
}

// The player turns into Bowser.
void mb2ev_KSuitStart(void) {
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
void mb2ev_KSuitEnd(void) {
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
void mb2ev_ItemBombCreate(void) {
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
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(-1, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, 1));
    HuPrcChildWatch();
    HuAudFXPlay(25);
    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index, i * 25);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 256);
    MBPlayerMotionSet(CUR_PLAYER, 3, 0);
    HuPrcSleep(30);
    MBDlgResultWinExec(mb2_koopaMessages[system->current_board_index]);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(-1, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, 30));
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
void mb2ev_ItemBombMain(void) {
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
            HuPrcChildLink(HuPrcCurrentGet(), mb2ev_ItemMoveCreate(-1, mb2_itemPlayerPos[system->current_player_index].x, mb2_itemPlayerPos[system->current_player_index].y, mb2_itemPos[system->current_player_index].x, mb2_itemPos[system->current_player_index].y, 30));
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
        mb2ev_FakeStarVanish();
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
    MBMasuLinkFind(mb2_starEventSpaces[system->current_star_space], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    space = GetSpaceData(mb2_starEventSpaces[system->current_star_space]);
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
    MBDlgWinExec(mb2_koopaFaces[system->current_board_index], mb2_koopaMessages[system->current_board_index] + 1);
    MBKSuitMotionSet(-1, 2);
    HuPrcVSleep();
    MBDiceNumSet(system->current_player_index, 3);
}

// Bowser disappears in smoke.
void mb2ev_KoopaVanish(void) {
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
    MBDlgResultWinExec(mb2_koopaMessages[GwSystem.current_board_index] + 8);
    mbBoardData.koopaTalkF = 0;
}

// Bowser takes the coins of the players on his space.
void mb2ev_KSuitCoinSteal(void) {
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
            MBDlgWinInsertCreate(mb2_koopaFaces[system->current_board_index], mb2_koopaMessages[system->current_board_index] + 6, (s32)names[0], 0, 0, 0, 0);
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
            MBDlgWinExec(mb2_koopaFaces[system->current_board_index], mb2_koopaMessages[system->current_board_index] + 7);
        }
    } else {
        names[0][0] = names[1][0] = names[2][0] = names[3][0] = 0;
        for (i = 0; i < count; i++) {
            names[i][0] = 24;
            names[i][1] = gPlayers[players[i]].character;
            names[i][2] = 0;
        }
        MBDlgWinInsertCreate(mb2_koopaFaces[system->current_board_index], mb2_koopaMessages[system->current_board_index] + 1 + count, (s32)names[0], (s32)names[1], (s32)names[2], (s32)names[3], 0);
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
void mb2ev_ItemMasuEvent(void) {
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

// Computer: works out how much it pays.
s32 mb2ev_ComTollCalc(s32 index) {
    GW_SYSTEM *system = &GwSystem;
    s32 chance;
    s32 bid;

    chance = MBRand(100.0f);
    if (mbBoardData.data[index] + 40 < gPlayers[system->current_player_index].coins) {
        if (gPlayers[system->current_player_index].cpu_difficulty2 == 0) {
            if (chance < 80) {
                bid = 1;
            } else if (chance < 95) {
                bid = 2;
            } else {
                bid = 3;
            }
        } else {
            if (chance < 60) {
                bid = 1;
            } else if (chance < 80) {
                bid = 2;
            } else if (chance < 90) {
                bid = 3;
            } else {
                bid = 4;
            }
        }
    } else if (mbBoardData.data[index] + 20 < gPlayers[system->current_player_index].coins) {
        if (gPlayers[system->current_player_index].cpu_difficulty2 == 0) {
            if (chance < 80) {
                bid = 1;
            } else if (chance < 95) {
                bid = 2;
            } else {
                bid = 3;
            }
        } else {
            if (chance < 70) {
                bid = 1;
            } else if (chance < 90) {
                bid = 2;
            } else {
                bid = 3;
            }
        }
    } else {
        if (gPlayers[system->current_player_index].cpu_difficulty2 == 0) {
            bid = 1;
        } else if (chance < 80) {
            bid = 1;
        } else if (chance < 95) {
            bid = 2;
        } else {
            bid = 3;
        }
    }
    bid += mbBoardData.data[index];
    if (bid > 999) {
        bid = 999;
    }
    if (bid > gPlayers[system->current_player_index].coins) {
        bid = gPlayers[system->current_player_index].coins;
    }
    return bid;
}

// TRUE if the player has at least this many coins more than the last toll.
s32 mb2ev_TollEnoughCheck(s16 index, s16 offset) {
    return BoardSpaceGet(-1, mbBoardData.data[index] + offset) != 0;
}

// Computer: conditions for the decision at the toll, which test how many coins the player has more than the last toll.
s32 mb2ev_ComToll1Plus24Check(void) {
    return mb2ev_TollEnoughCheck(1, 24);
}

s32 mb2ev_ComToll1Plus20Check(void) {
    return mb2ev_TollEnoughCheck(1, 20);
}

s32 mb2ev_ComToll1Plus10Check(void) {
    return mb2ev_TollEnoughCheck(1, 10);
}

s32 mb2ev_ComToll2Plus30Check(void) {
    return mb2ev_TollEnoughCheck(2, 30);
}

s32 mb2ev_ComToll2Plus24Check(void) {
    return mb2ev_TollEnoughCheck(2, 24);
}

s32 mb2ev_ComToll2Plus20Check(void) {
    return mb2ev_TollEnoughCheck(2, 20);
}

// Computer: works out its answer at the toll.
s32 mb2ev_ComTollChoiceCalc(s32 kind) {
    s32 choice;

    if (kind == 1) {
        choice = MBComTreeExec(mb2_comTollTree1);
    } else {
        choice = MBComTreeExec(mb2_comTollTree2);
    }
    return choice + 1;
}

// Computer: chooses its answer at the toll.
s32 mb2ev_ComTollChoice(s32 no) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb2ev_ComTollChoiceCalc(no);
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

// A toll guide appears.
void mb2ev_TollGuideShow(s32 index) {
    Object *obj = mb2_tollGuides[index];
    f32 size;
    f32 amount;
    s32 angle;

    HuAudFXPlay(0x36D);
    size = (mbBoardData.data[index + 1] + 50.0f) / 50.0f;
    if (size > 2.0f) {
        size = 2.0f;
    }
    MBModelDispOn(obj);
    HuVecCopyXYZ(&obj->scale, 0.0f, 0.0f, 0.0f);
    for (angle = 0, amount = 1.0f; angle < 1081; angle += 45) {
        HuVecCopyXYZ(&obj->scale, (sindf(angle) * amount + 1.0f) * size, (sindf(angle) * amount + 1.0f) * size, (sindf(angle) * amount + 1.0f) * size);
        HuPrcVSleep();
        amount -= 0.041666668f;
    }
}

// A toll guide disappears.
void mb2ev_TollGuideHide(s32 index) {
    Object *obj = mb2_tollGuides[index];
    f32 size;
    f32 amount;
    s32 angle;

    HuAudFXPlay(0x36E);
    size = (mbBoardData.data[index + 1] + 50.0f) / 50.0f;
    if (size > 2.0f) {
        size = 2.0f;
    }
    MBModelDispOn(obj);
    HuVecCopyXYZ(&obj->scale, 0.0f, 0.0f, 0.0f);
    for (angle = 180, amount = 0.0f; angle < 271; angle += 5) {
        HuVecCopyXYZ(&obj->scale, (sindf(angle) * amount + 1.0f) * size, (sindf(angle) * amount + 1.0f) * size, (sindf(angle) * amount + 1.0f) * size);
        HuPrcVSleep();
        amount += 0.055555556f;
    }
    MBModelDispOff(obj);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb2ev_TollEvent(void) {
    s32 guide = 0;
    s32 tollNo = 0;
    char text[16];
    GW_SYSTEM *system;
    s16 space;
    s32 target;
    s32 lookSpace;
    s32 choice;
    s32 amount;
    s32 shown;
    s32 delay;
    s32 steps;
    f32 scale;

    space = MBMasuCurGet();
    system = &GwSystem;
    target = 0;
    lookSpace = 0;
    if (system->current_player_index == 4) {
        switch (space) {
            case 0x78:
                MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
                break;
            case 0x7A:
                MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
                break;
        }
    } else {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        switch (space) {
            case 0x78:
                lookSpace = 0x6F;
                tollNo = 1;
                guide = 0;
                break;
            case 0x7A:
                lookSpace = 0x70;
                tollNo = 2;
                guide = 1;
                break;
        }
        mb2ev_TollGuideShow(guide);
        MBPlayerTurnMasu(CUR_PLAYER, 8, lookSpace);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        HuAudFXPlay(0xE5);
        if (mbBoardData.data[tollNo] >= 999) {
            MBDlgWinExec(CHAR_THWOMP, 0x9C);
            if (tollNo == 1) {
                MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
            } else {
                MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
            }
        } else if (mbBoardData.data[tollNo] >= gPlayers[system->current_player_index].coins) {
            sprintf(text, "%d", mbBoardData.data[tollNo] + 1);
            MBDlgWinInsertCreate(CHAR_THWOMP, 0x9B, (s32)text, 0, 0, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            if (tollNo == 1) {
                MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
            } else {
                MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
            }
        } else {
retry:
            sprintf(text, "%d", mbBoardData.data[tollNo] + 1);
            MBDlgWinInsertCreate(CHAR_THWOMP, 0x9A, (s32)text, 0, 0, 0, 0);
            choice = mb2ev_ComTollChoice(tollNo);
            MBDlgWinClose();
            MBDlgWinKill();
            switch (choice) {
                case 0:
                    delay = 0;
                    mbItemBtnF = 0;
                    choice = -1;
                    shown = -1;
                    amount = mbBoardData.data[tollNo] + 1;
                    if (gPlayers[system->current_player_index].flags & PLAYER_IS_CPU) {
                        target = mb2ev_ComTollCalc(tollNo);
                    }
                    steps = 0;
                    sprintf(text, "%-3d", amount);
                    MBDlgWinInsertCreate(CHAR_THWOMP, 0x9E, (s32)text, 0, 0, 0, 0);
                    while (TRUE) {
                        if (shown != amount) {
                            sprintf(text, "%-3d", amount);
                            HuWinInsertMesSizeSet((u32)text, 0);
                            shown = amount;
                            HuWinMesClear(mbDlgWinId);
                            HuWinMesSet(mbDlgWinId, 0x9E, -1, -1);
                        }
                        if (gPlayers[system->current_player_index].flags & PLAYER_IS_CPU) {
                            if (steps == 0) {
                                HuPrcSleep(MBWinComWaitGet());
                            }
                            steps++;
                            if (delay == 16) {
                                if (target == amount) {
                                    choice = 1;
                                    HuAudFXPlay(3);
                                } else {
                                    amount++;
                                }
                                delay = 0;
                            }
                        } else {
                            if (HuPadBtnDown[gPlayers[system->current_player_index].port] & A_BUTTON) {
                                choice = 1;
                                HuAudFXPlay(3);
                            } else if (HuPadBtnDown[gPlayers[system->current_player_index].port] & B_BUTTON) {
                                choice = 0;
                                HuAudFXPlay(4);
                            } else if (ContBtnRep[gPlayers[system->current_player_index].port] & U_JPAD) {
                                if (gPlayers[system->current_player_index].coins >= amount + 1) {
                                    amount++;
                                }
                            } else if (ContBtnRep[gPlayers[system->current_player_index].port] & R_JPAD) {
                                if (gPlayers[system->current_player_index].coins >= amount + 10) {
                                    amount += 10;
                                } else {
                                    amount = gPlayers[system->current_player_index].coins;
                                }
                            } else if (ContBtnRep[gPlayers[system->current_player_index].port] & D_JPAD) {
                                if (mbBoardData.data[tollNo] + 1 <= amount - 1) {
                                    amount--;
                                }
                            } else if (ContBtnRep[gPlayers[system->current_player_index].port] & L_JPAD) {
                                if (amount - 10 >= mbBoardData.data[tollNo] + 1) {
                                    amount -= 10;
                                } else {
                                    amount = mbBoardData.data[tollNo] + 1;
                                }
                            }
                            if (amount >= 1000) {
                                amount = 999;
                            }
                        }
                        if (choice != -1) {
                            break;
                        }
                        if (shown != amount) {
                            HuAudFXPlay(1);
                        }
                        delay++;
                        HuPrcVSleep();
                    }
                    MBDlgWinClose();
                    MBDlgWinKill();
                    mbItemBtnF = 1;
                    if (choice == 0) {
                        goto retry;
                    }
                    MBCoinChangeCreate(system->current_player_index, -amount);
                    MBCoinTakeCreate(system->current_player_index, -amount);
                    HuPrcSleep(30);
                    mbBoardData.data[tollNo] = amount;
                    scale = (mbBoardData.data[tollNo] + 50.0f) / 50.0f;
                    if (scale > 2.0f) {
                        scale = 2.0f;
                    }
                    HuVecCopyXYZ(&mb2_tollGuides[guide]->scale, scale, scale, scale);
                    MBDlgWinExec(CHAR_THWOMP, 0x9F);
                    mb2ev_TollGuideHide(guide);
                    if (tollNo == 1) {
                        MBMoveNextMasuSet(CUR_PLAYER, 10, 0);
                    } else {
                        MBMoveNextMasuSet(CUR_PLAYER, 6, 0);
                    }
                    break;
                case 1:
                    MBDlgWinExec(CHAR_THWOMP, 0x9D);
                    if (tollNo == 1) {
                        MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
                    } else {
                        MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
                    }
                    break;
                case 2:
                    mb2_MapView();
                    goto retry;
            }
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    }
    omDelPrcObj(NULL);
}

// Hides toll guide 1 in its own process.
void mb2ev_TollGuide1HideMain(void) {
    mb2ev_TollGuideHide(0);
    omDelPrcObj(NULL);
}

// Starts to hide toll guide 1.
void mb2ev_TollGuide1Leave(void) {
    if (GwSystem.current_player_index != 4) {
        omAddPrcObj(mb2ev_TollGuide1HideMain, 0x1005, 0, 0);
    }
}

// Hides toll guide 2 in its own process.
void mb2ev_TollGuide2HideMain(void) {
    mb2ev_TollGuideHide(1);
    omDelPrcObj(NULL);
}

// Starts to hide toll guide 2.
void mb2ev_TollGuide2Leave(void) {
    if (GwSystem.current_player_index != 4) {
        omAddPrcObj(mb2ev_TollGuide2HideMain, 0x1005, 0, 0);
    }
}

// Moves the dolphin up and down.
void mb2ev_DolphinSwim(omObjData *omObj) {
    mb2_dolphin->velocity.x = sindf(omObj->rot.y);
    omObj->rot.y += 2.0f;
    if (omObj->rot.y >= 360.0f) {
        omObj->rot.y -= 360.0f;
    }
}

/* takes the current player over the water on one of three rides, for up to five coins */
void mb2ev_DolphinEvent(void) {
    s32 path = 0;
    char text[16];
    Vec dir;
    Vec landDir;
    GW_SYSTEM *system;
    GW_PLAYER *player;
    SpaceData *start;
    SpaceData *board;
    SpaceData *leave;
    Object *wake;
    omObjData *sway;
    MBVibrateWork *vibrate;
    s16 space;
    s32 i;

    space = MBMasuCurGet();
    player = BoardPlayerGet(-1);
    system = &GwSystem;
    switch (space) {
        case 3:
            path = 0;
            break;
        case 20:
            path = 1;
            break;
        case 29:
            path = 2;
            break;
    }
    MBPlayerMotionSet(-1, -1, 2);
    MBPlayerTurnMasu(-1, 8, mb2_dolphinPierSpaces[path * 2]);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
    HuPrcChildWatch();
    start = GetSpaceData(mb2_dolphinPierSpaces[path * 2]);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &start->coords, &player->player_obj->coords, 10);
    MBPlayerMotionSet(-1, 0, 2);
    HuPrcSleep(10);
    MBPlayerMotionSet(-1, -1, 2);
    mb2_dolphin = MBModelCreate(126, NULL);
    wake = MBModelCreate(125, NULL);
    board = GetSpaceData(mb2_dolphinStartSpaces[path * 2]);
    leave = GetSpaceData(mb2_dolphinStartSpaces[path * 2 + 1]);
    HuVecCopy3F(&mb2_dolphin->coords, &board->coords);
    HuVecCopy3F(&wake->coords, &board->coords);
    MBVecDirGet(&board->coords, &start->coords, &mb2_dolphin->rot);
    mb2_dolphin->velocity.x = -25.0f;
    Hu3DModelAttrChange(wake->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
    Hu3DModelRemakeStatic(wake->omObj1->model[0]);
    HuAudFXPlay(0x3AD);
    while (mb2_dolphin->velocity.x < 0.0f) {
        mb2_dolphin->velocity.x += 1.0f;
        HuPrcVSleep();
    }
    sway = omAddObj(0x6000, 0, 0, -1, mb2ev_DolphinSwim);
    sway->rot.y = 0.0f;
    MBVecDirGet(&start->coords, &board->coords, &dir);
    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 1);
    HuPrcSleep(1);
    if (gPlayers[system->current_player_index].coins >= 5) {
        MBDlgWinExec(CHAR_SUSHI, 0xFA);
        MBCoinChangeCreate(system->current_player_index, -5);
        MBCoinTakeCreate(system->current_player_index, -5);
        HuPrcSleep(30);
    } else if (gPlayers[system->current_player_index].coins != 0) {
        sprintf(text, "%d", gPlayers[system->current_player_index].coins);
        MBDlgWinInsertCreate(CHAR_SUSHI, 0xFB, (s32)text, 0, 0, 0, 0);
        MBDlgWinPromptWait();
        MBDlgWinPromptWait();
        MBDlgWinClose();
        MBDlgWinKill();
        MBCoinChangeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
        MBCoinTakeCreate(system->current_player_index, -gPlayers[system->current_player_index].coins);
        HuPrcSleep(30);
    } else {
        MBDlgWinExec(CHAR_SUSHI, 0xFC);
    }
    MBVecDirGet(&board->coords, &leave->coords, &dir);
    MBVecTurnCreate(&mb2_dolphin->rot, &dir, &mb2_dolphin->rot, 30);
    HuPrcSleep(30);
    MBPlayerMotionSet(-1, 2, 0);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &board->coords, &player->player_obj->coords, 20);
    player->player_obj->velocity.y = 5.5f;
    player->player_obj->velocity.z = -0.5f;
    CharFXPlayPlayer(0x42, system->current_player_index);
    HuPrcSleep(18);
    player->player_obj->velocity.y = 0.0f;
    player->player_obj->velocity.z = 0.0f;
    MBPlayerMotionSet(-1, -1, 2);
    player->player_obj->flags |= 1;
    mb2_isDolphinRide = 1;
    HuPrcSleep(10);
    vibrate = MBPlayerVibrateObjCreate(-1, 1, 5);
    MBPlayerPosMoveCreate(&mb2_dolphin->coords, &leave->coords, &mb2_dolphin->coords, 60);
    MBPlayerPosMoveCreate(&wake->coords, &leave->coords, &wake->coords, 60);
    HuPrcSleep(60);
    MBPlayerVibrateObjKill(vibrate);
    MBVecDirGet(&board->coords, &start->coords, &dir);
    start = GetSpaceData(mb2_dolphinPierSpaces[path * 2 + 1]);
    mb2_isDolphinRide = 0;
    player->player_obj->flags &= ~1;
    MBPlayerMotionSet(-1, 2, 0);
    MBVecDirGet(&leave->coords, &start->coords, &landDir);
    MBVecTurnCreate(&player->player_obj->rot, &landDir, &player->player_obj->rot, 10);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &start->coords, &player->player_obj->coords, 20);
    player->player_obj->velocity.y = 5.5f;
    player->player_obj->velocity.z = -0.55f;
    CharFXPlayPlayer(0x42, system->current_player_index);
    HuPrcSleep(10);
    HuAudFXPlay(0x3AD);
    for (i = 0; i < 10; i++) {
        mb2_dolphin->coords.y -= 1.0f;
        HuPrcVSleep();
    }
    MBPlayerMotionSet(-1, 0, 2);
    MBMasuLinkFind(mb2_dolphinEndSpaces[path], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    for (i = 0; i < 4; i++) {
        if (i != system->current_player_index) {
            MBPlayerPosFixSet(i, 10);
        }
    }
    leave = GetSpaceData(mb2_dolphinEndSpaces[path]);
    MBVecDirGet(&start->coords, &leave->coords, &landDir);
    MBVecTurnCreate(&player->player_obj->rot, &landDir, &player->player_obj->rot, 1);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &leave->coords, &player->player_obj->coords, 10);
    for (i = 0; i < 10; i++) {
        mb2_dolphin->coords.y -= 1.0f;
        HuPrcVSleep();
    }
    MBPlayerMotionSet(-1, -1, 2);
    omDelObj(sway);
    MBModelKill(mb2_dolphin);
    MBModelKill(wake);
    omDelPrcObj(NULL);
}

// Hides a player after a time.
void mb2ev_PlayerHideWait(omObjData *obj) {
    GW_PLAYER *player;

    player = BoardPlayerGet(obj->work[0]);
    if (obj->work[1] == 0) {
        MBModelDispOff(player->player_obj);
        omDelObj(obj);
    }
    obj->work[1]--;
}

// A player is hit by the cannon and has to go back to the start.
void mb2ev_CannonPlayerHit(s32 playerNo) {
    Vec pos;
    Vec rot;
    GW_PLAYER *player = BoardPlayerGet(playerNo);
    omObjData *obj;

    CharFXPlayPlayer(0x111, playerNo);
    HuAudFXPlay(0x3AB);
    MBPlayerVibrate(playerNo, 3);
    obj = omAddObj(0x1000, 0, 0, -1, mb2ev_PlayerHideWait);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->work[0] = playerNo;
    obj->work[1] = 30;
    pos.x = 1.0f;
    pos.y = 2.0f;
    pos.z = 0.0f;
    HuVecMulScalar(&pos, 100.0f, &pos);
    HuVecAdd(&pos, &player->player_obj->coords, &pos);
    MBVecDirGet(&player->player_obj->coords, &pos, &rot);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &pos, &player->player_obj->coords, 30);
    player->cur_chain_index = 0;
    player->cur_space_index = 0;
    player->next_chain_index = 0;
    player->next_space_index = 1;
    player->player_obj->flags |= 1;
    MBMotionSet(player->player_obj, 4, 2);
}

// The cannon shoots at spaces and hits the players there.
void mb2ev_CannonShot(s32 path) {
    Vec target[MAX_PLAYERS];
    Vec playerPos;
    s16 *spaces = mb2_cannonPaths[path];
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    VecTbl4 dirs = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } } };
    SpaceData *space;
    SpaceData *cannon;
    Object *ball;
    s32 allHits;
    s32 hits;
    s32 effect;
    s32 i;
    s32 j;

    MBStatusHideAll();
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.0f));
    HuPrcChildWatch();
    HuVecCopyXYZ(&target[0], 0.0f, 0.0f, 0.0f);
    for (i = 0; spaces[i] != -1; i++) {
        space = GetSpaceData(spaces[i]);
        target[0].x += space->coords.x;
        target[0].y += space->coords.y;
        target[0].z += space->coords.z;
    }
    target[0].x /= i;
    target[0].y /= i;
    target[0].z /= i;
    target[0].x += mb2_cannonTargetOfs[path].x;
    target[0].z += mb2_cannonTargetOfs[path].y;
    HuVecCopy3F(&playerPos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&target[0]);
    MBCameraSpeedSet(3.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    MBCameraSpeedSet(-1.0f);
    allHits = 0;
    cannon = GetSpaceData(mb2_cannonSpaces[path]);
    MBEffSlotInit();
    effect = MBEffSlotCreate(0xA015F, 4);
    for (i = 0; spaces[i] != -1; i++) {
        hits = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            player = BoardPlayerGet(j);
            if (MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index) == spaces[i]) {
                allHits |= 1 << j;
                hits |= 1 << j;
            }
        }
        if (hits != 0) {
            HuAudFXPlay(0x3AA);
            mb2ev_SparkleCreate(&cannon->coords, 0.1f, 4.0f, 1, dirs.v);
            ball = MBModelCreate(127, NULL);
            HuVecCopy3F(&ball->coords, &cannon->coords);
            MBPlayerPosMoveCreate(&ball->coords, &GetSpaceData(spaces[i])->coords, &ball->coords, 30);
            ball->velocity.y = 9.0f;
            ball->velocity.z = -0.6f;
            HuPrcSleep(27);
            MBModelDispOff(ball);
            for (j = 0; j < MAX_PLAYERS; j++) {
                if (hits & (1 << j)) {
                    player = BoardPlayerGet(j);
                    mb2ev_CannonPlayerHit(j);
                    MBEffSlotStart(effect, player->player_obj->coords.x, player->player_obj->coords.y, player->player_obj->coords.z, 4);
                }
            }
            HuPrcSleep(3);
            MBModelKill(ball);
        }
    }
    HuPrcSleep(30);
    MBEffSlotKill(effect);
    HmfSprClose();
    InitFadeOut(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(2);
    space = GetSpaceData(MBMasuLinkMasuIdGet(0, 0));
    MBCameraFocusStaticPosSet(&space->coords);
    HuPrcSleep(5);
    MBStatusShowAll();
    InitFadeIn(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (allHits & (1 << i)) {
            MBPlayerForwardSet(i);
            player = BoardPlayerGet(i);
            MBModelDispOn(player->player_obj);
            player->player_obj->flags &= ~1;
            HuVecCopyXYZ(&player->player_obj->coords, space->coords.x + mb2_cannonPlayerOfs[i].x, 120.0f, space->coords.z + mb2_cannonPlayerOfs[i].y);
            HuVecCopyXYZ(&target[i], player->player_obj->coords.x, 0.0f, player->player_obj->coords.z);
            MBPlayerPosMoveCreate(&player->player_obj->coords, &target[i], &player->player_obj->coords, 10);
        }
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (allHits & (1 << i)) {
            CharFXPlayPlayer(0xFC, i);
        }
    }
    HuPrcSleep(10);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (allHits & (1 << i)) {
            HuAudFXPlayPlayerChecked(0xA6, i);
        }
    }
    HuPrcSleep(50);
    omDelPrcObj(NULL);
}

// The cannon shoots at the first group of spaces.
void mb2ev_Cannon1Event(void) {
    mb2ev_CannonShot(0);
}

// The cannon shoots at the second group of spaces.
void mb2ev_Cannon2Event(void) {
    mb2ev_CannonShot(1);
}

// Shows the board and the first star in the opening.
void mb2ev_OpStarMapView(void) {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb2_mapScissor);
    mb2_ObjectSetup();
    MBStart(2);
    omAddPrcObj(mb2ev_StarShow, 0x1005, 0x1000, 0);
}

// Computer: checks if it uses its item now.
s32 mb2_ComItemUseCheck(void) {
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
                if (MBComTreeExec(mb2_comGoldMushroomTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_BOWSER_SUIT:
            if (system->total_turns != system->current_turn) {
                if (MBComTreeExec(mb2_comKSuitTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_WARP_BLOCK:
            if (MBComTreeExec(mb2_comWarpBlockTree) != 0) {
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
            if (MBComTreeExec(mb2_comMajinLampTree) != 0 || gPlayers[playerNo].coins < 20) {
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
s32 mb2_ComShopItemCalc(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s32 slot;
    s32 i;
    s32 item;
    s32 otherSlot;

    player = BoardPlayerGet(CUR_PLAYER);
    slot = -1;
    for (i = 0; i < mb2_comShopItemNums[player->character]; i++) {
        item = mb2_comShopItems[player->character][i];
        slot = mb2ev_ShopItemIndexGet(item);
        if (slot != -1 && mbItemPriceTbl[item] + 20 <= gPlayers[system->current_player_index].coins) {
            if (MBRandCheck100(mb2_comShopRates[player->character][i]) != 0) {
                break;
            }
        }
    }
    if (i == mb2_comShopItemNums[player->character]) {
        slot = -1;
    }
    if (slot != -1) {
        if (mb2ev_ShopItemIndexGet(ITEM_MAGIC_LAMP) == slot) {
            return slot + 1;
        }
        if (mb2ev_ShopItemIndexGet(ITEM_BOO_BELL) == slot && mbItemPriceTbl[ITEM_BOO_BELL] + 50 <= gPlayers[system->current_player_index].coins) {
            return slot + 1;
        }
    }
    if (MBComTreeExec(mb2_comBuyKeyTree) == 0 && gPlayers[system->current_player_index].coins >= mbItemPriceTbl[ITEM_SKELETON_KEY]) {
        otherSlot = mb2ev_ShopItemIndexGet(ITEM_SKELETON_KEY);
        if (otherSlot != -1) {
            return otherSlot + 1;
        }
    }
    if (slot != -1) {
        return slot + 1;
    }
    i = MBComTreeExec(mb2_comShopTree);
    if (i == 0) {
        for (; i < mb2_comShopItemNums[player->character]; i++) {
            item = mb2_comShopItems[player->character][i];
            slot = mb2ev_ShopItemIndexGet(item);
            if (slot != -1 && mbItemPriceTbl[item] <= gPlayers[system->current_player_index].coins) {
                if (MBRandCheck100(mb2_comShopRates[player->character][i]) != 0) {
                    return slot + 1;
                }
            }
        }
    }
    if (system->current_board_index == 4) {
        mb2_isComShopNoItem = 1;
        return mb2ev_ShopItemCountGet() + 2;
    }
    slot = mb2ev_ShopItemIndexGet(ITEM_MUSHROOM);
    if (slot != -1) {
        return slot + 1;
    }
    return 1;
}

// Computer: works out if it enters the shop.
s32 mb2_ComShopEnterCalc(void) {
    if (mb2_isComShopNoItem != 0) {
        mb2_isComShopNoItem = 0;
        return 2;
    }
    return MBComTreeExec(mb2_comShopEnterTree) + 1;
}
