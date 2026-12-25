/*
 * Toad in the Box, everyone for themselves: the whole minigame.
 * A box turns above each player, who jumps and hits it. The side in front decides what comes out: a toad, or something
 * that costs time. The first player with a pile of five toads wins.
 * toadInTheBox_Phase: intro, play, winner, draw, exit; a box has the BoxState states. The clock only shows the last 30
 * seconds.
 */
#include "common.h"
#include "engine/graphics.h"
#include "game/gamework_data.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define GAME_FRAMES 9000
#define TILE_SIZE 40
#define TILE_LAST (TILE_SIZE + 1)

/* position in quarters of a pixel; one more when pos is outside of the screen */
#define RECT_POS(pos, value) ((s32) ((value) * 4.0) + ((pos) < 0.0f ? 1 : 0))
/* distance between two players, and the first one */
#define PLAYER_X(player) ((player) * 245.0 + -367.5)
/* the same for what is in front of the players */
#define FRONT_X(player) ((player) * 245.0 * 1.16 + -367.5 * 1.16)
#define CARD_X(player) ((player) * 245.0 * 1.054688 + -387.59784)
/* height of the top of a pile of toads */
#define PILE_Y(toads, base) ((toads) * 78.0 + (base))
#define WRAP_ANGLE(angle) ((angle) = (angle) - ((angle) > 360.0 ? 360.0 : 0.0))
/* a spring that gets weaker until frame 30 */
#define SPRING(frame, rest, strength) \
    ((f32) (((frame) - 30) & 1 ? -(rest) : (rest)) / 4.0 * (1 / 24.0) * (strength) + 1.0)

/* number in squashTime: frames that the player still can't move */
#define STUN_MAX 118

/* the angle of a box after some frames, rounded to a side */
#define ANGLE_AFTER(result, frames, speed)                                                            \
    (result) = box->angle + (speed) * (frames);                                                       \
    (result) = (f32) (s32) (((result) + 45.0 + 360.0 - (speed) * 0.5) / 90.0) * 90.0 - 360.0;         \
    (result) += -(f32) ((s32) (result) / 360) * 360.0 + ((result) < 0.0 ? 360.0 : 0.0)
#define PRESS_A(player)                      \
    (player)->step++;                        \
    HuPadBtn[(player)->port] = CONT_A; \
    HuPadBtnDown[(player)->port] = CONT_A

/* one player: which character, who controls it, and how many toads it has found */
typedef struct BoxPlayer {
    /* 0x00 */ s8 character;
    /* 0x01 */ s8 port;
    /* 0x02 */ s8 difficulty; // -1 for a person
    /* 0x03 */ char unk03[1];
    /* 0x04 */ u8 toads;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ s16 step; // what the computer is doing
    /* 0x08 */ s16 wait;
} BoxPlayer; // sizeof 0xA

/* the box that is over one player */
typedef struct BoxState {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 fromAngle;
    /* 0x08 */ u8 hit;
    /* 0x0A */ u16 count; // hits of this box
    /* 0x0C */ s16 state;
    /* 0x10 */ s32 timer;
    /* 0x14 */ f32 height;
} BoxState; // sizeof 0x18

/* BoxState.state. CAUGHT, TIPS, DROPS and ENEMY depend on the side that is in front when the box stops. */
enum { BOX_WAITS, BOX_RESTS, BOX_TURNS, BOX_FALLS, BOX_STOPS, BOX_CAUGHT, BOX_OPENS, BOX_TIPS, BOX_DROPS, BOX_ENEMY, BOX_STUN, BOX_LOST, BOX_GONE };

/* toadInTheBox_Phase: phases of the game */
enum { TOAD_GAME_INTRO, TOAD_GAME_PLAY, TOAD_GAME_WINNER, TOAD_GAME_DRAW = 4, TOAD_GAME_EXIT = 6 };

extern BoxPlayer toadInTheBox_PlayerData[4];
extern BoxPlayer *toadInTheBox_Players[4];
extern BoxState toadInTheBox_BoxData[4];
extern BoxState *toadInTheBox_Boxes[4];
extern omObjData *toadInTheBox_PuffObjs[4]; // smoke where a box goes away
extern s8 toadInTheBox_ShakeDir; // direction of the shaking screen
extern u16 toadInTheBox_IsLeaving;
extern omObjData *toadInTheBox_PlayerObjs[4]; // players
extern u8 toadInTheBox_PuffTime[4];
extern omObjData *toadInTheBox_StageObj;
extern u8 toadInTheBox_LastToadPlayer; // 1 to 4: this player gets the last toad, 5: a player has just hit the box for it
extern omObjData *toadInTheBox_ToadObjs[4];
extern s16 toadInTheBox_BackSprite; // sprite of the background
extern u32 toadInTheBox_Timer; // frames in this state of the game
extern u8 toadInTheBox_ExitTimer;
extern s16 toadInTheBox_Phase; // state of the game
extern s16 toadInTheBox_ScreenSprite; // sprite of the screen
extern u16 toadInTheBox_ScreenTimer;
extern omObjData *toadInTheBox_SignObj;
extern s8 toadInTheBox_ShakePower; // strength of the shaking screen
extern omObjData *toadInTheBox_BoxObjs[4];
extern omObjData *toadInTheBox_FloorObjs[4];
extern s8 toadInTheBox_Winner; // the winner
extern u8 toadInTheBox_ToadSides[5]; // side of the box that shows the toad, for each toad
extern omObjData *toadInTheBox_FrontObj;
extern u8 toadInTheBox_WinMotion;
extern omObjData *toadInTheBox_EnemyObjs[4]; // what comes out of a box and squashes the pile
extern Gfx toadInTheBox_WinnerSpotDl[];

extern Gfx toadInTheBox_ScreenDl[];

extern u8 toadInTheBox_HitState[4];
extern s16 toadInTheBox_SoundPan[4]; // where the sound of a player comes from


void toadInTheBox_ScreenMain(omObjData *obj);
void toadInTheBox_GameMain(omObjData *obj);
void toadInTheBox_PlayerMain(omObjData *obj);
void toadInTheBox_ScreenDraw(s16 sprite, f32 x, f32 y, f32 scale);
void toadInTheBox_TexAnimFrameSet(omObjData *obj, s16 value);
void toadInTheBox_PlayerInit(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z);
s32 toadInTheBox_BoxHitCheck(omObjData *obj);
void toadInTheBox_StageInit(omObjData *obj);
void toadInTheBox_CameraInit(omObjData *obj);
void toadInTheBox_Floor1Main(omObjData *obj);
void toadInTheBox_Floor2Main(omObjData *obj);
void toadInTheBox_Floor3Main(omObjData *obj);
void toadInTheBox_Floor4Main(omObjData *obj);
void toadInTheBox_FloorInit(omObjData *obj, s32 index);
void toadInTheBox_Box1Main(omObjData *obj);
void toadInTheBox_Box2Main(omObjData *obj);
void toadInTheBox_Box3Main(omObjData *obj);
void toadInTheBox_Box4Main(omObjData *obj);
void toadInTheBox_BoxInit(omObjData *obj, s32 index);
void toadInTheBox_ScreenInit(omObjData *obj);
void toadInTheBox_Player1Init(omObjData *obj);
void toadInTheBox_Player2Init(omObjData *obj);
void toadInTheBox_Player3Init(omObjData *obj);
void toadInTheBox_Player4Init(omObjData *obj);
void toadInTheBox_WinnerSpotDraw(Gfx **gfx, s32, s32);

