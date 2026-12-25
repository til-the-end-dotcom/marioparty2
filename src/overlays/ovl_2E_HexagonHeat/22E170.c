/*
 * Hexagon Heat, everyone for themselves: the whole minigame.
 * Seven panels lie over lava. A flag shows a color, and all other panels sink. Who touches the lava jumps away and is
 * out; the last player wins.
 * Objects: panel in the middle and those around it, the one who holds the flag, players, flames and light of the lava.
 */
#include "common.h"
#include "types.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "overlays/ovl_2E.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* color of the flag, or -1 */
extern s32 hexagonHeat_FlagColor; // color of the flag, or -1
/* height and state of the panels that sink */
extern f32 hexagonHeat_PanelY; // height of the panels that sink
extern s32 hexagonHeat_PanelState;
extern s32 hexagonHeat_PanelTime;
/* flicker of the hot panels */
extern s32 hexagonHeat_FlickerStep; // flicker of the hot panels
extern s32 hexagonHeat_Flicker;
extern f32 hexagonHeat_SinkDepth;
extern s32 hexagonHeat_Result;
extern s16 hexagonHeat_ResultTime;
extern s32 hexagonHeat_Winner;
extern s32 hexagonHeat_PanelSound;
extern u8 hexagonHeat_IsPlayerOut[HEX_PLAYER_MAX];
extern Vec hexagonHeat_PanelBaseColors[HEX_PANEL_MAX];
extern Vec hexagonHeat_PanelColors[HEX_PANEL_MAX];
extern Vec hexagonHeat_HotPanelColors[HEX_PANEL_MAX];
extern HexPoint hexagonHeat_OuterPanelPos[HEX_OUTER_PANEL_MAX];
extern HexPoint hexagonHeat_PanelPos[HEX_PANEL_MAX];
extern Vec hexagonHeat_LavaColor;
extern f32 hexagonHeat_SinkSpeed;
extern s32 hexagonHeat_RoundTimeCut; // frames that are taken off the waiting time, more in every round
extern s32 hexagonHeat_RumbleTime; // frames since the last rumble of the controllers
extern f32 hexagonHeat_FlagFrame;
extern f32 hexagonHeat_FlagFrameStep;
extern f32 hexagonHeat_FlagFrameStart;
extern s32 hexagonHeat_IsFlagUp;
extern f32 hexagonHeat_IntroAngle;
extern f32 hexagonHeat_IntroDist;
extern s32 hexagonHeat_StartTime;
extern s32 hexagonHeat_PlayTime; // counts down, not read
extern s32 hexagonHeat_FinishTime;
extern s32 hexagonHeat_ExitTime;
/* frames until the flames move to another place */
extern u8 hexagonHeat_FlameWait1; // frames until the flames move to another place
extern u8 hexagonHeat_FlameWait2;
extern u8 hexagonHeat_FlameWait3;
extern s32 hexagonHeat_FlamePlaceNo1;
extern s32 hexagonHeat_FlamePlaceNo2;
extern s32 hexagonHeat_FlamePlaceNo3;
/* light that moves over the lava */
extern HexPoint hexagonHeat_LightPos; // place of the light on the lava
extern s16 hexagonHeat_LightLevelMax;
extern s16 hexagonHeat_LightLevel;
extern s16 hexagonHeat_LightStep;
extern f32 hexagonHeat_LightAngle;
extern f32 hexagonHeat_LavaTexY;
extern f32 hexagonHeat_ComSpeeds[]; // by level of the computer player
extern s32 hexagonHeat_ComReactTimes[]; // by level of the computer player
extern f32 hexagonHeat_ComPanelHeights[]; // by level of the computer player
extern s32 hexagonHeat_DustFrames[][4]; // -1 for none
extern f32 hexagonHeat_DustScales[];
extern s16 hexagonHeat_DustModel; // dust below the feet
extern s32 hexagonHeat_PanelModel;
extern s32 hexagonHeat_NextPanel;
extern f32 hexagonHeat_PanelShake;
extern u16 hexagonHeat_LavaTexSize[2];
extern s32 hexagonHeat_SavedButtons;
extern s32 hexagonHeat_SavedButtonsNew;
extern s32 hexagonHeat_SavedStickX;
extern s32 hexagonHeat_SavedStickY;
extern HexPoint hexagonHeat_FlamePlaces1[4]; // places of the first flame
extern HexPoint hexagonHeat_FlamePlaces2[4]; // places of the second flame
extern HexPoint hexagonHeat_FlamePlaces3[4]; // places of the third flame
extern s32 hexagonHeat_WinMotions[HEX_PLAYER_MAX];

void hexagonHeat_OvlEntry(void);
void hexagonHeat_PanelMove(void);
void hexagonHeat_FlagMain(omObjData *obj);
void hexagonHeat_WinnerCheck(void);
void hexagonHeat_PanelColorSet(void);
void hexagonHeat_ExitAfterFade(omObjData *);
void hexagonHeat_PanelIntro(omObjData *obj);
void hexagonHeat_GameMain(omObjData *obj);
void hexagonHeat_FlameMain(omObjData *obj);
void hexagonHeat_LavaLight(omObjData *obj);
void hexagonHeat_StageInit(omObjData *obj);
f32 hexagonHeat_NearestDistGet(omObjData *obj);
void hexagonHeat_ComMain(omObjData *obj);
void hexagonHeat_PlayerHitLava(omObjData *obj);
void hexagonHeat_DustUpdate(omObjData *obj, f32 x, f32 y, f32 z);
void hexagonHeat_PlayerFall(omObjData *obj, f32 *x, f32 *y, f32 *z);
void hexagonHeat_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 subFile, u16 no, f32 x, f32 y, f32 z);
void hexagonHeat_Player1Init(omObjData *obj);
void hexagonHeat_Player2Init(omObjData *obj);
void hexagonHeat_Player3Init(omObjData *obj);
void hexagonHeat_Player4Init(omObjData *obj);
void hexagonHeat_CenterPanelInit(omObjData *obj);
void hexagonHeat_OuterPanelInit(omObjData *obj);
void hexagonHeat_FlagInit(omObjData *obj);
void hexagonHeat_PanelHeightSet(omObjData *obj);
s32 hexagonHeat_BottomFaceCheck(HmfData *hmf, HexModelFace *face);
void hexagonHeat_PanelMain(omObjData *obj);

