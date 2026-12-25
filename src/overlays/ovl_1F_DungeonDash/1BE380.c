/*
 * Dungeon Dash, two against two: rules, teams and cameras.
 * Two players walk with their feet in one pair of slippers. A picture shows where to push the stick, first right
 * and then left; both have to do it within a few frames, otherwise they trip. The team behind walks faster. Blocks and blades on the way hit a team that is below them. The first team at the exit wins.
 * dungeonDash_Phase: intro, start, run, finish, result. A team has the DASH_ states. The dungeon is in 1C2D40.c.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_1F.h"
#include "engine/input.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "math.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

int abs(int);

// Sets up memory and cameras and adds the objects of the minigame.
void dungeonDash_OvlEntry(void) {
    s16 i;
    s16 j;
    s32 slot;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    dungeonDash_CameraObj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(dungeonDash_CameraObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    dungeonDash_CameraObj->work[0] = 2;
    omCameraInitMulti(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ScissorSet(1, 320.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 70.0f, 80.0f, 8000.0f);
    Hu3DCamSetPerspective(1, 70.0f, 80.0f, 8000.0f);
    dungeonDash_IsOver = 0;
    dungeonDash_TimeMax = 3600;
    mgPlayStat = 1;
    dungeonDash_IsCoaster = _CheckFlag(FLAG_COASTER);
    dungeonDash_PhaseStep = 0;
    dungeonDash_ResultTimer = 0;
    dungeonDash_IsResultDone = 0;
    dungeonDash_SmokeInit();
    dungeonDash_IsLoserSad = 0;
    dungeonDash_WinnerWait = 0;
    for (i = 0; i < 4; i++) {
        dungeonDash_Unused058[i] = 0;
    }
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    dungeonDash_GameObj = omAddObj(1, 0, 0, -1, dungeonDash_GameInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 0, 0, -1, dungeonDash_StageInit);
    omAddObj(2, 0, 0, -1, dungeonDash_TeamInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, dungeonDash_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, dungeonDash_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, dungeonDash_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, dungeonDash_Player4Init);
    for (i = 0; i < 4; i++) {
        dungeonDash_PlayerSlot[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        slot = gPlayers[i].group * 2 + (rand8() & 1);
        for (j = 0; j < 4; j++) {
            if (dungeonDash_PlayerSlot[j] == slot) {
                slot ^= 1;
            }
        }
        dungeonDash_PlayerSlot[i] = slot;
    }
    dungeonDash_Unused128[0] = dungeonDash_Unused128[1] = 0;
    InitFadeIn(0, 16);
}

// Sets both cameras to the start and starts the rules.
void dungeonDash_GameInit(omObjData *obj) {
    obj->func = dungeonDash_GameMain;
    dungeonDash_CameraSet(0, 269.75f, 0.0f, 500.0f, -4025.0f, 17.25f, 0.0f, 0.0f);
    dungeonDash_CameraSet(1, 269.75f, 0.0f, 500.0f, -4025.0f, 17.25f, 0.0f, 0.0f);
}

// Loads the feet, the pictures of the stick and the state of both teams.
void dungeonDash_TeamInit(omObjData *obj) {
    u8 footFiles[2] = { 7, 6 };
    s32 stickAnim;
    s32 slipAnim;
    void *data;
    DashTeam *team;
    s32 i;

    obj->func = dungeonDash_TeamMain;
    data = DataRead(0x2F000B);
    stickAnim = SprAnimRead(data);
    DataClose(data);
    dungeonDash_StickSprite = SprCreate(2, 0);
    data = DataRead(0x2F000C);
    slipAnim = SprAnimRead(data);
    DataClose(data);
    dungeonDash_SlipSprite = SprCreate(2, 0);
    for (i = 0; i < 2; i++) {
        team = &dungeonDash_Teams[i];
        team->state = DASH_FIRST_STEP;
        team->time = 0;
        team->ready = 0;
        team->footModel[0] = ModelRead(footFiles[i] | 0x2F0000, 0x2D9);
        team->footModel[1] = Hu3DModelLink(team->footModel[0]);
        team->shadowModel = ModelRead2(0x2F0004, 0x6D9);
        SprAnimSet(dungeonDash_StickSprite, i, stickAnim, 0);
        HuSprAnmModeSet(dungeonDash_StickSprite, i, HUSPR_ANM_STOP);
        SprAttrSet(dungeonDash_StickSprite, i, HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprAnimSet(dungeonDash_SlipSprite, i, slipAnim, 0);
        HuSprAnmModeSet(dungeonDash_SlipSprite, i, HUSPR_ANM_STOP);
        SprAttrSet(dungeonDash_SlipSprite, i, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprColorAlphaSet(dungeonDash_SlipSprite, i, 200, 0, 0, 0x100);
        SprScaleSet(dungeonDash_SlipSprite, i, 1.2f, 1.2f);
    }
    Hu3DModelPosSet(dungeonDash_Teams[0].footModel[0], -250.0f, 0.0f, -625.0f);
    Hu3DModelPosSet(dungeonDash_Teams[0].footModel[1], -310.0f, 0.0f, -625.0f);
    Hu3DModelPosSet(dungeonDash_Teams[1].footModel[0], 310.0f, 0.0f, -625.0f);
    Hu3DModelPosSet(dungeonDash_Teams[1].footModel[1], 250.0f, 0.0f, -625.0f);
    Hu3DModelScaleSet(dungeonDash_Teams[0].footModel[0], 1.2f, 1.0f, 1.0f);
    Hu3DModelScaleSet(dungeonDash_Teams[0].footModel[1], 1.2f, 1.0f, 1.0f);
    Hu3DModelScaleSet(dungeonDash_Teams[1].footModel[0], 1.2f, 1.0f, 1.0f);
    Hu3DModelScaleSet(dungeonDash_Teams[1].footModel[1], 1.2f, 1.0f, 1.0f);
    Hu3DModelPosSet(dungeonDash_Teams[0].shadowModel, -280.0f, 16.0f, -700.0f);
    Hu3DModelRotSet(dungeonDash_Teams[0].shadowModel, 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(dungeonDash_Teams[1].shadowModel, 280.0f, 16.0f, -700.0f);
    Hu3DModelRotSet(dungeonDash_Teams[1].shadowModel, 0.0f, 180.0f, 0.0f);
}

// Leaves after the picture is dark.
void dungeonDash_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        dungeonDash_GameClose();
        omOvlReturnEx(1);
    }
}

// Sets up the first player.
void dungeonDash_Player1Init(omObjData *obj) {
    dungeonDash_PlayerPlace(obj, 0);
    dungeonDash_PlayerInit(obj, 0);
}

// Sets up the second player.
void dungeonDash_Player2Init(omObjData *obj) {
    dungeonDash_PlayerPlace(obj, 1);
    dungeonDash_PlayerInit(obj, 1);
}

// Sets up the third player.
void dungeonDash_Player3Init(omObjData *obj) {
    dungeonDash_PlayerPlace(obj, 2);
    dungeonDash_PlayerInit(obj, 2);
}

// Sets up the fourth player.
void dungeonDash_Player4Init(omObjData *obj) {
    dungeonDash_PlayerPlace(obj, 3);
    dungeonDash_PlayerInit(obj, 3);
}

/* put a player next to their partner */
void dungeonDash_PlayerPlace(omObjData *obj, s32 player) {
    s32 slot = dungeonDash_PlayerSlot[player];
    s32 teamNo = slot >> 1;
    s32 side = slot & 1;
    DashTeam *team = &dungeonDash_Teams[teamNo];

    dungeonDash_PlayerTeamSet(obj, team);
    team->obj[side] = obj;
    dungeonDash_Teams[teamNo].player[side] = player;
    dungeonDash_Teams[teamNo].character[side] = CharFileNoTbl[gPlayers[player].character].unk00;
    switch (dungeonDash_PlayerSlot[player]) {
    case 0:
        MgObjTransSet(obj, -280.0f, 0.0f, -700.0f);
        break;
    case 1:
        MgObjTransSet(obj, -280.0f, 0.0f, -550.0f);
        break;
    case 2:
        MgObjTransSet(obj, 280.0f, 0.0f, -700.0f);
        break;
    case 3:
        MgObjTransSet(obj, 280.0f, 0.0f, -550.0f);
        break;
    }
}

