/*
 * Roll Call, everyone for themselves: the whole minigame.
 * The players count the things that move over the field, and add to their number with A or take away with B, in 30
 * seconds. Then the things are counted one after the other; everyone with the right number wins.
 * rollCall_Phase: phases of the game. rollCall_Game picks what is counted: walkers, ghosts or bombs, each with decoys
 * that do not count. Every kind of object uses the fields of RollCallActor in its own way.
 */
#include "common.h"
#include "engine/graphics.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "types.h"
#include "game/mgactor.h"
#include "game/board.h"
#include "math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define WRAP360_D(x) ((x) >= 360.0 ? (x) - 360.0 : ((x) < 0.0 ? (x) + 360.0 : (x)))
#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)
#define ACTOR_BACKGROUND 4
#define ACTOR_COUNTER 6
#define ACTOR_WALKER 10
#define ACTOR_DECOY 40
#define ACTOR_BLAST 45
#define POS_NUM 30
#define WALK_FRAMES 13

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct RollCallPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} RollCallPos; // sizeof 8

typedef struct RollCallWin {
    /* 0x00 */ u8 motion;
    /* 0x01 */ u8 unused;
} RollCallWin; // sizeof 2

/* rollCall_Phase: phases of the game */
enum { ROLL_GAME_INTRO, ROLL_GAME_START, ROLL_GAME_GUESS, ROLL_GAME_SORT, ROLL_GAME_COUNT, ROLL_GAME_EXIT };

/* rollCall_Game: what the players have to count */
enum { ROLL_WALKERS, ROLL_GHOSTS, ROLL_BOMBS };

/* RollCallActor.unk20 of a player */
enum { GUESSER_WAIT, GUESSER_PRESS, GUESSER_WIN, GUESSER_LOSE };

/* object list entry; every kind of object uses the fields in its own way */
typedef struct RollCallActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;       // background: sprite
    /* 0x08 */ f32 unk08[6];    // only cleared
    /* 0x20 */ u16 unk20;       // player: GUESSER_...; walker and bomb: step of the walk; ghost: direction, 0 to 59; counter: picture; blast: is on
    /* 0x22 */ u16 unk22;       // walker and bomb: frames until the next turn; ghost: 1 while it fades in; counter: size; player: win motion is on
    /* 0x24 */ u16 unk24;       // walker and bomb: leaves the field; ghost: frames until it fades in; player: presses the button
    /* 0x26 */ u16 unk26;       // ghost: frames until it fades out; bomb: is lit; player: frames of the button motion
    /* 0x28 */ u16 unk28;       // walker, ghost and bomb: number in the row that is counted; ghost before that: frames; player: guess
    /* 0x2A */ u16 unk2A;       // ghost: frames until it is gone; bomb: was counted out; player: how far a computer player may be off
    /* 0x2C */ u16 unk2C;       // ghost: vanishes; player: the number a computer player wants to reach
    /* 0x2E */ u16 unk2E;       // blast: sound is on; player: frames until a computer player presses again
    /* 0x30 */ s16 unk30;       // walker, ghost, bomb and player: alpha; counter: sprite
    /* 0x32 */ s16 unk32;       // ghost: frames it still turns, the sign is the side; player: frames until a computer player changes its guess
    /* 0x34 */ s16 unk34;       // only cleared
    /* 0x36 */ s16 unk36;       // walker: has left
    /* 0x38 */ f32 unk38[4];    // ghost: 0 angle of the floating, 2 speed
} RollCallActor; // sizeof 0x48

extern s16 rollCall_Timer;
extern RollCallActor rollCall_Actors[];
extern const s16 rollCall_StartText[];
extern s16 rollCall_Anims[];
extern s32 rollCall_PlayerMotions[][5];
extern f32 rollCall_PlayerPos[][3];
extern s32 rollCall_VoiceFiles[];
extern u16 rollCall_WinVoice[];
extern s16 rollCall_WalkFrames[][WALK_FRAMES];
extern RollCallPos rollCall_WalkerPos[];
extern s16 rollCall_GhostFrames[];
extern RollCallPos rollCall_GhostPos[];
extern s16 rollCall_BombWalkFrames[][WALK_FRAMES];
extern s16 rollCall_BombFuseFrames[];
extern s16 rollCall_BombGrowFrames[];
extern RollCallPos rollCall_BombPos[];
extern u8 rollCall_IsIntroSoundOn;
extern RollCallWin rollCall_WinMotion[];
extern u8 rollCall_Phase;
extern u8 rollCall_PhaseStep; // is added to the phase at the end of the frame
extern u8 rollCall_TexNo;
extern u8 rollCall_PlayerTexNo;
extern u8 rollCall_WalkerDecoyTexNo;
extern u8 rollCall_GhostDecoyTexNo1;
extern u8 rollCall_GhostDecoyTexNo2;
extern u8 rollCall_TargetNum; // how many there are to count
extern u16 rollCall_Tex;
extern u16 rollCall_PlayerTex;
extern u16 rollCall_WalkerDecoyTex;
extern u16 rollCall_GhostDecoyTex1;
extern u16 rollCall_GhostDecoyTex2;
extern u8 rollCall_IsPosUsed[];
extern u8 rollCall_IsResultShown;
extern u8 rollCall_IsSorted;
extern s8 rollCall_CountOrder[];
extern u8 rollCall_Count;
extern u8 rollCall_CountPause; // frames until the next one may be counted
extern u8 rollCall_IsCounting;
extern u8 rollCall_Game;
extern u8 rollCall_BlastNum;
extern u16 rollCall_WalkerSoundTimer;
extern u16 rollCall_GhostSoundTimer;
extern u16 rollCall_BombSoundTimer;
extern f32 rollCall_CameraRotX;
extern u8 rollCall_TimeLeft;
extern u8 rollCall_GhostDecoyNum;
extern u8 rollCall_IsPlaceUsed[];
extern u8 rollCall_WinnerNum;
extern u8 rollCall_BombLitNum;

void rollCall_StageInit(void);
void rollCall_GameExit(omObjData *);
void rollCall_FadeOutWait(omObjData *obj);
f32 rollCall_Atan(f32 x);
void rollCall_PolarGet(Vec *from, Vec *to, Vec *out);
void rollCall_BackgroundInit(omObjData *obj);
void rollCall_CounterInit(omObjData *obj);
void rollCall_CountStart(omObjData *obj);
void rollCall_TimeMain(omObjData *obj);
void rollCall_WalkerDecoyInit(omObjData *obj);
void rollCall_GhostDecoyInit(omObjData *obj);
void rollCall_BlastMain(omObjData *obj);
void rollCall_BombDecoyInit(omObjData *obj);
void rollCall_MotionSet(omObjData *obj, s32 index);
void rollCall_GameInit(omObjData *obj);
void rollCall_StopCheck(omObjData *obj);
void rollCall_ActorClear(void);
void rollCall_AnimClear(void);
void rollCall_OvlEntry(void);
void rollCall_CameraInit(omObjData *obj);
void rollCall_BackgroundMain(omObjData *obj);
void rollCall_CounterMain(omObjData *obj);
void rollCall_EndWait(omObjData *obj);
void rollCall_WinnerShow(omObjData *obj);
void rollCall_CountWait(omObjData *obj);
void rollCall_FinishWait(omObjData *obj);
void rollCall_TimeStart(omObjData *obj);
void rollCall_StartWait(omObjData *obj);
void rollCall_IntroMain(omObjData *obj);
void rollCall_WalkerMain(omObjData *obj);
void rollCall_WalkerInit(omObjData *obj);
void rollCall_WalkerDecoyMain(omObjData *obj);
void rollCall_GhostMain(omObjData *obj);
void rollCall_GhostInit(omObjData *obj);
void rollCall_GhostDecoyMain(omObjData *obj);
void rollCall_BlastInit(omObjData *obj);
void rollCall_BombMain(omObjData *obj);
void rollCall_BombInit(omObjData *obj);
void rollCall_BombDecoyMain(omObjData *obj);
f32 rollCall_MotionFrameGet(omObjData *obj);
void rollCall_PlayerMain(omObjData *obj);
void rollCall_PlayerInit(omObjData *obj);
void rollCall_GameMain(omObjData *obj);

// Starts the minigame.
void rollCall_OvlEntry(void) {
    rollCall_StageInit();
}

/* places the camera */
void rollCall_CameraInit(omObjData *obj) {
    Vec from;
    Vec to;
    Vec out;

    to.x = 680.0f;
    to.y = 0.0f;
    to.z = 2380.0f;
    from.x = 31.0f;
    from.y = 0.0f;
    from.z = 165.0f;
    rollCall_PolarGet(&from, &to, &out);
    Hu3DCamSetPerspective(0, 35.0f, 80.0f, 8000.0f);
    CZoom = out.x;
    CRot.x = WRAP360_D(360.0 - out.z - 10.0);
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = from.x;
    Center.z = from.z;
    rollCall_CameraRotX = CRot.x;
}

/* keeps the picture behind the field in its place */
void rollCall_BackgroundMain(omObjData *obj) {
    SprPosSet(rollCall_Actors[ACTOR_BACKGROUND].unk04, 0, 160, 120);
}

