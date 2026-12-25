/*
 * Tile Driver, 4 players. Everybody has a board of nine tiles with three colors. A ground pound turns the tile below
 * to its next color. The first board that shows only the color of the goal wins 10 coins; the time is 60 seconds.
 *
 * Objects: the goal board, which picks the color in the opening, and a board and a player in each of the four parts of
 * the screen, each with its own camera. tileDriver_phase holds the phase; tasks ask for the next one and
 * tileDriver_NextPhase goes there.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/gamemes.h"
#include "game/util.h"
#include "game/mgactor.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

// tileDriver_phase
enum TILE_DRIVER_PHASE {
    PHASE_INTRO,
    PHASE_START,
    PHASE_PLAY,
    PHASE_FINISH, // a board is done or the time is up
    PHASE_RESULT,
    PHASE_FADE_OUT
};

/* which of its win and lose motions a player uses */
typedef struct TilePose {
    /* 0x00 */ u8 win;
    /* 0x01 */ u8 lose;
} TilePose;

typedef struct TileViewport {
    /* 0x00 */ f32 scale[3];
    /* 0x0C */ f32 trans[3];
} TileViewport; // sizeof 0x18

extern s16 tileDriver_timer;
extern s8 tileDriver_phaseStep;
extern omObjData *tileDriver_BackgroundObj; // object of the background
extern u8 tileDriver_phase;
extern f32 tileDriver_ScissorTbl[][4]; // part of the screen of each camera
extern TileViewport tileDriver_ViewportTbl[]; // viewport of each camera
extern Vec tileDriver_BoardPosTbl[]; // places of the parts of a board
extern Vec tileDriver_GoalTileOfs[]; // places of the tiles of the pattern to copy
extern Vec tileDriver_tilePos[];
extern u16 tileDriver_TileFile[]; // models of the tiles
extern s32 tileDriver_CharDirTbl[]; // folder of the motions of each character
extern u16 tileDriver_EndMotionTbl[]; // winning and losing motions
extern u8 tileDriver_MainF; // did the main part start
extern TilePose tileDriver_PlayerPose[]; // result and pose of each player
extern s16 tileDriver_cameraTimer;
extern s16 tileDriver_GoalShade; // brightness of the pattern
extern u8 tileDriver_colors[5][9];
extern u8 tileDriver_GoalTurnF[]; // which tiles of the pattern have turned
extern u8 tileDriver_finished;
extern u8 tileDriver_done[];
extern u8 tileDriver_colorCount[2][3];
extern u8 tileDriver_turning[4][9];
extern u8 tileDriver_winner;
extern s8 tileDriver_WinnerMusicF; // was the end already prepared
extern s16 tileDriver_Anims[]; // pictures of the sprites
extern MgActor tileDriver_actors[];
extern s16 tileDriver_BackgroundGroup; // sprite of the background
extern MgActor tileDriver_BoardWork[]; // the boards of the players

void tileDriver_Init(void);
void tileDriver_Exit(omObjData *obj);
void tileDriver_ExitWait(omObjData *obj);
f32 tileDriver_Atan(f32 x);
void tileDriver_VecToPolar(Vec *from, Vec *to, Vec *out);
void tileDriver_TimerMain(omObjData *obj);
void tileDriver_BackgroundInit(omObjData *obj);
void tileDriver_LogoMain(omObjData *obj);
void tileDriver_GoalShadeInit(omObjData *obj);
void tileDriver_GoalInit(omObjData *obj);
void tileDriver_AnimClear(void);
void tileDriver_InitWork(void);
void tileDriver_Main(omObjData *obj);
void tileDriver_CameraMain(void);
void tileDriver_IntroWait(omObjData *obj);
void tileDriver_BoardInit(omObjData *obj);
void tileDriver_OvlEntry(void);
void tileDriver_BackgroundMain(omObjData *obj);
void tileDriver_LogoInit(omObjData *obj);
void tileDriver_GoalShadeMain(omObjData *obj);
void tileDriver_PlayerMain(omObjData *obj);
void tileDriver_PlayerInit(omObjData *obj);
void tileDriver_BoardMain(omObjData *obj);
void tileDriver_GoalMain(omObjData *obj);
void tileDriver_ResultWait(omObjData *obj);
void tileDriver_ResultShow(omObjData *obj);
void tileDriver_FinishWait(omObjData *obj);
void tileDriver_TimerStart(omObjData *obj);
void tileDriver_StartWait(omObjData *obj);
void tileDriver_QuitCheck(omObjData *obj);
void tileDriver_Setup(omObjData *obj);
void tileDriver_ActorClear(void);

// Overlay entry: calls tileDriver_Init.
void tileDriver_OvlEntry(void) {
    tileDriver_Init();
}

