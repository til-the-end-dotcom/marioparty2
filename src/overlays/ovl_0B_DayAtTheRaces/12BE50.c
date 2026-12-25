/*
 * Day at the Races, the frame of the game: controllers, cameras, sprites, random numbers, files and
 * the functions for each mode.
 */
#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/camera.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "engine/input.h"
#include "engine/mallocblock.h"
#include "overlays/ovl_0B.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "libfuncs.h"

typedef struct RaceGame {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 nextMode;
    /* 0x02 */ u8 step;
    /* 0x03 */ u8 timer;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 startTimer; /* until READY GO, then -1 */
    /* 0x08 */ u16 frame;
    /* 0x0A */ s16 resultNum;
    /* 0x0C */ s16 result[4]; /* place of each player */
} RaceGame;

typedef struct RacePad {
    /* 0x00 */ u16 press;
    /* 0x02 */ u16 hold;
    /* 0x04 */ s8 stickX;
    /* 0x05 */ s8 stickY;
    /* 0x06 */ u16 dirPress;
    /* 0x08 */ u16 dir;
    /* 0x0A */ u16 oldDir;
} RacePad; // sizeof 0xC

typedef struct RaceCameraSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ s16 viewport[4];
    /* 0x20 */ s16 scissor[4];
} RaceCameraSetup; // sizeof 0x28

typedef struct RaceCamera {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 no;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
    /* 0x1C */ f32 fov;
    /* 0x20 */ f32 near;
    /* 0x24 */ f32 far;
    /* 0x28 */ f32 aspect;
    /* 0x2C */ f32 inverse[4][4];
    /* 0x6C */ f32 matrix[4][4];
    /* 0xAC */ RaceCameraAnim *anim;
} RaceCamera; // sizeof 0xB0

extern omObjData *dayAtTheRaces_spriteObj; // object of the sprites

extern RaceCameraSetup dayAtTheRaces_cameraSetup[]; // place, rotation and size of the cameras
extern LightSetup dayAtTheRaces_lightSetup[]; // direction and color of the lights
extern void (*dayAtTheRaces_cameraFuncs[])(RaceCamera *);
extern omObjFunc dayAtTheRaces_gameFuncs[]; // function of the game for each mode
extern RaceGame dayAtTheRaces_game; // mode, step and timer of the game
extern RacePad dayAtTheRaces_pads[]; // saved controller inputs
extern omObjData *dayAtTheRaces_cameraObjs[]; // objects of the cameras
extern s32 dayAtTheRaces_randSeed; // seed of the random numbers
extern MgSprite dayAtTheRaces_spriteHead; // first entry in the list of sprites
extern MgSprite *dayAtTheRaces_spriteTail; // last entry in the list of sprites

s32 dayAtTheRaces_RandSeedGet(void);
u8 dayAtTheRaces_ModeGet(void);
s16 dayAtTheRaces_FileLoad(s32 file);
void dayAtTheRaces_SpriteKillAll(void);
void dayAtTheRaces_SpriteInit(s32 num);
void dayAtTheRaces_GameWorkInit(void);
void dayAtTheRaces_RandSeedSet(s32 seed);
void dayAtTheRaces_CameraSet(s32 no, Vec *pos, Vec *rot, f32 fov, f32 aspect);
void dayAtTheRaces_ModeSet(u8 mode);
s16 dayAtTheRaces_ResultGet(s16 no);
void dayAtTheRaces_SpriteKill(MgSprite *sprite);

// Clears the work of the game.
void dayAtTheRaces_GameWorkInit(void) {
    dayAtTheRaces_game.mode = 0;
    dayAtTheRaces_game.nextMode = 0;
    dayAtTheRaces_game.step = 0;
    dayAtTheRaces_game.timer = 0;
}

// Turns the stick into directions of the control pad.
u16 dayAtTheRaces_StickToPad(s8 stickX, s8 stickY) {
    u16 dir = 0;

    if (ABS(stickX) >= 31) {
        dir |= (stickX < 0) ? L_JPAD : R_JPAD;
    }
    if (ABS(stickY) >= 31) {
        dir |= (stickY < 0) ? D_JPAD : U_JPAD;
    }
    return dir;
}

