/*
 * Skateboard Scamper, everyone for themselves: the whole minigame.
 * A race on skateboards away from a ghost that follows the players. A jumps and B pushes for speed; players who are
 * behind get faster. The first one at the goal wins.
 * Objects: course with parts that move up and down, coins, the ghost, the door, lights, players. A player has a rank
 * from the start of the race on.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

extern s32 skateboardScamper_LightRed;
extern s32 skateboardScamper_LightDirX;
extern s32 skateboardScamper_LightGreen;
extern s32 skateboardScamper_LightBlue;
extern s32 skateboardScamper_LightDirY;
extern s32 skateboardScamper_LightDirZ;
extern u32 skateboardScamper_IntroTime; // time in the opening
extern u8 skateboardScamper_PlayerPlace[]; // place of each player who is out or at the goal, 0 for the others
extern u8 skateboardScamper_GoalPlace; // place of the next player who reaches the goal
extern u8 skateboardScamper_OutPlace; // place of the next player who is caught
extern u8 skateboardScamper_IsCameraStop;
extern s8 skateboardScamper_Winner; // number of the winner, or -1
extern s32 skateboardScamper_Ranks[]; // player numbers from first to last
extern Vec skateboardScamper_WinnerPos; // place where the winner reached the goal
extern f32 skateboardScamper_GhostZ; // how far the ghost is on the course
extern f32 skateboardScamper_GhostY; // height of the ghost
extern f32 skateboardScamper_GhostScaleX;
extern f32 skateboardScamper_GhostScaleY;
extern f32 skateboardScamper_GhostSpeed;
extern s8 skateboardScamper_IsGhostGone;
extern f32 skateboardScamper_DoorY;
extern f32 skateboardScamper_DoorShakeSpeed;
extern f32 skateboardScamper_DoorFallSpeed;
extern s32 skateboardScamper_MessageStep;
extern f32 skateboardScamper_CameraSpeed;
extern f32 skateboardScamper_CameraSpeedAdd; // no effect: it is only added up
extern f32 skateboardScamper_CameraMoveZ; // no effect: it is only added up
extern f32 skateboardScamper_EndCameraStepX; // how the camera moves to the winner in 30 frames
extern f32 skateboardScamper_EndCameraStepZ;
extern f32 skateboardScamper_EndCameraZoomStep;
extern f32 skateboardScamper_EndCameraRotStepY;
extern f32 skateboardScamper_EndCameraRotStepX;
extern f32 skateboardScamper_GoalLight1Scale;
extern f32 skateboardScamper_GoalLight2Scale;
extern f32 skateboardScamper_LightZs[]; // z of the lamps along the way
extern f32 skateboardScamper_GhostAngle;
extern s32 skateboardScamper_GhostSoundTime;
extern s32 skateboardScamper_IntroGhostTime;
extern f32 skateboardScamper_DoorRot;
extern f32 skateboardScamper_DoorRotStep;
extern f32 skateboardScamper_DoorScale;
extern f32 skateboardScamper_DoorScaleStep;
extern s32 skateboardScamper_DoorBounceNum;
extern s32 skateboardScamper_GhostEndTime;
extern f32 skateboardScamper_GhostEndAngle;
extern f32 skateboardScamper_GhostEndShrink;
extern f32 skateboardScamper_GhostEndFrame;
extern s32 skateboardScamper_StartTime;
extern u32 skateboardScamper_FinishTime;
extern s32 skateboardScamper_ExitTime;
extern u8 skateboardScamper_IsWinnerChecked;
extern f32 skateboardScamper_PlatformY[]; // height of the moving parts
extern f32 skateboardScamper_PlatformSpeed[]; // speed of the moving parts
extern s32 skateboardScamper_LowPlatformModel;
extern s32 skateboardScamper_HighPlatformModel;
extern f32 skateboardScamper_RankAccels[]; // by rank
extern s16 skateboardScamper_CameraPull;

extern s32 skateboardScamper_WinMotions[];
extern s32 skateboardScamper_CoinSprite;
extern char *skateboardScamper_BoardTexNames[];
extern f32 skateboardScamper_CoinZs[]; // places of the coins on the way
extern f32 skateboardScamper_BoardTilts[]; // tilt of each board during a jump
extern f32 skateboardScamper_RankSpeeds[]; // speed that is added by rank, so that the last player catches up

void MgPlayerWallCheck(omObjData *, f32 *, f32);
f32 skateboardScamper_PlayerLimitZ(f32);
void skateboardScamper_StageInit(omObjData *);
void skateboardScamper_Platform1Init(omObjData *);
void skateboardScamper_Platform2Init(omObjData *);
void skateboardScamper_Platform3Init(omObjData *);
void skateboardScamper_Platform4Init(omObjData *);
void skateboardScamper_Platform5Init(omObjData *);
void skateboardScamper_Platform6Init(omObjData *);
void skateboardScamper_Platform7Init(omObjData *);
void skateboardScamper_Platform8Init(omObjData *);
void skateboardScamper_Platform9Init(omObjData *);
void skateboardScamper_Platform10Init(omObjData *);
void skateboardScamper_Player1Init(omObjData *);
void skateboardScamper_Player2Init(omObjData *);
void skateboardScamper_Player3Init(omObjData *);
void skateboardScamper_Player4Init(omObjData *);
void skateboardScamper_Coin1Init(omObjData *);
void skateboardScamper_Coin2Init(omObjData *);
void skateboardScamper_Coin3Init(omObjData *);
void skateboardScamper_Coin4Init(omObjData *);
void skateboardScamper_CameraUpdate(omObjData *obj);

void skateboardScamper_CameraMain(omObjData *obj);
void skateboardScamper_PlayerMain(omObjData *obj);
void skateboardScamper_ComMain(omObjData *obj);

// Starts the minigame.
void skateboardScamper_OvlEntry(void) {
    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(1);
    omCameraViewAdd(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    Hu3DBackClearSet(1);
    MgPhysicsInit();
    mgAirSpeedScaleDef = 1.0f;
    MgSpeedMax = 24.0f;
    MgSpeedSlow = 6.0f;
    MgSpeedWalk = 12.0f;
    MgSpeedRun = 18.0f;
    MgShadowTypeSet(1);
    MgStageObjSet(MgFloorObjNum);
    Hu3DAmbColScale = 0.5f;
    Hu3DMatColScale = 0.5f;
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 9, 0, -1, skateboardScamper_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform4Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform5Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform6Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform7Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform8Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform9Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, skateboardScamper_Platform10Init);
    Hu3DAmbColScale = 0.4f;
    Hu3DMatColScale = 0.4f;
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateboardScamper_Coin1Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateboardScamper_Coin2Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateboardScamper_Coin3Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateboardScamper_Coin4Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateboardScamper_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateboardScamper_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateboardScamper_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateboardScamper_Player4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, skateboardScamper_CameraUpdate), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DClipRatioSet(4);
    GMesPreload("\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x82\x66\x82\x6e\x82\x76\x82\x6b\x81\x49", 1); // "READYGOWL!" in full width letters (Shift-JIS)
    HmfLightColorSet(0, skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
    HmfLightDirSet(1, skateboardScamper_LightDirX, skateboardScamper_LightDirY, skateboardScamper_LightDirZ);
    HmfLightColorSet(1, 128, 64, 255);
}

// Sets the camera from its center, angle and distance.
void skateboardScamper_CameraUpdate(omObjData *obj) {
    Vec pos, at, up;
    f32 rotX = CRot.x;
    f32 rotY = CRot.y;

    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = 50.0f;
    omOutViewDataSingle.len = 20000.0f;
    omOutViewDataSingle.dist = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Leaves the game when the picture is dark.
void skateboardScamper_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet()) {
        skateboardScamper_CameraMain(obj);
    } else {
        omOvlReturnEx(1);
    }
}

// Messages, music and coins.
void skateboardScamper_MessageMain(omObjData *obj, u8 state, u32 time) {
    switch (state) {
    case 0:
        if (time == 0) {
            HuAudSeqVolSet(127);
            HuAudFXVolSetAll(127);
        }
        if (time == 80) {
            GMesCreate(GMES_MES_READY_GO);
        }
        break;
    case 1:
        break;
    case 2:
        if (_CheckFlag(FLAG_COASTER)) {
            if (time == 0) {
                if (skateboardScamper_Winner >= 0) {
                    gPlayers[skateboardScamper_Winner].coins_mg_bonus += 10;
                }
                GMesCreate(GMES_MES_FINISH_A);
            } else if ((GMesStatGet() == 0 || (GMesStatGet() & 2)) && time > 120) {
                MgPlayStatExitSet();
            }
        } else if (time == 0) {
            if (skateboardScamper_OutPlace == 0) {
                GMesCreate(GMES_MES_FINISH_A);
            } else {
                GMesCreate(GMES_MES_GOAL);
            }
        } else if (skateboardScamper_MessageStep == 0) {
            if (skateboardScamper_Winner >= 0) {
                if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                    gPlayers[skateboardScamper_Winner].coins_mg_bonus += 10;
                    GMesCreate(GMES_MES_WINNER, gPlayers[skateboardScamper_Winner].character);
                    PlayMusic(0x51);
                    skateboardScamper_MessageStep = 1;
                }
            } else if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(0x57);
                skateboardScamper_MessageStep = 1;
            }
        } else {
            if (skateboardScamper_MessageStep == 120) {
                MgPlayStatExitSet();
            }
            skateboardScamper_MessageStep++;
        }
        break;
    }
}

// Moves the camera along the course.
void skateboardScamper_CameraFollow(omObjData *obj) {
    f32 dist;

    skateboardScamper_CameraSpeed += 0.45f;
    if (skateboardScamper_CameraSpeed > 22.0f) {
        skateboardScamper_CameraSpeed = 22.0f;
    }
    Center.z -= skateboardScamper_CameraSpeed;
    if (Center.z < skateboardScamper_GhostZ - 2000.0f) {
        Center.z = skateboardScamper_GhostZ - 2000.0f;
    }
    if (Center.z < -9400.0f) {
        Center.z = -9400.0f;
    }
    dist = Center.z - 5300.0f;
    if (fabs(dist) < 500.0) {
        if (dist > 0.0f) {
            Center.y -= 5.0f;
        } else {
            Center.y += 5.0f;
        }
        return;
    }
    dist = Center.z - -600.0f;
    if (fabs(dist) < 500.0) {
        if (dist > 0.0f) {
            Center.y -= 5.0f;
        } else {
            Center.y += 5.0f;
        }
        return;
    }
    dist = Center.z - -2100.0f;
    if (fabs(dist) < 500.0) {
        if (dist > 0.0f) {
            Center.y -= 5.0f;
        } else {
            Center.y += 5.0f;
        }
        return;
    }
    if (Center.y > 200.0f) {
        Center.y = 200.0f;
    }
    if (Center.y < 200.0f) {
        Center.y = 200.0f;
    }
}

// Camera in the opening, the game and the end.
void skateboardScamper_CameraMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    skateboardScamper_CameraSpeedAdd += 0.2f;
    skateboardScamper_CameraMoveZ -= (Center.z - obj->trans.z) * (skateboardScamper_CameraPull / 800.0f);
    switch (mgPlayStat) {
    case 0:
        if (skateboardScamper_IntroTime > 20) {
            if (skateboardScamper_IntroTime > 50) {
                CRot.y -= CRot.y * 0.006;
                if (CRot.y < 135.0f) {
                    CRot.y = 135.0f;
                }
                Center.x -= 5.0f;
                if (Center.x < 0.0f) {
                    Center.x = 0.0f;
                }
                Center.y += Center.y * 0.05f;
                if (Center.y > 200.0f) {
                    Center.y = 200.0f;
                }
                CZoom += CZoom * 0.02f;
                if (CZoom > 2500.0f) {
                    CZoom = 2500.0f;
                }
            } else {
                Center.x += 10.0f;
                if (Center.x > 225.0f) {
                    Center.x = 225.0f;
                }
                Center.y += 2.0f;
                if (Center.y > 200.0f) {
                    Center.y = 200.0f;
                }
                CRot.y += CRot.y * 0.001;
                if (CRot.y < 135.0f) {
                    CRot.y = 135.0f;
                }
            }
        }
        break;
    case 1:
        CRot.y = Center.z / 150.0f + 90.0f;
        if (CRot.y > 135.0f) {
            CRot.y = 135.0f;
        }
        if (CRot.y < 40.0f) {
            CRot.y = 40.0f;
        }
        skateboardScamper_CameraFollow(obj);
        break;
    case 2:
        if (!_CheckFlag(FLAG_COASTER) && skateboardScamper_OutPlace != 0 && skateboardScamper_IsCameraStop == 0) {
            if (skateboardScamper_IsGhostGone != 0) {
                if (skateboardScamper_WinnerPos.x < 0.0f) {
                    Center.x += skateboardScamper_EndCameraStepX;
                    if (Center.x < skateboardScamper_WinnerPos.x) {
                        Center.x = skateboardScamper_WinnerPos.x;
                    }
                } else {
                    Center.x += skateboardScamper_EndCameraStepX;
                    if (Center.x > skateboardScamper_WinnerPos.x) {
                        Center.x = skateboardScamper_WinnerPos.x;
                    }
                }
                Center.z += skateboardScamper_EndCameraStepZ;
                if (Center.z <= skateboardScamper_WinnerPos.z) {
                    Center.z = skateboardScamper_WinnerPos.z;
                }
                CZoom -= skateboardScamper_EndCameraZoomStep;
                if (CZoom < 1600.0f) {
                    CZoom = 1600.0f;
                }
                CRot.y += skateboardScamper_EndCameraRotStepY;
                if (CRot.y > 45.0f) {
                    CRot.y = 45.0f;
                }
                CRot.x += skateboardScamper_EndCameraRotStepX;
                if (CRot.x > 350.0f) {
                    CRot.x = 350.0f;
                }
            } else {
                skateboardScamper_EndCameraStepX = skateboardScamper_WinnerPos.x / 30.0f;
                skateboardScamper_EndCameraStepZ = (skateboardScamper_WinnerPos.z - Center.z) / 30.0f;
                skateboardScamper_EndCameraZoomStep = (CZoom - 1400.0f) / 30.0f;
                skateboardScamper_EndCameraRotStepY = (45.0f - CRot.y) / 30.0f;
                skateboardScamper_EndCameraRotStepX = (350.0f - CRot.x) / 30.0f;
            }
        }
        break;
    }
}

// Whether a player has no rank yet.
s32 skateboardScamper_UnrankedCheck(s32 count, s32 player) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (skateboardScamper_Ranks[i] == player) {
            return 0;
        }
    }
    return 1;
}

// Rank of a player.
s32 skateboardScamper_RankGet(s32 player) {
    if (player == skateboardScamper_Ranks[0]) {
        return 0;
    }
    if (player == skateboardScamper_Ranks[1]) {
        return 1;
    }
    if (player == skateboardScamper_Ranks[2]) {
        return 2;
    }
    if (player == skateboardScamper_Ranks[3]) {
        return 3;
    }
    return 3;
}

// Sorts the players by how far they are.
void skateboardScamper_RankSet(void) {
    s32 i;
    s32 j;
    f32 min;
    f32 prev;
    omObjData *obj;
    MgPlayerData *work;

    skateboardScamper_Ranks[0] = skateboardScamper_Ranks[1] = skateboardScamper_Ranks[2] = skateboardScamper_Ranks[3] = -1;
    prev = -10000.0f;
    for (i = 0; i < 4; i++) {
        min = 10000.0f;
        for (j = 0; j < MgPlayerNum; j++) {
            obj = MgPlayerObjs[j];
            work = obj->data;
            if (obj->trans.z < min && obj->trans.z >= prev && skateboardScamper_UnrankedCheck(i, work->playerNo) == 1) {
                min = obj->trans.z;
                skateboardScamper_Ranks[i] = work->playerNo;
            }
        }
        prev = min;
    }
}

// The picture gets bright when a player reaches the goal.
void skateboardScamper_GoalLight(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0 && skateboardScamper_Winner >= 0) {
        Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelScaleSet(obj->model[3], skateboardScamper_GoalLight1Scale, 1.0f, 1.0f);
        Hu3DModelScaleSet(obj->model[2], skateboardScamper_GoalLight1Scale, 1.0f, 1.0f);
        Hu3DModelScaleSet(obj->model[4], skateboardScamper_GoalLight2Scale, 1.0f, 1.0f);
        skateboardScamper_LightRed += 3;
        skateboardScamper_LightGreen += 3;
        skateboardScamper_LightBlue += 3;
        if (skateboardScamper_LightRed > 224) {
            skateboardScamper_LightRed = 224;
        }
        if (skateboardScamper_LightGreen > 224) {
            skateboardScamper_LightGreen = 224;
        }
        if (skateboardScamper_LightBlue > 224) {
            skateboardScamper_LightBlue = 224;
        }
        HmfLightColorSet(0, skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
        skateboardScamper_GoalLight1Scale *= 0.97f;
        if (skateboardScamper_GoalLight1Scale < 0.3f) {
            skateboardScamper_GoalLight1Scale = 0.3f;
        }
        skateboardScamper_GoalLight2Scale += 0.03f;
        if (skateboardScamper_GoalLight2Scale > 1.0f) {
            skateboardScamper_GoalLight2Scale = 1.0f;
        }
    }
}

// Light on the players near the lamps.
void skateboardScamper_PlayerLightSet(void) {
    s32 i;
    s32 j;
    f32 dist;
    f32 light;
    Vec dir;
    omObjData *obj;

    if (skateboardScamper_Winner >= 0) {
        Hu3DModelLightColorSet(MgPlayerObjs[0]->model[0], skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
        Hu3DModelLightColorSet(MgPlayerObjs[1]->model[0], skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
        Hu3DModelLightColorSet(MgPlayerObjs[2]->model[0], skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
        Hu3DModelLightColorSet(MgPlayerObjs[3]->model[0], skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
        return;
    }
    for (i = 0; i < 4; i++) {
        obj = MgPlayerObjs[i];
        Hu3DModelLightColorSet(obj->model[0], 32, 32, 96);
        for (j = 0; j < 4; j++) {
            dist = obj->trans.z - skateboardScamper_LightZs[j];
            if (fabs(dist) < 800.0) {
                light = 220.0 - fabs(dist) / 5.0;
                Hu3DModelLightColorSet(obj->model[0], light - 16.0f, light - 16.0f, light + 32.0f);
                dir.x = -400.0f - obj->trans.x;
                dir.y = 600.0f;
                dir.z = -dist;
                HuVecNormalizeCheck(&dir);
                Hu3DModelLightDirSet(obj->model[0], dir.x, dir.y, dir.z);
                break;
            }
        }
    }
}

// The ghost that follows the players.
void skateboardScamper_GhostMove(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        if (mgPlayStat == 1) {
            skateboardScamper_GhostSpeed += 0.275f;
            if (skateboardScamper_GhostSpeed > 22.0f) {
                skateboardScamper_GhostSpeed = 22.0f;
            }
            skateboardScamper_GhostZ -= skateboardScamper_GhostSpeed;
            if (skateboardScamper_GhostZ < -9400.0f) {
                skateboardScamper_GhostZ = -9400.0f;
            }
        }
        skateboardScamper_GhostAngle = HuAngleWrap(skateboardScamper_GhostAngle + 5.0f);
        skateboardScamper_GhostY = sindf(skateboardScamper_GhostAngle) * 64.0f + 128.0f;
        if (skateboardScamper_GhostSoundTime++ > 180) {
            Hu3DMotionTimeSet(obj->model[5], 0.0f);
            HuAudFXPlay(0x29F);
            skateboardScamper_GhostSoundTime = 0;
        }
        Hu3DModelPosSet(obj->model[5], 0.0f, skateboardScamper_GhostY, skateboardScamper_GhostZ);
    }
}

// The ghost breaks out in the opening.
s32 skateboardScamper_GhostIntro(omObjData *obj, u32 time) {
    f32 step;

    if (omPauseChk() + omAllPauseF != 0) {
        return 0;
    }
    if (time > 100) {
        if (skateboardScamper_IntroGhostTime < 10) {
            if (skateboardScamper_IntroGhostTime == 0) {
                HuAudFXPlay(0x2A8);
            }
            skateboardScamper_GhostZ -= 20.0f;
            if (skateboardScamper_GhostZ < 8900.0f) {
                skateboardScamper_GhostZ = 8900.0f;
            }
            skateboardScamper_GhostY *= 0.8f;
            if (skateboardScamper_GhostY < 128.0f) {
                skateboardScamper_GhostY = 128.0f;
            }
            skateboardScamper_GhostScaleX *= 1.4f;
            if (skateboardScamper_GhostScaleX > 1.2f) {
                skateboardScamper_GhostScaleX = 1.2f;
            }
            skateboardScamper_GhostScaleY *= 1.2f;
            if (skateboardScamper_GhostScaleY > 1.2f) {
                skateboardScamper_GhostScaleY = 1.2f;
            }
        } else if (skateboardScamper_IntroGhostTime < 15) {
            step = (skateboardScamper_IntroGhostTime - 10.0f) * 2.0f;
            skateboardScamper_GhostScaleY = skateboardScamper_GhostScaleX = 1.2f - step * 0.03f;
        } else if (skateboardScamper_IntroGhostTime < 20) {
            step = (skateboardScamper_IntroGhostTime - 15.0f) * 2.0f;
            skateboardScamper_GhostScaleY = skateboardScamper_GhostScaleX = step * 0.015f + 0.9f;
        } else if (skateboardScamper_IntroGhostTime < 24) {
            step = (skateboardScamper_IntroGhostTime - 20.0f) * 2.0f;
            skateboardScamper_GhostScaleY = skateboardScamper_GhostScaleX = 1.05f - step * 0.01f;
        } else if (skateboardScamper_IntroGhostTime < 27) {
            step = (skateboardScamper_IntroGhostTime - 24.0f) * 2.0f;
            skateboardScamper_GhostScaleY = skateboardScamper_GhostScaleX = step * 0.01f + 0.97f;
        } else if (skateboardScamper_IntroGhostTime > 30) {
            skateboardScamper_GhostMove(obj);
            skateboardScamper_GhostScaleX = skateboardScamper_GhostScaleY = 1.0f;
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                return 1;
            }
        }
        Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
        skateboardScamper_LightRed -= 10;
        skateboardScamper_LightGreen -= 10;
        skateboardScamper_LightBlue -= 10;
        if (skateboardScamper_LightRed < 72) {
            skateboardScamper_LightRed = 72;
        }
        if (skateboardScamper_LightGreen < 72) {
            skateboardScamper_LightGreen = 72;
        }
        if (skateboardScamper_LightBlue < 104) {
            skateboardScamper_LightBlue = 104;
        }
        HmfLightColorSet(0, skateboardScamper_LightRed, skateboardScamper_LightGreen, skateboardScamper_LightBlue);
        skateboardScamper_LightDirX += 4;
        skateboardScamper_LightDirY += 4;
        skateboardScamper_LightDirZ -= 4;
        if (skateboardScamper_LightDirX > 53) {
            skateboardScamper_LightDirX = 53;
        }
        if (skateboardScamper_LightDirY > 106) {
            skateboardScamper_LightDirY = 106;
        }
        if (skateboardScamper_LightDirZ < 13) {
            skateboardScamper_LightDirZ = 13;
        }
        HmfLightDirSet(1, skateboardScamper_LightDirX, skateboardScamper_LightDirY, skateboardScamper_LightDirZ);
        Hu3DModelScaleSet(obj->model[5], skateboardScamper_GhostScaleY, skateboardScamper_GhostScaleY, skateboardScamper_GhostScaleX);
        Hu3DModelPosSet(obj->model[5], 0.0f, skateboardScamper_GhostY, skateboardScamper_GhostZ);
        skateboardScamper_IntroGhostTime++;
        if (skateboardScamper_DoorFallSpeed == 1000.0f) {
            skateboardScamper_DoorFallSpeed = -MgJumpSpeed * 0.6f;
            Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    } else {
        if (time % 10 == 0) {
            omVibrate(0, 2, 3, 10);
            omVibrate(1, 2, 3, 10);
            omVibrate(2, 2, 3, 10);
            omVibrate(3, 2, 3, 10);
        }
        skateboardScamper_DoorRot += skateboardScamper_DoorRotStep;
        if (skateboardScamper_DoorRot >= 3.0f) {
            skateboardScamper_DoorRotStep = -1.5f;
        }
        if (skateboardScamper_DoorRot <= -3.0f) {
            skateboardScamper_DoorRotStep = 1.5f;
        }
        skateboardScamper_DoorScale += skateboardScamper_DoorScaleStep;
        if (skateboardScamper_DoorScale >= 1.06f) {
            skateboardScamper_DoorScaleStep = -0.03f;
        }
        if (skateboardScamper_DoorScale <= 0.94f) {
            skateboardScamper_DoorScaleStep = 0.03f;
        }
        Hu3DModelScaleSet(obj->model[7], skateboardScamper_DoorScale, skateboardScamper_DoorScale, 1.0f);
        Hu3DModelRotSet(obj->model[7], 0.0f, 0.0f, skateboardScamper_DoorRot);
        Hu3DModelPosSet(obj->model[7], 0.0f, skateboardScamper_DoorY, 0.0f);
        Hu3DModelPosSet(obj->model[5], 0.0f, skateboardScamper_GhostY + skateboardScamper_DoorY, skateboardScamper_GhostZ);
    }
    return 0;
}

// The door falls down in the opening.
void skateboardScamper_DoorFall(omObjData *obj) {
    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    if (skateboardScamper_DoorFallSpeed == 1000.0f) {
        if (skateboardScamper_DoorY > 10.0f) {
            skateboardScamper_DoorShakeSpeed = -2.0f;
        }
        if (skateboardScamper_DoorY < -10.0f) {
            skateboardScamper_DoorShakeSpeed = 2.0f;
        }
        return;
    }
    if (skateboardScamper_DoorFallSpeed > MgFallTimeMax) {
        skateboardScamper_DoorFallSpeed = MgFallTimeMax;
    }
    skateboardScamper_DoorY += skateboardScamper_DoorFallSpeed * skateboardScamper_DoorFallSpeed * (skateboardScamper_DoorFallSpeed >= 0.0f ? -35.0f : 35.0f);
    skateboardScamper_DoorFallSpeed += MgGravity * 0.8f;
    if (skateboardScamper_DoorY < -200.0f) {
        if (skateboardScamper_DoorBounceNum < 2) {
            skateboardScamper_DoorFallSpeed = -skateboardScamper_DoorFallSpeed * 0.6f;
            skateboardScamper_DoorBounceNum++;
        } else {
            skateboardScamper_DoorFallSpeed = 0.0f;
        }
        skateboardScamper_DoorY = -200.0f;
    }
    Hu3DModelPosSet(obj->model[8], 0.0f, skateboardScamper_DoorY, 0.0f);
}

// The ghost at the end; it shrinks when somebody reached the goal.
void skateboardScamper_GhostEnd(omObjData *obj, s32 time) {
    f32 scale;
    f32 length;

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    if (skateboardScamper_Winner < 0) {
        scale = sindf(skateboardScamper_GhostEndAngle) * 0.1f + 1.0f;
        skateboardScamper_GhostEndAngle += 10.0f;
        Hu3DModelScaleSet(obj->model[5], scale, scale, scale);
        length = Hu3DModelMotionMaxTimeGet(obj->model[5]);
        if (length / 2.0f < Hu3DMotionTimeGet(obj->model[5])) {
            scale = 0.0f;
        } else {
            scale = sindf(skateboardScamper_GhostEndAngle * 4.0f) * 2.0f;
        }
        skateboardScamper_GhostEndFrame += 2.0f;
        if (skateboardScamper_GhostEndFrame > length) {
            skateboardScamper_GhostEndFrame = 0.0f;
        }
        Hu3DMotionTimeSet(obj->model[5], scale + skateboardScamper_GhostEndFrame);
    } else {
        if (time == 0) {
            HuAudFXPlay(0x2A0);
        }
        scale = sindf(skateboardScamper_GhostEndAngle) * 0.15f + 1.0f - skateboardScamper_GhostEndShrink;
        skateboardScamper_GhostEndAngle += 30.0f;
        skateboardScamper_GhostEndShrink += 0.02f;
        if (scale < 0.0f) {
            scale = 0.0f;
            skateboardScamper_IsGhostGone = 1;
        }
        if (skateboardScamper_GhostEndAngle > 720.0f) {
            skateboardScamper_GhostEndAngle = 720.0f;
        }
        Hu3DModelScaleSet(obj->model[5], scale, scale, scale);
        skateboardScamper_GhostSpeed -= 0.8f;
        if (skateboardScamper_GhostSpeed < 0.0f) {
            skateboardScamper_GhostSpeed = 0.0f;
        }
        skateboardScamper_GhostZ -= skateboardScamper_GhostSpeed;
        if (skateboardScamper_GhostZ < -9400.0f) {
            skateboardScamper_GhostZ = -9400.0f;
        }
    }
    Hu3DModelPosSet(obj->model[5], 0.0f, skateboardScamper_GhostY, skateboardScamper_GhostZ);
    skateboardScamper_GhostEndTime += 2;
}

// Opening, game and end.
void skateboardScamper_GameMain(omObjData *obj) {
    s32 i;
    omObjData *player;

    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (WipeStatGet()) {
            return;
        }
        if (skateboardScamper_GhostIntro(obj, skateboardScamper_IntroTime)) {
            MgPlayStatGameSet();
        }
        if (skateboardScamper_IntroTime == 5) {
            PlayMusic(0x27);
        }
        skateboardScamper_DoorFall(obj);
        skateboardScamper_MessageMain(obj, mgPlayStat, skateboardScamper_IntroTime);
        if (omPauseChk() + omAllPauseF == 0) {
            skateboardScamper_IntroTime++;
        }
        break;
    case 1:
        skateboardScamper_MessageMain(obj, mgPlayStat, skateboardScamper_StartTime);
        skateboardScamper_DoorFall(obj);
        if (skateboardScamper_PlayerPlace[0] != 0 && skateboardScamper_PlayerPlace[1] != 0 && skateboardScamper_PlayerPlace[2] != 0 && skateboardScamper_PlayerPlace[3] != 0) {
            MgPlayStatFinishSet();
        }
        if (_CheckFlag(FLAG_COASTER) && skateboardScamper_PlayerPlace[0] != 0) {
            MgPlayStatFinishSet();
            skateboardScamper_IsCameraStop = 1;
        }
        if (skateboardScamper_IsWinnerChecked == 0 && skateboardScamper_Winner >= 0 && skateboardScamper_GoalPlace != 0) {
            for (i = 0; i < MgPlayerNum; i++) {
                player = MgPlayerObjs[i];
                if (skateboardScamper_WinnerPos.z > player->trans.z) {
                    skateboardScamper_Winner = i;
                    skateboardScamper_WinnerPos.x = player->trans.x;
                    skateboardScamper_WinnerPos.y = player->trans.y;
                    skateboardScamper_WinnerPos.z = player->trans.z;
                }
            }
            skateboardScamper_IsWinnerChecked = 1;
            MgPlayStatFinishSet();
        }
        skateboardScamper_RankSet();
        skateboardScamper_GhostMove(obj);
        if (omPauseChk() + omAllPauseF == 0) {
            break;
        }
        /* fallthrough */
    case 2:
        if (skateboardScamper_FinishTime == 0) {
            Hu3DClipRatioSet(5);
            HuAudSeqFadeOut(40);
        }
        skateboardScamper_GoalLight(obj);
        skateboardScamper_MessageMain(obj, mgPlayStat, skateboardScamper_FinishTime);
        skateboardScamper_GhostEnd(obj, skateboardScamper_FinishTime);
        if (omPauseChk() + omAllPauseF == 0) {
            skateboardScamper_FinishTime += 2;
        }
        if (skateboardScamper_FinishTime > 450) {
            skateboardScamper_FinishTime = 450;
        }
        break;
    case 3:
        InitFadeOut(0, 20);
        obj->func = skateboardScamper_ExitAfterFade;
        skateboardScamper_MessageMain(obj, mgPlayStat, skateboardScamper_FinishTime);
        skateboardScamper_ExitTime += 2;
        break;
    }
    skateboardScamper_CameraMain(obj);
    skateboardScamper_PlayerLightSet();
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = skateboardScamper_ExitAfterFade;
    }
}

