/*
 * Abandon Ship: the players.
 * A player climbs a mast, moves to the other side to get past the spars, takes coins, and swims after falling into the
 * water. The computer players avoid the next spar and go for the coins.
 */
#include "common.h"
#include "overlays/ovl_27.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define ABSF(x) (((x) > 0.0f) ? (x) : (0.0f - (x)))

extern s32 abandonShip_PlaceSet;

extern s16 abandonShip_PlayerInitNo;
extern s32 abandonShip_PlayerOrder[4];
extern Vec abandonShip_PlayerPos[4];
extern u8 abandonShip_PlayerPlaces[16];
extern s32 abandonShip_PlayerTimer[4];
extern s8 abandonShip_IsBlinkOn[4]; // a player who was hit blinks
extern s8 abandonShip_TurnTimer[4];
extern f32 abandonShip_ClimbSpeed[4];
extern s8 abandonShip_IsWinnerCheering;
extern u16 abandonShip_PadPress[4];
extern s8 abandonShip_ComToggle[4];

void abandonShip_PlayerInit(omObjData *);
void abandonShip_PlayerMain(omObjData *obj);
void abandonShip_FrontTurn(omObjData *obj, f32 step);
void abandonShip_ComMain(omObjData *obj);
void abandonShip_CameraWinnerMove(omObjData *obj);
void abandonShip_ComStickSet(omObjData *obj);

/* makes the players, in a random order */
void abandonShip_PlayerCreate(void) {
    s32 i;

    abandonShip_PlaceSet = rand8() >> 6;
    MgPhysicsInit();
    MgFriction = 0.5f;
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 2, 60, -1, abandonShip_PlayerInit);
        omSetStatBit(MgPlayerObjs[i], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

/* sets up a player */
void abandonShip_PlayerInit(omObjData *obj) {
    s8 character = gPlayers[abandonShip_PlayerOrder[abandonShip_PlayerInitNo]].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 file = CharFileNoTbl[character].model[0];
    s32 place = abandonShip_PlayerPlaces[abandonShip_PlaceSet * 4 + abandonShip_PlayerInitNo];

    obj->work[0] = place;
    obj->trans.x = abandonShip_PlayerPos[place].x;
    obj->trans.y = abandonShip_PlayerPos[place].y;
    obj->trans.z = abandonShip_PlayerPos[place].z;
    obj->rot.y = 90.0f;
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, file, abandonShip_PlayerOrder[abandonShip_PlayerInitNo], 0x2A9, 0x2B9);
    obj->func = abandonShip_PlayerMain;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    MotionRead(obj, 0, dir);
    MotionRead(obj, 13, dir | 0x4E);
    MotionRead(obj, 6, dir | 4);
    MotionRead(obj, 16, dir | 0xE);
    MotionRead(obj, 15, dir | 0xA);
    MotionRead(obj, 38, dir | 0xA4);
    MotionRead(obj, 39, dir | 0x8C);
    MotionRead(obj, 40, dir | 0x8B);
    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
    obj->work[1] = CLIMBER_START;
    obj->work[2] = 1;
    obj->work[3] = 0;
    MgPlayerHitFlagSet(obj, 0, 2);
    abandonShip_PlayerInitNo++;
}

