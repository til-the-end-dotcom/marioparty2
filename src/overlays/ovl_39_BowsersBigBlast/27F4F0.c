/*
 * Bowser's Big Blast, 4 players. Five plungers stand in a row and one of them sets off the bomb. The players press one
 * in turn, with 10 seconds each. Who presses the wrong one flies off; then the plungers are shuffled for the rest,
 * with one less. The last player wins.
 *
 * BlastState holds a state for every part: game (whole game), step (turns), camera, bomb, buttons and arm (the
 * machine that brings the bomb). The parts wait for each other by reading these states.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/util.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/pause.h"
#include "libfuncs.h"
#include "game/careffect.h"
#include "game/gamework_data.h"

#define BUTTON_NUM 5
#define STICK_MOVE 70
#define PLAYER(obj) ((MgPlayerData *)(obj)->data)
#define SPR_MODEL(no) (&HmfModelData[HmfSprData[no].model])
#define GET_BLAST_PLAYER(player, obj)                                        \
    do {                                                                     \
        (player) = &bowsersBigBlast_players[(obj)->work[0]];       \
    } while (0)
#define FREEZE_FRAME() (omPauseChk() + omAllPauseF != 0)
#define LERP(start, end, t) (((end) - (start)) * (t) + (start))

// BlastState.game
enum BLAST_GAME {
    GAME_WAIT,
    GAME_START,
    GAME_CHOOSE, // a player chooses, the time runs
    GAME_PUSHED, // a plunger was pressed
    GAME_FINISH, // one player is left
    GAME_RESULT
};

// BlastState.step
enum BLAST_STEP {
    STEP_STOP,
    STEP_LINE_UP, // the players come in
    STEP_TURNS,
    STEP_START_TEXT
};

// BlastState.camera
enum BLAST_CAMERA {
    CAMERA_INIT,
    CAMERA_ZOOM_IN,
    CAMERA_PLAY, // shakes when the bomb explodes
    CAMERA_WINNER, // never set
    CAMERA_STILL
};

// BlastState.bomb
enum BLAST_BOMB {
    BOMB_WAIT,
    BOMB_PUFF, // the right plunger was pressed, the bomb only snorts
    BOMB_COUNT, // the eyes change four times before the explosion
    BOMB_EXPLODE,
    BOMB_RESET
};

// BlastState.buttons
enum BLAST_BUTTONS {
    BUTTONS_WAIT,
    BUTTONS_PUSH,
    BUTTONS_RESET,
    BUTTONS_RISE,
    BUTTONS_SINK_WAIT,
    BUTTONS_SINK
};

// BlastState.arm: the machine that brings the bomb
enum BLAST_ARM {
    ARM_WAIT,
    ARM_LOWER,
    ARM_PAUSE,
    ARM_TURN,
    ARM_OPEN,
    ARM_RAISE
};

// BlastState.music
enum BLAST_MUSIC {
    MUSIC_NONE,
    MUSIC_START,
    MUSIC_JINGLE, // after a plunger was pressed
    MUSIC_STOP, // the last bomb
    MUSIC_WAIT,
    MUSIC_WAIT_END,
    MUSIC_FADE_IN // never set
};

// BlastPlayer.state
enum BLAST_PLAYER_STATE {
    PLAYER_QUEUE,
    PLAYER_CHOOSE,
    PLAYER_GO_RIGHT,
    PLAYER_GO_LEFT,
    PLAYER_TURN_FRONT,
    PLAYER_COME, // to the plungers
    PLAYER_GO_BACK, // to the end of the line
    PLAYER_PUSH,
    PLAYER_BLOWN_AWAY,
    PLAYER_WON,
    PLAYER_OUT
};

// bowsersBigBlast_PushStep: what happens after a plunger was pressed
enum BLAST_PUSH_STEP {
    PUSH_START,
    PUSH_DOWN,
    PUSH_HOLD,
    PUSH_LET_GO,
    PUSH_TURN, // to the bomb
    PUSH_CHECK,
    PUSH_SAFE,
    PUSH_WAIT,
    PUSH_HIT
};

typedef struct BlastThrow {
    /* 0x00 */ f32 time;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 rotX;
} BlastThrow;

typedef struct BlastState {
    /* 0x0 */ f32 timer;
    /* 0x4 */ u8 game;
    /* 0x5 */ u8 music;
    /* 0x6 */ u8 camera;
    /* 0x7 */ u8 bomb;
    /* 0x8 */ u8 buttons;
    /* 0x9 */ u8 fade;
    /* 0xA */ u8 arm;
    /* 0xB */ u8 step;
    /* 0xC */ u8 shake;
} BlastState; // sizeof 0x10

typedef struct BlastCamKey {
    /* 0x00 */ f32 time;
    /* 0x04 */ f32 dist;
    /* 0x08 */ Vec center;
    /* 0x14 */ Vec rot;
} BlastCamKey; // sizeof 0x20

typedef struct BlastPuff {
    /* 0x0 */ u8 group;
    /* 0x1 */ u8 sprite;
    /* 0x2 */ u8 active;
    /* 0x3 */ s8 timer;
} BlastPuff; // sizeof 0x4

typedef struct BlastPlayer {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 order;
    /* 0x2 */ u8 button;
    /* 0x4 */ f32 rotY;
    /* 0x8 */ u8 hit;
    /* 0x9 */ u8 pressed;
} BlastPlayer; // sizeof 0xC

extern BlastThrow bowsersBigBlast_Throw; // how the player flies away
extern omObjData *bowsersBigBlast_BombObj; // the bomb with Bowser's face
extern u8 bowsersBigBlast_TimerShowF; // is the timer of this turn on the screen
extern u8 bowsersBigBlast_ObjCount; // number for the next object
extern f32 bowsersBigBlast_ButtonX[]; // x of the plungers, from right to left
extern u8 bowsersBigBlast_ButtonRight; // rightmost plunger that is still up
extern u8 bowsersBigBlast_ButtonLeft; // leftmost plunger that is still up
extern u8 bowsersBigBlast_ButtonFadeNo; // plunger that fades
extern f32 bowsersBigBlast_QueueX[]; // x of the players who wait
extern u8 bowsersBigBlast_BlockCount; // number for the next block
extern f32 bowsersBigBlast_SmokeScale[]; // sizes of the smoke
extern u8 bowsersBigBlast_BombEyeNo; // which picture of the eyes comes next, 1 to 4
extern u8 bowsersBigBlast_BombEyeBounce; // how often that picture has bounced
extern f32 bowsersBigBlast_BombEyeScroll; // how far the texture of the eyes has moved
extern f32 bowsersBigBlast_BombEyeSpeed; // speed of that move
extern u8 bowsersBigBlast_BombTimer; // frames of the move of the bomb
extern u8 bowsersBigBlast_BombSoundF; // frames of the move of the bomb
extern u8 bowsersBigBlast_ArmSoundF; // was the sound of this step played
extern u8 bowsersBigBlast_ArmFirstF; // is it the first round
extern u8 bowsersBigBlast_ArmTimer; // frames of the move of the arm
extern u8 bowsersBigBlast_ArmBombTimer; // frames of the move of the bomb with it
extern u8 bowsersBigBlast_ButtonAnimTimer; // frames of the plungers
extern u8 bowsersBigBlast_ButtonSoundF; // was the sound of the plungers played
extern u8 bowsersBigBlast_ButtonAlpha; // alpha of the plunger that fades
extern u8 bowsersBigBlast_ComButton[]; // plunger each computer player goes to
extern u8 bowsersBigBlast_PushStep; // step of pressing a plunger (BLAST_PUSH_STEP)
extern u8 bowsersBigBlast_PushTimer; // frames of that step
extern u8 bowsersBigBlast_PushTurnTimer; // frames in which the player turns
extern u8 bowsersBigBlast_TurnTimer; // frames in which the player turns back
extern s32 bowsersBigBlast_JingleNo; // the jingle after a plunger was pressed, or -1
extern u8 bowsersBigBlast_MusicTimer; // frames until it plays
extern u8 bowsersBigBlast_MainTimer; // frames of the main part
extern u8 bowsersBigBlast_JinglePauseF; // did the pause stop the jingle
extern s8 bowsersBigBlast_ShakeTbl[]; // how the camera shakes
extern f32 bowsersBigBlast_CameraRate; // part of the move of the camera that is done
extern f32 bowsersBigBlast_CameraTimer; // frames of the move of the camera
extern BlastState *bowsersBigBlast_state;
extern BlastCamKey *bowsersBigBlast_CameraKeys; // places of the camera
extern BlastPuff *bowsersBigBlast_Puffs; // the two puffs of steam from the bomb
extern u16 bowsersBigBlast_ButtonSprites[]; // the plungers
extern u8 bowsersBigBlast_BombButton; // plunger that sets off the bomb
extern u8 bowsersBigBlast_buttonUp[];
extern u8 bowsersBigBlast_ButtonCount; // how many plungers are up
extern u8 bowsersBigBlast_PushedButton; // plunger that was pushed last
extern u8 bowsersBigBlast_PushedCharacter; // character who pushed it
extern u8 bowsersBigBlast_OrderTbl[]; // order of the players
extern BlastPlayer *bowsersBigBlast_players;
extern u8 bowsersBigBlast_TurnStartF; // did the turn begin
extern u8 bowsersBigBlast_OutCount; // how many players are out
extern u8 bowsersBigBlast_WinnerNo; // the last player left
extern u8 bowsersBigBlast_ButtonShowF; // are the plungers up
extern u8 bowsersBigBlast_ChooseF; // may the player choose already
extern u8 bowsersBigBlast_ComHitChance; // added to the chance in percent that a computer player picks the wrong plunger; grows when nobody was hit
extern u8 bowsersBigBlast_PushedPlayer; // player who pressed a plunger last
extern s8 bowsersBigBlast_PlaceLeft; // place of the next player who is out: 3, 2, 1
extern u8 bowsersBigBlast_SmokeModels[]; // models of the smoke

