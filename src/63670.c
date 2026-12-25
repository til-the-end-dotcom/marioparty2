/*
 * Board: the main loop of a turn (MBMain), setting up and leaving a board, the change to other
 * overlays, the target of the camera, and the duel and battle spaces.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/10C230.c, 113520.c and src/ovlEvent.c.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/audio.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "enums.h"
#include "game/wipe_defs.h"

// What sMBExitProc has to do when it leaves the board (mbExitReq, -1 for nothing).
#define MB_EXIT_TURN 1 // the turn is over: go on with the next player
#define MB_EXIT_MG 2 // play the chosen minigame
#define MB_EXIT_OVL 8 // run the overlay of MBExitOvlDataSet
#define MB_EXIT_END 0x10 // leave the board for good
#define MB_EXIT_GAME_OVER 0x20 // show the results
#define MB_EXIT_RELOAD 0x40 // load the board again

// What the board comes back to after another overlay ran (mbGameMode).
enum MB_MODES {
    MB_MODE_TURN, // start of a player's turn
    MB_MODE_TURN_AGAIN, // the same for the next player, when the board was not left in between
    MB_MODE_PASS, // the event of a space that is passed
    MB_MODE_PASS2, // its second part
    MB_MODE_STOP, // the event of the space where the player stops, before the space counts
    MB_MODE_STOP2, // its second part
    MB_MODE_6, // never set
    MB_MODE_KOOPA, // Bowser's event
    MB_MODE_LANDED, // the event of the space after it has counted
    MB_MODE_DUEL,
    MB_MODE_DICE, // the dice roll, after a star scene
    MB_MODE_LAMP, // the star scene of the Magic Lamp
    MB_MODE_CHANCE_TIME,
    MB_MODE_ITEM_MG,
    MB_MODE_BATTLE
};

extern s16 prevCoinBlockSpaceIndexes[10];
extern u16 mbStarBlockNo; // number of the next star block place to try
extern u16 mbCoinBlockNo; // number of the next coin block place to try
extern s16 prevStarBlockSpaceIndexes[10];
extern s32 mbOvlCallIdTbl[];
extern void (*mbExitHook)(void);
extern Vec mbCameraFocusStaticPos;
extern Vec *mbCameraFocusVec;
extern Object *mbBattleKuriboMdl;
extern Object *mbBattleKuriboUpperMdl;
extern MBHelpWin *mbHelpBoardWin;
extern MBHelpWin *mbHelpBoardItemWin;
extern MBHelpWin *mbHelpBoardMapScrollWin;
extern MBHelpWin *mbHelpBoardMapOverheadWin;
extern s8 mbVibrateTimeTbl[];
extern s32 mbExitStep; // how far MBExit has come
extern s16 mbOvlExitF;
extern s32 mbMasuEventRet; // what the last MBMasuEventCall returned
extern s16 mbExitReq;
extern s16 mbExitWipeType;
extern s16 mbExitMusFadeF;
extern s32 mbExitOvlId;
extern s16 mbExitOvlEvent;
extern s16 mbSubMusF; // the board music waits until the second track has ended
extern Vec mbPlayerPosFixTbl[4];
extern f32 mbPlayerOfsCurTbl2[][2];
extern f32 mbPlayerOfsCurTbl3[][2];
extern f32 mbPlayerOfsCurTbl1[][2];
extern f32 mbPlayerOfsTbl2[][2];
extern f32 mbPlayerOfsTbl3[][2];
extern u8 mbKettouMgTbl[]; // the item minigame of each board
extern f32 mbPlayerOfsTbl1[][2];
extern f32 mbMasuHopAngleTbl[][2];
extern f32 mbMasuHopOfsTbl[][2];
extern s16 mbComItemDecideF; // the CPU player still has to decide about using an item
extern f32 mbCameraZoomKeep;

extern s32 mbOvlCallId2Tbl[]; // a second overlay to visit first when a board starts, 0 if there is none
extern u8 mbKettouMgUnlockTbl[]; // minigame that a duel on each board unlocks
extern s32 mbKettouOvlTbl[]; // overlay of each board's duel
extern s16 prevCoinBlockNum; // entries of prevCoinBlockSpaceIndexes
extern s16 prevStarBlockNum; // entries of prevStarBlockSpaceIndexes
extern s16 D_800F8518_F9118;
extern s16 D_800F8F58_F9B58;
extern s16 D_800FCE80_FDA80;
extern s16 D_800FD2A0_FDEA0;
extern s16 mbCoinBlockF; // a debug switch: every space has a coin block
extern s16 mbStarBlockF; // a debug switch: every space has a star block
extern s16 D_801027D8_1033D8;
extern s16 D_801027F8_1033F8;

extern u16 mbBattleCoinLimitTbl[];
extern u8 mbBattlePhaseTurnTbl[][3]; // first turn of each phase, by game length
extern u16 mbBattleCoinTbl[]; // coins that a battle minigame can take from each player
extern u8 *mbBattleChanceTbl[];

void MBMain(void);
void MBSaveInit(void);
void MBExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF);

// An id of -1 means the current overlay, -2 the current board.
void MBOvlCall(s32 overlayID, s16 event, s16 stat) {
    omOvlHisData* his;
    his = &mbovlhis[mbovlhisidx++];
    
    switch (overlayID) {
    case -1:
        overlayID = omovlhis[omovlhisidx].overlayID;
        his->overlayID = overlayID;
        break;
    case -2:
        overlayID = mbOvlCallIdTbl[GwSystem.current_board_index];
        his->overlayID = overlayID;
        break;
    default:
        his->overlayID = overlayID;
    }
    
    his->event = event;
    his->stat = stat;
    if (mbovlhisidx >= 5) {
        mbovlhisidx = 4;
    }
}

// Sets up the board when a game starts: lists the overlays that run before it and resets the saved state.
void MBOvlCallInit(void) {
    mbOvlBoardF = 1;
    mbovlhisidx = 0;
    if (_CheckFlag(FLAG_BOARD_LOADED) == 0) {
        switch (GwSystem.current_board_index) {
            case 6:
            case 8:
                break;
            default:
                MBOvlCall(-2, 4, 0x192);
                break;
        }
        if (mbOvlCallId2Tbl[GwSystem.current_board_index] != 0) {
            MBOvlCall(mbOvlCallId2Tbl[GwSystem.current_board_index], 0, 0x192);
        }
        MBOvlCall(-2, 1, 0x192);
    }
    GwSystem.unk_00 = 2;
    MBSaveInit();
    MBWinComWaitSpeedSet(GwSystem.message_speed);
    _ClearFlag(FLAG_BOARD_EXIT);
    mbOvlExitF = 0;
}

// Go to the next overlay on the list.
void MBOvlCallExec(void) {
    omOvlHisData *overlay;

    mbOvlReturnF = 1;
    if (mbovlhisidx != 0) {
        mbovlhisidx--;
        overlay = &mbovlhis[mbovlhisidx];
        omOvlCallEx(overlay->overlayID, overlay->event, overlay->stat);
        return;
    }
    if (mbOvlBoardF) {
        mbOvlReturnF = 0;
        omOvlCallEx(mbOvlCallIdTbl[GwSystem.current_board_index], 2,
                    OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
        return;
    }
    _ClearFlag(FLAG_STADIUM);
    if (mbOvlExitF != 0) {
        _SetFlag(FLAG_BOARD_EXIT);
    } else {
        _ClearFlag(FLAG_BOARD_EXIT);
    }
    omOvlReturnEx(1);
}

// Makes the board leave the game, not come back, once the list of overlays is empty.
void MBOvlBoardEnd(void) {
    mbOvlBoardF = 0;
}

// Check whether we returned from another overlay.
s16 MBOvlReturnCheck(void) {
    return mbOvlReturnF;
}

// Put the last overlay taken off the stack back with a new event, push the board on top of it and return to the previous overlay.
void sMBOvlEventCall(s16 event) {
    s16 idx = mbovlhisidx;

    mbovlhis[mbovlhisidx].event = event;
    mbovlhisidx = idx + 1;
    if (mbovlhisidx >= ARRAY_COUNT(mbovlhis)) {
        mbovlhisidx = ARRAY_COUNT(mbovlhis) - 1;
    }
    MBOvlCall(-2, 3, 0x192);
    omOvlReturnEx(1);
}

// Return the main turn loop's current mode.
s32 MBGameModeGet(void) {
    return mbGameMode;
}

// Let a human player who is not busy play their character's voice with the L button.
void sMBPlayerVoiceProc(void) {
    s32 *playerNo = HuPrcCurrentGet()->user_data;

    while (1) {
        if (MBPlayerComCheck(*playerNo) == 0 &&
            (GwSystem.current_player_index != *playerNo || mbTurnVoiceOffF == 0) &&
            (ContBtnDown[gPlayers[*playerNo].port] & L_TRIG)) {
            CharFXPlayPlayer(0x4B6, *playerNo);
        }
        HuPrcVSleep();
    }
}

// Set up everything a board needs: background, spaces, map, player models, status boxes and more. Each board's object setup calls it.
void MBObjectSetup(s32 bgNo, s16 mapNo, s32 mapArg, s32 unused) {
    GW_SYSTEM *system;
    Process *process;
    s32 *work; // the player number
    s16 playerNo;
    s32 i;

    MBBackAnimInit();
    MBBackDataInit(hvq_data_ROM_START);
    if (bgNo >= 0) {
        MBBackLoad(bgNo);
    }
    MBMasuInit();
    if (mapNo >= 0) {
        MBMasuCreate(10, mapNo);
    }
    MBMapFullInit(mapArg);
    MBModelInit();
    MBPlayerModelInit();
    MBKSuitInit();

    if (GwSystem.current_player_index == 4) {
        MBPlayerModelNoMotCreate(0);
        MBPlayerModelNoMotCreate(1);
        MBPlayerModelNoMotCreate(2);
        MBPlayerModelNoMotCreate(3);
        MBKSuitCreate();
    } else {
        MBPlayerModelDefaultCreate(0);
        MBPlayerModelDefaultCreate(1);
        MBPlayerModelDefaultCreate(2);
        MBPlayerModelDefaultCreate(3);
    }

    MBModelTempAllocFree(BoardPlayerGet(0)->player_obj);
    MBModelTempAllocFree(BoardPlayerGet(1)->player_obj);
    MBModelTempAllocFree(BoardPlayerGet(2)->player_obj);
    MBModelTempAllocFree(BoardPlayerGet(3)->player_obj);
    BoardPlayerGet(0)->player_obj->flags |= 2;
    BoardPlayerGet(1)->player_obj->flags |= 2;
    BoardPlayerGet(2)->player_obj->flags |= 2;
    BoardPlayerGet(3)->player_obj->flags |= 2;

    system = &GwSystem;
    playerNo = system->current_player_index;
    if (playerNo >= 0 && playerNo < 4 && gPlayers[playerNo].turn_status != 0) {
        MBKSuitCreate();
        MBModelDispOff(gPlayers[system->current_player_index].player_obj);
    }

    Hu3DMotionClear(BoardPlayerGet(0)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(BoardPlayerGet(1)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(BoardPlayerGet(2)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(BoardPlayerGet(3)->player_obj->omObj1->model[0]);
    MBSprSetInit();
    MBMgCallInit();
    MBCoinChangeInit();
    MBTelopInit();
    MBStatusInit();
    if (GwSystem.current_board_index == 5) {
        MBStatusHideAll();
        MBStatusAllSprHide();
    }
    MBDiceInit();
    HuWinInit();
    MBDlgWinFlagInit();
    mbExitReq = -1;
    mbExitWipeType = 0;
    mbExitMusFadeF = 0;
    MBScissorFullSet();
    mbExitHook = NULL;

    for (i = 0; i < 4; i++) {
        process = omAddPrcObj(sMBPlayerVoiceProc, 0, 0, 0x40);
        work = HuMemMemoryAlloc(process->heap, 4 * sizeof(s32));
        process->user_data = work;
        *work = i;
        omPrcSetStatBit(process, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

// Shuts down everything the board created.
void MBExit(void) {
    mbExitStep = 1;
    MBDiceKillAll();
    mbExitStep = 2;
    MBStatusClose();
    mbExitStep = 3;
    MBTelopClose();
    mbExitStep = 4;
    MBCoinChangeKillAll();
    mbExitStep = 5;
    MBMgCallClose();
    mbExitStep = 6;
    MBSprSetCloseAll();
    mbExitStep = 7;
    HuWinAllKill();
    mbExitStep = 8;
    MBKSuitClose();
    mbExitStep = 9;
    MBGuideStub();
    mbExitStep = 10;
    MBModelClose();
    mbExitStep = 11;
    MBMapFullClose();
    mbExitStep = 12;
    MBMasuKill();
    mbExitStep = 13;
    MBMasuClose();
    mbExitStep = 14;
    MBBackKill();
    mbExitStep = 15;
    MBBackClose();
    mbExitStep = 16;
    MBBackStateInit();
    mbExitStep = 17;
    MBBackAnimClose();
    mbExitStep = 18;
    MBBackAnimKill();
    mbExitStep = 19;
    if (mbExitHook != NULL) {
        mbExitHook();
    }
    MBHelpBoardKill();
    mbExitStep = 20;
}

// Boards use it for their status marks.
void MBExitHookSet(void (*func)(void)) {
    mbExitHook = func;
}

// Remember the number of the board's music.
void MBBoardMusicNoSet(s32 value) {
    mbBoardMusicNo = value;
}

// Returns the number of the board's music.
s16 MBBoardMusicNoGet(void) {
    return mbBoardMusicNo;
}

// Reset the saved board state for a new game.
void MBSaveInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    D_801027D8_1033D8 = 0;
    mbMgNum1vs3 = 0;
    mbMgNum2vs2 = 0;
    mbMgNum4P = 0;
    D_800FD2A0_FDEA0 = 0;
    D_800FCE80_FDA80 = 0;
    D_800F8518_F9118 = 0;
    D_800F8F58_F9B58 = 0;
    D_801027F8_1033F8 = 0;
    kakusiMasuCoin = 0;
    kakusiMasuStar = 0;
    mbMgNumItem = 0;
    mbMgNumBattle = 0;
    mbGameMode = MB_MODE_TURN;
    mbDiceMoveNum = 0;
    mbStarBlockNo = 0;
    mbCoinBlockNo = 0;
    starBlockSpaceIndex = -1;
    coinBlockSpaceIndex = -1;
    mbStarBlockF = 0;
    mbCoinBlockF = 0;
    for (i = 0; i < 10; i++) {
        prevCoinBlockSpaceIndexes[i] = prevStarBlockSpaceIndexes[i] = -1;
    }
    prevStarBlockNum = 0;
    prevCoinBlockNum = 0;
    mbCameraZoomKeep = 1.0f;
    MBMgCallHisInit();
    mbReturnWipeType = -1;
    mbSubMusId = -1;
    mbSubMusF = 0;
    mbTurnVoiceOffF = 1;
    MBPlayerComLevelReset(0);
    MBPlayerComLevelReset(1);
    MBPlayerComLevelReset(2);
    MBPlayerComLevelReset(3);
    if (_CheckFlag(FLAG_BOARD_LOADED) != 0) {
        mbExplainSetting = system->show_minigame_explanations;
        mbMesSpeedSetting = system->message_speed;
        return;
    }
    system->current_star_spawn = 0;
    system->current_turn = 1;
    system->current_player_index = 0;
    system->chosenMinigameIndex = 0;
    system->current_star_space = -1;
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        switch (system->current_game_length) {
            case 0:
                system->total_turns = 20;
                break;
            case 1:
                system->total_turns = 35;
                break;
            case 2:
                system->total_turns = 50;
                break;
        }
    } else {
        switch (system->current_game_length) {
            case 0:
                system->total_turns = 10;
                break;
            case 1:
                system->total_turns = 20;
                break;
            case 2:
                system->total_turns = 30;
                break;
        }
    }
    system->save_mode[0] = 2;
    if (mbExplainSetting == -1) {
        system->show_minigame_explanations = 0;
    } else {
        system->show_minigame_explanations = mbExplainSetting;
    }
    if (mbMesSpeedSetting == -1) {
        system->message_speed = 1;
    } else {
        system->message_speed = mbMesSpeedSetting;
    }
    for (i = 0; i < 5; i++) {
        GW_PLAYER *player = BoardPlayerGet(i);

        player->stars = 0;
        player->unk_18 = 0;
        player->coins_total = 0;
        player->coins_max = 0;
        player->happening_spaces_landed_on = 0;
        player->red_spaces_landed_on = 0;
        player->blue_spaces_landed_on = 0;
        player->chance_spaces_landed_on = 0;
        player->bowser_spaces_landed_on = 0;
        player->battle_spaces_landed_on = 0;
        player->item_spaces_landed_on = 0;
        player->bank_spaces_landed_on = 0;
        player->item = -1;
        player->turn_status = 0;
    }
    for (i = 0; i < 32; i++) {
        mbBoardData.data[i] = 0;
    }
    _ClearFlag(0x46);
    _ClearFlag(0x47);
    _ClearFlag(0x48);
    _ClearFlag(0x49);
    _ClearFlag(0x4A);
    _ClearFlag(0x4B);
    _ClearFlag(0x4C);
    _ClearFlag(0x50);
    _ClearFlag(0x51);
    _ClearFlag(0x52);
    _ClearFlag(0x53);
    _ClearFlag(0x54);
    _ClearFlag(0x55);
    _ClearFlag(0x56);
    _ClearFlag(0x57);
    _ClearFlag(0x58);
    _ClearFlag(0x59);
    _ClearFlag(0x5A);
    _ClearFlag(0x5B);
    _ClearFlag(0x5C);
    _ClearFlag(0x5D);
    _ClearFlag(0x5E);
    _ClearFlag(FLAG_LAST_TURNS);
    _ClearFlag(FLAG_STAR_MOVES);
    _ClearFlag(FLAG_STAR_ROUND_DONE);
    _ClearFlag(FLAG_STAR_TAKEN);
    _ClearFlag(FLAG_BOARD_LOADED);
}

// 1 follow the current player, 2 a fixed position, 4 a given vector, 3 stay put.
void MBCameraFocusModeSet(s32 value) {
    mbCameraFocusMode = value;
}

// Get what the camera follows.
s16 MBCameraFocusModeGet(void) {
    return mbCameraFocusMode;
}

// Copy the fixed point the camera looks at in focus mode 2.
void MBCameraFocusStaticPosSet(Vec *pos) {
    mbCameraFocusStaticPos = *pos;
}

// Set the point the camera follows in focus mode 4.
void MBCameraFocusVecSet(Vec *focus) {
    mbCameraFocusVec = focus;
}

// Process: each frame aim the camera by the focus mode: 1 current player, 2 fixed point, 4 followed point, 3 stay.
void sMBCameraFocusProc(void) {
    Vec2f pos;

    while (1) {
        switch (mbCameraFocusMode) {
            case 1:
                MBCameraPos3DSet(&gPlayers[GwSystem.current_player_index].player_obj->coords);
                break;
            case 2:
                MBCameraPos3DSet(&mbCameraFocusStaticPos);
                break;
            case 4:
                MBCameraPos3DSet(mbCameraFocusVec);
                break;
            case 3:
                MBCameraPos2DGet(&pos);
                MBCameraPos2DSet(&pos);
                break;
        }
        HuPrcVSleep();
    }
}

// Pass the turn to the next player. After the fourth, count up the turn (at most 99), unless Bowser has a turn too.
void MBNextPlayerTurn(void) {
    GW_SYSTEM *system = &GwSystem;

    system->current_player_index++;
    if (system->current_player_index >= 4 && MBItemKoopaBombCheck() == 0) {
        system->current_player_index = 0;
        system->current_turn++;
        if (system->current_turn >= 99) {
            system->current_turn = 99;
        }
    }
}

// At the end of a round: whether the last five turns start now.
s32 MBLast5Check(void) {
    GW_SYSTEM *system = &GwSystem;

    if (_CheckFlag(FLAG_STADIUM) != 0) {
        return 0;
    }
    if ((system->current_player_index == 3 && MBItemKoopaBombCheck() == 0) || system->current_player_index < 0 || system->current_player_index >= 4) {
        if (system->total_turns >= 0) {
            if (system->current_turn == system->total_turns - 5) {
                return 1;
            }
        }
    }
    return 0;
}

// Wait for a request to leave the board, fade out and go.
void sMBExitProc(void) {
    s16 minigameOverlayID;

    do {
        HuPrcVSleep();
    } while (WipeStatGet() != 0);
    while (1) {
        HuPrcVSleep();
        if (omSysExitReq == 0) {
            if (mbExitReq < 0) {
                continue;
            }
        }
        mbExitStep = 0;
    
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        
        if (mbExitMusFadeF != 0) {
            HuAudSeqFadeOut(0x5A);
            if (mbSubMusId != -1) {
                HuSndMusFadeOut(mbSubMusId, 0x5A);
                mbSubMusId = -1;
                HuAudSeqStop();
            }
            if (mbSubMusF != 0) {
                HuAudSeqStop();
                mbSubMusF = 0;
            }
        }
        mbExitStep = 0x64;
        InitFadeOut(mbExitWipeType, 0x10);
        HuPrcSleep(17);
        mbExitStep = 0x65;
        MBExit();
        mbExitStep = 0x66;
        
        if (mbExitReq & MB_EXIT_GAME_OVER) {
            mbOvlExitF = 1;
            if ((GwSystem.current_board_index == 5) && (_CheckFlag(FLAG_CREDITS_SEEN) == 0)) {
                MBOvlCall(OVL_ENDING, 0, 0x192);
            }
            MBOvlCall(OVL_BOARD_RESULT, 0, 0x192);
            MBOvlBoardEnd();
        }
        
        if (mbExitReq & MB_EXIT_TURN) {
            if (MBLast5Check() != 0) {
                MBOvlCall(OVL_LAST_5_TURNS, 0, 0x192);
            }
            MBNextPlayerTurn();
        }
        
        mbExitStep = 0x67;
        
        if (mbExitReq & MB_EXIT_MG) {
            minigameOverlayID = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
            MBOvlCall(minigameOverlayID, 0, 0x94);
        }
        
        mbExitStep = 0x68;
        
        if (mbExitReq & MB_EXIT_OVL) {
            MBOvlCall(mbExitOvlId, mbExitOvlEvent, 0x192);
        }
        
        mbExitStep = 0x69;
        _ClearFlag(FLAG_KOOPA_CHANCE_TIME);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

// Play the sound for a player stopping on a space of the given kind.
void sMBMasuStopSoundPlay(s16 spaceType) {
    switch (spaceType) {
        case SPACE_HAPPENING:
            HuAudFXPlay(0x334);
            break;
        case SPACE_BLUE:
            HuAudFXPlay(0x316);
            break;
        case SPACE_RED:
            HuAudFXPlay(0x317);
            break;
        case SPACE_BOWSER:
            HuAudFXPlay(0x344);
            break;
        case SPACE_CHANCE_TIME:
        case SPACE_ITEM:
            HuAudFXPlay(0x371);
            break;
        case SPACE_BATTLE:
            HuAudFXPlay(0x372);
            break;
        case SPACE_BANK:
            HuAudFXPlay(0x373);
            break;
        case SPACE_STAR:
            HuAudFXPlay(0x341);
            break;
    }
}

// Put players sharing a space side by side. Fewer than 2 frames moves them at once.
void MBPlayerPosFixSet(s32 playerNo, s32 frames) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    GW_PLAYER *playerCur;
    GW_PLAYER *other;
    SpaceData *space;
    s32 sharing;
    s32 order;
    s32 sameAsCurrent;
    s32 i;

    player = BoardPlayerGet(playerNo);
    space = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
    if (system->current_player_index == playerNo) {
        HuVecCopy3F(&player->player_obj->coords, &space->coords);
        return;
    }

    playerCur = BoardPlayerGet(system->current_player_index);
    order = 0;
    sameAsCurrent = FALSE;
    if (player->cur_chain_index == playerCur->cur_chain_index && player->cur_space_index == playerCur->cur_space_index) {
        sameAsCurrent = TRUE;
    }

    sharing = 0;
    for (i = 0; i < 4; i++) {
        if (playerNo != i && i != system->current_player_index) {
            other = BoardPlayerGet(i);
            if (player->cur_chain_index == other->cur_chain_index && player->cur_space_index == other->cur_space_index) {
                sharing += 1;
                order += i < playerNo;
            }
        }
    }

    if (sameAsCurrent == TRUE) {
        if (sharing == 2) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsCurTbl2[order][0], space->coords.y, space->coords.z + mbPlayerOfsCurTbl2[order][1]);
        } else if (sharing == 3) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsCurTbl3[order][0], space->coords.y, space->coords.z + mbPlayerOfsCurTbl3[order][1]);
        } else {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsCurTbl1[order][0], space->coords.y, space->coords.z + mbPlayerOfsCurTbl1[order][1]);
        }
    } else {
        if (sharing == 0) {
            HuVecCopy3F(&mbPlayerPosFixTbl[playerNo], &space->coords);
        } else if (sharing == 2) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsTbl2[order][0], space->coords.y, space->coords.z + mbPlayerOfsTbl2[order][1]);
        } else if (sharing == 3) {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsTbl3[order][0], space->coords.y, space->coords.z + mbPlayerOfsTbl3[order][1]);
        } else {
            HuVecCopyXYZ(&mbPlayerPosFixTbl[playerNo], space->coords.x + mbPlayerOfsTbl1[order][0], space->coords.y, space->coords.z + mbPlayerOfsTbl1[order][1]);
        }
    }

    if (frames < 2) {
        HuVecCopy3F(&player->player_obj->coords, &mbPlayerPosFixTbl[playerNo]);
        return;
    }
    MBPlayerPosMoveCreate(&player->player_obj->coords, &mbPlayerPosFixTbl[playerNo], &player->player_obj->coords, frames);
}

// Whether the player has to hop to the next space because others stand in the way.
s32 MBPlayerJumpCheck(s32 playerNo) {
    Vec dir;
    GW_PLAYER *curPlayer;
    GW_PLAYER *player;
    SpaceData *space;
    f32 angle;
    s32 onNext;
    s32 onSame;
    s32 i;

    curPlayer = BoardPlayerGet(playerNo);
    onNext = 0;
    onSame = 0;

    for (i = 0; i < 4; i++) {
        if (i == playerNo) {
            continue;
        }
        player = BoardPlayerGet(i);
        onSame += curPlayer->cur_chain_index == player->cur_chain_index && curPlayer->cur_space_index == player->cur_space_index;
        onNext += curPlayer->next_chain_index == player->cur_chain_index && curPlayer->next_space_index == player->cur_space_index;
    }

    space = GetSpaceData(MBMasuLinkMasuIdGet(curPlayer->cur_chain_index, curPlayer->cur_space_index));
    HuVecSubtract(&dir, &GetSpaceData(MBMasuLinkMasuIdGet(curPlayer->next_chain_index, curPlayer->next_space_index))->coords, &space->coords);
    angle = MBVecAngleGet(&dir);
    if (onSame != 0) {
        if (mbMasuHopAngleTbl[onSame][0] < angle && angle <= mbMasuHopAngleTbl[onSame][1]) {
            return 1;
        }
    }
    if (onNext != 0) {
        if (mbMasuHopOfsTbl[onNext][0] < 0.0f) {
            angle -= 360.0f;
        }
        if (mbMasuHopOfsTbl[onNext][0] < angle && angle <= mbMasuHopOfsTbl[onNext][1]) {
            return 1;
        }
    }
    return 0;
}

// Stops the second song half a second later and lets the main music go on.
void MBSubSeqStopProc(void) {
    HuPrcSleep(30);
    if (mbSubMusId == -1) {
        HuSndMusResume(HuAudSeqId, 60);
        mbSubMusF = 0;
    }
    omDelPrcObj(NULL);
}

// Object: bobs the Goomba of the duel up and down.
void MBKettouKuriboObjMain(omObjData *obj) {
    mbBattleKuriboMdl->coords.y = sindf(obj->rot.x) * 3.0f;
    mbBattleKuriboUpperMdl->coords.y = sindf(obj->rot.x) * 3.0f;
    obj->rot.x += 10.0f;
}

// GOTO-REVIEW: the code for success stands behind the return of the other cases. Tried: that code inside the if, the failure code in both
// other branches, and a result variable that is tested afterwards.
s32 MBKettouExec(GW_PLAYER *player) {
    omObjData *obj;
    Process *process;
    s32 count;
    s32 i;

    HuSndMusPause(HuAudSeqId);
    mbSubMusId = HuAudSubSeqPlay(0x3D);
    mbBattleKuriboMdl = MBModelCreate(0xA, NULL);
    Hu3DModelScaleSet(mbBattleKuriboMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DMotionClear(mbBattleKuriboMdl->omObj1->model[0]);
    mbBattleKuriboMdl->flags |= 1;
    mbBattleKuriboUpperMdl = MBModelCreate(0x6D, NULL);
    Hu3DModelScaleSet(mbBattleKuriboUpperMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&mbBattleKuriboMdl->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbBattleKuriboUpperMdl->coords, &player->player_obj->coords);
    mbBattleKuriboMdl->velocity.x = 120.0f;
    mbBattleKuriboUpperMdl->velocity.x = 122.0f;
    while (mbBattleKuriboMdl->velocity.x > 30.0f) {
        HuPrcVSleep();
        mbBattleKuriboMdl->velocity.x -= 1.0f;
        mbBattleKuriboUpperMdl->velocity.x -= 1.0f;
    }
    obj = omAddObj(500, 0, 0, -1, MBKettouKuriboObjMain);
    obj->rot.x = 180.0f;
    HuAudFXPlay(0xE8);
    if (gPlayers[player->turn].coins != 0) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if ((mbBoardData.duelRivalMask >> i) & 1) {
                if (gPlayers[i].coins != 0) {
                    count++;
                }
            }
        }
        if (count == 0) {
            MBDlgWinExecY(6, 0x211, 0x88);
        } else {
            MBDlgWinExecY(6, 0x20F, 0x88);
            goto success;
        }
    } else {
        MBDlgWinExecY(6, 0x210, 0x88);
    }
    omDelObj(obj);
    while (mbBattleKuriboMdl->velocity.x <= 120.0f) {
        HuPrcVSleep();
        mbBattleKuriboMdl->velocity.x += 3.0f;
        mbBattleKuriboUpperMdl->velocity.x += 3.0f;
    }
    MBModelKill(mbBattleKuriboMdl);
    MBModelKill(mbBattleKuriboUpperMdl);
    HuSndMusFadeOut(mbSubMusId, 60);
    mbSubMusId = -1;
    mbSubMusF = 1;
    process = omAddPrcObj(MBSubSeqStopProc, 0, 0, 0);
    omPrcSetStatBit(process, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    return 0;

success:
    MBExitOvlDataSet(mbKettouOvlTbl[GwSystem.current_board_index], 0, 0, 1);
    GWMgUnlockSet(mbKettouMgUnlockTbl[GwSystem.current_board_index]);
    return 1;
}

// The battle space: decide the fee and collect it from everyone. Returns 0 if no battle game is played.
s32 sMBBattleExec(GW_PLAYER *player) {
    char str[16];
    GW_SYSTEM *system = &GwSystem;
    omObjData *obj;
    Process *process;
    s32 i;
    s32 rank;
    s32 phase;
    s32 richest;
    s32 coins;
    s32 total;
    s32 min;

    HuSndMusPause(HuAudSeqId);
    mbSubMusId = HuAudSubSeqPlay(0x3D);
    mbBattleKuriboMdl = MBModelCreate(0xA, NULL);
    Hu3DModelScaleSet(mbBattleKuriboMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DMotionClear(mbBattleKuriboMdl->omObj1->model[0]);
    mbBattleKuriboMdl->flags |= 1;
    mbBattleKuriboUpperMdl = MBModelCreate(0x6D, NULL);
    Hu3DModelScaleSet(mbBattleKuriboUpperMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&mbBattleKuriboMdl->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbBattleKuriboUpperMdl->coords, &player->player_obj->coords);
    mbBattleKuriboMdl->velocity.x = 120.0f;
    mbBattleKuriboUpperMdl->velocity.x = 122.0f;
    while (mbBattleKuriboMdl->velocity.x > 30.0f) {
        HuPrcVSleep();
        mbBattleKuriboMdl->velocity.x -= 1.0f;
        mbBattleKuriboUpperMdl->velocity.x -= 1.0f;
    }
    obj = omAddObj(500, 0, 0, -1, MBKettouKuriboObjMain);
    obj->rot.x = 180.0f;
    for (i = 0; i < 4; i++) {
        // Nobody has 10 coins: no battle.
        if (gPlayers[i].coins >= 10) {
            break;
        }
    }
    HuAudFXPlay(0xE8);
    if (i == 4) {
        MBDlgWinExecYAny(6, 0x23, 0x88);
        omDelObj(obj);
        while (mbBattleKuriboMdl->velocity.x <= 120.0f) {
            HuPrcVSleep();
            mbBattleKuriboMdl->velocity.x += 3.0f;
            mbBattleKuriboUpperMdl->velocity.x += 3.0f;
        }
        MBModelKill(mbBattleKuriboMdl);
        MBModelKill(mbBattleKuriboUpperMdl);
        HuSndMusFadeOut(mbSubMusId, 60);
        mbSubMusId = -1;
        mbSubMusF = 1;
        process = omAddPrcObj(MBSubSeqStopProc, 0, 0, 0);
        omPrcSetStatBit(process, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        return 0;
    }
    // How far the game is: the bets get higher.
    for (phase = 0; phase < 2; phase++) {
        if (system->current_turn >= mbBattlePhaseTurnTbl[system->current_game_length][phase] &&
            system->current_turn < mbBattlePhaseTurnTbl[system->current_game_length][phase + 1]) {
            break;
        }
    }
    // The bet also depends on the poorest player.
    coins = 999;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins < coins) {
            coins = gPlayers[i].coins;
        }
    }
    for (rank = 0; rank < 3; rank++) {
        if (coins < mbBattleCoinLimitTbl[rank]) {
            break;
        }
    }
    total = MBRand(100.0f);
    for (i = 0; i < 4; i++) {
        if (total < mbBattleChanceTbl[rank][phase * 4 + i]) {
            break;
        }
    }
    coins = mbBattleCoinTbl[i];
    sprintf(str, "%d", coins);
    MBDlgWinInsertCreateYAny(6, 0x20, str, NULL, NULL, NULL, NULL, 0x88);
    MBDlgWinPromptWaitAny();
    MBDlgWinClose();
    MBDlgWinKill();
    HuPrcVSleep();
    // Only the player who pays the most makes the sound of the coins.
    richest = -1;
    min = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins >= coins) {
            richest = i;
            break;
        }
        if (gPlayers[i].coins > min) {
            richest = i;
            min = gPlayers[i].coins;
        }
    }
    total = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins < coins) {
            total += gPlayers[i].coins;
            MBCoinChangeStatusCreate(i, -gPlayers[i].coins);
            if (i == richest) {
                MBCoinTakeCreateSound(i, -gPlayers[i].coins, 1);
            } else {
                MBCoinTakeCreateSound(i, -gPlayers[i].coins, 0);
            }
        } else {
            total += coins;
            MBCoinChangeStatusCreate(i, -coins);
            if (i == richest) {
                MBCoinTakeCreateSound(i, -coins, 1);
            } else {
                MBCoinTakeCreateSound(i, -coins, 0);
            }
        }
    }
    HuPrcSleep(30);
    sprintf(str, "%d", total);
    if (total < coins * 4) {
        MBDlgWinInsertCreateYAny(6, 0x22, str, NULL, NULL, NULL, NULL, 0x88);
        MBDlgWinPromptWaitAny();
    } else {
        MBDlgWinInsertCreateYAny(6, 0x21, str, NULL, NULL, NULL, NULL, 0x88);
    }
    MBDlgWinPromptWaitAny();
    MBDlgWinClose();
    MBDlgWinKill();
    mbBattleCoins = total;
    return 1;
}

// Gives every player the coins won in the battle, with sound for the winner.
void sMBCoinPrizeExec(void) {
    s32 maxCoin;
    s32 maxPlayer;
    s32 i;

    maxPlayer = -1;
    maxCoin = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (maxCoin < gPlayers[i].coins_mg_bonus) {
            maxPlayer = i;
            maxCoin = gPlayers[i].coins_mg_bonus;
        }
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].coins_mg_bonus != 0) {
            MBCoinChangeStatusCreate(i, gPlayers[i].coins_mg_bonus);
            if (maxPlayer == i) {
                MBCoinTakeCreateSound(i, gPlayers[i].coins_mg_bonus, 1);
            } else {
                MBCoinTakeCreateSound(i, gPlayers[i].coins_mg_bonus, 0);    
            }            
        }
    }
    HuPrcSleep(30);
}

// Gives the hidden blocks for the coins and the star new spaces.
void MBBlockMasuUpdate(void) {
    s32 i;

    if (_CheckFlag(FLAG_STADIUM) == 0 && _CheckFlag(FLAG_BONUS_STARS) != 0) {
        while (coinBlockSpaceIndex == -1 || coinBlockSpaceIndex == starBlockSpaceIndex) {
            coinBlockSpaceIndex = MBMasuKakusiBlockGet(mbCoinBlockNo);
            mbCoinBlockNo += 1;
            for (i = 0; i < ARRAY_COUNT(prevCoinBlockSpaceIndexes); i++) {
                if (coinBlockSpaceIndex == prevCoinBlockSpaceIndexes[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(prevCoinBlockSpaceIndexes)) {
                coinBlockSpaceIndex = -1;
            }
        }
        while (starBlockSpaceIndex == -1 || coinBlockSpaceIndex == starBlockSpaceIndex) {
            starBlockSpaceIndex = MBMasuKakusiBlockGet(mbStarBlockNo);
            mbStarBlockNo += 1;
            for (i = 0; i < ARRAY_COUNT(prevStarBlockSpaceIndexes); i++) {
                if (starBlockSpaceIndex == prevStarBlockSpaceIndexes[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(prevStarBlockSpaceIndexes)) {
                starBlockSpaceIndex = -1;
            }
        }
    }
}

// Show the button help windows at the bottom of the board screen. The Mini-Game Stadium has no items, so their window is left out there.
void MBHelpBoardCreate(void) {
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        if (mbHelpBoardWin == NULL) {
            mbHelpBoardWin = MBHelpWinCreate(2, 0xA0, 1);
        }
        if (mbHelpBoardItemWin == NULL) {
            mbHelpBoardItemWin = MBHelpWinCreate(0xD, 0xAE, 1);
        }
    } else {
        if (mbHelpBoardWin == NULL) {
            mbHelpBoardWin = MBHelpWinCreate(2, 0xAE, 1);
        }
    }
    if (mbHelpBoardMapScrollWin == NULL) {
        mbHelpBoardMapScrollWin = MBHelpWinCreate(3, 0xBC, 1);
    }
    if (mbHelpBoardMapOverheadWin == NULL) {
        mbHelpBoardMapOverheadWin = MBHelpWinCreate(0xB, 0xCA, 1);
    }
}

// Closes the button help windows at the bottom of the board screen.
void MBHelpBoardKill(void) {
    if (mbHelpBoardWin != NULL) {
        MBHelpWinKill(mbHelpBoardWin);
        mbHelpBoardWin = NULL;
    }
    if (mbHelpBoardItemWin != NULL) {
        MBHelpWinKill(mbHelpBoardItemWin);
        mbHelpBoardItemWin = NULL;
    }
    if (mbHelpBoardMapScrollWin != NULL) {
        MBHelpWinKill(mbHelpBoardMapScrollWin);
        mbHelpBoardMapScrollWin = NULL;
    }
    if (mbHelpBoardMapOverheadWin != NULL) {
        MBHelpWinKill(mbHelpBoardMapOverheadWin);
        mbHelpBoardMapOverheadWin = NULL;
    }
}

// Makes the turn continue with the dice roll when the board comes back, and closes the help windows. For the Warp Block.
void MBGameModeWarpSet(void) {
    mbGameMode = MB_MODE_DICE;
    mbExitWipeType = WIPE_SHAPE22;
    MBHelpBoardKill();
}

// Leaves the board for the star scene of the Magic Lamp, after which the player rolls the dice.
void MBGameModeMajinLampSet(void) {
    mbGameMode = MB_MODE_LAMP;
    MBHelpBoardKill();
    MBExitOvlSet(OVL_MAGIC_LAMP, 0, 0);
}

// GOTO-REVIEW: the turn continues after an overlay was loaded: each saved step jumps into the middle of nested loops
// and ifs, which no loop or if can do. The other way in C is one switch around the whole turn with its cases inside the
// loops. That doesn't fit: the start of a turn (states 0 and 1) would have to be a case too, but the ROM's jump table
// starts at 2 and its default is the code after the start. Steps 7, 12, 13 and 14 are inside a switch of their own.
void MBMain(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process = HuPrcCurrentGet();
    Process *child;
    GW_PLAYER *player;
    SpaceData *space;
    Vec rot;
    s16 size[2];
    s16 size2[2];
    s16 spaceIdx;
    s16 win;
    s16 chainSave;
    s16 spaceSave;
    s16 turns;
    s16 mask;
    s32 i;
    s32 count;
    s32 mult;
    s32 won;
    s32 lost;

    while (TRUE) {
        if ((mbGameMode == MB_MODE_TURN || mbGameMode == MB_MODE_TURN_AGAIN) && system->current_player_index == 0) {
            for (i = 0; i < 4; i++) {
                BoardPlayerGet(i)->player_space_color = 0;
            }
            if (system->total_turns >= 0) {
                turns = system->total_turns - system->current_turn + 1;
                if (turns < 6) {
                    if (turns > 0 && _CheckFlag(FLAG_STADIUM) == 0) {
                        // In the last five turns blue and red spaces count double.
                        _SetFlag(FLAG_LAST_TURNS);
                    }
                }
            }
            // A board that was just loaded from the save doesn't have to be saved again.
            if (_CheckFlag(FLAG_BOARD_LOADED) == 0) {
                switch (system->save_mode[0]) {
                    case 1:
                        system->save_mode[0] = 2;
                    case 0:
                        _SetFlag(FLAG_BOARD_SAVED);
                        _SetFlag(FLAG_BOARD_SAVE_EXISTS);
                        HuWinMesMaxSizeGet(1, size, 0x66D);
                        win = HuWinCreate(0, 0, size[0], size[1], 0, WIN_CREATE_CENTER);
                        HuWinBGTPLvlSet(win, 0);
                        HuWinMesSet(win, 0x66D, -1, -1);
                        HuWinMesSpeedSet(win, 0);
                        while (HuWinStatGet(win) != 0) {
                            HuPrcVSleep();
                        }
                        SLSaveAll();
                        HuWinKill(win);
                        HuWinMesMaxSizeGet(1, size, 0x66E);
                        win = HuWinCreate(0, 0, size[0], size[1], 0, WIN_CREATE_CENTER);
                        HuWinBGTPLvlSet(win, 0);
                        HuWinMesSet(win, 0x66E, -1, -1);
                        HuWinMesSpeedSet(win, 0);
                        MBWinAnyInputWait(win);
                        HuWinKill(win);
                        break;
                }
            }
            _ClearFlag(FLAG_BOARD_LOADED);
            mbTurnVoiceOffF = 0;
            mbMasuEventRet = MBMasuEventCall(-2, 7);
        }
        mbTurnVoiceOffF = 1;
        for (i = 0; i < 4; i++) {
            player = BoardPlayerGet(i);
            MBStatusColorSet(i, player->player_space_color);
            if (player->unk_18 != 0) {
                MBPlayerMotionSet(i, 4, 2);
            }
            MBPlayerPosFixSet(i, 1);
            if (system->current_board_index == 5) {
                MBStatusShowAll();
            }
        }
        MBBlockMasuUpdate();
        player = BoardPlayerGet(system->current_player_index);
        if (system->current_player_index == 4) {
            player->flags |= 1;
        }
        spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        space = GetSpaceData(spaceIdx);
        // Back from another overlay: jump to where the turn was left.
        if (mbGameMode != MB_MODE_TURN && mbGameMode != MB_MODE_TURN_AGAIN) {
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            if (gPlayers[system->current_player_index].turn_status == 0) {
                mbItemBtnF = 1;
            }
            switch (mbGameMode) {
                case MB_MODE_LAMP:
                    mbGameMode = MB_MODE_DICE;
                    MBItemMajinLampStarExec();
                    MBVecForwardSet(&rot);
                    MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
                    HuPrcSleep(8);
                case MB_MODE_DICE:
                    goto step10;
                case MB_MODE_PASS:
                    goto step2;
                case MB_MODE_PASS2:
                    goto step3;
                case MB_MODE_STOP:
                    goto step4;
                case MB_MODE_STOP2:
                    goto step5;
                case MB_MODE_KOOPA:
                    goto step7;
                case MB_MODE_LANDED:
                    goto step8;
                case MB_MODE_DUEL:
                    goto step9;
                case MB_MODE_CHANCE_TIME:
                    goto step12;
                case MB_MODE_ITEM_MG:
                    goto step13;
                case MB_MODE_BATTLE:
                    goto step14;
                case MB_MODE_6:
                    break;
            }
        } else {
            MBMasuEventCall(-4, 7);
            MBCameraZoomSet(mbCameraZoomKeep);
            Hu3DMotionClear(BoardPlayerGet(0)->player_obj->omObj1->model[0]);
            Hu3DMotionClear(BoardPlayerGet(1)->player_obj->omObj1->model[0]);
            Hu3DMotionClear(BoardPlayerGet(2)->player_obj->omObj1->model[0]);
            Hu3DMotionClear(BoardPlayerGet(3)->player_obj->omObj1->model[0]);
            MBPlayerMotionSet(-1, -1, 2);
            MBCameraFocusModeSet(1);
            if (system->current_player_index == 4) {
                MBKSuitMasuPut();
            }
            HuPrcChildLink(process, MBScissorWipeIn());
            HuPrcChildWatch();
        }
        HuPrcSleep(4);
        if (system->current_player_index == 4) {
            MBPlayerVibrate(0, 3);
            MBPlayerVibrate(1, 3);
            MBPlayerVibrate(2, 3);
            MBPlayerVibrate(3, 3);
        } else {
            MBPlayerVibrate(-1, 3);
        }
        HuPrcChildLink(process, MBTelopCreate(system->current_player_index));
        HuPrcChildWatch();
        if (system->current_player_index == 4) {
            mbItemBtnF = 0;
            MBKoopaTurnStartExec();
        }
        MBMasuEventCall(-5, 7);
    step10:
        MBHelpBoardCreate();
        mbCameraZoomKeep = 1.3f;
        HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
        child = MBDiceRollCreate(system->current_player_index);
        HuPrcChildWatch();
        HuPrcSleep(1);
        if (system->current_player_index != 4) {
            mbCameraBtnF = 1;
            mbItemBtnF = 1;
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                mbItemUseBtnF = 1;
                mbComItemDecideF = 1;
            }
        }
        HuPrcChildLink(process, child);
        HuPrcChildWatch();
        MBHelpBoardKill();
        mbCameraBtnF = 0;
        mbItemUseBtnF = 0;
        mbDiceMoveNum = MBDiceValGet(system->current_player_index);
        MBPlayerMotionSet(-1, 0, 2);
        // One pass for each space that the player walks.
        while (mbDiceMoveNum != 0) {
            chainSave = player->cur_chain_index;
            spaceSave = player->cur_space_index;
            player->cur_chain_index = player->next_chain_index;
            player->cur_space_index = player->next_space_index;
            for (i = 0; i < 4; i++) {
                MBPlayerPosFixSet(i, 10);
            }
            player->cur_chain_index = chainSave;
            player->cur_space_index = spaceSave;
            spaceIdx = MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index);
            space = GetSpaceData(spaceIdx);
            // Jump to the next space instead of walking.
            if (((u16)space->attr & 0x8000) ||
                MBPlayerJumpCheck(system->current_player_index) != 0) {
                CharFXPlayPlayer(0x42, system->current_player_index);
                MBPlayerMotionSet(-1, 2, 0);
                player->player_obj->velocity.y = 4.0f;
                player->player_obj->velocity.z = -0.5f;
                MBPlayerPosMoveSet(system->current_player_index, 15);
            } else {
                if (player->player_obj->motionNo != 0) {
                    MBPlayerMotionSet(-1, 0, 2);
                }
                MBPlayerPosMoveSet(system->current_player_index, 10);
            }
            player->cur_chain_index = player->next_chain_index;
            player->cur_space_index = player->next_space_index;
            player->next_space_index++;
            spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
            space = GetSpaceData(spaceIdx);
            MBMasuCurSet(spaceIdx);
            switch (space->space_type) {
                case SPACE_BLUE:
                case SPACE_RED:
                case SPACE_HAPPENING:
                case SPACE_CHANCE_TIME:
                case SPACE_ITEM:
                case SPACE_BANK:
                case SPACE_BATTLE:
                case SPACE_BOWSER:
                    MBDiceNumberDec(system->current_player_index);
                    mbDiceMoveNum--;
                    MBMasuPopStart(spaceIdx);
                    break;
            }
            if (mbDiceMoveNum != 0) {
                switch (space->space_type) {
                    case SPACE_STAR:
                        if (system->current_player_index != 4) {
                            HuAudFXPlay(0x341);
                        } else {
                            HuAudFXPlay(0x315);
                        }
                        break;
                    case SPACE_GAME_GUY:
                        if (mbBoardData.starModeF != 0) {
                            HuAudFXPlay(0x341);
                        } else {
                            HuAudFXPlay(0x315);
                        }
                        break;
                    case SPACE_BLUE:
                    case SPACE_RED:
                    case SPACE_HAPPENING:
                    case SPACE_CHANCE_TIME:
                    case SPACE_ITEM:
                    case SPACE_BANK:
                    case SPACE_BATTLE:
                    case SPACE_BOWSER:
                        HuAudFXPlay(0x315);
                        break;
                }
            } else {
                sMBMasuStopSoundPlay(space->space_type);
            }
            MBItemKSuitWalkExec();
            if (system->current_player_index == 4) {
                MBKoopaWalkExec();
            }
            mbMasuEventRet = MBMasuEventCall(spaceIdx, 1);
            if (mbExitReq >= 0) {
                mbGameMode = MB_MODE_PASS;
                HuPrcSleep(-1);
            step2:
                if (mbMasuEventRet & 1) {
                    mbMasuEventRet = MBMasuEventCall(MBMasuCurGet(), 2);
                    if (mbExitReq >= 0) {
                        mbGameMode = MB_MODE_PASS2;
                        HuPrcSleep(-1);
                    }
                }
            step3:
                if (mbMasuEventRet & 2) {
                    mbDiceMoveNum = 0;
                } else {
                    MBDiceNumberDisp(system->current_player_index);
                    HuPrcSleep(10);
                }
            }
        }
        mbCameraZoomKeep = 1.0f;
        MBPlayerMotionSet(-1, -1, 2);
        spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        space = GetSpaceData(spaceIdx);
        switch (space->space_type) {
            case SPACE_HAPPENING:
                MBPlayerVibrate(-1, 2);
                player->happening_spaces_landed_on++;
                break;
            case SPACE_RED:
                MBPlayerVibrate(-1, 1);
                player->red_spaces_landed_on++;
                break;
            case SPACE_BLUE:
                player->blue_spaces_landed_on++;
                break;
            case SPACE_CHANCE_TIME:
                MBPlayerVibrate(-1, 4);
                player->chance_spaces_landed_on++;
                break;
            case SPACE_BOWSER:
                MBPlayerVibrate(-1, 2);
                player->bowser_spaces_landed_on++;
                break;
            case SPACE_BATTLE:
                MBPlayerVibrate(0, 2);
                MBPlayerVibrate(1, 2);
                MBPlayerVibrate(2, 2);
                MBPlayerVibrate(3, 2);
                player->battle_spaces_landed_on++;
                break;
            case SPACE_ITEM:
                MBPlayerVibrate(-1, 2);
                player->item_spaces_landed_on++;
                break;
            case SPACE_BANK:
                player->bank_spaces_landed_on++;
                break;
        }
        mbGameMode = MB_MODE_STOP;
        mbMasuEventRet = MBMasuEventCall(spaceIdx, 3);
        if (mbExitReq >= 0) {
            HuPrcSleep(-1);
        step4:
            if (mbMasuEventRet & 1) {
                mbMasuEventRet = MBMasuEventCall(MBMasuCurGet(), 4);
                if (mbExitReq >= 0) {
                    mbGameMode = MB_MODE_STOP2;
                    HuPrcSleep(-1);
                }
            }
        step5:
            HuPrcSleep(30);
        }
        MBVecForwardSet(&rot);
        MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
        spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        space = GetSpaceData(spaceIdx);
        if (system->current_player_index == 4) {
            HuPrcSleep(8);
            MBKoopaTurnEndExec();
        } else {
            // A hidden block with a star.
            if (starBlockSpaceIndex == spaceIdx || mbStarBlockF != 0) {
                kakusiMasuStar++;
                MBBackAnimOff();
                MBPlayerVibrate(-1, 4);
                HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
                child = MBKakusiStarCreate(system->current_player_index);
                MBHitBlockWaitSet();
                HuWinMesMaxSizeGet(1, size, 0x20C);
                win = HuWinPortraitCreate(-1, 160 - size[0] / 2, 150, size[0], size[1], 0);
                HuWinMesSet(win, 0x20C, -1, -1);
                HuWinPortraitOpen(win);
                HuWinInputLockSet(win, 1);
                HuPrcChildWatch();
                HuWinInputLockSet(win, 0);
                MBWinInputWait(win, player->turn);
                HuWinPortraitClose(win, 0);
                HuWinKill(win);
                MBHitBlockWaitReset();
                while (MBHitBlockWaitGet() == 0) {
                    HuPrcVSleep();
                }
                HuWinMesMaxSizeGet(1, size, 0x20D);
                win = HuWinPortraitCreate(-1, 160 - size[0] / 2, 150, size[0], size[1], 0);
                HuWinMesSet(win, 0x20D, -1, -1);
                HuWinPortraitOpen(win);
                MBWinInputWait(win, player->turn);
                HuWinPortraitClose(win, 0);
                HuWinKill(win);
                MBHitBlockWaitReset();
                HuPrcChildLink(process, child);
                HuPrcChildWatch();
                HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
                HuPrcChildWatch();
                HuPrcSleep(1);
                prevStarBlockSpaceIndexes[prevStarBlockNum++] = starBlockSpaceIndex;
                prevStarBlockNum %= 10;
                starBlockSpaceIndex = -1;
                MBBlockMasuUpdate();
                MBBackAnimOn();
            }
            // A hidden block with coins.
            if (coinBlockSpaceIndex == spaceIdx || mbCoinBlockF != 0) {
                kakusiMasuCoin++;
                MBBackAnimOff();
                MBPlayerVibrate(-1, 4);
                HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
                child = MBKakusiCoinCreate(system->current_player_index);
                MBHitBlockWaitSet();
                HuWinMesMaxSizeGet(1, size2, 0x20C);
                win = HuWinPortraitCreate(-1, 160 - size2[0] / 2, 150, size2[0], size2[1], 0);
                HuWinMesSet(win, 0x20C, -1, -1);
                HuWinPortraitOpen(win);
                HuWinInputLockSet(win, 1);
                HuPrcChildWatch();
                HuWinInputLockSet(win, 0);
                MBWinInputWait(win, player->turn);
                HuWinPortraitClose(win, 0);
                HuWinKill(win);
                MBHitBlockWaitReset();
                while (MBHitBlockWaitGet() == 0) {
                    HuPrcVSleep();
                }
                HuPrcChildLink(process, child);
                HuPrcChildWatch();
                HuWinMesMaxSizeGet(1, size2, 0x20E);
                win = HuWinPortraitCreate(-1, 160 - size2[0] / 2, 150, size2[0], size2[1], 0);
                HuWinMesSet(win, 0x20E, -1, -1);
                HuWinPortraitOpen(win);
                MBWinInputWait(win, player->turn);
                HuWinPortraitClose(win, 0);
                HuWinKill(win);
                HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
                HuPrcChildWatch();
                HuPrcSleep(1);
                prevCoinBlockSpaceIndexes[prevCoinBlockNum++] = coinBlockSpaceIndex;
                prevCoinBlockNum %= 10;
                coinBlockSpaceIndex = -1;
                MBBlockMasuUpdate();
                MBBackAnimOn();
            }
            // In the last five turns the player duels with those on the same space.
            if (system->total_turns - system->current_turn < 5 && _CheckFlag(FLAG_STADIUM) == 0) {
                mask = 0;
                for (i = 0; i < 4; i++) {
                    if (i != player->turn &&
                        spaceIdx == MBMasuLinkMasuIdGet(BoardPlayerGet(i)->cur_chain_index, BoardPlayerGet(i)->cur_space_index)) {
                        mask |= 1 << i;
                        MBPlayerVibrate(i, 3);
                    }
                }
                if (mask != 0) {
                    mbBoardData.duelRivalMask = mask;
                    mbBoardData.duelPlayerMask = 1 << player->turn;
                    MBPlayerVibrate(player->turn, 3);
                    MBBackAnimOff();
                    if (MBKettouExec(player) == 0) {
                        MBBackAnimOn();
                    } else {
                        mbGameMode = MB_MODE_DUEL;
                        mbExitWipeType = WIPE_SHAPE22;
                        HuPrcSleep(-1);
                    }
                }
            }
        step9:
            MBPlayerMasuColorSet(-1, space->space_type);
            MBStatusColorSet(system->current_player_index, player->player_space_color);
            switch (space->space_type) {
                case SPACE_BLUE:
                    if (_CheckFlag(FLAG_STADIUM) != 0) {
                        HuPrcSleep(20);
                    } else {
                        mult = (_CheckFlag(FLAG_LAST_TURNS) != 0) ? 2 : 1;
                        won = mult * 3;
                        MBCoinChangeCreate(system->current_player_index, won);
                        MBCoinTakeCreate(system->current_player_index, won);
                        HuPrcSleep(30);
                    }
                    break;
                case SPACE_RED:
                    if (_CheckFlag(FLAG_STADIUM) != 0) {
                        HuPrcSleep(20);
                    } else {
                        mult = (_CheckFlag(FLAG_LAST_TURNS) != 0) ? 2 : 1;
                        lost = -(mult * 3);
                        MBCoinChangeCreate(system->current_player_index, lost);
                        MBCoinTakeCreate(system->current_player_index, lost);
                        HuPrcSleep(30);
                    }
                    break;
                case SPACE_CHANCE_TIME:
                    mbGameMode = MB_MODE_CHANCE_TIME;
                    for (i = 0; i < 4; i++) {
                        BoardPlayerGet(i)->group = i != GetCurrentPlayerIndex();
                    }
                    MBExitOvlDataSet(OVL_CHANCE_TIME, 0, WIPE_MASK25, 1);
                    HuPrcSleep(-1);
                step12:
                    HuPrcSleep(30);
                    break;
                case SPACE_ITEM:
                    mbItemBtnF = 0;
                    HuPrcSleep(8);
                    if (system->current_turn == system->total_turns) {
                        MBDlgResultWinExec(0x1ED);
                    } else if (gPlayers[system->current_player_index].item != ITEM_NONE) {
                        MBDlgResultWinExec(0x1EC);
                    } else {
                        system->chosenMinigameIndex = mbKettouMgTbl[system->current_board_index];
                        mbGameMode = MB_MODE_ITEM_MG;
                        mbExitReq = MB_EXIT_MG;
                        mbExitMusFadeF = 1;
                        mbExitWipeType = WIPE_SHAPE21;
                        mbMgNumItem++;
                        HuPrcSleep(-1);
                    step13:
                        // The item minigame leaves the item that was won in place of the coins.
                        gPlayers[system->current_player_index].item = gPlayers[system->current_player_index].coins_mg_bonus;
                        if (gPlayers[system->current_player_index].item == ITEM_BOWSER_BOMB) {
                            MBItemKoopaBombGetExec();
                        }
                    }
                    break;
                case SPACE_BATTLE:
                    if (sMBBattleExec(player) != 0) {
                        mbItemBtnF = 0;
                        HuPrcChildLink(process, MBMgCallBattleCreate(system->current_player_index));
                        HuPrcChildWatch();
                        mbGameMode = MB_MODE_BATTLE;
                        mbExitReq = MB_EXIT_MG;
                        mbExitMusFadeF = 1;
                        mbExitWipeType = WIPE_SHAPE22;
                        mbMgNumBattle++;
                        HuPrcSleep(-1);
                    step14:
                        sMBCoinPrizeExec();
                    }
                    break;
                case SPACE_BOWSER:
                    mbGameMode = MB_MODE_KOOPA;
                    MBExitOvlDataSet(OVL_KOOPA_EVENT, 0, WIPE_MASK23, 1);
                    HuPrcSleep(-1);
                step7:
                    HuPrcSleep(30);
                    break;
            }
            mbGameMode = MB_MODE_LANDED;
            mbMasuEventRet = MBMasuEventCall(spaceIdx, 5);
            if (mbExitReq >= 0) {
                HuPrcSleep(-1);
            step8:
                HuPrcSleep(30);
            }
        }
        mbItemBtnF = 0;
        // All players had their turn: play the minigame of the turn.
        if (system->current_player_index >= 3 && MBItemKoopaBombCheck() == 0) {
            if (system->current_board_index == 2) {
                chainSave = system->current_player_index;
                system->current_player_index = 3;
                MBMasuEventCall(-3, 7);
                system->current_player_index = chainSave;
            }
            MBBackAnimOff();
            mbTurnVoiceOffF = 0;
            HuPrcChildLink(process, MBMgCallCreate());
            HuPrcChildWatch();
            if (system->chosenMinigameIndex >= 0) {
                mbGameMode = MB_MODE_TURN;
                if (system->total_turns >= 0 && system->current_turn >= system->total_turns) {
                    mbExitReq = MB_EXIT_GAME_OVER | MB_EXIT_MG | MB_EXIT_TURN;
                } else {
                    mbExitReq = MB_EXIT_MG | MB_EXIT_TURN;
                }
                mbExitMusFadeF = 1;
                mbExitWipeType = WIPE_SHAPE20;
                i = 0; // number of players that landed on a blue space
                for (count = 0; count < 4; count++) {
                    i += MBStatusColorGet(count) == 1;
                }
                switch (i) {
                    case 0:
                    case 4:
                        mbMgNum4P++;
                        break;
                    case 1:
                    case 3:
                        mbMgNum1vs3++;
                        break;
                    case 2:
                        mbMgNum2vs2++;
                        break;
                }
                HuPrcSleep(-1);
            }
        }
        if (MBLast5Check() != 0) {
            mbGameMode = MB_MODE_TURN;
            mbExitReq = MB_EXIT_TURN;
            HuPrcSleep(-1);
        }
        HuPrcSleep(4);
        HuPrcChildLink(process, MBScissorWipeOut());
        HuPrcChildWatch();
        if (system->current_player_index == 4) {
            MBKSuitKill();
        }
        MBNextPlayerTurn();
        if (GwSystem.current_player_index == 4) {
            for (i = 0; i < 4; i++) {
                MBPlayerModelKill(i);
            }
            MBCameraFocusModeSet(3);
            HuPrcSleep(5);
            for (i = 0; i < 4; i++) {
                MBPlayerModelNoMotCreate(i);
                player = BoardPlayerGet(i);
                MBModelTempAllocFree(player->player_obj);
                player->player_obj->flags |= 2;
                spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
                MBPlayerPosMasuSet(i, spaceIdx);
                MBPlayerForwardSet(i);
            }
            HuPrcVSleep();
            MBKSuitCreate();
            MBKSuitMasuPut();
            MBCameraFocusModeSet(1);
            HuPrcVSleep();
            PlayMusic(60);
        } else {
            for (i = 0; i < 4; i++) {
                MBPlayerForwardSet(i);
                MBMotionSet(BoardPlayerGet(i)->player_obj, -1, 2);
            }
            HuPrcVSleep();
        }
        MBCameraViewSnap(NULL);
        mbGameMode = MB_MODE_TURN_AGAIN;
    }
}

// Let the player look around the map, then leave the board.
void MBMapViewExitProc(void) {
    HuPrcVSleep();
    MBMapScrollExec(gPlayers[GwSystem.current_player_index].port);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Watch the buttons for the pause menu and the other controls usable during a turn.
void sMBPadProc(void) {
    Vec2f pos;
    s32 curPlayerNo;
    s32 i;
    s32 padNo;

    while (1) {
        HuPrcVSleep();
        if (WipeStatGet() != 0) {
            continue;
        }
        if (mbItemBtnF == 0) {
            continue;
        }
        if (WipeState == 3) {
            continue;
        }
        curPlayerNo = GetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if ((ContBtnDown[i] & START_BUTTON) && gPlayers[GwSystem.current_player_index].turn_status == 0) {
                MBDiceSoundStop(curPlayerNo);
                MBCameraPos2DGet(&pos);
                MBCameraPos2DSet(&pos);
                MBPauseCreate(i);
                MBDiceSoundResume(curPlayerNo);
                break;
            }
            if (MBPlayerComCheck(i) == 0) {
                padNo = gPlayers[i].port;
                if (i == curPlayerNo) {
                    if (mbItemUseBtnF != 0 && (ContBtnDown[padNo] & B_BUTTON)) {
                        MBDiceSoundStop(i);
                        MBItemSelExec(i);
                        MBDiceSoundResume(i);
                        break;
                    }
                    if (mbBranchHelpF != 0 && (ContBtnDown[padNo] & B_BUTTON)) {
                        MBDiceSoundStop(curPlayerNo);
                        MBItemViewExec(curPlayerNo);
                        MBDiceSoundResume(curPlayerNo);
                        break;
                    }
                    if (mbCameraBtnF != 0 && (ContBtnDown[padNo] & R_TRIG)) {
                        MBDiceSoundStop(curPlayerNo);
                        MBMapScrollExec(padNo);
                        MBDiceSoundResume(curPlayerNo);
                        break;
                    }
                    if (mbCameraBtnF != 0 && (ContBtnDown[padNo] & Z_TRIG)) {
                        MBDiceSoundStop(curPlayerNo);
                        MBMapFullExec(padNo);
                        MBDiceSoundResume(curPlayerNo);
                        break;
                    }
                }
            } else if (mbItemUseBtnF != 0 && mbComItemDecideF != 0) {
                if (i == curPlayerNo) {
                    if (MBComItemDecide() == 0) {
                        mbComItemDecideF = 0;
                    } else {
                        MBDiceSoundStop(curPlayerNo);
                        MBItemSelExec(curPlayerNo);
                        MBDiceSoundResume(curPlayerNo);
                    }
                }
            }
        }
    }
}

// Entry point: set the board up and start the loop.
void MBStart(u32 startNo) {
    GW_PLAYER *player;
    Process *process;
    s16 spaceNo;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        spaceNo = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        MBPlayerPosMasuSet(i, spaceNo);
    }
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    Hu3DBackClearSet(1);

    // 0 plays the board, 1 only shows the map, 2 shows the board without the status boxes.
    switch (startNo) {
        case 0:
            switch (mbGameMode) {
                case MB_MODE_TURN:
                case MB_MODE_TURN_AGAIN:
                    InitFadeIn(WIPE_FADE, 0);
                    MBScissorClosedSet();
                    break;
                default:
                    if (mbReturnWipeType != -1) {
                        if (mbReturnWipeType == WIPE_SHAPE1E) {
                            WipeColorSet(0xFF, 0xFF, 0xFF);
                        } else {
                            WipeColorSet(0, 0, 0);
                        }
                        InitFadeIn(mbReturnWipeType, 16);
                        mbReturnWipeType = -1;
                        MBPlayerVibrate(0, 0);
                        MBPlayerVibrate(1, 0);
                        MBPlayerVibrate(2, 0);
                        MBPlayerVibrate(3, 0);
                    } else {
                        InitFadeIn(WIPE_LAST, 16);
                    }
                    MBCameraZoomSet(mbCameraZoomKeep);
                    MBScissorFullSet();
                    break;
            }
            MBCameraPos3DSet(&gPlayers[GwSystem.current_player_index].player_obj->coords);
            omAddPrcObj(MBMain, 0xEFFF, 0x2000, 0);
            omAddPrcObj(sMBExitProc, 0x1005, 0, 0);
            process = omAddPrcObj(sMBPadProc, 0x1005, 0, 0);
            omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
            mbCameraBtnF = 0;
            mbItemBtnF = 0;
            mbItemUseBtnF = 0;
            mbBranchHelpF = 0;
            omAddPrcObj(sMBCameraFocusProc, 0x1005, 0, 0);
            MBCameraFocusModeSet(1);
            if (HuSndMusVolGet(HuAudSeqId) < 0x7F) {
                MBMusicFadeUp();
            }
            break;
        case 1:
            MBCameraPos3DSet(&gPlayers[GwSystem.current_player_index].player_obj->coords);
            for (i = 0; i < 4; i++) {
                MBStatusColorSet(i, BoardPlayerGet(i)->player_space_color);
            }
            omAddPrcObj(sMBExitProc, 0x1005, 0, 0);
            process = omAddPrcObj(MBMapViewExitProc, 0x1005, 0, 0);
            omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
            mbCameraBtnF = 1;
            break;
        case 2:
            MBStatusHideAll();
            MBCameraFocusModeSet(0);
            break;
    }
}

// Run every entry of an overlay's event table that matches the event number.
void ovlEventCall(OvlEntrypoint *table, s16 event) {
    OvlEntrypoint *entry = table;

    for (; entry->index >= 0; entry++) {
        if (entry->index == event) {
            entry->fn();
        }
    }
}

// Ask to leave the board with exit flag 0x40 and have the board loaded again.
void MBExitReloadSet(s16 wipeType) {
    mbOvlBoardF = 1;
    mbExitReq = MB_EXIT_RELOAD;
    mbExitWipeType = wipeType;
    mbExitMusFadeF = 0;
}

// Set the kind of fade used when the board next fades in.
void MBExitWipeSet(s32 value) {
    mbReturnWipeType = value;
}

// Ask to leave the board for another overlay.
void MBExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF) {
    mbExitOvlId = ovlId;
    mbExitOvlEvent = event;
    mbExitReq = MB_EXIT_OVL;
    mbExitWipeType = wipeType;
    mbExitMusFadeF = fadeF;
}

// Ask to leave the board and call another overlay, with a wipe of the given kind.
void MBExitOvlSet(s32 ovlId, s16 event, s16 wipeType) {
    MBExitOvlDataSet(ovlId, event, wipeType, 0);
}

// Let the board's exit process leave even with no exit flag set. The argument is not used.
void MBExitReqSet(s32 unused) {
    omSysExitReq = 1;
}

// Asks to leave the board for good, with the given wipe and music fade.
void MBExitEndSet(s16 wipeType, s16 fadeF) {
    mbExitReq = MB_EXIT_END;
    mbExitWipeType = wipeType;
    mbExitMusFadeF = fadeF;
    MBOvlBoardEnd();
}

// Return the exit flags, -1 while no exit has been asked for.
s16 MBExitTypeGet(void) {
    return mbExitReq;
}

// Reload the background tiles and jump the camera to pos (the current player if NULL).
void MBCameraViewSnap(Vec *pos) {
    f32 div;
    f32 speed;

    MBBackDecodeStop();
    MBBackDecodeStart();
    speed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    div = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();

    if (pos == NULL) {
        pos = &BoardPlayerGet(CUR_PLAYER)->player_obj->coords;
    }

    MBCameraPos3DSet(pos);
    HuPrcVSleep();
    MBCameraScrollDivSet(div);
    MBCameraSpeedSet(speed);
}

// Rumble a player's controller with one of six preset patterns.
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength) {
    if (playerIndex == CUR_PLAYER) {
        playerIndex = GetCurrentPlayerIndex();
    }
    if (playerIndex != 4) {
        switch (vibrationStrength) {
            case 0:
                omVibrate(playerIndex, 5, 0, 5);
                break;
            case 1:
                omVibrate(playerIndex, 2, 3, 10);
                break;
            case 2:
                omVibrate(playerIndex, 10, 0, 10);
                break;
            case 3:
                omVibrate(playerIndex, 2, 2, 20);
                break;
            case 4:
                omVibrate(playerIndex, 20, 0, 20);
                break;
            case 5:
                omVibrate(playerIndex, 30, 0, 30);
                break;
        }
    }
}

// Repeat the pattern with a pause in between.
void sMBPlayerVibrateProc(void) {
    MBVibrateWork* work;

    work = HuPrcCurrentGet()->user_data;
    while (1) {
        MBPlayerVibrate(work->playerNo, work->vibrateStrength);
        HuPrcSleep(work->sleepTime);        
    }
}

// Start a repeating rumble. sleepTime is the pause after each pattern.
MBVibrateWork* MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime) {
    Process* proc;
    s16 period;
    MBVibrateWork* work;

    period = mbVibrateTimeTbl[vibrateStrength] + sleepTime;
    work = HuMemMemoryAllocTemp(sizeof(MBVibrateWork));
    if (work != NULL) {
        work->playerNo = playerNo;
        work->vibrateStrength = vibrateStrength;
        work->sleepTime = (period - 1);
        proc = omAddPrcObj(sMBPlayerVibrateProc, 0x1005, 0, 0);
        work->proc = proc;
        proc->user_data = work;
    }
    return work;
}

// Stop a controller vibration process and free its work memory. NULL is ignored.
void MBPlayerVibrateObjKill(MBVibrateWork* work) {
    if (work != NULL) {
        omDelPrcObj(work->proc);
        HuMemMemoryFreeTemp(work);
    }
}
