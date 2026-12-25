/*
 * Quicksand Cache, 1 vs 3. The player in the centre turns three rings of sand around a hole. The other three run on
 * the rings after coins and a coin bag, all of which slide to the hole. What falls in belongs to the player in the
 * centre; a player who falls in is out. The game lasts 30 seconds.
 *
 * This file has the overlay entry, the players, the figure of the opening and quicksandCache_Main with the phases
 * (enum QUICKSAND_CACHE_PHASE). The coins are in 27D810.c, the camera in 27E2B0.c, the arena and the counters in
 * 27E3F0.c.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "math.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/quicksand_cache.h"
#include "game/effect.h"
#include "game/pause.h"
#include "libfuncs.h"
#include "game/save.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

#define ITEM_COIN 3
#define ITEM_COIN_BAG 6
#define AI_FETCH 1
#define AI_CIRCLE 3
#define AI_ESCAPE 4
#define GET_PLAYER_WORK(data) ((SandPlayerWork *)(data)->gameWork)

extern s8 quicksandCache_finished;
extern s8 quicksandCache_MainF; // did the main part start
extern s8 quicksandCache_DemoEndF; // is the scene at the start over
extern s8 quicksandCache_allSunk;
extern s8 quicksandCache_phase;
extern s8 quicksandCache_DemoSinkF; // is the figure of the start under the sand
extern u32 quicksandCache_timer;
extern s8 quicksandCache_CenterTurnDir; // direction the player in the middle turns: 1 or 2
extern s8 quicksandCache_CenterTurnDirLast; // that direction in the last frame
extern s8 quicksandCache_ComStartF; // did the computer player choose its first pattern
extern s8 quicksandCache_ComDir; // direction the computer player wants
extern s8 quicksandCache_ComDirLast; // direction it wanted before
extern s32 quicksandCache_ComPatternNo; // step of the pattern of the computer player
extern u32 quicksandCache_ComTimer; // frames in this step
extern u32 quicksandCache_ComTime; // length of this step
extern char *quicksandCache_HandNameTbl[]; // name of the hand in the model of each character
extern char *quicksandCache_HandHookName; // name of the place where the hand holds on
extern s8 quicksandCache_DemoTurnF; // did the figure of the start turn
extern s8 quicksandCache_DemoFallF; // did it start to fall
extern s8 quicksandCache_DemoWaitF; // did it start to wait
extern s16 quicksandCache_DemoTimer; // frames of that scene
extern s8 quicksandCache_DemoSinkStartF; // did it start to sink
extern s16 quicksandCache_DemoSinkTimer; // frames since then
extern s32 quicksandCache_DemoEndTimer; // frames after the scene
extern s8 quicksandCache_ComLevel; // level of the computer player in the middle
extern u8 quicksandCache_ComDirNow; // direction in this step
extern u32 quicksandCache_EndTimer; // frames at the end
extern s16 quicksandCache_SandVolume; // volume of the sound of the sand
extern s16 quicksandCache_SandSe; // that sound
extern omObjData *quicksandCache_centerPlayer;
extern s8 quicksandCache_playerOrder[];
extern Vec quicksandCache_DemoSpeed; // speed of the figure of the start
extern omObjData *quicksandCache_rings;
void quicksandCache_PlayerCreate(omObjData *, s32, s32, u16, f32, f32, f32, s32);
void quicksandCache_CenterCreate(omObjData *, u32, s32, u16, f32, f32, f32);
void quicksandCache_CoinDrop(void);
void quicksandCache_DemoCoinDrop(void);
void quicksandCache_CoinInit(omObjData *);
void quicksandCache_CoinBagInit(omObjData *);
void quicksandCache_CoinBagDrop(void);
void quicksandCache_ItemsHide(void);
void quicksandCache_CameraSet(f32, f32, f32, f32, f32, f32, f32);
void quicksandCache_QuitCheck(omObjData *);
void quicksandCache_RingInit(omObjData *);
void quicksandCache_FloorInit(omObjData *);
void quicksandCache_WallInit(omObjData *);
void quicksandCache_CoinCounterCreate(void);
void quicksandCache_OvlEntry(void);
void quicksandCache_CenterPlayerInit(omObjData *obj);
void quicksandCache_Player1Init(omObjData *obj);
void quicksandCache_Player2Init(omObjData *obj);
void quicksandCache_Player3Init(omObjData *obj);
void quicksandCache_PlayerSink(omObjData *obj);
void quicksandCache_PlayerMain(omObjData *obj);
void quicksandCache_CenterComMain(omObjData *obj);
void quicksandCache_Main(omObjData *obj);
void quicksandCache_DemoFallerInit(omObjData *obj);
void quicksandCache_DemoFallerMain(omObjData *obj);
void quicksandCache_DemoFallerSink(omObjData *obj);
void quicksandCache_DemoFallerEnd(omObjData *obj);

/* "start" */
const s16 quicksandCache_StartText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 };

