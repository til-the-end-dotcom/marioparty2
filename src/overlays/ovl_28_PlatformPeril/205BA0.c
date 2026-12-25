/*
 * Platform Peril, everyone for themselves: the course and the game.
 * A race over platforms that shake and fall after somebody stood on them. The first player at the goal wins.
 * Objects: platforms (still, moving, or with a belt), walls, coins, clouds, the start, which becomes the goal, and the
 * four players. Platforms, walls and coins behind the camera are used again further ahead. The computer players are in
 * 20B4D0.c.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/util.h"
#include "game/mgobj.h"
#include "game/hmfman.h"
#include "math.h"
#include "overlays/ovl_28.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define RAND_RANGE(lo, hi) (rand16() % (s32)((hi) - (lo) + 1.0f) + (lo))
#define RAND_SHAKE() ((rand16() % 201 - 100) / 100.0f)
#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)
/* the course is built in steps of 100 units */
#define GRID(n) ((n) * 100)
#define LERP(a, b, t) ((a) + ((b) - (a)) * (t))

/* cloud in the background */
typedef struct PerilCloud {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 sprite;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 pulse;
    /* 0x14 */ f32 angleSpeed;
    /* 0x18 */ f32 speed;
    /* 0x1C */ f32 width;
    /* 0x20 */ f32 height;
} PerilCloud; // sizeof 0x24

/* platformPeril_State.state: phases of the game */
enum {
    PERIL_GAME_OPENING,
    PERIL_GAME_MESSAGE,
    PERIL_GAME_READY,
    PERIL_GAME_RUN,
    PERIL_GAME_GOAL,
    PERIL_GAME_GOAL_CAMERA,
    PERIL_GAME_RESULT,
    PERIL_GAME_DRAW,
    PERIL_GAME_COASTER_OUT
};

/* one kind of platform; a platform behind the camera moves to the next position */
typedef struct PerilRow {
    /* 0x0 */ u8 firstObj;
    /* 0x1 */ u8 index;
    /* 0x2 */ u8 posZ[11];
} PerilRow; // sizeof 0xD

typedef struct PerilWall {
    /* 0x0 */ omObjData *firstObj;
    /* 0x4 */ char unk4[1];
    /* 0x5 */ u8 index;
    /* 0x6 */ s8 posX[5];
    /* 0xB */ u8 posZ[5];
} PerilWall; // sizeof 0x10

typedef struct PerilCamKey {
    /* 0x00 */ f32 time;
    /* 0x04 */ u32 zoom;
    /* 0x08 */ Vec center;
    /* 0x14 */ Vec rot;
} PerilCamKey; // sizeof 0x20

typedef struct PerilState {
    /* 0x0 */ u16 state;
    /* 0x2 */ u16 timer;
} PerilState;

extern s16 platformPeril_HumanPlayer;
extern f32 platformPeril_FrontZ; // how far the first player has got
extern u8 platformPeril_CloudNum;
extern u8 platformPeril_PlatformNum; // number of platforms made
extern PerilRow platformPeril_Rows[]; // where the platforms of each kind come next
extern f32 platformPeril_SlideX[];
extern PerilWall platformPeril_Walls[]; // where the walls come next
extern s8 platformPeril_CoinColumns[];
extern u8 platformPeril_CoinRows[];
extern u8 platformPeril_CoinIndex; // index of the next place of a coin
extern s8 platformPeril_Winner; // number of the winner, or -1
extern u8 platformPeril_GoalPlatform; // number of the platform with the goal
extern u8 platformPeril_OutNum; // number of players who fell
extern u8 platformPeril_IsStarted;
extern u8 platformPeril_CloudWait;
extern f32 platformPeril_StartMoveSpeed;
extern f32 platformPeril_BeltScroll1[];
extern f32 platformPeril_BeltScroll2[];
extern f32 platformPeril_BeltScroll3[];
extern f32 platformPeril_BeltScroll4[];
extern u8 platformPeril_IsFinishShown;
extern u8 platformPeril_IsIntroSoundOn;
extern PerilCamKey platformPeril_CameraKeys[];
extern f32 platformPeril_CameraRate;
extern u8 platformPeril_CoinAnimNo;
extern PerilState platformPeril_State; // phase of the game and its timer
extern PerilCamKey *platformPeril_GoalCameraKeys;
extern PerilCloud *platformPeril_Clouds; // the clouds
extern u8 platformPeril_PlaceOrder[];
extern u8 platformPeril_GoalStick;
extern u8 platformPeril_GoalStickDir;
extern u8 platformPeril_IsGoalReached;
extern u8 platformPeril_IsGoalStickSet;
extern u8 platformPeril_CameraKeyNo;
extern u8 platformPeril_CameraKeyTimer;

void platformPeril_SystemInit(void);
void platformPeril_OvlExit(omObjData *obj);
void platformPeril_FadeOutWait(omObjData *obj);
void platformPeril_ExitRequestCheck(omObjData *obj);
void platformPeril_BackgroundInit(omObjData *);
void platformPeril_PlatformCreate(void);
void platformPeril_WallCreate(void);
void platformPeril_CoinCreate(void);
void platformPeril_PlayerCreate(void);
void platformPeril_GameMain(omObjData *);
void platformPeril_CoinInit(omObjData *);
void platformPeril_PlayerInit(omObjData *);
void platformPeril_WorkInit(void);
int abs(int);
void platformPeril_CameraMain(void);

// Starts the minigame.
void platformPeril_OvlEntry(void) {
    platformPeril_SystemInit();
}

// Sets the place and the speed of a cloud.
void platformPeril_CloudReset(PerilCloud *cloud, u8 type, f32 width, f32 height) {
    f32 startX[5] = {200.0f, 80.0f, 120.0f, 180.0f, 230.0f};
    f32 startY[5] = {100.0f, 60.0f, 180.0f, 220.0f, 30.0f};
    f32 pulse[5] = {0.08f, 0.08f, 0.08f, 0.08f, 0.08f};
    f32 angleSpeed[5] = {6.0f, 6.0f, 6.0f, 6.0f, 6.0f};
    f32 speed[5] = {3.0f, 2.0f, 1.0f, 2.5f, 1.5f};

    cloud->type = type;
    cloud->angle = 0.0f;
    cloud->x = startX[platformPeril_CloudNum - 1];
    cloud->y = startY[platformPeril_CloudNum - 1];
    cloud->pulse = pulse[platformPeril_CloudNum - 1];
    cloud->angleSpeed = angleSpeed[platformPeril_CloudNum - 1];
    cloud->speed = speed[platformPeril_CloudNum - 1];
    cloud->width = width;
    cloud->height = height;
}