// Loads one player.
void dungeonDash_PlayerInit(omObjData *obj, s32 player) {
    s32 winFiles[2] = { 0x4E, 0x4F };
    s32 loseFiles[3] = { 0x55, 0x56, 0x57 };
    MgPlayerData *work;
    s32 dir;
    s32 pick;

    dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    obj->model[0] = ModelRead3(dir | CharFileNoTbl[gPlayers[player].character].model[2], 0x2C9);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = dungeonDash_PlayerMain;
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(work->motions, 0, obj->mtncnt * sizeof(MgPlayerData));
    work->padNo = gPlayers[player].port;
    work->playerNo = player;
    work->loopCount = 0xFFFF;
    obj->model[8] = ModelRead3(0xB, 0x68D);
    Hu3DModelScaleSet(obj->model[8], 1.0f, 1.0f, 2.0f);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 0x29, 0, 0);
    MgPlayerMotionRegister(obj, 2, dir | 0x2A, 0, 0);
    MgPlayerMotionRegister(obj, 6, dir | 0x12, 1, 39);
    MgPlayerMotionRegister(obj, 8, dir | 0x33, 2, 0);
    pick = rand8() & 1;
    MgPlayerMotionRegister(obj, 3, dir | winFiles[pick], 1, 999);
    dungeonDash_EndMotions[player].win = dir | winFiles[pick];
    pick = rand8() & 1;
    MgPlayerMotionRegister(obj, 4, dir | loseFiles[0], 1, 999);
    dungeonDash_EndMotions[player].lose = dir | loseFiles[pick];
    MgPlayerMotionRegister(obj, 0x26, dir | 0x1C, 1, 0);
    MgPlayerMotionSet(obj, 0);
    obj->model[1] = ModelRead3(0xD, 0x6DD);
}

// Phases of the game: intro, start, run, winner and end.
void dungeonDash_GameMain(omObjData *obj) {
    s32 i;
    s32 x;
    DashTeam *team;

    dungeonDash_FrameNo = (dungeonDash_FrameNo + 1) % 3;
    if (dungeonDash_FadeTime != 0) {
        if (dungeonDash_FadeTime == 1) {
            obj->func = dungeonDash_ExitWait;
        }
        dungeonDash_FadeTime--;
    } else if (omSysExitReq == 1 && WipeStatGet() == 0) {
        dungeonDash_FadeTime = 20;
        InitFadeOut(0, dungeonDash_FadeTime);
        HuAudSeqFadeOut(dungeonDash_FadeTime);
        HuAudFXFadeOutAll(dungeonDash_FadeTime);
    }
    switch (dungeonDash_Phase) {
    case DASH_GAME_INTRO:
        dungeonDash_TeamPosSet(0, CenterM[0].z);
        dungeonDash_TeamPosSet(1, CenterM[1].z);
        dungeonDash_SplitLineSet(320);
        if (WipeStatGet() != 0) {
            return;
        }
        if (dungeonDash_SplitTimer == 0) {
            dungeonDash_CameraMoveStart(0, 269.75f, 0.0f, 300.0f, -2012.5f, 0.0f, 0.0f, 0.0f, 60);
            dungeonDash_CameraMoveStart(1, 269.75f, 0.0f, 300.0f, -2012.5f, 0.0f, 0.0f, 0.0f, 60);
            HuAudFXPlay(0x242);
        } else if (dungeonDash_SplitTimer == 59) {
            dungeonDash_CameraMoveStart(0, 539.5f, -280.0f, 280.0f, -700.0f, -17.25f, 0.0f, 0.0f, 20);
            dungeonDash_CameraMoveStart(1, 539.5f, 280.0f, 280.0f, -700.0f, -17.25f, 0.0f, 0.0f, 20);
            dungeonDash_Phase = DASH_GAME_JOIN_SCREENS;
            dungeonDash_SplitTimer = 19;
            for (i = 0; i < MgPlayerNum; i++) {
                Hu3DModelCameraSet(MgPlayerObjs[i]->model[0], 3);
            }
        }
        dungeonDash_SplitTimer++;
        break;
    case DASH_GAME_JOIN_SCREENS:
        dungeonDash_TeamPosSet(0, CenterM[0].z);
        dungeonDash_TeamPosSet(1, CenterM[1].z);
        if (dungeonDash_SplitTimer == 0) {
            PlayMusic(38);
            dungeonDash_Phase = DASH_GAME_START;
        } else {
            x = (dungeonDash_SplitTimer - 1) * 160.0 / 20.0 + 160.0;
            ScissorSet(0, 0.0f, 0.0f, x, 240.0f);
            ViewportSet(0, 640.0f, 480.0f, 511.0f, x * 2, 480.0f, 511.0f);
            ScissorSet(1, x, 0.0f, 320.0f, 240.0f);
            dungeonDash_SplitLineSet(x);
            dungeonDash_SplitTimer--;
        }
        break;
    case DASH_GAME_START:
        if (dungeonDash_SplitTimer == 0) {
            GMesCreate(GMES_MES_START_A);
            dungeonDash_SplitTimer = -1;
        } else if (GMesStatGet() == 0) {
            dungeonDash_Phase = DASH_GAME_RUN;
        }
        break;
    case DASH_GAME_RUN:
        if (--dungeonDash_TimeLeft == 900) {
            GMesCreate(GMES_MES_TIMER, 31, 160, 32);
            dungeonDash_IsTimerShown = 1;
        } else if ((dungeonDash_TimeLeft < 900) & (dungeonDash_TimeLeft != 0)) {
            GMesTimerValueSet(dungeonDash_TimeLeft / 30 + 1);
        } else if (dungeonDash_TimeLeft == 0) {
            GMesTimerValueSet(0);
            GMesTimerEnd();
            dungeonDash_IsTimerShown = 0;
            dungeonDash_IsLoserSad = 1;
            dungeonDash_Phase = DASH_GAME_TIME_UP;
        }
        break;
    case DASH_GAME_TIME_UP:
        switch (dungeonDash_PhaseStep) {
        case 0:
            HuAudSeqFadeOut(40);
            GMesCreate(GMES_MES_TIME_UP);
            dungeonDash_PhaseStep++;
            break;
        case 1:
            if (GMesStatGet() == 0) {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(87);
                dungeonDash_ResultTimer = 120;
                dungeonDash_IsResultDone = 1;
                dungeonDash_Phase = DASH_GAME_WINNER_TEXT;
            }
            break;
        }
        break;
    case DASH_GAME_GOAL:
        if (dungeonDash_IsTimerShown != 0) {
            GMesTimerEnd();
            dungeonDash_IsTimerShown = 0;
        }
        if (dungeonDash_PhaseStep == 0) {
            for (i = 0; i < 2; i++) {
                team = &dungeonDash_Teams[i];
                if (team->state == DASH_GOAL) {
                    gPlayers[team->player[0]].coins_mg_bonus += 10;
                    gPlayers[team->player[1]].coins_mg_bonus += 10;
                } else {
                    if (gPlayers[team->player[0]].coins_mg_bonus >= 10) {
                        gPlayers[team->player[0]].coins_mg_bonus -= 10;
                    } else {
                        gPlayers[team->player[0]].coins_mg_bonus = 0;
                    }
                    if (gPlayers[team->player[1]].coins_mg_bonus >= 10) {
                        gPlayers[team->player[1]].coins_mg_bonus -= 10;
                    } else {
                        gPlayers[team->player[1]].coins_mg_bonus = 0;
                    }
                }
            }
            dungeonDash_PhaseStep++;
            dungeonDash_FinishTimer = 120;
        } else if (dungeonDash_FlashCheck() != 0) {
            GMesCreate(GMES_MES_FINISH_A);
            HuAudSeqFadeOut(40);
            dungeonDash_WinnerWait = 40;
            dungeonDash_ExitSoundPlay();
            if (dungeonDash_IsCoaster == 0) {
                dungeonDash_Phase = DASH_GAME_WINNER_RUNS;
            }
            dungeonDash_LoserHide();
        }
        if (dungeonDash_IsCoaster != 0) {
            if (++dungeonDash_PhaseStep >= 60) {
                dungeonDash_Phase = DASH_GAME_EXIT;
            }
        }
        break;
    case DASH_GAME_WINNER_RUNS:
        if (dungeonDash_Teams[0].state == DASH_GOAL) {
            ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
            ScissorSet(1, 320.0f, 240.0f, 320.0f, 240.0f);
            ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
        } else if (dungeonDash_Teams[1].state == DASH_GOAL) {
            ScissorSet(0, 320.0f, 240.0f, 320.0f, 240.0f);
            ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
            ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
        }
        Hu3DCamSetPerspective(0, 45.0f, 40.0f, 8000.0f);
        Hu3DCamSetPerspective(1, 45.0f, 40.0f, 8000.0f);
        Hu3DFogSet(2000, 2500, 255, 255, 255);
        dungeonDash_FlashEnd();
        if (dungeonDash_IsResultShown != 0) {
            dungeonDash_IsResultShown = 0;
        }
        break;
    case DASH_GAME_WINNER_TEXT:
        if (dungeonDash_IsResultShown == 0) {
            for (i = 0; i < 2; i++) {
                team = &dungeonDash_Teams[i];
                if (team->state == DASH_GOAL) {
                    GMesCreate(GMES_MES_WINNERS_2, team->character[0], team->character[1]);
                    break;
                }
            }
            dungeonDash_IsResultShown = 1;
            dungeonDash_ResultTimer = 168;
        }
        if (dungeonDash_ResultTimer <= 0) {
            if (dungeonDash_IsResultDone != 0 && dungeonDash_IsResultShown != 0) {
                dungeonDash_Phase = DASH_GAME_EXIT;
            }
        } else {
            dungeonDash_ResultTimer--;
        }
        break;
    case DASH_GAME_EXIT:
        InitFadeOut(0, 20);
        HuAudFXFadeOutAll(dungeonDash_IsCoaster != 0 ? 40 : 90);
        dungeonDash_IsOver = -1;
        obj->func = dungeonDash_ExitWait;
        break;
    }
    dungeonDash_SmokeMain();
    dungeonDash_IsCameraMoving = dungeonDash_CameraMoveMain(obj, 2);
}

