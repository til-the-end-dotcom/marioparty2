/*
 * The opening of a board: the title with the players who run past, a short scene on the board, then the pipe, the
 * picture of Bowser and the dice for the order of the turns. START skips the first two if they were seen before.
 *
 * The scenes are in the other files, one entry of every table per board:
 * 364580.c Western Land, 365650.c Pirate Land, 366740.c Horror Land, 367540.c Space Land and Mystery Land, 3693E0.c
 * Bowser Land, 36A4B0.c the figures of Rules Land.
 * Mario Party 3 has the same scene (overlay opboard).
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "PR/os_libc.h"
#include "game/audio.h"
#include "game/hmfman.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_55.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/gamework_data.h"

/* the dice every player hits to find the turn order, and what is left of it */
typedef struct IntroDice {
    /* 0x00 */ s32 state[4]; /* 1 rolling, 2 hit, 0 stopped; later the number */
    /* 0x10 */ s32 count[4];
    /* 0x20 */ s32 delay[4];
    /* 0x30 */ s32 player[4];
} IntroDice; // sizeof 0x40

typedef struct IntroPlayers {
    /* 0x00 */ s32 done[4];
    /* 0x10 */ s32 wait[4];
    /* 0x20 */ f32 speed[4];
} IntroPlayers; // sizeof 0x30

extern s32 opBoard_DiceF; // scene with the dice block
extern s32 opBoard_Run1DoneCount; // how many players are done with the first way
extern s16 opBoard_Run2ReadyF[5]; // the figure for the second way is loaded, 4 is the guide
extern s32 opBoard_BoardFlagTbl[INTRO_BOARD_MAX]; // flag of each board
extern void (*opBoard_InitTbl[INTRO_BOARD_MAX])(void); // loads the figures, by board
extern void (*opBoard_PlayerTbl[INTRO_BOARD_MAX])(s32); // loads a player in the costume, by board
extern void (*opBoard_TitleTbl[INTRO_BOARD_MAX - 1])(void); // shows the title, by board
extern IntroPath opBoard_RunPath1[5]; // first way past the title: the guide, then the players
extern IntroPath opBoard_RunPath2[5]; // second way, in costume
extern Vec opBoard_RunEndPos; // where the players leave
extern s32 opBoard_RunDoneCount; // how many figures are done with both ways
extern IntroPath opBoard_BowserRunPath1[5]; // first way in Bowser Land: Baby Bowser, then the players
extern IntroPath opBoard_BowserRunPath2[5]; // second way: Bowser, then the players
extern Vec opBoard_BowserRunEndPos; // where all of them leave
extern void (*opBoard_SceneTbl[INTRO_BOARD_MAX])(void); // the scene on the board, by board
extern s32 opBoard_BackTbl[INTRO_BOARD_MAX]; // background of each board
extern void (*opBoard_PictureInTbl[INTRO_BOARD_MAX])(void); // shows the picture of Bowser, by board
extern void (*opBoard_PictureOutTbl[INTRO_BOARD_MAX])(void); // takes it away, by board
extern s32 opBoard_PipeMes1[INTRO_BOARD_MAX]; // first message at the pipe, by board
extern s32 opBoard_PipeMes2[INTRO_BOARD_MAX]; // second message at the pipe, about Bowser, by board
extern Vec opBoard_PipePos[INTRO_BOARD_MAX]; // place of the pipe on each board
extern Vec opBoard_PipeGuideLandPos; // highest point of the jump of the guide
extern Vec opBoard_PipeGuideGoalPos; // where the guide walks
extern Vec opBoard_PipePlayerLandPos[4]; // highest points of the jumps of the players
extern Vec opBoard_PipePlayerStartPos[4]; // where the players come down
extern Vec opBoard_PipePlayerMidPos[4]; // first place they walk to
extern Vec opBoard_PipePlayerGoalPos[4]; // second place they walk to
extern s16 opBoard_MesSize[4]; // size of the message window
extern s32 opBoard_RunDoneF[6]; // who is done with both ways, 4 is the guide

void opBoard_Main(void);
void opBoard_Exit(void);
void opBoard_RunScenePlay(void);
void opBoard_BoardScenePlay(void);
void opBoard_PipeScene(void);
void opBoard_DiceScene(void);
void opBoard_CoinGive(void);
void opBoard_PlayerSort(void);
void opBoard_PlayerSwap(s32 player1, s32 player2);
void opBoard_CameraMain(void);
void opBoard_MotionAfterMain(omObjData *obj);
s32 opBoard_MotionAfter(Object *obj, s16 motionNo, s16 attr, u8 count);
void opBoard_BowserPictureOut(void);

void opBoard_OvlEntry(void);
void opBoard_StartCheck(omObjData *obj);
void opBoard_QuitCheck(omObjData *obj);
void opBoard_GuideRun(void);
void opBoard_PlayerRun(void);
void opBoard_BowserGuideRun(void);
void opBoard_BowserPlayerRun(void);