// Overlay entry: picks the centre player, shuffles the others and creates everything.
void quicksandCache_OvlEntry(void) {
    s16 i;
    s16 j;
    s8 a;
    s8 b;
    s8 temp;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
    case 1:
        quicksandCache_playerOrder[0] = 1;
        break;
    case 2:
        quicksandCache_playerOrder[0] = 2;
        break;
    case 3:
        quicksandCache_playerOrder[0] = 3;
        break;
    case 0:
    default:
        quicksandCache_playerOrder[0] = 0;
        break;
    }
    for (i = 1, j = 0; i < 4; i++) {
        if (quicksandCache_playerOrder[0] == j) {
            j++;
        }
        quicksandCache_playerOrder[i] = j;
        j++;
    }
    for (i = 0; i < 10; i++) {
        a = guRandom() % 3 + 1;
        b = guRandom() % 3 + 1;
        temp = quicksandCache_playerOrder[a];
        quicksandCache_playerOrder[a] = quicksandCache_playerOrder[b];
        quicksandCache_playerOrder[b] = temp;
    }
    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(30, 0);
    omSysObjInit();
    MgPhysicsInit();
    MgShadowTypeSet(1);
    Hu3DCamInit(1);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 22.2f, 80.0f, 8000.0f);
    Hu3DFogSet(0x800, 0x990, 0x40, 0x40, 0x40);
    quicksandCache_CameraSet(1000.0f, -58.0f, 0.0f, 0.0f, 0.0f, 2180.0f, 1200.0f);
    HmfLightColorSet(1, 0x60, 0x40, 0x40);
    HmfLightDirSet(1, -8.0f, -36.0f, 114.0f);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload(quicksandCache_StartText, 1);
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(5, 2, 0, -1, quicksandCache_FloorInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(5, 2, 0, -1, quicksandCache_WallInit);
    quicksandCache_rings = omAddObj(4, 6, 0, -1, quicksandCache_RingInit);
    omSetStatBit(quicksandCache_rings, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgPlayerNum = 0;
    quicksandCache_centerPlayer = omAddObj(4, 5, 39, -1, quicksandCache_CenterPlayerInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 9, 39, -1, quicksandCache_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 9, 39, -1, quicksandCache_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 9, 39, -1, quicksandCache_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = quicksandCache_centerPlayer;
    MgObjNum = 0;
    for (i = 0; i < 4; i++) {
        MgObjs[MgObjNum++] = omAddObj(2, 4, 2, -1, quicksandCache_CoinInit);
    }
    MgObjs[MgObjNum++] = omAddObj(2, 4, 2, -1, quicksandCache_CoinBagInit);
    omAddObj(4, 6, 6, -1, quicksandCache_DemoFallerInit);
    quicksandCache_CoinCounterCreate();
    omAddObj(0, 0, 0, -1, quicksandCache_QuitCheck);
    omAddObj(20, 0, 0, -1, quicksandCache_Main);
    InitFadeIn(0, 16);
}

// Creates the player in the centre.
void quicksandCache_CenterPlayerInit(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[0]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[0]].character].model[0];

    quicksandCache_CenterCreate(obj, dir, file, quicksandCache_playerOrder[0], 0.0f, 0.0f, 0.0f);
}

// Creates the first outer player at angle 0.
void quicksandCache_Player1Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[1]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[1]].character].model[0];
    f32 x = sindf(0.0f) * -500.0f;
    f32 z = cosdf(0.0f) * 500.0f;

    quicksandCache_PlayerCreate(obj, dir, file, quicksandCache_playerOrder[1], x, 2000.0f, z, 0);
}

// Creates the second outer player at angle 120.
void quicksandCache_Player2Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[2]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[2]].character].model[0];
    f32 x = sindf(120.0f) * -500.0f;
    f32 z = cosdf(120.0f) * 500.0f;

    quicksandCache_PlayerCreate(obj, dir, file, quicksandCache_playerOrder[2], x, 2000.0f, z, 1);
}

// Creates the third outer player at angle 240.
void quicksandCache_Player3Init(omObjData *obj) {
    s32 dir = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[3]].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[quicksandCache_playerOrder[3]].character].model[0];
    f32 x = sindf(240.0f) * -500.0f;
    f32 z = cosdf(240.0f) * 500.0f;

    quicksandCache_PlayerCreate(obj, dir, file, quicksandCache_playerOrder[3], x, 2000.0f, z, 2);
}

