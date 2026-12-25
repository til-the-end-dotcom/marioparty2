/*
 * Chance Time: the players. In Mario Party 3: overlay "chancetime".
 * The player who takes part walks to the wheels and hits them; the others walk in when they are part of the trade. A
 * computer player goes from wheel to wheel.
 */
#include "common.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "types.h"
#include "overlays/ovl_34.h"
#include "libfuncs.h"

#define COM_ANGLE_NONE -1.0f
extern u16 chanceTime_IsWalkStart;
extern u16 chanceTime_LastButtons;
extern u16 chanceTime_IsUnderWheel;
extern u8 chanceTime_ComWheelNo; // the wheel the computer player walks to, place in the order
extern s8 chanceTime_WalkMiddleStep;
extern s8 chanceTime_WalkOutStep;
extern s8 chanceTime_WalkLeftStep;
extern s32 chanceTime_WalkLeftTime;
extern u8 chanceTime_ComWheelOrder[WHEEL_NUM];
extern s32 chanceTime_ComWaitTime;
extern s16 chanceTime_ComWait;
extern MgPlayerData *chanceTime_WalkMiddlePlayer;
extern MgPlayerData *chanceTime_WalkOutPlayer;
extern MgPlayerData *chanceTime_WalkLeftPlayer;
extern u16 chanceTime_PadButtonsNew[MAX_PLAYERS];
extern s8 chanceTime_PadStickX[MAX_PLAYERS];
extern u16 chanceTime_PadButtons[MAX_PLAYERS];
extern s8 chanceTime_PadStickY[MAX_PLAYERS];
int abs(int);
void chanceTime_PlayerMain(omObjData *obj);
void chanceTime_PlayerInit(omObjData *obj);
void chanceTime_PlayerSetup(omObjData *obj, u32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
void chanceTime_OtherPlayerMain(omObjData *obj);
void chanceTime_OtherPlayerSetup(omObjData *obj, u32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
void chanceTime_Player2Init(omObjData *obj);
void chanceTime_Player3Init(omObjData *obj);
void chanceTime_Player4Init(omObjData *obj);
void chanceTime_PlayerWalk(s8 *step, s8 goal);
void chanceTime_OtherPlayerCreate(s16 no);

/* one step of the player; a computer player goes from wheel to wheel */
void chanceTime_PlayerMain(omObjData *obj) {
    omObjData *wheels[MAX_PLAYERS];
    // Unused in the game: written but never read. The ROM still has the stores.
    void *unused[MAX_PLAYERS];
    u16 button = 0;
    f32 angle = COM_ANGLE_NONE;
    MgPlayerData *player = obj->data;
    s16 no = player->padNo;
    s16 i;

    for (i = 0; i < WHEEL_NUM; i++) {
        wheels[i] = chanceTime_WheelObjs[i];
        unused[i] = ((MgObjWork *)wheels[i])->work;
    }
    chanceTime_PadButtons[no] = HuPadBtn[no];
    chanceTime_PadStickX[no] = HuPadStkX[no];
    chanceTime_PadStickY[no] = HuPadStkY[no];
    chanceTime_PadButtonsNew[no] = HuPadBtnDown[no];
    if (gPlayers[player->playerNo].flags & PLAYER_IS_CPU) {
        if (chanceTime_IsWalkStart == 0) {
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_ComWheelOrder[2] = 1;
                if ((guRandom() & 0x10) == 0) {
                    chanceTime_ComWheelOrder[0] = 0;
                    chanceTime_ComWheelOrder[1] = 2;
                } else {
                    chanceTime_ComWheelOrder[0] = 2;
                    chanceTime_ComWheelOrder[1] = 0;
                }
            } else {
                chanceTime_ComWheelOrder[0] = 0;
                chanceTime_ComWheelOrder[1] = 1;
            }
            chanceTime_IsWalkStart = 1;
        }
        if (mgPlayStat == 1) {
            if (chanceTime_IsKoopaTime == 0) {
                if (chanceTime_IsUnderWheel == 0) {
                    if (chanceTime_ComWheelNo < 3) {
                        if (obj->trans.x + 1000.0f > chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f) {
                            angle = 180.0f;
                        } else {
                            angle = 0.0f;
                        }
                        if (abs(obj->trans.x + 1000.0f - (chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f)) < 21) {
                            angle = COM_ANGLE_NONE;
                            chanceTime_IsUnderWheel = 1;
                            chanceTime_ComWaitTime = 0;
                            chanceTime_ComWait = guRandom() % 30 + 60;
                        }
                    }
                    button = 0;
                }
                if (chanceTime_IsUnderWheel == 1) {
                    if (chanceTime_ComWaitTime++ > chanceTime_ComWait) {
                        chanceTime_ComWheelNo++;
                        chanceTime_IsUnderWheel = 0;
                        button = A_BUTTON;
                    } else {
                        player->angle = 0.0f;
                    }
                }
            } else {
                if (chanceTime_IsUnderWheel == 0) {
                    if (chanceTime_ComWheelNo < 2) {
                        if (obj->trans.x + 1000.0f > chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f) {
                            angle = 180.0f;
                        } else {
                            angle = 0.0f;
                        }
                        if (abs(obj->trans.x + 1000.0f - (chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f)) < 21) {
                            angle = COM_ANGLE_NONE;
                            chanceTime_IsUnderWheel = 1;
                            chanceTime_ComWaitTime = 0;
                            chanceTime_ComWait = guRandom() % 30 + 60;
                        }
                    }
                    button = 0;
                }
                if (chanceTime_IsUnderWheel == 1) {
                    if (chanceTime_ComWaitTime++ > chanceTime_ComWait) {
                        chanceTime_ComWheelNo++;
                        chanceTime_IsUnderWheel = 0;
                        button = A_BUTTON;
                    } else {
                        player->angle = 0.0f;
                    }
                }
            }
            button |= HuPadBtn[no] & ~A_BUTTON;
            HuPadBtnDown[no] = HuPadBtn[no] = button;
            HuPadBtnDown[no] = button & (button ^ chanceTime_LastButtons);
            chanceTime_LastButtons = button;
            if (angle < 0.0f) {
                HuPadStkY[no] = 0;
                HuPadStkX[no] = 0;
            } else {
                HuPadStkX[no] = cosdf(angle) * 40.0f;
                HuPadStkY[no] = -sindf(angle) * 40.0f;
            }
        }
    }
    if (chanceTime_IsAllHit == 1) {
        HuPadBtn[no] = chanceTime_WalkButtons[no];
        HuPadStkX[no] = chanceTime_WalkStickX[no];
        HuPadStkY[no] = chanceTime_WalkStickY[no];
        HuPadBtnDown[no] = chanceTime_WalkButtonsNew[no];
    }
    MgPlayerMain(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
    if (obj->trans.y <= 10.0f) {
        chanceTime_IsPlayerOnGround = 1;
    }
    HuPadBtn[no] = chanceTime_PadButtons[no];
    HuPadStkX[no] = chanceTime_PadStickX[no];
    HuPadStkY[no] = chanceTime_PadStickY[no];
    HuPadBtnDown[no] = chanceTime_PadButtonsNew[no];
}

/* sets up the player that takes part */
void chanceTime_PlayerInit(omObjData *obj) {
    u32 dir = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[0]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[0]].character].model[1];

    if (chanceTime_IsKoopaTime != 0) {
        chanceTime_PlayerSetup(obj, dir, file, chanceTime_OtherPlayers[0], -140.0f, 0.0f, 1400.0f);
    } else {
        chanceTime_PlayerSetup(obj, dir, file, chanceTime_OtherPlayers[0], 0.0f, 0.0f, 1400.0f);
    }
}

