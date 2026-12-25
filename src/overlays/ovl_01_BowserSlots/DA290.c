/*
 * Bowser Slots, an item minigame for one player.
 *
 * The player runs up to a slot machine and pushes the button from below with the head. Each push stops
 * one of the three reels. Three equal symbols win the item on them; anything else wins nothing.
 *
 * Objects: the main function (SLOT_STATE_... in bowserSlots_state), the player, the button, the lever,
 * the door, the machine with its reels, and the item that flies out of the machine. StopPosChoose
 * picks the place at which a reel stops from the rates in bowserSlots_symbolRates.
 */
#include "common.h"
#include "enums.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "math.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/pause.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgplayer_defs.h"

#define CAMERA_KEEP 65535.0f // CameraMoveTo: do not change this value
#define REEL_NUM 3
#define REEL_SYMBOL_NUM 8
#define SYMBOL_NONE -1
#define SOUND_NONE -1
#define ITEM_SPRITE_NUM 5
#define ITEM_MODEL_NUM 21
#define ITEM_TRAIL_NUM 10
#define MODEL_ATTR_NUM 64
#define SLOT_SPRITE_NUM 6
#define SLOT_POS_FROM_MODEL 0x7F
#define LERP(from, to, t) ((from) + (t) * ((to) - (from)))
#define WRAP_ANGLE(angle)     \
    if ((angle) >= 360.0) {   \
        (angle) -= 360.0;     \
    } else if ((angle) < 0.0) { \
        (angle) += 360.0;     \
    }

typedef enum SlotGameState {
    SLOT_STATE_FADE_IN,
    SLOT_STATE_SPIN,
    SLOT_STATE_MESSAGE,
    SLOT_STATE_PLAY,
    SLOT_STATE_FINISH,
    SLOT_STATE_ITEM,
    SLOT_STATE_RESULT,
    SLOT_STATE_WAIT,
    SLOT_STATE_FADE_OUT
} SlotGameState;

typedef enum SlotReelState {
    REEL_STATE_STOPPED,
    REEL_STATE_START,
    REEL_STATE_SPIN,
    REEL_STATE_STOP_NEXT,
    REEL_STATE_STOP_AT,
    REEL_STATE_STOP_NOW,
    REEL_STATE_IDLE
} SlotReelState;

typedef struct SlotReel {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 turnNum;
    /* 0x10 */ s32 stepNum;
    /* 0x14 */ s32 symbol;
    /* 0x18 */ s32 pos;
    /* 0x1C */ s32 stopPos;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 angleOfs;
    /* 0x2C */ f32 speed;
    /* 0x30 */ f32 accel;
    /* 0x34 */ f32 maxSpeed;
    /* 0x38 */ HmfNodeData *obj;
} SlotReel; // sizeof 0x3C

/* attribute that a model gets when its group is shown */
typedef struct SlotModelAttr {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 group;
    /* 0x08 */ s32 attr;
} SlotModelAttr; // sizeof 0xC

/* how a vertex of the neck of the Bowser figure moves with the wave */
typedef struct SlotVtxWave {
    /* 0x00 */ f32 rate;
    /* 0x04 */ f32 angle;
} SlotVtxWave; // sizeof 8

/* what the pictures of the items on the screen show */
enum {
    SPRITE_MODE_RESULT = 0, /* the last reel stands: the item, or nothing */
    SPRITE_MODE_NONE = 1, /* before the first spin */
    SPRITE_MODE_REELS = 2, /* the reels start */
    SPRITE_MODE_REACH = 3 /* the first two reels show the same item */
};

typedef enum SlotSpriteState {
    SLOT_SPRITE_APPEAR,
    SLOT_SPRITE_SHOW,
    SLOT_SPRITE_BURST,
    SLOT_SPRITE_VANISH
} SlotSpriteState;

typedef struct SlotSprite {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 bank;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 rot;
    /* 0x24 */ f32 alpha;
    /* 0x28 */ f32 fromX;
    /* 0x2C */ f32 fromY;
    /* 0x30 */ f32 fromScaleX;
    /* 0x34 */ f32 fromScaleY;
    /* 0x38 */ s16 symbol;
    /* 0x3A */ s16 timer;
    /* 0x3C */ s16 step;
    /* 0x3E */ s16 delay;
    /* 0x40 */ s16 isStarted;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
} SlotSprite; // sizeof 0x48

typedef struct SlotItemSprite {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 showKind;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 bank;
} SlotItemSprite; // sizeof 4

/* tens of pixels */
typedef struct SlotAppearPos {
    /* 0x00 */ s8 x;
    /* 0x01 */ s8 y;
} SlotAppearPos; // sizeof 2

typedef struct SlotAppearParam {
    /* 0x00 */ u8 num;
    /* 0x01 */ u8 alpha;
    /* 0x02 */ u8 scaleX;
    /* 0x03 */ u8 scaleY;
} SlotAppearParam; // sizeof 4

extern LogJamCamSave bowserSlots_cameraSaves[]; // camera in use, start and target of its movement
extern s32 bowserSlots_cameraTimer; // frames left in the camera movement
extern s32 bowserSlots_cameraTime; // length of the camera movement
extern Gfx bowserSlots_billSetupDl[]; // display list with the settings for the flat pictures
extern s16 bowserSlots_isReady; // the overlay is set up
extern s16 bowserSlots_playerNo; // number of the player who plays
extern s32 bowserSlots_frameCount; // frames since the start
extern s16 bowserSlots_nextSpriteMode; // requested mode of the pictures (SPRITE_MODE_...)
extern s16 bowserSlots_resultItem; // item that was won, -1 none
extern s16 bowserSlots_reelSound; // sound of the turning reels
extern omObjData *bowserSlots_mainObj; // object of the main function
extern f32 bowserSlots_symbolAngles[8]; // upper angle limits of the eight places on a reel
extern s32 bowserSlots_reelSymbols[][9]; // order of the symbols on each of the three reels
extern s32 bowserSlots_symbolRates[]; // how likely each symbol is chosen as the place to stop
extern s32 bowserSlots_winFaces[]; // face picture of each character for an item
extern s32 bowserSlots_loseFaces[]; // face picture of each character for the Bowser Bomb and for no item
extern s32 bowserSlots_state; // state of the game (SLOT_STATE_...)
extern s32 bowserSlots_stateTimer; // frames in the current state
extern s32 bowserSlots_endTimer; // frames until the fade out at the end
extern s32 bowserSlots_comPushTimer; // frames the computer player holds A
extern s32 bowserSlots_comWaitTimer; // frames until the computer player acts again
extern s32 bowserSlots_comLastPos; // place on the reel that the computer player saw last
extern s32 bowserSlots_flameFrame; // frame of the picture of the flames (0 to 15)
extern s32 bowserSlots_flameGlowAngle; // angle of the wave that scales the light around the flames
extern f32 bowserSlots_headHeights[]; // height of each character, for the hit on the button from below
extern s32 bowserSlots_wasAboveButton; // the head was above the lower side of the button in the last frame
extern char bowserSlots_reelMeshNames[][8]; // names of the meshes of the three reels
extern s32 bowserSlots_waveAngle; // angle of the swing of the Bowser figure
extern s32 bowserSlots_wavePrevAngle; // angle of the swing in the last frame
extern s32 bowserSlots_isBowserOut; // the Bowser figure has come out to its full height once
extern f32 bowserSlots_bowserAngle; // direction to which the Bowser figure leans
extern f32 bowserSlots_bowserSwing; // how far the Bowser figure leans
extern f32 bowserSlots_waveSpeed; // degrees per frame of the swing
extern s32 bowserSlots_sparkFiles[]; // files of the sparks around the coin
extern f32 bowserSlots_sparkOfsX[]; // x of the four sparks around the coin
extern f32 bowserSlots_sparkOfsY[]; // y of the four sparks around the coin
extern Vec bowserSlots_itemStartPos; // place where the item comes out of the machine
extern Vec bowserSlots_itemMiddlePos; // place at the end of the first part of the flight
extern Vec bowserSlots_itemEndPos; // place above the player where the item stops
extern f32 bowserSlots_unusedAngle; // set and never read
extern f32 bowserSlots_unusedSpeed; // set and never read
extern s32 bowserSlots_itemRiseTime; // frames of the first part of the flight
extern s32 bowserSlots_itemFlyTime; // frames of the second part of the flight
extern s32 bowserSlots_sparkNo; // next place for a spark (0 to 3)
extern s32 bowserSlots_itemTimer; // frames in the current part of the flight
extern s32 bowserSlots_itemTrailNo; // next entry in coinTrail
extern s32 bowserSlots_itemSound; // sound of the flying item
extern f32 bowserSlots_curveX[2]; // x of the end and the start of the flight
extern f32 bowserSlots_curveY[2]; // y of the end and the start of the flight
extern s32 bowserSlots_isCurveUnset; // curveX and curveY still have to be filled in
extern Vec bowserSlots_symbolPosLeft; // place of the left symbol of the machine
extern Vec bowserSlots_symbolPosMiddle; // place of the middle symbol of the machine
extern Vec bowserSlots_symbolPosRight; // place of the right symbol of the machine
extern SlotItemSprite bowserSlots_itemSprites[]; // picture and kind of appearance for each item
extern SlotAppearParam bowserSlots_appearParams[]; // number, scale and alpha for each kind of appearance
extern SlotAppearPos bowserSlots_appearPos[][3]; // start places for each kind of appearance
extern u8 bowserSlots_reelBanks[REEL_SYMBOL_NUM]; // picture number of each symbol on the reel
extern Vec bowserSlots_itemTrail[ITEM_TRAIL_NUM]; // last places of the item, for its trail
extern omObjData *bowserSlots_buttonObj; // object of the button
extern omObjData *bowserSlots_machineObj; // object of the slot machine
extern omObjData *bowserSlots_itemObj; // object of the item that flies to the player
extern s32 bowserSlots_endMotions[]; // files of the player's motions at the end
extern s32 bowserSlots_player; // number of the player who plays, used by the functions
extern s32 bowserSlots_character; // character of the player
extern s32 bowserSlots_port; // controller of the player
extern s32 bowserSlots_isCom; // the player is played by the computer
extern s32 bowserSlots_comTarget; // symbol that the computer player wants
extern s32 bowserSlots_comLevel; // difficulty of the computer player
extern s32 bowserSlots_isComRandom; // the computer player presses without looking at the reels
extern f32 bowserSlots_buttonFallSpeed; // speed at which the button falls into its place
extern u16 *bowserSlots_symbolItems; // item (enum ITEMS) of each symbol
extern SlotReel *bowserSlots_reels; // the three reels
extern s32 bowserSlots_isReach; // the first two reels show the same symbol
extern s32 bowserSlots_reachSymbol; // symbol that the last reel needs for a win
extern s32 bowserSlots_reachPos; // steps until the needed symbol comes up on the last reel, -1 none
extern s32 bowserSlots_winSymbol; // symbol on all three reels, SYMBOL_NONE for a loss
extern SlotVtxWave *bowserSlots_vtxWaves; // how the vertices of the neck of the Bowser figure move
extern f32 bowserSlots_waveHeights[2]; // height of the neck, stretched and folded
extern s32 bowserSlots_flameAnims[]; // pictures of the flames and of their light
extern s32 bowserSlots_machineAnims[]; // pictures of the reels and of the Bowser figure
extern s32 bowserSlots_itemAnim; // pictures of the item
extern SlotModelAttr *bowserSlots_modelAttrs; // models whose attributes are changed for a time
extern SlotSprite *bowserSlots_sprites; // pictures of the symbols on the screen
extern s16 bowserSlots_spriteAnim; // pictures for the symbols on the screen
extern s16 bowserSlots_spriteGroup; // sprite group of the symbols on the screen
extern s16 bowserSlots_spriteMode; // current mode of the pictures on the screen (SPRITE_MODE_...)
extern s16 bowserSlots_newItem; // item whose pictures appear next
extern s16 bowserSlots_isItemShown; // the pictures of the item have been set up
extern s16 bowserSlots_lastItem; // item that is shown at the end
extern s16 bowserSlots_burstTimer; // frames until the pictures burst
extern s16 bowserSlots_spriteTimer; // frames since all pictures arrived, -1 before that
extern s16 bowserSlots_appearState; // -1 ends the appearance of the pictures
extern s32 bowserSlots_nextMotion; // motion that the player starts next, -1 none

const s16 bowserSlots_startText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 }; // "START"
const s16 bowserSlots_finishText[] = { 0x8265, 0x8268, 0x826D, 0x8268, 0x8272, 0x8267, 0 }; // "FINISH"
const s16 bowserSlots_itemGetText[] = { 0x8268, 0x8273, 0x8264, 0x826C, 0x8266, 0x8264, 0x8273, 0x8149, 0x8148, 0 }; // "ITEMGET!?"

extern s32 bowserSlots_exitTimer; // frames until the overlay is left early
extern s32 bowserSlots_isDebugShown; // the values of the camera are shown
extern s32 bowserSlots_debugX; // x of the debug text
extern s32 bowserSlots_debugY; // y of the debug text