void bowsersBigBlast_Init(void);
void bowsersBigBlast_PadClear(s32 padNo);
void bowsersBigBlast_Exit(omObjData *);
void bowsersBigBlast_ExitWait(omObjData *obj);
void bowsersBigBlast_QuitCheck(omObjData *obj);
u8 bowsersBigBlast_LerpTimer(f32 *out, u8 *timer, f32 start, f32 end, f32 duration);
void bowsersBigBlast_ArmInit(omObjData *obj);
void bowsersBigBlast_BombInit(omObjData *obj);
void bowsersBigBlast_ButtonInit(omObjData *obj);
void bowsersBigBlast_ButtonLabelInit(omObjData *obj);
void bowsersBigBlast_StageCreate(void);
void bowsersBigBlast_SmokeInit(void);
void bowsersBigBlast_InitWork(omObjData *obj);
void bowsersBigBlast_Main(omObjData *obj);
void bowsersBigBlast_PlayerInit(omObjData *obj);
void bowsersBigBlast_FloorInit(omObjData *obj);
void bowsersBigBlast_StageInit(omObjData *obj);
void bowsersBigBlast_BlockInit(omObjData *obj);
void osSyncPrintf(const char *, ...);
void bowsersBigBlast_ButtonFindEnds(void);
void bowsersBigBlast_CameraMain(void);
f32 bowsersBigBlast_Bezier(f32 t, f32 p0, f32 p1, f32 p2);

// Overlay entry: calls bowsersBigBlast_Init.
void bowsersBigBlast_OvlEntry(void) {
    bowsersBigBlast_Init();
}

// Empty function of objects that do nothing.
void bowsersBigBlast_ObjNop(omObjData *obj) {
}