/* loads the picture behind the field */
void rollCall_BackgroundInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[ACTOR_BACKGROUND];

    rollCall_Anims[0] = espFileLoad(0x360000);
    actor->unk04 = SprCreate(1, 0);
    SprAttrReset(actor->unk04, 0, -1);
    SprScaleSet(actor->unk04, 0, 1.0f, 1.0f);
    SprAnimSet(actor->unk04, 0, rollCall_Anims[0], 0);
    SprBankSet(actor->unk04, 0, 0);
    SprAttrSet(actor->unk04, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(actor->unk04, 0, 160, 120);
    HuSprAnmModeSet(actor->unk04, 0, HUSPR_ANM_STOP);
    SprPrioSet(actor->unk04, 0, 0xFFF0);
    obj->func = rollCall_BackgroundMain;
}

// Adds the picture behind the field.
void rollCall_BackgroundCreate(void) {
    rollCall_Actors[4].obj = omAddObj(10, 1, 0, -1, rollCall_BackgroundInit);
}

/* shows how many have been counted */
void rollCall_CounterMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[ACTOR_COUNTER];

    if (rollCall_IsCounting == 1) {
        (rollCall_Actors + ACTOR_COUNTER)->unk22++;
        if ((rollCall_Actors + ACTOR_COUNTER)->unk22 > 10) {
            (rollCall_Actors + ACTOR_COUNTER)->unk22 = 10;
        }
        SprScaleSet(actor->unk30, 0, actor->unk22 * 0.1f, actor->unk22 * 0.1f);
        SprScaleSet(actor->unk30, 1, actor->unk22 * 0.1f, actor->unk22 * 0.1f);
        if (rollCall_Count < 10) {
            SprBankSet(actor->unk30, 0, 10);
        } else {
            SprBankSet(actor->unk30, 0, rollCall_Count / 10);
        }
        SprBankSet(actor->unk30, 1, rollCall_Count % 10);
    } else {
        SprBankSet(actor->unk30, 0, 10);
        SprBankSet(actor->unk30, 1, 10);
    }
}

/* makes the digits of the count */
void rollCall_CounterInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[ACTOR_COUNTER];

    actor->unk30 = SprCreate(2, 5);
    actor->unk20 = espFileLoad(0x360004);
    SprPosSet(actor->unk30, 0, 152, 32);
    SprAnimSet(actor->unk30, 0, actor->unk20, 0);
    HuSprAnmModeSet(actor->unk30, 0, HUSPR_ANM_STOP);
    SprAttrSet(actor->unk30, 0, HUSPR_ATTR_XLU);
    SprAttrSet(actor->unk30, 0, 0);
    SprScaleSet(actor->unk30, 0, 0.1f, 0.1f);
    HuSprParentSet(actor->unk30, 1, 0);
    SprPosSet(actor->unk30, 1, 20, 0);
    SprAnimSet(actor->unk30, 1, actor->unk20, 0);
    HuSprAnmModeSet(actor->unk30, 1, HUSPR_ANM_STOP);
    SprAttrSet(actor->unk30, 1, HUSPR_ATTR_XLU);
    SprAttrSet(actor->unk30, 1, 0);
    SprScaleSet(actor->unk30, 1, 0.1f, 0.1f);
    obj->func = rollCall_CounterMain;
}

// Adds the display of the count.
void rollCall_CounterCreate(void) {
    rollCall_Actors[6].obj = omAddObj(500, 0, 0, -1, rollCall_CounterInit);
}

/* the end of the game */
void rollCall_EndWait(omObjData *obj) {
    if (rollCall_Timer > 0) {
        rollCall_Timer--;
    } else {
        rollCall_PhaseStep = 1;
        rollCall_Timer = 0;
    }
}

/* gives 10 coins to the players with the right number and names them */
void rollCall_WinnerShow(omObjData *obj) {
    u8 characters[4];
    RollCallActor *actor;
    omObjData *player;
    s16 num;
    s16 i;

    if (_CheckFlag(FLAG_COASTER) != 0) {
        if (rollCall_Timer == 60) {
            num = 0;
            for (i = 0; i < 4; i++) {
                actor = &rollCall_Actors[i];
                if (actor->obj != NULL) {
                    player = actor->obj;
                    if (actor->unk20 == GUESSER_WIN) {
                        gPlayers[player->work[0]].coins_mg_bonus = 10;
                        characters[num] = gPlayers[player->work[0]].character;
                        num++;
                    } else {
                        gPlayers[player->work[0]].coins_mg_bonus = 0;
                    }
                }
            }
        }
    } else if (rollCall_Timer == 90) {
        num = 0;
        for (i = 0; i < 4; i++) {
            actor = &rollCall_Actors[i];
            if (actor->obj != NULL) {
                player = actor->obj;
                if (actor->unk20 == GUESSER_WIN) {
                    gPlayers[player->work[0]].coins_mg_bonus = 10;
                    characters[num] = gPlayers[player->work[0]].character;
                    num++;
                } else {
                    gPlayers[player->work[0]].coins_mg_bonus = 0;
                }
            }
        }
        switch (num) {
        case 0:
            GMesCreate(GMES_MES_DRAW);
            PlayMusic(87);
            rollCall_Timer = 120;
            break;
        case 1:
            GMesCreate(GMES_MES_WINNER, characters[0]);
            PlayMusic(81);
            rollCall_Timer = 120;
            break;
        case 2:
            GMesCreate(GMES_MES_WINNERS_2, characters[0], characters[1]);
            PlayMusic(82);
            rollCall_Timer = 168;
            break;
        case 3:
            GMesCreate(GMES_MES_WINNERS_3, characters[0], characters[1], characters[2]);
            PlayMusic(82);
            rollCall_Timer = 168;
            break;
        default:
            GMesCreate(GMES_MES_WINNERS_4, characters[0], characters[1], characters[2], characters[3]);
            PlayMusic(82);
            rollCall_Timer = 168;
            break;
        }
    }
    obj->func = rollCall_EndWait;
}

/* waits until all are counted */
void rollCall_CountWait(omObjData *obj) {
    if (rollCall_IsResultShown == 1) {
        if (_CheckFlag(FLAG_COASTER) != 0) {
            rollCall_Timer = 60;
        } else {
            rollCall_Timer = 90;
        }
        obj->func = rollCall_WinnerShow;
    }
}

/* a pause before the counting */
void rollCall_CountStart(omObjData *obj) {
    if (rollCall_Timer > 0) {
        if (--rollCall_Timer == 30) {
            rollCall_IsCounting = 1;
        }
    } else {
        rollCall_PhaseStep = 1;
        GMesTimerEnd();
        obj->func = rollCall_CountWait;
    }
}

/* waits for the text "finish" */
void rollCall_FinishWait(omObjData *obj) {
    if (GMesStatGet() == 0) {
        rollCall_Timer = 60;
        GMesTimerEnd();
        obj->func = rollCall_CountStart;
    }
}

/* 30 seconds to guess */
void rollCall_TimeMain(omObjData *obj) {
    if (rollCall_Timer > 0) {
        rollCall_Timer--;
        GMesTimerValueSet((rollCall_Timer + 29) / 30);
    } else {
        obj->func = rollCall_FinishWait;
        rollCall_PhaseStep = 1;
        GMesTimerValueSet(0);
        _CheckFlag(FLAG_COASTER);
        GMesCreate(GMES_MES_FINISH_A);
    }
}

// Starts the clock.
void rollCall_TimeStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 28);
    rollCall_Timer = 901;
    obj->func = rollCall_TimeMain;
}

/* waits for the text "start" */
void rollCall_StartWait(omObjData *obj) {
    if (GMesStatGet() == 0) {
        rollCall_PhaseStep = 1;
        rollCall_Timer = 0;
        PlayMusic(31);
        obj->func = rollCall_TimeStart;
    }
}

/* waits for the start */
void rollCall_IntroMain(omObjData *obj) {
    if (rollCall_Phase == ROLL_GAME_START) {
        GMesCreate(GMES_MES_START_A);
        obj->func = rollCall_StartWait;
    } else if (rollCall_Timer >= 30) {
        rollCall_PhaseStep = 1;
    } else {
        rollCall_Timer++;
    }
}