void bowserSlots_ExitCheck(omObjData *);
void bowserSlots_OvlEntry(void);
void bowserSlots_MainInit(omObjData *obj);
void bowserSlots_Main(omObjData *obj);
void bowserSlots_ExitOverlay(void);
void bowserSlots_ExitCheck(omObjData *obj);
void bowserSlots_CameraInit(void);
void bowserSlots_CameraDebug(void);
void bowserSlots_CameraUpdate(omObjData *obj);
void bowserSlots_CameraSave(s32 no);
void bowserSlots_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time);
void bowserSlots_PlayerCreate(void);
void bowserSlots_PlayerInit(omObjData *obj);
void bowserSlots_PlayerMain(omObjData *obj);
void bowserSlots_PlayerControl(omObjData *obj);
void bowserSlots_StageCreate(void);
void bowserSlots_FloorInit(omObjData *obj);
void bowserSlots_ButtonInit(omObjData *obj);
void bowserSlots_ButtonMain(omObjData *obj);
void bowserSlots_ButtonPushCheck(omObjData *obj);
void bowserSlots_ButtonPush(void);
void bowserSlots_MachineInit(omObjData *obj);
void bowserSlots_MachineMain(omObjData *obj);
void bowserSlots_ReelUpdate(omObjData *obj);
void bowserSlots_LeverUpdate(omObjData *obj);
void bowserSlots_DoorUpdate(omObjData *obj);
void bowserSlots_BowserUpdate(omObjData *obj);
void bowserSlots_LeverStart(void);
void bowserSlots_DoorOpen(void);
void bowserSlots_DoorClose(void);
void bowserSlots_BowserStart(void);
void bowserSlots_ReelStart(void);
s32 bowserSlots_ReelStop(void);
s32 bowserSlots_SymbolGetByAngle(s32 reelNo, f32 angle);
s32 bowserSlots_PosGet(f32 angle);
f32 bowserSlots_AngleGet(f32 angle);
s32 bowserSlots_SymbolGet(s32 reelNo, s32 pos);
s32 bowserSlots_StopPosChoose(s32 symbol, s32 pos, s32 step);
s32 bowserSlots_ReachCheck(void);
s32 bowserSlots_ReelSpinCheck(void);
s32 bowserSlots_ReelStopCheck(void);
void bowserSlots_ItemInit(omObjData *obj);
void bowserSlots_ItemMain(omObjData *obj);
void bowserSlots_ItemStart(void);
s32 bowserSlots_SymbolItemGet(s32 symbol);
void bowserSlots_VtxWaveInit(s32 model);
void bowserSlots_WaveModelInit(s32 model, s32 targetModel);
void bowserSlots_VtxWaveUpdate(s32 model, f32 angle, f32 amp, f32 height);
void bowserSlots_BowserHeadFollow(s32 model, s32 topModel, f32 angle, f32 amp, f32 height);
u16 bowserSlots_ReelModelCreate(u16 modelId, u16 animId, char *name, u8 *banks);
s32 bowserSlots_StripBillModelCreate(HuSprRes *anim, f32 alpha);
s32 bowserSlots_BillModelCreate(HuSprRes *anim, f32 alpha);
void bowserSlots_BillModelFrameSet(u16 modelId, HuSprRes *anim, u16 bank);
s32 bowserSlots_BillModelCopy(s32 model, s32 srcModel);
s32 bowserSlots_SprModelGfxBuild(HuSprRes *anim, HmfData *hmf, f32 scale, u16 x, u16 y);
u16 bowserSlots_SpriteLoad(s32 file);
void bowserSlots_ModelAttrInit(void);
void bowserSlots_ModelAttrAdd(s32 model, s32 group, s32 attr);
void bowserSlots_ModelAttrSet(s32 group, s32 attr);
void bowserSlots_SpriteInit(void);
void bowserSlots_SpriteUpdate(void);
void bowserSlots_SymbolSpriteMain(void);
void bowserSlots_ObjMtxSet(HmfNodeData *obj);
void bowserSlots_AngleWrap(Vec *rot);
f32 bowserSlots_AngleDiff(f32 from, f32 to);
s32 bowserSlots_CpuRandom(void);
void bowserSlots_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos);
void bowserSlots_MtxVecApply(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out);

// Starts the minigame and adds its objects.
void bowserSlots_OvlEntry(void) {
    s16 camIndex;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    bowserSlots_CameraInit();
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    bowserSlots_isReady = 0;
    bowserSlots_playerNo = 0;
    bowserSlots_frameCount = 0;
    bowserSlots_reels = HuMemAllocTag(REEL_NUM * sizeof(SlotReel), Hu3DMallocTag);
    memset(bowserSlots_reels, 0, REEL_NUM * sizeof(SlotReel));
    bowserSlots_sprites = HuMemAllocTag(SLOT_SPRITE_NUM * sizeof(SlotSprite), Hu3DMallocTag);
    memset(bowserSlots_sprites, 0, SLOT_SPRITE_NUM * sizeof(SlotSprite));
    bowserSlots_modelAttrs = HuMemAllocTag(MODEL_ATTR_NUM * sizeof(SlotModelAttr), Hu3DMallocTag);
    memset(bowserSlots_modelAttrs, 0, MODEL_ATTR_NUM * sizeof(SlotModelAttr));
    bowserSlots_nextSpriteMode = SPRITE_MODE_NONE;
    bowserSlots_resultItem = -1;
    bowserSlots_reelSound = SOUND_NONE;
    mgPlayStat = MG_PLAY_READY;
    bowserSlots_mainObj = omAddObj(0x20, 0, 0, -1, bowserSlots_MainInit);
    GMesPreload(bowserSlots_startText, 1);
    GMesPreload(bowserSlots_finishText, 1);
    GMesPreload(bowserSlots_itemGetText, 1);
}

// Sets the start values of the game.
void bowserSlots_MainInit(omObjData *obj) {
    obj->func = bowserSlots_Main;
    bowserSlots_ModelAttrInit();
    bowserSlots_PlayerCreate();
    bowserSlots_StageCreate();
    bowserSlots_SpriteInit();
    if (_CheckFlag(FLAG_COASTER) != 0) {
        bowserSlots_isReady = 1;
    }
    PlayMusic(40);
}

// The rules: start, spins, payout and end.
void bowserSlots_Main(omObjData *obj) {
    bowserSlots_ExitCheck(obj);
    bowserSlots_SymbolSpriteMain();
    switch (bowserSlots_state) {
        case SLOT_STATE_FADE_IN:
            if (WipeStatGet() == 0) {
                bowserSlots_LeverStart();
                bowserSlots_state++;
            }
            break;
        case SLOT_STATE_SPIN:
            if (bowserSlots_ReelSpinCheck() != 0) {
                GMesCreate(GMES_MES_START_A);
                bowserSlots_state++;
            }
            break;
        case SLOT_STATE_MESSAGE:
            if (GMesStatGet() == 0) {
                mgPlayStat = MG_PLAY_GAME;
                bowserSlots_state++;
            }
            break;
        case SLOT_STATE_PLAY:
            if (bowserSlots_ReelStopCheck() != 0) {
                mgPlayStat = MG_PLAY_READY;
                GMesCreate(GMES_MES_FINISH_A);
                HuAudSeqFadeOut(40);
                bowserSlots_state++;
            } else if (HuSndSeChanFind(0x127) == -1) {
                bowserSlots_reelSound = HuAudFXPlayPlayerChecked(0x127, 0);
            }
            break;
        case SLOT_STATE_FINISH:
            if (GMesStatGet() == 0) {
                if (bowserSlots_winSymbol != SYMBOL_NONE) {
                    bowserSlots_DoorOpen();
                }
                bowserSlots_stateTimer = 0;
                bowserSlots_state++;
            }
            break;
        case SLOT_STATE_ITEM:
            if (bowserSlots_stateTimer >= 3) {
                if (bowserSlots_winSymbol != SYMBOL_NONE) {
                    gPlayers[bowserSlots_player].coins_mg_bonus = bowserSlots_SymbolItemGet(bowserSlots_winSymbol);
                    bowserSlots_ItemStart();
                } else {
                    gPlayers[bowserSlots_player].coins_mg_bonus = -1;
                    bowserSlots_DoorOpen();
                }
                bowserSlots_stateTimer = 0;
                bowserSlots_state++;
            }
            break;
        case SLOT_STATE_RESULT:
            if (bowserSlots_winSymbol != SYMBOL_NONE) {
                if (bowserSlots_SymbolItemGet(bowserSlots_winSymbol) != ITEM_BOWSER_BOMB) {
                    if (bowserSlots_stateTimer >= 60) {
                        bowserSlots_nextMotion = 38;
                        HuCharTexAnimLoad(MgPlayerObjs[0]->model[0], 1, bowserSlots_character, bowserSlots_winFaces[bowserSlots_character]);
                        PlayMusic(83);
                        CharVoicePlay(bowserSlots_endMotions[0]);
                        GMesCreate(GMES_MES_GOT_ITEM_A);
                        bowserSlots_stateTimer = 0;
                        bowserSlots_state++;
                        bowserSlots_endTimer = 135;
                    }
                } else if (bowserSlots_stateTimer >= 75.0) {
                    bowserSlots_nextMotion = 40;
                    HuCharTexAnimLoad(MgPlayerObjs[0]->model[0], 1, bowserSlots_character, bowserSlots_loseFaces[bowserSlots_character]);
                    PlayMusic(84);
                    GMesCreate(GMES_MES_GOT_ITEM_B);
                    bowserSlots_stateTimer = 0;
                    bowserSlots_state++;
                    bowserSlots_endTimer = 144;
                }
            } else if (bowserSlots_stateTimer >= 3) {
                bowserSlots_nextMotion = 41;
                HuCharTexAnimLoad(MgPlayerObjs[0]->model[0], 1, bowserSlots_character, bowserSlots_loseFaces[bowserSlots_character]);
                PlayMusic(86);
                bowserSlots_BowserStart();
                GMesCreate(GMES_MES_GAME_OVER);
                bowserSlots_stateTimer = 0;
                bowserSlots_state++;
                bowserSlots_endTimer = 132;
            }
            break;
        case SLOT_STATE_WAIT:
            if (bowserSlots_endTimer <= 0) {
                InitFadeOut(0, 20);
                bowserSlots_state++;
            } else {
                bowserSlots_endTimer--;
            }
            break;
        case SLOT_STATE_FADE_OUT:
            if (WipeStatGet() == 0) {
                obj->func = (omObjFunc)bowserSlots_ExitOverlay;
                bowserSlots_state++;
            }
            break;
    }
    bowserSlots_stateTimer = (bowserSlots_stateTimer + 1) & 0x7FFF;
    bowserSlots_frameCount = (bowserSlots_frameCount + 1) & 0x7FFF;
}