/* the player sinks into the hole in the centre */
void quicksandCache_PlayerSink(omObjData *obj) {
    MgPlayerData *data = obj->data;
    SandPlayerWork *work = GET_PLAYER_WORK(data);

    if (work->sunk == 0) {
        work->sunk = 1;
        CharFXPlayPlayer(0x111, data->playerNo);
        Hu3DMotionCopy(obj->model[0], obj->motion[38]);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    obj->trans.y -= 4.0f;
    obj->rot.y += 20.0f;
    if (obj->trans.y < -300.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = NULL;
    }
}

/* moves a player with the ring below, pulls it to the centre and slows it down there */
void quicksandCache_PlayerMove(omObjData *obj) {
    MgPlayerData *data = obj->data;
    SandPlayerWork *work = GET_PLAYER_WORK(data);
    SandRingWork *rings = quicksandCache_rings->data;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;
    f32 dist = work->dist;
    s8 ring = work->ring;
    f32 angle;
    f32 newX;
    f32 newZ;
    f32 depth;
    f32 ratio;
    f32 slow;
    f32 maxSlow;

    HuPadBtn[data->padNo] = 0;
    HuPadBtnDown[data->padNo] = 0;
    if (data->velY == 1000.0f) {
        angle = -rings->speed[ring];
        newX = cosdf(angle) * obj->trans.x + -sindf(angle) * obj->trans.z;
        newZ = sindf(angle) * obj->trans.x + cosdf(angle) * obj->trans.z;
        obj->trans.x = newX;
        obj->trans.z = newZ;
        data->angle -= angle;
        if (data->angle < 0.0f) {
            data->angle += 360.0f;
        } else if (data->angle >= 360.0f) {
            data->angle -= 360.0f;
        }
        slow = dist / 700.0f;
        ratio = slow;
        if (slow > 1.0f) {
            ratio = 1.0f;
        }
        slow = (1.0f - ratio) * 5.0f;
        if (slow < 1.0f) {
            slow = 1.0f;
        }
        if (gPlayers[data->playerNo].flags & PLAYER_IS_CPU) {
            switch (gPlayers[data->playerNo].cpu_difficulty) {
            case 0:
                maxSlow = 2.1000001f;
                break;
            case 1:
                maxSlow = 1.9999999f;
                break;
            case 2:
                maxSlow = 1.8f;
                break;
            case 3:
                maxSlow = 1.6f;
                break;
            }
            if (maxSlow < slow) {
                slow = maxSlow;
            }
        }
        HuPadStkX[data->padNo] /= slow + 0.5;
        HuPadStkY[data->padNo] /= slow + 0.5;
        work->offset.y -= 2.0f;
        depth = 1.0f - dist / 700.0f;
        depth = (depth < 0.0f) ? 0.0f : depth;
        if (work->offset.y < depth * -100.0f) {
            work->offset.y = depth * -100.0f;
        }
        if (quicksandCache_phase == PHASE_PLAY) {
            depth = 1.0f - dist / 700.0f;
            depth = (depth < 0.0f) ? 0.0f : depth;
            obj->trans.x -= x / dist * 2.9f * depth;
            obj->trans.z -= z / dist * 2.9f * depth;
        }
        work->speed = (1.0f - depth) * 1.2f;
        if (quicksandCache_phase == PHASE_PLAY) {
            if (dist < 210.0f) {
                omVibrate(data->playerNo, 20, 0, 20);
                obj->func = quicksandCache_PlayerSink;
                return;
            }
        }
    } else {
        work->offset.y = 0.0f;
    }
    MgJumpSpeed = work->speed;
    if (quicksandCache_DemoSinkF == 1) {
        f32 (*mtx)[4];

        MgPlayerMain(obj);
        mtx = HmfModelData[obj->model[0]].mtx;
        HuMtxCatTransF(mtx, &work->offset, mtx);
    } else {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        HuMtxTransVecF(HmfModelData[obj->model[0]].mtx, &work->offset);
    }
}

/* computer players: run for the nearest coin or bag, circle, or get away from the centre */
void quicksandCache_PlayerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    SandPlayerWork *work = GET_PLAYER_WORK(data);
    SandRingWork *rings = quicksandCache_rings->data;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;
    f32 dist = kmc_sqrtf(x * x + z * z);
    MgItemWork *itemWork;
    omObjData *item;
    f32 margin;
    f32 range;
    f32 coinDist;
    f32 bagDist;
    f32 dx;
    f32 dz;
    f32 len;
    f32 radius;
    f32 angle;
    s8 ring;
    s8 mode;
    s8 target;
    s8 bag;
    s8 coin;
    s8 i;
    u8 unk32;
    u8 unk31;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    u16 unk48;

    work->dist = dist;
    if (dist > 420.0f) {
        ring = 0;
    } else if (dist > 260.0f) {
        ring = 1;
    } else {
        ring = 0;
    }
    unk32 = work->unk32;
    unk38 = work->unk38;
    unk3A = work->unk3A;
    unk31 = work->unk31;
    unk3C = work->unk3C;
    unk48 = work->unk48;
    if ((gPlayers[data->playerNo].flags & PLAYER_IS_CPU) && quicksandCache_phase == PHASE_PLAY) {
        HuPadStkX[data->padNo] = 0;
        HuPadStkY[data->padNo] = 0;
        HuPadBtn[data->padNo] = 0;
        HuPadBtnDown[data->padNo] = 0;
        switch (gPlayers[data->playerNo].cpu_difficulty) {
        case 0:
            margin = 70.0f;
            range = 200.0f;
            break;
        case 1:
            margin = 50.0f;
            range = 300.0f;
            break;
        case 2:
            margin = 40.0f;
            range = 500.0f;
            break;
        case 3:
            margin = 30.0f;
            range = 1000.0f;
            break;
        default:
            range = margin = 0.0f;
            break;
        }
        bagDist = coinDist = 490000.0f;
        bag = -1;
        coin = -1;
        for (i = 0; i < 5; i++) {
            item = MgObjs[i];
            itemWork = item->data;
            if (itemWork->active != 1) {
                continue;
            }
            dx = item->trans.x - x;
            dz = item->trans.z - z;
            len = dx * dx + dz * dz;
            if (len > range * range) {
                continue;
            }
            if (z * item->trans.x + -x * item->trans.z < 0.0f) {
                continue;
            }
            if (itemWork->type == ITEM_COIN_BAG) {
                if (len <= bagDist) {
                    dx = item->trans.x;
                    dz = item->trans.z;
                    if (dx * dx + dz * dz > (margin + 260.0f) * (margin + 260.0f)) {
                        bag = i;
                        bagDist = len;
                    }
                }
            } else {
                if (len <= coinDist) {
                    dx = item->trans.x;
                    dz = item->trans.z;
                    if (dx * dx + dz * dz > (margin + 310.0f) * (margin + 310.0f)) {
                        coin = i;
                        coinDist = len;
                    }
                }
            }
        }
        if (dist < margin + 260.0f) {
            mode = AI_ESCAPE;
            if (guRandom() & 1) {
                work->dir = 0;
            } else {
                work->dir = 1;
            }
        } else if (coin > 0 || bag > 0) {
            if (coin > 0 && bag > 0) {
                if (bagDist < coinDist) {
                    target = bag;
                } else if (coinDist < 40000.0f) {
                    target = coin;
                } else {
                    target = bag;
                }
            } else if (bag > 0) {
                target = bag;
            } else {
                target = coin;
            }
            mode = AI_FETCH;
        } else {
            mode = AI_CIRCLE;
        }
        switch (mode) {
        case 0:
            break;
        case AI_CIRCLE:
            angle = (work->dir == 0) ? 30.0f : -30.0f;
            angle -= rings->speed[ring];
            dx = x * cosdf(angle) + z * -sindf(angle);
            dz = x * sindf(angle) + z * cosdf(angle);
            radius = kmc_sqrtf(dx * dx + dz * dz);
            if (radius > 0.0f) {
                dx /= radius;
                dz /= radius;
                dx *= 620.0f;
                dz *= 620.0f;
            }
            dx -= x;
            dz -= z;
            len = kmc_sqrtf(dx * dx + dz * dz);
            if (len > 20.0f) {
                dx /= len;
                dz /= len;
                work->stickX = dx * 70.0f;
                work->stickY = -dz * 70.0f;
            }
            break;
        case AI_ESCAPE:
            if (dist > 0.0f) {
                dx = x / dist;
                dz = z / dist;
                work->stickX = dx * 70.0f;
                work->stickY = -dz * 70.0f;
            }
            break;
        case AI_FETCH:
            item = MgObjs[target];
            dx = item->trans.x - x;
            dz = item->trans.z - z;
            len = kmc_sqrtf(dx * dx + dz * dz);
            if (len > 0.0f) {
                dx /= len;
                dz /= len;
                work->stickX = dx * 70.0f;
                work->stickY = -dz * 70.0f;
            }
            break;
        }
        work->unk32 = unk32;
        work->mode = mode;
        work->unk38 = unk38;
        work->ring = ring;
        work->unk31 = unk31;
        work->unk3A = unk3A;
        work->unk3C = unk3C;
        work->unk48 = unk48;
        HuPadStkX[data->padNo] = work->stickX;
        HuPadStkY[data->padNo] = work->stickY;
    }
    quicksandCache_PlayerMove(obj);
}

