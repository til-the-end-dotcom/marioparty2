/*
 * The opening of the rules board: the players jump out of the pipe, the guide welcomes them and the dice give the
 * order of the turns. Mario Party 3 has the same scene (overlay opboardtutorial).
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/mgobj.h"
#include "libfuncs.h"
#include "game/gamework_data.h"

extern s16 opBoardTutorial_MesWin; // window of the messages
extern s8 opBoardTutorial_BoardNo; // number of the board
extern Vec opBoardTutorial_PipePos; // place of the pipe
extern Vec opBoardTutorial_GuidePos; // place of the guide
extern Vec opBoardTutorial_PlayerPos[]; // places of the players
extern Vec opBoardTutorial_GuideJumpPos; // where the guide lands
extern Vec opBoardTutorial_PlayerJumpPos[]; // where the players land
extern s32 *opBoardTutorial_PlayerMotionTbl[]; // motions of each character
extern s32 opBoardTutorial_GuideMotions[]; // motions of the guide
extern omObjData *opBoardTutorial_SceneObjs[]; // objects of the scene
extern s32 opBoardTutorial_SceneSprs[]; // sprites of the scene
extern Object *opBoardTutorial_GuideObjs[]; // the guide and others
extern omObjData *opBoardTutorial_BoardObjs[]; // objects of the board
extern s32 opBoardTutorial_StatusF; // are the panels of the players there
extern s32 opBoardTutorial_TurnOrderMesF; // is that text there; never set in the game
extern s32 opBoardTutorial_DiceF; // are the Dice Blocks there
extern Process *opBoardTutorial_BoardProc; // task of the board
extern s32 opBoardTutorial_GuideUpF; // the guide has jumped up; the window is placed higher then
extern GAMEMES opBoardTutorial_TurnOrderMes; // a text that the game never makes

void opBoardTutorial_PlayerSwap(s32 playerA, s32 playerB);
void opBoardTutorial_CameraInit(void);
void opBoardTutorial_BoardInit(void);
void opBoardTutorial_Main(void);
void opBoardTutorial_QuitCheck(omObjData *);
void opBoardTutorial_Exit(omObjData *obj);
void opBoardTutorial_BoardKill(void);
void opBoardTutorial_CameraKill(void);
void opBoardTutorial_TalkWelcome(void);
void opBoardTutorial_TalkTurnOrder(void);

// Overlay entry.
void opBoardTutorial_OvlEntry(void) {
    opBoardTutorial_BoardNo = GwSystem.current_board_index;
    omInitObjMan(0x32, 0xA);
    opBoardTutorial_CameraInit();
    opBoardTutorial_BoardInit();
    HuWinInit();
    omAddPrcObj(opBoardTutorial_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, opBoardTutorial_QuitCheck);
}

// Swaps two players.
void opBoardTutorial_PlayerSwap(s32 playerA, s32 playerB) {
    GW_PLAYER *a;
    GW_PLAYER *b;
    void *temp;

    a = BoardPlayerGet(playerA);
    b = BoardPlayerGet(playerB);
    temp = HuMemMemoryAllocPerm(sizeof(GW_PLAYER));
    bcopy(a, temp, sizeof(GW_PLAYER));
    bcopy(b, a, sizeof(GW_PLAYER));
    bcopy(temp, b, sizeof(GW_PLAYER));
    HuMemMemoryFreePerm(temp);
}

// Sorts the players by their turn.
void opBoardTutorial_PlayerSort(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (gPlayers[j].turn > gPlayers[j + 1].turn) {
                opBoardTutorial_PlayerSwap(j, j + 1);
            }
        }
    }
}

// The guide jumps up and stays above.
void opBoardTutorial_GuideJumpUp(Object *obj) {
    HuPrcSleep(5);
    obj->velocity.y = 20.0f;
    obj->velocity.z = -2.5f;
    MBMotionSet(obj, 2, 0);
    HuPrcSleep(10);
    obj->velocity.y = 0.0f;
    obj->velocity.z = 0.0f;
    while (!MBMotionCheck(obj)) {
        HuPrcVSleep();
    }
    MBMotionSet(obj, 0, 2);
    opBoardTutorial_GuideUpF = 1;
}

// A figure jumps at its place.
void opBoardTutorial_FigureJump(Object *obj) {
    obj->velocity.y = 20.0f;
    obj->velocity.z = -3.0f;
    MBMotionSet(obj, 0, 0);
    HuPrcSleep(3);
    while (!MBMotionCheck(obj)) {
        HuPrcVSleep();
    }
    MBMotionSet(obj, -1, 2);
}

// The pipe appears and all players jump out.
void opBoardTutorial_PipeScene(void) {
    Vec dir;
    f32 speed[4];
    f32 step;
    Object *pipe;
    s32 i;
    s32 j;
    s32 stopped;

    pipe = MBModelCreate(14, NULL);
    HuVecCopy3F(&pipe->coords, &opBoardTutorial_PipePos);
    HuVecCopyXYZ(&pipe->scale, 0.0f, 0.0f, 0.0f);
    WipeColorSet(255, 255, 255);
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0x326);
    for (i = 0; i < 90; i += 10) {
        pipe->scale.z = 1.0f;
        pipe->scale.x = 1.0f;
        pipe->scale.y = sinf(i * (M_PI / 180.0));
        HuPrcVSleep();
    }

    opBoardTutorial_GuideObjs[0] = MBModelCreate(168, opBoardTutorial_GuideMotions);
    opBoardTutorial_GuideObjs[0]->flags |= 1;
    HuVecCopy3F(&opBoardTutorial_GuideObjs[0]->coords, &opBoardTutorial_PipePos);
    HuVecCopyXYZ(&opBoardTutorial_GuideObjs[0]->scale, 0.65f, 0.65f, 0.65f);
    opBoardTutorial_GuideObjs[0]->omObj1->rot.x = -10.0f;
    MBVecDirGet(&opBoardTutorial_GuideObjs[0]->coords, &Hu3DCameraCur->pos, &opBoardTutorial_GuideObjs[0]->rot);
    for (i = 0; i < 4; i++) {
        MBPlayerModelMotCreate(i, opBoardTutorial_PlayerMotionTbl[gPlayers[i].character]);
        HuVecCopy3F(&gPlayers[i].player_obj->coords, &opBoardTutorial_PipePos);
        gPlayers[i].flags |= 2;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &Hu3DCameraCur->pos, &gPlayers[i].player_obj->rot);
        MBMotionSet(gPlayers[i].player_obj, 0, 0);
        MBModelDispOff(gPlayers[i].player_obj);
        Hu3DMotionAttrChange(gPlayers[i].player_obj->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    }

    HuAudFXPlay(0x328);
    MBModelDispOn(opBoardTutorial_GuideObjs[0]);
    step = HuVecDistance(&opBoardTutorial_GuideObjs[0]->coords, &opBoardTutorial_GuideJumpPos) / 6.0f;
    MBVecDirGet(&opBoardTutorial_GuideObjs[0]->coords, &opBoardTutorial_GuideJumpPos, &dir);
    for (i = 0; i < 6; i++) {
        opBoardTutorial_GuideObjs[0]->coords.x += step * dir.x;
        opBoardTutorial_GuideObjs[0]->velocity.x += step * dir.y;
        opBoardTutorial_GuideObjs[0]->coords.z += step * dir.z;
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        HuAudFXPlay(0x328);
        MBMotionSet(gPlayers[i].player_obj, 0, 0);
        MBModelDispOn(gPlayers[i].player_obj);
        step = HuVecDistance(&gPlayers[i].player_obj->coords, &opBoardTutorial_PlayerJumpPos[i]) / 6.0f;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &opBoardTutorial_PlayerJumpPos[i], &dir);
        for (j = 0; j < 6; j++) {
            gPlayers[i].player_obj->coords.x += step * dir.x;
            gPlayers[i].player_obj->velocity.x += step * dir.y;
            gPlayers[i].player_obj->coords.z += step * dir.z;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x327);
    for (i = 90; i >= 0; i -= 10) {
        pipe->scale.y = sinf(i * (M_PI / 180.0));
        HuPrcVSleep();
    }
    MBModelKill(pipe);

    speed[0] = 0.59f;
    speed[1] = 1.21f;
    speed[2] = 0.77f;
    speed[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj->coords.x = opBoardTutorial_PlayerPos[i].x;
        gPlayers[i].player_obj->coords.z = opBoardTutorial_PlayerPos[i].z;
    }
    while (TRUE) {
        stopped = 0;
        for (i = 0; i < 4; i++) {
            gPlayers[i].player_obj->velocity.x -= speed[i];
            if (gPlayers[i].player_obj->velocity.x <= 0.0f) {
                gPlayers[i].player_obj->velocity.x = 0.0f;
                if (speed[i] != 0.0f) {
                    MBMotionShiftSet(gPlayers[i].player_obj, 2, 0, 5, 2);
                }
                speed[i] = 0.0f;
                stopped++;
            }
            speed[i] *= 1.1f;
        }
        if (stopped == 4) {
            break;
        }
        HuPrcVSleep();
    }

    speed[0] = 50.0f;
    opBoardTutorial_GuideObjs[0]->coords.x = opBoardTutorial_GuidePos.x;
    opBoardTutorial_GuideObjs[0]->coords.y = opBoardTutorial_GuidePos.y;
    opBoardTutorial_GuideObjs[0]->coords.z = opBoardTutorial_GuidePos.z;
    opBoardTutorial_GuideObjs[0]->velocity.x = 700.0f;
    MBVecDirGet(&opBoardTutorial_GuideObjs[0]->coords, &Hu3DCameraCur->pos, &opBoardTutorial_GuideObjs[0]->rot);
    for (;; HuPrcVSleep()) {
        opBoardTutorial_GuideObjs[0]->velocity.x -= speed[0];
        if (opBoardTutorial_GuideObjs[0]->velocity.x <= 0.0f) {
            opBoardTutorial_GuideObjs[0]->velocity.x = 0.0f;
            break;
        }
    }
    MBMotionSet(opBoardTutorial_GuideObjs[0], 0, 2);
}

// The guide jumps and the Dice Blocks of all players appear.
void opBoardTutorial_DiceCreate(void) {
    s32 i;

    opBoardTutorial_FigureJump(opBoardTutorial_GuideObjs[0]);
    opBoardTutorial_DiceF = 1;
    MBDiceInit();
    MBDiceValInit();
    for (i = 0; i < 4; i++) {
        MBDiceBlockCreate(i);
        MBDiceNumberSprCreate(i);
    }
    MBDiceTurnOrderSet();
    HuPrcSleep(20);
}

// Runs the scene.
void opBoardTutorial_Main(void) {
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    opBoardTutorial_PipeScene();
    PlayMusic(5);
    opBoardTutorial_TalkWelcome();
    opBoardTutorial_DiceCreate();
    opBoardTutorial_TalkTurnOrder();
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Leaves the overlay.
void opBoardTutorial_Exit(omObjData *obj) {
    s32 i;

    if (WipeStatGet() == 0) {
        opBoardTutorial_CameraKill();
        opBoardTutorial_BoardKill();
        HuWinAllKill();
        if (opBoardTutorial_StatusF != 0) {
            MBStatusClose();
        }
        if (opBoardTutorial_TurnOrderMesF != 0) {
            GMesKillAllSpr(&opBoardTutorial_TurnOrderMes);
        }
        for (i = 0; i < 16; i++) {
            if (opBoardTutorial_SceneObjs[i] != NULL) {
                omDelObj(opBoardTutorial_SceneObjs[i]);
            }
        }
        omOvlReturnEx(1);
    }
}

// Fades out when the overlay has to end.
void opBoardTutorial_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        WipeColorSet(255, 255, 255);
        InitFadeOut(2, 20);
        obj->func = opBoardTutorial_Exit;
    }
}

// Prepares the figures.
void opBoardTutorial_BoardInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
}

// Removes the figures.
void opBoardTutorial_BoardKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    for (i = 0; i < 4; i++) {
        if (opBoardTutorial_SceneSprs[i] != -1) {
            Hu3DModelKill(opBoardTutorial_SceneSprs[i]);
            opBoardTutorial_SceneSprs[i] = -1;
        }
        if (opBoardTutorial_GuideObjs[i] != NULL) {
            MBModelKill(opBoardTutorial_GuideObjs[i]);
            opBoardTutorial_GuideObjs[i] = NULL;
        }
        if (opBoardTutorial_BoardObjs[i] != NULL) {
            omDelObj(opBoardTutorial_BoardObjs[i]);
            opBoardTutorial_BoardObjs[i] = NULL;
        }
    }
    if (opBoardTutorial_DiceF != 0) {
        MBDiceKillAll();
    }
    if (opBoardTutorial_BoardProc != NULL) {
        omDelPrcObj(opBoardTutorial_BoardProc);
    }
    MBMotionEndShiftClose();
}

// Sets up the camera.
void opBoardTutorial_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBBackLoad(60);
    MBCameraNearFarSet(200.0f, 2500.0f);
}

// Removes the camera.
void opBoardTutorial_CameraKill() {
    MBBackKill();
    MBBackClose();
}

// Creates the window for the talk.
void opBoardTutorial_WinCreate(void) {
    if (opBoardTutorial_GuideUpF == 0) {
        opBoardTutorial_MesWin = HuWinStyledCreate(80, 202, 3);
    } else {
        opBoardTutorial_MesWin = HuWinStyledCreate(80, 164, 3);
    }
}

// Removes the window for the talk.
void opBoardTutorial_WinKill(void) {
    HuWinStyledClose(opBoardTutorial_MesWin, 1);
    HuWinStyledKill(opBoardTutorial_MesWin);
}

// First message.
void opBoardTutorial_TalkWelcome(void) {
    opBoardTutorial_WinCreate();
    HuWinMesSet(opBoardTutorial_MesWin, 0x61C, -1, -1);
    HuWinMesSpeedSet(opBoardTutorial_MesWin, 0);
    HuWinStyledOpen(opBoardTutorial_MesWin, 1);
    MBDlgWinChoiceWait(opBoardTutorial_MesWin);
    opBoardTutorial_WinKill();
}

// Throws the dice for the order of the players.
void opBoardTutorial_TalkTurnOrder(void) {
    s32 timer[4];
    u8 state[4];
    u8 hits[4];
    u8 order[4];
    s32 i;
    s32 j;
    s32 value;

    opBoardTutorial_WinCreate();
    HuWinMesSet(opBoardTutorial_MesWin, 0x61D, -1, -1);
    HuWinMesSpeedSet(opBoardTutorial_MesWin, 0);
    HuWinStyledOpen(opBoardTutorial_MesWin, 1);
    MBDlgWinChoiceWait(opBoardTutorial_MesWin);
    opBoardTutorial_WinKill();
    for (i = 0; i < 4; i++) {
        switch (gPlayers[i].character) {
            case 0:
                value = 10;
                break;
            case 1:
                value = (rand8() & 3) + 6;
                break;
            case 2:
                value = (rand8() & 3) + 2;
                break;
            case 3:
            case 4:
                value = 1;
                break;
            default:
                value = 5;
                break;
        }
        MBDiceValForceSet(i, value);
    }
    for (i = 0; i < 4; i++) {
        state[i] = 1;
        hits[i] = 0;
        timer[i] = 10;
    }
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            timer[i]--;
            if (state[i] == 1) {
                if ((gPlayers[i].flags & PLAYER_IS_CPU) ? (timer[i] <= 0) : (HuPadBtnDown[gPlayers[i].port] & A_BUTTON)) {
                    state[i] = 2;
                    MBMotionSet(gPlayers[i].player_obj, 5, 0);
                    MBMotionEndShiftSet(gPlayers[i].player_obj, 2, 2);
                }
            } else if (state[i] == 2) {
                hits[i]++;
                if (hits[i] == 5) {
                    MBDiceBlockHit(i);
                    state[i] = 0;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (state[i] != 0) {
                break;
            }
        }
        if (i == 4) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        state[i] = MBDiceValGet(i);
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (state[i] < state[j]) {
                timer[0] = state[i];
                state[i] = state[j];
                state[j] = timer[0];
                timer[0] = order[i];
                order[i] = order[j];
                order[j] = timer[0];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        gPlayers[order[i]].turn = i;
        MBDiceNumberObjKill(i);
    }
    opBoardTutorial_PlayerSort();
    MBStatusInit();
    opBoardTutorial_StatusF = 1;
    for (i = 0; i < 4; i++) {
        MBStatusDispSideSet(i, 1);
    }
    HuPrcSleep(5);
    opBoardTutorial_WinCreate();
    HuWinMesSet(opBoardTutorial_MesWin, 0x61E, -1, -1);
    HuWinMesSpeedSet(opBoardTutorial_MesWin, 0);
    HuWinStyledOpen(opBoardTutorial_MesWin, 1);
    MBDlgWinChoiceWait(opBoardTutorial_MesWin);
    for (i = 0; i < 4; i++) {
        if (i != 0) {
            opBoardTutorial_WinCreate();
        } else {
            HuWinMesClear(opBoardTutorial_MesWin);
        }
        HuWinMesSet(opBoardTutorial_MesWin, i + 0x61F, -1, -1);
        HuWinMesSpeedSet(opBoardTutorial_MesWin, 0);
        if (i != 0) {
            HuWinStyledOpen(opBoardTutorial_MesWin, 1);
        }
        MBDlgWinChoiceWait(opBoardTutorial_MesWin);
        opBoardTutorial_WinKill();
        MBMotionShiftSetQuick(gPlayers[i].player_obj, 6, 0);
        CharFXPlay(0x103, gPlayers[i].character);
        MBDiceNumberKill(order[i]);
        MBStatusDispMoveSet(i + 10);
        if (i == 2) {
            opBoardTutorial_GuideJumpUp(opBoardTutorial_GuideObjs[0]);
        }
        while (MBStatusMoveCheck()) {
            HuPrcVSleep();
        }
        HuPrcSleep((i == 2) ? 10 : 20);
    }
    opBoardTutorial_WinCreate();
    HuWinMesSet(opBoardTutorial_MesWin, 0x623, -1, -1);
    HuWinMesSpeedSet(opBoardTutorial_MesWin, 0);
    HuWinStyledOpen(opBoardTutorial_MesWin, 1);
    MBDlgWinChoiceWait(opBoardTutorial_MesWin);
    opBoardTutorial_WinKill();
    MBDiceKillAll();
}
