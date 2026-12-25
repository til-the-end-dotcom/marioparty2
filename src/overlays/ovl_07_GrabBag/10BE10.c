/*
 * Grab Bag, a battle minigame for four players. This file: entry, rules and the mushrooms.
 *
 * Each player carries a bag with mushrooms. A player who grabs the bag of another from behind and
 * presses the button fast enough steals mushrooms; one golden mushroom counts as three. After 31
 * seconds the one with the most mushrooms wins.
 *
 * Main follows the shared state of the minigame (0 before the start, 1 the game, 2 the end, 3
 * leaving). 10F470.c has the players, 10E130.c the stage.
 */
#include "common.h"
#include "types.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "overlays/ovl_07.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)

extern s8 grabBag_isFinishShown; // FINISH has been shown
extern u32 grabBag_introTime; // frames before the start, two per call
extern u32 grabBag_outroTime; // frames after the end, two per call
extern u32 grabBag_playTime; // frames of the game
extern s32 grabBag_fadeTime; // frames of the last fade out, two per call
extern s32 grabBag_endTimer; // frames since the winner is shown
extern s8 grabBag_exitState; // 0 not left early, 1 fades out, 2 left
extern s32 grabBag_itemCount; // number of the item that is set up
extern Vec grabBag_rowPos[]; // first place of the row of mushrooms for each start place
extern f32 grabBag_hopAngles[]; // angle of the arc in which each mushroom flies
extern f32 grabBag_mushroomGrowth[][BAG_MUSHROOM_MAX]; // added size of each mushroom while it flies
extern s8 grabBag_isMusicFading; // the music fades out, near the end of the count
extern s16 grabBag_introSound; // sound of the mushrooms that fly into the bags
extern BagItem *grabBag_item; // work of the flying mushroom that is moved
extern s32 grabBag_rowTimer; // frames of the rows, counted four times per frame
extern s16 grabBag_countSound; // sound of a mushroom that is counted
extern s16 grabBag_goldenModel; // model of the golden mushroom
extern s16 grabBag_mushroomModel; // model of the mushroom
extern s16 grabBag_glitterModel; // model of the glitter on a mushroom
extern s16 grabBag_glitterSprite; // sprite of the glitter
extern Vec grabBag_rowMushroomPos[][BAG_MUSHROOM_MAX]; // places of the mushrooms of each row
extern Vec grabBag_rowDirs[]; // direction in which the mushrooms of each player fly
extern s8 grabBag_isEndScene; // the scene at the end runs
extern s8 grabBag_resultCount; // mushrooms that have been counted out at the end
extern s8 grabBag_isWinnerShown; // the winner is shown
extern s8 grabBag_timeLimit; // length of the game in seconds
extern s8 grabBag_goldenOwner; // player who has the golden mushroom
extern s8 grabBag_isCountDone; // all mushrooms have been counted out
extern s32 grabBag_isDraw; // the game ends in a draw
void grabBag_StageCreate(void);
void grabBag_PlayerCreate(void);

void grabBag_OvlEntry(void);
void grabBag_CameraInit(void);
void grabBag_TimeUpdate(omObjData *obj, s32 time);
void grabBag_Main(omObjData *obj);
void grabBag_ItemCreate(void);
void grabBag_ItemInit(omObjData *obj);
void grabBag_ItemMain(omObjData *obj);
void grabBag_ItemRowInit(omObjData *obj);
void grabBag_ItemRowMain(omObjData *obj);
Vec grabBag_DirGet(f32 fromX, f32 fromY, f32 fromZ, f32 toX, f32 toY, f32 toZ);
void grabBag_ItemReset(BagItem *item);

