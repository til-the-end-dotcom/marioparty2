/*
 * Give Me a Brake!, an item minigame for one player.
 *
 * A locomotive pulls five items and Koopa Kid ("Baby Bowser" in the text of the game) around in a circle.
 * The player pulls the brake, and gets the item that stops in front. Koopa Kid ends the game without an
 * item.
 *
 * The circle is one model, "wheel" in the names here. It has six places of 60 degrees: Koopa Kid is
 * place 0, the items are 1 to 5.
 *
 * The game is one state machine (PHASE_... in giveMeABrake_phase): opening, spin, brake pulled, braking,
 * announcement, the scene with the item, and closing. It is built like Hammer Slammer (ovl_04).
 */
#include "common.h"
#include "enums.h"
#include "game/mgplayer.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/sprite.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define ITEM_NUM 5
#define TRAIL_NUM 3
#define SPRITE_NUM 11
/* giveMeABrake_player.result */
#define RESULT_NONE -1    /* the player didn't pull the brake */
#define RESULT_NOT_YET -2 /* the wheel still turns */
/* Koopa Kid and the items are on a circle */
#define WHEEL_RADIUS 350.0
/* height of Koopa Kid on the wheel */
#define KOOPA_KID_HEIGHT 135.0
/* 0 to 99 */
#define RAND_PERCENT() ((u8)(rand8() % 100))
/* the item of the result is shown */
#define IS_ITEM_SHOWN()                                                                                            \
    ((giveMeABrake_phase == PHASE_ANNOUNCE || giveMeABrake_phase == PHASE_NO_ITEM) || giveMeABrake_phase == PHASE_ITEM ||                  \
     giveMeABrake_phase == PHASE_BOWSER_BOMB || giveMeABrake_phase == PHASE_CLOSING)
/* Koopa Kid goes over to the motion of another model */
#define SET_KOOPA_KID_MOTION(no, start, frames, attr) \
    Hu3DMotionShiftSet(obj->model[11], Hu3DModelMotionGet(obj->model[no]), start, frames, attr)
/* gives the player another face */
#define SET_FACE(face, model, no)                                                                                  \
    (face = HuCharTexAnimLoad(model, 2, giveMeABrake_player.chara,                                                              \
                          HuCharFaceDataNo2Get(giveMeABrake_player.chara, 2, no) | CharFileNoTbl[giveMeABrake_player.chara].motionDir),               \
     HuCharTexAnimStart(model, 2, giveMeABrake_player.chara, face))
/* turns the wheel by the current speed */
#define TURN_WHEEL()                                                                                               \
    giveMeABrake_wheelAngle += giveMeABrake_wheelSpeed;                                                                                      \
    giveMeABrake_wheelAngle -= giveMeABrake_wheelAngle > 360.0 ? 360.0 : 0.0;                                                                \
    giveMeABrake_wheelMotionTime += giveMeABrake_wheelSpeed
/* the wheel gets to the next item */
#define IS_NEXT_ITEM() ((s32)(giveMeABrake_wheelAngle / 60.0f) != (s32)((giveMeABrake_wheelAngle + giveMeABrake_wheelSpeed) / 60.0f))
/* how far the wheel has gone after some frames of braking, 0 to 1 */
#define BRAKE_RATE(time) (1.0 - (1.0 - (time) / (f32)giveMeABrake_brakeTime) * (1.0 - (time) / (f32)giveMeABrake_brakeTime))
/* point of a curve, rate: 0 to 1 */
#define CURVE_START(a, b, c)                                                                                       \
    ((a) * rest * rest * rest + (b) * 3.0 * rate * rest * rest + (c) * 3.0 * rate * rate * rest)
#define CURVE(a, b, c, d) (CURVE_START(a, b, c) + (d) * rate * rate * rate)
/* alpha of the pictures behind the item */
#define TRAIL_ALPHA(alpha)                                                                                         \
    (giveMeABrake_itemTimer < 15 ? (alpha) : (u8)((1.0 - (giveMeABrake_itemTimer - 15) / 30.0f * 2.0) * (f64)(alpha)))
#define VOICE(no) (giveMeABrake_voiceDirs[giveMeABrake_player.chara] << 16 | (no))
/* position in quarters of a pixel; one more when it is outside of the screen */
#define RECT_POS(pos) ((s32)((pos) * 4.0) + ((pos) < 0.0f ? 1 : 0))
/* size of a step in the picture, so that a tile fills the space between two positions */
#define RECT_STEP(start, end)                                                                                      \
    ((s32)((f64)TILE_LAST / ((f32)((s32)((end) * 4.0) + ((end) < 0.0f ? 1 : 0) - (s32)((start) * 4.0) -             \
                                   ((start) < 0.0f ? 1 : 0)) / 4.0) * 1024.0))
#define TILE_SIZE 40
#define TILE_LAST (TILE_SIZE + 1)

/* giveMeABrake_phase: steps of the minigame */
enum {
    PHASE_OPENING,
    PHASE_SPIN, /* the player can pull the brake */
    PHASE_PULL, /* the player pulls it */
    PHASE_BRAKE,
    PHASE_UNUSED,
    PHASE_ANNOUNCE,
    PHASE_ITEM,
    PHASE_BOWSER_BOMB, /* the item is the Bowser Bomb, which nobody wants */
    PHASE_NO_ITEM,
    PHASE_CLOSING
};

typedef struct Player {
    /* 0x00 */ s8 no;
    /* 0x01 */ s8 port;
    /* 0x02 */ s8 chara;
    /* 0x03 */ s8 level; /* -1: not a computer player */
    /* 0x04 */ s16 wait; /* number of places that a computer player lets pass */
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s8 result; /* place that stopped in front, 0 is Koopa Kid; or RESULT_... */
    /* 0x09 */ char unk09[0xF];
} Player; // sizeof 0x18