/* a walker goes around and keeps away from the others */
void rollCall_WalkerMove(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    RollCallActor *slot;
    omObjData *other;
    Vec from;
    Vec to;
    Vec out;
    f32 x;
    f32 z;
    u8 chance;
    s16 i;

    if (actor->unk22 == 0) {
        chance = rand8() % 30 + 60;
        actor->unk22 = chance;
        if (actor->unk24 == 1) {
            actor->unk24 = 0;
            chance = rand8() & 3;
            if (chance > 1) {
                obj->work[2] = rand8() & 7;
            } else if (chance == 0) {
                actor->unk24 = 1;
                chance = 30 - rand8() % 15;
                actor->unk22 = chance;
            }
        } else {
            chance = rand8() & 3;
            if (chance > 1) {
                if ((rand8() & 1) == 0) {
                    if (obj->work[2] == 0) {
                        obj->work[2] = 7;
                    } else {
                        obj->work[2]--;
                    }
                } else if (obj->work[2] == 7) {
                    obj->work[2] = 0;
                } else {
                    obj->work[2]++;
                }
            } else if (chance == 0) {
                actor->unk24 = 1;
                chance = 30 - rand8() % 15;
                actor->unk22 = chance;
            }
        }
    } else {
        actor->unk22--;
    }
    if (actor->unk24 == 0) {
        x = obj->trans.x + sindf(obj->work[2] * 45.0f) * 10.0f;
        z = obj->trans.z + cosdf(obj->work[2] * 45.0f) * 10.0f;
        for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
            if (obj->work[0] != i) {
                slot = &rollCall_Actors[i];
                other = slot->obj;
                if (other != NULL) {
                    from.x = x;
                    from.y = 0.0f;
                    from.z = z;
                    to.x = other->trans.x;
                    to.y = 0.0f;
                    to.z = other->trans.z;
                    rollCall_PolarGet(&from, &to, &out);
                    if (out.x < 120.0f) {
                        actor->unk24 = 1;
                        actor->unk22 = 10;
                        return;
                    }
                }
            }
        }
        for (i = ACTOR_DECOY; i < ACTOR_DECOY + 3; i++) {
            if (obj->work[0] != i) {
                slot = &rollCall_Actors[i];
                other = slot->obj;
                if (other != NULL) {
                    from.x = x;
                    from.y = 0.0f;
                    from.z = z;
                    to.x = other->trans.x;
                    to.y = 0.0f;
                    to.z = other->trans.z;
                    rollCall_PolarGet(&from, &to, &out);
                    if (out.x < 180.0f) {
                        actor->unk24 = 1;
                        actor->unk22 = 10;
                        return;
                    }
                }
            }
        }
        if (z > 550.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else if (z < -500.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else if (x > 620.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else if (x < -620.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else {
            obj->trans.x = x;
            obj->trans.z = z;
        }
    }
}

/* counts a walker, which then leaves */
void rollCall_WalkerCount(omObjData *obj) {
    s16 i;

    rollCall_Actors[obj->work[0]].unk38[0] = 20.0f;
    if (obj->trans.x >= 0.0f) {
        obj->work[2] = 2;
    } else {
        obj->work[2] = 6;
    }
    if (rollCall_Count == rollCall_TargetNum - 3) {
        HuAudSeqFadeOut(40);
    }
    rollCall_Count++;
    rollCall_CountPause = 10;
    if (rollCall_CountOrder[rollCall_Count] == -1) {
        rollCall_IsResultShown = 1;
        for (i = 0; i < 4; i++) {
            RollCallActor *player = &rollCall_Actors[i];

            if (player->obj != NULL && player->unk28 == rollCall_Count) {
                rollCall_WinnerNum++;
            }
        }
    } else {
        HuAudFXPlay(0x27C);
    }
}

/* a walker leaves at the side */
void rollCall_WalkerLeave(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    u8 gone = FALSE;

    obj->trans.x = sindf(obj->work[2] * 45.0f) * 20.0f + obj->trans.x;
    obj->trans.z = cosdf(obj->work[2] * 45.0f) * 20.0f + obj->trans.z;
    if (obj->trans.x > 2000.0f) {
        obj->trans.x = 2000.0f;
        gone = TRUE;
    } else if (obj->trans.x < -2000.0f) {
        obj->trans.x = -2000.0f;
        gone = TRUE;
    }
    if (!gone && actor->unk36 == 0) {
        actor->unk36 = 1;
        HuAudFXPlay(0x274);
    }
}

/* one step of a walker */
void rollCall_WalkerMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    switch (rollCall_Phase) {
    case ROLL_GAME_INTRO:
    case ROLL_GAME_START:
    case ROLL_GAME_GUESS:
        rollCall_WalkerMove(obj);
        if (rollCall_WalkerSoundTimer == 0) {
            rollCall_WalkerSoundTimer = rollCall_TargetNum * 15;
            omPauseChk();
        } else {
            rollCall_WalkerSoundTimer--;
        }
        if (actor->unk24 == 1) {
            actor->unk20 = 0;
        }
        if (rollCall_WalkFrames[obj->work[2]][actor->unk20 / 2] == -1) {
            actor->unk20 = 0;
        }
        HmfAnimTimeSet(obj->work[1], rollCall_WalkFrames[obj->work[2]][actor->unk20 / 2]);
        break;
    case ROLL_GAME_SORT:
        actor->unk20 = 0;
        if (obj->work[2] != 0) {
            if (obj->work[2] > 5) {
                obj->work[2]++;
                if (obj->work[2] > 7) {
                    obj->work[2] = 0;
                }
            } else {
                obj->work[2]--;
            }
        }
        HmfAnimTimeSet(obj->work[1], rollCall_WalkFrames[obj->work[2]][0]);
        break;
    case ROLL_GAME_COUNT:
        if (rollCall_CountPause == 0 && obj->work[0] == rollCall_CountOrder[rollCall_Count]) {
            rollCall_WalkerCount(obj);
        }
        if (actor->unk38[0] == 0.0f) {
            actor->unk20 = 0;
        } else {
            rollCall_WalkerLeave(obj);
        }
        if (rollCall_WalkFrames[obj->work[2]][actor->unk20] == -1) {
            actor->unk20 = 0;
        }
        HmfAnimTimeSet(obj->work[1], rollCall_WalkFrames[obj->work[2]][actor->unk20]);
        break;
    case ROLL_GAME_EXIT:
        actor->unk20 = 0;
        break;
    }
    actor->unk20++;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z);
    if (IS_PAUSED()) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    }
}

/* sets up a walker */
void rollCall_WalkerInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    void *data;
    u8 pos;

    obj->model[0] = ModelRead3(0x360005, 0x16A9);
    obj->work[2] = rand8() & 7;
    if (obj->work[0] == ACTOR_WALKER) {
        data = DataRead(0x360006);
        rollCall_Tex = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_TexNo = rollCall_Tex;
        HuMemMemoryFreePerm(data);
        rollCall_WalkerSoundTimer = rollCall_TargetNum * 15;
        actor->unk20 = 0;
    } else {
        obj->work[1] = rollCall_TexNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_Tex, 0, "kinop_dammy_tex_DEF");
        actor->unk20 = 0;
    }
    HmfAnimTimeSet(obj->work[1], rollCall_WalkFrames[obj->work[2]][0]);
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[1] = ModelRead(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    pos = rand8() % POS_NUM;
    while (rollCall_IsPosUsed[pos] != 0) {
        pos++;
        if (pos >= POS_NUM) {
            pos = 0;
        }
    }
    rollCall_IsPosUsed[pos] = 1;
    obj->trans.x = rollCall_WalkerPos[pos].x;
    obj->trans.y = 0.0f;
    obj->trans.z = rollCall_WalkerPos[pos].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.1f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z);
    obj->func = rollCall_WalkerMain;
}

/* makes 18 to 26 walkers */
void rollCall_WalkerCreate(void) {
    omObjData *obj;
    RollCallActor *actor;
    s16 i;

    rollCall_TargetNum = rand8() % 9 + 18;
    for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
        actor = &rollCall_Actors[i];
        obj = omAddObj(400, 2, 0, -1, rollCall_WalkerInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

/* one step of a decoy among the walkers */
void rollCall_WalkerDecoyMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    if (rollCall_Phase >= ROLL_GAME_SORT) {
        actor->unk30 -= 25;
        if (actor->unk30 < 0) {
            actor->unk30 = 0;
        }
    }
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
}

/* sets up a decoy among the walkers */
void rollCall_WalkerDecoyInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    void *data;
    u8 pos;

    obj->model[0] = ModelRead3(0x360005, 0x1689);
    if (obj->work[0] == ACTOR_DECOY) {
        data = DataRead(0x36000A);
        rollCall_WalkerDecoyTex = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_WalkerDecoyTexNo = rollCall_WalkerDecoyTex;
        HuMemMemoryFreePerm(data);
    } else {
        obj->work[1] = rollCall_WalkerDecoyTexNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_WalkerDecoyTex, 0, "kinop_dammy_tex_DEF");
    }
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DModelColorChangeInit(obj->model[0]);
    pos = rand8() % POS_NUM;
    while (rollCall_IsPosUsed[pos] != 0) {
        pos++;
        if (pos >= POS_NUM) {
            pos = 0;
        }
    }
    rollCall_IsPosUsed[pos] = 1;
    obj->trans.x = rollCall_WalkerPos[pos].x;
    obj->trans.y = 0.0f;
    obj->trans.z = rollCall_WalkerPos[pos].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    actor->unk30 = 255;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
    obj->func = rollCall_WalkerDecoyMain;
}

