/*
 * Horror Land, the third board.
 *
 * Day and night change on this board (DAY_... in mbBoardData.data[0]). The board, the guards on
 * the way and the Boos are set up for the time of the day. A dance with the ghosts in the graveyard
 * turns night into day, and the Darkness Lamp of the Mystery Mansion day into night, for 10 coins each.
 * Mr. I brings a player to a distant space for some coins: he rolls there and drives all players on his
 * way in front of him.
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

/* the time of the day, it changes the board */
enum {
    DAY_FIRST = 0, /* day */
    DAY_SECOND = 1,
    NIGHT_FIRST = 2, /* night */
    NIGHT_SECOND = 3
};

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

/* child process that follows one board object */
typedef struct FollowWork {
    /* 0x00 */ s32 index;
    /* 0x04 */ char unk_04[0xC];
} FollowWork;

typedef struct IntTbl4 {
    s32 v[4];
} IntTbl4;

typedef struct EscapeWork {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 start;
    /* 0x08 */ s32 order;
    /* 0x0C */ s32 path;
} EscapeWork;

/* what the coin theft message says, by turn and by stolen coins */
typedef struct StealMessage {
    /* 0x00 */ u8 firstTurn;
    /* 0x01 */ u8 lastTurn;
    /* 0x02 */ u8 minCoins;
    /* 0x03 */ u8 maxCoins;
    /* 0x04 */ u8 message;
} StealMessage;

extern s16 mb3_starFlags[]; // flag of each star place
extern s16 mb3_starEventSpaces[]; // space of the event of each star place
extern Object *mb3_star; // the star that is shown
extern Object *mb3_stars[]; // star of each place
extern s16 mb3_starShownFlags[]; // flag that hides the star of each place
extern s32 mb3_miniKoopaMapIcon; // picture of Baby Bowser or the false star on the map, -1 none
extern s32 mb3_keyGateSoundWaits[]; // pause before the second sound for each board
extern s32 mb3_keyGateStepSounds[]; // second sound of the opening gate for each board, -1 none
extern Object *mb3_keyGates[]; // the gates
extern s32 mb3_keyGateOpenSounds[]; // sound of the opening gate for each board, -1 none
extern s16 mb3_shopMapSpace; // space at the place of the item shop, for the map
extern s16 mb3_shopMapPos[][2]; // place of the item shop on the map
extern u8 *mb3_shopEnabled; // items of the shop that can be bought
extern s8 mb3_shopItems[][5]; // items of each shop, -1 none
extern s32 mb3_shopNo; // number of the shop
extern s32 mb3_isComShopNoItem; // the computer player found nothing to buy
extern DecisionTreeNonLeafNode mb3_comShopEnterTree[]; // decision of a computer player to enter the shop
extern s32 mb3_comStealType; // what a computer player lets Boo steal, 1 a star
extern DecisionTreeNonLeafNode mb3_comKeyTree[]; // decision of a computer player to use the key
extern DecisionTreeNonLeafNode mb3_comMrITree1[]; // decision of a computer player at the first Mr. I
extern DecisionTreeNonLeafNode mb3_comMrITree2[]; // decision of a computer player at the second Mr. I
extern DecisionTreeNonLeafNode mb3_comGhostTree[]; // decision of a computer player at the ghosts
extern DecisionTreeNonLeafNode mb3_comLampTree[]; // decision of a computer player at the lamp
extern s16 mb3_starPosSpaces[]; // space at the place of each star
extern s16 mb3_starMapPos[][2]; // place of each star on the map
extern Object *mb3_keyGate; // the gate that was created last
extern u8 mb3_keyGateModels[][2]; // model of the gate for each board
extern s16 mb3_keyGatePosSpaces[]; // space at the place of each gate
extern s16 mb3_keyGateSpaces[][2]; // two spaces beside each gate
extern s16 mb3_keyGateMapPos[][2]; // place of each skeleton gate on the map
extern s32 mb3_isFakeStar; // the star is the wrong one
extern s32 mb3_koopaMessages[]; // messages of Bowser on each board
extern s16 mb3_branch1Spaces[]; // spaces of the first branch
extern DecisionTreeNonLeafNode mb3_branch1ComTree[]; // decision of a computer player at the first branch
extern DecisionTreeNonLeafNode mb3_branch1KoopaTree[]; // decision of Baby Bowser at the first branch
extern s16 mb3_branch2Spaces[]; // spaces of the second branch
extern DecisionTreeNonLeafNode mb3_branch2ComTree[]; // decision of a computer player at the second branch
extern DecisionTreeNonLeafNode mb3_branch2KoopaTree[]; // decision of Baby Bowser at the second branch
extern s16 mb3_starSpaces[]; // space on which the star of each place stands
extern s16 mb3_earlyNoBlockSpaces[]; // spaces that never get one of the first five hidden blocks
extern s16 mb3_noBlockSpaces[]; // spaces that never get a hidden block
extern Vec2f mb3_booPos[]; // start places of Boo's picture for each player
extern s32 mb3_characterFiles[]; // picture of each character
extern Vec2f mb3_booSteps[]; // movement of Boo's picture per frame for each player
extern u8 mb3_stealTurnCoins[6][3]; // coins that Boo steals: first turn, last turn, coins
extern u8 mb3_stealPressCoins[14][3]; // coins saved by pressing A: fewest presses, most presses, coins
extern RectF mb3_mapScissor; // part of the screen that shows the map
extern MBHelpWin *mb3_branchHelp1; // first help text at a branch
extern MBHelpWin *mb3_branchHelp2; // second help text at a branch
extern MBHelpWin *mb3_branchHelp3; // third help text at a branch
extern MBHelpWin *mb3_branchHelp4; // fourth help text at a branch
extern MBHelpWin *mb3_branchHelp5; // fifth help text at a branch
extern s16 mb3_bankMapSpaces[]; // space at the place of each bank, for the map
extern s16 mb3_bankMapPos[][2]; // place of each bank on the map
extern Object *mb3_teresa; // the Boo that was created last
extern Object *mb3_teresas[]; // Boo of each place
extern Object *mb3_stolenCoin; // the coins that fly to Boo are copies of this one
extern Object *mb3_bankCoins[10]; // coins of the bank
extern Object *mb3_bankCoin; // the coin of the bank that was created last
extern s16 mb3_bankSpaces[]; // space at the place of the bank
extern Vec mb3_bankCoinOfs[]; // places of the coins of the bank
extern Vec mb3_bankCoinRots[]; // rotations of the coins of the bank
extern Object *mb3_guard; // the guard who was created last
extern Object *mb3_guards[]; // the guards
extern Vec2f mb3_itemChestPos[]; // places of the Plunder Chest, from which the player takes the item
extern Vec2f mb3_itemPlayerPos[]; // start places of the player's picture when an item is used
extern s32 mb3_isTeresaStar; // the star comes from Boo
extern Vec2f mb3_itemPos[]; // places of the item's picture for each player
extern s32 mb3_comCoinRanking[4]; // players sorted by their coins
extern s32 mb3_keyGateCloseSounds[]; // sound of the closing gate for each board, -1 none
extern u8 mb3_comTeresaRates[][4]; // chance that a computer player steals a star, by turns and coins
extern s32 mb3_comStealChoice; // entry in the list that the computer player picks
extern Process *mb3_starProcess; // process of the star that appears
extern DecisionTreeNonLeafNode mb3_comGoldMushroomTree[]; // decision of a computer player to use the Golden Mushroom
extern DecisionTreeNonLeafNode mb3_comKSuitTree[]; // decision of a computer player to use the Bowser Suit
extern DecisionTreeNonLeafNode mb3_comWarpBlockTree[]; // decision of a computer player to use the Warp Block
extern DecisionTreeNonLeafNode mb3_comMajinLampTree[]; // decision of a computer player to use the Magic Lamp
extern Vec2f mb3_itemUsePos[]; // places to which a used item moves
extern s16 mb3_koopaFaces[]; // speaker of the message on each board
extern s32 mb3_comStarRanking[4]; // players sorted by their place in the game
extern s32 mb3_comStealRank; // rank of the player from whom the computer player steals
extern u8 mb3_comShopItemNums[]; // number of items in comShopItems
extern u8 *mb3_comShopItems[]; // items that each character likes to buy
extern s8 *mb3_comShopRates[]; // chance to buy for the items in comShopItems
extern DecisionTreeNonLeafNode mb3_comBuyKeyTree[]; // decision of a computer player to buy a Skeleton Key
extern DecisionTreeNonLeafNode mb3_comShopTree[]; // item that a computer player buys otherwise
extern u8 mb3_miniKoopaGiveRates[]; // chance that Baby Bowser gives 5 coins instead of taking them, by place in the ranking
extern s32 mb3_guideMotionFile; // file of the motion of the star's guide
extern f32 mb3_guideRates[]; // motion speed of the star's guide on each board
extern s32 mb3_guideMotionFile2; // file of the second motion of the star's guide
extern s16 mb3_keyGate1Spaces[]; // spaces of the branch at the first gate
extern DecisionTreeNonLeafNode mb3_keyGateKoopaTree[]; // decision of Baby Bowser at the gates
extern DecisionTreeNonLeafNode mb3_keyGate1ComTree[]; // decision of a computer player at the first gate
extern s16 mb3_keyGate2Spaces[]; // spaces of the branch at the second gate
extern DecisionTreeNonLeafNode mb3_keyGate2ComTree[]; // decision of a computer player at the second gate
extern u8 mb3_shopTurns[][3]; // turns at which the assortment of the shop changes
extern u8 mb3_shopKinds[][4]; // shop by part of the game and place in the ranking
extern s32 mb3_shopMessages[]; // message with the list of items for each shop
extern event_table_entry mb3_spaceEvents1[]; // table of events of the spaces
extern event_table_entry mb3_spaceEvents2[]; // second table of events of the spaces
extern event_table_entry mb3_spaceEvents3[]; // third table of events of the spaces
extern event_table_entry mb3_spaceEvents4[]; // fourth table of events of the spaces
extern event_table_entry mb3_spaceEvents5[]; // fifth table of events of the spaces
extern s32 mb3_guardMotions[]; // motions of the guards
extern s16 mb3_guardSpaces[]; // the two spaces on which each guard can stand
extern s16 mb3_guardLookSpaces[]; // space at which each guard looks
extern s16 mb3_guardDataNos[]; // entry in the board data with the side of each guard
extern s16 mb3_guardTurnSpaces[]; // space at which each guard looks while moving
extern s16 mb3_teresaMapPos[][2]; // place of each Boo on the map by day
extern s16 mb3_teresaMapPosNight[][2]; // place of each Boo on the map at night
extern s16 mb3_teresaSpaces[]; // space at the place of each Boo by day
extern s16 mb3_teresaSpacesNight[]; // space at the place of each Boo at night
extern Object *mb3_ghosts[]; // the ghosts in the event
extern f32 mb3_spinAngles[]; // direction of the player and the ghosts while spinning
extern s16 *mb3_mrIPaths[]; // spaces on the way of Mr. I from each side
extern s16 mb3_mrIGoalSpaces[]; // space at the end of each way
extern Vec mb3_mrIPlayerOfs[]; // places of the players at the end of the way
extern Object *mb3_mrI; // the model of Mr. I
extern s16 mb3_starOrderMax[]; // last turn in which each entry of starOrder may be used
extern s16 mb3_starOrder[]; // order in which the star appears on its seven places
extern s16 mb3_noFakeStars[]; // places that never hold the wrong star, ends with -1

extern u8 mb3_otherPlayers[MAX_PLAYERS][3]; // numbers of the three other players, for the choice of one of them
extern StealMessage mb3_stealMessages[24]; // message for the number of stolen coins
extern s16 mb3_stealMessageNos[]; // message of each group in stealMessages

extern s16 *mb3_guardBranchSpaces[]; // spaces of the branch at each guard
extern DecisionTreeNonLeafNode mb3_guardComTree1[]; // decision of a computer player at the guards
extern DecisionTreeNonLeafNode mb3_guardComTree2[]; // decision of a computer player at the guards
extern DecisionTreeNonLeafNode mb3_guardComTree3[]; // decision of a computer player at the guards
extern DecisionTreeNonLeafNode mb3_guardKoopaTree1[]; // decision of Baby Bowser at the guards
extern DecisionTreeNonLeafNode mb3_guardKoopaTree2[]; // decision of Baby Bowser at the guards
extern DecisionTreeNonLeafNode mb3_guardKoopaTree3[]; // decision of Baby Bowser at the guards
extern s16 mb3_mrISpaces[]; // space at which Mr. I stands on each side
extern s16 mb3_mrICameraSpaces[]; // space to which the camera moves for each side
extern s16 mb3_mrIPrices[]; // price for each time of the day
extern s32 mb3_mrIMotions[]; // motions of Mr. I
extern f32 mb3_ghostAngles[]; // direction of each ghost from the player
extern f32 mb3_ghostTargetAngles[]; // direction of the target of each ghost
extern u8 mb3_ghostModels[]; // model of each ghost
extern s32 *mb3_ghostMotions[]; // motions of each ghost

void mb3_StarCreate(s16 no);
void mb3ev_KeyGateSoundProc(void);
void mb3ev_ItemMove(void);
s32 mb3_ComShopItemCalc(void);
s32 mb3_ComShopEnterCalc(void);
void mb3_ComTeresaRankSet(void);
void mb3ev_SparkleMain(omObjData *omObj);
void mb3ev_StolenStarMain(void);
void mb3ev_ItemUseShow(void);
void mb3_MiniKoopaCreate(void);
void mb3_BranchHelpStart(void);
void mb3_BranchHelpEnd(void);
void mb3ev_GuardMoveMain(void);
void mb3_StarOrderShuffle(void);
void mb3_StarOrderInit(void);
void mb3_StarMasuNext(void);
void mb3ev_StarMasuInit(void);
void mb3_StarCreateAll(void);
void mb3_BankCoinCreateAll(void);
void mb3_KeyGateCreateAll(void);
void mb3_BankMapIconCreate(void);
void mb3_ShopMapIconCreate(void);
void mb3_GuardCreateAll(void);
void mb3_TeresaGuideCreateAll(void);
void mb3ev_ItemMajinLamp(void);
void mb3ev_ItemMajinLampStar(void);
void mb3ev_ItemWarpBlock(void);
void mb3ev_ItemEatShow(void);
void mb3ev_ItemBellShow(void);
void mb3ev_ItemPlunderChest(void);
void mb3ev_KSuitStart(void);
void mb3ev_KSuitEnd(void);
void mb3ev_ItemBombCreate(void);
void mb3ev_ItemBombMain(void);
void mb3ev_KoopaVanish(void);
void mb3ev_KSuitCoinSteal(void);
void mb3ev_ItemMasuEvent(void);
void mb3ev_TeresaEvent(void);
s32 mb3_ComItemUseCheck(void);
void mb3ev_MesWinCloseProc(void);
void mb3ev_KeyGateClose(s32);
void mb3ev_GuardEvent(s32);
void mb3ev_MrIEvent(s32);
void mb3ev_StarShow(void);
void mb3ev_StarGetMain(void);
void mb3_TeresaGuideCreate(s16 index);
void mb3_GuardCreate(s16 index);
void mb3_ComTeresaPlanSet(void);
void mb3_BankCoinUpdate(void);
s32 mb3_PercentRandom(void);