// Loads an outer player.
void quicksandCache_PlayerCreate(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z, s32 no) {
    MgPlayerData *data;
    SandPlayerWork *work;
    s8 i;

    MgPlayerCreate(obj, dir, file, player, 0x20AB9, 0x63D);
    data = obj->data;
    data->gameWork = (s32)HuMemAllocTag(sizeof(SandPlayerWork), OM_OBJ_TAG);
    memset((void *)data->gameWork, 0, sizeof(SandPlayerWork));
    work = GET_PLAYER_WORK(data);
    work->sunk = 0;
    work->unk01 = 0;
    work->unk02 = 0;
    work->offset.x = 0.0f;
    work->offset.y = 0.0f;
    work->offset.z = 0.0f;
    work->dist = 0.0f;
    work->speed = 1.47f;
    if (guRandom() & 1) {
        work->dir = 0;
    } else {
        work->dir = 1;
    }
    work->unk32 = 0;
    work->mode = 0;
    work->unk38 = 0;
    work->unk31 = 0;
    work->unk3A = 0;
    work->unk3C = 0;
    work->ring = 0;
    work->stickX = 0;
    work->stickY = 0;
    work->unk40 = 0.0f;
    work->unk44 = 0.0f;
    work->unk48 = 0;
    for (i = 0; i < 4; i++) {
        work->unk4A[i] = 0;
        work->unk52[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        work->unk10[i] = 0.0f;
        work->unk04[i] = 0.0f;
    }
    data->angle = 0.0f;
    MgPlayerSettingTbl[data->playerNo].unk00 = 0x2D2;
    obj->model[3] = ModelRead3(7, 0x88D);
    obj->model[4] = ModelRead3(8, 0x88D);
    obj->model[6] = ModelRead3(9, 0x88D);
    obj->model[5] = ModelRead3(10, 0x88D);
    obj->model[7] = ModelRead3(12, 0x88D);
    obj->model[8] = ModelRead3(11, 0x88D);
    MgPlayerMotionRegisterChrData(obj, 0, dir, 1, 0, 0);
    MgPlayerMotionRegisterChrData(obj, 1, dir | 1, 1, 0, 2);
    MgPlayerMotionRegisterChrData(obj, 2, dir | 2, 1, 0, 3);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 9, dir | 7, 1, 39);
    MgPlayerMotionRegisterData(obj, 16, dir | 0xE, 1, 0);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 1, 15);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, 19, dir | 0x11, 2, 0);
    MgPlayerMotionRegisterData(obj, 10, dir | 0x12, 1, 39);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x2C, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, 30, dir | 0x2F, 2, 0);
    MgPlayerMotionRegister(obj, 31, dir | 0x30, 2, 0);
    MgPlayerMotionRegister(obj, 32, dir | 0x31, 0, 0);
    MgPlayerMotionRegister(obj, 33, dir | 0x32, 2, 0);
    MgPlayerMotionRegister(obj, 34, dir | 0x33, 2, 0);
    MgPlayerMotionRegister(obj, 13, dir | 0x4F, 0, 0);
    MgPlayerMotionRegister(obj, 14, dir | 0x56, 0, 0);
    MgPlayerMotionRegister(obj, 38, dir | 0x7D, 0, 0);
    MgObjTiltStandSet(obj);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    obj->func = quicksandCache_PlayerMain;
}