// Loads the model of a collision object.
void bowsersBigBlast_ObjSetup(omObjData *obj, s32 file, f32 x, f32 y, f32 z, s32 attr, u8 hasModel) {
    MgObjWork *work;

    if (hasModel != 0) {
        obj->model[0] = ModelRead3(file | 0x490000, attr);
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->work[0] = hasModel;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = bowsersBigBlast_ObjCount++;
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorGripSet(obj, 10.0f);
    obj->func = bowsersBigBlast_ObjNop;
}

// Collision floor.
void bowsersBigBlast_FloorInit(omObjData *obj) {
    s32 attr = 0x99;

    bowsersBigBlast_ObjSetup(obj, 0, 0.0f, 0.0f, 0.0f, attr, 0);
    MgObjBoxSet(obj, 0.0f, -2000.0f, -1000.0f, 1000.0f, 1000.0f);
}

// Loads the stage.
void bowsersBigBlast_StageInit(omObjData *obj) {
    s32 attr = 0xB9;

    bowsersBigBlast_ObjSetup(obj, 0, 0.0f, 0.0f, 0.0f, attr, 1);
    obj->model[1] = ModelRead3(0x490009, 0xA9);
    HmfModelData[obj->model[1]].pos.x = 0.0f;
    HmfModelData[obj->model[1]].pos.y = 10.0f;
    HmfModelData[obj->model[1]].pos.z = 375.0f;
    Hu3DModelColorChangeInit(obj->model[1]);
    Hu3DModelTPLvlSet(obj->model[1], 150);
    MgObjBoxWallSet(obj, 150.0f, 150.0f, -450.0f, -125.0f, 450.0f, 125.0f);
}

// One of the four small floors of the players.
void bowsersBigBlast_BlockInit(omObjData *obj) {
    u8 numbers[4] = { 2, 3, 4, 5 };
    s32 attr = 0x99;

    bowsersBigBlast_ObjSetup(obj, 10, 0.0f, 0.0f, 0.0f, attr, numbers[bowsersBigBlast_BlockCount++]);
    MgObjBoxWallSet(obj, 0.0f, 150.0f, -100.0f, -100.0f, 100.0f, 100.0f);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

// Creates the floor, the stage and the four small floors.
void bowsersBigBlast_StageCreate(void) {
    u8 i;

    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(100, 0, 0, -1, bowsersBigBlast_FloorInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(100, 2, 0, -1, bowsersBigBlast_StageInit);
    for (i = 0; i < 4; i++) {
        MgFloorObjs[MgFloorObjNum++] = omAddObj(100, 1, 0, -1, bowsersBigBlast_BlockInit);
    }
}

// Loads three copies of the effect model 0x10013.
void bowsersBigBlast_SmokeInit(void) {
    s32 attr = 0x99;
    HmfModel *model;
    u8 i;

    for (i = 0; i < 3; i++) {
        bowsersBigBlast_SmokeModels[i] = ModelRead3(0x10013, attr);
        Hu3DModelAttrChange(bowsersBigBlast_SmokeModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        model = &HmfModelData[bowsersBigBlast_SmokeModels[i]];
        model->motionTime = 0.0f;
        model->motionSpeed = 0.0f;
        if (model->hmf->colorMotion != NULL) {
            model->hmf->colorMotion->time = 0.0f;
        }
    }
}

// Hides an effect whose motion has ended.
void bowsersBigBlast_SmokeMain(void) {
    HmfModel *model;
    u8 i;

    for (i = 0; i < 3; i++) {
        model = &HmfModelData[bowsersBigBlast_SmokeModels[i]];
        if (Hu3DModelMotionMaxTimeGet(bowsersBigBlast_SmokeModels[i]) <= model->motionTime) {
            Hu3DModelAttrChange(bowsersBigBlast_SmokeModels[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            model->motionTime = 0.0f;
            model->motionSpeed = 0.0f;
            if (model->hmf->colorMotion != NULL) {
                model->hmf->colorMotion->time = 0.0f;
            }
        }
    }
}

// Starts a free effect at a position.
void bowsersBigBlast_SmokeStart(f32 x, f32 y, f32 z, u8 type) {
    HmfModel *model;
    f32 scale;
    u8 i;

    for (i = 0; i < 3; i++) {
        model = &HmfModelData[bowsersBigBlast_SmokeModels[i]];
        if (model->attr & 4) {
            scale = bowsersBigBlast_SmokeScale[type];
            Hu3DModelAttrChange(bowsersBigBlast_SmokeModels[i], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(bowsersBigBlast_SmokeModels[i], x, y, z);
            Hu3DModelScaleSet(bowsersBigBlast_SmokeModels[i], scale, scale, scale);
            model->motionSpeed = 1.0f;
            break;
        }
    }
}

// Creates the two puffs of steam.
void bowsersBigBlast_PuffInit(void) {
    BlastPuff *puff;
    u8 i;

    for (i = 0; i < 2; i++) {
        puff = &bowsersBigBlast_Puffs[i];
        puff->sprite = espFileLoad(0x490010);
        puff->group = SprCreate(1, 0);
        SprAnimSet(puff->group, 0, puff->sprite, 0);
        SprAttrSet(puff->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(puff->group, 0, 0, 0);
        HuSprColorAlphaSet(puff->group, 0, 255, 255, 255, 255);
        SprScaleSet(puff->group, 0, 1.0f, 1.0f);
        HuSprAnmSpeedSet(puff->group, 0, 1.0f);
        SprPrioSet(puff->group, 0, 0xFFF0);
        HuSprAnmModeSet(puff->group, 0, HUSPR_ANM_LOOP);
    }
}

// Starts the two puffs of steam.
void bowsersBigBlast_PuffStart(void) {
    BlastPuff *puff;
    u8 i;

    for (i = 0; i < 2; i++) {
        puff = &bowsersBigBlast_Puffs[i];
        if (puff->active == 0) {
            SprAnimSet(puff->group, 0, puff->sprite, 0);
            SprAttrReset(puff->group, 0, HUSPR_ATTR_DISPOFF);
            SprPos3DSet(puff->group, 0, 0, 0.0f, 400.0f, 0.0f);
            HuSprColorAlphaSet(puff->group, 0, 255, 255, 255, 255);
            SprScaleSet(puff->group, 0, 1.0f, 1.0f);
            SprBankSet(puff->group, 0, 0);
            HuSprAnmSpeedSet(puff->group, 0, 1.0f);
            puff->active = 1;
            puff->timer = 14;
        }
    }
}

// Hides the puffs after their time.
void bowsersBigBlast_PuffMain(void) {
    BlastPuff *puff;
    u8 i;

    for (i = 0; i < 2; i++) {
        puff = &bowsersBigBlast_Puffs[i];
        if (--puff->timer < 0) {
            puff->active = 0;
            puff->timer = 0;
            SprAttrSet(puff->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        }
    }
}

// Runs the Bowser bomb: it snorts, or rolls its eyes four times and explodes.
void bowsersBigBlast_BombMain(omObjData *obj) {
    f32 t;
    f32 angle;
    s16 x;
    s16 y;

    switch (bowsersBigBlast_state->bomb) {
    case BOMB_PUFF:
        if (bowsersBigBlast_BombSoundF == 0) {
            HuAudFXPlay(0x301);
            bowsersBigBlast_BombSoundF = 1;
        }
        t = bowsersBigBlast_BombTimer / 15.0f;
        angle = t * 90.0f;
        x = sindf(angle) * 100.0f + 50.0f;
        y = sindf(angle) * -100.0f + 400.0f;
        SprPos3DSet(bowsersBigBlast_Puffs[0].group, 0, 0, x, y, 0.0f);
        x = sindf(angle) * -100.0f + -50.0f;
        y = sindf(angle) * -100.0f + 400.0f;
        SprPos3DSet(bowsersBigBlast_Puffs[1].group, 0, 0, x, y, 0.0f);
        if (++bowsersBigBlast_BombTimer > 15.0f) {
            bowsersBigBlast_BombSoundF = 0;
            bowsersBigBlast_BombTimer = 0;
            bowsersBigBlast_state->bomb = BOMB_WAIT;
        }
        break;
    case BOMB_COUNT:
        Hu3DModelObjTexScrollSet(obj->model[0], 0.0f, bowsersBigBlast_BombEyeScroll, 32, 80, "kbom-eye", 0);
        if (bowsersBigBlast_BombSoundF == 0) {
            HuAudFXPlay(0x306);
            bowsersBigBlast_BombSoundF = 1;
        }
        if (!FREEZE_FRAME()) {
            bowsersBigBlast_BombEyeScroll -= bowsersBigBlast_BombEyeSpeed;
        }
        if (bowsersBigBlast_BombEyeScroll < -(bowsersBigBlast_BombEyeNo * 16.0f)) {
            if (bowsersBigBlast_BombEyeSpeed > 0.0f) {
                if (bowsersBigBlast_BombEyeBounce == 0) {
                    bowsersBigBlast_BombEyeSpeed = -1.0f;
                    bowsersBigBlast_BombEyeBounce++;
                } else if (bowsersBigBlast_BombEyeBounce == 1) {
                    bowsersBigBlast_BombEyeSpeed = -0.7f;
                    bowsersBigBlast_BombEyeBounce++;
                    switch (bowsersBigBlast_BombEyeNo) {
                    case 1:
                        HuAudFXPlay(0x302);
                        break;
                    case 2:
                        HuAudFXPlay(0x303);
                        break;
                    case 3:
                        HuAudFXPlay(0x304);
                        break;
                    case 4:
                        HuAudFXPlay(0x305);
                        break;
                    }
                } else if (bowsersBigBlast_BombEyeBounce == 2) {
                    bowsersBigBlast_BombEyeSpeed = -0.4f;
                    bowsersBigBlast_BombEyeNo++;
                    bowsersBigBlast_BombEyeBounce = 0;
                    bowsersBigBlast_BombSoundF = 0;
                }
            }
        }
        if (!FREEZE_FRAME()) {
            bowsersBigBlast_BombEyeSpeed += 0.3f;
        }
        if (bowsersBigBlast_BombEyeNo == 5) {
            if (bowsersBigBlast_BombEyeSpeed > 0.0f) {
                bowsersBigBlast_BombSoundF = 0;
                bowsersBigBlast_BombEyeScroll = 0.0f;
                bowsersBigBlast_BombEyeSpeed = 0.0f;
                bowsersBigBlast_BombEyeNo = 1;
                bowsersBigBlast_BombEyeBounce = 0;
                bowsersBigBlast_BombTimer = 0;
                bowsersBigBlast_state->bomb = BOMB_EXPLODE;
                bowsersBigBlast_state->shake = 1;
                bowsersBigBlast_SmokeStart(obj->trans.x, obj->trans.y, obj->trans.z, 2);
                HuAudFXPlay(0x307);
            }
        }
        break;
    case BOMB_EXPLODE:
        if (!FREEZE_FRAME()) {
            if (bowsersBigBlast_BombTimer % 6 == 0) {
                if (bowsersBigBlast_BombTimer < 10.5f) {
                    omVibrate(bowsersBigBlast_PushedPlayer, 20, 0, 20);
                }
            }
        }
        t = bowsersBigBlast_BombTimer / 21.0f;
        Hu3DModelExplodeSet(obj->model[0], 0.0f, t * 0.2f * 20.0f * 5.0f + 1.0f, 2);
        if (!FREEZE_FRAME()) {
            Hu3DExplodeSpinAngle += 20.0;
            if (Hu3DExplodeSpinAngle >= 360.0) {
                Hu3DExplodeSpinAngle -= 360.0;
            }
            if (++bowsersBigBlast_BombTimer > 21.0f) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                bowsersBigBlast_state->bomb = BOMB_RESET;
                bowsersBigBlast_BombTimer = 0;
            }
        }
        break;
    case BOMB_RESET:
        if (++bowsersBigBlast_BombTimer < 4) {
            Hu3DModelExplodeSet(obj->model[0], 0.0f, 1.0f, 0);
            Hu3DModelObjTexScrollSet(obj->model[0], 0.0f, 0.0f, 32, 80, "kbom-eye", 0);
        } else {
            bowsersBigBlast_BombTimer = 0;
            obj->trans.y = 1150.0f;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            bowsersBigBlast_state->bomb = BOMB_WAIT;
        }
        break;
    }
    bowsersBigBlast_SmokeMain();
    bowsersBigBlast_PuffMain();
}

// Loads the bomb.
void bowsersBigBlast_BombInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x490001, 0x2A9);
    obj->model[1] = ModelRead3(0x490001, 0x2B9);
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->trans.x = 0.0f;
    obj->trans.y = 1150.0f;
    obj->trans.z = -270.0f;
    HmfModelData[obj->model[1]].pos.x = 0.0f;
    HmfModelData[obj->model[1]].pos.y = 450.0f;
    HmfModelData[obj->model[1]].pos.z = -270.0f;
    bowsersBigBlast_PuffInit();
    obj->func = bowsersBigBlast_BombMain;
}

// Creates the bomb object.
void bowsersBigBlast_BombCreate(void) {
    bowsersBigBlast_BombObj = omAddObj(800, 3, 0, -1, bowsersBigBlast_BombInit);
    omSetStatBit(bowsersBigBlast_BombObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Runs the arm that lowers a new bomb, turns twice, opens and goes up again.
void bowsersBigBlast_ArmMain(omObjData *obj) {
    HmfModel *model;

    switch (bowsersBigBlast_state->arm) {
    case ARM_LOWER:
        if (bowsersBigBlast_ArmSoundF == 0) {
            HuAudFXPlay(0x2FC);
            bowsersBigBlast_ArmSoundF = 1;
        }
        bowsersBigBlast_ComHitChance = 0;
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        if (bowsersBigBlast_LerpTimer(&obj->trans.y, &bowsersBigBlast_ArmTimer, 1680.0f, 980.0f, 30.0f)) {
            bowsersBigBlast_state->arm = ARM_PAUSE;
        }
        if (bowsersBigBlast_LerpTimer(&bowsersBigBlast_BombObj->trans.y, &bowsersBigBlast_ArmBombTimer, 1150.0f, 450.0f, 30.0f)) {
            HuAudFXPlay(0x2FD);
            bowsersBigBlast_ArmSoundF = 0;
        }
        break;
    case ARM_PAUSE:
        if (++bowsersBigBlast_ArmTimer >= 6) {
            bowsersBigBlast_state->arm = ARM_TURN;
            bowsersBigBlast_ArmTimer = 0;
        }
        break;
    case ARM_TURN:
        if (bowsersBigBlast_ArmTimer != 0 && bowsersBigBlast_ArmSoundF == 0) {
            HuAudFXPitchSet(HuAudFXPlay(0x2FE), 0);
            bowsersBigBlast_ArmSoundF = 1;
        }
        if (bowsersBigBlast_LerpTimer(&obj->rot.y, &bowsersBigBlast_ArmTimer, 0.0f, 720.0f, 30.0f)) {
            bowsersBigBlast_state->arm = ARM_OPEN;
        }
        if (bowsersBigBlast_LerpTimer(&bowsersBigBlast_BombObj->rot.y, &bowsersBigBlast_ArmBombTimer, 0.0f, 720.0f, 30.0f)) {
            bowsersBigBlast_ArmSoundF = 0;
            bowsersBigBlast_state->arm = ARM_OPEN;
            Hu3DModelAttrChange(bowsersBigBlast_BombObj->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(bowsersBigBlast_BombObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        break;
    case ARM_OPEN:
        HmfModelData[obj->model[0]].motionSpeed = 1.0f;
        model = &HmfModelData[obj->model[0]];
        if (Hu3DModelMotionMaxTimeGet(obj->model[0]) <= model->motionTime) {
            bowsersBigBlast_state->arm = ARM_RAISE;
        }
        break;
    case ARM_RAISE:
        if (bowsersBigBlast_ArmSoundF == 0) {
            HuAudFXPlay(0x2FC);
            bowsersBigBlast_ArmSoundF = 1;
        }
        if (bowsersBigBlast_LerpTimer(&obj->trans.y, &bowsersBigBlast_ArmTimer, 980.0f, 1680.0f, 30.0f)) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            HmfModelData[obj->model[0]].motionTime = 0.0f;
            HmfModelData[obj->model[0]].motionSpeed = 0.0f;
            bowsersBigBlast_state->arm = ARM_WAIT;
            if (bowsersBigBlast_ArmFirstF != 0) {
                bowsersBigBlast_state->music = MUSIC_START;
                bowsersBigBlast_state->camera = CAMERA_ZOOM_IN;
                bowsersBigBlast_ArmFirstF = 0;
            }
            bowsersBigBlast_ArmSoundF = 0;
        }
        break;
    }
}

// Loads the arm.
void bowsersBigBlast_ArmInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x490002, 0x99);
    HmfModelData[obj->model[0]].motionTime = 0.0f;
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 980.0f;
    obj->trans.z = -270.0f;
    obj->func = bowsersBigBlast_ArmMain;
}

// Creates the arm.
void bowsersBigBlast_ArmCreate(void) {
    omAddObj(800, 1, 0, -1, bowsersBigBlast_ArmInit);
}

// Raises and lowers the plungers and chooses the one that sets off the bomb.
void bowsersBigBlast_ButtonMain(omObjData *obj) {
    f32 times[6] = { 5.0f, 5.0f, 8.0f, 8.0f, 5.0f, 3.0f };
    s8 frames[6] = { 2, 2, 1, 1, 1, 2 };
    u8 colors[5] = { 4, 0, 3, 1, 2 };
    f32 t;
    u8 frame;
    u8 i;

    switch (bowsersBigBlast_state->buttons) {
    case BUTTONS_PUSH:
        frame = (u8)(HmfSprFrameGet(bowsersBigBlast_ButtonSprites[bowsersBigBlast_PushedButton]) + frames[bowsersBigBlast_PushedCharacter]);
        if (frame < 8U) {
            if (bowsersBigBlast_ButtonAnimTimer++ > (s32)(frame * (times[bowsersBigBlast_PushedCharacter] / 8.0f))) {
                HmfSprFrameSet(bowsersBigBlast_ButtonSprites[bowsersBigBlast_PushedButton], frame);
            }
        } else {
            if (bowsersBigBlast_OutCount == 2 && bowsersBigBlast_PushedButton == bowsersBigBlast_BombButton) {
                bowsersBigBlast_state->music = MUSIC_STOP;
            } else {
                bowsersBigBlast_state->music = MUSIC_JINGLE;
            }
            HuAudFXPlay(0x2FF);
            bowsersBigBlast_ButtonAnimTimer = 0;
            bowsersBigBlast_state->buttons = BUTTONS_WAIT;
        }
        break;
    case BUTTONS_RESET:
        for (i = 0; i < BUTTON_NUM; i++) {
            HmfSprFrameSet(bowsersBigBlast_ButtonSprites[i], 0);
        }
        bowsersBigBlast_state->buttons = BUTTONS_RISE;
        break;
    case BUTTONS_RISE:
        if (bowsersBigBlast_ButtonSoundF == 0) {
            HuAudFXPlay(0x300);
            bowsersBigBlast_ButtonSoundF = 1;
        }
        t = bowsersBigBlast_ButtonAnimTimer / 24.0f;
        obj->trans.y = LERP(0.0, 148.0, t);
        for (i = 0; i < BUTTON_NUM; i++) {
            if (bowsersBigBlast_buttonUp[i] != 0) {
                SPR_MODEL(bowsersBigBlast_ButtonSprites[i])->pos.y = LERP(0.0, 205.0, t);
            }
        }
        if (++bowsersBigBlast_ButtonAnimTimer > 24.0f) {
            bowsersBigBlast_ButtonAnimTimer = 0;
            obj->trans.y = 148.0f;
            for (i = 0; i < BUTTON_NUM; i++) {
                if (bowsersBigBlast_buttonUp[i] != 0) {
                    bowsersBigBlast_ButtonCount++;
                    SPR_MODEL(bowsersBigBlast_ButtonSprites[i])->pos.y = 205.0f;
                }
            }
            bowsersBigBlast_state->buttons = BUTTONS_WAIT;
            bowsersBigBlast_BombButton = rand16() % BUTTON_NUM;
            while (bowsersBigBlast_buttonUp[bowsersBigBlast_BombButton] == 0) {
                bowsersBigBlast_BombButton = rand16() % BUTTON_NUM;
            }
            bowsersBigBlast_ButtonFindEnds();
            bowsersBigBlast_ButtonShowF = 1;
            bowsersBigBlast_ComHitChance += 20;
            bowsersBigBlast_ButtonSoundF = 0;
        }
        break;
    case BUTTONS_SINK_WAIT:
        if (++bowsersBigBlast_ButtonAnimTimer > 10) {
            bowsersBigBlast_ButtonAnimTimer = 0;
            bowsersBigBlast_state->buttons = BUTTONS_SINK;
        }
        break;
    case BUTTONS_SINK:
        if (bowsersBigBlast_ButtonSoundF == 0) {
            HuAudFXPlay(0x300);
            bowsersBigBlast_ButtonSoundF = 1;
        }
        t = bowsersBigBlast_ButtonAnimTimer / 24.0f;
        obj->trans.y = LERP(148.0, -4.0, t);
        for (i = 0; i < BUTTON_NUM; i++) {
            SPR_MODEL(bowsersBigBlast_ButtonSprites[i])->pos.y = LERP(205.0, 110.0, t);
        }
        if (++bowsersBigBlast_ButtonAnimTimer > 24.0f) {
            bowsersBigBlast_ButtonAnimTimer = 0;
            obj->trans.y = 0.0f;
            if (bowsersBigBlast_OutCount != 0) {
                for (i = 0; i < bowsersBigBlast_OutCount; i++) {
                    Hu3DModelAttrChange(HmfSprData[bowsersBigBlast_ButtonSprites[colors[i]]].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    bowsersBigBlast_state->fade = 1;
                    bowsersBigBlast_ButtonFadeNo = colors[i];
                }
            }
            for (i = 0; i < BUTTON_NUM; i++) {
                bowsersBigBlast_buttonUp[i] = 0;
                SPR_MODEL(bowsersBigBlast_ButtonSprites[i])->pos.y = 0.0f;
                if (!(SPR_MODEL(bowsersBigBlast_ButtonSprites[i])->attr & 4)) {
                    bowsersBigBlast_buttonUp[i] = 1;
                }
            }
            bowsersBigBlast_state->buttons = BUTTONS_RESET;
            bowsersBigBlast_ButtonCount = 0;
            bowsersBigBlast_ButtonSoundF = 0;
        }
        break;
    }
}

// Loads the five plungers.
void bowsersBigBlast_ButtonInit(omObjData *obj) {
    u8 i = 0;
    s32 attr = 0x299;
    u8 files[5] = { 15, 14, 13, 12, 11 };
    u8 sprite;

    obj->model[0] = ModelRead3(0x490003, 0x299);
    for (i = 0; i < BUTTON_NUM; i++) {
        bowsersBigBlast_ButtonSprites[i] = SprModelRead(files[i] | 0x490000, attr, 8);
        sprite = bowsersBigBlast_ButtonSprites[i];
        Hu3DModelPosSet(HmfSprData[sprite].model, bowsersBigBlast_ButtonX[i], 0.0f, 125.0f);
        Hu3DModelScaleSet(HmfSprData[sprite].model, 4.0f, 3.5f, 1.0f);
        HmfSprAttrChange(sprite, HMFSPR_ATTR_STOP, HMFSPR_ATTR_STOP);
        HmfSprData[sprite].frame = 0;
        bowsersBigBlast_buttonUp[i] = 1;
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 125.0f;
    obj->func = bowsersBigBlast_ButtonMain;
}

// Fades the model of a used plunger out.
void bowsersBigBlast_ButtonFade(omObjData *obj) {
    if (bowsersBigBlast_state->fade == 1) {
        Hu3DModelTPLvlSet(obj->model[4 - bowsersBigBlast_ButtonFadeNo], bowsersBigBlast_ButtonAlpha);
        bowsersBigBlast_ButtonAlpha -= 10;
        if (bowsersBigBlast_ButtonAlpha <= 10) {
            bowsersBigBlast_state->fade = 0;
            bowsersBigBlast_ButtonAlpha = 255;
            Hu3DModelAttrChange(obj->model[4 - bowsersBigBlast_ButtonFadeNo], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Loads the five models that belong to the plungers.
void bowsersBigBlast_ButtonLabelInit(omObjData *obj) {
    u8 i = 0;
    s32 attr = 0x289;
    u8 files[5] = { 4, 5, 6, 7, 8 };
    f32 posX[5] = { -150.0f, -70.0f, 0.0f, 70.0f, 150.0f };
    f32 posY[5] = { 160.0f, 150.0f, 150.0f, 150.0f, 160.0f };

    for (i = 0; i < BUTTON_NUM; i++) {
        obj->model[i] = ModelRead3(files[i] | 0x490000, attr);
        Hu3DModelColorChangeInit(obj->model[i]);
        Hu3DModelTPLvlSet(obj->model[i], 255);
        HmfModelData[obj->model[i]].pos.x = posX[i];
        HmfModelData[obj->model[i]].pos.y = posY[i];
        HmfModelData[obj->model[i]].pos.z = -80.0f;
    }
    obj->trans.x = posX[0];
    obj->trans.y = posY[0];
    obj->trans.z = -80.0f;
    obj->func = bowsersBigBlast_ButtonFade;
}

// Creates the plunger objects.
void bowsersBigBlast_ButtonCreate(void) {
    omAddObj(200, 6, 0, -1, bowsersBigBlast_ButtonInit);
    omAddObj(200, 5, 0, -1, bowsersBigBlast_ButtonLabelInit);
}

// Picks the plunger of a computer player. It hits the bomb with a chance of 40 to 10 percent, by its level, and more
// when nobody was hit in the round before.
void bowsersBigBlast_ComChoose(omObjData *obj) {
    u8 target = bowsersBigBlast_BombButton;
    u8 chance = rand16() % 101;

    if (!(chance < obj->work[3] + bowsersBigBlast_ComHitChance)) {
        while (target == bowsersBigBlast_BombButton || bowsersBigBlast_buttonUp[target] == 0) {
            target = rand16() % BUTTON_NUM;
        }
    }
    bowsersBigBlast_ComButton[obj->work[0]] = target;
}

// Steers a computer player to its plunger.
void bowsersBigBlast_ComMain(omObjData *obj, BlastPlayer *player, u8 pad) {
    u8 button = player->button;

    if (button != bowsersBigBlast_ComButton[obj->work[0]]) {
        if (bowsersBigBlast_ComButton[obj->work[0]] < button) {
            HuPadStkX[pad] = STICK_MOVE;
        } else {
            HuPadStkX[pad] = -STICK_MOVE;
        }
    } else {
        HuPadBtnDown[pad] = A_BUTTON;
    }
}

// Clears the input of a pad.
void bowsersBigBlast_PadClear(s32 padNo) {
    s32 no;

    no = padNo & 0xFF;
    HuPadStkX[no] = 0;
    HuPadStkY[no] = 0;
    HuPadBtn[no] = 0;
    HuPadBtnDown[no] = 0;
}

// Finds the first and last plunger that are left.
void bowsersBigBlast_ButtonFindEnds(void) {
    u8 i;

    bowsersBigBlast_ButtonRight = 4;
    bowsersBigBlast_ButtonLeft = 0;
    for (i = 0; i < BUTTON_NUM; i++) {
        if (bowsersBigBlast_buttonUp[4 - i] != 0 && bowsersBigBlast_ButtonRight > 4 - i) {
            bowsersBigBlast_ButtonRight = 4 - i;
        }
        if (bowsersBigBlast_buttonUp[i] != 0 && bowsersBigBlast_ButtonLeft < i) {
            bowsersBigBlast_ButtonLeft = i;
        }
    }
}

// Next plunger that is left in a direction.
u8 bowsersBigBlast_ButtonNext(BlastPlayer *player, s16 dir) {
    u8 button = player->button;

    button = dir + button;

    while (bowsersBigBlast_buttonUp[button] == 0) {
        button = dir + button;
    }
    return button;
}

// Lets a player choose and press a plunger.
void bowsersBigBlast_PlayerChoose(omObjData *obj, BlastPlayer *player, u8 pad, f32 offset) {
    if (player->pressed != 0) {
        bowsersBigBlast_PadClear(pad);
    }
    if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
        bowsersBigBlast_ComMain(obj, player, pad);
    }
    if (bowsersBigBlast_state->timer < 0.0f) {
        HuPadBtnDown[pad] = A_BUTTON;
    }
    if (HuPadBtnDown[pad] & A_BUTTON) {
        player->pressed = 1;
    }
    if (HuPadStkX[pad] > 0 && player->button > bowsersBigBlast_ButtonRight) {
        player->button = bowsersBigBlast_ButtonNext(player, -1);
        PLAYER(obj)->angle = 90.0f;
        player->state = PLAYER_GO_RIGHT;
        HuPadStkX[pad] = 60;
        HuPadStkY[pad] = 0;
    } else if (HuPadStkX[pad] < 0 && player->button < bowsersBigBlast_ButtonLeft) {
        player->button = bowsersBigBlast_ButtonNext(player, 1);
        PLAYER(obj)->angle = -90.0f;
        player->state = PLAYER_GO_LEFT;
        HuPadStkX[pad] = -60;
        HuPadStkY[pad] = 0;
    } else {
        bowsersBigBlast_PadClear(pad);
        obj->trans.x = bowsersBigBlast_ButtonX[player->button];
        obj->trans.z = offset + 5.0f;
        if (PLAYER(obj)->angle != 0.0f) {
            player->rotY = PLAYER(obj)->angle;
            player->state = PLAYER_TURN_FRONT;
        } else if (player->pressed != 0) {
            player->state = PLAYER_PUSH;
        }
    }
}

// Moves the small floor of a player along with it.
void bowsersBigBlast_FloorFollow(omObjData *obj) {
    omObjData *floor = MgFloorObjs[obj->work[1]];

    if (obj->trans.z > 200.0f) {
        if (obj->trans.z < 350.0f) {
            floor->trans.x = obj->trans.x;
            floor->trans.z = obj->trans.z;
            floor->trans.y = (350.0f - obj->trans.z) / 150.0f * 1.5f * 20.0f * 5.0f;
            Hu3DModelRotSet(obj->model[1], 45.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z);
            return;
        }
    }
    if (obj->trans.z < 200.0f) {
        floor->trans.x = obj->trans.x;
        floor->trans.z = 200.0f;
        floor->trans.y = 150.0f;
    } else if (obj->trans.z > 350.0f) {
        floor->trans.x = obj->trans.x;
        floor->trans.z = 350.0f;
        floor->trans.y = 0.0f;
    }
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
}

// Moves the turn on to the next player.
void bowsersBigBlast_OrderNext(omObjData *obj) {
    BlastPlayer *player = &bowsersBigBlast_players[obj->work[0]];
    u8 i = 0;

    if (player->order == 0) {
        for (i = 0; i < 4; i++) {
            bowsersBigBlast_players[i].order--;
        }
        if (player->hit == 0) {
            player->order = 3 - bowsersBigBlast_OutCount;
        }
        bowsersBigBlast_TurnStartF = 0;
    }
}

// Remembers where a player starts to fly.
void bowsersBigBlast_PlayerFlyStart(omObjData *obj) {
    bowsersBigBlast_Throw.time = 0.0f;
    bowsersBigBlast_Throw.pos.x = obj->trans.x;
    bowsersBigBlast_Throw.pos.y = obj->trans.y;
    bowsersBigBlast_Throw.pos.z = obj->trans.z;
    bowsersBigBlast_Throw.rotX = obj->rot.x;
}

// Throws a player off the stage along a curve.
u8 bowsersBigBlast_PlayerFly(omObjData *obj) {
    f32 endY = bowsersBigBlast_Throw.pos.y + 1400.0f;
    f32 t;
    f32 scale;

    if (bowsersBigBlast_Throw.time == 0.0f) {
        CharFXPlayPlayer(0x111, obj->work[0]);
    }
    t = bowsersBigBlast_Throw.time / 45.0f;
    scale = obj->work[2] / 10.0f;
    obj->work[2]--;
    if (obj->work[2] == 0) {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 150.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
    MgPlayerMotionSet(obj, 0x29);
    obj->trans.y = bowsersBigBlast_Bezier(t, bowsersBigBlast_Throw.pos.y, endY, bowsersBigBlast_Throw.pos.y);
    obj->trans.z = LERP(bowsersBigBlast_Throw.pos.z, 2400.0f, t);
    obj->rot.x = LERP(bowsersBigBlast_Throw.rotX, 180.0f, t);
    PLAYER(obj)->angle += 45.0f;
    if (PLAYER(obj)->angle > 360.0f) {
        PLAYER(obj)->angle -= 360.0f;
    }
    bowsersBigBlast_Throw.time += 1.0f;
    if (bowsersBigBlast_Throw.time > 45.0f) {
        return TRUE;
    }
    return FALSE;
}

// Steps of pressing a plunger, up to the snort or the explosion.
void bowsersBigBlast_PushMain(omObjData *obj, BlastPlayer *player) {
    f32 angles[5] = { -135.0f, -150.0f, 180.0f, 150.0f, 135.0f };
    f32 times[6] = { 5.0f, 4.0f, 5.0f, 4.0f, 0.0f, 0.0f };

    bowsersBigBlast_PushTimer++;
    switch (bowsersBigBlast_PushStep) {
    case PUSH_START:
        MgPlayerMotionSet(obj, 0x27);
        GMesTimerEnd();
        bowsersBigBlast_state->game = GAME_PUSHED;
        bowsersBigBlast_state->timer = 300.0f;
        bowsersBigBlast_TimerShowF = 0;
        bowsersBigBlast_PushedButton = player->button;
        bowsersBigBlast_buttonUp[player->button] = 0;
        bowsersBigBlast_ButtonCount--;
        bowsersBigBlast_PushStep = PUSH_DOWN;
        bowsersBigBlast_PushedCharacter = gPlayers[obj->work[0]].character;
        bowsersBigBlast_PushedPlayer = obj->work[0];
        bowsersBigBlast_PushTimer = 0;
        break;
    case PUSH_DOWN:
        if (HmfModelData[obj->model[0]].motionTime > times[bowsersBigBlast_PushedCharacter]) {
            bowsersBigBlast_state->buttons = BUTTONS_PUSH;
            bowsersBigBlast_PushStep = PUSH_HOLD;
        }
        break;
    case PUSH_HOLD:
        if (HmfModelData[obj->model[0]].motionTime >= 16.0f) {
            HmfModelData[obj->model[0]].motionSpeed = -1.0f;
            bowsersBigBlast_PushStep = PUSH_LET_GO;
        }
        break;
    case PUSH_LET_GO:
        if (HmfModelData[obj->model[0]].motionTime < 1.0f) {
            HmfModelData[obj->model[0]].motionSpeed = 1.0f;
            bowsersBigBlast_PushStep = PUSH_TURN;
            bowsersBigBlast_PushTimer = 21;
        }
        break;
    case PUSH_TURN:
        if (bowsersBigBlast_PushTimer > 21.0f) {
            MgPlayerMotionSet(obj, 0x26);
            if (gPlayers[obj->work[0]].character == 5) {
                if (obj->trans.z < 0.0f) {
                    HuPadStkY[PLAYER(obj)->padNo] = STICK_MOVE;
                } else {
                    obj->trans.z = 0.0f;
                }
            }
            if (bowsersBigBlast_LerpTimer(&PLAYER(obj)->angle, &bowsersBigBlast_PushTurnTimer, 0.0f, angles[player->button], 10.0f)) {
                MgPlayerMotionSet(obj, 0);
                bowsersBigBlast_PushStep = PUSH_CHECK;
            }
        }
        break;
    case PUSH_CHECK:
        if (bowsersBigBlast_PushTimer > 51.0f) {
            if (player->button == bowsersBigBlast_BombButton) {
                player->hit = 1;
                Hu3DModelAttrChange(bowsersBigBlast_BombObj->model[0], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(bowsersBigBlast_BombObj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                bowsersBigBlast_state->bomb = BOMB_COUNT;
            } else {
                bowsersBigBlast_state->music = MUSIC_WAIT;
                bowsersBigBlast_PuffStart();
                bowsersBigBlast_state->bomb = BOMB_PUFF;
            }
            bowsersBigBlast_PushStep = PUSH_WAIT;
        }
        break;
    case PUSH_WAIT:
        if (bowsersBigBlast_PushTimer > 60.0f) {
            if (player->hit != 0) {
                MgPlayerMotionSet(obj, 0x2B);
                bowsersBigBlast_OutCount++;
                bowsersBigBlast_PushStep = PUSH_HIT;
                bowsersBigBlast_PushTimer = 0;
            } else {
                bowsersBigBlast_PushStep = PUSH_SAFE;
            }
        }
        break;
    case PUSH_SAFE:
        bowsersBigBlast_ButtonFindEnds();
        player->state = PLAYER_GO_BACK;
        bowsersBigBlast_PushStep = PUSH_START;
        if (bowsersBigBlast_ButtonCount == 1) {
            bowsersBigBlast_state->buttons = BUTTONS_SINK_WAIT;
        }
        break;
    case PUSH_HIT:
        if (bowsersBigBlast_PushTimer == 10) {
            CharFXPlay(0xFC, bowsersBigBlast_PushedCharacter);
        }
        if (bowsersBigBlast_state->bomb == BOMB_EXPLODE) {
            if (bowsersBigBlast_OutCount == 3) {
                bowsersBigBlast_state->game = GAME_FINISH;
            }
            player->state = PLAYER_BLOWN_AWAY;
            bowsersBigBlast_PlayerFlyStart(obj);
            bowsersBigBlast_PushStep = PUSH_START;
        }
        break;
    }
}

// Runs the turn of a player.
void bowsersBigBlast_PlayerTurn(omObjData *obj, u8 slot, u8 pad) {
    f32 offset = 0.0f;
    BlastPlayer *player;

    GET_BLAST_PLAYER(player, obj);
    if (gPlayers[obj->work[0]].character == 5) {
        offset = 30.0f;
    }
    switch (player->state) {
    case PLAYER_COME:
        bowsersBigBlast_PadClear(pad);
        if (obj->trans.z > offset + 5.0f) {
            HuPadStkY[pad] = STICK_MOVE;
            obj->trans.x = bowsersBigBlast_QueueX[slot];
        } else {
            obj->trans.z = offset + 5.0f;
            if (obj->trans.x > bowsersBigBlast_ButtonX[bowsersBigBlast_ButtonRight]) {
                HuPadStkX[pad] = -STICK_MOVE;
            } else {
                obj->trans.x = bowsersBigBlast_ButtonX[bowsersBigBlast_ButtonRight];
                player->button = bowsersBigBlast_ButtonRight;
                player->state = PLAYER_CHOOSE;
                player->rotY = PLAYER(obj)->angle;
                player->state = PLAYER_TURN_FRONT;
                if (gPlayers[obj->work[0]].flags & PLAYER_IS_CPU) {
                    bowsersBigBlast_ComChoose(obj);
                }
            }
        }
        break;
    case PLAYER_GO_BACK:
        bowsersBigBlast_PadClear(pad);
        if (obj->trans.x > -360.0f) {
            HuPadStkX[pad] = -STICK_MOVE;
        } else {
            obj->trans.x = -360.0f;
            if (obj->trans.z < 400.0f) {
                HuPadStkY[pad] = -STICK_MOVE;
                bowsersBigBlast_OrderNext(obj);
            } else {
                obj->trans.z = 400.0f;
                player->pressed = 0;
                player->state = PLAYER_QUEUE;
            }
        }
        break;
    case PLAYER_CHOOSE:
        if (bowsersBigBlast_ChooseF == 0) {
            bowsersBigBlast_PadClear(pad);
        } else {
            bowsersBigBlast_PlayerChoose(obj, player, pad, offset);
        }
        break;
    case PLAYER_GO_RIGHT:
        HuPadBtnDown[pad] = 0;
        HuPadBtn[pad] = 0;
        HuPadStkY[pad] = 0;
        if (obj->trans.x < bowsersBigBlast_ButtonX[player->button]) {
            HuPadStkX[pad] = 60;
        } else {
            player->state = PLAYER_CHOOSE;
            bowsersBigBlast_PlayerChoose(obj, player, pad, offset);
        }
        break;
    case PLAYER_GO_LEFT:
        HuPadBtnDown[pad] = 0;
        HuPadBtn[pad] = 0;
        HuPadStkY[pad] = 0;
        if (obj->trans.x > bowsersBigBlast_ButtonX[player->button]) {
            HuPadStkX[pad] = -60;
        } else {
            player->state = PLAYER_CHOOSE;
            bowsersBigBlast_PlayerChoose(obj, player, pad, offset);
        }
        break;
    case PLAYER_TURN_FRONT:
        bowsersBigBlast_PadClear(pad);
        obj->trans.x = bowsersBigBlast_ButtonX[player->button];
        obj->trans.z = offset + 5.0f;
        if (bowsersBigBlast_LerpTimer(&PLAYER(obj)->angle, &bowsersBigBlast_TurnTimer, player->rotY, 0.0f, 7.0f)) {
            PLAYER(obj)->speed = 0.0f;
            if (player->pressed != 0) {
                player->state = PLAYER_PUSH;
            } else {
                player->state = PLAYER_CHOOSE;
            }
            if (bowsersBigBlast_state->timer == -1.0f) {
                bowsersBigBlast_state->game = GAME_START;
                bowsersBigBlast_state->step = STEP_START_TEXT;
            }
            if (bowsersBigBlast_TimerShowF == 0) {
                GMesCreate(GMES_MES_TIMER, bowsersBigBlast_state->timer / 30.0f, 160, 28);
                bowsersBigBlast_state->game = GAME_CHOOSE;
                bowsersBigBlast_TimerShowF = 1;
            }
        }
        break;
    case PLAYER_PUSH:
        bowsersBigBlast_PadClear(pad);
        bowsersBigBlast_PushMain(obj, player);
        break;
    case PLAYER_BLOWN_AWAY:
        if (bowsersBigBlast_PlayerFly(obj)) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            gPlayers[obj->work[0]].coins_mg_bonus = bowsersBigBlast_PlaceLeft--;
            player->state = PLAYER_OUT;
            bowsersBigBlast_OrderNext(obj);
            if (bowsersBigBlast_OutCount < 3) {
                bowsersBigBlast_state->buttons = BUTTONS_SINK;
                bowsersBigBlast_state->arm = ARM_LOWER;
                bowsersBigBlast_state->music = MUSIC_WAIT_END;
                bowsersBigBlast_ButtonShowF = 0;
            }
        }
        break;
    case PLAYER_WON:
        if (bowsersBigBlast_TurnTimer == 0) {
            bowsersBigBlast_WinnerNo = obj->work[0];
            MgPlayerMotionSet(obj, 0xD);
            CharVoicePlay(CharFileNoTbl[gPlayers[obj->work[0]].character].motionDir | 0x4E);
            bowsersBigBlast_state->game = GAME_RESULT;
            player->rotY = PLAYER(obj)->angle;
        }
        if (bowsersBigBlast_LerpTimer(&PLAYER(obj)->angle, &bowsersBigBlast_TurnTimer, player->rotY, 0.0f, bowsersBigBlast_CameraKeys[1].time)) {
            bowsersBigBlast_state->step = STEP_STOP;
        }
        break;
    case PLAYER_QUEUE:
        bowsersBigBlast_PadClear(pad);
        if (bowsersBigBlast_ButtonShowF != 0) {
            if (slot == 0) {
                if (bowsersBigBlast_OutCount < 3) {
                    if (bowsersBigBlast_TurnStartF != 0) {
                        player->state = PLAYER_COME;
                    }
                    if (obj->trans.x < bowsersBigBlast_QueueX[slot]) {
                        HuPadStkX[pad] = STICK_MOVE;
                    } else {
                        obj->trans.x = bowsersBigBlast_QueueX[slot];
                        bowsersBigBlast_TurnStartF = 1;
                    }
                } else {
                    player->state = PLAYER_WON;
                }
            } else if (obj->trans.x < bowsersBigBlast_QueueX[slot]) {
                HuPadStkX[pad] = STICK_MOVE;
            } else {
                obj->trans.x = bowsersBigBlast_QueueX[slot];
                PLAYER(obj)->speed -= 0.5f;
            }
            obj->trans.z = 400.0f;
        }
        break;
    }
}

// Runs a player.
void bowsersBigBlast_PlayerMain(omObjData *obj) {
    u8 order = bowsersBigBlast_players[obj->work[0]].order;
    u8 pad = PLAYER(obj)->padNo;

    switch (bowsersBigBlast_state->step) {
    case STEP_LINE_UP:
        bowsersBigBlast_PadClear(pad);
        if (obj->trans.x < bowsersBigBlast_QueueX[order]) {
            HuPadStkX[pad] = STICK_MOVE;
        } else {
            obj->trans.x = bowsersBigBlast_QueueX[order];
            if (order == 3) {
                bowsersBigBlast_state->step = STEP_TURNS;
            }
        }
        break;
    case STEP_TURNS:
        bowsersBigBlast_PlayerTurn(obj, order, pad);
        break;
    case STEP_START_TEXT:
        bowsersBigBlast_PadClear(pad);
        if (GMesStatGet() == 2) {
            bowsersBigBlast_state->step = STEP_TURNS;
            GMesCreate(GMES_MES_TIMER, bowsersBigBlast_state->timer / 30.0f, 160, 28);
            bowsersBigBlast_state->game = GAME_CHOOSE;
        }
        break;
    case STEP_STOP:
        bowsersBigBlast_PadClear(pad);
        break;
    }
    MgPlayerMain(obj);
    MgPlayerMotionUpdate(obj);
    bowsersBigBlast_FloorFollow(obj);
}

// Loads a player.
void bowsersBigBlast_PlayerInit(omObjData *obj) {
    s32 attr = 0x699;
    u8 shadows[4] = { 2, 3, 4, 5 };
    MgPlayerData *work;
    BlastPlayer *player;
    s32 file;
    s32 motion;
    u8 i;

    file = CharFileNoTbl[gPlayers[MgPlayerNum].character].motionDir;
    motion = CharFileNoTbl[gPlayers[MgPlayerNum].character].model[0];
    MgPlayerCreate(obj, file, motion, MgPlayerNum, attr, attr);
    MgPlayerMotionRegister(obj, 0, file, 1, 0);
    MgPlayerMotionRegister(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, file | 2, 1, 0);
    MgPlayerMotionRegister(obj, 0xD, file | 0x4E, 1, 999);
    MgPlayerMotionRegister(obj, 0x29, file | 0x25, 1, 0);
    MgPlayerMotionRegister(obj, 0x26, file | 1, 1, 0);
    MgPlayerMotionRegister(obj, 0x27, file | 0x15, 0, 99);
    MgPlayerMotionRegister(obj, 0x28, file | 0x40, 1, 100);
    MgPlayerMotionRegister(obj, 0x2A, file | 0x51, 0, 99);
    MgPlayerMotionRegister(obj, 0x2B, file | 0xC8, 1, 999);
    player = &bowsersBigBlast_players[MgPlayerNum];
    player->state = PLAYER_QUEUE;
    player->order = bowsersBigBlast_OrderTbl[MgPlayerNum];
    obj->trans.x = bowsersBigBlast_QueueX[player->order] - 1000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 400.0f;
    work = obj->data;
    work->stateFlags = 0x200;
    work->angle = 0.0f;
    obj->work[0] = MgPlayerNum;
    obj->work[1] = shadows[MgPlayerNum];
    obj->work[2] = 10;
    switch (gPlayers[MgPlayerNum].cpu_difficulty) {
    case 0:
        obj->work[3] = 40;
        break;
    case 1:
        obj->work[3] = 30;
        break;
    case 2:
        obj->work[3] = 20;
        break;
    case 3:
        obj->work[3] = 10;
        break;
    }
    MgPlayerRadiusSet(obj, 30.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    MgPlayerNum++;
    mgPlayStat = 1;
    HuPadStkX[work->padNo] = 0;
    HuPadStkY[work->padNo] = 0;
    HuPadBtn[work->padNo] = 0;
    HuPadBtnDown[work->padNo] = 0;
    MgPlayerMain(obj);
    for (i = 0; i < MgFloorObjNum; i++) {
        MgPlayerHitFlagSet(obj, i, 2);
    }
    for (i = 0; i < 4; i++) {
        if (obj->work[1] != shadows[i]) {
            MgPlayerHitFlagSet(obj, shadows[i], 1);
        }
    }
    obj->func = bowsersBigBlast_PlayerMain;
}

// Creates the four players.
void bowsersBigBlast_PlayerCreate(void) {
    u8 i;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[i] = omAddObj(500, 9, 44, -1, bowsersBigBlast_PlayerInit);
    }
}

// Gets and clears the work memory. The players come in the order of their rank on the board, equal ranks by chance.
void bowsersBigBlast_InitWork(omObjData *obj) {
    u8 numbers[4];
    u8 count;
    u8 i = 0;
    u8 j;

    bowsersBigBlast_state = HuMemAllocTag(sizeof(BlastState), OM_OBJ_TAG);
    bowsersBigBlast_state->timer = -1.0f;
    bowsersBigBlast_state->shake = 0;
    bowsersBigBlast_state->game = GAME_WAIT;
    bowsersBigBlast_state->music = MUSIC_NONE;
    bowsersBigBlast_state->camera = CAMERA_INIT;
    bowsersBigBlast_state->bomb = BOMB_WAIT;
    bowsersBigBlast_state->buttons = BUTTONS_WAIT;
    bowsersBigBlast_state->fade = 0;
    bowsersBigBlast_state->arm = ARM_LOWER;
    bowsersBigBlast_state->step = STEP_STOP;
    bowsersBigBlast_Puffs = HuMemAllocTag(2 * sizeof(BlastPuff), OM_OBJ_TAG);
    memset(bowsersBigBlast_Puffs, 0, 2 * sizeof(BlastPuff));
    bowsersBigBlast_CameraKeys = HuMemAllocTag(3 * sizeof(BlastCamKey), OM_OBJ_TAG);
    memset(bowsersBigBlast_CameraKeys, 0, 3 * sizeof(BlastCamKey));
    bowsersBigBlast_players = HuMemAllocTag(4 * sizeof(BlastPlayer), OM_OBJ_TAG);
    memset(bowsersBigBlast_players, 0, 4 * sizeof(BlastPlayer));
    bowsersBigBlast_TurnStartF = 0;
    bowsersBigBlast_OutCount = 0;
    bowsersBigBlast_ButtonShowF = 1;
    bowsersBigBlast_ChooseF = 0;
    bowsersBigBlast_PlaceLeft = 3;
    bowsersBigBlast_PushedPlayer = 0;
    for (i = 0; i < 4; i++) {
        numbers[i] = rand16() % 256;
        for (j = 0; j < 4;) {
            if (i != j && numbers[i] == numbers[j]) {
                numbers[i] = rand16() % 256;
                j = 0;
            } else {
                j++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        count = 0;
        for (j = 0; j < 4; j++) {
            if (i != j) {
                if (MBPlayerRankGet(i) > MBPlayerRankGet(j)) {
                    count++;
                } else if (MBPlayerRankGet(i) == MBPlayerRankGet(j) && numbers[i] < numbers[j]) {
                    count++;
                }
            }
        }
        bowsersBigBlast_OrderTbl[i] = count;
    }
}

// Starts and stops the music.
void bowsersBigBlast_MusicMain(void) {
    s32 id;

    switch (bowsersBigBlast_state->music) {
    case MUSIC_START:
        HuAudSeqVolSet(127);
        PlayMusic(0x20);
        bowsersBigBlast_state->music = MUSIC_NONE;
        break;
    case MUSIC_JINGLE:
        id = 0x61;
        if (bowsersBigBlast_PushedButton != bowsersBigBlast_BombButton) {
            id = 0x5F;
        }
        bowsersBigBlast_JingleNo = HuAudSubSeqPlay(id);
        bowsersBigBlast_state->music = MUSIC_NONE;
        break;
    case MUSIC_STOP:
        HuAudSeqStop();
        HuAudSeqVolSet(0);
        bowsersBigBlast_state->music = MUSIC_NONE;
        break;
    case MUSIC_WAIT:
        if (++bowsersBigBlast_MusicTimer <= 20) {
            break;
        }
        /* fall through */
    case MUSIC_WAIT_END:
        bowsersBigBlast_MusicTimer = 0;
        break;
    case MUSIC_FADE_IN:
        HuAudSeqVolSet(bowsersBigBlast_MusicTimer / 15.0f * 127.0f);
        if (++bowsersBigBlast_MusicTimer > 15) {
            bowsersBigBlast_MusicTimer = 0;
            bowsersBigBlast_state->music = MUSIC_NONE;
        }
        break;
    }
}

// Runs the phases of the minigame.
void bowsersBigBlast_Main(omObjData *obj) {
    switch (bowsersBigBlast_state->game) {
    case GAME_START:
        if (bowsersBigBlast_state->timer == -1.0f) {
            GMesCreate(GMES_MES_START_A);
            bowsersBigBlast_state->timer = 300.0f;
        }
        break;
    case GAME_CHOOSE:
        bowsersBigBlast_state->timer -= 1.0f;
        GMesTimerValueSet((bowsersBigBlast_state->timer + 29.0f) / 30.0f);
        if (++bowsersBigBlast_MainTimer > 15) {
            bowsersBigBlast_ChooseF = 1;
        }
        break;
    case GAME_PUSHED:
        bowsersBigBlast_ChooseF = 0;
        bowsersBigBlast_MainTimer = 0;
        break;
    case GAME_FINISH:
        GMesCreate(GMES_MES_FINISH_A);
        bowsersBigBlast_MainTimer = 0;
        bowsersBigBlast_state->game = GAME_WAIT;
        break;
    case GAME_RESULT:
        bowsersBigBlast_MainTimer++;
        if (bowsersBigBlast_MainTimer == 1) {
            PlayMusic(0x51);
        } else if (bowsersBigBlast_MainTimer != 20) {
            if (bowsersBigBlast_MainTimer == bowsersBigBlast_CameraKeys[1].time + 90.0f) {
                InitFadeOut(0, 20);
            } else if (WipeStatGet() == 0) {
                if (bowsersBigBlast_MainTimer > bowsersBigBlast_CameraKeys[1].time + 90.0f) {
                    omOvlReturnEx(1);
                }
            }
        }
        break;
    }
    bowsersBigBlast_MusicMain();
    bowsersBigBlast_CameraMain();
}

// Stops the jingle while the game is paused and prints a line. Nothing calls it.
void bowsersBigBlast_JinglePause(void) {
    if (FREEZE_FRAME()) {
        if (bowsersBigBlast_JingleNo >= 0) {
            if (bowsersBigBlast_JinglePauseF == 0) {
                HuSndMusPause(bowsersBigBlast_JingleNo);
                bowsersBigBlast_JinglePauseF = 1;
                osSyncPrintf("CRESS STOP > %d \n", bowsersBigBlast_JingleNo);
            }
        }
    } else if (bowsersBigBlast_JinglePauseF == 1) {
        HuSndMusResume(bowsersBigBlast_JingleNo, 0);
        bowsersBigBlast_JinglePauseF = 0;
    }
}

// Creates everything and fades in.
void bowsersBigBlast_Setup(omObjData *obj) {
    bowsersBigBlast_InitWork(obj);
    bowsersBigBlast_StageCreate();
    bowsersBigBlast_SmokeInit();
    bowsersBigBlast_BombCreate();
    bowsersBigBlast_ArmCreate();
    bowsersBigBlast_ButtonCreate();
    bowsersBigBlast_PlayerCreate();
    InitFadeIn(0, 16);
    obj->func = bowsersBigBlast_Main;
}

// Leaves the overlay.
void bowsersBigBlast_Exit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Waits for the fade, then leaves.
void bowsersBigBlast_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = bowsersBigBlast_Exit;
    }
}

// Leaves when the minigame is stopped.
void bowsersBigBlast_QuitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = bowsersBigBlast_ExitWait;
    }
}

// The three camera positions.
void bowsersBigBlast_CameraInit(void) {
    bowsersBigBlast_CameraKeys[0].time = 30.0f;
    bowsersBigBlast_CameraKeys[0].dist = 1445.0f;
    bowsersBigBlast_CameraKeys[0].center.x = 0.0f;
    bowsersBigBlast_CameraKeys[0].center.y = 540.0f;
    bowsersBigBlast_CameraKeys[0].center.z = -10.0f;
    bowsersBigBlast_CameraKeys[0].rot.x = 350.0f;
    bowsersBigBlast_CameraKeys[0].rot.y = 0.0f;
    bowsersBigBlast_CameraKeys[0].rot.z = 0.0f;
    bowsersBigBlast_CameraKeys[1].time = 30.0f;
    bowsersBigBlast_CameraKeys[1].dist = 2460.0f;
    bowsersBigBlast_CameraKeys[1].center.x = 0.0f;
    bowsersBigBlast_CameraKeys[1].center.y = 207.0f;
    bowsersBigBlast_CameraKeys[1].center.z = -270.0f;
    bowsersBigBlast_CameraKeys[1].rot.x = 346.0f;
    bowsersBigBlast_CameraKeys[1].rot.y = 0.0f;
    bowsersBigBlast_CameraKeys[1].rot.z = 0.0f;
    bowsersBigBlast_CameraKeys[2].time = 30.0f;
    bowsersBigBlast_CameraKeys[2].dist = 1300.0f;
    bowsersBigBlast_CameraKeys[2].center.x = 197.0f;
    bowsersBigBlast_CameraKeys[2].center.y = -100.0f;
    bowsersBigBlast_CameraKeys[2].center.z = -220.0f;
    bowsersBigBlast_CameraKeys[2].rot.x = 341.0f;
    bowsersBigBlast_CameraKeys[2].rot.y = 0.0f;
    bowsersBigBlast_CameraKeys[2].rot.z = 0.0f;
}

// Mixes two camera positions.
void bowsersBigBlast_CameraLerp(BlastCamKey *key, f32 t) {
    CZoomM[0] = LERP(key[0].dist, key[1].dist, t);
    CenterM[0].x = LERP(key[0].center.x, key[1].center.x, t);
    CenterM[0].y = LERP(key[0].center.y, key[1].center.y, t);
    CenterM[0].z = LERP(key[0].center.z, key[1].center.z, t);
    CRotM[0].x = LERP(key[0].rot.x, key[1].rot.x, t);
    CRotM[0].y = LERP(key[0].rot.y, key[1].rot.y, t);
    CRotM[0].z = LERP(key[0].rot.z, key[1].rot.z, t);
}

// Moves the camera between its positions.
void bowsersBigBlast_CameraMain(void) {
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
    switch (bowsersBigBlast_state->camera) {
    case CAMERA_INIT:
        bowsersBigBlast_CameraInit();
        CZoomM[0] = bowsersBigBlast_CameraKeys[0].dist;
        CenterM[0].x = bowsersBigBlast_CameraKeys[0].center.x;
        CenterM[0].y = bowsersBigBlast_CameraKeys[0].center.y;
        CenterM[0].z = bowsersBigBlast_CameraKeys[0].center.z;
        CRotM[0].x = bowsersBigBlast_CameraKeys[0].rot.x;
        CRotM[0].y = bowsersBigBlast_CameraKeys[0].rot.y;
        CRotM[0].z = bowsersBigBlast_CameraKeys[0].rot.z;
        bowsersBigBlast_state->camera = CAMERA_STILL;
        break;
    case CAMERA_ZOOM_IN:
        bowsersBigBlast_CameraRate = bowsersBigBlast_CameraTimer / bowsersBigBlast_CameraKeys[0].time;
        bowsersBigBlast_CameraLerp(&bowsersBigBlast_CameraKeys[0], sindf(bowsersBigBlast_CameraRate * 90.0f));
        bowsersBigBlast_CameraTimer += 1.0f;
        if (bowsersBigBlast_CameraTimer >= bowsersBigBlast_CameraKeys[0].time) {
            bowsersBigBlast_CameraRate = 0.0f;
            bowsersBigBlast_CameraTimer = 0.0f;
            bowsersBigBlast_state->camera = CAMERA_PLAY;
            bowsersBigBlast_state->step = STEP_LINE_UP;
            bowsersBigBlast_state->buttons = BUTTONS_RESET;
        }
        break;
    case CAMERA_WINNER:
        bowsersBigBlast_CameraRate = bowsersBigBlast_CameraTimer / bowsersBigBlast_CameraKeys[1].time;
        bowsersBigBlast_CameraLerp(&bowsersBigBlast_CameraKeys[1], sindf(bowsersBigBlast_CameraRate * 90.0f));
        bowsersBigBlast_CameraTimer += 1.0f;
        if (bowsersBigBlast_CameraTimer >= bowsersBigBlast_CameraKeys[1].time) {
            bowsersBigBlast_CameraRate = 0.0f;
            bowsersBigBlast_CameraTimer = 0.0f;
            bowsersBigBlast_state->camera = CAMERA_STILL;
        }
        break;
    case CAMERA_PLAY:
        if (bowsersBigBlast_state->shake != 0) {
            if (bowsersBigBlast_CameraTimer++ < 10.0f) {
                CenterM[0].y = bowsersBigBlast_ShakeTbl[(s32)bowsersBigBlast_CameraTimer] + 207.0f;
            } else {
                bowsersBigBlast_CameraTimer = 0.0f;
                bowsersBigBlast_state->shake = 0;
            }
        } else {
            CenterM[0].y = 207.0f;
        }
        break;
    }
}


// Sets up objects, camera and lights.
void bowsersBigBlast_Init(void) {
    omObjData *obj;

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
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, bowsersBigBlast_Setup);
    omAddObj(1000, 0, 0, -1, bowsersBigBlast_QuitCheck);
    GMesPreload((const s16 *)"\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // ＳＴＡＲＴ
    GMesPreload((const s16 *)"\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // ＦＩＮＩＳＨ
    GMesPreload((const s16 *)"\x82\x63\x82\x71\x82\x60\x82\x76", 1); // ＤＲＡＷ
}

// Value between start and end by a frame counter; TRUE when done.
u8 bowsersBigBlast_LerpTimer(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
    f32 t = *timer / duration;

    *out = start + (end - start) * t;
    if (++(*timer) > duration) {
        *timer = 0;
        *out = end;
        return TRUE;
    }
    return FALSE;
}

// Curve through three points (the last term uses u instead of t).
f32 bowsersBigBlast_Bezier(f32 t, f32 p0, f32 p1, f32 p2) {
    f32 u = 1.0f - t;
    f32 ret;

    ret = u * u * p0;
    ret += 2.0f * u * t * p1;
    ret += u * u * p2; // Bug? Should be t * t * p2.
    return ret;
}