// Sets up the lights and the camera and adds the objects of the minigame.
void toadInTheBox_OvlEntry(void) {
    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(100, 0);
    omSysObjInit();
    Hu3DBackClearSet(0);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    omCameraInit(1);
    {
        u8 camera = omCameraViewAdd();

        ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
        ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    }
    Hu3DCamSetPerspective(0, 15.0f, 2200.0f, 4000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgShadowTypeSet(1);
    HmfLightMaxSet(1);
    HmfLightDirSet(0, 0.0f, 80.0f, 130.0f);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(1, 0.0f, 80.0f, 130.0f);
    HmfLightColorSet(1, 0, 0, 0);
    omAddObj(0, 0, 0, -1, toadInTheBox_StageInit);
    omSetStatBit(omAddObj(8, 0, 0, -1, toadInTheBox_ScreenInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 1, 0, -1, toadInTheBox_CameraInit);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_FloorObjs[0] = omAddObj(2, 7, 1, -1, toadInTheBox_Floor1Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_FloorObjs[1] = omAddObj(2, 7, 1, -1, toadInTheBox_Floor2Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_FloorObjs[2] = omAddObj(2, 7, 1, -1, toadInTheBox_Floor3Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_FloorObjs[3] = omAddObj(2, 7, 1, -1, toadInTheBox_Floor4Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_BoxObjs[0] = omAddObj(2, 2, 1, -1, toadInTheBox_Box1Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_BoxObjs[1] = omAddObj(2, 2, 1, -1, toadInTheBox_Box2Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_BoxObjs[2] = omAddObj(2, 2, 1, -1, toadInTheBox_Box3Main);
    MgFloorObjs[MgFloorObjNum++] = toadInTheBox_BoxObjs[3] = omAddObj(2, 2, 1, -1, toadInTheBox_Box4Main);
    MgPlayerObjs[MgPlayerNum++] = toadInTheBox_PlayerObjs[0] = omAddObj(3, 19, 60, -1, toadInTheBox_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = toadInTheBox_PlayerObjs[1] = omAddObj(3, 19, 60, -1, toadInTheBox_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = toadInTheBox_PlayerObjs[2] = omAddObj(3, 19, 60, -1, toadInTheBox_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = toadInTheBox_PlayerObjs[3] = omAddObj(3, 19, 60, -1, toadInTheBox_Player4Init);
    omSetStatBit(omAddObj(32730, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    InitFadeIn(0, 8);
}

/* loads the boxes, the toads and the signs */
void toadInTheBox_StageInit(omObjData *obj) {
    s32 i;
    s16 j;

    toadInTheBox_IsLeaving = 0;
    toadInTheBox_Phase = TOAD_GAME_INTRO;
    toadInTheBox_Timer = 0;
    toadInTheBox_Winner = 5;
    toadInTheBox_ShakePower = 0;
    toadInTheBox_ShakeDir = 1;
    toadInTheBox_ScreenTimer = 90;
    toadInTheBox_ToadSides[0] = rand8() % 3 + 1;
    toadInTheBox_ToadSides[1] = rand8() % 3 + 1;
    toadInTheBox_ToadSides[2] = rand8() % 2 + 1;
    toadInTheBox_ToadSides[3] = rand8() % 2 + 1;
    toadInTheBox_ToadSides[4] = 0;
    toadInTheBox_PuffTime[0] = toadInTheBox_PuffTime[1] = toadInTheBox_PuffTime[2] = toadInTheBox_PuffTime[3] = 0;
    for (i = 0; i < 4; i++) {
        toadInTheBox_Players[i] = &toadInTheBox_PlayerData[i];
        bzero(toadInTheBox_Players[i], sizeof(BoxPlayer));
        toadInTheBox_Boxes[i] = &toadInTheBox_BoxData[i];
        bzero(toadInTheBox_Boxes[i], sizeof(BoxState));
        toadInTheBox_Boxes[i]->state = BOX_WAITS;
    }
    toadInTheBox_WinMotion = rand8() % 2;
    toadInTheBox_LastToadPlayer = 0;
    toadInTheBox_ExitTimer = 0;
    toadInTheBox_StageObj = omAddObj(1, 2, 1, -1, NULL);
    toadInTheBox_StageObj->model[0] = ModelRead3(0x340009, 0x49D);
    Hu3DMotionAttrChange(toadInTheBox_StageObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    HmfModelObjAttrSet(toadInTheBox_StageObj->model[0], 0x600, 0x400);
    omSetTra(toadInTheBox_StageObj, -3.0f, 13.0f, 240.0f);
    omSetSca(toadInTheBox_StageObj, 0.4532f, 0.4532f, 0.4532f);
    toadInTheBox_FrontObj = omAddObj(1, 2, 1, -1, NULL);
    toadInTheBox_FrontObj->model[0] = ModelRead3(0x34000A, 0x49D);
    Hu3DMotionAttrChange(toadInTheBox_FrontObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    HmfModelObjAttrSet(toadInTheBox_FrontObj->model[0], 0x600, 0x400);
    omSetTra(toadInTheBox_FrontObj, 0.0f, 48.0f, 240.0f);
    omSetSca(toadInTheBox_FrontObj, 0.4219f, 0.4219f, 0.4219f);
    toadInTheBox_SignObj = omAddObj(1, 6, 1, -1, NULL);
    toadInTheBox_SignObj->model[0] = ModelRead3(0x340007, 0x4A9);
    Hu3DModelColorChangeInit(toadInTheBox_SignObj->model[0]);
    Hu3DModelDynamicFree(toadInTheBox_SignObj->model[0]);
    Hu3DModelTPLvlSet(toadInTheBox_SignObj->model[0], 255);
    HmfModelObjAttrSet(toadInTheBox_SignObj->model[0], 0x600, 0);
    omSetTra(toadInTheBox_SignObj, -382.2f, -15.0f, 112.5f);
    omSetRot(toadInTheBox_SignObj, 0.0f, 0.0f, 0.0f);
    omSetSca(toadInTheBox_SignObj, 1.335938f, 1.0f, 2.4f);
    omSetSca(toadInTheBox_SignObj, 0.4f, 0.5f, 0.8f);
    {
        f32 scale[4] = { 1.335938f, 1.316406f, 1.316406f, 1.335938f };
        f32 offset[4] = { 12.5f, 12.5f, 0.0f, -7.5f };
        f32 angle[4] = { 5.5f, 2.5f, -1.5f, -4.0f };

        for (j = 1; j < 4; j++) {
            if (j != 0) {
                toadInTheBox_SignObj->model[j] = Hu3DModelLink(toadInTheBox_SignObj->model[0]);
            }
            Hu3DModelPosSet(toadInTheBox_SignObj->model[j], j * 278.0 - 422.0 + offset[j], -25.0f, 0.0f);
            Hu3DModelRotSet(toadInTheBox_SignObj->model[j], 0.0f, angle[j] * 1.2, 0.0f);
            Hu3DModelScaleSet(toadInTheBox_SignObj->model[j], scale[j], 1.0f, 2.4f);
            Hu3DModelPosSet(toadInTheBox_SignObj->model[j], (f32) j * 245.0 * 1.04 + -367.5 * 1.04, -15.0f, 80.0f);
            Hu3DModelRotSet(toadInTheBox_SignObj->model[j], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(toadInTheBox_SignObj->model[j], 0.4f, 0.5f, 0.8f);
        }
    }
    for (i = 0; i < 4; i++) {
        toadInTheBox_PuffObjs[i] = omAddObj(6, 2, 1, -1, NULL);
        toadInTheBox_PuffObjs[i]->model[0] = ModelRead3(0x340000, 0x40D);
        omSetSca(toadInTheBox_PuffObjs[i], 3.0f, 3.0f, 0.0f);
        HmfModelObjAttrSet(toadInTheBox_PuffObjs[i]->model[0], 0x600, 0);
        toadInTheBox_ToadObjs[i] = omAddObj(6, 5, 2, -1, NULL);
        toadInTheBox_ToadObjs[i]->model[3] = ModelRead3(0x80000, 0x4AD);
        if (i == 0) {
            toadInTheBox_ToadObjs[i]->model[0] = ModelRead3(0x80000, 0x4BD);
        } else {
            toadInTheBox_ToadObjs[i]->model[0] = Hu3DModelLink(toadInTheBox_ToadObjs[0]->model[0]);
        }
        if (i == 0) {
            toadInTheBox_ToadObjs[0]->model[1] = ModelRead3(0x80006, 0x49D);
            toadInTheBox_ToadObjs[0]->model[2] = ModelRead3(0x80001, 0x49D);
        }
        Hu3DModelColorChangeInit(toadInTheBox_ToadObjs[i]->model[3]);
        Hu3DModelDynamicFree(toadInTheBox_ToadObjs[i]->model[3]);
        Hu3DModelTPLvlSet(toadInTheBox_ToadObjs[i]->model[3], 255);
        HmfModelObjAttrSet(toadInTheBox_ToadObjs[i]->model[0], 0x600, 0x400);
        HmfModelObjAttrSet(toadInTheBox_ToadObjs[i]->model[3], 0x600, 0x400);
        toadInTheBox_EnemyObjs[i] = omAddObj(6, 5, 3, -1, NULL);
        if (i == 0) {
            toadInTheBox_EnemyObjs[i]->model[0] = ModelRead3(0x800B0, 0x4BD);
        } else {
            toadInTheBox_EnemyObjs[i]->model[0] = Hu3DModelLink(toadInTheBox_EnemyObjs[0]->model[0]);
        }
        if (i == 0) {
            toadInTheBox_EnemyObjs[0]->model[1] = ModelRead3(0x800B1, 0x49D);
            toadInTheBox_EnemyObjs[0]->model[2] = ModelRead3(0x800B6, 0x49D);
            toadInTheBox_EnemyObjs[0]->model[3] = ModelRead3(0x800B3, 0x49D);
        }
        Hu3DMotionCopy(toadInTheBox_EnemyObjs[i]->model[0], toadInTheBox_EnemyObjs[0]->model[1]);
        Hu3DMotionAttrChange(toadInTheBox_EnemyObjs[i]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        HmfModelObjAttrSet(toadInTheBox_EnemyObjs[i]->model[0], 0x600, 0x400);
    }
    Hu3DHookFuncCreate(0, toadInTheBox_WinnerSpotDraw, 2);
    obj->func = toadInTheBox_GameMain;
}

/* rules of the game: intro, play, winner, draw and end */
void toadInTheBox_GameMain(omObjData *obj) {
    s16 i;

    switch (toadInTheBox_Phase) {
        case TOAD_GAME_INTRO:
            if (toadInTheBox_Timer != 0) {
                if (toadInTheBox_Timer - 15 <= 30) {
                    f32 rate = 1.0 - (toadInTheBox_Timer - 15) / 30.0f;

                    rate = rate * rate;
                    rate = rate * rate;
                    for (i = 0; i < 4; i++) {
                        Hu3DModelPosSet(toadInTheBox_BoxObjs[i]->model[1], toadInTheBox_BoxObjs[i]->trans.x,
                                      toadInTheBox_BoxObjs[i]->trans.y + rate * 6.0 * 80.0 - 1000.0, toadInTheBox_BoxObjs[i]->trans.z);
                    }
                } else if (toadInTheBox_Timer - 46 <= 28) {
                    Hu3DModelTPLvlSet(toadInTheBox_SignObj->model[0], (1.0 - (toadInTheBox_Timer - 45) / 30.0f) * 255.0);
                }
            }
            if (toadInTheBox_Timer == 60) {
                GMesCreate(GMES_MES_START_A);
                if (toadInTheBox_IsLeaving == 0 && omSysExitReq == 0) {
                    PlayMusic(0x2B);
                }
            }
            if (toadInTheBox_Timer == 75) {
                Hu3DModelTPLvlSet(toadInTheBox_SignObj->model[0], 255);
                Hu3DModelAttrChange(toadInTheBox_SignObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(toadInTheBox_SignObj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(toadInTheBox_SignObj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(toadInTheBox_SignObj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            if (toadInTheBox_Timer == 97) {
                for (i = 0; i < 4; i++) {
                    toadInTheBox_Boxes[i]->state = BOX_FALLS;
                    toadInTheBox_Boxes[i]->timer = 0;
                    toadInTheBox_BoxObjs[i]->trans.y = 280.0f;
                }
            }
            if (toadInTheBox_Timer != 105) {
                break;
            }
            toadInTheBox_Phase = TOAD_GAME_PLAY;
            toadInTheBox_Timer = 0;
            MgPlayStatGameSet();
            MgPlayStatUpdate();
            // fallthrough
        case TOAD_GAME_PLAY:
            if (toadInTheBox_Timer > 0xFFFFFFFE) {
                toadInTheBox_Timer = 0xFFFFFFFF;
            }
            for (i = 0; i < 4; i++) {
                if (toadInTheBox_Boxes[toadInTheBox_Timer & 1 ? i : 3 - i]->state == BOX_CAUGHT &&
                    toadInTheBox_Boxes[toadInTheBox_Timer & 1 ? i : 3 - i]->timer >= 36 &&
                    toadInTheBox_Players[toadInTheBox_Timer & 1 ? i : 3 - i]->toads >= 4) {
                    break;
                }
            }
            if (i < 4) {
                toadInTheBox_Winner = toadInTheBox_Timer & 1 ? i : 3 - i;
                toadInTheBox_Phase = TOAD_GAME_WINNER;
                toadInTheBox_Timer = 0;
            }
            if (toadInTheBox_Timer >= GAME_FRAMES) {
                if (toadInTheBox_LastToadPlayer != 0) {
                    toadInTheBox_Winner = toadInTheBox_LastToadPlayer - 1;
                    toadInTheBox_Phase = TOAD_GAME_WINNER;
                } else {
                    toadInTheBox_Winner = 4;
                    toadInTheBox_Phase = TOAD_GAME_DRAW;
                }
                toadInTheBox_Timer = 0;
            }
            if (toadInTheBox_Timer == GAME_FRAMES - 900 && toadInTheBox_Phase == TOAD_GAME_PLAY) {
                GMesCreate(GMES_MES_TIMER, 30, 160, 32);
            }
            if (toadInTheBox_Phase != TOAD_GAME_WINNER) {
                if ((GAME_FRAMES - toadInTheBox_Timer) / 30 + 1 == 0 || toadInTheBox_Phase == TOAD_GAME_DRAW) {
                    GMesTimerValueSet(0);
                } else {
                    GMesTimerValueSet((GAME_FRAMES - toadInTheBox_Timer) / 30 + 1);
                }
            }
            break;
        case TOAD_GAME_WINNER:
            if (toadInTheBox_Timer == 1) {
                for (i = 0; i < 4; i++) {
                    MgPlayerData *data = toadInTheBox_PlayerObjs[i]->data;

                    if (i != toadInTheBox_Winner && toadInTheBox_Boxes[i]->state != BOX_CAUGHT &&
                        (toadInTheBox_Boxes[i]->state != BOX_OPENS || toadInTheBox_Boxes[i]->timer >= 11)) {
                        toadInTheBox_Boxes[i]->state = BOX_LOST;
                        toadInTheBox_Boxes[i]->timer = 0;
                    }
                    if (data->stateFlags == 2 && data->squashTime < 60) {
                        data->squashTime = 60;
                    } else if (data->stateFlags == 1) {
                        data->squashTime = 120;
                    }
                    toadInTheBox_BoxObjs[i]->trans.y = 1280.0f;
                }
                HuAudSeqFadeOut(40);
                GMesCreate(GMES_MES_FINISH_A);
            } else if (toadInTheBox_Timer == 59) {
                if (toadInTheBox_Boxes[toadInTheBox_Winner]->state != BOX_GONE) {
                    toadInTheBox_Timer = 58;
                }
            } else if (toadInTheBox_Timer == 60) {
                f32 offset[4] = { 22.5f, 12.5f, 0.0f, -7.5f };

                for (i = 0; i < 4; i++) {
                    if (toadInTheBox_Boxes[i]->state == BOX_CAUGHT && toadInTheBox_Boxes[i]->timer < 11) {
                        toadInTheBox_Boxes[i]->state = BOX_LOST;
                        toadInTheBox_Boxes[i]->timer = 0;
                        toadInTheBox_Boxes[i]->height = HmfModelData[toadInTheBox_BoxObjs[i]->model[1]].pos.y;
                    } else if (toadInTheBox_Boxes[i]->state == BOX_CAUGHT && toadInTheBox_Boxes[i]->timer >= 11) {
                        toadInTheBox_Boxes[i]->state = BOX_LOST;
                        toadInTheBox_Boxes[i]->timer = 0;
                        toadInTheBox_Boxes[i]->height = HmfModelData[toadInTheBox_ToadObjs[i]->model[0]].pos.y + 55.0;
                    } else if (toadInTheBox_Boxes[i]->state == BOX_OPENS && toadInTheBox_Boxes[i]->timer < 11) {
                        toadInTheBox_Boxes[i]->state = BOX_LOST;
                        toadInTheBox_Boxes[i]->timer = 0;
                        toadInTheBox_Boxes[i]->height = HmfModelData[toadInTheBox_ToadObjs[i]->model[3]].pos.y + 55.0;
                    } else {
                        toadInTheBox_Boxes[i]->state = BOX_GONE;
                        toadInTheBox_Boxes[i]->timer = 0;
                    }
                }
                gPlayers[toadInTheBox_Winner].coins_mg_bonus += 10;
                if (!_CheckFlag(FLAG_COASTER)) {
                    s32 voices[6] = { 2, 3, 7, 4, 5, 6 };

                    if (toadInTheBox_IsLeaving == 0 && omSysExitReq == 0) {
                        PlayMusic(0x51);
                    }
                    HuAudSeqMasterVolSet(0x7F);
                    CharVoicePlay(voices[toadInTheBox_Players[toadInTheBox_Winner]->character] << 16 | (toadInTheBox_WinMotion != 0 ? 0x4E : 0x4F));
                    GMesCreate(GMES_MES_WINNER, toadInTheBox_Players[toadInTheBox_Winner]->character);
                    if (GAME_FRAMES - toadInTheBox_Timer <= 900) {
                        GMesTimerEnd();
                    }
                    Hu3DModelAttrChange(toadInTheBox_SignObj->model[0], HU3D_ATTR_DISPOFF, 0);
                    omSetTra(toadInTheBox_SignObj, toadInTheBox_Winner * 278.0 - 422.0 + offset[toadInTheBox_Winner], -25.0f, 0.0f);
                    omSetTra(toadInTheBox_SignObj, toadInTheBox_Winner * 245.0 * 1.08 + -367.5 * 1.08, -15.0f, 0.0f);
                    omSetSca(toadInTheBox_SignObj, 0.0f, 0.5f, 0.8f);
                    omSetRot(toadInTheBox_SignObj, 0.0f, 0.0f, 0.0f);
                    for (i = 0; i < 4; i++) {
                        MgPlayerMotionSet(toadInTheBox_PlayerObjs[i], toadInTheBox_Winner == i              ? 13
                                                     : toadInTheBox_Players[i]->toads < 3  ? 14
                                                     : toadInTheBox_Players[i]->toads == 3 && rand8() % 2 != 0 ? 14 : 12);
                    }
                } else {
                    toadInTheBox_Phase = TOAD_GAME_EXIT;
                    toadInTheBox_Timer = 0;
                }
            } else if (toadInTheBox_Timer - 61 < 30) {
                f32 rate = 1.0 - (toadInTheBox_Timer - 60) / 30.0f;

                rate = rate * rate;
                omSetSca(toadInTheBox_SignObj, (1.0 - rate) * 0.4, 0.5f, 0.8f);
                if (toadInTheBox_Timer == 62) {
                    Hu3DModelScaleSet(toadInTheBox_PlayerObjs[toadInTheBox_Winner]->model[1], 1.0f, 1.0f, 0.5f);
                }
                if (toadInTheBox_Timer == 63) {
                    Hu3DModelScaleSet(toadInTheBox_PlayerObjs[toadInTheBox_Winner]->model[1], 1.0f, 1.0f, 0.0f);
                }
            } else if (toadInTheBox_Timer == 180) {
                toadInTheBox_Phase = TOAD_GAME_EXIT;
                toadInTheBox_Timer = 0;
            }
            break;
        case TOAD_GAME_EXIT:
            if (toadInTheBox_Timer == 1) {
                InitFadeOut(0, 20);
            } else if (toadInTheBox_Timer >= 25) {
                toadInTheBox_IsLeaving = 1;
            }
            break;
        case TOAD_GAME_DRAW:
            if (toadInTheBox_Timer == 1) {
                for (i = 0; i < 4; i++) {
                    MgPlayerData *data = toadInTheBox_PlayerObjs[i]->data;

                    if (toadInTheBox_Boxes[i]->state != BOX_CAUGHT &&
                        (toadInTheBox_Boxes[i]->state != BOX_OPENS || toadInTheBox_Boxes[i]->timer >= 11)) {
                        toadInTheBox_Boxes[i]->state = BOX_LOST;
                        toadInTheBox_Boxes[i]->timer = 0;
                    }
                    if (data->stateFlags == 2 && data->squashTime < 60) {
                        data->squashTime = 60;
                    } else if (data->stateFlags == 1) {
                        data->squashTime = 120;
                    }
                    toadInTheBox_BoxObjs[i]->trans.y = 1280.0f;
                }
                HuAudSeqFadeOut(40);
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerValueSet(0);
            } else if (toadInTheBox_Timer == 60) {
                if (!_CheckFlag(FLAG_COASTER)) {
                    for (i = 0; i < 4; i++) {
                        if (toadInTheBox_Boxes[i]->state == BOX_CAUGHT && toadInTheBox_Boxes[i]->timer < 11) {
                            toadInTheBox_Boxes[i]->state = BOX_LOST;
                            toadInTheBox_Boxes[i]->timer = 0;
                            toadInTheBox_Boxes[i]->height = HmfModelData[toadInTheBox_BoxObjs[i]->model[1]].pos.y;
                        } else if (toadInTheBox_Boxes[i]->state == BOX_CAUGHT && toadInTheBox_Boxes[i]->timer >= 11) {
                            toadInTheBox_Boxes[i]->state = BOX_LOST;
                            toadInTheBox_Boxes[i]->timer = 0;
                            toadInTheBox_Boxes[i]->height = HmfModelData[toadInTheBox_ToadObjs[i]->model[0]].pos.y + 55.0;
                        } else if (toadInTheBox_Boxes[i]->state == BOX_OPENS && toadInTheBox_Boxes[i]->timer < 11) {
                            toadInTheBox_Boxes[i]->state = BOX_LOST;
                            toadInTheBox_Boxes[i]->timer = 0;
                            toadInTheBox_Boxes[i]->height = HmfModelData[toadInTheBox_ToadObjs[i]->model[3]].pos.y + 55.0;
                        } else {
                            toadInTheBox_Boxes[i]->state = BOX_GONE;
                            toadInTheBox_Boxes[i]->timer = 0;
                        }
                    }
                    if (toadInTheBox_IsLeaving == 0 && omSysExitReq == 0) {
                        PlayMusic(0x57);
                    }
                    GMesTimerEnd();
                    GMesCreate(GMES_MES_DRAW);
                    HuAudSeqMasterVolSet(0x7F);
                    GMesTimerEnd();
                    for (i = 0; i < 4; i++) {
                        MgPlayerMotionSet(toadInTheBox_PlayerObjs[i], toadInTheBox_Players[i]->toads < 3    ? 14
                                                     : toadInTheBox_Players[i]->toads == 3 && rand8() % 2 != 0 ? 14 : 12);
                    }
                } else {
                    toadInTheBox_Phase = TOAD_GAME_EXIT;
                    toadInTheBox_Timer = 0;
                }
            } else if (toadInTheBox_Timer == 180) {
                InitFadeOut(0, 20);
            } else if (toadInTheBox_Timer >= 205) {
                toadInTheBox_IsLeaving = 1;
            }
            break;
    }
    toadInTheBox_Timer++;
    if (toadInTheBox_IsLeaving != 0 || omSysExitReq != 0) {
        if (omSysExitReq != 0) {
            if (toadInTheBox_ExitTimer == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            toadInTheBox_ExitTimer++;
            if (toadInTheBox_ExitTimer < 25) {
                return;
            }
        }
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

/* loads the ground and sets up the view */
void toadInTheBox_CameraInit(omObjData *obj) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x340002, 0x49D);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    Center.x = 0.0f;
    Center.y = 360.0f;
    Center.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 3450.0f;
    MgObjFlagSet(obj, 2, 0.0f);
    MgPlayerFallSpeedSet(obj, 0.01f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    work->no = 0;
}

// The floor under the first player.
void toadInTheBox_Floor1Main(omObjData *obj) {
    toadInTheBox_FloorInit(obj, 0);
}

// The floor under the second player.
void toadInTheBox_Floor2Main(omObjData *obj) {
    toadInTheBox_FloorInit(obj, 1);
}

// The floor under the third player.
void toadInTheBox_Floor3Main(omObjData *obj) {
    toadInTheBox_FloorInit(obj, 2);
}

// The floor under the fourth player.
void toadInTheBox_Floor4Main(omObjData *obj) {
    toadInTheBox_FloorInit(obj, 3);
}

/* the floor under one player */
void toadInTheBox_FloorInit(omObjData *obj, s32 index) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x340002, 0x49D);
    obj->trans.x = index * 245.0 * 1.08 + -367.5 * 1.08;
    obj->trans.y = -200.0f;
    obj->trans.z = 140.0f;
    obj->model[1] = ModelRead(0x340002, 0x4DD);
    obj->model[2] = ModelRead(0x340003, 0x4DD);
    obj->model[3] = ModelRead(0x340004, 0x4DD);
    obj->model[4] = ModelRead(0x340005, 0x4DD);
    obj->model[5] = ModelRead(0x340006, 0x4DD);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 87.5f, 197.5f, -100.0f, -100.0f, 100.0f, 800.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    work->no = 0;
}

// The box above the first player.
void toadInTheBox_Box1Main(omObjData *obj) {
    toadInTheBox_BoxInit(obj, 0);
}

// The box above the second player.
void toadInTheBox_Box2Main(omObjData *obj) {
    toadInTheBox_BoxInit(obj, 1);
}

// The box above the third player.
void toadInTheBox_Box3Main(omObjData *obj) {
    toadInTheBox_BoxInit(obj, 2);
}

// The box above the fourth player.
void toadInTheBox_Box4Main(omObjData *obj) {
    toadInTheBox_BoxInit(obj, 3);
}

/* the box above one player */
void toadInTheBox_BoxInit(omObjData *obj, s32 index) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x340002, 0x49D);
    obj->model[1] = ModelRead(0x340008, 0x4B9);
    HmfModelObjAttrSet(obj->model[1], 0x600, 0x400);
    obj->trans.x = index * 245.0 + -367.5;
    obj->trans.y = 1280.0f;
    obj->trans.z = 250.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = 1.2f;
    obj->scale.y = 1.2f;
    obj->scale.z = 1.2f;
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 200.0f, 200.0f, -100.0f, -100.0f, 100.0f, 100.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    work->no = 0;
}

/* loads the background and the screen */
void toadInTheBox_ScreenInit(omObjData *obj) {
    toadInTheBox_BackSprite = InitEspriteSlot(espFileLoad(0x34000B), 0, 0);
    espDispOff(toadInTheBox_BackSprite);
    toadInTheBox_ScreenSprite = InitEspriteSlot(espFileLoad(0x34000C), 0, 0);
    espDispOff(toadInTheBox_ScreenSprite);
    obj->func = toadInTheBox_ScreenMain;
}

/* draws the screen, and shakes it after a hit */
void toadInTheBox_ScreenMain(omObjData *obj) {
    s8 i;

    toadInTheBox_ScreenDraw(toadInTheBox_BackSprite, 0.0f, toadInTheBox_ShakeDir * toadInTheBox_ShakePower, 1.0f);
    if (toadInTheBox_ScreenTimer == 1) {
        Hu3DModelAttrChange(toadInTheBox_FrontObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(toadInTheBox_StageObj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(toadInTheBox_FrontObj->model[0], 0.0f);
        Hu3DMotionTimeSet(toadInTheBox_StageObj->model[0], 0.0f);
    } else if (toadInTheBox_ScreenTimer % 20 == 0 && toadInTheBox_ScreenTimer != 0) {
        Hu3DModelAttrChange(toadInTheBox_FrontObj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(toadInTheBox_StageObj->model[0], HU3D_ATTR_DISPOFF, 0);
        toadInTheBox_TexAnimFrameSet(toadInTheBox_FrontObj, 0);
        toadInTheBox_TexAnimFrameSet(toadInTheBox_StageObj, 0);
    }
    if (omPauseChk() + omAllPauseF == 0) {
        toadInTheBox_ScreenTimer -= toadInTheBox_ScreenTimer != 0;
    }
    for (i = 0; i < 4; i++) {
        if (toadInTheBox_Boxes[i]->state == BOX_TURNS) {
            Hu3DModelPosSet(toadInTheBox_BoxObjs[i]->model[1], toadInTheBox_BoxObjs[i]->trans.x,
                          toadInTheBox_BoxObjs[i]->trans.y + toadInTheBox_ShakeDir * toadInTheBox_ShakePower * 3.6875, toadInTheBox_BoxObjs[i]->trans.z);
        }
    }
    Center.y = toadInTheBox_ShakeDir * toadInTheBox_ShakePower * 3.6875 + 350.0;
    toadInTheBox_ShakeDir = -toadInTheBox_ShakeDir;
    toadInTheBox_ShakePower -= toadInTheBox_ShakeDir == 1 && toadInTheBox_ShakePower > 0;
}

/* sets up one player */
void toadInTheBox_PlayerInit(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z) {
    s32 attr1 = 0x4B9;
    s32 attr2 = 0x49D;

    MgPlayerCreate(obj, dir, file, player, attr1, attr2);
    MgPlayerMotionParamSet(obj->data, MG_CB_FALL_START, toadInTheBox_BoxHitCheck);
    obj->model[3] = ModelRead3(7, 0x48D);
    obj->model[4] = ModelRead3(8, 0x48D);
    obj->model[6] = ModelRead3(9, 0x48D);
    obj->model[5] = ModelRead3(10, 0x48D);
    obj->model[7] = ModelRead3(12, 0x48D);
    obj->model[8] = ModelRead3(11, 0x48D);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 13, toadInTheBox_WinMotion != 0 ? dir | 0x4E : dir | 0x4F, 1, 120);
    MgPlayerMotionRegisterData(obj, 14, dir | 0x57, 1, 100);
    MgPlayerMotionRegisterData(obj, 12, dir | 0x55, 1, 120);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
    MgPlayerHitFlagSet(obj, 7, 2);
    MgPlayerHitFlagSet(obj, 8, 2);
    toadInTheBox_Players[player]->character = gPlayers[player].character;
    toadInTheBox_Players[player]->difficulty = gPlayers[player].flags & PLAYER_IS_CPU ? gPlayers[player].cpu_difficulty : -1;
    toadInTheBox_Players[player]->port = gPlayers[player].port;
}

// Sets up the first player.
void toadInTheBox_Player1Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[0].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[0].character].motionDir;
    MgPlayerData *data;

    toadInTheBox_PlayerInit(obj, dir, file, 0, -367.5f, 300.0f, 250.0f);
    data = obj->data;
    data->playerNo = 0;
    obj->func = toadInTheBox_PlayerMain;
}

// Sets up the second player.
void toadInTheBox_Player2Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[1].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[1].character].motionDir;
    MgPlayerData *data;

    toadInTheBox_PlayerInit(obj, dir, file, 1, -122.5f, 300.0f, 250.0f);
    data = obj->data;
    data->playerNo = 1;
    obj->func = toadInTheBox_PlayerMain;
}

// Sets up the third player.
void toadInTheBox_Player3Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[2].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[2].character].motionDir;
    MgPlayerData *data;

    toadInTheBox_PlayerInit(obj, dir, file, 2, 122.5f, 300.0f, 250.0f);
    data = obj->data;
    data->playerNo = 2;
    obj->func = toadInTheBox_PlayerMain;
}

// Sets up the fourth player.
void toadInTheBox_Player4Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[3].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[3].character].motionDir;
    MgPlayerData *data;

    HuAudFXPlay(0x4A8);
    toadInTheBox_PlayerInit(obj, dir, file, 3, 367.5f, 300.0f, 250.0f);
    data = obj->data;
    data->playerNo = 3;
    obj->func = toadInTheBox_PlayerMain;
}

/* not used */
void toadInTheBox_PlayerUnused(omObjData *obj, s32 player) {
    s32 file = CharFileNoTbl[gPlayers[player].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    f32 x[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 y[4] = { 10.0f, 30.0f, 0.0f, 20.0f };
    f32 z[4] = { 10.0f, -20.0f, 30.0f, 40.0f };
    f32 posX = x[player];
    f32 posY = y[player];
    f32 posZ = z[player];

    toadInTheBox_PlayerInit(obj, dir, file, player, posX, posY, posZ);
    obj->func = toadInTheBox_PlayerMain;
}

/* the players, the boxes over them, and their toads */
void toadInTheBox_PlayerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s16 index = data->playerNo;
    s16 last = -1;
    f32 speed[6] = { 7.5f, 12.5f, 17.5f, 25.0f, 50.0f, 0.0f };
    BoxPlayer *player;
    BoxState *box;
    u16 held;
    u16 pressed;
    u16 repeated;
    s8 stickX;
    s8 stickY;
    s16 stickXAccum;
    s16 stickYAccum;
    s32 mask;
    f32 angle;

    player = toadInTheBox_Players[index];
    box = toadInTheBox_Boxes[index];
    if (toadInTheBox_Phase == TOAD_GAME_INTRO && toadInTheBox_Timer < 2) {
        return;
    }
    if (index == 0) {
        toadInTheBox_HitState[0] = toadInTheBox_HitState[1] = toadInTheBox_HitState[2] = toadInTheBox_HitState[3] = 0;
    }
    held = HuPadBtn[player->port];
    pressed = HuPadBtnDown[player->port];
    repeated = HuPadBtnRep[player->port];
    stickX = HuPadStkX[player->port];
    stickY = HuPadStkY[player->port];
    stickXAccum = HuPadStkXAccum[player->port];
    stickYAccum = HuPadStkYAccum[player->port];
    mask = (box->state == BOX_TURNS && player->difficulty == -1 && toadInTheBox_Phase == TOAD_GAME_PLAY) * CONT_A;
    HuPadBtn[player->port] &= mask;
    HuPadBtnDown[player->port] &= mask;
    HuPadBtnRep[player->port] &= mask;
    HuPadStkX[player->port] = 0;
    HuPadStkY[player->port] = 0;
    HuPadStkXAccum[player->port] = 0;
    HuPadStkYAccum[player->port] = 0;
    if (box->state == BOX_TURNS && toadInTheBox_Phase == TOAD_GAME_PLAY && ((MgPlayerData *) obj->data)->squashTime == 0) {
        switch (player->difficulty) {
            case 0:
                switch (player->step) {
                    case 0:
                        player->step++;
                        player->wait = rand8() % 90 + 30;
                    case 1:
                        if (--player->wait == 0) {
                            PRESS_A(player);
                        }
                        break;
                    case 2:
                        break;
                }
                break;
            case 1:
                switch (player->step) {
                    case 0:
                        player->step++;
                        player->wait = rand8() % 60 + 20 + player->toads;
                    case 1:
                        if (--player->wait != 0) {
                            break;
                        }
                        player->step++;
                        player->wait = rand8() % 12 - 4;
                    case 2:
                        ANGLE_AFTER(angle, player->wait, speed[player->toads]);
                        if (angle == 0.0) {
                            PRESS_A(player);
                        }
                        break;
                    case 3:
                        player->step--;
                        break;
                }
                break;
            case 2:
                switch (player->step) {
                    case 0:
                        player->step++;
                        player->wait = rand8() % 20 + 15 + player->toads * 10;
                    case 1:
                        if (--player->wait != 0) {
                            break;
                        }
                        player->step++;
                        player->wait = rand8() % 8 - 4;
                    case 2:
                        ANGLE_AFTER(angle, player->wait, speed[player->toads]);
                        if (angle == 0.0) {
                            PRESS_A(player);
                        }
                        break;
                    case 3:
                        player->step--;
                        break;
                }
                break;
            case 3:
                switch (player->step) {
                    s32 longWait;
                    s32 shortWait;
                    s16 wait;

                    case 0:
                        player->step++;
                        longWait = rand8() % 30 + 10;
                        shortWait = rand8() % 10 + 10;
                        if (player->toads != 1) {
                            shortWait = 3;
                        } else {
                            shortWait += 3;
                        }
                        if (player->toads == 2) {
                            wait = shortWait + longWait;
                        } else {
                            wait = shortWait;
                        }
                        player->wait = wait;
                    case 1:
                        if (--player->wait != 0) {
                            break;
                        }
                        if (player->toads >= 3) {
                            player->step = 4;
                            player->wait = rand8() % 10 + 1;
                            break;
                        }
                        player->step++;
                        player->wait = rand8() % 4;
                    case 2:
                        ANGLE_AFTER(angle, player->wait, speed[player->toads]);
                        if (angle == 0.0) {
                            PRESS_A(player);
                        }
                        break;
                    case 4:
                        if (--player->wait != 0) {
                            break;
                        }
                        player->step++;
                    case 5:
                        PRESS_A(player);
                        break;
                    case 3:
                    case 6:
                        player->step--;
                        break;
                }
                break;
            case -1:
                player->step = 0;
                player->wait = 0;
                break;
        }
    }
    MgPlayerMain(obj);
    if (toadInTheBox_Phase == TOAD_GAME_INTRO && toadInTheBox_Timer < 60) {
        HuAudFXStop(data->soundNo);
    }
    Hu3DModelRotSet(obj->model[1], HmfModelData[obj->model[1]].pos.y / 60.0 + 7.0, 0.0f, 0.0f);
    HuPadBtn[player->port] = held;
    HuPadBtnDown[player->port] = pressed;
    HuPadBtnRep[player->port] = repeated;
    HuPadStkX[player->port] = stickX;
    HuPadStkY[player->port] = stickY;
    HuPadStkXAccum[player->port] = stickXAccum;
    HuPadStkYAccum[player->port] = stickYAccum;
    if (toadInTheBox_PuffTime[index] == 1) {
        Hu3DModelAttrChange(toadInTheBox_PuffObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    toadInTheBox_PuffTime[index] -= toadInTheBox_PuffTime[index] != 0;
    while (last != box->state) {
        last = box->state;
        switch (last) {
            case BOX_LOST:
                if (box->timer == 0) {
                    toadInTheBox_TexAnimFrameSet(toadInTheBox_PuffObjs[index], 0);
                    omSetTra(toadInTheBox_PuffObjs[index], PLAYER_X(index) - 15.0, box->height, 250.0f);
                    Hu3DModelAttrChange(toadInTheBox_PuffObjs[index]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(toadInTheBox_PuffObjs[index]->model[0], 0.0f);
                    toadInTheBox_PuffTime[index] = 20;
                } else if (box->timer == 10) {
                    box->state = BOX_GONE;
                    box->timer = 0;
                    Hu3DModelAttrChange(toadInTheBox_BoxObjs[index]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadInTheBox_EnemyObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                break;
            case BOX_RESTS:
                if (box->timer < 31) {
                    break;
                }
                box->state = BOX_TURNS;
                box->timer = 0;
            case BOX_FALLS:
                if (box->timer < 8) {
                    box->angle += speed[player->toads] * (box->timer / 8.0);
                    WRAP_ANGLE(box->angle);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], box->angle, 0.0f, 0.0f);
                } else {
                    box->state = BOX_TURNS;
                    box->timer = 0;
                }
                break;
            case BOX_TURNS:
                if (box->hit == 1) {
                    box->state = BOX_STOPS;
                    box->timer = 0;
                    box->count += box->count < 0xFFFF;
                    player->step = 0;
                } else {
                    box->angle += speed[player->toads];
                    WRAP_ANGLE(box->angle);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], box->angle, 0.0f, 0.0f);
                }
                break;
            case BOX_STOPS:
                if (box->timer == 0) {
                    f32 hits = box->count / 20.0;
                    f32 time = toadInTheBox_Timer / (f32) GAME_FRAMES;
                    f32 pile = player->toads / 4.0;
                    f32 person = player->difficulty != -1 ? 1.0f : 0.0f;
                    f32 lead = (player->toads - (toadInTheBox_Players[(index + 1) % 4]->toads + toadInTheBox_Players[(index + 2) % 4]->toads +
                                                 toadInTheBox_Players[(index + 3) % 4]->toads) / 3.0) / 8.0;
                    f32 limits[5] = { 45.0f, 135.0f, 225.0f, 315.0f, 360.0f };
                    f32 luck;

                    time = time >= 0.5 ? 1.0f : time * 2.0;
                    hits = hits >= 1.0 ? 1.0f : hits;
                    luck = 1.0 - lead * 1.25 + time * 0.25 + hits * 0.625 - person * 0.25;
                    luck = (luck - 1.0) * (pile * 0.5 + 0.5) + 1.0;
                    luck = luck < 0.25 - pile * 0.75   ? 0.25 - pile * 0.75
                           : luck > pile * 0.25 + 1.75 ? pile * 0.25 + 1.75
                                                       : luck;
                    luck = 1.0 - luck;
                    limits[0] = 45.0 - luck * 45.0;
                    limits[1] = 135.0 - luck * 15.0;
                    limits[2] = luck * 15.0 + 225.0;
                    limits[3] = luck * 45.0 + 315.0;
                    box->fromAngle = box->angle;
                    {
                        s16 i;

                        for (i = 0; i < 5; i++) {
                            if (box->angle < limits[i]) {
                                box->angle = (f32) (s16) (i % 4) * 90.0;
                                break;
                            }
                        }
                    }
                    if (toadInTheBox_LastToadPlayer >= 1 && toadInTheBox_LastToadPlayer < 5 && box->angle == 0.0 && player->toads == 4) {
                        box->fromAngle = box->angle = (f32) (rand8() % 3) * 90.0 + 90.0;
                        box->fromAngle += (f32) (rand8() % 20) - 10.0;
                    }
                    if (box->angle - box->fromAngle < -180.0) {
                        box->fromAngle -= 360.0;
                    }
                    if (box->angle - box->fromAngle > 180.0) {
                        box->fromAngle += 360.0;
                    }
                    if ((toadInTheBox_LastToadPlayer < 1 || toadInTheBox_LastToadPlayer >= 5) && box->angle == 0.0 && player->toads == 4) {
                        toadInTheBox_LastToadPlayer = 5;
                        toadInTheBox_HitState[index] = 1;
                    }
                }
                {
                    f32 rate = box->timer / 10.0f * 0.75 + 0.25;

                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], rate * box->angle + box->fromAngle * (1.0 - rate), 0.0f, 0.0f);
                }
                if (box->timer >= 10) {
                    box->angle = box->angle - (f32) ((s32) box->angle / 360) * 360.0;
                    box->angle = box->angle + (box->angle < 0.0 ? 360.0 : 0.0);
                    box->state = box->angle == 0.0 ? BOX_CAUGHT
                             : box->angle == 90.0 ? BOX_TIPS
                             : box->angle == 180.0 ? BOX_DROPS : BOX_ENEMY;
                    box->timer = 0;
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], PLAYER_X(index), PILE_Y(player->toads, 280.0), 250.0f);
                } else if (box->timer > 0) {
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], PLAYER_X(index),
                                  PILE_Y(player->toads, 280.0) + (-(f32) (box->timer - 5) * (box->timer - 5) / 25.0f + 1.0) * 100.0,
                                  250.0f);
                }
                break;
            case BOX_OPENS:
                if (box->timer == 0) {
                    s16 sound;

                    box->count = 0;
                    player->toads++;
                    Hu3DModelAttrChange(toadInTheBox_FloorObjs[index]->model[player->toads], HU3D_ATTR_DISPOFF, 0);
                    toadInTheBox_BoxObjs[index]->trans.x = PLAYER_X(index);
                    toadInTheBox_BoxObjs[index]->trans.y = PILE_Y(player->toads, 280.0);
                    toadInTheBox_BoxObjs[index]->trans.z = 250.0f;
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x, toadInTheBox_BoxObjs[index]->trans.y,
                                  toadInTheBox_BoxObjs[index]->trans.z);
                    MgObjBoxWallSet(toadInTheBox_BoxObjs[index], 200.0f, 200.0f, -100.0f, -100.0f, 100.0f, 100.0f);
                    sound = HuAudFXPlayPlayerChecked(0x266, index);
                    HuAudFXPitchSet(sound, rand8() % 100 - 50);
                    HuAudFXPanSet(sound, toadInTheBox_SoundPan[index]);
                }
                if (box->timer < 31) {
                    f32 rate = 1.0 - box->timer / 24.0f;
                    f32 nextRate = 1.0 - (box->timer + 1) / 24.0f;
                    s16 i;

                    rate = 1.0 - rate;
                    nextRate = 1.0 - nextRate;
                    if (player->toads == 5 && toadInTheBox_Winner != index) {
                        rate = 0.0f;
                        if (box->timer < 10) {
                            toadInTheBox_FloorObjs[index]->trans.x = FRONT_X(index);
                            toadInTheBox_FloorObjs[index]->trans.z = -220.0f;
                            toadInTheBox_FloorObjs[index]->trans.y = (player->toads - 2 + rate) * (player->toads == 1 ? 90.0 : 78.0) + 4.0;
                        }
                        if (box->timer == 10 && player->toads >= 5 && toadInTheBox_Winner != index) {
                            box->state = BOX_GONE;
                            box->timer = 0;
                            Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        }
                    } else {
                        if (box->timer >= 25) {
                            s32 rest = 29 - box->timer;

                            rate = SPRING(box->timer, rest, 0.5);
                        }
                        if (box->timer + 1 >= 25) {
                            s32 rest = 29 - (box->timer + 1);

                            nextRate = SPRING(box->timer + 1, rest, 0.333);
                        }
                        if (box->timer + 1 == 30) {
                            nextRate = 1.0f;
                        }
                        if (box->timer < 30) {
                            toadInTheBox_FloorObjs[index]->trans.x = FRONT_X(index);
                            toadInTheBox_FloorObjs[index]->trans.z = -220.0f;
                            toadInTheBox_FloorObjs[index]->trans.y = (player->toads - 2 + nextRate) * (player->toads == 1 ? 90.0 : 78.0) + 4.0;
                        }
                    }
                    if (box->timer == 10) {
                        Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelTPLvlSet(toadInTheBox_ToadObjs[index]->model[3], 255);
                    } else if (box->timer < 10) {
                        Hu3DModelTPLvlSet(toadInTheBox_ToadObjs[index]->model[3], (1.0 - box->timer / 10.0f) * 160.0);
                        Hu3DMotionTimeSet(toadInTheBox_ToadObjs[index]->model[3], box->timer * 6 % 60);
                        Hu3DModelPosSet(toadInTheBox_ToadObjs[index]->model[3], PLAYER_X(index),
                                      230.0 - sindf((box->timer + 40) * 7.0) * ((1.0 - (box->timer + 40) / 60.0f) * 25.0 + 25.0) +
                                          (player->toads - 1) * 78.0,
                                      250.0f);
                    }
                    if (player->toads == 1) {
                        Hu3DModelPosSet(toadInTheBox_FloorObjs[index]->model[1], CARD_X(index), -15.0f, 110.0f);
                        toadInTheBox_FloorObjs[index]->scale.x = 1.75f;
                        toadInTheBox_FloorObjs[index]->scale.y = box->timer / 30.0f * 1.75f;
                        toadInTheBox_FloorObjs[index]->scale.z = 1.0f;
                        Hu3DModelScaleSet(toadInTheBox_FloorObjs[index]->model[1], 1.57375f, rate * 1.57375, 1.0f);
                    } else {
                        Hu3DModelPosSet(toadInTheBox_FloorObjs[index]->model[player->toads], CARD_X(index), -15.0f,
                                      (f32) (player->toads - 1) * -3.0 + 110.0);
                        for (i = 1; i < player->toads; i++) {
                            Hu3DModelPosSet(toadInTheBox_FloorObjs[index]->model[i], CARD_X(index),
                                          (player->toads - i - 1) * 81.9642857 + -15.0 + rate * 81.9642857,
                                          (f32) (i - 1) * -3.0 + 110.0);
                        }
                        Hu3DModelScaleSet(toadInTheBox_FloorObjs[index]->model[player->toads], 1.57375f, rate * 1.57375, 1.0f);
                    }
                }
                if (box->timer >= 30) {
                    f32 rate = 1.0 - (box->timer - 30) / 15.0f;

                    rate *= rate;
                    if (box->timer == 30) {
                        box->angle = toadInTheBox_ToadSides[player->toads - 1] * 90;
                        if (player->toads >= 5 || toadInTheBox_Phase != TOAD_GAME_PLAY) {
                            box->state = BOX_GONE;
                            box->timer = 0;
                        } else {
                            Hu3DModelAttrChange(toadInTheBox_BoxObjs[index]->model[1], HU3D_ATTR_DISPOFF, 0);
                        }
                        Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], box->angle, 0.0f, 0.0f);
                    }
                    if (box->timer >= 45) {
                        box->state = toadInTheBox_Phase == TOAD_GAME_PLAY ? BOX_TURNS : BOX_GONE;
                        box->timer = 0;
                    } else if (player->toads < 5 && box->timer >= 45 - (player->toads + 3) * 3) {
                        box->angle = box->angle + speed[player->toads] * (((s16) ((player->toads + 3) * 3 - 45) + box->timer) /
                                                                          (f32) ((player->toads + 3) * 3));
                        WRAP_ANGLE(box->angle);
                        Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], box->angle, 0.0f, 0.0f);
                    }
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x,
                                  toadInTheBox_BoxObjs[index]->trans.y + rate * (6 - player->toads) * 80.0, toadInTheBox_BoxObjs[index]->trans.z);
                }
                break;
            case BOX_CAUGHT:
                if (box->timer == 0) {
                    toadInTheBox_TexAnimFrameSet(toadInTheBox_PuffObjs[index], 0);
                    omSetTra(toadInTheBox_PuffObjs[index], PLAYER_X(index) - 15.0, PILE_Y(player->toads, 300.0), 250.0f);
                    Hu3DModelAttrChange(toadInTheBox_PuffObjs[index]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(toadInTheBox_PuffObjs[index]->model[0], 0.0f);
                    toadInTheBox_PuffTime[index] = 20;
                    HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x269, index), toadInTheBox_SoundPan[index]);
                } else if (box->timer == 10) {
                    Hu3DModelAttrChange(toadInTheBox_BoxObjs[index]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[0], HU3D_ATTR_DISPOFF, 0);
                    omSetTra(toadInTheBox_ToadObjs[index], PLAYER_X(index), PILE_Y(player->toads, 230.0), 250.0f);
                    Hu3DMotionCopy(toadInTheBox_ToadObjs[index]->model[0], toadInTheBox_ToadObjs[0]->model[1]);
                    Hu3DMotionTimeSet(toadInTheBox_ToadObjs[index]->model[0], 1.0f);
                    HuAudFXPanSet(HuAudFXPlay(rand8() % 3 != 0 ? (rand8() % 2 ? 0x26B : 0x26A) : 0x265), toadInTheBox_SoundPan[index]);
                } else if (box->timer >= 11 && box->timer < 25) {
                    omSetTra(toadInTheBox_ToadObjs[index], PLAYER_X(index),
                             230.0 - sindf((box->timer - 25) * 10.0) * ((1.0 - (box->timer - 25) / 60.0f) * 25.0 + 35.0) +
                                 player->toads * 78.0,
                             250.0f);
                } else if (box->timer >= 25 && box->timer < 85) {
                    if (box->timer == 25) {
                        Hu3DMotionCopy(toadInTheBox_ToadObjs[index]->model[0], toadInTheBox_ToadObjs[0]->model[2]);
                        Hu3DMotionTimeSet(toadInTheBox_ToadObjs[index]->model[0], 0.0f);
                        if (toadInTheBox_ScreenTimer < 60 && toadInTheBox_Phase == TOAD_GAME_PLAY) {
                            toadInTheBox_ScreenTimer = toadInTheBox_ScreenTimer % 20 + 60;
                        }
                    }
                    Hu3DMotionTimeSet(toadInTheBox_ToadObjs[index]->model[0], (box->timer - 25) * 6 % 60);
                    omSetTra(toadInTheBox_ToadObjs[index], PLAYER_X(index),
                             230.0 - sindf((box->timer - 25) * 7.0) * ((1.0 - (box->timer - 25) / 60.0f) * 25.0 + 25.0) +
                                 player->toads * 78.0,
                             250.0f);
                }
                if (box->timer == 65) {
                    box->state = BOX_OPENS;
                    box->timer = 0;
                    Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[3], HU3D_ATTR_DISPOFF, 0);
                } else if (box->timer == 85) {
                    Hu3DModelAttrChange(toadInTheBox_ToadObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                break;
            case BOX_ENEMY:
                if (box->timer == 0) {
                    toadInTheBox_TexAnimFrameSet(toadInTheBox_PuffObjs[index], 0);
                    omSetTra(toadInTheBox_PuffObjs[index], PLAYER_X(index) - 15.0, PILE_Y(player->toads, 300.0), 250.0f);
                    Hu3DModelAttrChange(toadInTheBox_PuffObjs[index]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DMotionTimeSet(toadInTheBox_PuffObjs[index]->model[0], 2.0f);
                    toadInTheBox_PuffTime[index] = 20;
                    HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x269, index), toadInTheBox_SoundPan[index]);
                } else if (box->timer == 10) {
                    Hu3DModelAttrChange(toadInTheBox_BoxObjs[index]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(toadInTheBox_EnemyObjs[index]->model[0], HU3D_ATTR_DISPOFF, 0);
                    omSetTra(toadInTheBox_EnemyObjs[index], PLAYER_X(index), PILE_Y(player->toads, 230.0), 250.0f);
                    Hu3DMotionCopy(toadInTheBox_EnemyObjs[index]->model[0], toadInTheBox_EnemyObjs[0]->model[2]);
                    Hu3DMotionTimeSet(toadInTheBox_EnemyObjs[index]->model[0], 0.0f);
                    HuAudFXPanSet(HuAudFXPlay(0x268), toadInTheBox_SoundPan[index]);
                } else if (box->timer >= 11 && box->timer < 300) {
                    f32 jump = (-((f32) (box->timer - 14) * (box->timer - 14)) / 17.0f + 1.0) * 120.0;

                    box->height = HmfModelData[toadInTheBox_EnemyObjs[index]->model[0]].pos.y;
                    if (jump > -220.0) {
                        omSetTra(toadInTheBox_EnemyObjs[index], PLAYER_X(index), PILE_Y(player->toads, 230.0) + jump, 250.0f);
                        Hu3DMotionTimeSet(toadInTheBox_EnemyObjs[index]->model[0], (box->timer - 10) / 10.0f * 3.0);
                    } else {
                        MgPlayerData *data = obj->data;

                        box->timer = 300;
                        omSetTra(toadInTheBox_EnemyObjs[index], PLAYER_X(index), PILE_Y(player->toads, 10.0), 250.0f);
                        MgPlayerSquashStart(obj, 1);
                        data->squashTime = 20;
                        MgPlayerEffectPlay(obj, 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                        HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x264, index), toadInTheBox_SoundPan[index]);
                        omVibrate(data->playerNo, 10, 0, 10);
                        Hu3DMotionTimeSet(toadInTheBox_EnemyObjs[index]->model[0], 7.0f);
                    }
                }
                if (box->timer == 301) {
                    toadInTheBox_ShakeDir = toadInTheBox_ShakePower == 0 ? 1 : toadInTheBox_ShakeDir;
                    toadInTheBox_ShakePower = toadInTheBox_ShakePower < 2 ? 2 : toadInTheBox_ShakePower;
                } else if (box->timer >= 326 && box->timer < 330) {
                    f32 rate = 1.0 - (box->timer - 325) / 5.0f;

                    rate *= rate;
                    omSetSca(toadInTheBox_EnemyObjs[index], 1.0f, rate * 0.1 + 0.9, 1.0f);
                    omSetRot(toadInTheBox_EnemyObjs[index], 5.0 - rate * 5.0, 0.0f, 0.0f);
                } else if (box->timer == 330) {
                    Hu3DMotionShiftSet(toadInTheBox_EnemyObjs[index]->model[0], Hu3DModelMotionGet(toadInTheBox_EnemyObjs[0]->model[1]), 3, 2, 0);
                    omSetSca(toadInTheBox_EnemyObjs[index], 1.0f, 0.9f, 1.0f);
                    omSetRot(toadInTheBox_EnemyObjs[index], 5.0f, 0.0f, 0.0f);
                } else if (box->timer >= 331) {
                    f32 jump = (-((f32) (box->timer - 340) * (box->timer - 340)) / 100.0f + 1.0) * 170.0;
                    f32 rate = 1.0 - (box->timer - 330) / 15.0f;

                    rate *= rate;
                    rate = 1.0 - rate;
                    omSetTra(toadInTheBox_EnemyObjs[index], PLAYER_X(index), PILE_Y(player->toads, 10.0) + jump, 250.0f);
                    omSetSca(toadInTheBox_EnemyObjs[index], 1.0f, 1.0f, 1.0f);
                    omSetRot(toadInTheBox_EnemyObjs[index], 0.0f, 0.0f, 0.0f);
                    Hu3DMotionTimeSet(toadInTheBox_EnemyObjs[index]->model[0], rate > 0.5 ? 14.5f : rate * 2.0 * 11.5 + 3.0);
                    if (box->timer == 335) {
                        toadInTheBox_TexAnimFrameSet(toadInTheBox_PuffObjs[index], 4);
                        Hu3DMotionTimeSet(toadInTheBox_PuffObjs[index]->model[0], 4.0f);
                        Hu3DModelAttrChange(toadInTheBox_PuffObjs[index]->model[0], HU3D_ATTR_DISPOFF, 0);
                        toadInTheBox_PuffTime[index] = 20;
                    } else if (box->timer >= 340) {
                        box->state = BOX_STUN;
                        box->timer = 0;
                        Hu3DModelAttrChange(toadInTheBox_EnemyObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrChange(toadInTheBox_BoxObjs[index]->model[1], HU3D_ATTR_DISPOFF, 0);
                        break;
                    }
                } else if (box->timer == 375) {
                    Hu3DModelAttrChange(toadInTheBox_PuffObjs[index]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                {
                    MgPlayerData *data = obj->data;

                    if (box->timer >= 300 && box->timer < 330 && data->squashTime < STUN_MAX) {
                        // Never true inside of the if above.
                        if (data->squashTime > STUN_MAX) {
                            data->squashTime = STUN_MAX;
                        }
                    }
                    if (box->timer < 330 && data->squashTime > STUN_MAX) {
                        data->squashTime = STUN_MAX;
                    }
                }
                break;
            case BOX_STUN: {
                MgPlayerData *data = obj->data;

                if (data->squashTime > STUN_MAX || data->squashTime == 0) {
                    box->state = BOX_TURNS;
                    box->timer = 0;
                } else {
                    box->angle += speed[player->toads];
                    WRAP_ANGLE(box->angle);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], box->angle, 0.0f, 0.0f);
                    if (data->squashTime < STUN_MAX) {
                        if (player->difficulty == -1 && HuPadBtnDown[data->padNo] & CONT_A) {
                            data->squashTime += 5;
                        }
                        if (data->squashTime > STUN_MAX) {
                            data->squashTime = STUN_MAX;
                        }
                    }
                }
                break;
            }
            case BOX_TIPS:
                if (box->timer == 0) {
                    box->timer = 5;
                }
                if (box->timer >= 10 && box->timer < 15) {
                    f32 rate = 1.0 - (box->timer - 10) / 5.0f;

                    rate *= rate * rate;
                    rate = 1.0 - rate;
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x, toadInTheBox_BoxObjs[index]->trans.y + rate * 30.0,
                                  toadInTheBox_BoxObjs[index]->trans.z);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], 90.0f, 0.0f, (box->timer - 10) / 5.0f * 15.0);
                } else if (box->timer >= 15 && box->timer < 22) {
                    f32 rate = (box->timer - 15) / 7.0f;

                    rate *= rate;
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x,
                                  toadInTheBox_BoxObjs[index]->trans.y + 30.0 - rate * 185.0, toadInTheBox_BoxObjs[index]->trans.z);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], 90.0f, 0.0f, 15.0 - rate * 45.0);
                } else if (box->timer >= 22 && box->timer < 30) {
                    f32 rate = 1.0 - (box->timer - 22) / 7.0f;

                    rate *= rate;
                    rate = 1.0 - rate;
                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x,
                                  toadInTheBox_BoxObjs[index]->trans.y - 155.0 + rate * 155.0, toadInTheBox_BoxObjs[index]->trans.z);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], 90.0f, 0.0f, rate * 30.0 + -30.0);
                    if (box->timer == 22) {
                        MgPlayerData *data = obj->data;

                        MgPlayerEffectPlay(obj, 6, obj->trans.x, obj->trans.y + 40.0, obj->trans.z, -90.0f, 0.0f);
                        MgPlayerSquashStart(obj, 2);
                        HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x262, index), toadInTheBox_SoundPan[index]);
                        omVibrate(data->playerNo, 2, 3, 10);
                        data->squashTime += 30;
                    }
                } else if (box->timer == 30) {
                    box->state = BOX_FALLS;
                    box->timer = 0;
                }
                break;
            case BOX_DROPS:
                if (box->timer == 0) {
                    box->timer = 7;
                }
                if (box->timer >= 8 && box->timer < 15) {
                    f32 rate = -((f32) (box->timer - 7) * (box->timer - 7)) / 52.0f;

                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x, toadInTheBox_BoxObjs[index]->trans.y + rate * 150.0,
                                  toadInTheBox_BoxObjs[index]->trans.z - rate * 20.0);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], box->timer / 15.0f * 30.0 + 164.0, 0.0f, 0.0f);
                    if (box->timer == 14) {
                        MgPlayerData *data = obj->data;

                        MgPlayerEffectPlay(obj, 6, obj->trans.x, obj->trans.y + 65.0, obj->trans.z, -90.0f, 0.0f);
                        HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x262, index), toadInTheBox_SoundPan[index]);
                        omVibrate(data->playerNo, 2, 3, 10);
                        MgObjBoxWallSet(toadInTheBox_BoxObjs[index], 280.0f, 455.0f, -100.0f, -100.0f, 100.0f, 100.0f);
                        box->timer++;
                    }
                } else if (box->timer >= 15 && box->timer < 30) {
                    f32 rate = -((f32) (box->timer - 22) * (box->timer - 22)) / 52.0f;

                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x,
                                  toadInTheBox_BoxObjs[index]->trans.y + rate * (box->timer < 22 ? 150.0 : 205.0),
                                  toadInTheBox_BoxObjs[index]->trans.z - rate * 20.0);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], (box->timer - 15) / 15.0f * 30.0 + 164.0, 0.0f, 0.0f);
                    if (box->timer == 29) {
                        MgPlayerData *data = obj->data;

                        MgObjBoxWallSet(toadInTheBox_BoxObjs[index], 280.0f, 300.0f, -100.0f, -100.0f, 100.0f, 100.0f);
                        MgPlayerSquashStart(obj, 1);
                        MgPlayerEffectPlay(obj, 6, obj->trans.x, obj->trans.y - 0.0, obj->trans.z, -90.0f, 0.0f);
                        HuAudFXPanSet(HuAudFXPlayPlayerChecked(0x263, index), toadInTheBox_SoundPan[index]);
                        omVibrate(data->playerNo, 2, 3, 10);
                        data->squashTime += 90;
                        box->timer++;
                    }
                } else if (box->timer >= 30 && box->timer < 38) {
                    f32 rate = -((f32) (box->timer - 37) * (box->timer - 37)) / 52.0f;

                    Hu3DModelPosSet(toadInTheBox_BoxObjs[index]->model[1], toadInTheBox_BoxObjs[index]->trans.x, toadInTheBox_BoxObjs[index]->trans.y + rate * 205.0,
                                  toadInTheBox_BoxObjs[index]->trans.z);
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[index]->model[1], (box->timer - 30) / 15.0f * 30.0 + 164.0, 0.0f, 0.0f);
                }
                if (box->timer >= 38) {
                    box->state = BOX_FALLS;
                    box->timer = 0;
                }
                break;
            case BOX_WAITS:
            case BOX_GONE:
                break;
        }
        box->hit -= box->hit != 0;
    }
    if (box->state == BOX_ENEMY && box->timer >= 10) {
        box->height = HmfModelData[toadInTheBox_EnemyObjs[index]->model[0]].pos.y;
    } else {
        box->height = HmfModelData[toadInTheBox_BoxObjs[index]->model[1]].pos.y;
    }
    if (index == 3 && toadInTheBox_LastToadPlayer == 5) {
        u8 first = rand8() % 4;
        u8 i;

        for (i = 0; i < 4; i++) {
            u8 other = (i + first) % 4;

            if (toadInTheBox_HitState[other] != 0) {
                if (toadInTheBox_LastToadPlayer == 5) {
                    toadInTheBox_LastToadPlayer = other + 1;
                    toadInTheBox_HitState[other] = 2;
                } else {
                    f32 rate = toadInTheBox_Boxes[other]->timer / 10.0f * 0.75 + 0.25;

                    toadInTheBox_Boxes[other]->fromAngle = toadInTheBox_Boxes[other]->angle = (f32) (rand8() % 3) * 90.0 + 90.0;
                    toadInTheBox_Boxes[other]->fromAngle += (f32) (rand8() % 20) - 10.0;
                    Hu3DModelRotSet(toadInTheBox_BoxObjs[other]->model[1],
                                  rate * toadInTheBox_Boxes[other]->angle + toadInTheBox_Boxes[other]->fromAngle * (1.0 - rate), 0.0f, 0.0f);
                }
            }
        }
    }
    box->timer++;
}