/* the player in the centre turns the rings and collects what falls into the hole */
void quicksandCache_CenterMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    SandRingWork *rings = quicksandCache_rings->data;
    f32 stick = HuPadStkX[data->padNo];
    omObjData *item;
    MgItemWork *itemWork;
    u8 model;
    u8 sprite;
    s8 i;

    if (stick < 10.0f) {
        if (stick > -10.0f) {
            stick = 0.0f;
        }
    }
    if (stick < -60.0f) {
        stick = -60.0f;
    } else if (stick > 60.0f) {
        stick = 60.0f;
    }
    stick /= 60.0f;
    if (quicksandCache_phase == PHASE_PLAY) {
        rings->input = stick;
        if (stick != 0.0f) {
            quicksandCache_CenterTurnDir = (stick < 0.0f) ? 1 : 2;
        }
        if (quicksandCache_CenterTurnDir != 0 && quicksandCache_CenterTurnDir != quicksandCache_CenterTurnDirLast) {
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[38]), 0, 10, 0);
        }
        quicksandCache_CenterTurnDirLast = quicksandCache_CenterTurnDir;
    } else {
        rings->input = 0.0f;
    }
    if (quicksandCache_DemoEndF == 1) {
        for (i = 0; i < 5; i++) {
            item = MgObjs[i];
            itemWork = item->data;
            if (itemWork->active == 1 && itemWork->timer != 0) {
                f32 x = item->trans.x;
                f32 z = item->trans.z;

                if (kmc_sqrtf(x * x + z * z) < 190.0f) {
                    itemWork->active = 0;
                    itemWork->timer = 0;
                    Hu3DModelAttrChange(item->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(item->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    sprite = itemWork->sprites[3];
                    model = item->model[3];
                    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                    HmfSprFrameSet(sprite, 0);
                    HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
                    Hu3DModelPosSet(model, item->trans.x, item->trans.y, item->trans.z);
                    Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
                    switch (itemWork->type) {
                    case ITEM_COIN:
                        gPlayers[data->playerNo].coins_mg += 1;
                        HuAudFXPlay(9);
                        break;
                    case ITEM_COIN_BAG:
                        gPlayers[data->playerNo].coins_mg += 5;
                        HuAudFXPlay(21);
                        omVibrate(data->playerNo, 2, 3, 10);
                        break;
                    }
                }
            }
        }
    }
}

/* how long a computer player keeps turning, and in which direction (0: not at all) */
const s16 quicksandCache_ComTimeTbl[4][6] = {
    { 30, 25, 30, 25, 35, 30 },
    { 20, 25, 20, 25, 20, 30 },
    { 10, 25, 20, 15, 10, 20 },
    { 10, 20, 15, 10, 10, 15 }
};
const u8 quicksandCache_ComDirTbl[4][6] = {
    { 1, 0, 0, 2, 1, 0 },
    { 1, 2, 1, 0, 2, 0 },
    { 2, 1, 2, 1, 2, 0 },
    { 1, 2, 1, 1, 2, 2 }
};

// Steers the centre player if it is a computer player, then runs it.
void quicksandCache_CenterComMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    MgPlayerData *others[4];
    SandPlayerWork *works[4];
    s8 sunkNum;
    s8 i;

    for (i = 0; i < 3; i++) {
        others[i] = MgPlayerObjs[i]->data;
        works[i] = GET_PLAYER_WORK(others[i]);
    }
    quicksandCache_ComLevel = gPlayers[data->playerNo].cpu_difficulty;
    if (quicksandCache_ComStartF == 0) {
        quicksandCache_ComPatternNo = guRandom() % 6;
        quicksandCache_ComDirNow = quicksandCache_ComDirTbl[quicksandCache_ComLevel][quicksandCache_ComPatternNo];
        quicksandCache_ComTime = quicksandCache_ComTimeTbl[quicksandCache_ComLevel][quicksandCache_ComPatternNo];
        quicksandCache_ComTimer = 0;
        quicksandCache_ComStartF = 1;
    }
    if (gPlayers[data->playerNo].flags & PLAYER_IS_CPU) {
        HuPadStkX[data->padNo] = 0;
        HuPadStkY[data->padNo] = 0;
        if (quicksandCache_ComTimer > quicksandCache_ComTime) {
            quicksandCache_ComDirLast = quicksandCache_ComDir;
            quicksandCache_ComPatternNo = guRandom() % 6;
            quicksandCache_ComDir = quicksandCache_ComDirTbl[quicksandCache_ComLevel][quicksandCache_ComPatternNo];
            quicksandCache_ComTime = quicksandCache_ComTimeTbl[quicksandCache_ComLevel][quicksandCache_ComPatternNo];
            quicksandCache_ComTimer = 0;
        }
        sunkNum = 0;
        for (i = 0; i < 3; i++) {
            if (works[i]->sunk == 1) {
                sunkNum++;
            }
        }
        if (sunkNum < 3 && quicksandCache_ComDir != 0) {
            if (quicksandCache_ComDir == 2) {
                if (quicksandCache_ComDirLast == quicksandCache_ComDir) {
                    HuPadStkX[data->padNo] = -70;
                } else {
                    HuPadStkX[data->padNo] = 70;
                }
            } else {
                if (quicksandCache_ComDirLast != quicksandCache_ComDir) {
                    HuPadStkX[data->padNo] = -70;
                } else {
                    HuPadStkX[data->padNo] = 70;
                }
            }
        }
        quicksandCache_ComTimer++;
    }
    quicksandCache_CenterMain(obj);
}

