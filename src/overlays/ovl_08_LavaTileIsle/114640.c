/*
 * Lava Tile Isle, the stage: the lava and the two groups of tiles. Group A has three tiles on cells
 * 0, 1, 3 and 4 of the floor, group B has four tiles on cells 2, 5, 6, 7 and 8. One cell of each group
 * is free, and in a fixed order a tile slides into it (LAVA_TILE_... are the steps of one movement).
 *
 * work[0] of a group is the step, work[1] the number of the gap and work[2] the number of the movement.
 */
#include "common.h"
#include "types.h"
#include "engine/graphics.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/util.h"
#include "game/mgplayer_defs.h"
#include "math.h"
#include "overlays/ovl_08.h"
#include "libfuncs.h"

#define TILE_A_MOVE_NUM 4
#define TILE_B_MOVE_NUM 8

/* size of a texture that moves over the lava */
typedef struct LavaTexSize {
    /* 0x00 */ u16 w;
    /* 0x02 */ u16 h;
} LavaTexSize;
extern u8 lavaTileIsle_tileAGaps[TILE_A_MOVE_NUM]; // number of the gap that tile A moves into: 0 cell 3, 1 cell 0, 2 cell 1, 3 cell 4
extern u16 lavaTileIsle_tileATime; // frames of this step of group A
extern f32 lavaTileIsle_tileAShakeAngle; // angle of the shaking of tile A
extern s16 lavaTileIsle_isSoundStopped; // the sounds of the tiles have been stopped at the end
extern s8 lavaTileIsle_tileBTargets[TILE_B_MOVE_NUM]; // number of the tile of group B that moves in each movement
extern u8 lavaTileIsle_tileBGaps[TILE_B_MOVE_NUM]; // number of the gap that tile B moves into: 0 cell 5, 1 cell 8, 2 cell 7, 3 cell 6, 4 cell 2
extern u16 lavaTileIsle_tileBTime; // frames of this step of group B
extern f32 lavaTileIsle_tileBShakeAngle; // angle of the shaking of tile B
extern f32 lavaTileIsle_tileAFromX; // x of tile A before it moves
extern f32 lavaTileIsle_tileAFromZ; // z of tile A before it moves
extern f32 lavaTileIsle_tileASpeed; // speed of tile A
extern s16 lavaTileIsle_moveSound; // sound of the tiles that move
extern s16 lavaTileIsle_shakeSound; // sound of the tiles that shake
extern s16 lavaTileIsle_stopSound; // sound of the tiles that have settled
extern f32 lavaTileIsle_tileBFromX; // x of tile B before it moves
extern f32 lavaTileIsle_tileBFromZ; // z of tile B before it moves
extern f32 lavaTileIsle_tileBSpeed; // speed of tile B
extern s16 lavaTileIsle_rockModel; // model of the rocks in the lava
extern s16 lavaTileIsle_tileModel; // model of a tile, a Grindel
extern LavaTexSize lavaTileIsle_lavaTexSize1; // size of the first texture of the lava
extern LavaTexSize lavaTileIsle_lavaTexSize2; // size of the second texture of the lava
extern f32 lavaTileIsle_lavaScroll; // how far the lava has moved
extern s16 lavaTileIsle_lavaSurfaceModel; // model of the surface of the lava
void lavaTileIsle_Main(omObjData *);
void lavaTileIsle_StageCreate(void);
void lavaTileIsle_LavaInit(omObjData *obj);
void lavaTileIsle_LavaMain(omObjData *obj);
void lavaTileIsle_FloorInit(omObjData *obj);
void lavaTileIsle_TileAInit(omObjData *obj);
void lavaTileIsle_TileBInit(omObjData *obj);
void lavaTileIsle_TileAMain(omObjData *obj);
void lavaTileIsle_TileBMain(omObjData *obj);

// Adds the objects of the stage.
void lavaTileIsle_StageCreate(void) {
    lavaTileIsle_rockModel = ModelRead(0x180000, 0x8BD);
    lavaTileIsle_tileModel = ModelRead(0x180001, 0x8BD);
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 8, 0, -1, lavaTileIsle_LavaInit);
    omSetStatBit(MgFloorObjs[0], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 1, 0, -1, lavaTileIsle_FloorInit);
    lavaTileIsle_tileAObj = omAddObj(3, TILE_A_NUM, 0, -1, lavaTileIsle_TileAInit);
    lavaTileIsle_tileBObj = omAddObj(3, TILE_B_NUM, 0, -1, lavaTileIsle_TileBInit);
}