// Overlay entry: the opening of a board.
void opBoard_OvlEntry(void) {
    omInitObjMan(40, 12);
    omSysObjInit();
    opBoard_Picture = NULL;
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    MBSprSlotInit();
    MBDiceInit();
    HuAudSeqStop();
    HuWinInit();
    omAddPrcObj(opBoard_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, opBoard_QuitCheck);
    opBoard_SkipObj = omAddObj(900, 0, 0, -1, opBoard_StartCheck);
    opBoard_SkipObj->work[0] = 0;
    opBoard_BoardNo = GwSystem.current_board_index;
}

// Runs the opening.
void opBoard_Main(void) {
    opBoard_RunScenePlay();
    if (opBoard_BoardNo != 6) {
        opBoard_BoardScenePlay();
    }
    opBoard_PipeScene();
    opBoard_DiceScene();
    opBoard_CoinGive();
    HuAudSeqFadeOut(40);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    opBoard_Exit();
    omOvlKill();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// START skips the intro of a board that was seen before.
void opBoard_StartCheck(omObjData *obj) {
    s32 i;

    if (_CheckFlag(opBoard_BoardFlagTbl[opBoard_BoardNo]) != 0 && opBoard_SkipF != 0) {
        for (i = 0; i < 4; i++) {
            if (!(gPlayers[i].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[i].port] & START_BUTTON)) {
                obj->work[0] = 1;
            }
        }
    }
}

// Leaves when the scene is stopped.
void opBoard_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        opBoard_Exit();
    }
}

// Frees everything and leaves.
void opBoard_Exit(void) {
    MBBackKill();
    MBBackClose();
    MBDiceKillAll();
    if (opBoard_BoardNo == 5) {
        opBoard_BowserPictureOut();
    }
    MBMotionEndShiftClose();
    HuWinAllKill();
    if (opBoard_DiceF != 0) {
        MBStatusClose();
    }
    omOvlReturnEx(1);
}

// Plays the title with the players who run past, first in their usual clothes, then in costume.
void opBoard_RunScenePlay(void) {
    Process *procs[5];
    Process *camera;
    Process *parent;
    s32 i;

    camera = omAddPrcObj(opBoard_CameraMain, 0x1001, 0x2000, 0);
    opBoard_InitTbl[opBoard_BoardNo]();
    if (opBoard_BoardNo == 6) {
        return;
    }
    opBoard_TitleTbl[opBoard_BoardNo]();
    parent = HuPrcCurrentGet();
    for (i = 0; i < 5; i++) {
        opBoard_RunDoneF[i] = 0;
    }
    if (opBoard_BoardNo != 5) {
        procs[4] = omAddChildPrcObj(opBoard_GuideRun, 0x5001, 0x2000, 0, parent);
        for (i = 0; i < 4; i++) {
            procs[i] = omAddChildPrcObj(opBoard_PlayerRun, 0x5001, 0x2000, 0, parent);
            procs[i]->user_data = (void *)i;
        }
    } else {
        procs[4] = omAddChildPrcObj(opBoard_BowserGuideRun, 0x5001, 0x2000, 0, parent);
        for (i = 0; i < 4; i++) {
            procs[i] = omAddChildPrcObj(opBoard_BowserPlayerRun, 0x5001, 0x2000, 0, parent);
            procs[i]->user_data = (void *)i;
        }
    }
    while (opBoard_RunDoneCount < 5 && opBoard_SkipObj->work[0] != 1) {
        HuPrcVSleep();
    }
    if (opBoard_SkipObj->work[0] == 1) {
        for (i = 0; i < 5; i++) {
            if (opBoard_RunDoneF[i] == 0) {
                omDelPrcObj(procs[i]);
            }
        }
    } else {
        WipeColorSet(255, 255, 255);
        InitFadeOut(0, 20);
        HuPrcSleep(20);
        HuAudSeqFadeOut(20);
    }
    if (opBoard_SkipObj->work[0] == 1) {
        for (i = 0; i < 4; i++) {
            if (opBoard_Run2ReadyF[i] != 1) {
                if (opBoard_BoardNo != 5) {
                    MBModelKill(gPlayers[i].player_obj);
                    opBoard_PlayerTbl[opBoard_BoardNo](i);
                }
                MBModelDispOff(gPlayers[i].player_obj);
                opBoard_Run2ReadyF[i] = 1;
            }
        }
        if (opBoard_Run2ReadyF[4] == 0) {
            MBModelKill(opBoard_Run1GuideObj);
            opBoard_Run2ReadyF[4] = 1;
        }
    }
    espKill(opBoard_TitleSpr);
    espKill(opBoard_SkipSpr);
    omDelPrcObj(camera);
    for (i = 0; i < 4; i++) {
        MBModelDispOff(gPlayers[i].player_obj);
    }
    MBModelDispOff(opBoard_GuideObj);
}