// Starts the minigame.
void hexagonHeat_OvlEntry(void) {
    s32 camIndex;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    HmfLightDirSet(0, 100.0f, 47.0f, 45.0f);
    HmfLightColorSet(0, 255, 0, 0);
    HmfLightDirSet(1, 45.0f, 47.0f, 100.0f);
    HmfLightColorSet(1, 255, 60, 60);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgFallTimeMax = 1.46f;
    MgPlayerModelTypeSet(1);
    MgFallSpeedStart = 0.0f;
    MgShadowTypeSet(0);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 5, 0, -1, hexagonHeat_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_CenterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_OuterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_OuterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_OuterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_OuterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_OuterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, hexagonHeat_OuterPanelInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 2, -1, hexagonHeat_FlagInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 16, 60, -1, hexagonHeat_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 16, 60, -1, hexagonHeat_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 16, 60, -1, hexagonHeat_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 16, 60, -1, hexagonHeat_Player4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    mgPlayStat = 0;
    MgAccelDiv = 10.0f;
    InitFadeIn(0, 16);
}

// Raises and sinks the panels.
void hexagonHeat_PanelMove(void) {
    s32 i;
    omObjData *obj;
    MgPlayerData *player;
    s32 panelNo;
    s16 tempo;

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    switch (hexagonHeat_PanelState) {
        case HEX_PANELS_WAIT_TOP:
            if (hexagonHeat_PanelTime == 65 - hexagonHeat_RoundTimeCut) {
                hexagonHeat_PanelState = HEX_PANELS_SINK;
                tempo = HuAudSeqTempoGet() + 5;
                if (tempo > 130) {
                    tempo = 130;
                }
                HuAudSeqTempoSet(tempo);
                hexagonHeat_SinkSpeed += 2.0f;
                hexagonHeat_RoundTimeCut++;
                if (hexagonHeat_SinkSpeed > 25.0f) {
                    hexagonHeat_SinkSpeed = 25.0f;
                }
                hexagonHeat_PanelShake = -2.0f;
                if (hexagonHeat_RoundTimeCut > 10) {
                    hexagonHeat_RoundTimeCut = 10;
                }
                hexagonHeat_RumbleTime = 0;
                hexagonHeat_PanelSound = HuAudFXPlay(0x29C);
            }
            hexagonHeat_PanelTime++;
            break;
        case HEX_PANELS_WAIT_BOTTOM:
            if (hexagonHeat_PanelTime == 40) {
                hexagonHeat_PanelState = HEX_PANELS_RISE;
                hexagonHeat_PanelShake = 2.0f;
                hexagonHeat_PanelSound = HuAudFXPlay(0x29C);
            }
            hexagonHeat_PanelTime++;
            break;
        case HEX_PANELS_RISE:
            if (hexagonHeat_SinkSpeed >= 12.5f) {
                hexagonHeat_PanelY += 25.0f;
            } else {
                hexagonHeat_PanelY = hexagonHeat_SinkSpeed * 2.0f + hexagonHeat_PanelY;
            }
            if (hexagonHeat_PanelY > HEX_PANEL_TOP) {
                hexagonHeat_PanelState = HEX_PANELS_WAIT_TOP;
                hexagonHeat_PanelY = HEX_PANEL_TOP;
                hexagonHeat_PanelTime = 0;
                HuAudFXPlay(0x29D);
                hexagonHeat_PanelSound = -1;
            } else {
                HuAudFXPitchSet((s16)hexagonHeat_PanelSound, (s16)((hexagonHeat_SinkDepth - 0.5f) * -600.0f));
                HuAudFXVolSet(hexagonHeat_PanelSound, fabs(1.0f - hexagonHeat_SinkDepth * 100.0f));
            }
            for (i = 0; i < HEX_PLAYER_MAX; i++) {
                if (hexagonHeat_IsPlayerOut[i] == 0) {
                    obj = MgPlayerObjs[i];
                    player = obj->data;
                    if (player->velY == HEX_ON_GROUND) {
                        panelNo = player->floorNo;
                        if (panelNo >= 1 && panelNo <= HEX_PANEL_MAX && panelNo != hexagonHeat_FlagColor + 1) {
                            obj->trans.y = hexagonHeat_PanelY;
                        }
                    }
                }
            }
            break;
        case HEX_PANELS_SINK:
            hexagonHeat_PanelY -= hexagonHeat_SinkSpeed;
            if (hexagonHeat_PanelY < HEX_PANEL_BOTTOM) {
                hexagonHeat_PanelState = HEX_PANELS_WAIT_BOTTOM;
                hexagonHeat_PanelY = HEX_PANEL_BOTTOM;
                hexagonHeat_PanelTime = 0;
                HuAudFXPlay(0x29D);
                hexagonHeat_PanelSound = -1;
            } else {
                HuAudFXPitchSet((s16)hexagonHeat_PanelSound, (s16)((hexagonHeat_SinkDepth - 0.5f) * -600.0f));
                HuAudFXVolSet(hexagonHeat_PanelSound, fabs(1.0f - hexagonHeat_SinkDepth * 100.0f));
            }
            hexagonHeat_RumbleTime++;
            if (hexagonHeat_RumbleTime > 15) {
                hexagonHeat_RumbleTime = 0;
                for (i = 0; i < HEX_PLAYER_MAX; i++) {
                    if (hexagonHeat_IsPlayerOut[i] == 0) {
                        player = MgPlayerObjs[i]->data;
                        if (player->floorNo != hexagonHeat_FlagColor + 1 && player->velY == HEX_ON_GROUND) {
                            omVibrate(i, 2, 3, 10);
                        }
                    }
                }
            }
            break;
    }
    hexagonHeat_PanelColorSet();
    hexagonHeat_SinkDepth = 1.0f - (hexagonHeat_PanelY - 50.0f) / 400.0f;
    if (hexagonHeat_SinkDepth < 0.0f) {
        hexagonHeat_SinkDepth = 0.0f;
    }
}