// Adds three decoys to the walkers.
void rollCall_WalkerDecoyCreate(void) {
    omObjData *obj;
    RollCallActor *slot;
    s16 i;

    for (i = ACTOR_DECOY; i < ACTOR_DECOY + 3; i++) {
        slot = &rollCall_Actors[i];
        obj = omAddObj(300, 1, 0, -1, rollCall_WalkerDecoyInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

/* a ghost floats around and fades in and out */
void rollCall_GhostMove(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    f32 x;
    f32 y;
    f32 z;
    f32 step;
    f32 size;

    if (actor->unk28 == 0) {
        if (actor->unk32 > 0) {
            actor->unk32--;
            if (actor->unk20 == 59) {
                actor->unk20 = 0;
            } else {
                actor->unk20++;
            }
        } else if (actor->unk32 < 0) {
            actor->unk32++;
            if (actor->unk20 == 0) {
                actor->unk20 = 59;
            } else {
                actor->unk20--;
            }
        } else {
            actor->unk28 = (rand8() % 50) + 40;
        }
    } else {
        if ((rand8() & 1) == 0) {
            actor->unk32 = (rand8() % 12) + 8;
        } else {
            actor->unk32 = -((rand8() % 12) + 8);
        }
        actor->unk28--;
    }
    x = obj->trans.x + sindf(actor->unk20 / 2 * 12.0f) * actor->unk38[2];
    z = obj->trans.z + cosdf(actor->unk20 / 2 * 12.0f) * actor->unk38[2];
    if ((x < 600.0f) & (x > -600.0f)) {
        obj->trans.x = x;
    }
    if ((z < 600.0f) & (z > -500.0f)) {
        obj->trans.z = z;
    }
    step = (rand8() % 30) * 0.1f;
    size = (rand8() % 25) * 0.1f;
    actor->unk38[0] = ST_WRAP360(step + actor->unk38[0]);
    y = obj->trans.y + sindf(actor->unk38[0]) * size;
    if ((y > 100.0f) & (y < 350.0f)) {
        obj->trans.y = y;
    }
    if (actor->unk22 == 0) {
        actor->unk30 -= 2;
        if (actor->unk30 <= 120) {
            actor->unk30 = 120;
            if (actor->unk24 == 0) {
                actor->unk22 ^= 1;
                actor->unk24 = (rand8() % 45) + 15;
            } else {
                actor->unk24--;
            }
        }
    } else {
        actor->unk30 += 5;
        if (actor->unk30 >= 255) {
            actor->unk30 = 255;
            if (actor->unk26 == 0) {
                actor->unk22 ^= 1;
                actor->unk26 = (rand8() % 60) + 60;
            } else {
                actor->unk26--;
            }
        }
    }
    HmfAnimTimeSet(obj->work[1], rollCall_GhostFrames[actor->unk20 / 2]);
}

/* counts a ghost, which then vanishes */
void rollCall_GhostCount(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    s16 i;

    actor->unk2A = 2;
    actor->unk2C = 1;
    if (rollCall_Count == rollCall_TargetNum - 3) {
        HuAudSeqFadeOut(40);
    }
    rollCall_Count++;
    rollCall_CountPause = 10;
    HuAudFXPlay(0x277);
    if (rollCall_CountOrder[rollCall_Count] == -1) {
        rollCall_IsResultShown = 1;
        for (i = 0; i < 4; i++) {
            RollCallActor *player = &rollCall_Actors[i];

            if (player->obj != NULL && player->unk28 == rollCall_Count) {
                rollCall_WinnerNum++;
            }
        }
    } else {
        HuAudFXPlay(0x27C);
    }
}

/* a ghost gets big for a moment, then vanishes */
void rollCall_GhostVanish(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    if (actor->unk2A != 0) {
        obj->scale.x += 0.3f;
        obj->scale.y += 0.3f;
        obj->scale.z += 0.3f;
        actor->unk2A--;
    } else {
        if (obj->scale.x > 0.0f) {
            obj->scale.x -= 0.1f;
            obj->scale.y -= 0.1f;
            obj->scale.z -= 0.1f;
        } else if (obj->scale.x < 0.0f) {
            obj->scale.x = 0.0f;
            obj->scale.y = 0.0f;
            obj->scale.z = 0.0f;
        }
        actor->unk30 -= 25;
        if (actor->unk30 < 0) {
            actor->unk30 = 0;
        }
    }
}

/* one step of a ghost */
void rollCall_GhostMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    switch (rollCall_Phase) {
    case ROLL_GAME_INTRO:
    case ROLL_GAME_START:
    case ROLL_GAME_GUESS:
        rollCall_GhostMove(obj);
        if (rollCall_GhostSoundTimer == 0) {
            rollCall_GhostSoundTimer = rollCall_TargetNum * 30;
            omPauseChk();
        } else {
            rollCall_GhostSoundTimer--;
        }
        break;
    case ROLL_GAME_SORT:
        if (actor->unk2A == 0) {
            actor->unk20 /= 2;
            actor->unk2A = 1;
        }
        if (actor->unk20 != 0) {
            if (actor->unk20 > 15) {
                actor->unk20++;
                if (actor->unk20 >= 30) {
                    actor->unk20 = 0;
                }
            } else {
                actor->unk20--;
            }
        }
        HmfAnimTimeSet(obj->work[1], rollCall_GhostFrames[actor->unk20]);
        if (actor->unk30 < 255) {
            actor->unk30 += 10;
            if (actor->unk30 > 255) {
                actor->unk30 = 255;
            }
        }
        actor->unk38[0] = ST_WRAP360(actor->unk38[0] + 5.0f);
        obj->trans.y = sindf(actor->unk38[0]) + obj->trans.y;
        break;
    case ROLL_GAME_COUNT:
        if (rollCall_CountPause == 0 && obj->work[0] == rollCall_CountOrder[rollCall_Count]) {
            rollCall_GhostCount(obj);
        }
        if (actor->unk2C == 1) {
            rollCall_GhostVanish(obj);
        }
        HmfAnimTimeSet(obj->work[1], rollCall_GhostFrames[actor->unk20]);
        actor->unk38[0] = ST_WRAP360(actor->unk38[0] + 5.0f);
        obj->trans.y = sindf(actor->unk38[0]) + obj->trans.y;
        break;
    case ROLL_GAME_EXIT:
        actor->unk20 = 0;
        actor->unk30 = 0;
        break;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
    if (IS_PAUSED()) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    }
}

/* sets up a ghost */
void rollCall_GhostInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    void *data;
    u8 pos;

    obj->model[0] = ModelRead3(0x360007, 0x16A9);
    if (obj->work[0] == ACTOR_WALKER) {
        data = DataRead(0x360008);
        rollCall_Tex = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_TexNo = rollCall_Tex;
        HuMemMemoryFreePerm(data);
        rollCall_GhostSoundTimer = rollCall_TargetNum * 30;
    } else {
        obj->work[1] = rollCall_TexNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_Tex, 0, "kinop_dammy_tex_DEF");
    }
    actor->unk20 = rand8() % 60;
    HmfAnimTimeSet(obj->work[1], rollCall_GhostFrames[actor->unk20]);
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelColorChangeInit(obj->model[0]);
    pos = rand8() % POS_NUM;
    while (rollCall_IsPosUsed[pos] != 0) {
        pos++;
        if (pos >= POS_NUM) {
            pos = 0;
        }
    }
    rollCall_IsPosUsed[pos] = 1;
    obj->trans.x = rollCall_GhostPos[pos].x;
    actor->unk38[0] = (rand8() % 36) * 10;
    obj->trans.y = (rand8() % 25) * 10.0f + 150.0f;
    obj->trans.z = rollCall_GhostPos[pos].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    actor->unk30 = (rand8() % 195) + 60;
    actor->unk22 = rand8() & 1;
    actor->unk24 = (rand8() % 45) + 15;
    actor->unk26 = (rand8() % 60) + 60;
    actor->unk28 = (rand8() % 15) + 45;
    actor->unk38[2] = (rand8() % 80) * 0.1f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
    obj->func = rollCall_GhostMain;
}

/* makes 16 to 20 ghosts */
void rollCall_GhostCreate(void) {
    omObjData *obj;
    RollCallActor *actor;
    s16 i;

    rollCall_TargetNum = rand8() % 5 + 16;
    for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
        actor = &rollCall_Actors[i];
        obj = omAddObj(400, 1, 0, -1, rollCall_GhostInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

/* one step of a decoy among the ghosts */
void rollCall_GhostDecoyMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.2f, 1.2f, 1.2f);
    if (rollCall_Phase >= ROLL_GAME_SORT) {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        actor->unk30 -= 25;
        if (actor->unk30 < 0) {
            actor->unk30 = 0;
        }
    }
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
}

/* sets up a decoy among the ghosts */
void rollCall_GhostDecoyInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    void *data;
    u8 pick;
    s16 i;

    obj->model[0] = ModelRead3(0x360005, 0x1689);
    if (obj->work[0] == ACTOR_DECOY) {
        data = DataRead(0x36000B);
        rollCall_WalkerDecoyTex = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_WalkerDecoyTexNo = rollCall_WalkerDecoyTex;
        HuMemMemoryFreePerm(data);
    } else if (obj->work[0] == ACTOR_DECOY + 1) {
        data = DataRead(0x36000C);
        rollCall_GhostDecoyTex1 = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_GhostDecoyTexNo1 = rollCall_GhostDecoyTex1;
        HuMemMemoryFreePerm(data);
    } else if (obj->work[0] == ACTOR_DECOY + 2) {
        data = DataRead(0x36000D);
        rollCall_GhostDecoyTex2 = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_GhostDecoyTexNo2 = rollCall_GhostDecoyTex2;
        HuMemMemoryFreePerm(data);
    } else {
        pick = rand8() % 3;
        if (pick == 0) {
            obj->work[1] = rollCall_WalkerDecoyTexNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_WalkerDecoyTex, 0, "kinop_dammy_tex_DEF");
        } else if (pick == 1) {
            obj->work[1] = rollCall_GhostDecoyTexNo1 = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_GhostDecoyTex1, 0, "kinop_dammy_tex_DEF");
        } else {
            obj->work[1] = rollCall_GhostDecoyTexNo2 = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_GhostDecoyTex2, 0, "kinop_dammy_tex_DEF");
        }
    }
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DModelColorChangeInit(obj->model[0]);
    obj->model[1] = ModelRead(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    pick = rand8() % POS_NUM;
    while (rollCall_IsPosUsed[pick] != 0) {
        pick++;
        if (pick >= POS_NUM) {
            pick = 0;
        }
    }
    rollCall_IsPosUsed[pick] = 1;
    obj->trans.x = rollCall_GhostPos[pick].x;
    obj->trans.y = 0.0f;
    obj->trans.z = rollCall_GhostPos[pick].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    rollCall_GhostDecoyNum++;
    actor->unk30 = 255;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.2f, 1.2f, 1.2f);
    obj->func = rollCall_GhostDecoyMain;
    if (rollCall_GhostDecoyNum >= 5) {
        for (i = 0; i < POS_NUM; i++) {
            // The original means [i]: only the last place gets free again.
            rollCall_IsPosUsed[pick] = 0;
        }
    }
}

