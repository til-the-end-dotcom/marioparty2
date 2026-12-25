/*
 * Filet Relay: the rules, the cameras and the sprites.
 * The mode of the game runs one of the functions for intro, count, play, result and exit. A camera follows each side
 * with a delay of 8 frames.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "engine/input.h"
#include "engine/mallocblock.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct RelayGame {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 nextMode;
    /* 0x02 */ u8 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s16 startTimer;
    /* 0x0A */ s16 time;
    /* 0x0C */ s16 winner[3];
    /* 0x12 */ s16 winnerNum;
    /* 0x14 */ s16 winnerSide;
    /* 0x16 */ u16 frame;
} RelayGame;

typedef struct RelayCameraSetup {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ s16 viewport[4];
    /* 0x20 */ s16 scissor[4];
} RelayCameraSetup; // sizeof 0x28

typedef struct RelayCamera {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 no;
    /* 0x06 */ s16 centerNo;
    /* 0x08 */ Vec center[8];
    /* 0x68 */ Vec rot;
    /* 0x74 */ f32 fov;
    /* 0x78 */ f32 near;
    /* 0x7C */ f32 far;
    /* 0x80 */ f32 aspect;
    /* 0x84 */ f32 inverse[4][4];
    /* 0xC4 */ f32 matrix[4][4];
} RelayCamera; // sizeof 0x104

extern omObjData *filetRelay_SpriteObj;

extern f32 filetRelay_ViewFov;
extern RelayCameraSetup filetRelay_CameraSetup[];
extern LightSetup filetRelay_Lights[];
extern omObjFunc filetRelay_GameFuncs[];
extern void (*filetRelay_CameraFuncs[])(RelayCamera *);
extern RelayGame filetRelay_Game;
extern PadSave filetRelay_Pads[];
extern omObjData *filetRelay_CameraObjs[];
extern RelaySprite filetRelay_SpriteList;
extern RelaySprite *filetRelay_SpriteLast;

s16 filetRelay_SpriteLoad(s32);
void filetRelay_PadRestore(void);
void filetRelay_SpriteInit(s32 num);
void filetRelay_GameInit(void);
void filetRelay_SpriteDelete(RelaySprite *sprite);

// Clears the state of the game.
void filetRelay_GameInit(void) {
    filetRelay_Game.mode = GAME_INTRO;
    filetRelay_Game.nextMode = GAME_INTRO;
    filetRelay_Game.step = 0;
    filetRelay_Game.timer = 0;
}

// Keeps the input of all controllers.
void filetRelay_PadSave(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        filetRelay_Pads[i].stickX = HuPadStkX[i];
        filetRelay_Pads[i].stickY = HuPadStkY[i];
        filetRelay_Pads[i].hold = HuPadBtn[i];
        filetRelay_Pads[i].press = HuPadBtnDown[i];
    }
}

// Puts the kept input back.
void filetRelay_PadRestore(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = filetRelay_Pads[i].stickX;
        HuPadStkY[i] = filetRelay_Pads[i].stickY;
        HuPadBtn[i] = filetRelay_Pads[i].hold;
        HuPadBtnDown[i] = filetRelay_Pads[i].press;
    }
}

// Clears the input of all controllers.
void filetRelay_PadClear(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[i] = HuPadStkY[i] = 0;
        HuPadBtnDown[i] = HuPadBtn[i] = 0;
    }
}