// Picks the color of the flag and shows it.
void hexagonHeat_FlagMain(omObjData *obj) {
    u32 r;
    u32 g;
    u32 b;
    s32 no;

    if (mgPlayStat == 1) {
        if (hexagonHeat_PanelState == HEX_PANELS_WAIT_TOP && hexagonHeat_PanelTime == 20) {
            hexagonHeat_FlagFrame = 0.0f;
            do {
                no = rand8() % HEX_PANEL_MAX;
            } while (no == hexagonHeat_FlagColor);
            hexagonHeat_FlagColor = no;
            r = hexagonHeat_PanelBaseColors[hexagonHeat_FlagColor].x;
            g = hexagonHeat_PanelBaseColors[hexagonHeat_FlagColor].y;
            b = hexagonHeat_PanelBaseColors[hexagonHeat_FlagColor].z;
            Hu3DModelObjVtxColorSet(obj->model[1], "c100_1-hata_R", r, g, b, 0);
            hexagonHeat_IsFlagUp = 1;
            HuAudFXPlay(0x29A);
        }
        if (hexagonHeat_IsFlagUp == 1) {
            if (hexagonHeat_FlagFrame >= 15.0f && hexagonHeat_FlagFrame < 16.0f) {
                hexagonHeat_FlagFrame = hexagonHeat_FlagFrameStart + hexagonHeat_FlagFrame;
            } else {
                hexagonHeat_FlagFrame += hexagonHeat_FlagFrameStep;
            }
        }
    }
    Hu3DMotionTimeSet(obj->model[1], hexagonHeat_FlagFrame);
    if (Hu3DMotionTimeGet(obj->model[1]) >= Hu3DModelMotionMaxTimeGet(obj->model[1])) {
        hexagonHeat_IsFlagUp = 0;
    }
}

// Looks for the winner.
void hexagonHeat_WinnerCheck(void) {
    omObjData *obj;
    MgPlayerData *player;
    s32 alive = 0;
    s32 inAir = 0;
    s32 i;

    hexagonHeat_Winner = -1;
    for (i = 0; i < HEX_PLAYER_MAX; i++) {
        if (hexagonHeat_IsPlayerOut[i] == 0) {
            alive++;
            hexagonHeat_Winner = i;
        }
        obj = MgPlayerObjs[i];
        player = obj->data;
        if (!(MgPlayerStateGet(obj) & 0x200000) && player->velY != HEX_ON_GROUND) {
            inAir++;
        }
    }
    switch (alive) {
        case 0:
            hexagonHeat_Result = HEX_RESULT_DRAW;
            break;
        case 1:
            if (inAir == 0) {
                hexagonHeat_Result = HEX_RESULT_WINNER;
            } else {
                hexagonHeat_Result = HEX_RESULT_NONE;
            }
            break;
        case 2:
        case 3:
        case 4:
            hexagonHeat_Result = HEX_RESULT_NONE;
            break;
    }
}

// Colors of the panels in the lava.
void hexagonHeat_PanelColorSet(void) {
    Vec dir;
    f32 length;
    s32 i;

    if (omPauseChk() + omAllPauseF == 0) {
        if (hexagonHeat_PanelY < 200.0f) {
            hexagonHeat_Flicker += hexagonHeat_FlickerStep;
            if (hexagonHeat_Flicker > 40) {
                hexagonHeat_FlickerStep = -4;
            }
            if (hexagonHeat_Flicker < 0) {
                hexagonHeat_FlickerStep = 4;
            }
        } else if (hexagonHeat_Flicker != 0) {
            hexagonHeat_Flicker = hexagonHeat_Flicker * 0.8f;
        }
    }
    for (i = 0; i < HEX_PANEL_MAX; i++) {
        if (hexagonHeat_FlagColor != i) {
            dir.x = 128.0f - hexagonHeat_PanelBaseColors[i].x;
            dir.y = 32.0f - hexagonHeat_PanelBaseColors[i].y;
            dir.z = 32.0f - hexagonHeat_PanelBaseColors[i].z;
            length = kmc_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) * hexagonHeat_SinkDepth;
            HuVecNormalizeCheck(&dir);
            hexagonHeat_PanelColors[i].x = length * dir.x + hexagonHeat_PanelBaseColors[i].x;
            hexagonHeat_PanelColors[i].y = length * dir.y + hexagonHeat_PanelBaseColors[i].y;
            hexagonHeat_PanelColors[i].z = length * dir.z + hexagonHeat_PanelBaseColors[i].z;
            dir.x = 160.0f - hexagonHeat_PanelBaseColors[i].x;
            dir.y = 32.0f - hexagonHeat_PanelBaseColors[i].y;
            dir.z = 32.0f - hexagonHeat_PanelBaseColors[i].z;
            length = kmc_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) * hexagonHeat_SinkDepth;
            HuVecNormalizeCheck(&dir);
            hexagonHeat_HotPanelColors[i].x = length * dir.x + hexagonHeat_PanelBaseColors[i].x + hexagonHeat_Flicker;
            hexagonHeat_HotPanelColors[i].y = length * dir.y + hexagonHeat_PanelBaseColors[i].y + hexagonHeat_Flicker;
            hexagonHeat_HotPanelColors[i].z = length * dir.z + hexagonHeat_PanelBaseColors[i].z + hexagonHeat_Flicker;
        }
    }
    dir.x = 32.0f;
    dir.y = -64.0f;
    dir.z = -64.0f;
    length = kmc_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) * hexagonHeat_SinkDepth;
    HuVecNormalizeCheck(&dir);
    hexagonHeat_LavaColor.x = length * dir.x + 128.0f + hexagonHeat_Flicker;
    hexagonHeat_LavaColor.y = length * dir.y + 128.0f + hexagonHeat_Flicker;
    hexagonHeat_LavaColor.z = length * dir.z + 128.0f + hexagonHeat_Flicker;
}