// Moves the clouds.
void platformPeril_CloudMain(omObjData *obj) {
    u8 i;
    PerilCloud *cloud;
    f32 wave;
    f32 scaleX;
    f32 scaleY;

    for (i = 0; i < platformPeril_CloudNum; i++) {
        cloud = &platformPeril_Clouds[i];
        wave = sindf(cloud->angle) * cloud->pulse;
        scaleX = wave + 1.0f;
        scaleY = 1.0f - wave;
        cloud->x -= cloud->speed;
        cloud->y += cloud->speed;
        if (cloud->x < 0.0f - cloud->width / 2.0f || cloud->y > cloud->height / 2.0f + 240.0f) {
            if ((rand16() & 1) || platformPeril_CloudWait >= 2) {
                platformPeril_CloudWait = 0;
                cloud->x = RAND_RANGE(cloud->width / 2.0f + 40.0f, cloud->width / 2.0f + 320.0f);
                cloud->y = -(cloud->y / 2.0f);
            } else {
                platformPeril_CloudWait++;
                cloud->x = cloud->width / 2.0f + 320.0f;
                cloud->y = RAND_RANGE(-(cloud->height / 2.0f), 200.0f - cloud->height / 2.0f);
            }
        }
        SprPosSet(cloud->sprite, 0, cloud->x, cloud->y);
        SprScaleSet(cloud->sprite, 0, scaleX, scaleY);
        SprRotSet(cloud->sprite, 0, 360.0f);
        cloud->angle += cloud->angleSpeed;
        if (cloud->angle > 360.0f) {
            cloud->angle -= 360.0f;
        }
    }
}

// Makes a sprite.
u8 platformPeril_SpriteCreate(s32 file, s32 prio, s32 attr, s32 alpha) {
    s16 anim = espFileLoad(file | 0x380000);
    u8 sprite = SprCreate(1, 0);

    SprAttrReset(sprite, 0, -1);
    SprScaleSet(sprite, 0, 1.0f, 1.0f);
    SprAnimSet(sprite, 0, anim & 0xFF, 0);
    SprBankSet(sprite, 0, 0);
    SprAttrSet(sprite, 0, attr);
    HuSprAnmModeSet(sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(sprite, 0, prio);
    HuSprAlphaSet(sprite, 0, alpha);
    return sprite;
}

// Makes the background and the clouds.
void platformPeril_BackgroundInit(omObjData *obj) {
    s32 attr = 0x583C;
    s32 files[5] = {13, 14, 15, 13, 14};
    u16 alphas[5] = {230, 150, 70, 200, 100};
    u16 prios[5] = {0, 10, 20, 5, 15};
    f32 widths[5] = {192.0f, 160.0f, 128.0f, 192.0f, 160.0f};
    f32 heights[5] = {128.0f, 96.0f, 64.0f, 128.0f, 96.0f};
    u8 sprite;
    u8 i;
    PerilCloud *cloud;

    sprite = platformPeril_SpriteCreate(12, 0xFFF0, 0x4008, 0x100);
    SprPosSet(sprite, 0, 160, 120);
    SprScaleSet(sprite, 0, 2.0f, 2.0f);
    for (i = 0; i < 5; i++) {
        cloud = &platformPeril_Clouds[platformPeril_CloudNum++];
        cloud->sprite = platformPeril_SpriteCreate(files[i], prios[i], attr, alphas[i]);
        platformPeril_CloudReset(cloud, i, widths[i], heights[i]);
    }
    obj->func = platformPeril_CloudMain;
}

// Makes the object of the background.
void platformPeril_BackgroundCreate(void) {
    omAddObj(100, 0, 0, -1, platformPeril_BackgroundInit);
}

// A platform shakes and falls after somebody stood on it.
void platformPeril_PlatformFall(omObjData *obj, PerilPlatform *platform) {
    u8 i;

    if (!IS_PAUSED()) {
        switch (platform->state) {
        case PLATFORM_SHAKE:
            platform->timer++;
            if (platform->timer > 25) {
                if (platform->timer % 4 == 0) {
                    for (i = 0; i < 4; i++) {
                        if (((MgPlayerData *)MgPlayerObjs[i]->data)->floorNo == ((MgObjWork *)obj->data)->no) {
                            omVibrate(i, 5, 0, 5);
                        }
                    }
                }
                obj->rot.x = RAND_SHAKE();
                obj->rot.y = RAND_SHAKE();
                obj->rot.z = RAND_SHAKE();
            }
            if (platform->timer > 50) {
                platform->state = PLATFORM_FALL;
            }
            break;
        case PLATFORM_FALL:
            platform->timer++;
            platform->fallSpeed += 5;
            obj->trans.y -= platform->fallSpeed;
            if (obj->trans.y < -2600.0f) {
                obj->trans.z = 0.0f;
                platform->state = PLATFORM_READY;
                platform->fallSpeed = 5;
                platform->timer = 0;
            }
            break;
        }
    }
}

// Moves a platform or its belt.
void platformPeril_PlatformMove(omObjData *obj) {
    MgObjWork *work = obj->data;
    PerilPlatform *platform = &platformPeril_Platforms[work->no];
    omObjData *player;
    u8 i;

    switch (obj->work[0]) {
    case PLATFORM_GOAL:
        if (platformPeril_IsStarted != 0) {
            platformPeril_StartMoveSpeed += 1.0f;
            obj->trans.z += platformPeril_StartMoveSpeed;
        }
        break;
    case PLATFORM_SLIDE:
        for (i = 0; i < 4; i++) {
            player = MgPlayerObjs[i];
            if (((MgPlayerData *)player->data)->floorNo == work->no) {
                player->trans.x += GRID(platform->dirX) / 60.0f;
            }
        }
        obj->trans.x += GRID(platform->dirX) / 60.0f;
        if (abs(obj->trans.x) > 100) {
            platform->dirX *= -1;
        }
        break;
    case PLATFORM_SMALL:
        break;
    case PLATFORM_BELT_BACK:
        if (!IS_PAUSED()) {
            for (i = 0; i < 4; i++) {
                player = MgPlayerObjs[i];
                if (((MgPlayerData *)player->data)->floorNo == work->no) {
                    player->trans.z += 7.5f;
                }
            }
        }
        Hu3DModelTexScrollSet(obj->model[0], 0.0f, platformPeril_BeltScroll2[platform->belt], 0x40, 0x20);
        if (!IS_PAUSED()) {
            platformPeril_BeltScroll2[platform->belt] += 0.6f;
        }
        break;
    case PLATFORM_BELT_FORWARD:
        if (!IS_PAUSED()) {
            for (i = 0; i < 4; i++) {
                player = MgPlayerObjs[i];
                if (((MgPlayerData *)player->data)->floorNo == work->no) {
                    player->trans.z -= 7.5f;
                }
            }
        }
        Hu3DModelTexScrollSet(obj->model[0], 0.0f, platformPeril_BeltScroll1[platform->belt], 0x40, 0x20);
        if (!IS_PAUSED()) {
            platformPeril_BeltScroll1[platform->belt] -= 0.6f;
        }
        break;
    case PLATFORM_WIDE_BELT_BACK:
        if (!IS_PAUSED()) {
            for (i = 0; i < 4; i++) {
                player = MgPlayerObjs[i];
                if (((MgPlayerData *)player->data)->floorNo == work->no) {
                    player->trans.z += 7.5f;
                }
            }
        }
        Hu3DModelTexScrollSet(obj->model[0], 0.0f, platformPeril_BeltScroll4[platform->belt], 0x40, 0x20);
        if (!IS_PAUSED()) {
            platformPeril_BeltScroll4[platform->belt] += 0.6f;
        }
        break;
    case PLATFORM_WIDE_BELT_FORWARD:
        if (!IS_PAUSED()) {
            for (i = 0; i < 4; i++) {
                player = MgPlayerObjs[i];
                if (((MgPlayerData *)player->data)->floorNo == work->no) {
                    player->trans.z -= 7.5f;
                }
            }
        }
        Hu3DModelTexScrollSet(obj->model[0], 0.0f, platformPeril_BeltScroll3[platform->belt], 0x40, 0x20);
        if (!IS_PAUSED()) {
            platformPeril_BeltScroll3[platform->belt] -= 0.6f;
        }
        break;
    }
    platformPeril_PlatformFall(obj, platform);
}

// Shows a platform and moves it ahead when it is behind the camera.
void platformPeril_PlatformMain(omObjData *obj) {
    MgObjWork *work = obj->data;
    PerilRow *row;
    PerilPlatform *platform;
    omObjData *player;
    MgPlayerData *playerWork;
    u8 i;
    f32 camZ;
    f32 z;
    f32 dist;
    f32 dx;
    f32 dz;

    switch (obj->work[1]) {
    case 0:
        camZ = CenterM[0].z - 100.0f;
        z = obj->trans.z;
        if (camZ - z < 1800.0f && z - camZ < 1150.0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            obj->work[1] = 1;
        } else if (obj->work[0] == PLATFORM_GOAL) {
            camZ = CenterM[0].z - 100.0f;
            z = obj->trans.z;
            if (camZ - z < 3200.0f && z - camZ < 1150.0) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                obj->work[1] = 1;
            }
        }
        break;
    case 1:
        row = &platformPeril_Rows[obj->work[0]];
        platformPeril_PlatformMove(obj);
        platform = &platformPeril_Platforms[work->no];
        if (obj->trans.z - (CenterM[0].z - 100.0f) > 1150.0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->work[1] = 0;
            if (row->posZ[row->index] != 0) {
                obj->trans.z = -GRID(row->posZ[row->index]);
                obj->trans.y = 0.0f;
                platform->z = obj->trans.z;
                platform->state = PLATFORM_READY;
                platform->timer = 0;
                if (obj->work[0] == PLATFORM_GOAL) {
                    platformPeril_IsStarted = 0;
                    platform->isGoal = 1;
                } else {
                    if (obj->work[0] == PLATFORM_SLIDE) {
                        obj->trans.x = platformPeril_SlideX[row->index];
                    }
                    platform->fallSpeed = 5;
                }
                row->index++;
            }
        } else {
            for (i = 0; i < 4; i++) {
                player = MgPlayerObjs[i];
                playerWork = player->data;
                if (obj->trans.z < player->trans.z - 100.0f && playerWork->floorNo != work->no && playerWork->floorNo != -1) {
                    dx = player->trans.x - obj->trans.x;
                    dz = player->trans.z - obj->trans.z;
                    dist = kmc_sqrtf(dx * dx + dz * dz);
                    if (dist < platformPeril_Nearest[i].dist) {
                        platformPeril_Nearest[i].obj = obj;
                        platformPeril_Nearest[i].dist = dist;
                        platformPeril_Nearest[i].type = obj->work[0];
                        platformPeril_Nearest[i].platform = work->no;
                    }
                }
            }
        }
        break;
    }
}