// Plays a voice of a player's character.
s16 dungeonDash_VoicePlay(s32 seId, s16 player, s32 slot) {
    return HuAudFXPlayPlayerChecked(gPlayers[player].character + seId, player + slot);
}

// One step of both teams: first step, stepping, slipping, being hit and goal.
void dungeonDash_TeamMain(omObjData *obj) {
    s32 i;
    DashTeam *team;
    s32 oldState;
    f32 z;
    f32 rate;
    f32 dist;
    f32 diff;
    HuSprite *sprite;

    if (dungeonDash_Phase >= DASH_GAME_RUN) {
        for (i = 0; i < 2; i++) {
            team = &dungeonDash_Teams[i];
            oldState = team->state;
            z = (team->obj[0]->trans.z + team->obj[1]->trans.z) * 0.5;
            team->pos.z = z;
            switch (team->state) {
            case DASH_FIRST_STEP:
                team->state = DASH_WAIT_FIRST;
                SprAttrReset(dungeonDash_StickSprite, i, HUSPR_ATTR_DISPOFF);
                SprBankSet(dungeonDash_StickSprite, i, 0);
                dungeonDash_StickOffsetX[i] = 80;
                dungeonDash_SoundSidePlay(HuAudFXPlayPlayerChecked(0x236, i), team->obj[0]->trans.x);
                break;
            case DASH_WAIT_FIRST:
                if (team->ready == 3) {
                    dungeonDash_MotionSet(team->obj[0], 1, 3.0f);
                    dungeonDash_MotionSet(team->obj[1], 1, 3.0f);
                    team->state = DASH_WALK_FIRST;
                    dungeonDash_StepSound[i] = HuAudFXPlayPlayerChecked(0x238, i);
                    dungeonDash_SoundSidePlay(dungeonDash_StepSound[i], team->obj[0]->trans.x);
                } else if (team->slip >= 9) {
                    team->state = DASH_TRIP;
                } else if (team->ready != 0) {
                    team->slip += 1;
                }
                break;
            case DASH_WALK_FIRST:
                HmfModelData[team->footModel[0]].pos.z = z + (0.14 - team->time * 0.03) * 100.0;
                HmfModelData[team->footModel[1]].pos.z = z + (team->time * 0.03 + -0.14) * 100.0;
                if (team->slip != 0) {
                    team->state = DASH_TRIP;
                    HuAudFXStop((s16)dungeonDash_StepSound[i]);
                } else if (team->ready == 3) {
                    team->state = DASH_WAIT_SECOND;
                    SprBankSet(dungeonDash_StickSprite, i, 1);
                    dungeonDash_StickOffsetX[i] = -80;
                    dungeonDash_SoundSidePlay(HuAudFXPlayPlayerChecked(0x236, i), team->obj[0]->trans.x);
                }
                break;
            case DASH_WAIT_SECOND:
                if (team->ready == 3) {
                    dungeonDash_MotionSet(team->obj[0], 2, 3.0f);
                    dungeonDash_MotionSet(team->obj[1], 2, 3.0f);
                    team->state = DASH_WALK_SECOND;
                    dungeonDash_StepSound[i] = HuAudFXPlayPlayerChecked(0x239, i);
                    dungeonDash_SoundSidePlay(dungeonDash_StepSound[i], team->obj[0]->trans.x);
                } else if (team->slip >= 9) {
                    team->state = DASH_TRIP;
                } else if (team->ready != 0) {
                    team->slip += 1;
                }
                break;
            case DASH_WALK_SECOND:
                HmfModelData[team->footModel[0]].pos.z = z + (team->time * 0.03 + -0.14) * 100.0;
                HmfModelData[team->footModel[1]].pos.z = z + (0.14 - team->time * 0.03) * 100.0;
                if (team->slip != 0) {
                    team->state = DASH_TRIP;
                    HuAudFXStop((s16)dungeonDash_StepSound[i]);
                } else if (team->ready == 3) {
                    team->state = DASH_WAIT_FIRST;
                    SprBankSet(dungeonDash_StickSprite, i, 0);
                    dungeonDash_StickOffsetX[i] = 80;
                    dungeonDash_SoundSidePlay(HuAudFXPlayPlayerChecked(0x236, i), team->obj[0]->trans.x);
                }
                break;
            case DASH_TRIP:
                if (team->time == 0) {
                    dungeonDash_MotionSet(team->obj[0], 6, 2.0f);
                    dungeonDash_MotionSet(team->obj[1], 6, 2.0f);
                    SprAttrReset(dungeonDash_SlipSprite, i, HUSPR_ATTR_DISPOFF);
                    dungeonDash_SoundSidePlay(HuAudFXPlayPlayerChecked(0x23C, i), team->obj[0]->trans.x);
                    HmfModelData[team->footModel[0]].pos.z = HmfModelData[team->footModel[1]].pos.z = z;
                    dungeonDash_VoiceSound[0] = dungeonDash_VoicePlay(0x111, team->player[0], 2);
                    dungeonDash_VoiceSound[1] = dungeonDash_VoicePlay(0x111, team->player[1], 2);
                    dungeonDash_SoundSidePlay(dungeonDash_VoiceSound[0], team->obj[0]->trans.x);
                    dungeonDash_SoundSidePlay(dungeonDash_VoiceSound[1], team->obj[0]->trans.x);
                    omVibrate(team->player[0], 2, 2, 20);
                    omVibrate(team->player[1], 2, 2, 20);
                }
                if (team->time < 8) {
                    SprBankSet(dungeonDash_SlipSprite, i, team->time);
                }
                if (team->ready == 3) {
                    SprAttrSet(dungeonDash_StickSprite, i, HUSPR_ATTR_DISPOFF);
                    SprAttrSet(dungeonDash_SlipSprite, i, HUSPR_ATTR_DISPOFF);
                    SprBankSet(dungeonDash_SlipSprite, i, 0);
                    team->state = DASH_GET_UP;
                }
                break;
            case DASH_GET_UP:
                if (team->ready == 3) {
                    team->state = DASH_FIRST_STEP;
                }
                break;
            case DASH_CRUSHED:
                HmfModelData[team->footModel[0]].pos.z = z;
                HmfModelData[team->footModel[1]].pos.z = z;
                if (team->time == 0) {
                    MgPlayerMotionSet(team->obj[0], 0);
                    MgPlayerMotionSet(team->obj[1], 0);
                    SprAttrSet(dungeonDash_StickSprite, i, HUSPR_ATTR_DISPOFF);
                    SprAttrSet(dungeonDash_SlipSprite, i, HUSPR_ATTR_DISPOFF);
                    omVibrate(team->player[0], 20, 0, 20);
                    omVibrate(team->player[1], 20, 0, 20);
                    dungeonDash_VoiceSound[0] = dungeonDash_VoicePlay(0x111, team->player[0], 2);
                    dungeonDash_VoiceSound[1] = dungeonDash_VoicePlay(0x111, team->player[1], 2);
                    dungeonDash_SoundSidePlay(dungeonDash_VoiceSound[0], team->obj[0]->trans.x);
                    dungeonDash_SoundSidePlay(dungeonDash_VoiceSound[1], team->obj[0]->trans.x);
                } else if (team->time >= 67) {
                    team->state = DASH_FLAT;
                    dungeonDash_SoundSidePlay(HuAudFXPlayPlayerChecked(0x23D, i), team->obj[0]->trans.x);
                }
                HmfModelData[team->obj[0]->model[0]].motionSpeed = 0.0f;
                HmfModelData[team->obj[1]->model[0]].motionSpeed = 0.0f;
                break;
            case DASH_FLAT:
                team->slip += 2;
                if (team->ready == 3) {
                    HmfModelData[team->obj[0]->model[0]].motionSpeed = 1.0f;
                    HmfModelData[team->obj[1]->model[0]].motionSpeed = 1.0f;
                    team->state = DASH_FIRST_STEP;
                }
                break;
            case DASH_BLOWN_AWAY:
                HmfModelData[team->footModel[0]].pos.z = z;
                HmfModelData[team->footModel[1]].pos.z = z;
                if (team->time == 0) {
                    dungeonDash_SoundSidePlay(HuAudFXPlayPlayerChecked(0x241, i), team->obj[0]->trans.x);
                    MgPlayerMotionSet(team->obj[0], 0x26);
                    MgPlayerMotionSet(team->obj[1], 0x26);
                    HmfModelData[team->obj[0]->model[0]].motionSpeed = 1.0f;
                    HmfModelData[team->obj[1]->model[0]].motionSpeed = 1.0f;
                    SprAttrSet(dungeonDash_StickSprite, i, HUSPR_ATTR_DISPOFF);
                    SprAttrSet(dungeonDash_SlipSprite, i, HUSPR_ATTR_DISPOFF);
                    dungeonDash_VoiceSound[0] = dungeonDash_VoicePlay(0x111, team->player[0], 2);
                    dungeonDash_VoiceSound[1] = dungeonDash_VoicePlay(0x111, team->player[1], 2);
                    dungeonDash_SoundSidePlay(dungeonDash_VoiceSound[0], team->obj[0]->trans.x);
                    dungeonDash_SoundSidePlay(dungeonDash_VoiceSound[1], team->obj[0]->trans.x);
                    omVibrate(team->player[0], 20, 0, 20);
                    omVibrate(team->player[1], 20, 0, 20);
                } else if (team->time == 30) {
                    MgPlayerMotionSet(team->obj[0], 8);
                    MgPlayerMotionSet(team->obj[1], 8);
                    HmfModelData[team->obj[0]->model[0]].motionSpeed = 2.0f;
                    HmfModelData[team->obj[1]->model[0]].motionSpeed = 2.0f;
                    team->state = DASH_GET_UP;
                    team->safeTime = 90;
                }
                break;
            case DASH_LAND:
                if (team->time >= 16) {
                    HmfModelData[team->obj[0]->model[0]].motionSpeed = 1.0f;
                    HmfModelData[team->obj[1]->model[0]].motionSpeed = 1.0f;
                    team->safeTime = 30;
                    team->state = DASH_FIRST_STEP;
                }
                break;
            case DASH_GOAL:
                switch (dungeonDash_Phase) {
                case DASH_GAME_WINNER_RUNS:
                    if (dungeonDash_WinnerRunStep(i, 3) != 0 && dungeonDash_WinnerWait == 0) {
                        dungeonDash_MotionSet(team->obj[0], 3, 1.0f);
                        dungeonDash_MotionSet(team->obj[1], 3, 1.0f);
                        CharVoicePlay(dungeonDash_EndMotions[team->player[0]].win);
                        CharVoicePlay(dungeonDash_EndMotions[team->player[1]].win);
                        HuCharTexAnimLoad(team->obj[0]->model[0], 1, team->character[0], dungeonDash_HeadModels[team->character[0]]);
                        HuCharTexAnimLoad(team->obj[1]->model[0], 1, team->character[1], dungeonDash_HeadModels[team->character[1]]);
                        dungeonDash_Phase = DASH_GAME_WINNER_TEXT;
                        team->time = 0;
                        PlayMusic(82);
                    }
                    dungeonDash_CameraMoveStart(i, dungeonDash_GoalCamera.zoom, dungeonDash_GoalCamera.center.x, dungeonDash_GoalCamera.center.y, dungeonDash_GoalCamera.center.z,
                                  dungeonDash_GoalCamera.rot.x, dungeonDash_GoalCamera.rot.y, dungeonDash_GoalCamera.rot.z, 1);
                    break;
                case DASH_GAME_WINNER_TEXT:
                    if (++team->time > 30) {
                        team->time = 30;
                        if (dungeonDash_IsResultDone == 0) {
                            dungeonDash_IsResultDone = 1;
                        }
                    }
                    rate = team->time / 30.0f;
                    if (rate > 1.0) {
                        rate = 1.0f;
                    }
                    {
                        f32 x = -130.0f;
                        f32 y = team->pos.y + 150.0;
                        f32 z2 = team->pos.z - 100.0;

                        dungeonDash_CameraMoveStart(i, dungeonDash_GoalCamera.zoom + rate * 100.0,
                                      rate * (x - dungeonDash_GoalCamera.center.x) + dungeonDash_GoalCamera.center.x,
                                      rate * (y - dungeonDash_GoalCamera.center.y) + dungeonDash_GoalCamera.center.y,
                                      rate * (z2 - dungeonDash_GoalCamera.center.z) + dungeonDash_GoalCamera.center.z,
                                      dungeonDash_GoalCamera.rot.x, dungeonDash_GoalCamera.rot.y + rate * 40.0, dungeonDash_GoalCamera.rot.z, 1);
                    }
                    team->obj[0]->rot.y = team->obj[1]->rot.y = 240.0f;
                    break;
                }
                /* fallthrough */
            case DASH_STOP:
                SprAttrSet(dungeonDash_StickSprite, i, HUSPR_ATTR_DISPOFF);
                SprAttrSet(dungeonDash_SlipSprite, i, HUSPR_ATTR_DISPOFF);
                break;
            }
            if (dungeonDash_Phase >= DASH_GAME_GOAL) {
                if (((team->state != DASH_GOAL) & (team->state != DASH_CRUSHED)) && team->state != DASH_FLAT
                    && team->state != DASH_BLOWN_AWAY && team->state != DASH_LAND) {
                    team->state = DASH_STOP;
                }
            }
            if (dungeonDash_Phase == DASH_GAME_TIME_UP) {
                team->state = DASH_STOP;
            }
            if (team->state == DASH_STOP) {
                if (team->obj[0]->trans.y > 0.0 || team->obj[1]->trans.y > 0.0) {
                    team->state = DASH_BLOWN_AWAY;
                }
            }
            if (dungeonDash_Phase == DASH_GAME_RUN) {
                team->time++;
                if (dungeonDash_TeamPosSet(i, team->obj[0]->trans.z) != 0) {
                    team->state = DASH_GOAL;
                    dungeonDash_GoalTeams |= 1 << i;
                }
                team->floor = dungeonDash_FloorCheck(team->obj[0]->trans.z);
                if (team->floor == FLOOR_CRUSHED) {
                    team->state = DASH_CRUSHED;
                }
                Hu3DModelPosSet(team->shadowModel, team->obj[0]->trans.x, 16.0f, team->obj[0]->trans.z);
                if (dungeonDash_BladeHitCheck(i) != 0 && team->state != DASH_TRIP && team->state != DASH_GET_UP) {
                    team->state = DASH_BLOWN_AWAY;
                }
                if (oldState != team->state) {
                    team->ready = 0;
                    team->slip = 0;
                    team->time = 0;
                    team->delay = (rand8() & 7) + 4;
                }
                dungeonDash_CameraMoveStart(i, 539.5f, (i * 2 - 1) * 280.0, 280.0f, team->obj[0]->trans.z, -17.25f, 0.0f, 0.0f, 1);
                SprPos3DSet(dungeonDash_StickSprite, i, i, team->obj[0]->trans.x + dungeonDash_StickOffsetX[i], team->obj[0]->trans.y + 160.0,
                            team->obj[0]->trans.z);
                sprite = HuSprGet(dungeonDash_StickSprite, i);
                SprPosSet(dungeonDash_SlipSprite, i, sprite->x, sprite->y);
            }
        }
        diff = dungeonDash_Teams[0].pos.z - dungeonDash_Teams[1].pos.z;
        dist = __builtin_fabsf(diff);
        if (dist < 300.0) {
            dungeonDash_Teams[1].speed.z = dungeonDash_Teams[0].speed.z = 1.0f;
        } else if (dist < 800.0) {
            if (dungeonDash_Teams[0].pos.z - dungeonDash_Teams[1].pos.z > 0.0f) {
                dungeonDash_Teams[0].speed.z = dist / 100.0 * 0.1 + 0.8;
                dungeonDash_Teams[1].speed.z = 1.0f;
            } else {
                dungeonDash_Teams[0].speed.z = 1.0f;
                dungeonDash_Teams[1].speed.z = dist / 100.0 * 0.1 + 0.8;
            }
        } else {
            if (dungeonDash_Teams[0].pos.z - dungeonDash_Teams[1].pos.z > 0.0f) {
                dungeonDash_Teams[0].speed.z = 1.6f;
                dungeonDash_Teams[1].speed.z = 1.0f;
            } else {
                dungeonDash_Teams[0].speed.z = 1.0f;
                dungeonDash_Teams[1].speed.z = 1.6f;
            }
        }
        if (dungeonDash_WinnerWait > 0) {
            dungeonDash_WinnerWait--;
        } else if (dungeonDash_WinnerWait < 0) {
            dungeonDash_WinnerWait = 0;
        }
        if (dungeonDash_GoalTeams != 0) {
            if (dungeonDash_GoalTeams == 3) {
                dungeonDash_Teams[rand8() & 1].state = DASH_STOP;
            }
            dungeonDash_Phase = DASH_GAME_GOAL;
            dungeonDash_GoalTeams = 0;
        }
    }
}