// Leaves the game when the picture is dark.
void hexagonHeat_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// The panels fly to their places.
void hexagonHeat_PanelIntro(omObjData *obj) {
    omObjData *panel;
    Vec dir;
    f32 x;
    f32 z;
    s32 i;

    if (omPauseChk() + omAllPauseF == 0) {
        for (i = 0; i < HEX_OUTER_PANEL_MAX; i++) {
            panel = MgFloorObjs[i + 2];
            dir.x = hexagonHeat_OuterPanelPos[i].x;
            dir.y = 0.0f;
            dir.z = hexagonHeat_OuterPanelPos[i].z;
            HuVecNormalizeCheck(&dir);
            panel->trans.x = sindf(hexagonHeat_IntroAngle) * dir.x * hexagonHeat_IntroDist + hexagonHeat_OuterPanelPos[i].x;
            panel->trans.y = HEX_PANEL_TOP;
            panel->trans.z = cosdf(hexagonHeat_IntroAngle) * dir.z * hexagonHeat_IntroDist + hexagonHeat_OuterPanelPos[i].z;
            dir.x = hexagonHeat_PanelPos[i + 1].x;
            dir.y = 0.0f;
            dir.z = hexagonHeat_PanelPos[i + 1].z;
            HuVecNormalizeCheck(&dir);
            x = sindf(hexagonHeat_IntroAngle) * dir.x * hexagonHeat_IntroDist + hexagonHeat_PanelPos[i + 1].x;
            z = cosdf(hexagonHeat_IntroAngle) * dir.z * hexagonHeat_IntroDist + hexagonHeat_PanelPos[i + 1].z;
            Hu3DModelPosSet(panel->model[1], x, HEX_PANEL_TOP, z);
            Hu3DModelRotSet(panel->model[1], 0.0f, hexagonHeat_IntroAngle, 0.0f);
        }
        if (hexagonHeat_IntroDist == 0.0f) {
            obj->func = hexagonHeat_GameMain;
            for (i = 0; i < HEX_PLAYER_MAX; i++) {
                MgPlayerSettingTbl[i].unk00 = gPlayers[i].character + 80;
            }
        }
        hexagonHeat_IntroDist -= 40.0f;
        hexagonHeat_IntroAngle -= 2.0f;
        if (hexagonHeat_IntroAngle == 80.0f) {
            PlayMusic(0x1B);
        }
    }
    hexagonHeat_LavaLight(obj);
    hexagonHeat_FlameMain(obj);
}

// Opening, game and end.
void hexagonHeat_GameMain(omObjData *obj) {
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (hexagonHeat_StartTime == 0) {
                GMesCreate(GMES_MES_START_A);
            }
            if (GMesStatGet() == 0 || GMesStatGet() & 2) {
                MgPlayStatGameSet();
            }
            hexagonHeat_StartTime += 2;
            break;
        case 1:
            hexagonHeat_PlayTime -= 2;
            hexagonHeat_PanelMove();
            if (hexagonHeat_Result != HEX_RESULT_NONE) {
                MgPlayStatFinishSet();
            }
            if (_CheckFlag(FLAG_COASTER) && hexagonHeat_IsPlayerOut[0] == 1) {
                MgPlayStatFinishSet();
            }
            break;
        case 2:
            if (hexagonHeat_FinishTime == 0) {
                if (hexagonHeat_PanelSound != -1) {
                    HuAudFXStop((s16)hexagonHeat_PanelSound);
                }
                GMesCreate(GMES_MES_FINISH_A);
                HuAudSeqFadeOut(40);
            }
            if ((GMesStatGet() == 0 || GMesStatGet() & 2) && hexagonHeat_ResultTime == 0) {
                if (!_CheckFlag(FLAG_COASTER)) {
                    if (hexagonHeat_Result == HEX_RESULT_WINNER) {
                        GMesCreate(GMES_MES_WINNER, gPlayers[hexagonHeat_Winner].character);
                        MgPlayerMotionSet(MgPlayerObjs[hexagonHeat_Winner], 13);
                        CharVoicePlay(hexagonHeat_WinMotions[hexagonHeat_Winner]);
                        gPlayers[hexagonHeat_Winner].coins_mg_bonus += 10;
                        PlayMusic(0x51);
                    } else {
                        GMesCreate(GMES_MES_DRAW);
                        PlayMusic(0x57);
                    }
                }
                hexagonHeat_ResultTime++;
            }
            hexagonHeat_FinishTime += 2;
            if (hexagonHeat_ResultTime != 0) {
                if (_CheckFlag(FLAG_COASTER)) {
                    if (hexagonHeat_ResultTime == 30) {
                        if (hexagonHeat_Winner == 0) {
                            gPlayers[hexagonHeat_Winner].coins_mg_bonus += 10;
                        }
                        MgPlayStatExitSet();
                    }
                } else if (hexagonHeat_ResultTime == 120) {
                    MgPlayStatExitSet();
                }
                hexagonHeat_ResultTime++;
            }
            hexagonHeat_FinishTime += 2;
            break;
        case 3:
            if (hexagonHeat_ExitTime == 0) {
                HuAudSeqFadeOut(40);
            }
            InitFadeOut(0, 20);
            obj->func = hexagonHeat_ExitAfterFade;
            hexagonHeat_ExitTime += 2;
            break;
    }
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudFXFadeOutAll(40);
        HuAudSeqFadeOut(60);
        obj->func = hexagonHeat_ExitAfterFade;
    }
    hexagonHeat_WinnerCheck();
    hexagonHeat_LavaLight(obj);
    hexagonHeat_FlameMain(obj);
}