/* a player climbs up a mast while the ship sinks */
void abandonShip_PlayerMain(omObjData *obj) {
    s32 i;
    s8 isPushed;
    s8 num;
    s32 no;
    f32 speed;
    f32 size;
    MgPlayerData *player;
    Vec pos;
    Vec2f screen;

    if (omPauseChk() + omAllPauseF == 0) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, abandonShip_DeckHeight, obj->trans.z);
        player = obj->data;
        switch (abandonShip_Phase) {
            case SHIP_SAIL:
                obj->trans.x += 10.0f;
                obj->trans.y = abandonShip_SeaHeight + 330.0f;
                break;
            case SHIP_HIT_ROCK:
                if (abandonShip_PlayerTimer[player->playerNo] < 5) {
                    obj->trans.y += 30.0f;
                    if (abandonShip_PlayerTimer[player->playerNo] == 0) {
                        omVibrate(player->playerNo, 2, 2, 20);
                    }
                } else {
                    obj->trans.y -= 30.0f;
                }
                abandonShip_PlayerTimer[player->playerNo]++;
                break;
            case SHIP_BREAK:
                abandonShip_PlayerTimer[player->playerNo] = 0;
                obj->trans.x += 800.0f;
                obj->trans.y = 35.0f;
                obj->trans.z = 50.0f;
                obj->rot.y = 240.0f;
                break;
            case SHIP_BARREL:
                obj->trans.x -= 30.0f;
                if (obj->work[1] == CLIMBER_START) {
                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[38]), 0, 30, 2);
                    CharFXPlayPlayer(0x111, player->playerNo);
                    obj->work[1] = CLIMBER_RUN;
                }
                if (obj->trans.x < abandonShip_MastX[obj->work[0]] + 40.0f) {
                    obj->trans.x = abandonShip_MastX[obj->work[0]] + 40.0f;
                    if (obj->work[1] == CLIMBER_RUN) {
                        obj->work[1] = CLIMBER_AT_MAST;
                    } else if (obj->work[1] == CLIMBER_AT_MAST) {
                        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[40]), 0, 30, 2);
                        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        obj->work[1] = CLIMBER_HOLD;
                    }
                }
                break;
            case SHIP_READY:
                obj->work[1] = CLIMBER_CLIMB;
                break;
        }
        if (mgPlayStat == 1) {
            size = 1.0f - -abandonShip_DeckHeight / 100.0f;
            if (size < 0.0f) {
                size = 0.0f;
            }
            Hu3DModelScaleSet(obj->model[1], size, size, size);
            if (abandonShip_DeckHeight < -30.0f && player->playerNo == 0 && MgPlayerObjs[0]->trans.y < 0.0f
                && MgPlayerObjs[1]->trans.y < 0.0f && MgPlayerObjs[2]->trans.y < 0.0f && MgPlayerObjs[3]->trans.y < 0.0f) {
                abandonShip_Phase = SHIP_FINISH;
                abandonShip_Result = ABANDON_NOBODY;
                MgPlayStatFinishSet();
            }
            if (obj->trans.y < 0.0f && obj->work[1] < CLIMBER_SWIM) {
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[16]), 0, 30, 2);
                omVibrate(player->playerNo, 20, 0, 20);
                HuAudFXPlayPlayerChecked(0x9D, player->playerNo);
                CharFXPlayPlayer(0x111, player->playerNo);
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                obj->work[1] = CLIMBER_SWIM;
            } else if (obj->work[1] == CLIMBER_SWIM) {
                abandonShip_FrontTurn(obj, 1.0f);
                if (obj->work[2] == 1) {
                    obj->trans.x += 20.0f;
                    if (obj->trans.x > abandonShip_MastX[obj->work[0]] + 150.0f) {
                        obj->trans.x = abandonShip_MastX[obj->work[0]] + 150.0f;
                    }
                } else {
                    obj->trans.x -= 20.0f;
                    if (obj->trans.x < abandonShip_MastX[obj->work[0]] - 150.0f) {
                        obj->trans.x = abandonShip_MastX[obj->work[0]] - 150.0f;
                    }
                }
                obj->trans.y = abandonShip_SeaHeight / 2.0f + 0.0f;
                if (_CheckFlag(FLAG_COASTER) != 0 && !(gPlayers[player->playerNo].flags & PLAYER_IS_CPU) && abandonShip_DeckHeight < -100.0f) {
                    abandonShip_Phase = SHIP_FINISH;
                    abandonShip_Result = ABANDON_COASTER_OVER;
                    MgPlayStatFinishSet();
                }
            } else if (obj->work[1] == CLIMBER_FETCHED) {
                abandonShip_PlayerTimer[player->playerNo] = 0;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[15]), 0, 30, 2);
                obj->work[1] = CLIMBER_RIDE;
            } else if (obj->work[1] == CLIMBER_RIDE) {
            } else if (obj->work[1] == CLIMBER_GONE) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else if (obj->trans.y >= abandonShip_DeckHeight + 4475.0f) {
                abandonShip_PlayerTimer[0] = abandonShip_PlayerTimer[1] = abandonShip_PlayerTimer[2] = abandonShip_PlayerTimer[3] = 0;
                abandonShip_Phase = SHIP_FINISH;
                abandonShip_Result = ABANDON_WINNER;
                MgPlayStatFinishSet();
            } else {
                if (gPlayers[player->playerNo].flags & PLAYER_IS_CPU) {
                    abandonShip_ComMain(obj);
                }
                abandonShip_PadPress[player->padNo] = HuPadBtnDown[player->padNo];
                num = 0;
                for (i = 0; i < MAST_SPAR_NUM; i++) {
                    if (abandonShip_SparY[i] - 50.0f <= obj->trans.y) {
                        num++;
                    }
                    if (ABSF(obj->trans.y + 60.0f - abandonShip_SparY[i]) < 110.0f) {
                        HuPadStkX[player->padNo] = 0;
                    }
                    if (ABSF(obj->trans.y + 120.0f - abandonShip_SparY[i]) <= 50.0f) {
                        if (obj->work[2] == 0 && abandonShip_SparSides[abandonShip_Layout][i] == 0) {
                            obj->work[3] = 1;
                        } else if (obj->work[2] == 1 && abandonShip_SparSides[abandonShip_Layout][i] == 1) {
                            obj->work[3] = 1;
                        }
                        break;
                    }
                }
                isPushed = 0;
                if (obj->work[3] == 1 || obj->work[3] == 2) {
                    abandonShip_PadPress[player->padNo] &= ~A_BUTTON;
                    HuPadStkX[player->padNo] = 0;
                    for (i = 0; i < num; i++) {
                        if (obj->trans.y + 120.0f <= abandonShip_SparY[i] - 50.0f) {
                            break;
                        }
                        if (abandonShip_SparY[i] - 100.0f <= obj->trans.y
                            && ABSF(obj->trans.y - abandonShip_SparY[i]) <= 100.0f) {
                            if (obj->work[2] == 0 && abandonShip_SparSides[abandonShip_Layout][i] == 0) {
                                obj->trans.y = abandonShip_SparY[i] + 100.0f;
                                isPushed = 1;
                            } else if (obj->work[2] == 1 && abandonShip_SparSides[abandonShip_Layout][i] == 1) {
                                obj->trans.y = abandonShip_SparY[i] + 100.0f;
                                isPushed = 1;
                            }
                            break;
                        }
                    }
                    if (obj->work[1] == CLIMBER_CLIMB && isPushed == 0) {
                        obj->trans.y -= 9.0f;
                    }
                    if (abandonShip_IsBlinkOn[player->playerNo] == 0) {
                        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    }
                    abandonShip_IsBlinkOn[player->playerNo] ^= 1;
                    if (abandonShip_PlayerTimer[player->playerNo] == 0 && obj->work[1] < CLIMBER_SWIM) {
                        omVibrate(player->playerNo, 10, 0, 10);
                    }
                    abandonShip_PlayerTimer[player->playerNo]++;
                    if (abandonShip_PlayerTimer[player->playerNo] > 15) {
                        abandonShip_PlayerTimer[player->playerNo] = 0;
                        obj->work[3] = 0;
                        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    } else if (obj->trans.y <= 0.0f) {
                        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    }
                }
                if (HuPadStkX[player->padNo] != 0) {
                    if (HuPadStkX[player->padNo] < 0 && obj->work[1] == CLIMBER_CLIMB && obj->work[2] != 0) {
                        obj->work[1] = CLIMBER_TO_LEFT;
                    } else if (HuPadStkX[player->padNo] > 0 && obj->work[1] == CLIMBER_CLIMB && obj->work[2] != 1) {
                        obj->work[1] = CLIMBER_TO_RIGHT;
                    }
                }
                if (obj->work[1] == CLIMBER_TO_LEFT || obj->work[1] == CLIMBER_TO_RIGHT) {
                    abandonShip_PadPress[player->padNo] &= ~A_BUTTON;
                    abandonShip_ClimbSpeed[player->playerNo] = 0.0f;
                    if (abandonShip_TurnTimer[player->playerNo] > 15) {
                        if (obj->work[1] == CLIMBER_TO_LEFT) {
                            obj->work[2] = 0;
                        } else if (obj->work[1] == CLIMBER_TO_RIGHT) {
                            obj->work[2] = 1;
                        }
                        abandonShip_TurnTimer[player->playerNo] = 0;
                        obj->work[1] = CLIMBER_CLIMB;
                    } else {
                        abandonShip_TurnTimer[player->playerNo]++;
                    }
                }
                switch (obj->work[1]) {
                    case CLIMBER_TO_LEFT:
                        if (obj->work[2] != 0) {
                            obj->rot.y = 270.0f - abandonShip_TurnTimer[player->playerNo] * 150.0f / 15.0f;
                            obj->trans.x = abandonShip_MastX[obj->work[0]] + 75.0f - abandonShip_TurnTimer[player->playerNo] * 100.0f / 15.0f;
                        }
                        break;
                    case CLIMBER_TO_RIGHT:
                        if (obj->work[2] != 1) {
                            obj->rot.y = abandonShip_TurnTimer[player->playerNo] * 150.0f / 15.0f + 90.0f;
                            obj->trans.x = abandonShip_MastX[obj->work[0]] - 75.0f + abandonShip_TurnTimer[player->playerNo] * 100.0f / 15.0f;
                        }
                        break;
                }
                if (abandonShip_PadPress[player->padNo] & A_BUTTON) {
                    if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                        HuAudFXPlayPlayerChecked(0x281, player->playerNo);
                    }
                    pos.x = obj->trans.x;
                    pos.y = obj->trans.y;
                    pos.z = obj->trans.z;
                    Hu3DCam3DToScreen(0, &pos, &screen);
                    if (screen.y <= 75.0f) {
                        speed = 1.0f;
                        if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                            Hu3DMotionSpeedSet(obj->model[0], speed);
                        }
                    } else {
                        speed = 3.0f;
                        if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                            Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                        }
                    }
                } else {
                    speed = 0.0f;
                    if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                        Hu3DMotionSpeedSet(obj->model[0], speed);
                    }
                }
                if (abandonShip_ClimbSpeed[player->playerNo] > speed) {
                    abandonShip_ClimbSpeed[player->playerNo] -= 0.5f;
                    if (abandonShip_ClimbSpeed[player->playerNo] < speed) {
                        abandonShip_ClimbSpeed[player->playerNo] = speed;
                    }
                } else if (abandonShip_ClimbSpeed[player->playerNo] < speed) {
                    abandonShip_ClimbSpeed[player->playerNo] += 3.0f;
                    if (abandonShip_ClimbSpeed[player->playerNo] > speed) {
                        abandonShip_ClimbSpeed[player->playerNo] = speed;
                    }
                }
                if (obj->work[3] == 0) {
                    obj->trans.y += abandonShip_ClimbSpeed[player->playerNo] * 7.5f;
                }
                for (i = 0; i < MAST_SPAR_NUM; i++) {
                    if (speed == 0.0f) {
                        break;
                    }
                    if (obj->trans.y < abandonShip_SparY[i] - 100.0f
                        && ABSF(obj->trans.y + 120.0f - abandonShip_SparY[i]) <= 50.0f) {
                        if (obj->work[2] == 0 && abandonShip_SparSides[abandonShip_Layout][i] == 0) {
                            obj->trans.y = abandonShip_SparY[i] - 50.0f - 120.0f;
                            abandonShip_ClimbSpeed[player->playerNo] = 0.0f;
                        } else if (obj->work[2] == 1 && abandonShip_SparSides[abandonShip_Layout][i] == 1) {
                            obj->trans.y = abandonShip_SparY[i] - 50.0f - 120.0f;
                            abandonShip_ClimbSpeed[player->playerNo] = 0.0f;
                        }
                        break;
                    }
                }
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
                obj->trans.y -= 7.5f;
            }
        } else if (mgPlayStat == 2 || mgPlayStat == 3) {
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            if (obj->work[1] == CLIMBER_GONE) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            }
            switch (abandonShip_Phase) {
                case SHIP_FINISH:
                    if (abandonShip_Result == ABANDON_COASTER_OVER) {
                        if (obj->work[1] < CLIMBER_SWIM) {
                            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        }
                    } else if (abandonShip_Result == ABANDON_NOBODY) {
                        if (player->playerNo == 3) {
                            abandonShip_Phase = SHIP_RESULT;
                        }
                    } else {
                        if (obj->work[1] < CLIMBER_SWIM) {
                            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        }
                        if (player->playerNo == 0) {
                            while (1) {
                                no = rand8() >> 6;
                                if (MgPlayerObjs[no]->trans.y >= abandonShip_DeckHeight + 4475.0f) {
                                    MgPlayerObjs[no]->work[1] = CLIMBER_WIN;
                                    abandonShip_Leader = no;
                                    break;
                                }
                            }
                        } else if (player->playerNo == 3) {
                            abandonShip_Phase = SHIP_RESULT;
                            abandonShip_PlayerTimer[0] = abandonShip_PlayerTimer[1] = abandonShip_PlayerTimer[2] = abandonShip_PlayerTimer[3] = 0;
                        }
                    }
                    break;
                case SHIP_RESULT:
                case SHIP_WINNER:
                    if (abandonShip_Result == ABANDON_NOBODY || abandonShip_Result == ABANDON_COASTER_OVER) {
                        if (obj->work[1] < CLIMBER_SWIM) {
                            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        } else if (obj->work[1] == CLIMBER_SWIM) {
                            abandonShip_FrontTurn(obj, 1.0f);
                            if (obj->work[2] == 1) {
                                obj->trans.x += 20.0f;
                                if (obj->trans.x > abandonShip_MastX[obj->work[0]] + 150.0f) {
                                    obj->trans.x = abandonShip_MastX[obj->work[0]] + 150.0f;
                                }
                            } else {
                                obj->trans.x -= 20.0f;
                                if (obj->trans.x < abandonShip_MastX[obj->work[0]] - 150.0f) {
                                    obj->trans.x = abandonShip_MastX[obj->work[0]] - 150.0f;
                                }
                            }
                            obj->trans.y = abandonShip_SeaHeight / 2.0f + 0.0f;
                        }
                    } else if (obj->work[1] == CLIMBER_WIN) {
                        if (abandonShip_CameraState == 0) {
                            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[6]), 0, 30, 2);
                            abandonShip_CameraState = 1;
                        } else {
                            if (Hu3DMotionTimeGet(obj->model[0]) >= 13.0f) {
                                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
                                obj->work[1] = CLIMBER_CHEER;
                            }
                            if (abandonShip_CameraState == 1) {
                                abandonShip_CameraWinnerMove(obj);
                            }
                        }
                        abandonShip_PlayerTimer[player->playerNo]++;
                    } else if (obj->work[1] == CLIMBER_CHEER) {
                        if (abandonShip_CameraState == 1) {
                            abandonShip_CameraWinnerMove(obj);
                        }
                        abandonShip_FrontTurn(obj, 10.0f);
                        if (obj->work[2] == 0) {
                            obj->trans.x += 20.0f;
                            if (obj->trans.x > abandonShip_MastX[obj->work[0]]) {
                                obj->trans.x = abandonShip_MastX[obj->work[0]];
                            }
                        } else {
                            obj->trans.x -= 20.0f;
                            if (obj->trans.x < abandonShip_MastX[obj->work[0]]) {
                                obj->trans.x = abandonShip_MastX[obj->work[0]];
                            }
                        }
                        if (abandonShip_CameraState == 2) {
                            if (abandonShip_IsWinnerCheering == 0) {
                                if (_CheckFlag(FLAG_COASTER) == 0) {
                                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[13]), 0, 30, 2);
                                    PlayMusic(0x51);
                                    CharVoicePlay(CharFileNoTbl[gPlayers[player->playerNo].character].motionDir | 0x4E);
                                }
                                gPlayers[abandonShip_Leader].coins_mg_bonus += 10;
                                abandonShip_IsWinnerCheering = 1;
                                abandonShip_PlayerTimer[player->playerNo] = 0;
                            } else if (_CheckFlag(FLAG_COASTER) == 0) {
                                if (abandonShip_PlayerTimer[player->playerNo] == 120) {
                                    InitFadeOut(0, 20);
                                    MgPlayStatExitSet();
                                } else if (abandonShip_PlayerTimer[player->playerNo] > 58) {
                                    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                                    abandonShip_Phase = SHIP_WINNER;
                                }
                            }
                        }
                        abandonShip_PlayerTimer[player->playerNo]++;
                    } else if (obj->trans.y < 0.0f && obj->work[1] < CLIMBER_SWIM) {
                        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[16]), 0, 30, 2);
                        obj->work[1] = CLIMBER_SWIM;
                    } else if (obj->work[1] == CLIMBER_SWIM) {
                        abandonShip_FrontTurn(obj, 1.0f);
                        if (obj->work[2] == 1) {
                            obj->trans.x += 20.0f;
                            if (obj->trans.x > abandonShip_MastX[obj->work[0]] + 150.0f) {
                                obj->trans.x = abandonShip_MastX[obj->work[0]] + 150.0f;
                            }
                        } else {
                            obj->trans.x -= 20.0f;
                            if (obj->trans.x < abandonShip_MastX[obj->work[0]] - 150.0f) {
                                obj->trans.x = abandonShip_MastX[obj->work[0]] - 150.0f;
                            }
                        }
                        obj->trans.y = abandonShip_SeaHeight / 2.0f + 0.0f;
                    } else if (obj->work[1] == CLIMBER_FETCHED) {
                        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[15]), 0, 30, 2);
                        obj->work[1] = CLIMBER_RIDE;
                    } else if (obj->work[1] != CLIMBER_RIDE) {
                        obj->trans.y -= 7.5f;
                    }
                    break;
            }
        }
    }
}