// What the blocks do at a place of the way.
u16 dungeonDash_FloorCheck(f32 z) {
    s32 i;
    DashCrusher *crusher = NULL;

    for (i = 0; i < dungeonDash_CrusherNum; i++) {
        crusher = &dungeonDash_Crushers[i];
        if (crusher->pos.z - z >= -290.0 && crusher->pos.z - z <= 200.0) {
            break;
        }
    }
    if (i == dungeonDash_CrusherNum) {
        return FLOOR_FREE;
    }
    switch (crusher->state) {
    case CRUSHER_RISE:
        if (crusher->pos.y >= 150.0) {
            return FLOOR_UNDER_BLOCK;
        }
        if (crusher->pos.z - z >= -135.0 && crusher->pos.z - z <= 0.0) {
            return FLOOR_BLOCKED;
        }
        return FLOOR_UNDER_BLOCK;
    case CRUSHER_FALL:
        if (crusher->pos.z - z >= -114.99999999999999) {
            if (crusher->pos.y >= 150.0) {
                return FLOOR_UNDER_BLOCK;
            }
            return FLOOR_CRUSHED;
        }
        return FLOOR_UNDER_BLOCK;
    case CRUSHER_DOWN:
        if (crusher->pos.z - z >= -135.0 && crusher->pos.z - z <= 0.0) {
            return FLOOR_BLOCKED;
        }
        return FLOOR_UNDER_BLOCK;
    case CRUSHER_UP:
        return FLOOR_UNDER_BLOCK;
    default:
        return -1;
    }
}