// Flames around the lava.
void hexagonHeat_FlameMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    if (hexagonHeat_FlameWait1 == 0) {
        hexagonHeat_FlameWait1 = 20;
        hexagonHeat_FlamePlaceNo1 = rand8() & 3;
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    }
    if (hexagonHeat_FlameWait2 == 0) {
        hexagonHeat_FlameWait2 = 30;
        hexagonHeat_FlamePlaceNo2 = rand8() & 3;
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
    }
    if (hexagonHeat_FlameWait3 == 0) {
        hexagonHeat_FlameWait3 = 40;
        hexagonHeat_FlamePlaceNo3 = rand8() & 3;
        Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
    }
    hexagonHeat_FlameWait1--;
    hexagonHeat_FlameWait2--;
    hexagonHeat_FlameWait3--;
    Hu3DModelPosSet(obj->model[1], hexagonHeat_FlamePlaces1[hexagonHeat_FlamePlaceNo1].x, 50.0f, hexagonHeat_FlamePlaces1[hexagonHeat_FlamePlaceNo1].z);
    Hu3DModelPosSet(obj->model[2], hexagonHeat_FlamePlaces2[hexagonHeat_FlamePlaceNo2].x, 50.0f, hexagonHeat_FlamePlaces2[hexagonHeat_FlamePlaceNo2].z);
    // The game takes z from the places of the second flame here, not from those of the third one.
    Hu3DModelPosSet(obj->model[3], hexagonHeat_FlamePlaces3[hexagonHeat_FlamePlaceNo3].x, 50.0f, hexagonHeat_FlamePlaces2[hexagonHeat_FlamePlaceNo3].z);
}

// Light that moves over the lava.
void hexagonHeat_LavaLight(omObjData *obj) {
    HmfData *hmf;
    HexModelFace *face;
    HexModelVertex *vertex;
    Vtx *vtx;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 ratio;
    s32 index;
    s32 i;
    s32 j;

    if (omPauseChk() + omAllPauseF == 0) {
        hexagonHeat_LightLevel += hexagonHeat_LightStep;
        if (hexagonHeat_LightLevelMax < hexagonHeat_LightLevel) {
            hexagonHeat_LightStep = -hexagonHeat_LightStep;
        } else if (hexagonHeat_LightLevel <= 0) {
            hexagonHeat_LightStep = -hexagonHeat_LightStep;
            hexagonHeat_LightPos.x = sindf(hexagonHeat_LightAngle) * 500.0f;
            hexagonHeat_LightPos.z = cosdf(hexagonHeat_LightAngle) * 500.0f - 200.0f;
            hexagonHeat_LightAngle = HuAngleWrap(rand8() + hexagonHeat_LightAngle);
        }
        hexagonHeat_LightPos.z += 2.0f;
        hexagonHeat_LavaTexY += 0.1f;
    }
    hmf = HmfModelData[obj->model[0]].hmf;
    Hu3DModelObjTexScrollSet(obj->model[0], 0.0f, hexagonHeat_LavaTexY, hexagonHeat_LavaTexSize[0], hexagonHeat_LavaTexSize[1], "m158_00_lwo", 1);
    for (i = 0; i < hmf->polyNum; i++) {
        face = &((HexModelFace *)hmf->explodeGroups)[i];
        for (j = 0; j < face->count; j++) {
            index = face->vertex[j];
            vtx = &hmf->vtxBuf[Hu3DBufNo][index];
            vertex = &((HexModelVertex *)hmf->vtx)[index];
            dx = vertex->x - hexagonHeat_LightPos.x;
            dz = vertex->z - hexagonHeat_LightPos.z;
            dist = kmc_sqrtf(dz * dz + dx * dx);
            if (dist < 800.0f) {
                ratio = (800.0f - dist) / 800.0f;
                vtx->v.cn[0] = hexagonHeat_LightLevel * ratio + 100.0f;
                vtx->v.cn[1] = hexagonHeat_LightLevel * ratio + 90.0f;
                vtx->v.cn[2] = hexagonHeat_LightLevel * ratio + 90.0f;
            } else {
                vtx->v.cn[0] = 100;
                vtx->v.cn[1] = 90;
                vtx->v.cn[2] = 90;
            }
        }
    }
}