// Starts the minigame and adds its objects.
void grabBag_OvlEntry(void) {
    s16 model;

    Hu3DAnimInit(16);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(64);
    omInitObjMan(48, 0);
    omSysObjInit();
    grabBag_goldenOwner = rand8() >> 6;
    grabBag_timeLimit = 31;
    grabBag_isWinnerShown = 0;
    grabBag_isCountDone = 0;
    grabBag_isEndScene = 0;
    grabBag_resultCount = 0;
    model = SprModelRead(0x170011, 0x289, 8);
    grabBag_mushroomModel = HmfSprData[model].model;
    Hu3DModelPosSet(grabBag_mushroomModel, 1000.0f, 1000.0f, 1000.0f);
    grabBag_glitterSprite = SprModelRead(0x14, 0x289, 8);
    grabBag_glitterModel = HmfSprData[grabBag_glitterSprite].model;
    Hu3DModelPosSet(grabBag_glitterModel, 1000.0f, 1000.0f, 1000.0f);
    grabBag_goldenModel = ModelRead2(0x170012, 0x28D);
    MgPlayStatInitSet();
    grabBag_CameraInit();
    grabBag_StageCreate();
    grabBag_ItemCreate();
    grabBag_PlayerCreate();
    Hu3DBGColorSet(0, 0, 0);
    InitFadeIn(0, 16);
}

// Sets the start position and the lens of the camera.
void grabBag_CameraInit(void) {
    s32 cam;
    HuCamera *camera;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet((u8)cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet((u8)cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cam, 27.211f, 80.0f, 8000.0f);
    camera = &gCameraList[cam];
    camera->pos.x = -1.965f;
    camera->pos.y = 1392.72f;
    camera->pos.z = 1374.455f;
    camera->at.x = -1.965f;
    camera->at.y = 60.495f;
    camera->at.z = 20.66f;
    dx = camera->at.x - camera->pos.x;
    dy = camera->at.y - camera->pos.y;
    dz = camera->at.z - camera->pos.z;
    dist = dx * dx + dy * dy;
    dist = kmc_sqrtf(dist + dz * dz);
    dx /= dist;
    dy /= dist;
    dz /= dist;
    camera->up.x = dx;
    camera->up.y = dy;
    camera->up.z = dz;
}

// Counts the time down.
void grabBag_TimeUpdate(omObjData *obj, s32 time) {
    s32 left = 1800;

    switch (mgPlayStat) {
        case MG_PLAY_READY:
            if (time == 16) {
                grabBag_introSound = HuAudFXPlay(0x4A3);
            } else if (time == 90) {
                HuAudFXFadeOut(grabBag_introSound, 30);
            } else if (time == 120) {
                GMesCreate(GMES_MES_START_A);
                if (GMesStatGet() != 0) {
                    GMesStatGet();
                }
            }
            break;
        case MG_PLAY_GAME:
            if (time == 0) {
                GMesCreate(GMES_MES_TIMER, grabBag_timeLimit, 160, 32);
                if (GMesStatGet() != 0) {
                    GMesStatGet();
                }
            }
            if (!IS_PAUSED()) {
                left = grabBag_timeLimit * 30 - time;
            }
            if (left <= 0) {
                GMesTimerEnd();
                HuAudSeqFadeOut(40);
                MgPlayStatFinishSet();
            } else {
                GMesTimerValueSet(left / 30);
            }
            break;
        case MG_PLAY_END:
            if (time == 0) {
                MgSeStopAll();
                GMesTimerEnd();
                if (grabBag_isFinishShown == 0) {
                    GMesCreate(GMES_MES_FINISH_A);
                    grabBag_isFinishShown = 1;
                }
            } else if (GMesStatGet() != 0) {
                GMesStatGet();
            }
            break;
    }
}

// The rules: start, time limit, winner and end.
void grabBag_Main(omObjData *obj) {
    HuCamera *camera;

    switch (grabBag_exitState) {
        case 0:
            if (omSysExitReq == 1) {
                HuAudFXStopAll();
                HuAudSeqFadeOut(40);
                InitFadeOut(0, 20);
                grabBag_exitState = 1;
            }
            break;
        case 1:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
                grabBag_exitState = 2;
            }
            break;
    }
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case MG_PLAY_READY:
            if (!IS_PAUSED()) {
                if (grabBag_introTime >= 240) {
                    MgPlayStatGameSet();
                } else if (grabBag_introTime == 20) {
                    PlayMusic(0x1E);
                }
                grabBag_TimeUpdate(obj, grabBag_introTime);
                grabBag_introTime += 2;
            }
            break;
        case MG_PLAY_GAME:
            if (!IS_PAUSED()) {
                grabBag_TimeUpdate(obj, grabBag_playTime);
                grabBag_playTime++;
            }
            break;
        case MG_PLAY_END:
            if (grabBag_isWinnerShown == 1) {
                if ((_CheckFlag(FLAG_COASTER) != 0 && grabBag_endTimer == 60) || (grabBag_isDraw == 0 && grabBag_endTimer == 120) || (grabBag_isDraw == 1 && grabBag_endTimer == 168)) {
                    InitFadeOut(0, 20);
                    MgPlayStatExitSet();
                }
                grabBag_endTimer++;
            }
            grabBag_TimeUpdate(obj, grabBag_outroTime);
            grabBag_outroTime += 2;
            break;
        case MG_PLAY_LEAVE:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            grabBag_fadeTime += 2;
            break;
    }
    camera = &gCameraList[0];
    Hu3DCamSetPositionOrientation(0, &camera->pos, &camera->at, &camera->up);
    Hu3DCamUpdateMtx(0);
}

