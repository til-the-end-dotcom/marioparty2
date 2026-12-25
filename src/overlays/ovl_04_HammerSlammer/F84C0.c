/*
 * Hammer Slammer, an item minigame for one player.
 *
 * The player raises a hammer by pressing A repeatedly and drops it with B on the pad of a tower. The power
 * at that moment decides how high the puck ("shuttle" in the text of the game) rises and at which picture
 * of the tower it stops: Koopa Kid ("Baby Bowser") at the bottom or one of five items. With too much power
 * it bounces off the spring at the top and falls to one of the lowest places. A weak stroke doesn't reach
 * the tower at all.
 *
 * The game is one state machine (PHASE_... in hammerSlammer_phase): opening, charging, swing, rise,
 * fall, announcement, the scene with the item, and closing.
 */
#include "common.h"
#include "enums.h"
#include "game/mgplayer.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/sprite.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define PLACE_NUM 6 // pictures on the tower: Koopa Kid at place 0 and five items
#define SPRITE_NUM 11 // pictures of the ten items and of Koopa Kid
#define ITEM_KOOPA_KID 10
#define DUST_NUM 7
#define RESULT_NONE -1
/* power with which the puck bounces off the spring at the top */
#define POWER_BOUNCE 33
/* 0 to 99 */
#define RAND_PERCENT() ((u8)(rand8() % 100))
/* the item of the result is shown */
#define IS_ITEM_SHOWN()                                                                                      \
    ((hammerSlammer_phase == PHASE_ANNOUNCE || hammerSlammer_phase == PHASE_NO_ITEM) || hammerSlammer_phase == PHASE_ITEM || hammerSlammer_phase == PHASE_BOWSER_BOMB || \
     hammerSlammer_phase == PHASE_CLOSING)
/* the palette and the picture of an item, 32 x 32 */
#define LOAD_ITEM(sprite, frame)                                                                                 \
    gSPDisplayList(gMainGfxPos++, hammerSlammer_spriteSetupDl);                                                                    \
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);                                                                 \
    gDPLoadTLUT_pal256(gMainGfxPos++, (sprite)->res->palette);                                                   \
    gDPLoadTextureBlock(gMainGfxPos++, (frame)->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, \
                        G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD)
#define DRAW_ITEM(x, y)                                                                                          \
    gSPScisTextureRectangle(gMainGfxPos++, (s32)((x) * 4.0), (s32)((y) * 4.0), (s32)(((x) + 32.0) * 4.0),         \
                            (s32)(((y) + 32.0) * 4.0), 0, 0, 0, 1024, 1024)
/* points between which an item flies from its place to the player */
#define SET_ITEM_CURVE(x1, y1, x2, y2)                                                                           \
    if (hammerSlammer_player.result % 2 != 0) {                                                                              \
        x1 = hammerSlammer_itemX[hammerSlammer_player.result] * 0.5 - (hammerSlammer_player.result == 3 ? 62.5 : 50.0);                       \
        y1 = hammerSlammer_itemY[hammerSlammer_player.result] * 0.5 + (hammerSlammer_player.result == 3 ? 142.5 : 155.0);                     \
        x2 = hammerSlammer_itemX[6] + 5.0;                                                                                \
        y2 = hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 65.0 : 70.0);                                              \
    } else {                                                                                                     \
        x1 = hammerSlammer_itemX[hammerSlammer_player.result] * 0.5 + 200.0;                                                        \
        y1 = hammerSlammer_itemY[hammerSlammer_player.result] * 0.5 + 60.0;                                                         \
        x2 = hammerSlammer_itemX[6];                                                                                      \
        y2 = hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 45.0 : 50.0);                                              \
    }
/* slower at the end */
#define EASE(rate) ((1.0 - (1.0 - (rate)) * (1.0 - (rate)) + (rate)) * 0.5)
/* the player goes over to the motion of another model */
#define SET_MOTION(no, frames, attr) \
    Hu3DMotionShiftSet(obj->model[hammerSlammer_playerModel], Hu3DModelMotionGet(obj->model[no]), 0, frames, attr)
/* gives the player another face */
#define SET_FACE(face, model, no)                                                                                    \
    (face = HuCharTexAnimLoad(model, 2, hammerSlammer_player.chara,                                                                \
                          HuCharFaceDataNo2Get(hammerSlammer_player.chara, 2, no) | CharFileNoTbl[hammerSlammer_player.chara].motionDir),                 \
     HuCharTexAnimStart(model, 2, hammerSlammer_player.chara, face))
#define VOICE(no) (hammerSlammer_voiceDirs[hammerSlammer_player.chara] << 16 | (no))

/* hammerSlammer_phase: steps of the minigame */
enum {
    PHASE_OPENING,
    PHASE_CHARGE, /* the player raises the hammer */
    PHASE_SWING,
    PHASE_RISE,
    PHASE_FALL,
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
    /* 0x04 */ s16 target; /* power at which a computer player swings */
    /* 0x06 */ s16 wait;
    /* 0x08 */ s8 hitFrame;
    /* 0x09 */ s8 result; /* place at which the puck stops, 0 is Koopa Kid; RESULT_NONE if it doesn't reach the tower */
    /* 0x0C */ f32 y; /* of the puck */
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 power[6]; /* now and in the last two frames, the rest is not used */
} Player; // sizeof 0x2C

extern f32 hammerSlammer_itemX[7]; // x of the pictures on the tower, the last one is the place above the player
extern f32 hammerSlammer_itemY[7]; // y of the pictures on the tower, the last one is the place above the player
extern f32 hammerSlammer_playerX[]; // x where each character stands
extern f32 hammerSlammer_playerY[]; // y where each character stands
extern f32 hammerSlammer_itemEndX[]; // x offset of the item above the player for each character
extern s32 hammerSlammer_voiceDirs[]; // sound group of each character
extern s32 hammerSlammer_itemFiles[]; // picture of each item, the last one is Koopa Kid
extern Gfx hammerSlammer_spriteSetupDl[]; // display list with the settings for the pictures
extern Player hammerSlammer_player; // the player, the strength and the result
extern omObjData *hammerSlammer_playerObj; // object of the player
extern s16 hammerSlammer_phase; // phase of the game (PHASE_...)
extern f32 hammerSlammer_bobHeight; // height of the item's bobbing
extern f32 hammerSlammer_dustY[]; // y of the dust along the tower
extern f32 hammerSlammer_itemTrailY[]; // last y of the item, for its trail
extern omObjData *hammerSlammer_starObj; // object of the stars
extern u32 hammerSlammer_timer; // frames in the current phase
extern u8 hammerSlammer_comResult; // place at which the puck of a computer player stops after the spring, plus 1; 0 random
extern u16 hammerSlammer_isEnding; // the game is over and the overlay is left
extern f32 hammerSlammer_itemTrailX[]; // last x of the item, for its trail
extern f32 hammerSlammer_dustTimers[]; // frames left of the dust
extern s32 hammerSlammer_playerModel; // number of the player's model that is shown
extern u8 hammerSlammer_exitTimer; // frames since the game was stopped early
extern s8 hammerSlammer_shakeTimer; // strength of the shaking screen, falls to 0
extern s16 hammerSlammer_itemTimer; // frames until the item reaches the player, then its bobbing
extern s16 hammerSlammer_itemSprites[]; // sprites of the items
extern f32 hammerSlammer_springY; // height of the spring at the top, 285 at rest
extern f32 hammerSlammer_shakeY; // offset of the shaking screen
extern s32 hammerSlammer_frameCount; // frames since the start
extern f32 hammerSlammer_dustSpeeds[]; // speed of the dust
extern s32 hammerSlammer_faceModel; // model with the faces of the player
extern s32 hammerSlammer_swingFaceModel; // model with the faces of the player with the hammer
extern s32 hammerSlammer_endFaceModel; // model with the faces of the player at the end
extern u8 hammerSlammer_springTimer; // frames that the spring shakes after a hit, 0 none
extern s8 hammerSlammer_shakeSign; // direction of the shaking screen, changes every frame
extern s32 hammerSlammer_koopaKidTimer; // frames since Koopa Kid has landed next to the player, 0 none
extern u32 hammerSlammer_starTimer; // timer of the stars around the item
extern f32 hammerSlammer_springSpeed; // speed of the spring after a hit
extern s32 hammerSlammer_items[]; // item for each place of the tower
const s16 hammerSlammer_startText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 }; // "START"