// Loads the lava and the rocks in it.
void lavaTileIsle_LavaInit(omObjData *obj) {
    MgObjWork *work;
    s32 i;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->slowdown = 0.5f;
    work->no = 0;
    work->grip = 10.0f;
    obj->func = lavaTileIsle_LavaMain;
    obj->trans.x = 0.0f;
    obj->trans.y = LAVA_HEIGHT;
    obj->trans.z = -500.0f;
    lavaTileIsle_lavaSurfaceModel = obj->model[0] = ModelRead(0x3A000C, 0xB9);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0xFF, 0, 0);
    Hu3DModelLightDirSet(obj->model[0], -96.0f, -17.0f, 69.0f);
    Hu3DModelVtxBufferCopy(lavaTileIsle_lavaSurfaceModel);
    HuTexSizeGet("152_yougan1_DEF", (u16 *)&lavaTileIsle_lavaTexSize1);
    HuTexSizeGet("152_yougan2_IA44", (u16 *)&lavaTileIsle_lavaTexSize2);
    lavaTileIsle_lavaScroll = 0.0f;
    for (i = 1; i < 8; i++) {
        obj->model[i] = Hu3DModelLink(lavaTileIsle_rockModel);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelLightCreate(obj->model[i], 1);
        Hu3DModelLightColorSet(obj->model[i], 0xFF, 0, 0);
        Hu3DModelLightDirSet(obj->model[i], -10.0f, -17.0f, 69.0f);
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], -750.0f, obj->trans.y, -1200.0f);
    Hu3DModelPosSet(obj->model[2], 750.0f, obj->trans.y, -1200.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 180.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.3f, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[3], -700.0f, obj->trans.y, -900.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, 90.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], 0.5f, 0.5f, 0.7f);
    Hu3DModelPosSet(obj->model[4], 650.0f, obj->trans.y, -500.0f);
    Hu3DModelRotSet(obj->model[4], 0.0f, -90.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[4], 0.4f, 0.2f, 0.4f);
    Hu3DModelPosSet(obj->model[5], 0.0f, obj->trans.y, -1300.0f);
    Hu3DModelScaleSet(obj->model[5], 1.7f, 0.7f, 0.7f);
    Hu3DModelPosSet(obj->model[6], -700.0f, obj->trans.y, -300.0f);
    Hu3DModelScaleSet(obj->model[6], 0.5f, 0.5f, 0.8f);
    Hu3DModelPosSet(obj->model[7], 700.0f, obj->trans.y, -300.0f);
    Hu3DModelScaleSet(obj->model[7], 0.5f, 0.5f, 0.5f);
    MgObjFlagSet(obj, 2, LAVA_HEIGHT);
}

// Moves the textures of the lava.
void lavaTileIsle_LavaMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        lavaTileIsle_lavaScroll += 0.1f;
    }
    Hu3DModelObjTexScrollSet(lavaTileIsle_lavaSurfaceModel, 0.0f, lavaTileIsle_lavaScroll, lavaTileIsle_lavaTexSize1.w, lavaTileIsle_lavaTexSize1.h, "152_02map-grid6_1", 0);
    Hu3DModelObjTexScrollSet(lavaTileIsle_lavaSurfaceModel, 0.0f, -lavaTileIsle_lavaScroll, lavaTileIsle_lavaTexSize2.w, lavaTileIsle_lavaTexSize2.h, "152_02map-grid6_1_1", 0);
}

// Creates the floor object with the walls around it. It also runs the rules.
void lavaTileIsle_FloorInit(omObjData *obj) {
    MgObjWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    work->slowdown = 0.5f;
    work->grip = 10.0f;
    obj->model[0] = -1;
    obj->func = lavaTileIsle_Main;
    MgObjBoxWallSet(obj, 0.0f, 200.0f, -360.0f, -360.0f, 360.0f, 360.0f);
}