// Sets what all platforms have in common.
void platformPeril_PlatformInit(omObjData *obj, omObjData *src, s32 file, f32 x, f32 y, f32 z, u8 isCopy) {
    MgObjWork *work;

    obj->func = platformPeril_PlatformMain;
    if (!isCopy) {
        obj->model[0] = ModelRead3(file | 0x380000, 0x99);
    } else {
        obj->model[0] = Hu3DModelLink(src->model[0]);
    }
    HmfModelData[obj->model[0]].attr |= 4;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = platformPeril_PlatformNum++;
    platformPeril_Platforms[work->no].state = PLATFORM_READY;
    platformPeril_Platforms[work->no].timer = 0;
    platformPeril_Platforms[work->no].fallSpeed = 5;
    platformPeril_Platforms[work->no].isGoal = 0;
    platformPeril_Platforms[work->no].z = obj->trans.z;
    MgFloorSlowdownSet(obj, 0.5f);
}

// Makes the ground far below.
void platformPeril_GroundInit(omObjData *obj) {
    MgObjWork *work;

    platformPeril_PlatformInit(obj, NULL, 11, 0.0f, -1000.0f, 0.0f, 0);
    MgObjBoxWallSet(obj, -3000.0f, -3000.0f, -400.0f, -14000.0f, 400.0f, 0.0f);
    work = obj->data;
    obj->work[1] = obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_GROUND;
    platformPeril_Platforms[work->no].fallSpeed = 0;
    platformPeril_Platforms[work->no].radius = 0.0f;
    MgStageObjSet(0);
}

// Makes the start, which later becomes the goal.
void platformPeril_GoalInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_GOAL];
    MgObjWork *work;

    platformPeril_PlatformInit(obj, NULL, 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    MgObjBoxWallSet(obj, 0.0f, 0.0f, -400.0f, 0.0f, 400.0f, 1700.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_GOAL;
    obj->work[1] = 0;
    platformPeril_Platforms[work->no].fallSpeed = 0;
    platformPeril_Platforms[work->no].radius = 0.0f;
    platformPeril_GoalPlatform = work->no;
    row->index++;
}

// Makes a wide platform.
void platformPeril_WideInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_WIDE];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 1, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -420.0f, -250.0f, 420.0f, 250.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_WIDE;
    obj->work[1] = 0;
    platformPeril_Platforms[work->no].radius = 200.0f;
    row->index++;
}

// Makes a narrow platform.
void platformPeril_NarrowInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_NARROW];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 2, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -420.0f, -150.0f, 420.0f, 150.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_NARROW;
    obj->work[1] = 0;
    platformPeril_Platforms[work->no].radius = 100.0f;
    row->index++;
}

// Makes a platform that moves from side to side.
void platformPeril_SlideInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_SLIDE];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 4, platformPeril_SlideX[0], 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, platformPeril_SlideX[row->index], 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -320.0f, -150.0f, 320.0f, 150.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_SLIDE;
    obj->work[1] = 0;
    if (platformPeril_SlideX[row->index] == 100.0f) {
        platformPeril_Platforms[work->no].dirX = -1;
    } else {
        platformPeril_Platforms[work->no].dirX = 1;
    }
    platformPeril_Platforms[work->no].radius = 100.0f;
    row->index++;
}

// Makes a small platform.
void platformPeril_SmallInit(omObjData *obj) {
    f32 posX[6] = {-250.0f, 250.0f, -250.0f, 250.0f, -250.0f, 250.0f};
    PerilRow *row = &platformPeril_Rows[PLATFORM_SMALL];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 3, posX[0], 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, posX[row->index], 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -170.0f, -150.0f, 170.0f, 150.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_SMALL;
    obj->work[1] = 0;
    platformPeril_Platforms[work->no].radius = 100.0f;
    row->index++;
}