// Leaves the minigame when the fade is over.
void bowserSlots_ExitOverlay(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

// Leaves early if the system asks for it.
void bowserSlots_ExitCheck(omObjData *obj) {
    if (bowserSlots_exitTimer != 0) {
        if (bowserSlots_exitTimer == 1) {
            obj->func = (omObjFunc)bowserSlots_ExitOverlay;
        }
        bowserSlots_exitTimer--;
    } else if (omSysExitReq == 1 && WipeStatGet() == 0) {
        bowserSlots_exitTimer = 20;
        InitFadeOut(0, bowserSlots_exitTimer);
        HuAudSeqFadeOut(bowserSlots_exitTimer);
        HuAudFXFadeOutAll(bowserSlots_exitTimer);
    }
}

// Sets the start position and the lens of the camera.
void bowserSlots_CameraInit(void) {
    Center.x = 0.0f;
    Center.y = 427.2f;
    Center.z = 14.2f;
    CRot.x = 2.25f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1890.0f;
    bowserSlots_AngleWrap(&CRot);
    bowserSlots_CameraSave(0);
    bowserSlots_CameraSave(1);
    bowserSlots_cameraTime = 0;
    bowserSlots_cameraTimer = 0;
    omAddObj(31, 0, 0, -1, bowserSlots_CameraUpdate);
}

// Moves the camera with the controller, unused in the game.
void bowserSlots_CameraDebug(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (bowserSlots_isDebugShown) {
        case 1:
            if ((u16)HuPadBtn[0] & A_BUTTON) {
                spd = 2.0f;
            }
            if (HuPadBtn[0] & B_BUTTON) {
                spd = 0.5f;
            }
            if (HuPadBtnDown[0] & START_BUTTON) {
                Center.x = 0.0f;
                Center.y = 191.2f;
                Center.z = 0.2f;
                CRot.x = -14.5f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 1069.0f;
            } else {
                v[3] = (f32)HuPadStkY[0] * 0.125 * spd;
                v[4] = (f32)HuPadStkX[0] * 0.125 * spd;
                if (HuPadBtn[0] & L_JPAD) {
                    v[0] = 2.0 * spd;
                }
                if (HuPadBtn[0] & R_JPAD) {
                    v[0] = -(2.0 * spd);
                }
                if (HuPadBtn[0] & U_JPAD) {
                    v[2] = -(2.0 * spd);
                }
                if (HuPadBtn[0] & D_JPAD) {
                    v[2] = 2.0 * spd;
                }
                if (HuPadBtn[0] & U_CBUTTONS) {
                    v[1] = 2.0 * spd;
                }
                if (HuPadBtn[0] & D_CBUTTONS) {
                    v[1] = -(2.0 * spd);
                }
                if (HuPadBtn[0] & R_CBUTTONS) {
                    v[6] = 2.0 * spd;
                }
                if (HuPadBtn[0] & L_CBUTTONS) {
                    v[6] = -(2.0 * spd);
                }
                v[0] += Center.x;
                v[1] += Center.y;
                v[2] += Center.z;
                v[3] += CRot.x;
                v[4] += CRot.y;
                v[5] += CRot.z;
                v[6] += CZoom;
                bowserSlots_CameraMoveTo(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE");
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 104, omDbgStrBuf);
            mgPlayStat = MG_PLAY_READY;
            break;
        case 2:
            if ((HuPadBtn[0] & R_JPAD) || (HuPadBtn[0] & R_CBUTTONS)) {
                bowserSlots_debugX++;
            }
            if (HuPadBtn[0] & (L_JPAD | L_CBUTTONS)) {
                bowserSlots_debugX--;
            }
            if (HuPadBtn[0] & (D_JPAD | D_CBUTTONS)) {
                bowserSlots_debugY++;
            }
            if (HuPadBtn[0] & (U_JPAD | U_CBUTTONS)) {
                bowserSlots_debugY--;
            }
            fontcolor = 8;
            sprintf(omDbgStrBuf, "CAMERA TEST_MODE ");
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 80, omDbgStrBuf);
            sprintf(omDbgStrBuf, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 88, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 96, omDbgStrBuf);
            sprintf(omDbgStrBuf, " ZOOM   %3.3f ", CZoom);
            DrawDebugText(bowserSlots_debugX + 20, bowserSlots_debugY + 104, omDbgStrBuf);
            break;
        default:
            mgPlayStat = MG_PLAY_GAME;
            break;
    }
    if (HuPadBtnDown[0] & R_TRIG) {
        if (bowserSlots_isDebugShown & 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (++bowserSlots_isDebugShown >= 3) {
            bowserSlots_isDebugShown = 0;
        }
    }
}

// Moves the camera to its target each frame.
void bowserSlots_CameraUpdate(omObjData *obj) {
    f32 t;

    if (bowserSlots_cameraTime > 0) {
        if (bowserSlots_cameraTimer == 0) {
            Center.x = bowserSlots_cameraSaves[0].center.x;
            Center.y = bowserSlots_cameraSaves[0].center.y;
            Center.z = bowserSlots_cameraSaves[0].center.z;
            CRot.x = bowserSlots_cameraSaves[0].rot.x;
            CRot.y = bowserSlots_cameraSaves[0].rot.y;
            CRot.z = bowserSlots_cameraSaves[0].rot.z;
            CZoom = bowserSlots_cameraSaves[0].zoom;
            bowserSlots_AngleWrap(&CRot);
            bowserSlots_cameraTime = 0;
        } else {
            t = (f32)bowserSlots_cameraTimer / bowserSlots_cameraTime;
            Center.x = LERP(bowserSlots_cameraSaves[1].center.x, bowserSlots_cameraSaves[0].center.x, t);
            Center.y = LERP(bowserSlots_cameraSaves[1].center.y, bowserSlots_cameraSaves[0].center.y, t);
            Center.z = LERP(bowserSlots_cameraSaves[1].center.z, bowserSlots_cameraSaves[0].center.z, t);
            CRot.x = LERP(bowserSlots_cameraSaves[1].rot.x, bowserSlots_cameraSaves[0].rot.x, t);
            CRot.y = LERP(bowserSlots_cameraSaves[1].rot.y, bowserSlots_cameraSaves[0].rot.y, t);
            CRot.z = LERP(bowserSlots_cameraSaves[1].rot.z, bowserSlots_cameraSaves[0].rot.z, t);
            CZoom = LERP(bowserSlots_cameraSaves[1].zoom, bowserSlots_cameraSaves[0].zoom, t);
            bowserSlots_AngleWrap(&CRot);
            if (bowserSlots_cameraTimer > 0) {
                bowserSlots_cameraTimer--;
            } else {
                bowserSlots_cameraTimer++;
            }
        }
    }
}

// Stores the values of the camera.
void bowserSlots_CameraSave(s32 no) {
    bowserSlots_cameraSaves[no].center.x = Center.x;
    bowserSlots_cameraSaves[no].center.y = Center.y;
    bowserSlots_cameraSaves[no].center.z = Center.z;
    bowserSlots_cameraSaves[no].rot.x = CRot.x;
    bowserSlots_cameraSaves[no].rot.y = CRot.y;
    bowserSlots_cameraSaves[no].rot.z = CRot.z;
    bowserSlots_cameraSaves[no].zoom = CZoom;
    bowserSlots_cameraSaves[no].unk1C = bowserSlots_cameraSaves[no].unk20 = 0.0f;
}

// Starts a camera move to a new view.
void bowserSlots_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        bowserSlots_AngleWrap(&CRot);
        bowserSlots_cameraTimer = time - 1;
        bowserSlots_cameraTime = time;
        if (x != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].center.x = x;
        } else {
            bowserSlots_cameraSaves[0].center.x = Center.x;
        }
        if (y != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].center.y = y;
        } else {
            bowserSlots_cameraSaves[0].center.y = Center.y;
        }
        if (z != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].center.z = z;
        } else {
            bowserSlots_cameraSaves[0].center.z = Center.z;
        }
        if (rx != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].rot.x = rx;
        } else {
            bowserSlots_cameraSaves[0].rot.x = CRot.x;
        }
        if (ry != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].rot.y = ry;
        } else {
            bowserSlots_cameraSaves[0].rot.y = CRot.y;
        }
        if (rz != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].rot.z = rz;
        } else {
            bowserSlots_cameraSaves[0].rot.z = CRot.z;
        }
        if (zoom != CAMERA_KEEP) {
            bowserSlots_cameraSaves[0].zoom = zoom;
        } else {
            bowserSlots_cameraSaves[0].zoom = CZoom;
        }
        bowserSlots_CameraSave(1);
    }
}

// Adds the objects of the players.
void bowserSlots_PlayerCreate(void) {
    omObjData *obj;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    obj = omAddObj(16, 9, 60, -1, bowserSlots_PlayerInit);
    MgPlayerObjs[MgPlayerNum++] = obj;
}

// Loads the model and motions of a player.
void bowserSlots_PlayerInit(omObjData *obj) {
    s32 winMotion[2] = { 0x4E, 0x4F };
    u16 winTime[2] = { 999, 999 };
    s32 loseMotion[2] = { 0x55, 0x56 };
    u16 loseTime[2] = { 999, 999 };
    u16 i;
    u16 playerNo;
    s32 charNo;
    s32 dataNo;
    s32 modelNo;
    s32 no;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 0:
            playerNo = 0;
            break;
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
            playerNo = 0;
            break;
    }
    bowserSlots_playerNo = bowserSlots_player = playerNo;
    bowserSlots_port = gPlayers[playerNo].port;
    if (gPlayers[playerNo].flags & PLAYER_IS_CPU) {
        bowserSlots_isCom = 1;
        bowserSlots_comTarget = bowserSlots_CpuRandom();
        if (bowserSlots_comTarget <= 0) {
            bowserSlots_comTarget = 1;
        } else if (bowserSlots_comTarget > 5) {
            bowserSlots_comTarget = 5;
        }
        bowserSlots_comLevel = gPlayers[playerNo].cpu_difficulty;
        bowserSlots_isComRandom = 0;
        switch (bowserSlots_comLevel) {
            case 0:
                if (rand8() % 100 < 50) {
                    bowserSlots_isComRandom = 1;
                }
                break;
            case 1:
                if (rand8() % 100 < 30) {
                    bowserSlots_isComRandom = 1;
                }
                break;
            case 2:
                if (rand8() % 100 < 10) {
                    bowserSlots_isComRandom = 1;
                }
                break;
            default:
                if (rand8() % 100 < 5) {
                    bowserSlots_isComRandom = 1;
                }
                break;
        }
    } else {
        bowserSlots_isCom = 0;
        bowserSlots_comTarget = -1;
    }
    bowserSlots_character = charNo = gPlayers[playerNo].character;
    dataNo = CharFileNoTbl[charNo].motionDir;
    modelNo = CharFileNoTbl[charNo].model[2];
    MgPlayerCreate(obj, dataNo, modelNo, playerNo, 0x689, 0x689);
    obj->func = bowserSlots_PlayerMain;
    ((MgPlayerData *)obj->data)->hitFunc = NULL;
    obj->model[3] = ModelRead3(7, 0x68D);
    obj->model[4] = ModelRead3(8, 0x68D);
    obj->model[6] = ModelRead3(9, 0x68D);
    obj->model[5] = ModelRead3(10, 0x68D);
    obj->model[7] = ModelRead3(12, 0x68D);
    obj->model[8] = ModelRead3(11, 0x68D);
    MgPlayerMotionRegisterData(obj, MG_MOTION_IDLE, dataNo, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_WALK, dataNo | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_RUN, dataNo | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_JUMP, dataNo | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, MG_MOTION_BRAKE, dataNo | 0xF, 0, 0);
    MgPlayerMotionRegisterData(obj, MG_MOTION_HIPDROP_END, dataNo | 0x10, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_LAND, dataNo | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_THROW, dataNo | 0x2B, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_RUN_TURN_R, dataNo | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_TURN, dataNo | 0x31, 0, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_FRONT, dataNo | 0x32, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_GETUP_BACK, dataNo | 0x33, 2, 0);
    MgPlayerMotionRegister(obj, MG_MOTION_FREE, dataNo | 0x54, 1, 999);
    bowserSlots_endMotions[0] = dataNo | 0x54;
    no = rand8() & 1;
    MgPlayerMotionRegister(obj, 39, dataNo | winMotion[no], 1, winTime[no]);
    bowserSlots_endMotions[1] = dataNo | winMotion[no];
    no = rand8() & 1;
    MgPlayerMotionRegister(obj, 40, dataNo | loseMotion[no], 1, loseTime[no]);
    bowserSlots_endMotions[2] = dataNo | loseMotion[no];
    MgPlayerMotionRegister(obj, 41, dataNo | 0x57, 1, 999);
    bowserSlots_endMotions[3] = dataNo | 0x57;
    MgObjTransSet(obj, 0.0f, 0.0f, -10.0f);
    MgObjRotSet(obj, 0.0f, 0.0f, 0.0f);
    MgPlayerHitFlagSet(obj, 0, 2);
    bowserSlots_nextMotion = -1;
}

// Runs the player each frame.
void bowserSlots_PlayerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;

    if (bowserSlots_isCom != 0) {
        bowserSlots_PlayerControl(obj);
    }
    if (mgPlayStat == MG_PLAY_GAME) {
        HuPadStkX[data->padNo] = HuPadStkY[data->padNo] = 0;
    } else if (bowserSlots_nextMotion != -1 && MgPlayerMotionSet(obj, bowserSlots_nextMotion) != 0) {
        bowserSlots_nextMotion = -1;
    }
    MgPlayerMain(obj);
    MgPlayerMotionUpdate(obj);
    bowserSlots_ButtonPushCheck(obj);
}

// Runs the computer player: jumps when the reel comes to the wanted symbol, or at fixed times.
void bowserSlots_PlayerControl(omObjData *obj) {
    MgPlayerData *data = obj->data;
    SlotReel *reel = bowserSlots_reels;
    s32 pos = -1;
    s32 isPush;
    s32 i;

    HuPadBtn[data->padNo] = HuPadBtnDown[data->padNo] = 0;
    isPush = 0;
    if (mgPlayStat == MG_PLAY_GAME) {
        if (bowserSlots_comPushTimer > 0) {
            HuPadBtn[data->padNo] |= A_BUTTON;
            bowserSlots_comPushTimer--;
            bowserSlots_comLastPos = bowserSlots_comTarget;
        } else if (bowserSlots_comWaitTimer != 0) {
            bowserSlots_comWaitTimer--;
            bowserSlots_comLastPos = bowserSlots_comTarget;
        } else {
            for (i = 0; i < REEL_NUM; i++, reel++) {
                if (reel->state == REEL_STATE_SPIN) {
                    pos = bowserSlots_PosGet(reel->angle);
                    if (bowserSlots_isComRandom == 0) {
                        if (bowserSlots_comTarget == bowserSlots_SymbolGet(i, pos + 1) && bowserSlots_comLastPos != pos) {
                            isPush = 1;
                        }
                    } else if (!(bowserSlots_frameCount & 0x3F)) {
                        isPush = 1;
                    }
                    if (isPush) {
                        HuPadBtn[data->padNo] |= A_BUTTON;
                        HuPadBtnDown[data->padNo] |= A_BUTTON;
                        bowserSlots_comPushTimer = 10;
                        bowserSlots_comWaitTimer = rand8() % 30 + 45.0;
                    }
                    break;
                }
            }
            if (i < REEL_NUM) {
                bowserSlots_comLastPos = pos;
            }
        }
    }
}

// Adds the objects of the stage.
void bowserSlots_StageCreate(void) {
    omObjData *obj;

    obj = omAddObj(0, 1, 0, -1, bowserSlots_FloorInit);
    MgFloorObjs[MgFloorObjNum++] = obj;
    MgStageObjSet(0);
    bowserSlots_buttonObj = omAddObj(1, 7, 0, -1, bowserSlots_ButtonInit);
    bowserSlots_machineObj = omAddObj(2, 8, 0, -1, bowserSlots_MachineInit);
    bowserSlots_itemObj = omAddObj(3, 21, 0, -1, bowserSlots_ItemInit);
}

// Loads the floor.
void bowserSlots_FloorInit(omObjData *obj) {
    MgObjWork *work;

    obj->func = NULL;
    obj->model[0] = ModelRead(0x110008, 0x9D);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgObjBoxSet(obj, 0.0f, -500.0f, -500.0f, 500.0f, 500.0f);
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 5.0f;
}