extern s32 giveMeABrake_voiceDirs[]; // sound group of each character
extern s32 giveMeABrake_itemFiles[]; // picture of each item
extern Gfx giveMeABrake_spriteSetupDl[]; // display list with the settings for the background
extern Player giveMeABrake_player; // the player and the result
extern u8 giveMeABrake_exitTimer; // frames since the game was stopped early
extern u32 giveMeABrake_itemTimer; // frames since the item was won, 0 none
extern u32 giveMeABrake_pullFrame; // frame in which the brake was pulled
extern f32 giveMeABrake_koopaKidSpeed; // speed of the jump of Koopa Kid, later of its walk
extern u32 giveMeABrake_frameCount; // frames since the start
extern u16 giveMeABrake_isEnding; // the game is over and the overlay is left
extern f32 giveMeABrake_wheelAngle; // angle of the wheel
extern f32 giveMeABrake_koopaKidZ; // z of Koopa Kid when it jumps off, later the start of its walk
extern s16 giveMeABrake_wheelSound; // sound of the turning wheel
extern omObjData *giveMeABrake_playerObj; // object of the player
extern s16 giveMeABrake_phase; // phase of the game (PHASE_...)
extern f32 giveMeABrake_trailX[TRAIL_NUM]; // last x of the item, for its trail
extern u16 giveMeABrake_brakeTime; // frames until the wheel stands still
extern u8 giveMeABrake_starNo; // next star
extern s8 giveMeABrake_shakeTimer; // strength of the shaking screen, falls to 0
extern s32 giveMeABrake_items[ITEM_NUM]; // item on each place of the wheel
extern f32 giveMeABrake_trailY[TRAIL_NUM]; // last y of the item, for its trail
extern f32 giveMeABrake_koopaKidY; // height of Koopa Kid, later the length of its walk
extern u32 giveMeABrake_timer; // frames in the current phase
extern f32 giveMeABrake_trailZ[TRAIL_NUM]; // last z of the item, for its trail
extern f32 giveMeABrake_wheelMotionTime; // time of the motion of the wheel, it repeats every 15 degrees
extern s32 giveMeABrake_faceModel; // model with the faces of the player
extern s32 giveMeABrake_pullFaceModel; // model with the faces of the player at the brake
extern s32 giveMeABrake_openFaceModel; // model with the open face of the player
extern s32 giveMeABrake_endFaceModel; // model with the faces of the player at the end
extern s32 giveMeABrake_playerModel; // number of the player's model that is shown
extern f32 giveMeABrake_koopaKidX; // x of Koopa Kid when it jumps off, later the start of its walk
extern s16 giveMeABrake_backSprite; // sprite of the background
extern s16 giveMeABrake_itemSprites[ITEM_NUM + TRAIL_NUM]; // sprites of the items on the wheel and of the trail
extern f32 giveMeABrake_wheelSpeed; // speed of the wheel, during the braking its start angle
extern f32 giveMeABrake_brakeAngle; // angle that the wheel still turns while braking
extern omObjData *giveMeABrake_starObj; // object of the stars
extern s8 giveMeABrake_shakeSign; // direction of the shaking screen, changes every frame
const s16 giveMeABrake_startText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 }; // "START"

s32 CharVoiceDecode(u32 code, void *out); // returns s16, but this file was compiled without the prototype
void giveMeABrake_Init(omObjData *obj);
void giveMeABrake_Main(omObjData *obj);
void giveMeABrake_SpriteCreate(omObjData *obj);
void giveMeABrake_ScreenShake(omObjData *obj);
void giveMeABrake_PlayerInit(omObjData *obj);
void giveMeABrake_StarInit(omObjData *obj);
void giveMeABrake_PlayerMain(omObjData *obj);
void giveMeABrake_ScreenDraw(s16 sprite, f32 x, f32 y, f32 scale);
void giveMeABrake_CameraSet(omObjData *obj);
void giveMeABrake_ModelColorTimeSet(s16 model, s32 value);

// Starts the minigame and adds its objects.
void giveMeABrake_OvlEntry(void) {
    u8 camera;

    HmfSprInit(32);
    omInitObjMan(128, 0);
    omSysObjInit();
    Hu3DBackClearSet(0);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 3.158f, 9000.0f, 22000.0f);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 144, 144, 144);
    HmfLightDirSet(1, 0.0f, 65.0f, 90.0f);
    HmfLightColorSet(1, 255, 255, 255);
    Center.x = -11.0f;
    Center.y = 230.0f;
    Center.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2140.0f;
    omAddObj(0, 0, 0, -1, giveMeABrake_Init);
    omSetStatBit(omAddObj(8, 0, 0, -1, giveMeABrake_SpriteCreate), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    giveMeABrake_playerObj = omAddObj(3, 17, 16, -1, giveMeABrake_PlayerInit);
    giveMeABrake_starObj = omAddObj(3, 10, 10, -1, giveMeABrake_StarInit);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, giveMeABrake_CameraSet), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    giveMeABrake_CameraSet(NULL);
    GMesPreload(giveMeABrake_startText, 1);
}

// Loads the stage and the models.
void giveMeABrake_Init(omObjData *obj) {
    s32 i;

    giveMeABrake_isEnding = 0;
    giveMeABrake_phase = PHASE_OPENING;
    giveMeABrake_timer = 0;
    giveMeABrake_frameCount = 0;
    giveMeABrake_pullFrame = 0x7FFFFFFF;
    giveMeABrake_itemTimer = 0;
    giveMeABrake_brakeTime = 90;
    giveMeABrake_shakeTimer = 0;
    giveMeABrake_shakeSign = 1;
    giveMeABrake_wheelAngle = 0.0f;
    giveMeABrake_starNo = 0;
    giveMeABrake_wheelMotionTime = 0.0f;
    for (i = 0; i < ITEM_NUM; i++) {
        giveMeABrake_items[i] = mgItemTbl[i];
    }
    giveMeABrake_wheelSound = -1;
    giveMeABrake_exitTimer = 0;
    bzero(&giveMeABrake_player, sizeof(giveMeABrake_player));
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            giveMeABrake_player.no = i;
            giveMeABrake_player.port = gPlayers[i].port;
            giveMeABrake_player.chara = gPlayers[i].character;
            break;
        }
    }
    giveMeABrake_player.result = RESULT_NOT_YET;
    giveMeABrake_player.level = (gPlayers[giveMeABrake_player.no].flags & PLAYER_IS_CPU) ? gPlayers[giveMeABrake_player.no].cpu_difficulty : -1;
    if (giveMeABrake_player.level != -1) {
        s16 failRate[4] = { 30, 20, 10, 5 };

        if (RAND_PERCENT() < failRate[giveMeABrake_player.level]) {
            giveMeABrake_player.wait = 14;
        } else {
            s16 rate = RAND_PERCENT();

            for (i = 0; i < ITEM_NUM; i++) {
                if (rate < mgItemOddsTbl[i]) {
                    giveMeABrake_player.wait = i + 15;
                    break;
                }
                rate -= mgItemOddsTbl[i];
            }
            if (i == ITEM_NUM) {
                giveMeABrake_player.wait = 14;
            }
        }
    }
    obj->func = giveMeABrake_Main;
}