// Makes a platform with a belt that runs ahead.
void platformPeril_BeltForwardInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_BELT_FORWARD];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 6, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -420.0f, -150.0f, 420.0f, 150.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_BELT_FORWARD;
    obj->work[1] = 0;
    obj->work[2] = row->index;
    platformPeril_Platforms[work->no].radius = 100.0f;
    row->index++;
}

// Makes a platform with a belt that runs back.
void platformPeril_BeltBackInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_BELT_BACK];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 5, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -420.0f, -150.0f, 420.0f, 150.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_BELT_BACK;
    obj->work[1] = 0;
    obj->work[2] = row->index;
    platformPeril_Platforms[work->no].radius = 100.0f;
    row->index++;
}

// Makes a wide platform with a belt that runs ahead.
void platformPeril_WideBeltForwardInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_WIDE_BELT_FORWARD];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 8, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -420.0f, -250.0f, 420.0f, 250.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_WIDE_BELT_FORWARD;
    obj->work[1] = 0;
    obj->work[2] = row->index;
    platformPeril_Platforms[work->no].radius = 200.0f;
    row->index++;
}

// Makes a wide platform with a belt that runs back.
void platformPeril_WideBeltBackInit(omObjData *obj) {
    PerilRow *row = &platformPeril_Rows[PLATFORM_WIDE_BELT_BACK];
    MgObjWork *work;

    if (row->index == 0) {
        platformPeril_PlatformInit(obj, NULL, 7, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 0);
    } else {
        platformPeril_PlatformInit(obj, MgFloorObjs[row->firstObj], 0, 0.0f, 0.0f, -GRID(row->posZ[row->index]), 1);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -420.0f, -250.0f, 420.0f, 250.0f);
    work = obj->data;
    obj->work[0] = platformPeril_Platforms[work->no].type = PLATFORM_WIDE_BELT_BACK;
    obj->work[1] = 0;
    obj->work[2] = row->index;
    platformPeril_Platforms[work->no].radius = 200.0f;
    row->index++;
}