// Loads the button above the player and the two flames beside the machine.
void bowserSlots_ButtonInit(omObjData *obj) {
    s32 anim;
    s32 lampAnim;

    obj->func = bowserSlots_ButtonMain;
    obj->model[0] = ModelRead(0x110003, 0x99);
    obj->model[1] = ModelRead(0x110002, 0x4CD);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(obj->model[1], 0.0f, 250.0f, 0.0f);
    HmfModelData[obj->model[1]].motionTime = 0.0f;
    HmfModelData[obj->model[1]].motionSpeed = 0.0f;
    bowserSlots_flameAnims[0] = anim = bowserSlots_SpriteLoad(0x11000D);
    obj->model[2] = bowserSlots_BillModelCreate(SprAnimGet(anim), 1.0f);
    bowserSlots_BillModelFrameSet(obj->model[2], SprAnimGet(anim), 0);
    obj->model[3] = bowserSlots_BillModelCopy(obj->model[3], obj->model[2]);
    Hu3DModelPosSet(obj->model[2], -790.0f, 900.0f, -1600.0f);
    Hu3DModelPosSet(obj->model[3], 790.0f, 900.0f, -1600.0f);
    bowserSlots_flameAnims[1] = lampAnim = bowserSlots_SpriteLoad(0x11000C);
    obj->model[4] = bowserSlots_BillModelCreate(SprAnimGet(lampAnim), 0.25f);
    obj->model[5] = bowserSlots_BillModelCopy(obj->model[5], obj->model[4]);
    Hu3DModelPosSet(obj->model[4], -780.0f, 830.0f, -1550.0f);
    Hu3DModelPosSet(obj->model[5], 780.0f, 830.0f, -1550.0f);
    Hu3DModelScaleSet(obj->model[4], 3.0f, 3.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[5], 3.0f, 3.0f, 1.0f);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->work[2] = anim;
    obj->work[3] = lampAnim;
    InitFadeIn(0, 16);
}

// Lets the button fall back after a push, and moves the flames.
void bowserSlots_ButtonMain(omObjData *obj) {
    HmfModel *button = &HmfModelData[obj->model[1]];
    f32 scale;

    switch (obj->work[0]) {
        case 1:
            button->pos.y = 310.0f;
            bowserSlots_buttonFallSpeed = 0.0f;
            obj->work[0]++;
            /* fallthrough */
        case 2:
            button->pos.y += bowserSlots_buttonFallSpeed;
            bowserSlots_buttonFallSpeed -= 6.0;
            if (button->pos.y <= 250.0) {
                button->pos.y = 250.0f;
                bowserSlots_buttonFallSpeed = 0.0f;
                obj->work[0]++;
            }
            break;
    }
    if (obj->work[1] == 1 && button->motionTime >= Hu3DModelMotionMaxTimeGet(obj->model[1])) {
        button->attr |= 4;
        obj->work[1] = 0;
    }
    bowserSlots_flameFrame++;
    if (bowserSlots_flameFrame >= 16) {
        bowserSlots_flameFrame = 0;
    }
    bowserSlots_BillModelFrameSet(obj->model[2], SprAnimGet(obj->work[2]), bowserSlots_flameFrame);
    obj->model[3] = bowserSlots_BillModelCopy(obj->model[3], obj->model[2]);
    bowserSlots_flameGlowAngle += 30;
    if (bowserSlots_flameGlowAngle >= 360) {
        bowserSlots_flameGlowAngle -= 360;
    }
    scale = sindf(bowserSlots_flameGlowAngle) * 0.3 + 3.0;
    Hu3DModelScaleSet(obj->model[4], scale, scale, 1.0f);
    Hu3DModelScaleSet(obj->model[5], scale, scale, 1.0f);
}

// Checks if the player hits the button from below with the head.
void bowserSlots_ButtonPushCheck(omObjData *obj) {
    MgPlayerData *data = obj->data;
    HmfModel *button = &HmfModelData[bowserSlots_buttonObj->model[1]];
    s32 isAbove = 0;
    f32 dx;
    f32 dz;

    if (bowserSlots_buttonObj->work[1] == 0) {
        if (obj->trans.y + bowserSlots_headHeights[bowserSlots_character] >= button->pos.y) {
            isAbove = 1;
        }
        dx = obj->trans.x - button->pos.x;
        dz = obj->trans.z - button->pos.z;
        if (__builtin_fabs(dx) <= 60.0 && __builtin_fabs(dz) <= 60.0) {
            if (isAbove) {
                if (bowserSlots_wasAboveButton == 0 && data->velY < 0.0) {
                    obj->trans.y = button->pos.y - bowserSlots_headHeights[bowserSlots_character] * 1.1;
                    data->velY = 0.0f;
                    bowserSlots_buttonObj->work[0] = 1;
                    if (bowserSlots_ReelStop() >= 2) {
                        bowserSlots_ButtonPush();
                    }
                } else if (isAbove) {
                    if (dx > dz) {
                        if (dx >= 0.0) {
                            obj->trans.x = button->pos.x + 60.0;
                        } else {
                            obj->trans.x = button->pos.x - 60.0;
                        }
                    } else {
                        if (dz >= 0.0) {
                            obj->trans.z = button->pos.z + 60.0;
                        } else {
                            obj->trans.z = button->pos.z - 60.0;
                        }
                    }
                }
            }
        }
        bowserSlots_wasAboveButton = isAbove;
    }
}

// Starts the last push motion of the button, after which it disappears.
void bowserSlots_ButtonPush(void) {
    HmfModel *button = &HmfModelData[bowserSlots_buttonObj->model[1]];

    if (bowserSlots_buttonObj->work[1] == 0) {
        button->motionTime = 0.0f;
        button->motionSpeed = 1.0f;
        bowserSlots_buttonObj->work[1] = 1;
    }
}

// Loads the slot machine and its reels.
void bowserSlots_MachineInit(omObjData *obj) {
    SlotReel *reel = bowserSlots_reels;
    s32 model;
    s32 anim;
    s32 i;
    s32 j;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->func = bowserSlots_MachineMain;
    obj->model[0] = ModelRead(0x110000, 0xB9);
    bowserSlots_symbolItems = HuMemAllocTag(5 * sizeof(u16), HmfModelData[obj->model[0]].hmf->memTag);
    for (i = 0; i < 5; i++) {
        bowserSlots_symbolItems[i] = mgItemTbl[i];
    }
    model = obj->model[1] = ModelRead(0x110001, 0x8D);
    HmfModelObjAttrSet(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    anim = bowserSlots_machineAnims[0] = bowserSlots_SpriteLoad(0x11000A);
    obj->model[2] = ModelRead(0x110004, 0xB9);
    HmfModelData[obj->model[2]].motionSpeed = 0.0f;
    HmfModelData[obj->model[2]].motionTime = 0.0f;
    obj->model[3] = ModelRead(0x110005, 0xB9);
    HmfModelData[obj->model[3]].motionSpeed = 0.0f;
    HmfModelData[obj->model[3]].motionTime = 0.0f;
    obj->model[4] = ModelRead(0x110007, 0x9D);
    obj->model[5] = ModelRead(0x110006, 0x9D);
    Hu3DModelPosSet(obj->model[4], 0.0f, 550.0f, -400.0f);
    Hu3DModelVtxBufferCopy(obj->model[4]);
    bowserSlots_WaveModelInit(obj->model[4], obj->model[5]);
    bowserSlots_machineAnims[1] = bowserSlots_SpriteLoad(0x11000B);
    obj->model[6] = bowserSlots_StripBillModelCreate(SprAnimGet(bowserSlots_machineAnims[1]), 1.0f);
    Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    for (i = 0; i < REEL_NUM; i++, reel++) {
        for (j = 0; j < REEL_SYMBOL_NUM; j++) {
            bowserSlots_reelBanks[j] = bowserSlots_SymbolItemGet(bowserSlots_reelSymbols[i][j]);
        }
        reel->model = bowserSlots_ReelModelCreate(model, anim, bowserSlots_reelMeshNames[i], bowserSlots_reelBanks);
        reel->state = REEL_STATE_IDLE;
        reel->timer = -2;
        reel->turnNum = 0;
        reel->stepNum = 0;
        reel->symbol = SYMBOL_NONE;
        reel->pos = -1;
        reel->stopPos = -1;
        reel->unk20 = 0;
        reel->angle = rand8() % 7 * 45.0;
        reel->angleOfs = 135.0f;
        reel->speed = 0.0f;
        reel->accel = 0.0f;
        reel->maxSpeed = 7.0f;
        reel->obj = Hu3DModelObjGroupGet(model, bowserSlots_reelMeshNames[i]);
    }
    bowserSlots_isReach = 0;
    bowserSlots_reachSymbol = SYMBOL_NONE;
    bowserSlots_reachPos = -1;
    bowserSlots_winSymbol = SYMBOL_NONE;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
}

// Runs the slot machine each frame.
void bowserSlots_MachineMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        bowserSlots_ReelUpdate(obj);
        if (obj->work[0] != 0) {
            bowserSlots_LeverUpdate(obj);
        }
        if (obj->work[1] != 0) {
            bowserSlots_DoorUpdate(obj);
        }
    }
    if (obj->work[2] != 0) {
        bowserSlots_BowserUpdate(obj);
    }
}

// Turns and stops the reels.
void bowserSlots_ReelUpdate(omObjData *obj) {
    SlotReel *reel = bowserSlots_reels;
    s32 i;
    s32 pos;

    if (((reel[1].state == REEL_STATE_STOPPED) | (reel[1].state == REEL_STATE_IDLE)) && reel[0].state == REEL_STATE_SPIN
        && reel[0].stepNum > 0) {
        reel[0].maxSpeed = 7.0f;
        reel[0].state = REEL_STATE_START;
        reel[1].state = REEL_STATE_START;
    }
    if (((bowserSlots_reels[2].state == REEL_STATE_STOPPED) | (bowserSlots_reels[2].state == REEL_STATE_IDLE)) && bowserSlots_reels[1].state == REEL_STATE_SPIN
        && bowserSlots_reels[1].stepNum > 0) {
        bowserSlots_reels[2].state = REEL_STATE_START;
    }
    for (i = 0; i < REEL_NUM; i++, reel++) {
        switch (reel->state) {
            case REEL_STATE_STOPPED:
                if (i < 2) {
                    if (reel->timer >= 0) {
                        HuAudFXPlayPlayerChecked(0x128, 1);
                        reel->timer = -2;
                        if (bowserSlots_reels[i + 1].state == REEL_STATE_SPIN) {
                            bowserSlots_reels[i + 1].timer = rand16() % 30 + 870;
                        }
                    }
                } else if (reel->timer >= 0) {
                    if (bowserSlots_reelSound >= 0) {
                        HuAudFXStop(bowserSlots_reelSound);
                        bowserSlots_reelSound = SOUND_NONE;
                    }
                    HuAudFXPlayPlayerChecked(0x128, 1);
                    if (bowserSlots_reachSymbol == bowserSlots_SymbolGetByAngle(i, reel->angle)) {
                        bowserSlots_winSymbol = bowserSlots_reachSymbol;
                        bowserSlots_resultItem = bowserSlots_SymbolItemGet(bowserSlots_winSymbol);
                        if (bowserSlots_SymbolItemGet(bowserSlots_winSymbol) != ITEM_BOWSER_BOMB) {
                            HuAudFXPlayPlayerChecked(0x12A, 3);
                        }
                    } else {
                        bowserSlots_resultItem = -1;
                    }
                    bowserSlots_ButtonPush();
                    bowserSlots_nextSpriteMode = SPRITE_MODE_RESULT;
                    reel->timer = -2;
                }
                if (i == 1 && bowserSlots_isReach == 0) {
                    bowserSlots_isReach = bowserSlots_ReachCheck();
                    if (bowserSlots_isReach != 0) {
                        bowserSlots_nextSpriteMode = SPRITE_MODE_REACH;
                        bowserSlots_newItem = bowserSlots_SymbolItemGet(bowserSlots_reachSymbol);
                    }
                }
                break;
            case REEL_STATE_START:
                if (reel->accel < reel->maxSpeed * 0.1) {
                    reel->accel += reel->maxSpeed * 0.02;
                }
                reel->speed += reel->accel;
                if (reel->speed >= reel->maxSpeed) {
                    reel->speed = reel->maxSpeed;
                    reel->state = REEL_STATE_SPIN;
                }
                /* fallthrough */
            case REEL_STATE_SPIN:
                if (reel->timer >= 0 && --reel->timer == 0) {
                    reel->state = REEL_STATE_STOP_NEXT;
                }
                reel->angle += reel->speed;
                if (reel->angle >= 360.0) {
                    reel->angle -= 360.0;
                    reel->turnNum++;
                }
                if (reel->pos != bowserSlots_PosGet(reel->angle)) {
                    reel->stepNum++;
                }
                break;
            case REEL_STATE_STOP_NEXT:
                reel->angle += reel->speed;
                if (reel->angle >= 360.0) {
                    reel->angle -= 360.0;
                    reel->turnNum++;
                }
                if (reel->pos != bowserSlots_PosGet(reel->angle)) {
                    reel->angle = bowserSlots_AngleGet(reel->angle);
                    reel->speed = 0.0f;
                    reel->state = REEL_STATE_STOPPED;
                    reel->timer = 1;
                }
                break;
            case REEL_STATE_STOP_AT:
                reel->angle += reel->speed;
                if (reel->angle >= 360.0) {
                    reel->angle -= 360.0;
                    reel->turnNum++;
                }
                if (reel->stopPos == bowserSlots_PosGet(reel->angle)) {
                    reel->angle = bowserSlots_AngleGet(reel->angle);
                    reel->speed = 0.0f;
                    reel->state = REEL_STATE_STOPPED;
                    reel->timer = 1;
                }
                break;
            case REEL_STATE_STOP_NOW:
                reel->angle = bowserSlots_AngleGet(reel->angle);
                reel->speed = 0.0f;
                reel->state = REEL_STATE_STOPPED;
                reel->timer = 1;
                break;
        }
        reel->symbol = bowserSlots_SymbolGetByAngle(i, reel->angle);
        reel->pos = bowserSlots_PosGet(reel->angle);
        reel->obj->rot.x = reel->angle + reel->angleOfs + 0.0;
        bowserSlots_ObjMtxSet(reel->obj);
        Hu3DMtxCopy(HmfModelData[reel->model].mtx, reel->obj->mtx);
    }
    if (bowserSlots_isReach != 0) {
        pos = bowserSlots_PosGet(bowserSlots_reels[2].angle);
        for (i = 0; i < REEL_SYMBOL_NUM; i++) {
            if (bowserSlots_reachSymbol == bowserSlots_SymbolGet(2, pos + i)) {
                bowserSlots_reachPos = i;
                break;
            }
        }
        if (bowserSlots_reachPos >= REEL_SYMBOL_NUM) {
            bowserSlots_reachPos = -1;
        }
    }
}

