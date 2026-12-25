/*
 * Shell Shocked, tanks against each other: the rules.
 * There are three kinds of rules: four players, the Mini-Game Coaster, and the last game of the hard coaster,
 * where one player fights three Bowser tanks. The last tank wins, or nobody after 60 seconds.
 * shellShocked_Phase: fade in, start text, play, wait, finish, winner. Cameras are in 1D8270.c, computer players in
 * 1D9870.c, tanks and shells in 1DD8C0.c.
 */
#include "common.h"
#include "overlays/ovl_22.h"
#include "game/sprite.h"
#include "game/effect.h"
#include "game/save.h"
#include "game/sysflag.h"

extern omObjData *shellShocked_MainObjs[];
extern s32 shellShocked_Phase;
extern s32 shellShocked_Winner;
extern s32 shellShocked_Timer;
extern s32 shellShocked_IsTeamGame;
extern s32 shellShocked_IsCoaster;
extern s32 shellShocked_StartOrder[];
extern TankTimer shellShocked_Clock;

static void shellShocked_OvlEntry(void);
void shellShocked_MainWait(omObjData *obj);
void shellShocked_StageInit(void);
void shellShocked_StopCheck(void);
void shellShocked_GameMain(omObjData *obj);
void shellShocked_GameInit(omObjData *obj);
void shellShocked_TeamGameMain(omObjData *obj);
void shellShocked_TeamGameInit(omObjData *obj);
void shellShocked_CoasterMain(omObjData *obj);
void shellShocked_CoasterInit(omObjData *obj);
void shellShocked_WinnerSet(s32 no);
void shellShocked_TimerSet(s32 time);
s32 shellShocked_TimerDown(void);
s32 shellShocked_TimerUp(void);
void shellShocked_GameTypeInit(void);
s32 shellShocked_CoasterCheck(void);
f32 shellShocked_Random(void);

// Starts the minigame.
static void shellShocked_OvlEntry(void) {
    shellShocked_StageInit();
}

// Does nothing; the main object waits with it.
void shellShocked_MainWait(omObjData *obj) {
}

// Sets up the memory, the lights, the cameras and the objects of the minigame.
void shellShocked_StageInit(void) {
    Hu3DCamInit(4);
    Hu3DAnimInit(20);
    omInitObjMan(30, 0);
    HmfSprInit(32);
    omInitObjMan(50, 20);
    omSysObjInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 128, 128, 128);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    shellShocked_GameTypeInit();
    if (shellShocked_CoasterCheck() != 0 && shellShocked_TeamGameCheck() == 0) {
        shellShocked_MainObjs[0] = omAddObj(6, 16, 0, -1, shellShocked_CoasterInit);
        shellShocked_MainObjs[1] = omAddObj(0x7FDA, 0, 0, -1, shellShocked_CameraInit);
        shellShocked_MainObjs[2] = omAddObj(6, 16, 0, -1, shellShocked_StageLoad);
        shellShocked_MainObjs[3] = omAddObj(6, 16, 0, -1, shellShocked_TankInit);
        shellShocked_MainObjs[4] = omAddObj(6, 16, 0, -1, shellShocked_TankLoadEnd);
        shellShocked_CoasterInit(shellShocked_MainObjs[0]);
        shellShocked_CameraInit(shellShocked_MainObjs[1]);
        shellShocked_StageLoad(shellShocked_MainObjs[2]);
        shellShocked_TankInit(shellShocked_MainObjs[3]);
    } else if (shellShocked_TeamGameCheck() != 0) {
        shellShocked_MainObjs[0] = omAddObj(6, 16, 0, -1, shellShocked_TeamGameInit);
        shellShocked_MainObjs[1] = omAddObj(0x7FDA, 0, 0, -1, shellShocked_CameraInit);
        shellShocked_MainObjs[2] = omAddObj(6, 16, 0, -1, shellShocked_StageLoad);
        shellShocked_MainObjs[3] = omAddObj(6, 16, 0, -1, shellShocked_TankInit);
        shellShocked_MainObjs[4] = omAddObj(6, 16, 0, -1, shellShocked_TankLoadEnd);
        shellShocked_TeamGameInit(shellShocked_MainObjs[0]);
        shellShocked_CameraInit(shellShocked_MainObjs[1]);
        shellShocked_StageLoad(shellShocked_MainObjs[2]);
        shellShocked_TankInit(shellShocked_MainObjs[3]);
    } else {
        shellShocked_MainObjs[0] = omAddObj(6, 16, 0, -1, shellShocked_GameInit);
        shellShocked_MainObjs[1] = omAddObj(0x7FDA, 0, 0, -1, shellShocked_CameraInit);
        shellShocked_MainObjs[2] = omAddObj(6, 16, 0, -1, shellShocked_StageLoad);
        shellShocked_MainObjs[3] = omAddObj(6, 16, 0, -1, shellShocked_TankInit);
        shellShocked_MainObjs[4] = omAddObj(6, 16, 0, -1, shellShocked_TankLoadEnd);
        shellShocked_GameInit(shellShocked_MainObjs[0]);
        shellShocked_CameraInit(shellShocked_MainObjs[1]);
        shellShocked_StageLoad(shellShocked_MainObjs[2]);
        shellShocked_TankInit(shellShocked_MainObjs[3]);
    }
    pauseInfoDispF = 0;
}