// Moves the sprites of the list.
void filetRelay_SpriteMain(omObjData *obj) {
    RelaySprite *sprite = filetRelay_SpriteList.next;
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

// Starts an empty list of sprites.
void filetRelay_SpriteInit(s32 num) {
    HmfSprInit((s16)num);
    filetRelay_SpriteObj = omAddObj(5, 0, 0, -1, filetRelay_SpriteMain);
    filetRelay_SpriteList.flags = 1;
    filetRelay_SpriteList.next = NULL;
    filetRelay_SpriteList.prev = NULL;
    filetRelay_SpriteLast = &filetRelay_SpriteList;
}

// Removes all sprites and their object.
void filetRelay_SpriteKill(void) {
    filetRelay_SpriteClear();
    omDelObj(filetRelay_SpriteObj);
    HmfSprClose();
}

// Fade in and start.
void filetRelay_GameIntro(omObjData *obj) {
    switch (filetRelay_Game.step) {
        case 0:
            filetRelay_Game.startTimer = 1;
            filetRelay_Game.time = 9000;
            filetRelay_Game.frame = 0;
            filetRelay_Game.step = 1;
            filetRelay_Game.winner[0] = -1;
            filetRelay_Game.winner[1] = -1;
            filetRelay_Game.winner[2] = -1;
            filetRelay_Game.winnerNum = 0;
            filetRelay_Game.winnerSide = -1;
            InitFadeIn(0, 16);
            break;
        case 1:
            if (WipeStatGet() == 0) {
                filetRelay_Game.step++;
            }
            break;
        case 2:
            PlayMusic(0x29);
            GMesCreate(GMES_MES_READY_GO);
            filetRelay_Game.step++;
            break;
        case 3:
            if (GMesStatGet() == 0) {
                filetRelay_Game.step++;
            }
            break;
        case 4:
            filetRelay_ModeSet(GAME_COUNT);
            filetRelay_Game.step = 0;
            break;
    }
}

// Waits until the race starts.
void filetRelay_GameCount(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        filetRelay_Game.startTimer--;
        if (filetRelay_Game.startTimer < 0) {
            filetRelay_ModeSet(GAME_PLAY);
        }
    }
}

// Counts the time of the race.
void filetRelay_GamePlay(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        filetRelay_Game.time--;
        if (filetRelay_Game.time == 900) {
            GMesCreate(GMES_MES_TIMER, 30, 160, 32);
        }
        if (filetRelay_Game.time < 900) {
            GMesTimerValueSet(filetRelay_Game.time / 30 + 1);
        }
        if (filetRelay_Game.time < 0) {
            GMesTimerValueSet(0);
            filetRelay_ModeSet(GAME_RESULT);
        }
    }
}

// Shows the winners and gives the coins.
void filetRelay_GameResult(omObjData *obj) {
    switch (filetRelay_Game.step) {
        case 0:
            HuAudSeqFadeOut(45);
            GMesCreate((filetRelay_Game.time < 0) ? GMES_MES_TIME_UP : GMES_MES_GOAL);
            GMesTimerEnd();
            filetRelay_Game.timer = 60;
            filetRelay_Game.step++;
            break;
        case 1:
            if (_CheckFlag(FLAG_COASTER)) {
                if (--filetRelay_Game.timer == -1) {
                    if (filetRelay_Game.winnerSide >= 0 && filetRelay_Game.winnerNum == 1) {
                        gPlayers[filetRelay_Game.winner[0]].coins_mg_bonus += 10;
                    }
                    filetRelay_ModeSet(GAME_LEAVE);
                }
            } else if (GMesStatGet() == 0) {
                filetRelay_Game.timer = 15;
                filetRelay_Game.step++;
            }
            break;
        case 3:
            if (filetRelay_Game.winnerSide < 0) {
                PlayMusic(0x57);
                GMesCreate(GMES_MES_DRAW);
                filetRelay_Game.timer = 120;
            } else if (filetRelay_Game.winnerNum == 1) {
                filetRelay_Game.timer = 120;
                PlayMusic(0x51);
                GMesCreate(GMES_MES_WINNER, gPlayers[filetRelay_Game.winner[0]].character);
            } else {
                filetRelay_Game.timer = 168;
                PlayMusic(0x52);
                GMesCreate(GMES_MES_WINNERS_3, gPlayers[filetRelay_Game.winner[0]].character, gPlayers[filetRelay_Game.winner[1]].character, gPlayers[filetRelay_Game.winner[2]].character);
            }
            filetRelay_Game.step++;
            break;
        case 2:
        case 4:
            if (--filetRelay_Game.timer == -1) {
                filetRelay_Game.step++;
            }
            break;
        case 5:
            if (filetRelay_Game.winnerSide >= 0) {
                if (filetRelay_Game.winnerNum == 1) {
                    gPlayers[filetRelay_Game.winner[0]].coins_mg_bonus += 10;
                } else {
                    gPlayers[filetRelay_Game.winner[0]].coins_mg_bonus += 10;
                    gPlayers[filetRelay_Game.winner[1]].coins_mg_bonus += 10;
                    gPlayers[filetRelay_Game.winner[2]].coins_mg_bonus += 10;
                }
            }
            filetRelay_ModeSet(GAME_LEAVE);
            break;
    }
}