// Makes the stage.
void hexagonHeat_StageInit(omObjData *obj) {
    HexWork *work;
    void *data;
    f32 angle = 45.0f;
    f32 angle2;
    u16 sprite;
    s32 i;

    obj->model[0] = ModelRead(0x3E0000, 0xA89);
    HuTexSizeGet("\x83\x7D\x83\x4F\x83\x7D" "7_bmp", hexagonHeat_LavaTexSize);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = -200.0f;
    work = obj->data = HuMemAllocTag(sizeof(HexWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(HexWork));
    obj->func = hexagonHeat_PanelIntro;
    work->unk03 = 1;
    Center.x = 50.0f;
    Center.y = 300.0f;
    Center.z = -100.0f;
    CRot.x = 312.7f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2100.0f;
    MgObjFlagSet(obj, 2, 0.0f);
    MgFloorSlowdownSet(obj, 0.2f);
    MgFloorGripSet(obj, MgAccelDiv);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 0;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelFaceFlagSet(obj->model[0]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    data = DataRead(0x3E000B);
    sprite = HmfSprModelCreate(data, 0xA89, 8);
    HuMemMemoryFreePerm(data);
    obj->model[1] = HmfSprData[sprite].model;
    HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    sprite = HmfSprModelLink(sprite, 8);
    obj->model[2] = HmfSprData[sprite].model;
    HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    sprite = HmfSprModelLink(sprite, 8);
    obj->model[3] = HmfSprData[sprite].model;
    HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    HmfModelObjAttrSet(obj->model[1], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(obj->model[2], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(obj->model[3], 0x70000000, 0x70000000);
    Hu3DModelPosSet(obj->model[1], 650.0f, 50.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 6.0f, 6.0f, 6.0f);
    Hu3DModelPosSet(obj->model[2], -650.0f, 50.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 8.0f, 8.0f, 8.0f);
    Hu3DModelPosSet(obj->model[3], -650.0f, 50.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], 9.0f, 9.0f, 9.0f);
    for (i = 0; i < 4; i++) {
        hexagonHeat_FlamePlaces1[i].x = sindf(angle) * 700.0f;
        hexagonHeat_FlamePlaces1[i].z = cosdf(angle) * 700.0f - 200.0f;
        angle2 = angle + 15.0f;
        hexagonHeat_FlamePlaces2[i].x = sindf(angle2) * 700.0f;
        hexagonHeat_FlamePlaces2[i].z = cosdf(angle2) * 700.0f - 200.0f;
        angle2 = angle + 45.0f;
        hexagonHeat_FlamePlaces3[i].x = sindf(angle2) * 700.0f;
        hexagonHeat_FlamePlaces3[i].z = cosdf(angle2) * 700.0f - 200.0f;
        angle += 70.0f;
    }
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HuAudFXPlay(0x4AF);
}

// Distance to the nearest other player.
f32 hexagonHeat_NearestDistGet(omObjData *obj) {
    omObjData *other;
    f32 nearest = 10000.0f;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;

    for (i = 0; i < HEX_PLAYER_MAX; i++) {
        other = MgPlayerObjs[i];
        if (other != obj) {
            dx = obj->trans.x - other->trans.x;
            dz = obj->trans.z - other->trans.z;
            dist = kmc_sqrtf(dx * dx + dz * dz);
            if (dist <= nearest) {
                nearest = dist;
            }
        }
    }
    return nearest;
}

// Buttons of a computer player.
void hexagonHeat_ComMain(omObjData *obj) {
    MgPlayerData *player = obj->data;
    s32 no = player->playerNo;
    s32 panelNo = player->floorNo;
    s32 safeNo = hexagonHeat_FlagColor + 1;
    s32 pad = player->padNo;
    omObjData *panel;
    Vec dir;
    f32 x;
    f32 y;
    f32 z;
    f32 dist;
    s32 level;

    if (hexagonHeat_Winner == no && mgPlayStat == 2) {
        player->angle *= 0.8f;
    }
    if (gPlayers[player->playerNo].flags & PLAYER_IS_CPU) {
        hexagonHeat_SavedButtonsNew = HuPadBtnDown[pad];
        hexagonHeat_SavedButtons = HuPadBtn[pad];
        hexagonHeat_SavedStickX = HuPadStkX[pad];
        hexagonHeat_SavedStickY = HuPadStkY[pad];
        HuPadBtn[pad] = HuPadBtnDown[pad] = HuPadStkX[pad] = HuPadStkY[pad] = 0;
        if (hexagonHeat_IsPlayerOut[no] != 1 && hexagonHeat_FlagColor >= 0) {
            level = gPlayers[player->playerNo].cpu_difficulty;
            x = obj->trans.x;
            y = obj->trans.y;
            z = obj->trans.z;
            panel = MgFloorObjs[hexagonHeat_FlagColor + 1];
            if (hexagonHeat_PanelState == HEX_PANELS_RISE && level >= 2) {
                if (!(hexagonHeat_PanelY < hexagonHeat_ComPanelHeights[level]) && panelNo != 1) {
                    dir.x = -x;
                    dir.y = 0.0f;
                    dir.z = z;
                    kmc_sqrtf(dir.x * dir.x + dir.z * dir.z);
                    HuVecNormalizeCheck(&dir);
                    HuPadStkX[pad] = dir.x * 60.0f * hexagonHeat_ComSpeeds[level];
                    HuPadStkY[pad] = dir.z * 60.0f * hexagonHeat_ComSpeeds[level];
                }
            } else if (hexagonHeat_PanelTime < 65 - hexagonHeat_ComReactTimes[level]) {
                return;
            } else if (panelNo != safeNo) {
                dir.x = -(x - panel->trans.x);
                dir.y = y - panel->trans.y;
                dir.z = z - panel->trans.z;
                dist = kmc_sqrtf(dir.x * dir.x + dir.z * dir.z);
                HuVecNormalizeCheck(&dir);
                HuPadStkX[pad] = dir.x * 60.0f * hexagonHeat_ComSpeeds[level];
                HuPadStkY[pad] = dir.z * 60.0f * hexagonHeat_ComSpeeds[level];
                if (player->velY != HEX_ON_GROUND) {
                    HuPadBtn[pad] = A_BUTTON;
                    if (dist < 150.0f && level == 3 && hexagonHeat_NearestDistGet(obj) > 120.0f) {
                        HuPadBtnDown[pad] |= Z_TRIG;
                    }
                } else if (dist < hexagonHeat_ComSpeeds[level] * 450.0f && dir.y != 0.0f && player->speed > MgSpeedWalk) {
                    HuPadBtnDown[pad] = A_BUTTON;
                }
            }
        }
    }
}

// A player touches the lava.
void hexagonHeat_PlayerHitLava(omObjData *obj) {
    MgPlayerData *player = obj->data;
    s32 panelNo = player->floorNo;
    s32 no = player->playerNo;

    if (hexagonHeat_IsPlayerOut[no] != 1) {
        if (panelNo == 0) {
            hexagonHeat_IsPlayerOut[no] = 1;
            MgPlayerMotionForce(obj, 38);
            player->velY = -MgJumpSpeed;
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            CharFXPlayPlayer(0x111, player->playerNo);
            omVibrate(player->playerNo, 20, 0, 20);
        } else if (hexagonHeat_PanelState == HEX_PANELS_WAIT_BOTTOM && (panelNo >= 1 && panelNo <= HEX_PANEL_MAX) && panelNo != hexagonHeat_FlagColor + 1) {
            hexagonHeat_IsPlayerOut[player->playerNo] = 1;
            MgPlayerMotionForce(obj, 38);
            player->stateFlags |= 0x400;
            player->velY = -MgJumpSpeed;
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            CharFXPlayPlayer(0x111, player->playerNo);
            omVibrate(player->playerNo, 20, 0, 20);
        }
        if (gPlayers[player->playerNo].flags & PLAYER_IS_CPU) {
            HuPadBtnDown[player->padNo] = hexagonHeat_SavedButtonsNew;
            HuPadBtn[player->padNo] = hexagonHeat_SavedButtons;
            HuPadStkX[player->padNo] = hexagonHeat_SavedStickX;
            HuPadStkY[player->padNo] = hexagonHeat_SavedStickY;
        }
    }
}

// Smoke of a player who fell into the lava.
void hexagonHeat_DustUpdate(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 row;
    s32 i;
    f32 scale;

    row = ((MgPlayerData *)obj->data)->playerNo;
    for (i = 0; i < 4; i++) {
        if (hexagonHeat_DustFrames[row][i] >= 0) {
            if (hexagonHeat_DustFrames[row][i] == 0) {
                Hu3DModelPosSet(obj->model[i + 10], x, y + 30.0f, z);
                Hu3DModelAttrChange(obj->model[i + 10], HU3D_ATTR_DISPOFF, 0);
            }
            if (hexagonHeat_DustFrames[row][i] < 8) {
                scale = hexagonHeat_DustScales[hexagonHeat_DustFrames[row][i] / 2];
                Hu3DModelScaleSet(obj->model[i + 10], scale, scale, 1.0f);
            }
            if (hexagonHeat_DustFrames[row][i] >= 8) {
                hexagonHeat_DustFrames[row][i] = -1;
            }
        }
        hexagonHeat_DustFrames[row][i]++;
    }
}

// A player who fell into the lava jumps away.
void hexagonHeat_PlayerFall(omObjData *obj, f32 *x, f32 *y, f32 *z) {
    MgPlayerData *player = obj->data;
    f32 vel;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 1 plain rewrite does not match either.
    // Mark accepted this one for the review.
    Vec unused;

    if (kmc_sqrtf(*x * *x + *z * *z) > 2000.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[11], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[12], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[13], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        player->angle = atan2df(*x, *z);
        player->speed = 25.0f;
        vel = player->velY;
        if (vel > MgFallTimeMax) {
            vel = MgFallTimeMax;
        }
        *y = *y + FALL_STEP(player, vel);
        if (*y <= 0.0f) {
            player->velY = -MgJumpSpeed;
            *y = 0.0f;
        }
        player->velY += MgGravity;
        hexagonHeat_DustUpdate(obj, *x, *y, *z);
    }
}

// Makes a player.
void hexagonHeat_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 subFile, u16 no, f32 x, f32 y, f32 z) {
    MgPlayerData *player;
    s32 winMotion;
    s32 i;
    s32 attr = 0xA89;

    Hu3DAmbColScale = 0.5f;
    Hu3DMatColScale = 0.5f;
    MgPlayerCreate(obj, dir, file, no, attr, attr);
    MgPlayerSubModelCreate(obj, 9, dir | subFile, 0xA89, 750.0f);
    MgPlayerTexAnimLoad(obj, obj->model[9], 1);
    Hu3DAmbColScale = 1.0f;
    Hu3DMatColScale = 1.0f;
    player = obj->data;
    player->radius = 55.0f;
    winMotion = rand8() < 128 ? 0x4F : 0x4E;
    obj->model[3] = ModelRead3(7, 0x88D);
    obj->model[4] = ModelRead3(8, 0x88D);
    obj->model[7] = ModelRead3(12, 0x88D);
    obj->model[8] = ModelRead3(11, 0x88D);
    MgPlayerSettingTbl[player->playerNo].unk00 = 0x2D2;
    for (i = 10; i < 14; i++) {
        if (hexagonHeat_DustModel < 0) {
            obj->model[i] = hexagonHeat_DustModel = ModelRead3(0x10014, 0x88D);
        } else {
            obj->model[i] = Hu3DModelLink(hexagonHeat_DustModel);
        }
    }
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 8, dir | 6, 1, 27);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x2C, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegisterData(obj, 30, dir | 0x2F, 2, 0);
    MgPlayerMotionRegisterData(obj, 31, dir | 0x30, 2, 0);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 1, 15);
    MgPlayerMotionRegisterData(obj, 32, dir | 0x31, 0, 0);
    MgPlayerMotionRegisterData(obj, 38, dir | 0x1C, 1, 0);
    MgPlayerMotionRegisterData(obj, 13, dir | winMotion, 1, 120);
    hexagonHeat_WinMotions[no] = dir | winMotion;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
    MgPlayerHitFlagSet(obj, 7, 2);
    MgPlayerHitFlagSet(obj, 8, 2);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 255, 0, 0);
    Hu3DModelLightDirSet(obj->model[0], -96.0f, -17.0f, 69.0f);
    MgPlayerMotionParamSet(player, MG_CB_PRE_MAIN, hexagonHeat_ComMain);
    MgPlayerMotionParamSet(player, MG_CB_POST_MAIN, hexagonHeat_PlayerHitLava);
    MgPlayerMotionParamSet(player, MG_CB_POS_CHECK, hexagonHeat_PlayerFall);
}