// Makes the stage.
void skateboardScamper_StageInit(omObjData *obj) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x3F0000, 0x2008D);
    obj->model[1] = ModelRead(0x3F0003, 0x200A9);
    obj->model[2] = ModelRead(0x3F0008, 0x20889);
    obj->model[3] = ModelRead(0x3F0007, 0x20889);
    obj->model[4] = ModelRead(0x3F0009, 0x2088D);
    obj->model[5] = ModelRead(0x3F000A, 0x88D);
    obj->model[7] = ModelRead(0x3F0004, 0x20889);
    obj->model[8] = ModelRead(0x3F0005, 0x2088D);
    obj->model[6] = ModelRead(0x3F0006, 0x889);
    Hu3DModelPosSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[5], 0.0f, skateboardScamper_GhostY, 9110.0f);
    Hu3DModelPosSet(obj->model[2], -250.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], 250.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[6], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[4], 0.0f, 1.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[5], 0.3f, 0.3f, 0.05f);
    Hu3DMotionAttrChange(obj->model[6], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = skateboardScamper_GameMain;
    work->type = 1;
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 15.0f);
    MgObjNoBounceSet(obj);
    work->no = 0;
    InitFadeIn(0, 16);
    Center.x = -225.0f;
    Center.y = 5.0f;
    Center.z = 8700.0f;
    CRot.x = 340.0f;
    CRot.y = 150.0f;
    CRot.z = 0.0f;
    CZoom = 1000.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    ModelRead3(0x3F000C, 0x2028D);
}