// One step of a player.
void dungeonDash_PlayerMain(omObjData *obj) {
    Vec start;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec speed = { 0.0f, 0.0f, 0.0f };
    s16 stickX = 0;
    s16 stickY = 0;
    s32 side = 0;
    MgPlayerData *work = obj->data;
    DashTeam *team;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 slip;
    s8 port;
    f32 angle;

    team = dungeonDash_PlayerTeamGet(obj);
    if (team->obj[0] != obj) {
        side = team->obj[1] == obj;
    }
    port = work->padNo;
    if (dungeonDash_Phase == DASH_GAME_RUN) {
        stickX = HuPadStkX[port];
        stickY = HuPadStkY[port];
        if (gPlayers[work->playerNo].flags & PLAYER_IS_CPU) {
            dungeonDash_ComMain(obj, &stickX, &stickY);
        }
    } else {
        stickX = 0;
        stickY = 0;
    }
    MgPlayerMotionGet(obj);
    // Unused in the game: start is never read, but the ROM stores all three values on the stack here.
    start.x = x = obj->trans.x;
    start.y = y = obj->trans.y;
    start.z = z = obj->trans.z;
    switch (team->state) {
    case DASH_FIRST_STEP:
        break;
    case DASH_WAIT_FIRST:
        if (stickX >= 30) {
            team->ready |= 1 << side;
        } else if (abs(stickY) >= 50) {
            team->slip += 9;
        }
        break;
    case DASH_WAIT_SECOND:
        if (stickX <= -30) {
            team->ready |= 1 << side;
        } else if (abs(stickY) >= 50) {
            team->slip += 9;
        }
        break;
    case DASH_WALK_FIRST:
    case DASH_WALK_SECOND:
        if (team->floor != FLOOR_BLOCKED && dungeonDash_Phase == DASH_GAME_RUN) {
            z -= team->speed.z * 8.0;
        }
        if (work->loopCount == 0xFFFF) {
            team->ready |= 1 << side;
        }
        break;
    case DASH_TRIP:
        if (team->time == 10) {
            if (side == 0) {
                MgPlayerEffectPlay(obj, 8, x, y, z + 75.0, 0.0f, 0.0f);
            }
        } else if (team->time >= 30) {
            Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            dungeonDash_MotionSet(obj, 8, 2.0f);
            team->ready |= 1 << side;
        }
        break;
    case DASH_GET_UP:
        if (work->loopCount == 0xFFFF) {
            dungeonDash_MotionSet(obj, 0, 1.0f);
            team->ready |= 1 << side;
        }
        break;
    case DASH_CRUSHED:
        if (team->floor != FLOOR_FREE) {
            z -= 5.0;
        }
        obj->scale.y = 0.2f;
        obj->scale.x = obj->scale.z = 1.6f;
        break;
    case DASH_BLOWN_AWAY:
        if (team->time == 0) {
            work->velY = 100.0f;
        }
        y += work->velY;
        work->velY -= 18.0;
        if (y < 0.0) {
            y = 0.0f;
            work->velY = 0.0f;
        }
        scale = 1.0 - (f32)team->time / 120.0;
        if (scale > 1.0) {
            scale = 1.0f;
        } else if (scale < 0.1) {
            scale = 0.1f;
        }
        if (team->time & 3) {
            pos.x = x;
            pos.y = y + 10.0;
            pos.z = z + 10.0;
            if (y == 0.0) {
                angle = (rand8() % 180) - 90;
                speed.x = sindf(angle) * 100.0 * 0.09;
                speed.y = cosdf(angle) * 100.0 * 0.09;
                speed.z = 0.0f;
            }
            dungeonDash_SmokeAdd(&pos, &speed, scale * 5.0, 8);
        }
        break;
    case DASH_FLAT:
        if (team->slip < 11) {
            slip = team->slip;
            obj->scale.y = slip * 0.05f + 0.2;
            obj->scale.z = obj->scale.x = 1.8 - slip * 0.08f;
        } else if (team->slip < 21) {
            slip = team->slip - 10;
            obj->scale.y = 0.9 - slip * 0.05f;
            obj->scale.z = obj->scale.x = slip * 0.05f + 1.0;
        } else if (team->slip < 31) {
            slip = team->slip - 20;
            obj->scale.y = slip * 0.05f + 0.7;
            obj->scale.z = obj->scale.x = 1.4 - slip * 0.04f;
        } else if (team->slip < 39) {
            slip = team->slip - 30;
            obj->scale.y = 1.3 - slip * 0.1f;
            obj->scale.z = obj->scale.x = slip * 0.02f + 1.0;
        } else if (team->slip < 47) {
            slip = team->slip - 38;
            obj->scale.y = slip * 0.1f + 0.3;
            obj->scale.z = obj->scale.x = 1.1 - slip * 0.01f;
        } else {
            dungeonDash_MotionSet(obj, 0, 1.0f);
            team->ready |= 1 << side;
        }
        break;
    case DASH_STOP:
        if (dungeonDash_Phase == DASH_GAME_WINNER_RUNS) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        } else if (dungeonDash_IsLoserSad != 0) {
            dungeonDash_MotionSet(obj, 4, 1.0f);
            if (dungeonDash_EndMotions[work->playerNo].lose != -1) {
                CharVoicePlay(dungeonDash_EndMotions[work->playerNo].lose);
                dungeonDash_EndMotions[work->playerNo].lose = -1;
            }
        }
        break;
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    MgPlayerMotionUpdate(obj);
}