/* leaves the game when it is asked for */
void shellShocked_StopCheck(void) {
    switch (shellShocked_Phase) {
        case MAIN_PLAY:
        case MAIN_WIN_WAIT:
            if (omSysExitReq == 1) {
                shellShocked_Phase = MAIN_QUIT;
            }
            break;
    }
}

/* rules of the game for four players */
void shellShocked_GameMain(omObjData *obj) {
    s32 i;
    s32 num;

    shellShocked_StopCheck();
    switch (shellShocked_Phase) {
        case MAIN_FADE_IN_START:
            shellShocked_WinnerSet(-1);
            PlayMusic(27);
            shellShocked_Phase = MAIN_FADE_IN;
            break;
        case MAIN_FADE_IN:
            InitFadeIn(0, 16);
            shellShocked_Phase = MAIN_FADE_IN_WAIT;
            break;
        case MAIN_FADE_IN_WAIT:
            if (WipeStatGet() == 0) {
                shellShocked_Clock.time = 60;
                shellShocked_Clock.frame = 29;
                GMesTimerValueSet(shellShocked_Clock.time);
                if (shellShocked_CameraDemoCheck(-1) == 0) {
                    shellShocked_Phase = MAIN_START_MES;
                    GMesCreate(GMES_MES_START_A);
                }
            }
            break;
        case MAIN_START_MES:
            if (GMesStatGet() == 0) {
                shellShocked_EngineSoundOnAll();
                shellShocked_Phase = MAIN_PLAY;
                PlayMusic(27);
                GMesCreate(GMES_MES_TIMER, shellShocked_Clock.time, 160, 32);
                pauseInfoDispF = 1;
                omSetStatBit(shellShocked_MainObjs[1], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
            }
            break;
        case MAIN_PLAY:
            GMesTimerValueSet(shellShocked_Clock.time);
            if (shellShocked_Clock.time == 0) {
                shellShocked_Phase = MAIN_TIME_UP;
                shellShocked_EngineSoundOffAll();
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                pauseInfoDispF = 0;
                break;
            }
            for (i = 0, num = 0; i < TANK_MAX; i++) {
                num += shellShocked_TankOutCheck(i) != 0;
            }
            if (num >= 3) {
                shellShocked_TimerSet(8);
                shellShocked_Phase = MAIN_WIN_WAIT;
                shellShocked_EngineSoundOffAll();
            }
            if (--shellShocked_Clock.frame < 0) {
                shellShocked_Clock.frame = 29;
                shellShocked_Clock.time--;
            }
            break;
        case MAIN_WIN_WAIT:
            if (shellShocked_TimerGet() > 0) {
                shellShocked_TimerDown();
                break;
            }
            shellShocked_EngineSoundStopAll();
            for (i = 0, num = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) != 0) {
                    num++;
                } else {
                    shellShocked_Tanks[i].state = TANK_STOP;
                    shellShocked_WinnerSet(i);
                }
            }
            if (num == TANK_MAX) {
                shellShocked_WinnerSet(-1);
                HuAudSeqFadeOut(40);
            }
            shellShocked_Phase = MAIN_FINISH_MES;
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            pauseInfoDispF = 0;
            break;
        case MAIN_FINISH_MES:
            if (GMesStatGet() == 0) {
                if (shellShocked_WinnerGet() != -1) {
                    for (i = 0; i < TANK_MAX; i++) {
                        shellShocked_CameraModeSet(i, TANK_CAM_WINNER);
                    }
                    shellShocked_TimerSet(0);
                    shellShocked_Phase = MAIN_WINNER_CAMERA;
                    HuAudSeqFadeOut(40);
                } else {
                    shellShocked_Phase = MAIN_WINNER_MES;
                }
            }
            break;
        case MAIN_TIME_UP:
            for (i = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) == 0) {
                    shellShocked_Tanks[i].state = TANK_STOP;
                }
            }
            shellShocked_Phase = MAIN_FINISH_MES;
            for (i = 0, num = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankLifeGet(i) == 2) {
                    num++;
                    shellShocked_WinnerSet(i);
                }
            }
            if (num == 1) {
                break;
            }
            if (num < 2) {
                for (i = 0, num = 0; i < TANK_MAX; i++) {
                    if (shellShocked_TankLifeGet(i) == 1) {
                        num++;
                        shellShocked_WinnerSet(i);
                    }
                }
                if (num == 1) {
                    break;
                }
                HuAudSeqFadeOut(40);
            }
            shellShocked_WinnerSet(-1);
            break;
        case MAIN_WINNER_CAMERA:
            if (shellShocked_TimerUp() > 80) {
                for (i = 0; i < TANK_MAX; i++) {
                    shellShocked_CameraModeSet(i, TANK_CAM_WINNER_END);
                }
                shellShocked_TimerSet(80);
                shellShocked_Phase = MAIN_WINNER_MES;
            }
            break;
        case MAIN_WINNER_MES:
            num = shellShocked_WinnerGet();
            if (num == -1) {
                shellShocked_TimerSet(120);
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(87);
            } else {
                shellShocked_TimerSet(120);
                GMesCreate(GMES_MES_WINNER, gPlayers[num].character);
                PlayMusic(81);
                CharFXPlayPlayer(0x103, num);
                gPlayers[num].coins_mg_bonus += 10;
            }
            shellShocked_Phase = MAIN_WINNER_WAIT;
            break;
        case MAIN_WINNER_WAIT:
            if (shellShocked_TimerGet() > 0) {
                shellShocked_TimerDown();
                break;
            }
            if (GMesStatGet() == 0 || GMesStatGet() == 2) {
                if (GMesBusyCheck() != 0) {
                    shellShocked_Phase = MAIN_FADE_OUT;
                }
            }
            break;
        case MAIN_FADE_OUT:
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(40);
            shellShocked_Phase = MAIN_FADE_OUT_WAIT;
            shellShocked_EngineSoundStopAll();
            break;
        case MAIN_FADE_OUT_WAIT:
            if (WipeStatGet() == 0) {
                shellShocked_Phase = MAIN_END;
            }
            break;
        case MAIN_QUIT:
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(40);
            shellShocked_Phase = MAIN_QUIT_WAIT;
            shellShocked_EngineSoundStopAll();
            break;
        case MAIN_QUIT_WAIT:
            if (WipeStatGet() == 0) {
                shellShocked_Phase = MAIN_QUIT_END;
            }
            break;
        case MAIN_END:
        case MAIN_QUIT_END:
            HuAudFXStopAll();
            omOvlReturnEx(1);
            break;
    }
}