// Adds two mushrooms and two golden mushrooms that fly from bag to bag, and the rows of the players.
void grabBag_ItemCreate(void) {
    s32 i;

    MgObjNum = 0;
    for (i = 0; i < 4; i++) {
        MgObjs[MgObjNum++] = omAddObj(3, 16, 0, -1, grabBag_ItemInit);
    }
    for (i = 0; i < 4; i++) {
        MgObjs[MgObjNum++] = omAddObj(4, 16, 0, -1, grabBag_ItemRowInit);
    }
}

// Loads a flying mushroom.
void grabBag_ItemInit(omObjData *obj) {
    BagItem *item;

    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->func = grabBag_ItemMain;
    obj->data = HuMemAllocTag(sizeof(BagItem), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(BagItem));
    item = obj->data;
    if (!(grabBag_itemCount & 1)) {
        item->base.sprModel = grabBag_mushroomModel;
        obj->model[0] = Hu3DModelLink(grabBag_mushroomModel);
        HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
        obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        obj->model[0] = Hu3DModelLink(grabBag_goldenModel);
        obj->scale.x = obj->scale.y = obj->scale.z = 16.0f;
    }
    grabBag_itemCount++;
    MgObjSpriteModelAdd(obj, 1, 0x14, 0x28D, 8);
    grabBag_ItemReset(item);
    item->base.type = grabBag_itemCount % 2;
    item->from = item->to = 0;
    item->type = -1;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], 4.0f, 4.0f, 4.0f);
    HmfSprColorSet(item->base.sprites[1], 255, 255, 190);
}

// Moves a stolen mushroom in an arc to the thief.
void grabBag_ItemMain(omObjData *obj) {
    f32 dx;
    f32 dz;
    f32 speed;
    HmfModel *model;

    grabBag_item = obj->data;
    model = &HmfModelData[obj->model[0]];
    if (model->attr & 4) {
        grabBag_ItemReset(grabBag_item);
        grabBag_item->from = grabBag_item->to = grabBag_item->type = -1;
        return;
    }
    if (MgPlayerObjs[grabBag_item->to] == NULL) {
        return;
    }
    grabBag_item->base.timer++;
    HmfSprFrameSet(grabBag_item->base.sprites[1], grabBag_item->base.timer % 8);
    dx = obj->trans.x - MgPlayerObjs[grabBag_item->to]->trans.x;
    dz = obj->trans.z - MgPlayerObjs[grabBag_item->to]->trans.z;
    if (dx > MgSpeedWalk) {
        obj->trans.x -= MgSpeedWalk;
    } else if (dx < -MgSpeedWalk) {
        obj->trans.x += MgSpeedWalk;
    }
    if (dz > MgSpeedWalk) {
        obj->trans.z -= MgSpeedWalk;
    } else if (dz < -MgSpeedWalk) {
        obj->trans.z += MgSpeedWalk;
    }
    speed = grabBag_item->base.velY;
    if (speed > 0.9f) {
        speed = 0.9f;
    } else if (speed < -0.9f) {
        speed = -0.9f;
    }
    if (grabBag_item->base.timer < 15) {
        obj->trans.y += speed * speed * 35.0f;
        grabBag_item->base.velY += 0.3f;
    } else {
        obj->trans.y -= speed * speed * 35.0f;
        grabBag_item->base.velY -= 0.1f;
        if (obj->trans.y < 20.0f) {
            obj->trans.y = 20.0f;
        }
    }
    if (grabBag_item->base.timer > 20) {
        if (grabBag_item->type == 0) {
            HuAudFXPlay(0x149);
        } else if (grabBag_item->type == 1) {
            HuAudFXPlay(0x14A);
        }
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        grabBag_item->base.timer = 0;
        grabBag_item->from = grabBag_item->to = -1;
        grabBag_item->type = -1;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 24.0f, obj->trans.z);
}