// Space of the star now.
s16 mb3_StarMasuGet(void) {
    return mb3_starSpaces[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// GOTO-REVIEW: picks another star space when this one is blocked. About 7,300 combinations of loops, flags and orders were tried:
// an outer loop gives "system" another register in the whole function, and the closest one differs in 41 lines.
void mb3_StarOrderShuffle(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 a;
    s32 b;
    s32 i;
    s32 temp;

    for (i = 0; i < 60; i++) {
        a = rand8() % 7;
        b = rand8() % 7;
        if (a != b && a >= mb3_starOrderMax[b] && b >= mb3_starOrderMax[a]) {
            temp = mb3_starOrder[a];
            mb3_starOrder[a] = mb3_starOrder[b];
            mb3_starOrder[b] = temp;
            temp = mb3_starOrderMax[a];
            mb3_starOrderMax[a] = mb3_starOrderMax[b];
            mb3_starOrderMax[b] = temp;
        }
    }
    for (i = 0; i < 7; i++) {
        system->star_spawn_indices[i] = mb3_starOrder[i];
    }
    if (system->current_star_space == -1) {
        temp = 0;
retry:
        system->current_star_space = system->star_spawn_indices[6 - temp];
        for (i = 0; mb3_noFakeStars[i] != -1; i++) {
            if (system->current_star_space == mb3_noFakeStars[i]) {
                temp++;
                goto retry;
            }
        }
    }
}

// Sets a random order of the star spaces, for a star that can be false.
void mb3_StarOrderInit(void) {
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
void mb3_StarMasuNext(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 index;

    system->current_star_space = system->star_spawn_indices[system->current_star_spawn];
    if (++system->current_star_spawn >= 7) {
        index = system->star_spawn_indices[6];
        system->current_star_spawn = 0;
        _SetFlag(FLAG_STAR_ROUND_DONE);
        mb3_StarOrderShuffle();
        if (index == system->star_spawn_indices[0]) {
            index = system->star_spawn_indices[0];
            system->star_spawn_indices[0] = system->star_spawn_indices[6];
            system->star_spawn_indices[6] = index;
        }
    }
}

// Sets the types and pictures of the space of the star and of the space of Baby Bowser or the false star.
void mb3ev_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(mb3_starFlags[i]);
    }
    MBMasuTypeSet(mb3_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], SPACE_STAR);
    _ClearFlag(mb3_starFlags[system->star_spawn_indices[system->current_star_spawn]]);
    if (system->current_star_space != -1) {
        MBMasuTypeSet(mb3_starEventSpaces[system->current_star_space], SPACE_GAME_GUY);
        MBKSuitMasuSet(mb3_starEventSpaces[system->current_star_space]);
    }
}

// What a space is for the star: 1 the star is there, 2 Baby Bowser or the false star, 3 the star has been there, 0 none of it.
s16 mb3_StarMasuTypeGet(s16 space) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 7; i++) {
        if (space == mb3_starEventSpaces[i]) {
            if (i == system->star_spawn_indices[system->current_star_spawn]) {
                system->star_flag = mb3_starFlags[i];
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
void mb3ev_StarAppear(void) {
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
    mb3_starProcess = NULL;
    omDelPrcObj(NULL);
}

// The guide jumps. Waits until it has landed.
void mb3ev_StarGuideJumpWait(MBGuide *guide) {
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
void mb3ev_StarShow(void) {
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
    MBGuideFaceCreate(guide->obj, 2, 8, mb3_guideMotionFile);
    MBPlayerMapModelSet();
    InitFadeIn(2, 16);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    mb3ev_StarGuideJumpWait(guide);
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
        space = GetSpaceData(mb3_starSpaces[system->current_star_space]);
    } else {
        space = GetSpaceData(mb3_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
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
        mb3_starProcess = omAddPrcObj(mb3ev_StarAppear, 0x4800, 0, 0);
        mb3_starProcess->user_data = space;
        HuPrcSleep(30);
    } else {
        mb3_starProcess = NULL;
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
        while (mb3_starProcess != NULL) {
            HuPrcVSleep();
        }
        if (mbBoardData.starModeF != 0) {
            if (swapped == 0) {
                space = GetSpaceData(mb3_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
            } else {
                space = GetSpaceData(mb3_starSpaces[system->current_star_space]);
            }
        } else {
            space = GetSpaceData(mb3_starSpaces[system->current_star_space]);
        }
        MBCameraPos3DSet(&space->coords);
        MBCameraSpeedSet(3.5f);
        HuPrcSleep(5);
        while (MBCameraStopCheck()) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        MBMotionSet(guide->obj, 0, 2);
        Hu3DMotionSpeedSet(guide->obj->omObj1->model[0], mb3_guideRates[system->current_board_index]);
        sMBPauseGuideHeadSet(guide);
        MBGuideFaceSet(guide->obj, mb3_guideMotionFile2);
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
void mb3ev_StarGetMain(void) {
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
    if (mb3_isTeresaStar == 0) {
        HuAudFXPlay(853);
    } else {
        HuAudFXPlay(846);
    }
    if (mb3_isFakeStar == 0) {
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
    if (mb3_isFakeStar == 0) {
        MBPlayerVibrate(CUR_PLAYER, 5);
        if (mb3_isTeresaStar != 0) {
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
void mb3ev_StarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb3_isFakeStar = 0;
    process = omAddPrcObj(mb3ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// The same scene with the false star.
void mb3ev_FakeStarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb3_isFakeStar = 1;
    process = omAddPrcObj(mb3ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// A star that Boo has stolen flies to the player. Used for all but the last one, which gets the full scene.
void mb3ev_StolenStarMain(void) {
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
    HuAudFXPlay(846);
    if (mb3_isFakeStar == 0) {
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
    MBPlayerVibrate(CUR_PLAYER, 5);
    gPlayers[GwSystem.current_player_index].stars++;
    omDelPrcObj(NULL);
}

// Runs that scene and waits for its end.
void mb3ev_StolenStarStart(Object *host) {
    Process *process;

    mb3_isFakeStar = 0;
    process = omAddPrcObj(mb3ev_StolenStarMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
}

// Shows the map and comes back.
void mb3_MapView(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// The same for Boo Bell, for which the board is paused: the caller pauses it again.
void mb3_MapViewNoReturn(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Random number from 0 to 99.
s32 mb3_PercentRandom(void) {
    return rand8() / 256.0f * 100.0f;
}

// Shows the help of the buttons at a branch.
void mb3_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb3_branchHelp1 = MBHelpWinCreate(0, 0x92, 1);
    mb3_branchHelp2 = MBHelpWinCreate(1, 0xA0, 1);
    mb3_branchHelp3 = MBHelpWinCreate(0xD, 0xAE, 1);
    mb3_branchHelp4 = MBHelpWinCreate(3, 0xBC, 1);
    mb3_branchHelp5 = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    mbBranchHelpF = 1;
}

// Removes the help of the buttons at a branch.
void mb3_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    mbBranchHelpF = 0;
    MBHelpWinKill(mb3_branchHelp1);
    MBHelpWinKill(mb3_branchHelp2);
    MBHelpWinKill(mb3_branchHelp3);
    MBHelpWinKill(mb3_branchHelp4);
    MBHelpWinKill(mb3_branchHelp5);
}

// Lets the player choose an item in the shop. For a computer player the buttons are pressed by the game; the other choices below work the same way.
s32 mb3_ComShopItemChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb3_ComShopItemCalc();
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
s32 mb3_ComShopEnterChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb3_ComShopEnterCalc();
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
s32 mb3_ComYesChoice(void) {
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
void mb3_ComTeresaTypeSet(void) {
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
            mb3_comStealType = 1;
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
        if (mb3_PercentRandom() >= mb3_comTeresaRates[turnRange][coinRange]) {
            goto coins;
        }
        mb3_comStealType = 1;
    }
    if (mb3_comStealType != 1) {
coins:
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (j != GwSystem.current_player_index && gPlayers[j].coins != 0) {
                break;
            }
        }
        if (j != MAX_PLAYERS) {
            mb3_comStealType = 0;
        } else {
            mb3_comStealType = 2;
        }
    }
}

// Computer: the best place in the game among the richest of the other players (up to 5 coins behind the first one).
s32 mb3_ComRichestCheck(void) {
    IntTbl4 near = { { 0, 0, 0, 0 } };
    s32 coins;
    s32 i;
    s32 rank;

    if (GwSystem.current_player_index != mb3_comCoinRanking[0]) {
        coins = gPlayers[mb3_comCoinRanking[0]].coins;
        i = 1;
        near.v[0] = 1;
    } else {
        coins = gPlayers[mb3_comCoinRanking[1]].coins;
        i = 2;
        near.v[1] = 1;
    }
    for (; i < MAX_PLAYERS; i++) {
        if (GwSystem.current_player_index != mb3_comCoinRanking[i] && gPlayers[mb3_comCoinRanking[i]].coins + 5 >= coins) {
            near.v[i] = 1;
        }
    }
    rank = 4;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (near.v[i] != 0 && MBPlayerRankGet(mb3_comCoinRanking[i]) < rank) {
            rank = MBPlayerRankGet(mb3_comCoinRanking[i]);
        }
    }
    return rank;
}

// Computer: chooses the place in the ranking of the player who is robbed. counts and total are always 0, so the code that reads them does nothing.
void mb3_ComTeresaPlanSet(void) {
    s32 counts[MAX_PLAYERS];
    s32 chance;
    s32 total;
    s32 i;

    chance = mb3_PercentRandom();
    switch (mb3_comStealType) {
        case 1:
            if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 95 || gPlayers[mb3_comStarRanking[2]].stars >= 2) {
                            mb3_comStealRank = 1;
                        } else if (gPlayers[mb3_comStarRanking[2]].stars != 0) {
                            mb3_comStealRank = 2;
                        } else {
                            mb3_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 95 && gPlayers[mb3_comStarRanking[2]].stars != 0) {
                            mb3_comStealRank = 2;
                        } else {
                            mb3_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 95 && gPlayers[mb3_comStarRanking[1]].stars != 0) {
                            mb3_comStealRank = 1;
                        } else {
                            mb3_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb3_comStarRanking[1]].stars != 0) {
                            mb3_comStealRank = 1;
                        } else {
                            mb3_comStealRank = 0;
                        }
                        break;
                }
            } else {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 80 || gPlayers[mb3_comStarRanking[2]].stars >= 2) {
                            mb3_comStealRank = 1;
                        } else if (gPlayers[mb3_comStarRanking[2]].stars != 0) {
                            mb3_comStealRank = 2;
                        } else {
                            mb3_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 90 && gPlayers[mb3_comStarRanking[2]].stars != 0) {
                            mb3_comStealRank = 2;
                        } else {
                            mb3_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 90 && gPlayers[mb3_comStarRanking[1]].stars != 0) {
                            mb3_comStealRank = 1;
                        } else {
                            mb3_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb3_comStarRanking[1]].stars != 0) {
                            mb3_comStealRank = 1;
                        } else {
                            mb3_comStealRank = 0;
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
                (GwSystem.total_turns < GwSystem.current_turn + 5 && mb3_PercentRandom() < 80) ||
                mb3_PercentRandom() < 40) {
                if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb3_comStarRanking[1]].coins == 0) {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        } else if (gPlayers[mb3_comStarRanking[0]].stars == gPlayers[mb3_comStarRanking[1]].stars) {
                            mb3_comStealRank = 1;
                        } else if (chance < 85) {
                            mb3_comStealRank = 1;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    } else if (gPlayers[mb3_comStarRanking[0]].coins == 0) {
                        mb3_comStealRank = mb3_ComRichestCheck();
                    } else if (gPlayers[mb3_comStarRanking[0]].stars - 1 <= gPlayers[mb3_comStarRanking[1]].stars) {
                        if (chance < 80) {
                            mb3_comStealRank = 0;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    } else if (gPlayers[mb3_comStarRanking[0]].stars - 2 == gPlayers[mb3_comStarRanking[1]].stars) {
                        if (chance < 85) {
                            mb3_comStealRank = 0;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    } else {
                        if (chance < 95) {
                            mb3_comStealRank = 0;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    }
                } else {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb3_comStarRanking[1]].coins == 0) {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        } else if (gPlayers[mb3_comStarRanking[0]].stars == gPlayers[mb3_comStarRanking[1]].stars) {
                            mb3_comStealRank = 1;
                        } else if (chance < 35) {
                            mb3_comStealRank = 1;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    } else if (gPlayers[mb3_comStarRanking[0]].coins == 0) {
                        mb3_comStealRank = mb3_ComRichestCheck();
                    } else if (gPlayers[mb3_comStarRanking[0]].stars - 1 <= gPlayers[mb3_comStarRanking[1]].stars) {
                        if (chance < 60) {
                            mb3_comStealRank = 0;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    } else if (gPlayers[mb3_comStarRanking[0]].stars - 2 == gPlayers[mb3_comStarRanking[1]].stars) {
                        if (chance < 75) {
                            mb3_comStealRank = 0;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    } else {
                        if (chance < 80) {
                            mb3_comStealRank = 0;
                        } else {
                            mb3_comStealRank = mb3_ComRichestCheck();
                        }
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (counts[mb3_comStarRanking[i]] != 0) {
                        if (--total == 0) {
                            mb3_comStealRank = i;
                            break;
                        }
                    }
                }
            }
            break;
    }
}

// Computer: sorts the players by stars and by coins and picks the one who is robbed.
void mb3_ComTeresaRankSet(void) {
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
        mb3_comStarRanking[i] = -1;
        mb3_comCoinRanking[i] = -1;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        j = MBPlayerRankGet(i);
        while (1) {
            if (mb3_comStarRanking[j] == -1) {
                break;
            }
            j++;
        }
        mb3_comStarRanking[j] = i;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        while (1) {
            if (mb3_comCoinRanking[rank] == -1) {
                break;
            }
            rank++;
        }
        mb3_comCoinRanking[rank] = i;
    }
    mb3_comStealRank = -1;
    mb3_comStealChoice = -1;
    mb3_comStealType = -1;
    mb3_ComTeresaTypeSet();
    if (mb3_comStealRank == -1) {
        mb3_ComTeresaPlanSet();
    }
    while (starRanks[mb3_comStealRank] == 0) {
        mb3_comStealRank--;
    }
    ownRank = MBPlayerRankGet(GwSystem.current_player_index);
    if (ownRank == mb3_comStealRank) {
        starRanks[ownRank]--;
    }
    rank = rand8() % starRanks[mb3_comStealRank];
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && mb3_comStealRank == MBPlayerRankGet(i)) {
            if (rank == 0) {
                mb3_comStealChoice = i;
                break;
            }
            rank--;
        }
    }
    if (mb3_comStealType == 0 && gPlayers[mb3_comStealChoice].coins == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != GwSystem.current_player_index && gPlayers[i].coins != 0) {
                mb3_comStealChoice = i;
                break;
            }
        }
    }
}

// Asks if Boo steals coins or a star.
s32 mb3_ComTeresaChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                mb3_ComTeresaRankSet();
                steps = mb3_comStealType + 1;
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
s32 mb3_ComPlayerChoice(s32 choice, u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb3_comStealChoice;
                steps += (mb3_comStealChoice < i);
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
void mb3_BoardInit(void) {
    GwSystem.current_board_index = 2;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_BOARD_START, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Clears the work of the board for a new game.
void mb3_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveNextMasuSet(0, 15, 9);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    MBMoveNextMasuSet(1, 15, 9);
    MBMoveNextMasuSet(2, 15, 9);
    MBMoveNextMasuSet(3, 15, 9);
    _SetFlag(FLAG_STAR_MOVES);
    mb3_StarOrderShuffle();
    mbBoardData.unk_3C = 0;
    mbBoardData.bank_coins = 0;
    mbBoardData.miniKoopaCoins = 0;
    mbBoardData.koopaTalkF = 0;
    mbBoardData.starModeF = 0;
    mbBoardData.data[0] = DAY_FIRST;
    mbBoardData.data[2] = 0;
    mbBoardData.data[3] = 0;
    mbBoardData.data[4] = 0;
    mbBoardData.data[5] = 0;
    mbBoardData.data[6] = 0;
    omOvlReturnEx(1);
}

// Loads the board and its events.
void mb3_ObjectSetup(void) {
    SpaceData *space;
    Vec dir;
    s32 i;

    omInitObjMan(160, 40);
    HmfLightColorSet(1, 100, 100, 100);
    HmfLightColorSet(2, 200, 200, 200);
    switch (mbBoardData.data[0]) {
        case DAY_FIRST:
        case DAY_SECOND:
            MBObjectSetup(16, 0x42, 22, 0);
            break;
        case NIGHT_FIRST:
        case NIGHT_SECOND:
            MBObjectSetup(21, 0x42, 23, 0);
            break;
    }
    MBMasuBlockTblSet(mb3_earlyNoBlockSpaces);
    MBMasuBlockTblExtSet(mb3_noBlockSpaces);
    if (mbBoardData.data[5] != 0) {
        MBPlayerMotionSet(CUR_PLAYER, 4, 2);
    }

    space = GetSpaceData(11);
    MBVecDirGet(&space->coords, &GetSpaceData(126)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    space = GetSpaceData(14);
    MBVecDirGet(&space->coords, &GetSpaceData(127)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);

    MBItemHookSet(MB_ITEM_HOOK_TERESA, mb3ev_TeresaEvent);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP, mb3ev_ItemMajinLamp);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP_STAR, mb3ev_ItemMajinLampStar);
    MBItemHookSet(MB_ITEM_HOOK_WARP_BLOCK, mb3ev_ItemWarpBlock);
    MBItemHookSet(MB_ITEM_HOOK_ROB_BOX, mb3ev_ItemPlunderChest);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_START, mb3ev_KSuitStart);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_END, mb3ev_KSuitEnd);
    MBItemHookSet(MB_ITEM_HOOK_EAT, mb3ev_ItemEatShow);
    MBItemHookSet(MB_ITEM_HOOK_BELL, mb3ev_ItemBellShow);
    MBItemHookSet(MB_ITEM_HOOK_BOMB_GET, mb3ev_ItemBombCreate);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_START, mb3ev_ItemBombMain);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_END, mb3ev_KoopaVanish);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_WALK, mb3ev_KSuitCoinSteal);
    MBItemHookSet(MB_ITEM_HOOK_RANDOM_ITEM, mb3ev_ItemMasuEvent);
    MBItemSelNoSet(mb3_ComItemUseCheck);

    for (i = 0; i < 7; i++) {
        MBMasuStarSet(i, mb3_starSpaces[i]);
    }

    if (_CheckFlag(FLAG_STAR_TAKEN)) {
        _ClearFlag(FLAG_STAR_TAKEN);
        if (mbBoardData.starModeF != 0) {
            mb3_StarOrderInit();
        } else {
            mb3_StarMasuNext();
        }
    }
    mb3ev_StarMasuInit();
    mb3_MiniKoopaCreate();
    mb3_StarCreateAll();
    mb3_TeresaGuideCreateAll();
    mb3_BankCoinCreateAll();
    mb3_KeyGateCreateAll();
    mb3_BankMapIconCreate();
    mb3_ShopMapIconCreate();
    mb3_GuardCreateAll();
}