// Adds five decoys to the ghosts.
void rollCall_GhostDecoyCreate(void) {
    omObjData *obj;
    RollCallActor *slot;
    s16 i;

    for (i = ACTOR_DECOY; i < ACTOR_DECOY + 5; i++) {
        slot = &rollCall_Actors[i];
        obj = omAddObj(300, 2, 0, -1, rollCall_GhostDecoyInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

/* one step of an explosion; it shakes the controllers */
void rollCall_BlastMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    RollCallActor *slot;
    omObjData *player;
    f32 frame;
    s16 i;

    if (actor->unk20 == 1) {
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
        obj->rot.x = rollCall_CameraRotX;
        Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
        if (actor->unk2E == 0 && !IS_PAUSED()) {
            actor->unk2E = 1;
            for (i = 0; i < 4; i++) {
                slot = &rollCall_Actors[i];
                if (slot->obj != NULL) {
                    player = slot->obj;
                    HuAudFXPlay(0x27B);
                    if (!(gPlayers[player->work[0]].flags & PLAYER_IS_CPU)) {
                        if (rollCall_Phase == ROLL_GAME_GUESS) {
                            omVibrate(player->work[0], 2, 2, 20);
                        } else {
                            omVibrate(player->work[0], 5, 0, 5);
                        }
                    }
                }
            }
        }
        frame = rollCall_MotionFrameGet(obj);
        if (Hu3DModelMotionMaxTimeGet(obj->model[0]) <= frame) {
            actor->unk20 = 0;
            actor->unk2E = 0;
        }
    } else {
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    }
    if (IS_PAUSED()) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* sets up an explosion */
void rollCall_BlastInit(omObjData *obj) {
    obj->model[0] = ModelRead(0x3B000E, 0x14B9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 4.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->func = rollCall_BlastMain;
}

// Adds five explosions, which are hidden at first.
void rollCall_BlastCreate(void) {
    omObjData *obj;
    RollCallActor *slot;
    s16 i;

    for (i = ACTOR_BLAST; i < ACTOR_BLAST + 5; i++) {
        slot = &rollCall_Actors[i];
        obj = omAddObj(450, 2, 0, -1, rollCall_BlastInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

/* a bomb walks around; up to four of them go off during the game */
void rollCall_BombMove(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    RollCallActor *slot;
    omObjData *other;
    Vec from;
    Vec to;
    Vec out;
    f32 x;
    f32 z;
    u8 chance;
    s16 i;

    if (actor->unk22 == 0) {
        chance = rand8() % 30 + 60;
        actor->unk22 = chance;
        if (actor->unk24 == 1) {
            actor->unk24 = 0;
            chance = rand8() & 3;
            if (chance > 1) {
                obj->work[2] = rand8() & 7;
            } else if (chance == 0) {
                actor->unk24 = 1;
                chance = 30 - rand8() % 15;
                actor->unk22 = chance;
            }
        } else {
            chance = rand8() & 3;
            if (chance > 1) {
                if ((rand8() & 1) == 0) {
                    if (obj->work[2] == 0) {
                        obj->work[2] = 7;
                    } else {
                        obj->work[2]--;
                    }
                } else if (obj->work[2] == 7) {
                    obj->work[2] = 0;
                } else {
                    obj->work[2]++;
                }
            } else if (chance == 0) {
                actor->unk24 = 1;
                chance = 30 - rand8() % 15;
                actor->unk22 = chance;
            }
        }
    } else {
        actor->unk22--;
    }
    if (actor->unk24 == 0) {
        x = obj->trans.x + sindf(obj->work[2] * 45.0f) * 8.0f;
        z = obj->trans.z + cosdf(obj->work[2] * 45.0f) * 8.0f;
        for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
            if (obj->work[0] != i) {
                slot = &rollCall_Actors[i];
                if (slot->obj != NULL) {
                    other = slot->obj;
                    if (actor->unk2A == 0) {
                        from.x = x;
                        from.y = 0.0f;
                        from.z = z;
                        to.x = other->trans.x;
                        to.y = 0.0f;
                        to.z = other->trans.z;
                        rollCall_PolarGet(&from, &to, &out);
                        if (out.x < 120.0f) {
                            actor->unk24 = 1;
                            actor->unk22 = 10;
                            return;
                        }
                    }
                }
            }
        }
        for (i = ACTOR_DECOY; i < ACTOR_DECOY + 3; i++) {
            if (obj->work[0] != i) {
                slot = &rollCall_Actors[i];
                if (slot->obj != NULL) {
                    other = slot->obj;
                    from.x = x;
                    from.y = 0.0f;
                    from.z = z;
                    to.x = other->trans.x;
                    to.y = 0.0f;
                    to.z = other->trans.z;
                    rollCall_PolarGet(&from, &to, &out);
                    if (out.x < 180.0f) {
                        actor->unk24 = 1;
                        actor->unk22 = 10;
                        return;
                    }
                }
            }
        }
        if (z > 550.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else if (z < -500.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else if (x > 620.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else if (x < -620.0f) {
            actor->unk24 = 1;
            actor->unk22 = 10;
        } else {
            obj->trans.x = x;
            obj->trans.z = z;
        }
    } else if (rollCall_Phase == ROLL_GAME_GUESS && !IS_PAUSED()) {
        switch (rollCall_BombLitNum) {
        case 0:
            if (rollCall_Timer > 150 && rollCall_Timer < 750) {
                chance = rand8() % 50;
                if (chance == 30) {
                    chance = rand8() % 30;
                    if (chance == 25) {
                        actor->unk26 = 1;
                        rollCall_BombLitNum++;
                    }
                }
            }
            break;
        case 1:
            if (rollCall_Timer > 150 && rollCall_Timer <= 600) {
                chance = rand8() % 50;
                if (chance == 30) {
                    chance = rand8() % 30;
                    if (chance == 25) {
                        actor->unk26 = 1;
                        rollCall_BombLitNum++;
                    }
                }
            }
            break;
        case 2:
            if (rollCall_Timer > 150 && rollCall_Timer <= 450) {
                chance = rand8() % 50;
                if (chance == 30) {
                    chance = rand8() % 30;
                    if (chance == 25) {
                        actor->unk26 = 1;
                        rollCall_BombLitNum++;
                    }
                }
            }
            break;
        case 3:
            if (rollCall_Timer > 150 && rollCall_Timer <= 300) {
                chance = rand8() % 50;
                if (chance == 30) {
                    chance = rand8() % 30;
                    if (chance == 25) {
                        actor->unk26 = 1;
                        rollCall_BombLitNum++;
                    }
                }
            }
            break;
        }
    }
}

/* counts a bomb, which then goes off */
void rollCall_BombCount(omObjData *obj) {
    s16 i;

    rollCall_Actors[obj->work[0]].unk26 = 1;
    if (rollCall_Count == rollCall_TargetNum - rollCall_BlastNum - 3) {
        HuAudSeqFadeOut(40);
    }
    rollCall_Count++;
    rollCall_CountPause = 10;
    if (rollCall_CountOrder[rollCall_Count] == -1) {
        rollCall_IsResultShown = 1;
        for (i = 0; i < 4; i++) {
            RollCallActor *player = &rollCall_Actors[i];

            if (player->obj != NULL && player->unk28 == rollCall_Count) {
                rollCall_WinnerNum++;
            }
        }
    } else {
        HuAudFXPlay(0x27C);
    }
}

/* the fuse of a bomb burns: it turns to the front and swells */
void rollCall_BombFuse(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    if (actor->unk28 == 0) {
        actor->unk20 = 0;
        if (obj->work[2] != 0) {
            if (obj->work[2] > 5) {
                obj->work[2]++;
                if (obj->work[2] > 7) {
                    obj->work[2] = 0;
                }
            } else {
                obj->work[2]--;
            }
        } else {
            actor->unk28 = 1;
        }
    } else if (actor->unk20 > 20 && actor->unk20 < 28) {
        obj->scale.x += 0.05f;
        obj->scale.y += 0.05f;
        obj->scale.z += 0.05f;
    } else if (actor->unk20 > 28 && actor->unk20 < 36) {
        obj->scale.x -= 0.02f;
        obj->scale.y -= 0.02f;
        obj->scale.z -= 0.02f;
    } else if (actor->unk20 > 36 && actor->unk20 < 44) {
        obj->scale.x += 0.05f;
        obj->scale.y += 0.05f;
        obj->scale.z += 0.05f;
    } else if (actor->unk20 > 44 && actor->unk20 < 52) {
        obj->scale.x -= 0.02f;
        obj->scale.y -= 0.02f;
        obj->scale.z -= 0.02f;
    } else if (actor->unk20 > 52 && actor->unk20 < 60) {
        obj->scale.x += 0.07f;
        obj->scale.y += 0.07f;
        obj->scale.z += 0.07f;
    } else {
        obj->scale.x += 0.01f;
        obj->scale.y += 0.01f;
        obj->scale.z += 0.01f;
    }
}

// A bomb swells while it is counted.
void rollCall_BombGrow(omObjData *obj) {
    obj->scale.x += 0.08f;
    obj->scale.y += 0.08f;
    obj->scale.z += 0.08f;
}

/* starts an explosion */
void rollCall_BlastStart(f32 x, f32 y, f32 z, f32 scale) {
    RollCallActor *actor;
    omObjData *obj;
    s16 i;

    for (i = ACTOR_BLAST; i < ACTOR_BLAST + 5; i++) {
        actor = &rollCall_Actors[i];
        if (actor->obj != NULL && actor->unk20 == 0) {
            break;
        }
    }
    if (i < ACTOR_BLAST + 5) {
        obj = actor->obj;
        obj->trans.x = x;
        obj->trans.y = y;
        obj->trans.z = z;
        obj->scale.x = obj->scale.y = obj->scale.z = scale;
        actor->unk20 = 1;
        if (rollCall_Phase == ROLL_GAME_GUESS) {
            rollCall_BlastNum++;
        }
    }
}

/* one step of a bomb */
void rollCall_BombMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    switch (rollCall_Phase) {
    case ROLL_GAME_INTRO:
    case ROLL_GAME_START:
    case ROLL_GAME_GUESS:
        if (!IS_PAUSED() && (rand8() % 60) == 33 && (rand8() % 20) == 10) {
            HuAudFXPlay(0x278);
        }
        if (rollCall_BombSoundTimer == 0) {
            rollCall_BombSoundTimer = rollCall_TargetNum * 15;
            omPauseChk();
        } else {
            rollCall_BombSoundTimer--;
        }
        if (actor->unk26 == 0) {
            rollCall_BombMove(obj);
            if (actor->unk24 == 1) {
                actor->unk20 = 0;
            }
            if (rollCall_BombWalkFrames[obj->work[2]][actor->unk20 / 2] == -1) {
                actor->unk20 = 0;
            }
            HmfAnimTimeSet(obj->work[1], rollCall_BombWalkFrames[obj->work[2]][actor->unk20 / 2]);
        } else if (actor->unk2A == 0) {
            rollCall_BombFuse(obj);
            if (rollCall_BombFuseFrames[actor->unk20] == -1) {
                actor->unk2A = 1;
                rollCall_BlastStart(obj->trans.x, obj->trans.y + 200.0f, obj->trans.z, 4.0f);
            }
            HmfAnimTimeSet(obj->work[1], rollCall_BombFuseFrames[actor->unk20]);
        }
        break;
    case ROLL_GAME_SORT:
        actor->unk20 = 0;
        if (obj->work[2] != 0) {
            if (obj->work[2] > 5) {
                obj->work[2]++;
                if (obj->work[2] > 7) {
                    obj->work[2] = 0;
                }
            } else {
                obj->work[2]--;
            }
        }
        HmfAnimTimeSet(obj->work[1], rollCall_BombWalkFrames[obj->work[2]][0]);
        break;
    case ROLL_GAME_COUNT:
        if (rollCall_CountPause == 0 && obj->work[0] == rollCall_CountOrder[rollCall_Count]) {
            rollCall_BombCount(obj);
        }
        if (actor->unk26 != 0) {
            if (actor->unk2A == 0) {
                rollCall_BombGrow(obj);
                if (rollCall_BombGrowFrames[actor->unk20] == -1) {
                    actor->unk2A = 1;
                    rollCall_BlastStart(obj->trans.x, obj->trans.y + 150.0f, obj->trans.z, 3.0f);
                }
                HmfAnimTimeSet(obj->work[1], rollCall_BombGrowFrames[actor->unk20]);
            }
        } else {
            actor->unk20 = 0;
        }
        break;
    case ROLL_GAME_EXIT:
        actor->unk20 = 0;
        break;
    }
    actor->unk20++;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    if (IS_PAUSED()) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else if (actor->unk2A == 1) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    }
}

/* sets up a bomb */
void rollCall_BombInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    void *data;
    u8 pos;

    obj->model[0] = ModelRead3(0x360005, 0x16A9);
    obj->work[2] = rand8() & 7;
    if (obj->work[0] == ACTOR_WALKER) {
        data = DataRead(0x360009);
        rollCall_Tex = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_TexNo = rollCall_Tex;
        HuMemMemoryFreePerm(data);
        rollCall_BombSoundTimer = rollCall_TargetNum * 15;
        actor->unk20 = 0;
    } else {
        obj->work[1] = rollCall_TexNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_Tex, 0, "kinop_dammy_tex_DEF");
        actor->unk20 = 0;
    }
    HmfAnimTimeSet(obj->work[1], rollCall_BombWalkFrames[obj->work[2]][0]);
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->model[1] = ModelRead(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    pos = rand8() % POS_NUM;
    while (rollCall_IsPosUsed[pos] != 0) {
        pos++;
        if (pos >= POS_NUM) {
            pos = 0;
        }
    }
    rollCall_IsPosUsed[pos] = 1;
    obj->trans.x = rollCall_BombPos[pos].x;
    obj->trans.y = 0.0f;
    obj->trans.z = rollCall_BombPos[pos].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z);
    obj->func = rollCall_BombMain;
}

/* makes 17 to 20 bombs */
void rollCall_BombCreate(void) {
    omObjData *obj;
    RollCallActor *actor;
    s16 i;

    rollCall_TargetNum = (rand8() & 3) + 17;
    for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
        actor = &rollCall_Actors[i];
        obj = omAddObj(400, 2, 0, -1, rollCall_BombInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

/* one step of a decoy among the bombs */
void rollCall_BombDecoyMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    if (rollCall_Phase >= ROLL_GAME_SORT) {
        actor->unk30 -= 25;
        if (actor->unk30 < 0) {
            actor->unk30 = 0;
        }
    }
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
}

/* sets up a decoy among the bombs */
void rollCall_BombDecoyInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    void *data;
    u8 pos;

    obj->model[0] = ModelRead3(0x360005, 0x1689);
    if (obj->work[0] == ACTOR_DECOY) {
        data = DataRead(0x36000E);
        rollCall_WalkerDecoyTex = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "kinop_dammy_tex_DEF");
        obj->work[1] = rollCall_WalkerDecoyTexNo = rollCall_WalkerDecoyTex;
        HuMemMemoryFreePerm(data);
    } else {
        obj->work[1] = rollCall_WalkerDecoyTexNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, rollCall_WalkerDecoyTex, 0, "kinop_dammy_tex_DEF");
    }
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DModelColorChangeInit(obj->model[0]);
    pos = rand8() % POS_NUM;
    while (rollCall_IsPosUsed[pos] != 0) {
        pos++;
        if (pos >= POS_NUM) {
            pos = 0;
        }
    }
    rollCall_IsPosUsed[pos] = 1;
    obj->trans.x = rollCall_BombPos[pos].x;
    obj->trans.y = 0.0f;
    obj->trans.z = rollCall_BombPos[pos].z;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.2f;
    actor->unk30 = 255;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[0], actor->unk30);
    obj->func = rollCall_BombDecoyMain;
}

// Adds three decoys to the bombs.
void rollCall_BombDecoyCreate(void) {
    omObjData *obj;
    RollCallActor *slot;
    s16 i;

    for (i = ACTOR_DECOY; i < ACTOR_DECOY + 3; i++) {
        slot = &rollCall_Actors[i];
        obj = omAddObj(300, 2, 0, -1, rollCall_BombDecoyInit);
        omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

/* clears the buttons of a player */
void rollCall_PadClear(s32 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

// Sets the motion of a player.
void rollCall_MotionSet(omObjData *obj, s32 index) {
    if (index >= 0 && index < 4) {
        Hu3DMotionCopy(*obj->model, obj->motion[index]);
    }
}

/* changes softly to another motion */
void rollCall_MotionChange(omObjData *obj, u16 no, s16 start, s16 time) {
    if (no < 4) {
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[no]), start, time, 1);
    }
}

/* returns the frame of the motion */
f32 rollCall_MotionFrameGet(omObjData *obj) {
    u8 model = obj->model[0];
    f32 frame = Hu3DMotionShiftTimeGet(model);

    if (frame == -1.0) {
        frame = Hu3DMotionTimeGet(model);
    }
    return frame;
}

/* a player has the right number */
void rollCall_PlayerWin(omObjData *obj) {
    s16 pan[4] = { 0x20, 0x30, 0x50, 0x60 };

    rollCall_MotionSet(obj, 2);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
    if (rollCall_WinnerNum > 1) {
        CharVoicePlayPan(rollCall_VoiceFiles[gPlayers[obj->work[0]].character] | rollCall_WinVoice[rollCall_WinMotion[obj->work[0]].motion], pan[obj->work[3]]);
    } else {
        CharVoicePlay(rollCall_VoiceFiles[gPlayers[obj->work[0]].character] | rollCall_WinVoice[rollCall_WinMotion[obj->work[0]].motion]);
    }
}

/* a player has the wrong number */
void rollCall_PlayerLose(omObjData *obj) {
    rollCall_MotionSet(obj, 3);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
}

// Motion of a player who presses the button.
void rollCall_PlayerPressMotion(omObjData *obj) {
    rollCall_MotionSet(obj, 1);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

// Motion of a player who waits.
void rollCall_PlayerWaitMotion(omObjData *obj) {
    rollCall_MotionSet(obj, 0);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

/* a computer player changes the number */
void rollCall_ComGuess(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    if (actor->unk28 == actor->unk2C) {
        if (actor->unk32 == 0) {
            actor->unk2C = rand8() % actor->unk2A + (rollCall_TargetNum - rollCall_BlastNum - actor->unk2A / 2);
        } else {
            actor->unk32--;
        }
    } else if (actor->unk2E == 0) {
        if (actor->unk28 > actor->unk2C) {
            actor->unk28--;
        } else {
            actor->unk28++;
        }
        HuAudFXPlay(0x27C);
        if (actor->unk28 == actor->unk2C) {
            actor->unk32 = (rand8() % 60) + 60;
        }
        actor->unk2E = (rand8() % 20) + 10;
    } else {
        actor->unk2E--;
    }
}

/* a person changes the number: A for more, B for less */
void rollCall_PlayerGuess(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    if (rollCall_Phase == ROLL_GAME_GUESS) {
        if (HuPadBtnDown[gPlayers[obj->work[0]].port] & A_BUTTON) {
            actor->unk28++;
            HuAudFXPlay(0x27C);
            if (actor->unk28 > 99) {
                actor->unk28 = 99;
            }
        } else if (HuPadBtnDown[gPlayers[obj->work[0]].port] & B_BUTTON) {
            if (actor->unk28 == 0) {
                actor->unk28 = 0;
            } else {
                actor->unk28--;
                HuAudFXPlay(0x27C);
            }
        }
    }
}

/* changes the motion of a player */
void rollCall_PlayerMotionMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    switch (rollCall_Phase) {
    case ROLL_GAME_INTRO:
    case ROLL_GAME_START:
        break;
    case ROLL_GAME_GUESS:
        if (actor->unk20 == GUESSER_WAIT) {
            if (actor->unk24 == 0) {
                rollCall_MotionChange(obj, 1, 0, (u8) (rand8() % 15 + 15));
                actor->unk24 = 1;
            } else if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0) {
                rollCall_PlayerPressMotion(obj);
                actor->unk20 = GUESSER_PRESS;
                actor->unk24 = 0;
            }
        }
        break;
    case ROLL_GAME_SORT:
        if (actor->unk20 == GUESSER_PRESS) {
            if (actor->unk24 == 0) {
                rollCall_MotionChange(obj, 0, 0, 20);
                actor->unk24 = 1;
            } else if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0) {
                rollCall_PlayerWaitMotion(obj);
                actor->unk20 = GUESSER_WAIT;
                actor->unk24 = 0;
            }
        }
        if (actor->unk26 != 0) {
            actor->unk26--;
            obj->rot.y = ST_WRAP360(obj->rot.y + 20.0f);
        }
        break;
    case ROLL_GAME_COUNT:
        if (_CheckFlag(FLAG_COASTER) != 0) {
            if (rollCall_IsResultShown == 1 && actor->unk22 == 0) {
                if (actor->unk28 == rollCall_Count) {
                    actor->unk20 = GUESSER_WIN;
                } else {
                    actor->unk20 = GUESSER_LOSE;
                }
                actor->unk22 = 1;
            }
        } else if (rollCall_IsResultShown == 1 && actor->unk22 == 0) {
            if (actor->unk28 == rollCall_Count) {
                rollCall_PlayerWin(obj);
                actor->unk20 = GUESSER_WIN;
            } else {
                rollCall_PlayerLose(obj);
                actor->unk20 = GUESSER_LOSE;
            }
            actor->unk22 = 1;
        }
        break;
    case ROLL_GAME_EXIT:
        break;
    }
}

/* one step of a player */
void rollCall_PlayerMain(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];

    u8 digit;

    switch (rollCall_Phase) {
    case ROLL_GAME_GUESS:
        if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
            rollCall_ComGuess(obj);
        } else {
            rollCall_PlayerGuess(obj);
        }
        break;
    case ROLL_GAME_COUNT:
        if (_CheckFlag(FLAG_COASTER) == 0 && rollCall_IsResultShown == 1) {
            actor->unk30 -= 12;
            if (actor->unk30 < 0) {
                actor->unk30 = 0;
            }
        }
        break;
    }
    rollCall_PlayerMotionMain(obj);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, obj->scale.y, 1.5f);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[2], actor->unk30);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[4], actor->unk30);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[3], 1.0f, 1.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[3], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[3], actor->unk30);
    if (actor->unk28 < 10) {
        digit = 10;
        HmfAnimTimeSet(obj->work[1], digit);
    } else {
        digit = actor->unk28 / 10;
        HmfAnimTimeSet(obj->work[1], digit);
    }
    digit = actor->unk28 % 10;
    HmfAnimTimeSet(obj->work[2], digit);
}