// The guide runs past the title twice.
void opBoard_GuideRun(void) {
    MBMotionSet(opBoard_Run1GuideObj, 0, 2);
    opBoard_Run1GuideObj->coords.x = opBoard_RunPath1[0].start.x;
    opBoard_Run1GuideObj->coords.y = opBoard_RunPath1[0].start.y;
    opBoard_Run1GuideObj->coords.z = opBoard_RunPath1[0].start.z;
    MBModelDispOn(opBoard_Run1GuideObj);
    while (MBModelMoveStepKeep(opBoard_Run1GuideObj, &opBoard_RunPath1[0].end, 35.0f) != 1) {
        HuPrcVSleep();
    }
    MBModelKill(opBoard_Run1GuideObj);
    MBMotionSet(opBoard_GuideObj, 0, 2);
    opBoard_GuideObj->coords.x = opBoard_RunPath2[0].start.x;
    opBoard_GuideObj->coords.y = opBoard_RunPath2[0].start.y;
    opBoard_GuideObj->coords.z = opBoard_RunPath2[0].start.z;
    MBModelDispOn(opBoard_GuideObj);
    opBoard_Run2ReadyF[4] = 1;
    HuPrcSleep(36);
    while (MBModelMoveStepKeep(opBoard_GuideObj, &opBoard_RunPath2[0].end, 20.0f) == 0) {
        HuPrcVSleep();
    }
    opBoard_RunDoneCount++;
    opBoard_RunDoneF[4] = 1;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// A player runs past the title, puts on the costume out of sight and comes back.
void opBoard_PlayerRun(void) {
    Vec pos;
    s32 player;
    u32 time;

    player = (s32)HuPrcCurrentGet()->user_data;
    MBMotionSet(gPlayers[player].player_obj, 4, 2);
    gPlayers[player].player_obj->coords.x = opBoard_RunPath1[player + 1].start.x;
    gPlayers[player].player_obj->coords.y = opBoard_RunPath1[player + 1].start.y;
    gPlayers[player].player_obj->coords.z = opBoard_RunPath1[player + 1].start.z;
    MBModelDispOn(gPlayers[player].player_obj);
    while (MBModelMoveStepKeep(gPlayers[player].player_obj, &opBoard_RunPath1[player + 1].end, 35.0f) != 1) {
        HuPrcVSleep();
    }
    gPlayers[player].player_obj->coords.x = opBoard_RunPath2[player + 1].start.x;
    gPlayers[player].player_obj->coords.y = opBoard_RunPath2[player + 1].start.y;
    gPlayers[player].player_obj->coords.z = opBoard_RunPath2[player + 1].start.z;
    opBoard_Run1DoneCount++;
    if (player == 3) {
        HuAudFXPlay(798);
    }
    for (time = 0; time < 36; time++) {
        if (opBoard_Run1DoneCount >= 4 && opBoard_Run2ReadyF[player] == 0) {
            pos.x = gPlayers[player].player_obj->coords.x;
            pos.y = gPlayers[player].player_obj->coords.y;
            pos.z = gPlayers[player].player_obj->coords.z;
            MBModelKill(gPlayers[player].player_obj);
            opBoard_PlayerTbl[opBoard_BoardNo](player);
            MBMotionSet(gPlayers[player].player_obj, 4, 2);
            gPlayers[player].player_obj->coords.x = pos.x;
            gPlayers[player].player_obj->coords.y = pos.y;
            gPlayers[player].player_obj->coords.z = pos.z;
            opBoard_Run2ReadyF[player] = 1;
        }
        HuPrcVSleep();
    }
    time = 0;
    while (MBModelMoveStepKeep(gPlayers[player].player_obj, &opBoard_RunPath2[player + 1].end, 20.0f) == 0) {
        time++;
        if (time == 15) {
            if (player == 0) {
                HuAudFXPlay(1204);
            }
        }
        if (opBoard_Run1DoneCount == 4 && opBoard_Run2ReadyF[player] == 0) {
            pos.x = gPlayers[player].player_obj->coords.x;
            pos.y = gPlayers[player].player_obj->coords.y;
            pos.z = gPlayers[player].player_obj->coords.z;
            MBModelKill(gPlayers[player].player_obj);
            opBoard_PlayerTbl[opBoard_BoardNo](player);
            MBMotionSet(gPlayers[player].player_obj, 4, 2);
            gPlayers[player].player_obj->coords.x = pos.x;
            gPlayers[player].player_obj->coords.y = pos.y;
            gPlayers[player].player_obj->coords.z = pos.z;
            opBoard_Run2ReadyF[player] = 1;
        }
        HuPrcVSleep();
    }
    pos.x = gPlayers[player].player_obj->coords.x;
    pos.y = gPlayers[player].player_obj->coords.y;
    pos.z = gPlayers[player].player_obj->coords.z - 100.0f;
    while (MBModelTurnStep(gPlayers[player].player_obj, &pos, 20.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(gPlayers[player].player_obj, 2, 0, 5, 2);
    HuPrcSleep(20);
    MBMotionSet(gPlayers[player].player_obj, 4, 2);
    while (MBModelTurnStep(gPlayers[player].player_obj, &opBoard_RunEndPos, 20.0f) == 0) {
        HuPrcVSleep();
    }
    while (MBModelMoveStepKeep(gPlayers[player].player_obj, &opBoard_RunEndPos, 20.0f) == 0) {
        HuPrcVSleep();
    }
    opBoard_RunDoneCount++;
    opBoard_RunDoneF[player] = 1;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Bowser Land: Baby Bowser runs past the title, then Bowser comes.
void opBoard_BowserGuideRun(void) {
    Vec pos;

    MBMotionSet(opBoard_GuideObj, 0, 2);
    opBoard_GuideObj->coords.x = opBoard_BowserRunPath1[0].start.x;
    opBoard_GuideObj->coords.y = opBoard_BowserRunPath1[0].start.y;
    opBoard_GuideObj->coords.z = opBoard_BowserRunPath1[0].start.z;
    MBModelDispOn(opBoard_GuideObj);
    while (MBModelMoveStepKeep(opBoard_GuideObj, &opBoard_BowserRunPath1[0].end, 40.0f) != 1) {
        HuPrcVSleep();
    }
    MBModelDispOff(opBoard_GuideObj);
    MBMotionSet(opBoard_Run1GuideObj, 0, 2);
    opBoard_Run1GuideObj->coords.x = opBoard_BowserRunPath2[0].start.x;
    opBoard_Run1GuideObj->coords.y = opBoard_BowserRunPath2[0].start.y;
    opBoard_Run1GuideObj->coords.z = opBoard_BowserRunPath2[0].start.z;
    MBModelDispOn(opBoard_Run1GuideObj);
    HuPrcSleep(36);
    while (MBModelMoveStepKeep(opBoard_Run1GuideObj, &opBoard_BowserRunPath2[0].end, 25.0f) == 0) {
        HuPrcVSleep();
    }
    pos.x = opBoard_Run1GuideObj->coords.x;
    pos.y = opBoard_Run1GuideObj->coords.y;
    pos.z = opBoard_Run1GuideObj->coords.z - 100.0f;
    while (MBModelTurnStep(opBoard_Run1GuideObj, &pos, 20.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(opBoard_Run1GuideObj, -1, 0, 5, 2);
    HuPrcSleep(20);
    MBMotionSet(opBoard_Run1GuideObj, 0, 2);
    while (MBModelTurnStep(opBoard_Run1GuideObj, &opBoard_BowserRunEndPos, 20.0f) == 0) {
        HuPrcVSleep();
    }
    while (MBModelMoveStepKeep(opBoard_Run1GuideObj, &opBoard_BowserRunEndPos, 25.0f) == 0) {
        HuPrcVSleep();
    }
    MBModelKill(opBoard_Run1GuideObj);
    opBoard_Run2ReadyF[4] = 1;
    opBoard_RunDoneCount++;
    opBoard_RunDoneF[4] = 1;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Bowser Land: a player runs past the title twice.
void opBoard_BowserPlayerRun(void) {
    Vec pos;
    s32 player;
    u32 time;

    player = (s32)HuPrcCurrentGet()->user_data;
    MBMotionSet(gPlayers[player].player_obj, 4, 2);
    gPlayers[player].player_obj->coords.x = opBoard_BowserRunPath1[player + 1].start.x;
    gPlayers[player].player_obj->coords.y = opBoard_BowserRunPath1[player + 1].start.y;
    gPlayers[player].player_obj->coords.z = opBoard_BowserRunPath1[player + 1].start.z;
    MBModelDispOn(gPlayers[player].player_obj);
    while (MBModelMoveStepKeep(gPlayers[player].player_obj, &opBoard_BowserRunPath1[player + 1].end, 40.0f) != 1) {
        HuPrcVSleep();
    }
    gPlayers[player].player_obj->coords.x = opBoard_BowserRunPath2[player + 1].start.x;
    gPlayers[player].player_obj->coords.y = opBoard_BowserRunPath2[player + 1].start.y;
    gPlayers[player].player_obj->coords.z = opBoard_BowserRunPath2[player + 1].start.z;
    opBoard_Run1DoneCount++;
    if (player == 3) {
        HuAudFXPlay(798);
    }
    for (time = 0; time < 36; time++) {
        if (opBoard_Run1DoneCount >= 4 && opBoard_Run2ReadyF[player] == 0) {
            pos.x = gPlayers[player].player_obj->coords.x;
            pos.y = gPlayers[player].player_obj->coords.y;
            pos.z = gPlayers[player].player_obj->coords.z;
            gPlayers[player].player_obj->coords.x = pos.x;
            gPlayers[player].player_obj->coords.y = pos.y;
            gPlayers[player].player_obj->coords.z = pos.z;
            opBoard_Run2ReadyF[player] = 1;
        }
        HuPrcVSleep();
    }
    time = 0;
    while (MBModelMoveStepKeep(gPlayers[player].player_obj, &opBoard_BowserRunPath2[player + 1].end, 25.0f) == 0) {
        time++;
        if (time == 1) {
            if (player == 0) {
                HuAudFXPlay(1204);
            }
        }
        if (opBoard_Run1DoneCount == 4 && opBoard_Run2ReadyF[player] == 0) {
            pos.x = gPlayers[player].player_obj->coords.x;
            pos.y = gPlayers[player].player_obj->coords.y;
            pos.z = gPlayers[player].player_obj->coords.z;
            gPlayers[player].player_obj->coords.x = pos.x;
            gPlayers[player].player_obj->coords.y = pos.y;
            gPlayers[player].player_obj->coords.z = pos.z;
            opBoard_Run2ReadyF[player] = 1;
        }
        HuPrcVSleep();
    }
    opBoard_RunDoneCount++;
    opBoard_RunDoneF[5] = 1;
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Plays the scene on the board, unless START was pressed.
void opBoard_BoardScenePlay(void) {
    if (opBoard_SkipObj->work[0] == 0) {
        PlayMusic(58);
        opBoard_SceneTbl[opBoard_BoardNo]();
    }
    WipeColorSet(0, 0, 0);
    HuAudSeqFadeOut(60);
    HuAudFXFadeOutAll(60);
    InitFadeOut(2, 20);
    HuPrcSleep(20);
    MBBackKill();
}

// The players come out of the pipe.
void opBoard_PipeScene(void) {
    IntroPlayers work;
    Vec delta;
    Vec target;
    Object *pipe;
    f32 speed;
    s32 window;
    s32 count;
    s32 y;
    s32 i;
    s32 j;

    MBBackLoad(opBoard_BackTbl[opBoard_BoardNo]);
    MBCameraNearFarSet(80.0f, 8000.0f);
    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj->coords.x = opBoard_PipePos[opBoard_BoardNo].x;
        gPlayers[i].player_obj->coords.y = opBoard_PipePos[opBoard_BoardNo].y;
        gPlayers[i].player_obj->coords.z = opBoard_PipePos[opBoard_BoardNo].z;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &Hu3DCameraCur->pos, &gPlayers[i].player_obj->rot);
    }
    opBoard_GuideObj->coords.x = opBoard_PipePos[opBoard_BoardNo].x;
    opBoard_GuideObj->coords.y = opBoard_PipePos[opBoard_BoardNo].y;
    opBoard_GuideObj->coords.z = opBoard_PipePos[opBoard_BoardNo].z;
    MBVecDirGet(&opBoard_GuideObj->coords, &Hu3DCameraCur->pos, &opBoard_GuideObj->rot);
    InitFadeIn(2, 16);
    HuPrcSleep(16);

    pipe = MBModelCreate(14, NULL);
    pipe->coords.x = opBoard_PipePos[opBoard_BoardNo].x;
    pipe->coords.y = opBoard_PipePos[opBoard_BoardNo].y;
    pipe->coords.z = opBoard_PipePos[opBoard_BoardNo].z;
    pipe->scale.y = 0.0f;
    HuAudFXPlay(806);
    for (i = 0; i < 6; i++) {
        pipe->scale.y += 1.0f / 6.0f;
        HuPrcVSleep();
    }
    HuAudFXPlay(808);
    MBModelDispOn(opBoard_GuideObj);
    speed = HuVecDistance(&opBoard_GuideObj->coords, &opBoard_PipeGuideLandPos) / 6.0f;
    MBVecDirGet(&opBoard_GuideObj->coords, &opBoard_PipeGuideLandPos, &delta);
    for (i = 0; i < 6; i++) {
        opBoard_GuideObj->coords.x += speed * delta.x;
        opBoard_GuideObj->velocity.x += speed * delta.y;
        opBoard_GuideObj->coords.z += speed * delta.z;
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBMotionSet(gPlayers[i].player_obj, 0, 0);
        MBModelDispOn(gPlayers[i].player_obj);
        speed = HuVecDistance(&gPlayers[i].player_obj->coords, &opBoard_PipePlayerLandPos[i]) / 6.0f;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &opBoard_PipePlayerLandPos[i], &delta);
        HuAudFXPlay(808);
        for (j = 0; j < 6; j++) {
            gPlayers[i].player_obj->coords.x += speed * delta.x;
            gPlayers[i].player_obj->velocity.x += speed * delta.y;
            gPlayers[i].player_obj->coords.z += speed * delta.z;
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(807);
    for (i = 0; i < 6; i++) {
        pipe->scale.y -= 1.0f / 6.0f;
        HuPrcVSleep();
    }
    MBModelKill(pipe);

    work.speed[0] = 0.59f;
    work.speed[1] = 1.21f;
    work.speed[2] = 0.77f;
    work.speed[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        gPlayers[i].player_obj->coords.x = opBoard_PipePlayerStartPos[i].x;
        gPlayers[i].player_obj->coords.z = opBoard_PipePlayerStartPos[i].z;
    }
    j = 0;
    while (TRUE) {
        j++;
        if (j == 20 && opBoard_BoardNo == 6) {
            PlayMusic(14);
        }
        count = 0;
        for (i = 0; i < 4; i++) {
            gPlayers[i].player_obj->velocity.x -= work.speed[i];
            if (gPlayers[i].player_obj->velocity.x <= 0.0f) {
                gPlayers[i].player_obj->velocity.x = 0.0f;
                if (work.speed[i] != 0.0f) {
                    MBMotionShiftSet(gPlayers[i].player_obj, 2, 0, 5, 2);
                    omVibrate(i, 5, 0, 5);
                }
                work.speed[i] = 0.0f;
                count++;
            }
            work.speed[i] *= 1.1f;
        }
        if (count == 4) {
            break;
        }
        HuPrcVSleep();
    }
    work.speed[0] = 1.0f;
    do {
        opBoard_GuideObj->velocity.x -= work.speed[0];
        if (opBoard_GuideObj->velocity.x <= 0.0f) {
            opBoard_GuideObj->velocity.x = 0.0f;
            break;
        }
        work.speed[0] *= 1.2f;
        HuPrcVSleep();
    } while (TRUE);
    if (opBoard_BoardNo != 5) {
        MBMotionSet(opBoard_GuideObj, 1, 2);
    } else {
        MBMotionSet(opBoard_GuideObj, 1, 0);
        MBMotionEndShiftSet(opBoard_GuideObj, -1, 2);
    }
    if (opBoard_BoardNo != 6) {
        PlayMusic(14);
    }

    HuWinMesMaxSizeGet(1, opBoard_MesSize, opBoard_PipeMes1[opBoard_BoardNo]);
    window = MBWinBlankCreate((320 - opBoard_MesSize[0]) / 2, 50, opBoard_MesSize[0], opBoard_MesSize[1]);
    HuWinMesSet(window, opBoard_PipeMes1[opBoard_BoardNo], -1, -1);
    HuWinMesSpeedSet(window, 0);
    MBWinSpinOpen(window);
    if (opBoard_BoardNo != 5) {
        HuAudFXPlay(287);
    } else {
        HuAudFXPlay(868);
    }
    for (i = 0; i < 4; i++) {
        work.done[i] = 0;
        MBMotionSet(gPlayers[i].player_obj, 3, 2);
        work.wait[i] = 0;
    }
    while (TRUE) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (MBModelTurnStep(gPlayers[i].player_obj, &opBoard_PipePlayerMidPos[i], 15.0f) == 1) {
                if (work.wait[i] == 0) {
                    if (MBModelMoveStepKeep(gPlayers[i].player_obj, &opBoard_PipePlayerMidPos[i], 10.0f) == 1) {
                        if (work.done[i] == 0) {
                            work.done[i] = 1;
                            MBMotionShiftSet(gPlayers[i].player_obj, 2, 0, 5, 2);
                        }
                        count++;
                    }
                } else {
                    work.wait[i]--;
                }
            }
        }
        if (count == 4) {
            break;
        }
        HuPrcVSleep();
    }
    MBWinAnyInputWait(window);
    MBWinSpinClose(window);
    if (opBoard_BoardNo != 3) {
        MBMotionShiftSet(opBoard_GuideObj, 2, 0, 5, 2);
        while (MBModelMoveStepKeep(opBoard_GuideObj, &opBoard_PipeGuideGoalPos, 30.0f) == 0) {
            HuPrcVSleep();
        }
        while (MBModelTurnStep(opBoard_GuideObj, &Hu3DCameraCur->pos, 12.0f) == 0) {
            HuPrcVSleep();
        }
        if (opBoard_BoardNo != 5) {
            MBMotionShiftSet(opBoard_GuideObj, 1, 0, 5, 2);
        } else {
            MBMotionShiftSet(opBoard_GuideObj, -1, 0, 5, 2);
        }
    }
    if (opBoard_BoardNo != 6) {
        opBoard_PictureInTbl[opBoard_BoardNo]();
        y = 50;
        switch (opBoard_BoardNo) {
            case 2:
            case 3:
            case 4:
                y = 125;
                break;
        }
        if (opBoard_BoardNo == 5) {
            MBMotionSet(opBoard_GuideObj, 1, 0);
            opBoard_MotionAfter(opBoard_GuideObj, -1, 2, 2);
        }
        HuWinMesMaxSizeGet(1, opBoard_MesSize, opBoard_PipeMes2[opBoard_BoardNo]);
        window = MBWinBlankCreate((320 - opBoard_MesSize[0]) / 2, y, opBoard_MesSize[0], opBoard_MesSize[1]);
        HuWinMesSet(window, opBoard_PipeMes2[opBoard_BoardNo], -1, -1);
        HuWinMesSpeedSet(window, 0);
        MBWinSpinOpen(window);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        MBWinAnyInputWait(window);
        MBWinSpinClose(window);
        if (opBoard_BoardNo != 5 && opBoard_BoardNo != 6) {
            opBoard_PictureOutTbl[opBoard_BoardNo]();
        }
    }
    for (i = 0; i < 4; i++) {
        work.done[i] = 0;
        MBMotionSet(gPlayers[i].player_obj, 4, 2);
    }
    while (TRUE) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (MBModelMoveStepKeep(gPlayers[i].player_obj, &opBoard_PipePlayerGoalPos[i], 15.0f) == 1) {
                target.x = gPlayers[i].player_obj->coords.x;
                target.y = gPlayers[i].player_obj->coords.y;
                target.z = gPlayers[i].player_obj->coords.z + 500.0f;
                if (MBModelTurnStep(gPlayers[i].player_obj, &target, 15.0f) == 1) {
                    if (work.done[i] == 0) {
                        work.done[i] = 1;
                        MBMotionShiftSet(gPlayers[i].player_obj, 2, 0, 5, 2);
                    }
                    count++;
                }
            }
        }
        if (count == 4) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(2);
}

// The players throw the dice for their order, and the order is told.
void opBoard_DiceScene(void) {
    IntroDice dice;
    s32 window;
    s32 temp;
    s32 i;
    s32 j;

    MBDiceValInit();
    for (i = 0; i < 4; i++) {
        MBDiceBlockCreate(i);
        MBDiceNumberSprCreate(i);
    }
    MBDiceTurnOrderSet();
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        dice.state[i] = 1;
        dice.count[i] = 0;
        dice.delay[i] = (rand8() % 30) + 5;
    }
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            dice.delay[i]--;
            if (dice.state[i] == 1) {
                if (((gPlayers[i].flags & PLAYER_IS_CPU) && dice.delay[i] <= 0) ||
                    (!(gPlayers[i].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[i].port] & A_BUTTON))) {
                    dice.state[i] = 2;
                    MBMotionSet(gPlayers[i].player_obj, 5, 0);
                    MBMotionEndShiftSet(gPlayers[i].player_obj, 2, 2);
                }
            } else if (dice.state[i] == 2) {
                dice.count[i]++;
                if (dice.count[i] == 5) {
                    MBDiceBlockHit(i);
                    dice.state[i] = 0;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (dice.state[i] != 0) {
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
        dice.state[i] = MBDiceValGet(i);
        dice.player[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (dice.state[i] < dice.state[j]) {
                temp = dice.state[i];
                dice.state[i] = dice.state[j];
                dice.state[j] = temp;
                temp = dice.player[i];
                dice.player[i] = dice.player[j];
                dice.player[j] = temp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        gPlayers[dice.player[i]].turn = i;
        MBDiceNumberObjKill(i);
    }
    opBoard_PlayerSort();
    MBStatusInit();
    opBoard_DiceF = 1;
    for (i = 0; i < 4; i++) {
        MBStatusDispSideSet(i, 1);
    }
    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        HuWinInsertMesSizeSet(mbCharNameMesTbl[gPlayers[i].character], i);
        if (opBoard_BoardNo != 5) {
            HuWinMesMaxSizeGet(1, opBoard_MesSize, i + 0x4DA);
        } else {
            HuWinMesMaxSizeGet(1, opBoard_MesSize, i + 0x238);
        }
        window = MBWinBlankCreate(30, 70, opBoard_MesSize[0], opBoard_MesSize[1]);
        if (opBoard_BoardNo != 5) {
            HuWinMesSet(window, i + 0x4DA, -1, -1);
        } else {
            HuWinMesSet(window, i + 0x238, -1, -1);
        }
        HuWinInsertMesSet(window, mbCharNameMesTbl[gPlayers[i].character], i);
        MBWinSpinOpen(window);
        MBWinAnyInputWait(window);
        MBWinSpinClose(window);
        MBMotionShiftSetQuick(gPlayers[i].player_obj, 6, 0);
        MBMotionEndShiftSet(gPlayers[i].player_obj, 2, 2);
        CharFXPlay(259, gPlayers[i].character);
        MBDiceNumberKill(dice.player[i]);
        MBStatusDispMoveSet(i + 10);
        while (MBStatusMoveCheck() != 0) {
            HuPrcVSleep();
        }
        omVibrate(i, 2, 2, 20);
        HuPrcSleep(20);
    }
}

// Every player gets 10 coins, then the guide wishes good luck.
void opBoard_CoinGive(void) {
    s32 window;
    s32 message;
    s32 i;

    if (opBoard_BoardNo != 5) {
        HuWinMesMaxSizeGet(1, opBoard_MesSize, 0x4DE);
    } else {
        HuWinMesMaxSizeGet(1, opBoard_MesSize, 0x23C);
    }
    window = MBWinBlankCreate(30, 70, opBoard_MesSize[0], opBoard_MesSize[1]);
    if (opBoard_BoardNo != 5) {
        HuWinMesSet(window, 0x4DE, -1, -1);
    } else {
        HuWinMesSet(window, 0x23C, -1, -1);
    }
    MBWinSpinOpen(window);
    MBWinAnyInputWait(window);
    MBWinSpinClose(window);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            MBCoinTakeCreate(0, 10);
        } else {
            MBCoinTakeCreateSound(i, 10, 0);
        }
        MBMotionShiftSetQuick(gPlayers[i].player_obj, 7, 0);
        MBMotionEndShiftSet(gPlayers[i].player_obj, 2, 2);
    }
    HuPrcSleep(30);
    switch (opBoard_BoardNo) {
        case 5:
            message = 0x23D;
            break;
        case 6:
            message = 0x6CD;
            break;
        default:
            message = 0x4DF;
            break;
    }
    HuWinMesMaxSizeGet(1, opBoard_MesSize, message);
    window = MBWinBlankCreate(30, 70, opBoard_MesSize[0], opBoard_MesSize[1]);
    HuWinMesSet(window, message, -1, -1);
    MBWinSpinOpen(window);
    MBWinAnyInputWait(window);
    MBWinSpinClose(window);
    if (opBoard_BoardNo == 5) {
        MBMotionShiftSet(opBoard_GuideObj, 1, 0, 4, 2);
    }
}

// Sorts the players by their turn.
void opBoard_PlayerSort(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (gPlayers[j].turn > gPlayers[j + 1].turn) {
                opBoard_PlayerSwap(j, j + 1);
            }
        }
    }
}

// Swaps two players.
void opBoard_PlayerSwap(s32 player1, s32 player2) {
    GW_PLAYER *a = BoardPlayerGet(player1);
    GW_PLAYER *b = BoardPlayerGet(player2);
    GW_PLAYER *temp = HuMemMemoryAllocPerm(sizeof(GW_PLAYER));

    bcopy(a, temp, sizeof(GW_PLAYER));
    bcopy(b, a, sizeof(GW_PLAYER));
    bcopy(temp, b, sizeof(GW_PLAYER));
    HuMemMemoryFreePerm(temp);
}

// Sets the camera for the title.
void opBoard_CameraMain(void) {
    Vec rot = { 1.0f, 0.0f, 0.0f };
    Vec at = { 0.0f, 100.0f, 2000.0f };
    Vec pos = { 0.0f, 100.0f, -900.0f };
    Vec up;

    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    while (TRUE) {
        up.x = sindf(rot.y) * sindf(rot.x);
        up.y = cosdf(rot.x);
        up.z = cosdf(rot.y) * sindf(rot.x);
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Starts a motion when the current one has played often enough.
void opBoard_MotionAfterMain(omObjData *obj) {
    MBMotionShift *fade = &mbMotionEndShiftObjs[obj->work[0]];

    if (Hu3DMotionTimeGet(fade->object->omObj1->model[0]) == Hu3DModelMotionMaxTimeGet(fade->object->omObj1->model[0])) {
        if (++obj->work[2] >= obj->work[1]) {
            MBMotionShiftSet(fade->object, fade->motionNo, 0, 10, fade->attr);
            fade->object = NULL;
            fade->obj = NULL;
            omDelObj(obj);
        } else {
            Hu3DMotionTimeSet(fade->object->omObj1->model[0], 0.0f);
        }
    }
}

// Starts a motion after the current one has played count times.
s32 opBoard_MotionAfter(Object *obj, s16 motionNo, s16 attr, u8 count) {
    MBMotionShift *fade;
    s32 i;
    s32 ret;

    for (i = 0; i < 16; i++) {
        fade = &mbMotionEndShiftObjs[i];
        if (fade->obj == NULL) {
            break;
        }
    }
    if (i != 16) {
        fade->obj = omAddObj(0x2000, 0, 0, -1, opBoard_MotionAfterMain);
        fade->obj->work[0] = i;
        fade->obj->work[1] = count;
        fade->obj->work[2] = 0;
        fade->object = obj;
        fade->motionNo = motionNo;
        fade->attr = attr;
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}