// Makes the objects of all platforms.
void platformPeril_PlatformCreate(void) {
    u8 i;

    MgFloorObjs[MgFloorObjNum++] = omAddObj(300, 1, 0, -1, platformPeril_GroundInit);
    platformPeril_Rows[PLATFORM_GOAL].firstObj = MgFloorObjNum;
    MgFloorObjs[MgFloorObjNum++] = omAddObj(300, 1, 0, -1, platformPeril_GoalInit);
    platformPeril_Rows[PLATFORM_WIDE].firstObj = MgFloorObjNum;
    for (i = 0; i < 4; i++) {
        MgFloorObjs[MgFloorObjNum++] = omAddObj(300, 1, 0, -1, platformPeril_WideInit);
    }
    platformPeril_Rows[PLATFORM_NARROW].firstObj = MgFloorObjNum;
    for (i = 0; i < 4; i++) {
        MgFloorObjs[MgFloorObjNum++] = omAddObj(300, 1, 0, -1, platformPeril_NarrowInit);
    }
    platformPeril_Rows[PLATFORM_SLIDE].firstObj = MgFloorObjNum;
    for (i = 0; i < 2; i++) {
        MgFloorObjs[MgFloorObjNum++] = omAddObj(300, 1, 0, -1, platformPeril_SlideInit);
    }
    platformPeril_Rows[PLATFORM_SMALL].firstObj = MgFloorObjNum;
    for (i = 0; i < 6; i++) {
        MgFloorObjs[MgFloorObjNum++] = omAddObj(300, 1, 0, -1, platformPeril_SmallInit);
    }
    platformPeril_Rows[PLATFORM_BELT_FORWARD].firstObj = MgFloorObjNum;
    for (i = 0; i < 1; i++) {
        MgFloorObjs[MgFloorObjNum] = omAddObj(300, 1, 0, -1, platformPeril_BeltForwardInit);
        omSetStatBit(MgFloorObjs[MgFloorObjNum++], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
    platformPeril_Rows[PLATFORM_BELT_BACK].firstObj = MgFloorObjNum;
    for (i = 0; i < 1; i++) {
        MgFloorObjs[MgFloorObjNum] = omAddObj(300, 1, 0, -1, platformPeril_BeltBackInit);
        omSetStatBit(MgFloorObjs[MgFloorObjNum++], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
    // The next two are the wide belts, but the game writes to the entries of the narrow ones again.
    platformPeril_Rows[PLATFORM_BELT_FORWARD].firstObj = MgFloorObjNum;
    for (i = 0; i < 1; i++) {
        MgFloorObjs[MgFloorObjNum] = omAddObj(300, 1, 0, -1, platformPeril_WideBeltForwardInit);
        omSetStatBit(MgFloorObjs[MgFloorObjNum++], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
    platformPeril_Rows[PLATFORM_BELT_BACK].firstObj = MgFloorObjNum;
    for (i = 0; i < 1; i++) {
        MgFloorObjs[MgFloorObjNum] = omAddObj(300, 1, 0, -1, platformPeril_WideBeltBackInit);
        omSetStatBit(MgFloorObjs[MgFloorObjNum++], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

// Keeps the players out of a wall.
void platformPeril_WallHitCheck(omObjData *obj) {
    omObjData *player;
    u8 i;
    f32 half;
    f32 left = obj->trans.x - 100.0f;
    f32 right = obj->trans.x + 100.0f;
    f32 near;
    f32 far;
    f32 dist1;
    f32 dist2;

    half = obj->work[2] * 50;
    near = obj->trans.z - half;
    far = obj->trans.z + half;
    for (i = 0; i < 4; i++) {
        player = MgPlayerObjs[i];
        if (left < player->trans.x && player->trans.x < right && near < player->trans.z && player->trans.z < far && player->trans.y < 200.0f) {
            dist1 = (near - far) / (right - left) * (player->trans.x - left) + far - player->trans.z;
            dist2 = (far - near) / (right - left) * (player->trans.x - left) + near - player->trans.z;
            if (dist1 > 0.0f) {
                if (dist2 > 0.0f) {
                    player->trans.z = near;
                } else {
                    player->trans.x = left;
                }
            } else {
                if (dist2 > 0.0f) {
                    player->trans.x = right;
                } else {
                    player->trans.z = far;
                }
            }
        }
    }
}

// A wall shakes and falls with its platform.
void platformPeril_WallFall(omObjData *obj) {
    switch (platformPeril_Platforms[obj->work[3]].state) {
    case PLATFORM_SHAKE:
        if (platformPeril_Platforms[obj->work[3]].timer > 30) {
            obj->rot.x = RAND_SHAKE();
            obj->rot.y = RAND_SHAKE();
            obj->rot.z = RAND_SHAKE();
        }
        break;
    case PLATFORM_FALL:
        obj->trans.y -= platformPeril_Platforms[obj->work[3]].fallSpeed;
        if (obj->trans.y < -2500.0f) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->trans.z = 0.0f;
        }
        break;
    }
}

// Shows a wall and moves it ahead when it is behind the camera.
void platformPeril_WallMain(omObjData *obj) {
    PerilWall *wall;
    u8 i;

    switch (obj->work[1]) {
    case 0:
        if ((CenterM[0].z - 100.0f) - obj->trans.z < 1600.0f && obj->trans.z - (CenterM[0].z - 100.0f) < 850.0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            obj->work[1] = 1;
            for (i = 1; i < MgFloorObjNum; i++) {
                if (obj->trans.z == MgFloorObjs[i]->trans.z) {
                    obj->work[3] = ((MgObjWork *)MgFloorObjs[i]->data)->no;
                }
            }
        }
        break;
    case 1:
        wall = &platformPeril_Walls[obj->work[0]];
        platformPeril_WallHitCheck(obj);
        platformPeril_WallFall(obj);
        if (obj->trans.z - (CenterM[0].z - 100.0f) > 950.0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            obj->work[1] = 0;
            if (wall->posZ[wall->index] != 0) {
                obj->trans.x = GRID(wall->posX[wall->index]);
                obj->trans.y = 0.0f;
                obj->trans.z = -GRID(wall->posZ[wall->index]);
                wall->index++;
            }
        }
        break;
    }
}

// Sets what all walls have in common.
void platformPeril_WallInit(omObjData *obj, omObjData *src, s32 file, f32 x, f32 y, f32 z, u8 isCopy) {
    obj->func = platformPeril_WallMain;
    if (!isCopy) {
        obj->model[0] = ModelRead3(file | 0x380000, 0x99);
    } else {
        obj->model[0] = Hu3DModelLink(src->model[0]);
    }
    HmfModelData[obj->model[0]].attr |= 4;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Makes a short wall.
void platformPeril_ShortWallInit(omObjData *obj) {
    PerilWall *wall = &platformPeril_Walls[0];

    if (wall->index == 0) {
        platformPeril_WallInit(obj, NULL, 10, GRID(wall->posX[wall->index]), 0.0f, -GRID(wall->posZ[wall->index]), 0);
        wall->firstObj = obj;
    } else {
        platformPeril_WallInit(obj, wall->firstObj, 0, GRID(wall->posX[wall->index]), 0.0f, -GRID(wall->posZ[wall->index]), 1);
    }
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 2;
    obj->work[3] = 0;
    wall->index++;
}

// Makes a long wall.
void platformPeril_LongWallInit(omObjData *obj) {
    PerilWall *wall = &platformPeril_Walls[1];

    if (wall->index == 0) {
        platformPeril_WallInit(obj, NULL, 9, GRID(wall->posX[wall->index]), 0.0f, -GRID(wall->posZ[wall->index]), 0);
        wall->firstObj = obj;
    } else {
        platformPeril_WallInit(obj, wall->firstObj, 0, GRID(wall->posX[wall->index]), 0.0f, -GRID(wall->posZ[wall->index]), 1);
    }
    obj->work[0] = 1;
    obj->work[1] = 0;
    obj->work[2] = 4;
    obj->work[3] = 0;
    wall->index++;
}

// Makes the objects of the walls.
void platformPeril_WallCreate(void) {
    u8 i;

    for (i = 0; i < 2; i++) {
        omAddObj(350, 1, 0, -1, platformPeril_ShortWallInit);
    }
    for (i = 0; i < 1; i++) {
        omAddObj(350, 1, 0, -1, platformPeril_LongWallInit);
    }
}

// Shadow of a coin on a platform that falls.
void platformPeril_CoinShadowMain(omObjData *obj) {
    f32 scale;

    switch (platformPeril_Platforms[obj->work[1]].state) {
    case PLATFORM_SHAKE:
        if (platformPeril_Platforms[obj->work[1]].timer > 30) {
            HmfModelData[obj->model[1]].rot.x = RAND_SHAKE();
            HmfModelData[obj->model[1]].rot.y = RAND_SHAKE();
            HmfModelData[obj->model[1]].rot.z = RAND_SHAKE();
        }
        break;
    case PLATFORM_FALL:
        HmfModelData[obj->model[1]].pos.y -= platformPeril_Platforms[obj->work[1]].fallSpeed;
        scale = 1.0f - (platformPeril_Platforms[obj->work[1]].timer - 50) / 10.0f;
        Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
        if (scale < 0.0f) {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        break;
    }
}

// Shows a coin and moves it ahead when it is behind the camera.
void platformPeril_CoinMain(omObjData *obj) {
    MgItemWork *work = obj->data;
    u8 found = 0;
    u8 i;

    switch (obj->work[0]) {
    case 0:
        if ((CenterM[0].z - 100.0f) - obj->trans.z < 1300.0f) {
            work->active = 1;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            obj->work[0] = 1;
            for (i = 1; i < MgFloorObjNum; i++) {
                if (abs(obj->trans.z - MgFloorObjs[i]->trans.z) < 100) {
                    if (found == 0) {
                        obj->work[1] = ((MgObjWork *)MgFloorObjs[i]->data)->no;
                    } else if (abs(obj->trans.x - MgFloorObjs[i]->trans.x) < 200) {
                        obj->work[1] = ((MgObjWork *)MgFloorObjs[i]->data)->no;
                    }
                    found++;
                }
            }
        }
        break;
    case 1:
        platformPeril_CoinShadowMain(obj);
        if (obj->trans.z - (CenterM[0].z - 100.0f) > 1150.0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            if (platformPeril_CoinIndex < 20) {
                obj->trans.x = GRID(platformPeril_CoinColumns[platformPeril_CoinIndex]);
                obj->trans.z = -GRID(platformPeril_CoinRows[platformPeril_CoinIndex++]);
                Hu3DModelPosSet(obj->model[1], obj->trans.x, 12.0f, obj->trans.z);
                Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
                obj->work[0] = 0;
            }
        }
        break;
    }
}

// Makes a coin.
void platformPeril_CoinInit(omObjData *obj) {
    MgItemWork *work;

    OBJ_WORK_ALLOC(obj, MgItemWork);
    work = obj->data;
    if (platformPeril_CoinIndex == 0) {
        work->sprModel = SprModelRead(14, 0x299, 8);
        obj->model[0] = HmfSprData[work->sprModel].model;
        platformPeril_CoinAnimNo = work->sprModel;
    } else {
        work->sprModel = HmfSprModelLink(platformPeril_CoinAnimNo, 8);
        obj->model[0] = HmfSprData[work->sprModel].model;
    }
    obj->model[1] = ModelRead3(1, 0x689);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    MgObjSpriteModelAdd(obj, 3, 0x14, 0x28D, 8);
    HmfSprAlphaSet(work->sprites[3], 0xF0);
    HmfSprColorSet(work->sprites[3], 0xFF, 0xFF, 0xBE);
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    obj->trans.x = GRID(platformPeril_CoinColumns[platformPeril_CoinIndex]);
    obj->trans.y = 200.0f;
    obj->trans.z = -GRID(platformPeril_CoinRows[platformPeril_CoinIndex++]);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 12.0f, obj->trans.z);
    obj->work[0] = 0;
    work->unk44 = 0.0f;
    work->radius = 40.0f;
    work->height = 100.0f;
    work->timer = 0;
    work->type = 3;
    work->lifeTime = 2000;
    work->flags = 0;
    work->speed = 1.2f;
    work->no = 0;
    work->active = 0;
    MgObjScaleSet(obj, 2.5f, 2.5f, 2.5f);
    Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->func = platformPeril_CoinMain;
}

// Makes the objects of the coins.
void platformPeril_CoinCreate(void) {
    u8 i;

    for (i = 0; i < 8; i++) {
        MgObjs[MgObjNum++] = omAddObj(400, 5, 5, -1, platformPeril_CoinInit);
    }
}

// Turns the stick by the angle of the camera.
void platformPeril_StickRotate(u8 pad) {
    f32 stickX = HuPadStkX[pad];
    f32 stickY = HuPadStkY[pad];
    f32 length = kmc_sqrtf(stickX * stickX + stickY * stickY);
    f32 angle;

    if (atan2df(stickX, stickY) - CRotM[0].y < -180.0f) {
        angle = 180.0f;
    } else {
        angle = atan2df(stickX, stickY) - CRotM[0].y;
    }
    HuPadStkX[pad] = length * sindf(angle);
    HuPadStkY[pad] = length * cosdf(angle);
}

// Looks whether a player has reached the goal.
void platformPeril_GoalCheck(omObjData *obj) {
    MgPlayerData *work = obj->data;

    if (platformPeril_Platforms[platformPeril_GoalPlatform].isGoal) {
        if (abs(obj->trans.x) > 350.0) {
            if (obj->trans.z < platformPeril_Platforms[platformPeril_GoalPlatform].z + 1700.0f + 20.0f) {
                obj->trans.z = platformPeril_Platforms[platformPeril_GoalPlatform].z + 1700.0f + 20.0f;
            }
        }
        if (work->floorNo == platformPeril_GoalPlatform) {
            if (obj->trans.z > platformPeril_Platforms[work->floorNo].z + 1700.0f - 10.0f) {
                platformPeril_PadClear((u8)work->padNo);
                obj->trans.z = platformPeril_Platforms[platformPeril_GoalPlatform].z + 1700.0f + 5.0f;
            }
        }
        if (platformPeril_Platforms[platformPeril_GoalPlatform].z + 1700.0f >= obj->trans.z + 10.0f && obj->trans.y > -1.0f) {
            obj->work[1] = PERIL_PLAYER_GOAL;
            if (platformPeril_Winner == obj->work[0]) {
                if (platformPeril_IsGoalStickSet == 0) {
                    if (obj->trans.x > 200.0f) {
                        platformPeril_GoalStickDir = 30;
                    } else if (obj->trans.x < -300.0f) {
                        platformPeril_GoalStickDir = 60;
                    } else {
                        platformPeril_GoalStickDir = 45;
                    }
                    platformPeril_IsGoalStickSet = 1;
                }
                platformPeril_GoalStick--;
                if (platformPeril_GoalStick != 0) {
                    HuPadStkX[work->padNo] = sindf(platformPeril_GoalStickDir) * platformPeril_GoalStick;
                    HuPadStkY[work->padNo] = cosdf(platformPeril_GoalStickDir) * platformPeril_GoalStick;
                } else {
                    platformPeril_GoalStick = platformPeril_IsGoalReached = 1;
                    platformPeril_PadClear((u8)work->padNo);
                    if (platformPeril_State.state != PERIL_GAME_GOAL_CAMERA && platformPeril_State.state != PERIL_GAME_RESULT) {
                        if (platformPeril_IsCoaster == 0) {
                            platformPeril_State.state = PERIL_GAME_GOAL;
                        } else {
                            platformPeril_State.state = PERIL_GAME_RESULT;
                        }
                    }
                }
            }
            if (obj->trans.x > 300.0) {
                obj->trans.x = 300.0f;
            } else if (obj->trans.x < -300.0) {
                obj->trans.x = -300.0f;
            }
        }
        if (platformPeril_IsGoalReached) {
            platformPeril_PadClear((u8)work->padNo);
        }
    }
}

// A player runs and jumps by itself at the start.
void platformPeril_PlayerStart(omObjData *obj) {
    MgPlayerData *work = obj->data;

    platformPeril_PadClear((u8)work->padNo);
    HuPadStkX[work->padNo] = 45;
    HuPadStkY[work->padNo] = 45;
    if (obj->trans.z < 100.0f && obj->trans.z > -200.0f) {
        platformPeril_IsStarted = 1;
        HuPadBtn[work->padNo] |= A_BUTTON;
        HuPadBtnDown[work->padNo] |= A_BUTTON;
    } else if (obj->trans.z < -200.0f) {
        obj->work[1] = PERIL_PLAYER_RUN;
    }
}

// A player falls off the course.
void platformPeril_PlayerFall(omObjData *obj) {
    u8 i;

    if (obj->work[1] != PERIL_PLAYER_OUT && obj->trans.y < -500.0f) {
        if (obj->work[3] == 0) {
            CharFXPlayPlayer(0x111, obj->work[0]);
            obj->work[3] = 1;
            for (i = 1; i < MgFloorObjNum; i++) {
                MgPlayerHitFlagSet(obj, i, 1);
            }
        } else {
            obj->work[3]++;
        }
        if (obj->trans.y < -2300.0f) {
            obj->work[1] = PERIL_PLAYER_OUT;
            platformPeril_OutNum++;
            obj->trans.y = -2300.0f;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            if (platformPeril_IsCoaster != 0 && platformPeril_HumanPlayer == obj->work[0]) {
                platformPeril_State.state = PERIL_GAME_COASTER_OUT;
            }
        }
    }
}

// Moves a player.
void platformPeril_PlayerMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    PerilPlatform *platform;
    f32 z;

    if (obj->work[1] == PERIL_PLAYER_START) {
        platformPeril_PlayerStart(obj);
        platformPeril_StickRotate(work->padNo);
        platformPeril_Nearest[obj->work[0]].dist = 9999.0f;
        MgPlayerMain(obj);
        MgPlayerMotionUpdate(obj);
    } else if (obj->work[1] != PERIL_PLAYER_WAIT) {
        if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
            platformPeril_ComMain(obj);
        }
        if (obj->work[1] == PERIL_PLAYER_GOAL) {
            platformPeril_PadClear((u8)work->padNo);
        }
        platformPeril_GoalCheck(obj);
        platformPeril_StickRotate(work->padNo);
        platformPeril_Nearest[obj->work[0]].dist = 9999.0f;
        if (obj->work[1] != PERIL_PLAYER_OUT) {
            MgPlayerMain(obj);
            MgPlayerMotionUpdate(obj);
        }
    }
    platform = &platformPeril_Platforms[work->floorNo];
    if (platform->fallSpeed != 0 && platform->state == PLATFORM_READY && platform->timer == 0) {
        platform->state = PLATFORM_SHAKE;
    }
    platformPeril_PlayerFall(obj);
    z = obj->trans.z + 200.0f;
    if (z < platformPeril_FrontZ) {
        platformPeril_FrontZ = z;
    }
}

// Makes a player.
void platformPeril_PlayerInit(omObjData *obj) {
    s32 attr = 0x699;
    f32 startX[4] = {-300.0f, -100.0f, 100.0f, 300.0f};
    f32 y;
    s32 character;
    s32 dir;
    s32 file;
    s32 anim;
    MgPlayerData *work;
    u8 i;

    obj->work[0] = MgPlayerNum;
    character = gPlayers[MgPlayerNum].character;
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    anim = CharFileNoTbl[character].model[2];
    MgPlayerCreate(obj, dir, file, MgPlayerNum, attr, attr);
    MgPlayerSubModelCreate(obj, 9, dir | anim, 0x699, 2600.0f);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 4, 1, 99);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 0xD, dir | 0xC7, 1, 999);
    MgPlayerMotionRegister(obj, 0xE, dir | 0xC8, 1, 999);
    obj->trans.x = startX[platformPeril_PlaceOrder[MgPlayerNum]];
    obj->trans.y = y = 1.0f;
    obj->trans.z = 300.0f;
    obj->work[1] = PERIL_PLAYER_WAIT;
    obj->work[2] = 0;
    obj->work[3] = 0;
    platformPeril_ComInit(gPlayers[obj->work[0]].cpu_difficulty, obj->work[0]);
    work = obj->data;
    work->stateFlags = 0x200;
    work->angle = 180.0f;
    MgPlayerRadiusSet(obj, 30.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, y, obj->trans.z);
    for (i = 0; i < MgFloorObjNum; i++) {
        MgPlayerHitFlagSet(obj, i, 2);
    }
    obj->func = platformPeril_PlayerMain;
    MgPlayerNum++;
    mgPlayStat = 1;
    HuPadStkX[work->padNo] = 0;
    HuPadStkY[work->padNo] = 0;
    HuPadBtn[work->padNo] = 0;
    HuPadBtnDown[work->padNo] = 0;
    MgPlayerMain(obj);
}

// Makes the objects of the players.
void platformPeril_PlayerCreate(void) {
    u8 i;

    MgPhysicsInit();
    MgShadowTypeSet(0);
    MgKnockbackF = 0;
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[i] = omAddObj(500, 10, 60, -1, platformPeril_PlayerInit);
    }
}

// Messages, winner and coins.
void platformPeril_GameMain(omObjData *obj) {
    u8 players[4];
    u8 count = 0;
    u8 i;

    switch (platformPeril_State.state) {
    case PERIL_GAME_OPENING:
        if (WipeStatGet() == 0 && platformPeril_IsIntroSoundOn == 0) {
            HuAudFXPlay(0x4B0);
            platformPeril_IsIntroSoundOn = 1;
        }
        break;
    case PERIL_GAME_MESSAGE:
        GMesCreate(GMES_MES_START_A);
        platformPeril_State.state = PERIL_GAME_READY;
        break;
    case PERIL_GAME_READY:
        platformPeril_State.timer++;
        if (platformPeril_State.timer == 30) {
            for (i = 0; i < 4; i++) {
                MgPlayerObjs[i]->work[1] = PERIL_PLAYER_START;
            }
            platformPeril_State.state = PERIL_GAME_RUN;
            platformPeril_State.timer = 0;
        }
        break;
    case PERIL_GAME_RUN:
        if (platformPeril_IsFinishShown == 0) {
            for (i = 0; i < 4; i++) {
                if (MgPlayerObjs[i]->work[1] == PERIL_PLAYER_GOAL) {
                    players[count++] = i;
                }
            }
            if (count != 0) {
                platformPeril_Winner = players[rand16() % count];
                HuAudSeqFadeOut(120);
                GMesCreate(GMES_MES_FINISH_A);
                platformPeril_IsFinishShown = 1;
            }
            if (platformPeril_OutNum == 4) {
                platformPeril_State.state = PERIL_GAME_DRAW;
            }
        }
        break;
    case PERIL_GAME_DRAW:
        if (platformPeril_State.timer == 10) {
            HuAudSeqFadeOut(75);
            GMesCreate(GMES_MES_FINISH_A);
        } else if (GMesStatGet() == 2 && platformPeril_State.timer > 10 && platformPeril_State.timer < 60) {
            GMesCreate(GMES_MES_DRAW);
            PlayMusic(0x57);
        } else if (platformPeril_State.timer == 150) {
            InitFadeOut(0, 20);
        } else if (WipeStatGet() == 0 && platformPeril_State.timer > 150) {
            omOvlReturnEx(1);
        }
        platformPeril_State.timer++;
        break;
    case PERIL_GAME_RESULT:
        if (platformPeril_IsCoaster == 0) {
            if (platformPeril_State.timer == 0) {
                PlayMusic(0x51);
                for (i = 0; i < 4; i++) {
                    if (i == platformPeril_Winner) {
                        MgPlayerMotionSet(MgPlayerObjs[i], 0xD);
                        gPlayers[i].coins_mg_bonus += 10;
                    } else {
                        MgPlayerMotionSet(MgPlayerObjs[i], 0xE);
                    }
                }
                GMesCreate(GMES_MES_WINNER, gPlayers[platformPeril_Winner].character);
            } else if (platformPeril_State.timer == 10) {
                CharVoicePlay(CharFileNoTbl[gPlayers[platformPeril_Winner].character].motionDir | 0xC7);
            } else if (platformPeril_State.timer == 120) {
                InitFadeOut(0, 20);
            } else if (WipeStatGet() == 0 && platformPeril_State.timer > 120) {
                omOvlReturnEx(1);
            }
        } else {
            if (platformPeril_State.timer == 15) {
                InitFadeOut(0, 20);
                gPlayers[platformPeril_Winner].coins_mg_bonus += 10;
            } else if (WipeStatGet() == 0 && platformPeril_State.timer > 15) {
                omOvlReturnEx(1);
            }
        }
        platformPeril_State.timer++;
        break;
    case PERIL_GAME_COASTER_OUT:
        if (platformPeril_State.timer == 0) {
            if (platformPeril_Winner == -1) {
                HuAudSeqFadeOut(75);
                GMesCreate(GMES_MES_FINISH_A);
            }
        } else if (GMesStatGet() == 2 && platformPeril_State.timer < 60) {
            InitFadeOut(0, 20);
        } else if (WipeStatGet() == 0 && platformPeril_State.timer > 60) {
            omOvlReturnEx(1);
        }
        platformPeril_State.timer++;
        break;
    }
    platformPeril_CameraMain();
}

// Makes all objects.
void platformPeril_GameInit(omObjData *obj) {
    platformPeril_BackgroundCreate();
    platformPeril_PlatformCreate();
    platformPeril_WallCreate();
    platformPeril_CoinCreate();
    platformPeril_PlayerCreate();
    InitFadeIn(0, 16);
    obj->func = platformPeril_GameMain;
}

// Leaves the minigame.
void platformPeril_OvlExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Waits until the picture is dark.
void platformPeril_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = platformPeril_OvlExit;
    }
}

// Leaves the game when it is stopped from the pause menu.
void platformPeril_ExitRequestCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = platformPeril_FadeOutWait;
    }
}