// Sets the five cameras by phase.
void tileDriver_CameraMain(void) {
    MgActor *actor;
    f32 distStep;
    f32 rotStep;
    f32 heightStep;
    f32 stepX;
    f32 stepZ;
    s16 i;

    switch (tileDriver_phase) {
        case PHASE_INTRO:
            for (i = 0; i < 4; i++) {
                CZoomM[i] = 1500.0f;
                CRotM[i].x = 315.0f;
                CRotM[i].y = 0.0f;
                CRotM[i].z = 0.0f;
                CenterM[i].x = 0.0f;
                CenterM[i].y = 0.0f;
                CenterM[i].z = 50.0f;
            }
            if (tileDriver_timer >= 60) {
                CZoomM[4] = 1500.0f;
                CRotM[4].x = 315.0f;
                CRotM[4].y = 0.0f;
                CRotM[4].z = 0.0f;
            } else if (tileDriver_timer >= 30 && tileDriver_timer < 60) {
                rotStep = 1.5f;
                CZoomM[4] = 1500.0f;
                CRotM[4].x = (tileDriver_timer - 30) * rotStep + 270.0f;
                CRotM[4].y = 0.0f;
                CRotM[4].z = 0.0f;
            } else {
                CZoomM[4] = 1500.0f;
                CRotM[4].x = 270.0f;
                CRotM[4].y = 0.0f;
                CRotM[4].z = 0.0f;
            }
            break;
        case PHASE_FINISH:
            if (_CheckFlag(FLAG_COASTER)) {
                for (i = 0; i < 4; i++) {
                    CZoomM[i] = 1500.0f;
                    CRotM[i].x = 315.0f;
                    CRotM[i].y = 0.0f;
                    CRotM[i].z = 0.0f;
                    CenterM[i].x = 0.0f;
                    CenterM[i].y = 0.0f;
                    CenterM[i].z = 50.0f;
                }
            } else {
                distStep = 20.0f;
                rotStep = 1.0f;
                heightStep = 3.0f;
                if (tileDriver_cameraTimer > 0) {
                    for (i = 0; i < 4; i++) {
                        actor = &tileDriver_actors[i];
                        if (actor->obj != NULL) {
                            stepX = actor->obj->trans.x / 30.0f;
                            stepZ = (actor->obj->trans.z - 50.0f) / 30.0f;
                            CZoomM[i] = 1500.0f - distStep * (30 - tileDriver_cameraTimer);
                            CRotM[i].x = rotStep * (30 - tileDriver_cameraTimer) + 315.0f;
                            CRotM[i].y = 0.0f;
                            CRotM[i].z = 0.0f;
                            CenterM[i].x = stepX * (30 - tileDriver_cameraTimer) + 0.0f;
                            CenterM[i].y = heightStep * (30 - tileDriver_cameraTimer) + 0.0f;
                            CenterM[i].z = stepZ * (30 - tileDriver_cameraTimer) + 50.0f;
                        }
                    }
                } else {
                    for (i = 0; i < 4; i++) {
                        actor = &tileDriver_actors[i];
                        if (actor->obj != NULL) {
                            CZoomM[i] = 900.0f;
                            CRotM[i].x = 345.0f;
                            CRotM[i].y = 0.0f;
                            CRotM[i].z = 0.0f;
                            CenterM[i].x = actor->obj->trans.x;
                            CenterM[i].y = 90.0f;
                            CenterM[i].z = actor->obj->trans.z;
                        }
                    }
                }
            }
            CZoomM[4] = 1500.0f;
            CRotM[4].x = 270.0f;
            CRotM[4].y = 0.0f;
            CRotM[4].z = 0.0f;
            break;
        case PHASE_RESULT:
        case PHASE_FADE_OUT:
            if (_CheckFlag(FLAG_COASTER)) {
                for (i = 0; i < 4; i++) {
                    CZoomM[i] = 1500.0f;
                    CRotM[i].x = 315.0f;
                    CRotM[i].y = 0.0f;
                    CRotM[i].z = 0.0f;
                    CenterM[i].x = 0.0f;
                    CenterM[i].y = 0.0f;
                    CenterM[i].z = 50.0f;
                }
            } else {
                for (i = 0; i < 4; i++) {
                    actor = &tileDriver_actors[i];
                    if (actor->obj != NULL) {
                        CZoomM[i] = 900.0f;
                        CRotM[i].x = 345.0f;
                        CRotM[i].y = 0.0f;
                        CRotM[i].z = 0.0f;
                        CenterM[i].x = actor->obj->trans.x;
                        CenterM[i].y = 90.0f;
                        CenterM[i].z = actor->obj->trans.z;
                    }
                }
            }
            CZoomM[4] = 1500.0f;
            CRotM[4].x = 270.0f;
            CRotM[4].y = 0.0f;
            CRotM[4].z = 0.0f;
            break;
        default:
            for (i = 0; i < 4; i++) {
                CZoomM[i] = 1500.0f;
                CRotM[i].x = 315.0f;
                CRotM[i].y = 0.0f;
                CRotM[i].z = 0.0f;
                CenterM[i].x = 0.0f;
                CenterM[i].y = 0.0f;
                CenterM[i].z = 50.0f;
            }
            CZoomM[4] = 1500.0f;
            CRotM[4].x = 270.0f;
            CRotM[4].y = 0.0f;
            CRotM[4].z = 0.0f;
            break;
    }
    CenterM[4].x = 0.0f;
    CenterM[4].y = 0.0f;
    CenterM[4].z = 0.0f;
}

// Keeps the background picture in place.
void tileDriver_BackgroundMain(omObjData *obj) {
    SprPosSet(tileDriver_BackgroundGroup, 0, 160, 120);
}

// Loads the background picture and the floor area.
void tileDriver_BackgroundInit(omObjData *obj) {
    MgObjWork *work;
    f32 range;

    tileDriver_Anims[0] = espFileLoad(0x470000);
    tileDriver_BackgroundGroup = SprCreate(1, 0);
    SprAttrReset(tileDriver_BackgroundGroup, 0, -1);
    SprScaleSet(tileDriver_BackgroundGroup, 0, 1.0f, 1.0f);
    SprAnimSet(tileDriver_BackgroundGroup, 0, tileDriver_Anims[0], 0);
    SprBankSet(tileDriver_BackgroundGroup, 0, 0);
    SprAttrSet(tileDriver_BackgroundGroup, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(tileDriver_BackgroundGroup, 0, 160, 120);
    HuSprAnmModeSet(tileDriver_BackgroundGroup, 0, HUSPR_ANM_STOP);
    SprPrioSet(tileDriver_BackgroundGroup, 0, 0xFFF0);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, MgAccelDiv);
    range = 210.00002f;
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -range, -range, range, range);
    obj->func = tileDriver_BackgroundMain;
}

// Creates the background object.
void tileDriver_BackgroundCreate(void) {
    omObjData *obj = omAddObj(10, 0, 0, -1, tileDriver_BackgroundInit);

    tileDriver_BackgroundObj = obj;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Moves the model 0x470001 when the goal is shown.
void tileDriver_LogoMain(omObjData *obj) {
    if (tileDriver_phase == PHASE_START) {
        obj->trans.y = 400.0f;
        obj->scale.x = obj->scale.y = 0.6f;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    }
}

// Loads the model 0x470001.
void tileDriver_LogoInit(omObjData *obj) {
    obj->model[0] = ModelRead(0x470001, 0x2699);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 16);
    obj->func = tileDriver_LogoMain;
}