// A part of the course that moves up and down by 100.
void skateboardScamper_LowPlatformMain(omObjData *obj) {
    MgObjWork *work = obj->data;
    s32 index;
    s32 i;

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    index = work->no;
    if (obj->trans.z < skateboardScamper_GhostZ - 1400.0f) {
        return;
    }
    skateboardScamper_PlatformY[index] += skateboardScamper_PlatformSpeed[index];
    if (skateboardScamper_PlatformY[index] > 0.0f) {
        skateboardScamper_PlatformY[index] = 0.0f;
        skateboardScamper_PlatformSpeed[index] = -skateboardScamper_PlatformSpeed[index];
    }
    if (skateboardScamper_PlatformY[index] < -100.0f) {
        skateboardScamper_PlatformSpeed[index] = -skateboardScamper_PlatformSpeed[index];
    }
    obj->trans.y = skateboardScamper_PlatformY[index];
    if (obj->trans.z > skateboardScamper_GhostZ + 500.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = NULL;
        for (i = 0; i < MgPlayerNum; i++) {
            MgPlayerHitFlagSet(MgPlayerObjs[i], work->no, 1);
        }
    }
}

// A part of the course that moves up and down by 150.
void skateboardScamper_HighPlatformMain(omObjData *obj) {
    MgObjWork *work = obj->data;
    s32 index;
    s32 i;

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    index = work->no;
    if (obj->trans.z < skateboardScamper_GhostZ - 1400.0f) {
        return;
    }
    skateboardScamper_PlatformY[index] += skateboardScamper_PlatformSpeed[index];
    if (skateboardScamper_PlatformY[index] > 0.0f) {
        skateboardScamper_PlatformY[index] = 0.0f;
        skateboardScamper_PlatformSpeed[index] = -skateboardScamper_PlatformSpeed[index];
    }
    if (skateboardScamper_PlatformY[index] < -150.0f) {
        skateboardScamper_PlatformSpeed[index] = -skateboardScamper_PlatformSpeed[index];
    }
    obj->trans.y = skateboardScamper_PlatformY[index];
    if (obj->trans.z > skateboardScamper_GhostZ + 500.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = NULL;
        for (i = 0; i < MgPlayerNum; i++) {
            MgPlayerHitFlagSet(MgPlayerObjs[i], work->no, 1);
        }
    }
}

