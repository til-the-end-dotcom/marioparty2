/*
 * The scene before the last five turns of a board.
 *
 * The host shows the four players by their places. Then a guest comes and predicts who will win,
 * more often a player with a low place, who gets ten coins. At the end the host announces the rules for
 * the last turns. On Bowser Land the host and the guest are others.
 *
 * Mario Party 3 has the same scene in src/overlays/last5.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/duel.h"
#include "game/mgobj.h"
#include "libfuncs.h"

#define WAIT_SIGNAL() \
    last5_signal = 0; \
    while (TRUE) { \
        if (last5_signal != 0) { \
            break; \
        } \
        HuPrcVSleep(); \
    }

/* guest who predicts the winner */
enum {
    GUEST_KOOPA_1 = 0,
    GUEST_KOOPA_2 = 1,
    GUEST_WHOMP = 2, /* comes only if Mario takes part, and always predicts Mario */
    GUEST_BOWSER = 3 /* on Bowser Land */
};

/* kinds of texts in the messages */
enum {
    MESSAGE_PLAIN = 0,
    MESSAGE_NUMBER = 1, /* not used here */
    MESSAGE_NUMBER_PLAYER = 2, /* not used here */
    MESSAGE_RANKED_PLAYER = 3, /* with the player at the place last5_rank; chooses the message too */
    MESSAGE_GUEST = 4, /* with the name of the guest */
    MESSAGE_PREDICTION = 5, /* with the predicted player */
    MESSAGE_PRESENT = 6 /* with the predicted player and the guest */
};

extern s32 last5_hostMotionFile; // file of the host's second motion
extern s32 last5_bowserHostMotionFile; // file of the host's second motion on Bowser Land
extern s32 last5_guestMotionFiles[]; // file of the second motion of each guest
extern PanelMove last5_panelMoves[]; // places of the four player panels before and after they move
extern s32 last5_nextPanelNo; // number of the panel that comes in next
extern s32 last5_isVsSprMoving; // 1 the "VS" picture moves with the panels; stays 0 here
extern s16 last5_guestMessages[]; // message of each guest
extern Vec last5_hostPos; // place of the host
extern Vec last5_guestStartPos; // place where the guest starts and leaves
extern Vec last5_guestWalkPos; // place to which the walking guests go
extern Vec last5_guestFlyPos; // place to which the flying guests go
extern s32 last5_bowserHostMotions[]; // motions of the host on Bowser Land
extern s32 *last5_guestMotions[]; // motions of each guest
extern Object *last5_host; // the host who speaks
extern Object *last5_guest; // the guest who predicts the winner
extern s32 last5_signal; // set by a process when it has finished
extern s32 last5_messageNumber; // number that is put into the message
extern s32 last5_predictedPlayer; // player who is predicted to win and gets ten coins
extern s32 last5_messageX; // x of the message window
extern s32 last5_messageY; // y of the message window
extern s32 last5_messageType; // kind of text that is put into the message (MESSAGE_...)
extern s32 last5_message; // number of the message
extern s32 last5_flags; // bit 0: no player has to press a button for the message
extern s32 last5_shownPlayer; // player whose panel is shown, -1 all
extern s32 last5_shownPlayer2; // second player whose panel is shown, -1 none
extern s32 last5_rank; // place in the ranking that is announced
extern s32 last5_guestNo; // the guest (GUEST_...)
extern s32 last5_isPanelShown[]; // the panel of the player moves
extern s32 last5_panelNum; // number of panels that move
extern s32 last5_ranking[]; // players sorted by their place
extern s32 last5_panelPlayers[]; // player of each place on the screen
extern s32 last5_tieNum; // number of players who share the last place

void last5_FadeOut(omObjData *);
void last5_FadeOutWait(omObjData *obj);
void last5_Init(void);
void last5_Main(void);
void last5_PanelIn(void);
void last5_MessageShow(void);
void last5_RankSort(void);
void last5_PanelMoveStart(s32);
void last5_PanelMoveMain(omObjData *obj);
void last5_ExitStart(void);
void last5_HostLook(void);

void last5_ExitWait(omObjData *obj);

s32 last5_RankPlayerGet(s32 index);
s16 last5_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s16 speed);

// Starts the scene of the last five turns.
void last5_OvlEntry(void) {
    omInitObjMan(30, 10);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    last5_Init();
    HuWinInit();
    MBStatusInit();
    MBStatusDispSideSet(0, 1);
    MBStatusDispSideSet(1, 1);
    MBStatusDispSideSet(2, 1);
    MBStatusDispSideSet(3, 1);
    omAddPrcObj(last5_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, last5_ExitWait);
}