// Places of the camera at the goal.
void platformPeril_GoalCameraSet(PerilCamKey *key) {
    key->time = 45.0f;
    key->zoom = (s32)CZoomM[0];
    key->center.x = CenterM[0].x;
    key->center.y = CenterM[0].y;
    key->center.z = CenterM[0].z;
    key->rot.x = CRotM[0].x;
    key->rot.y = CRotM[0].y;
    key->rot.z = CRotM[0].z;
    key++;
    key->time = 0.0f;
    key->zoom = 550;
    key->center.x = MgPlayerObjs[platformPeril_Winner]->trans.x + 15.0f;
    key->center.y = MgPlayerObjs[platformPeril_Winner]->trans.y + 100.0f;
    key->center.z = MgPlayerObjs[platformPeril_Winner]->trans.z - 50.0f;
    key->rot.x = 340.0f;
    key->rot.y = 160.0f;
    key->rot.z = 0.0f;
    key++;
    key->time = 0.0f;
    key->zoom = 0;
    key->center.x = 0.0f;
    key->center.y = 0.0f;
    key->center.z = 0.0f;
    key->rot.x = 0.0f;
    if (((MgPlayerData *)MgPlayerObjs[platformPeril_Winner]->data)->angle > key->rot.x) {
        key->rot.y = ((MgPlayerData *)MgPlayerObjs[platformPeril_Winner]->data)->angle;
    } else {
        key->rot.y = -((MgPlayerData *)MgPlayerObjs[platformPeril_Winner]->data)->angle;
    }
    key->rot.z = 0.0f;
}

