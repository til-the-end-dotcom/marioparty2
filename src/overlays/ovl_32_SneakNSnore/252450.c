/*
 * Sneak 'n' Snore: the players.
 * A player walks, hides in a barrel, presses the switch and goes through the door; PLAYER_SEEN, PLAYER_CAUGHT and
 * PLAYER_AWAY tell what has happened. The computer players hide when the chain chomp stirs.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/gamework_data.h"
#include "game/hmfman.h"
#include "overlays/ovl_32.h"
#include "game/mgobj.h"
#include "libfuncs.h"

/* where a player was when the chain chomp woke up */
typedef struct FrozenPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ char unk08[8];
} FrozenPos; // sizeof 0x10

extern s32 sneakNSnore_StartOrderNo;
extern s16 sneakNSnore_PlayerInitNo;
extern s32 sneakNSnore_PlayerNos[4];
extern Vec sneakNSnore_StartPos[4];
extern u8 sneakNSnore_StartOrders[16]; // four orders of the four places
extern s16 sneakNSnore_WalkTimes[4]; // frames the stick is held, at most 30
extern s8 sneakNSnore_CaughtStep[4];
extern s8 sneakNSnore_IsHeld[4]; // the player stands still while the chain chomp is awake
extern s8 sneakNSnore_LastStickY[4];
extern s8 sneakNSnore_WalkDirs[4];
extern f32 sneakNSnore_CaughtScales[4];
extern s8 sneakNSnore_BarrelSoundStep[4];
extern s8 sneakNSnore_IsCaughtSoundOn[4];
extern s8 sneakNSnore_IsLandSoundOn[4];
extern u8 sneakNSnore_ComRandoms[4];
extern f32 sneakNSnore_ShadowScale;
extern f32 sneakNSnore_HeldFrames[4];
extern FrozenPos sneakNSnore_HeldPos[];

void sneakNSnore_PlayerInit(omObjData *);
void sneakNSnore_PlayerMain(omObjData *obj);
void sneakNSnore_PlayerCom(omObjData *obj);

// Adds the four players.
void sneakNSnore_PlayerCreate(void) {
    s32 i;

    sneakNSnore_StartOrderNo = rand8() >> 6;
    MgPhysicsInit();
    MgFriction = 0.5f;
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 11, 60, -1, sneakNSnore_PlayerInit);
        omSetStatBit(MgPlayerObjs[i], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

/* loads one player */
void sneakNSnore_PlayerInit(omObjData *obj) {
    u16 attr = 0xA89;
    s8 character = gPlayers[sneakNSnore_PlayerNos[sneakNSnore_PlayerInitNo]].character;
    u32 dir = CharFileNoTbl[character].motionDir;
    s32 hand = CharFileNoTbl[character].model[1];
    s32 file = character + 6;
    s32 mgDir = 0x420000;
    s32 start = sneakNSnore_StartOrders[sneakNSnore_StartOrderNo * 4 + sneakNSnore_PlayerInitNo];
    MgPlayerData *data;

    obj->trans.x = sneakNSnore_StartPos[start].x;
    obj->trans.y = sneakNSnore_StartPos[start].y;
    obj->trans.z = sneakNSnore_StartPos[start].z;
    obj->work[0] = 0;

    if (obj->trans.x == -225.0f) {
        obj->work[1] = 0;
    } else if (obj->trans.x == -75.0f) {
        obj->work[1] = 1;
    } else if (obj->trans.x == 75.0f) {
        obj->work[1] = 2;
    } else if (obj->trans.x == 225.0f) {
        obj->work[1] = 3;
    }
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, mgDir, file, sneakNSnore_PlayerNos[sneakNSnore_PlayerInitNo], attr, attr | 0x10);
    data = obj->data;
    data->unk44 = 0.5f;
    MgPlayerSeTbl[data->playerNo][0] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][1] = 0x2D2;
    MgPlayerSeTbl[data->playerNo][2] = 0x2D2;
    obj->model[9] = ModelRead3(dir | hand, attr | 4);
    attr = 0xA89;
    switch (dir >> 16) {
        case 2:
            obj->model[10] = ModelRead3(mgDir, attr);
            break;
        case 3:
            obj->model[10] = ModelRead3(mgDir | 1, attr);
            break;
        case 7:
            obj->model[10] = ModelRead3(mgDir | 2, attr);
            break;
        case 4:
            obj->model[10] = ModelRead3(mgDir | 3, attr);
            break;
        case 5:
            obj->model[10] = ModelRead3(mgDir | 4, attr);
            break;
        case 6:
            obj->model[10] = ModelRead3(mgDir | 5, attr);
            break;
    }
    Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelHookSet(obj->model[10], obj->model[0], "item_hook");
    HmfModelObjAttrSet(obj->model[10], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[10]);
    Hu3DModelVtxBufferCopy(obj->model[10]);
    obj->func = sneakNSnore_PlayerMain;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    MgPlayerMotionRegisterData(obj, 0, dir | 0x82, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x83, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 0x83, 1, 0);
    MgPlayerMotionRegisterData(obj, 16, dir | 0x84, 1, 60);
    MgPlayerMotionRegisterData(obj, 38, dir | 0x85, 1, 0);
    if ((dir >> 16) == 6) {
        MotionRead(obj, 13, dir | 0x4F);
    } else {
        MotionRead(obj, 13, dir | 0x4E);
    }
    MgPlayerMotionSet(obj, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    sneakNSnore_PlayerInitNo++;
}