// A computer player moves the stick.
void dungeonDash_ComMain(omObjData *obj, s16 *stickX, s16 *stickY) {
    u16 x = 0;
    s32 side = 0;
    u16 push = 0;
    s32 difficulty;
    DashTeam *team = dungeonDash_PlayerTeamGet(obj);

    if (team->obj[0] == obj) {
        side = 0;
    } else if (team->obj[1] == obj) {
        side = 1;
    }
    difficulty = gPlayers[team->player[side]].cpu_difficulty;
    MgPlayerStateGet(obj);
    if (team->state == DASH_WAIT_FIRST) {
        push = 60;
    } else if (team->state == DASH_WAIT_SECOND) {
        push = -60;
    }
    switch (team->floor) {
    case FLOOR_FREE:
        if (gPlayers[team->player[side ^ 1]].flags & PLAYER_IS_CPU) {
            if (rand8() % (6 - difficulty) == 0) {
                x = push;
            }
        } else if (team->ready != 0) {
            x = push;
        }
        break;
    case FLOOR_UNDER_BLOCK:
        if (gPlayers[team->player[side ^ 1]].flags & PLAYER_IS_CPU) {
            if ((team->time & 1) && rand8() % (4 - difficulty) == 0) {
                x = push;
            }
        } else if (team->ready != 0) {
            x = push;
        }
        break;
    case FLOOR_BLOCKED:
        if (!(gPlayers[team->player[side ^ 1]].flags & PLAYER_IS_CPU)) {
            if (team->ready != 0) {
                x = push;
            }
        }
        break;
    }
    *stickX = x;
    *stickY = 0;
}