// Sets the camera between two places.
void platformPeril_CameraKeySet(PerilCamKey *key, f32 rate) {
    CZoomM[0] = LERP(key[0].zoom, (f32)key[1].zoom, rate);
    CenterM[0].x = LERP(key[0].center.x, key[1].center.x, rate);
    CenterM[0].y = LERP(key[0].center.y, key[1].center.y, rate);
    CenterM[0].z = LERP(key[0].center.z, key[1].center.z, rate);
    CRotM[0].x = LERP(key[0].rot.x, key[1].rot.x, rate);
    CRotM[0].y = LERP(key[0].rot.y, key[1].rot.y, rate);
    CRotM[0].z = LERP(key[0].rot.z, key[1].rot.z, rate);
}

// Moves the camera.
void platformPeril_CameraMain(void) {
    if (CRotM[0].x > 360.0f) {
        CRotM[0].x -= 360.0f;
    } else if (CRotM[0].x < 0.0f) {
        CRotM[0].x += 360.0f;
    }
    if (CRotM[0].y > 360.0f) {
        CRotM[0].y -= 360.0f;
    } else if (CRotM[0].y < 0.0f) {
        CRotM[0].y += 360.0f;
    }
    switch (platformPeril_State.state) {
    case PERIL_GAME_OPENING:
        platformPeril_CameraRate = platformPeril_CameraKeyTimer / platformPeril_CameraKeys[platformPeril_CameraKeyNo].time;
        platformPeril_CameraKeySet(&platformPeril_CameraKeys[platformPeril_CameraKeyNo], sindf(platformPeril_CameraRate * 90.0) * sindf(platformPeril_CameraRate * 90.0));
        if (++platformPeril_CameraKeyTimer >= platformPeril_CameraKeys[platformPeril_CameraKeyNo].time) {
            platformPeril_CameraKeyTimer = 0;
            if (++platformPeril_CameraKeyNo >= 3) {
                platformPeril_CameraRate = 0.0f;
                platformPeril_State.state = PERIL_GAME_MESSAGE;
            }
            if (platformPeril_CameraKeyTimer == 0 && platformPeril_CameraKeyNo == 2) {
                PlayMusic(0x24);
            }
        }
        break;
    case PERIL_GAME_RUN:
        CenterM[0].z = platformPeril_FrontZ;
        break;
    case PERIL_GAME_GOAL:
        platformPeril_GoalCameraSet(platformPeril_GoalCameraKeys);
        platformPeril_CameraRate = 0.0f;
        platformPeril_CameraKeyNo = 0;
        platformPeril_State.state = PERIL_GAME_GOAL_CAMERA;
        break;
    case PERIL_GAME_GOAL_CAMERA:
        platformPeril_CameraRate = platformPeril_CameraKeyTimer / platformPeril_GoalCameraKeys[platformPeril_CameraKeyNo].time;
        platformPeril_CameraKeySet(&platformPeril_GoalCameraKeys[platformPeril_CameraKeyNo], sindf(platformPeril_CameraRate * 90.0) * sindf(platformPeril_CameraRate * 90.0));
        ((MgPlayerData *)MgPlayerObjs[platformPeril_Winner]->data)->angle =
            (platformPeril_GoalCameraKeys[platformPeril_CameraKeyNo + 1].rot.y - platformPeril_GoalCameraKeys[platformPeril_CameraKeyNo + 2].rot.y) * sindf(platformPeril_CameraRate * 90.0) * sindf(platformPeril_CameraRate * 90.0) +
            platformPeril_GoalCameraKeys[platformPeril_CameraKeyNo + 2].rot.y;
        if (++platformPeril_CameraKeyTimer >= platformPeril_GoalCameraKeys[platformPeril_CameraKeyNo].time) {
            platformPeril_CameraKeyTimer = 0;
            if (++platformPeril_CameraKeyNo != 0) {
                platformPeril_State.state = PERIL_GAME_RESULT;
            }
        }
        break;
    }
}

