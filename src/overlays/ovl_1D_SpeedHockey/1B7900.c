/*
 * Speed Hockey: the rules, the camera and the controllers.
 * The mode of the game runs one of the functions for intro, count, play, result and exit. 60 seconds; the team with
 * more goals wins.
 */
#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "engine/input.h"
#include "overlays/ovl_1D.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct HockeyGame {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 nextMode;
    /* 0x02 */ u8 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s16 startTimer;
    /* 0x0A */ s16 time;
    /* 0x0C */ s16 winner[2];
    /* 0x10 */ s16 winnerNum;
    /* 0x12 */ s16 winnerSide;
    /* 0x14 */ u16 frame;
} HockeyGame;

extern CameraSetup speedHockey_CameraSetup[];
extern LightSetup speedHockey_Lights[];
extern omObjFunc speedHockey_GameFuncs[];
extern HockeyGame speedHockey_Game;
extern PadSave speedHockey_Pads[];

void speedHockey_GameInit(void);

// Clears the state of the game.
void speedHockey_GameInit(void) {
    speedHockey_Game.mode = GAME_INTRO;
    speedHockey_Game.nextMode = GAME_INTRO;
    speedHockey_Game.step = 0;
    speedHockey_Game.timer = 0;
}

// Loads the sprite of a camera.
u16 speedHockey_SpriteLoad(s32 file, u32 no) {
    s16 id;

    HANG_IF(no >= 2);
    id = InitEspriteSlot(espFileLoad(file), 0, 0);
    speedHockey_CameraSetup[no].espId = id;
    HANG_IF(id == -1);
    espDispOff(speedHockey_CameraSetup[no].espId);
    return espData[speedHockey_CameraSetup[no].espId].sprGrp;
}

// Keeps the input of all controllers.
void speedHockey_PadSave(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        speedHockey_Pads[i].stickX = HuPadStkX[i];
        speedHockey_Pads[i].stickY = HuPadStkY[i];
        speedHockey_Pads[i].hold = HuPadBtn[i];
        speedHockey_Pads[i].press = HuPadBtnDown[i];
    }
}

// Puts the kept input back.
void speedHockey_PadRestore(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = speedHockey_Pads[i].stickX;
        HuPadStkY[i] = speedHockey_Pads[i].stickY;
        HuPadBtn[i] = speedHockey_Pads[i].hold;
        HuPadBtnDown[i] = speedHockey_Pads[i].press;
    }
}

// Clears the input of all controllers.
void speedHockey_PadClear(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = HuPadStkY[i] = 0;
        HuPadBtnDown[i] = HuPadBtn[i] = 0;
    }
}

// Fade in and start.
void speedHockey_GameIntro(omObjData *obj) {
    switch (speedHockey_Game.step) {
        case 0:
            speedHockey_Game.startTimer = 1;
            speedHockey_Game.time = 1800;
            speedHockey_Game.frame = 0;
            speedHockey_Game.step = 1;
            speedHockey_Game.winner[0] = -1;
            speedHockey_Game.winner[1] = -1;
            speedHockey_Game.winnerNum = 0;
            speedHockey_Game.winnerSide = -1;
            InitFadeIn(0, 16);
            break;
        case 1:
            if (WipeStatGet() == 0) {
                speedHockey_Game.step++;
            }
            break;
        case 2:
            PlayMusic(0x1D);
            GMesCreate(GMES_MES_START_A);
            speedHockey_Game.step++;
            break;
        case 3:
            if (GMesStatGet() == 0) {
                speedHockey_Game.step++;
            }
            break;
        case 4:
            speedHockey_ModeSet(GAME_COUNT);
            speedHockey_Game.step = 0;
            break;
    }
}

// Waits until the game starts.
void speedHockey_GameCount(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        speedHockey_Game.startTimer--;
        if (speedHockey_Game.startTimer < 0) {
            GMesCreate(GMES_MES_TIMER, 60, 160, 32);
            speedHockey_ModeSet(GAME_PLAY);
        }
    }
}

// Counts the time of the game.
void speedHockey_GamePlay(omObjData *obj) {
    s32 side;

    if (omPauseChk() + omAllPauseF == 0) {
        speedHockey_Game.time--;
        GMesTimerValueSet(speedHockey_Game.time / 30 + 1);
        if (speedHockey_Game.time < 0) {
            GMesTimerValueSet(0);
            side = speedHockey_LeaderGet();
            if (side != -1) {
                speedHockey_WinnerSideSet(side);
            }
            speedHockey_ModeSet(GAME_RESULT);
        }
    }
}

// Shows the winners and gives the coins.
void speedHockey_GameResult(omObjData *obj) {
    switch (speedHockey_Game.step) {
        case 0:
            HuAudSeqFadeOut(60);
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            speedHockey_Game.timer = 60;
            speedHockey_Game.step++;
            break;
        case 1:
            if (_CheckFlag(FLAG_COASTER)) {
                if (--speedHockey_Game.timer == -1) {
                    if (speedHockey_Game.winnerSide >= 0) {
                        gPlayers[speedHockey_Game.winner[0]].coins_mg_bonus += 10;
                        gPlayers[speedHockey_Game.winner[1]].coins_mg_bonus += 10;
                    }
                    speedHockey_ModeSet(GAME_LEAVE);
                }
            } else if (GMesStatGet() == 0) {
                speedHockey_Game.timer = 15;
                speedHockey_Game.step++;
            }
            break;
        case 3:
            if (speedHockey_Game.winnerSide < 0) {
                PlayMusic(0x57);
                GMesCreate(GMES_MES_DRAW);
                speedHockey_Game.timer = 120;
            } else {
                PlayMusic(0x52);
                GMesCreate(GMES_MES_WINNERS_2, gPlayers[speedHockey_Game.winner[0]].character, gPlayers[speedHockey_Game.winner[1]].character);
                speedHockey_Game.timer = 168;
            }
            speedHockey_Game.step++;
            break;
        case 2:
        case 4:
            if (--speedHockey_Game.timer == -1) {
                speedHockey_Game.step++;
            }
            break;
        case 5:
            if (speedHockey_Game.winnerSide >= 0) {
                gPlayers[speedHockey_Game.winner[0]].coins_mg_bonus += 10;
                gPlayers[speedHockey_Game.winner[1]].coins_mg_bonus += 10;
            }
            speedHockey_ModeSet(GAME_LEAVE);
            speedHockey_Game.step = 0;
            break;
    }
}