// Fades out and leaves the minigame.
void filetRelay_GameExit(omObjData *obj) {
    switch (filetRelay_Game.step) {
        case 0:
            HuAudSeqFadeOut(40);
            InitFadeOut(0, 20);
            filetRelay_Game.step++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                filetRelay_Game.step++;
            }
            break;
        case 2:
            filetRelay_PlayersKill();
            filetRelay_StageKill();
            filetRelay_SpriteKill();
            Hu3DModelAllKill();
            omOvlReturnEx(1);
            break;
    }
}

// Runs the function for the mode of the game.
void filetRelay_GameMain(omObjData *obj) {
    if (omSysExitReq == 1 && filetRelay_Game.mode != GAME_LEAVE) {
        filetRelay_ModeSet(GAME_LEAVE);
    }
    filetRelay_Game.mode = filetRelay_Game.nextMode;
    if (filetRelay_Game.mode != GAME_PLAY) {
        filetRelay_PadSave();
        filetRelay_PadClear();
    }
    filetRelay_GameFuncs[filetRelay_Game.mode](obj);
    filetRelay_Game.frame++;
}

// Puts the input back after all objects have run.
void filetRelay_PadMain(omObjData *obj) {
    if (filetRelay_Game.mode != GAME_PLAY) {
        filetRelay_PadRestore();
    }
}

// Puts the camera back to its first angle.
void filetRelay_CameraReset(RelayCamera *camera) {
    HuVecCopy3F(&camera->rot, &filetRelay_CameraSetup[camera->no].rot);
    camera->fov = 90.0f;
    camera->aspect = 0.675f;
}

// Ends the fixed mode of a camera.
void filetRelay_CameraFree(RelayCamera *camera) {
    camera->mode = 0;
}