// Moves the lever.
void bowserSlots_LeverUpdate(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->model[3]];

    switch (obj->work[0]) {
        case 1:
            model->motionTime = 0.0f;
            model->motionSpeed = 1.0f;
            model->motionStart = 150.0f;
            HuAudFXPlay(0x126);
            obj->work[0]++;
            break;
        case 2:
            if (model->motionTime >= 45.0) {
                obj->work[0]++;
            }
            break;
        case 3:
            if (model->motionTime >= 110.0) {
                bowserSlots_ReelStart();
                obj->work[0]++;
            }
            break;
        case 4:
            if (model->motionTime >= 150.0) {
                model->motionSpeed = 0.0f;
                model->motionTime = 0.0f;
                model->motionStart = 0.0f;
                obj->work[0] = 0;
            }
            break;
    }
}

// Moves the door of the machine.
void bowserSlots_DoorUpdate(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->model[2]];

    switch (obj->work[1]) {
        case 1:
            model->motionTime = 0.0f;
            model->motionSpeed = 3.0f;
            model->motionStart = 60.0f;
            obj->work[1]++;
            break;
        case 2:
            if (model->motionTime >= 60.0) {
                model->motionSpeed = 0.0f;
                model->motionTime = 60.0f;
                model->motionStart = 60.0f;
                obj->work[1]++;
            }
            break;
        case 4:
            model->motionTime = 60.0f;
            model->motionSpeed = -3.0f;
            model->motionStart = 0.0f;
            obj->work[1]++;
            break;
        case 5:
            if (model->motionTime <= 0.0) {
                model->motionSpeed = 0.0f;
                model->motionTime = 0.0f;
                model->motionStart = 0.0f;
                obj->work[1] = 0;
            }
            break;
    }
}

// Runs the scene for no item: a Bowser figure on a spring neck comes out of the machine and swings.
void bowserSlots_BowserUpdate(omObjData *obj) {
    f32 size;

    switch (obj->work[2]) {
        case 1:
            Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelScaleSet(obj->model[6], 1.5f, 1.5f, 1.5f);
            bowserSlots_waveSpeed = 15.0f;
            bowserSlots_wavePrevAngle = 0;
            bowserSlots_waveAngle = 0;
            bowserSlots_isBowserOut = 0;
            bowserSlots_bowserAngle = 90.0f;
            bowserSlots_bowserSwing = 1.0f;
            obj->work[2]++;
            /* fallthrough */
        case 2:
            if (omPauseChk() + omAllPauseF == 0) {
                bowserSlots_waveAngle += (s32)bowserSlots_waveSpeed;
                if (bowserSlots_waveAngle >= 360) {
                    bowserSlots_waveAngle -= 360;
                }
            }
            size = sindf(bowserSlots_waveAngle);
            if (size < 0.0) {
                size *= -1.0;
            }
            if ((bowserSlots_waveAngle >= 90 && bowserSlots_wavePrevAngle < 90) || (bowserSlots_waveAngle >= 270 && bowserSlots_wavePrevAngle < 270)) {
                bowserSlots_isBowserOut = 1;
            }
            if ((bowserSlots_waveAngle >= 180 && bowserSlots_wavePrevAngle < 180) || (bowserSlots_waveAngle < 90 && bowserSlots_wavePrevAngle > 270)) {
                bowserSlots_bowserAngle += 180.0;
                WRAP_ANGLE(bowserSlots_bowserAngle);
            }
            if (bowserSlots_isBowserOut != 0) {
                size = size * 0.7 + 0.3;
            }
            Hu3DModelVtxBlend(obj->model[4], obj->model[5], size);
            bowserSlots_BowserHeadFollow(obj->model[4], obj->model[6], bowserSlots_bowserAngle, size * bowserSlots_bowserSwing, size);
            bowserSlots_wavePrevAngle = bowserSlots_waveAngle;
            break;
    }
}

// Pulls the lever.
void bowserSlots_LeverStart(void) {
    if (bowserSlots_machineObj->work[0] == 0) {
        bowserSlots_machineObj->work[0] = 1;
    }
}

// Opens the door.
void bowserSlots_DoorOpen(void) {
    if (bowserSlots_machineObj->work[1] == 0) {
        omVibrate(bowserSlots_player, 10, 0, 10);
        bowserSlots_machineObj->work[1] = 1;
    }
}

// Closes the door.
void bowserSlots_DoorClose(void) {
    if (bowserSlots_machineObj->work[1] != 0) {
        bowserSlots_machineObj->work[1] = 4;
    }
}

// Starts the scene for no item.
void bowserSlots_BowserStart(void) {
    if (bowserSlots_machineObj->work[2] == 0) {
        bowserSlots_machineObj->work[2] = 1;
        HuAudFXPlayPlayerChecked(0x12C, 3);
    }
}

// Starts the reels.
void bowserSlots_ReelStart(void) {
    s32 i;

    if (bowserSlots_ReelStopCheck() != 0) {
        bowserSlots_reels[0].maxSpeed = 5.6f;
        bowserSlots_reels[0].state = REEL_STATE_START;
        bowserSlots_reels[0].timer = rand16() % 30 + 870;
        for (i = 1; i < REEL_NUM; i++) {
            bowserSlots_reels[i].timer = -1;
        }
        bowserSlots_isReach = 0;
        bowserSlots_nextSpriteMode = SPRITE_MODE_REELS;
        if (bowserSlots_reelSound < 0) {
            bowserSlots_reelSound = HuAudFXPlayPlayerChecked(0x127, 0);
        }
    }
}

// Stops one reel.
s32 bowserSlots_ReelStop(void) {
    SlotReel *reel = bowserSlots_reels;
    s32 i;
    s32 pos;

    for (i = 0; i < REEL_NUM; i++, reel++) {
        if (reel->state == REEL_STATE_SPIN) {
            if (i < 2) {
                reel->state = REEL_STATE_STOP_NEXT;
            } else if (bowserSlots_isReach == 0) {
                reel->state = REEL_STATE_STOP_NEXT;
            } else {
                pos = bowserSlots_PosGet(reel->angle);
                if (bowserSlots_reachSymbol == bowserSlots_SymbolGet(i, pos)) {
                    if (reel->angle - bowserSlots_AngleGet(reel->angle) < 20.0) {
                        reel->state = REEL_STATE_STOP_NOW;
                        reel->stopPos = pos;
                    } else {
                        reel->state = REEL_STATE_STOP_NEXT;
                    }
                } else if (bowserSlots_reachSymbol == bowserSlots_SymbolGet(i, pos + 1)) {
                    reel->state = REEL_STATE_STOP_AT;
                    reel->stopPos = bowserSlots_StopPosChoose(bowserSlots_reachSymbol, pos, 1);
                } else if (bowserSlots_reachSymbol == bowserSlots_SymbolGet(i, pos + 2)) {
                    reel->state = REEL_STATE_STOP_AT;
                    reel->stopPos = bowserSlots_StopPosChoose(bowserSlots_reachSymbol, pos, 2);
                } else {
                    reel->state = REEL_STATE_STOP_NEXT;
                }
                if (reel->stopPos >= REEL_SYMBOL_NUM) {
                    reel->stopPos -= REEL_SYMBOL_NUM;
                }
            }
            break;
        }
    }
    return i;
}

// Symbol that a reel shows at an angle.
s32 bowserSlots_SymbolGetByAngle(s32 reelNo, f32 angle) {
    s32 i;

    WRAP_ANGLE(angle);
    for (i = 0; i < REEL_SYMBOL_NUM; i++) {
        if (angle < bowserSlots_symbolAngles[i]) {
            break;
        }
    }
    return bowserSlots_reelSymbols[reelNo][i];
}

// Place on the reel (0 to 7) at an angle.
s32 bowserSlots_PosGet(f32 angle) {
    s32 i;

    WRAP_ANGLE(angle);
    for (i = 0; i < REEL_SYMBOL_NUM; i++) {
        if (angle < bowserSlots_symbolAngles[i]) {
            break;
        }
    }
    return i;
}

// Lower angle limit of the place at an angle, where the reel stands exactly.
f32 bowserSlots_AngleGet(f32 angle) {
    s32 i;

    WRAP_ANGLE(angle);
    for (i = 0; i < REEL_SYMBOL_NUM; i++) {
        if (angle < bowserSlots_symbolAngles[i]) {
            break;
        }
    }
    if (i == 0) {
        return 0.0f;
    }
    return bowserSlots_symbolAngles[i - 1];
}

// Symbol at a place of a reel; the place may go over the end.
s32 bowserSlots_SymbolGet(s32 reelNo, s32 pos) {
    if (reelNo >= REEL_NUM) {
        reelNo -= REEL_NUM;
    } else if (reelNo < 0) {
        reelNo += REEL_NUM;
    }
    if (pos >= REEL_SYMBOL_NUM) {
        pos -= REEL_SYMBOL_NUM;
    } else if (pos < 0) {
        pos += REEL_SYMBOL_NUM;
    }
    return bowserSlots_reelSymbols[reelNo][pos];
}

// Chooses where the last reel stops when the needed symbol is one or two places away.
s32 bowserSlots_StopPosChoose(s32 symbol, s32 pos, s32 step) {
    s32 rate = bowserSlots_symbolRates[symbol];

    switch (step) {
        case 1:
            if (rand8() % 100 < rate + (100 - rate) / 2) {
                return pos + 1;
            }
            return pos + 2;
        case 2:
            if (rand8() % 100 < rate) {
                return pos + 3;
            }
            if (rand8() & 1) {
                return pos + 3;
            }
            return pos + 1;
        default:
            return 0;
    }
}

// Checks if the first two reels show the same symbol.
s32 bowserSlots_ReachCheck(void) {
    if (bowserSlots_isReach != 0) {
        return 1;
    }
    if (bowserSlots_reels[0].symbol == bowserSlots_reels[1].symbol && bowserSlots_reels[0].state == REEL_STATE_STOPPED && bowserSlots_reels[1].state == REEL_STATE_STOPPED) {
        bowserSlots_reachSymbol = bowserSlots_reels[0].symbol;
        return 1;
    }
    return 0;
}

// Checks if all reels are turning.
s32 bowserSlots_ReelSpinCheck(void) {
    SlotReel *reel = bowserSlots_reels;
    s32 i;

    for (i = 0; i < REEL_NUM; i++, reel++) {
        if (reel->state != REEL_STATE_SPIN) {
            return 0;
        }
    }
    return 1;
}

// Checks if all reels stand still.
s32 bowserSlots_ReelStopCheck(void) {
    SlotReel *reel = bowserSlots_reels;
    s32 i;

    for (i = 0; i < REEL_NUM; i++, reel++) {
        if ((reel->state != REEL_STATE_STOPPED) & (reel->state != REEL_STATE_IDLE)) {
            return 0;
        }
    }
    return 1;
}

