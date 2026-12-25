/*
 * Bob-omb Barrage: the rules and the clock.
 * bobOmbBarrage_GameState goes from loading over the start text to play, time up or a hit, and the result. The lone
 * player wins when nothing has hit within 30 seconds. There is a second set of rules for the Mini-Game Coaster.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_12.h"
#include "game/board.h"
#include "game/save.h"
#include "game/sysflag.h"

void bobOmbBarrage_GameInit(omObjData *);
void bobOmbBarrage_GameInit1P(omObjData *);
omObjData *bobOmbBarrage_GameCreate(void);
void bobOmbBarrage_GameMain(omObjData *obj);
omObjData *bobOmbBarrage_GameCreate1P(void);
void bobOmbBarrage_GameMain1P(omObjData *obj);
void bobOmbBarrage_ClockSet(s32 seconds);
s32 bobOmbBarrage_ClockUpdate(void);
void bobOmbBarrage_WaitSet(s32 time);
s32 bobOmbBarrage_WaitGet(void);
void bobOmbBarrage_WaitUpdate(void);
void bobOmbBarrage_ModeSet(void);
s32 bobOmbBarrage_ModeGet(void);

// Adds all objects of the minigame.
void bobOmbBarrage_ObjectsCreate(void) {
    omObjData *obj;
    bobOmbBarrage_ModeSet();
    if (bobOmbBarrage_ModeGet() != 0) {
        obj = bobOmbBarrage_GameCreate1P();
    } else {
        obj = bobOmbBarrage_GameCreate();
    }
    bobOmbBarrage_Objects.main = obj;
    bobOmbBarrage_Objects.camera = bobOmbBarrage_CameraCreate();
    bobOmbBarrage_Objects.models = bobOmbBarrage_ModelsCreate();
    bobOmbBarrage_Objects.players = bobOmbBarrage_PlayersCreate();
    bobOmbBarrage_Objects.unk10 = bobOmbBarrage_EmptyCreate();
}

// Adds the object with the rules.
omObjData *bobOmbBarrage_GameCreate(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, bobOmbBarrage_GameInit);

    bobOmbBarrage_GameInit(obj);
    return obj;
}

// Starts the rules at their first state.
void bobOmbBarrage_GameInit(omObjData *obj) {
    bobOmbBarrage_GameState = BARRAGE_GAME_LOAD;
    obj->func = bobOmbBarrage_GameMain;
}

// Ends the game when the pause menu asks for it.
void bobOmbBarrage_GameExitCheck(void) {
    switch (bobOmbBarrage_GameState) {
        case BARRAGE_GAME_READY:
        case BARRAGE_GAME_PLAY:
        case BARRAGE_GAME_STOP:
            if (omSysExitReq == 1) {
                bobOmbBarrage_GameState = BARRAGE_GAME_FADE_OUT;
            }
            break;
    }
}

// The rules: start, time limit, winners and end.
void bobOmbBarrage_GameMain(omObjData *obj) {
    s32 characters[4];
    s32 player;
    s32 i;

    switch (bobOmbBarrage_GameState) {
        case BARRAGE_GAME_LOAD:
        case BARRAGE_GAME_FADE_IN:
            bobOmbBarrage_IntroTimer = 0;
            break;
        case BARRAGE_GAME_READY:
        case BARRAGE_GAME_CAMERA:
        case BARRAGE_GAME_START:
            bobOmbBarrage_IntroTimer++;
            if (bobOmbBarrage_IntroTimer == 48) {
                PlayMusic(29);
            }
            break;
    }
    bobOmbBarrage_GameExitCheck();
    switch (bobOmbBarrage_GameState) {
        case BARRAGE_GAME_LOAD:
            bobOmbBarrage_GameState = BARRAGE_GAME_FADE_IN;
            InitFadeIn(0, 16);
            bobOmbBarrage_CheerSound = HuAudFXPlay(0x4A1);
            break;
        case BARRAGE_GAME_FADE_IN:
            if (WipeStatGet() == 0) {
                bobOmbBarrage_ClockSet(30);
                GMesTimerValueSet(bobOmbBarrage_ClockGet());
                bobOmbBarrage_GameState = BARRAGE_GAME_READY;
            }
            break;
        case BARRAGE_GAME_READY:
            bobOmbBarrage_StartTimer = 0;
            bobOmbBarrage_StartWait = 60;
            break;
        case BARRAGE_GAME_CAMERA:
            if (bobOmbBarrage_StartWait <= bobOmbBarrage_StartTimer) {
                bobOmbBarrage_GameState = BARRAGE_GAME_START;
                GMesCreate(GMES_MES_START_A);
                HuAudFXStop(bobOmbBarrage_CheerSound);
            } else {
                bobOmbBarrage_StartTimer++;
            }
            break;
        case BARRAGE_GAME_START:
            if (GMesStatGet() == 0) {
                bobOmbBarrage_GameState = BARRAGE_GAME_PLAY;
                GMesCreate(GMES_MES_TIMER, bobOmbBarrage_ClockGet(), 160, 32);
                pauseInfoDispF = 0;
            }
            break;
        case BARRAGE_GAME_PLAY:
            GMesTimerValueSet(bobOmbBarrage_ClockGet());
            if (bobOmbBarrage_ClockGet() == 0) {
                bobOmbBarrage_GameState = BARRAGE_GAME_STOP;
                pauseInfoDispF = 0;
            } else {
                bobOmbBarrage_ClockUpdate();
            }
            break;
        case BARRAGE_GAME_STOP:
            pauseInfoDispF = 0;
            if (bobOmbBarrage_Players[0].work.heldBomb == 0) {
                if (bobOmbBarrage_Players[0].work.result == 2) {
                    bobOmbBarrage_GameState = BARRAGE_GAME_LONE_HIT;
                }
            } else {
                bobOmbBarrage_GameState = BARRAGE_GAME_TIME_UP;
            }
            break;
        case BARRAGE_GAME_TIME_UP:
            bobOmbBarrage_GameState = BARRAGE_GAME_FINISH;
            if (bobOmbBarrage_Players[0].work.heldBomb != 0) {
                bobOmbBarrage_GameStop();
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                HuAudSeqFadeOut(40);
            }
            break;
        case BARRAGE_GAME_LONE_HIT:
            bobOmbBarrage_GameState = BARRAGE_GAME_FINISH;
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            break;
        case BARRAGE_GAME_FINISH:
            if ((GMesStatGet() == 0 || GMesStatGet() == 2) && GMesBusyCheck() != 0) {
                if (bobOmbBarrage_Players[0].work.heldBomb != 0) {
                    bobOmbBarrage_LoneWin();
                } else {
                    bobOmbBarrage_TeamWin();
                }
                bobOmbBarrage_GameState = BARRAGE_GAME_WIN;
            }
            break;
        case BARRAGE_GAME_WIN:
            bobOmbBarrage_GameState = BARRAGE_GAME_RESULT;
            if (bobOmbBarrage_Players[0].work.heldBomb != 0) {
                bobOmbBarrage_WaitSet(120);
                PlayMusic(81);
                player = bobOmbBarrage_PlayerNoGet(0);
                gPlayers[player].coins_mg_bonus += 10;
                characters[0] = gPlayers[player].character;
                GMesCreate(GMES_MES_WINNER, characters[0]);
            } else {
                bobOmbBarrage_WaitSet(168);
                for (i = 1; i < 4; i++) {
                    player = bobOmbBarrage_PlayerNoGet(i);
                    gPlayers[player].coins_mg_bonus += 10;
                    characters[i] = gPlayers[player].character;
                }
                GMesCreate(GMES_MES_WINNERS_3, characters[1], characters[2], characters[3]);
                PlayMusic(82);
            }
            break;
        case BARRAGE_GAME_RESULT:
            if (bobOmbBarrage_WaitGet() > 0) {
                bobOmbBarrage_WaitUpdate();
            } else if ((GMesStatGet() == 0 || GMesStatGet() == 2) && GMesBusyCheck() != 0) {
                bobOmbBarrage_GameState = BARRAGE_GAME_FADE_OUT;
            }
            break;
        case BARRAGE_GAME_FADE_OUT:
            bobOmbBarrage_GameState = BARRAGE_GAME_WAIT_DARK;
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(40);
            break;
        case BARRAGE_GAME_WAIT_DARK:
            if (WipeStatGet() == 0) {
                bobOmbBarrage_GameState = BARRAGE_GAME_LEAVE;
            }
            break;
        case BARRAGE_GAME_LEAVE_NOW:
        case BARRAGE_GAME_LEAVE:
            HuAudFXStopAll();
            omOvlReturnEx(1);
            break;
    }
}

// Adds the object with the rules of the Mini-Game Coaster.
omObjData *bobOmbBarrage_GameCreate1P(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, bobOmbBarrage_GameInit1P);

    bobOmbBarrage_GameInit1P(obj);
    return obj;
}

// Starts the rules of the Mini-Game Coaster at their first state.
void bobOmbBarrage_GameInit1P(omObjData *obj) {
    bobOmbBarrage_GameState = BARRAGE_GAME_LOAD;
    obj->func = bobOmbBarrage_GameMain1P;
}

// The rules of the Mini-Game Coaster.
void bobOmbBarrage_GameMain1P(omObjData *obj) {
    bobOmbBarrage_GameExitCheck();
    switch (bobOmbBarrage_GameState) {
        case BARRAGE_GAME_PLAY:
            GMesTimerValueSet(bobOmbBarrage_ClockGet());
            if (bobOmbBarrage_ClockGet() == 0) {
                bobOmbBarrage_GameState = BARRAGE_GAME_STOP;
                pauseInfoDispF = 0;
            } else {
                bobOmbBarrage_ClockUpdate();
            }
            break;
        case BARRAGE_GAME_STOP:
            pauseInfoDispF = 0;
            if (bobOmbBarrage_Players[0].work.heldBomb == 0) {
                if (bobOmbBarrage_Players[0].work.result == 2) {
                    bobOmbBarrage_GameState = BARRAGE_GAME_LONE_HIT;
                }
            } else {
                bobOmbBarrage_GameStop();
                bobOmbBarrage_GameState = BARRAGE_GAME_LONE_HIT;
            }
            break;
        case BARRAGE_GAME_TIME_UP:
            bobOmbBarrage_GameState = BARRAGE_GAME_FINISH;
            if (bobOmbBarrage_Players[0].work.heldBomb != 0) {
                bobOmbBarrage_GameStop();
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                HuAudSeqFadeOut(40);
            }
            break;
        case BARRAGE_GAME_LONE_HIT:
            bobOmbBarrage_GameState = BARRAGE_GAME_FINISH;
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            break;
        case BARRAGE_GAME_FINISH:
            if (GMesStatGet() == 0) {
                bobOmbBarrage_GameState = BARRAGE_GAME_FADE_OUT;
                if (bobOmbBarrage_Players[0].work.heldBomb != 0) {
                    gPlayers[0].coins_mg_bonus += 10;
                }
            }
            break;
        default:
            bobOmbBarrage_GameMain(obj);
            break;
    }
}

// Sets the clock to a number of seconds.
void bobOmbBarrage_ClockSet(s32 seconds) {
    bobOmbBarrage_Clock.seconds = seconds;
    bobOmbBarrage_Clock.frames = 29;
}

// Seconds left on the clock.
s32 bobOmbBarrage_ClockGet(void) {
    return bobOmbBarrage_Clock.seconds;
}

// Counts one frame of the clock.
s32 bobOmbBarrage_ClockUpdate(void) {
    bobOmbBarrage_Clock.frames--;
    if (bobOmbBarrage_Clock.frames < 0) {
        bobOmbBarrage_Clock.frames = 29;
        bobOmbBarrage_Clock.seconds--;
    }
    return bobOmbBarrage_Clock.seconds;
}

// Sets the frames to wait at the end.
void bobOmbBarrage_WaitSet(s32 time) {
    bobOmbBarrage_WaitTime = time;
}

// Frames left to wait at the end.
s32 bobOmbBarrage_WaitGet(void) {
    return bobOmbBarrage_WaitTime;
}

// Counts one frame of the wait at the end.
void bobOmbBarrage_WaitUpdate(void) {
    bobOmbBarrage_WaitTime--;
}

// Remembers whether the minigame belongs to the Mini-Game Coaster.
void bobOmbBarrage_ModeSet(void) {
    bobOmbBarrage_IsCoaster = _CheckFlag(FLAG_COASTER);
}

// Whether the minigame belongs to the Mini-Game Coaster.
s32 bobOmbBarrage_ModeGet(void) {
    return bobOmbBarrage_IsCoaster;
}