// Loads the centre player.
void quicksandCache_CenterCreate(omObjData *obj, u32 dir, s32 file, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *data;
    s32 character;

    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->padNo = gPlayers[player].port;
    obj->model[0] = ModelRead3(0x80081, 0x20AB9);
    obj->model[1] = ModelRead3(1, 0x20AB9);
    obj->model[2] = ModelRead3(dir | file, 0x20AB9);
    character = (dir >> 16) - 2;
    Hu3DModelObjLink(obj->model[2], quicksandCache_HandNameTbl[character], obj->model[0], quicksandCache_HandHookName);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    data->playerNo = player;
    data->motionLockF = 7;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->velY = 1000.0f;
    data->stateFlags = 0;
    data->radius = 180.0f;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitFlagSet(obj, 0, 1);
    MotionRead(obj, 0, 0x80083);
    MotionRead(obj, 13, 0x80087);
    MotionRead(obj, 14, 0x80088);
    MotionRead(obj, 38, 0x8008A);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelPosSet(obj->model[2], x, y, z);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.333333f;
    obj->rot.x = 330.0f;
    guTranslateF(HmfModelData[obj->model[0]].mtx, 0.0f, -80.0f, 0.0f);
    obj->func = quicksandCache_CenterComMain;
}

// Text that the tables of this overlay point to
const char quicksandCache_Str_C002_000b_bmerge10_1[] = "C002_000b-bmerge10_1";
const char quicksandCache_Str_c005_000_bmerge1[] = "c005_000-bmerge1";
const char quicksandCache_Str_Luigi1_atama_1[] = "Luigi1-atama_1";
const char quicksandCache_Str_c003_000_head_1[] = "c003_000-head_1";
const char quicksandCache_Str_c001_000_atama_2[] = "c001_000-atama_2";
const char quicksandCache_Str_atama_2[] = "atama_2";
const char quicksandCache_Str_21_kimoti_1b_atama_3[] = "21_kimoti_1b-atama_3";