/* sets up a player */
void rollCall_PlayerInit(omObjData *obj) {
    RollCallActor *actor = &rollCall_Actors[obj->work[0]];
    u16 character = gPlayers[obj->work[0]].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    void *data;
    u8 pos;

    obj->model[0] = ModelRead3(dir | CharFileNoTbl[character].model[0], 0x2B9);
    MotionRead(obj, 0, dir | rollCall_PlayerMotions[character][0]);
    MotionRead(obj, 1, dir | rollCall_PlayerMotions[character][1]);
    if ((rand8() & 1) == 0) {
        MotionRead(obj, 2, dir | rollCall_PlayerMotions[character][2]);
        rollCall_WinMotion[obj->work[0]].motion = 0;
    } else {
        MotionRead(obj, 2, dir | rollCall_PlayerMotions[character][3]);
        rollCall_WinMotion[obj->work[0]].motion = 1;
    }
    MotionRead(obj, 3, dir | rollCall_PlayerMotions[character][4]);
    obj->model[1] = ModelRead(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 5.0f, 0.0f);
    obj->model[2] = ModelRead3(0x360002, 0x1689);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelColorChangeInit(obj->model[2]);
    obj->model[3] = ModelRead3(0x360001, 0x1689);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[4] = ModelRead3(0x360003, 0x1689);
    Hu3DMotionAttrChange(obj->model[4], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelColorChangeInit(obj->model[4]);
    if (obj->work[0] == 0) {
        data = DataRead(0x360004);
        rollCall_PlayerTex = HmfAnimCreate(HmfModelData[obj->model[3]].hmf, data, 0, "0_DEF");
        obj->work[1] = rollCall_PlayerTexNo = rollCall_PlayerTex;
        obj->work[2] = rollCall_PlayerTexNo = HmfAnimLink(HmfModelData[obj->model[3]].hmf, rollCall_PlayerTex, 0, "1_DEF");
        HuMemMemoryFreePerm(data);
    } else {
        obj->work[1] = rollCall_PlayerTexNo = HmfAnimLink(HmfModelData[obj->model[3]].hmf, rollCall_PlayerTex, 0, "0_DEF");
        obj->work[2] = rollCall_PlayerTexNo = HmfAnimLink(HmfModelData[obj->model[3]].hmf, rollCall_PlayerTex, 0, "1_DEF");
    }
    HmfAnimTimeSet(obj->work[1], 10);
    HmfAnimTimeSet(obj->work[2], 0);
    HmfAnimFlagSet(obj->work[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HmfAnimFlagSet(obj->work[2], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    Hu3DModelColorChangeInit(obj->model[3]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    do {
        pos = rand8() & 3;
    } while (rollCall_IsPlaceUsed[pos] != 0);
    obj->work[3] = pos;
    rollCall_IsPlaceUsed[pos] = 1;
    obj->trans.x = rollCall_PlayerPos[pos][0];
    obj->trans.y = rollCall_PlayerPos[pos][1];
    obj->trans.z = rollCall_PlayerPos[pos][2];
    obj->rot.y = 180.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    rollCall_PlayerWaitMotion(obj);
    actor->unk20 = GUESSER_WAIT;
    actor->unk30 = 255;
    actor->unk26 = 9;
    actor->unk28 = 0;
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        switch (gPlayers[obj->work[0]].cpu_difficulty) {
        case 0:
            actor->unk2A = (rand8() % 6) + 6;
            break;
        case 1:
            actor->unk2A = (rand8() % 4) + 4;
            break;
        case 2:
            actor->unk2A = (rand8() % 3) + 3;
            break;
        default:
            actor->unk2A = (rand8() & 1) + 2;
            break;
        }
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, obj->scale.y, 1.5f);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[2], actor->unk30);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[4], actor->unk30);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[3], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelTPLvlSet(obj->model[3], actor->unk30);
    rollCall_PadClear(obj->work[0]);
    obj->func = rollCall_PlayerMain;
}

static inline u8 GetRollCallPlayerNo(s16 no) {
    u8 playerNo;

    switch (no) {
    case 1:
        playerNo = 1;
        break;
    case 2:
        playerNo = 2;
        break;
    case 3:
        playerNo = 3;
        break;
    default:
    case 0:
        playerNo = 0;
        break;
    }
    return playerNo;
}

/* makes the players */
void rollCall_PlayerCreate(void) {
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        RollCallActor *actor = &rollCall_Actors[i];
        s32 no = i;

        obj = omAddObj(200, 5, 4, -1, rollCall_PlayerInit);
        obj->work[0] = GetRollCallPlayerNo(no);
        actor->obj = obj;
        MgPlayerNum += 1;
    }
}

// Leaves the minigame.
void rollCall_GameExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Leaves after the picture is dark.
void rollCall_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = rollCall_GameExit;
    }
}