// Updates the directions of all controllers.
void dayAtTheRaces_PadDirUpdate(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dayAtTheRaces_pads[i].oldDir = dayAtTheRaces_pads[i].dir;
        dayAtTheRaces_pads[i].dir = dayAtTheRaces_StickToPad(HuPadStkX[i], HuPadStkY[i]);
        dayAtTheRaces_pads[i].dirPress = dayAtTheRaces_pads[i].dir & (dayAtTheRaces_pads[i].oldDir ^ dayAtTheRaces_pads[i].dir);
    }
}

// Stores the state of the controllers.
void dayAtTheRaces_PadSave(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dayAtTheRaces_pads[i].stickX = HuPadStkX[i];
        dayAtTheRaces_pads[i].stickY = HuPadStkY[i];
        dayAtTheRaces_pads[i].hold = HuPadBtn[i];
        dayAtTheRaces_pads[i].press = HuPadBtnDown[i];
    }
}

// Puts the stored state of the controllers back.
void dayAtTheRaces_PadRestore(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = dayAtTheRaces_pads[i].stickX;
        HuPadStkY[i] = dayAtTheRaces_pads[i].stickY;
        HuPadBtn[i] = dayAtTheRaces_pads[i].hold;
        HuPadBtnDown[i] = dayAtTheRaces_pads[i].press;
    }
}

// Clears the state of the controllers.
void dayAtTheRaces_PadClear(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = HuPadStkY[i] = 0;
        HuPadBtnDown[i] = HuPadBtn[i] = 0;
    }
}

// Sets a camera to its first rotation and lens.
void dayAtTheRaces_CameraDefaultSet(RaceCamera *camera) {
    HuVecCopy3F(&camera->rot, &dayAtTheRaces_cameraSetup[camera->no].rot);
    camera->fov = 26.0f;
    camera->aspect = 4.0f / 3.0f;
}

// Value of a camera move at a time.
void dayAtTheRaces_CameraKeyGet(RaceCameraAnim *anim, RaceCameraKey *out) {
    RaceCameraKey *key = &anim->keys[anim->key];
    RaceCameraKey *oldKey;
    f32 rate;

    if (anim->key - 1 < 0) {
        oldKey = key;
    } else {
        oldKey = &anim->keys[anim->key - 1];
    }
    rate = (f32)(anim->time - oldKey->time) / (f32)(key->time - oldKey->time);
    HuVecSubtract(&out->pos, &key->pos, &oldKey->pos);
    HuVecMulScalar(&out->pos, rate, &out->pos);
    HuVecAdd(&out->pos, &out->pos, &oldKey->pos);
    HuVecSubtract(&out->rot, &key->rot, &oldKey->rot);
    HuVecMulScalar(&out->rot, rate, &out->rot);
    HuVecAdd(&out->rot, &out->rot, &oldKey->rot);
    out->fov = (key->fov - oldKey->fov) * rate + oldKey->fov;
}

// Runs a camera move.
void dayAtTheRaces_CameraAnimMain(RaceCamera *camera) {
    RaceCameraAnim *anim = camera->anim;
    RaceCameraKey key;

    HANG_IF(anim == NULL);
    dayAtTheRaces_CameraKeyGet(anim, &key);
    dayAtTheRaces_CameraSet(camera->no, &key.pos, &key.rot, key.fov, 0.0f);
    anim->time++;
    if (anim->time >= anim->keys[anim->key].time) {
        anim->key++;
    }
    if (anim->time >= anim->keys[anim->lastKey].time) {
        camera->mode = 0;
    }
}