/* moves one player */
void sneakNSnore_PlayerMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        MgPlayerData *data = obj->data;
        s32 i;

        HuPadStkX[data->padNo] = 0;
        if (gPlayers[data->playerNo].flags & PLAYER_IS_CPU) {
            sneakNSnore_PlayerCom(obj);
        }
        if (mgPlayStat == 1 && sneakNSnore_HasWalked[data->playerNo] == 0 && MgPlayerStateGet(obj) == 4) {
            sneakNSnore_HasWalked[data->playerNo] = 1;
        }
        if (sneakNSnore_HasWalked[data->playerNo] == 1) {
            if (MgPlayerStateGet(obj) == 2) {
                if (sneakNSnore_BarrelSoundStep[data->playerNo] == 0) {
                    sneakNSnore_BarrelSoundStep[data->playerNo] = 1;
                } else if (sneakNSnore_BarrelSoundStep[data->playerNo] == 1 && Hu3DMotionTimeGet(obj->model[0]) == 60.0f) {
                    HuAudFXPlayPlayerChecked(0x2BF, data->playerNo);
                    sneakNSnore_BarrelSoundStep[data->playerNo] = 2;
                }
            } else if (MgPlayerStateGet(obj) == 4) {
                if (sneakNSnore_BarrelSoundStep[data->playerNo] != 2 || !(Hu3DMotionTimeGet(obj->model[0]) >= 1.0f) ||
                    HuAudFXPlayPlayerChecked(0x2C1, data->playerNo) != -1) {
                    sneakNSnore_BarrelSoundStep[data->playerNo] = 0;
                }
            }
        }
        if (sneakNSnore_ChompObj->work[0] & 1) {
            HuPadStkY[data->padNo] = 0;
            data->speed = 0.0f;
            if (sneakNSnore_IsHeld[data->playerNo] == 0) {
                if (MgPlayerStateGet(obj) == 2) {
                    sneakNSnore_HeldFrames[data->playerNo] = Hu3DMotionTimeGet(obj->model[0]);
                } else {
                    sneakNSnore_HeldFrames[data->playerNo] = 0.0f;
                }
                sneakNSnore_IsHeld[data->playerNo] = 1;
                sneakNSnore_HeldPos[data->playerNo].x = obj->trans.x;
                sneakNSnore_HeldPos[data->playerNo].z = obj->trans.z;
            }
        } else {
            sneakNSnore_IsHeld[data->playerNo] = 0;
        }
        if (obj->work[0] & PLAYER_SEEN && !(obj->work[0] & PLAYER_CAUGHT)) {
            obj->trans.x = sneakNSnore_ChompObj->trans.x + 50.0f;
            obj->trans.y = sneakNSnore_ChompObj->trans.y + 50.0f;
            obj->trans.z = sneakNSnore_ChompObj->trans.z + 50.0f;
            obj->rot.z += 10.0f;
            if (obj->rot.z >= 90.0f) {
                obj->rot.z = 90.0f;
            }
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            if (sneakNSnore_CaughtStep[data->playerNo] == 1) {
                MgPlayerMotionSet(obj, 38);
                omVibrate(data->playerNo, 20, 0, 20);
                sneakNSnore_CaughtStep[data->playerNo] = 2;
                CharFXPlayPlayer(0x2C3, data->playerNo);
            }
            MgPlayerHitFlagSet(obj, 0, 1);
            MgPlayerHitFlagSet(obj, 1, 1);
        } else if (obj->work[0] & PLAYER_CAUGHT) {
            if (sneakNSnore_IsCaughtSoundOn[data->playerNo] == 0) {
                CharFXPlayPlayer(0x2CA, data->playerNo);
                sneakNSnore_IsCaughtSoundOn[data->playerNo] = 1;
            }
            obj->trans.y -= 15.0f;
            obj->trans.x -= 10.0f;
            if (obj->trans.x < sneakNSnore_ChompObj->trans.x) {
                obj->trans.x = sneakNSnore_ChompObj->trans.x;
            }
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            obj->rot.z -= 30.0f;
            if (obj->rot.z < 0.0f) {
                obj->rot.z = 0.0f;
            }
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else if (sneakNSnore_IsLandSoundOn[data->playerNo] == 0 && obj->trans.y < 50.0f && HuAudFXPlay(0x2D0) != -1) {
                sneakNSnore_IsLandSoundOn[data->playerNo] = 1;
            }
        }
        if (mgPlayStat == 1 && data->playerNo == 3) {
            for (i = 0; i < 4; i++) {
                if (sneakNSnore_SwitchState[MgPlayerObjs[i]->work[1]] == 2 && MgPlayerObjs[i]->trans.z <= -430.0f) {
                    MgPlayerObjs[i]->trans.z = -450.0f;
                    MgPlayerObjs[i]->work[0] |= PLAYER_AWAY;
                    Hu3DModelPosSet(MgPlayerObjs[i]->model[1], MgPlayerObjs[i]->trans.x, MgPlayerObjs[i]->trans.y - 5.0f,
                                  MgPlayerObjs[i]->trans.z);
                    MgPlayerHitFlagSet(MgPlayerObjs[i], 0, 1);
                    MgPlayerHitFlagSet(MgPlayerObjs[i], 1, 1);
                }
            }
            if (MgPlayerObjs[0]->work[0] & PLAYER_AWAY || MgPlayerObjs[1]->work[0] & PLAYER_AWAY ||
                MgPlayerObjs[2]->work[0] & PLAYER_AWAY || MgPlayerObjs[3]->work[0] & PLAYER_AWAY) {
                MgPlayStatFinishSet();
                for (i = 0; i < 4; i++) {
                    if (sneakNSnore_CaughtStep[i] == 1) {
                        MgPlayerMotionSwap(MgPlayerObjs[i], 0, 16);
                        MgPlayerMotionSet(MgPlayerObjs[i], 0);
                        sneakNSnore_CaughtStep[i] = 0;
                    }
                }
            }
        }
        if (mgPlayStat == 1) {
            data->unk44 = 1.2f;
            data->speed *= 0.7f;
        } else {
            HuPadStkY[data->padNo] = 0;
            data->speed = 0.0f;
        }
        if (HuPadStkY[data->padNo] > 40) {
            sneakNSnore_WalkDirs[data->padNo] = 1;
            sneakNSnore_WalkTimes[data->padNo]++;
            if (sneakNSnore_WalkTimes[data->padNo] > 30) {
                sneakNSnore_WalkTimes[data->padNo] = 30;
            }
        } else if (HuPadStkY[data->padNo] < -40) {
            sneakNSnore_WalkDirs[data->padNo] = -1;
            sneakNSnore_WalkTimes[data->padNo]++;
            if (sneakNSnore_WalkTimes[data->padNo] > 30) {
                sneakNSnore_WalkTimes[data->padNo] = 30;
            }
        } else if (sneakNSnore_WalkTimes[data->padNo] > 0) {
            if (sneakNSnore_WalkDirs[data->padNo] > 0) {
                HuPadStkY[data->padNo] = 40;
            } else if (sneakNSnore_WalkDirs[data->padNo] < 0) {
                HuPadStkY[data->padNo] = -40;
            }
            sneakNSnore_WalkTimes[data->padNo] -= 2;
            if (sneakNSnore_WalkTimes[data->padNo] < 0) {
                sneakNSnore_WalkTimes[data->padNo] = 0;
            }
        } else if (sneakNSnore_WalkTimes[data->padNo] == 0) {
            sneakNSnore_WalkDirs[data->padNo] = 0;
        }
        if (sneakNSnore_LastStickY[data->padNo] > 40 || sneakNSnore_LastStickY[data->padNo] < -40) {
            Hu3DMotionSpeedSet(obj->model[0], 0.5f);
        } else {
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        }
        if (sneakNSnore_IsHeld[data->playerNo] == 1) {
            HuPadStkY[data->padNo] = 0;
            data->speed = 0.0f;
        }
        MgPlayerMain(obj);
        if (obj->work[0] & PLAYER_CAUGHT) {
            sneakNSnore_CaughtScales[data->playerNo] -= 0.05f;
            if (sneakNSnore_CaughtScales[data->playerNo] < 0.3f) {
                sneakNSnore_CaughtScales[data->playerNo] = 0.3f;
            }
            obj->scale.x = obj->scale.y = obj->scale.z = sneakNSnore_CaughtScales[data->playerNo];
        } else if ((u32) CharFileNoTbl[gPlayers[data->playerNo].character].motionDir >> 16 == 4) {
            obj->scale.x = obj->scale.y = obj->scale.z = 0.95f;
            Hu3DModelScaleSet(obj->model[10], obj->scale.x, obj->scale.y, obj->scale.z);
        }
        if (sneakNSnore_HasWalked[data->playerNo] == 1) {
            if (MgPlayerStateGet(obj) == 2 && mgPlayStat == 1) {
                Hu3DMotionSpeedSet(obj->model[0], 2.0f);
            } else {
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            }
        }
        if (obj->work[0] == 0 && sneakNSnore_ChompObj->work[0] & 1) {
            obj->trans.x = sneakNSnore_HeldPos[data->playerNo].x;
            obj->trans.z = sneakNSnore_HeldPos[data->playerNo].z;
        }
        if (mgPlayStat == 0) {
            obj->trans.y -= 30.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
            }
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            sneakNSnore_ShadowScale += 0.02f;
            if (sneakNSnore_ShadowScale > 1.0f) {
                sneakNSnore_ShadowScale = 1.0f;
            }
            Hu3DModelScaleSet(obj->model[1], sneakNSnore_ShadowScale, sneakNSnore_ShadowScale, sneakNSnore_ShadowScale);
        } else {
            if (mgPlayStat == 1 && sneakNSnore_CaughtStep[data->playerNo] == 0) {
                MgPlayerMotionSwap(obj, 0, 16);
                MgPlayerMotionSet(obj, 0);
                sneakNSnore_CaughtStep[data->playerNo] = 1;
            }
            data->angle = 0.0f;
            HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, data->angle, data->angle, data->angle);
            if (obj->work[0] == 0 && obj->trans.z > 200.0f) {
                if (sneakNSnore_SwitchState[obj->work[1]] != 2) {
                    HuAudFXPlayPlayerChecked(0x2BD, data->playerNo);
                    HuAudFXPlay(0x2D3);
                }
                sneakNSnore_SwitchState[obj->work[1]] = 2;
            }
            if (MgPlayerStateGet(obj) != 2) {
                sneakNSnore_LastStickY[data->padNo] = HuPadStkY[data->padNo];
            }
        }
    }
}