/* runs the minigame from the start message to the return to the board */
void quicksandCache_Main(omObjData *obj) {
    MgPlayerData *datas[4];
    SandPlayerWork *works[4];
    MgPlayerData *data;
    s8 winners;
    s8 player;
    s8 i;

    MgPlayStatUpdate();
    for (i = 0; i < 3; i++) {
        datas[i] = MgPlayerObjs[i]->data;
        works[i] = GET_PLAYER_WORK(datas[i]);
    }
    switch (quicksandCache_phase) {
    case PHASE_INIT:
        MgPlayStatInitSet();
        quicksandCache_SandSe = HuAudFXPlay(0x2FA);
        quicksandCache_EndTimer = 0;
        quicksandCache_phase++;
        break;
    case PHASE_WAIT:
        if (quicksandCache_EndTimer++ > 30) {
            quicksandCache_MainF = 1;
            quicksandCache_phase++;
        }
        break;
    case PHASE_DEMO:
        if (quicksandCache_DemoEndF == 1) {
            HuAudSeqFadeOut(90);
            quicksandCache_EndTimer = 0;
            PlayMusic(41);
            quicksandCache_phase++;
        }
        break;
    case PHASE_DEMO_END:
        if (quicksandCache_EndTimer++ > 30) {
            GMesCreate(GMES_MES_START_A);
            quicksandCache_phase++;
        }
        break;
    case PHASE_START:
        if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
            GMesCreate(GMES_MES_TIMER, 30, 160, 24);
            GMesTimerValueSet(30);
            MgPlayStatGameSet();
            quicksandCache_phase++;
        }
        break;
    case PHASE_PLAY:
        if (quicksandCache_finished == 1) {
            HuAudSeqFadeOut(60);
            MgPlayStatFinishSet();
            quicksandCache_phase++;
        } else {
            GMesTimerValueSet(quicksandCache_timer / 30);
            if (quicksandCache_timer == 0) {
                quicksandCache_finished = 1;
                quicksandCache_allSunk = 0;
                GMesTimerEnd();
            } else {
                quicksandCache_timer--;
            }
            quicksandCache_CoinDrop();
            quicksandCache_CoinBagDrop();
            if (_CheckFlag(FLAG_COASTER) != 0) {
                for (i = 0; i < 3; i++) {
                    if (works[i]->sunk == 1 && !(gPlayers[datas[i]->playerNo].flags & PLAYER_IS_CPU)) {
                        quicksandCache_finished = 1;
                        quicksandCache_allSunk = 1;
                        GMesTimerEnd();
                    }
                }
            }
        }
        break;
    case PHASE_FINISH:
        quicksandCache_ItemsHide();
        GMesCreate(GMES_MES_FINISH_A);
        HuAudFXFadeOut(quicksandCache_SandSe, 60);
        quicksandCache_phase++;
        break;
    case PHASE_RESULT:
        if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
            MgPlayStatExitSet();
            if (_CheckFlag(FLAG_COASTER) == 0) {
                winners = 0;
                for (i = 0; i < 4; i++) {
                    if (gPlayers[quicksandCache_playerOrder[i]].coins_mg > 0) {
                        winners++;
                    }
                }
                if (winners >= 2) {
                    PlayMusic(82);
                } else {
                    PlayMusic(81);
                }
                quicksandCache_SandVolume = 168;
            } else {
                quicksandCache_SandVolume = 60;
            }
            quicksandCache_DemoSinkF = 0;
            if (_CheckFlag(FLAG_COASTER) == 0) {
                if (gPlayers[quicksandCache_playerOrder[0]].coins_mg == 0) {
                    Hu3DMotionCopy(quicksandCache_centerPlayer->model[0], quicksandCache_centerPlayer->motion[14]);
                    CharFXPlayPlayer(0xFC, quicksandCache_playerOrder[0]);
                } else {
                    Hu3DMotionCopy(quicksandCache_centerPlayer->model[0], quicksandCache_centerPlayer->motion[13]);
                    CharFXPlayPlayer(0x103, quicksandCache_playerOrder[0]);
                }
                quicksandCache_centerPlayer->rot.x = 300.0f;
            }
            if (_CheckFlag(FLAG_COASTER) == 0) {
                for (i = 0; i < 3; i++) {
                    if (works[i]->sunk == 0) {
                        if (gPlayers[quicksandCache_playerOrder[i + 1]].coins_mg == 0) {
                            Hu3DMotionCopy(MgPlayerObjs[i]->model[0], MgPlayerObjs[i]->motion[14]);
                            player = quicksandCache_playerOrder[i + 1];
                            CharVoicePlayPanPlayer(CharFileNoTbl[gPlayers[player].character].motionDir | 0x56, -1, player);
                        } else {
                            Hu3DMotionCopy(MgPlayerObjs[i]->model[0], MgPlayerObjs[i]->motion[13]);
                            player = quicksandCache_playerOrder[i + 1];
                            CharVoicePlayPanPlayer(CharFileNoTbl[gPlayers[player].character].motionDir | 0x4F, -1, player);
                        }
                        data = datas[i];
                        data->angle = 0.0f;
                        HuMtxRotXYZF(HmfModelData[MgPlayerObjs[i]->model[0]].mtx, data->angle, data->angle, data->angle);
                        HuMtxCatTransF(HmfModelData[MgPlayerObjs[i]->model[0]].mtx, &works[i]->offset, HmfModelData[MgPlayerObjs[i]->model[0]].mtx);
                    }
                }
            } else {
                for (i = 0; i < 3; i++) {
                    if (works[i]->sunk == 0) {
                        datas[i]->angle = 0.0f;
                        HuMtxRotXYZF(HmfModelData[MgPlayerObjs[i]->model[0]].mtx, 0.0f, 0.0f, 0.0f);
                        HuMtxCatTransF(HmfModelData[MgPlayerObjs[i]->model[0]].mtx, &works[i]->offset, HmfModelData[MgPlayerObjs[i]->model[0]].mtx);
                    }
                }
            }
            quicksandCache_phase++;
        }
        break;
    case PHASE_RESULT_WAIT:
        if (quicksandCache_SandVolume-- <= 0) {
            HuAudSeqFadeOut(40);
            InitFadeOut(0, 20);
            HuAudFXStopAll();
            MgPlayStatFinishSet();
            quicksandCache_phase++;
        }
        break;
    case PHASE_FADE_OUT:
        if (WipeStatGet() == 0) {
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
        break;
    }
}