// Starts the board.
void mb3_BoardCreate(void) {
    PlayMusic(11);
    MBBoardMusicNoSet(11);
    Hu3DCamInit(2);
    mb3_ObjectSetup();
    switch (mbBoardData.data[0]) {
        case DAY_FIRST:
        case DAY_SECOND:
            break;
        case NIGHT_FIRST:
        case NIGHT_SECOND:
            MBBackAnimCreate(2);
            break;
    }
    MBMasuEventTblAdd(mb3_spaceEvents1);
    MBMasuEventTblAdd(mb3_spaceEvents2);
    switch (mbBoardData.data[0]) {
        case DAY_FIRST:
        case DAY_SECOND:
            MBMasuEventTblAdd(mb3_spaceEvents4);
            break;
        case NIGHT_FIRST:
        case NIGHT_SECOND:
            MBMasuEventTblAdd(mb3_spaceEvents5);
            MBMasuEventTblAdd(mb3_spaceEvents3);
            break;
    }
    MBStart(0);
}

// Loads the board only to look at the map.
void mb3_BoardReload(void) {
    Hu3DCamInit(1);
    mb3_ObjectSetup();
    MBStart(1);
}

// Puts a star on the board and its picture on the map.
void mb3_StarCreate(s16 no) {
    Object *obj;

    if (mb3_stars[no] == NULL) {
        if (mb3_star == NULL) {
            obj = MBModelCreate(0x17, NULL);
            MBModelTempAllocFree(obj);
            mb3_star = obj;
        } else {
            obj = MBModelLinkCreate(mb3_star);
        }
        mb3_stars[no] = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb3_starPosSpaces[no])->coords);
        MBMapFullIconObjAdd(6, obj, mb3_starMapPos[no][0], mb3_starMapPos[no][1]);
    }
}

// Puts the star on the board: every place whose flag is not set gets one.
void mb3_StarCreateAll(void) {
    s32 i;

    mb3_star = NULL;
    for (i = 0; i < 7; i++) {
        mb3_stars[i] = NULL;
        if (_CheckFlag(mb3_starShownFlags[i]) == 0) {
            mb3_StarCreate(i);
        }
    }
}

// Puts Baby Bowser on the board, or the false star if there is one.
void mb3_MiniKoopaCreate(void) {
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
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb3_starPosSpaces[system->current_star_space])->coords);
        mb3_miniKoopaMapIcon = MBMapFullIconObjAdd(11, obj, mb3_starMapPos[system->current_star_space][0], mb3_starMapPos[system->current_star_space][1]);
    } else {
        mbStarGuideObj = NULL;
    }
}

// Removes Baby Bowser or the false star.
void mb3_MiniKoopaKill(void) {
    if (mbStarGuideObj != NULL) {
        MBModelKill(mbStarGuideObj);
    }
    if (mb3_miniKoopaMapIcon != -1) {
        MBMapFullIconKill(mb3_miniKoopaMapIcon);
    }
}

// Shows as many coins at the bank as it holds.
void mb3_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (mbBoardData.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb3_bankCoins[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb3_bankCoins[(bank * 5) + i]);
        }
    }
}

// Puts a coin at the bank.
void mb3_BankCoinCreate(s16 no) {
    Object *obj;

    if (mb3_bankCoins[no] != NULL) {
        return;
    }
    if (mb3_bankCoin == NULL) {
        obj = MBModelCreate(0x6C, NULL);
        MBModelTempAllocFree(obj);
        mb3_bankCoin = obj;
    } else {
        obj = MBModelLinkCreate(mb3_bankCoin);
    }
    mb3_bankCoins[no] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb3_bankSpaces[no / 5])->coords);
    HuVecAdd(&obj->coords, &mb3_bankCoinOfs[no % 5], &obj->coords);
    obj->omObj1->rot.x = mb3_bankCoinRots[no % 5].x;
    obj->omObj1->rot.z = mb3_bankCoinRots[no % 5].z;
    MBModelDispOff(obj);
}

// Puts all coins at the banks.
void mb3_BankCoinCreateAll(void) {
    s32 i;

    mb3_bankCoin = NULL;
    for (i = 0; i < 10; i++) {
        mb3_bankCoins[i] = NULL;
        mb3_BankCoinCreate(i);
    }
    mb3_BankCoinUpdate();
}

// NO-EFFECT-REVIEW: pad is never used. The stack frame of the original has 8 more bytes than the other variables need, and
// no variable was found that would need them.
void mb3_KeyGateCreate(s16 no) {
    Object *obj;
    SpaceData *space;
    s32 pad[2];

    if (mb3_keyGates[no] == NULL) {
        if (mb3_keyGate == NULL) {
            obj = MBModelCreate(mb3_keyGateModels[GwSystem.current_board_index][0], NULL);
            MBModelTempAllocFree(obj);
            mb3_keyGate = obj;
        } else {
            obj = MBModelLinkCreate(mb3_keyGate);
        }
        mb3_keyGates[no] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb3_keyGatePosSpaces[no])->coords);

        space = GetSpaceData(mb3_keyGateSpaces[no][0]);
        MBVecDirGet(&GetSpaceData(mb3_keyGateSpaces[no][1])->coords, &space->coords, &obj->rot);
        MBMapFullIconObjAdd(12, obj, mb3_keyGateMapPos[no][0], mb3_keyGateMapPos[no][1]);
    }
}

// Puts all gates on the board.
void mb3_KeyGateCreateAll(void) {
    s32 i;

    mb3_keyGate = NULL;
    for (i = 0; i < 2; i++) {
        mb3_keyGates[i] = NULL;
        mb3_KeyGateCreate(i);
    }
}

// Plays the sound of a gate after a pause.
void mb3ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb3_keyGateSoundWaits[GwSystem.current_board_index]);
    HuAudFXPlay(mb3_keyGateStepSounds[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate.
void mb3ev_KeyGateOpen(s32 no) {
    Hu3DMotionAttrChange(mb3_keyGates[no]->omObj1->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
    if (mb3_keyGateOpenSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb3_keyGateOpenSounds[GwSystem.current_board_index]);
    }
    if (mb3_keyGateStepSounds[GwSystem.current_board_index] != -1) {
        omAddPrcObj(mb3ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Closes a gate.
void mb3ev_KeyGateClose(s32 index) {
    Hu3DMotionAttrChange(mb3_keyGates[index]->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
    if (mb3_keyGateCloseSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb3_keyGateCloseSounds[GwSystem.current_board_index]);
    }
}

// Puts the pictures of the banks on the map.
void mb3_BankMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(10, &GetSpaceData(mb3_bankMapSpaces[i])->coords, mb3_bankMapPos[i][0], mb3_bankMapPos[i][1]);
    }
}

// Puts the picture of the item shop on the map.
void mb3_ShopMapIconCreate(void) {
    MBMapFullIconPosAdd(9, &GetSpaceData(mb3_shopMapSpace)->coords, mb3_shopMapPos[0][0], mb3_shopMapPos[0][1]);
}

// Puts a guard on the board.
void mb3_GuardCreate(s16 index) {
    Object *obj;
    SpaceData *space;

    if (mb3_guards[index] == NULL) {
        if (mb3_guard == NULL) {
            switch (mbBoardData.data[0]) {
                case DAY_FIRST:
                case DAY_SECOND:
                    obj = MBModelCreate(9, mb3_guardMotions);
                    break;
                case NIGHT_FIRST:
                case NIGHT_SECOND:
                default:
                    obj = MBModelCreate(0xA4, NULL);
                    break;
            }
            MBModelTempAllocFree(obj);
            mb3_guard = obj;
        } else {
            obj = MBModelLinkCreate(mb3_guard);
        }
        mb3_guards[index] = obj;
        obj->flags |= 2;
        space = GetSpaceData(mb3_guardSpaces[index * 2 + mbBoardData.data[mb3_guardDataNos[index]]]);
        HuVecCopy3F(&obj->coords, &space->coords);
        MBVecDirGet(&space->coords, &GetSpaceData(mb3_guardLookSpaces[index])->coords, &obj->rot);
        switch (mbBoardData.data[0]) {
            case NIGHT_FIRST:
            case NIGHT_SECOND:
                Hu3DMotionClear(*obj->omObj1->model);
                break;
        }
    } else {
        MBModelDispOn(mb3_guards[index]);
    }
}

// Puts all guards on the board.
void mb3_GuardCreateAll(void) {
    s32 i;

    mb3_guard = NULL;
    for (i = 0; i < 3; i++) {
        mb3_guards[i] = NULL;
        mb3_GuardCreate(i);
    }
}

// Puts a Boo on the board.
void mb3_TeresaGuideCreate(s16 index) {
    Object *obj;

    if (mb3_teresas[index] != NULL) {
        return;
    }
    if (mb3_teresa == NULL) {
        obj = MBModelCreate(8, NULL);
        Hu3DModelColorChangeInit(*obj->omObj1->model);
        Hu3DModelColorChangeInit(*obj->omObj2->model);
        mb3_teresa = obj;
    } else {
        obj = MBModelLinkCreate(mb3_teresa);
    }
    MBModelDispOff(obj);
    mb3_teresas[index] = obj;
    obj->flags |= 2;
    obj->velocity.x = 10.0f;
    switch (mbBoardData.data[0]) {
        case DAY_FIRST:
        case DAY_SECOND:
            MBMapFullIconObjAdd(8, obj, mb3_teresaMapPos[index][0], mb3_teresaMapPos[index][1]);
            HuVecCopy3F(&obj->coords, &GetSpaceData(mb3_teresaSpaces[index])->coords);
            break;
        case NIGHT_FIRST:
        case NIGHT_SECOND:
            MBMapFullIconObjAdd(8, obj, mb3_teresaMapPosNight[index][0], mb3_teresaMapPosNight[index][1]);
            HuVecCopy3F(&obj->coords, &GetSpaceData(mb3_teresaSpacesNight[index])->coords);
            break;
    }
}

// Puts all Boos on the board.
void mb3_TeresaGuideCreateAll(void) {
    s32 i;

    mb3_teresa = NULL;
    for (i = 0; i < 2; i++) {
        mb3_teresas[i] = NULL;
        mb3_TeresaGuideCreate(i);
    }
}

// Branch 1: the player chooses the way.
void mb3ev_Branch1(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb3_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb3_branch1Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb3_branch1KoopaTree);
        } else {
            count = MBComTreeExec(mb3_branch1ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb3_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 16, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 15, 0);
    }
    omDelPrcObj(NULL);
}

// Branch 2: the player chooses the way.
void mb3ev_Branch2(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb3_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb3_branch2Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb3_branch2KoopaTree);
        } else {
            count = MBComTreeExec(mb3_branch2ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb3_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 8, 0);
    }
    omDelPrcObj(NULL);
}