// The rules: start, time limit, result and end.
void giveMeABrake_Main(omObjData *obj) {
    giveMeABrake_frameCount++;
    switch (giveMeABrake_phase) {
        case PHASE_OPENING:
            if (giveMeABrake_timer == 0 && giveMeABrake_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x28);
            }
            if (giveMeABrake_timer == 1) {
                InitFadeIn(0, 16);
            }
            if (giveMeABrake_timer == 135) {
                GMesCreate(GMES_MES_START_A);
            }
            if (giveMeABrake_timer == 180) {
                GMesCreate(GMES_MES_TIMER, 10, 160, 32);
            }
            if (giveMeABrake_timer != 195) {
                break;
            }
            giveMeABrake_phase = PHASE_SPIN;
            giveMeABrake_timer = 0;
            /* fallthrough */
        case PHASE_SPIN:
            if (giveMeABrake_timer % 30 == 0 && giveMeABrake_timer != 0) {
                GMesTimerValueSet(10 - giveMeABrake_timer / 30);
            }
            break;
        case PHASE_PULL:
            if (giveMeABrake_timer == 0) {
                GMesTimerEnd();
            }
            if (giveMeABrake_timer == 49) {
                giveMeABrake_phase = PHASE_BRAKE;
                giveMeABrake_timer = 0;
            }
            break;
        case PHASE_BRAKE:
            if (giveMeABrake_timer != giveMeABrake_brakeTime + 1) {
                break;
            }
            giveMeABrake_phase = PHASE_ANNOUNCE;
            giveMeABrake_timer = 0;
            /* fallthrough */
        case PHASE_ANNOUNCE:
            if (giveMeABrake_timer == 0) {
                HuAudSeqFadeOut(100);
                GMesCreate(GMES_MES_FINISH_A);
            }
            if (giveMeABrake_timer == (giveMeABrake_player.result == 3 ? 51 : 41)) {
                if (giveMeABrake_player.result == 0 || giveMeABrake_player.result == RESULT_NONE) {
                    giveMeABrake_phase = PHASE_NO_ITEM;
                } else if (giveMeABrake_items[giveMeABrake_player.result - 1] == ITEM_BOWSER_BOMB) {
                    giveMeABrake_phase = PHASE_BOWSER_BOMB;
                } else {
                    giveMeABrake_phase = PHASE_ITEM;
                }
                giveMeABrake_timer = 0;
                if (giveMeABrake_phase != PHASE_NO_ITEM) {
                    gPlayers[giveMeABrake_player.no].coins_mg_bonus = giveMeABrake_items[giveMeABrake_player.result - 1];
                } else {
                    gPlayers[giveMeABrake_player.no].coins_mg_bonus = -1;
                }
                if (_CheckFlag(FLAG_COASTER)) {
                    giveMeABrake_phase = PHASE_CLOSING;
                }
            }
            break;
        case PHASE_NO_ITEM:
            if (giveMeABrake_timer == 1) {
                GMesCreate(GMES_MES_GAME_OVER);
            }
            if (giveMeABrake_timer == 1 && giveMeABrake_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x56);
                HuAudSeqMasterVolSet(127);
            }
            if (giveMeABrake_timer == 133) {
                giveMeABrake_phase = PHASE_CLOSING;
                giveMeABrake_timer = 0;
            }
            break;
        case PHASE_BOWSER_BOMB:
            if (giveMeABrake_timer == 1) {
                GMesCreate(GMES_MES_GOT_ITEM_B);
            }
            if (giveMeABrake_timer == 1 && giveMeABrake_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x54);
                HuAudSeqMasterVolSet(127);
            }
            if (giveMeABrake_timer == 144) {
                giveMeABrake_phase = PHASE_CLOSING;
                giveMeABrake_timer = 0;
            }
            break;
        case PHASE_ITEM:
            if (giveMeABrake_timer == 1) {
                GMesCreate(GMES_MES_GOT_ITEM_A);
            }
            if (giveMeABrake_timer == 1 && giveMeABrake_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x53);
                HuAudSeqMasterVolSet(127);
            }
            if (giveMeABrake_timer == 135) {
                giveMeABrake_phase = PHASE_CLOSING;
                giveMeABrake_timer = 0;
            }
            break;
        case PHASE_CLOSING:
            if (giveMeABrake_timer == 1) {
                InitFadeOut(0, 20);
            } else if (giveMeABrake_timer > 24) {
                giveMeABrake_isEnding = 1;
            }
            break;
    }
    giveMeABrake_timer++;
    if (giveMeABrake_isEnding != 0 || omSysExitReq != 0) {
        if (omSysExitReq != 0) {
            if (giveMeABrake_exitTimer == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            giveMeABrake_exitTimer++;
            if (giveMeABrake_exitTimer < 25) {
                return;
            }
        }
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

// Loads the pictures of the background and the items.
void giveMeABrake_SpriteCreate(omObjData *obj) {
    s16 group[SPRITE_NUM];
    s16 i;

    giveMeABrake_backSprite = InitEspriteSlot(espFileLoad(0x150003), 0, 0);
    espDispOff(giveMeABrake_backSprite);
    for (i = 0; i < ITEM_NUM; i++) {
        f32 angle;

        group[i] = espFileLoad(giveMeABrake_itemFiles[giveMeABrake_items[i]]);
        giveMeABrake_itemSprites[i] = SprCreate(1, 0);
        SprAnimSet(giveMeABrake_itemSprites[i], 0, group[i], 0);
        SprAttrReset(giveMeABrake_itemSprites[i], 0, 0xFFFF);
        SprAttrSet(giveMeABrake_itemSprites[i], 0, 0x4005828);
        angle = (4 - i) * 60.0 + 60.0;
        SprPos3DSet(giveMeABrake_itemSprites[i], 0, 0, -sindf(angle) * WHEEL_RADIUS, 105.0f, cosdf(angle) * WHEEL_RADIUS);
    }
    obj->func = giveMeABrake_ScreenShake;
}

/* shakes the picture */
void giveMeABrake_ScreenShake(omObjData *obj) {
    giveMeABrake_ScreenDraw(giveMeABrake_backSprite, 0.0f, giveMeABrake_shakeSign * giveMeABrake_shakeTimer, 1.0f);
    giveMeABrake_shakeSign = -giveMeABrake_shakeSign;
    giveMeABrake_shakeTimer -= giveMeABrake_shakeSign == 1 && giveMeABrake_shakeTimer > 0;
}

// Loads the player, the wheel, the brake and Koopa Kid.
void giveMeABrake_PlayerInit(omObjData *obj) {
    s32 files[10][6] = {
        { 0xD1, 0xD1, 0xD1, 0xD1, 0xD1, 0xD1 }, { 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F },
        { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x57, 0x57, 0x57, 0x57, 0x57, 0x57 },
        { 0x56, 0x56, 0x56, 0x56, 0x56, 0x56 }, { 0x54, 0x54, 0x54, 0x54, 0x54, 0x54 },
    };
    u8 chara = gPlayers[giveMeABrake_player.no].character;
    s32 dir = CharFileNoTbl[chara].motionDir;

    obj->model[0] = ModelRead3(dir | files[0][chara], 0x4A9);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    SET_FACE(giveMeABrake_faceModel, obj->model[0], 0);
    omSetTra(obj, 0.0f, 55.0f, 0.0f);
    giveMeABrake_playerModel = 0;
    obj->model[9] = ModelRead3(dir | files[0][chara], 0x4AD);
    HmfModelObjAttrSet(obj->model[9], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[9], 0.0f, 55.0f, 0.0f);
    obj->model[10] = ModelRead3(dir | files[0][chara], 0x4AD);
    HmfModelObjAttrSet(obj->model[10], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[10], 0.0f, 55.0f, 0.0f);
    obj->model[1] = ModelRead3(dir | files[1][chara], 0x49D);
    obj->model[2] = ModelRead3(dir | files[2][chara], 0x49D);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[3] = ModelRead3(dir | files[3][chara], 0x49D);
    obj->model[4] = ModelRead3(dir | files[4][chara], 0x49D);
    obj->model[5] = ModelRead3(dir | files[5][chara], 0x49D);
    obj->model[6] = ModelRead3(0x150000, 0x6A9);
    HmfModelObjAttrSet(obj->model[6], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[6], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelRotSet(obj->model[6], 0.0f, 29.0f, 0.0f);
    obj->model[7] = ModelRead3(0x150001, 0x6A9);
    HmfModelObjAttrSet(obj->model[7], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[7], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelRotSet(obj->model[7], 0.0f, 29.0f, 0.0f);
    obj->model[8] = ModelRead3(0x150002, 0x6A9);
    HmfModelObjAttrSet(obj->model[8], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[8], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelLightCreate(obj->model[8], 1);
    Hu3DModelLightColorSet(obj->model[8], 80, 80, 80);
    Hu3DModelLightDirSet(obj->model[8], 0.0f, 0.0f, 90.0f);
    obj->model[11] = ModelRead3(0x800B0, 0x4B9);
    HmfModelObjAttrSet(obj->model[11], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[11], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(obj->model[11], -sindf(-9.0f) * WHEEL_RADIUS, KOOPA_KID_HEIGHT, cosdf(-9.0f) * WHEEL_RADIUS);
    Hu3DModelRotSet(obj->model[11], 0.0f, 81.0f, 0.0f);
    obj->model[16] = ModelRead3(0xD, 0x489);
    HmfModelObjAttrSet(obj->model[16], 0x600, 0x400);
    Hu3DModelScaleSet(obj->model[16], 1.0f, 1.0f, 1.0f);
    Hu3DModelColorChangeInit(obj->model[16]);
    obj->model[12] = ModelRead3(0x800B0, 0x49D);
    obj->model[13] = ModelRead3(0x800B3, 0x49D);
    obj->model[14] = ModelRead3(0x800B2, 0x49D);
    obj->model[15] = ModelRead3(0x800B1, 0x49D);
    obj->func = giveMeABrake_PlayerMain;
}

// Loads the stars.
void giveMeABrake_StarInit(omObjData *obj) {
    s16 i;

    for (i = 0; i < 10; i++) {
        obj->model[i] = ModelRead3(0x1001F, 0x49D);
        HmfModelObjAttrSet(obj->model[i], 0x600, 0x400);
        if (i == 0) {
            omSetTra(obj, 0.0f, 100.0f, 0.0f);
            omSetSca(obj, 0.65f, 0.65f, 0.65f);
        } else {
            Hu3DModelPosSet(obj->model[i], 0.0f, 100.0f, 0.0f);
            Hu3DModelScaleSet(obj->model[i], 0.65f, 0.65f, 0.65f);
        }
    }
    obj->func = NULL;
}

// Runs the player, the wheel and Koopa Kid: the wheel turns until the brake is pulled, then the result is shown.
void giveMeABrake_PlayerMain(omObjData *obj) {
    s32 isPressed;
    f32 floor;
    f32 height;

    floor = HmfModelData[obj->model[11]].pos.y >= KOOPA_KID_HEIGHT ? 135.0f : 0.0f;
    isPressed = 0;
    if (giveMeABrake_phase == PHASE_OPENING && giveMeABrake_timer < 2) {
        return;
    }
    switch (giveMeABrake_phase) {
        case PHASE_OPENING:
            if (giveMeABrake_timer >= 46 && giveMeABrake_timer < 136) {
                giveMeABrake_wheelSpeed = (giveMeABrake_timer - 45) / 90.0f * 6.0;
                if (giveMeABrake_wheelSound != -1) {
                    HuAudFXPitchSet(giveMeABrake_wheelSound, (s16)(giveMeABrake_wheelSpeed * 100.0 - 300.0));
                }
            }
            if (giveMeABrake_timer == 2) {
                Hu3DMotionCopy(obj->model[11], obj->model[13]);
                Hu3DMotionAttrChange(obj->model[11], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (giveMeABrake_timer >= 2 && giveMeABrake_timer <= 26) {
                Hu3DModelRotSet(obj->model[11], 0.0f, -81.0f, 0.0f);
                Hu3DModelPosSet(obj->model[11], (1.0 - giveMeABrake_timer / 26.0f) * 370.0 + 230.0, 0.0f, 345.65158f);
            }
            if (giveMeABrake_timer == 27) {
                SET_KOOPA_KID_MOTION(14, 0, 1, 1);
            }
            if (giveMeABrake_timer == 30) {
                giveMeABrake_koopaKidSpeed = 50.0f;
                giveMeABrake_koopaKidY = 0.0f;
                SET_KOOPA_KID_MOTION(15, 10, 6, 1);
            }
            if (giveMeABrake_timer >= 30 && giveMeABrake_timer <= 60 && (giveMeABrake_koopaKidY >= KOOPA_KID_HEIGHT || giveMeABrake_koopaKidSpeed > 0.0)) {
                giveMeABrake_koopaKidSpeed -= 5.25;
                giveMeABrake_koopaKidY += giveMeABrake_koopaKidSpeed;
                Hu3DModelPosSet(obj->model[11], (1.0 - (giveMeABrake_timer - 30) / 15.0f) * 145.0 + 55.0, giveMeABrake_koopaKidY, 345.65158f);
                floor = giveMeABrake_koopaKidSpeed < 0.0 ? 135.0f : 0.0f;
            }
            if (giveMeABrake_timer == 43) {
                SET_KOOPA_KID_MOTION(14, 0, 3, 1);
            }
            if (giveMeABrake_timer == 44) {
                Hu3DModelPosSet(obj->model[11], 55.0f, 135.0f, 345.65158f);
            }
            if (giveMeABrake_timer == 47) {
                SET_KOOPA_KID_MOTION(12, 0, 30, 2);
                giveMeABrake_wheelSound = HuAudFXPlay(0x13E);
                HuAudFXPitchSet(giveMeABrake_wheelSound, -300);
            }
            if (giveMeABrake_player.level != -1 && IS_NEXT_ITEM()) {
                giveMeABrake_player.wait--;
            }
            if (giveMeABrake_timer >= 45) {
                TURN_WHEEL();
            }
            break;
        case PHASE_SPIN:
            if (giveMeABrake_player.level != -1) {
                if (giveMeABrake_player.wait > 0 && IS_NEXT_ITEM()) {
                    giveMeABrake_player.wait--;
                    if (giveMeABrake_player.wait == 0) {
                        isPressed = CONT_A;
                    }
                }
            } else {
                isPressed = HuPadBtnDown[giveMeABrake_player.port] & CONT_A;
            }
            TURN_WHEEL();
            if (isPressed && giveMeABrake_player.result == RESULT_NOT_YET) {
                giveMeABrake_phase = PHASE_PULL;
                giveMeABrake_timer = 0;
                giveMeABrake_pullFrame = giveMeABrake_frameCount;
                Hu3DModelAttrChange(obj->model[giveMeABrake_playerModel], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[9], HU3D_ATTR_DISPOFF, 0);
                giveMeABrake_playerModel = 9;
                if (giveMeABrake_player.chara == 3) {
                    SET_FACE(giveMeABrake_pullFaceModel, obj->model[9], 3);
                }
                Hu3DMotionCopy(obj->model[giveMeABrake_playerModel], obj->model[1]);
                Hu3DMotionAttrChange(obj->model[8], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, 0);
            }
            if (giveMeABrake_timer == 300) {
                giveMeABrake_phase = PHASE_PULL;
                giveMeABrake_timer = 10;
                giveMeABrake_pullFrame = giveMeABrake_frameCount;
                Hu3DMotionAttrChange(obj->model[8], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, 0);
                giveMeABrake_player.result = RESULT_NONE;
                GMesTimerValueSet(0);
                GMesTimerEnd();
            }
            break;
        case PHASE_PULL:
            TURN_WHEEL();
            if (giveMeABrake_frameCount == giveMeABrake_pullFrame + 45) {
                HuAudFXPlay(0x13D);
            }
            break;
        case PHASE_BRAKE:
            if (giveMeABrake_timer == 1) {
                giveMeABrake_wheelSpeed = giveMeABrake_wheelAngle;
                if (giveMeABrake_player.result == RESULT_NONE) {
                    giveMeABrake_brakeAngle = 360.0f - giveMeABrake_wheelAngle;
                } else {
                    giveMeABrake_player.result = (s32)((giveMeABrake_wheelAngle + 30.0) / 60.0) + 5;
                    if ((u8)(rand8() % 10) < 3) {
                        if (rand8() & 1) {
                            giveMeABrake_brakeTime += 30;
                            giveMeABrake_player.result++;
                        } else {
                            giveMeABrake_brakeTime -= 15;
                            giveMeABrake_player.result--;
                        }
                    }
                    giveMeABrake_brakeAngle = giveMeABrake_player.result * 60 - giveMeABrake_wheelAngle;
                    giveMeABrake_player.result %= 6;
                }
            }
            if (giveMeABrake_frameCount == giveMeABrake_pullFrame + 82) {
                if (giveMeABrake_player.result != RESULT_NONE) {
                    if (giveMeABrake_player.chara == 3) {
                        SET_FACE(giveMeABrake_openFaceModel, obj->model[0], 0);
                    }
                    Hu3DModelAttrChange(obj->model[giveMeABrake_playerModel], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_DISPOFF, 0);
                    giveMeABrake_playerModel = 10;
                    Hu3DMotionCopy(obj->model[10], obj->model[2]);
                    Hu3DMotionAttrChange(obj->model[giveMeABrake_playerModel], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                }
                giveMeABrake_player.result = giveMeABrake_player.result == RESULT_NONE ? 0 : giveMeABrake_player.result;
            }
            giveMeABrake_wheelAngle = giveMeABrake_wheelSpeed + BRAKE_RATE(giveMeABrake_timer) * giveMeABrake_brakeAngle;
            giveMeABrake_wheelAngle -= giveMeABrake_wheelAngle > 360.0 ? 360.0 : 0.0;
            giveMeABrake_wheelMotionTime -= BRAKE_RATE(giveMeABrake_timer - 1) * giveMeABrake_brakeAngle - BRAKE_RATE(giveMeABrake_timer) * giveMeABrake_brakeAngle;
            HuAudFXPitchSet(giveMeABrake_wheelSound, (s16)(giveMeABrake_timer / (f32)giveMeABrake_brakeTime * -600.0 + 300.0));
            break;
        case PHASE_ANNOUNCE:
            floor = 0.0f;
            if (giveMeABrake_timer == 1) {
                if (giveMeABrake_player.level == -1) {
                    omVibrate(giveMeABrake_player.no, 2, 2, 20);
                }
                HuAudFXStop(giveMeABrake_wheelSound);
            }
            if (giveMeABrake_playerModel != 10) {
                if (giveMeABrake_player.chara == 3) {
                    SET_FACE(giveMeABrake_openFaceModel, obj->model[0], 0);
                }
                Hu3DModelAttrChange(obj->model[giveMeABrake_playerModel], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_DISPOFF, 0);
                giveMeABrake_playerModel = 10;
                Hu3DMotionCopy(obj->model[10], obj->model[2]);
                Hu3DMotionAttrChange(obj->model[giveMeABrake_playerModel], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (giveMeABrake_player.result > -2 || giveMeABrake_player.result == 0) {
                /* directions and lengths of the jump of Koopa Kid from each place of the wheel; 6 is the second jump from place 3 */
                f32 angles[7] = { -90.0f, -63.0f, -78.0f, -279.0f, -288.0f, -306.0f, -293.0f };
                f32 dist[7] = { 270.0f, 155.0f, 165.0f, 225.0f, 215.0f, 200.0f, 275.0f };
                f32 walkAngles[7] = { -0.0f, -102.0f, -78.0f, -293.0f, -270.0f, -270.0f, -293.0f };

                if (giveMeABrake_timer == 2) {
                    giveMeABrake_koopaKidX = -sindf(giveMeABrake_player.result * 60.0 - 9.0) * WHEEL_RADIUS;
                    giveMeABrake_koopaKidY = 135.0f;
                    giveMeABrake_koopaKidZ = cosdf(giveMeABrake_player.result * 60.0 - 9.0) * WHEEL_RADIUS;
                    giveMeABrake_koopaKidSpeed = 36.5f;
                    floor = 135.0f;
                    SET_KOOPA_KID_MOTION(14, 0, 5, 1);
                }
                if (giveMeABrake_timer == 10 && giveMeABrake_player.result != 0 && giveMeABrake_player.result != RESULT_NONE) {
                    HuAudFXPlay(0x12E);
                }
                if (giveMeABrake_timer == 1 && giveMeABrake_player.result == 0) {
                    HuAudFXPlay(0x13C);
                }
                if (giveMeABrake_timer >= 2 && giveMeABrake_timer <= 6) {
                    Hu3DModelRotSet(obj->model[11], 0.0f,
                                  (-giveMeABrake_player.result * 60.0 - 81.0) * (1.0 - (giveMeABrake_timer - 1.0) / 10.0) +
                                      angles[giveMeABrake_player.result] * ((giveMeABrake_timer - 1.0) / 10.0),
                                  0.0f);
                    floor = 135.0f;
                }
                if (giveMeABrake_timer == 7) {
                    Hu3DModelRotSet(obj->model[11], 0.0f, angles[giveMeABrake_player.result], 0.0f);
                    SET_KOOPA_KID_MOTION(15, 10, 8, 1);
                    floor = 135.0f;
                }
                if (giveMeABrake_timer >= 7 && giveMeABrake_timer <= 22) {
                    giveMeABrake_koopaKidSpeed -= 5.25;
                    giveMeABrake_koopaKidY += giveMeABrake_koopaKidSpeed;
                    Hu3DModelPosSet(obj->model[11],
                                  giveMeABrake_koopaKidX + sindf(angles[giveMeABrake_player.result]) * dist[giveMeABrake_player.result] *
                                                   ((giveMeABrake_timer - 7.0) / 15.0),
                                  giveMeABrake_koopaKidY,
                                  giveMeABrake_koopaKidZ + cosdf(angles[giveMeABrake_player.result]) * dist[giveMeABrake_player.result] *
                                                   ((giveMeABrake_timer - 7.0) / 15.0));
                    floor = giveMeABrake_koopaKidSpeed > 0.0 ? 135.0f : 0.0f;
                }
                if (giveMeABrake_timer == 20) {
                    SET_KOOPA_KID_MOTION(14, 0, 4, 1);
                }
                if (giveMeABrake_timer == 22) {
                    giveMeABrake_koopaKidX += sindf(angles[giveMeABrake_player.result]) * dist[giveMeABrake_player.result] * ((giveMeABrake_timer - 7.0) / 15.0);
                    giveMeABrake_koopaKidZ += cosdf(angles[giveMeABrake_player.result]) * dist[giveMeABrake_player.result] * ((giveMeABrake_timer - 7.0) / 15.0);
                }
                if (giveMeABrake_player.result == 3) {
                    /* one more jump */
                    if (giveMeABrake_timer >= 26 && giveMeABrake_timer <= 30) {
                        Hu3DModelRotSet(obj->model[11], 0.0f,
                                      angles[3] * (1.0 - (giveMeABrake_timer - 1.0 - 24.0) / 10.0) +
                                          angles[6] * ((giveMeABrake_timer - 1.0 - 24.0) / 10.0),
                                      0.0f);
                    }
                    if (giveMeABrake_timer == 31) {
                        giveMeABrake_koopaKidSpeed = 45.8125f;
                        Hu3DModelRotSet(obj->model[11], 0.0f, angles[6], 0.0f);
                        SET_KOOPA_KID_MOTION(15, 10, 8, 1);
                    }
                    if (giveMeABrake_timer >= 31 && giveMeABrake_timer <= 46) {
                        giveMeABrake_koopaKidSpeed -= 5.25;
                        giveMeABrake_koopaKidY += giveMeABrake_koopaKidSpeed;
                        Hu3DModelPosSet(obj->model[11],
                                      giveMeABrake_koopaKidX + sindf(angles[6]) * dist[6] * ((giveMeABrake_timer - 7.0 - 24.0) / 15.0),
                                      giveMeABrake_koopaKidY,
                                      giveMeABrake_koopaKidZ + cosdf(angles[6]) * dist[6] * ((giveMeABrake_timer - 7.0 - 24.0) / 15.0));
                    }
                    if (giveMeABrake_timer == 44) {
                        SET_KOOPA_KID_MOTION(14, 0, 4, 1);
                    }
                    if (giveMeABrake_timer == 46) {
                        giveMeABrake_koopaKidX += sindf(angles[6]) * dist[6] * ((giveMeABrake_timer - 7.0 - 24.0) / 15.0);
                        giveMeABrake_koopaKidZ += cosdf(angles[6]) * dist[6] * ((giveMeABrake_timer - 7.0 - 24.0) / 15.0);
                    }
                    if (giveMeABrake_timer == 48) {
                        giveMeABrake_koopaKidSpeed = 0.0f;
                        giveMeABrake_koopaKidY = 0.0f;
                        SET_KOOPA_KID_MOTION(13, 0, 10, 2);
                    }
                    if (giveMeABrake_timer >= 48) {
                        giveMeABrake_koopaKidSpeed += giveMeABrake_koopaKidSpeed < 18.0 ? 3.0 : 0.0;
                        giveMeABrake_koopaKidY += giveMeABrake_koopaKidSpeed;
                        Hu3DModelRotSet(obj->model[11], 0.0f,
                                      angles[6] * (1.0 - giveMeABrake_koopaKidSpeed / 18.0) + walkAngles[6] * (giveMeABrake_koopaKidSpeed / 18.0), 0.0f);
                        Hu3DModelPosSet(obj->model[11], sindf(walkAngles[6]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidX, 0.0f,
                                      cosdf(walkAngles[6]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidZ);
                    }
                } else if (giveMeABrake_player.result == 0) {
                    if (giveMeABrake_timer == 24) {
                        giveMeABrake_koopaKidSpeed = 0.0f;
                        giveMeABrake_koopaKidY = 0.0f;
                        SET_KOOPA_KID_MOTION(13, 0, 8, 2);
                    }
                    if (giveMeABrake_timer >= 24) {
                        if (giveMeABrake_koopaKidSpeed == 16.0) {
                            SET_KOOPA_KID_MOTION(12, 0, 8, 2);
                        }
                        giveMeABrake_koopaKidSpeed += giveMeABrake_koopaKidSpeed < 18.0 ? 2.0 : 0.0;
                        Hu3DModelRotSet(obj->model[11], 0.0f,
                                      angles[giveMeABrake_player.result] * (1.0 - giveMeABrake_koopaKidSpeed / 18.0) +
                                          walkAngles[giveMeABrake_player.result] * (giveMeABrake_koopaKidSpeed / 18.0),
                                      0.0f);
                        Hu3DModelPosSet(obj->model[11], sindf(walkAngles[giveMeABrake_player.result]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidX, 0.0f,
                                      cosdf(walkAngles[giveMeABrake_player.result]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidZ);
                    }
                } else {
                    if (giveMeABrake_timer == 24) {
                        giveMeABrake_koopaKidSpeed = 0.0f;
                        giveMeABrake_koopaKidY = 0.0f;
                        SET_KOOPA_KID_MOTION(13, 0, 10, 2);
                    }
                    if (giveMeABrake_timer >= 24) {
                        giveMeABrake_koopaKidSpeed += giveMeABrake_koopaKidSpeed < 18.0 ? 3.0 : 0.0;
                        giveMeABrake_koopaKidY += giveMeABrake_koopaKidSpeed;
                        Hu3DModelRotSet(obj->model[11], 0.0f,
                                      angles[giveMeABrake_player.result] * (1.0 - giveMeABrake_koopaKidSpeed / 18.0) +
                                          walkAngles[giveMeABrake_player.result] * (giveMeABrake_koopaKidSpeed / 18.0),
                                      0.0f);
                        Hu3DModelPosSet(obj->model[11], sindf(walkAngles[giveMeABrake_player.result]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidX, 0.0f,
                                      cosdf(walkAngles[giveMeABrake_player.result]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidZ);
                    }
                }
            }
            if (giveMeABrake_timer == 10 && giveMeABrake_player.result > 0) {
                giveMeABrake_itemTimer = 1;
            }
            break;
        case PHASE_NO_ITEM:
            if (giveMeABrake_timer == 15 && giveMeABrake_player.result == 0) {
                SET_KOOPA_KID_MOTION(14, 0, 8, 2);
            }
            if (giveMeABrake_timer == 1) {
                Hu3DMotionCopy(obj->model[giveMeABrake_playerModel], obj->model[3]);
            }
            {
                s32 delay[6] = { 7, 1, 1, 1, 26, 8 }; // Unused in the game: the table is filled in, but never read
                s32 face[6] = { 2, 8, 2, 2, 5, 2 };

                if (CharVoiceDecode(VOICE(0x57), NULL) / 2 + 1 == giveMeABrake_timer)
                    SET_FACE(giveMeABrake_endFaceModel, obj->model[giveMeABrake_playerModel], face[giveMeABrake_player.chara]);
            }
            if (giveMeABrake_timer == 1)
                CharVoicePlay(VOICE(0x57));
            break;
        case PHASE_BOWSER_BOMB:
            if (giveMeABrake_timer == 1) {
                Hu3DMotionCopy(obj->model[giveMeABrake_playerModel], obj->model[4]);
            }
            {
                s32 delay[6] = { 18, 1, 1, 1, 1, 1 }; // Unused in the game: the table is filled in, but never read
                s32 face[6] = { 8, 5, 5, 2, 5, 5 };

                if (CharVoiceDecode(VOICE(0x56), NULL) / 2 + 1 == giveMeABrake_timer)
                    SET_FACE(giveMeABrake_endFaceModel, obj->model[giveMeABrake_playerModel], face[giveMeABrake_player.chara]);
            }
            if (giveMeABrake_timer == 1)
                CharVoicePlay(VOICE(0x56));
            break;
        case PHASE_ITEM:
            if (giveMeABrake_timer == 1) {
                Hu3DMotionCopy(obj->model[giveMeABrake_playerModel], obj->model[5]);
            }
            {
                s32 delay[6] = { 58, 36, 255, 45, 19, 255 }; // Unused in the game: the table is filled in, but never read
                s32 length[6] = { 60, 32, 57, 45, 19, 54 }; // Unused in the game: the table is filled in, but never read

                if (CharVoiceDecode(VOICE(0x54), NULL) / 2 + 1 + (giveMeABrake_player.chara == 0 ? 7 : 0) == giveMeABrake_timer)
                    SET_FACE(giveMeABrake_endFaceModel, obj->model[giveMeABrake_playerModel], 1);
                if (giveMeABrake_timer == (giveMeABrake_player.chara == 0 ? 8 : 1))
                    CharVoicePlay(VOICE(0x54));
            }
            break;
    }
    Hu3DModelRotSet(obj->model[6], 0.0f, -giveMeABrake_wheelAngle + 29.0, 0.0f);
    Hu3DModelRotSet(obj->model[7], 0.0f, -giveMeABrake_wheelAngle + 29.0, 0.0f);
    giveMeABrake_wheelMotionTime -= (s32)(giveMeABrake_wheelMotionTime / 15.0) * 15.0;
    if (giveMeABrake_wheelMotionTime < 0.0) {
        giveMeABrake_wheelMotionTime = 0.0f;
    }
    Hu3DMotionTimeSet(obj->model[6], giveMeABrake_wheelMotionTime);
    if ((giveMeABrake_phase != PHASE_OPENING || giveMeABrake_timer >= 45) && !IS_ITEM_SHOWN()) {
        /* Koopa Kid stands on the wheel */
        Hu3DModelPosSet(obj->model[11], -sindf(giveMeABrake_wheelAngle - 9.0) * WHEEL_RADIUS, KOOPA_KID_HEIGHT,
                      cosdf(giveMeABrake_wheelAngle - 9.0) * WHEEL_RADIUS);
        Hu3DModelRotSet(obj->model[11], 0.0f, -giveMeABrake_wheelAngle - 81.0, 0.0f);
    } else if (giveMeABrake_phase == PHASE_NO_ITEM || giveMeABrake_phase == PHASE_ITEM || giveMeABrake_phase == PHASE_BOWSER_BOMB ||
               giveMeABrake_phase == PHASE_CLOSING) {
        f32 angles[7] = { -90.0f, -63.0f, -78.0f, -279.0f, -288.0f, -306.0f, -293.0f };
        f32 walkAngles[7] = { 0.0f, -102.0f, -78.0f, -293.0f, -270.0f, -270.0f, -293.0f };

        giveMeABrake_koopaKidSpeed += giveMeABrake_koopaKidSpeed < 18.0 ? 3.0 : 0.0;
        giveMeABrake_koopaKidY += giveMeABrake_koopaKidSpeed * (giveMeABrake_player.result == 0 ? 0.0f : 1.0f);
        Hu3DModelRotSet(obj->model[11], 0.0f,
                      angles[giveMeABrake_player.result == 3 ? 6 : giveMeABrake_player.result] * (1.0 - giveMeABrake_koopaKidSpeed / 18.0) +
                          walkAngles[giveMeABrake_player.result == 3 ? 6 : giveMeABrake_player.result] * (giveMeABrake_koopaKidSpeed / 18.0),
                      0.0f);
        Hu3DModelPosSet(obj->model[11],
                      sindf(walkAngles[giveMeABrake_player.result == 3 ? 6 : giveMeABrake_player.result]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidX, 0.0f,
                      cosdf(walkAngles[giveMeABrake_player.result == 3 ? 6 : giveMeABrake_player.result]) * giveMeABrake_koopaKidY + giveMeABrake_koopaKidZ);
    }
    if (giveMeABrake_itemTimer == 0) {
        s16 i;

        for (i = 0; i < ITEM_NUM; i++) {
            SprPos3DSet(giveMeABrake_itemSprites[i], 0, 0, -sindf(giveMeABrake_wheelAngle - 0.0 + (4 - i) * 60.0 + 60.0) * WHEEL_RADIUS, 105.0f,
                        cosdf(giveMeABrake_wheelAngle - 0.0 + (4 - i) * 60.0 + 60.0) * WHEEL_RADIUS);
        }
    } else if (giveMeABrake_itemTimer <= 30) {
        /* the item flies from the wheel to the front */
        f32 rate = giveMeABrake_itemTimer / 30.0f;
        f64 rest = 1.0 - rate;
        f64 end = 0.0 * rate * rate * rate;
        f32 x = 0.0f;
        f32 y = CURVE(105.0, 550.0, 680.0, 400.0);
        f32 z = CURVE_START(350.0, 250.0, 100.0) + end;

        if (giveMeABrake_itemTimer == 1) {
            s16 group[SPRITE_NUM];
            s16 i;

            for (i = 0; i < ITEM_NUM; i++) {
                SprPrioSet(giveMeABrake_itemSprites[i], 0, 1);
            }
            for (i = 0; i < TRAIL_NUM; i++) {
                group[i + ITEM_NUM] = espFileLoad(giveMeABrake_itemFiles[giveMeABrake_items[giveMeABrake_player.result - 1]]);
                giveMeABrake_itemSprites[i + ITEM_NUM] = SprCreate(1, 0);
                SprAnimSet(giveMeABrake_itemSprites[i + ITEM_NUM], 0, group[i + ITEM_NUM], 0);
                SprAttrReset(giveMeABrake_itemSprites[i + ITEM_NUM], 0, 0xFFFF);
                SprAttrSet(giveMeABrake_itemSprites[i + ITEM_NUM], 0, 0x4001828);
                SprPrioSet(giveMeABrake_itemSprites[i + ITEM_NUM], 0, i + 0x1002);
            }
            giveMeABrake_trailX[0] = giveMeABrake_trailX[1] = giveMeABrake_trailX[2] = x;
            giveMeABrake_trailY[0] = giveMeABrake_trailY[1] = giveMeABrake_trailY[2] = y;
            giveMeABrake_trailZ[0] = giveMeABrake_trailZ[1] = giveMeABrake_trailZ[2] = z;
        }
        SprPos3DSet(giveMeABrake_itemSprites[giveMeABrake_player.result - 1], 0, 0, x, y, z);
        SprPos3DSet(giveMeABrake_itemSprites[5], 0, 0, giveMeABrake_trailX[0], giveMeABrake_trailY[0], giveMeABrake_trailZ[0]);
        SprPos3DSet(giveMeABrake_itemSprites[6], 0, 0, giveMeABrake_trailX[1], giveMeABrake_trailY[1], giveMeABrake_trailZ[1]);
        SprPos3DSet(giveMeABrake_itemSprites[7], 0, 0, giveMeABrake_trailX[2], giveMeABrake_trailY[2], giveMeABrake_trailZ[2]);
        HuSprColorAlphaSet(giveMeABrake_itemSprites[5], 0, 255, 255, 255, TRAIL_ALPHA(192));
        HuSprColorAlphaSet(giveMeABrake_itemSprites[6], 0, 255, 255, 255, TRAIL_ALPHA(128));
        HuSprColorAlphaSet(giveMeABrake_itemSprites[7], 0, 255, 255, 255, TRAIL_ALPHA(64));
        giveMeABrake_trailX[2] = giveMeABrake_trailX[1];
        giveMeABrake_trailX[1] = giveMeABrake_trailX[0];
        giveMeABrake_trailX[0] = x;
        giveMeABrake_trailY[2] = giveMeABrake_trailY[1];
        giveMeABrake_trailY[1] = giveMeABrake_trailY[0];
        giveMeABrake_trailY[0] = y;
        giveMeABrake_trailZ[2] = giveMeABrake_trailZ[1];
        giveMeABrake_trailZ[1] = giveMeABrake_trailZ[0];
        giveMeABrake_trailZ[0] = z;
        if (giveMeABrake_itemTimer % 3 == 1) {
            Hu3DModelAttrChange(giveMeABrake_starObj->model[giveMeABrake_starNo], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionTimeSet(giveMeABrake_starObj->model[giveMeABrake_starNo], 27.0f);
            giveMeABrake_ModelColorTimeSet(giveMeABrake_starObj->model[giveMeABrake_starNo], 27);
            if (giveMeABrake_starNo == 0) {
                omSetTra(giveMeABrake_starObj, x - 18.0, y - 30.0, z - 30.0);
            } else {
                Hu3DModelPosSet(giveMeABrake_starObj->model[giveMeABrake_starNo], x - 15.0, y - 30.0, z - 30.0);
            }
            giveMeABrake_starNo++;
            giveMeABrake_starNo %= 10;
        }
        giveMeABrake_itemTimer++;
    } else {
        /* the item floats up and down */
        f32 x = 0.0f;
        f32 y = sindf(giveMeABrake_itemTimer % 60 * 6.0 + 0.0) * (giveMeABrake_itemTimer < 90 ? (1.0 - giveMeABrake_itemTimer / 90.0f) * 70.0 + 40.0 : 40.0) + 400.0;
        f32 z = 0.0f;

        if (giveMeABrake_itemTimer == 31) {
            SprAttrSet(giveMeABrake_itemSprites[5], 0, 0x4009828);
            SprAttrSet(giveMeABrake_itemSprites[6], 0, 0x4009828);
            SprAttrSet(giveMeABrake_itemSprites[7], 0, 0x4009828);
        }
        SprPos3DSet(giveMeABrake_itemSprites[giveMeABrake_player.result - 1], 0, 0, x, y, z);
        if (giveMeABrake_itemTimer % 10 == 1) {
            Hu3DModelAttrChange(giveMeABrake_starObj->model[giveMeABrake_starNo], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionTimeSet(giveMeABrake_starObj->model[giveMeABrake_starNo], 27.0f);
            giveMeABrake_ModelColorTimeSet(giveMeABrake_starObj->model[giveMeABrake_starNo], 27);
            if (giveMeABrake_starNo == 0) {
                omSetTra(giveMeABrake_starObj, x - 18.0, y - 30.0, z - 30.0);
            } else {
                Hu3DModelPosSet(giveMeABrake_starObj->model[giveMeABrake_starNo], x - 15.0, y - 30.0, z - 30.0);
            }
            giveMeABrake_starNo++;
            giveMeABrake_starNo %= 8;
        }
        giveMeABrake_itemTimer++;
    }
    // The ROM still has the text of this debug output, but no code for it.
    if (0) {
        osSyncPrintf("px=%f py=%f pz=%f\n", HmfModelData[obj->model[11]].pos.x, HmfModelData[obj->model[11]].pos.y,
                     HmfModelData[obj->model[11]].pos.z);
    }
    /* the shadow of Koopa Kid */
    Hu3DModelPosSet(obj->model[16], HmfModelData[obj->model[11]].pos.x, floor >= 100.0 ? 140.0f : 0.0f,
                  HmfModelData[obj->model[11]].pos.z);
    height = HmfModelData[obj->model[11]].pos.y - (floor > 100.0 ? KOOPA_KID_HEIGHT : 0.0);
    height = height > 80.0 ? 0.0f : height >= 0.0 ? 1.0 - height / 80.0 * (height / 80.0) : 1.0f;
    Hu3DModelTPLvlSet(obj->model[16], height * 255.0);
    if (giveMeABrake_phase >= PHASE_ANNOUNCE && floor < 100.0) {
        height *= 1.1;
    } else if (giveMeABrake_phase >= PHASE_OPENING && HmfModelData[obj->model[11]].pos.y != 0.0 &&
               HmfModelData[obj->model[11]].pos.y != KOOPA_KID_HEIGHT) {
        height *= 0.85;
    }
    Hu3DModelScaleSet(obj->model[16], height, height, height);
}

// Sets the time of the color animation of a model.
void giveMeABrake_ModelColorTimeSet(s16 model, s32 value) {
    HmfModel *m = &HmfModelData[model];

    m->hmf->colorMotion->time = (s16)value;
}

// Draws a picture over the whole screen in its normal size.
void giveMeABrake_ScreenDrawFull(s16 sprite) {
    giveMeABrake_ScreenDraw(sprite, 0.0f, 0.0f, 1.0f);
}

/* draws a picture of the size of the screen */
void giveMeABrake_ScreenDraw(s16 sprite, f32 x, f32 y, f32 scale) {
    HuSprite *spr;
    HuSprBitmap *frame;
    s16 row;
    s16 col;

    if (scale < 1.0f) {
        scale = 1.0f;
    }
    spr = HuSprGet(espData[sprite].sprGrp, 0);
    frame = &spr->res->images[spr->imageNo];
    gSPDisplayList(gMainGfxPos++, giveMeABrake_spriteSetupDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    for (row = 0; row < 240; row += TILE_SIZE) {
        for (col = 0; col < 320; col += TILE_SIZE) {
            f32 left = (col - 160) * scale + 160.0f + x;
            f32 right = (col + TILE_LAST - 160) * scale + 160.0f + x;
            f32 top = (row - 120) * scale + 120.0f + y;
            f32 bottom = (row + TILE_LAST - 120) * scale + 120.0f + y;

            gDPLoadTextureTile(gMainGfxPos++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, col, row, col + TILE_LAST,
                               row + TILE_LAST, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                               G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, RECT_POS(left), RECT_POS(top), RECT_POS(right), RECT_POS(bottom),
                                    G_TX_RENDERTILE, col << 5, row << 5,
                                    RECT_STEP(left, right),
                                    RECT_STEP(top, bottom));
        }
    }
}

// Sets the camera.
void giveMeABrake_CameraSet(omObjData *obj) {
    Vec pos;
    Vec at;
    Vec up;

    pos.x = 0.0f;
    pos.y = 10173.787f;
    pos.z = 10896.917f;
    at.x = 0.0f;
    at.y = 8200.832f;
    at.z = 8764.1875f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = pos.x;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = omOutViewDist;
    omOutViewDataSingle.dist = omOutViewBack;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