// Starts the rules for four players.
void shellShocked_GameInit(omObjData *obj) {
    shellShocked_Phase = MAIN_FADE_IN_START;
    obj->func = shellShocked_GameMain;
}

/* rules of the last game of the hard coaster */
void shellShocked_TeamGameMain(omObjData *obj) {
    s32 i;
    s32 num;

    shellShocked_StopCheck();
    switch (shellShocked_Phase) {
        case MAIN_PLAY:
            GMesTimerValueSet(shellShocked_Clock.time);
            if (shellShocked_Clock.time == 0) {
                shellShocked_Phase = MAIN_TIME_UP;
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                pauseInfoDispF = 0;
                break;
            }
            if (shellShocked_TankOutCheck(0) != 0) {
                shellShocked_TimerSet(8);
                shellShocked_Phase = MAIN_WIN_WAIT;
                shellShocked_EngineSoundOffAll();
            }
            for (i = 1, num = 0; i < TANK_MAX; i++) {
                num += shellShocked_TankOutCheck(i) != 0;
            }
            if (num >= 3) {
                shellShocked_TimerSet(8);
                shellShocked_Phase = MAIN_WIN_WAIT;
                shellShocked_EngineSoundOffAll();
            }
            if (--shellShocked_Clock.frame < 0) {
                shellShocked_Clock.frame = 29;
                shellShocked_Clock.time--;
            }
            break;
        case MAIN_WIN_WAIT:
            if (shellShocked_TimerGet() > 0) {
                shellShocked_TimerDown();
                break;
            }
            shellShocked_EngineSoundStopAll();
            for (i = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) == 0) {
                    shellShocked_Tanks[i].state = TANK_STOP;
                }
            }
            shellShocked_WinnerSet(0);
            for (i = 1; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) == 0) {
                    shellShocked_WinnerSet(-1);
                    break;
                }
            }
            if (shellShocked_TankOutCheck(0) != 0) {
                shellShocked_WinnerSet(-1);
            }
            shellShocked_Phase = MAIN_FINISH_MES;
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            HuAudSeqFadeOut(40);
            pauseInfoDispF = 0;
            break;
        case MAIN_FINISH_MES:
            if (GMesStatGet() == 0) {
                shellShocked_TimerSet(0);
                shellShocked_Phase = MAIN_FADE_OUT;
                if (shellShocked_WinnerGet() == 0) {
                    gPlayers[0].coins_mg_bonus += 10;
                }
                HuAudSeqFadeOut(40);
            }
            break;
        case MAIN_TIME_UP:
            for (i = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) == 0) {
                    shellShocked_Tanks[i].state = TANK_STOP;
                }
            }
            shellShocked_Phase = MAIN_FINISH_MES;
            HuAudSeqFadeOut(40);
            shellShocked_WinnerSet(0);
            if (shellShocked_TankOutCheck(0) != 0) {
                shellShocked_WinnerSet(-1);
            }
            for (i = 1; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) == 0) {
                    shellShocked_WinnerSet(-1);
                }
            }
            break;
        default:
            shellShocked_GameMain(obj);
            break;
    }
}