// Creates the row of mushrooms that flies to a player before the start.
void grabBag_ItemRowInit(omObjData *obj) {
    BagItem *item;
    BagPlayer *player;
    s32 i;
    s32 no;

    obj->data = HuMemAllocTag(sizeof(BagItem), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(BagItem));
    item = obj->data;
    for (no = 0; no < 256; no++) {
        if (MgObjs[no] == obj) {
            break;
        }
    }
    no -= BAG_PLAYER_MAX;
    player = MgPlayerObjs[no]->data;
    grabBag_rowDirs[no] = grabBag_DirGet(grabBag_rowPos[player->spot].x, grabBag_rowPos[player->spot].y, grabBag_rowPos[player->spot].z, MgPlayerObjs[no]->trans.x, MgPlayerObjs[no]->trans.y, MgPlayerObjs[no]->trans.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    obj->trans.x = grabBag_rowMushroomPos[no][0].x = grabBag_rowPos[player->spot].x;
    obj->trans.y = grabBag_rowMushroomPos[no][0].y = grabBag_rowPos[player->spot].y;
    obj->trans.z = grabBag_rowMushroomPos[no][0].z = grabBag_rowPos[player->spot].z;
    grabBag_ItemReset(item);
    for (i = 0; i < BAG_MUSHROOM_MAX; i++) {
        obj->model[i] = Hu3DModelLink(grabBag_mushroomModel);
        HmfModelObjAttrSet(obj->model[i], 0x70000000, 0x70000000);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
        grabBag_rowMushroomPos[no][i].x = grabBag_rowDirs[no].x * 150.0f * i + obj->trans.x;
        grabBag_rowMushroomPos[no][i].y = grabBag_rowDirs[no].y * 150.0f * i + obj->trans.y;
        grabBag_rowMushroomPos[no][i].z = grabBag_rowDirs[no].z * 150.0f * i + obj->trans.z;
        Hu3DModelPosSet(obj->model[i], grabBag_rowMushroomPos[no][i].x, grabBag_rowMushroomPos[no][i].y, grabBag_rowMushroomPos[no][i].z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        obj->model[i + BAG_MUSHROOM_MAX] = Hu3DModelLink(grabBag_glitterModel);
        HmfModelObjAttrSet(obj->model[i + BAG_MUSHROOM_MAX], 0x70000000, 0x70000000);
        item->base.sprites[5 + i] = grabBag_glitterSprite;
        Hu3DModelPosSet(obj->model[i + BAG_MUSHROOM_MAX], grabBag_rowMushroomPos[no][i].x, grabBag_rowMushroomPos[no][i].y + 20.0f, grabBag_rowMushroomPos[no][i].z);
        Hu3DModelScaleSet(obj->model[i + BAG_MUSHROOM_MAX], 4.0f, 4.0f, 4.0f);
        HmfSprColorSet(item->base.sprites[5 + i], 255, 255, 190);
        Hu3DModelAttrChange(obj->model[i + BAG_MUSHROOM_MAX], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    obj->model[BAG_GOLDEN_MODEL] = Hu3DModelLink(grabBag_goldenModel);
    HmfModelObjAttrSet(obj->model[BAG_GOLDEN_MODEL], 0x70000000, 0x70000000);
    Hu3DModelAttrChange(obj->model[BAG_GOLDEN_MODEL], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(obj->model[BAG_GOLDEN_MODEL], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[BAG_GOLDEN_MODEL], 16.0f, 16.0f, 16.0f);
    obj->func = grabBag_ItemRowMain;
}

// Moves the mushrooms into the bag before the start, and one after the other out of it at the end.
void grabBag_ItemRowMain(omObjData *obj) {
    Vec goal[BAG_PLAYER_MAX] = { { -550.0f, 120.0f, -450.0f }, { 350.0f, 120.0f, -450.0f }, { -410.0f, 120.0f, 480.0f }, { 240.0f, 120.0f, 480.0f } };
    BagItem *item;
    BagPlayer *player;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    s32 no;
    s32 i;
    s32 max;
    s32 model;
    s32 slot;

    grabBag_rowTimer++;
    item = obj->data;
    switch (mgPlayStat) {
        case MG_PLAY_READY:
            if (grabBag_rowTimer < 20) {
                break;
            }
            for (no = 0; no < 256; no++) {
                if (MgObjs[no] == obj) {
                    break;
                }
            }
            no -= BAG_PLAYER_MAX;
            for (i = 0; i < BAG_MUSHROOM_MAX; i++) {
                if (grabBag_rowMushroomPos[no][i].y < 100.0f) {
                    Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
                    grabBag_rowDirs[no] = grabBag_DirGet(grabBag_rowMushroomPos[no][i].x, grabBag_rowMushroomPos[no][i].y, grabBag_rowMushroomPos[no][i].z, MgPlayerObjs[no]->trans.x, MgPlayerObjs[no]->trans.y, MgPlayerObjs[no]->trans.z);
                    grabBag_rowMushroomPos[no][i].x += grabBag_rowDirs[no].x * 24.0f;
                    grabBag_rowMushroomPos[no][i].y += grabBag_rowDirs[no].y * 24.0f;
                    grabBag_rowMushroomPos[no][i].z += grabBag_rowDirs[no].z * 24.0f;
                    obj->trans.x = grabBag_rowMushroomPos[no][0].x;
                    obj->trans.y = grabBag_rowMushroomPos[no][0].y;
                    obj->trans.z = grabBag_rowMushroomPos[no][0].z;
                    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
                    Hu3DModelPosSet(obj->model[i], grabBag_rowMushroomPos[no][i].x, grabBag_rowMushroomPos[no][i].y, grabBag_rowMushroomPos[no][i].z);
                    Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
                }
            }
            break;
        case MG_PLAY_END:
            if (grabBag_isEndScene == 0 || grabBag_isCountDone != 0) {
                for (no = 0; no < BAG_PLAYER_MAX; no++) {
                    for (i = 0; i < BAG_MUSHROOM_MAX; i++) {
                        grabBag_rowMushroomPos[no][i].x = MgPlayerObjs[no]->trans.x;
                        grabBag_rowMushroomPos[no][i].y = 100.0f;
                        grabBag_rowMushroomPos[no][i].z = MgPlayerObjs[no]->trans.z;
                    }
                }
                break;
            }
            max = 0;
            for (no = 0; no < BAG_PLAYER_MAX; no++) {
                player = MgPlayerObjs[no]->data;
                if (max < player->mushrooms) {
                    max = player->mushrooms;
                }
            }
            for (no = 0; no < 256; no++) {
                if (MgObjs[no] == obj) {
                    break;
                }
            }
            no -= BAG_PLAYER_MAX;
            player = MgPlayerObjs[no]->data;
            slot = (s8)(grabBag_resultCount % BAG_MUSHROOM_MAX);
            if (grabBag_goldenOwner == player->base.playerNo && grabBag_resultCount == 0) {
                model = BAG_GOLDEN_MODEL;
                obj->scale.x = obj->scale.y = obj->scale.z = 16.0f;
            } else {
                model = slot;
            }
            for (i = 0; i < BAG_PLAYER_MAX; i++) {
                player = MgPlayerObjs[i]->data;
                if (grabBag_resultCount >= player->mushrooms) {
                    grabBag_rowMushroomPos[i][slot].x = goal[i].x;
                    grabBag_rowMushroomPos[i][slot].y = goal[i].y;
                    grabBag_rowMushroomPos[i][slot].z = goal[i].z;
                }
                if (grabBag_rowMushroomPos[i][slot].y == 100.0f) {
                    Hu3DModelAttrChange(obj->model[model], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            }
            if (((no == 0 || no == 2) && grabBag_rowMushroomPos[no][slot].x <= goal[no].x) || ((no == 1 || no == 3) && grabBag_rowMushroomPos[no][slot].x >= goal[no].x)) {
                s32 j;

                for (j = 0; j < 11; j++) {
                    Hu3DModelAttrChange(obj->model[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                if (grabBag_rowMushroomPos[0][slot].x <= goal[0].x && grabBag_rowMushroomPos[1][slot].x >= goal[1].x && grabBag_rowMushroomPos[2][slot].x <= goal[2].x && grabBag_rowMushroomPos[3][slot].x >= goal[3].x) {
                    for (i = 0; i < BAG_PLAYER_MAX; i++) {
                        player = MgPlayerObjs[i]->data;
                        if (grabBag_resultCount < player->mushrooms) {
                            grabBag_rowMushroomPos[i][slot].x = MgPlayerObjs[i]->trans.x;
                            grabBag_rowMushroomPos[i][slot].y = 100.0f;
                            grabBag_rowMushroomPos[i][slot].z = MgPlayerObjs[i]->trans.z;
                        }
                        grabBag_hopAngles[slot] = 0.0f;
                        grabBag_mushroomGrowth[i][slot] = 0.0f;
                    }
                    if (grabBag_resultCount < max) {
                        if (grabBag_isMusicFading == 0 && grabBag_resultCount == max - 2) {
                            HuAudSeqFadeOut(30);
                            grabBag_isMusicFading = 1;
                        }
                        if (grabBag_resultCount > 0) {
                            HuAudFXStop(grabBag_countSound);
                        }
                        grabBag_countSound = HuAudFXPlay(grabBag_resultCount == 0 ? 0x14A : 0x149);
                        grabBag_resultCount++;
                    } else {
                        grabBag_isCountDone = 1;
                        Hu3DModelAttrChange(grabBag_mushroomModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                }
            } else {
                s32 j;

                for (j = 0; j < BAG_GOLDEN_MODEL; j++) {
                    if (j == model || j == model + BAG_MUSHROOM_MAX) {
                        Hu3DModelAttrChange(obj->model[j], HU3D_ATTR_DISPOFF, 0);
                    } else {
                        Hu3DModelAttrChange(obj->model[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                }
                if (model == BAG_GOLDEN_MODEL) {
                    Hu3DModelAttrChange(obj->model[BAG_GOLDEN_MODEL], HU3D_ATTR_DISPOFF, 0);
                } else {
                    Hu3DModelAttrChange(obj->model[BAG_GOLDEN_MODEL], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                grabBag_rowDirs[no] = grabBag_DirGet(grabBag_rowMushroomPos[no][slot].x, grabBag_rowMushroomPos[no][slot].y, grabBag_rowMushroomPos[no][slot].z, goal[no].x, goal[no].y, goal[no].z);
                grabBag_rowMushroomPos[no][slot].x += grabBag_rowDirs[no].x * 25.0f;
                grabBag_rowMushroomPos[no][slot].y += grabBag_rowDirs[no].y * 25.0f + sindf(grabBag_hopAngles[slot]) * 20.0f;
                grabBag_rowMushroomPos[no][slot].z += grabBag_rowDirs[no].z * 25.0f;
                obj->trans.x = grabBag_rowMushroomPos[no][0].x;
                obj->trans.y = grabBag_rowMushroomPos[no][0].y;
                obj->trans.z = grabBag_rowMushroomPos[no][0].z;
                if (grabBag_hopAngles[slot] < 90.0f) {
                    grabBag_mushroomGrowth[no][slot] += 0.1f;
                } else {
                    grabBag_mushroomGrowth[no][slot] -= 0.2f;
                }
                obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
                item->base.timer++;
                for (i = 0; i < BAG_MUSHROOM_MAX; i++) {
                    HmfSprFrameSet(item->base.sprites[5 + i], item->base.timer % 8);
                }
                grabBag_hopAngles[slot] += 5.0f;
                for (i = 0; i < BAG_PLAYER_MAX; i++) {
                    player = MgPlayerObjs[i]->data;
                    if (grabBag_goldenOwner == player->base.playerNo && grabBag_resultCount == 0 && model == BAG_GOLDEN_MODEL) {
                        obj->scale.x = obj->scale.y = obj->scale.z = 20.0f;
                    }
                }
                scaleX = obj->scale.x + grabBag_mushroomGrowth[no][slot];
                scaleY = obj->scale.y + grabBag_mushroomGrowth[no][slot];
                scaleZ = obj->scale.z + grabBag_mushroomGrowth[no][slot];
                if (scaleX < 0.0f) {
                    scaleX = 0.0f;
                }
                if (scaleY < 0.0f) {
                    scaleY = 0.0f;
                }
                if (scaleZ < 0.0f) {
                    scaleZ = 0.0f;
                }
                Hu3DModelScaleSet(obj->model[model], scaleX, scaleY, scaleZ);
                Hu3DModelPosSet(obj->model[model], grabBag_rowMushroomPos[no][slot].x, grabBag_rowMushroomPos[no][slot].y, grabBag_rowMushroomPos[no][slot].z);
                if (model != BAG_GOLDEN_MODEL) {
                    scaleX = grabBag_mushroomGrowth[no][slot] + 6.0f;
                    scaleY = grabBag_mushroomGrowth[no][slot] + 6.0f;
                    scaleZ = grabBag_mushroomGrowth[no][slot] + 6.0f;
                    if (scaleX < 0.0f) {
                        scaleX = 0.0f;
                    }
                    if (scaleY < 0.0f) {
                        scaleY = 0.0f;
                    }
                    if (scaleZ < 0.0f) {
                        scaleZ = 0.0f;
                    }
                    Hu3DModelScaleSet(obj->model[model + BAG_MUSHROOM_MAX], scaleX, scaleY, scaleZ);
                    Hu3DModelPosSet(obj->model[model + BAG_MUSHROOM_MAX], grabBag_rowMushroomPos[no][slot].x, grabBag_rowMushroomPos[no][slot].y + 20.0f, grabBag_rowMushroomPos[no][slot].z);
                }
            }
            break;
    }
}

// Direction from one point to another.
Vec grabBag_DirGet(f32 fromX, f32 fromY, f32 fromZ, f32 toX, f32 toY, f32 toZ) {
    Vec dir;
    f32 dist;

    dir.x = toX - fromX;
    dir.y = toY - fromY;
    dir.z = toZ - fromZ;
    dist = kmc_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x /= dist;
    dir.y /= dist;
    dir.z /= dist;
    return dir;
}

// Clears the work of a mushroom.
void grabBag_ItemReset(BagItem *item) {
    item->base.timer = item->base.lifeTime = 0;
    item->base.rotY = 0.0f;
    item->base.active = 0;
    item->base.unk44 = 0.1f;
    item->base.radius = 30.0f;
    item->base.height = 500.0f;
    item->base.speed = MgSpeedWalk;
    item->base.velY = 0.0f;
    item->base.unk4C = 0.5f;
    item->base.flags = 0;
    item->base.holdSpeedScale = 0.5f;
}