/* leaves when the game is stopped */
void rollCall_StopCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = rollCall_FadeOutWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

/* goes to the next phase */
void rollCall_PhaseUpdate(void) {
    rollCall_Phase += rollCall_PhaseStep;
    rollCall_PhaseStep = 0;
}

/* sorts the walkers: those at the sides are counted first */
void rollCall_WalkerSort(void) {
    RollCallActor *actor;
    RollCallActor *other;
    omObjData *obj;
    f32 dist;
    s16 num = 0;
    s16 i;
    s16 j;
    s16 k;

    for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
        actor = &rollCall_Actors[i];
        obj = actor->obj;
        dist = kmc_sqrtf(obj->trans.x * obj->trans.x);
        for (j = 0; j < rollCall_TargetNum; j++) {
            if (rollCall_CountOrder[j] == -1) {
                rollCall_CountOrder[j] = obj->work[0];
                num++;
                break;
            }
            other = &rollCall_Actors[rollCall_CountOrder[j]];
            if (kmc_sqrtf(other->obj->trans.x * other->obj->trans.x) < dist) {
                for (k = num; j < k; k--) {
                    rollCall_CountOrder[k] = rollCall_CountOrder[k - 1];
                }
                rollCall_CountOrder[j] = obj->work[0];
                num++;
                break;
            }
        }
    }
    rollCall_IsSorted = 1;
}