/* the computer: moves the stick for a player */
void sneakNSnore_PlayerCom(omObjData *obj) {
    MgPlayerData *data = obj->data;
    u32 mistakes;

    switch (gPlayers[data->playerNo].cpu_difficulty) {
        case 0:
            mistakes = 50;
            break;
        case 3:
            mistakes = 1;
            break;
        default:
            mistakes = 30;
            break;
        case 2:
            mistakes = 10;
            break;
        case 1:
            mistakes = 30;
            break;
    }
    if (sneakNSnore_ChompWaking == 0) {
        sneakNSnore_ComRandoms[data->padNo] = rand8() * 100 >> 8;
    }
    if (sneakNSnore_SwitchState[obj->work[1]] == 1) {
        if (sneakNSnore_ComRandoms[data->padNo] < mistakes) {
            HuPadStkY[data->padNo] = -30;
        } else if (sneakNSnore_ChompWaking == 0) {
            if (sneakNSnore_WalkTimes[data->padNo] > 25) {
                HuPadStkY[data->padNo] = -40;
            } else {
                HuPadStkY[data->padNo] = -60;
            }
        } else {
            HuPadStkY[data->padNo] = 0;
        }
    } else if (sneakNSnore_SwitchState[obj->work[1]] == 2) {
        if (sneakNSnore_ComRandoms[data->padNo] < mistakes) {
            HuPadStkY[data->padNo] = 30;
        } else if (sneakNSnore_ChompWaking == 0) {
            if (sneakNSnore_WalkTimes[data->padNo] > 25) {
                HuPadStkY[data->padNo] = 40;
            } else {
                HuPadStkY[data->padNo] = 60;
            }
        } else {
            HuPadStkY[data->padNo] = 0;
        }
    }
}