// Creates the three tiles of group A.
void lavaTileIsle_TileAInit(omObjData *obj) {
    MgObjWork *work;
    s32 i;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->slowdown = 0.5f;
    work->no = 2;
    work->grip = 10.0f;
    for (i = 0; i < TILE_A_NUM; i++) {
        obj->model[i] = Hu3DModelLink(lavaTileIsle_tileModel);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
    }
    obj->func = lavaTileIsle_TileAMain;
    obj->work[0] = LAVA_TILE_WAIT;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->trans.x = lavaTileIsle_tileAPos[0].x;
    obj->trans.y = lavaTileIsle_tileAPos[0].y;
    obj->trans.z = lavaTileIsle_tileAPos[0].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], lavaTileIsle_tileAPos[1].x, lavaTileIsle_tileAPos[1].y, lavaTileIsle_tileAPos[1].z);
    Hu3DModelPosSet(obj->model[2], lavaTileIsle_tileAPos[2].x, lavaTileIsle_tileAPos[2].y, lavaTileIsle_tileAPos[2].z);
}

// Creates the four tiles of group B.
void lavaTileIsle_TileBInit(omObjData *obj) {
    MgObjWork *work;
    s32 i;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->slowdown = 0.5f;
    work->no = 3;
    work->grip = 10.0f;
    for (i = 0; i < TILE_B_NUM; i++) {
        obj->model[i] = Hu3DModelLink(lavaTileIsle_tileModel);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
    }
    obj->func = lavaTileIsle_TileBMain;
    obj->work[0] = LAVA_TILE_WAIT;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->trans.x = lavaTileIsle_tileBPos[0].x;
    obj->trans.y = lavaTileIsle_tileBPos[0].y;
    obj->trans.z = lavaTileIsle_tileBPos[0].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], lavaTileIsle_tileBPos[1].x, lavaTileIsle_tileBPos[1].y, lavaTileIsle_tileBPos[1].z);
    Hu3DModelPosSet(obj->model[2], lavaTileIsle_tileBPos[2].x, lavaTileIsle_tileBPos[2].y, lavaTileIsle_tileBPos[2].z);
    Hu3DModelPosSet(obj->model[3], lavaTileIsle_tileBPos[3].x, lavaTileIsle_tileBPos[3].y, lavaTileIsle_tileBPos[3].z);
}