// Makes a part of the course that moves by 100.
void skateboardScamper_LowPlatformInit(omObjData *obj) {
    MgObjWork *work;

    if (skateboardScamper_LowPlatformModel == -1) {
        skateboardScamper_LowPlatformModel = obj->model[0] = ModelRead(0x3F0001, 0x20889);
    } else {
        obj->model[0] = Hu3DModelLink(skateboardScamper_LowPlatformModel);
    }
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = skateboardScamper_LowPlatformMain;
    work->type = 1;
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 15.0f);
    MgObjNoBounceSet(obj);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Makes a part of the course that moves by 150.
void skateboardScamper_HighPlatformInit(omObjData *obj) {
    MgObjWork *work;

    if (skateboardScamper_HighPlatformModel == -1) {
        skateboardScamper_HighPlatformModel = obj->model[0] = ModelRead(0x3F0002, 0x20889);
    } else {
        obj->model[0] = Hu3DModelLink(skateboardScamper_HighPlatformModel);
    }
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = skateboardScamper_HighPlatformMain;
    work->type = 1;
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 15.0f);
    MgObjNoBounceSet(obj);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Makes the first moving part.
void skateboardScamper_Platform1Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 1;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 6700.0f;
}

// Makes the second moving part.
void skateboardScamper_Platform2Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_HighPlatformInit(obj);
    work = obj->data;
    work->no = 2;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 3600.0f;
}