// Creates that object.
void tileDriver_LogoCreate(void) {
    omObjData *obj = omAddObj(400, 1, 0, -1, tileDriver_LogoInit);

    obj->work[0] = 20;
    tileDriver_actors[20].obj = obj;
}

// Fades the model 0x470002 out during the intro.
void tileDriver_GoalShadeMain(omObjData *obj) {
    switch (tileDriver_phase) {
        case PHASE_INTRO:
            if (tileDriver_timer < 45) {
                tileDriver_GoalShade -= 5;
            }
            if (tileDriver_GoalShade > 0) {
                Hu3DModelTPLvlSet(obj->model[0], tileDriver_GoalShade);
                break;
            }
            /* fall through */
        case PHASE_START:
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            break;
    }
}

// Loads the model 0x470002.
void tileDriver_GoalShadeInit(omObjData *obj) {
    obj->model[0] = ModelRead(0x470002, 0x26A9);
    Hu3DModelColorChangeInit(obj->model[0]);
    obj->trans.x = obj->trans.z = 0.0f;
    tileDriver_GoalShade = 150;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelTPLvlSet(obj->model[0], tileDriver_GoalShade);
    Hu3DModelCameraSet(obj->model[0], 16);
    obj->func = tileDriver_GoalShadeMain;
}

// Creates that object.
void tileDriver_GoalShadeCreate(void) {
    omObjData *obj = omAddObj(400, 1, 0, -1, tileDriver_GoalShadeInit);

    obj->work[0] = 20;
    tileDriver_actors[20].obj = obj;
}