// Moves the tiles of group A. The speed starts with the walking speed and restarts with each step.
void lavaTileIsle_TileAMain(omObjData *obj) {
    s32 i;

    switch (mgPlayStat) {
        case MG_PLAY_END:
            if (lavaTileIsle_isSoundStopped == 0) {
                HuAudFXStop(lavaTileIsle_moveSound);
                HuAudFXStop(lavaTileIsle_shakeSound);
                HuAudFXStop(lavaTileIsle_stopSound);
                lavaTileIsle_isSoundStopped = 1;
            }
            break;
        case MG_PLAY_GAME:
            lavaTileIsle_tileATime++;
            lavaTileIsle_tileASpeed = lavaTileIsle_tileATime / 300 + MgSpeedWalk;
            switch (obj->work[0]) {
                case LAVA_TILE_WAIT:
                    lavaTileIsle_tileAFromX = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x;
                    lavaTileIsle_tileAFromZ = lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z;
                    if (lavaTileIsle_tileATime > 30) {
                        obj->work[0] = LAVA_TILE_SHAKE_START;
                        lavaTileIsle_tileATime = 0;
                    }
                    break;
                case LAVA_TILE_SHAKE_START:
                    if (lavaTileIsle_tileATime > 60) {
                        obj->work[0] = LAVA_TILE_MOVE;
                        lavaTileIsle_tileAPos[lavaTileIsle_tileANo].y = TILE_HEIGHT;
                        lavaTileIsle_tileAShakeAngle = 0.0f;
                        lavaTileIsle_tileATime = 0;
                        lavaTileIsle_moveSound = HuAudFXPlay(0x14D);
                    } else {
                        if (lavaTileIsle_tileATime == 1) {
                            lavaTileIsle_shakeSound = HuAudFXPlay(0x14C);
                        }
                        lavaTileIsle_tileAPos[lavaTileIsle_tileANo].y += sindf(lavaTileIsle_tileAShakeAngle) * 10.0f;
                        lavaTileIsle_tileAShakeAngle += 45.0f;
                    }
                    break;
                case LAVA_TILE_MOVE:
                    switch (obj->work[2]) {
                        case 0:
                            if (lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z >= lavaTileIsle_tileAFromZ + CELL_SIZE) {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z = lavaTileIsle_tileAFromZ + CELL_SIZE;
                                obj->work[0] = LAVA_TILE_SHAKE_END;
                            } else {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z += lavaTileIsle_tileASpeed;
                            }
                            break;
                        case 1:
                            if (lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x <= lavaTileIsle_tileAFromX - CELL_SIZE) {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x = lavaTileIsle_tileAFromX - CELL_SIZE;
                                obj->work[0] = LAVA_TILE_SHAKE_END;
                            } else {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x -= lavaTileIsle_tileASpeed;
                            }
                            break;
                        case 2:
                            if (lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z <= lavaTileIsle_tileAFromZ - CELL_SIZE) {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z = lavaTileIsle_tileAFromZ - CELL_SIZE;
                                obj->work[0] = LAVA_TILE_SHAKE_END;
                            } else {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].z -= lavaTileIsle_tileASpeed;
                            }
                            break;
                        case 3:
                            if (lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x >= lavaTileIsle_tileAFromX + CELL_SIZE) {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x = lavaTileIsle_tileAFromX + CELL_SIZE;
                                obj->work[0] = LAVA_TILE_SHAKE_END;
                            } else {
                                lavaTileIsle_tileAPos[lavaTileIsle_tileANo].x += lavaTileIsle_tileASpeed;
                            }
                            break;
                    }
                    break;
                case LAVA_TILE_SHAKE_END:
                    if (lavaTileIsle_tileATime > 30) {
                        obj->work[0] = LAVA_TILE_NEXT;
                        lavaTileIsle_tileAPos[lavaTileIsle_tileANo].y = TILE_HEIGHT;
                        lavaTileIsle_tileAShakeAngle = TILE_HEIGHT;
                        lavaTileIsle_tileATime = 0;
                        lavaTileIsle_stopSound = HuAudFXPlay(0x14E);
                    } else {
                        lavaTileIsle_tileAPos[lavaTileIsle_tileANo].y += sindf(lavaTileIsle_tileAShakeAngle) * 10.0f;
                        lavaTileIsle_tileAShakeAngle += 45.0f;
                    }
                    break;
                case LAVA_TILE_NEXT:
                    obj->work[2]++;
                    if (obj->work[2] >= TILE_A_MOVE_NUM) {
                        obj->work[2] = 0;
                    }
                    lavaTileIsle_tileANo--;
                    if (lavaTileIsle_tileANo < 0) {
                        lavaTileIsle_tileANo = TILE_A_NUM - 1;
                    }
                    obj->work[0] = LAVA_TILE_WAIT;
                    break;
            }
            if (obj->work[0] == LAVA_TILE_SHAKE_END) {
                if (obj->work[2] + 1 >= TILE_A_MOVE_NUM) {
                    obj->work[1] = lavaTileIsle_tileAGaps[0];
                } else {
                    obj->work[1] = lavaTileIsle_tileAGaps[obj->work[2] + 1];
                }
            } else {
                obj->work[1] = lavaTileIsle_tileAGaps[obj->work[2]];
            }
            obj->trans.x = lavaTileIsle_tileAPos[0].x;
            obj->trans.y = lavaTileIsle_tileAPos[0].y;
            obj->trans.z = lavaTileIsle_tileAPos[0].z;
            for (i = 0; i < TILE_A_NUM; i++) {
                Hu3DModelPosSet(obj->model[i], lavaTileIsle_tileAPos[i].x, lavaTileIsle_tileAPos[i].y, lavaTileIsle_tileAPos[i].z);
            }
            break;
    }
}