// Inverse of a matrix.
void dayAtTheRaces_MtxInverse(const f32 in[4][4], f32 out[4][4]) {
    f32 det;

    det = in[0][0] * in[1][1] * in[2][2] + in[0][1] * in[1][2] * in[2][0] + in[0][2] * in[1][0] * in[2][1]
        - (in[0][2] * in[1][1] * in[2][0] + in[0][1] * in[1][0] * in[2][2] + in[0][0] * in[1][2] * in[2][1]);
    if (det == 0.0f) {
        det = 1.0f;
    } else {
        det = 1.0f / det;
    }
    out[0][0] = (in[1][1] * in[2][2] - in[1][2] * in[2][1]) * det;
    out[0][1] = -((in[0][1] * in[2][2] - in[0][2] * in[2][1]) * det);
    out[0][2] = (in[0][1] * in[1][2] - in[0][2] * in[1][1]) * det;
    out[0][3] = in[0][3];
    out[1][0] = -((in[1][0] * in[2][2] - in[1][2] * in[2][0]) * det);
    out[1][1] = (in[0][0] * in[2][2] - in[0][2] * in[2][0]) * det;
    out[1][2] = -((in[0][0] * in[1][2] - in[0][2] * in[1][0]) * det);
    out[1][3] = in[1][3];
    out[2][0] = (in[1][0] * in[2][1] - in[1][1] * in[2][0]) * det;
    out[2][1] = -((in[0][0] * in[2][1] - in[0][1] * in[2][0]) * det);
    out[2][2] = (in[0][0] * in[1][1] - in[0][1] * in[1][0]) * det;
    out[2][3] = in[2][3];
    out[3][0] = -(out[0][0] * in[3][0] + out[1][0] * in[3][1] + out[2][0] * in[3][2]);
    out[3][1] = -(out[0][1] * in[3][0] + out[1][1] * in[3][1] + out[2][1] * in[3][2]);
    out[3][2] = -(out[0][2] * in[3][0] + out[1][2] * in[3][1] + out[2][2] * in[3][2]);
    out[3][3] = in[3][3];
}

// Sets the camera each frame.
void dayAtTheRaces_CameraMain(omObjData *obj) {
    RaceCamera *work = obj->data;
    HuCamera *camera = &gCameraList[work->no];
    HuCamMtxs *mtxs = &camera->mtxs[Hu3DCamBufNo];

    if (dayAtTheRaces_cameraFuncs[work->mode] != NULL) {
        dayAtTheRaces_cameraFuncs[work->mode](work);
    }
    Hu3DCamSetPerspective(work->no, work->fov, work->near, work->far);
    HuMtxPerspective(&mtxs->perspMtx, &camera->perspNorm, camera->fov, work->aspect, camera->near, camera->far, 1.0f);
    HuMtxRotScaleTransF(work->matrix, work->rot.x, work->rot.y, work->rot.z, 1.0f, work->pos.x, work->pos.y, work->pos.z);
    dayAtTheRaces_MtxInverse(work->matrix, work->inverse);
    HuMtxF2L(work->inverse, &mtxs->lookAtMtx);
    omOutViewData[work->no].x = work->pos.x;
    omOutViewData[work->no].z = work->pos.z;
    omOutViewData[work->no].rot = work->rot.y;
    omOutViewData[work->no].fov = 5000.0f;
}

// Runs a sprite.
void dayAtTheRaces_SpriteMain(omObjData *obj) {
    MgSprite *sprite = dayAtTheRaces_spriteHead.next;
    s16 model;

    while (sprite != NULL) {
        if (sprite->func != NULL && !(sprite->flags & 1)) {
            sprite->func(sprite);
            model = HmfSprData[sprite->id].model;
            Hu3DModelPosSet(model, sprite->pos.x, sprite->pos.y, sprite->pos.z);
            Hu3DModelScaleSet(model, sprite->scale, sprite->scale, sprite->scale);
            HmfSprAlphaSet(sprite->id, sprite->alpha);
        }
        sprite = sprite->next;
    }
}

// Sets the start values of the sprites.
void dayAtTheRaces_SpriteInit(s32 num) {
    HmfSprInit((s16)num);
    dayAtTheRaces_spriteObj = omAddObj(6, 0, 0, -1, dayAtTheRaces_SpriteMain);
    dayAtTheRaces_spriteHead.flags = 1;
    dayAtTheRaces_spriteHead.next = NULL;
    dayAtTheRaces_spriteHead.prev = NULL;
    dayAtTheRaces_spriteTail = &dayAtTheRaces_spriteHead;
}

// Removes the sprites at the end.
void dayAtTheRaces_SpriteExit(void) {
    dayAtTheRaces_SpriteKillAll();
    omDelObj(dayAtTheRaces_spriteObj);
    HmfSprClose();
}