// Makes the third moving part.
void skateboardScamper_Platform3Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 3;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 2900.0f;
}

// Makes the fourth moving part.
void skateboardScamper_Platform4Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_HighPlatformInit(obj);
    work = obj->data;
    work->no = 4;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -3200.0f;
}

// Makes the fifth moving part.
void skateboardScamper_Platform5Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 5;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -4200.0f;
}

// Makes the sixth moving part.
void skateboardScamper_Platform6Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 6;
    obj->trans.x = 0.0f;
    obj->trans.y = -100.0f;
    obj->trans.z = -4400.0f;
}

// Makes the seventh moving part.
void skateboardScamper_Platform7Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 7;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -4600.0f;
}

// Makes the eighth moving part.
void skateboardScamper_Platform8Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 8;
    obj->trans.x = 0.0f;
    obj->trans.y = -100.0f;
    obj->trans.z = -4800.0f;
}

// Makes the ninth moving part.
void skateboardScamper_Platform9Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_LowPlatformInit(obj);
    work = obj->data;
    work->no = 9;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -5700.0f;
}

// Makes the tenth moving part.
void skateboardScamper_Platform10Init(omObjData *obj) {
    MgObjWork *work;

    skateboardScamper_HighPlatformInit(obj);
    work = obj->data;
    work->no = 10;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -6400.0f;
}