s32 CharVoiceDecode(u32 code, void *out); // returns s16, but this file was compiled without the prototype
void hammerSlammer_Init(omObjData *obj);
void hammerSlammer_SpriteCreate(omObjData *obj);
void hammerSlammer_ScreenShake(omObjData *obj);
void hammerSlammer_PlayerInit(omObjData *obj);
void hammerSlammer_StarInit(omObjData *obj);
void hammerSlammer_PlayerMain(omObjData *obj);
void hammerSlammer_ItemDraw(Gfx **gfx, s32 unused1, s32 unused2);
void hammerSlammer_ItemPictureDraw(Gfx **gfx, s32 unused1, s32 unused2);
void hammerSlammer_Main(omObjData *obj);
void hammerSlammer_ModelColorTimeSet(s16 model, s32 value);

// Starts the minigame and adds its objects.
void hammerSlammer_OvlEntry(void) {
    u8 camera;

    HmfSprInit(32);
    omInitObjMan(128, 10);
    omSysObjInit();
    Hu3DBackClearSet(0);
    MBBackHvqDataInit();
    MBBackChange(61);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 15.0f, 2000.0f, 8000.0f);
    HmfLightMaxSet(1);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 144, 144, 144);
    HmfLightDirSet(1, 0.0f, 65.0f, 90.0f);
    HmfLightColorSet(1, 255, 255, 255);
    omAddObj(0, 0, 0, -1, hammerSlammer_Init);
    omSetStatBit(omAddObj(8, 0, 0, -1, hammerSlammer_SpriteCreate), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    hammerSlammer_playerObj = omAddObj(3, 33, 33, -1, hammerSlammer_PlayerInit);
    hammerSlammer_starObj = omAddObj(3, 8, 8, -1, hammerSlammer_StarInit);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    GMesPreload(hammerSlammer_startText, 1);
    InitFadeIn(0, 16);
}

// Loads the stage and the models.
void hammerSlammer_Init(omObjData *obj) {
    s32 i;

    hammerSlammer_isEnding = 0;
    hammerSlammer_phase = PHASE_OPENING;
    hammerSlammer_timer = 0;
    hammerSlammer_frameCount = 0;
    hammerSlammer_itemTimer = 0;
    hammerSlammer_koopaKidTimer = 0;
    hammerSlammer_starTimer = 0;
    hammerSlammer_shakeTimer = 0;
    hammerSlammer_shakeSign = 1;
    hammerSlammer_items[0] = ITEM_KOOPA_KID;
    hammerSlammer_springTimer = 0;
    hammerSlammer_bobHeight = 24.0f;
    hammerSlammer_comResult = 0;
    hammerSlammer_exitTimer = 0;
    for (i = 0; i < PLACE_NUM - 1; i++) {
        hammerSlammer_items[i + 1] = mgItemTbl[i];
    }
    bzero(&hammerSlammer_player, sizeof(hammerSlammer_player));
    bzero(hammerSlammer_dustY, DUST_NUM * sizeof(f32));
    bzero(hammerSlammer_dustSpeeds, DUST_NUM * sizeof(f32));
    bzero(hammerSlammer_dustTimers, DUST_NUM * sizeof(f32));
    bzero(hammerSlammer_itemTrailX, 4 * sizeof(f32));
    bzero(hammerSlammer_itemTrailY, 4 * sizeof(f32));
    hammerSlammer_springY = 285.0f;
    hammerSlammer_springSpeed = 0.0f;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            hammerSlammer_player.no = i;
            hammerSlammer_player.port = gPlayers[i].port;
            hammerSlammer_player.chara = gPlayers[i].character;
            break;
        }
    }
    hammerSlammer_player.level = (gPlayers[hammerSlammer_player.no].flags & PLAYER_IS_CPU) ? gPlayers[hammerSlammer_player.no].cpu_difficulty : -1;
    if (hammerSlammer_player.level != -1) {
        s16 failRate[4] = { 30, 20, 10, 5 };

        if (RAND_PERCENT() < failRate[hammerSlammer_player.level]) {
            hammerSlammer_player.target = POWER_BOUNCE;
            hammerSlammer_comResult = 1;
        } else {
            f32 power[8] = { 0.0625f, 5.0f, 11.0f, 17.0f, 22.0f, 27.0f, 30.0f, 255.0f };
            f32 speed[8] = { 10.0f, 18.5f, 22.0f, 25.5f, 28.0f, 30.5f, 32.5f, 42.0f }; // Unused in the game: the table is filled in, but never read
            s16 rate = RAND_PERCENT();

            for (i = 0; i < PLACE_NUM - 1; i++) {
                if (rate < mgItemOddsTbl[i]) {
                    if ((i == 0 && (u8)(rand8() % 10) < 7) || (i == 1 && (u8)(rand8() % 10) < 3)) {
                        hammerSlammer_player.target = POWER_BOUNCE;
                        hammerSlammer_comResult = i + 2;
                    } else {
                        hammerSlammer_player.target = (power[i + 1] + power[i + 2]) / 2.0 + 1.0;
                    }
                    break;
                }
                rate -= mgItemOddsTbl[i];
            }
            if (i == PLACE_NUM - 1) {
                hammerSlammer_player.target = POWER_BOUNCE;
            }
        }
    }
    hammerSlammer_itemX[6] += hammerSlammer_itemEndX[hammerSlammer_player.chara];
    Center.x = -11.0f;
    Center.y = 230.0f;
    Center.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2140.0f;
    Hu3DHookFuncCreate(0, hammerSlammer_ItemDraw, 0);
    obj->func = hammerSlammer_Main;
}