// Step: clears the result and fades in.
void dayAtTheRaces_ModeStart(omObjData *obj) {
    switch (dayAtTheRaces_game.step) {
        case 0:
            dayAtTheRaces_game.unk04 = 0;
            dayAtTheRaces_game.startTimer = 0;
            dayAtTheRaces_game.frame = 0;
            dayAtTheRaces_game.step = 1;
            for (dayAtTheRaces_game.resultNum = 0; dayAtTheRaces_game.resultNum < 4; dayAtTheRaces_game.resultNum++) {
                dayAtTheRaces_game.result[dayAtTheRaces_game.resultNum] = -1;
            }
            dayAtTheRaces_game.resultNum = 0;
            dayAtTheRaces_RandSeedSet(rand8());
            InitFadeIn(0, 16);
            break;
        case 1:
            if (WipeStatGet() == 0) {
                dayAtTheRaces_game.step++;
            }
            break;
        case 2:
            PlayMusic(0x58);
            dayAtTheRaces_game.step++;
            break;
    }
}

// Choice: nothing to do here.
void dayAtTheRaces_ModeNop1(void) {
}

// Step: shows the start message of the race.
void dayAtTheRaces_ModeRace(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        if (dayAtTheRaces_game.startTimer >= 0) {
            dayAtTheRaces_game.startTimer++;
            if (dayAtTheRaces_game.startTimer == 30) {
                GMesCreate(GMES_MES_READY_GO);
            }
            if (dayAtTheRaces_game.startTimer > 30 && GMesStatGet() == 0) {
                dayAtTheRaces_game.startTimer = -1;
            }
        }
    }
}

// Replay: nothing to do here.
void dayAtTheRaces_ModeNop2(void) {
}

// Shows the result and stores the places of the players.
void dayAtTheRaces_ModeResult(omObjData *obj) {
    switch (dayAtTheRaces_game.step) {
        case 0:
            if (GMesStatGet() == 0) {
                dayAtTheRaces_game.step++;
                dayAtTheRaces_game.timer = 60;
            }
            break;
        case 1:
            if (--dayAtTheRaces_game.timer == 0xFF) {
                dayAtTheRaces_game.step++;
            }
            break;
        case 2:
            gPlayers[0].coins_mg_bonus = dayAtTheRaces_ResultGet(0);
            gPlayers[1].coins_mg_bonus = dayAtTheRaces_ResultGet(1);
            gPlayers[2].coins_mg_bonus = dayAtTheRaces_ResultGet(2);
            gPlayers[3].coins_mg_bonus = dayAtTheRaces_ResultGet(3);
            dayAtTheRaces_ModeSet(MODE_EXIT);
            break;
    }
}

// Step: fades out and leaves.
void dayAtTheRaces_ModeExit(omObjData *obj) {
    switch (dayAtTheRaces_game.step) {
        case 0:
            HuAudFXFadeOutAll(20);
            HuAudSeqFadeOut(20);
            InitFadeOut(0, 20);
            dayAtTheRaces_game.step++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                dayAtTheRaces_game.step++;
            }
            break;
        case 2:
            dayAtTheRaces_RunnerKill();
            dayAtTheRaces_SceneKill();
            dayAtTheRaces_SpriteExit();
            Hu3DModelAllKill();
            omOvlReturnEx(1);
            break;
    }
}

// Runs the mode of the game each frame. The controllers are only passed on in the choice and the race.
void dayAtTheRaces_GameMain(omObjData *obj) {
    if (omSysExitReq == 1 && dayAtTheRaces_game.mode != MODE_EXIT) {
        dayAtTheRaces_ModeSet(MODE_EXIT);
    }
    dayAtTheRaces_game.mode = dayAtTheRaces_game.nextMode;
    if (dayAtTheRaces_game.mode == MODE_SELECT || dayAtTheRaces_game.mode == MODE_RACE) {
        dayAtTheRaces_PadDirUpdate();
    } else {
        dayAtTheRaces_PadSave();
        dayAtTheRaces_PadClear();
    }
    dayAtTheRaces_gameFuncs[dayAtTheRaces_game.mode](obj);
    dayAtTheRaces_game.frame++;
}

// Puts the state of the controllers back at the end of a frame.
void dayAtTheRaces_PadRestoreMain(omObjData *obj) {
    if (dayAtTheRaces_game.mode != MODE_SELECT && dayAtTheRaces_game.mode != MODE_RACE) {
        dayAtTheRaces_PadRestore();
    }
}

// Gives a vector the length 1.
void dayAtTheRaces_VecNormalize(Vec *vec) {
    if (!(HuVecGetLength3F(vec) < 0.001f)) {
        HuVecNormalize3F(vec);
    }
}

// Sets up the objects, the work and the sprites.
void dayAtTheRaces_SystemInit(void) {
    omInitObjMan(50, 0);
    omSysObjInit();
    dayAtTheRaces_GameWorkInit();
    dayAtTheRaces_SpriteInit(30);
}