// Clears the pad input of a player.
void tileDriver_PadClear(u8 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

/* steers a computer player */
void tileDriver_ComMain(omObjData *obj) {
    MgActor *actor = &tileDriver_actors[obj->work[0]];
    MgPlayerData *data = obj->data;
    Vec from;
    Vec to;
    Vec polar;
    f32 half = 67.5f;
    u8 start;
    s16 tile;
    s16 i;

    if (data->velY == 1000.0f) {
        for (i = 0; i < 9; i++) {
            if (tileDriver_tilePos[i].x - half < obj->trans.x && obj->trans.x <= half + tileDriver_tilePos[i].x && tileDriver_tilePos[i].z - half < obj->trans.z && obj->trans.z <= half + tileDriver_tilePos[i].z) {
                break;
            }
        }
        if (i >= 9) {
            return;
        }
        if (tileDriver_colors[obj->work[0]][i] != tileDriver_colors[4][4]) {
            if ((rand8() % 20) < actor->unk24) {
                HuPadBtnDown[data->padNo] |= A_BUTTON;
                actor->workS[0] = 0;
                actor->workS[1] = 0;
                actor->unk2A = 0;
            }
        } else if ((rand8() << 8 | rand8()) % 500 < actor->unk28) {
            HuPadBtnDown[data->padNo] |= A_BUTTON;
            actor->workS[0] = 0;
            actor->workS[1] = 0;
            actor->unk2A = 0;
        } else if (actor->unk2A == 1) {
            HuPadStkX[data->padNo] = actor->workS[0];
            HuPadStkY[data->padNo] = actor->workS[1];
        } else {
            start = rand8() % 9;
            for (i = 0, tile = start; i < 9; i++, tile++) {
                tile = (tile < 9) ? tile : 0;
                if (tileDriver_colors[obj->work[0]][tile] != tileDriver_colors[4][4]) {
                    from.x = obj->trans.x;
                    from.y = 0.0f;
                    from.z = obj->trans.z;
                    to.x = tileDriver_tilePos[tile].x;
                    to.y = 0.0f;
                    to.z = tileDriver_tilePos[tile].z;
                    tileDriver_VecToPolar(&from, &to, &polar);
                    actor->workS[0] = sindf(polar.z) * actor->workS[2];
                    actor->workS[1] = cosdf(polar.z) * -actor->workS[2];
                    actor->unk2A = 1;
                    break;
                }
            }
        }
    } else if (obj->trans.y > actor->workF[0]) {
        if ((rand8() % 10) < actor->unk26) {
            HuPadBtnDown[data->padNo] |= Z_TRIG;
        }
    } else {
        HuPadBtn[data->padNo] |= A_BUTTON;
    }
}

// Runs a player; a ground pound turns the tile under it.
void tileDriver_PlayerMain(omObjData *obj) {
    MgActor *actor = &tileDriver_actors[obj->work[0]];
    MgPlayerData *data = obj->data;
    f32 half = 67.5f;
    u8 boardNo = obj->work[0] + 10;
    MgActor *board;
    s16 i;

    switch (tileDriver_phase) {
        case PHASE_INTRO:
        case PHASE_START:
        case PHASE_FADE_OUT:
            tileDriver_PadClear(obj->work[0]);
            break;
        case PHASE_PLAY:
            if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
                tileDriver_PadClear(obj->work[0]);
                tileDriver_ComMain(obj);
            }
            if (data->actionFlags & 0x200) {
                if (kmc_sqrtf(obj->trans.x * obj->trans.x) < 185.0f && kmc_sqrtf(obj->trans.z * obj->trans.z) < 185.0f) {
                    MgJumpSpeed = 2.5f;
                    if ((data->stateFlags & 0x80) && (u16)actor->unk20 == 0) {
                        if (!(gPlayers[obj->work[0]].flags & PLAYER_IS_CPU)) {
                            omVibrate(obj->work[0], 10, 0, 10);
                        }
                        for (i = 0; i < 9; i++) {
                            if (tileDriver_tilePos[i].x - half < obj->trans.x && obj->trans.x <= half + tileDriver_tilePos[i].x && tileDriver_tilePos[i].z - half < obj->trans.z && obj->trans.z <= half + tileDriver_tilePos[i].z) {
                                tileDriver_turning[obj->work[0]][i] = 1;
                                actor->unk20 = 1;
                                board = &tileDriver_actors[boardNo];
                                if (board->obj != NULL) {
                                    board->workF[0] = 360.0f;
                                    board->workF[2] = tileDriver_colors[obj->work[0]][i] * 120.0f;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            break;
        case PHASE_FINISH:
            tileDriver_PadClear(obj->work[0]);
            if ((data->actionFlags & 2) && data->angle != 0.0f) {
                if (data->angle < 0.0f) {
                    data->angle += 30.0f;
                    if (data->angle >= 0.0f) {
                        data->angle = 0.0f;
                    }
                } else {
                    data->angle -= 30.0f;
                    if (data->angle <= 0.0f) {
                        data->angle = 0.0f;
                    }
                }
            }
            break;
        case PHASE_RESULT:
            tileDriver_PadClear(obj->work[0]);
            if (!_CheckFlag(FLAG_COASTER) && actor->unk22 == 0) {
                if (tileDriver_finished == 1 && obj->work[0] == tileDriver_winner) {
                    MgPlayerMotionSet(obj, 13);
                    CharVoicePlay(tileDriver_CharDirTbl[gPlayers[obj->work[0]].character] | tileDriver_EndMotionTbl[tileDriver_PlayerPose[obj->work[0]].win]);
                } else {
                    MgPlayerMotionSet(obj, 14);
                }
                actor->unk22 = 1;
            }
            break;
    }
    MgPlayerMain(obj);
    MgJumpSpeed = 1.3f;
}

// Loads a player.
void tileDriver_PlayerInit(omObjData *obj) {
    MgActor *actor = &tileDriver_actors[obj->work[0]];
    s32 bodyAttr = 0x226B9;
    s32 shadowAttr = 0x20A9;
    u8 character = gPlayers[obj->work[0]].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 file = CharFileNoTbl[character].model[2];
    MgPlayerData *data;
    u8 camera;

    MgPhysicsInit();
    MgPlayerCreate(obj, dir, file, obj->work[0], bodyAttr, shadowAttr);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    data = obj->data;
    data->hitFunc = NULL;
    obj->model[3] = ModelRead3(7, 0x26BD);
    obj->model[4] = ModelRead3(8, 0x26BD);
    obj->model[7] = ModelRead3(12, 0x26BD);
    obj->model[8] = ModelRead3(11, 0x26BD);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 8, dir | 6, 1, 27);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 1, 15);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x2C, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegisterData(obj, 32, dir | 0x31, 0, 0);
    if ((rand8() & 0x7F) < 128) {
        MgPlayerMotionRegisterData(obj, 13, dir | 0x4E, 1, 120);
        tileDriver_PlayerPose[obj->work[0]].win = 0;
    } else {
        MgPlayerMotionRegisterData(obj, 13, dir | 0x4F, 1, 120);
        tileDriver_PlayerPose[obj->work[0]].win = 1;
    }
    if ((rand8() & 0x7F) < 128) {
        MgPlayerMotionRegisterData(obj, 14, dir | 0x55, 1, 120);
        tileDriver_PlayerPose[obj->work[0]].lose = 2;
    } else {
        MgPlayerMotionRegisterData(obj, 14, dir | 0x56, 1, 120);
        tileDriver_PlayerPose[obj->work[0]].lose = 3;
    }
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        switch (gPlayers[obj->work[0]].cpu_difficulty) {
            case 0:
                actor->unk24 = 3;
                actor->unk26 = 2;
                actor->unk28 = 4;
                actor->workS[2] = 55;
                actor->workF[0] = 180.0f;
                tileDriver_WinnerMusicF = 0;
                break;
            case 1:
                actor->unk24 = 5;
                actor->unk26 = 3;
                actor->unk28 = 3;
                actor->workS[2] = 60;
                actor->workF[0] = 160.0f;
                tileDriver_WinnerMusicF = 1;
                break;
            case 2:
                actor->unk24 = 7;
                actor->unk26 = 4;
                actor->unk28 = 2;
                actor->workS[2] = 65;
                actor->workF[0] = 140.0f;
                tileDriver_WinnerMusicF = 2;
                break;
            default:
                actor->unk24 = 9;
                actor->unk26 = 5;
                actor->unk28 = 1;
                actor->workS[2] = 70;
                actor->workF[0] = 120.0f;
                tileDriver_WinnerMusicF = 3;
                break;
        }
    }
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerMotionSet(obj, 0);
    mgPlayStat = 1;
    tileDriver_PadClear(obj->work[0]);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    camera = obj->work[0];
    Hu3DModelCameraSet(obj->model[0], 1 << camera);
    Hu3DModelCameraSet(obj->model[1], 1 << camera);
    Hu3DModelCameraSet(obj->model[3], 1 << camera);
    Hu3DModelCameraSet(obj->model[4], 1 << camera);
    Hu3DModelCameraSet(obj->model[7], 1 << camera);
    Hu3DModelCameraSet(obj->model[8], 1 << camera);
    data->stateFlags |= 0x400;
    obj->func = tileDriver_PlayerMain;
}

static inline u8 GetTilePlayerNo(s16 no) {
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

// Creates the four players.
void tileDriver_PlayerCreate(void) {
    MgActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        s32 no = i;

        actor = &tileDriver_actors[no];
        obj = omAddObj(200, 9, 60, -1, tileDriver_PlayerInit);
        obj->work[0] = GetTilePlayerNo(no);
        actor->obj = obj;
        MgPlayerObjs[MgPlayerNum] = obj;
        MgPlayerNum++;
    }
}

// Turns the tiles of a player's board.
void tileDriver_BoardMain(omObjData *obj) {
    MgActor *actor = &tileDriver_actors[obj->work[0]];
    u8 player = obj->work[0] - 10;
    MgActor *owner;
    f32 angle;
    s16 model;
    s16 i;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    for (i = 0, model = 1; i < 9; i++, model++) {
        if (tileDriver_turning[player][i] == 1) {
            actor->workF[0] -= 30.0f;
            actor->workF[1] += sindf(actor->workF[0]) * 10.0f;
            if (actor->workF[0] <= 180.0f) {
                actor->workF[2] = ST_WRAP360(actor->workF[2] + 20.0f);
            }
            if ((s32)actor->workF[2] % 120 == 20) {
                HuAudFXPlayPlayerChecked(0x2F5, player);
            }
            if (actor->workF[0] <= 0.0f) {
                actor->workF[0] = 0.0f;
                actor->workF[1] = tileDriver_BoardPosTbl[i].y;
                if (tileDriver_colors[player][i] >= 2) {
                    tileDriver_colors[player][i] = 0;
                } else {
                    tileDriver_colors[player][i]++;
                }
                actor->workF[2] = tileDriver_colors[player][i] * 120.0f;
                tileDriver_turning[player][i] = 0;
                HuAudFXPlayPlayerChecked(0x2F6, player);
                owner = &tileDriver_actors[player];
                if (owner->obj != NULL) {
                    owner->unk20 = 0;
                }
            }
            Hu3DModelPosSet(obj->model[model], tileDriver_tilePos[i].x, actor->workF[1], tileDriver_tilePos[i].z);
            Hu3DModelRotSet(obj->model[model], actor->workF[2], obj->rot.y, obj->rot.z);
        } else {
            Hu3DModelPosSet(obj->model[model], tileDriver_tilePos[i].x, tileDriver_tilePos[i].y, tileDriver_tilePos[i].z);
            angle = ST_WRAP360(tileDriver_colors[player][i] * 120.0f);
            Hu3DModelRotSet(obj->model[model], angle, obj->rot.y, obj->rot.z);
        }
        Hu3DModelScaleSet(obj->model[model], obj->scale.x, obj->scale.y, obj->scale.z);
    }
}

// Loads a board with nine tiles of random colors.
void tileDriver_BoardInit(omObjData *obj) {
    MgActor *actor = &tileDriver_actors[obj->work[0]];
    s32 attr = 0x22299;
    f32 angle;
    u8 camera;
    s16 i;
    s16 j;
    u8 color;

    obj->model[0] = ModelRead3(0x470003, attr);
    for (i = 1; i < 10; i++) {
        obj->model[i] = ModelRead3(tileDriver_TileFile[i - 1] | 0x470000, attr);
    }
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = -48.600002f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.6f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    for (i = 0; i < 9; i++) {
        if (obj->work[0] == 10) {
            color = rand8() % 3;
            if (tileDriver_colorCount[1][color] >= 4) {
                if (color == 2) {
                    color = (tileDriver_colorCount[1][0] >= 4) ? 1 : 0;
                } else {
                    color++;
                    if (tileDriver_colorCount[1][color] >= 4) {
                        if (color == 2) {
                            color = 0;
                        } else {
                            color++;
                        }
                    }
                }
            }
            tileDriver_colorCount[1][color]++;
            for (j = 0; j < 4; j++) {
                tileDriver_colors[j][i] = color;
            }
            angle = ST_WRAP360(color * 120.0f);
        } else {
            angle = ST_WRAP360(tileDriver_colors[obj->work[0] - 10][i] * 120.0f);
        }
        if (i == 0) {
            actor->workF[1] = tileDriver_BoardPosTbl[0].y;
        }
        Hu3DModelRotSet(obj->model[i + 1], angle, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[i + 1], tileDriver_tilePos[i].x, tileDriver_tilePos[i].y, tileDriver_tilePos[i].z);
        Hu3DModelScaleSet(obj->model[i + 1], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    camera = obj->work[0] - 10;
    for (i = 0; i < 10; i++) {
        Hu3DModelCameraSet(obj->model[i], 1 << camera);
    }
    obj->func = tileDriver_BoardMain;
}

// Creates the four boards.
void tileDriver_BoardCreate(void) {
    MgActor *work;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        work = &tileDriver_BoardWork[i];
        obj = omAddObj(300, 10, 0, -1, tileDriver_BoardInit);
        obj->work[0] = i + 10;
        work->obj = obj;
    }
}

// Moves the goal board into place in the intro.
void tileDriver_GoalMove(omObjData *obj) {
    f32 shrink;
    f32 step;
    s16 i;

    if (tileDriver_timer >= 60) {
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        for (i = 0; i < 9; i++) {
            Hu3DModelPosSet(obj->model[i + 1], tileDriver_GoalTileOfs[i].x * 0.15f + obj->trans.x, tileDriver_GoalTileOfs[i].y + obj->trans.y, tileDriver_GoalTileOfs[i].z * 0.15f + obj->trans.z);
            Hu3DModelScaleSet(obj->model[i + 1], obj->scale.x, obj->scale.y, obj->scale.z);
        }
    } else if (tileDriver_timer >= 30 && tileDriver_timer < 60) {
        shrink = 0.0037500001f;
        obj->scale.x -= shrink;
        obj->scale.y -= shrink;
        obj->scale.z -= shrink;
        step = 1.5f;
        obj->trans.x = 0.0f;
        obj->trans.y = -(sindf(ST_WRAP360(step * (tileDriver_timer - 30) + 270.0f)) * 1000.0f);
        obj->trans.z = cosdf(ST_WRAP360(step * (tileDriver_timer - 30) + 270.0f)) * 1000.0f;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        for (i = 0; i < 9; i++) {
            Hu3DModelPosSet(obj->model[i + 1], tileDriver_GoalTileOfs[i].x * obj->scale.x + obj->trans.x, tileDriver_GoalTileOfs[i].y + obj->trans.y, tileDriver_GoalTileOfs[i].z * obj->scale.z + obj->trans.z);
            Hu3DModelScaleSet(obj->model[i + 1], obj->scale.x, obj->scale.y, obj->scale.z);
        }
    } else {
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        for (i = 0; i < 9; i++) {
            Hu3DModelPosSet(obj->model[i + 1], tileDriver_GoalTileOfs[i].x * 0.0375f + obj->trans.x, tileDriver_GoalTileOfs[i].y + obj->trans.y, tileDriver_GoalTileOfs[i].z * 0.0375f + obj->trans.z);
            Hu3DModelScaleSet(obj->model[i + 1], obj->scale.x, obj->scale.y, obj->scale.z);
        }
    }
}

// Turns the center tile of the goal in the intro.
void tileDriver_GoalTurnCenter(omObjData *obj) {
    f32 angle;

    if (tileDriver_timer >= 130 && tileDriver_timer < 140) {
        angle = ST_WRAP360(tileDriver_colors[4][4] * 120.0f + (140 - tileDriver_timer) * 12);
        Hu3DModelRotSet(obj->model[5], angle, obj->rot.y, obj->rot.z);
        if (tileDriver_timer == 139) {
            HuAudFXPlay(0x2F5);
        }
    } else if (tileDriver_timer >= 120 && tileDriver_timer < 130) {
        angle = ST_WRAP360(tileDriver_colors[4][4] * 120.0f + 120.0f);
        Hu3DModelRotSet(obj->model[5], angle, obj->rot.y, obj->rot.z);
        if (tileDriver_timer == 129) {
            HuAudFXPlay(0x2F6);
        }
    } else if (tileDriver_timer >= 110 && tileDriver_timer < 120) {
        angle = ST_WRAP360(tileDriver_colors[4][4] * 120.0f + 120.0f + (120 - tileDriver_timer) * 12);
        Hu3DModelRotSet(obj->model[5], angle, obj->rot.y, obj->rot.z);
        if (tileDriver_timer == 119) {
            HuAudFXPlay(0x2F5);
        }
    } else if (tileDriver_timer >= 100 && tileDriver_timer < 110) {
        angle = ST_WRAP360(tileDriver_colors[4][4] * 120.0f + 240.0f);
        if (tileDriver_timer == 109) {
            HuAudFXPlay(0x2F6);
        }
    } else if (tileDriver_timer >= 90 && tileDriver_timer < 100) {
        angle = ST_WRAP360(tileDriver_colors[4][4] * 120.0f + 240.0f + (100 - tileDriver_timer) * 12);
        Hu3DModelRotSet(obj->model[5], angle, obj->rot.y, obj->rot.z);
        if (tileDriver_timer == 99) {
            HuAudFXPlay(0x2F5);
        }
    } else {
        angle = ST_WRAP360(tileDriver_colors[4][4] * 120.0f);
        Hu3DModelRotSet(obj->model[5], angle, obj->rot.y, obj->rot.z);
        tileDriver_GoalTurnF[4] = 1;
        if (tileDriver_timer == 89) {
            HuAudFXPlay(0x2F6);
        }
    }
}

// Turns the other tiles until all show the goal color.
void tileDriver_GoalTurnRest(omObjData *obj) {
    f32 angle;
    s16 i;

    if (tileDriver_timer >= 75 && tileDriver_timer < 90) {
        for (i = 0; i < 9; i++) {
            if (tileDriver_GoalTurnF[i] == 0) {
                angle = ST_WRAP360(tileDriver_colors[4][i] * 120.0f + (90 - tileDriver_timer) * 24);
                Hu3DModelRotSet(obj->model[i + 1], angle, obj->rot.y, obj->rot.z);
                if (tileDriver_timer == 85 || tileDriver_timer == 80 || tileDriver_timer == 75) {
                    if (angle / 120.0f == tileDriver_colors[4][4]) {
                        tileDriver_colors[4][i] = tileDriver_colors[4][4];
                        tileDriver_GoalTurnF[i] = 1;
                    }
                }
            }
        }
        if (tileDriver_timer == 85 || tileDriver_timer == 80 || tileDriver_timer == 75) {
            HuAudFXPlay(0x2F6);
        } else if (tileDriver_timer == 89 || tileDriver_timer == 84 || tileDriver_timer == 79) {
            HuAudFXPlay(0x2F5);
        }
    }
    if (tileDriver_timer == 74) {
        switch (tileDriver_colors[4][4]) {
            case 0:
                HuAudFXPlay(0x2F8);
                break;
            case 1:
                HuAudFXPlay(0x2F7);
                break;
            default:
                HuAudFXPlay(0x2F9);
                break;
        }
    }
}

// Runs the goal board.
void tileDriver_GoalMain(omObjData *obj) {
    s16 i;

    switch (tileDriver_phase) {
        case PHASE_INTRO:
            tileDriver_GoalMove(obj);
            tileDriver_GoalTurnCenter(obj);
            tileDriver_GoalTurnRest(obj);
            break;
        case PHASE_START:
            for (i = 0; i < 10; i++) {
                Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            Hu3DModelPosSet(obj->model[tileDriver_colors[4][4] + 10], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelRotSet(obj->model[tileDriver_colors[4][4] + 10], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DModelScaleSet(obj->model[tileDriver_colors[4][4] + 10], obj->scale.x, obj->scale.y, obj->scale.z);
            Hu3DModelAttrChange(obj->model[tileDriver_colors[4][4] + 10], HU3D_ATTR_DISPOFF, 0);
            break;
    }
}

// Loads the goal board and picks its color.
void tileDriver_GoalInit(omObjData *obj) {
    u16 goalFile[3] = { 13, 14, 15 };
    s32 attr = 0x22299;
    f32 angle;
    s16 i;
    u8 color;

    obj->model[0] = ModelRead3(0x470003, attr);
    for (i = 1; i < 10; i++) {
        obj->model[i] = ModelRead3(tileDriver_TileFile[i - 1] | 0x470000, attr | 0x400);
    }
    for (i = 10; i < 13; i++) {
        obj->model[i] = ModelRead3(goalFile[i - 10] | 0x470000, attr);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = -(sindf(315.0f) * 1000.0f);
    obj->trans.z = cosdf(315.0f) * 1000.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.15f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[5], obj->scale.x, obj->scale.y, obj->scale.z);
    color = mgVariantNo;
    tileDriver_colorCount[0][color]++;
    angle = ST_WRAP360(color * 120.0f);
    Hu3DModelRotSet(obj->model[5], angle, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[5], tileDriver_GoalTileOfs[5].x * 0.15f + obj->trans.x, tileDriver_GoalTileOfs[5].y + obj->trans.y, tileDriver_GoalTileOfs[5].z * 0.15f + obj->trans.z);
    tileDriver_colors[4][4] = color;
    for (i = 0; i < 4; i++) {
        Hu3DModelScaleSet(obj->model[i + 1], obj->scale.x, obj->scale.y, obj->scale.z);
        color = rand8() % 3;
        if (tileDriver_colorCount[0][color] >= 4) {
            if (color == 2) {
                color = (tileDriver_colorCount[0][0] >= 4) ? 1 : 0;
            } else {
                color++;
                if (tileDriver_colorCount[0][color] >= 4) {
                    if (color == 2) {
                        color = 0;
                    } else {
                        color++;
                    }
                }
            }
        }
        tileDriver_colorCount[0][color]++;
        angle = ST_WRAP360(color * 120.0f);
        Hu3DModelRotSet(obj->model[i + 1], angle, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[i + 1], tileDriver_GoalTileOfs[i].x * 0.15f + obj->trans.x, tileDriver_GoalTileOfs[i].y + obj->trans.y, tileDriver_GoalTileOfs[i].z * 0.15f + obj->trans.z);
        tileDriver_colors[4][i] = color;
    }
    for (i = 5; i < 9; i++) {
        Hu3DModelScaleSet(obj->model[i + 1], obj->scale.x, obj->scale.y, obj->scale.z);
        color = rand8() % 3;
        if (tileDriver_colorCount[0][color] >= 4) {
            if (color == 2) {
                color = (tileDriver_colorCount[0][0] >= 4) ? 1 : 0;
            } else {
                color++;
                if (tileDriver_colorCount[0][color] >= 4) {
                    if (color == 2) {
                        color = 0;
                    } else {
                        color++;
                    }
                }
            }
        }
        tileDriver_colorCount[0][color]++;
        angle = ST_WRAP360(color * 120.0f);
        Hu3DModelRotSet(obj->model[i + 1], angle, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[i + 1], tileDriver_GoalTileOfs[i].x * 0.15f + obj->trans.x, tileDriver_GoalTileOfs[i].y + obj->trans.y, tileDriver_GoalTileOfs[i].z * 0.15f + obj->trans.z);
        tileDriver_colors[4][i] = color;
    }
    for (i = 10; i < 13; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[i], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 10; i++) {
        Hu3DModelCameraSet(obj->model[i], 16);
    }
    obj->func = tileDriver_GoalMain;
}

// Creates the goal board.
void tileDriver_GoalCreate(void) {
    omObjData *obj = omAddObj(300, 13, 0, -1, tileDriver_GoalInit);

    obj->work[0] = 14;
    tileDriver_actors[14].obj = obj;
}

// 10 coins for the winner.
void tileDriver_CoinsGive(void) {
    MgActor *actor;
    s16 i;

    for (i = 0; i < 4; i++) {
        actor = &tileDriver_actors[i];
        if (actor->obj != NULL) {
            if (tileDriver_finished == 1) {
                if (i == tileDriver_winner) {
                    gPlayers[i].coins_mg_bonus = 10;
                } else {
                    gPlayers[i].coins_mg_bonus = 0;
                }
            } else {
                gPlayers[i].coins_mg_bonus = 0;
            }
        }
    }
}

// Waits after the result message.
void tileDriver_ResultWait(omObjData *obj) {
    if (_CheckFlag(FLAG_COASTER)) {
        if (tileDriver_timer > 0) {
            tileDriver_timer--;
            if (tileDriver_timer == 30) {
                tileDriver_CoinsGive();
            } else if (tileDriver_timer == 0) {
                tileDriver_phaseStep = 1;
                tileDriver_timer = 0;
            }
        }
    } else if (tileDriver_timer > 0) {
        tileDriver_timer--;
        if (tileDriver_timer == 60) {
            tileDriver_CoinsGive();
        } else if (tileDriver_timer == 0) {
            tileDriver_phaseStep = 1;
            tileDriver_timer = 0;
        }
    }
}

// Shows the winner or the draw.
void tileDriver_ResultShow(omObjData *obj) {
    if (tileDriver_finished == 0) {
        GMesCreate(GMES_MES_DRAW);
        PlayMusic(0x57);
        tileDriver_timer = 120;
    } else {
        GMesCreate(GMES_MES_WINNER, gPlayers[tileDriver_winner].character);
        PlayMusic(0x51);
        tileDriver_timer = 120;
    }
    obj->func = tileDriver_ResultWait;
}

// Waits until all players stand still.
void tileDriver_FinishWait(omObjData *obj) {
    MgActor *actor;
    MgPlayerData *data;
    s16 i;

    if (_CheckFlag(FLAG_COASTER)) {
        if (tileDriver_timer > 0) {
            tileDriver_timer--;
            if (tileDriver_timer == 135) {
                tileDriver_phaseStep = 1;
                GMesTimerEnd();
                obj->func = tileDriver_ResultWait;
                tileDriver_timer = 60;
            }
        }
    } else if (GMesStatGet() == 0) {
        GMesTimerEnd();
        for (i = 0; i < 4; i++) {
            actor = &tileDriver_actors[i];
            if (actor->obj != NULL) {
                data = actor->obj->data;
                if (!(data->actionFlags & 2) || data->angle != 0.0f) {
                    break;
                }
            }
        }
        if (i >= 4) {
            tileDriver_phaseStep = 1;
            obj->func = tileDriver_ResultShow;
        }
    }
}

// Counts the time down and ends the game.
void tileDriver_TimerMain(omObjData *obj) {
    if (tileDriver_finished == 1) {
        obj->func = tileDriver_FinishWait;
        tileDriver_phaseStep = 1;
        GMesCreate(GMES_MES_FINISH_A);
        GMesTimerEnd();
        HuAudSeqFadeOut(40);
        tileDriver_timer = 150;
    } else if (tileDriver_timer > 0) {
        tileDriver_timer--;
        GMesTimerValueSet((tileDriver_timer + 29) / 30);
    } else {
        obj->func = tileDriver_FinishWait;
        tileDriver_phaseStep = 1;
        GMesTimerValueSet(0);
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        tileDriver_timer = 150;
    }
}

// Shows the timer.
void tileDriver_TimerStart(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, 60, 160, 28);
    tileDriver_timer = 1801;
    obj->func = tileDriver_TimerMain;
}

// Waits for the start message.
void tileDriver_StartWait(omObjData *obj) {
    if (GMesStatGet() == 0) {
        tileDriver_phaseStep = 1;
        tileDriver_timer = 0;
        obj->func = tileDriver_TimerStart;
    }
}

// Counts the intro down.
void tileDriver_IntroWait(omObjData *obj) {
    if (tileDriver_phase == PHASE_START) {
        GMesCreate(GMES_MES_START_A);
        obj->func = tileDriver_StartWait;
    } else if (tileDriver_timer > 0) {
        tileDriver_timer--;
    } else {
        tileDriver_phaseStep = 1;
    }
}

// Leaves the overlay.
void tileDriver_Exit(omObjData *obj) {
    osViBlack(0);
    omOvlReturnEx(1);
}

// Waits for the fade, then leaves.
void tileDriver_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = tileDriver_Exit;
    }
}

// Leaves when the minigame is stopped.
void tileDriver_QuitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = tileDriver_ExitWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

// Adds the requested step to the phase.
void tileDriver_NextPhase(void) {
    tileDriver_phase += tileDriver_phaseStep;
    tileDriver_phaseStep = 0;
}

// Looks for a board that is all in the goal color.
void tileDriver_CheckWinner(void) {
    MgActor *actor;
    u8 start;
    s16 i;
    s16 j;

    if (tileDriver_phase >= PHASE_RESULT || tileDriver_finished != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        actor = &tileDriver_BoardWork[i];
        if (actor->obj != NULL) {
            for (j = 0; j < 9; j++) {
                if (tileDriver_colors[4][4] != tileDriver_colors[i][j]) {
                    break;
                }
            }
            if (j >= 9) {
                tileDriver_done[i] = 1;
            }
        }
    }
    start = rand8() & 3;
    for (i = 0, j = start; i < 4; i++, j++) {
        j = (j < 4) ? j : 0;
        if (tileDriver_done[j] == 1) {
            tileDriver_finished = 1;
            tileDriver_winner = j;
            switch (tileDriver_colors[4][4]) {
                case 0:
                    HuAudFXPlay(0x2F8);
                    break;
                case 1:
                    HuAudFXPlay(0x2F7);
                    break;
                default:
                    HuAudFXPlay(0x2F9);
                    break;
            }
            break;
        }
    }
}

// Runs the phases.
void tileDriver_Main(omObjData *obj) {
    if (tileDriver_MainF == 0) {
        PlayMusic(0x1D);
        tileDriver_MainF = 1;
    }
    tileDriver_NextPhase();
    tileDriver_CheckWinner();
    switch (tileDriver_phase) {
        case PHASE_PLAY:
            break;
        case PHASE_FINISH:
            if (tileDriver_cameraTimer > 0) {
                tileDriver_cameraTimer--;
            }
            break;
        case PHASE_RESULT:
            break;
        case PHASE_FADE_OUT:
            InitFadeOut(0, 20);
            obj->func = tileDriver_ExitWait;
            break;
    }
}

// Clears the work variables.
void tileDriver_InitWork(void) {
    s16 i;
    s16 j;

    tileDriver_timer = 150;
    tileDriver_cameraTimer = 30;
    tileDriver_phase = tileDriver_phaseStep = 0;
    tileDriver_finished = 0;
    tileDriver_winner = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 9; j++) {
            tileDriver_colors[i][j] = 0;
        }
    }
    for (i = 0; i < 9; i++) {
        tileDriver_GoalTurnF[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            tileDriver_colorCount[i][j] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        tileDriver_done[i] = 0;
        for (j = 0; j < 9; j++) {
            tileDriver_turning[i][j] = 0;
        }
    }
}

// Creates everything and fades in.
void tileDriver_Setup(omObjData *obj) {
    tileDriver_ActorClear();
    tileDriver_AnimClear();
    tileDriver_InitWork();
    tileDriver_BackgroundCreate();
    tileDriver_PlayerCreate();
    tileDriver_BoardCreate();
    tileDriver_GoalCreate();
    tileDriver_LogoCreate();
    tileDriver_GoalShadeCreate();
    InitFadeIn(0, 16);
    obj->func = tileDriver_Main;
    omAddObj(50, 0, 0, -1, tileDriver_CameraMain);
    tileDriver_phase = PHASE_INTRO;
    omAddObj(600, 0, 0, -1, tileDriver_IntroWait);
}

const s16 tileDriver_StartText[] = { 0x8260, 0x8261, 0x8262, 0 };

// Sets up objects, cameras and lights.
void tileDriver_Init(void) {
    omObjData *obj;
    u8 i;

    Hu3DAnimInit(30);
    HmfSprInit(30);
    omInitObjMan(30, 0);
    omSysObjInit();
    omCameraInit(5);
    omCameraViewAddMulti(5);
    tileDriver_CameraMain();
    for (i = 0; i < 5; i++) {
        ScissorSet(i, tileDriver_ScissorTbl[i][0], tileDriver_ScissorTbl[i][1], tileDriver_ScissorTbl[i][2], tileDriver_ScissorTbl[i][3]);
        ViewportSet(i, tileDriver_ViewportTbl[i].scale[0], tileDriver_ViewportTbl[i].scale[1], tileDriver_ViewportTbl[i].scale[2], tileDriver_ViewportTbl[i].trans[0], tileDriver_ViewportTbl[i].trans[1], tileDriver_ViewportTbl[i].trans[2]);
        Hu3DCamSetPerspective(i, 20.0f, 80.0f, 8000.0f);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 5;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HmfLightMaxSet(1);
    HmfLightDirSet(0, -20.0f, 40.0f, 100.0f);
    HmfLightColorSet(0, 144, 144, 144);
    HmfLightDirSet(1, -20.0f, 40.0f, 100.0f);
    HmfLightColorSet(1, 255, 255, 255);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, tileDriver_Setup);
    omAddObj(1000, 0, 0, -1, tileDriver_QuitCheck);
    GMesPreload(tileDriver_StartText, 0);
    GMesPreload(tileDriver_StartText, 1);
}

// Arc tangent by a continued fraction.
f32 tileDriver_Atan(f32 x) {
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

// Distance and yaw from one point to another.
void tileDriver_VecToPolar(Vec *from, Vec *to, Vec *out) {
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
            yaw = tileDriver_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = tileDriver_Atan(d.y / len) * 57.29577951308232;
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