// Makes the first player.
void hexagonHeat_Player1Init(omObjData *obj) {
    s32 character = gPlayers[0].character;
    s32 motion = CharFileNoTbl[character].model[2];
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;

    hexagonHeat_PlayerInit(obj, dir, file, motion, 0, -85.0f, 500.0f, -85.0f);
}

// Makes the second player.
void hexagonHeat_Player2Init(omObjData *obj) {
    s32 character = gPlayers[1].character;
    s32 motion = CharFileNoTbl[character].model[2];
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;

    hexagonHeat_PlayerInit(obj, dir, file, motion, 1, -85.0f, 500.0f, 85.0f);
}

// Makes the third player.
void hexagonHeat_Player3Init(omObjData *obj) {
    s32 character = gPlayers[2].character;
    s32 motion = CharFileNoTbl[character].model[2];
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;

    hexagonHeat_PlayerInit(obj, dir, file, motion, 2, 85.0f, 500.0f, -85.0f);
}

// Makes the fourth player.
void hexagonHeat_Player4Init(omObjData *obj) {
    s32 character = gPlayers[3].character;
    s32 motion = CharFileNoTbl[character].model[2];
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;

    hexagonHeat_PlayerInit(obj, dir, file, motion, 3, 85.0f, 500.0f, 85.0f);
}

