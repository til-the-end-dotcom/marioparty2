/*
 * Mystery Land, the fifth board.
 *
 * Events of its own: the curse, which a player pays for and which follows another player as a spirit,
 * the warps, which bring a player to another part of the board, and the relics, from which a UFO carries the player to the other relic for 10 coins.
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

extern s16 mb5_starFlags[]; // flag of each star place
extern s16 mb5_starEventSpaces[]; // space of the event of each star place
extern Object *mb5_star; // the star that is shown
extern Object *mb5_stars[]; // star of each place
extern s16 mb5_starShownFlags[]; // flag that hides the star of each place
extern s32 mb5_miniKoopaMapIcon; // picture of Baby Bowser or the false star on the map, -1 none
extern s32 mb5_keyGateSoundWaits[]; // pause before the second sound for each board
extern s32 mb5_keyGateStepSounds[]; // second sound of the opening gate for each board, -1 none
extern Object *mb5_keyGates[]; // the gates
extern s32 mb5_keyGateOpenSounds[]; // sound of the opening gate for each board, -1 none
extern s16 mb5_shopMapSpace; // space at the place of the item shop, for the map
extern s16 mb5_shopMapPos[][2]; // place of the item shop on the map
extern u8 *mb5_shopEnabled; // items of the shop that can be bought
extern s8 mb5_shopItems[][5]; // items of each shop, -1 none
extern s32 mb5_shopNo; // number of the shop
extern s32 mb5_isComShopNoItem; // the computer player found nothing to buy
extern DecisionTreeNonLeafNode mb5_comShopEnterTree[]; // decision of a computer player to enter the shop
extern s32 mb5_comStealType; // what a computer player lets Boo steal, 1 a star
extern DecisionTreeNonLeafNode mb5_comKeyTree1[]; // decision of a computer player to use the key at the first gate
extern DecisionTreeNonLeafNode mb5_comKeyTree2[]; // decision of a computer player to use the key at the second gate
extern DecisionTreeNonLeafNode mb5_comCurseTree[]; // decision of a computer player to pay for the curse
extern DecisionTreeNonLeafNode mb5_comUfoTree1[]; // decision of a computer player at the first relic
extern DecisionTreeNonLeafNode mb5_comUfoTree2[]; // decision of a computer player at the second relic
extern s16 mb5_starPosSpaces[]; // space at the place of each star
extern s16 mb5_starMapPos[][2]; // place of each star on the map
extern Object *mb5_keyGate; // the gate that was created last
extern u8 mb5_keyGateModels[][2]; // model of the gate for each board
extern s16 mb5_keyGatePosSpaces[]; // space at the place of each gate
extern s16 mb5_keyGateSpaces[][2]; // two spaces beside each gate
extern s16 mb5_keyGateMapPos[][2]; // place of each skeleton gate on the map
extern omObjData *mb5_curseObjs[]; // objects that move the signs of the curse
extern Object *mb5_curses[]; // sign of the curse above each player
extern s32 mb5_koopaMessages[]; // messages of Bowser on each board
extern s16 mb5_branch1Spaces[]; // spaces of the first branch
extern DecisionTreeNonLeafNode mb5_branch1ComTree[]; // decision of a computer player at the first branch
extern DecisionTreeNonLeafNode mb5_keyGateKoopaTree[]; // decision of Baby Bowser at the gates
extern s16 mb5_starSpaces[]; // space on which the star of each place stands
extern s16 mb5_earlyNoBlockSpaces[]; // spaces that never get one of the first five hidden blocks
extern s16 mb5_noBlockSpaces[]; // spaces that never get a hidden block
extern Vec2f mb5_booPos[]; // start places of Boo's picture for each player
extern s32 mb5_characterFiles[]; // picture of each character
extern Vec2f mb5_booSteps[]; // movement of Boo's picture per frame for each player
extern u8 mb5_stealTurnCoins[6][3]; // coins that Boo steals: first turn, last turn, coins
extern u8 mb5_stealPressCoins[14][3]; // coins saved by pressing A: fewest presses, most presses, coins
extern RectF mb5_mapScissor; // part of the screen that shows the map
extern event_table_entry mb5_spaceEvents1[]; // table of events of the spaces
extern event_table_entry mb5_spaceEvents3[]; // third table of events of the spaces
extern event_table_entry mb5_spaceEvents2[]; // second table of events of the spaces
extern s32 mb5_isFakeStar; // the star is the wrong one
extern MBHelpWin *mb5_branchHelp1; // first help text at a branch
extern MBHelpWin *mb5_branchHelp2; // second help text at a branch
extern MBHelpWin *mb5_branchHelp3; // third help text at a branch
extern MBHelpWin *mb5_branchHelp4; // fourth help text at a branch
extern MBHelpWin *mb5_branchHelp5; // fifth help text at a branch
extern s16 mb5_bankMapSpaces[]; // space at the place of each bank, for the map
extern s16 mb5_bankMapPos[][2]; // place of each bank on the map
extern Object *mb5_stolenCoin; // the coins that fly to Boo are copies of this one
extern Object *mb5_bankCoins[10]; // coins of the bank
extern Object *mb5_bankCoin; // the coin of the bank that was created last
extern s16 mb5_bankSpaces[]; // space at the place of the bank
extern Vec mb5_bankCoinOfs[]; // places of the coins of the bank
extern Vec mb5_bankCoinRots[]; // rotations of the coins of the bank
extern Object *mb5_teresas[]; // Boo of each place
extern Object *mb5_teresa; // the Boo that was created last
extern s16 mb5_teresaSpaces[]; // space at the place of each Boo
extern s16 mb5_teresaMapPos[][2]; // place of each Boo on the map
extern Vec2f mb5_itemChestPos[]; // places of the Plunder Chest, from which the player takes the item
extern Vec2f mb5_itemPlayerPos[]; // start places of the player's picture when an item is used
extern s32 mb5_isTeresaStar; // the star comes from Boo
extern Vec2f mb5_itemPos[]; // places of the item's picture for each player
extern s32 mb5_comCoinRanking[4]; // players sorted by their coins
extern s32 mb5_keyGateCloseSounds[]; // sound of the closing gate for each board, -1 none
extern u8 mb5_comTeresaRates[][4]; // chance that a computer player steals a star, by turns and coins
extern s32 mb5_comStealChoice; // entry in the list that the computer player picks
extern Process *mb5_starProcess; // process of the star that appears
extern DecisionTreeNonLeafNode mb5_comGoldMushroomTree[]; // decision of a computer player to use the Golden Mushroom
extern DecisionTreeNonLeafNode mb5_comKSuitTree[]; // decision of a computer player to use the Bowser Suit
extern DecisionTreeNonLeafNode mb5_comWarpBlockTree[]; // decision of a computer player to use the Warp Block
extern DecisionTreeNonLeafNode mb5_comMajinLampTree[]; // decision of a computer player to use the Magic Lamp
extern Vec2f mb5_itemUsePos[]; // places to which a used item moves
extern s16 mb5_koopaFaces[]; // speaker of the message on each board
extern s32 mb5_comStarRanking[4]; // players sorted by their place in the game
extern s32 mb5_comStealRank; // rank of the player from whom the computer player steals
extern u8 mb5_comShopItemNums[]; // number of items in comShopItems
extern u8 *mb5_comShopItems[]; // items that each character likes to buy
extern s8 *mb5_comShopRates[]; // chance to buy for the items in comShopItems
extern DecisionTreeNonLeafNode mb5_comBuyKeyTree[]; // decision of a computer player to buy a Skeleton Key
extern DecisionTreeNonLeafNode mb5_comShopTree[]; // item that a computer player buys otherwise
extern u8 mb5_miniKoopaGiveRates[]; // chance that Baby Bowser gives 5 coins instead of taking them, by place in the ranking
extern s32 mb5_guideMotionFile; // file of the motion of the star's guide
extern f32 mb5_guideRates[]; // motion speed of the star's guide on each board
extern s32 mb5_guideMotionFile2; // file of the second motion of the star's guide
extern s16 mb5_keyGate1Spaces[]; // spaces of the branch at the first gate
extern DecisionTreeNonLeafNode mb5_keyGate1ComTree[]; // decision of a computer player at the first gate
extern s16 mb5_keyGate2Spaces[]; // spaces of the branch at the second gate
extern DecisionTreeNonLeafNode mb5_keyGate2ComTree[]; // decision of a computer player at the second gate
extern u8 mb5_shopTurns[][3]; // turns at which the assortment of the shop changes
extern u8 mb5_shopKinds[][4]; // shop by part of the game and place in the ranking
extern s32 mb5_shopMessages[]; // message with the list of items for each shop
extern DecisionTreeNonLeafNode *mb5_comCurseTargetTrees[]; // decision for each player to become the target of the curse
extern s16 mb5_warpSpaces[]; // space to which each warp leads
extern s16 mb5_warpNextSpaces[]; // space after the one to which each warp leads
extern s16 mb5_starOrderMax[]; // last turn in which each entry of starOrder may be used
extern s16 mb5_starOrder[]; // order in which the star appears on its seven places
extern s16 mb5_noFakeStars[]; // places that never hold the wrong star, ends with -1

extern u8 mb5_otherPlayers[MAX_PLAYERS][3]; // numbers of the three other players, for the choice of one of them
extern StealMessage mb5_stealMessages[24]; // message for the number of stolen coins
extern s16 mb5_stealMessageNos[]; // message of each group in stealMessages

extern s16 mb5_ufoStartSpaces[]; // two spaces that give the direction in which the UFO looks
extern s16 mb5_relicSpaces[]; // space on top of each relic, above which the UFO stops
extern s16 mb5_ufoLandingSpaces[]; // space on which the player goes on after each flight

void mb5_StarCreate(s16 no);
void mb5ev_KeyGateSoundProc(void);
void mb5ev_ItemMove(void);
s32 mb5_ComShopItemCalc(void);
s32 mb5_ComShopEnterCalc(void);
void mb5_ComTeresaRankSet(void);
s32 mb5ev_ComCurseTargetCalc(void);
void mb5ev_SparkleMain(omObjData *omObj);
void mb5_CurseCreate(s32 playerNo);
void mb5_CurseObjCreate(s32 index);
void mb5_CurseObjKillAll(void);
void mb5ev_ItemUseShow(void);
void mb5_MiniKoopaCreate(void);
void mb5_BranchHelpStart(void);
void mb5_BranchHelpEnd(void);
void mb5_StarOrderShuffle(void);
void mb5_StarOrderInit(void);
void mb5_StarMasuNext(void);
void mb5ev_StarMasuInit(void);
void mb5_StarCreateAll(void);
void mb5_TeresaGuideCreateAll(void);
void mb5_BankCoinCreateAll(void);
void mb5_KeyGateCreateAll(void);
void mb5_BankMapIconCreate(void);
void mb5_ShopMapIconCreate(void);
void mb5_CurseCreateAll(void);
void mb5ev_TeresaEvent(void);
void mb5ev_ItemMajinLamp(void);
void mb5ev_ItemMajinLampStar(void);
void mb5ev_ItemWarpBlock(void);
void mb5ev_ItemEatShow(void);
void mb5ev_ItemBellShow(void);
void mb5ev_ItemPlunderChest(void);
void mb5ev_KSuitStart(void);
void mb5ev_KSuitEnd(void);
void mb5ev_ItemBombCreate(void);
void mb5ev_ItemBombMain(void);
void mb5ev_KoopaVanish(void);
void mb5ev_KSuitCoinSteal(void);
void mb5ev_ItemMasuEvent(void);
s32 mb5_ComItemUseCheck(void);
void mb5ev_MesWinCloseProc(void);
void mb5ev_KeyGateClose(s32);
void mb5ev_WarpEvent(s32);
void mb5ev_StarShow(void);
void mb5ev_StarGetMain(void);
void mb5_ComTeresaPlanSet(void);
s32 mb5_PercentRandom(void);
s32 mb5ev_ComCurseChoice(void);
s32 mb5ev_ComUfoChoice(s32 no);

// Space of the star now.
s16 mb5_StarMasuGet(void) {
    return mb5_starSpaces[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// GOTO-REVIEW: picks another star space when this one is blocked. About 7,300 combinations of loops, flags and orders were tried:
// an outer loop gives "system" another register in the whole function, and the closest one differs in 41 lines.
void mb5_StarOrderShuffle(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 a;
    s32 b;
    s32 i;
    s32 temp;

    for (i = 0; i < 60; i++) {
        a = rand8() % 7;
        b = rand8() % 7;
        if (a != b && a >= mb5_starOrderMax[b] && b >= mb5_starOrderMax[a]) {
            temp = mb5_starOrder[a];
            mb5_starOrder[a] = mb5_starOrder[b];
            mb5_starOrder[b] = temp;
            temp = mb5_starOrderMax[a];
            mb5_starOrderMax[a] = mb5_starOrderMax[b];
            mb5_starOrderMax[b] = temp;
        }
    }
    for (i = 0; i < 7; i++) {
        system->star_spawn_indices[i] = mb5_starOrder[i];
    }
    if (system->current_star_space == -1) {
        temp = 0;
retry:
        system->current_star_space = system->star_spawn_indices[6 - temp];
        for (i = 0; mb5_noFakeStars[i] != -1; i++) {
            if (system->current_star_space == mb5_noFakeStars[i]) {
                temp++;
                goto retry;
            }
        }
    }
}

// Sets a random order of the star spaces, for a star that can be false.
void mb5_StarOrderInit(void) {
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
void mb5_StarMasuNext(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 index;

    system->current_star_space = system->star_spawn_indices[system->current_star_spawn];
    if (++system->current_star_spawn >= 7) {
        index = system->star_spawn_indices[6];
        system->current_star_spawn = 0;
        _SetFlag(FLAG_STAR_ROUND_DONE);
        mb5_StarOrderShuffle();
        if (index == system->star_spawn_indices[0]) {
            index = system->star_spawn_indices[0];
            system->star_spawn_indices[0] = system->star_spawn_indices[6];
            system->star_spawn_indices[6] = index;
        }
    }
}

// Sets the types and pictures of the space of the star and of the space of Baby Bowser or the false star.
void mb5ev_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(mb5_starFlags[i]);
    }
    MBMasuTypeSet(mb5_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], SPACE_STAR);
    _ClearFlag(mb5_starFlags[system->star_spawn_indices[system->current_star_spawn]]);
    if (system->current_star_space != -1) {
        MBMasuTypeSet(mb5_starEventSpaces[system->current_star_space], SPACE_GAME_GUY);
        MBKSuitMasuSet(mb5_starEventSpaces[system->current_star_space]);
    }
}

// What a space is for the star: 1 the star is there, 2 Baby Bowser or the false star, 3 the star has been there, 0 none of it.
s16 mb5_StarMasuTypeGet(s16 space) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 7; i++) {
        if (space == mb5_starEventSpaces[i]) {
            if (i == system->star_spawn_indices[system->current_star_spawn]) {
                system->star_flag = mb5_starFlags[i];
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
void mb5ev_StarAppear(void) {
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
    mb5_starProcess = NULL;
    omDelPrcObj(NULL);
}

// The guide jumps. Waits until it has landed.
void mb5ev_StarGuideJumpWait(MBGuide *guide) {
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
void mb5ev_StarShow(void) {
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
    MBGuideFaceCreate(guide->obj, 2, 8, mb5_guideMotionFile);
    MBPlayerMapModelSet();
    InitFadeIn(2, 16);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    mb5ev_StarGuideJumpWait(guide);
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
        space = GetSpaceData(mb5_starSpaces[system->current_star_space]);
    } else {
        space = GetSpaceData(mb5_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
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
        mb5_starProcess = omAddPrcObj(mb5ev_StarAppear, 0x4800, 0, 0);
        mb5_starProcess->user_data = space;
        HuPrcSleep(30);
    } else {
        mb5_starProcess = NULL;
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
        while (mb5_starProcess != NULL) {
            HuPrcVSleep();
        }
        if (mbBoardData.starModeF != 0) {
            if (swapped == 0) {
                space = GetSpaceData(mb5_starSpaces[system->star_spawn_indices[system->current_star_spawn]]);
            } else {
                space = GetSpaceData(mb5_starSpaces[system->current_star_space]);
            }
        } else {
            space = GetSpaceData(mb5_starSpaces[system->current_star_space]);
        }
        MBCameraPos3DSet(&space->coords);
        MBCameraSpeedSet(3.5f);
        HuPrcSleep(5);
        while (MBCameraStopCheck()) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        MBMotionSet(guide->obj, 0, 2);
        Hu3DMotionSpeedSet(guide->obj->omObj1->model[0], mb5_guideRates[system->current_board_index]);
        sMBPauseGuideHeadSet(guide);
        MBGuideFaceSet(guide->obj, mb5_guideMotionFile2);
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
void mb5ev_StarGetMain(void) {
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
    if (mb5_isTeresaStar == 0) {
        HuAudFXPlay(853);
    } else {
        HuAudFXPlay(846);
    }
    if (mb5_isFakeStar == 0) {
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
    if (mb5_isFakeStar == 0) {
        MBPlayerVibrate(CUR_PLAYER, 5);
        if (mb5_isTeresaStar != 0) {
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
void mb5ev_StarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb5_isFakeStar = 0;
    process = omAddPrcObj(mb5ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// The same scene with the false star.
void mb5ev_FakeStarGetStart(Object *host) {
    Process *process;

    mbItemBtnF = 0;
    mb5_isFakeStar = 1;
    process = omAddPrcObj(mb5ev_StarGetMain, 0x4800, 0, 0);
    process->user_data = host;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    mbItemBtnF = 1;
}

// Shows the map and comes back.
void mb5_MapView(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// The same for Boo Bell, for which the board is paused: the caller pauses it again.
void mb5_MapViewNoReturn(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), OM_STAT_NO_ALL_PAUSE);
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Random number from 0 to 99.
s32 mb5_PercentRandom(void) {
    return rand8() / 256.0f * 100.0f;
}

// Shows the help of the buttons at a branch.
void mb5_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb5_branchHelp1 = MBHelpWinCreate(0, 0x92, 1);
    mb5_branchHelp2 = MBHelpWinCreate(1, 0xA0, 1);
    mb5_branchHelp3 = MBHelpWinCreate(0xD, 0xAE, 1);
    mb5_branchHelp4 = MBHelpWinCreate(3, 0xBC, 1);
    mb5_branchHelp5 = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    mbBranchHelpF = 1;
}

// Removes the help of the buttons at a branch.
void mb5_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    mbBranchHelpF = 0;
    MBHelpWinKill(mb5_branchHelp1);
    MBHelpWinKill(mb5_branchHelp2);
    MBHelpWinKill(mb5_branchHelp3);
    MBHelpWinKill(mb5_branchHelp4);
    MBHelpWinKill(mb5_branchHelp5);
}

// Lets the player choose an item in the shop. For a computer player the buttons are pressed by the game; the other choices below work the same way.
s32 mb5_ComShopItemChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb5_ComShopItemCalc();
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
s32 mb5_ComShopEnterChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb5_ComShopEnterCalc();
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
s32 mb5_ComYesChoice(void) {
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
void mb5_ComTeresaTypeSet(void) {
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
            mb5_comStealType = 1;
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
        if (mb5_PercentRandom() >= mb5_comTeresaRates[turnRange][coinRange]) {
            goto coins;
        }
        mb5_comStealType = 1;
    }
    if (mb5_comStealType != 1) {
coins:
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (j != GwSystem.current_player_index && gPlayers[j].coins != 0) {
                break;
            }
        }
        if (j != MAX_PLAYERS) {
            mb5_comStealType = 0;
        } else {
            mb5_comStealType = 2;
        }
    }
}

// Computer: the best place in the game among the richest of the other players (up to 5 coins behind the first one).
s32 mb5_ComRichestCheck(void) {
    IntTbl4 near = { { 0, 0, 0, 0 } };
    s32 coins;
    s32 i;
    s32 rank;

    if (GwSystem.current_player_index != mb5_comCoinRanking[0]) {
        coins = gPlayers[mb5_comCoinRanking[0]].coins;
        i = 1;
        near.v[0] = 1;
    } else {
        coins = gPlayers[mb5_comCoinRanking[1]].coins;
        i = 2;
        near.v[1] = 1;
    }
    for (; i < MAX_PLAYERS; i++) {
        if (GwSystem.current_player_index != mb5_comCoinRanking[i] && gPlayers[mb5_comCoinRanking[i]].coins + 5 >= coins) {
            near.v[i] = 1;
        }
    }
    rank = 4;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (near.v[i] != 0 && MBPlayerRankGet(mb5_comCoinRanking[i]) < rank) {
            rank = MBPlayerRankGet(mb5_comCoinRanking[i]);
        }
    }
    return rank;
}

// Computer: chooses the place in the ranking of the player who is robbed. counts and total are always 0, so the code that reads them does nothing.
void mb5_ComTeresaPlanSet(void) {
    s32 counts[MAX_PLAYERS];
    s32 chance;
    s32 total;
    s32 i;

    chance = mb5_PercentRandom();
    switch (mb5_comStealType) {
        case 1:
            if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 95 || gPlayers[mb5_comStarRanking[2]].stars >= 2) {
                            mb5_comStealRank = 1;
                        } else if (gPlayers[mb5_comStarRanking[2]].stars != 0) {
                            mb5_comStealRank = 2;
                        } else {
                            mb5_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 95 && gPlayers[mb5_comStarRanking[2]].stars != 0) {
                            mb5_comStealRank = 2;
                        } else {
                            mb5_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 95 && gPlayers[mb5_comStarRanking[1]].stars != 0) {
                            mb5_comStealRank = 1;
                        } else {
                            mb5_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb5_comStarRanking[1]].stars != 0) {
                            mb5_comStealRank = 1;
                        } else {
                            mb5_comStealRank = 0;
                        }
                        break;
                }
            } else {
                switch (MBPlayerRankGet(GwSystem.current_player_index)) {
                    case 0:
                        if (chance < 80 || gPlayers[mb5_comStarRanking[2]].stars >= 2) {
                            mb5_comStealRank = 1;
                        } else if (gPlayers[mb5_comStarRanking[2]].stars != 0) {
                            mb5_comStealRank = 2;
                        } else {
                            mb5_comStealRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 90 && gPlayers[mb5_comStarRanking[2]].stars != 0) {
                            mb5_comStealRank = 2;
                        } else {
                            mb5_comStealRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 90 && gPlayers[mb5_comStarRanking[1]].stars != 0) {
                            mb5_comStealRank = 1;
                        } else {
                            mb5_comStealRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && gPlayers[mb5_comStarRanking[1]].stars != 0) {
                            mb5_comStealRank = 1;
                        } else {
                            mb5_comStealRank = 0;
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
                (GwSystem.total_turns < GwSystem.current_turn + 5 && mb5_PercentRandom() < 80) ||
                mb5_PercentRandom() < 40) {
                if (GwSystem.total_turns < GwSystem.current_turn + 5) {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb5_comStarRanking[1]].coins == 0) {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        } else if (gPlayers[mb5_comStarRanking[0]].stars == gPlayers[mb5_comStarRanking[1]].stars) {
                            mb5_comStealRank = 1;
                        } else if (chance < 85) {
                            mb5_comStealRank = 1;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    } else if (gPlayers[mb5_comStarRanking[0]].coins == 0) {
                        mb5_comStealRank = mb5_ComRichestCheck();
                    } else if (gPlayers[mb5_comStarRanking[0]].stars - 1 <= gPlayers[mb5_comStarRanking[1]].stars) {
                        if (chance < 80) {
                            mb5_comStealRank = 0;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    } else if (gPlayers[mb5_comStarRanking[0]].stars - 2 == gPlayers[mb5_comStarRanking[1]].stars) {
                        if (chance < 85) {
                            mb5_comStealRank = 0;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    } else {
                        if (chance < 95) {
                            mb5_comStealRank = 0;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    }
                } else {
                    if (MBPlayerRankGet(GwSystem.current_player_index) == 0) {
                        if (gPlayers[mb5_comStarRanking[1]].coins == 0) {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        } else if (gPlayers[mb5_comStarRanking[0]].stars == gPlayers[mb5_comStarRanking[1]].stars) {
                            mb5_comStealRank = 1;
                        } else if (chance < 35) {
                            mb5_comStealRank = 1;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    } else if (gPlayers[mb5_comStarRanking[0]].coins == 0) {
                        mb5_comStealRank = mb5_ComRichestCheck();
                    } else if (gPlayers[mb5_comStarRanking[0]].stars - 1 <= gPlayers[mb5_comStarRanking[1]].stars) {
                        if (chance < 60) {
                            mb5_comStealRank = 0;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    } else if (gPlayers[mb5_comStarRanking[0]].stars - 2 == gPlayers[mb5_comStarRanking[1]].stars) {
                        if (chance < 75) {
                            mb5_comStealRank = 0;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    } else {
                        if (chance < 80) {
                            mb5_comStealRank = 0;
                        } else {
                            mb5_comStealRank = mb5_ComRichestCheck();
                        }
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (counts[mb5_comStarRanking[i]] != 0) {
                        if (--total == 0) {
                            mb5_comStealRank = i;
                            break;
                        }
                    }
                }
            }
            break;
    }
}

// Computer: sorts the players by stars and by coins and picks the one who is robbed.
void mb5_ComTeresaRankSet(void) {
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
        mb5_comStarRanking[i] = -1;
        mb5_comCoinRanking[i] = -1;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        j = MBPlayerRankGet(i);
        while (1) {
            if (mb5_comStarRanking[j] == -1) {
                break;
            }
            j++;
        }
        mb5_comStarRanking[j] = i;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        while (1) {
            if (mb5_comCoinRanking[rank] == -1) {
                break;
            }
            rank++;
        }
        mb5_comCoinRanking[rank] = i;
    }
    mb5_comStealRank = -1;
    mb5_comStealChoice = -1;
    mb5_comStealType = -1;
    mb5_ComTeresaTypeSet();
    if (mb5_comStealRank == -1) {
        mb5_ComTeresaPlanSet();
    }
    while (starRanks[mb5_comStealRank] == 0) {
        mb5_comStealRank--;
    }
    ownRank = MBPlayerRankGet(GwSystem.current_player_index);
    if (ownRank == mb5_comStealRank) {
        starRanks[ownRank]--;
    }
    rank = rand8() % starRanks[mb5_comStealRank];
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && mb5_comStealRank == MBPlayerRankGet(i)) {
            if (rank == 0) {
                mb5_comStealChoice = i;
                break;
            }
            rank--;
        }
    }
    if (mb5_comStealType == 0 && gPlayers[mb5_comStealChoice].coins == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != GwSystem.current_player_index && gPlayers[i].coins != 0) {
                mb5_comStealChoice = i;
                break;
            }
        }
    }
}

// Asks if Boo steals coins or a star.
s32 mb5_ComTeresaChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                mb5_ComTeresaRankSet();
                steps = mb5_comStealType + 1;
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
s32 mb5_ComPlayerChoice(s32 choice, u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb5_comStealChoice;
                steps += (mb5_comStealChoice < i);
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
void mb5_BoardInit(void) {
    GwSystem.current_board_index = 4;
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_BOARD_START, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Clears the work of the board for a new game.
void mb5_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    _SetFlag(FLAG_STAR_MOVES);
    mb5_StarOrderShuffle();
    mbBoardData.unk_3C = 0;
    mbBoardData.bank_coins = 0;
    mbBoardData.miniKoopaCoins = 0;
    mbBoardData.koopaTalkF = 0;
    mbBoardData.starModeF = 0;
    mbBoardData.data[0] = 0;
    mbBoardData.data[1] = 0;
    mbBoardData.data[2] = 0;
    mbBoardData.data[3] = 0;
    omOvlReturnEx(1);
}

// Loads the board and its events.
void mb5_ObjectSetup(void) {
    SpaceData *space;
    Vec dir;
    s32 i;

    omInitObjMan(160, 40);
    HmfLightColorSet(1, 100, 100, 100);
    HmfLightColorSet(2, 200, 200, 200);
    MBObjectSetup(30, 0x44, 35, 0);
    MBMasuBlockTblSet(mb5_earlyNoBlockSpaces);
    MBMasuBlockTblExtSet(mb5_noBlockSpaces);

    space = GetSpaceData(105);
    MBVecDirGet(&space->coords, &GetSpaceData(83)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    space = GetSpaceData(106);
    MBVecDirGet(&space->coords, &GetSpaceData(85)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    space = GetSpaceData(111);
    MBVecDirGet(&space->coords, &GetSpaceData(87)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);

    MBItemHookSet(MB_ITEM_HOOK_TERESA, mb5ev_TeresaEvent);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP, mb5ev_ItemMajinLamp);
    MBItemHookSet(MB_ITEM_HOOK_MAJIN_LAMP_STAR, mb5ev_ItemMajinLampStar);
    MBItemHookSet(MB_ITEM_HOOK_WARP_BLOCK, mb5ev_ItemWarpBlock);
    MBItemHookSet(MB_ITEM_HOOK_ROB_BOX, mb5ev_ItemPlunderChest);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_START, mb5ev_KSuitStart);
    MBItemHookSet(MB_ITEM_HOOK_KSUIT_END, mb5ev_KSuitEnd);
    MBItemHookSet(MB_ITEM_HOOK_EAT, mb5ev_ItemEatShow);
    MBItemHookSet(MB_ITEM_HOOK_BELL, mb5ev_ItemBellShow);
    MBItemHookSet(MB_ITEM_HOOK_BOMB_GET, mb5ev_ItemBombCreate);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_START, mb5ev_ItemBombMain);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_END, mb5ev_KoopaVanish);
    MBItemHookSet(MB_ITEM_HOOK_KOOPA_WALK, mb5ev_KSuitCoinSteal);
    MBItemHookSet(MB_ITEM_HOOK_RANDOM_ITEM, mb5ev_ItemMasuEvent);
    MBItemSelNoSet(mb5_ComItemUseCheck);

    for (i = 0; i < 7; i++) {
        MBMasuStarSet(i, mb5_starSpaces[i]);
    }

    if (_CheckFlag(FLAG_STAR_TAKEN)) {
        _ClearFlag(FLAG_STAR_TAKEN);
        if (mbBoardData.starModeF != 0) {
            mb5_StarOrderInit();
        } else {
            mb5_StarMasuNext();
        }
    }
    mb5ev_StarMasuInit();
    mb5_MiniKoopaCreate();
    mb5_StarCreateAll();
    mb5_TeresaGuideCreateAll();
    mb5_BankCoinCreateAll();
    mb5_KeyGateCreateAll();
    mb5_BankMapIconCreate();
    mb5_ShopMapIconCreate();
    mb5_CurseCreateAll();
}

// Starts the board.
void mb5_BoardCreate(void) {
    PlayMusic(12);
    MBBoardMusicNoSet(12);
    Hu3DCamInit(2);
    mb5_ObjectSetup();
    MBMasuEventTblAdd(mb5_spaceEvents1);
    MBMasuEventTblAdd(mb5_spaceEvents3);
    MBMasuEventTblAdd(mb5_spaceEvents2);
    MBStart(0);
}

// Loads the board only to look at the map.
void mb5_BoardReload(void) {
    Hu3DCamInit(1);
    mb5_ObjectSetup();
    MBStart(1);
}

// Puts a star on the board and its picture on the map.
void mb5_StarCreate(s16 no) {
    Object *obj;

    if (mb5_stars[no] == NULL) {
        if (mb5_star == NULL) {
            obj = MBModelCreate(0x17, NULL);
            MBModelTempAllocFree(obj);
            mb5_star = obj;
        } else {
            obj = MBModelLinkCreate(mb5_star);
        }
        mb5_stars[no] = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb5_starPosSpaces[no])->coords);
        MBMapFullIconObjAdd(6, obj, mb5_starMapPos[no][0], mb5_starMapPos[no][1]);
    }
}

// Puts the star on the board: every place whose flag is not set gets one.
void mb5_StarCreateAll(void) {
    s32 i;

    mb5_star = NULL;
    for (i = 0; i < 7; i++) {
        mb5_stars[i] = NULL;
        if (_CheckFlag(mb5_starShownFlags[i]) == 0) {
            mb5_StarCreate(i);
        }
    }
}

// Puts Baby Bowser on the board, or the false star if there is one.
void mb5_MiniKoopaCreate(void) {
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
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb5_starPosSpaces[system->current_star_space])->coords);
        mb5_miniKoopaMapIcon = MBMapFullIconObjAdd(11, obj, mb5_starMapPos[system->current_star_space][0], mb5_starMapPos[system->current_star_space][1]);
    } else {
        mbStarGuideObj = NULL;
    }
}

// Removes Baby Bowser or the false star.
void mb5_MiniKoopaKill(void) {
    if (mbStarGuideObj != NULL) {
        MBModelKill(mbStarGuideObj);
    }
    if (mb5_miniKoopaMapIcon != -1) {
        MBMapFullIconKill(mb5_miniKoopaMapIcon);
    }
}

// Puts a Boo on the board.
void mb5_TeresaGuideCreate(s16 no) {
    Object *obj;

    if (mb5_teresas[no] != NULL) {
        return;
    }
    if (mb5_teresa == NULL) {
        obj = MBModelCreate(8, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        mb5_teresa = obj;
    } else {
        obj = MBModelLinkCreate(mb5_teresa);
    }
    MBModelDispOff(obj);
    mb5_teresas[no] = obj;
    obj->flags |= 2;
    obj->velocity.x = 10.0f;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb5_teresaSpaces[no])->coords);
    MBMapFullIconObjAdd(8, obj, mb5_teresaMapPos[no][0], mb5_teresaMapPos[no][1]);
}

// Puts all Boos on the board.
void mb5_TeresaGuideCreateAll(void) {
    s32 i;

    mb5_teresa = NULL;
    for (i = 0; i < 1; i++) {
        mb5_teresas[i] = NULL;
        mb5_TeresaGuideCreate(i);
    }
}

// Shows as many coins at the bank as it holds.
void mb5_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (mbBoardData.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb5_bankCoins[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb5_bankCoins[(bank * 5) + i]);
        }
    }
}

// Puts a coin at the bank.
void mb5_BankCoinCreate(s16 no) {
    Object *obj;

    if (mb5_bankCoins[no] != NULL) {
        return;
    }
    if (mb5_bankCoin == NULL) {
        obj = MBModelCreate(0x6C, NULL);
        MBModelTempAllocFree(obj);
        mb5_bankCoin = obj;
    } else {
        obj = MBModelLinkCreate(mb5_bankCoin);
    }
    mb5_bankCoins[no] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &GetSpaceData(mb5_bankSpaces[no / 5])->coords);
    HuVecAdd(&obj->coords, &mb5_bankCoinOfs[no % 5], &obj->coords);
    obj->omObj1->rot.x = mb5_bankCoinRots[no % 5].x;
    obj->omObj1->rot.z = mb5_bankCoinRots[no % 5].z;
    MBModelDispOff(obj);
}

// Puts all coins at the banks.
void mb5_BankCoinCreateAll(void) {
    s32 i;

    mb5_bankCoin = NULL;
    for (i = 0; i < 10; i++) {
        mb5_bankCoins[i] = NULL;
        mb5_BankCoinCreate(i);
    }
    mb5_BankCoinUpdate();
}

// NO-EFFECT-REVIEW: pad is never used. The stack frame of the original has 8 more bytes than the other variables need, and
// no variable was found that would need them.
void mb5_KeyGateCreate(s16 no) {
    Object *obj;
    SpaceData *space;
    s32 pad[2];

    if (mb5_keyGates[no] == NULL) {
        if (mb5_keyGate == NULL) {
            obj = MBModelCreate(mb5_keyGateModels[GwSystem.current_board_index][0], NULL);
            MBModelTempAllocFree(obj);
            mb5_keyGate = obj;
        } else {
            obj = MBModelLinkCreate(mb5_keyGate);
        }
        mb5_keyGates[no] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
        HuVecCopy3F(&obj->coords, &GetSpaceData(mb5_keyGatePosSpaces[no])->coords);

        space = GetSpaceData(mb5_keyGateSpaces[no][0]);
        MBVecDirGet(&GetSpaceData(mb5_keyGateSpaces[no][1])->coords, &space->coords, &obj->rot);
        MBMapFullIconObjAdd(12, obj, mb5_keyGateMapPos[no][0], mb5_keyGateMapPos[no][1]);
    }
}

// Puts all gates on the board.
void mb5_KeyGateCreateAll(void) {
    s32 i;

    mb5_keyGate = NULL;
    for (i = 0; i < 2; i++) {
        mb5_keyGates[i] = NULL;
        mb5_KeyGateCreate(i);
    }
}

// Plays the sound of a gate after a pause.
void mb5ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb5_keyGateSoundWaits[GwSystem.current_board_index]);
    HuAudFXPlay(mb5_keyGateStepSounds[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate.
void mb5ev_KeyGateOpen(s32 no) {
    Hu3DMotionAttrChange(mb5_keyGates[no]->omObj1->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_REV, 0);
    if (mb5_keyGateOpenSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb5_keyGateOpenSounds[GwSystem.current_board_index]);
    }
    if (mb5_keyGateStepSounds[GwSystem.current_board_index] != -1) {
        omAddPrcObj(mb5ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Closes a gate.
void mb5ev_KeyGateClose(s32 index) {
    Hu3DMotionAttrChange(mb5_keyGates[index]->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_REV);
    if (mb5_keyGateCloseSounds[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb5_keyGateCloseSounds[GwSystem.current_board_index]);
    }
}

// Puts the pictures of the banks on the map.
void mb5_BankMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(10, &GetSpaceData(mb5_bankMapSpaces[i])->coords, mb5_bankMapPos[i][0], mb5_bankMapPos[i][1]);
    }
}

// Puts the picture of the item shop on the map.
void mb5_ShopMapIconCreate(void) {
    MBMapFullIconPosAdd(9, &GetSpaceData(mb5_shopMapSpace)->coords, mb5_shopMapPos[0][0], mb5_shopMapPos[0][1]);
}

// Removes the spirit of a curse.
void mb5_CurseKill(s32 no) {
    if (mb5_curseObjs[no] != NULL) {
        omDelObj(mb5_curseObjs[no]);
        mb5_curseObjs[no] = NULL;
    }
    if (mb5_curses[no] != NULL) {
        MBModelKill(mb5_curses[no]);
        mb5_curses[no] = NULL;
    }
}

// Removes the objects that move the spirits.
void mb5_CurseObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mb5_curseObjs[i] != NULL) {
            omDelObj(mb5_curseObjs[i]);
            mb5_curseObjs[i] = NULL;
        }
    }
}

// Moves the spirit around the player.
void mb5_CurseMain(omObjData *obj) {
    GW_PLAYER *player;
    Object *model;
    s32 playerNo;

    playerNo = obj->work[0];

    if ((GwSystem.current_player_index == 4) && (obj->work[2] == 0)) {
        if (obj->work[1] == 0) {
            obj->work[1] = 40;
            return;
        }
        obj->work[1]--;
        if (obj->work[1] != 0) {
            return;
        }
        obj->work[2] = 1;
    }

    player = BoardPlayerGet(playerNo);
    model = mb5_curses[playerNo];
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    model->velocity.x = player->player_obj->velocity.x + 20.0f;
    HuVecCopy3F(&model->scale, &player->player_obj->scale);
    HuVecCopy3F(&model->rot, &player->player_obj->rot);
    model->coords.x += sindf(obj->rot.x) * obj->trans.x;
    model->coords.z += cosdf(obj->rot.x) * obj->trans.x;

    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->trans.x <= 5.0f) {
        obj->trans.x += 0.25f;
    }

    if (player->player_obj->flags & 8) {
        MBModelDispOn(model);
    } else {
        MBModelDispOff(model);
    }
}

// Puts the spirit of a curse at a player.
void mb5_CurseCreate(s32 playerNo) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);
    Object *obj;

    if (mb5_curses[playerNo] == NULL) {
        obj = MBModelCreate(0x8A, NULL);
        Hu3DModelColorChangeInit(*obj->omObj1->model);
        Hu3DModelTPLvlSet(*obj->omObj1->model, 0xA0);
        mb5_curses[playerNo] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        MBModelDispOn(mb5_curses[playerNo]);
    }
}

// Adds the object that moves a spirit.
void mb5_CurseObjCreate(s32 index) {
    mb5_curseObjs[index] = omAddObj(0x3FFF, 0, 0, -1, mb5_CurseMain);
    mb5_curseObjs[index]->work[0] = index;
    mb5_curseObjs[index]->work[1] = 0;
    mb5_curseObjs[index]->work[2] = 0;
    mb5_curseObjs[index]->rot.x = 0.0f;
    mb5_curseObjs[index]->trans.x = 0.0f;
}

// Puts the spirits at all players with a curse.
void mb5_CurseCreateAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mb5_curseObjs[i] = NULL;
        mb5_curses[i] = NULL;
        if (mbBoardData.data[i] != 0) {
            mb5_CurseCreate(i);
            mb5_CurseObjCreate(i);
        }
    }
    MBExitHookSet(mb5_CurseObjKillAll);
}

// Computer: chooses if it uses the key.
s32 mb5_ComKeyGateChoice(s32 no) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                if (no == 0) {
                    steps = MBComTreeExec(mb5_comKeyTree1) + 1;
                } else {
                    steps = MBComTreeExec(mb5_comKeyTree2) + 1;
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
void mb5ev_KeyGate1Event(void) {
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
        MBPlayerTurnMasu(CUR_PLAYER, 8, 101);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb5_ComKeyGateChoice(0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb5ev_KeyGateOpen(0);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb5_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb5_keyGate1Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb5_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb5_keyGate1ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb5_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 4, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 10, 0);
                    mb5ev_KeyGateClose(0);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 10, 0);
                break;
            case 2:
                mb5_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 10, 0);
    }
    omDelPrcObj(NULL);
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb5ev_KeyGate2Event(void) {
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
        MBPlayerTurnMasu(CUR_PLAYER, 8, 82);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        MBPlayerVibrate(CUR_PLAYER, 1);
retry:
        MBDlgWinCreate(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 19);
        choice = mb5_ComKeyGateChoice(1);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                gPlayers[system->current_player_index].item = ITEM_NONE;
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 20);
                mb5ev_KeyGateOpen(1);
                vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 2, 5);
                HuPrcSleep(20);
                MBPlayerVibrateObjKill(vib);
                mb5_BranchHelpStart();
                junction = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb5_keyGate2Spaces);
                MBArrowSelStart(junction, GwSystem.current_player_index, 0);
                if (MBPlayerComCheck(CUR_PLAYER)) {
                    if (GwSystem.current_player_index == 4) {
                        steps = MBComTreeExec(mb5_keyGateKoopaTree);
                    } else {
                        steps = MBComTreeExec(mb5_keyGate2ComTree);
                    }
                    for (i = 0; i < steps; i++) {
                        MBArrowSelMesgSend(junction, MB_ARROW_NEXT);
                    }
                    MBArrowSelMesgSend(junction, MB_ARROW_CONFIRM);
                }
                link = MBArrowSelWait(junction);
                MBArrowSelKill(junction);
                mb5_BranchHelpEnd();
                if (link == 0) {
                    MBMoveNextMasuSet(CUR_PLAYER, 6, 0);
                } else {
                    MBMoveNextMasuSet(CUR_PLAYER, 12, 0);
                    mb5ev_KeyGateClose(1);
                }
                break;
            case 1:
                MBDlgWinExec(CHAR_SKELETON_KEY_TRANS_BACKGROUND, 21);
                MBMoveNextMasuSet(CUR_PLAYER, 12, 0);
                break;
            case 2:
                mb5_MapView();
                goto retry;
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 12, 0);
    }
    omDelPrcObj(NULL);
}

// Branch 1: the player chooses the way.
void mb5ev_Branch1(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    mb5_BranchHelpStart();
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb5_branch1Spaces);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);
    if (MBPlayerComCheck(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = MBComTreeExec(mb5_keyGateKoopaTree);
        } else {
            count = MBComTreeExec(mb5_branch1ComTree);
        }
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    result = MBArrowSelWait(win);
    MBArrowSelKill(win);
    mb5_BranchHelpEnd();
    if (result == 0) {
        MBMoveNextMasuSet(CUR_PLAYER, 3, 0);
    } else {
        MBMoveNextMasuSet(CUR_PLAYER, 5, 0);
    }
    omDelPrcObj(NULL);
}

// Sends the player on to another path.
void mb5ev_Redirect1(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect2(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect3(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 2, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect4(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 1, 10);
}

// Sends the player on to another path.
void mb5ev_Redirect5(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 7, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect6(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 2, 16);
}

// Sends the player on to another path.
void mb5ev_Redirect7(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 7, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect8(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 8, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect9(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 9, 0);
}

// Sends the player on to another path.
void mb5ev_Redirect10(void) {
    MBMoveNextMasuSet(CUR_PLAYER, 11, 0);
}

// The false star turns into Baby Bowser in a cloud of smoke.
void mb5ev_FakeStarVanish(void) {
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

    mb5_MiniKoopaKill();
    mbBoardData.starModeF = 0;
    MBMasuBmpChange(0);
    mb5_MiniKoopaCreate();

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
void mb5ev_StarMasuEvent(void) {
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
    if (mb5_StarMasuTypeGet(space) == 1) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb5_StarMasuGet());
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
            choice = mb5_ComYesChoice();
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
                        mb5ev_StarGetStart(mb5_star);
                        MBStarGetExitCheck();
                        MBExitReqSet(2);
                        return;
                    }
                    MBDlgWinExec(CHAR_TOAD, 0x22D);
                    mb5ev_FakeStarVanish();
                    HuPrcSleep(30);
                    mb5ev_FakeStarGetStart(mbStarGuideObj);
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
                    mb5_MapView();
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
    } else if (mb5_StarMasuTypeGet(space) == 2) {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        MBPlayerTurnMasu(CUR_PLAYER, 8, mb5_starSpaces[system->current_star_space]);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (mbBoardData.starModeF == 0) {
            HuAudFXPlay(867);
        }
        if (gPlayers[system->current_player_index].turn_status != 0) {
            if (mbBoardData.starModeF != 0) {
                MBDlgWinExec(CHAR_TOAD, 0x22F);
                mb5ev_FakeStarVanish();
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
                chance = mb5_PercentRandom();
                if (chance >= mb5_miniKoopaGiveRates[MBPlayerRankGet(system->current_player_index)]) {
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
void mb5ev_BankEvent(void) {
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
        case 53:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 84);
            break;
        case 44:
            MBPlayerTurnMasu(CUR_PLAYER, 8, 86);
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
            mb5_BankCoinUpdate();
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
            mb5_BankCoinUpdate();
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
        mb5_BankCoinUpdate();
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
s32 mb5ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb5_shopEnabled[i] != 0) {
            if (mb5_shopItems[mb5_shopNo][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Number of items in the shop.
s32 mb5ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (mb5_shopItems[mb5_shopNo][i] == -1) {
            break;
        }
    }
    return i;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb5ev_ShopEvent(void) {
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
    MBPlayerTurnMasu(CUR_PLAYER, 8, 85);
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
        answer = mb5_ComShopEnterChoice();
        MBDlgWinClose();
        MBDlgWinKill();
        switch (answer) {
            case 0:
shop:
                for (i = 0; i < 2; i++) {
                    if (system->current_turn >= mb5_shopTurns[system->current_game_length][i] && system->current_turn < mb5_shopTurns[system->current_game_length][i + 1]) {
                        break;
                    }
                }
                shop = mb5_shopKinds[i][MBPlayerRankGet(system->current_player_index)];
                count = 0;
                for (i = 0; i < 5; i++) {
                    enabled[i] = 1;
                    texts[i][0] = 0;
                    if (mb5_shopItems[shop][i] != -1) {
                        if (mbItemPriceTbl[mb5_shopItems[shop][i]] > gPlayers[system->current_player_index].coins) {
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
                MBDlgWinInsertCreate(CHAR_KOOPA_RED, mb5_shopMessages[shop], (s32)texts[0], (s32)texts[1], (s32)texts[2], (s32)texts[3], (s32)texts[4]);
                MBDlgWinTabWidthSet(0);
                mb5_shopNo = shop;
                mb5_shopEnabled = enabled;
                choice = mb5_ComShopItemChoice(enabled);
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

                MBCoinChangeCreate(system->current_player_index, -mbItemPriceTbl[mb5_shopItems[shop][choice]]);
                MBCoinTakeCreate(system->current_player_index, -mbItemPriceTbl[mb5_shopItems[shop][choice]]);
                HuPrcSleep(30);
                gPlayers[system->current_player_index].item = mb5_shopItems[shop][choice];
                group = SprCreate(1, 5);
                data = DataRead(mbItemIconFileTbl[mb5_shopItems[shop][choice]]);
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
                mb5_MapView();
                goto retry;
        }
    }
    MBDiceNumberDisp(system->current_player_index);
}

// A Boo appears.
void mb5ev_TeresaFadeIn(Object *obj) {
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
void mb5ev_TeresaFadeOut(Object *obj) {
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
s32 mb5ev_TeresaStarSteal(s32 playerNo) {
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
                SprPosSet(groups[i], 0, mb5_booPos[i].x, mb5_booPos[i].y);
                HuSprAlphaSet(groups[i], 0, 0);
            }
        }
        HuAudFXPlay(887);
        for (j = 0; j < 17; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb5_booSteps[i].x + mb5_booPos[i].x,
                              j * mb5_booSteps[i].y + mb5_booPos[i].y);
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
                    SprPosSet(groups[i], 0, mb5_booSteps[i].x * 16.0f + mb5_booPos[i].x,
                              mb5_booSteps[i].y * 16.0f + mb5_booPos[i].y +
                                  2.0f * sinf((j * 90) * 0.017453292519943295));
                }
            }
            HuPrcVSleep();
        }
        for (j = 16; j >= 0; j--) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * mb5_booSteps[i].x + mb5_booPos[i].x,
                              j * mb5_booSteps[i].y + mb5_booPos[i].y);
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
        SprPosSet(group, 0, mb5_booPos[playerNo].x, mb5_booPos[playerNo].y);
        HuSprAlphaSet(group, 0, 0);
        HuAudFXPlay(887);
        for (k = 0; k < 17; k++) {
            SprPosSet(group, 0, k * mb5_booSteps[playerNo].x + mb5_booPos[playerNo].x,
                      k * mb5_booSteps[playerNo].y + mb5_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 255);
        gPlayers[playerNo].stars--;
        MBPlayerVibrate(playerNo, 5);
        HuAudFXPlay(228);
        for (k = 0; k < 30; k++) {
            SprPosSet(group, 0, mb5_booSteps[playerNo].x * 16.0f + mb5_booPos[playerNo].x,
                      mb5_booSteps[playerNo].y * 16.0f + mb5_booPos[playerNo].y +
                          2.0f * sinf((k * 90) * 0.017453292519943295));
            HuPrcVSleep();
        }
        for (k = 16; k >= 0; k--) {
            SprPosSet(group, 0, k * mb5_booSteps[playerNo].x + mb5_booPos[playerNo].x,
                      k * mb5_booSteps[playerNo].y + mb5_booPos[playerNo].y);
            HuSprAlphaSet(group, 0, k * 16);
            HuPrcVSleep();
        }
        SprKill(group);
        SprAnimKill(playerAnim);
        return 1;
    }
}

// Closes the message window.
void mb5ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// Boo steals coins from a player, who can save some by pressing A quickly. Returns the coins, -1 for all.
s32 mb5ev_TeresaCoinSteal(s32 playerIndex) {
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
    SprPosSet(booGrp, 0, mb5_booPos[playerIndex].x, mb5_booPos[playerIndex].y);
    HuSprAlphaSet(booGrp, 0, 0);

    playerGrp = SprCreate(1, 5);
    playerShown = 0;
    data = DataRead(mb5_characterFiles[gPlayers[playerIndex].character]);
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
              mb5_booPos[playerIndex].x - (mb5_booSteps[playerIndex].x * 16.0f) - 8.0f,
              mb5_booPos[playerIndex].y + (mb5_booSteps[playerIndex].y * 16.0f));
    HuSprAlphaSet(playerGrp, 0, 0);

    for (i = 0; i < 17; i++) {
        SprPosSet(booGrp, 0, (i * mb5_booSteps[playerIndex].x) + mb5_booPos[playerIndex].x,
                  (i * mb5_booSteps[playerIndex].y) + mb5_booPos[playerIndex].y);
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
                      (mb5_booSteps[playerIndex].x * 16.0f) + mb5_booPos[playerIndex].x,
                      (mb5_booSteps[playerIndex].y * 16.0f) + mb5_booPos[playerIndex].y +
                          (sinf((i * 90) * 0.017453292519943295) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (mb5_booSteps[playerIndex].x * 16.0f) + mb5_booPos[playerIndex].x +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb5_booSteps[playerIndex].y * 16.0f) + mb5_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      mb5_booPos[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (mb5_booSteps[playerIndex].y * 16.0f) + mb5_booPos[playerIndex].y);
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
                SprPosSet(playerGrp, 0, mb5_booPos[playerIndex].x - 8.0f,
                          (mb5_booSteps[playerIndex].y * 16.0f) + mb5_booPos[playerIndex].y);
            }
        }
        if ((state == 0) && (playerShown == 1)) {
            HuSprAnmSet(playerGrp, 0, 0, 0);
            HuSprAnmModeSet(playerGrp, 0, HUSPR_ANM_FRAMES);
            playerShown = 0;
            SprPosSet(playerGrp, 0,
                      mb5_booPos[playerIndex].x - (mb5_booSteps[playerIndex].x * 16.0f) - 8.0f,
                      (mb5_booSteps[playerIndex].y * 16.0f) + mb5_booPos[playerIndex].y);
        }
        HuPrcVSleep();
    }

    MBPlayerVibrateObjKill(vib);
    omAddPrcObj(mb5ev_MesWinCloseProc, 0x1000, 0, 0);

    if (presses == 0) {
        for (i = 16; i >= 0; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb5_booSteps[playerIndex].x) + mb5_booPos[playerIndex].x,
                      (i * mb5_booSteps[playerIndex].y) + mb5_booPos[playerIndex].y);
            HuSprAlphaSet(booGrp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 16; i >= -16; i -= 2) {
            SprPosSet(booGrp, 0, (i * mb5_booSteps[playerIndex].x) + mb5_booPos[playerIndex].x,
                      (i * mb5_booSteps[playerIndex].y) + mb5_booPos[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      ((i - 16) * mb5_booSteps[playerIndex].x) + mb5_booPos[playerIndex].x - 8.0f,
                      (i * mb5_booSteps[playerIndex].y) + mb5_booPos[playerIndex].y);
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
    for (i = 0; i < sizeof(mb5_stealTurnCoins) / sizeof(mb5_stealTurnCoins[0]); i++) {
        if ((GwSystem.current_turn >= mb5_stealTurnCoins[i][0]) && (GwSystem.current_turn <= mb5_stealTurnCoins[i][1])) {
            break;
        }
    }
    playerShown = mb5_stealTurnCoins[i][2];
    for (i = 0; i < sizeof(mb5_stealPressCoins) / sizeof(mb5_stealPressCoins[0]); i++) {
        if ((presses >= mb5_stealPressCoins[i][0]) && (presses <= mb5_stealPressCoins[i][1])) {
            break;
        }
    }
    playerShown -= mb5_stealPressCoins[i][2];
    if (playerShown >= gPlayers[playerIndex].coins) {
        playerShown = -1;
    }
    return playerShown;
}

// A coin flies with the Boo.
void mb5ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb5_stolenCoin);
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
void mb5ev_TeresaCoinCreate(Object *boo) {
    Process *process = omAddPrcObj(mb5ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = boo;
}

// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb5ev_TeresaEvent(void) {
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
    if (space != 0x6C) {
        lookSpace = -1;
        boo = MBModelLinkCreate(mb5_teresa);
        MBModelDispOff(boo);
        boo->velocity.x = 10.0f;
        spaceData = GetSpaceData(space);
        HuVecCopyXYZ(&boo->coords, spaceData->coords.x, spaceData->coords.y + 10.0f, spaceData->coords.z);
    } else {
        kind = 0;
        lookSpace = 0x64;
        boo = mb5_teresas[0];
    }
    HuAudFXPlay(0xEB);
    mb5ev_TeresaFadeIn(boo);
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
        choice = mb5_ComTeresaChoice(enabled);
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
                victim = mb5_ComPlayerChoice(choice, enabled);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (victim) {
                    case -1:
                        goto retry;
                    case 3:
                        if (kind == -1) {
                            mb5_MapViewNoReturn();
                            HuWinPauseF = 1;
                            omAllPause();
                        } else {
                            mb5_MapView();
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
                mb5ev_TeresaFadeOut(boo);
                if (choice == 0) {
                    coins = mb5ev_TeresaCoinSteal(mb5_otherPlayers[system->current_player_index][victim]);
                    mb5ev_TeresaFadeIn(boo);
                    if (coins == -1) {
                        coins = gPlayers[mb5_otherPlayers[system->current_player_index][victim]].coins;
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, 0x6BF, (s32)text[0], 0, 0, 0, 0);
                    } else {
                        for (i = 0; i < sizeof(mb5_stealMessages) / sizeof(mb5_stealMessages[0]); i++) {
                            if (system->current_turn >= mb5_stealMessages[i].firstTurn && system->current_turn <= mb5_stealMessages[i].lastTurn &&
                                coins >= mb5_stealMessages[i].minCoins && coins <= mb5_stealMessages[i].maxCoins) {
                                break;
                            }
                        }
                        sprintf(text[0], "%d", coins);
                        MBDlgWinInsertCreate(CHAR_BOO, mb5_stealMessageNos[mb5_stealMessages[i].message - 7], (s32)text[0], 0, 0, 0, 0);
                    }
                    MBDlgWinClose();
                    MBDlgWinKill();
                    step = coins / 90.0f;
                    progress = 0.0f;
                    mb5_stolenCoin = MBModelCreate(24, NULL);
                    MBModelTempAllocFree(mb5_stolenCoin);
                    MBModelDispOff(mb5_stolenCoin);
                    vibrate = MBPlayerVibrateObjCreate(mb5_otherPlayers[system->current_player_index][victim], 3, 5);
                    while (coins != 0) {
                        progress += step;
                        if (progress >= 1.0f) {
                            progress -= 1.0f;
                            mb5ev_TeresaCoinCreate(boo);
                            MBCoinTakeCreate(system->current_player_index, 1);
                            MBCoinTakeCreateSound(mb5_otherPlayers[system->current_player_index][victim], -1, 0);
                            coins--;
                        }
                        HuPrcVSleep();
                    }
                    MBPlayerVibrateObjKill(vibrate);
                    HuPrcSleep(20);
                    MBModelKill(mb5_stolenCoin);
                    MBVecForwardSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
                    MBPlayerMotionSet(CUR_PLAYER, 5, 0);
                    HuPrcSleep(5);
                    CharFXPlay(0x103, gPlayers[system->current_player_index].character);
                    HuPrcSleep(45);
                } else {
                    mb5ev_TeresaStarSteal(mb5_otherPlayers[system->current_player_index][victim]);
                    mb5ev_TeresaFadeIn(boo);
                    mb5_isTeresaStar = 1;
                    mb5ev_StarGetStart(boo);
                    mb5_isTeresaStar = 0;
                }
                if (kind == -1) {
                    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                }
                break;
            case 2:
                mb5ev_TeresaFadeOut(boo);
                MBDlgWinExec(CHAR_BOO, 0x6B7);
                break;
            case 3:
                if (kind == -1) {
                    mb5_MapViewNoReturn();
                    HuWinPauseF = 1;
                    omAllPause();
                } else {
                    mb5_MapView();
                }
                goto retry;
        }
    }
    if (choice != 2) {
        mb5ev_TeresaFadeOut(boo);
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
void mb5ev_KeyGate1Close(void) {
    mb5ev_KeyGateClose(0);
}

// Closes gate 2.
void mb5ev_KeyGate2Close(void) {
    mb5ev_KeyGateClose(1);
}

// Starts a sparkle.
omObjData *mb5ev_SparkleCreate(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, mb5ev_SparkleMain);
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
void mb5ev_SparkleMain(omObjData *omObj) {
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
void mb5ev_ItemMajinLamp(void) {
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
    mb5ev_ItemUseShow();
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
            mb5ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        angle += 20;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(255, 255, 255);
    MBMasuLinkFind(mb5_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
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
            mb5ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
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
void mb5ev_ItemMajinLampStar(void) {
    GW_SYSTEM *system = &GwSystem;

    mbStarLampF = 1;
    MBMasuEventCall(mb5_starEventSpaces[system->star_spawn_indices[system->current_star_spawn]], 1);
    mbStarLampF = 0;
    if (MBExitTypeGet() >= 0) {
        HuPrcSleep(-1);
    }
}

// Item: the Warp Block. The player hits a block that picks another player and both change places. The space where the player lands works as if the player had walked there.
void mb5ev_ItemWarpBlock(void) {
    s32 playerNo;
    s16 space;
    GW_PLAYER *player;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    mb5ev_ItemUseShow();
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
void mb5ev_ItemMove(void) {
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
Process *mb5ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    ItemMoveWork *work;

    process = omAddPrcObj(mb5ev_ItemMove, 0x4001, 0, 0x40);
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
void mb5ev_ItemEatShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb5_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(group, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, 30));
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
void mb5ev_ItemUseShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    s32 alpha;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb5_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y);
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
    mb5ev_ItemMoveCreate(group, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, mb5_itemUsePos[system->current_player_index].x, mb5_itemUsePos[system->current_player_index].y, 30);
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
void mb5ev_ItemChestTake(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(mb5_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb5_itemChestPos[system->current_player_index].x, mb5_itemChestPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(group, mb5_itemChestPos[system->current_player_index].x, mb5_itemChestPos[system->current_player_index].y, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, 30));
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
void mb5ev_ItemBellShow(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 j;

    group = SprCreate(1, 5);
    data = DataRead(mb5_characterFiles[gPlayers[system->current_player_index].character]);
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
    SprPosSet(group, 0, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y);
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
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(group, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, 30));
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
void mb5ev_ItemPlunderChest(void) {
    GW_SYSTEM *system = &GwSystem;
    s8 players[MAX_PLAYERS];
    char loser[16];
    char taker[16];
    Object *obj;
    s32 count;
    s32 i;

    count = 0;
    mb5ev_ItemUseShow();
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(-1, mb5_itemUsePos[system->current_player_index].x, mb5_itemUsePos[system->current_player_index].y, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, 1));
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
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(-1, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, mb5_itemChestPos[system->current_player_index].x, mb5_itemChestPos[system->current_player_index].y, 5));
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
    mb5ev_ItemChestTake();
}

// The player turns into Bowser.
void mb5ev_KSuitStart(void) {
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
void mb5ev_KSuitEnd(void) {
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
void mb5ev_ItemBombCreate(void) {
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
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(-1, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, 1));
    HuPrcChildWatch();
    HuAudFXPlay(25);
    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index, i * 25);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(system->current_player_index, 256);
    MBPlayerMotionSet(CUR_PLAYER, 3, 0);
    HuPrcSleep(30);
    MBDlgResultWinExec(mb5_koopaMessages[system->current_board_index]);
    HuAudFXPlay(885);
    HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(-1, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, 30));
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
void mb5ev_ItemBombMain(void) {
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
            HuPrcChildLink(HuPrcCurrentGet(), mb5ev_ItemMoveCreate(-1, mb5_itemPlayerPos[system->current_player_index].x, mb5_itemPlayerPos[system->current_player_index].y, mb5_itemPos[system->current_player_index].x, mb5_itemPos[system->current_player_index].y, 30));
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
        mb5ev_FakeStarVanish();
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
    MBMasuLinkFind(mb5_starEventSpaces[system->current_star_space], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    space = GetSpaceData(mb5_starEventSpaces[system->current_star_space]);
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
    MBDlgWinExec(mb5_koopaFaces[system->current_board_index], mb5_koopaMessages[system->current_board_index] + 1);
    MBKSuitMotionSet(-1, 2);
    HuPrcVSleep();
    MBDiceNumSet(system->current_player_index, 3);
}

// Bowser disappears in smoke.
void mb5ev_KoopaVanish(void) {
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
    MBDlgResultWinExec(mb5_koopaMessages[GwSystem.current_board_index] + 8);
    mbBoardData.koopaTalkF = 0;
}

// Bowser takes the coins of the players on his space.
void mb5ev_KSuitCoinSteal(void) {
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
            MBDlgWinInsertCreate(mb5_koopaFaces[system->current_board_index], mb5_koopaMessages[system->current_board_index] + 6, (s32)names[0], 0, 0, 0, 0);
            MBDlgWinPromptWait();
            MBDlgWinClose();
            MBDlgWinKill();
        } else {
            MBDlgWinExec(mb5_koopaFaces[system->current_board_index], mb5_koopaMessages[system->current_board_index] + 7);
        }
    } else {
        names[0][0] = names[1][0] = names[2][0] = names[3][0] = 0;
        for (i = 0; i < count; i++) {
            names[i][0] = 24;
            names[i][1] = gPlayers[players[i]].character;
            names[i][2] = 0;
        }
        MBDlgWinInsertCreate(mb5_koopaFaces[system->current_board_index], mb5_koopaMessages[system->current_board_index] + 1 + count, (s32)names[0], (s32)names[1], (s32)names[2], (s32)names[3], 0);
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
void mb5ev_ItemMasuEvent(void) {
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

// The turn of a player with the Slow Curse: the dice shows only 1 to 3, and the curse ends.
void mb5ev_CurseEnd(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 alpha;

    if (system->current_player_index != 4) {
        if (mbBoardData.data[system->current_player_index] != 0) {
            mbBoardData.data[system->current_player_index] = 0;
            _SetFlag(FLAG_DICE_SLOW);
            MBDlgWinExec(CHAR_NONE, 0xF8);
            for (alpha = 0xA0; alpha >= 0; alpha -= 12) {
                Hu3DModelTPLvlSet(*mb5_curses[system->current_player_index]->omObj1->model, alpha);
                HuPrcVSleep();
            }
            Hu3DModelTPLvlSet(*mb5_curses[system->current_player_index]->omObj1->model, 0);
            mb5_CurseKill(system->current_player_index);
        }
    }
}

// The player goes to another place of the board.
void mb5ev_WarpEvent(s32 place) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s32 index;
    Object *obj;
    MBTrail *follow;
    f32 scrollDiv;
    f32 cameraSpeed;
    s32 i;

    player = BoardPlayerGet(CUR_PLAYER);
    MBCameraFocusModeSet(0);
    player->flags |= 4;
    HuAudFXPlay(0x3EE);
    obj = player->player_obj;
    follow = MBTrailCreate(obj, 3);
    HuVecCopyXYZ(&follow->ofs, 0.0f, 100.0f, 0.0f);
    follow->scale = 0.1f;
    HuPrcSleep(10);
    MBPlayerVibrate(CUR_PLAYER, 2);
    for (i = 0; i < 15; i++) {
        obj->scale.x = 1.0f - i / 15.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f - i / 15.0f;
        HuPrcVSleep();
    }
    obj->scale.x = 0.0f;
    obj->scale.y = 0.0f;
    obj->scale.z = 0.0f;
    HuPrcVSleep();
    obj->flags &= ~2;
    MBModelDispOff(obj);
    index = (place >= 4) ? MBRand(4.0f) : place;
    MBMasuLinkFind(mb5_warpSpaces[index], &player->cur_chain_index, &player->cur_space_index);
    MBMasuLinkFind(mb5_warpNextSpaces[index], &player->next_chain_index, &player->next_space_index);
    MBPlayerPosMasuSet(system->current_player_index, MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
    InitFadeOut(6, 16);
    HuPrcSleep(16);
    MBTrailStop(follow);
    MBTrailKillAll();
    MBBackDecodeStop();
    MBBackDecodeStart();
    cameraSpeed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    scrollDiv = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos3DSet(&obj->coords);
    HuPrcVSleep();
    MBCameraScrollDivSet(scrollDiv);
    MBCameraSpeedSet(cameraSpeed);
    MBPlayerPosFixSet(0, 1);
    MBPlayerPosFixSet(1, 1);
    MBPlayerPosFixSet(2, 1);
    MBPlayerPosFixSet(3, 1);
    InitFadeIn(6, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0x3EE);
    obj->flags |= 2;
    MBModelDispOn(obj);
    follow = MBTrailCreate(player->player_obj, 3);
    HuVecCopyXYZ(&follow->ofs, 0.0f, 100.0f, 0.0f);
    follow->scale = 0.1f;
    HuPrcSleep(10);
    for (i = 14; i >= 0; i--) {
        obj->scale.x = 1.0f - i / 15.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f - i / 15.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    MBTrailStop(follow);
    MBTrailKillAll();
    player->flags &= ~4;
    MBCameraFocusModeSet(1);
    omDelPrcObj(NULL);
}

// Warp at place 1.
void mb5ev_Warp1Event(void) {
    mb5ev_WarpEvent(0);
}

// Warp at place 2.
void mb5ev_Warp2Event(void) {
    mb5ev_WarpEvent(1);
}

// Warp at place 3.
void mb5ev_Warp3Event(void) {
    mb5ev_WarpEvent(2);
}

// Warp at place 4.
void mb5ev_Warp4Event(void) {
    mb5ev_WarpEvent(3);
}

// Warp at place 5.
void mb5ev_Warp5Event(void) {
    mb5ev_WarpEvent(4);
}

// Computer: chooses if it pays for a curse.
s32 mb5ev_ComCurseChoice(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = MBComTreeExec(mb5_comCurseTree) + 1;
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

// Computer: works out who gets the curse.
s32 mb5ev_ComCurseTargetCalc(void) {
    GW_SYSTEM *system = &GwSystem;
    u8 order[4];
    s32 i;

    MBArrayShuffle(order, 3);
    for (i = 0; i < 4; i++) {
        if (order[i] != system->current_player_index) {
            if (MBComTreeExec(mb5_comCurseTargetTrees[order[i]]) == 0) {
                return order[i];
            }
        }
    }
    return system->current_player_index;
}

// Computer: chooses who gets the curse.
s32 mb5ev_ComCurseTargetChoice(u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                steps = mb5ev_ComCurseTargetCalc() + 1;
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

    for (i = 0; i < 4; i++) {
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

// Slow Curse: for 5 coins one player can move only 1 to 3 spaces in the next turn.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb5ev_CurseEvent(void) {
    GW_SYSTEM *system;
    char text[MAX_PLAYERS][16];
    u8 enabled[MAX_PLAYERS + 1];
    s16 space;
    s16 playerNo;
    s32 choice;
    s32 target;
    s16 lookSpace;
    s32 i;
    f32 cameraSpeed;
    f32 scrollDiv;

    lookSpace = 0;
    space = MBMasuCurGet();
    system = &GwSystem;
    if (system->current_player_index == 4) {
        omDelPrcObj(NULL);
    } else {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        switch (space) {
            case 0x69:
                lookSpace = 0x53;
                break;
            case 0x6F:
                lookSpace = 0x57;
                break;
        }
        MBPlayerTurnMasu(CUR_PLAYER, 8, lookSpace);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (mbBoardData.data[0] != 0 && mbBoardData.data[1] != 0 && mbBoardData.data[2] != 0 && mbBoardData.data[3] != 0) {
            MBDlgWinExec(CHAR_SHY_GUY, 0xF9);
        } else if (gPlayers[system->current_player_index].coins < 5) {
            MBDlgWinExec(CHAR_SHY_GUY, 0xF5);
        } else {
retry:
            MBDlgWinCreate(CHAR_SHY_GUY, 0xF4);
            choice = mb5ev_ComCurseChoice();
            MBDlgWinClose();
            MBDlgWinKill();
            switch (choice) {
                case 0:
retryPlayer:
                    for (i = 0; i < MAX_PLAYERS; i++) {
                        if (mbBoardData.data[i] != 0) {
                            enabled[i] = 0;
                            text[i][0] = 1;
                        } else {
                            enabled[i] = 1;
                            text[i][0] = 8;
                        }
                        text[i][1] = 24;
                        text[i][2] = gPlayers[i].character;
                        text[i][3] = 0;
                    }
                    enabled[4] = 1;
                    MBDlgWinInsertCreate(CHAR_SHY_GUY, 0xF6, (s32)text[0], (s32)text[1], (s32)text[2], (s32)text[3], 0);
                    target = mb5ev_ComCurseTargetChoice(enabled);
                    MBDlgWinClose();
                    MBDlgWinKill();
                    if (target == -1) {
                        goto retry;
                    }
                    if (target == 4) {
                        mb5_MapView();
                        goto retryPlayer;
                    }
                    MBCoinChangeCreate(system->current_player_index, -5);
                    MBCoinTakeCreate(system->current_player_index, -5);
                    HuPrcSleep(30);
                    mbBoardData.data[target] = 1;
                    if (target != system->current_player_index) {
                        MBCameraFocusModeSet(0);
                        InitFadeOut(12, 16);
                        HuPrcSleep(16);
                        MBBackDecodeStop();
                        MBBackDecodeStart();
                        cameraSpeed = MBCameraSpeedGet();
                        MBCameraSpeedSet(-1.0f);
                        scrollDiv = MBCameraScrollDivGet();
                        MBCameraScrollDivSet(1.0f);
                        MBBackDecodeFast();
                        MBCameraPos3DSet(&BoardPlayerGet(target)->player_obj->coords);
                        HuPrcVSleep();
                        MBCameraScrollDivSet(scrollDiv);
                        MBCameraSpeedSet(cameraSpeed);
                        InitFadeIn(12, 16);
                        HuPrcSleep(16);
                    }
                    MBPlayerVibrate(target, 3);
                    mb5_CurseCreate(target);
                    HuAudFXPlay(13);
                    for (i = 0; i <= 160; i += 12) {
                        Hu3DModelTPLvlSet(mb5_curses[target]->omObj1->model[0], i);
                        HuPrcVSleep();
                    }
                    Hu3DModelTPLvlSet(mb5_curses[target]->omObj1->model[0], 160);
                    if (target == system->current_player_index) {
                        MBPlayerMotionSet(target, 4, 2);
                    } else {
                        MBMotionSet(BoardPlayerGet(target)->player_obj, 4, 2);
                    }
                    CharFXPlayPlayer(0xFC, target);
                    HuPrcSleep(20);
                    text[0][0] = 24;
                    text[0][1] = gPlayers[target].character;
                    text[0][2] = 0;
                    playerNo = system->current_player_index;
                    system->current_player_index = target;
                    MBDlgWinInsertCreate(CHAR_NONE, 0xF7, (s32)text[0], 0, 0, 0, 0);
                    system->current_player_index = playerNo;
                    MBDlgWinClose();
                    MBDlgWinKill();
                    mb5_CurseObjCreate(target);
                    if (target != system->current_player_index) {
                        InitFadeOut(12, 16);
                        HuPrcSleep(16);
                        MBCameraFocusModeSet(1);
                        MBBackDecodeStop();
                        MBBackDecodeStart();
                        cameraSpeed = MBCameraSpeedGet();
                        MBCameraSpeedSet(-1.0f);
                        scrollDiv = MBCameraScrollDivGet();
                        MBCameraScrollDivSet(1.0f);
                        MBBackDecodeFast();
                        MBCameraPos3DSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->coords);
                        HuPrcVSleep();
                        MBCameraScrollDivSet(scrollDiv);
                        MBCameraSpeedSet(cameraSpeed);
                        InitFadeIn(12, 16);
                        HuPrcSleep(16);
                    }
                    break;
                case 1:
                    break;
                case 2:
                    mb5_MapView();
                    goto retry;
            }
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
        omDelPrcObj(NULL);
    }
}

// Asks if the player wants to throw 10 coins from the relic; a computer player decides with a tree.
s32 mb5ev_ComUfoChoice(s32 no) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                if (no == 0) {
                    steps = MBComTreeExec(mb5_comUfoTree1) + 1;
                } else {
                    steps = MBComTreeExec(mb5_comUfoTree2) + 1;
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

// Relic: for 10 coins a UFO beams the player up and flies to the other relic. In one of six cases it goes to a third place.
// GOTO-REVIEW: shows the question again (after the map view or a cancelled choice). With every loop that was tried (while, for,
// do...while, with continue or a flag), the compiler keeps addresses or constants in registers from one round to the next, which
// the ROM does not do; the closest one differs in 14 lines. Finished code of Mario Party 3 uses goto for the same menus.
void mb5ev_UfoEvent(void) {
    s32 side = 0;
    GW_SYSTEM *system;
    Vec dir;
    Vec target;
    GW_PLAYER *player;
    Object *ufo;
    Object *beam;
    SpaceData *space;
    s16 spaceIndex;
    s16 lookSpace;
    s32 landingSpace;
    s32 bonus;
    s32 choice;
    s32 i;

    spaceIndex = MBMasuCurGet();
    system = &GwSystem;
    lookSpace = 0;
    player = BoardPlayerGet(CUR_PLAYER);
    bonus = FALSE;
    if (system->current_player_index == 4) {
        omDelPrcObj(NULL);
    } else {
        MBDiceNumberKill(system->current_player_index);
        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
        switch (spaceIndex) {
            case 0x67:
                lookSpace = 0x5D;
                side = 0;
                break;
            case 0x6D:
                lookSpace = 0x5E;
                side = 1;
                break;
        }
        MBPlayerTurnMasu(CUR_PLAYER, 8, lookSpace);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWatch();
        if (gPlayers[system->current_player_index].coins < 10) {
            MBDlgWinExec(CHAR_NONE, 0x6CF);
        } else {
retry:
            MBDlgWinCreate(CHAR_NONE, 0x6CE);
            choice = mb5ev_ComUfoChoice(side);
            MBDlgWinClose();
            MBDlgWinKill();
            switch (choice) {
                case 0:
                    MBPlayerMotionSet(CUR_PLAYER, 0, 2);
                    space = GetSpaceData(mb5_relicSpaces[side]);
                    MBVecDirGet(&player->player_obj->coords, &space->coords, &dir);
                    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 10);
                    HuPrcSleep(10);
                    HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 2.0f));
                    HuPrcChildWatch();
                    MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                    MBVecForwardSet(&dir);
                    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5);
                    HuPrcSleep(5);
                    MBCoinChangeCreate(system->current_player_index, -10);
                    MBCoinTakeCreate(system->current_player_index, -10);
                    HuPrcSleep(30);
                    ufo = MBModelCreate(0x89, NULL);
                    HuVecCopy3F(&ufo->coords, &player->player_obj->coords);
                    ufo->coords.x += 100.0f;
                    ufo->coords.z -= 100.0f;
                    space = GetSpaceData(mb5_ufoStartSpaces[0]);
                    MBVecDirGet(&GetSpaceData(mb5_ufoStartSpaces[1])->coords, &space->coords, &ufo->rot);
                    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&ufo->coords, &player->player_obj->coords, &ufo->coords, 60));
                    HuPrcChildWatch();
                    i = 100;
                    HuAudFXPlay(0x3EF);
                    MBDlgWinExec(CHAR_BOB_OMB_BUDDY, 0x6D0);
                    HuAudFXPlay(0x3F4);
                    beam = MBModelCreate(0x8B, NULL);
                    HuVecCopy3F(&beam->coords, &player->player_obj->coords);
                    HuVecCopyXYZ(&beam->scale, 0.05f, 1.5f, 0.05f);
                    for (; i >= 0; i -= 10) {
                        beam->velocity.x = i;
                        HuPrcVSleep();
                    }
                    for (i = 2; i < 30; i++) {
                        HuVecCopyXYZ(&beam->scale, i / 30.0f, 1.5f, i / 30.0f);
                        HuPrcVSleep();
                    }
                    HuVecCopyXYZ(&beam->scale, 1.0f, 1.5f, 1.0f);
                    MBPlayerVibrate(CUR_PLAYER, 3);
                    for (i = 0; i < 15; i++) {
                        player->player_obj->scale.x = 1.0f - i / 15.0f;
                        player->player_obj->scale.y = i / 15.0f + 1.0f;
                        player->player_obj->scale.z = 1.0f - i / 15.0f;
                        player->player_obj->velocity.x += 6.0f;
                        HuPrcVSleep();
                    }
                    MBModelDispOff(player->player_obj);
                    for (i = 30; i > 0; i--) {
                        HuVecCopyXYZ(&beam->scale, i / 30.0f, 1.5f, i / 30.0f);
                        HuPrcVSleep();
                    }
                    for (i = 0; i <= 100; i += 10) {
                        beam->velocity.x = i;
                        HuPrcVSleep();
                    }
                    MBModelKill(beam);
                    if (MBRand(6.0f) == 0) {
                        space = GetSpaceData(0x48);
                        bonus = TRUE;
                        landingSpace = 0x48;
                    } else {
                        space = GetSpaceData(mb5_relicSpaces[side ^ 1]);
                        landingSpace = mb5_ufoLandingSpaces[side];
                    }
                    MBMasuLinkFind(landingSpace, &player->cur_chain_index, &player->cur_space_index);
                    player->next_chain_index = player->cur_chain_index;
                    player->next_space_index = player->cur_space_index + 1;
                    MBPlayerPosFixSet(0, 1);
                    MBPlayerPosFixSet(1, 1);
                    MBPlayerPosFixSet(2, 1);
                    MBPlayerPosFixSet(3, 1);
                    MBCameraFocusModeSet(4);
                    MBCameraFocusVecSet(&ufo->coords);
                    if (bonus) {
                        target.x = (space->coords.x - ufo->coords.x) * 2.0f + space->coords.x;
                        target.y = (space->coords.y - ufo->coords.y) * 2.0f + space->coords.y;
                        target.z = (space->coords.z - ufo->coords.z) * 2.0f + space->coords.z;
                    } else {
                        target.x = (space->coords.x - ufo->coords.x) / 2.0f + space->coords.x;
                        target.y = (space->coords.y - ufo->coords.y) / 2.0f + space->coords.y;
                        target.z = (space->coords.z - ufo->coords.z) / 2.0f + space->coords.z;
                    }
                    MBStatusHideAll();
                    MBBackAnimOff();
                    HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(&ufo->coords, &space->coords, &ufo->coords, 2.0f));
                    HuPrcChildWatch();
                    MBStatusShowAll();
                    MBBackAnimOn();
                    HuVecCopy3F(&player->player_obj->coords, &ufo->coords);
                    MBCameraFocusModeSet(1);
                    HuAudFXPlay(0x3F4);
                    beam = MBModelCreate(0x8B, NULL);
                    HuVecCopy3F(&beam->coords, &player->player_obj->coords);
                    HuVecCopyXYZ(&beam->scale, 0.05f, 1.5f, 0.05f);
                    for (i = 100; i >= 0; i -= 10) {
                        beam->velocity.x = i;
                        HuPrcVSleep();
                    }
                    for (i = 2; i < 30; i++) {
                        HuVecCopyXYZ(&beam->scale, i / 30.0f, 1.5f, i / 30.0f);
                        HuPrcVSleep();
                    }
                    HuVecCopyXYZ(&beam->scale, 1.0f, 1.5f, 1.0f);
                    MBPlayerVibrate(CUR_PLAYER, 3);
                    if (player->turn_status == 0) {
                        MBModelDispOn(player->player_obj);
                    }
                    for (i = 14; i >= 0; i--) {
                        player->player_obj->scale.x = 1.0f - i / 15.0f;
                        player->player_obj->scale.y = i / 15.0f + 1.0f;
                        player->player_obj->scale.z = 1.0f - i / 15.0f;
                        player->player_obj->velocity.x -= 6.0f;
                        HuPrcVSleep();
                    }
                    for (i = 30; i > 0; i--) {
                        HuVecCopyXYZ(&beam->scale, i / 30.0f, 1.5f, i / 30.0f);
                        HuPrcVSleep();
                    }
                    for (i = 0; i <= 100; i += 10) {
                        beam->velocity.x = i;
                        HuPrcVSleep();
                    }
                    MBModelKill(beam);
                    if (!bonus) {
                        MBDlgWinExec(CHAR_BOB_OMB_BUDDY, 0x6D1);
                    } else {
                        MBDlgWinExec(CHAR_BOB_OMB_BUDDY, 0x6D2);
                    }
                    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&ufo->coords, &target, &ufo->coords, 15));
                    HuPrcChildWatch();
                    MBModelKill(ufo);
                    if (!bonus) {
                        MBPlayerMotionSet(CUR_PLAYER, 0, 2);
                        space = GetSpaceData(mb5_ufoLandingSpaces[side]);
                        MBVecDirGet(&player->player_obj->coords, &space->coords, &dir);
                        MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5);
                        HuPrcSleep(5);
                        HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 2.0f));
                        HuPrcChildWatch();
                        MBPlayerMotionSet(CUR_PLAYER, -1, 2);
                    }
                    break;
                case 1:
                    break;
                case 2:
                    mb5_MapView();
                    goto retry;
            }
        }
        MBDiceNumberDisp(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWatch();
        omDelPrcObj(NULL);
    }
}

// Shows the board and the first star in the opening.
void mb5ev_OpStarMapView(void) {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb5_mapScissor);
    mb5_ObjectSetup();
    MBStart(2);
    omAddPrcObj(mb5ev_StarShow, 0x1005, 0x1000, 0);
}

// Computer: checks if it uses its item now.
s32 mb5_ComItemUseCheck(void) {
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
                if (MBComTreeExec(mb5_comGoldMushroomTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_BOWSER_SUIT:
            if (system->total_turns != system->current_turn) {
                if (MBComTreeExec(mb5_comKSuitTree) != 0) {
                    return FALSE;
                }
            }
            break;
        case ITEM_WARP_BLOCK:
            if (MBComTreeExec(mb5_comWarpBlockTree) != 0) {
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
            if (MBComTreeExec(mb5_comMajinLampTree) != 0 || gPlayers[playerNo].coins < 20) {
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
s32 mb5_ComShopItemCalc(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s32 slot;
    s32 i;
    s32 item;
    s32 otherSlot;

    player = BoardPlayerGet(CUR_PLAYER);
    slot = -1;
    for (i = 0; i < mb5_comShopItemNums[player->character]; i++) {
        item = mb5_comShopItems[player->character][i];
        slot = mb5ev_ShopItemIndexGet(item);
        if (slot != -1 && mbItemPriceTbl[item] + 20 <= gPlayers[system->current_player_index].coins) {
            if (MBRandCheck100(mb5_comShopRates[player->character][i]) != 0) {
                break;
            }
        }
    }
    if (i == mb5_comShopItemNums[player->character]) {
        slot = -1;
    }
    if (slot != -1) {
        if (mb5ev_ShopItemIndexGet(ITEM_MAGIC_LAMP) == slot) {
            return slot + 1;
        }
        if (mb5ev_ShopItemIndexGet(ITEM_BOO_BELL) == slot && mbItemPriceTbl[ITEM_BOO_BELL] + 50 <= gPlayers[system->current_player_index].coins) {
            return slot + 1;
        }
    }
    if (MBComTreeExec(mb5_comBuyKeyTree) == 0 && gPlayers[system->current_player_index].coins >= mbItemPriceTbl[ITEM_SKELETON_KEY]) {
        otherSlot = mb5ev_ShopItemIndexGet(ITEM_SKELETON_KEY);
        if (otherSlot != -1) {
            return otherSlot + 1;
        }
    }
    if (slot != -1) {
        return slot + 1;
    }
    i = MBComTreeExec(mb5_comShopTree);
    if (i == 0) {
        for (; i < mb5_comShopItemNums[player->character]; i++) {
            item = mb5_comShopItems[player->character][i];
            slot = mb5ev_ShopItemIndexGet(item);
            if (slot != -1 && mbItemPriceTbl[item] <= gPlayers[system->current_player_index].coins) {
                if (MBRandCheck100(mb5_comShopRates[player->character][i]) != 0) {
                    return slot + 1;
                }
            }
        }
    }
    if (system->current_board_index == 4) {
        mb5_isComShopNoItem = 1;
        return mb5ev_ShopItemCountGet() + 2;
    }
    slot = mb5ev_ShopItemIndexGet(ITEM_MUSHROOM);
    if (slot != -1) {
        return slot + 1;
    }
    return 1;
}

// Computer: works out if it enters the shop.
s32 mb5_ComShopEnterCalc(void) {
    if (mb5_isComShopNoItem != 0) {
        mb5_isComShopNoItem = 0;
        return 2;
    }
    return MBComTreeExec(mb5_comShopEnterTree) + 1;
}