/* sets up the player at a position */
void chanceTime_PlayerSetup(omObjData *obj, u32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    MgPlayerData *player;

    MgPlayerCreate(obj, dir, file, playerNo, 0xAA9, 0xAB9);
    obj->trans.y = 10.0f;
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -69.0f, 100.0f);
    if (chanceTime_IsKoopaTime != 0) {
        Hu3DModelLightColorSet(obj->model[0], 32, 255, 255);
    } else {
        Hu3DModelLightColorSet(obj->model[0], 255, 255, 32);
    }
    MgPlayerTexAnimLoad(obj, obj->model[0], 2);
    player = obj->data;
    switch (dir >> 16) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            MgJumpSpeed = 0.9f;
            MgGravity = 0.25f;
            break;
        case 6:
            player->height += 25.0f;
            MgJumpSpeed = 0.4f;
            MgGravity = 0.25f;
            break;
    }
    if (chanceTime_IsKoopaTime != 0) {
        player->angle = 30.0f;
    }
    obj->func = chanceTime_PlayerMain;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 0, 0);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegisterChrData(obj, 38, dir | 0x52, 1, 60, 1);
    MgPlayerMotionRegisterChrData(obj, 39, dir | 0x50, 1, 100, 1);
    MgPlayerMotionRegisterChrData(obj, 40, dir | 0x4E, 1, 120, 1);
    MgPlayerMotionRegisterChrData(obj, 41, dir | 0x58, 1, 60, 2);
    MgPlayerMotionRegisterChrData(obj, 42, dir | 0x55, 1, 120, 2);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.9f;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 1);
}