// Makes the panel in the middle.
void hexagonHeat_CenterPanelInit(omObjData *obj) {
    HexWork *work;

    hexagonHeat_PanelModel = obj->model[0] = ModelRead(0x3E0002, 0x1D);
    obj->model[1] = ModelRead(0x3E0009, 0x889);
    Hu3DAmbColScale = 1.0f;
    Hu3DMatColScale = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = HEX_PANEL_TOP;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(HexWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(HexWork));
    obj->func = hexagonHeat_PanelMain;
    work->unk03 = 1;
    MgObjNoBounceSet(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    MgFloorSlowdownSet(obj, 0.4f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 1;
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelFaceFlagSet(obj->model[1]);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Makes a panel around the one in the middle.
void hexagonHeat_OuterPanelInit(omObjData *obj) {
    HexWork *work;

    obj->model[0] = Hu3DModelLink(hexagonHeat_PanelModel);
    obj->model[1] = ModelRead(0x3E0009, 0x889);
    obj->trans.x = hexagonHeat_OuterPanelPos[hexagonHeat_NextPanel].x;
    obj->trans.y = HEX_PANEL_TOP;
    obj->trans.z = hexagonHeat_OuterPanelPos[hexagonHeat_NextPanel].z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    work = obj->data = HuMemAllocTag(sizeof(HexWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(HexWork));
    obj->func = hexagonHeat_PanelMain;
    work->unk03 = 1;
    MgObjNoBounceSet(obj);
    MgFloorSlowdownSet(obj, 0.4f);
    work->no = hexagonHeat_NextPanel + 2;
    hexagonHeat_NextPanel++;
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelFaceFlagSet(obj->model[1]);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Makes the one who holds the flag.
void hexagonHeat_FlagInit(omObjData *obj) {
    HexWork *work;

    obj->model[0] = ModelRead(0x3E000A, 0xA99);
    obj->model[1] = ModelRead(0x8000B, 0xA89);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->trans.x = 550.0f;
    obj->trans.y = 550.0f;
    obj->trans.z = -350.0f;
    Hu3DModelPosSet(obj->model[1], 550.0f, 550.0f, -350.0f);
    work = obj->data = HuMemAllocTag(sizeof(HexWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(HexWork));
    obj->func = hexagonHeat_FlagMain;
    MgObjCylinderSet(obj, 500.0f, 650.0f, 100.0f);
    work->unk03 = 1;
    MgFloorSlowdownSet(obj, 0.3f);
    work->no = 8;
}

// Puts a panel at the height that the moving panels share.
void hexagonHeat_PanelHeightSet(omObjData *obj) {
    obj->trans.y = hexagonHeat_PanelY;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Whether a face is at the bottom of the model.
s32 hexagonHeat_BottomFaceCheck(HmfData *hmf, HexModelFace *face) {
    HexModelVertex *vertex;
    s32 i;

    for (i = 0; i < face->count; i++) {
        vertex = &((HexModelVertex *)hmf->vtx)[face->vertex[i]];
        if (vertex->y != 0) {
            return 0;
        }
    }
    return 1;
}

// Color and height of a panel.
void hexagonHeat_PanelMain(omObjData *obj) {
    HmfData *hmf;
    HexModelFace *face;
    HexModelVertex *vertex;
    Vtx *vtx;
    s32 no = ((HexWork *)obj->data)->no - 1;
    s32 index;
    s32 r = hexagonHeat_PanelColors[no].x;
    s32 g = hexagonHeat_PanelColors[no].y;
    s32 b = hexagonHeat_PanelColors[no].z;
    s32 centerR = hexagonHeat_HotPanelColors[no].x;
    s32 centerG = hexagonHeat_HotPanelColors[no].y;
    s32 centerB = hexagonHeat_HotPanelColors[no].z;
    s32 topR;
    s32 topG;
    s32 topB;
    s32 i;
    s32 j;

    if (hexagonHeat_FlagColor == no) {
        topR = 128;
        topG = 128;
        topB = 128;
    } else {
        topR = hexagonHeat_LavaColor.x;
        topG = hexagonHeat_LavaColor.y;
        topB = hexagonHeat_LavaColor.z;
    }
    hmf = HmfModelData[obj->model[1]].hmf;
    for (i = 0; i < hmf->polyNum; i++) {
        face = &((HexModelFace *)hmf->explodeGroups)[i];
        if (hexagonHeat_BottomFaceCheck(hmf, face) == 0) {
            for (j = 0; j < face->count; j++) {
                index = face->vertex[j];
                vtx = &hmf->vtxBuf[Hu3DBufNo][index];
                vtx->v.cn[0] = topR;
                vtx->v.cn[1] = topG;
                vtx->v.cn[2] = topB;
            }
        } else {
            for (j = 0; j < face->count; j++) {
                index = face->vertex[j];
                vertex = &((HexModelVertex *)hmf->vtx)[index];
                vtx = &hmf->vtxBuf[Hu3DBufNo][index];
                if (vertex->x == 0 && vertex->z == 0) {
                    vtx->v.cn[0] = centerR;
                    vtx->v.cn[1] = centerG;
                    vtx->v.cn[2] = centerB;
                } else {
                    vtx->v.cn[0] = r;
                    vtx->v.cn[1] = g;
                    vtx->v.cn[2] = b;
                }
            }
        }
    }
    if (omPauseChk() + omAllPauseF == 0 && hexagonHeat_FlagColor != no && mgPlayStat == 1) {
        obj->trans.y = hexagonHeat_PanelY;
        Hu3DModelPosSet(obj->model[1], hexagonHeat_PanelPos[no].x, obj->trans.y, hexagonHeat_PanelPos[no].z);
        MgObjMtxUpdate(obj);
    }
}