// Computer: chooses if it uses the key.
s32 mb3_ComKeyGateChoice(s32 no) {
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
                    steps = MBComTreeExec(mb3_comKeyTree) + 1;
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
void mb3ev_KeyGate1Event(void) {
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
        MBPlayerTurnMasu(CUR_PLAYER, 8, 130);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb3_ComKeyGateChoice(0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb3ev_KeyGateOpen(0);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb3_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb3_keyGate1Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb3_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb3_keyGate1ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb3_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
                    mb3ev_KeyGateClose(0);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
                break;
            case 2:
                mb3_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
    }
    omDelPrcObj(NULL);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb3ev_KeyGate2Event(void) {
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
        MBPlayerTurnMasu(CUR_PLAYER, 8, 131);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb3_ComKeyGateChoice(1);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb3ev_KeyGateOpen(1);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb3_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb3_keyGate2Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb3_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb3_keyGate2ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb3_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 13, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 14, 0);
                    mb3ev_KeyGateClose(1);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 14, 0);
                break;
            case 2:
                mb3_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 14, 0);
    }
    omDelPrcObj(NULL);
}

// Sends the player on to another path.
void mb3ev_Redirect1(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb3ev_Redirect2(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
}

// Sends the player on to another path.
void mb3ev_Redirect3(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 7, 14);
}

// Sends the player on to another path.
void mb3ev_Redirect4(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 12, 4);
}

// Sends the player on to another path.
void mb3ev_Redirect5(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 14, 6);
}

// Sends the player on to another path.
void mb3ev_Redirect6(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 12, 6);
}

// Sends the player on to another path.
void mb3ev_Redirect7(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 14, 3);
}

// Sends the player on to another path.
void mb3ev_Redirect8(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 15, 6);
}

// Sends the player on to another path.
void mb3ev_Redirect9(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
}

// Message that asks to press the button fast.
void mb3ev_MashMessageShow(void) {
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    u8 mask = 0;
    s16 window = mbWinId;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && gPlayers[i].coins != 0 && !(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }
    if (i == MAX_PLAYERS) {
        HuWinAttrChange(window, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        HuWinComKeyReset();
    } else {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if ((gPlayers[i].flags & PLAYER_IS_CPU) || i == GwSystem.current_player_index || gPlayers[i].coins == 0) {
                keys[gPlayers[i].port] = 0;
            } else {
                mask |= masks.mask[gPlayers[i].port];
                keys[gPlayers[i].port] = -1;
            }
        }
        HuWinPadMaskSet(window, mask);
        HuWinComKeyGet(keys[0], keys[1], keys[2], keys[3]);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
    }
}

// The false star turns into Baby Bowser in a cloud of smoke.
void mb3ev_FakeStarVanish(void) {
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

    mb3_MiniKoopaKill();
    mbBoardData.starModeF = 0;
    MBMasuBmpChange(0);
    mb3_MiniKoopaCreate();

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
void mb3ev_StarMasuEvent(void) {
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
    if (mb3_StarMasuTypeGet(space) == 1) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb3_StarMasuGet());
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
            choice = mb3_ComYesChoice();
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
                        mb3ev_StarGetStart(mb3_star);
                        MBStarGetExitCheck();
                        MBExitReqSet(2);
                        return;
                    }
                    MBDlgWinExec(CHAR_TOAD, 0x22D);
                    mb3ev_FakeStarVanish();
                    HuPrcSleep(30);
                    mb3ev_FakeStarGetStart(mbStarGuideObj);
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
                    mb3_MapView();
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
    } else if (mb3_StarMasuTypeGet(space) == 2) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb3_starSpaces[system->current_star_space]);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (mbBoardData.starModeF == 0) {
            HuAudFXPlay(867);
        }
        if (gPlayers[system->current_player_index].turn_status != 0) {
            if (mbBoardData.starModeF != 0) {
                MBDlgWinExec(CHAR_TOAD, 0x22F);
                mb3ev_FakeStarVanish();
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
                chance = mb3_PercentRandom();
                if (chance >= mb3_miniKoopaGiveRates[MBPlayerRankGet(system->current_player_index)]) {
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
void mb3ev_BankEvent(void) {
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
        case 44:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 125);
            break;
        case 60:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 124);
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
            mb3_BankCoinUpdate();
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
            mb3_BankCoinUpdate();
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
        mb3_BankCoinUpdate();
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
s32 mb3ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb3_shopEnabled[i] != 0) {
            if (mb3_shopItems[mb3_shopNo][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Number of items in the shop.
s32 mb3ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb3_shopItems[mb3_shopNo][i] == -1) {
            break;
        }
    }
    return i;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb3ev_ShopEvent(void) {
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
    MBPlayerTurnMasu(CUR_PLAYER, 8, 126);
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
        answer = mb3_ComShopEnterChoice();
        MBDlgWinClose();
        MBDlgWinKill();
        switch (answer) {
            case 0:
shop:
                for (i = 0; i < 2; i++) {
                    if (system->current_turn >= mb3_shopTurns[system->current_game_length][i] && system->current_turn < mb3_shopTurns[system->current_game_length][i + 1]) {
                        break;
                    }
                }
                shop = mb3_shopKinds[i][MBPlayerRankGet(system->current_player_index)];
                count = 0;
                for (i = 0; i < 5; i++) {
                    enabled[i] = 1;
                    texts[i][0] = 0;
                    if (mb3_shopItems[shop][i] != -1) {
                        if (mbItemPriceTbl[mb3_shopItems[shop][i]] > gPlayers[system->current_player_index].coins) {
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
                MBDlgWinInsertCreate(CHAR_KOOPA_RED, mb3_shopMessages[shop], (s32)texts[0], (s32)texts[1], (s32)texts[2], (s32)texts[3], (s32)texts[4]);
                MBDlgWinTabWidthSet(0);
                mb3_shopNo = shop;
                mb3_shopEnabled = enabled;
                choice = mb3_ComShopItemChoice(enabled);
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

                MBCoinChangeCreate(system->current_player_index, -mbItemPriceTbl[mb3_shopItems[shop][choice]]);
                MBCoinTakeCreate(system->current_player_index, -mbItemPriceTbl[mb3_shopItems[shop][choice]]);
                HuPrcSleep(30);
                gPlayers[system->current_player_index].item = mb3_shopItems[shop][choice];
                group = SprCreate(1, 5);
                data = DataRead(mbItemIconFileTbl[mb3_shopItems[shop][choice]]);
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
                mb3_MapView();
                goto retry;
        }
    }
    MBDiceNumberDisp(system->current_player_index);
}

// A Boo appears.
void mb3ev_TeresaFadeIn(Object *obj) {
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
void mb3ev_TeresaFadeOut(Object *obj) {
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
s32 mb3ev_TeresaStarSteal(s32 playerNo) {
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
                SprPosSet(groups[i], 0, mb3_booPos[i].x, mb3_booPos[i].y);
                HuSprAlphaSet(groups[i], 0, 0);
            }
        }
        HuAudFXPlay(887);
        for (j = 0; j < 17; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb3_booSteps[i].x + mb3_booPos[i].x,
                              j * mb3_booSteps[i].y + mb3_booPos[i].y);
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
                    SprPosSet(groups[i], 0, mb3_booSteps[i].x * 16.0f + mb3_booPos[i].x,
                              mb3_booSteps[i].y * 16.0f + mb3_booPos[i].y +
                                  2.0f * sinf((j * 90) * 0.017453292519943295));
                }
            }
            HuPrcVSleep();
        }
        for (j = 16; j >= 0; j--) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb3_booSteps[i].x + mb3_booPos[i].x,
                              j * mb3_booSteps[i].y + mb3_booPos[i].y);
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
        SprPosSet(group, 0, mb3_booPos[playerNo].x, mb3_booPos[playerNo].y);
        HuSprAlphaSet(group, 0, 0);
        HuAudFXPlay(887);
        for (k = 0; k < 17; k++) {
            SprPosSet(group, 0, k * mb3_booSteps[playerNo].x + mb3_booPos[playerNo].x,
                      k * mb3_booSteps[playerNo].y + mb3_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 255);
        gPlayers[playerNo].stars--;
        MBPlayerVibrate(playerNo, 5);
        HuAudFXPlay(228);
        for (k = 0; k < 30; k++) {
            SprPosSet(group, 0, mb3_booSteps[playerNo].x * 16.0f + mb3_booPos[playerNo].x,
                      mb3_booSteps[playerNo].y * 16.0f + mb3_booPos[playerNo].y +
                          2.0f * sinf((k * 90) * 0.017453292519943295));
            HuPrcVSleep();
        }
        for (k = 16; k >= 0; k--) {
            SprPosSet(group, 0, k * mb3_booSteps[playerNo].x + mb3_booPos[playerNo].x,
                      k * mb3_booSteps[playerNo].y + mb3_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        SprKill(group);
        SprAnimKill(playerAnim);
        return 1;
    }
}

// Closes the message window.
void mb3ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// Boo steals coins from a player, who can save some by pressing A quickly. Returns the coins, -1 for all.
s32 mb3ev_TeresaCoinSteal(s32 playerIndex) {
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
    SprPosSet(booGrp, 0, mb3_booPos[playerIndex].x, mb3_booPos[playerIndex].y);
    HuSprAlphaSet(booGrp, 0, 0);

    playerGrp = SprCreate(1, 5);
    playerShown = 0;
    data = DataRead(mb3_characterFiles[gPlayers[playerIndex].character]);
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
              mb3_booPos[playerIndex].x - (mb3_booSteps[playerIndex].x * 16.0f) - 8.0f,
              mb3_booPos[playerIndex].y + (mb3_booSteps[playerIndex].y * 16.0f));
    HuSprAlphaSet(playerGrp, 0, 0);

    for (i = 0; i < 17; i++) {
        SprPosSet(booGrp, 0, (i * mb3_booSteps[playerIndex].x) + mb3_booPos[playerIndex].x,
                  (i * mb3_booSteps[playerIndex].y) + mb3_booPos[playerIndex].y);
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
                      (mb3_booSteps[playerIndex].x * 16.0f) + mb3_booPos[playerIndex].x,
                      (mb3_booSteps[playerIndex].y * 16.0f) + mb3_booPos[playerIndex].y +
                          (sinf((i * 90) * 0.017453292519943295) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (mb3_booSteps[playerIndex].x * 16.0f) + mb3_booPos[playerIndex].x +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb3_booSteps[playerIndex].y * 16.0f) + mb3_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      mb3_booPos[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb3_booSteps[playerIndex].y * 16.0f) + mb3_booPos[playerIndex].y);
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
                SprPosSet(playerGrp, 0, mb3_booPos[playerIndex].x - 8.0f,
                          (mb3_booSteps[playerIndex].y * 16.0f) + mb3_booPos[playerIndex].y);
            }
        }
        if ((state == 0) && (playerShown == 1)) {
            HuSprAnmSet(playerGrp, 0, 0, 0);
            HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
            playerShown = 0;
            SprPosSet(playerGrp, 0,
                      mb3_booPos[playerIndex].x - (mb3_booSteps[playerIndex].x * 16.0f) - 8.0f,
                      (mb3_booSteps[playerIndex].y * 16.0f) + mb3_booPos[playerIndex].y);
        }
        HuPrcVSleep();
    }

    MBPlayerVibrateObjKill(vib);
    omAddPrcObj(mb3ev_MesWinCloseProc, 0x1000, 0, 0);

    if (presses == 0) {
        for (i = 16; i >= 0; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb3_booSteps[playerIndex].x) + mb3_booPos[playerIndex].x,
                      (i * mb3_booSteps[playerIndex].y) + mb3_booPos[playerIndex].y);
            HuSprAlphaSet(booGrp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 16; i >= -16; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb3_booSteps[playerIndex].x) + mb3_booPos[playerIndex].x,
                      (i * mb3_booSteps[playerIndex].y) + mb3_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      ((i - 16) * mb3_booSteps[playerIndex].x) + mb3_booPos[playerIndex].x - 8.0f,
                      (i * mb3_booSteps[playerIndex].y) + mb3_booPos[playerIndex].y);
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
    for (i = 0; i < sizeof(mb3_stealTurnCoins) / sizeof(mb3_stealTurnCoins[0]); i++) {
        if ((GwSystem.current_turn >= mb3_stealTurnCoins[i][0]) && (GwSystem.current_turn <= mb3_stealTurnCoins[i][1])) {
            break;
        }
    }
    playerShown = mb3_stealTurnCoins[i][2];
    for (i = 0; i < sizeof(mb3_stealPressCoins) / sizeof(mb3_stealPressCoins[0]); i++) {
        if ((presses >= mb3_stealPressCoins[i][0]) && (presses <= mb3_stealPressCoins[i][1])) {
            break;
        }
    }
    playerShown -= mb3_stealPressCoins[i][2];
    if (playerShown >= gPlayers[playerIndex].coins) {
        playerShown = -1;
    }
    return playerShown;
}

