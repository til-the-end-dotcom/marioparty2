/*
 * Mini-Game Coaster: the map, the car, saving and restoring the state, and the change to the
 * minigames. A debug menu for the lights is at the end.
 *
 * Mario Party 3: src/471D0.c for some of the functions.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/gamework_data.h"
#include "game/coaster.h"
#include "game/audio.h"
#include "game/wipe.h"
#include "engine/input.h"
#include "engine/debug.h"
#include "game/pause.h"
#include "libfuncs.h"
#include "game/save.h"
#include "game/hmfman.h"
#include "game/sysflag.h"

#include "game/wipe_defs.h"
#include "game/ovlno.h"

// What coaster_ExitProc has to do when it leaves the map (coasterExitReq, -1 for nothing).
#define COASTER_EXIT_MG 1 // play the minigame of the space
#define COASTER_EXIT_OVL 2 // run the overlay of coaster_ExitOvlDataSet
#define COASTER_EXIT_WORLD 4 // go to another world
#define COASTER_EXIT_END 8 // leave the coaster for good
#define COASTER_EXIT_QUIT 0x10 // the same, never set

extern Vec coasterCameraFocusPos;
extern s16 coasterOvlWorldF; // return to the world's overlay when the list of overlays is empty
extern s32 coasterCarAngleMode; // the car also follows the slope of the track
extern s16 coasterExitReq;
extern s16 coasterExitWipeType;
extern s16 coasterExitMusFadeF;
extern omObjData *LightDebugObj;
extern s16 dbgLightItemXTbl[];
extern s16 dbgLightItemNo;
extern s16 dbgLightItemYTbl[];
extern s16 dbgLightItemWTbl[];
extern s16 dbgLightItemHTbl[];
extern u8 LightDebugBlink;
extern u8 dbgLightMenuMode;
extern char *dbgLightStatStrTbl[];
extern s16 dbgLightNo;
extern s8 LightDebugBlinkStep;
extern s16 coasterovlhisidx;
extern omOvlHisData coasterovlhis[];
extern s32 coasterWorldOvlTbl[]; // overlay of each world
extern s16 coasterOvlEvent;

extern s32 coasterCarMotionTbl[];
extern MBHelpWin *coasterHelpWin;
extern u8 coasterMgFlagTbl[]; // first flag of each minigame, counted from 1
extern s32 coasterMasuEventRet;
extern s16 coasterMasuPrev; // last space the car was on
extern s16 coasterPauseEnableF;

void LightDebugUpdate(omObjData *obj);
void coaster_OvlCall(s32 overlay, s16 event, u16 stat);
void coaster_StateInit(void);
void coaster_ExitProc(void);
void coaster_CameraFocusProc(void);
void coaster_MapMain(void);
void coaster_PauseProc(void);

// Puts an overlay on the list of overlays to go to.
void coaster_OvlCall(s32 overlay, s16 event, u16 stat) {
    omOvlHisData *his = &coasterovlhis[coasterovlhisidx++];

    his->overlayID = overlay;
    his->event = event;
    his->stat = stat;
    if (coasterovlhisidx >= 5) {
        coasterovlhisidx = 4;
    }
}

// Starts a game of the Mini-Game Coaster.
void coaster_OvlCallInit(void) {
    _SetFlag(FLAG_COASTER);
    if (coaster_FlagCheck(4) != 0 || coaster_BackupFlagCheck(4) != 0) {
        coaster_FlagSet(6);
    } else {
        coaster_FlagClear(6);
    }
    coasterOvlWorldF = 1;
    coasterovlhisidx = 0;
    coasterOvlEvent = 2;
    if (coaster_BackupFlagCheck(4) != 0) {
        coaster_OvlCall(coasterWorldOvlTbl[coasterWork.world], 4, 0x192);
    }
    if (coaster_FlagCheck(6) == 0) {
        coaster_OvlCall(OVL_COASTER_START, 0, 0x192);
        coaster_OvlCall(OVL_COASTER_WORLD1, 1, 0x192);
    }
    coaster_StateInit();
    coaster_FlagClear(6);
    _ClearFlag(FLAG_COASTER_WON);
}

// Goes to the next overlay on the list, or to the map of the current world.
void coaster_OvlCallExec(void) {
    omOvlHisData *overlay;

    if (coasterovlhisidx != 0) {
        coasterovlhisidx--;
        overlay = &coasterovlhis[coasterovlhisidx];
        omOvlCallEx(overlay->overlayID, overlay->event, overlay->stat);
    } else if (coasterOvlWorldF != 0) {
        if (coaster_FlagCheck(7) != 0) {
            coaster_FlagClear(7);
        }
        omOvlCallEx(coasterWorldOvlTbl[coasterWork.world], coasterOvlEvent,
                    OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
        coasterOvlEvent = 2;
    } else {
        _ClearFlag(FLAG_COASTER);
        omOvlReturnEx(1);
    }
}

// Lets coaster_OvlCallExec leave the game once its list is empty.
void coaster_OvlEnd(void) {
    coasterOvlWorldF = 0;
}

// Starts the current world from its beginning.
void coaster_WorldStart(void) {
    s32 world;

    coaster_FlagClear(6);
    _ClearFlag(FLAG_COASTER_WON);
    world = coasterWork.world;
    coaster_StateInit();
    coasterWork.world = world;
    coaster_OvlCall(coasterWorldOvlTbl[world], 1, 0x192);
}

// Loads the saved game of the Mini-Game Coaster.
void coaster_SaveLoad(void) {
    SLLoadCoaster();
    coasterMgIndex = -1;
    coasterMgLevel = -1;
}

// Does nothing. It is the update function of an object.
void coaster_Dummy(void) {
}

// Sets up a map: background, spaces, the coaster car and the two players.
void coaster_ObjectSetup(s32 backNo, s16 masuNo) {
    Vec angle;
    GW_PLAYER *player;
    SpaceData *space;
    SpaceData *next;

    MBBackDataInit(hvq_data_ROM_START);
    if (backNo >= 0) {
        MBBackLoad(backNo);
    }
    MBMasuInit();
    if (masuNo >= 0) {
        MBMasuCreate(10, masuNo);
        MBMasuBmpChange(2);
    }
    gPlayers[0].character = coasterWork.character[0];
    gPlayers[1].character = coasterWork.character[1];
    MBModelInit();
    MBPlayerModelInit();
    MBPlayerModelClose();
    MBSprSetInit();
    HuWinInit();
    coasterStatus_Create();
    coasterCarObj = MBModelCreate(0xA9, coasterCarMotionTbl);
    MBPlayerModelDefaultCreate(1);
    player = BoardPlayerGet(1);
    player->player_obj->flags |= 1;
    MBModelTempAllocFree(player->player_obj);
    MBModelHookSet(coasterCarObj, "point2", player->player_obj->omObj1->model[0]);
    player->player_obj->flags |= 2;
    MBPlayerModelDefaultCreate(0);
    player = BoardPlayerGet(0);
    player->player_obj->flags |= 1;
    MBModelTempAllocFree(player->player_obj);
    player->player_obj->flags |= 2;
    MBModelHookSet(coasterCarObj, "point1", player->player_obj->omObj1->model[0]);
    if (player->cur_space_index != 0 && coasterCarAngleMode != 0) {
        space = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index - 1));
        next = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
        if (!(next->attr & 1)) {
            MBVecDirGet(&space->coords, &next->coords, &angle);
            HuMtxRotXF(HmfModelData[coasterCarObj->omObj1->model[0]].mtx, atan2d(kmc_sqrtf(angle.x * angle.x + angle.z * angle.z), angle.y) + -90.0);
        }
    }
    if (player->cur_space_index != 0) {
        space = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index - 1));
        next = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
    } else {
        space = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
        next = GetSpaceData(MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index));
    }
    MBVecDirGet(&space->coords, &next->coords, &coasterCarObj->rot);
    omAddObj(1000, 0, 0, -1, (omObjFunc)coaster_Dummy);
    coasterExitReq = -1;
    coasterExitWipeType = 0;
    coasterExitMusFadeF = 0;
    coaster_MgWinCheck();
    MBScissorFullSet();
    MBCameraNearFarSet(2000.0f, 4000.0f);
}

// Removes everything of the map.
void coaster_Exit(void) {
    coasterStatus_Kill();
    HuWinAllKill();
    MBSprSetCloseAll();
    MBGuideStub();
    MBModelClose();
    MBMasuKill();
    MBMasuClose();
    MBBackKill();
    MBBackClose();
}

// Resets the state for a new game.
void coaster_StateInit(void) {
    CoasterWork *work = &coasterWork;
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    system->current_player_index = 0;
    system->chosenMinigameIndex = -1;
    system->show_minigame_explanations = 0;
    coaster_PosLoad();
    coaster_MgSet(-1);
    coasterMasuPrev = -1;
    coasterCarAngleMode = 1;
    coasterFinalCnt = 0;
    coasterHelpWin = NULL;
    if (coaster_FlagCheck(6) == 0) {
        work->world = 0;
        work->coins = 0;
        work->lives = 3;
        work->winStreak = 0;
        for (i = 0; i < 52; i++) {
            if (i >= 4) {
                coaster_FlagClear(i);
            }
        }
        for (i = 0; i < 4; i++) {
            BoardPlayerGet(i)->coins = 0;
        }
    }
}

// Sets what the view follows.
void coaster_CameraFocusModeSet(s32 value) {
    coasterCameraFocusMode = value;
}

// What the view follows.
s16 coaster_CameraFocusModeGet(void) {
    return coasterCameraFocusMode;
}

// Sets a fixed point for the view.
void coaster_CameraFocusPosSet(Vec *pos) {
    coasterCameraFocusPos = *pos;
}

// Process: keeps the view on the player.
void coaster_CameraFocusProc(void) {
    while (1) {
        MBCameraPos3DSet(&gPlayers[GwSystem.current_player_index].player_obj->coords);
        HuPrcVSleep();        
    }
}

// Process: waits for a request to leave the map, fades out and goes.
void coaster_ExitProc(void) {
    do {
        HuPrcVSleep();
    } while (WipeStatGet() != 0);

    while (1) {
        HuPrcVSleep();
        if (omSysExitReq == 0 && coasterExitReq < 0) {
            continue;
        }
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        if (coasterExitMusFadeF != 0) {
            HuAudSeqFadeOut(0x5A);
        }
        InitFadeOut(coasterExitWipeType, 0x10);
        HuPrcSleep(0x11);
        coaster_Exit();
        if (coasterExitReq & COASTER_EXIT_QUIT) {
            coaster_OvlEnd();
        }
        if (coasterExitReq & COASTER_EXIT_MG) {
            coaster_OvlCall(coasterWorldOvlTbl[coasterWork.world], 3, 0x192);
            coaster_OvlCall((s16)MgExplanationOvlGet(GwSystem.chosenMinigameIndex), 0, 0x94);
        }
        if (coasterExitReq & COASTER_EXIT_OVL) {
            coaster_OvlCall(coasterExitOvlId, coasterExitOvlEvent, 0x192);
        }
        _ClearFlag(FLAG_KOOPA_CHANCE_TIME);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

// Process: moves the car over the spaces and runs what stands on them.
void coaster_MapMain(void) {
    Vec angle;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = BoardPlayerGet(0);
    Process *process;
    Object *coaster;
    SpaceData *space;
    Vec *to;
    s16 spaceIdx;
    u16 chain;
    u16 index;

    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    coaster_FlagClear(5);
    coasterPauseEnableF = 1;
    while (TRUE) {
        system->chosenMinigameIndex = -1;
        spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        space = GetSpaceData(spaceIdx);
        coasterMasuEventRet = MBMasuEventCall(spaceIdx, 1);
        if (coasterExitReq >= 0) {
            HuPrcSleep(-1);
        }
        while (TRUE) {
            // Spaces of type 3 are passed without waiting for A.
            if ((HuPadBtnDown[player->port] & A_BUTTON) || space->space_type == 3) {
                if (coasterHelpWin != NULL) {
                    MBHelpWinKill(coasterHelpWin);
                    coasterHelpWin = NULL;
                }
                chain = player->next_chain_index;
                index = player->next_space_index;
                // A space of type 2 can only be left for the space that the car came from.
                if (space->space_type == 2 && MBMasuLinkMasuIdGet(chain, index) != coasterMasuPrev) {
                    continue;
                }
                coasterMasuPrev = spaceIdx;
                spaceIdx = MBMasuLinkMasuIdGet(chain, index);
                space = GetSpaceData(spaceIdx);
                // Jump to the next space.
                if (space->attr & 1) {
                    Vec *pos;
                    Process *jump;

                    MBMotionShiftSet(coasterCarObj, -1, (s16)Hu3DMotionTimeGet(coasterCarObj->omObj1->model[0]), 1, 2);
                    coasterCarObj->velocity.y = 4.0f;
                    coasterCarObj->velocity.z = -0.4f;
                    pos = &coasterCarObj->coords;
                    jump = MBPlayerPosMoveCreate(pos, &GetSpaceData(MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index))->coords, pos, 20);
                    HuPrcChildLink(HuPrcCurrentGet(), jump);
                    HuPrcChildWatch();
                    MBPlayerVibrate(-1, 2);
                } else {
                    MBMotionShiftSet(coasterCarObj, 0, (s16)Hu3DMotionTimeGet(coasterCarObj->omObj1->model[0]), 1, 2);
                    coaster = coasterCarObj;
                    to = &GetSpaceData(MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index))->coords;
                    process = MBPosStepCreate(&coaster->coords, to, &coaster->coords, 1.9f);
                    HuPrcChildLink(HuPrcCurrentGet(), process);
                    MBVecDirGet(&coaster->coords, to, &angle);
                    MBVecTurnCreate(&coaster->rot, &angle, &coaster->rot, (s32)HuVecDistance(&coaster->coords, to) / 1.9f);
                    if (coasterCarAngleMode != 0) {
                        HuMtxRotXF(HmfModelData[coaster->omObj1->model[0]].mtx, atan2d(kmc_sqrtf(angle.x * angle.x + angle.z * angle.z), angle.y) + -90.0);
                    }
                    HuPrcChildWatch();
                    MBMotionShiftSet(coasterCarObj, -1, (s16)Hu3DMotionTimeGet(coasterCarObj->omObj1->model[0]), 1, 2);
                }
                player->cur_chain_index = player->next_chain_index;
                player->cur_space_index = player->next_space_index;
                player->next_space_index++;
                switch (space->space_type) {
                    case 1:
                    case 2:
                        MBMasuPopStart(spaceIdx);
                        HuAudFXPlay(0x315);
                        break;
                    case 0:
                        MBMasuPopStart(spaceIdx);
                        HuAudFXPlay(0x371);
                        break;
                }
                switch (space->space_type) {
                    case 0:
                    case 2:
                        MBPlayerVibrate(-1, 0);
                        break;
                }
                coaster_FlagSet(5);
                break;
            }
            if (coasterHelpWin == NULL) {
                coasterHelpWin = MBHelpWinCreate(0x12, 0xA0, 1);
            }
            HuPrcVSleep();
        }
    }
}

// Process: Start opens the pause menu.
void coaster_PauseProc(void) {
    s32 port;

    do {
        HuPrcVSleep();
        if (WipeStatGet() != 0 || coasterPauseEnableF == 0 || WipeState == 3) {
            continue;
        }
        port = gPlayers[0].port;
        if (ContBtnDown[port] & START_BUTTON) {
            break;
        }
    } while (TRUE);
    coasterPause_Create(port);
}

// Fades the map in and starts its processes. mode 0 is the normal map, 1 only shows it.
void coaster_MapStart(s32 mode) {
    GW_PLAYER *player = BoardPlayerGet(0);

    MBPlayerPosMasuSet(0, MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
    HuVecCopy3F(&coasterCarObj->coords, &player->player_obj->coords);
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    Hu3DBackClearSet(1);
    InitFadeIn(WIPE_LAST, 16);
    MBCameraPos3DSet(&gPlayers[GwSystem.current_player_index].player_obj->coords);
    switch (mode) {
        case 0:
            omAddPrcObj(coaster_MapMain, 0xEFFF, 0, 0);
            omAddPrcObj(coaster_ExitProc, 0x1005, 0, 0);
            omAddPrcObj(coaster_CameraFocusProc, 0x1005, 0, 0);
            omPrcSetStatBit(omAddPrcObj(coaster_PauseProc, 0x1005, 0, 0), OM_STAT_NO_ALL_PAUSE);
            coasterPauseEnableF = 0;
            coaster_CameraFocusModeSet(1);
            if (HuSndMusVolGet(HuAudSeqId) < 0x7F) {
                MBMusicFadeUp();
            }
            break;
        case 1:
            omAddPrcObj(coaster_ExitProc, 0x1005, 0, 0);
            omAddPrcObj(coaster_CameraFocusProc, 0x1005, 0, 0);
            coaster_CameraFocusModeSet(1);
            break;
    }
}

// Asks to leave the map for another overlay.
void coaster_ExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF) {
    coasterExitOvlId = ovlId;
    coasterExitOvlEvent = event;
    coasterExitReq = COASTER_EXIT_OVL;
    coasterExitWipeType = wipeType;
    coasterExitMusFadeF = fadeF;
}

// Asks to leave the map for another world.
void coaster_ExitWorldSet(s32 world, s32 event, s32 wipeType, s32 musFadeF) {
    coasterExitReq = COASTER_EXIT_WORLD;
    coasterWork.world = world;
    coasterOvlEvent = event;
    coasterExitWipeType = wipeType;
    coasterExitMusFadeF = musFadeF;
}

// Asks to leave the Mini-Game Coaster for good.
void coaster_ExitEndSet(s16 wipeType, s16 fadeF) {
    coasterExitReq = COASTER_EXIT_END;
    coasterExitWipeType = wipeType;
    coasterExitMusFadeF = fadeF;
    coaster_OvlEnd();
}

// Sets whether the car is tilted to the track when the map is set up.
void coaster_CarAngleModeSet(s32 mode) {
    coasterCarAngleMode = mode;
}

// Leaves the map for the minigame of the space, with a sound. The process that calls it doesn't go on.
void coaster_ExitMapSet(void) {
    coasterExitReq = COASTER_EXIT_MG;
    coasterExitMusFadeF = 1;
    coasterExitWipeType = 9;
    HuAudFXPlay(0x325);
    HuPrcSleep(-1);
}

// Notes the current space and the world, worked out from the minigames that were won.
void coaster_PosSave(void) {
    CoasterWork *work = &coasterWork;

    work->chainIndex = gPlayers[0].cur_chain_index;
    work->spaceIndex = gPlayers[0].cur_space_index;
    if (coaster_FlagCheck(0x32) != 0) {
        work->minigame = 9;
    } else if (coaster_FlagCheck(0x2C) != 0) {
        work->minigame = 8;
    } else if (coaster_FlagCheck(0x26) != 0) {
        work->minigame = 7;
    } else if (coaster_FlagCheck(0x20) != 0) {
        work->minigame = 6;
    } else if (coaster_FlagCheck(0x1A) != 0) {
        work->minigame = 5;
    } else if (coaster_FlagCheck(0x15) != 0) {
        work->minigame = 4;
    } else if (coaster_FlagCheck(0x11) != 0) {
        work->minigame = 3;
    } else if (coaster_FlagCheck(0xC) != 0) {
        work->minigame = 2;
    } else {
        work->minigame = 1;
    }
    work->mgLevel = -1;
}

// Puts both players on the noted space.
void coaster_PosLoad(void) {
    CoasterWork *work = &coasterWork;
    GW_PLAYER *player1 = &gPlayers[0];
    GW_PLAYER *player2 = &gPlayers[1];

    player1->cur_chain_index = work->chainIndex;
    player1->cur_space_index = work->spaceIndex;
    player1->next_chain_index = work->chainIndex;
    player1->next_space_index = work->spaceIndex + 1;
    player1->character = work->character[0];
    player2->character = work->character[1];
    coasterMgIndex = work->minigame;
    coasterMgLevel = work->mgLevel;
}

// Notes the current space and world and copies the state of the game, so that it can be restored.
void coaster_WorkBackup(void) {
    CoasterWork *work = &coasterWork;

    work->chainIndex = gPlayers[0].cur_chain_index;
    work->spaceIndex = gPlayers[0].cur_space_index;
    work->minigame = coasterMgIndex;
    work->mgLevel = coasterMgLevel;
    if (coasterMgIndex == -1) {
        if (coaster_FlagCheck(0x32) != 0) {
            work->minigame = 9;
        } else if (coaster_FlagCheck(0x2C) != 0) {
            work->minigame = 8;
        } else if (coaster_FlagCheck(0x26) != 0) {
            work->minigame = 7;
        } else if (coaster_FlagCheck(0x20) != 0) {
            work->minigame = 6;
        } else if (coaster_FlagCheck(0x1A) != 0) {
            work->minigame = 5;
        } else if (coaster_FlagCheck(0x15) != 0) {
            work->minigame = 4;
        } else if (coaster_FlagCheck(0x11) != 0) {
            work->minigame = 3;
        } else if (coaster_FlagCheck(0xC) != 0) {
            work->minigame = 2;
        } else {
            work->minigame = 1;
        }
    }
    if (coasterMgLevel == -1) {
        work->mgLevel = 0;
    } else if (coaster_FlagCheck(coasterMgFlagTbl[work->minigame] + work->mgLevel - 1) == 0) {
        work->mgLevel--;
    }
    bcopy(&coasterWork, &coasterWorkSave, sizeof(CoasterWork));
}

// Restores the state that was copied.
void coaster_WorkRestore(void) {
    bcopy(&coasterWorkSave, &coasterWork, sizeof(CoasterWork));
    coaster_PosLoad();
    coaster_FlagClear(0);
}

// Tests a flag of the game.
s32 coaster_FlagCheck(s32 flag) {
    return coasterWork.flags[flag / 8] & (1 << flag % 8);
}

// Sets a flag of the game.
void coaster_FlagSet(s32 flag) {
    coasterWork.flags[flag / 8] |= (1 << flag % 8);
}

// Clears a flag of the game.
void coaster_FlagClear(s32 flag) {
    coasterWork.flags[flag / 8] &= ~(1 << flag % 8);
}

// Tests a flag of the copied game.
s32 coaster_BackupFlagCheck(s32 flag) {
    return coasterWorkSave.flags[flag / 8] & (1 << flag % 8);
}

// Sets a flag of the copied game.
void coaster_BackupFlagSet(s32 flag) {
    coasterWorkSave.flags[flag / 8] |= (1 << flag % 8);
}

// Clears a flag of the copied game.
void coaster_BackupFlagClear(s32 flag) {
    coasterWorkSave.flags[flag / 8] &= ~(1 << flag % 8);
}

// Open the light menu.
void LightDebugOpen(void) {
    s16 *work;

    LightDebugObj = omAddObj(0x7FD0, 0, 0, -1, LightDebugUpdate);
    omSetStatBit(LightDebugObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    work = OM_GET_WORK_PTR(LightDebugObj, s16);
    work[0] = pfWinOpen(14, 14, 0x132, 0x22, 0xDF70);
    work[1] = pfWinOpen(dbgLightItemXTbl[dbgLightItemNo], dbgLightItemYTbl[dbgLightItemNo], dbgLightItemWTbl[dbgLightItemNo],
                                 dbgLightItemHTbl[dbgLightItemNo], (LightDebugBlink << 24) | 0x80);
    dbgLightMenuMode = 0;
}

// Close the light menu.
void LightDebugClose(void) {
    omObjData *obj = LightDebugObj;

    if (obj != NULL) {
        s16 *work = OM_GET_WORK_PTR(obj, s16);

        pfWinClose(work[0]);
        pfWinClose(work[1]);
        omDelObj(LightDebugObj);
        LightDebugObj = NULL;
    }
}

const char dbgLightStatStrCamera[] = "CAME";
const char dbgLightStatStrStatus[] = "STAT";

// Light menu update. Cells: light number, direction, on/off, red, green, blue. C up and down change a value by 1, C left and right by 5. Turning the direction uses the new x to compute y and z.
void LightDebugUpdate(omObjData *obj) {
    s16 *work0;
    s16 *work1;
    char *str;
    s16 row;
    s16 col;
    u16 btn;
    f32 x;
    f32 y;
    f32 z;
    f32 rotY;
    f32 rotX;
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;

    work0 = OM_GET_WORK_PTR(LightDebugObj, s16);
    work1 = &work0[1];
    str = dbgLightStatStrTbl[(Hu3DLightWork->params[dbgLightNo].stat ^ 1) & 1];
    fontcolor = 14;
    sprintf(omDbgStrBuf, "LIGHT%1d DIR%4d,%4d,%4d  STAT %s", dbgLightNo,
            Hu3DLightWork->params[dbgLightNo].dirX, Hu3DLightWork->params[dbgLightNo].dirY,
            Hu3DLightWork->params[dbgLightNo].dirZ, str);
    DrawDebugText(16, 16, omDbgStrBuf);
    sprintf(omDbgStrBuf, "COLOR    RED %3d GREEN %3d BLUE %3d", Hu3DLightWork->params[dbgLightNo].r,
            Hu3DLightWork->params[dbgLightNo].g, Hu3DLightWork->params[dbgLightNo].b);
    DrawDebugText(16, 24, omDbgStrBuf);
    switch (dbgLightMenuMode) {
        case 0:
            if ((HuPadBtnDown[0] & A_BUTTON) && dbgLightItemNo == 1) {
                pfWinData[work0[0]].color = 0x7070;
                LightDebugBlink = 0xF0;
                LightDebugBlinkStep = -4;
                dbgLightMenuMode = 1;
                break;
            }
            LightDebugBlink += LightDebugBlinkStep;
            if (LightDebugBlinkStep < 0) {
                if (LightDebugBlink <= 0x80) {
                    LightDebugBlinkStep = 4;
                }
            } else if (LightDebugBlink >= 0xF0) {
                LightDebugBlinkStep = -4;
            }
            btn = ContBtnRep[0];
            row = dbgLightItemNo / 3;
            col = dbgLightItemNo % 3;
            if (btn & L_JPAD) {
                if (col == 0) {
                    dbgLightItemNo = row * 3 + 2;
                } else {
                    dbgLightItemNo--;
                }
            } else if (btn & R_JPAD) {
                if (col == 2) {
                    dbgLightItemNo = row * 3;
                } else {
                    dbgLightItemNo++;
                }
            } else if (btn & U_JPAD) {
                if (row == 0) {
                    dbgLightItemNo = col + 3;
                } else {
                    dbgLightItemNo -= 3;
                }
            } else if (btn & D_JPAD) {
                if (row == 1) {
                    dbgLightItemNo = col;
                } else {
                    dbgLightItemNo += 3;
                }
            }
            switch (dbgLightItemNo) {
                case 0:
                    if ((HuPadBtnRep[0] & D_CBUTTONS) && dbgLightNo >= 2) {
                        dbgLightNo--;
                    }
                    if ((HuPadBtnRep[0] & U_CBUTTONS) && dbgLightNo < Hu3DLightWork->maxNo) {
                        dbgLightNo++;
                    }
                    break;
                case 2:
                    if (HuPadBtnRep[0] & (A_BUTTON | U_CBUTTONS | D_CBUTTONS)) {
                        if (Hu3DLightWork->params[dbgLightNo].stat & 1) {
                            HmfLightStatSet(dbgLightNo, 1, 0);
                        } else {
                            HmfLightStatSet(dbgLightNo, 1, 1);
                        }
                    }
                    break;
                case 3:
                    if (HuPadBtnRep[0] & D_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].r--;
                    }
                    if (HuPadBtnRep[0] & U_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].r++;
                    }
                    if (HuPadBtnRep[0] & L_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].r -= 5;
                    }
                    if (HuPadBtnRep[0] & R_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].r += 5;
                    }
                    break;
                case 4:
                    if (HuPadBtnRep[0] & D_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].g--;
                    }
                    if (HuPadBtnRep[0] & U_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].g++;
                    }
                    if (HuPadBtnRep[0] & L_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].g -= 5;
                    }
                    if (HuPadBtnRep[0] & R_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].g += 5;
                    }
                    break;
                case 5:
                    if (HuPadBtnRep[0] & D_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].b--;
                    }
                    if (HuPadBtnRep[0] & U_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].b++;
                    }
                    if (HuPadBtnRep[0] & L_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].b -= 5;
                    }
                    if (HuPadBtnRep[0] & R_CBUTTONS) {
                        Hu3DLightWork->params[dbgLightNo].b += 5;
                    }
                    break;
            }
            break;
        case 1:
            if (HuPadBtnDown[0] & (A_BUTTON | B_BUTTON)) {
                dbgLightMenuMode = 0;
                pfWinData[work0[0]].color = 0xDF70;
            }
            x = Hu3DLightWork->params[dbgLightNo].dirX;
            y = Hu3DLightWork->params[dbgLightNo].dirY;
            z = Hu3DLightWork->params[dbgLightNo].dirZ;
            rotY = -HuPadStkX[0] / 10;
            if (rotY >= 360.0f) {
                rotY -= 360.0f;
            } else if (rotY < 0.0f) {
                rotY += 360.0f;
            }
            rotX = -HuPadStkY[0] / 10;
            if (rotX >= 360.0f) {
                rotX -= 360.0f;
            } else if (rotX < 0.0f) {
                rotX += 360.0f;
            }
            sinX = sindf(rotX);
            cosX = cosdf(rotX);
            sinY = sindf(rotY);
            cosY = cosdf(rotY);
            x = x * cosY - z * sinY;
            y = x * sinX * sinY + y * cosX + z * sinX * cosY;
            z = x * cosX * sinY - y * sinX + z * cosX * cosY;
            HmfLightDirSet(dbgLightNo, x, y, z);
            break;
    }
    pfWinData[work1[0]].color = (LightDebugBlink << 24) | 0x80;
    pfWinData[work1[0]].left = dbgLightItemXTbl[dbgLightItemNo];
    pfWinData[work1[0]].top = dbgLightItemYTbl[dbgLightItemNo];
    pfWinData[work1[0]].right = dbgLightItemWTbl[dbgLightItemNo];
    pfWinData[work1[0]].bottom = dbgLightItemHTbl[dbgLightItemNo];
}