// Loads the figure of the opening.
void quicksandCache_DemoFallerInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x800B0, 0x20AB9);
    obj->model[1] = ModelRead3(0xD, 0x63D);
    MotionRead(obj, 0, 0x800B0);
    MotionRead(obj, 1, 0x800B1);
    MotionRead(obj, 2, 0x800B2);
    MotionRead(obj, 3, 0x800B3);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = 310.0f;
    obj->trans.y = 900.0f;
    obj->trans.z = -350.0f;
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelScaleSet(obj->model[1], 1.5f, 1.5f, 1.5f);
    obj->func = quicksandCache_DemoFallerMain;
}

/* the opening: somebody falls onto the arena and jumps for a coin */
void quicksandCache_DemoFallerMain(omObjData *obj) {
    omObjData *item;
    MgItemWork *itemWork;
    u8 model;
    u8 sprite;
    f32 ratio;
    f32 scale;

    if (quicksandCache_MainF == 0) {
        return;
    }
    if (quicksandCache_DemoTimer == 0) {
        quicksandCache_DemoCoinDrop();
    }
    if (quicksandCache_DemoTimer++ < 70) {
        return;
    }
    if (quicksandCache_DemoWaitF == 0) {
        HuAudFXPlay(0x364);
        quicksandCache_DemoWaitF = 1;
    }
    obj->rot.y = -atan2df(obj->trans.x, -obj->trans.z);
    if (obj->trans.y >= 300.0f) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 300.0f, obj->trans.z);
        if (obj->trans.y <= 800.0f) {
            scale = (obj->trans.y - 300.0f) / 500.0f;
            scale = 1.0f - scale;
            ratio = scale;
            if (scale < 0.0f) {
                ratio = 0.0f;
            }
            scale = ratio * 1.5f;
            ratio = scale;
            if (scale >= 1.5f) {
                ratio = 1.5f;
            }
            scale = ratio;
            Hu3DModelScaleSet(obj->model[1], scale, 1.5f, scale);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    } else {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 1.5f, 1.5f, 1.5f);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    }
    if (quicksandCache_DemoTimer < 80) {
        obj->trans.y -= 60.0f;
        return;
    }
    if (quicksandCache_DemoTurnF == 0) {
        quicksandCache_DemoSpeed.x = (100.0f - obj->trans.x) / 17.0f;
        quicksandCache_DemoSpeed.y = (90.0f - obj->trans.y) / 17.0f;
        quicksandCache_DemoSpeed.z = (-190.0f - obj->trans.z) / 17.0f;
        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        quicksandCache_DemoTurnF = 1;
    }
    obj->trans.x += quicksandCache_DemoSpeed.x;
    obj->trans.y += quicksandCache_DemoSpeed.y;
    obj->trans.z += quicksandCache_DemoSpeed.z;
    if (quicksandCache_DemoFallF == 0 && quicksandCache_DemoTimer > 97) {
        item = MgObjs[0];
        itemWork = item->data;
        itemWork->active = 0;
        itemWork->timer = 0;
        Hu3DModelAttrChange(item->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(item->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        sprite = itemWork->sprites[3];
        model = item->model[3];
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprFrameSet(sprite, 0);
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        Hu3DModelPosSet(model, item->trans.x, item->trans.y, item->trans.z);
        Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
        HuAudFXPlay(9);
        quicksandCache_DemoFallF = 1;
    }
    if (quicksandCache_DemoTimer > 97) {
        obj->func = quicksandCache_DemoFallerSink;
    }
}

// The figure of the opening sinks.
void quicksandCache_DemoFallerSink(omObjData *obj) {
    if (quicksandCache_DemoSinkStartF == 0) {
        Hu3DMotionCopy(obj->model[0], 2);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HuAudFXPlay(0x363);
        quicksandCache_DemoSinkStartF = 1;
    }
    obj->trans.y -= 4.0f;
    obj->rot.y += 20.0f;
    quicksandCache_DemoSinkTimer++;
    if (quicksandCache_DemoSinkTimer > 30) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = quicksandCache_DemoFallerEnd;
        quicksandCache_DemoSinkF = 1;
    }
}

// Ends the opening.
void quicksandCache_DemoFallerEnd(omObjData *obj) {
    if (quicksandCache_DemoEndTimer++ > 1) {
        quicksandCache_DemoEndF = 1;
        obj->func = NULL;
    }
}