// The Boo steals coins from the players while they press the button.
s32 mb3ev_TeresaStealAll(u8 *amounts) {
    s32 coins[MAX_PLAYERS];
    s32 angle[MAX_PLAYERS];
    s32 presses[MAX_PLAYERS];
    s32 state[MAX_PLAYERS];
    s16 booGrp[MAX_PLAYERS];
    s16 playerGrp[MAX_PLAYERS];
    s16 playerAnim[MAX_PLAYERS];
    MBVibrateWork *vib[MAX_PLAYERS];
    s16 booAnim;
    s16 delay;
    void *data;
    s32 total;
    s32 i;
    s32 j;

    data = DataRead(0xA000B);
    booAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index || gPlayers[i].coins == 0) {
            booGrp[i] = -1;
        } else {
            booGrp[i] = SprCreate(1, 5);
            SprAnimSet(booGrp[i], 0, booAnim, 0);
            SprPrioSet(booGrp[i], 0, 10);
            HuSprAnmModeSet(booGrp[i], 0, HUSPR_ANM_STOP);
            SprAttrSet(booGrp[i], 0, HUSPR_ATTR_XLU);
            SprPosSet(booGrp[i], 0, mb3_booPos[i].x, mb3_booPos[i].y);
            HuSprAlphaSet(booGrp[i], 0, 0);
            playerGrp[i] = SprCreate(1, 5);
            data = DataRead(mb3_characterFiles[gPlayers[i].character]);
            playerAnim[i] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(playerGrp[i], 0, playerAnim[i], 0);
            SprPrioSet(playerGrp[i], 0, 10);
            HuSprAnmModeSet(playerGrp[i], 0, HUSPR_ANM_FRAMES);
            if (i & 1) {
                SprAttrSet(playerGrp[i], 0, HUSPR_ATTR_FLIP_X | HUSPR_ATTR_XLU);
            } else {
                SprAttrSet(playerGrp[i], 0, HUSPR_ATTR_XLU);
            }
            SprPosSet(playerGrp[i], 0, mb3_booPos[i].x - (mb3_booSteps[i].x * 16.0f) - 8.0f,
                      (mb3_booSteps[i].y * 16.0f) + mb3_booPos[i].y);
            HuSprAlphaSet(playerGrp[i], 0, 0);
        }
    }

    for (i = 0; i < 17; i++) {
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (booGrp[j] != -1) {
                SprPosSet(booGrp[j], 0, (i * mb3_booSteps[j].x) + mb3_booPos[j].x,
                          (i * mb3_booSteps[j].y) + mb3_booPos[j].y);
                HuSprAlphaSet(booGrp[j], 0, i << 4);
                HuSprAlphaSet(playerGrp[j], 0, i << 4);
            }
        }
        HuPrcVSleep();
    }
    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] != -1) {
            HuSprAlphaSet(booGrp[j], 0, 255);
            HuSprAlphaSet(playerGrp[j], 0, 255);
        }
    }
    MBWinInsertOpen(0x43, NULL, 0, 0, 0, 0);
    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] != -1) {
            MBPlayerVibrate(j, 2);
        }
    }
    mb3ev_MashMessageShow();
    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] != -1) {
            presses[j] = 0;
            state[j] = 0;
            angle[j] = 0;
            coins[j] = 0;
            vib[j] = MBPlayerVibrateObjCreate(j, 3, 5);
        }
    }

    HuAudFXPlay(0x376);
    delay = MBRand(10.0f) + 1;
    for (i = 0; i < 150; i++, delay--) {
        if (delay == 0) {
            HuAudFXPlay(0xE4);
            delay = MBRand(15.0f) + 30;
        }
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (booGrp[j] != -1) {
                if (state[j] >= 2) {
                    state[j]--;
                }
                if (state[j] == 0) {
                    SprPosSet(booGrp[j], 0, (mb3_booSteps[j].x * 16.0f) + mb3_booPos[j].x,
                              (mb3_booSteps[j].y * 16.0f) + mb3_booPos[j].y + (sinf((i * 90) * 0.017453292519943295) * 2.0f));
                } else if (state[j] == 9) {
                    SprPosSet(booGrp[j], 0,
                              (mb3_booSteps[j].x * 16.0f) + mb3_booPos[j].x + (sinf((angle[j] * 90) * 0.017453292519943295) * 2.0f),
                              (mb3_booSteps[j].y * 16.0f) + mb3_booPos[j].y);
                    SprPosSet(playerGrp[j], 0,
                              mb3_booPos[j].x - 8.0f + (sinf((angle[j] * 90) * 0.017453292519943295) * 2.0f),
                              (mb3_booSteps[j].y * 16.0f) + mb3_booPos[j].y);
                    angle[j]++;
                }
                if (gPlayers[j].flags & PLAYER_IS_CPU ? (state[j] == 0 || (gPlayers[j].cpu_difficulty2 == 0 ? state[j] < 7 : gPlayers[j].cpu_difficulty2 == 1 ? state[j] < 8 : state[j] < 10))
                                           : (ContBtnDown[gPlayers[j].port] & A_BUTTON)) {
                    presses[j]++;
                    state[j] = 10;
                    if (coins[j] == 0) {
                        HuSprAnmSet(playerGrp[j], 0, 1, 0);
                        HuSprAnmModeSet(playerGrp[j], 0, HUSPR_ANM_FRAMES);
                        coins[j] = 1;
                        SprPosSet(playerGrp[j], 0, mb3_booPos[j].x - 8.0f, (mb3_booSteps[j].y * 16.0f) + mb3_booPos[j].y);
                    }
                }
                if (state[j] == 0 && coins[j] == 1) {
                    HuSprAnmSet(playerGrp[j], 0, 0, 0);
                    HuSprAnmModeSet(playerGrp[j], 0, HUSPR_ANM_FRAMES);
                    coins[j] = 0;
                    SprPosSet(playerGrp[j], 0, mb3_booPos[j].x - (mb3_booSteps[j].x * 16.0f) - 8.0f,
                              (mb3_booSteps[j].y * 16.0f) + mb3_booPos[j].y);
                }
            }
        }
        HuPrcVSleep();
    }

    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] != -1) {
            MBPlayerVibrateObjKill(vib[j]);
        }
    }
    omAddPrcObj(mb3ev_MesWinCloseProc, 0x1000, 0, 0);
    for (i = 16; i >= -16; i -= 2) {
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (booGrp[j] != -1) {
                SprPosSet(booGrp[j], 0, (i * mb3_booSteps[j].x) + mb3_booPos[j].x,
                          (i * mb3_booSteps[j].y) + mb3_booPos[j].y);
                SprPosSet(playerGrp[j], 0, ((i - 16) * mb3_booSteps[j].x) + mb3_booPos[j].x - 8.0f,
                          (i * mb3_booSteps[j].y) + mb3_booPos[j].y);
            }
        }
        HuPrcVSleep();
    }
    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] != -1) {
            HuSprAnmSet(playerGrp[j], 0, 0, 0);
            HuSprAnmModeSet(playerGrp[j], 0, HUSPR_ANM_FRAMES);
        }
    }
    for (i = 16; i >= 0; i -= 2) {
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (booGrp[j] != -1) {
                HuSprAlphaSet(booGrp[j], 0, i << 4);
            }
        }
        HuPrcVSleep();
    }
    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] != -1) {
            SprKill(booGrp[j]);
            SprKill(playerGrp[j]);
            SprAnimKill(playerAnim[j]);
        }
    }
    SprAnimKill(booAnim);

    total = 0;
    for (j = 0; j < MAX_PLAYERS; j++) {
        if (booGrp[j] == -1) {
            amounts[j] = 0;
        } else {
            // coins[] told until now if the picture of a pulling player is shown.
            for (i = 0; i < sizeof(mb3_stealTurnCoins) / sizeof(mb3_stealTurnCoins[0]); i++) {
                if (GwSystem.current_turn >= mb3_stealTurnCoins[i][0] && GwSystem.current_turn <= mb3_stealTurnCoins[i][1]) {
                    break;
                }
            }
            coins[j] = mb3_stealTurnCoins[i][2];
            for (i = 0; i < sizeof(mb3_stealPressCoins) / sizeof(mb3_stealPressCoins[0]); i++) {
                if (presses[j] >= mb3_stealPressCoins[i][0] && presses[j] <= mb3_stealPressCoins[i][1]) {
                    break;
                }
            }
            coins[j] -= mb3_stealPressCoins[i][2];
            if (coins[j] >= gPlayers[j].coins) {
                coins[j] = gPlayers[j].coins;
            }
            total += coins[j];
            amounts[j] = coins[j];
        }
    }
    return total;
}