// Sets the start values and chooses the guest and the player who is predicted to win.
void last5_Init(void) {
    s32 ties[4];
    s32 i;
    s32 count;
    s32 best;
    s32 rank;
    s32 value;

    last5_flags = 0;
    last5_panelNum = 4;
    for (i = 0; i < 4; i++) {
        last5_isPanelShown[i] = 1;
    }
    last5_RankSort();
    count = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].character == 0) { // Mario
            count = 1;
            break;
        }
    }
    if (GwSystem.current_board_index == 5) {
        last5_guestNo = GUEST_BOWSER;
    } else {
        value = (u8)(rand8() % 10);
        if (count) {
            if (value < 6) {
                last5_guestNo = GUEST_KOOPA_2;
            } else if (value < 8) {
                last5_guestNo = GUEST_KOOPA_1;
            } else {
                last5_guestNo = GUEST_WHOMP;
            }
        } else {
            if (value < 8) {
                last5_guestNo = GUEST_KOOPA_2;
            } else {
                last5_guestNo = GUEST_KOOPA_1;
            }
        }
    }
    if (GwSystem.current_board_index == 5) {
        best = 0;
        for (i = 0; i < 4; i++) {
            rank = MBPlayerRankGet(i);
            if (rank > best) {
                best = rank;
            }
            if (rank == 3) {
                value = i; // the player in last place; not read later
            }
        }
        count = 0;
        for (i = 0; i < 4; i++) {
            if (MBPlayerRankGet(i) == best) {
                ties[count++] = i;
            }
        }
        last5_tieNum = count;
        i = rand8() % count;
        last5_predictedPlayer = ties[i];
    } else {
        value = (u8)(rand8() % 100);
        if (last5_guestNo == GUEST_KOOPA_2) {
            if (value < 10) {
                last5_predictedPlayer = last5_RankPlayerGet(1);
            } else if (value < 40) {
                last5_predictedPlayer = last5_RankPlayerGet(2);
            } else {
                last5_predictedPlayer = last5_RankPlayerGet(3);
            }
        } else if (last5_guestNo == GUEST_KOOPA_1) {
            if (value < 15) {
                last5_predictedPlayer = last5_RankPlayerGet(0);
            } else if (value < 40) {
                last5_predictedPlayer = last5_RankPlayerGet(1);
            } else if (value < 70) {
                last5_predictedPlayer = last5_RankPlayerGet(2);
            } else {
                last5_predictedPlayer = last5_RankPlayerGet(3);
            }
        } else {
            last5_predictedPlayer = i; // Mario, found at the start
        }
    }
    last5_flags = 0;
}