// The rules: start, time limit, result and end.
void hammerSlammer_Main(omObjData *obj) {
    hammerSlammer_frameCount++;
    switch (hammerSlammer_phase) {
        case PHASE_OPENING:
            if (hammerSlammer_timer == 0 && hammerSlammer_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x28);
            }
            if (hammerSlammer_timer == 60) {
                GMesCreate(GMES_MES_START_A);
            }
            if (hammerSlammer_timer == 135) {
                GMesCreate(GMES_MES_TIMER, 10, 160, 32);
            }
            if (hammerSlammer_timer != 150) {
                break;
            }
            hammerSlammer_phase = PHASE_CHARGE;
            hammerSlammer_timer = 0;
            /* fallthrough */
        case PHASE_CHARGE:
            if (hammerSlammer_timer % 30 == 0 && hammerSlammer_timer != 0) {
                GMesTimerValueSet(10 - hammerSlammer_timer / 30);
            }
            break;
        case PHASE_RISE:
            if (hammerSlammer_timer == 0) {
                GMesTimerEnd();
            }
            break;
        case PHASE_ANNOUNCE:
            if (hammerSlammer_timer == 0) {
                HuAudSeqFadeOut(100);
                GMesCreate(GMES_MES_FINISH_A);
            }
            if (hammerSlammer_timer == 41) {
                if (hammerSlammer_player.result == 0 || hammerSlammer_player.result == RESULT_NONE) {
                    hammerSlammer_phase = PHASE_NO_ITEM;
                } else if (hammerSlammer_items[hammerSlammer_player.result] == ITEM_BOWSER_BOMB) {
                    hammerSlammer_phase = PHASE_BOWSER_BOMB;
                } else {
                    hammerSlammer_phase = PHASE_ITEM;
                }
                hammerSlammer_timer = 0;
                if (hammerSlammer_phase != PHASE_NO_ITEM) {
                    gPlayers[hammerSlammer_player.no].coins_mg_bonus = hammerSlammer_items[hammerSlammer_player.result];
                } else {
                    gPlayers[hammerSlammer_player.no].coins_mg_bonus = -1;
                }
                if (_CheckFlag(FLAG_COASTER)) {
                    hammerSlammer_phase = PHASE_CLOSING;
                }
            }
            break;
        case PHASE_NO_ITEM:
            if (hammerSlammer_timer == 1) {
                GMesCreate(GMES_MES_GAME_OVER);
            }
            if (hammerSlammer_timer == 1 && hammerSlammer_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x56);
                HuAudSeqMasterVolSet(127);
            }
            if (hammerSlammer_timer == 133) {
                hammerSlammer_phase = PHASE_CLOSING;
                hammerSlammer_timer = 0;
            }
            break;
        case PHASE_BOWSER_BOMB:
            if (hammerSlammer_timer == 1) {
                GMesCreate(GMES_MES_GOT_ITEM_B);
            }
            if (hammerSlammer_timer == 1 && hammerSlammer_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x54);
                HuAudSeqMasterVolSet(127);
            }
            if (hammerSlammer_timer == 144) {
                hammerSlammer_phase = PHASE_CLOSING;
                hammerSlammer_timer = 0;
            }
            break;
        case PHASE_ITEM:
            if (hammerSlammer_timer == 1) {
                GMesCreate(GMES_MES_GOT_ITEM_A);
            }
            if (hammerSlammer_timer == 1 && hammerSlammer_isEnding == 0 && omSysExitReq == 0) {
                PlayMusic(0x53);
                HuAudSeqMasterVolSet(127);
            }
            if (hammerSlammer_timer == 135) {
                hammerSlammer_phase = PHASE_CLOSING;
                hammerSlammer_timer = 0;
            }
            break;
        case PHASE_CLOSING:
            if (hammerSlammer_timer == 1) {
                InitFadeOut(0, 20);
            } else if (hammerSlammer_timer > 24) {
                hammerSlammer_isEnding = 1;
            }
            break;
    }
    hammerSlammer_timer++;
    if (hammerSlammer_isEnding != 0 || omSysExitReq != 0) {
        if (omSysExitReq != 0) {
            if (hammerSlammer_exitTimer == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            hammerSlammer_exitTimer++;
            if (hammerSlammer_exitTimer < 25) {
                return;
            }
        }
        HuAudSeqFadeOut(40);
        MBBackKill();
        MBBackClose();
        omOvlReturnEx(1);
    }
}

// Loads the pictures of the items.
void hammerSlammer_SpriteCreate(omObjData *obj) {
    s16 group[SPRITE_NUM];
    s16 i;

    for (i = 0; i < SPRITE_NUM; i++) {
        group[i] = espFileLoad(hammerSlammer_itemFiles[i]);
        hammerSlammer_itemSprites[i] = InitEspriteSlot(group[i], 0, 0);
        espDispOff(hammerSlammer_itemSprites[i]);
    }
    obj->func = hammerSlammer_ScreenShake;
}

/* shakes the picture */
void hammerSlammer_ScreenShake(omObjData *obj) {
    MBCameraOffsetSet(0, -hammerSlammer_shakeSign * hammerSlammer_shakeTimer);
    hammerSlammer_shakeY = (f32)hammerSlammer_shakeSign * (f32)hammerSlammer_shakeTimer;
    Center.y = hammerSlammer_shakeSign * hammerSlammer_shakeTimer * 2.34375 + 230.0;
    hammerSlammer_shakeSign = -hammerSlammer_shakeSign;
    hammerSlammer_shakeTimer -= hammerSlammer_shakeSign == 1 && hammerSlammer_shakeTimer > 0;
}