// A coin flies with the Boo.
void mb3ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb3_stolenCoin);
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
void mb3ev_TeresaCoinCreate(Object *boo) {
    Process *process = omAddPrcObj(mb3ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = boo;
}

// Closes gate 1.
void mb3ev_KeyGate1Close(void) {
    mb3ev_KeyGateClose(0);
}

// Closes gate 2.
void mb3ev_KeyGate2Close(void) {
    mb3ev_KeyGateClose(1);
}

// Starts a sparkle.
omObjData *mb3ev_SparkleCreate(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, mb3ev_SparkleMain);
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

// Starts a sparkle, second form.
omObjData *mb3ev_SparkleCreate2(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, mb3ev_SparkleMain);
    work = omObj->data = HuMemAllocTag(sizeof(SparkleWork), OM_OBJ_TAG);
    work->alpha = 255.0f;
    work->scaleSpeed = scaleSpeed;
    work->speed = speed;
    HuVecCopy3F(&work->dir, dir);

    obj = MBModelFileCreate(0xA0240, 0, 1.0f, 0.0f, 0);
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
void mb3ev_SparkleMain(omObjData *omObj) {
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
void mb3ev_ItemMajinLamp(void) {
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
    mb3ev_ItemUseShow();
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
            mb3ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        angle += 20;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(255, 255, 255);
    MBMasuLinkFind(mb3_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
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
            mb3ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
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
void mb3ev_ItemMajinLampStar(void) {
    GW_SYSTEM *system = &GwSystem;

    mbStarLampF = 1;
    MBMasuEventCall(mb3_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], 1);
    mbStarLampF = 0;
    if (MBExitTypeGet() >= 0) {
        HuPrcSleep(-1);
    }
}

// Item: the Warp Block. The player hits a block that picks another player and both change places. The space where the player lands works as if the player had walked there.
void mb3ev_ItemWarpBlock(void) {
    s32 playerNo;
    s16 space;
    GW_PLAYER *player;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    mb3ev_ItemUseShow();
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
void mb3ev_ItemMove(void) {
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
Process *mb3ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    ItemMoveWork *work;

    process = omAddPrcObj(mb3ev_ItemMove, 0x4001, 0, 0x40);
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
void mb3ev_ItemEatShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb3_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(group, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, 30));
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
void mb3ev_ItemUseShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    s32 alpha;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb3_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y);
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
    mb3ev_ItemMoveCreate(group, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, mb3_itemUsePos[system->current_player_index].x, mb3_itemUsePos[system->current_player_index].y, 30);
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
void mb3ev_ItemChestTake(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb3_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb3_itemChestPos[system->current_player_index].x, mb3_itemChestPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(group, mb3_itemChestPos[system->current_player_index].x, mb3_itemChestPos[system->current_player_index].y, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, 30));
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
void mb3ev_ItemBellShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 j;

    group = SprCreate(1, 5);
    data = DataRead(mb3_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(group, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, 30));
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
void mb3ev_ItemPlunderChest(void) {
    GW_SYSTEM *system = &GwSystem;
    s8 players[MAX_PLAYERS];
    char loser[16];
    char taker[16];
    Object *obj;
    s32 count;
    s32 i;

    count = 0;
    mb3ev_ItemUseShow();
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(-1, mb3_itemUsePos[system->current_player_index].x, mb3_itemUsePos[system->current_player_index].y, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, 1));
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
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(-1, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, mb3_itemChestPos[system->current_player_index].x, mb3_itemChestPos[system->current_player_index].y, 5));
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
    mb3ev_ItemChestTake();
}

// The player turns into Bowser.
void mb3ev_KSuitStart(void) {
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
void mb3ev_KSuitEnd(void) {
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
void mb3ev_ItemBombCreate(void) {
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
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(-1, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, 1));
    HuPrcChildWatch();
    HuAudFXPlay(25);
    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index, i * 25);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 256);
    MBPlayerMotionSet(CUR_PLAYER, 3, 0);
    HuPrcSleep(30);
    MBDlgResultWinExec(mb3_koopaMessages[system->current_board_index]);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(-1, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, 30));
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
void mb3ev_ItemBombMain(void) {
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
            HuPrcChildLink(HuPrcCurrentGet(), mb3ev_ItemMoveCreate(-1, mb3_itemPlayerPos[system->current_player_index].x, mb3_itemPlayerPos[system->current_player_index].y, mb3_itemPos[system->current_player_index].x, mb3_itemPos[system->current_player_index].y, 30));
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
        mb3ev_FakeStarVanish();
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
    MBMasuLinkFind(mb3_starEventSpaces[system->current_star_space], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    space = GetSpaceData(mb3_starEventSpaces[system->current_star_space]);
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
    MBDlgWinExec(mb3_koopaFaces[system->current_board_index], mb3_koopaMessages[system->current_board_index] + 1);
    MBKSuitMotionSet(-1, 2);
    HuPrcVSleep();
    MBDiceNumSet(system->current_player_index, 3);
}

// Bowser disappears in smoke.
void mb3ev_KoopaVanish(void) {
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
    MBDlgResultWinExec(mb3_koopaMessages[GwSystem.current_board_index] + 8);
    mbBoardData.koopaTalkF = 0;
}

// Bowser takes the coins of the players on his space.
void mb3ev_KSuitCoinSteal(void) {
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
            MBDlgWinInsertCreate(mb3_koopaFaces[system->current_board_index], mb3_koopaMessages[system->current_board_index] + 6, (s32)names[0], 0, 0, 0, 0);
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
            MBDlgWinExec(mb3_koopaFaces[system->current_board_index], mb3_koopaMessages[system->current_board_index] + 7);
        }
    } else {
        names[0][0] = names[1][0] = names[2][0] = names[3][0] = 0;
        for (i = 0; i < count; i++) {
            names[i][0] = 24;
            names[i][1] = gPlayers[players[i]].character;
            names[i][2] = 0;
        }
        MBDlgWinInsertCreate(mb3_koopaFaces[system->current_board_index], mb3_koopaMessages[system->current_board_index] + 1 + count, (s32)names[0], (s32)names[1], (s32)names[2], (s32)names[3], 0);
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
void mb3ev_ItemMasuEvent(void) {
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

// Counts the turns of day and night.
void mb3ev_DayCountNext(void) {
    mbBoardData.data[0] = (mbBoardData.data[0] + 1) % 4;
}

// Message that day or night begins.
void mb3ev_DayMessageShow(void) {
    if (mbBoardData.data[0] == DAY_FIRST) {
        HuAudFXPlay(0x3D1);
        MBDlgResultWinExec(0x2F9);
    } else {
        HuAudFXPlay(0x3D2);
        MBDlgResultWinExec(0x2F8);
    }
}

// Changes between day and night.
void mb3ev_DayChange(void) {
    switch (mbBoardData.data[0]) {
        case DAY_FIRST:
        case DAY_SECOND:
            mbBoardData.data[0] = NIGHT_FIRST;
            WipeColorSet(0xFF, 0xFF, 0xFF);
            MBExitReloadSet(13);
            MBExitWipeSet(14);
            break;
        case NIGHT_FIRST:
        case NIGHT_SECOND:
        default:
            mbBoardData.data[0] = DAY_FIRST;
            MBExitReloadSet(14);
            MBExitWipeSet(13);
            break;
    }
    MBMasuEventResultSet(1);
}

// Computer: chooses its answer to the guard.
s32 mb3ev_ComGuardChoice(s32 index) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = 1;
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
void mb3ev_GuardEvent(s32 index) {
    GW_SYSTEM *system = &GwSystem;
    Object *guard = mb3_guards[index];
    Vec dir;
    s16 chain;
    s16 space;
    MBArrowSel *window;
    SpaceData *target;
    s16 node;
    DecisionTreeNonLeafNode *tree;
    s32 steps;
    s32 side;
    s32 choice;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb3_BranchHelpStart();
    window = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb3_guardBranchSpaces[index]);
    MBArrowSelStart(window, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER) != 0) {
        if (GwSystem.current_player_index == 4) {
            switch (index) {
                case 0:
                    tree = mb3_guardKoopaTree1;
                    break;
                case 1:
                    tree = mb3_guardKoopaTree2;
                    break;
                case 2:
                default:
                    tree = mb3_guardKoopaTree3;
                    break;
            }
        } else {
            switch (index) {
                case 0:
                    tree = mb3_guardComTree1;
                    break;
                case 1:
                    tree = mb3_guardComTree2;
                    break;
                case 2:
                default:
                    tree = mb3_guardComTree3;
                    break;
            }
        }
        steps = MBComTreeExec(tree);
        for (i = 0; i < steps; i++) {
            MBArrowSelMesgSend(window, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(window, MB_ARROW_CONFIRM);
    }
    side = MBArrowSelWait(window);
    MBArrowSelKill(window);
    mb3_BranchHelpEnd();
    node = mb3_guardSpaces[index * 2 + side];
    if (mbBoardData.data[mb3_guardDataNos[index]] == side) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, node);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (mbBoardData.data[0] == NIGHT_FIRST || mbBoardData.data[0] == NIGHT_SECOND) {
            MBDlgResultWinExec(0x1F);
            node = mb3_guardSpaces[index * 2 + (side ^ 1)];
        } else if (gPlayers[system->current_player_index].coins < 5) {
            HuAudFXPlay(0xEA);
            MBDlgWinExec(CHAR_WHOMP, 0x1C);
            node = mb3_guardSpaces[index * 2 + (side ^ 1)];
        } else {
            HuAudFXPlay(0xEA);
retry:
            MBDlgWinCreate(CHAR_WHOMP, 0x1B);
            choice = mb3ev_ComGuardChoice(index);
            MBDlgWinClose();
            MBDlgWinKill();
            switch (choice) {
                case 0:
                    MBCoinChangeCreate(system->current_player_index, -5);
                    MBCoinTakeCreate(system->current_player_index, -5);
                    HuPrcSleep(30);
                    MBDlgWinExec(CHAR_WHOMP, 0x1E);
                    target = GetSpaceData(mb3_guardSpaces[index * 2 + mbBoardData.data[mb3_guardDataNos[index]]]);
                    mbBoardData.data[mb3_guardDataNos[index]] ^= 1;
                    target = GetSpaceData(mb3_guardSpaces[index * 2 + mbBoardData.data[mb3_guardDataNos[index]]]);
                    MBMotionSet(guard, 0, 2);
                    MBVecDirGet(&guard->coords, &target->coords, &dir);
                    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&guard->rot, &dir, &guard->rot, 10));
                    HuPrcChildWatch();
                    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&guard->coords, &target->coords, &guard->coords, 30));
                    HuPrcChildWatch();
                    MBVecDirGet(&guard->coords, &GetSpaceData(mb3_guardTurnSpaces[index])->coords, &dir);
                    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&guard->rot, &dir, &guard->rot, 10));
                    HuPrcChildWatch();
                    MBMotionSet(guard, -1, 2);
                    break;
                case 1:
                    MBDlgWinExec(CHAR_WHOMP, 0x1D);
                    node = mb3_guardSpaces[index * 2 + (side ^ 1)];
                    break;
                case 2:
                    mb3_MapView();
                    goto retry;
            }
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    }
    MBMasuLinkFind(node, &chain, &space);
    MBMoveNextMasuSet(CUR_PLAYER, chain, space);
    omDelPrcObj(NULL);
}

// Guard 1: the player pays to pass.
void mb3ev_Guard1Event(void) {
    mb3ev_GuardEvent(0);
}

// Guard 2: the player pays to pass.
void mb3ev_Guard2Event(void) {
    mb3ev_GuardEvent(1);
}

// Guard 3: the player pays to pass.
void mb3ev_Guard3Event(void) {
    mb3ev_GuardEvent(2);
}

// A guard walks to its other place.
void mb3ev_GuardMoveMain(void) {
    Vec rot;
    s32 index;
    Object *obj;
    SpaceData *space;

    index = ((FollowWork *)HuPrcCurrentGet()->user_data)->index;
    obj = mb3_guards[index];
    GetSpaceData(mb3_guardSpaces[index * 2 + mbBoardData.data[mb3_guardDataNos[index]]]);
    mbBoardData.data[mb3_guardDataNos[index]] ^= 1;
    space = GetSpaceData(mb3_guardSpaces[index * 2 + mbBoardData.data[mb3_guardDataNos[index]]]);
    MBMotionSet(obj, 0, 2);
    MBVecDirGet(&obj->coords, &space->coords, &rot);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&obj->rot, &rot, &obj->rot, 10));
    HuPrcChildWatch();
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&obj->coords, &space->coords, &obj->coords, 30));
    HuPrcChildWatch();
    MBVecDirGet(&obj->coords, &GetSpaceData(mb3_guardTurnSpaces[index])->coords, &rot);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&obj->rot, &rot, &obj->rot, 10));
    HuPrcChildWatch();
    MBMotionSet(obj, -1, 2);
    omDelPrcObj(NULL);
}

// Starts the walk of a guard.
void mb3ev_GuardMove(s32 index) {
    Process *process;
    FollowWork *work;

    if (GwSystem.current_player_index == 4 || mbBoardData.data[0] >= NIGHT_FIRST) {
        return;
    }
    if (mbBoardData.data[0] >= DAY_FIRST) {
        process = omAddPrcObj(mb3ev_GuardMoveMain, 0x1005, 0, 0x40);
        work = process->user_data = HuMemMemoryAlloc(process->heap, sizeof(FollowWork));
        work->index = index;
    }
}

// Guard 1 walks to its other place.
void mb3ev_Guard1Move(void) {
    mb3ev_GuardMove(0);
}

// Guard 2 walks to its other place.
void mb3ev_Guard2Move(void) {
    mb3ev_GuardMove(1);
}