// Leaves the scene when the end is reached.
void last5_ExitWait(omObjData *obj) {
    if (omSysExitReq != 0) {
        MBBackKill();
        MBBackClose();
        MBMotionEndShiftClose();
        GMesGlyphKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Sets the start position and the lens of the camera.
void last5_CameraInit(void) {
    Vec pos;
    Vec at;
    Vec up;

    pos.x = 0.0f;
    pos.y = 150.0f;
    pos.z = 1300.0f;
    at.x = at.z = pos.x;
    at.y = 100.0f;
    up.x = pos.x;
    up.y = 1.0f;
    up.z = pos.x;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// The scene: host, order of the players, prediction and new rules.
void last5_Main(void) {
    s32 modelFile[4] = { 0x800A3, 0x8008B, 0x800BE, 0x80049 };
    s32 motionNo[4] = { 6, 7, 0, 9 };
    f32 scale[4] = { 1.0f, 1.0f, 5.0f, 3.0f };
    Vec pos;
    s32 backFile[6] = { 4, 12, 18, 26, 32, 39 };
    s32 hostFile[6] = { 14, 22, 40, 28, 35, 14 };
    s16 unk[6] = { 8, 9, 11, 10, 12, 13 }; // Unused in the game: the table is filled in, but never read
    MBModelPath *move;
    s32 file;
    s16 motion;

    MBBackLoad(backFile[GwSystem.current_board_index]);
    MBCameraNearFarSet(80.0f, 8000.0f);
    if (GwSystem.current_board_index == 5) {
        last5_host = MBModelFileCreate(0x800B0, 13, 1.0f, 1.0f, last5_bowserHostMotions);
        MBGuideFaceCreate(last5_host, 2, 10, last5_bowserHostMotionFile);
    } else {
        last5_host = MBModelFileCreate(0x80000 | hostFile[GwSystem.current_board_index], 13, 1.0f, 1.0f, NULL);
        MBGuideFaceCreate(last5_host, 2, 8, last5_hostMotionFile);
    }
    MBModelTempAllocFree(last5_host);
    last5_host->coords.x = last5_hostPos.x;
    last5_host->coords.y = last5_hostPos.y;
    last5_host->coords.z = last5_hostPos.z;
    MBVecDirGet(&last5_host->coords, &last5_hostPos, &last5_host->rot);
    last5_host->velocity.x = last5_hostPos.y;
    last5_host->velocity.y = 0.0f;
    last5_host->velocity.z = 0.0f;
    last5_guest = MBModelFileCreate(modelFile[last5_guestNo], 13, 1.0f, scale[last5_guestNo], last5_guestMotions[last5_guestNo]);
    file = last5_guestMotionFiles[last5_guestNo];
    motion = motionNo[last5_guestNo];
    if (motion != 0) {
        MBGuideFaceCreate(last5_guest, 2, motion, file);
    }
    MBModelTempAllocFree(last5_guest);
    last5_guest->coords.x = last5_guestStartPos.x;
    last5_guest->coords.y = last5_guestStartPos.y;
    last5_guest->coords.z = last5_guestStartPos.z;
    PlayMusic(0x13);
    InitFadeIn(0, 16);
    HuPrcSleep(31);
    if (GwSystem.current_board_index == 5) {
        HuAudFXPlay(0x363);
        last5_message = 0x2AF;
    } else {
        HuAudFXPlay(0x11E);
        last5_message = 0x2A1;
    }
    last5_messageX = 65;
    last5_messageY = 90;
    last5_flags |= 1;
    last5_messageType = MESSAGE_PLAIN;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    last5_rank = 0;
    omAddPrcObj(last5_PanelIn, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B0;
    } else {
        last5_message = 0x2A2;
    }
    last5_messageX = 140;
    last5_messageY = 90;
    last5_flags &= ~1;
    last5_messageType = MESSAGE_RANKED_PLAYER;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    last5_rank++;
    omAddPrcObj(last5_PanelIn, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B1;
    } else {
        last5_message = 0x2A3;
    }
    last5_messageX = 140;
    last5_messageY = 90;
    last5_messageType = MESSAGE_RANKED_PLAYER;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    last5_rank++;
    omAddPrcObj(last5_PanelIn, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B2;
    } else {
        last5_message = 0x2A4;
    }
    last5_messageX = 140;
    last5_messageY = 90;
    last5_messageType = MESSAGE_RANKED_PLAYER;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    last5_rank++;
    omAddPrcObj(last5_PanelIn, 0x5000, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B3;
    } else {
        last5_message = 0x2A5;
    }
    last5_messageX = 140;
    last5_messageY = 90;
    last5_messageType = MESSAGE_RANKED_PLAYER;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B4;
    } else {
        last5_message = 0x2A6;
    }
    last5_messageX = 140;
    last5_messageY = 90;
    last5_flags |= 1;
    last5_messageType = MESSAGE_GUEST;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();

    omAddPrcObj(last5_HostLook, 0x12, 0, 0);
    HuPrcSleep(30);
    MBMotionShiftSet(last5_guest, 1, 0, 5, 2);
    if (last5_guestNo != GUEST_WHOMP && last5_guestNo != GUEST_BOWSER) {
        move = MBModelPathCreate(last5_guest, 30.0f, 1, &last5_guestWalkPos);
    } else {
        move = MBModelPathCreate(last5_guest, 10.0f, 1, &last5_guestFlyPos);
    }
    while (TRUE) {
        if (MBModelPathStep(move)) {
            break;
        }
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    MBMotionShiftSet(last5_guest, 0, 0, 5, 2);
    HuVecCopyXYZ(&pos, gCameraList->pos.x, last5_guest->coords.y, gCameraList->pos.z);
    MBModelTurnCreate(last5_guest, &pos, 10);
    last5_signal = 2;
    HuPrcSleep(30);

    if (GwSystem.current_board_index == 5) {
        HuAudFXPlay(0x122);
        if (last5_tieNum == 1) {
            last5_message = 0x2B5;
            last5_messageX = 150;
            last5_messageY = 50;
            last5_messageType = MESSAGE_PLAIN;
        } else {
            last5_message = 0x2B6;
            last5_messageX = 150;
            last5_messageY = 50;
            last5_messageType = MESSAGE_PREDICTION;
        }
    } else {
        if (last5_guestNo == GUEST_KOOPA_1) {
            MBMotionShiftSet(last5_guest, 3, 0, 5, 2);
            HuAudFXPlay(0xE6);
        }
        if (last5_guestNo == GUEST_KOOPA_2) {
            MBMotionShiftSet(last5_guest, 3, 0, 5, 2);
            HuAudFXPlay(0xE7);
            HuPrcSleep(4);
            HuAudFXPlay(0xE7);
        }
        if (last5_guestNo == GUEST_WHOMP) {
            HuAudFXPlay(0xEA);
        }
        last5_message = last5_guestMessages[last5_guestNo] + 0x2A7;
        last5_messageX = 150;
        last5_messageY = 50;
        if (last5_guestNo == GUEST_WHOMP) {
            last5_messageType = MESSAGE_PLAIN;
        } else {
            last5_messageType = MESSAGE_PREDICTION;
        }
    }
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        MBMotionShiftSet(last5_guest, 2, 0, 5, 2);
    }
    if (last5_guestNo == GUEST_KOOPA_1 || last5_guestNo == GUEST_KOOPA_2) {
        MBMotionShiftSet(last5_guest, 0, 0, 5, 2);
    }
    last5_shownPlayer = last5_predictedPlayer;
    last5_PanelMoveStart(0);
    while (TRUE) {
        if (last5_signal != 0) {
            break;
        }
        HuPrcVSleep();
    }

    HuVecCopyXYZ(&pos, gCameraList->pos.x, 0.0f, gCameraList->pos.z);
    MBModelTurnCreate(last5_host, &pos, 10);
    HuPrcSleep(10);
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B7;
    } else {
        last5_message = 0x2AA;
    }
    last5_messageX = 70;
    last5_messageY = 90;
    last5_flags &= ~1;
    last5_messageType = MESSAGE_PRESENT;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    MBCoinTakeCreate(last5_predictedPlayer, 10);
    HuPrcSleep(30);
    last5_PanelMoveStart(1);
    HuVecCopyXYZ(&pos, last5_guestStartPos.x, 0.0f, last5_guestStartPos.z);
    MBModelTurnCreate(last5_guest, &pos, 10);
    HuPrcSleep(10);
    if (GwSystem.current_board_index != 5) {
        MBMotionShiftSet(last5_guest, 1, 0, 5, 2);
    }
    if (last5_guestNo != GUEST_WHOMP && last5_guestNo != GUEST_BOWSER) {
        move = MBModelPathCreate(last5_guest, 35.0f, 1, &last5_guestStartPos);
    } else {
        omAddPrcObj(last5_HostLook, 0x12, 0, 0);
        move = MBModelPathCreate(last5_guest, 10.0f, 1, &last5_guestStartPos);
    }
    while (TRUE) {
        if (MBModelPathStep(move)) {
            break;
        }
        HuPrcVSleep();
    }
    HuMemMemoryFreePerm(move);
    while (TRUE) {
        if (last5_signal != 0) {
            break;
        }
        HuPrcVSleep();
    }
    if (last5_guestNo == GUEST_WHOMP || last5_guestNo == GUEST_BOWSER) {
        last5_signal = 2;
        HuPrcVSleep();
        HuVecCopyXYZ(&pos, gCameraList->pos.x, 0.0f, gCameraList->pos.z);
        MBModelTurnCreate(last5_host, &pos, 10);
    }
    HuPrcSleep(30);
    if (GwSystem.current_board_index == 5) {
        last5_message = 0x2B8;
    } else {
        last5_message = 0x2AB;
    }
    last5_messageX = 65;
    last5_messageY = 90;
    last5_flags |= 1;
    last5_messageType = MESSAGE_PLAIN;
    omAddPrcObj(last5_MessageShow, 0x12, 0, 0);
    WAIT_SIGNAL();
    if (GwSystem.current_board_index == 5) {
        MBMotionShiftSet(last5_host, 2, 0, 5, 2);
        HuPrcSleep(45);
    }
    last5_ExitStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// A panel with a player falls in.
void last5_PanelIn(void) {
    s32 startY[4] = { -197, -133, -74, -19 };
    s32 endY[4] = { 16, 75, 132, 186 };
    f32 startSpeed[4] = { 29.4f, 29.4f, 29.4f, 29.4f };
    s32 index;
    s16 x;
    s16 y;
    f32 speed;
    f32 accel;
    s32 player;

    index = last5_nextPanelNo;
    x = 24;
    y = startY[index];
    speed = startSpeed[index];
    accel = -2.1f;
    player = last5_RankPlayerGet(last5_rank);
    while (TRUE) {
        MBStatusPosSet(player, x, y);
        y = y + speed;
        speed += accel;
        if (speed < 0.0f && endY[index] >= y) {
            y = endY[index];
            MBStatusPosSet(player, x, y);
            last5_nextPanelNo++;
            last5_signal = 1;
            omDelPrcObj(NULL);
        }
        HuPrcVSleep();
    }
}

// Shows a message with a number or a name.
void last5_MessageShow(void) {
    s16 size[2];
    char num[256];
    char name[256];
    s16 window;
    s32 player;

    if (last5_messageType == MESSAGE_NUMBER) {
        sprintf(num, "%d", last5_messageNumber);
        HuWinInsertMesSizeSet((u32)num, 0);
    }
    if (last5_messageType == MESSAGE_NUMBER_PLAYER) {
        sprintf(num, "%d", last5_messageNumber);
        sprintf(name, "%c%c", 0x18, gPlayers[last5_predictedPlayer].character);
        HuWinInsertMesSizeSet((u32)name, 0);
        HuWinInsertMesSizeSet((u32)num, 1);
        HuWinInsertMesSizeSet((u32)name, 2);
    }
    if (last5_messageType == MESSAGE_RANKED_PLAYER) {
        player = last5_RankPlayerGet(last5_rank);
        last5_message = MBPlayerRankGet(player) + 0x2A2;
        sprintf(num, "%c%c", 0x18, gPlayers[player].character);
        HuWinInsertMesSizeSet((u32)num, 0);
    }
    if (last5_messageType == MESSAGE_GUEST) {
        HuWinInsertMesSizeSet(last5_guestNo + 0x2AC, 0);
    }
    if (last5_messageType == MESSAGE_PREDICTION) {
        sprintf(num, "%c%c", 0x18, gPlayers[last5_predictedPlayer].character);
        HuWinInsertMesSizeSet((u32)num, 0);
    }
    if (last5_messageType == MESSAGE_PRESENT) {
        sprintf(num, "%c%c", 0x18, gPlayers[last5_predictedPlayer].character);
        HuWinInsertMesSizeSet((u32)num, 0);
        HuWinInsertMesSizeSet(last5_guestNo + 0x2AC, 1);
    }
    HuWinMesMaxSizeGet(1, size, last5_message);
    window = last5_WinCreate(last5_messageX, last5_messageY, size[0], size[1], 0, 0, 200);
    if (last5_flags & 1) {
        MBWinSpinOpen(window);
    }
    if (last5_messageType == MESSAGE_NUMBER || last5_messageType == MESSAGE_RANKED_PLAYER || last5_messageType == MESSAGE_GUEST || last5_messageType == MESSAGE_PREDICTION) {
        HuWinInsertMesSet(window, (u32)num, 0);
    }
    if (last5_messageType == MESSAGE_NUMBER_PLAYER) {
        HuWinInsertMesSet(window, (u32)name, 0);
        HuWinInsertMesSet(window, (u32)num, 1);
        HuWinInsertMesSet(window, (u32)name, 2);
    }
    if (last5_messageType == MESSAGE_GUEST) {
        HuWinInsertMesSet(window, last5_guestNo + 0x2AC, 0);
    }
    if (last5_messageType == MESSAGE_PRESENT) {
        HuWinInsertMesSet(window, (u32)num, 0);
        HuWinInsertMesSet(window, last5_guestNo + 0x2AC, 1);
    }
    HuWinMesClear(window);
    HuWinMesSet(window, last5_message, -1, -1);
    MBWinAnyInputWait(window);
    while (TRUE) {
        if (last5_flags & 1) {
            MBWinSpinClose(window);
        } else {
            HuWinKill(window);
        }
        last5_signal = 1;
        omDelPrcObj(NULL);
        HuPrcVSleep();
    }
}

// Opens a message window.
s16 last5_WinCreate(s16 x, s16 y, s16 w, s16 h, s16 arg4, s16 flags, s16 speed) {
    s16 window;

    window = HuWinCreate(x, y, w, h, arg4, flags);
    HuWinAttrChange(window, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(window, 0);
    HuWinStub(window);
    HuWinBGTPLvlSet(window, speed);
    if (last5_shownPlayer2 != -1) {
        HuWinPadMaskSet(window, (1 << gPlayers[last5_shownPlayer].port) | (1 << gPlayers[last5_shownPlayer2].port));
    } else {
        HuWinPadMaskSet(window, 1 << gPlayers[last5_shownPlayer].port);
    }
    return window;
}

// Sorts the players by place.
void last5_RankSort(void) {
    s32 score[4];
    s32 i;
    s32 j;
    s32 temp;

    for (i = 0; i < 4; i++) {
        score[i] = MBPlayerRankGet(i) * 4 + i;
        last5_ranking[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = i; j < 4; j++) {
            if (score[i] > score[j]) {
                temp = score[j];
                score[j] = score[i];
                score[i] = temp;
                temp = last5_ranking[j];
                last5_ranking[j] = last5_ranking[i];
                last5_ranking[i] = temp;
            }
        }
    }
}

// Player at a place.
s32 last5_RankPlayerGet(s32 index) {
    return last5_ranking[index];
}

// Moves the panels of the players to their places; the one of shownPlayer has its own place.
void last5_PanelMoveStart(s32 no) {
    BoardStatus *status;
    omObjData *obj;
    s32 *work;
    s32 count;
    s32 slot;
    s32 i;

    last5_signal = 0;
    obj = omAddObj(18, 0, 0, -1, last5_PanelMoveMain);
    work = obj->data = HuMemAllocTag(8, OM_OBJ_TAG);
    work[0] = no;
    count = 0;
    for (i = 0; i < 4; i++) {
        if (last5_isPanelShown[i] != 0) {
            status = &mbStatusData[i];
            if (i == last5_shownPlayer) {
                slot = 3;
            } else if (i == last5_shownPlayer2) {
                slot = 2;
            } else {
                slot = count;
                last5_panelPlayers[slot] = i;
                count = slot + 1;
            }
            if (last5_panelMoves[no].pos[slot][0] != -1) {
                status->xPos = last5_panelMoves[no].pos[slot][0];
            }
            if (last5_panelMoves[no].pos[slot][1] != -1) {
                status->yPos = last5_panelMoves[no].pos[slot][1];
            }
            MBStatusPosSet(i, status->xPos, status->yPos);
            status->moveFrames = last5_panelMoves[no].time - 1;
            if (last5_panelMoves[no].pos[slot][2] != -1) {
                status->targetX = last5_panelMoves[no].pos[slot][2];
            }
            if (last5_panelMoves[no].pos[slot][3] != -1) {
                status->targetY = last5_panelMoves[no].pos[slot][3];
            }
            status->speedX = status->accelX = 2.0f * (status->targetX - status->xPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
            status->speedY = status->accelY = 2.0f * (status->targetY - status->yPos) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        }
    }
    if (last5_isVsSprMoving == 1) {
        status = &mbStatusData[last5_shownPlayer];
        mbVsSprVel.x = mbStatusMoveAccel.x = status->accelX;
        mbVsSprVel.y = mbStatusMoveAccel.y = status->accelY;
        mbStatusMoveTime = last5_panelMoves[no].time - 1;
    }
}

// Waits until all panels are in place.
void last5_PanelMoveMain(omObjData *obj) {
    s32 done = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (last5_isPanelShown[i] != 0) {
            BoardStatus *status = &mbStatusData[i];

            if (status->moveFrames == 0) {
                status->xPos = status->targetX;
                status->yPos = status->targetY;
                done++;
            }
        }
    }
    if (done == last5_panelNum) {
        last5_signal = 1;
        omDelObj(obj);
    }
}

// Starts the end of the scene.
void last5_ExitStart(void) {
    omAddObj(16, 0, 0, -1, last5_FadeOut);
}

// Fades out after the message.
void last5_FadeOut(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(45);
        obj->func = last5_FadeOutWait;
    }
}

// Leaves the scene when the fade is over.
void last5_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        MBBackKill();
        MBBackClose();
        MBMotionEndShiftClose();
        GMesGlyphKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// The host keeps turning to the guest until the signal is 2.
void last5_HostLook(void) {
    Vec pos;

    while (last5_signal != 2) {
        HuVecCopyXYZ(&pos, last5_guest->coords.x, 0.0f, last5_guest->coords.z);
        MBModelTurnCreate(last5_host, &pos, 10);
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}