/* one step of another player: it is only moved by the game */
void chanceTime_OtherPlayerMain(omObjData *obj) {
    MgPlayerData *player = obj->data;

    chanceTime_PadButtons[player->padNo] = HuPadBtn[player->padNo];
    chanceTime_PadStickX[player->padNo] = HuPadStkX[player->padNo];
    chanceTime_PadStickY[player->padNo] = HuPadStkY[player->padNo];
    chanceTime_PadButtonsNew[player->padNo] = HuPadBtnDown[player->padNo];
    HuPadBtn[player->padNo] = chanceTime_WalkButtons[player->padNo];
    HuPadStkX[player->padNo] = chanceTime_WalkStickX[player->padNo];
    HuPadStkY[player->padNo] = chanceTime_WalkStickY[player->padNo];
    HuPadBtnDown[player->padNo] = chanceTime_WalkButtonsNew[player->padNo];
    MgPlayerMain(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
    HuPadBtn[player->padNo] = chanceTime_PadButtons[player->padNo];
    HuPadStkX[player->padNo] = chanceTime_PadStickX[player->padNo];
    HuPadStkY[player->padNo] = chanceTime_PadStickY[player->padNo];
    HuPadBtnDown[player->padNo] = chanceTime_PadButtonsNew[player->padNo];
}

/* sets up another player at a position */
void chanceTime_OtherPlayerSetup(omObjData *obj, u32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    MgPlayerData *player;

    MgPlayerCreate(obj, dir, file, playerNo, 0xAA9, 0xAB9);
    obj->trans.y = 10.0f;
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, -69.0f, 100.0f);
    Hu3DModelLightColorSet(obj->model[0], 255, 255, 32);
    MgPlayerTexAnimLoad(obj, obj->model[0], 2);
    player = obj->data;
    chanceTime_PadButtons[player->padNo] = 0;
    chanceTime_PadStickX[player->padNo] = 0;
    chanceTime_PadStickY[player->padNo] = 0;
    chanceTime_PadButtonsNew[player->padNo] = 0;
    obj->func = chanceTime_OtherPlayerMain;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterChrData(obj, 38, dir | 0x52, 1, 60, 1);
    MgPlayerMotionRegisterChrData(obj, 39, dir | 0x50, 1, 100, 1);
    MgPlayerMotionRegisterChrData(obj, 40, dir | 0x4E, 1, 120, 1);
    MgPlayerMotionRegisterChrData(obj, 41, dir | 0x58, 1, 60, 2);
    MgPlayerMotionRegisterChrData(obj, 42, dir | 0x55, 1, 120, 2);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.9f;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 1);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

/* sets up the second player */
void chanceTime_Player2Init(omObjData *obj) {
    u32 dir = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[1]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[0]].character].model[1];

    chanceTime_OtherPlayerSetup(obj, dir, file, chanceTime_OtherPlayers[1], -800.0f, 10.0f, 800.0f);
}

/* sets up the third player */
void chanceTime_Player3Init(omObjData *obj) {
    u32 dir = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[2]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[0]].character].model[1];

    chanceTime_OtherPlayerSetup(obj, dir, file, chanceTime_OtherPlayers[2], -700.0f, 10.0f, 800.0f);
}

/* sets up the fourth player */
void chanceTime_Player4Init(omObjData *obj) {
    u32 dir = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[3]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[chanceTime_OtherPlayers[0]].character].model[1];

    chanceTime_OtherPlayerSetup(obj, dir, file, chanceTime_OtherPlayers[3], -600.0f, 10.0f, 800.0f);
}