// Starts the rules for the last game of the hard coaster.
void shellShocked_TeamGameInit(omObjData *obj) {
    shellShocked_Phase = MAIN_FADE_IN_START;
    obj->func = shellShocked_TeamGameMain;
}

/* rules of the Mini-Game Coaster */
void shellShocked_CoasterMain(omObjData *obj) {
    s32 i;
    s32 num;

    shellShocked_StopCheck();
    switch (shellShocked_Phase) {
        case MAIN_PLAY:
            GMesTimerValueSet(shellShocked_Clock.time);
            if (shellShocked_Clock.time == 0) {
                shellShocked_Phase = MAIN_TIME_UP;
                shellShocked_EngineSoundOffAll();
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                pauseInfoDispF = 0;
                break;
            }
            for (i = 0, num = 0; i < TANK_MAX; i++) {
                num += shellShocked_TankOutCheck(i) != 0;
            }
            if (num >= 3) {
                shellShocked_TimerSet(8);
                shellShocked_Phase = MAIN_WIN_WAIT;
                shellShocked_EngineSoundOffAll();
            }
            if (shellShocked_TankOutCheck(0) != 0) {
                shellShocked_WinnerSet(-1);
                shellShocked_Phase = MAIN_FINISH_MES;
                shellShocked_EngineSoundOffAll();
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                pauseInfoDispF = 0;
                break;
            }
            if (--shellShocked_Clock.frame < 0) {
                shellShocked_Clock.frame = 29;
                shellShocked_Clock.time--;
            }
            break;
        case MAIN_WIN_WAIT:
            if (shellShocked_TimerGet() > 0) {
                shellShocked_TimerDown();
                break;
            }
            shellShocked_EngineSoundStopAll();
            for (i = 0, num = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) != 0) {
                    num++;
                } else {
                    shellShocked_Tanks[i].state = TANK_STOP;
                    shellShocked_WinnerSet(i);
                }
            }
            if (num == TANK_MAX) {
                shellShocked_WinnerSet(-1);
                HuAudSeqFadeOut(40);
            }
            shellShocked_Phase = MAIN_FINISH_MES;
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            pauseInfoDispF = 0;
            break;
        case MAIN_FINISH_MES:
            if (GMesStatGet() == 0) {
                shellShocked_TimerSet(0);
                if (shellShocked_WinnerGet() == 0) {
                    gPlayers[0].coins_mg_bonus += 10;
                }
                HuAudSeqFadeOut(40);
                shellShocked_Phase = MAIN_FADE_OUT;
            }
            break;
        case MAIN_TIME_UP:
            for (i = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankOutCheck(i) == 0) {
                    shellShocked_Tanks[i].state = TANK_STOP;
                }
            }
            shellShocked_Phase = MAIN_FINISH_MES;
            HuAudSeqFadeOut(40);
            for (i = 0, num = 0; i < TANK_MAX; i++) {
                if (shellShocked_TankLifeGet(i) == 2) {
                    num++;
                    shellShocked_WinnerSet(i);
                }
            }
            if (num == 1) {
                break;
            }
            if (num < 2) {
                for (i = 0, num = 0; i < TANK_MAX; i++) {
                    if (shellShocked_TankLifeGet(i) == 1) {
                        num++;
                        shellShocked_WinnerSet(i);
                    }
                }
                if (num == 1) {
                    break;
                }
            }
            shellShocked_WinnerSet(-1);
            break;
        default:
            shellShocked_GameMain(obj);
            break;
    }
}