// Guard 3 walks to its other place.
void mb3ev_Guard3Move(void) {
    mb3ev_GuardMove(2);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
// "found" skips the lookup for the caller without a fixed space: the lookup in both cases or an if (kind != -1) adds loads
// (at least 8 lines differ).
void mb3ev_TeresaEvent(void) {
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
    switch (space) {
        case 2:
            kind = 0;
            lookSpace = 122;
            break;
        case 19:
            kind = 1;
            lookSpace = 121;
            break;
        case 7:
            kind = 0;
            lookSpace = 119;
            break;
        case 8:
            kind = 1;
            lookSpace = 120;
            break;
        default:
            kind = -1;
            lookSpace = -1;
            boo = MBModelLinkCreate(mb3_teresa);
            MBModelDispOff(boo);
            boo->velocity.x = 10.0f;
            spaceData = GetSpaceData(space);
            HuVecCopyXYZ(&boo->coords, spaceData->coords.x, spaceData->coords.y + 10.0f, spaceData->coords.z);
            goto found;
    }
    boo = mb3_teresas[kind];
found:
    HuAudFXPlay(0xEB);
    mb3ev_TeresaFadeIn(boo);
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
        choice = mb3_ComTeresaChoice(enabled);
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
                victim = mb3_ComPlayerChoice(choice, enabled);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (victim) {
                    case -1:
                        goto retry;
                    case 3:
                        if (kind == -1) {
                            mb3_MapViewNoReturn();
                            HuWinPauseF = 1;
                            omAllPause();
                        } else {
                            mb3_MapView();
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
                mb3ev_TeresaFadeOut(boo);
                if (choice == 0) {
                    coins = mb3ev_TeresaCoinSteal(mb3_otherPlayers[system->current_player_index][victim]);
                    mb3ev_TeresaFadeIn(boo);
                    if (coins == -1) {
                        coins = gPlayers[mb3_otherPlayers[system->current_player_index][victim]].coins;
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, 0x6BF, (s32)text[0], 0, 0, 0, 0);
                    } else {
                        for (i = 0; i < sizeof(mb3_stealMessages) / sizeof(mb3_stealMessages[0]); i++) {
                            if (system->current_turn >= mb3_stealMessages[i].firstTurn && system->current_turn <= mb3_stealMessages[i].lastTurn &&
                                coins >= mb3_stealMessages[i].minCoins && coins <= mb3_stealMessages[i].maxCoins) {
                                break;
                            }
                        }
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, mb3_stealMessageNos[mb3_stealMessages[i].message - 7], (s32)text[0], 0, 0, 0, 0);
                    }
                    MBDlgWinClose();
                    MBDlgWinKill();
                    step = coins / 90.0f;
                    progress = 0.0f;
                    mb3_stolenCoin = MBModelCreate(24, NULL);
                    MBModelTempAllocFree(mb3_stolenCoin);
                    MBModelDispOff(mb3_stolenCoin);
                    vibrate = MBPlayerVibrateObjCreate(mb3_otherPlayers[system->current_player_index][victim], 3, 5);
                    while (coins != 0) {
                        progress += step;
                        if (progress >= 1.0f) {
                            progress -= 1.0f;
                            mb3ev_TeresaCoinCreate(boo);
                            MBCoinTakeCreate(system->current_player_index, 1);
                            MBCoinTakeCreateSound(mb3_otherPlayers[system->current_player_index][victim], -1, 0);
                            coins--;
                        }
                        HuPrcVSleep();
                    }
                    MBPlayerVibrateObjKill(vibrate);
                    HuPrcSleep(20);
                    MBModelKill(mb3_stolenCoin);
                    MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
                    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                    HuPrcSleep(5);
                    CharFXPlay(0x103, gPlayers[system->current_player_index].character);
                    HuPrcSleep(45);
                } else {
                    mb3ev_TeresaStarSteal(mb3_otherPlayers[system->current_player_index][victim]);
                    mb3ev_TeresaFadeIn(boo);
                    mb3_isTeresaStar = 1;
                    mb3ev_StarGetStart(boo);
                    mb3_isTeresaStar = 0;
                }
                if (kind == -1) {
                    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                }
                break;
            case 2:
                mb3ev_TeresaFadeOut(boo);
                MBDlgWinExec(CHAR_BOO, 0x6B7);
                break;
            case 3:
                if (kind == -1) {
                    mb3_MapViewNoReturn();
                    HuWinPauseF = 1;
                    omAllPause();
                } else {
                    mb3_MapView();
                }
                goto retry;
        }
    }
    if (choice != 2) {
        mb3ev_TeresaFadeOut(boo);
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

// A place where Boo is only at the other time of the day: shows a message about it.
void mb3ev_TeresaHintEvent(void) {
    s16 space = MBMasuCurGet();
    s16 lookSpace;
    GW_SYSTEM *system = &GwSystem;

    if (system->current_player_index == 4) {
        return;
    }
    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    lookSpace = 0;
    switch (space) {
        case 7:
            lookSpace = 0x77;
            break;
        case 8:
            lookSpace = 0x78;
            break;
        case 19:
            lookSpace = 0x79;
            break;
        case 2:
            lookSpace = 0x7A;
            break;
    }
    MBPlayerTurnMasu(CUR_PLAYER, 8, lookSpace);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
    HuPrcChildWatch();
    switch (space) {
        case 2:
        case 19:
            MBDlgResultWinExec(0x304);
            break;
        case 7:
        case 8:
            MBDlgResultWinExec(0x303);
            break;
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
}

// A player waits until Mr. I comes near and then runs in front of him to the end of the way.
void mb3ev_MrIPlayerMain(void) {
    Vec pos;
    EscapeWork *work;
    MBVibrateWork *vibrate;
    GW_PLAYER *player;
    Object *obj;
    Object *target;
    Process *process;
    s16 *path;
    s32 start;
    s32 order;
    SpaceData *space;
    s32 pathNo;

    work = HuPrcCurrentGet()->user_data;
    target = mb3_mrI;
    player = BoardPlayerGet(work->playerNo);
    obj = player->player_obj;
    start = work->start;
    order = work->order;
    pathNo = work->path;
    path = mb3_mrIPaths[pathNo];
    path += start + 1;
    process = HuPrcCurrentGet();
    while (!(HuVecDistance(&GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index))->coords, &target->coords) < 2.0f * (order * 2.5f) + 31.0f)) {
        MBVecDirGet(&obj->coords, &target->coords, &obj->rot);
        HuPrcVSleep();
    }
    vibrate = MBPlayerVibrateObjCreate(work->playerNo, 0, 5);
    CharFXPlayPlayer(0x111, work->playerNo);
    if (work->playerNo == GwSystem.current_player_index) {
        MBPlayerMotionSet(CUR_PLAYER, 1, 2);
    } else {
        MBMotionSet(obj, 1, 2);
    }
    while (*path != -1) {
        space = GetSpaceData(*path);
        path++;
        HuVecCopy3F(&pos, &space->coords);
        MBVecDirGet(&obj->coords, &pos, &obj->rot);
        HuPrcChildLink(process, MBPosStepEndCreate(&obj->coords, &pos, &obj->coords, 2.5f));
        HuPrcChildWatch();
    }
    HuVecCopy3F(&pos, &GetSpaceData(mb3_mrIGoalSpaces[pathNo])->coords);
    pos.x += mb3_mrIPlayerOfs[order].x;
    pos.z += mb3_mrIPlayerOfs[order].z;
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(process, MBPosStepCreate(&obj->coords, &pos, &obj->coords, 2.5f));
    HuPrcChildWatch();
    MBPlayerVibrateObjKill(vibrate);
    if (work->playerNo == GwSystem.current_player_index) {
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    } else {
        MBMotionSet(obj, -1, 2);
    }
    MBMasuLinkFind(mb3_mrIGoalSpaces[pathNo], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    omDelPrcObj(NULL);
}

// Asks if the player wants to pay Mr. I; a computer player decides with a tree.
s32 mb3ev_ComMrIChoice(s32 no) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                if (no == 0) {
                    steps = MBComTreeExec(mb3_comMrITree1) + 1;
                } else {
                    steps = MBComTreeExec(mb3_comMrITree2) + 1;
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

// Mr. I: for some coins he brings the player to a distant space.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb3ev_MrIEvent(s32 side) {
    GW_SYSTEM *system = &GwSystem;
    Vec camera;
    GW_PLAYER *player;
    EscapeWork *work;
    Process *process;
    Object *obj;
    SpaceData *space;
    s16 *path;
    s16 spaceIndex;
    s32 choice;
    s32 start;
    s32 count;
    s32 i;

    player = BoardPlayerGet(CUR_PLAYER);
    if (system->current_player_index != 4) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        HuAudFXPlay(0x3D3);
        spaceIndex = mb3_mrISpaces[side];
        obj = MBModelCreate(0xA0, mb3_mrIMotions);
        mb3_mrI = obj;
        space = GetSpaceData(spaceIndex);
        HuVecCopy3F(&obj->coords, &space->coords);
        MBVecDirGet(&obj->coords, &player->player_obj->coords, &obj->rot);
        MBMotionSet(obj, 0, 0);
        MBModelMotionWait(obj);
        MBPlayerTurnMasu(CUR_PLAYER, 8, spaceIndex);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (gPlayers[system->current_player_index].coins < mb3_mrIPrices[mbBoardData.data[0]]) {
            MBDlgWinExec(CHAR_MR_I, 0xE7);
        } else {
retry:
            switch (mbBoardData.data[0]) {
                case DAY_FIRST:
                case DAY_SECOND:
                    MBDlgWinCreate(CHAR_MR_I, 0xE5);
                    break;
                case NIGHT_FIRST:
                case NIGHT_SECOND:
                default:
                    MBDlgWinCreate(CHAR_MR_I, 0xE6);
                    break;
            }
            choice = mb3ev_ComMrIChoice(side);
            MBDlgWinClose();
            MBDlgWinKill();
            switch (choice) {
                case 0:
                    system = &GwSystem;
                    MBCoinChangeCreate(system->current_player_index, -mb3_mrIPrices[mbBoardData.data[0]]);
                    MBCoinTakeCreate(system->current_player_index, -mb3_mrIPrices[mbBoardData.data[0]]);
                    HuPrcSleep(30);
                    MBDlgWinExec(CHAR_MR_I, 0xE9);
                    path = mb3_mrIPaths[side];
                    count = 0;
                    start = 0;
                    do {
                        for (i = 0; i < MAX_PLAYERS; i++) {
                            player = BoardPlayerGet(i);
                            if (*path == MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index)) {
                                process = omAddPrcObj(mb3ev_MrIPlayerMain, 0x4800, 0, 0x40);
                                work = HuMemMemoryAlloc(process->heap, 0x20);
                                process->user_data = work;
                                work->playerNo = i;
                                work->start = start;
                                work->order = count;
                                work->path = side;
                                count++;
                            }
                        }
                        path++;
                        start++;
                    } while (*path != -1);
                    for (i = 0; i < MAX_PLAYERS; i++) {
                        player = BoardPlayerGet(i);
                        if (mb3_mrIGoalSpaces[side] == MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index)) {
                            HuVecCopy3F(&player->player_obj->coords, &GetSpaceData(mb3_mrIGoalSpaces[side])->coords);
                            player->player_obj->coords.x += mb3_mrIPlayerOfs[count].x;
                            player->player_obj->coords.z += mb3_mrIPlayerOfs[count].z;
                            count++;
                        }
                    }
                    player = BoardPlayerGet(CUR_PLAYER);
                    HuVecCopy3F(&camera, &player->player_obj->coords);
                    MBCameraFocusModeSet(4);
                    MBCameraFocusVecSet(&camera);
                    MBStatusHideAll();
                    HuAudFXPlay(0x3E1);
                    MBMotionSet(obj, -1, 2);
                    space = GetSpaceData(mb3_mrISpaces[side ^ 1]);
                    HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(&obj->coords, &space->coords, &obj->coords, 2.5f));
                    MBPosStepCreate(&camera, &GetSpaceData(mb3_mrICameraSpaces[side ^ 1])->coords, &camera, 2.5f);
                    HuPrcChildWatch();
                    HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(&camera, &player->player_obj->coords, &camera, 2.5f));
                    HuPrcChildWatch();
                    MBStatusShowAll();
                    MBCameraFocusModeSet(1);
                    MBMotionSet(obj, 0, 0);
                    Hu3DMotionTimeSet(obj->omObj1->model[0], Hu3DModelMotionMaxTimeGet(obj->omObj1->model[0]));
                    break;
                case 1:
                    MBDlgWinExec(CHAR_MR_I, 0xE8);
                    break;
                case 2:
                    mb3_MapView();
                    goto retry;
            }
        }
        HuAudFXPlay(0x3DD);
        Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
        HuPrcSleep(30);
        MBModelKill(obj);
        MBDiceNumberDisp(GwSystem.current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    }
}

// Mr. I at the first place.
void mb3ev_MrI1Event(void) {
    mb3ev_MrIEvent(0);
}

// Mr. I at the second place.
void mb3ev_MrI2Event(void) {
    mb3ev_MrIEvent(1);
}

// After the dance with the ghosts, when the board was loaded again: the player gets up in the morning.
void mb3ev_GhostDanceEnd(void) {
    if (mbBoardData.data[5] != 0) {
        CharFXPlay(0x111, gPlayers[GwSystem.current_player_index].character);
        HuAudFXPlay(0x3D1);
        MBDlgResultWinExec(0xEE);
        mbBoardData.data[5] = 0;
        MBPlayerMotionShiftSet(CUR_PLAYER, -1, 0, 10, 2);
        HuPrcSleep(10);
    }
}

// Asks if the player wants to dance with the ghosts; a computer player decides with a tree.
s32 mb3ev_ComGhostChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = MBComTreeExec(mb3_comGhostTree) + 1;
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

// The player and the ghosts dance in a circle, faster and faster.
void mb3ev_GhostDanceMain(void) {
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    SpaceData *space = GetSpaceData(0x80);
    f32 angle;
    f32 speed;
    s32 i;

    angle = 0.0f;
    speed = 2.0f;
    while (TRUE) {
        angle += speed;
        speed += speed * 0.025;
        HuVecCopy3F(&player->player_obj->coords, &space->coords);
        player->player_obj->coords.x += sindf(angle + mb3_spinAngles[0]) * 18.0f;
        player->player_obj->coords.z += cosdf(angle + mb3_spinAngles[0]) * 18.0f;
        for (i = 0; i < 4; i++) {
            HuVecCopy3F(&mb3_ghosts[i]->coords, &space->coords);
            mb3_ghosts[i]->coords.x += sindf(angle + mb3_spinAngles[i + 1]) * 18.0f;
            mb3_ghosts[i]->coords.z += cosdf(angle + mb3_spinAngles[i + 1]) * 18.0f;
        }
        MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
        for (i = 0; i < 4; i++) {
            MBVecDirGet(&mb3_ghosts[i]->coords, &space->coords, &mb3_ghosts[i]->rot);
        }
        HuPrcVSleep();
    }
}

// Graveyard: for 10 coins the player dances with the ghosts until the morning.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb3ev_GhostEvent(void) {
    GW_SYSTEM *system;
    Vec dir[5];
    Vec camera;
    SpaceData *space;
    GW_PLAYER *player;
    MBVibrateWork *vibrate;
    s32 choice;
    s32 alpha;
    s32 i;

    space = GetSpaceData(0x80);
    player = BoardPlayerGet(CUR_PLAYER);
    if (GwSystem.current_player_index == 4) {
        return;
    }
    MBDiceNumberKill(GwSystem.current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    for (i = 0; i < 4; i++) {
        mb3_ghosts[i] = MBModelCreate(mb3_ghostModels[i], mb3_ghostMotions[i]);
        HuVecCopy3F(&mb3_ghosts[i]->coords, &space->coords);
        mb3_ghosts[i]->coords.x += sindf(mb3_ghostAngles[i]) * 18.0f;
        mb3_ghosts[i]->coords.z += cosdf(mb3_ghostAngles[i]) * 18.0f;
        if (mb3_ghostModels[i] == 8) {
            Hu3DModelColorChangeInit(mb3_ghosts[i]->omObj1->model[0]);
            Hu3DModelColorChangeInit(mb3_ghosts[i]->omObj2->model[0]);
        }
    }
    HuAudFXPlay(0xEB);
    for (alpha = 0; alpha < 256; alpha += 12) {
        for (i = 0; i < 4; i++) {
            switch (mb3_ghostModels[i]) {
                case 8:
                    Hu3DModelTPLvlSet(mb3_ghosts[i]->omObj1->model[0], alpha);
                    Hu3DModelTPLvlSet(mb3_ghosts[i]->omObj2->model[0], alpha);
                    break;
                case 0xA0:
                    if (alpha == 0) {
                        MBMotionSet(mb3_ghosts[i], 0, 0);
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (mb3_ghostModels[i] == 8) {
            Hu3DModelTPLvlSet(mb3_ghosts[i]->omObj1->model[0], 255);
            Hu3DModelTPLvlSet(mb3_ghosts[i]->omObj2->model[0], 255);
        }
    }
    MBVecDirGet(&player->player_obj->coords, &mb3_ghosts[0]->coords, &dir[0]);
    MBVecTurnCreate(&player->player_obj->rot, &dir[0], &player->player_obj->rot, 10);
    for (i = 0; i < 4; i++) {
        MBVecDirGet(&mb3_ghosts[i]->coords, &player->player_obj->coords, &dir[i + 1]);
        MBVecTurnCreate(&mb3_ghosts[i]->rot, &dir[i + 1], &mb3_ghosts[i]->rot, 10);
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
    HuPrcChildWatch();
    if (gPlayers[GwSystem.current_player_index].coins < 10) {
        MBDlgWinExec(CHAR_BOO, 0xEB);
    } else {
retry:
        MBDlgWinCreate(CHAR_BOO, 0xEA);
        choice = mb3ev_ComGhostChoice();
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                system = &GwSystem;
                MBCoinChangeCreate(system->current_player_index, -10);
                MBCoinTakeCreate(system->current_player_index, -10);
                HuPrcSleep(30);
                MBDlgWinExec(CHAR_BOO, 0xED);
                player = BoardPlayerGet(CUR_PLAYER);
                HuVecCopy3F(&camera, &player->player_obj->coords);
                MBCameraFocusModeSet(4);
                MBCameraFocusVecSet(&camera);
                MBPosStepCreate(&camera, &space->coords, &camera, 1.0f);
                MBPlayerMotionSet(CUR_PLAYER, 0, 2);
                MBVecDirGet(&player->player_obj->coords, &mb3_ghosts[0]->coords, &player->player_obj->rot);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &mb3_ghosts[0]->coords, &player->player_obj->coords, 20));
                for (i = 0; i < 4; i++) {
                    HuVecCopy3F(&dir[i], &space->coords);
                    dir[i].x += sindf(mb3_ghostTargetAngles[i]) * 18.0f;
                    dir[i].z += cosdf(mb3_ghostTargetAngles[i]) * 18.0f;
                    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&mb3_ghosts[i]->coords, &dir[i], &mb3_ghosts[i]->coords, 20));
                    MBVecDirGet(&dir[i], &space->coords, &dir[i]);
                    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&mb3_ghosts[i]->rot, &dir[i], &mb3_ghosts[i]->rot, 20));
                }
                HuPrcChildWatch();
                HuAudFXPlay(0x3E2);
                vibrate = MBPlayerVibrateObjCreate(CUR_PLAYER, 1, 5);
                omAddPrcObj(mb3ev_GhostDanceMain, 0x4800, 0, 0);
                HuPrcSleep(90);
                MBPlayerVibrateObjKill(vibrate);
                MBCameraFocusModeSet(3);
                mbBoardData.data[5] = 1;
                mbBoardData.data[0] = DAY_FIRST;
                WipeColorSet(255, 255, 255);
                MBExitReloadSet(0);
                MBExitWipeSet(13);
                MBMasuEventResultSet(1);
                HuPrcSleep(10);
                return;
            case 1:
                MBDlgWinExec(CHAR_BOO, 0xEC);
                break;
            case 2:
                for (i = 0; i < 4; i++) {
                    if (mb3_ghostModels[i] == 8) {
                        Hu3DMotionClear(mb3_ghosts[i]->omObj1->model[0]);
                    }
                }
                mb3_MapView();
                for (i = 0; i < 4; i++) {
                    if (mb3_ghostModels[i] == 8) {
                        MBMotionSet(mb3_ghosts[i], -1, 2);
                    }
                }
                goto retry;
        }
    }
    for (alpha = 255; alpha >= 0; alpha -= 8) {
        for (i = 0; i < 4; i++) {
            switch (mb3_ghostModels[i]) {
                case 8:
                    Hu3DModelTPLvlSet(mb3_ghosts[i]->omObj1->model[0], alpha);
                    Hu3DModelTPLvlSet(mb3_ghosts[i]->omObj2->model[0], alpha);
                    break;
                case 0xA0:
                    if (alpha == 255) {
                        Hu3DMotionAttrChange(mb3_ghosts[i]->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBModelKill(mb3_ghosts[i]);
    }
    MBDiceNumberDisp(GwSystem.current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
}

// After the use of the lamp, when the board was loaded again: the message that night has come.
void mb3ev_LampEnd(void) {
    if (mbBoardData.data[6] != 0) {
        HuAudFXPlay(0x3D2);
        MBDlgResultWinExec(0x43C);
        mbBoardData.data[6] = 0;
    }
}

// Computer: chooses if it uses the lamp.
s32 mb3ev_ComLampChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = MBComTreeExec(mb3_comLampTree) + 1;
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

// Mystery Mansion: for 10 coins the Darkness Lamp turns day into night.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb3ev_LampEvent(void) {
    GW_SYSTEM *system = &GwSystem;
    Vec pos;
    GW_PLAYER *player;
    Object *lamp;
    MBVibrateWork *vibrate;
    s32 choice;
    s32 angle;
    s32 i;

    player = BoardPlayerGet(CUR_PLAYER);
    if (system->current_player_index != 4) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, 0x7F);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        switch (mbBoardData.data[0]) {
            case DAY_FIRST:
            case DAY_SECOND:
                if (gPlayers[system->current_player_index].coins < 10) {
                    MBDlgWinExec(CHAR_KAMEK, 0x439);
                } else {
retry:
                    MBDlgWinCreate(CHAR_KAMEK, 0x438);
                    choice = mb3ev_ComLampChoice();
                    MBDlgWinClose();
                    MBDlgWinKill();
                    switch (choice) {
                        case 0:
                            MBCoinChangeCreate(system->current_player_index, -10);
                            MBCoinTakeCreate(system->current_player_index, -10);
                            HuPrcSleep(30);
                            MBDlgWinExec(CHAR_KAMEK, 0x43B);
                            MBVecForwardSet(&pos);
                            MBVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 10);
                            MBStatusHideAll();
                            lamp = MBModelCreate(0xA2, NULL);
                            HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
                            for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
                                lamp->coords.y -= 1.0f;
                                HuPrcVSleep();
                            }
                            HuAudFXPlay(0x379);
                            vibrate = MBPlayerVibrateObjCreate(CUR_PLAYER, 1, 5);
                            angle = 180;
                            i = 0;
                            while (angle < 1440) {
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
                                    pos.y += 25.0f;
                                    pos.z += 15.0f;
                                    mb3ev_SparkleCreate2(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
                                }
                                HuPrcVSleep();
                                if (angle == 1080) {
                                    MBExitReloadSet(0);
                                    MBExitWipeSet(14);
                                }
                                angle += 20;
                                i++;
                            }
                            MBPlayerVibrateObjKill(vibrate);
                            mbBoardData.data[6] = 1;
                            mbBoardData.data[0] = NIGHT_FIRST;
                            MBMasuEventResultSet(1);
                            return;
                        case 1:
                            MBDlgWinExec(CHAR_KAMEK, 0x43A);
                            break;
                        case 2:
                            mb3_MapView();
                            goto retry;
                    }
                }
                break;
            case NIGHT_FIRST:
            case NIGHT_SECOND:
            default:
                MBDlgResultWinExec(0x43D);
                break;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    }
}