// Frees what the minigame used.
void dungeonDash_GameClose(void) {
    dungeonDash_StageUnused();
}

// Keeps the team of a player in the four work fields of the object.
void dungeonDash_PlayerTeamSet(omObjData *obj, DashTeam *team) {
    obj->work[0] = (u32)team >> 24;
    obj->work[1] = (u32)team >> 16;
    obj->work[2] = (u32)team >> 8;
    obj->work[3] = (u32)team;
}

// The team of a player.
DashTeam *dungeonDash_PlayerTeamGet(omObjData *obj) {
    return (DashTeam *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Sets a motion and its speed.
void dungeonDash_MotionSet(omObjData *obj, s32 motion, f32 speed) {
    HmfModel *model;

    MgPlayerMotionSet(obj, motion);
    model = &HmfModelData[obj->model[0]];
    model->motionSpeed = speed;
}

// The winning team runs out of the exit; 1 when it made all steps.
s32 dungeonDash_WinnerRunStep(s32 teamNo, s32 steps) {
    DashTeam *team = &dungeonDash_Teams[teamNo];
    DashTeam *other = &dungeonDash_Teams[teamNo ^ 1];
    MgPlayerData *work0 = team->obj[0]->data;
    MgPlayerData *work1 = team->obj[1]->data;
    omObjData *obj0;
    omObjData *obj1;
    f32 z;

    z = (team->obj[0]->trans.z + team->obj[1]->trans.z) * 0.5;
    team->pos.z = z;
    if (dungeonDash_RunSteps < steps) {
        switch (dungeonDash_RunState) {
        case 0:
            HuAudFXPlayPlayerChecked(0x238, teamNo);
            if (dungeonDash_RunSteps == 0) {
                HmfModelData[team->footModel[0]].pos.z = z;
                HmfModelData[team->footModel[1]].pos.z = z - team->speed.z * 8.0 * 5.0;
                team->obj[0]->trans.x = team->obj[1]->trans.x = 0.0f;
                HmfModelData[team->footModel[0]].pos.x = 30.0f;
                HmfModelData[team->footModel[1]].pos.x = -30.0f;
                HmfModelData[team->shadowModel].pos.x = 0.0f;
                HmfModelData[other->shadowModel].pos.x = 0.0f;
            }
            dungeonDash_MotionSet(team->obj[0], 1, 3.0f);
            dungeonDash_MotionSet(team->obj[1], 1, 3.0f);
            team->time = 0;
            team->ready = 0;
            dungeonDash_RunState++;
            /* fallthrough */
        case 1:
            team->obj[0]->trans.z -= team->speed.z * 8.0;
            team->obj[1]->trans.z -= team->speed.z * 8.0;
            HmfModelData[team->footModel[0]].pos.z -= team->speed.z * 16.0 * 0.75;
            HmfModelData[team->footModel[1]].pos.z -= team->speed.z * 16.0 * 0.25;
            if (work0->loopCount == 0xFFFF) {
                team->ready |= 1;
            }
            if (work1->loopCount == 0xFFFF) {
                team->ready |= 2;
            }
            if (team->ready == 3) {
                dungeonDash_RunState = 2;
            } else {
                team->time++;
            }
            break;
        case 2:
            HuAudFXPlayPlayerChecked(0x239, teamNo);
            dungeonDash_MotionSet(team->obj[0], 2, 3.0f);
            dungeonDash_MotionSet(team->obj[1], 2, 3.0f);
            team->time = 0;
            team->ready = 0;
            dungeonDash_RunState++;
            /* fallthrough */
        case 3:
            team->obj[0]->trans.z -= team->speed.z * 8.0;
            team->obj[1]->trans.z -= team->speed.z * 8.0;
            HmfModelData[team->footModel[0]].pos.z -= team->speed.z * 16.0 * 0.25;
            HmfModelData[team->footModel[1]].pos.z -= team->speed.z * 16.0 * 0.75;
            if (work0->loopCount == 0xFFFF) {
                team->ready |= 1;
            }
            if (work1->loopCount == 0xFFFF) {
                team->ready |= 2;
            }
            if (team->ready == 3) {
                dungeonDash_RunState = 0;
                dungeonDash_RunSteps++;
            } else {
                team->time++;
            }
            break;
        case 4:
            dungeonDash_MotionSet(team->obj[0], 0, 1.0f);
            dungeonDash_MotionSet(team->obj[1], 0, 1.0f);
            break;
        }
        Hu3DModelAttrChange(team->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(other->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj0 = team->obj[0];
        obj1 = team->obj[1];
        Hu3DModelAttrChange(obj0->model[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj1->model[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(obj0->model[1], 0.0f, 6.0f, obj0->trans.z);
        Hu3DModelPosSet(obj1->model[1], 0.0f, 6.0f, obj1->trans.z);
        team->obj[0]->trans.y = 5.0f;
    } else {
        return 1;
    }
    return 0;
}

// Hides the teams that did not reach the goal.
void dungeonDash_LoserHide(void) {
    DashTeam *team = dungeonDash_Teams;
    s32 i;

    for (i = 0; i < 2; i++, team++) {
        if (team->state != DASH_GOAL) {
            Hu3DModelAttrChange(team->obj[0]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(team->obj[1]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(team->footModel[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(team->footModel[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Whether a blade hits a team.
s32 dungeonDash_BladeHitCheck(s32 teamNo) {
    DashBlade *blade = dungeonDash_Blades;
    DashTeam *team = &dungeonDash_Teams[teamNo];

    if (team->safeTime > 0) {
        team->safeTime--;
        return 0;
    }
    for (; teamNo < 2; teamNo += 2, blade++) {
        if (fabs(blade->pos.z - team->pos.z) < 100.0 && fabs(blade->angle - 90.0) < 20.0) {
            team->safeTime = 90;
            return 1;
        }
    }
    return 0;
}

// Loads ten clouds of smoke.
void dungeonDash_SmokeInit(void) {
    void *data;
    DashSmoke *smoke;
    s32 i;

    data = DataRead(0x2F000D);
    dungeonDash_SmokeAnim = SprAnimRead(data);
    DataClose(data);
    dungeonDash_Smoke = HuMemAllocTag(10 * sizeof(DashSmoke), OM_OBJ_TAG);
    memset(dungeonDash_Smoke, 0, 10 * sizeof(DashSmoke));
    smoke = dungeonDash_Smoke;
    for (i = 0; i < 10; i++, smoke++) {
        smoke->active = smoke->time = smoke->frame = 0;
        if (i == 0) {
            smoke->model = dungeonDash_PictureCreate(dungeonDash_SmokeVtx, SprAnimGet(dungeonDash_SmokeAnim), PICTURE_SMOKE);
        } else {
            smoke->model = dungeonDash_PictureCopyFrameSet(-1, dungeonDash_Smoke->model, SprAnimGet(dungeonDash_SmokeAnim), 3);
        }
        Hu3DModelAttrChange(smoke->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        smoke->scale = 1.0f;
        smoke->pos.x = smoke->pos.y = smoke->pos.z = 0.0f;
        smoke->speed.x = smoke->speed.y = smoke->speed.z = 0.0f;
    }
}

// Moves the clouds of smoke.
void dungeonDash_SmokeMain(void) {
    DashSmoke *smoke = dungeonDash_Smoke;
    s32 i;

    for (i = 0; i < 10; i++, smoke++) {
        if (i == 0) {
            dungeonDash_PictureFrameSet(smoke->model, SprAnimGet(dungeonDash_SmokeAnim), smoke->frame);
        } else {
            dungeonDash_PictureCopyFrameSet(smoke->model, dungeonDash_Smoke->model, SprAnimGet(dungeonDash_SmokeAnim), smoke->frame);
        }
        if (smoke->active != 0) {
            smoke->pos.x += smoke->speed.x;
            smoke->pos.y += smoke->speed.y;
            smoke->pos.z += smoke->speed.z;
            Hu3DModelPosSet(smoke->model, smoke->pos.x, smoke->pos.y, smoke->pos.z);
            smoke->frame += 2;
            if (smoke->frame >= 16) {
                smoke->time = 0;
                smoke->frame = 0;
            }
            if (--smoke->time <= 0) {
                Hu3DModelAttrChange(smoke->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                smoke->active = smoke->time = smoke->frame = 0;
            }
        }
    }
}

// Starts a cloud of smoke.
void dungeonDash_SmokeAdd(Vec *pos, Vec *speed, f32 scale, s16 time) {
    DashSmoke *smoke = dungeonDash_Smoke;
    s32 i;

    for (i = 0; i < 10; i++, smoke++) {
        if (smoke->active == 0) {
            smoke->active = 1;
            smoke->pos.x = pos->x;
            smoke->pos.y = pos->y;
            smoke->pos.z = pos->z;
            smoke->speed.x = speed->x;
            smoke->speed.y = speed->y;
            smoke->speed.z = speed->z;
            smoke->scale = scale;
            smoke->time = time;
            smoke->frame = 0;
            Hu3DModelPosSet(smoke->model, smoke->pos.x, smoke->pos.y, smoke->pos.z);
            Hu3DModelScaleSet(smoke->model, scale, scale, 1.0f);
            Hu3DModelAttrChange(smoke->model, HU3D_ATTR_DISPOFF, 0);
            break;
        }
    }
}

// Sets a camera at once.
void dungeonDash_CameraSet(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    dungeonDash_CameraTimeLeft[camera] = dungeonDash_CameraTime[camera] = 0;
    CZoomM[camera] = zoom;
    CenterM[camera].x = x;
    CenterM[camera].y = y;
    CenterM[camera].z = z;
    CRotM[camera].x = rotX;
    CRotM[camera].y = rotY;
    CRotM[camera].z = rotZ;
    dungeonDash_CameraStartZoom[camera] = zoom;
    dungeonDash_CameraStartPos[camera].x = x;
    dungeonDash_CameraStartPos[camera].y = y;
    dungeonDash_CameraStartPos[camera].z = z;
    dungeonDash_CameraStartRot[camera].x = rotX;
    dungeonDash_CameraStartRot[camera].y = rotY;
    dungeonDash_CameraStartRot[camera].z = rotZ;
}

// Moves a camera to a place within a time.
void dungeonDash_CameraMoveStart(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time) {
    dungeonDash_CameraEndZoom[camera] = zoom;
    dungeonDash_CameraEndPos[camera].x = x;
    dungeonDash_CameraEndPos[camera].y = y;
    dungeonDash_CameraEndPos[camera].z = z;
    dungeonDash_CameraEndRot[camera].x = rotX;
    dungeonDash_CameraEndRot[camera].y = rotY;
    dungeonDash_CameraEndRot[camera].z = rotZ;
    if (dungeonDash_CameraTimeLeft[camera] != 0) {
        dungeonDash_CameraNowToStart(camera);
    }
    dungeonDash_CameraTimeLeft[camera] = dungeonDash_CameraTime[camera] = time;
}

// The end of a camera move becomes its start.
void dungeonDash_CameraEndToStart(s32 camera) {
    dungeonDash_CameraStartZoom[camera] = dungeonDash_CameraEndZoom[camera];
    dungeonDash_CameraStartRot[camera].x = dungeonDash_CameraEndRot[camera].x;
    dungeonDash_CameraStartRot[camera].y = dungeonDash_CameraEndRot[camera].y;
    dungeonDash_CameraStartRot[camera].z = dungeonDash_CameraEndRot[camera].z;
    dungeonDash_CameraStartPos[camera].x = dungeonDash_CameraEndPos[camera].x;
    dungeonDash_CameraStartPos[camera].y = dungeonDash_CameraEndPos[camera].y;
    dungeonDash_CameraStartPos[camera].z = dungeonDash_CameraEndPos[camera].z;
}

// The place of a camera now becomes the start of its move.
void dungeonDash_CameraNowToStart(s32 camera) {
    dungeonDash_CameraStartZoom[camera] = CZoomM[camera];
    dungeonDash_CameraStartRot[camera].x = CRotM[camera].x;
    dungeonDash_CameraStartRot[camera].y = CRotM[camera].y;
    dungeonDash_CameraStartRot[camera].z = CRotM[camera].z;
    dungeonDash_CameraStartPos[camera].x = CenterM[camera].x;
    dungeonDash_CameraStartPos[camera].y = CenterM[camera].y;
    dungeonDash_CameraStartPos[camera].z = CenterM[camera].z;
}

// One step of the camera moves.
s32 dungeonDash_CameraMoveMain(omObjData *obj, s32 cameras) {
    s32 i;
    s32 moving = 0;
    f32 rate;

    for (i = 0; i < cameras; i++) {
        if (dungeonDash_CameraTimeLeft[i] != 0) {
            dungeonDash_CameraTimeLeft[i]--;
            moving = i;
            if (dungeonDash_CameraTimeLeft[i] == 0) {
                dungeonDash_CameraEndToStart(moving);
            }
            rate = (f32)(dungeonDash_CameraTime[i] - dungeonDash_CameraTimeLeft[i]) / dungeonDash_CameraTime[i];
            CZoomM[i] = (dungeonDash_CameraEndZoom[i] - dungeonDash_CameraStartZoom[i]) * rate + dungeonDash_CameraStartZoom[i];
            CRotM[i].x = (dungeonDash_CameraEndRot[i].x - dungeonDash_CameraStartRot[i].x) * rate + dungeonDash_CameraStartRot[i].x;
            CRotM[i].y = (dungeonDash_CameraEndRot[i].y - dungeonDash_CameraStartRot[i].y) * rate + dungeonDash_CameraStartRot[i].y;
            CRotM[i].z = (dungeonDash_CameraEndRot[i].z - dungeonDash_CameraStartRot[i].z) * rate + dungeonDash_CameraStartRot[i].z;
            CenterM[i].x = (dungeonDash_CameraEndPos[i].x - dungeonDash_CameraStartPos[i].x) * rate + dungeonDash_CameraStartPos[i].x;
            CenterM[i].y = (dungeonDash_CameraEndPos[i].y - dungeonDash_CameraStartPos[i].y) * rate + dungeonDash_CameraStartPos[i].y;
            CenterM[i].z = (dungeonDash_CameraEndPos[i].z - dungeonDash_CameraStartPos[i].z) * rate + dungeonDash_CameraStartPos[i].z;
        }
    }
    return moving;
}