// Starts the rules of the Mini-Game Coaster.
void shellShocked_CoasterInit(omObjData *obj) {
    shellShocked_Phase = MAIN_FADE_IN_START;
    obj->func = shellShocked_CoasterMain;
}

// The object of a tank.
omObjData *shellShocked_TankObjGet(s32 no) {
    return shellShocked_MainObjs[no];
}

// The phase of the game.
s32 shellShocked_PhaseGet(void) {
    return shellShocked_Phase;
}

/* sets the winner (-1: nobody) */
void shellShocked_WinnerSet(s32 no) {
    shellShocked_Winner = no;
}

// The winner (-1: nobody).
s32 shellShocked_WinnerGet(void) {
    return shellShocked_Winner;
}

// Sets the clock of the rules.
void shellShocked_TimerSet(s32 time) {
    shellShocked_Timer = time;
}

// Counts the clock of the rules down.
s32 shellShocked_TimerDown(void) {
    return --shellShocked_Timer;
}

// Counts the clock of the rules up.
s32 shellShocked_TimerUp(void) {
    return ++shellShocked_Timer;
}

// The clock of the rules.
s32 shellShocked_TimerGet(void) {
    return shellShocked_Timer;
}

/* reads the flags for the kind of game */
void shellShocked_GameTypeInit(void) {
    shellShocked_IsTeamGame = _CheckFlag(FLAG_COASTER_LAST_GAME);
    shellShocked_IsCoaster = _CheckFlag(FLAG_COASTER);
}

// Whether this is the last game of the hard coaster, one player against three Bowser tanks.
s32 shellShocked_TeamGameCheck(void) {
    return shellShocked_IsTeamGame;
}

// Whether this is the Mini-Game Coaster.
s32 shellShocked_CoasterCheck(void) {
    return shellShocked_IsCoaster;
}

/* the character that a player drives */
s32 shellShocked_CharacterGet(s32 no) {
    if (shellShocked_IsTeamGame != 0) {
        if (no != 0) {
            return 6;
        }
        return gPlayers[0].character;
    }
    return gPlayers[no].character;
}

// The strength of a computer player.
s32 shellShocked_ComLevelGet(s32 no) {
    return gPlayers[no].cpu_difficulty;
}

/* a random number from 0 to 1 */
f32 shellShocked_Random(void) {
    return (rand8() & 0xFF) * (1.0f / 256.0f);
}

/* the start places in a random order */
s32 *shellShocked_StartPlaceShuffle(void) {
    s32 order[TANK_MAX];
    s32 i;
    s32 num;

    for (i = 0; i < TANK_MAX; i++) {
        order[i] = i;
    }
    rand8();
    rand8();
    num = shellShocked_Random() * 4.0f;
    shellShocked_StartOrder[0] = order[num];
    for (i = 0, num = 0; i < TANK_MAX; i++) {
        if (i != shellShocked_StartOrder[0]) {
            order[num++] = i;
        }
    }
    num = shellShocked_Random() * 3.0f;
    shellShocked_StartOrder[1] = order[num];
    for (i = 0, num = 0; i < TANK_MAX; i++) {
        if (i != shellShocked_StartOrder[0] && i != shellShocked_StartOrder[1]) {
            order[num++] = i;
        }
    }
    num = shellShocked_Random() * 2.0f;
    shellShocked_StartOrder[2] = order[num];
    shellShocked_StartOrder[3] = (shellShocked_StartOrder[2] == order[0]) ? order[1] : order[0];
    return shellShocked_StartOrder;
}