// Places the shadow of a player.
s32 skateboardScamper_ShadowSet(omObjData *obj, f32 *x, f32 *y, f32 *z, f32 *floorY, Vec *normal) {
    f32 height = *floorY;
    f32 scale;

    if (height != -65536.0f) {
        if (y != floorY) {
            Hu3DModelPosSet(obj->model[1], *x, height + 10.0f, *z);
            height = *y - height;
            if (height > 200.0f) {
                scale = 0.6f;
            } else {
                scale = 1.0 - fabs(height) / 500.0;
            }
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
        } else {
            if (MgShadowType == 1) {
                height += 2.0f;
            }
            Hu3DModelPosSet(obj->model[1], *x, height, *z);
        }
        Hu3DShadowConform(obj->model[1], normal);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    } else {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    return 1;
}

// Tilts a player like the ground.
void skateboardScamper_PlayerTiltUpdate(omObjData *obj, Vec *normal) {
    MgPlayerData *work = obj->data;
    f32 rotX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 rotZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 curX = work->tiltX;
    f32 curZ = work->tiltZ;

    if (curX < rotX) {
        work->tiltX += 6.0f;
        if (work->tiltX > rotX) {
            work->tiltX = rotX;
        }
    } else if (curX > rotX) {
        work->tiltX -= 6.0f;
        if (work->tiltX < rotX) {
            work->tiltX = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tiltZ += 6.0f;
        if (work->tiltZ > rotZ) {
            work->tiltZ = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tiltZ -= 6.0f;
        if (work->tiltZ < rotZ) {
            work->tiltZ = rotZ;
        }
    }
    obj->rot.x = work->tiltX;
    obj->rot.z = work->tiltZ;
}

// Keeps a player from getting too far ahead.
f32 skateboardScamper_PlayerLimitZ(f32 z) {
    if (z < -7400.0f) {
        return z;
    }
    if (!(z < skateboardScamper_GhostZ - 800.0f)) {
        return z;
    }
    return skateboardScamper_GhostZ - 800.0f;
}

// Moves a player on the ground and gives the height of the ground.
f32 skateboardScamper_PlayerFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    MgObjWork *standing;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal = NULL;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 rate;
    f32 power;
    s16 model;

    work->floorNo = work->hitObjNo = -1;
    if (fabs(work->slopeX) > 1.0) {
        MgFloorPushX += work->slopeX;
    }
    if (fabs(work->slopeZ) > 1.0) {
        MgFloorPushZ += work->slopeZ;
    }
    ceiling = -65536.0f;
    top = -65536.0f;
    speed = work->speed;
    rate = work->speedScale;
    if (work->stateFlags & 6) {
        power = speed * 0.6f * rate;
    } else {
        power = speed * rate;
    }
    nx = x + sindf(angle) * power;
    nz = skateboardScamper_PlayerLimitZ(z + cosdf(angle) * power);
    pos[0] = nx + MgFloorPushX;
    pos[1] = y;
    pos[2] = skateboardScamper_PlayerLimitZ(nz + MgFloorPushZ);
    pos[3] = work->radius;
    MgPlayerWallCheck(obj, pos, 0.0f);
    if (!(work->hitFlags[MgStageObjNo] & 1)) {
        floor = MgFloorObjs[MgStageObjNo]->data;
        if (floor->flags & 0x1A) {
            if (MgPlayerAreaCheck((Vec *)pos, floor) == 1) {
                height = floor->topY;
                if (height > top && height < y + 150.0f) {
                    top = height;
                    index = MgStageObjNo;
                    if (top > ceiling && ceiling < y + 35.0f) {
                        ceiling = top;
                        faceNormal.x = 0.0f;
                        faceNormal.y = 1.0f;
                        faceNormal.z = 0.0f;
                        normal = &faceNormal;
                    }
                }
            }
        } else {
            model = MgFloorObjs[MgStageObjNo]->model[0];
            verts = HmfModelData[model].hmf->srcVtx;
            Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
            face = Hu3DGridHitListNext(&MgHitList);
            while (face != NULL) {
                height = HuFaceHeightGet(nx, y, nz, verts, face);
                if (height > top) {
                    top = height;
                    index = MgStageObjNo;
                }
                if (height > ceiling && ceiling < y + 35.0f) {
                    ceiling = height;
                    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                    normal = &faceNormal;
                }
                face = Hu3DGridHitListNext(&MgHitList);
            }
            if (top == -65536.0f) {
                top = -65536.0f;
            }
        }
    }
    height = MgFloorHeightGet(obj, nx + MgFloorPushX, y, nz + MgFloorPushZ, &wallNormal);
    if (height > top && height < y + 35.0f) {
        index = MgFloorNoCur;
        top = height;
    } else {
        if (height < y + 150.0f && height > y + 35.0f) {
            top = 65536.0f;
        }
        work->floorNo = -1;
    }
    if (height > ceiling && height < y + 35.0f) {
        ceiling = height;
        normal = &wallNormal;
    }
    if (top > y - 35.0f && top < y + 35.0f) {
        if (index != -1) {
            work->floorNo = index;
        }
        y = top;
        work->velY = 1000.0f;
    } else {
        MgPlayerMotionForce(obj, 6);
        work->velY = -MgJumpSpeed * 0.1f;
        work->floorNo = -1;
        return 65536.0f;
    }
    if (obj->model[1] != 0) {
        if (ceiling != -65536.0f) {
            Hu3DModelPosSet(obj->model[1], nx, ceiling, nz);
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    if (work->floorNo >= 0) {
        standing = MgFloorObjs[work->floorNo]->data;
        work->slopeX = normal->x * standing->tiltScale;
        work->slopeY = normal->y;
        work->slopeZ = normal->z * standing->tiltScale;
        skateboardScamper_PlayerTiltUpdate(obj, normal);
    } else {
        work->slopeX = work->slopeY = work->slopeZ = 0.0f;
        work->tiltX = work->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Adds speed, more for the players who are behind.
void skateboardScamper_PlayerAccelerate(MgPlayerData *work, f32 speed) {
    speed *= skateboardScamper_RankAccels[skateboardScamper_RankGet(work->playerNo)];
    work->speed += speed;
}

// Whether a player jumps.
s32 skateboardScamper_JumpPressCheck(u16 buttons, f32 z) {
    return (buttons & A_BUTTON) && z > -9000.0f;
}

// Moves a player on a skateboard.
void skateboardScamper_PlayerMove(omObjData *obj) {
    MgPlayerData *player = obj->data;
    s8 pad = player->padNo;
    f32 speed = 0.0f;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    s16 model;
    u16 buttons;
    s32 flags;
    s32 idle;
    s32 frame;
    f32 rotX;
    f32 boardY;
    f32 newY;

    MgPlayerPosSave(obj);
    model = obj->model[0];
    rotX = obj->rot.x;
    boardY = obj->trans.y;
    MgFloorPushX = MgFloorPushZ = 0.0f;
    mgBlinkHoldCnt = 0;
    player->wallNo = -1;
    if (mgPlayStat == 1 && pad >= 0 && skateboardScamper_PlayerPlace[player->playerNo] == 0 && !(player->stateFlags & 6)) {
        buttons = HuPadBtnDown[pad];
    } else {
        buttons = 0;
    }
    flags = MgPlayerStateGet(obj);
    if (flags & 1) {
        idle = 1;
        if (player->velY == VEL_Y_GROUNDED) {
            if (skateboardScamper_PlayerFloorStandCheck(obj, player->angle, x, y, z) != 65536.0f) {
                if (skateboardScamper_JumpPressCheck(buttons, z)) {
                    if (MgPlayerMotionSet(obj, 6) == 1) {
                        player->velY = -MgJumpSpeed;
                        MgPlayerSePlay2(player, 3);
                        idle = 0;
                    }
                }
            }
        } else {
            f32 velY = player->velY;

            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + FALL_STEP(player, velY);
            player->velY += MgGravity;
            if (MgPlayerMotionSet(obj, 6) == 1) {
                MgPlayerSePlay2(player, 3);
                idle = 0;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                MgPlayerMotionSet(obj, 0);
                MgPlayerSePlay2(player, 4);
            }
        }
        if (idle == 1) {
            MgPlayerMotionSet(obj, 0);
        }
        boardY = y;
    } else if (flags & 0x18C18) {
        f32 velY = player->velY;

        if (velY == VEL_Y_GROUNDED) {
            newY = skateboardScamper_PlayerFloorStandCheck(obj, player->angle, x, y, z);
            if (newY != 65536.0f) {
                y = newY;
                if (flags & 0x10000) {
                    if (skateboardScamper_JumpPressCheck(buttons, z)) {
                        MgPlayerMotionSet(obj, 6);
                        player->velY = -MgJumpSpeed;
                        skateboardScamper_BoardTilts[player->playerNo] = 0.0f;
                        MgPlayerSePlay2(player, 3);
                    }
                    if (skateboardScamper_BoardTilts[player->playerNo] != 0.0f) {
                        skateboardScamper_BoardTilts[player->playerNo] *= 0.7f;
                    }
                } else if (player->speed == MgSpeedStop) {
                    MgPlayerMotionSet(obj, 0);
                } else {
                    SPEED_TO_REST(player, MgFriction * 2.0f);
                }
            }
        } else {
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + FALL_STEP(player, velY);
            player->velY += MgGravity;
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                MgPlayerMotionSet(obj, 0);
                MgPlayerSePlay2(player, 4);
            }
        }
        boardY = y;
    } else if (flags & 0x20) {
        f32 velY;

        if (Hu3DMotionShiftTimeGet(model) == -1.0f) {
            Hu3DMotionTimeGet(model); // the result is not used
        }
        velY = player->velY;
        if (velY > MgFallTimeMax) {
            velY = MgFallTimeMax;
        }
        newY = y + FALL_STEP(player, velY);
        player->velY += MgGravity;
        skateboardScamper_BoardTilts[player->playerNo] += 3.5f;
        if (skateboardScamper_BoardTilts[player->playerNo] > 45.0f) {
            skateboardScamper_BoardTilts[player->playerNo] = 45.0f;
        }
        rotX = skateboardScamper_BoardTilts[player->playerNo];
        player->speed += -0.1f;
        if (player->speed < MgSpeedStop) {
            player->speed = MgSpeedStop;
        }
        y = MgFloorFallCheck(obj, x, newY, z, y);
        if (player->velY == VEL_Y_GROUNDED) {
            MgPlayerMotionSet(obj, 0x15);
            MgPlayerSePlay2(player, 4);
            if (MgFloorPushZ < 0.0f) {
                MgFloorPushZ = 0.0f;
            }
        } else if (MgFloorPushZ > 0.0f) {
            if (y > 350.0f) {
                MgPlayerMotionSet(obj, 0x1F);
                player->speed = MgSpeedRun;
                player->velY = -MgJumpSpeed * 0.8;
            }
        }
        boardY = y;
    } else if (flags & 6) {
        if ((buttons & B_BUTTON) && MgPlayerMotionSet(obj, 1) == 1) {
            player->speed += skateboardScamper_RankSpeeds[skateboardScamper_RankGet(player->playerNo)];
            CharFXPlayPlayer(0x2A2, player->playerNo);
        }
        if ((flags & 4) && (mgPlayStat == 1 || z > -9400.0f)) {
            frame = Hu3DMotionShiftTimeGet(model);
            if (frame == -1) {
                frame = Hu3DMotionTimeGet(model);
            }
            if (frame < 27) {
                skateboardScamper_PlayerAccelerate(player, frame / 11.0f);
            }
        }
        if (mgPlayStat == 1 || z > -9400.0f) {
            switch (skateboardScamper_RankGet(player->playerNo)) {
            case 0:
                player->speed += -0.45f;
                break;
            case 1:
                player->speed += -0.4f;
                break;
            case 2:
                player->speed += -0.35f;
                break;
            case 3:
                player->speed += -0.3f;
                break;
            }
        } else {
            player->speed += -2.0f;
        }
        if (player->speed > MgSpeedMax) {
            player->speed = MgSpeedMax;
        }
        if (player->speed < MgSpeedStop) {
            player->speed = MgSpeedStop;
        }
        skateboardScamper_BoardTilts[player->playerNo] = 0.0f;
        newY = skateboardScamper_PlayerFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != 65536.0f) {
            y = newY;
            if (!(MgPlayerStateGet(obj) & 0xC00) && skateboardScamper_JumpPressCheck(buttons, z)) {
                MgPlayerMotionForce(obj, 6);
                player->velY = -MgJumpSpeed;
                MgPlayerSePlay2(player, 3);
            }
        }
        boardY = y;
    } else if (flags & 0x1000) {
        f32 velY;

        player->speed += -player->speed * 0.15f;
        if (player->speed < MgSpeedStop) {
            player->speed = MgSpeedStop;
        }
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        velY = player->velY;
        if (velY == VEL_Y_GROUNDED) {
            newY = skateboardScamper_PlayerFloorStandCheck(obj, player->angle, x, y, z);
            if (newY != 65536.0f) {
                y = newY + 20.0f;
                boardY = newY;
            }
        } else {
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + FALL_STEP(player, velY);
            player->velY += MgGravity;
            boardY = MgFloorFallCheck(obj, x, newY, z, y) + 20.0f;
            y = boardY;
            if (player->velY == VEL_Y_GROUNDED) {
                player->motionChangeF = 0;
            }
        }
    }
    speed = player->speed;
    if (player->stateFlags & 6) {
        speed *= 0.6f;
    }
    z = skateboardScamper_PlayerLimitZ(z + (cosdf(player->angle) * speed + MgFloorPushZ));
    if (z > skateboardScamper_GhostZ - 150.0f && mgPlayStat == 1 && skateboardScamper_PlayerPlace[player->playerNo] == 0) {
        MgPlayerMotionForce(obj, 0xE);
        skateboardScamper_PlayerPlace[player->playerNo] = skateboardScamper_OutPlace--;
        HuAudFXPlayPlayerChecked(0x29E, player->playerNo);
        if (!_CheckFlag(FLAG_COASTER) || player->playerNo != 0) {
            CharFXPlayPlayer(0x111, player->playerNo);
        }
        omVibrate(player->playerNo, 10, 0, 10);
    }
    if (z < -9400.0f) {
        if (skateboardScamper_GoalPlace == 0) {
            skateboardScamper_Winner = player->playerNo;
        }
        if (skateboardScamper_PlayerPlace[player->playerNo] == 0) {
            skateboardScamper_PlayerPlace[player->playerNo] = skateboardScamper_GoalPlace++;
        }
        if (skateboardScamper_Winner == player->playerNo) {
            skateboardScamper_WinnerPos.x = x;
            skateboardScamper_WinnerPos.y = y;
            skateboardScamper_WinnerPos.z = z;
        }
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, player->angle, 0.0f);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[9], obj->trans.x, boardY, obj->trans.z);
    Hu3DModelRotSet(obj->model[9], rotX, obj->rot.y, obj->rot.z);
    HuMtxRotXYZF(HmfModelData[obj->model[9]].mtx, 0.0f, player->angle, 0.0f);
    MgPlayerMotionUpdate(obj);
}

const char skateboardScamper_BoardTexName5[] = "m159_05_DEF";
const char skateboardScamper_BoardTexName4[] = "m159_04_DEF";
const char skateboardScamper_BoardTexName3[] = "m159_03_DEF";
const char skateboardScamper_BoardTexName2[] = "m159_02_DEF";
const char skateboardScamper_BoardTexName1[] = "m159_01_DEF";
const char skateboardScamper_BoardTexName0[] = "m159_00_DEF";

// Makes a player.
void skateboardScamper_PlayerInit(omObjData *obj, u32 dir, s32 file, s32 playFile, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *work;
    s32 attr = 0x20A89;
    s32 shadowAttr = 0xA99;
    s32 motion1;
    s32 motion2;
    s32 color;

    MgPlayerCreate(obj, dir, playFile, player, attr, shadowAttr);
    MgPlayerTexAnimLoad(obj, obj->model[0], 2);
    work = obj->data;
    obj->model[9] = ModelRead3(0x3F000B, 0xA89);
    motion1 = rand8() < 128 ? 0x4F : 0x4E;
    motion2 = rand8() >= 128 ? 0x55 : 0x56;
    MgPlayerMotionRegisterData(obj, 0, dir | 0x1D, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x1E, 2, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 0x1F, 1, 0x18);
    MgPlayerMotionRegisterChrData(obj, 0xD, dir | motion1, 1, 0x78, 1);
    MgPlayerMotionRegisterChrData(obj, 0xE, dir | motion2, 1, 0x78, 2);
    MgPlayerMotionRegisterData(obj, 0x1F, dir | 0x30, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x35, 0, 0);
    skateboardScamper_WinMotions[player] = dir | motion1;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->func = skateboardScamper_PlayerMain;
    work->airSpeedScale = 0.7f;
    work->angle = 180.0f;
    switch (dir >> 16) {
    case 2:
        color = 0;
        break;
    case 3:
        color = 1;
        break;
    case 7:
        color = 2;
        break;
    case 4:
        color = 3;
        break;
    case 5:
        color = 4;
        break;
    case 6:
    default:
        color = 5;
        break;
    }
    Hu3DModelTexReplace(obj->model[9], skateboardScamper_BoardTexNames[0], skateboardScamper_BoardTexNames[color]);
    Hu3DModelRemakeStatic(obj->model[9]);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
    MgPlayerHitFlagSet(obj, 7, 2);
    MgPlayerHitFlagSet(obj, 8, 2);
    MgPlayerHitFlagSet(obj, 9, 2);
    MgPlayerHitFlagSet(obj, 10, 2);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 202, 202, 250);
    Hu3DModelLightDirSet(obj->model[0], -0.279964f, 0.959877f, 0.1599795f);
    MgPlayerMotionParamSet(work, MG_CB_SHADOW_UPDATE, skateboardScamper_ShadowSet);
}

// Makes the first player.
void skateboardScamper_Player1Init(omObjData *obj) {
    s32 character = gPlayers[0].character;
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 playFile = CharFileNoTbl[character].model[1];

    skateboardScamper_PlayerInit(obj, dir, file, playFile, 0, -225.0f, 0.0f, 8950.0f);
}

// Makes the second player.
void skateboardScamper_Player2Init(omObjData *obj) {
    s32 character = gPlayers[1].character;
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 playFile = CharFileNoTbl[character].model[1];

    skateboardScamper_PlayerInit(obj, dir, file, playFile, 1, -95.0f, 0.0f, 8950.0f);
}

// Makes the third player.
void skateboardScamper_Player3Init(omObjData *obj) {
    s32 character = gPlayers[2].character;
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 playFile = CharFileNoTbl[character].model[1];

    skateboardScamper_PlayerInit(obj, dir, file, playFile, 2, 35.0f, 0.0f, 8950.0f);
}

// Makes the fourth player.
void skateboardScamper_Player4Init(omObjData *obj) {
    s32 character = gPlayers[3].character;
    s32 file = CharFileNoTbl[character].model[0];
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 playFile = CharFileNoTbl[character].model[1];

    skateboardScamper_PlayerInit(obj, dir, file, playFile, 3, 165.0f, 0.0f, 8950.0f);
}

// Player in the opening, the game and the end.
void skateboardScamper_PlayerMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 player;

    switch (mgPlayStat) {
    case 0:
        if (skateboardScamper_IntroTime < 10) {
            obj->trans.z -= 10.0f;
        }
        break;
    case 1:
        if (gPlayers[work->playerNo].flags & PLAYER_IS_CPU) {
            skateboardScamper_ComMain(obj);
        }
        break;
    case 2:
        if (!_CheckFlag(FLAG_COASTER)) {
            player = work->playerNo;
            if (work->velY == VEL_Y_GROUNDED) {
                if (skateboardScamper_IsGhostGone != 0) {
                    if (player == skateboardScamper_Winner) {
                        MgPlayerMotionSet(obj, 0xD);
                        if (skateboardScamper_WinMotions[player] >= 0) {
                            CharVoicePlay(skateboardScamper_WinMotions[player]);
                            skateboardScamper_WinMotions[player] = -1;
                        }
                        PlayMusic(0x51);
                    } else if (obj->trans.z < -9400.0f) {
                        MgPlayerMotionSet(obj, 0xE);
                    }
                } else if (obj->trans.z < -9400.0f) {
                    obj->rot.y -= 5.0f;
                    if (obj->rot.y < -150.0f) {
                        obj->rot.y = -150.0f;
                    }
                }
            }
        }
        break;
    }
    skateboardScamper_PlayerMove(obj);
}

// Puts a coin at the next place of the course.
void skateboardScamper_CoinMain(omObjData *obj) {
    MgItemWork *work = obj->data;
    s32 i;
    f32 z;

    for (i = 0; i < 5; i++) {
        if (Center.z > skateboardScamper_CoinZs[i]) {
            z = skateboardScamper_CoinZs[i];
            if (skateboardScamper_GhostZ + 100.0f < obj->trans.z) {
                obj->trans.z = z;
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                work->active = 1;
            }
            break;
        }
    }
    z = obj->trans.z;
    if (z == -4600.0f) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, skateboardScamper_PlatformY[7] + 105.0f, z);
    } else if (obj->trans.z == 1200.0f) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 200.0f, obj->trans.z);
    } else {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 5.0f, obj->trans.z);
    }
}