// Loads the pictures of the item, its trail and the sparks.
void bowserSlots_ItemInit(omObjData *obj) {
    HmfModel *model;
    s32 anim;
    s32 i;
    f32 alpha;
    f32 scale;

    obj->func = bowserSlots_ItemMain;
    anim = bowserSlots_itemAnim = bowserSlots_SpriteLoad(0x110009);
    for (i = 0; i < ITEM_SPRITE_NUM; i++) {
        alpha = 1.0 - i * 0.2f;
        obj->model[i] = bowserSlots_BillModelCreate(SprAnimGet(anim), alpha);
        bowserSlots_ModelAttrAdd(obj->model[i], 2, 0x400);
        scale = 1.3 - i * (0.3f / 5);
        Hu3DModelScaleSet(obj->model[i], scale, scale, alpha);
        Hu3DModelTaskModeSet(obj->model[i], 0);
        bowserSlots_BillModelFrameSet(obj->model[i], SprAnimGet(anim), 0);
        Hu3DModelPosSet(obj->model[i], 300.0f, 0.0f, 0.0f);
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    for (i = ITEM_SPRITE_NUM; i < ITEM_MODEL_NUM; i++) {
        obj->model[i] = ModelRead3(0x1001F, bowserSlots_sparkFiles[(i - ITEM_SPRITE_NUM) / 5] | 0x99);
        Hu3DModelTaskModeSet(obj->model[i], 0x800);
        HmfModelObjAttrSet(obj->model[i], 0x600, 0x400);
        model = &HmfModelData[obj->model[i]];
        model->motionTime = 0.0f;
        model->motionSpeed = 1.0f;
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->scale.x = obj->scale.y = 1.3f;
    obj->scale.z = 1.0f;
    obj->work[3] = anim;
}

// Lets the item fly out of the machine to its place above the player.
void bowserSlots_ItemMain(omObjData *obj) {
    HuSprRes *anim;
    HmfModel *model;
    Vec pos;
    f32 rate;
    f32 startRate;
    f32 ctrlX1;
    f32 ctrlY1;
    f32 ctrlX2;
    f32 ctrlY2;
    f32 amp;
    f32 t;
    f32 x;
    f32 y;
    s32 isSpark = 0;
    s32 isWait = 0;
    s32 no;
    s32 bank;
    s32 i;

    if (obj->work[0] != 0) {
        if (bowserSlots_itemSound == SOUND_NONE) {
            bowserSlots_itemSound = HuAudFXPlay(0x12E);
        }
        switch (obj->work[0]) {
            case 1:
                obj->trans.x = bowserSlots_itemStartPos.x;
                obj->trans.y = bowserSlots_itemStartPos.y;
                obj->trans.z = bowserSlots_itemStartPos.z;
                for (i = 0; i < ITEM_TRAIL_NUM; i++) {
                    bowserSlots_itemTrail[i].x = obj->trans.x;
                    bowserSlots_itemTrail[i].y = obj->trans.y;
                    bowserSlots_itemTrail[i].z = obj->trans.z;
                }
                for (i = 0; i < ITEM_SPRITE_NUM; i++) {
                    Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
                }
                bowserSlots_unusedAngle = -30.0f;
                bowserSlots_unusedSpeed = 240.0f;
                obj->work[0]++;
                bowserSlots_itemTimer = 0;
                break;
            case 2:
                rate = (f32)bowserSlots_itemTimer / bowserSlots_itemRiseTime;
                obj->trans.x = LERP(bowserSlots_itemStartPos.x, bowserSlots_itemMiddlePos.x, rate);
                obj->trans.z = LERP(bowserSlots_itemStartPos.z, bowserSlots_itemMiddlePos.z, rate);
                obj->trans.y = bowserSlots_itemStartPos.y + 2.0 * (sindf(rate * 180.0 * 0.85) * 100.0);
                if (bowserSlots_itemTimer > bowserSlots_itemRiseTime * 0.2 && !(bowserSlots_itemTimer & 7)) {
                    isSpark = 1;
                }
                if (bowserSlots_itemTimer == 10) {
                    bowserSlots_ModelAttrSet(-1, -1);
                }
                if (bowserSlots_itemTimer >= bowserSlots_itemRiseTime) {
                    bowserSlots_itemMiddlePos.y = obj->trans.y;
                    obj->work[0]++;
                    bowserSlots_itemTimer = 3;
                }
                break;
            case 3:
                if (!(bowserSlots_itemTimer & 3)) {
                    isSpark = 1;
                }
                amp = 0.0f;
                if (bowserSlots_isCurveUnset != 0) {
                    bowserSlots_curveX[0] = bowserSlots_itemEndPos.x;
                    bowserSlots_curveY[0] = bowserSlots_itemEndPos.y;
                    bowserSlots_curveX[1] = bowserSlots_itemMiddlePos.x;
                    bowserSlots_curveY[1] = bowserSlots_itemMiddlePos.y;
                    bowserSlots_isCurveUnset = 0;
                }
                ctrlX1 = bowserSlots_curveX[0] * 0.5 + 200.0;
                ctrlY1 = bowserSlots_curveY[0] * 0.5 + 60.0;
                ctrlX2 = bowserSlots_curveX[1];
                ctrlY2 = bowserSlots_curveY[1] - 50.0;
                if (bowserSlots_itemTimer >= 0) {
                    t = 1.0 - (f32)bowserSlots_itemTimer / bowserSlots_itemFlyTime;
                    t = (t > 1.0) ? 1.0f : t;
                    // A curve with two control points, but the first one counts twice as much as usual
                    x = bowserSlots_curveX[0] * (1.0 - t) * (1.0 - t) * (1.0 - t) + ctrlX1 * 6.0 * t * (1.0 - t) * (1.0 - t)
                        + ctrlX2 * 3.0 * t * t * (1.0 - t) + t * bowserSlots_curveX[1] * t * t;
                    y = bowserSlots_curveY[0] * (1.0 - t) * (1.0 - t) * (1.0 - t) + ctrlY1 * 3.0 * t * (1.0 - t) * (1.0 - t)
                        + ctrlY2 * 3.0 * t * t * (1.0 - t) + (bowserSlots_curveY[1] + -20.0f) * t * t * t;
                } else {
                    amp = (amp - 0.25 < 8.0) ? 8.0f : amp - 0.25;
                    x = bowserSlots_curveX[1];
                    if (sindf(-bowserSlots_itemTimer * 6.0 + 30.0) < sindf(-bowserSlots_itemTimer * 6.0) * amp) {
                        y = bowserSlots_curveY[1] + -20.0f + sindf(-bowserSlots_itemTimer * 6.0 + 30.0) * amp + 1.0f;
                    } else {
                        y = bowserSlots_curveY[1] + -20.0f + sindf(-bowserSlots_itemTimer * 6.0) * amp + 1.0f;
                    }
                }
                obj->trans.x = x;
                obj->trans.y = y;
                if (bowserSlots_itemTimer <= 10) {
                    startRate = bowserSlots_itemTimer / 10.0f;
                    pos.x = obj->trans.x;
                    pos.y = obj->trans.y;
                    obj->trans.x = LERP(bowserSlots_itemMiddlePos.x, pos.x, startRate);
                    obj->trans.y = LERP(bowserSlots_itemMiddlePos.y, pos.y, startRate);
                }
                if (bowserSlots_itemTimer >= bowserSlots_itemFlyTime) {
                    bowserSlots_DoorClose();
                    obj->trans.x = bowserSlots_curveX[0];
                    obj->trans.y = bowserSlots_curveY[0];
                    obj->work[0]++;
                    bowserSlots_itemTimer = 0;
                }
                break;
            case 4:
                if (bowserSlots_itemTimer >= 45) {
                    bowserSlots_itemTimer -= 45;
                }
                isWait = 1;
                rate = sindf(bowserSlots_itemTimer * 8 - 180) * 1.2 * 20.0;
                obj->trans.y = rate + bowserSlots_itemEndPos.y;
                if (!(bowserSlots_itemTimer & 0xF)) {
                    isSpark = 1;
                }
                break;
        }
        if (bowserSlots_winSymbol >= 0 && obj->work[0] != 0) {
            anim = SprAnimGet(bowserSlots_itemAnim);
            bank = bowserSlots_SymbolItemGet(bowserSlots_winSymbol);
            for (i = 0; i < ITEM_SPRITE_NUM; i++) {
                bowserSlots_BillModelFrameSet(obj->model[i], anim, bank);
                if (i != 0) {
                    no = bowserSlots_itemTrailNo - i;
                    while (no < 0) {
                        no += ITEM_TRAIL_NUM;
                    }
                    Hu3DModelPosSet(obj->model[i], bowserSlots_itemTrail[no].x, bowserSlots_itemTrail[no].y, obj->trans.z - (f32)i * 10.0);
                    if (isWait && bowserSlots_itemTrail[no].x == bowserSlots_itemEndPos.x && bowserSlots_itemTrail[no].y == bowserSlots_itemEndPos.y) {
                        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                }
            }
        }
        if (isSpark) {
            for (i = ITEM_SPRITE_NUM; i < ITEM_MODEL_NUM; i++) {
                model = &HmfModelData[obj->model[i]];
                if (model->attr & 4) {
                    if (!isWait) {
                        model->pos.x = obj->trans.x;
                        model->pos.y = obj->trans.y;
                        model->pos.z = obj->trans.z + 20.0;
                    } else {
                        bowserSlots_sparkNo++;
                        if (bowserSlots_sparkNo >= 4) {
                            bowserSlots_sparkNo -= 4;
                        }
                        model->pos.x = obj->trans.x + bowserSlots_sparkOfsX[bowserSlots_sparkNo];
                        model->pos.y = obj->trans.y + bowserSlots_sparkOfsY[bowserSlots_sparkNo];
                        model->pos.z = obj->trans.z + 20.0;
                    }
                    model->motionSpeed = 1.5f;
                    model->attr &= ~4;
                    break;
                }
            }
        }
        for (i = ITEM_SPRITE_NUM; i < ITEM_MODEL_NUM; i++) {
            model = &HmfModelData[obj->model[i]];
            if (!(model->attr & 4) && model->motionTime >= Hu3DModelMotionMaxTimeGet(obj->model[i])) {
                model->attr |= 4;
                model->motionTime = 0.0f;
            }
        }
        bowserSlots_itemTrail[bowserSlots_itemTrailNo].x = obj->trans.x;
        bowserSlots_itemTrail[bowserSlots_itemTrailNo].y = obj->trans.y;
        bowserSlots_itemTrail[bowserSlots_itemTrailNo].z = obj->trans.z;
        bowserSlots_itemTrailNo++;
        if (bowserSlots_itemTrailNo >= ITEM_TRAIL_NUM) {
            bowserSlots_itemTrailNo = 0;
        }
        bowserSlots_itemTimer = (bowserSlots_itemTimer + 1) & 0x7FFF;
    }
}

// Starts the flight of the item.
void bowserSlots_ItemStart(void) {
    if (bowserSlots_itemObj->work[0] == 0) {
        bowserSlots_itemObj->work[0] = 1;
    }
}

// Item of a symbol.
s32 bowserSlots_SymbolItemGet(s32 symbol) {
    symbol--;
    if (symbol >= 5) {
        symbol = 4;
    }
    if (symbol < 0) {
        symbol = 0;
    }
    return bowserSlots_symbolItems[symbol];
}

// Works out how much each point of the neck moves: the higher, the more.
void bowserSlots_VtxWaveInit(s32 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    s32 vtxNum = hmf->vtxNum;
    Vtx *vtx;
    SlotVtxWave *wave;
    f32 maxY;
    f32 rate;
    s32 i;

    bowserSlots_vtxWaves = HuMemAllocTag(vtxNum * sizeof(SlotVtxWave), hmf->memTag + 1);
    memset(bowserSlots_vtxWaves, 0, vtxNum * sizeof(SlotVtxWave));
    maxY = 0.0f;
    for (i = 0, vtx = hmf->vtx; i < vtxNum; i++, vtx++) {
        if (maxY < vtx->v.ob[1]) {
            maxY = vtx->v.ob[1];
        }
    }
    wave = bowserSlots_vtxWaves;
    for (i = 0, vtx = hmf->vtx; i < vtxNum; i++, wave++, vtx++) {
        rate = vtx->v.ob[1] / maxY;
        wave->rate = rate * rate;
        wave->angle = atan2df(vtx->v.ob[0], -vtx->v.ob[2]);
        WRAP_ANGLE(wave->angle);
    }
}

// Measures the stretched and the folded neck.
void bowserSlots_WaveModelInit(s32 model, s32 targetModel) {
    s32 models[2];
    HmfData *hmf;
    Vtx *vtx;
    s32 vtxNum;
    s32 i;
    s32 j;

    models[0] = model;
    models[1] = targetModel;
    for (i = 0; i < 2; i++) {
        hmf = HmfModelData[models[i]].hmf;
        vtxNum = hmf->vtxNum;
        vtx = hmf->vtx;
        bowserSlots_waveHeights[i] = 0.0f;
        for (j = 0; j < vtxNum; j++, vtx++) {
            if (bowserSlots_waveHeights[i] < vtx->v.ob[1]) {
                bowserSlots_waveHeights[i] = vtx->v.ob[1];
            }
        }
    }
    bowserSlots_VtxWaveInit(model);
}

// Bends the neck to one side.
void bowserSlots_VtxWaveUpdate(s32 model, f32 angle, f32 amp, f32 height) {
    SlotVtxWave *wave = bowserSlots_vtxWaves;
    f32 perDegree = 1 / 180.0f;
    HmfData *hmf = HmfModelData[model].hmf;
    s32 vtxNum = hmf->vtxNum;
    Vtx *vtx = hmf->vtxBuf[Hu3DBufNo];
    f32 diff;
    s32 i;

    for (i = 0; i < vtxNum; i++, vtx++, wave++) {
        vtx->v.ob[0] += sindf(angle) * amp * 100.0 * wave->rate;
        vtx->v.ob[2] += cosdf(angle) * amp * 100.0 * wave->rate;
        diff = 180.0 - bowserSlots_AngleDiff(angle, wave->angle);
        if (diff < 0.0) {
            diff += 360.0;
        }
        if (diff > 180.0) {
            diff = 180.0f;
        }
        vtx->v.ob[1] -= diff * perDegree * wave->rate * height * 100.0;
    }
}

// Bends the neck and puts the head on top of it.
void bowserSlots_BowserHeadFollow(s32 model, s32 topModel, f32 angle, f32 amp, f32 height) {
    HmfModel *base;
    HmfModel *top;
    f32 x;
    f32 z;

    if (topModel != -1) {
        base = &HmfModelData[model];
        top = &HmfModelData[topModel];
        top->pos.x = base->pos.x;
        top->pos.y = base->pos.y;
        top->pos.z = base->pos.z;
        x = sindf(angle) * amp;
        z = cosdf(angle) * amp;
        top->pos.x += x * 100.0 * base->scale.x;
        top->pos.z += z * 100.0 * base->scale.z;
        top->rot.x = z * 30.0;
        top->rot.z = -(x * 30.0);
        top->pos.y += (LERP(bowserSlots_waveHeights[1], bowserSlots_waveHeights[0], height) + -80.0) * base->scale.y;
    }
    bowserSlots_VtxWaveUpdate(model, angle, amp, height);
}

// Builds the model of a reel.
u16 bowserSlots_ReelModelCreate(u16 modelId, u16 animId, char *name, u8 *banks) {
    s32 uv[4][2] = { { 1, 1 }, { 1, 0 }, { 0, 0 }, { 0, 1 } };
    f32 angles[16];
    HmfData *reelHmf;
    HuSprRes *anim;
    HuSprBitmap *frame;
    HmfNodeData *obj;
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    Vtx *src;
    Vtx *dst;
    f32 y;
    f32 z;
    s32 size;
    s32 reelModel;
    s32 vtxNum;
    s32 pos;
    s32 no;
    s32 i;
    s32 j;

    anim = SprAnimGet(animId);
    start = gfx = HuMemAlloc(0x10000);
    reelModel = Hu3DDisplayListModelCreate(0xC1, start, 4);
    reelHmf = HmfModelData[reelModel].hmf;
    reelHmf->objs->attr |= 0x01000000;
    hmf = HmfModelData[modelId].hmf;
    no = Hu3DObjIndexGet(hmf, name);
    vtxNum = hmf->objs[no].vtxNum;
    frame = &anim->images[banks[0]];
    for (i = 0; i < Hu3DBufNum; i++) {
        dst = reelHmf->vtxBuf[i] = HuMemAllocTag(vtxNum * sizeof(Vtx), reelHmf->memTag);
        src = &((Vtx *)hmf->vtx)[hmf->objs[no].vtxStart];
        z = y = 0.0f;
        for (j = 0; j < vtxNum; j++, dst++) {
            dst->v = (src++)->v;
            dst->v.tc[0] = (uv[j & 3][0] * frame->width) << 6;
            dst->v.tc[1] = (uv[j & 3][1] * frame->height) << 6;
            if (i == 0) {
                if ((j & 3) == 0) {
                    z = y = 0.0f;
                }
                y += dst->v.ob[1];
                z += dst->v.ob[2];
                if ((j & 3) == 3) {
                    angles[j >> 2] = atan2df(z * 0.25, y * 0.25);
                    if (angles[j >> 2] < 0.0) {
                        angles[j >> 2] += 360.0;
                    }
                }
            }
        }
    }
    gSPDisplayList(gfx++, osVirtualToPhysical(bowserSlots_billSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_MAGICSQ);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, anim->palette);
    gDPPipeSync(gfx++);
    for (i = 0; i < vtxNum >> 2; i++) {
        pos = 0;
        for (j = 0; j < REEL_SYMBOL_NUM; j++) {
            if (bowserSlots_AngleDiff(angles[i], (7 - j) * 45.0) < 10.0) {
                pos = j;
                break;
            }
        }
        if (pos < 0 || pos >= REEL_SYMBOL_NUM) {
            pos = 7;
        }
        if (banks[pos] >= anim->imageNum) {
            banks[pos] = anim->imageNum - 1;
        }
        frame = &anim->images[banks[pos]];
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(frame->pixels));
        gDPLoadTextureBlock(gfx++, 0x04000000, G_IM_FMT_CI, G_IM_SIZ_8b, frame->width, frame->height, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(&reelHmf->vtxBuf[0][i * 4]));
        gSPVertex(gfx++, 0x01000000, 4, 0);
        gSP2Triangles(gfx++, 0, 2, 1, 0, 0, 3, 2, 0);
    }
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    reelHmf->dispList[0] = HuMemAllocTag(size, reelHmf->memTag);
    bcopy(start, reelHmf->dispList[0], size);
    HuMemFree(start);
    obj = Hu3DModelObjGroupGet(modelId, name);
    HuMtxIdentF(HmfModelData[modelId].mtx);
    HmfModelData[reelModel].mtx[3][0] = obj->mtx[3][0];
    HmfModelData[reelModel].mtx[3][1] = obj->mtx[3][1];
    HmfModelData[reelModel].mtx[3][2] = obj->mtx[3][2];
    return reelModel;
}

// Builds a flat model from a picture cut in strips.
s32 bowserSlots_StripBillModelCreate(HuSprRes *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    u32 num;
    s32 size;
    s32 tmem;
    s32 model;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x4C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr |= 0x01010000;
    num = bowserSlots_SprModelGfxBuild(anim, hmf, 1.0f, 0, 0x64);
    gSPDisplayList(gfx++, osVirtualToPhysical(bowserSlots_billSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        tmem = 0x800;
        if (anim->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->palette);
        }
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        tmem = 0x1000;
    }
    gDPPipeSync(gfx++);
    for (i = 0; i < num; i++) {
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->firstPixels + tmem * i));
        gDPLoadTextureBlock(gfx++, 0x04000000, G_IM_FMT_CI, G_IM_SIZ_8b,
                            anim->images->width, anim->images->height / num, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(&hmf->vtxBuf[0][i * 4]));
        gSPVertex(gfx++, 0x01000000, 4, 0);
        gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[0] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[0], size);
    HuMemFree(start);
    return model;
}