// Inverse of a matrix.
void filetRelay_MtxInvert(const f32 in[4][4], f32 out[4][4]) {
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

// Sets up a camera for this frame.
void filetRelay_CameraMain(omObjData *obj) {
    RelayCamera *work = obj->data;
    HuCamera *camera = &gCameraList[work->no];
    HuCamMtxs *mtxs = &camera->mtxs[Hu3DCamBufNo];

    if (filetRelay_CameraFuncs[work->mode] != NULL) {
        filetRelay_CameraFuncs[work->mode](work);
    }
    Hu3DCamSetPerspective(work->no, work->fov, work->near, work->far);
    HuMtxPerspective(&mtxs->perspMtx, &camera->perspNorm, camera->fov, work->aspect, camera->near, camera->far, 1.0f);
    HuMtxRotScaleTransF(work->matrix, work->rot.x, work->rot.y, work->rot.z, 1.0f, work->center[work->centerNo].x, work->center[work->centerNo].y,
        work->center[work->centerNo].z);
    filetRelay_MtxInvert(work->matrix, work->inverse);
    HuMtxF2L(work->inverse, &mtxs->lookAtMtx);
    omOutViewData[work->no].x = work->center[work->centerNo].x;
    omOutViewData[work->no].z = work->center[work->centerNo].z;
    omOutViewData[work->no].rot = work->rot.y;
    omOutViewData[work->no].fov = filetRelay_ViewFov;
}

// Gives a vector the length 1.
void filetRelay_VecNormalize(Vec *vec) {
    if (!(HuVecGetLength3F(vec) < 0.001f)) {
        HuVecNormalize3F(vec);
    }
}

// Starts the object manager and the sprites.
void filetRelay_SystemInit(void) {
    omInitObjMan(50, 0);
    omSysObjInit();
    filetRelay_GameInit();
    filetRelay_SpriteInit(30);
}

// Adds the two cameras.
void filetRelay_CameraCreate(void) {
    RelayCamera *work;
    s32 i;
    s32 j;

    Hu3DCamInit(2);
    for (i = 0; i < 2; i++) {
        Hu3DCamModelHookSet(i, (Hu3DCamModelHook)Hu3DGridDrawCircle, &omOutViewData[i]);
        ViewportSet(i, filetRelay_CameraSetup[i].viewport[0], filetRelay_CameraSetup[i].viewport[1], 511.0f, filetRelay_CameraSetup[i].viewport[2], filetRelay_CameraSetup[i].viewport[3], 511.0f);
        ScissorSet(i, filetRelay_CameraSetup[i].scissor[0], filetRelay_CameraSetup[i].scissor[1], filetRelay_CameraSetup[i].scissor[2], filetRelay_CameraSetup[i].scissor[3]);
        filetRelay_CameraObjs[i] = omAddObj(0x7FDA, 0, 0, -1, filetRelay_CameraMain);
        omSetStatBit(filetRelay_CameraObjs[i], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        work = HuMemAllocTag(sizeof(RelayCamera), OM_OBJ_TAG);
        HANG_IF(work == NULL);
        memset(work, 0, sizeof(RelayCamera));
        for (j = 0; j < 8; j++) {
            HuVecCopy3F(&work->center[j], &filetRelay_CameraSetup[i].center);
        }
        HuVecCopy3F(&work->rot, &filetRelay_CameraSetup[i].rot);
        work->no = i;
        work->fov = 90.0f;
        work->near = 5.0f;
        work->far = 700.0f;
        work->aspect = 0.675f;
        work->mode = 0;
        filetRelay_CameraObjs[i]->data = work;
        Hu3DFogSet(0x3D4, 0x3E8, 0x54, 0x60, 0x80);
    }
}

// Sets the two lights.
void filetRelay_LightInit(void) {
    s32 i;

    HmfLightMaxSet(2);
    for (i = 0; i < 2; i++) {
        HmfLightDirSet(i, filetRelay_Lights[i].dir[0], filetRelay_Lights[i].dir[1], filetRelay_Lights[i].dir[2]);
        HmfLightColorSet(i, filetRelay_Lights[i].color[0], filetRelay_Lights[i].color[1], filetRelay_Lights[i].color[2]);
    }
}

// Adds the objects that run the game.
void filetRelay_GameCreate(void) {
    omSetStatBit(omAddObj(0, 0, 0, -1, filetRelay_GameMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(omAddObj(6, 0, 0, -1, filetRelay_PadMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Sets the input of one controller.
void filetRelay_PadSet(s32 port, s8 stickX, s8 stickY, u16 press, u16 hold) {
    HuPadStkX[port] = stickX;
    HuPadStkY[port] = stickY;
    HuPadBtn[port] = hold;
    HuPadBtnDown[port] = press;
}

// Angle of a camera.
void filetRelay_CameraRotGet(s32 no, Vec *rot) {
    RelayCamera *work = filetRelay_CameraObjs[no]->data;

    if (work->mode == 1) {
        filetRelay_CameraReset(work);
    }
    if (rot != NULL) {
        HuVecCopy3F(rot, &work->rot);
    }
}

// Center of a camera.
void filetRelay_CameraCenterGet(s32 no, Vec *center) {
    RelayCamera *work = filetRelay_CameraObjs[no]->data;
    s32 centerNo;

    if (center != NULL) {
        centerNo = work->centerNo - 1;
        if (centerNo < 0) {
            centerNo = 7;
        }
        HuVecCopy3F(center, &work->center[centerNo]);
    }
}

// Moves a camera; it follows with a delay of 8 frames.
void filetRelay_CameraSet(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect) {
    RelayCamera *work = filetRelay_CameraObjs[no]->data;
    s32 i;

    if (center != NULL) {
        if (work->mode != 0) {
            for (i = 0; i < 8; i++) {
                HuVecCopy3F(&work->center[i], center);
            }
            work->mode = 0;
        } else {
            HuVecCopy3F(&work->center[work->centerNo], center);
            work->centerNo++;
            if (work->centerNo >= 8) {
                work->centerNo = 0;
            }
        }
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

// Moves a camera at once.
void filetRelay_CameraFix(s32 no, Vec *center, Vec *rot, f32 fov, f32 aspect) {
    RelayCamera *work = filetRelay_CameraObjs[no]->data;
    s32 i;

    if (center != NULL) {
        for (i = 0; i < 8; i++) {
            HuVecCopy3F(&work->center[i], center);
        }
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
    work->mode = 1;
}

// Mode of the game.
u8 filetRelay_ModeGet(void) {
    return filetRelay_Game.mode;
}

// Chooses the mode of the game for the next frame.
void filetRelay_ModeSet(u8 mode) {
    HANG_IF(mode > GAME_LEAVE);
    filetRelay_Game.step = 0;
    filetRelay_Game.nextMode = mode;
}

// Sets the side that has won.
void filetRelay_WinnerSideSet(s16 side) {
    filetRelay_Game.winnerSide = side;
}

// The side that has won.
s16 filetRelay_WinnerSideGet(void) {
    return filetRelay_Game.winnerSide;
}

// Adds a winner.
void filetRelay_WinnerAdd(s16 player) {
    s16 no = filetRelay_Game.winnerNum;

    if (no < 3) {
        filetRelay_Game.winnerNum = no + 1;
        filetRelay_Game.winner[no] = player;
    }
}

// Adds a sprite to the list.
RelaySprite *filetRelay_SpriteCreate(u16 flags, s16 anim, void (*func)(RelaySprite *)) {
    RelaySprite *sprite = HuMemAllocTag(sizeof(RelaySprite), OM_OBJ_TAG);

    if (sprite != NULL) {
        sprite->flags = flags;
        sprite->id = HmfSprModelCreate((void *)-1, 0x284, 8);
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
            sprite->prev = filetRelay_SpriteLast;
            filetRelay_SpriteLast->next = sprite;
            filetRelay_SpriteLast = sprite;
            return sprite;
        }
        HuMemFree(sprite);
    }
    return NULL;
}

// Removes a sprite from the list.
void filetRelay_SpriteDelete(RelaySprite *sprite) {
    HmfSprKill(sprite->id);
    sprite->prev->next = sprite->next;
    if (sprite->next != NULL) {
        sprite->next->prev = sprite->prev;
    } else {
        filetRelay_SpriteLast = sprite->prev;
    }
    HuMemFree(sprite);
}

// Removes all sprites from the list.
void filetRelay_SpriteClear(void) {
    RelaySprite *sprite;

    while ((sprite = filetRelay_SpriteLast) != &filetRelay_SpriteList) {
        filetRelay_SpriteDelete(sprite);
    }
}

// Loads the data of a sprite.
s16 filetRelay_SpriteLoad(s32 file) {
    void *data;
    s16 result;

    data = DataReadTemp(file);
    result = HuAnimDataRead(data);
    DataCloseTemp(data);
    return result;
}