// Moves the tiles of group B at the same time as group A.
void lavaTileIsle_TileBMain(omObjData *obj) {
    s32 i;

    if (mgPlayStat == MG_PLAY_GAME) {
        lavaTileIsle_tileBTime++;
        lavaTileIsle_tileBSpeed = lavaTileIsle_tileBTime / 300 + MgSpeedWalk;
        lavaTileIsle_tileBNo = lavaTileIsle_tileBTargets[obj->work[2]];
        switch (obj->work[0]) {
            case LAVA_TILE_WAIT:
                lavaTileIsle_tileBFromX = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x;
                lavaTileIsle_tileBFromZ = lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z;
                if (lavaTileIsle_tileBTime > 30) {
                    obj->work[0] = LAVA_TILE_SHAKE_START;
                    lavaTileIsle_tileBTime = 0;
                }
                break;
            case LAVA_TILE_SHAKE_START:
                if (lavaTileIsle_tileBTime > 60) {
                    obj->work[0] = LAVA_TILE_MOVE;
                    lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].y = TILE_HEIGHT;
                    lavaTileIsle_tileBShakeAngle = 0.0f;
                    lavaTileIsle_tileBTime = 0;
                } else {
                    lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].y += sindf(lavaTileIsle_tileBShakeAngle) * 10.0f;
                    lavaTileIsle_tileBShakeAngle += 45.0f;
                }
                break;
            case LAVA_TILE_MOVE:
                switch (obj->work[2]) {
                    case 0:
                    case 7:
                        if (lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z <= lavaTileIsle_tileBFromZ - CELL_SIZE) {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z = lavaTileIsle_tileBFromZ - CELL_SIZE;
                            obj->work[0] = LAVA_TILE_SHAKE_END;
                        } else {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z -= lavaTileIsle_tileBSpeed;
                        }
                        break;
                    case 1:
                    case 2:
                        if (lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x >= lavaTileIsle_tileBFromX + CELL_SIZE) {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x = lavaTileIsle_tileBFromX + CELL_SIZE;
                            obj->work[0] = LAVA_TILE_SHAKE_END;
                        } else {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x += lavaTileIsle_tileBSpeed;
                        }
                        break;
                    case 3:
                    case 4:
                        if (lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x <= lavaTileIsle_tileBFromX - CELL_SIZE) {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x = lavaTileIsle_tileBFromX - CELL_SIZE;
                            obj->work[0] = LAVA_TILE_SHAKE_END;
                        } else {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].x -= lavaTileIsle_tileBSpeed;
                        }
                        break;
                    case 5:
                    case 6:
                        if (lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z >= lavaTileIsle_tileBFromZ + CELL_SIZE) {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z = lavaTileIsle_tileBFromZ + CELL_SIZE;
                            obj->work[0] = LAVA_TILE_SHAKE_END;
                        } else {
                            lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].z += lavaTileIsle_tileBSpeed;
                        }
                        break;
                }
                break;
            case LAVA_TILE_SHAKE_END:
                if (lavaTileIsle_tileBTime > 30) {
                    obj->work[0] = LAVA_TILE_NEXT;
                    lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].y = TILE_HEIGHT;
                    lavaTileIsle_tileBShakeAngle = TILE_HEIGHT;
                    lavaTileIsle_tileBTime = 0;
                } else {
                    lavaTileIsle_tileBPos[lavaTileIsle_tileBNo].y += sindf(lavaTileIsle_tileBShakeAngle) * 10.0f;
                    lavaTileIsle_tileBShakeAngle += 45.0f;
                }
                break;
            case LAVA_TILE_NEXT:
                obj->work[2]++;
                if (obj->work[2] >= TILE_B_MOVE_NUM) {
                    obj->work[2] = 0;
                }
                obj->work[0] = LAVA_TILE_WAIT;
                break;
        }
        if (obj->work[0] == LAVA_TILE_SHAKE_END) {
            if (obj->work[2] + 1 >= TILE_B_MOVE_NUM) {
                obj->work[1] = lavaTileIsle_tileBGaps[0];
            } else {
                obj->work[1] = lavaTileIsle_tileBGaps[obj->work[2] + 1];
            }
        } else {
            obj->work[1] = lavaTileIsle_tileBGaps[obj->work[2]];
        }
        obj->trans.x = lavaTileIsle_tileBPos[0].x;
        obj->trans.y = lavaTileIsle_tileBPos[0].y;
        obj->trans.z = lavaTileIsle_tileBPos[0].z;
        for (i = 0; i < TILE_B_NUM; i++) {
            Hu3DModelPosSet(obj->model[i], lavaTileIsle_tileBPos[i].x, lavaTileIsle_tileBPos[i].y, lavaTileIsle_tileBPos[i].z);
        }
    }
}