// Makes a coin.
MgItemWork *skateboardScamper_CoinInit(omObjData *obj, s32 file, f32 x, f32 y, f32 z, s32 type, s32 flags) {
    MgItemWork *work;

    OBJ_WORK_ALLOC(obj, MgItemWork);
    obj->func = skateboardScamper_CoinMain;
    work = obj->data;
    work->work = HuMemAllocTag(4, OM_OBJ_TAG);
    if (skateboardScamper_CoinSprite == -1) {
        MgObjSpriteModelSet(obj, file, 0xA89, 8);
        skateboardScamper_CoinSprite = work->sprModel;
    } else {
        work->sprModel = HmfSprModelLink(skateboardScamper_CoinSprite, 8);
        obj->model[0] = HmfSprData[work->sprModel].model;
        HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    }
    obj->model[1] = ModelRead2(0xD, 0xA99);
    MgObjSpriteModelAdd(obj, 3, 0x14, 0xA89, 8);
    HmfSprAlphaSet(work->sprites[3], 0xF0);
    HmfSprColorSet(work->sprites[3], 0xFF, 0xFF, 0x86);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    work->unk44 = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->timer = 0;
    work->type = type;
    work->lifeTime = 0;
    work->flags = flags;
    work->active = 1;
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[1], 0.8f, 0.8f, 0.8f);
    return work;
}