/* sorts the bombs that are left: from the back to the front */
void rollCall_BombSort(void) {
    RollCallActor *actor;
    RollCallActor *other;
    omObjData *obj;
    s16 num = 0;
    s16 i;
    s16 j;
    s16 k;

    for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
        actor = &rollCall_Actors[i];
        obj = actor->obj;
        for (j = 0; j < rollCall_TargetNum; j++) {
            if (actor->unk26 == 0) {
                if (rollCall_CountOrder[j] == -1) {
                    rollCall_CountOrder[j] = obj->work[0];
                    num++;
                    break;
                }
                other = &rollCall_Actors[rollCall_CountOrder[j]];
                if (obj->trans.z < other->obj->trans.z) {
                    for (k = num; j < k; k--) {
                        rollCall_CountOrder[k] = rollCall_CountOrder[k - 1];
                    }
                    rollCall_CountOrder[j] = obj->work[0];
                    num++;
                    break;
                }
            }
        }
    }
    rollCall_IsSorted = 1;
}

/* sorts the ghosts: from the front to the back */
void rollCall_GhostSort(void) {
    RollCallActor *actor;
    RollCallActor *other;
    omObjData *obj;
    s16 num = 0;
    s16 i;
    s16 j;
    s16 k;

    for (i = ACTOR_WALKER; i < rollCall_TargetNum + ACTOR_WALKER; i++) {
        actor = &rollCall_Actors[i];
        obj = actor->obj;
        for (j = 0; j < rollCall_TargetNum; j++) {
            if (rollCall_CountOrder[j] == -1) {
                rollCall_CountOrder[j] = obj->work[0];
                num++;
                break;
            }
            other = &rollCall_Actors[rollCall_CountOrder[j]];
            if (obj->trans.z > other->obj->trans.z) {
                for (k = num; j < k; k--) {
                    rollCall_CountOrder[k] = rollCall_CountOrder[k - 1];
                }
                rollCall_CountOrder[j] = obj->work[0];
                num++;
                break;
            }
        }
    }
    rollCall_IsSorted = 1;
}

/* one step of the game */
void rollCall_GameMain(omObjData *obj) {
    if (rollCall_IsIntroSoundOn == 0) {
        HuAudFXPlay(0x4A1);
        rollCall_IsIntroSoundOn = 1;
    }
    rollCall_PhaseUpdate();
    switch (rollCall_Phase) {
    case ROLL_GAME_SORT:
        if (rollCall_IsSorted == 0) {
            switch (rollCall_Game) {
            case ROLL_WALKERS:
                rollCall_WalkerSort();
                break;
            case ROLL_GHOSTS:
                rollCall_GhostSort();
                break;
            default:
                rollCall_BombSort();
                break;
            }
        }
        break;
    case ROLL_GAME_COUNT:
        if (rollCall_CountPause != 0) {
            rollCall_CountPause--;
        }
        break;
    case ROLL_GAME_EXIT:
        InitFadeOut(0, 20);
        obj->func = rollCall_FadeOutWait;
        break;
    }
}

/* clears the data of the game */
void rollCall_GameClear(void) {
    s16 i;

    rollCall_Phase = rollCall_PhaseStep = 0;
    rollCall_IsResultShown = 0;
    rollCall_IsSorted = 0;
    rollCall_Count = 0;
    rollCall_CountPause = 0;
    rollCall_IsCounting = 0;
    rollCall_BlastNum = 0;
    rollCall_TimeLeft = 30;
    rollCall_GhostDecoyNum = 0;
    rollCall_WinnerNum = 0;
    for (i = 0; i < POS_NUM; i++) {
        rollCall_IsPosUsed[i] = 0;
        rollCall_CountOrder[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        rollCall_IsPlaceUsed[i] = 0;
    }
}

/* makes the objects of the game */
void rollCall_GameInit(omObjData *obj) {
    rollCall_ActorClear();
    rollCall_AnimClear();
    rollCall_GameClear();
    rollCall_BackgroundCreate();
    rollCall_PlayerCreate();
    rollCall_CounterCreate();
    switch (mgVariantNo) {
    case 0:
        rollCall_WalkerDecoyCreate();
        rollCall_WalkerCreate();
        rollCall_Game = ROLL_WALKERS;
        break;
    case 1:
        rollCall_GhostDecoyCreate();
        rollCall_GhostCreate();
        rollCall_Game = ROLL_GHOSTS;
        break;
    default:
        rollCall_BombDecoyCreate();
        rollCall_BombCreate();
        rollCall_BlastCreate();
        rollCall_Game = ROLL_BOMBS;
        break;
    }
    InitFadeIn(0, 16);
    obj->func = rollCall_GameMain;
    omAddObj(50, 0, 0, -1, rollCall_CameraInit);
    rollCall_Phase = ROLL_GAME_INTRO;
    omAddObj(100, 0, 0, -1, rollCall_IntroMain);
}

const s16 rollCall_StartText[] = {0x8260, 0x8261, 0x8262, 0};

/* sets up the game */
void rollCall_StageInit(void) {
    s16 camIndex;

    Hu3DAnimInit(50);
    HmfSprInit(0x134);
    omInitObjMan(80, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camIndex, 35.0f, 80.0f, 8000.0f);
    HmfLightMaxSet(1);
    HmfLightDirSet(0, -20.0f, 40.0f, 100.0f);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(1, -20.0f, 40.0f, 100.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, rollCall_GameInit);
    omAddObj(2000, 0, 0, -1, rollCall_StopCheck);
    GMesPreload(rollCall_StartText, 0);
    GMesPreload(rollCall_StartText, 1);
}

/* arc tangent, in radians */
f32 rollCall_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

/* out->x: distance from one point to the other, out->z: direction in degrees */
void rollCall_PolarGet(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = kmc_sqrtf(d.x * d.x + d.z * d.z);
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = rollCall_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = rollCall_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = kmc_sqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

/* clears the list of objects */
void rollCall_ActorClear(void) {
    RollCallActor *actor = rollCall_Actors;
    u32 i;

    for (i = 0; i < 100; i++, actor++) {
        actor->obj = NULL;
        actor->unk04 = 0;
        actor->unk08[0] = 0.0f;
        actor->unk08[1] = 0.0f;
        actor->unk08[2] = 0.0f;
        actor->unk08[3] = 0.0f;
        actor->unk08[4] = 0.0f;
        actor->unk08[5] = 0.0f;
        actor->unk20 = 0;
        actor->unk22 = 0;
        actor->unk24 = 0;
        actor->unk26 = 0;
        actor->unk28 = 0;
        actor->unk2A = 0;
        actor->unk2C = 0;
        actor->unk2E = 0;
        actor->unk30 = 0;
        actor->unk32 = 0;
        actor->unk34 = 0;
        actor->unk36 = 0;
        actor->unk38[0] = 0.0f;
        actor->unk38[1] = 0.0f;
        actor->unk38[2] = 0.0f;
        actor->unk38[3] = 0.0f;
    }
}

/* clears the list of sprite animations */
void rollCall_AnimClear(void) {
    s16 *anim = rollCall_Anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
