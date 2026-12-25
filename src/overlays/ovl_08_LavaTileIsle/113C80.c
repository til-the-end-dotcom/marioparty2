/*
 * Lava Tile Isle, a minigame for four players. This file: entry, rules and the places of the tiles.
 *
 * The players stand on Grindel tiles in the lava that slide around, and push each other off. The last
 * one on the tiles wins ten coins. If more than one is left after 31 seconds, nobody wins.
 *
 * Main follows the shared state of the minigame (0 before the start, 1 the game, 2 the end, 3
 * leaving). 114640.c has the stage, 115B60.c the players.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/util.h"
#include "game/window.h"
#include "game/wipe.h"
#include "overlays/ovl_08.h"
#include "game/effect.h"
#include "game/save.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define SET_RECT(rect, id, x0, z0, x1, z1) \
    (rect).no = (id);                         \
    (rect).minX = (x0);                       \
    (rect).minZ = (z0);                       \
    (rect).maxX = (x1);                       \
    (rect).maxZ = (z1)
extern s32 lavaTileIsle_timeLimit; // length of the game in seconds
extern u32 lavaTileIsle_introTimer; // frames before the start
extern u32 lavaTileIsle_finishTimer; // frames since the end of the game
extern s32 lavaTileIsle_playTimer; // frames of the game
extern s32 lavaTileIsle_fadeTimer; // frames of the last fade out
extern s32 lavaTileIsle_aliveNum; // number of players who have not fallen
extern s16 lavaTileIsle_resultTimer; // frames since the winner was announced
extern s8 lavaTileIsle_exitState; // 0 not left early, 1 fades out, 2 left
extern s32 lavaTileIsle_winner; // number of the winner
extern s16 lavaTileIsle_musicSpeed; // tempo of the music near the end; never used, see Main
extern s16 lavaTileIsle_cheerSound; // sound of the audience before the start
void lavaTileIsle_StageCreate(void);
void lavaTileIsle_PlayerCreate(void);
void lavaTileIsle_OvlEntry(void);
void lavaTileIsle_TilePosInit(void);
void lavaTileIsle_TileRectInit(void);
void lavaTileIsle_CameraInit(void);
void lavaTileIsle_Main(omObjData *obj);

// Starts the minigame and adds its objects.
void lavaTileIsle_OvlEntry(void) {
    Hu3DAnimInit(0x20);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgObjNum = 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x10, 0x10, 0x10);
    HmfLightDirSet(1, -32.0f, 99.0f, 59.0f);
    HmfLightColorSet(1, 0, 0, 0);
    MgPlayStatInitSet();
    mgPlayStat = MG_PLAY_READY;
    lavaTileIsle_TilePosInit();
    lavaTileIsle_TileRectInit();
    lavaTileIsle_tileANo = 2;
    lavaTileIsle_tileBNo = 0;
    lavaTileIsle_result = -1;
    lavaTileIsle_CameraInit();
    lavaTileIsle_PlayerCreate();
    lavaTileIsle_StageCreate();
    InitFadeIn(0, 16);
}

// Sets the first places of the tiles.
void lavaTileIsle_TilePosInit(void) {
    lavaTileIsle_tileAPos[0].x = 0.0f;
    lavaTileIsle_tileAPos[0].y = TILE_HEIGHT;
    lavaTileIsle_tileAPos[0].z = 0.0f;
    lavaTileIsle_tileAPos[1].x = 0.0f;
    lavaTileIsle_tileAPos[1].y = TILE_HEIGHT;
    lavaTileIsle_tileAPos[1].z = -CELL_SIZE;
    lavaTileIsle_tileAPos[2].x = -CELL_SIZE;
    lavaTileIsle_tileAPos[2].y = TILE_HEIGHT;
    lavaTileIsle_tileAPos[2].z = -CELL_SIZE;
    lavaTileIsle_tileBPos[0].x = CELL_SIZE;
    lavaTileIsle_tileBPos[0].y = TILE_HEIGHT;
    lavaTileIsle_tileBPos[0].z = CELL_SIZE;
    lavaTileIsle_tileBPos[1].x = 0.0f;
    lavaTileIsle_tileBPos[1].y = TILE_HEIGHT;
    lavaTileIsle_tileBPos[1].z = CELL_SIZE;
    lavaTileIsle_tileBPos[2].x = -CELL_SIZE;
    lavaTileIsle_tileBPos[2].y = TILE_HEIGHT;
    lavaTileIsle_tileBPos[2].z = CELL_SIZE;
    lavaTileIsle_tileBPos[3].x = CELL_SIZE;
    lavaTileIsle_tileBPos[3].y = TILE_HEIGHT;
    lavaTileIsle_tileBPos[3].z = -CELL_SIZE;
}

// Sets the edges of the gaps.
void lavaTileIsle_TileRectInit(void) {
    SET_RECT(lavaTileIsle_tileARects[0], 0, -360.0f, -120.0f, -120.0f, 120.0f);
    SET_RECT(lavaTileIsle_tileARects[1], 1, -360.0f, -360.0f, -120.0f, -120.0f);
    SET_RECT(lavaTileIsle_tileARects[2], 2, -120.0f, -360.0f, 120.0f, -120.0f);
    SET_RECT(lavaTileIsle_tileARects[3], 3, -120.0f, -120.0f, 120.0f, 120.0f);
    SET_RECT(lavaTileIsle_tileBRects[0], 0, 120.0f, -120.0f, 360.0f, 120.0f);
    SET_RECT(lavaTileIsle_tileBRects[1], 1, 120.0f, 120.0f, 360.0f, 360.0f);
    SET_RECT(lavaTileIsle_tileBRects[2], 2, -120.0f, 120.0f, 120.0f, 360.0f);
    SET_RECT(lavaTileIsle_tileBRects[3], 3, -360.0f, 120.0f, -120.0f, 360.0f);
    SET_RECT(lavaTileIsle_tileBRects[4], 4, 120.0f, -360.0f, 360.0f, -120.0f);
}

// Sets the start position and the lens of the camera.
void lavaTileIsle_CameraInit(void) {
    s32 camIndex;

    Center.x = 0.0f;
    Center.y = 150.0f;
    Center.z = 250.0f;
    CRot.x = -45.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1600.0f;
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camIndex, 30.0f, 80.0f, 8000.0f);
}

// The rules: start, time limit, winner and end.
void lavaTileIsle_Main(omObjData *obj) {
    s32 time = 0;
    s32 i;

    switch (lavaTileIsle_exitState) {
        case 0:
            if (omSysExitReq == 1) {
                HuAudFXStopAll();
                HuAudSeqFadeOut(40);
                InitFadeOut(0, 20);
                lavaTileIsle_exitState = 1;
            }
            break;
        case 1:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
                lavaTileIsle_exitState = 2;
            }
            break;
    }
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case MG_PLAY_READY:
            if (lavaTileIsle_introTimer == 16) {
                lavaTileIsle_cheerSound = HuAudFXPlay(0x4AF);
                PlayMusic(39);
            } else if (lavaTileIsle_introTimer == 30) {
                HuAudFXFadeOut(lavaTileIsle_cheerSound, 30);
            }
            if (lavaTileIsle_introTimer == 60) {
                GMesCreate(GMES_MES_START_A);
                if (GMesStatGet() != 0) {
                    GMesStatGet();
                }
            } else if (lavaTileIsle_introTimer >= 120) {
                MgPlayStatGameSet();
            }
            lavaTileIsle_introTimer++;
            break;
        case MG_PLAY_GAME:
            if (lavaTileIsle_playTimer == 0) {
                GMesCreate(GMES_MES_TIMER, lavaTileIsle_timeLimit, 160, 32);
                if (GMesStatGet() != 0) {
                    GMesStatGet();
                }
            } else if (lavaTileIsle_playTimer == lavaTileIsle_timeLimit * 30) {
                MgPlayStatFinishSet();
            }
            if (omPauseChk() + omAllPauseF == 0) {
                time = lavaTileIsle_timeLimit * 30 - lavaTileIsle_playTimer;
                // Never true with a limit of 31 seconds: the time left is compared with itself plus a constant.
                if (time == 5 * 30 - lavaTileIsle_playTimer || time == 10 * 30 - lavaTileIsle_playTimer || time == 15 * 30 - lavaTileIsle_playTimer) {
                    lavaTileIsle_musicSpeed = HuAudSeqTempoGet() + 5;
                    HuAudSeqTempoSet(lavaTileIsle_musicSpeed);
                }
                time /= 30;
                lavaTileIsle_playTimer++;
            }
            if (time < 0) {
                MgPlayStatFinishSet();
            } else {
                GMesTimerValueSet(time);
            }
            break;
        case MG_PLAY_END:
            if (lavaTileIsle_finishTimer == 0) {
                MgSeStopAll();
                GMesTimerEnd();
                HuAudSeqFadeOut(40);
                GMesCreate(GMES_MES_FINISH_A);
            } else if (lavaTileIsle_finishTimer == 50) {
                lavaTileIsle_aliveNum = 0;
                for (i = 0; i < 4; i++) {
                    if (MgPlayerObjs[i]->trans.y >= 0.0f) {
                        lavaTileIsle_aliveNum++;
                    }
                }
                if (lavaTileIsle_aliveNum == 1) {
                    for (i = 0; i < 4; i++) {
                        if (MgPlayerObjs[i]->trans.y >= 0.0f) {
                            gPlayers[i].coins_mg_bonus += 10;
                            lavaTileIsle_winner = i;
                        }
                    }
                }
            } else if (lavaTileIsle_finishTimer > 50 && lavaTileIsle_result == -1 &&
                       (GMesStatGet() == 0 || (GMesStatGet() & 2))) {
                if (time >= 0 && lavaTileIsle_aliveNum == 1) {
                    if (_CheckFlag(FLAG_COASTER) == 0) {
                        PlayMusic(81);
                        GMesPosSet(GMesCreate(GMES_MES_WINNER, gPlayers[lavaTileIsle_winner].character), 160.0f, 160.0f);
                    }
                    lavaTileIsle_result = 0;
                } else {
                    if (_CheckFlag(FLAG_COASTER) == 0) {
                        PlayMusic(87);
                        GMesCreate(GMES_MES_DRAW);
                    }
                    lavaTileIsle_result = 1;
                }
            }
            if (_CheckFlag(FLAG_COASTER) != 0 && lavaTileIsle_finishTimer == 60) {
                InitFadeOut(0, 20);
                MgPlayStatExitSet();
            }
            if (lavaTileIsle_result != -1) {
                if (lavaTileIsle_result >= 0 && lavaTileIsle_result <= 1 && lavaTileIsle_resultTimer == 120) {
                    InitFadeOut(0, 20);
                    MgPlayStatExitSet();
                }
                lavaTileIsle_resultTimer++;
            }
            lavaTileIsle_finishTimer++;
            break;
        case MG_PLAY_LEAVE:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            lavaTileIsle_fadeTimer++;
            break;
    }
}