// Makes the first coin.
void skateboardScamper_Coin1Init(omObjData *obj) {
    MgItemWork *work = skateboardScamper_CoinInit(obj, 0xE, -225.0f, 300.0f, 4300.0f, 3, 1);

    *work->work = 0;
}

// Makes the second coin.
void skateboardScamper_Coin2Init(omObjData *obj) {
    MgItemWork *work = skateboardScamper_CoinInit(obj, 0xE, -95.0f, 300.0f, 4300.0f, 3, 2);

    *work->work = 1;
}

// Makes the third coin.
void skateboardScamper_Coin3Init(omObjData *obj) {
    MgItemWork *work = skateboardScamper_CoinInit(obj, 0xE, 35.0f, 300.0f, 4300.0f, 3, 3);

    *work->work = 2;
}

// Makes the fourth coin.
void skateboardScamper_Coin4Init(omObjData *obj) {
    MgItemWork *work = skateboardScamper_CoinInit(obj, 0xE, 165.0f, 300.0f, 4300.0f, 3, 4);

    *work->work = 3;
}

// Buttons of a computer player.
void skateboardScamper_ComMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 pad = (u8)work->padNo;
    u8 random;
    u32 chance;
    s32 i;
    omObjData *other;
    MgObjWork *stageWork;
    f32 dist;

    HuPadBtnDown[pad] &= ~(A_BUTTON | B_BUTTON);
    random = rand8();
    switch (gPlayers[work->playerNo].cpu_difficulty) {
    case 0:
        if (obj->trans.z < -7900.0f) {
            chance = 200;
        } else {
            chance = 180;
        }
        break;
    case 1:
        chance = 160;
        break;
    case 2:
        chance = 140;
        break;
    default:
        chance = 120;
        break;
    }
    if (work->velY == VEL_Y_GROUNDED) {
        for (i = 0; i < MgFloorObjNum; i++) {
            other = MgFloorObjs[i];
            stageWork = other->data;
            dist = obj->trans.z - other->trans.z;
            if (stageWork->no != 0 && stageWork->no <= 10) {
                if (dist < 250.0f && dist > 0.0f && random > chance) {
                    HuPadBtnDown[pad] |= A_BUTTON;
                }
            }
        }
        if (obj->trans.z <= 2100.0f && obj->trans.z >= 1300.0f && random > chance) {
            HuPadBtnDown[pad] |= A_BUTTON;
        }
        if (random > chance && gPlayers[work->playerNo].cpu_difficulty >= 2) {
            dist = obj->trans.z - 5000.0f;
            if (dist < 50.0f && dist > -50.0f) {
                HuPadBtnDown[pad] |= A_BUTTON;
            }
            dist = obj->trans.z - -700.0f;
            if (dist < 50.0f && dist > -50.0f) {
                HuPadBtnDown[pad] |= A_BUTTON;
            }
            dist = obj->trans.z - -2200.0f;
            if (dist < 50.0f && dist > -50.0f) {
                HuPadBtnDown[pad] |= A_BUTTON;
            }
        }
        other = MgObjs[work->playerNo];
        dist = obj->trans.z - other->trans.z;
        if (dist < 250.0f && dist > 0.0f) {
            if (random > chance) {
                HuPadBtnDown[pad] |= A_BUTTON;
            }
        }
        if (random > chance) {
            HuPadBtnDown[pad] |= B_BUTTON;
        }
    }
}