// Fades out and leaves the minigame.
void speedHockey_GameExit(omObjData *obj) {
    switch (speedHockey_Game.step) {
        case 0:
            HuAudSeqFadeOut(40);
            InitFadeOut(0, 20);
            speedHockey_Game.step++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                speedHockey_Game.step++;
            }
            break;
        case 2:
            speedHockey_PlayersKill();
            speedHockey_StageKill();
            Hu3DModelAllKill();
            HmfSprClose();
            omOvlReturnEx(1);
            break;
    }
}

// Runs the function for the mode of the game.
void speedHockey_GameMain(omObjData *obj) {
    if (omSysExitReq == 1 && speedHockey_Game.mode != GAME_LEAVE) {
        speedHockey_ModeSet(GAME_LEAVE);
    }
    speedHockey_Game.mode = speedHockey_Game.nextMode;
    if (speedHockey_Game.mode != GAME_PLAY) {
        speedHockey_PadSave();
        speedHockey_PadClear();
    }
    speedHockey_GameFuncs[speedHockey_Game.mode](obj);
    speedHockey_Game.frame++;
}

// Puts the input back after all objects have run.
void speedHockey_PadMain(omObjData *obj) {
    if (speedHockey_Game.mode != GAME_PLAY) {
        speedHockey_PadRestore();
    }
}

// Gives a vector the length 1 if it is not almost 0.
void speedHockey_VecNormalize(Vec *vec) {
    if (!(HuVecGetLength3F(vec) < 0.001f)) {
        HuVecNormalize3F(vec);
    }
}

// Starts the object manager.
void speedHockey_SystemInit(void) {
    omInitObjMan(50, 0);
    omSysObjInit();
    speedHockey_GameInit();
    HmfSprInit(30);
}

// Sets the camera.
void speedHockey_CameraCreate(void) {
    s32 i;
    u8 camera;

    omCameraInit(1);
    for (i = 0; i < 1; i++) {
        camera = omCameraViewAdd();
        ScissorSet(camera, speedHockey_CameraSetup[i].scissor[0], speedHockey_CameraSetup[i].scissor[1], speedHockey_CameraSetup[i].scissor[2], speedHockey_CameraSetup[i].scissor[3]);
        ViewportSet(camera, speedHockey_CameraSetup[i].viewport[0], speedHockey_CameraSetup[i].viewport[1], 511.0f, speedHockey_CameraSetup[i].viewport[2], speedHockey_CameraSetup[i].viewport[3], 511.0f);
    }
    omOutViewDist = 5000.0f;
    omOutViewBack = 1000.0f;
    HuScrollBgCreate(0x7FDA, speedHockey_SpriteLoad(speedHockey_CameraSetup[0].file, 0), HuScrollBgDraw, speedHockey_CameraSetup[0].fov, &speedHockey_CameraSetup[0].pos, &speedHockey_CameraSetup[0].at);
    Hu3DCamSetPerspective(0, speedHockey_CameraSetup[0].fov, 2000.0f, 5000.0f);
}

// Sets the two lights.
void speedHockey_LightInit(void) {
    s32 i;

    HmfLightMaxSet(2);
    for (i = 0; i < 2; i++) {
        HmfLightDirSet(i, speedHockey_Lights[i].dir[0], speedHockey_Lights[i].dir[1], speedHockey_Lights[i].dir[2]);
        HmfLightColorSet(i, speedHockey_Lights[i].color[0], speedHockey_Lights[i].color[1], speedHockey_Lights[i].color[2]);
    }
}

// Adds the objects that run the game.
void speedHockey_GameCreate(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, speedHockey_GameMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(omAddObj(6, 0, 0, -1, speedHockey_PadMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Sets the input of one controller.
void speedHockey_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold) {
    HuPadStkX[port] = stickX;
    HuPadStkY[port] = stickY;
    HuPadBtn[port] = hold;
    HuPadBtnDown[port] = press;
}

// Mode of the game.
u8 speedHockey_ModeGet(void) {
    return speedHockey_Game.mode;
}

// Chooses the mode of the game for the next frame.
void speedHockey_ModeSet(u8 mode) {
    HANG_IF(mode > GAME_LEAVE);
    speedHockey_Game.step = 0;
    speedHockey_Game.nextMode = mode;
}

// Sets the side that has won.
void speedHockey_WinnerSideSet(s16 side) {
    speedHockey_Game.winnerSide = side;
}

// The side that has won.
s16 speedHockey_WinnerSideGet(void) {
    return speedHockey_Game.winnerSide;
}

// Adds a winner.
void speedHockey_WinnerAdd(s16 player) {
    s16 no = speedHockey_Game.winnerNum;

    if (no < 2) {
        speedHockey_Game.winnerNum = no + 1;
        speedHockey_Game.winner[no] = player;
    }
}