/* walks to a goal: 0 the middle, 1 the left wheel, 2 out of the picture */
void chanceTime_PlayerWalk(s8 *step, s8 goal) {
    f32 dx = 0.0f;
    f32 dz = 0.0f;
    MgPlayerData *player = MgPlayerObjs[0]->data;
    s8 no = player->padNo;
    f32 angle;

    switch (goal) {
        case 0:
            dx = 0.0f - MgPlayerObjs[0]->trans.x;
            dz = 1400.0f - MgPlayerObjs[0]->trans.z;
            break;
        case 1:
            dx = -140.0f - MgPlayerObjs[0]->trans.x;
            dz = 1400.0f - MgPlayerObjs[0]->trans.z;
            break;
        case 2:
            dx = -350.0f - MgPlayerObjs[0]->trans.x;
            dz = 1400.0f - MgPlayerObjs[0]->trans.z;
            break;
    }
    if (dx * dx + dz * dz > 400.0f) {
        angle = atan2df(dz, dx);
        if (goal == 2) {
            chanceTime_WalkStickX[no] = cosdf(angle) * 60.0f;
            chanceTime_WalkStickY[no] = -sindf(angle) * 60.0f;
        } else {
            chanceTime_WalkStickX[no] = cosdf(angle) * 40.0f;
            chanceTime_WalkStickY[no] = -sindf(angle) * 40.0f;
        }
        chanceTime_WalkButtons[no] = chanceTime_WalkButtonsNew[no] = 0;
    } else {
        if (goal == 1) {
            player->speed = 0.0f;
            player->angle = 30.0f;
            chanceTime_WalkStickY[no] = 0;
        } else {
            chanceTime_WalkStickY[no] = -80;
        }
        chanceTime_WalkButtons[no] = chanceTime_WalkButtonsNew[no] = 0;
        chanceTime_WalkStickX[no] = 0;
        (*step)++;
    }
}

/* the player walks to the middle */
void chanceTime_WalkMiddleProc(void) {
    s8 no;

    chanceTime_WalkMiddlePlayer = MgPlayerObjs[0]->data;
    no = chanceTime_WalkMiddlePlayer->padNo;
    while (1) {
        switch (chanceTime_WalkMiddleStep) {
            case 0:
                chanceTime_PlayerWalk(&chanceTime_WalkMiddleStep, 0);
                break;
            case 1:
                chanceTime_WalkMiddlePlayer->angle = chanceTime_WalkMiddlePlayer->speed = 0.0f;
                MgPlayerObjs[0]->rot.y = 0.0f;
                chanceTime_WalkStickY[no] = 0;
                chanceTime_WalkStickX[no] = 0;
                chanceTime_WalkButtons[no] = chanceTime_WalkButtonsNew[no] = 0;
                chanceTime_WalkMiddleStep++;
                break;
        }
        HuPrcVSleep();
    }
}

/* the player walks out of the picture */
void chanceTime_WalkOutProc(void) {
    s8 no;

    chanceTime_WalkOutPlayer = MgPlayerObjs[0]->data;
    no = chanceTime_WalkOutPlayer->padNo;
    while (1) {
        switch (chanceTime_WalkOutStep) {
            case 0:
                chanceTime_PlayerWalk(&chanceTime_WalkOutStep, 2);
                break;
            case 1:
                Hu3DModelAttrChange(MgPlayerObjs[0]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                chanceTime_WalkOutPlayer->angle = chanceTime_WalkOutPlayer->speed = 0.0f;
                MgPlayerObjs[0]->rot.y = 0.0f;
                chanceTime_WalkStickY[no] = 0;
                chanceTime_WalkStickX[no] = 0;
                chanceTime_WalkButtons[no] = chanceTime_WalkButtonsNew[no] = 0;
                chanceTime_WalkOutStep++;
                break;
        }
        HuPrcVSleep();
    }
}

/* makes another player */
void chanceTime_OtherPlayerCreate(s16 no) {
    switch (no) {
        case 1:
            MgPlayerObjs[1] = omAddObj(10, 2, 60, -1, chanceTime_Player2Init);
            break;
        case 2:
            MgPlayerObjs[2] = omAddObj(10, 2, 60, -1, chanceTime_Player3Init);
            break;
        case 3:
            MgPlayerObjs[3] = omAddObj(10, 2, 60, -1, chanceTime_Player4Init);
            break;
    }
}

/* the player walks to the left wheel */
void chanceTime_WalkLeftProc(void) {
    s8 no;

    chanceTime_WalkLeftPlayer = MgPlayerObjs[0]->data;
    no = chanceTime_WalkLeftPlayer->padNo;
    while (1) {
        switch (chanceTime_WalkLeftStep) {
            case 0:
                chanceTime_PlayerWalk(&chanceTime_WalkLeftStep, 1);
                break;
            case 1:
                chanceTime_WalkLeftPlayer = MgPlayerObjs[0]->data;
                chanceTime_WalkStickY[no] = 0;
                chanceTime_WalkStickX[no] = 0;
                chanceTime_WalkButtons[no] = chanceTime_WalkButtonsNew[no] = 0;
                chanceTime_WalkLeftPlayer->angle = 30.0f;
                chanceTime_WalkLeftPlayer->speed = 0.0f;
                if (++chanceTime_WalkLeftTime > 10) {
                    chanceTime_WalkLeftStep++;
                }
                break;
        }
        HuPrcVSleep();
    }
}