// Loads the model and motions of the player.
void hammerSlammer_PlayerInit(omObjData *obj) {
    s32 files[10][6] = {
        { 0xD1, 0xD1, 0xD1, 0xD1, 0xD1, 0xD1 }, { 0x71, 0x71, 0x71, 0x71, 0x71, 0x71 },
        { 0x72, 0x72, 0x72, 0x72, 0x72, 0x72 }, { 0x73, 0x73, 0x73, 0x73, 0x73, 0x73 },
        { 0x19, 0x19, 0x19, 0x19, 0x19, 0x19 }, { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
        { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, { 0x57, 0x57, 0x57, 0x57, 0x57, 0x57 },
        { 0x56, 0x56, 0x56, 0x56, 0x56, 0x56 }, { 0x54, 0x54, 0x54, 0x54, 0x54, 0x54 },
    };
    MgPlayerData *data;
    u8 chara;
    s32 dir;
    s16 i;

    OBJ_WORK_ALLOC(obj, MgPlayerData);
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    chara = gPlayers[hammerSlammer_player.no].character;
    dir = CharFileNoTbl[chara].motionDir;
    obj->model[0] = ModelRead3(dir | files[0][chara], 0x4A9);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x400);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    hammerSlammer_faceModel = HuCharTexAnimLoad(obj->model[0], 2, hammerSlammer_player.chara, HuCharFaceDataNo2Get(hammerSlammer_player.chara, 2, 0) | CharFileNoTbl[hammerSlammer_player.chara].motionDir);
    HuCharTexAnimStart(obj->model[0], 2, hammerSlammer_player.chara, hammerSlammer_faceModel);
    omSetTra(obj, 500.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 270.0f, 0.0f);
    hammerSlammer_playerModel = 0;
    obj->model[15] = ModelRead3(dir | files[0][chara], 0x4AD);
    HmfModelObjAttrSet(obj->model[15], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[15], hammerSlammer_playerX[hammerSlammer_player.chara] - 400.0, hammerSlammer_playerY[hammerSlammer_player.chara], 0.0f);
    Hu3DModelRotSet(obj->model[15], 0.0f, 270.0f, 0.0f);
    obj->model[16] = ModelRead3(dir | files[0][chara], 0x4AD);
    HmfModelObjAttrSet(obj->model[16], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[16], hammerSlammer_playerX[hammerSlammer_player.chara] - 400.0, hammerSlammer_playerY[hammerSlammer_player.chara], 0.0f);
    Hu3DModelRotSet(obj->model[16], 0.0f, 270.0f, 0.0f);
    obj->model[1] = ModelRead3(dir | files[1][chara], 0x49D);
    obj->model[2] = ModelRead3(dir | files[2][chara], 0x49D);
    obj->model[3] = ModelRead3(dir | files[3][chara], 0x49D);
    MgPlayerMotionRegister(obj, MG_MOTION_IDLE, dir | files[4][chara], 1, 0);
    obj->model[5] = ModelRead3(dir | files[5][chara], 0x49D);
    Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[6] = ModelRead3(dir | files[6][chara], 0x49D);
    Hu3DMotionAttrChange(obj->model[6], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionOverlaySet(obj->model[hammerSlammer_playerModel], HmfModelData[obj->motion[0]].motionNo, 1);
    Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[5]);
    Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->model[7] = ModelRead3(dir | files[7][chara], 0x49D);
    obj->model[8] = ModelRead3(dir | files[8][chara], 0x49D);
    obj->model[9] = ModelRead3(dir | files[9][chara], 0x49D);
    obj->model[10] = ModelRead3(0x140001, 0x6A9);
    HmfModelObjAttrSet(obj->model[10], 0x600, 0x400);
    Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelHookSet(obj->model[10], obj->model[0], "item_hook");
    obj->model[11] = ModelRead3(0x140002, 0x499);
    Hu3DMotionAttrChange(obj->model[11], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    HmfModelObjAttrSet(obj->model[11], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[11], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[11], 1.0f, 1.0f, 1.0f);
    obj->model[12] = ModelRead3(0x140000, 0x49D);
    HmfModelObjAttrSet(obj->model[12], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[12], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[12], 1.0f, 1.0f, 1.0f);
    obj->model[14] = ModelRead3(0x140004, 0x499);
    HmfModelObjAttrSet(obj->model[14], 0x600, 0x400);
    obj->model[13] = ModelRead3(0x140003, 0x499);
    HmfModelObjAttrSet(obj->model[13], 0x600, 0x400);
    obj->model[17] = ModelRead3(0x140005, 0x499);
    HmfModelObjAttrSet(obj->model[17], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[17], 0.0f, 0.0f, 0.0f);
    obj->model[18] = ModelRead3(0x140006, 0x499);
    HmfModelObjAttrSet(obj->model[18], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[18], 0.0f, 0.0f, 0.0f);
    obj->model[19] = ModelRead3(0x140007, 0x499);
    HmfModelObjAttrSet(obj->model[19], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[19], 0.0f, 0.0f, 0.0f);
    obj->model[28] = ModelRead3(0x800B0, 0x4BD);
    HmfModelObjAttrSet(obj->model[28], 0x600, 0x400);
    Hu3DModelPosSet(obj->model[28], -240.0f, 80.0f, 30.0f);
    Hu3DModelRotSet(obj->model[28], 0.0f, 7.5f, 0.0f);
    Hu3DModelScaleSet(obj->model[28], 1.0f, 0.95f, 1.0f);
    obj->model[29] = ModelRead3(0x800B0, 0x49D);
    obj->model[30] = ModelRead3(0x800B3, 0x49D);
    obj->model[31] = ModelRead3(0x800B2, 0x49D);
    obj->model[32] = ModelRead3(0x340000, 0x4BD);
    HmfModelObjAttrSet(obj->model[32], 0x600, 0x200);
    Hu3DModelPosSet(obj->model[32], -230.0f, 125.0f, 135.0f);
    Hu3DModelScaleSet(obj->model[32], 2.0f, 2.0f, 1.0f);
    Hu3DMotionCopy(obj->model[16], obj->model[3]);
    Hu3DMotionTimeSet(obj->model[16], 9.0f);
    for (i = 0; i < DUST_NUM; i++) {
        obj->model[i + 20] = ModelRead3(0x3B000E, 0x49D);
        HmfModelObjAttrSet(obj->model[i + 20], 0x600, 0);
        Hu3DModelScaleSet(obj->model[i + 20], 0.75f, 0.75f, 0.75f);
    }
    obj->func = hammerSlammer_PlayerMain;
}

// Loads the stars.
void hammerSlammer_StarInit(omObjData *obj) {
    s16 i;

    for (i = 0; i < 8; i++) {
        obj->model[i] = ModelRead3(0x1001F, 0x49D);
        HmfModelObjAttrSet(obj->model[i], 0x600, 0x400);
        if (i == 0) {
            omSetTra(obj, 0.0f, 100.0f, 0.0f);
            omSetSca(obj, 0.5f, 0.5f, 0.5f);
        } else {
            Hu3DModelPosSet(obj->model[i], 0.0f, 100.0f, 0.0f);
            Hu3DModelScaleSet(obj->model[i], 0.5f, 0.5f, 0.5f);
        }
    }
    obj->func = NULL;
}

// Runs the player, the tower and the puck: the hammer is raised and swung, the puck rises, the result is shown.
void hammerSlammer_PlayerMain(omObjData *obj) {
    s32 isPressed = 0;
    s32 isReleased = 0;
    s32 no;
    s32 i;
    f32 rate;
    f32 angle;
    f32 rot;
    f32 x;
    f32 y;

    if (hammerSlammer_phase == PHASE_OPENING && hammerSlammer_timer < 2) {
        return;
    }
    for (no = 0; no < DUST_NUM; no++) {
        if (hammerSlammer_dustTimers[no] != 0.0f) {
            f32 rate = hammerSlammer_dustTimers[no] / 24.0;

            rate *= rate * rate;
            hammerSlammer_dustY[no] += rate * hammerSlammer_dustSpeeds[no];
            hammerSlammer_dustTimers[no] -= 1.0f;
            Hu3DModelPosSet(obj->model[no + 20], -150.0f, hammerSlammer_dustY[no], 0.0f);
            Hu3DModelScaleSet(obj->model[no + 20], 0.65 - rate * 0.15, 0.65 - rate * 0.15, 1.0f);
            if (hammerSlammer_dustTimers[no] == 0.0f) {
                Hu3DModelAttrChange(obj->model[no + 20], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        }
    }
    if (hammerSlammer_springTimer == 0) {
        hammerSlammer_springSpeed += hammerSlammer_player.speed < 0.0 ? -9.0 : -1.25;
        hammerSlammer_springY += hammerSlammer_springSpeed;
        if (hammerSlammer_springY < 285.0) {
            if (hammerSlammer_springSpeed < -10.0) {
                HuAudFXPlay(0x139);
                hammerSlammer_springY = 285.0f;
                hammerSlammer_springTimer = 1;
            } else {
                hammerSlammer_springY = 285.0f;
                hammerSlammer_springSpeed = 0.0f;
            }
        }
    }
    switch (hammerSlammer_phase) {
        case PHASE_OPENING:
            if (hammerSlammer_timer >= 3 && hammerSlammer_timer <= 60) {
                omSetTra(obj, hammerSlammer_playerX[hammerSlammer_player.chara] - hammerSlammer_timer / 60.0f * 400.0, hammerSlammer_playerY[hammerSlammer_player.chara], 0.0f);
            }
            if (hammerSlammer_timer >= 60 && hammerSlammer_timer <= 80) {
                f32 rate = (hammerSlammer_timer - 60) / 20.0f;

                omSetRot(obj, 0.0f, EASE(rate) * 90.0 + -90.0, 0.0f);
            }
            if (hammerSlammer_timer == 76) {
                SET_MOTION(6, 10, 0);
                Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (hammerSlammer_timer == 95) {
                SET_MOTION(5, 10, 0);
                Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (hammerSlammer_timer >= 100 && hammerSlammer_timer <= 120) {
                f32 rate = (hammerSlammer_timer - 100) / 20.0f;

                omSetRot(obj, 0.0f, EASE(rate) * -90.0, 0.0f);
            }
            if (hammerSlammer_timer == 116) {
                SET_MOTION(6, 10, 0);
                Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (hammerSlammer_timer == 125) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[15], HU3D_ATTR_DISPOFF, 0);
                hammerSlammer_playerModel = 15;
                SET_FACE(hammerSlammer_swingFaceModel, obj->model[15], 3);
                Hu3DModelHookSet(obj->model[10], obj->model[hammerSlammer_playerModel], "item_hook");
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[1]);
                Hu3DMotionOverlayClear(obj->model[hammerSlammer_playerModel]);
            }
            break;
        case PHASE_CHARGE:
            if (hammerSlammer_timer == 1) {
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[2]);
            }
            if (hammerSlammer_player.level != -1) {
                if (hammerSlammer_player.target <= hammerSlammer_player.power[0]) {
                    isReleased = 1;
                } else if (hammerSlammer_player.wait > 0) {
                    hammerSlammer_player.wait--;
                } else {
                    s8 range[4] = { 8, 7, 6, 4 };
                    s8 wait[4] = { 2, 2, 2, 2 };

                    isPressed = 1;
                    hammerSlammer_player.wait = rand8() % range[hammerSlammer_player.level] / 3 + wait[hammerSlammer_player.level];
                }
            } else {
                isPressed = HuPadBtnDown[hammerSlammer_player.port] & A_BUTTON;
                isReleased = HuPadBtnDown[hammerSlammer_player.port] & B_BUTTON;
            }
            hammerSlammer_player.power[2] = hammerSlammer_player.power[1];
            hammerSlammer_player.power[1] = hammerSlammer_player.power[0];
            if (isPressed && hammerSlammer_player.power[0] <= 45.5) {
                hammerSlammer_player.power[0] += 1.0;
            } else if (hammerSlammer_player.power[0] >= 0.1) {
                hammerSlammer_player.power[0] = hammerSlammer_player.power[0] != 0.0
                                          ? (hammerSlammer_player.power[0] - 0.1 < 0.0625 ? 0.0625 : hammerSlammer_player.power[0] - 0.1)
                                          : 0.0;
            }
            Hu3DMotionTimeSet(obj->model[hammerSlammer_playerModel],
                          (hammerSlammer_player.power[0] + hammerSlammer_player.power[1] + hammerSlammer_player.power[2]) / 3.0 * 1.5);
            if (isReleased) {
                hammerSlammer_phase = PHASE_SWING;
                hammerSlammer_timer = 0;
                if (hammerSlammer_player.power[0] <= 0.0625) {
                    hammerSlammer_player.power[0] = 0.0625f;
                }
            }
            if (hammerSlammer_timer / 30 == 10) {
                hammerSlammer_phase = PHASE_SWING;
                hammerSlammer_timer = 0;
                GMesTimerValueSet(0);
            }
            break;
        case PHASE_SWING:
            if (hammerSlammer_timer == 1) {
                SET_MOTION(3, hammerSlammer_player.power[0] / 8.0 + 10.0, 0);
                hammerSlammer_player.hitFrame = hammerSlammer_player.power[0] / 9.6 + 11.0;
            }
            if (hammerSlammer_timer == hammerSlammer_player.hitFrame - 6) {
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[3]);
            }
            if (hammerSlammer_timer == (s32)((1.0 - (1.0 - hammerSlammer_player.power[0] / 47.0) * (1.0 - hammerSlammer_player.power[0] / 47.0) +
                                     hammerSlammer_player.power[0] / 55.0) / 2.0 * 7.0 - 0.25) + 1) {
                f32 power[8] = { 0.0625f, 5.0f, 11.0f, 17.0f, 22.0f, 27.0f, 30.0f, 255.0f };
                f32 speed[8] = { 10.0f, 18.5f, 22.0f, 25.5f, 28.0f, 30.5f, 32.5f, 42.0f };

                hammerSlammer_player.hitFrame = hammerSlammer_timer < hammerSlammer_player.hitFrame ? hammerSlammer_player.hitFrame - hammerSlammer_timer : -1;
                hammerSlammer_phase = PHASE_RISE;
                hammerSlammer_timer = 0;
                hammerSlammer_player.y = 0.0f;
                for (i = 0; i < 8; i++) {
                    if (hammerSlammer_player.power[0] < power[i]) {
                        break;
                    }
                }
                hammerSlammer_player.result = i - 1;
                if (power[1] <= hammerSlammer_player.power[0] && (power[6] - power[5]) / 2.0 + power[5] >= hammerSlammer_player.power[0] &&
                    rand8() % 8 == 7) {
                    if ((power[i + 1] - power[i]) / 2.0 + power[i] > hammerSlammer_player.power[0]) {
                        hammerSlammer_player.result--;
                    } else {
                        hammerSlammer_player.result++;
                    }
                }
                hammerSlammer_player.speed = speed[hammerSlammer_player.result + 1];
            }
            break;
        case PHASE_RISE:
            if (hammerSlammer_timer == 1 && hammerSlammer_player.power[0] >= -2.5) {
                Hu3DModelAttrChange(obj->model[12], HU3D_ATTR_DISPOFF, 0);
                HuAudFXPlay(0x13A);
            }
            if (hammerSlammer_timer == 2 && hammerSlammer_player.power[0] >= -2.5) {
                hammerSlammer_shakeSign = 1;
                hammerSlammer_shakeTimer = 1;
            }
            if (hammerSlammer_timer == hammerSlammer_player.hitFrame - 6) {
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[3]);
                Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            }
            if (hammerSlammer_timer >= hammerSlammer_player.hitFrame - 6) {
                if (hammerSlammer_player.power[0] < 2.5) {
                    if ((f32)(hammerSlammer_timer - (hammerSlammer_player.hitFrame - 6)) * ((hammerSlammer_player.power[0] - 20.0f) / 25.0 + 1.75) / 9.0 * 4.0 +
                            6.0 + (hammerSlammer_player.chara == 4 ? 9.0 : 0.0) < 9.0) {
                        Hu3DMotionTimeSet(obj->model[hammerSlammer_playerModel],
                                      (f32)(hammerSlammer_timer - (hammerSlammer_player.hitFrame - 6)) *
                                          ((hammerSlammer_player.power[0] - 20.0f) / 25.0 / 2.0 + 0.75) / 9.0 * 4.0 + 6.0);
                    } else {
                        Hu3DMotionTimeSet(obj->model[hammerSlammer_playerModel], 9.0f);
                    }
                } else {
                    if ((f32)(hammerSlammer_timer - (hammerSlammer_player.hitFrame - 6)) * ((hammerSlammer_player.power[0] - 20.0f) / 25.0 + 0.75) < 9.0) {
                        Hu3DMotionTimeSet(obj->model[hammerSlammer_playerModel],
                                      (f32)(hammerSlammer_timer - (hammerSlammer_player.hitFrame - 6)) *
                                          ((hammerSlammer_player.power[0] - 20.0f) / 25.0 / 2.0 + 0.75));
                    } else {
                        Hu3DMotionTimeSet(obj->model[hammerSlammer_playerModel], 9.0f);
                    }
                }
            }
            /* the pad that is hit */
            angle = (f32)(hammerSlammer_timer - 1) * -(hammerSlammer_player.power[0] / 10.0 + 10.0);
            angle = angle < -35.0 ? -35.0f : angle;
            Hu3DModelPosSet(obj->model[14], (-cosdf(-25.0f) + cosdf(angle - 25.0)) * 90.0,
                          (-sindf(-25.0f) + sindf(angle - 25.0)) * 90.0, 0.0f);
            Hu3DModelRotSet(obj->model[14], 0.0f, 0.0f, angle);
            /* the puck */
            if (hammerSlammer_player.result == RESULT_NONE) {
                if (hammerSlammer_timer < 13) {
                    rot = (f32)hammerSlammer_timer / 13.0 * 90.0;
                    hammerSlammer_player.y += hammerSlammer_player.speed;
                    hammerSlammer_player.speed -= 2.0;
                    Hu3DModelPosSet(obj->model[11], hammerSlammer_timer * -4.0 - cosdf(-15.0f) * 155.0 + cosdf(rot - 15.0) * 155.0,
                                  hammerSlammer_player.y - sindf(-15.0f) * 155.0 + sindf(rot - 15.0) * 155.0, 0.0f);
                    Hu3DModelRotSet(obj->model[11], 0.0f, 0.0f, rot);
                } else if (hammerSlammer_timer == 13) {
                    hammerSlammer_player.y = -25.0f;
                    hammerSlammer_player.speed = -hammerSlammer_player.speed * 0.5;
                    Hu3DModelPosSet(obj->model[11], hammerSlammer_timer * -4.0 - cosdf(-15.0f) * 155.0 + cosdf(75.0f) * 155.0,
                                  hammerSlammer_player.y - sindf(-15.0f) * 155.0 + sindf(105.0f) * 155.0, 0.0f);
                    Hu3DModelRotSet(obj->model[11], 0.0f, 0.0f, 90.0f);
                } else if (hammerSlammer_timer < 22) {
                    rot = hammerSlammer_timer != 21 ? 90.0 - (f32)(hammerSlammer_timer - 13) / 8.0 * 15.0 : 75.0;
                    hammerSlammer_player.y += hammerSlammer_player.speed;
                    hammerSlammer_player.speed -= 2.0;
                    Hu3DModelPosSet(obj->model[11], hammerSlammer_timer * -4.0 - cosdf(-15.0f) * 155.0 + cosdf(rot - 15.0) * 155.0,
                                  hammerSlammer_player.y - sindf(-15.0f) * 155.0 + sindf(rot - 15.0) * 155.0, 0.0f);
                    Hu3DModelRotSet(obj->model[11], 0.0f, 0.0f, rot);
                } else if (hammerSlammer_timer < 26) {
                    f32 rots[4] = { 82.5f, 90.0f, 90.0f, 90.0f };
                    f32 rot = rots[hammerSlammer_timer - 22];
                    f32 dist[4] = { 4.0f, 7.0f, 9.0f, 10.0f };

                    hammerSlammer_player.y = -25.0f;
                    Hu3DModelPosSet(obj->model[11], -84.0 - dist[hammerSlammer_timer - 22] - cosdf(-15.0f) * 155.0 + cosdf(rot - 15.0) * 155.0,
                                  hammerSlammer_player.y - sindf(-15.0f) * 155.0 + sindf(rot - 15.0) * 155.0, 0.0f);
                    Hu3DModelRotSet(obj->model[11], 0.0f, 0.0f, rot);
                } else if (hammerSlammer_timer == 30) {
                    hammerSlammer_phase = PHASE_ANNOUNCE;
                    hammerSlammer_timer = 0;
                }
            } else if (hammerSlammer_player.speed < 0.0 &&
                       hammerSlammer_player.result + 1 >= (s32)((hammerSlammer_player.y + hammerSlammer_player.speed - 65.75) / 41.0 + 2.0)) {
                hammerSlammer_player.y = hammerSlammer_player.result * 41.0 + 65.75;
                hammerSlammer_phase = PHASE_FALL;
                hammerSlammer_timer = 0;
                hammerSlammer_itemTimer = 11;
                Hu3DModelPosSet(obj->model[11], 0.0f, hammerSlammer_player.y - 2.0, 0.0f);
            } else if (hammerSlammer_timer != 1) {
                hammerSlammer_player.y += hammerSlammer_player.speed;
                hammerSlammer_player.speed -= 2.0;
                if (hammerSlammer_player.y <= 0.0) {
                    hammerSlammer_player.y = 0.0f;
                    hammerSlammer_player.speed = 0.0f;
                }
                if (hammerSlammer_player.y >= hammerSlammer_springY) {
                    s16 results[10] = { 0, 0, 0, 0, 0, 1, 1, 1, 2, 2 };

                    hammerSlammer_player.speed += hammerSlammer_springSpeed;
                    hammerSlammer_player.y = hammerSlammer_springY = (hammerSlammer_springY + hammerSlammer_player.y) / 2.0;
                    if (hammerSlammer_player.result == PLACE_NUM) {
                        hammerSlammer_player.result = hammerSlammer_comResult != 0 ? hammerSlammer_comResult - 1 : results[(u8)(rand8() % 10)];
                    }
                }
                Hu3DModelPosSet(obj->model[11], 0.0f, hammerSlammer_player.y, 0.0f);
            }
            if (hammerSlammer_timer == 120) {
                hammerSlammer_player.result = RESULT_NONE;
                hammerSlammer_phase = PHASE_ANNOUNCE;
                hammerSlammer_timer = 0;
            }
            if (hammerSlammer_player.result != RESULT_NONE && hammerSlammer_timer % 2 == 1 && hammerSlammer_timer < 15 && hammerSlammer_player.speed > 5.0 &&
                (hammerSlammer_player.y < 285.0 || hammerSlammer_timer / 2 < 5)) {
                u32 no = hammerSlammer_timer / 2;

                hammerSlammer_dustY[no] = hammerSlammer_player.y + 10.0;
                hammerSlammer_dustSpeeds[no] = -hammerSlammer_player.speed * 0.125;
                hammerSlammer_dustTimers[no] = 24.0f;
                Hu3DModelAttrChange(obj->model[no + 20], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(obj->model[no + 20], -150.0f, hammerSlammer_dustY[no], 0.0f);
                Hu3DMotionTimeSet(obj->model[no + 20], 35.0f);
                hammerSlammer_ModelColorTimeSet(obj->model[no + 20], 35);
                Hu3DModelScaleSet(obj->model[no + 20], 0.65f, 0.0f, 1.0f);
            }
            break;
        case PHASE_FALL:
            if (hammerSlammer_timer == 1 && hammerSlammer_player.level == -1) {
                omVibrate(hammerSlammer_player.no, 2, 2, 20);
            }
            if (hammerSlammer_timer == 1 && hammerSlammer_player.result != 0 && hammerSlammer_player.result != RESULT_NONE) {
                HuAudFXPlay(0x13B);
            }
            if (hammerSlammer_timer < 3) {
                Hu3DModelPosSet(obj->model[11], 0.0f,
                              hammerSlammer_player.y + (2 - hammerSlammer_timer) * (hammerSlammer_timer % 2 != 0 ? 1.0 : -1.0) *
                                                 (hammerSlammer_player.speed < -30.0 ? 2.5 : 1.0),
                              0.0f);
            }
            if (hammerSlammer_timer == 15) {
                hammerSlammer_phase = PHASE_ANNOUNCE;
                hammerSlammer_timer = 0;
            }
            break;
        case PHASE_ANNOUNCE:
            if (hammerSlammer_timer == 1) {
                Hu3DModelAttrChange(obj->model[15], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[16], HU3D_ATTR_DISPOFF, 0);
                hammerSlammer_playerModel = 16;
                Hu3DModelHookSet(obj->model[10], obj->model[16], "item_hook");
                Hu3DModelColorChangeInit(obj->model[10]);
                Hu3DModelDynamicFree(obj->model[10]);
                Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_AA_MASK, 0);
                SET_MOTION(6, 24, 2);
            }
            if (hammerSlammer_timer < 15) {
                Hu3DModelTPLvlSet(obj->model[10], 128 - (u32)(hammerSlammer_timer / 15.0f * 128.0));
            }
            if (hammerSlammer_timer == 15) {
                Hu3DModelAttrChange(obj->model[10], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            // Starts over for a new stroke. Never reached: hammerSlammer_Main leaves this phase in frame 41.
            if (hammerSlammer_timer == 60) {
                hammerSlammer_phase = PHASE_CHARGE;
                hammerSlammer_timer = 0;
                hammerSlammer_player.power[0] = 0.0f;
                hammerSlammer_player.y = 0.0f;
                hammerSlammer_player.speed = 0.0f;
                hammerSlammer_player.result = -2;
                Hu3DModelPosSet(obj->model[11], hammerSlammer_player.power[0], hammerSlammer_player.power[0], hammerSlammer_player.power[0]);
                Hu3DModelRotSet(obj->model[11], 0.0f, 0.0f, 0.0f);
                Hu3DModelPosSet(obj->model[14], 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(obj->model[14], 0.0f, 0.0f, 0.0f);
                hammerSlammer_ModelColorTimeSet(obj->model[12], 0);
            }
            if (hammerSlammer_timer == 17) {
                SET_MOTION(5, 10, 0);
                Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            if (hammerSlammer_timer >= 15 && hammerSlammer_timer <= 35) {
                f32 rate = 1.0 - (hammerSlammer_timer - 15) / 20.0f;

                Hu3DModelRotSet(obj->model[hammerSlammer_playerModel], 0.0f, EASE(rate) * -90.0, 0.0f);
            }
            if (hammerSlammer_timer == 31) {
                SET_MOTION(6, 10, 0);
                Hu3DMotionAttrChange(obj->model[hammerSlammer_playerModel], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
            break;
        case PHASE_NO_ITEM:
            if (hammerSlammer_timer == 1) {
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[7]);
            }
            {
                s32 delay[6] = { 7, 1, 1, 1, 28, 8 }; // Unused in the game: the table is filled in, but never read
                s32 face[6] = { 2, 8, 2, 2, 5, 2 };

                if (CharVoiceDecode(VOICE(0x57), NULL) / 2 + 1 == hammerSlammer_timer)
                    SET_FACE(hammerSlammer_endFaceModel, obj->model[hammerSlammer_playerModel], face[hammerSlammer_player.chara]);
            }
            if (hammerSlammer_timer == 1)
                CharVoicePlay(VOICE(0x57));
            break;
        case PHASE_BOWSER_BOMB:
            if (hammerSlammer_timer == 1) {
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[8]);
            }
            {
                s32 delay[6] = { 18, 1, 1, 1, 1, 1 }; // Unused in the game: the table is filled in, but never read
                s32 face[6] = { 9, 5, 5, 2, 5, 5 };

                if (CharVoiceDecode(VOICE(0x56), NULL) / 2 + 1 == hammerSlammer_timer)
                    SET_FACE(hammerSlammer_endFaceModel, obj->model[hammerSlammer_playerModel], face[hammerSlammer_player.chara]);
            }
            if (hammerSlammer_timer == 1)
                CharVoicePlay(VOICE(0x56));
            break;
        case PHASE_ITEM:
            if (hammerSlammer_timer == 1) {
                Hu3DMotionCopy(obj->model[hammerSlammer_playerModel], obj->model[9]);
            }
            {
                s32 delay[6] = { 58, 36, 255, 45, 19, 255 }; // Unused in the game: the table is filled in, but never read
                s32 length[6] = { 60, 32, 57, 45, 19, 54 }; // Unused in the game: the table is filled in, but never read

                if (CharVoiceDecode(VOICE(0x54), NULL) / 2 + 1 + (hammerSlammer_player.chara == 0 ? 6 : 0) == hammerSlammer_timer)
                    SET_FACE(hammerSlammer_endFaceModel, obj->model[hammerSlammer_playerModel], 1);
                if (hammerSlammer_timer == (hammerSlammer_player.chara == 0 ? 8 : 1))
                    CharVoicePlay(VOICE(0x54));
            }
            break;
    }
    /* the spring shakes after a hit */
    if (hammerSlammer_springTimer != 0) {
        hammerSlammer_springSpeed += hammerSlammer_springSpeed < 4.0 ? 0.75 : 1.0;
        if (hammerSlammer_springSpeed > 0.0) {
            hammerSlammer_springTimer = 0;
            hammerSlammer_springSpeed = 0.0f;
            hammerSlammer_springY = 285.0f;
        } else {
            f32 side[4] = { -1.0f, 1.0f, -1.0f, 1.0f };

            hammerSlammer_springTimer++;
            hammerSlammer_springY = side[hammerSlammer_springTimer % 4] * -hammerSlammer_springSpeed * 0.8 + 285.0;
        }
    }
    Hu3DModelPosSet(obj->model[19], 0.0f, hammerSlammer_springY - 285.0, 0.0f);
    Hu3DModelPosSet(obj->model[18], 0.0f, (hammerSlammer_springY - 285.0) * 11.75, 0.0f);
    Hu3DModelScaleSet(obj->model[18], 1.0f, 1.0 - (hammerSlammer_springY - 285.0) / 37.0, 1.0f);
    /* Koopa Kid jumps out of a cloud if the puck stopped at its picture */
    if (hammerSlammer_phase == PHASE_ANNOUNCE && hammerSlammer_timer == 10 && hammerSlammer_player.result == 0) {
        Hu3DModelAttrChange(obj->model[32], HU3D_ATTR_DISPOFF, 0);
        HuAudFXPlay(0x13C);
    }
    if (hammerSlammer_phase == PHASE_ANNOUNCE && hammerSlammer_timer == 20 && hammerSlammer_player.result == 0) {
        Hu3DModelAttrChange(obj->model[28], HU3D_ATTR_DISPOFF, 0);
    }
    if (hammerSlammer_phase == PHASE_ANNOUNCE && hammerSlammer_timer > 20 && hammerSlammer_player.result == 0) {
        f32 height = (hammerSlammer_timer - 20) / 7.0f;
        f32 oldHeight = (hammerSlammer_timer - 21) / 7.0f;

        height = 80.0 - height * height * 80.0;
        oldHeight = 80.0 - oldHeight * oldHeight * 80.0;
        Hu3DModelPosSet(obj->model[28], -240.0f, height < 0.0 ? 0.0f : height, 25.0f);
        if (height < 0.0 && oldHeight >= 0.0) {
            hammerSlammer_koopaKidTimer = 1;
            Hu3DMotionAttrChange(obj->model[28], HU3D_MOTATTR_PAUSE, 0);
        }
    }
    if (hammerSlammer_koopaKidTimer != 0) {
        hammerSlammer_koopaKidTimer++;
        if (hammerSlammer_koopaKidTimer == 22 && _CheckFlag(FLAG_COASTER) == 0) {
            Hu3DMotionAttrChange(obj->model[31], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            Hu3DMotionShiftSet(obj->model[28], Hu3DModelMotionGet(obj->model[31]), 0, 12, 2);
        }
    }
    /* stars behind the item */
    if (hammerSlammer_player.result != 0 && hammerSlammer_player.result != RESULT_NONE && IS_ITEM_SHOWN()) {
        f32 x1;
        f32 y1;
        f32 x2;
        f32 y2;
        u32 time;

        SET_ITEM_CURVE(x1, y1, x2, y2)
        if (hammerSlammer_itemTimer >= 0) {
            rate = 1.0 - hammerSlammer_itemTimer / 30.0;
            rate = rate > 1.0 ? 1.0f : rate;
            x = hammerSlammer_itemX[hammerSlammer_player.result] * (1.0 - rate) * (1.0 - rate) * (1.0 - rate) +
                x1 * 3.0 * rate * (1.0 - rate) * (1.0 - rate) + x2 * 3.0 * rate * rate * (1.0 - rate) +
                rate * hammerSlammer_itemX[6] * rate * rate;
            y = hammerSlammer_itemY[hammerSlammer_player.result] * (1.0 - rate) * (1.0 - rate) * (1.0 - rate) +
                y1 * 3.0 * rate * (1.0 - rate) * (1.0 - rate) + y2 * 3.0 * rate * rate * (1.0 - rate) +
                (hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 10.0 : 0.0) + -20.0) * rate * rate * rate;
        } else {
            hammerSlammer_bobHeight = hammerSlammer_bobHeight - 0.25 < 8.0 ? 8.0 : hammerSlammer_bobHeight - 0.25;
            x = hammerSlammer_itemX[6];
            if (sindf(-hammerSlammer_itemTimer * 6.0 + 30.0) < sindf(-hammerSlammer_itemTimer * 6.0) * hammerSlammer_bobHeight) {
                y = hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 10.0 : 0.0) + -20.0 +
                    sindf(-hammerSlammer_itemTimer * 6.0 + 30.0) * hammerSlammer_bobHeight + 1.0;
            } else {
                y = hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 10.0 : 0.0) + -20.0 +
                    sindf(-hammerSlammer_itemTimer * 6.0) * hammerSlammer_bobHeight + 1.0;
            }
        }
        time = (hammerSlammer_starTimer + (hammerSlammer_itemTimer >= 0 ? hammerSlammer_itemTimer / 3 + 5 : 1)) / 15 != hammerSlammer_starTimer / 15
                   ? (hammerSlammer_starTimer / 15 + 1) * 15
                   : hammerSlammer_starTimer + (hammerSlammer_itemTimer >= 0 ? hammerSlammer_itemTimer / 3 + 5 : 1);
        hammerSlammer_starTimer = time % 120;
        if (hammerSlammer_starTimer % 15 == 0) {
            s32 no = hammerSlammer_starTimer / 15;

            Hu3DModelAttrChange(hammerSlammer_starObj->model[no], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionTimeSet(hammerSlammer_starObj->model[no], 27.0f);
            hammerSlammer_ModelColorTimeSet(hammerSlammer_starObj->model[no], 27);
            if (no == 0) {
                omSetTra(hammerSlammer_starObj, x * 2.375 + -362.0, 460.0 - y * 2.34375, 0.0f);
            } else {
                Hu3DModelPosSet(hammerSlammer_starObj->model[no], x * 2.375 + -362.0, 460.0 - y * 2.34375, 0.0f);
            }
        }
    }
}

// Sets the time of the color animation of a model.
void hammerSlammer_ModelColorTimeSet(s16 model, s32 value) {
    HmfModel *m = &HmfModelData[model];

    m->hmf->colorMotion->time = (s16)value;
}

// Draws the pictures on the tower.
void hammerSlammer_ItemDraw(Gfx **gfx, s32 unused1, s32 unused2) {
    HuSprite *sprites[PLACE_NUM];
    HuSprBitmap *frames[PLACE_NUM];
    s32 i;
    f32 x = 0.0f;
    f32 y = hammerSlammer_shakeY;

    for (i = 0; i < PLACE_NUM; i++) {
        sprites[i] = HuSprGet(espData[hammerSlammer_itemSprites[hammerSlammer_items[i]]].sprGrp, 0);
        frames[i] = &sprites[i]->res->images[sprites[i]->imageNo];
        if (IS_ITEM_SHOWN() && i == hammerSlammer_player.result &&
            ((hammerSlammer_player.result != 0 && hammerSlammer_player.result != RESULT_NONE) ||
             (i == 0 && (hammerSlammer_phase != PHASE_ANNOUNCE || hammerSlammer_timer >= 20)))) {
            continue;
        }
        LOAD_ITEM(sprites[i], frames[i]);
        DRAW_ITEM(x + hammerSlammer_itemX[i], y + hammerSlammer_itemY[i]);
    }
    hammerSlammer_ItemPictureDraw(gfx, unused1, unused2);
}

// Draws the item that was hit: it grows and fades on the tower, then a copy flies to the player with a trail.
void hammerSlammer_ItemPictureDraw(Gfx **gfx, s32 unused1, s32 unused2) {
    HuSprite *sprite;
    HuSprBitmap *frame;
    s32 i;
    s16 j;
    f32 x;
    f32 y;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 rate;

    if (omPauseChk() + omAllPauseF == 0) {
        if (hammerSlammer_phase == PHASE_ANNOUNCE || hammerSlammer_phase == PHASE_ITEM || hammerSlammer_phase == PHASE_BOWSER_BOMB ||
            hammerSlammer_phase == PHASE_NO_ITEM || hammerSlammer_phase == PHASE_CLOSING) {
            hammerSlammer_itemTimer += hammerSlammer_itemTimer < -59 ? 59 : -1;
        } else {
            hammerSlammer_itemTimer += hammerSlammer_itemTimer > 0 ? -1 : 0;
        }
    }
    if (hammerSlammer_timer == 0 && hammerSlammer_itemTimer < 10 && hammerSlammer_phase == PHASE_ANNOUNCE && hammerSlammer_player.result != 0) {
        hammerSlammer_itemTimer = 30;
        for (j = 0; j < 4; j++) {
            hammerSlammer_itemTrailX[j] = hammerSlammer_itemX[hammerSlammer_player.result];
            hammerSlammer_itemTrailY[j] = hammerSlammer_itemY[hammerSlammer_player.result];
        }
    }
    if ((hammerSlammer_player.result == 0 || hammerSlammer_player.result == RESULT_NONE || !IS_ITEM_SHOWN()) &&
        (hammerSlammer_itemTimer == 0 || hammerSlammer_phase != PHASE_FALL)) {
        return;
    }
    sprite = HuSprGet(espData[hammerSlammer_itemSprites[hammerSlammer_items[hammerSlammer_player.result]]].sprGrp, 0);
    frame = &sprite->res->images[sprite->imageNo];
    LOAD_ITEM(sprite, frame);
    if (hammerSlammer_player.result != 0 && IS_ITEM_SHOWN()) {
        SET_ITEM_CURVE(x1, y1, x2, y2)
        gDPSetCombineMode(gMainGfxPos++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        /* the trail */
        for (i = hammerSlammer_itemTimer < 4 ? (hammerSlammer_itemTimer < 0 ? 4 : 4 - hammerSlammer_itemTimer) : 0; i < 4; i++) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, 255, 255, 255, 255 - (4 - i) * 48);
            gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, (255 - (4 - i) * 48) * 2 / 3);
            x = hammerSlammer_itemTrailX[3 - i];
            y = hammerSlammer_itemTrailY[3 - i];
            gDPPipeSync(gMainGfxPos++);
            DRAW_ITEM(x, y);
        }
        gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        gDPPipeSync(gMainGfxPos++);
        if (hammerSlammer_itemTimer >= 0) {
            rate = 1.0 - hammerSlammer_itemTimer / 30.0;
            rate = rate > 1.0 ? 1.0f : rate;
            x = hammerSlammer_itemX[hammerSlammer_player.result] * (1.0 - rate) * (1.0 - rate) * (1.0 - rate) +
                x1 * 3.0 * rate * (1.0 - rate) * (1.0 - rate) + x2 * 3.0 * rate * rate * (1.0 - rate) +
                rate * hammerSlammer_itemX[6] * rate * rate;
            y = hammerSlammer_itemY[hammerSlammer_player.result] * (1.0 - rate) * (1.0 - rate) * (1.0 - rate) +
                y1 * 3.0 * rate * (1.0 - rate) * (1.0 - rate) + y2 * 3.0 * rate * rate * (1.0 - rate) +
                (hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 10.0 : 0.0) + -20.0) * rate * rate * rate;
        } else {
            hammerSlammer_bobHeight = hammerSlammer_bobHeight - 0.25 < 8.0 ? 8.0 : hammerSlammer_bobHeight - 0.25;
            x = hammerSlammer_itemX[6];
            y = hammerSlammer_itemY[6] - (hammerSlammer_player.chara == 5 ? 10.0 : 0.0) + -20.0 + sindf(-hammerSlammer_itemTimer * 6.0) * hammerSlammer_bobHeight;
        }
        hammerSlammer_itemTrailX[3] = hammerSlammer_itemTrailX[2];
        hammerSlammer_itemTrailY[3] = hammerSlammer_itemTrailY[2];
        hammerSlammer_itemTrailX[2] = hammerSlammer_itemTrailX[1];
        hammerSlammer_itemTrailY[2] = hammerSlammer_itemTrailY[1];
        hammerSlammer_itemTrailX[1] = hammerSlammer_itemTrailX[0];
        hammerSlammer_itemTrailY[1] = hammerSlammer_itemTrailY[0];
        hammerSlammer_itemTrailX[0] = x;
        hammerSlammer_itemTrailY[0] = y;
        DRAW_ITEM(x, y);
    } else {
        DRAW_ITEM(hammerSlammer_itemX[hammerSlammer_player.result], hammerSlammer_itemY[hammerSlammer_player.result]);
    }
    if (hammerSlammer_itemTimer >= 0 && hammerSlammer_phase == PHASE_FALL) {
        f32 rate;

        /* the item that was hit grows and fades */
        gDPSetCombineMode(gMainGfxPos++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        rate = hammerSlammer_itemTimer / 11.0;
        gDPSetPrimColor(gMainGfxPos++, 0, 0, 255, 255, 255, (u8)(((1.0 - (1.0 - rate) * (1.0 - rate)) * 0.75 + rate * 0.25) * 224.0));
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, (u8)(((1.0 - (1.0 - rate) * (1.0 - rate)) * 0.75 + rate * 0.25) * 224.0) * 2 / 3);
        rate = (1.0 - rate * rate) * 22.0;
        gSPScisTextureRectangle(gMainGfxPos++, (s32)((hammerSlammer_itemX[hammerSlammer_player.result] - rate) * 4.0),
                                (s32)((hammerSlammer_itemY[hammerSlammer_player.result] - rate) * 4.0),
                                (s32)((rate + hammerSlammer_itemX[hammerSlammer_player.result] + 32.0) * 4.0),
                                (s32)((rate + hammerSlammer_itemY[hammerSlammer_player.result] + 32.0) * 4.0), 0, 0, 0,
                                (s32)(32.0 / (rate + 32.0 + rate) * 1024.0), (s32)(32.0 / (rate + 32.0 + rate) * 1024.0));
    }
}