// Asks if Big Boo should steal coins or a star; a computer player takes a star if it can pay for it and at least two players have one.
s32 mb3ev_ComTeresaNightChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;
    s32 k;
    s32 total;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = 3;
                if (gPlayers[i].coins >= 150) {
                    for (k = 0, total = 0; k < MAX_PLAYERS; k++) {
                        if (k != i) {
                            total += gPlayers[k].stars != 0;
                        }
                    }
                    if (total >= 2) {
                        steps = 2;
                    }
                }
                if (steps == 3) {
                    for (k = 0, total = 0; k < MAX_PLAYERS; k++) {
                        if (k != i) {
                            total += gPlayers[k].coins;
                        }
                    }
                    if (total >= 15) {
                        steps = 1;
                    }
                }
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

// Big Boo, who is only a statue by day, steals from all other players: coins for 15 coins or stars for 150.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb3ev_TeresaNightEvent(void) {
    GW_SYSTEM *system = &GwSystem;
    char text[4][16];
    u8 enabled[4];
    u8 amounts[MAX_PLAYERS];
    MBVibrateWork *vibrate[MAX_PLAYERS];
    SpaceData *space;
    Object *boo;
    s16 choice;
    s32 richest;
    s32 most;
    s32 count;
    s32 i;
    f32 step;
    f32 progress;

    if (system->current_player_index == 4) {
        return;
    }
    choice = 0;
    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    switch (mbBoardData.data[0]) {
        case DAY_FIRST:
        case DAY_SECOND:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 0x7B);
            HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
            HuPrcChildWatch();
            MBDlgResultWinExec(0x45);
            break;
        case NIGHT_FIRST:
        case NIGHT_SECOND:
        default:
            space = GetSpaceData(0x7B);
            boo = MBModelLinkCreate(mb3_teresa);
            boo->velocity.x = -10.0f;
            HuVecCopyXYZ(&boo->scale, 2.5f, 2.5f, 2.5f);
            HuVecCopyXYZ(&boo->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
            MBModelDispOff(boo);
            HuAudFXPlay(0xEB);
            mb3ev_TeresaFadeIn(boo);
            MBModelTurnCreate(boo, &BoardPlayerGet(CUR_PLAYER)->player_obj->coords, 10);
            MBPlayerTurnMasu(CUR_PLAYER, 8, 0x7B);
            HuPrcSleep(10);
            HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
            HuPrcChildWatch();
            if (gPlayers[system->current_player_index].coins < 15) {
                MBDlgWinExec(CHAR_BIG_BOO, 0x3D);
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
                if (i == MAX_PLAYERS || gPlayers[system->current_player_index].coins < 150 ||
                    gPlayers[system->current_player_index].stars >= STARS_MAX) {
                    text[1][0] = 1;
                    enabled[1] = 0;
                } else {
                    text[1][0] = 8;
                    enabled[1] = 1;
                }
                text[1][1] = 0;
                enabled[2] = enabled[3] = 1;
                MBDlgWinInsertCreate(CHAR_BIG_BOO, 0x3C, (s32)text[0], (s32)text[1], 0, 0, 0);
                choice = mb3ev_ComTeresaNightChoice(enabled);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (choice) {
                    case 0:
                    case 1:
                        if (choice == 0) {
                            MBCoinChangeCreate(system->current_player_index, -15);
                            MBCoinTakeCreate(system->current_player_index, -15);
                        } else {
                            MBCoinChangeCreate(system->current_player_index, -150);
                            MBCoinTakeCreate(system->current_player_index, -150);
                        }
                        HuPrcSleep(30);
                        MBDlgWinExec(CHAR_BIG_BOO, 0x3F);
                        mb3ev_TeresaFadeOut(boo);
                        if (choice == 0) {
                            count = mb3ev_TeresaStealAll(amounts);
                            mb3ev_TeresaFadeIn(boo);
                            richest = -1;
                            most = 0;
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (most < amounts[i]) {
                                    richest = i;
                                    most = amounts[i];
                                }
                            }
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (amounts[i] != 0) {
                                    MBCoinChangeStatusCreate(i, -amounts[i]);
                                    if (i == richest) {
                                        MBCoinTakeCreateSound(i, -amounts[i], 1);
                                    } else {
                                        MBCoinTakeCreateSound(i, -amounts[i], 0);
                                    }
                                }
                            }
                            sprintf(text[0], "%d", count);
                            MBDlgWinInsertCreate(CHAR_BIG_BOO, 0x44, (s32)text[0], 0, 0, 0, 0);
                            MBDlgWinClose();
                            MBDlgWinKill();
                            step = count / 90.0f;
                            progress = 0.0f;
                            mb3_stolenCoin = MBModelCreate(24, NULL);
                            MBModelTempAllocFree(mb3_stolenCoin);
                            MBModelDispOff(mb3_stolenCoin);
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (i != system->current_player_index) {
                                    vibrate[i] = MBPlayerVibrateObjCreate(i, 3, 5);
                                }
                            }
                            while (count != 0) {
                                progress += step;
                                if (progress >= 1.0f) {
                                    progress -= 1.0f;
                                    mb3ev_TeresaCoinCreate(boo);
                                    MBCoinTakeCreate(system->current_player_index, 1);
                                    count--;
                                }
                                HuPrcVSleep();
                            }
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (i != system->current_player_index) {
                                    MBPlayerVibrateObjKill(vibrate[i]);
                                }
                            }
                            HuPrcSleep(20);
                            MBModelKill(mb3_stolenCoin);
                            MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
                            MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                            HuPrcSleep(5);
                            CharFXPlay(0x103, gPlayers[system->current_player_index].character);
                            HuPrcSleep(45);
                        } else {
                            count = mb3ev_TeresaStarSteal(CUR_PLAYER);
                            mb3ev_TeresaFadeIn(boo);
                            switch (count) {
                                case 1:
                                    MBDlgWinExec(CHAR_BIG_BOO, 0x42);
                                    break;
                                case 2:
                                    MBDlgWinExec(CHAR_BIG_BOO, 0x41);
                                    break;
                                case 3:
                                    MBDlgWinExec(CHAR_BIG_BOO, 0x40);
                                    break;
                            }
                            while (count != 0) {
                                if (count == 1) {
                                    mb3_isTeresaStar = 1;
                                    mb3ev_StarGetStart(boo);
                                    mb3_isTeresaStar = 0;
                                } else {
                                    mb3ev_StolenStarStart(boo);
                                }
                                count--;
                            }
                            if (gPlayers[system->current_player_index].stars >= 100) {
                                gPlayers[system->current_player_index].stars = 99;
                            }
                        }
                        break;
                    case 2:
                        mb3ev_TeresaFadeOut(boo);
                        MBDlgWinExec(CHAR_BIG_BOO, 0x3E);
                        break;
                    case 3:
                        mb3_MapView();
                        goto retry;
                }
            }
            if (choice != 2) {
                mb3ev_TeresaFadeOut(boo);
            }
            MBVecForwardSet(&boo->rot);
            MBModelKill(boo);
            break;
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
}

// Shows the board and the first star in the opening.
void mb3ev_OpStarMapView(void) {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb3_mapScissor);
    mb3_ObjectSetup();
    MBStart(2);
    omAddPrcObj(mb3ev_StarShow, 0x1005, 0x1000, 0);
}

// Computer: checks if it uses its item now.
s32 mb3_ComItemUseCheck(void) {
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
                if (MBComTreeExec(mb3_comGoldMushroomTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_BOWSER_SUIT:
            if (system->total_turns != system->current_turn) {
                if (MBComTreeExec(mb3_comKSuitTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_WARP_BLOCK:
            if (MBComTreeExec(mb3_comWarpBlockTree) != 0) {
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
            if (MBComTreeExec(mb3_comMajinLampTree) != 0 || gPlayers[playerNo].coins < 20) {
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
s32 mb3_ComShopItemCalc(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s32 slot;
    s32 i;
    s32 item;
    s32 otherSlot;

    player = BoardPlayerGet(CUR_PLAYER);
    slot = -1;
    for (i = 0; i < mb3_comShopItemNums[player->character]; i++) {
        item = mb3_comShopItems[player->character][i];
        slot = mb3ev_ShopItemIndexGet(item);
        if (slot != -1 && mbItemPriceTbl[item] + 20 <= gPlayers[system->current_player_index].coins) {
            if (MBRandCheck100(mb3_comShopRates[player->character][i]) != 0) {
                break;
            }
        }
    }
    if (i == mb3_comShopItemNums[player->character]) {
        slot = -1;
    }
    if (slot != -1) {
        if (mb3ev_ShopItemIndexGet(ITEM_MAGIC_LAMP) == slot) {
            return slot + 1;
        }
        if (mb3ev_ShopItemIndexGet(ITEM_BOO_BELL) == slot && mbItemPriceTbl[ITEM_BOO_BELL] + 50 <= gPlayers[system->current_player_index].coins) {
            return slot + 1;
        }
    }
    if (MBComTreeExec(mb3_comBuyKeyTree) == 0 && gPlayers[system->current_player_index].coins >= mbItemPriceTbl[ITEM_SKELETON_KEY]) {
        otherSlot = mb3ev_ShopItemIndexGet(ITEM_SKELETON_KEY);
        if (otherSlot != -1) {
            return otherSlot + 1;
        }
    }
    if (slot != -1) {
        return slot + 1;
    }
    i = MBComTreeExec(mb3_comShopTree);
    if (i == 0) {
        for (; i < mb3_comShopItemNums[player->character]; i++) {
            item = mb3_comShopItems[player->character][i];
            slot = mb3ev_ShopItemIndexGet(item);
            if (slot != -1 && mbItemPriceTbl[item] <= gPlayers[system->current_player_index].coins) {
                if (MBRandCheck100(mb3_comShopRates[player->character][i]) != 0) {
                    return slot + 1;
                }
            }
        }
    }
    if (system->current_board_index == 4) {
        mb3_isComShopNoItem = 1;
        return mb3ev_ShopItemCountGet() + 2;
    }
    slot = mb3ev_ShopItemIndexGet(ITEM_MUSHROOM);
    if (slot != -1) {
        return slot + 1;
    }
    return 1;
}

// Computer: works out if it enters the shop.
s32 mb3_ComShopEnterCalc(void) {
    if (mb3_isComShopNoItem != 0) {
        mb3_isComShopNoItem = 0;
        return 2;
    }
    return MBComTreeExec(mb3_comShopEnterTree) + 1;
}