// Builds a flat model from a picture.
s32 bowserSlots_BillModelCreate(HuSprRes *anim, f32 alpha) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x4C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr |= 0x01010000;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x14, Hu3DMallocTag);
    bowserSlots_SprModelGfxBuild(anim, hmf, 1.0f, 0, 0x1E);
    gSPDisplayList(gfx++, osVirtualToPhysical(bowserSlots_billSetupDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    if (anim->palColorNum >= 2) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    } else {
        if (anim->pixelBits & 0x8000) {
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, alpha * 255.0f);
    }
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (anim->pixelBits == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, anim->palette);
        }
        gDPPipeSync(gfx++);
        fmt = G_IM_FMT_CI;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (anim->pixelBits & 0x8000) ? G_IM_FMT_I : G_IM_FMT_RGBA;
    }
    switch (anim->pixelBits & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x04000000, fmt,
                                   anim->images->width, anim->images->height, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x04000000, fmt, G_IM_SIZ_8b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x04000000, fmt, G_IM_SIZ_16b,
                                anim->images->width, anim->images->height, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->vtxBuf[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[0] = hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[0], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hmf->dispList[i + 1] = HuMemAllocTag(0x100, hmf->memTag);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->images->pixels));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
        gSPEndDisplayList(gfx++);
    }
    hmf->dispList[0] = hmf->dispList[Hu3DBufNo + 1];
    return model;
}

// Shows another picture on a flat model.
void bowserSlots_BillModelFrameSet(u16 modelId, HuSprRes *anim, u16 bank) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    Gfx **dispList = hmf->dispList;
    Gfx *gfx = dispList[Hu3DBufNo + 1];

    hmf->dispList[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x04, osVirtualToPhysical(anim->images[bank].pixels));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->dispList[4]));
    gDPPipeSync(&gfx[3]);
    gSPEndDisplayList(&gfx[4]);
}

// Makes a copy of a flat model.
s32 bowserSlots_BillModelCopy(s32 model, s32 srcModel) {
    HmfData *hmf;
    HmfData *srcHmf;

    if (model == -1) {
        model = Hu3DDisplayListModelCreate(0x4C1, NULL, 4);
    }
    hmf = HmfModelData[model].hmf;
    srcHmf = HmfModelData[srcModel].hmf;
    hmf->objs->attr = srcHmf->objs->attr;
    hmf->dispList[0] = srcHmf->dispList[0];
    return model;
}