// Clears the state and shuffles the start places.
void platformPeril_WorkInit(void) {
    u8 i;
    u8 j;

    platformPeril_State.state = PERIL_GAME_OPENING;
    platformPeril_State.timer = 0;
    // The game clears three of the four entries here.
    for (i = 0; i < 3; i++) {
        platformPeril_Nearest[i].type = 0;
        platformPeril_Nearest[i].dist = 9999.0f;
    }
    for (i = 0; i < 4; i++) {
        platformPeril_PlaceOrder[i] = rand16() % 4;
        for (j = 0; j < i; j++) {
            if (platformPeril_PlaceOrder[j] == platformPeril_PlaceOrder[i]) {
                i--;
                break;
            }
        }
    }
    platformPeril_Clouds = HuMemAllocTag(5 * sizeof(PerilCloud), OM_OBJ_TAG);
    platformPeril_GoalCameraKeys = HuMemAllocTag(3 * sizeof(PerilCamKey), OM_OBJ_TAG);
}

// Makes the camera, the lights and the main objects.
void platformPeril_SystemInit(void) {
    omObjData *obj;
    u8 i = 0;

    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfLightColorSet(0, 64, 64, 64);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, 0.0f, 100.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 26.2f, 80.0f, 8000.0f);
    if (_CheckFlag(FLAG_COASTER) != 0) {
        platformPeril_IsCoaster = 1;
        for (; i < 4; i++) {
            if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                platformPeril_HumanPlayer = i;
            }
        }
    }
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    platformPeril_WorkInit();
    omAddObj(1000, 0, 0, -1, platformPeril_GameInit);
    omAddObj(1000, 0, 0, -1, platformPeril_ExitRequestCheck);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "START" in full width letters (Shift-JIS)
    GMesPreload("\x82\x65\x82\x68\x82\x6d\x82\x68\x82\x72\x82\x67", 1); // "FINISH" in full width letters (Shift-JIS)
    GMesPreload("\x82\x63\x82\x71\x82\x60\x82\x76", 1); // "DRAW" in full width letters (Shift-JIS)
}