/* a player has hit the box */
s32 toadInTheBox_BoxHitCheck(omObjData *obj) {
    MgPlayerData *data = obj->data;

    toadInTheBox_Boxes[data->playerNo]->hit = 1;
    return 0;
}

/* sets the frame of the texture animation of an object */
void toadInTheBox_TexAnimFrameSet(omObjData *obj, s16 value) {
    HmfModel *model = &HmfModelData[obj->model[0]];

    model->hmf->colorMotion->time = value;
}

/* darkens all but the column of the winner */
void toadInTheBox_WinnerSpotDraw(Gfx **gfx, s32 camera, s32 layer) {
    if ((toadInTheBox_Phase == TOAD_GAME_EXIT && !_CheckFlag(FLAG_COASTER)) || (toadInTheBox_Phase == TOAD_GAME_WINNER && toadInTheBox_Timer >= 60)) {
        gSPDisplayList(gMainGfxPos++, toadInTheBox_WinnerSpotDl);
        gDPSetRenderMode(gMainGfxPos++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(gMainGfxPos++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, 0, 0, 0,
                        toadInTheBox_Phase == TOAD_GAME_EXIT && !_CheckFlag(FLAG_COASTER) ? 96
                        : toadInTheBox_Timer < 70                  ? (u8) ((toadInTheBox_Timer - 60) / 10.0f * 96.0)
                                                           : 96);
        gDPFillRectangle(gMainGfxPos++, 0, 0, toadInTheBox_Winner * 70 + 20, 240);
        gDPFillRectangle(gMainGfxPos++, toadInTheBox_Winner * 70 + 90, 0, 320, 240);
    }
}

/* draws a background without moving it */
void toadInTheBox_BackgroundDraw(s16 sprite) {
    toadInTheBox_ScreenDraw(sprite, 0.0f, 0.0f, 1.0f);
}

/* draws the background, and the screen in the middle while it is on */
void toadInTheBox_ScreenDraw(s16 sprite, f32 x, f32 y, f32 scale) {
    HuSprite *spr;
    HuSprBitmap *frame;
    s16 row;
    s16 col;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    if (scale < 1.0f) {
        scale = 1.0f;
    }
    spr = HuSprGet(espData[sprite].sprGrp, 0);
    frame = &spr->res->images[spr->imageNo];
    gSPDisplayList(gMainGfxPos++, toadInTheBox_ScreenDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    for (row = 0; row < 240; row += TILE_SIZE) {
        for (col = 0; col < 320; col += TILE_SIZE) {
            if ((toadInTheBox_ScreenTimer - 1) % 20 >= 10 && col >= 40 && col < 280 && row >= 80) {
                continue;
            }
            left = (col - 160) * scale + 160.0f + x;
            right = (col + TILE_LAST - 160) * scale + 160.0f + x;
            top = (row - 120) * scale + 120.0f + y;
            bottom = (row + TILE_LAST - 120) * scale + 120.0f + y;
            gDPLoadTextureTile(gMainGfxPos++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 240, col, row,
                               col + TILE_LAST, row + TILE_LAST, 0, G_TX_MIRROR | G_TX_CLAMP, G_TX_MIRROR | G_TX_CLAMP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, RECT_POS(left, left), RECT_POS(top, top), RECT_POS(right, right),
                                    RECT_POS(bottom, bottom), G_TX_RENDERTILE, col << 5, row << 5, 1 << 10, 1 << 10);
        }
    }
    if ((toadInTheBox_ScreenTimer - 1) % 20 >= 10) {
        spr = HuSprGet(espData[toadInTheBox_ScreenSprite].sprGrp, 0);
        frame = &spr->res->images[spr->imageNo];
        gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
        for (row = 0; row < 160; row += TILE_SIZE) {
            for (col = 0; col < 240; col += TILE_SIZE) {
                left = col;
                right = col + TILE_LAST;
                right = right >= 240.0f ? 240.0f : right;
                right = right >= 240.0f ? 240.0f : right;
                top = row + y;
                bottom = top + 41.0f;
                bottom = bottom >= 160.0f ? 160.0f : bottom;
                gDPLoadTextureTile(gMainGfxPos++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, 240, 160, col, row,
                                   col + TILE_LAST, row + TILE_LAST, 0, G_TX_MIRROR | G_TX_CLAMP,
                                   G_TX_MIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gSPScisTextureRectangle(gMainGfxPos++, RECT_POS(left, left + 40.0f), RECT_POS(top, top + 80.0f),
                                        RECT_POS(right, right + 40.0f), RECT_POS(bottom, bottom + 80.0f), G_TX_RENDERTILE, col << 5,
                                        row << 5, 1 << 10, 1 << 10);
            }
        }
    }
    if (toadInTheBox_Phase == TOAD_GAME_INTRO && toadInTheBox_Timer < 75) {
        gSPDisplayList(gMainGfxPos++, toadInTheBox_WinnerSpotDl);
        gDPSetRenderMode(gMainGfxPos++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(gMainGfxPos++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetAlphaDither(gMainGfxPos++, G_AD_PATTERN);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, 0, 0, 0,
                        toadInTheBox_Timer >= 45 ? 96 - (u8) ((toadInTheBox_Timer - 45) / 30.0f * 96.0) : 96);
        gDPFillRectangle(gMainGfxPos++, 0, 0, 320, 240);
    }
    if ((toadInTheBox_Phase == TOAD_GAME_EXIT && !_CheckFlag(FLAG_COASTER)) || (toadInTheBox_Phase == TOAD_GAME_WINNER && toadInTheBox_Timer >= 60)) {
        gSPDisplayList(gMainGfxPos++, toadInTheBox_WinnerSpotDl);
        gDPSetRenderMode(gMainGfxPos++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(gMainGfxPos++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, 0, 0, 0,
                        toadInTheBox_Phase == TOAD_GAME_EXIT && !_CheckFlag(FLAG_COASTER) ? 96
                        : toadInTheBox_Timer < 70                  ? (u8) ((toadInTheBox_Timer - 60) / 10.0f * 96.0)
                                                           : 96);
        gDPFillRectangle(gMainGfxPos++, toadInTheBox_Winner * 70 + 20, 0, toadInTheBox_Winner * 70 + 90, 240);
    }
}