// Sets up the camera.
void dayAtTheRaces_CameraCreate(void) {
    RaceCamera *work;
    s32 i;

    Hu3DCamInit(2);
    for (i = 0; i < 2; i++) {
        Hu3DCamModelHookSet(i, (Hu3DCamModelHook)Hu3DGridDrawCircle, &omOutViewData[i]);
        ViewportSet(i, dayAtTheRaces_cameraSetup[i].viewport[0], dayAtTheRaces_cameraSetup[i].viewport[1], 511.0f, dayAtTheRaces_cameraSetup[i].viewport[2], dayAtTheRaces_cameraSetup[i].viewport[3], 511.0f);
        ScissorSet(i, dayAtTheRaces_cameraSetup[i].scissor[0], dayAtTheRaces_cameraSetup[i].scissor[1], dayAtTheRaces_cameraSetup[i].scissor[2], dayAtTheRaces_cameraSetup[i].scissor[3]);
        dayAtTheRaces_cameraObjs[i] = omAddObj(0x7FDA, 0, 0, -1, dayAtTheRaces_CameraMain);
        omSetStatBit(dayAtTheRaces_cameraObjs[i], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        work = HuMemAllocTag(sizeof(RaceCamera), OM_OBJ_TAG);
        HANG_IF(work == NULL);
        memset(work, 0, sizeof(RaceCamera));
        HuVecCopy3F(&work->pos, &dayAtTheRaces_cameraSetup[i].pos);
        HuVecCopy3F(&work->rot, &dayAtTheRaces_cameraSetup[i].rot);
        work->no = i;
        work->fov = 26.0f;
        work->near = 250.0f;
        work->far = 1500.0f;
        work->aspect = 4.0f / 3.0f;
        work->mode = 0;
        dayAtTheRaces_cameraObjs[i]->data = work;
    }
}

// Sets up the lights.
void dayAtTheRaces_LightInit(void) {
    s32 i;

    HmfLightMaxSet(2);
    for (i = 0; i < 2; i++) {
        HmfLightDirSet(i, dayAtTheRaces_lightSetup[i].dir[0], dayAtTheRaces_lightSetup[i].dir[1], dayAtTheRaces_lightSetup[i].dir[2]);
        HmfLightColorSet(i, dayAtTheRaces_lightSetup[i].color[0], dayAtTheRaces_lightSetup[i].color[1], dayAtTheRaces_lightSetup[i].color[2]);
    }
}

// Creates the objects that run the game.
void dayAtTheRaces_GameCreate(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, dayAtTheRaces_GameMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(omAddObj(7, 0, 0, -1, dayAtTheRaces_PadRestoreMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Sets the seed of the random numbers.
void dayAtTheRaces_RandSeedSet(s32 seed) {
    dayAtTheRaces_randSeed = seed % 0x8000;
}

// Seed of the random numbers.
s32 dayAtTheRaces_RandSeedGet(void) {
    return dayAtTheRaces_randSeed;
}

// Random number that is the same in the replay.
s32 dayAtTheRaces_Rand(s32 range) {
    dayAtTheRaces_randSeed = (dayAtTheRaces_randSeed * 149 + 1321) % 0x8000;
    return dayAtTheRaces_randSeed % range;
}

// Sets the stick and buttons of a player.
void dayAtTheRaces_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold) {
    HuPadStkX[port] = stickX;
    HuPadStkY[port] = stickY;
    HuPadBtn[port] = hold;
    HuPadBtnDown[port] = press;
}

// Directions that a player has just pressed.
u16 dayAtTheRaces_PadDirPressGet(s32 no) {
    return dayAtTheRaces_pads[no].dirPress;
}

// Rotation of the camera.
void dayAtTheRaces_CameraRotGet(s32 no, Vec *rot) {
    RaceCamera *work = dayAtTheRaces_cameraObjs[no]->data;

    if (work->mode == 1) {
        dayAtTheRaces_CameraDefaultSet(work);
    }
    if (rot != NULL) {
        HuVecCopy3F(rot, &work->rot);
    }
}

// Position of a camera.
void dayAtTheRaces_CameraPosGet(s32 no, Vec *pos) {
    RaceCamera *work = dayAtTheRaces_cameraObjs[no]->data;

    if (pos != NULL) {
        HuVecCopy3F(pos, &work->pos);
    }
}

// Sets the camera.
void dayAtTheRaces_CameraSet(s32 no, Vec *pos, Vec *rot, f32 fov, f32 aspect) {
    RaceCamera *work = dayAtTheRaces_cameraObjs[no]->data;

    if (pos != NULL) {
        HuVecCopy3F(&work->pos, pos);
    }
    if (rot != NULL) {
        HuVecCopy3F(&work->rot, rot);
    }
    if (fov != 0.0f) {
        work->fov = fov;
    }
    if (aspect != 0.0f) {
        work->aspect = aspect;
    }
}

// Starts a camera move.
void dayAtTheRaces_CameraAnimSet(s32 no, RaceCameraAnim *anim) {
    RaceCamera *work = dayAtTheRaces_cameraObjs[no]->data;

    HANG_IF(anim == NULL);
    work->anim = anim;
    anim->key = 1;
    anim->time = 0;
    work->mode = 2;
}

// Checks if the camera move is over.
s32 dayAtTheRaces_CameraAnimEndCheck(s32 no) {
    RaceCamera *work = dayAtTheRaces_cameraObjs[no]->data;

    return work->mode != 2;
}

// Mode of the game.
u8 dayAtTheRaces_ModeGet(void) {
    return dayAtTheRaces_game.mode;
}

// Sets the mode for the next frame.
void dayAtTheRaces_ModeSet(u8 mode) {
    HANG_IF(mode >= 6);
    dayAtTheRaces_game.nextMode = mode;
    dayAtTheRaces_game.step = 0;
}

// Frames since the start of the minigame.
u16 dayAtTheRaces_FrameGet(void) {
    return dayAtTheRaces_game.frame;
}

// Place of a player.
s16 dayAtTheRaces_ResultGet(s16 no) {
    return dayAtTheRaces_game.result[no];
}

// Stores the place of a player.
void dayAtTheRaces_ResultSet(s16 no, s16 result) {
    dayAtTheRaces_game.result[no] = result;
}

// Creates a sprite.
MgSprite *dayAtTheRaces_SpriteCreate(u16 flags, s16 anim, void (*func)(MgSprite *)) {
    MgSprite *sprite = HuMemAllocTag(sizeof(MgSprite), OM_OBJ_TAG);

    if (sprite != NULL) {
        sprite->flags = flags;
        sprite->id = HmfSprModelCreate((void *)-1, 0x684, 8);
        if (sprite->id != -1) {
            HmfSprData[sprite->id].texture = anim;
            HmfSprAttrChange(sprite->id, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
            HmfSprColorSet(sprite->id, 255, 255, 255);
            HmfSprRestart(sprite->id);
            sprite->func = func;
            sprite->alpha = 255;
            sprite->scale = 1.0f;
            HuVecCopyXYZ(&sprite->pos, 0.0f, 0.0f, 0.0f);
            HuVecCopyXYZ(&sprite->speed, 0.0f, 0.0f, 0.0f);
            HuVecCopyXYZ(&sprite->accel, 0.0f, 0.0f, 0.0f);
            sprite->next = NULL;
            sprite->prev = dayAtTheRaces_spriteTail;
            dayAtTheRaces_spriteTail->next = sprite;
            dayAtTheRaces_spriteTail = sprite;
            return sprite;
        }
        HuMemFree(sprite);
    }
    return NULL;
}

// Removes a sprite.
void dayAtTheRaces_SpriteKill(MgSprite *sprite) {
    HmfSprKill(sprite->id);
    sprite->prev->next = sprite->next;
    if (sprite->next != NULL) {
        sprite->next->prev = sprite->prev;
    } else {
        dayAtTheRaces_spriteTail = sprite->prev;
    }
    HuMemFree(sprite);
}

// Removes all sprites.
void dayAtTheRaces_SpriteKillAll(void) {
    MgSprite *sprite;

    while ((sprite = dayAtTheRaces_spriteTail) != &dayAtTheRaces_spriteHead) {
        dayAtTheRaces_SpriteKill(sprite);
    }
}

// Loads a file.
s16 dayAtTheRaces_FileLoad(s32 file) {
    void *data;
    s16 anim;

    data = DataReadTemp(file);
    anim = HuAnimDataRead(data);
    DataCloseTemp(data);
    return anim;
}