// Builds the vertices of a flat model. A picture that is too large for one texture is cut in strips;
// returns the number of strips.
s32 bowserSlots_SprModelGfxBuild(HuSprRes *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *dst;
    Vtx *src;
    s32 tmem;
    s32 w;
    s32 h;
    s32 width;
    s32 height;
    s32 size;
    s32 bpp;
    s32 num;
    s32 rows;
    s32 step;
    s32 vtxNum;
    s32 i;
    s32 j;

    if (anim->palColorNum >= 2) {
        tmem = 0x800;
    } else {
        tmem = 0x1000;
    }
    w = anim->images->width;
    h = anim->images->height;
    width = w * 100.0 * scale / 32.0;
    height = h * 100.0 * scale / 32.0;
    bpp = anim->pixelBits & 0x7FFF;
    if ((anim->pixelBits & 0xFFF) == 4) {
        size = ((w + 1) & 0xFFFE) * h * bpp;
    } else {
        size = w * h * anim->pixelBits;
    }
    size /= 8;
    num = size / tmem;
    if (num <= 0) {
        num = 1;
    }
    rows = h / num;
    step = height / num;
    vtxNum = num * 4;
    verts = vtx = HuMemMemoryAllocPerm(vtxNum * sizeof(Vtx));
    memset(verts, 0, vtxNum * sizeof(Vtx));
    for (i = 0; i < num; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(width * 0.5);
        vtx[0].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[0].v.tc[0] = (w - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(width * 0.5);
        vtx[1].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[1].v.tc[0] = (w - 1) * 64;
        vtx[1].v.tc[1] = (rows - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (width * 0.5);
        vtx[2].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (width * 0.5);
        vtx[3].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (rows - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += x;
            vtx[j].v.ob[1] += y;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = verts;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->vtxBuf[i] = HuMemAllocTag(vtxNum * sizeof(Vtx), hmf->memTag);
        dst = hmf->vtxBuf[i];
        src = vtx;
        for (j = 0; j < vtxNum; j++) {
            (dst++)->v = (src++)->v;
        }
    }
    HuMemMemoryFreePerm(verts);
    return num;
}

// Loads a picture file.
u16 bowserSlots_SpriteLoad(s32 file) {
    s16 sprite;
    void *data;

    data = DataRead(file);
    sprite = SprAnimRead(data);
    DataClose(data);
    return sprite;
}

// Clears the table of the model attributes.
void bowserSlots_ModelAttrInit(void) {
    SlotModelAttr *entry = bowserSlots_modelAttrs;
    s32 i;

    for (i = 0; i < MODEL_ATTR_NUM; i++, entry++) {
        entry->model = -1;
        entry->group = -1;
        entry->attr = 0;
    }
}

// Adds a model with its attribute to the table.
void bowserSlots_ModelAttrAdd(s32 model, s32 group, s32 attr) {
    SlotModelAttr *entry = bowserSlots_modelAttrs;
    s32 i;

    for (i = 0; i < MODEL_ATTR_NUM; i++, entry++) {
        if (entry->model == -1) {
            entry->model = model;
            entry->group = group;
            if (attr == -1) {
                entry->attr = 0;
            } else {
                entry->attr = attr;
            }
            break;
        }
    }
}

// Sets the attribute of the models of a group (-1 all); attr -1 takes the one in the table.
void bowserSlots_ModelAttrSet(s32 group, s32 attr) {
    SlotModelAttr *entry = bowserSlots_modelAttrs;
    s32 i;

    for (i = 0; i < MODEL_ATTR_NUM; i++, entry++) {
        if (entry->model == -1 || entry->group == -1) {
            continue;
        }
        if ((entry->group != group) & (group != -1)) {
            continue;
        }
        if (attr == -1) {
            Hu3DModelTaskModeSet(entry->model, entry->attr);
        } else {
            Hu3DModelTaskModeSet(entry->model, attr);
        }
    }
}

// Creates the pictures of the item on the screen.
void bowserSlots_SpriteInit(void) {
    SlotSprite *sprite;
    void *data;
    s32 i;

    data = DataRead(0x11000E);
    bowserSlots_spriteAnim = SprAnimRead(data);
    DataClose(data);
    bowserSlots_spriteGroup = SprCreate(SLOT_SPRITE_NUM, 0);
    sprite = bowserSlots_sprites;
    for (i = 0; i < SLOT_SPRITE_NUM; i++, sprite++) {
        sprite->flags = 0;
        sprite->bank = 0;
        sprite->kind = 0;
        sprite->state = 0;
        sprite->unk04 = sprite->unk08 = sprite->unk0C = 0.0f;
        sprite->x = sprite->y = 0.0f;
        sprite->scaleX = sprite->scaleY = 1.0f;
        sprite->rot = 0.0f;
        sprite->alpha = 1.0f;
        sprite->fromX = sprite->fromY = sprite->fromScaleX = sprite->fromScaleY = 0.0f;
        sprite->symbol = 0;
        sprite->timer = sprite->step = 0;
        sprite->delay = sprite->isStarted = sprite->unk42 = sprite->unk44 = 0;
        SprAnimSet(bowserSlots_spriteGroup, i, bowserSlots_spriteAnim, 0);
        SprPosSet(bowserSlots_spriteGroup, i, 160, 120);
        SprScaleSet(bowserSlots_spriteGroup, i, 1.0f, 1.0f);
        HuSprAlphaSet(bowserSlots_spriteGroup, i, 0x100);
        SprAttrSet(bowserSlots_spriteGroup, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(bowserSlots_spriteGroup, i, HUSPR_ANM_STOP);
    }
    bowserSlots_spriteMode = bowserSlots_nextSpriteMode;
    bowserSlots_newItem = bowserSlots_lastItem = -1;
    bowserSlots_isItemShown = bowserSlots_burstTimer = 0;
    bowserSlots_appearState = 0;
    bowserSlots_spriteTimer = -1;
}

// Updates the pictures of the item on the screen.
void bowserSlots_SpriteUpdate(void) {
    SlotSprite *sprite = bowserSlots_sprites;
    s32 i;

    for (i = 0; i < SLOT_SPRITE_NUM; i++, sprite++) {
        if ((sprite->flags & 0xC0) == 0xC0) {
            SprAttrReset(bowserSlots_spriteGroup, i, HUSPR_ATTR_DISPOFF);
            SprBankSet(bowserSlots_spriteGroup, i, sprite->bank);
            SprPosSet(bowserSlots_spriteGroup, i, sprite->x + 160.0f, sprite->y + 120.0f);
            SprScaleSet(bowserSlots_spriteGroup, i, sprite->scaleX, sprite->scaleY);
            HuSprAlphaSet(bowserSlots_spriteGroup, i, (s32)(sprite->alpha * 256.0f));
            SprRotSet(bowserSlots_spriteGroup, i, sprite->rot);
        } else {
            SprAttrSet(bowserSlots_spriteGroup, i, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Shows the item in front of the reels: when two reels are equal, and when it was won.
void bowserSlots_SymbolSpriteMain(void) {
    f32 pos[3][2];
    SlotSprite *sprite;
    SlotSprite *cur;
    SlotAppearPos *appearPos;
    SlotAppearPos (*table)[3];
    s32 row;
    f32 alpha;
    s16 isNew;
    s16 kind;
    s16 symbol;
    s32 bank;
    s32 no;
    s32 i;

    bowserSlots_ScreenPosGet(0, &bowserSlots_symbolPosLeft, pos[0]);
    bowserSlots_ScreenPosGet(0, &bowserSlots_symbolPosMiddle, pos[1]);
    bowserSlots_ScreenPosGet(0, &bowserSlots_symbolPosRight, pos[2]);
    isNew = 0;
    if (bowserSlots_nextSpriteMode != bowserSlots_spriteMode) {
        bowserSlots_spriteMode = bowserSlots_nextSpriteMode;
        switch (bowserSlots_nextSpriteMode) {
            case SPRITE_MODE_REACH:
                bowserSlots_appearState = 0;
                break;
            case SPRITE_MODE_NONE:
            case SPRITE_MODE_REELS:
                bowserSlots_isItemShown = 0;
                break;
            case SPRITE_MODE_RESULT:
                if (bowserSlots_resultItem < 0) {
                    bowserSlots_appearState = -1;
                } else {
                    if (bowserSlots_isItemShown == 0) {
                        bowserSlots_newItem = bowserSlots_resultItem;
                    }
                    bowserSlots_lastItem = bowserSlots_resultItem;
                    bowserSlots_burstTimer = 20;
                }
                break;
        }
    }
    if (bowserSlots_newItem >= 0 && bowserSlots_isItemShown == 0) {
        symbol = bowserSlots_newItem;
        kind = bowserSlots_itemSprites[symbol].kind;
        bank = bowserSlots_itemSprites[symbol].bank;
        sprite = bowserSlots_sprites;
        for (i = 0; i < bowserSlots_appearParams[kind].num; sprite++, i++) {
            no = i % 3;
            sprite->flags = 0xC0;
            sprite->kind = kind;
            sprite->bank = bank;
            sprite->state = SLOT_SPRITE_APPEAR;
            sprite->symbol = symbol;
            if (bowserSlots_appearPos[kind][0].x == SLOT_POS_FROM_MODEL) {
                sprite->fromX = sprite->x = pos[no][0];
                sprite->fromY = sprite->y = pos[no][1];
            } else {
                row = kind;
                table = bowserSlots_appearPos;
                appearPos = table[row];
                sprite->fromX = sprite->x = appearPos[no].x * 10.0;
                sprite->fromY = sprite->y = appearPos[no].y * 10.0;
            }
            sprite->alpha = bowserSlots_appearParams[kind].alpha * 0.1;
            sprite->fromScaleX = sprite->scaleX = bowserSlots_appearParams[kind].scaleX * 0.1;
            sprite->fromScaleY = sprite->scaleY = bowserSlots_appearParams[kind].scaleY * 0.1;
            sprite->rot = 0.0f;
            sprite->timer = sprite->step = 0;
            sprite->delay = sprite->isStarted = sprite->unk42 = sprite->unk44 = 0;
        }
        for (; i < SLOT_SPRITE_NUM; i++) {
            bowserSlots_sprites[i].flags = 0;
        }
        isNew = 1;
        bowserSlots_spriteTimer = -1;
        bowserSlots_isItemShown = 1;
        HuAudFXPlayPlayerChecked(0x129, 2);
    } else if (bowserSlots_burstTimer != 0) {
        for (i = 0; i < 3; i++) {
            if (bowserSlots_sprites[i].state != SLOT_SPRITE_SHOW) {
                break;
            }
        }
        if (i >= 3 && --bowserSlots_burstTimer == 0) {
            if (bowserSlots_spriteTimer & 0x1F) {
                bowserSlots_burstTimer++;
            } else {
                sprite = bowserSlots_sprites;
                for (i = 0; i < 3; i++, sprite++) {
                    sprite->state = SLOT_SPRITE_BURST;
                    sprite->timer = sprite->step = 0;
                }
                for (; i < SLOT_SPRITE_NUM; i++) {
                    bowserSlots_sprites[i].flags = 0;
                }
                bowserSlots_lastItem = -1;
            }
        }
    }
    if (bowserSlots_spriteTimer >= 0) {
        bowserSlots_spriteTimer = (bowserSlots_spriteTimer + 1) & 0x7FFF;
    }
    sprite = bowserSlots_sprites;
    for (i = 0; i < SLOT_SPRITE_NUM; i++) {
        cur = &sprite[i];
        if (cur->flags == 0) {
            continue;
        }
        cur->timer++;
        if (cur->state == SLOT_SPRITE_APPEAR) {
            kind = 0; /* 1 when the sprite has arrived */
            if (i % 3 == 2 && bowserSlots_appearState < 0) {
                cur->flags = 0;
            }
            if ((cur->isStarted == 0 || cur->delay != 0) && bowserSlots_appearState < 0) {
                cur->flags = 0;
                continue;
            }
            if (!isNew) {
                if (cur->isStarted == 0) {
                    if ((bowserSlots_reels[i % 3].state == REEL_STATE_STOPPED) | (bowserSlots_reels[i % 3].state == REEL_STATE_IDLE)) {
                        cur->isStarted++;
                    }
                    continue;
                }
                if (cur->delay != 0) {
                    cur->delay--;
                    continue;
                }
                alpha = cur->alpha + 0.1;
                if (alpha >= 1.0) {
                    alpha = 1.0f;
                    cur->step++;
                    kind = 1;
                }
                cur->alpha = alpha;
            }
            alpha = cur->alpha;
            switch (cur->kind) {
                case 0:
                case 1:
                    if (isNew) {
                        if (i >= 3) {
                            cur->delay = 5;
                        } else {
                            cur->delay = 0;
                        }
                        continue;
                    }
                    no = i % 3;
                    cur->x = (pos[no][0] - cur->fromX) * alpha + cur->fromX;
                    cur->y = (pos[no][1] - cur->fromY) * alpha + cur->fromY;
                    /* fallthrough */
                case 2:
                case 3:
                    cur->scaleX = cur->fromScaleX + (1.0 - cur->fromScaleX) * alpha;
                    cur->scaleY = cur->fromScaleY + (1.0 - cur->fromScaleY) * alpha;
                    break;
            }
            if (kind != 0) {
                cur->state = SLOT_SPRITE_SHOW;
                if (i < 3) {
                    cur->kind = bowserSlots_itemSprites[cur->symbol].showKind;
                } else {
                    cur->kind = 0;
                }
                if (bowserSlots_spriteTimer < 0) {
                    bowserSlots_spriteTimer = 0;
                }
                cur->timer = bowserSlots_spriteTimer;
                cur->step = 0;
            }
        } else if (cur->state == SLOT_SPRITE_SHOW) {
            if (cur->step == 0) {
                cur->alpha = 0.8f;
                cur->step++;
                cur->scaleX = cur->scaleY = 1.0f;
            }
            switch (cur->kind) {
                case 0:
                    cur->alpha = (f32)(bowserSlots_spriteTimer & 0xF) / 16.0 * 0.6 + 0.2;
                    cur->rot = sindf((bowserSlots_spriteTimer & 0x1F) * 360.0 / 32.0) * 15.0;
                    break;
                case 1:
                    cur->scaleX = cur->scaleY = sindf((bowserSlots_spriteTimer & 0xF) * 90.0 / 16.0) * 0.6 + 1.0;
                    cur->alpha = (1.0 - (f32)(bowserSlots_spriteTimer & 0xF) / 16.0) * 0.8;
                    cur->rot = sindf((bowserSlots_spriteTimer & 0x1F) * 360.0 / 32.0) * 15.0;
                    break;
                case 2:
                    cur->rot = sindf((bowserSlots_spriteTimer & 0xF) * 360.0 / 16.0) * 30.0;
                    break;
                case 3:
                    cur->scaleY = (cosdf((bowserSlots_spriteTimer & 0xF) * 360.0 / 16.0 - 90.0) + 1.0) * 0.15 + 1.0;
                    break;
                case 4:
                    cur->rot = sindf((bowserSlots_spriteTimer & 0x1F) * 360.0 / 32.0) * 30.0;
                    cur->scaleY = (cosdf((bowserSlots_spriteTimer & 0xF) * 360.0 / 16.0 - 90.0) + 1.0) * 0.15 + 1.0;
                    break;
            }
            if (bowserSlots_appearState < 0) {
                if (i % 3 == 2) {
                    cur->flags = 0;
                } else {
                    cur->state = SLOT_SPRITE_VANISH;
                    cur->step = 0;
                }
            }
        } else if (cur->state == SLOT_SPRITE_BURST) {
            if (cur->step == 0) {
                if (i >= 3) {
                    cur->flags = 0;
                }
                cur->step++;
                cur->alpha = 0.8f;
                cur->scaleX = cur->scaleY = 1.0f;
                cur->rot = 0.0f;
                cur->fromX = cur->fromY = 1.0f;
                cur->timer = 0;
            }
            if (cur->timer >= i * 2) {
                cur->scaleX = cur->scaleY = cur->fromY;
                cur->fromY += 0.2;
                cur->alpha = cur->fromX * 0.8;
                cur->fromX -= 0.1;
                if (cur->fromX <= 0.0f) {
                    cur->flags = 0;
                }
            }
        } else if (cur->state == SLOT_SPRITE_VANISH) {
            if (cur->step == 0) {
                if (i >= 3) {
                    cur->flags = 0;
                }
                cur->step++;
                cur->alpha = 0.8f;
                cur->scaleX = cur->scaleY = 1.0f;
                cur->rot = 0.0f;
                cur->fromX = 1.0f;
            }
            cur->alpha = cur->fromX * 0.8;
            cur->scaleY = cur->fromX;
            cur->fromX -= 0.2;
            if (cur->fromX <= 0.0f) {
                cur->flags = 0;
            }
        }
    }
    bowserSlots_SpriteUpdate();
}

// Builds the matrix of an object.
void bowserSlots_ObjMtxSet(HmfNodeData *obj) {
    f32 x = obj->mtx[3][0];
    f32 y = obj->mtx[3][1];
    f32 z = obj->mtx[3][2];

    HuMtxIdentF(obj->mtx);
    obj->mtx[3][0] = x;
    obj->mtx[3][1] = y;
    obj->mtx[3][2] = z;
    Hu3DMtxRotApply(obj->mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DMtxScaleApply(obj->mtx, obj->scale.x, obj->scale.y, obj->scale.z);
}

// Brings an angle into one turn.
void bowserSlots_AngleWrap(Vec *rot) {
    WRAP_ANGLE(rot->x);
    WRAP_ANGLE(rot->y);
    WRAP_ANGLE(rot->z);
}

// Difference between two angles.
f32 bowserSlots_AngleDiff(f32 from, f32 to) {
    f32 diff = to - from;

    WRAP_ANGLE(diff);
    if (diff >= 180.0) {
        diff = 360.0 - diff;
    }
    return diff;
}

// Random choice by the level of the computer.
s32 bowserSlots_CpuRandom(void) {
    u8 value = rand8() % 100;
    s16 sum;
    s16 i;

    for (i = 0, sum = 0; i < 4; i++) {
        sum += mgItemOddsTbl[i];
        if (value < sum) {
            break;
        }
    }
    return i + 1;
}

// Position on the screen of a point in the world.
void bowserSlots_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos) {
    HuCamera *camera = &gCameraList[camNo];
    f32 view[3];
    f32 mtx[4][4];
    f32 rate;
    f32 depth;

    HuMtxLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x,
                  camera->up.y, camera->up.z);
    bowserSlots_MtxVecApply(mtx, pos->x, pos->y, pos->z, view);
    rate = sindf(camera->fov * 0.5);
    rate /= cosdf(camera->fov * 0.5);
    depth = rate * view[2];
    if (depth < 0.0f) {
        depth = -depth;
    }
    screenPos[0] = camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * view[0] / depth * 0.75;
    screenPos[1] = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -view[1] / depth;
}

// Applies a matrix to a point.
void bowserSlots_MtxVecApply(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}