/* turn the object to the front by at most step degrees */
void abandonShip_FrontTurn(omObjData *obj, f32 step) {
    while (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    while (obj->rot.y > 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->rot.y > step && obj->rot.y < 180.0f) {
        obj->rot.y -= step;
    } else if (obj->rot.y >= 180.0f && obj->rot.y < 360.0f - step) {
        obj->rot.y += step;
    } else {
        obj->rot.y = 0.0f;
    }
}

/* move the camera to the winner */
void abandonShip_CameraWinnerMove(omObjData *obj) {
    Vec to;
    Vec from;
    Vec dir;

    if (MgPlayerObjs[abandonShip_Leader]->work[0] == 0) {
        to.x = 530.0f;
    } else if (MgPlayerObjs[abandonShip_Leader]->work[0] == 1) {
        to.x = 190.0f;
    } else if (MgPlayerObjs[abandonShip_Leader]->work[0] == 2) {
        to.x = -190.0f;
    } else if (MgPlayerObjs[abandonShip_Leader]->work[0] == 3) {
        to.x = -530.0f;
    }
    to.y = MgPlayerObjs[abandonShip_Leader]->trans.y * 2.0f / 3.0f;
    to.z = -700.0f;
    from.x = Center.x;
    from.y = Center.y;
    from.z = Center.z;
    abandonShip_DirectionGet(&dir, &from, &to);
    Center.x += dir.x * 20.0f;
    if (dir.x > 0.0f && Center.x > to.x) {
        Center.x = to.x;
    } else if (dir.x < 0.0f && Center.x < to.x) {
        Center.x = to.x;
    }
    Center.y += dir.y * 20.0f;
    if (dir.y > 0.0f && Center.y > to.y) {
        Center.y = to.y;
    } else if (dir.y < 0.0f && Center.y < to.y) {
        Center.y = to.y;
    }
    Center.z += dir.z * 20.0f;
    if (Center.z < to.z) {
        Center.z = to.z;
    }
    CZoom -= 10.0f;
    if (CZoom < 2000.0f) {
        CZoom = 2000.0f;
        abandonShip_CameraState = 2;
    }
}

/* sets out to the direction from one point to the other, with length 1 */
void abandonShip_DirectionGet(Vec *out, Vec *from, Vec *to) {
    f32 length;

    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    length = out->x * out->x + out->y * out->y;
    length = kmc_sqrtf(length + out->z * out->z);
    if (length != 0.0f) {
        out->x /= length;
        out->y /= length;
        out->z /= length;
    }
}

/* buttons of a computer player */
void abandonShip_ComMain(omObjData *obj) {
    MgPlayerData *player = obj->data;

    HuPadStkX[player->padNo] = HuPadStkY[player->padNo] = 0;
    HuPadBtnDown[player->padNo] = 0;
    if (abandonShip_ComToggle[player->padNo] != 0) {
        HuPadBtnDown[player->padNo] |= A_BUTTON;
    }
    switch (gPlayers[player->playerNo].cpu_difficulty) {
        case 0:
            if ((rand8() * 100) >> 8 < 50U) {
                abandonShip_ComToggle[player->padNo] ^= 1;
                abandonShip_ComStickSet(obj);
            }
            break;
        case 1:
            if ((rand8() * 100) >> 8 < 70U) {
                abandonShip_ComToggle[player->padNo] ^= 1;
                abandonShip_ComStickSet(obj);
            }
            break;
        case 2:
            if ((rand8() * 100) >> 8 < 95U) {
                abandonShip_ComToggle[player->padNo] ^= 1;
                abandonShip_ComStickSet(obj);
            }
            break;
        case 3:
            if (rand8() != 0) {
                abandonShip_ComToggle[player->padNo] ^= 1;
                abandonShip_ComStickSet(obj);
            }
            break;
    }
}

/* stick of a computer player: avoid the next spar and go for the coins */
void abandonShip_ComStickSet(omObjData *obj) {
    MgPlayerData *player;
    s32 i;
    s32 spar;
    HmfModel *model;

    if (abandonShip_DeckHeight > -500.0f) {
        return;
    }
    player = obj->data;
    for (i = 0; i < MAST_SPAR_NUM; i++) {
        if (abandonShip_SparY[i] + 100.0f < obj->trans.y) {
            continue;
        }
        if (obj->work[2] == 0 && abandonShip_SparSides[abandonShip_Layout][i] == 0) {
            HuPadStkX[player->padNo] = 60;
        } else if (obj->work[2] == 1 && abandonShip_SparSides[abandonShip_Layout][i] == 1) {
            HuPadStkX[player->padNo] = -60;
        }
        break;
    }
    spar = i;
    for (i = 0; i < MAST_COIN_NUM; i++) {
        if (obj->trans.y > abandonShip_CoinPos[0][i].y) {
            continue;
        }
        model = &HmfModelData[abandonShip_MastObjs[obj->work[0]]->model[i + 9]];
        if (model->attr & 4) {
            continue;
        }
        if (ABSF(abandonShip_CoinPos[0][i].y - abandonShip_SparY[spar]) <= 100.0f) {
            if (abandonShip_SparSides[abandonShip_Layout][abandonShip_CoinSpars[abandonShip_Layout][i]] == 0) {
                if (HuPadStkX[player->padNo] > 0 || obj->work[2] == 1 || obj->work[1] == CLIMBER_TO_RIGHT) {
                    HuPadStkX[player->padNo] = -60;
                }
            } else if (abandonShip_SparSides[abandonShip_Layout][abandonShip_CoinSpars[abandonShip_Layout][i]] == 1) {
                if (HuPadStkX[player->padNo] < 0 || obj->work[2] == 0 || obj->work[1] == CLIMBER_TO_LEFT) {
                    HuPadStkX[player->padNo] = 60;
                }
            }
        }
        break;
    }
}
