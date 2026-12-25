/*
 * The ending of the game: a theatre in which the actors come out in pairs, Bowser last, and get their applause. Then
 * the credits follow. START skips the scene if it was seen before.
 *
 * ending_Main runs the three parts. The rest are tools for them: curtain, lift, actors (motions, faces, walking),
 * Bowser's fire, messages and the spotlights, which are cut out of a dark picture. Mario Party 3 has no such scene.
 */
#include "common.h"
#include "types.h"
#include "game/board.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

#define ACTOR_NUM 8
#define SPOT_NUM 4
#define FB_NUM 3
#define FB_WIDTH 320
#define FB_HEIGHT 240
#define TILE_ROWS 6
#define TOAD 6 // the host of the scene
#define BOWSER 7
#define FLAME_NUM 16
#define HEAD_HEIGHT 65.0f
#define LIFT_TOP_Y -1.1f

typedef struct FireWork {
    /* 0x000 */ Vec pos[FLAME_NUM];
    /* 0x0C0 */ Vec vel[FLAME_NUM];
    /* 0x180 */ s16 active[FLAME_NUM];
    /* 0x1A0 */ s16 sprModel[FLAME_NUM];
    /* 0x1C0 */ s16 model[FLAME_NUM];
    /* 0x1E0 */ s16 texAnim;
    /* 0x1E2 */ s16 wait; // frames until the next flame
    /* 0x1E4 */ f32 timer[FLAME_NUM];
    /* 0x224 */ f32 scale[FLAME_NUM];
} FireWork;

typedef struct ActorWork {
    /* 0x0 */ Vec dir;
    /* 0xC */ s16 state;
    /* 0xE */ s16 face;
} ActorWork; // sizeof 0x10

typedef struct StageWork {
    /* 0x0 */ s16 anim; // the picture behind the stage
    /* 0x2 */ s16 espId;
    /* 0x4 */ f32 liftY; // height of the lift
} StageWork; // sizeof 0x8

// SpotWork.flags
#define SPOT_USED 1
#define SPOT_KILL 2 // is removed before the next picture
#define SPOT_HIDE 4

/* spotlights that are cut out of a full screen mask */
typedef struct SpotWork {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 flags[SPOT_NUM];
    /* 0x0A */ s16 x[SPOT_NUM];
    /* 0x12 */ s16 y[SPOT_NUM];
    /* 0x1A */ s16 prevX[FB_NUM][SPOT_NUM];
    /* 0x32 */ s16 prevY[FB_NUM][SPOT_NUM];
    /* 0x4C */ f32 scaleX[SPOT_NUM];
    /* 0x5C */ f32 scaleY[SPOT_NUM];
    /* 0x6C */ f32 prevScaleX[FB_NUM][SPOT_NUM];
    /* 0x9C */ f32 prevScaleY[FB_NUM][SPOT_NUM];
    /* 0xCC */ u16 fadeTime;
    /* 0xD0 */ f32 color[4];
    /* 0xE0 */ f32 colorStep[4];
} SpotWork; // sizeof 0xF0

extern omObjData *ending_FireObj; // the fire
extern omObjData *ending_ActorObjs[]; // the figures
extern Vec ending_CameraPos; // position of the camera
extern Vec ending_CameraAt; // what the camera looks at
extern Vec ending_CameraUp; // where up is
extern s16 ending_FaceChr[]; // number of each figure in the tables of the face textures
extern s32 *ending_FaceTbl[]; // faces of each figure
extern s16 ending_ToadJumpNum; // how often Toad jumps
extern Vec ending_RockPos; // place of the rock in the first part
extern s32 *ending_WelcomeMotionTbl[]; // motions of each figure in the first part
extern s32 ending_WelcomeBowserMotions[]; // motions of Bowser in the first part
extern s32 ending_WelcomeToadMotions[]; // motions of Toad in the first part
extern Vec ending_ActorPathRight[]; // way in from the right
extern Vec ending_ActorPathLeft[]; // way in from the left
extern Vec ending_BowserGoalPos; // where Bowser walks
extern s32 ending_MarioMotions[]; // motions of Mario in the second part
extern s32 ending_LuigiMotions[]; // motions of Luigi in the second part
extern s32 ending_PeachMotions[]; // motions of Peach in the second part
extern s32 ending_YoshiMotions[]; // motions of Yoshi in the second part
extern s32 ending_WarioMotions[]; // motions of Wario in the second part
extern s32 ending_DonkeyMotions[]; // motions of Donkey Kong in the second part
extern s32 ending_BowserMotions[]; // motions of Bowser in the second part
extern Vec ending_FinalePos[]; // places of all figures at the end
extern s32 *ending_FinaleMotionTbl[]; // motions of each figure at the end
extern Vec ending_FinaleToadPosA; // where Toad walks first
extern Vec ending_FinaleToadPosB; // where Toad walks then
extern s32 ending_ActorFile[]; // model of each figure
extern Vec ending_ActorPos[]; // places of the figures at the start
extern omObjData *ending_StageObj; // the stage
extern s16 ending_ExitF; // the ending is over
extern s16 ending_MesSize; // size of the message window
extern s16 ending_MesWin; // window of the messages
extern s16 ending_SpotNoBowser; // spotlight of Bowser
extern s16 ending_SpotNoToad; // spotlight of Toad
extern s16 ending_CurtainCloseF; // is the curtain closed
extern u8 *ending_SpotBuf[]; // pictures of the light and shadow
extern Gfx *ending_SpotGfx[]; // drawing lists for them
extern s32 ending_SpotColorR; // red of the shadow
extern s32 ending_SpotColorG; // green of the shadow
extern s32 ending_SpotColorB; // blue of the shadow
extern s32 ending_SpotColorA; // alpha of the shadow
extern s16 ending_SpotAnim; // picture of the spotlight
extern s16 ending_SpotSpr; // sprite with this picture
extern s16 ending_SpotGroup; // its group
extern s16 ending_SpotWidth; // width of this picture
extern s16 ending_SpotHeight; // height of this picture
extern u8 *ending_SpotData; // points of this picture
extern SpotWork *ending_Spot; // the spotlights

void ending_MesClose(s16 win);
void ending_FireMain(omObjData *obj);
void ending_ActorRotUpdate(s32 index);
void ending_StageMain(omObjData *obj);
void ending_ExitCheck(omObjData *obj);
void ending_Main(void);
void ending_PartWelcome(void);
void ending_PartActors(void);
void ending_PartFinale(void);
void ending_ToadJumpProc(void);
void ending_StageCreate(void);
void ending_CurtainClose(f32 time);
void ending_CurtainCloseProc(void);
void ending_CurtainOpen(f32 time);
void ending_CurtainOpenProc(void);
void ending_LiftDown(f32 y, u16 time);
void ending_LiftUpExec(u16 time);
void ending_LiftPosSet(f32 y);
void ending_PictureSet(s32 file);
void ending_CameraMain(omObjData *obj);
void ending_ActorsCreate(void);
void ending_ActorMotionLoad(s32 index, s32 *files);
void ending_ActorMotionKill(s32 index);
void ending_ActorMotionSet(s32 index, s32 motion, s16 mask, s16 attr);
void ending_ActorFaceSet(s32 index, s32 state);
s16 ending_ActorWalk(s32 index, Vec *target, f32 speed);
void ending_FireStart(void);
void ending_FireStop(void);
void ending_MesShow(s16 window, s32 message, s16 x, s16 y);
void ending_SpotCreate(void);
void ending_SpotFree(void);
void ending_SpotDraw(Gfx **gfx, s32 unused1, s32 unused2);
void ending_SpotGfxMake(s32 frame, s16 draw);
void ending_SpotMaskDraw(s32 frame, s32 index);
void ending_SpotMaskClear(s32 frame);
s16 ending_SpotAdd(s32 x, s32 y, f32 scaleX, f32 scaleY);
void ending_SpotKill(s16 index);
void ending_SpotColorSet(u8 r, u8 g, u8 b, u8 a);
void ending_SpotFadeSet(s32 time, f32 r, f32 g, f32 b, f32 a);
void ending_SpotPosSet(s16 index, s16 x, s16 y);
void ending_SpotScaleSet(s16 index, f32 scaleX, f32 scaleY);
void ending_SpotPosFix(Vec2f *pos);
void ending_SpotHide(s16 index);
void ending_SpotShow(s16 index);
void ending_ActorMotionShiftSet(s32 index, s32 motion, s16 frame, s16 time, s16 attr);
s32 ending_ActorTurn(s32 index, Vec *target, f32 speed);
void ending_FireCreate(void);
s16 ending_FireIsActive(void);
void ending_FireKill(void);

// Overlay entry: the theatre scene before the credits.
void ending_OvlEntry(void) {
    TextWindow *window;

    omInitObjMan(20, 10);
    omSysObjInit();
    HmfSprInit(0x1A);
    ending_ExitF = 0;
    HuWinInit();
    ending_MesWin = HuWinCreate(0x24, 0xC4, 0x102, 0x22, 0, 0);
    HuWinBGTPLvlSet(ending_MesWin, 0);
    HuWinMesSpeedSet(ending_MesWin, 0);
    HuWinMesColSet(ending_MesWin, 1);
    HuWinMesPalFirstSet(ending_MesWin, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(ending_MesWin, 0, 0, 0);
    window = &HuWinData[ending_MesWin];
    SprPrioSet(window->sprGrp, HuWinSprAdd(ending_MesWin, 0xE0015, 0x7B, 0x10, 0), 15000);
    HuWinDispOff(ending_MesWin);
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    HuWinInit();
    omAddPrcObj(ending_Main, 0x5000, 0x2000, 0);
    ending_StageCreate();
    omAddObj(0x7FDA, 0, 0, -1, ending_CameraMain);
    omAddObj(0x2000, 0, 0, -1, ending_ExitCheck);
    ending_SpotCreate();
}

// Goes on to the credits when the scene is over.
void ending_ExitCheck(omObjData *obj) {
    s32 i;

    if (omSysExitReq != 0 || ending_ExitF != 0) {
        for (i = 0; i < ACTOR_NUM; i++) {
            omDelObj(ending_ActorObjs[i]);
        }
        HuWinAllKill();
        ending_SpotFree();
        if (omSysExitReq == 0) {
            omOvlGotoEx(OVL_CREDITS, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
        } else {
            HuAudSeqFadeOut(10);
            HuSndSeFadeOutAll(10);
            omOvlReturnEx(1);
        }
    }
}

// START skips a scene that was seen before.
void ending_CheckStart(omObjData *obj) {
    s32 i;

    if (_CheckFlag(FLAG_ENDING_REPLAY) != 0) {
        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) != 0 && (HuPadBtnDown[i] & START_BUTTON)) {
                omSysExitReq = 1;
            }
        }
    }
}

// Runs the three parts of the scene.
void ending_Main(void) {
    ending_PartWelcome();
    ending_PartActors();
    ending_PartFinale();
    HuPrcSleep(150);
    HuAudSeqFadeOut(120);
    HuAudFXFadeOutAll(120);
    HuPrcSleep(60);
    ending_ExitF = 1;
    omDelPrcObj(0);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// First part: the last picture of the story before the castle of Bowser, then the curtain falls.
void ending_PartWelcome(void) {
    s16 model;
    s32 i;

    ending_PictureSet(0xE0011);
    model = ModelRead3(0xF003B, 0x699);
    Hu3DModelPosSet(model, ending_RockPos.x, ending_RockPos.y, ending_RockPos.z);
    ending_ActorsCreate();
    for (i = 0; i < 6; i++) {
        ending_ActorMotionLoad(i, ending_WelcomeMotionTbl[i]);
        Hu3DMotionAttrChange(ending_ActorObjs[i]->model[0], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    }
    ending_ActorMotionLoad(BOWSER, ending_WelcomeBowserMotions);
    ending_ActorMotionSet(BOWSER, 0, 2, 2);
    ending_ActorObjs[BOWSER]->rot.y = 300.0f;
    ending_ActorFaceSet(BOWSER, 1);
    ending_ActorMotionLoad(TOAD, ending_WelcomeToadMotions);
    ending_ActorMotionSet(TOAD, 0, 2, 2);
    InitFadeIn(0, 16);
    HuPrcSleep(16);
    if (_CheckFlag(FLAG_ENDING_REPLAY) != 0) {
        PlayMusic(0x3F);
        omAddObj(20000, 0, 0, -1, ending_CheckStart);
    }
    HuAudFXPlay(0x4B2);
    HuPrcSleep(14);
    for (i = 0; i < 6; i++) {
        ending_ActorMotionShiftSet(i, 1, 0, 2, 0);
    }
    HuPrcSleep(50);
    for (i = 0; i < 6; i++) {
        ending_ActorMotionShiftSet(i, 0, 0, 15, 2);
    }
    HuPrcSleep(20);
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xAB);
    ending_MesShow(ending_MesWin, 0xAB, -1, -1);
    HuPrcSleep(100);
    ending_MesClose(ending_MesWin);
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xAC);
    ending_MesShow(ending_MesWin, 0xAC, -1, -1);
    HuPrcSleep(100);
    ending_ActorMotionShiftSet(TOAD, 4, 0, 4, 2);
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xAD);
    ending_MesShow(ending_MesWin, 0xAD, -1, -1);
    HuPrcSleep(25);
    ending_ActorMotionShiftSet(TOAD, 0, 0, 4, 2);
    HuPrcSleep(5);
    ending_SpotFadeSet(180, 0.0f, 0.0f, 0.0f, 128.0f / 180.0f);
    ending_CurtainClose(180.0f);
    ending_SpotColorSet(0, 0, 0, 0x80);
    ending_MesClose(ending_MesWin);
    ending_PictureSet(0xF003C);
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(ending_ActorObjs[i]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrChange(ending_ActorObjs[BOWSER]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelKill(model);
}

// Second part: Toad calls the actors out in pairs, then Bowser.
void ending_PartActors(void) {
    Vec pos;
    s16 spots[2];
    Vec2f screen[2];
    s32 actors[3][2] = { { 5, 4 }, { 3, 2 }, { 1, 0 } };
    s32 *motions[3][2] = {
        { ending_DonkeyMotions, ending_WarioMotions },
        { ending_YoshiMotions, ending_PeachMotions },
        { ending_LuigiMotions, ending_MarioMotions },
    };
    s32 delays[3][2] = { { 0, 58 }, { 38, 45 }, { 30, 30 } };
    s32 sounds[3][2] = { { 0xF5, 0xF5 }, { 0x10A, 0x103 }, { 0xF5, 0xF5 } };
    s32 i;
    s32 j;
    s32 time;
    f32 scale;
    Vec *dir0;
    Vec *dir1;

    HuPrcSleep(45);
    ending_SpotNoToad = ending_SpotAdd(0, 65, 1.0f, 1.0f);
    pos.x = ending_ActorObjs[TOAD]->trans.x;
    pos.y = ending_ActorObjs[TOAD]->trans.y + HEAD_HEIGHT;
    pos.z = ending_ActorObjs[TOAD]->trans.z;
    Hu3DCam3DToViewport(0, &pos, &screen[0]);
    ending_SpotPosFix(&screen[0]);
    ending_SpotPosSet(ending_SpotNoToad, screen[0].x, screen[0].y);
    HuPrcSleep(25);
    // Toad announces the actors
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xAE);
    ending_MesShow(ending_MesWin, 0xAE, -1, -1);
    HuPrcSleep(45);
    ending_MesClose(ending_MesWin);
    HuPrcSleep(20);
    omAddPrcObj(ending_CurtainOpenProc, 0x5000, 0x2000, 0);
    HuPrcSleep(130);
    // Donkey Kong and Wario
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xAF);
    ending_MesShow(ending_MesWin, 0xAF, -1, -1);
    ending_ToadJumpNum = 1;
    omAddPrcObj(ending_ToadJumpProc, 0x5000, 0x2000, 0);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrChange(ending_ActorObjs[actors[i][0]]->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(ending_ActorObjs[actors[i][1]]->model[0], HU3D_ATTR_DISPOFF, 0);
        omSetTra(ending_ActorObjs[actors[i][0]], ending_ActorPathLeft[0].x, ending_ActorPathLeft[0].y, ending_ActorPathLeft[0].z);
        omSetTra(ending_ActorObjs[actors[i][1]], ending_ActorPathRight[0].x, ending_ActorPathRight[0].y, ending_ActorPathRight[0].z);
        dir0 = ending_ActorObjs[actors[i][0]]->data;
        dir1 = ending_ActorObjs[actors[i][1]]->data;
        MBVecDirGet(&ending_ActorPathLeft[0], &ending_ActorPathLeft[1], dir0);
        MBVecDirGet(&ending_ActorPathRight[0], &ending_ActorPathRight[1], dir1);
        ending_ActorRotUpdate(actors[i][0]);
        ending_ActorRotUpdate(actors[i][1]);
        ending_ActorMotionLoad(actors[i][0], motions[i][0]);
        ending_ActorMotionLoad(actors[i][1], motions[i][1]);
        ending_ActorMotionSet(actors[i][0], 0, 2, 2);
        ending_ActorMotionSet(actors[i][1], 0, 2, 2);
        for (j = 0; j < 2; j++) {
            pos.x = ending_ActorObjs[actors[i][j]]->trans.x;
            pos.y = ending_ActorObjs[actors[i][j]]->trans.y + HEAD_HEIGHT;
            pos.z = ending_ActorObjs[actors[i][j]]->trans.z;
            Hu3DCam3DToViewport(0, &pos, &screen[j]);
            ending_SpotPosFix(&screen[j]);
            spots[j] = ending_SpotAdd(screen[j].x, screen[j].y, 1.0f, 1.0f);
            ending_SpotHide(spots[j]);
        }
        ending_ActorFaceSet(actors[i][0], 2);
        ending_ActorFaceSet(actors[i][1], 2);
        time = 0;
        while (ending_ActorWalk(actors[i][0], &ending_ActorPathLeft[1], 6.0f) == 0) {
            ending_ActorWalk(actors[i][1], &ending_ActorPathRight[1], 6.0f);
            time++;
            if (time == 30) {
                HuAudFXPlay(0x4B3);
            }
            if (time > 30) {
                for (j = 0; j < 2; j++) {
                    ending_SpotShow(spots[j]);
                    pos.x = ending_ActorObjs[actors[i][j]]->trans.x;
                    pos.y = ending_ActorObjs[actors[i][j]]->trans.y + HEAD_HEIGHT;
                    pos.z = ending_ActorObjs[actors[i][j]]->trans.z;
                    Hu3DCam3DToViewport(0, &pos, &screen[j]);
                    ending_SpotPosFix(&screen[j]);
                    ending_SpotPosSet(spots[j], screen[j].x, screen[j].y);
                }
            }
            HuPrcVSleep();
        }
        ending_MesClose(ending_MesWin);
        ending_ActorMotionShiftSet(actors[i][0], 3, 0, 4, 2);
        ending_ActorMotionShiftSet(actors[i][1], 3, 0, 4, 2);
        ending_ActorFaceSet(actors[i][0], 3);
        ending_ActorFaceSet(actors[i][1], 3);
        while (ending_ActorTurn(actors[i][0], &Hu3DCameraCur->pos, 5.0f) == 0) {
            ending_ActorTurn(actors[i][1], &Hu3DCameraCur->pos, 5.0f);
            HuPrcVSleep();
        }
        ending_ActorMotionShiftSet(actors[i][0], 1, 0, 8, 0);
        ending_ActorMotionShiftSet(actors[i][1], 1, 0, 8, 0);
        if (i == 2) {
            HuPrcSleep(83);
            scale = 1.0f;
            for (j = 0; j < 7; j++) {
                scale += 0.05f;
                ending_SpotScaleSet(spots[0], scale, scale);
                ending_SpotScaleSet(spots[1], scale, scale);
                HuPrcVSleep();
            }
            HuAudFXPlayPlayer(sounds[i][0] + actors[i][0], 0);
            HuAudFXPlayPlayer(sounds[i][1] + actors[i][1], 1);
        } else {
            for (time = 0; time < 90; time++) {
                for (j = 0; j < 2; j++) {
                    if (delays[i][j] == 0) {
                        HuAudFXPlayPlayer(sounds[i][j] + actors[i][j], j);
                        delays[i][j] = 1090;
                    } else {
                        delays[i][j]--;
                    }
                }
                HuPrcVSleep();
            }
        }
        ending_ActorMotionShiftSet(actors[i][0], 2, 0, 8, 2);
        ending_ActorMotionShiftSet(actors[i][1], 2, 0, 8, 2);
        ending_ActorFaceSet(actors[i][0], 4);
        ending_ActorFaceSet(actors[i][1], 4);
        while (ending_ActorTurn(actors[i][0], &ending_ActorPathLeft[0], 9.0f) == 0) {
            ending_ActorTurn(actors[i][1], &ending_ActorPathRight[0], 9.0f);
            HuPrcVSleep();
        }
        time = 0;
        while (ending_ActorWalk(actors[i][0], &ending_ActorPathLeft[0], 6.0f) == 0) {
            ending_ActorWalk(actors[i][1], &ending_ActorPathRight[0], 6.0f);
            time++;
            if (time == 60) {
                HuWinMesMaxSizeGet(1, &ending_MesSize, i + 0xB0);
                ending_MesShow(ending_MesWin, i + 0xB0, -1, -1);
                if (i != 2) {
                    ending_ToadJumpNum = 1;
                    omAddPrcObj(ending_ToadJumpProc, 0x5000, 0x2000, 0);
                }
            }
            if (time == 70) {
                ending_SpotKill(spots[0]);
                ending_SpotKill(spots[1]);
            }
            if (time < 70) {
                for (j = 0; j < 2; j++) {
                    pos.x = ending_ActorObjs[actors[i][j]]->trans.x;
                    pos.y = ending_ActorObjs[actors[i][j]]->trans.y + HEAD_HEIGHT;
                    pos.z = ending_ActorObjs[actors[i][j]]->trans.z;
                    Hu3DCam3DToViewport(0, &pos, &screen[j]);
                    ending_SpotPosFix(&screen[j]);
                    ending_SpotPosSet(spots[j], screen[j].x, screen[j].y);
                }
            }
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(ending_ActorObjs[actors[i][0]]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(ending_ActorObjs[actors[i][1]]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        ending_ActorMotionKill(actors[i][0]);
        ending_ActorMotionKill(actors[i][1]);
    }
    ending_LiftDown(-40.0f, 20);
    ending_LiftPosSet(-300.0f);
    Hu3DModelAttrChange(ending_ActorObjs[BOWSER]->model[0], HU3D_ATTR_DISPOFF, 0);
    ending_ActorFaceSet(BOWSER, 0);
    omSetTra(ending_ActorObjs[BOWSER], 0.0f, -300.0f, 0.0f);
    dir0 = ending_ActorObjs[BOWSER]->data;
    pos.x = ending_ActorObjs[BOWSER]->trans.x;
    pos.y = ending_ActorObjs[BOWSER]->trans.y;
    pos.z = ending_ActorObjs[BOWSER]->trans.z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, dir0);
    ending_ActorRotUpdate(BOWSER);
    ending_ActorMotionLoad(BOWSER, ending_BowserMotions);
    ending_ActorMotionSet(BOWSER, 1, 2, 2);
    ending_LiftUpExec(90);
    ending_MesClose(ending_MesWin);
    HuPrcSleep(30);
    ending_ActorMotionShiftSet(BOWSER, 2, 0, 10, 2);
    ending_FireCreate();
    ending_ActorMotionShiftSet(BOWSER, 2, 0, 4, 2);
    for (i = 0; i < 10; i++) {
        ending_ActorObjs[BOWSER]->rot.y -= 4.0f;
        HuPrcVSleep();
    }
    ending_ActorFaceSet(BOWSER, 3);
    omAddPrcObj(ending_CurtainCloseProc, 0x5000, 0x2000, 0);
    ending_FireStart();
    ending_ActorMotionShiftSet(BOWSER, 6, 0, 4, 2);
    for (i = 0; i < 60; i++) {
        ending_ActorObjs[BOWSER]->rot.y += 80.0f / 60.0f;
        ending_ActorWalk(BOWSER, &ending_BowserGoalPos, 20.0f);
        HuPrcVSleep();
    }
    ending_ActorMotionShiftSet(BOWSER, 3, 0, 15, 2);
    ending_FireStop();
    while (ending_FireIsActive() != 0) {
        HuPrcVSleep();
    }
    ending_FireKill();
    ending_ActorFaceSet(BOWSER, 0);
    ending_ActorMotionShiftSet(BOWSER, 4, 0, 4, 2);
    for (i = 0; i < 10; i++) {
        ending_ActorObjs[BOWSER]->rot.y -= 4.0f;
        HuPrcVSleep();
    }
    ending_ActorMotionShiftSet(BOWSER, 3, 0, 4, 2);
    HuPrcSleep(70);
    ending_SpotKill(ending_SpotNoBowser);
    while (ending_CurtainCloseF == 0) {
        HuPrcVSleep();
    }
}

// Third part: all actors on the stage, then dark.
void ending_PartFinale(void) {
    Vec pos;
    Vec2f screen;
    s32 i;
    s16 spot;
    f32 scale;

    for (i = 0; i < ACTOR_NUM; i++) {
        if (i != TOAD) {
            omSetTra(ending_ActorObjs[i], ending_FinalePos[i].x, ending_FinalePos[i].y, ending_FinalePos[i].z);
            if (i != BOWSER) {
                ending_ActorMotionLoad(i, ending_FinaleMotionTbl[i]);
                ending_ActorMotionSet(i, 0, 2, 2);
            }
            Hu3DModelAttrChange(ending_ActorObjs[i]->model[0], HU3D_ATTR_DISPOFF, 0);
            MBVecDirGet(&ending_FinalePos[i], &Hu3DCameraCur->pos, ending_ActorObjs[i]->data);
            ending_ActorRotUpdate(i);
            ending_ActorFaceSet(i, 5);
        }
    }
    ending_ActorMotionSet(BOWSER, 0, 2, 2);
    HuPrcSleep(70);
    HuAudFXPlay(0x4B3);
    // applause for all of them
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xB4);
    ending_MesShow(ending_MesWin, 0xB4, -1, -1);
    ending_SpotFadeSet(180, 0.0f, 0.0f, 0.0f, -(128.0f / 180.0f));
    ending_CurtainOpen(180.0f);
    ending_SpotColorSet(0, 0, 0, 0);
    ending_MesClose(ending_MesWin);
    ending_SpotKill(ending_SpotNoToad);
    HuPrcSleep(45);
    for (i = 0; i < ACTOR_NUM; i++) {
        if (i != TOAD) {
            Hu3DMotionAttrChange(ending_ActorObjs[i]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            HuCharTexAnimAttrChange(2, ending_FaceChr[i], 1, 1);
        }
    }
    HuAudFXPauseAll(5);
    ending_SpotFadeSet(4, 0.0f, 0.0f, 0.0f, 25.6f);
    pos.x = ending_ActorObjs[TOAD]->trans.x;
    pos.y = ending_ActorObjs[TOAD]->trans.y + HEAD_HEIGHT;
    pos.z = ending_ActorObjs[TOAD]->trans.z;
    Hu3DCam3DToViewport(0, &pos, &screen);
    ending_SpotPosFix(&screen);
    spot = ending_SpotAdd(screen.x, screen.y, 3.5f, 3.5f);
    scale = 3.5f;
    for (i = 6; i >= 2; i--) {
        scale -= 0.5f;
        ending_SpotScaleSet(spot, scale, scale);
        HuPrcVSleep();
    }
    ending_SpotColorSet(0, 0, 0, 0x80);
    HuPrcSleep(30);
    ending_ActorMotionShiftSet(TOAD, 3, 0, 4, 2);
    while (ending_ActorTurn(TOAD, &ending_FinaleToadPosA, 12.0f) == 0) {
        HuPrcVSleep();
    }
    while (ending_ActorWalk(TOAD, &ending_FinaleToadPosA, 18.0f) == 0) {
        pos.x = ending_ActorObjs[TOAD]->trans.x;
        pos.y = ending_ActorObjs[TOAD]->trans.y + HEAD_HEIGHT;
        pos.z = ending_ActorObjs[TOAD]->trans.z;
        Hu3DCam3DToViewport(0, &pos, &screen);
        ending_SpotPosFix(&screen);
        ending_SpotPosSet(spot, screen.x, screen.y);
        HuPrcVSleep();
    }
    while (ending_ActorTurn(TOAD, &Hu3DCameraCur->pos, 12.0f) == 0) {
        HuPrcVSleep();
    }
    ending_ActorMotionShiftSet(TOAD, 0, 0, 4, 2);
    // everything stands still but Toad, who asks why Mario and Bowser get along so well
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xB5);
    ending_MesShow(ending_MesWin, 0xB5, -1, -1);
    HuPrcSleep(60);
    ending_MesClose(ending_MesWin);
    // it was all an attraction of Mario Land
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xB6);
    ending_MesShow(ending_MesWin, 0xB6, -1, -1);
    HuPrcSleep(60);
    ending_MesClose(ending_MesWin);
    ending_ActorMotionShiftSet(TOAD, 4, 0, 4, 2);
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xB7);
    ending_MesShow(ending_MesWin, 0xB7, -1, -1);
    HuPrcSleep(25);
    ending_ActorMotionShiftSet(TOAD, 0, 0, 4, 2);
    HuPrcSleep(24);
    ending_MesClose(ending_MesWin);
    ending_ActorMotionShiftSet(TOAD, 3, 0, 4, 2);
    while (ending_ActorTurn(TOAD, &ending_FinaleToadPosB, 12.0f) == 0) {
        HuPrcVSleep();
    }
    while (ending_ActorWalk(TOAD, &ending_FinaleToadPosB, 18.0f) == 0) {
        pos.x = ending_ActorObjs[TOAD]->trans.x;
        pos.y = ending_ActorObjs[TOAD]->trans.y + HEAD_HEIGHT;
        pos.z = ending_ActorObjs[TOAD]->trans.z;
        Hu3DCam3DToViewport(0, &pos, &screen);
        ending_SpotPosFix(&screen);
        ending_SpotPosSet(spot, screen.x, screen.y);
        HuPrcVSleep();
    }
    while (ending_ActorTurn(TOAD, &Hu3DCameraCur->pos, 12.0f) == 0) {
        HuPrcVSleep();
    }
    ending_ActorMotionShiftSet(TOAD, 0, 0, 4, 2);
    HuPrcSleep(30);
    ending_SpotKill(spot);
    ending_SpotFadeSet(4, 0.0f, 0.0f, 0.0f, -25.6f);
    HuPrcSleep(5);
    ending_SpotColorSet(0, 0, 0, 0);
    for (i = 0; i < ACTOR_NUM; i++) {
        Hu3DMotionAttrChange(ending_ActorObjs[i]->model[0], HU3D_MOTATTR_PAUSE, 0);
        HuCharTexAnimAttrChange(2, ending_FaceChr[i], 1, 0);
    }
    HuAudFXResumeAll();
    HuPrcSleep(20);
    ending_ToadJumpNum = 1;
    omAddPrcObj(ending_ToadJumpProc, 0x5000, 0x2000, 0);
    HuPrcSleep(15);
    ending_ActorMotionShiftSet(TOAD, 1, 0, 4, 2);
    // farewell
    HuWinMesMaxSizeGet(1, &ending_MesSize, 0xB8);
    ending_MesShow(ending_MesWin, 0xB8, -1, -1);
    HuPrcSleep(30);
    omAddPrcObj(ending_CurtainCloseProc, 0x5000, 0x2000, 0);
    HuPrcSleep(30);
    InitFadeOut(0, 210);
}

// Toad jumps and the spotlight follows.
void ending_ToadJumpProc(void) {
    Vec pos;
    Vec2f screen;
    f32 velY;
    s32 i;

    ending_ActorMotionShiftSet(TOAD, 2, 0, 2, 0);
    for (i = 0; i < ending_ToadJumpNum; i++) {
        for (velY = 33.0f;;) {
            ending_ActorObjs[TOAD]->trans.y += velY;
            velY -= 5.0f;
            if (ending_ActorObjs[TOAD]->trans.y <= 0.0f) {
                ending_ActorObjs[TOAD]->trans.y = 0.0f;
                break;
            }
            pos.x = ending_ActorObjs[TOAD]->trans.x;
            pos.y = ending_ActorObjs[TOAD]->trans.y + HEAD_HEIGHT;
            pos.z = ending_ActorObjs[TOAD]->trans.z;
            Hu3DCam3DToViewport(0, &pos, &screen);
            ending_SpotPosFix(&screen);
            ending_SpotPosSet(ending_SpotNoToad, screen.x, screen.y);
            HuPrcVSleep();
        }
        pos.x = ending_ActorObjs[TOAD]->trans.x;
        pos.y = ending_ActorObjs[TOAD]->trans.y + HEAD_HEIGHT;
        pos.z = ending_ActorObjs[TOAD]->trans.z;
        Hu3DCam3DToViewport(0, &pos, &screen);
        ending_SpotPosFix(&screen);
        ending_SpotPosSet(ending_SpotNoToad, screen.x, screen.y);
        HuPrcVSleep();
    }
    ending_ActorMotionShiftSet(TOAD, 0, 0, 2, 2);
    omDelPrcObj(0);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Loads the stage.
void ending_StageCreate(void) {
    StageWork *work;

    ending_StageObj = omAddObj(500, 5, 0, -1, ending_StageMain);
    work = ending_StageObj->data = HuMemAllocTag(sizeof(StageWork), OM_OBJ_TAG);
    work->anim = -1;
    work->espId = -1;
    work->liftY = LIFT_TOP_Y;
    ending_StageObj->model[0] = ModelRead3(0xE0000, 0x689);
    omSetTra(ending_StageObj, 0.0f, 0.0f, 0.0f);
    omSetRot(ending_StageObj, 0.0f, 0.0f, 0.0f);
    omSetSca(ending_StageObj, 1.0f, 1.0f, 1.0f);
    ending_StageObj->model[4] = ModelRead3(0xE0001, 0x689);
    Hu3DModelPosSet(ending_StageObj->model[4], 0.0f, LIFT_TOP_Y, 0.0f);
    Hu3DModelRotSet(ending_StageObj->model[4], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(ending_StageObj->model[4], 1.0f, 1.0f, 1.0f);
}

// Empty function of the stage.
void ending_StageMain(omObjData *obj) {
}

// Lowers the curtain in a number of frames.
void ending_CurtainClose(f32 time) {
    f32 rate = 0.0f;
    s32 i;

    ending_StageObj->model[1] = ModelRead3(0xE0004, 0x689);
    ending_StageObj->model[2] = ModelRead3(0xE0005, 0x68D);
    Hu3DModelVtxBufferCopy(ending_StageObj->model[1]);
    Hu3DModelObjVtxBlendEx(ending_StageObj->model[1], ending_StageObj->model[2], rate, "C161_000-donchou", "C161_000-donchou2", 0);
    for (i = 0; i < time + 3.0f; i++) {
        rate += 1.0f / time;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        Hu3DModelObjVtxBlendEx(ending_StageObj->model[1], ending_StageObj->model[2], rate, "C161_000-donchou", "C161_000-donchou2", 0);
        HuPrcVSleep();
    }
}

// The same as a task.
void ending_CurtainCloseProc(void) {
    f32 rate = 0.0f;
    f32 time = 180.0f;
    s32 i;

    ending_CurtainCloseF = 0;
    ending_StageObj->model[1] = ModelRead3(0xE0004, 0x689);
    ending_StageObj->model[2] = ModelRead3(0xE0005, 0x68D);
    Hu3DModelVtxBufferCopy(ending_StageObj->model[1]);
    Hu3DModelObjVtxBlendEx(ending_StageObj->model[1], ending_StageObj->model[2], rate, "C161_000-donchou", "C161_000-donchou2", 0);
    for (i = 0; i < time + 3.0f; i++) {
        rate += 1.0f / time;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        Hu3DModelObjVtxBlendEx(ending_StageObj->model[1], ending_StageObj->model[2], rate, "C161_000-donchou", "C161_000-donchou2", 0);
        HuPrcVSleep();
    }
    ending_CurtainCloseF = 1;
    omDelPrcObj(0);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Raises the curtain in a number of frames.
void ending_CurtainOpen(f32 time) {
    f32 rate = 1.0f;
    s32 i;

    ending_StageObj->model[3] = ModelRead3(0xE000E, 0x68D);
    for (i = 0; i < time; i++) {
        rate -= 1.0f / time;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        Hu3DModelObjVtxBlendEx(ending_StageObj->model[1], ending_StageObj->model[2], rate, "C161_000-donchou", "C161_000-donchou2", 0);
        HuPrcVSleep();
    }
    Hu3DMotionCopy(ending_StageObj->model[1], ending_StageObj->model[3]);
    HuPrcSleep(10);
    Hu3DModelKill(ending_StageObj->model[1]);
    Hu3DModelKill(ending_StageObj->model[2]);
    Hu3DModelKill(ending_StageObj->model[3]);
    HuPrcSleep(3);
}

// The same as a task.
void ending_CurtainOpenProc(void) {
    f32 rate = 1.0f;
    s32 i;
    f32 time = 180.0f;

    ending_StageObj->model[3] = ModelRead3(0xE000E, 0x68D);
    for (i = 0; i < time; i++) {
        rate -= 1.0f / time;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        Hu3DModelObjVtxBlendEx(ending_StageObj->model[1], ending_StageObj->model[2], rate, "C161_000-donchou", "C161_000-donchou2", 0);
        HuPrcVSleep();
    }
    Hu3DMotionCopy(ending_StageObj->model[1], ending_StageObj->model[3]);
    HuPrcSleep(10);
    Hu3DModelKill(ending_StageObj->model[1]);
    Hu3DModelKill(ending_StageObj->model[2]);
    Hu3DModelKill(ending_StageObj->model[3]);
    HuPrcSleep(3);
    omDelPrcObj(0);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Lowers the lift in the floor of the stage to a height.
void ending_LiftDown(f32 y, u16 time) {
    StageWork *work = ending_StageObj->data;
    f32 step = y / time;

    while (TRUE) {
        work->liftY += step;
        if (work->liftY < y) {
            work->liftY = y;
        }
        Hu3DModelPosSet(ending_StageObj->model[4], 0.0f, work->liftY, 0.0f);
        if (work->liftY == y) {
            break;
        }
        HuPrcVSleep();
    }
}

// The lift brings Bowser up to the stage while the spotlight follows.
void ending_LiftUpExec(u16 time) {
    Vec pos;
    Vec2f screen;
    s32 i = 0;
    StageWork *work = ending_StageObj->data;
    f32 step = (LIFT_TOP_Y - work->liftY) / time;

    ending_SpotNoBowser = ending_SpotAdd(0, work->liftY + 150.0f, 2.5f, 2.5f);
    while (TRUE) {
        i++;
        if (i == 30) {
            HuWinMesMaxSizeGet(1, &ending_MesSize, 0xB3);
            ending_MesShow(ending_MesWin, 0xB3, -1, -1);
            ending_ToadJumpNum = 2;
            omAddPrcObj(ending_ToadJumpProc, 0x5000, 0x2000, 0);
            HuAudFXPlay(0x4B3);
            HuAudFXPlay(0x123);
        }
        work->liftY += step;
        if (work->liftY > LIFT_TOP_Y) {
            work->liftY = LIFT_TOP_Y;
        }
        Hu3DModelPosSet(ending_StageObj->model[4], 0.0f, work->liftY, 0.0f);
        omSetTra(ending_ActorObjs[BOWSER], 0.0f, work->liftY, -180.0f);
        pos.x = ending_ActorObjs[BOWSER]->trans.x;
        pos.y = ending_ActorObjs[BOWSER]->trans.y + 150.0f;
        pos.z = ending_ActorObjs[BOWSER]->trans.z;
        Hu3DCam3DToViewport(0, &pos, &screen);
        ending_SpotPosFix(&screen);
        ending_SpotPosSet(ending_SpotNoBowser, screen.x, screen.y);
        if (work->liftY == LIFT_TOP_Y) {
            break;
        }
        HuPrcVSleep();
    }
}

// Sets the height of the lift.
void ending_LiftPosSet(f32 y) {
    StageWork *work = ending_StageObj->data;

    work->liftY = y;
}

// Shows a picture on the stage.
void ending_PictureSet(s32 file) {
    StageWork *work = ending_StageObj->data;

    if (work->anim != -1) {
        espKill(work->espId);
        SprAnimKill(work->anim);
        work->espId = -1;
        work->anim = -1;
    }
    work->anim = espFileLoad(file);
    work->espId = InitEspriteSlot(work->anim, 0, 1);
    espPosSet(work->espId, 160, 110);
    espAttrSet(work->espId, 0x4000);
}

// Sets the camera.
void ending_CameraMain(omObjData *obj) {
    Hu3DCamSetPerspective(0, 17.0f, 80.0f, 20000.0f);
    Hu3DCamSetPositionOrientation(0, &ending_CameraPos, &ending_CameraAt, &ending_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Loads the actors.
void ending_ActorsCreate(void) {
    ActorWork *work;
    s32 *faces;
    s32 i;

    for (i = 0; i < ACTOR_NUM; i++) {
        ending_ActorObjs[i] = omAddObj(500, 1, 0, -1, NULL);
        ending_ActorObjs[i]->data = HuMemAllocTag(sizeof(ActorWork), OM_OBJ_TAG);
        ending_ActorObjs[i]->model[0] = ModelRead3(ending_ActorFile[i], 0x20689);
        omSetTra(ending_ActorObjs[i], ending_ActorPos[i].x, ending_ActorPos[i].y, ending_ActorPos[i].z);
        omSetRot(ending_ActorObjs[i], 0.0f, 0.0f, 0.0f);
        if (i != TOAD) {
            omSetSca(ending_ActorObjs[i], 1.0f, 1.0f, 1.0f);
        } else {
            omSetSca(ending_ActorObjs[i], 0.7f, 0.7f, 0.7f);
        }
        work = ending_ActorObjs[i]->data;
        work->dir.x = work->dir.y = 0.0f;
        work->dir.z = 1.0f;
        ending_ActorRotUpdate(i);
        faces = ending_FaceTbl[i];
        work->face = HuCharTexAnimLoad(ending_ActorObjs[i]->model[0], 2, ending_FaceChr[i], faces[1]);
        work->state = 1;
        Hu3DModelDynamicFree(ending_ActorObjs[i]->model[0]);
        Hu3DMotionAttrChange(ending_ActorObjs[i]->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    }
}

// Loads a list of motions of an actor.
void ending_ActorMotionLoad(s32 index, s32 *files) {
    omObjData *obj = ending_ActorObjs[index];
    s32 i;
    s32 n;

    ending_ActorMotionKill(index);
    obj->mtncnt = files[0];
    obj->motion = HuMemMemoryAllocTemp(files[0] * sizeof(s16));
    n = 1;
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = Hu3DMotionCreate(DataRead(files[n++]), 0x18);
    }
}

// Frees the motions of an actor.
void ending_ActorMotionKill(s32 index) {
    omObjData *obj = ending_ActorObjs[index];
    s32 i;

    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    if (obj->mtncnt != 0) {
        for (i = 0; i < obj->mtncnt; i++) {
            Hu3DMotionKill(obj->motion[i]);
        }
        HuMemMemoryFreeTemp(obj->motion);
        obj->mtncnt = 0;
    }
}

// Starts a motion at once.
void ending_ActorMotionSet(s32 index, s32 motion, s16 mask, s16 attr) {
    Hu3DMotionSet(ending_ActorObjs[index]->model[0], ending_ActorObjs[index]->motion[motion]);
    Hu3DMotionAttrChange(ending_ActorObjs[index]->model[0], mask, attr);
}

// Blends to a motion.
void ending_ActorMotionShiftSet(s32 index, s32 motion, s16 frame, s16 time, s16 attr) {
    omObjData *obj = ending_ActorObjs[index];

    Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], frame, time, attr);
}

// Turns an actor to its direction.
void ending_ActorRotUpdate(s32 index) {
    ending_ActorObjs[index]->rot.y = MBVecAngleGet(ending_ActorObjs[index]->data);
}

// Changes the face of an actor.
void ending_ActorFaceSet(s32 index, s32 state) {
    ActorWork *work = ending_ActorObjs[index]->data;
    s32 *faces;

    if (work->state != state) {
        work->state = state;
        faces = ending_FaceTbl[index];
        HmfAnimKill(work->face);
        work->face = HuSprAnimDataLoad(faces[state]);
        HuCharTexAnimStart(ending_ActorObjs[index]->model[0], 2, ending_FaceChr[index], work->face);
    }
}

// One step to a goal; TRUE when it is there.
s16 ending_ActorWalk(s32 index, Vec *target, f32 speed) {
    omObjData *obj = ending_ActorObjs[index];
    Vec pos;
    Vec dir;
    f32 dist;

    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    dist = HuVecDistance(&pos, target);
    if (dist == 0.0f) {
        return 1;
    }
    MBVecDirGet(&pos, target, &dir);
    if (speed <= dist) {
        obj->trans.x += speed * dir.x;
        obj->trans.y += speed * dir.y;
        obj->trans.z += speed * dir.z;
        return 0;
    }
    obj->trans.x = target->x;
    obj->trans.y = target->y;
    obj->trans.z = target->z;
    return 1;
}

// Turns to a goal; TRUE when done.
s32 ending_ActorTurn(s32 index, Vec *target, f32 speed) {
    Vec dir;
    Vec pos;
    Vec *rot = ending_ActorObjs[index]->data;
    f32 goal;
    f32 angle;
    f32 diff;

    pos.x = ending_ActorObjs[index]->trans.x;
    pos.y = ending_ActorObjs[index]->trans.y;
    pos.z = ending_ActorObjs[index]->trans.z;
    MBVecDirGet(&pos, target, &dir);
    goal = MBVecAngleGet(&dir);
    angle = MBVecAngleGet(rot);
    diff = goal - angle;
    if (fabs(diff) > speed) {
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff < 180.0f) {
            if (speed < diff) {
                angle += speed;
            } else {
                angle += diff;
            }
        } else {
            if (speed < 360.0f - diff) {
                angle -= speed;
            } else {
                angle -= 360.0f - diff;
            }
        }
    } else {
        angle = goal;
    }
    dir.x = sindf(angle);
    dir.z = cosdf(angle);
    *rot = dir;
    ending_ActorRotUpdate(index);
    return angle == goal;
}

// Creates the fire.
void ending_FireCreate(void) {
    FireWork *work;
    void *data;
    s32 i;

    ending_FireObj = omAddObj(500, 0, 0, -1, ending_FireMain);
    work = ending_FireObj->data = HuMemAllocTag(sizeof(FireWork), OM_OBJ_TAG);
    data = DataRead(0xA0226);
    work->texAnim = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    for (i = 0; i < FLAME_NUM; i++) {
        work->sprModel[i] = HmfSprModelCreate((void *)-1, 0x68D, 8);
        HmfSprData[work->sprModel[i]].texture = work->texAnim;
        HmfSprAttrChange(work->sprModel[i], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
        work->model[i] = HmfSprData[work->sprModel[i]].model;
        HmfSprColorSet(work->sprModel[i], 0xFF, 0x40, 8);
        HmfSprAlphaSet(work->sprModel[i], 200);
        HmfModelObjAttrSet(work->model[i], 0x70000000, 0x70000000);
    }
    for (i = 0; i < FLAME_NUM; i++) {
        work->active[i] = 0;
    }
    ending_FireObj->work[0] = 0;
    work->wait = 0;
}

// Moves the fire.
void ending_FireMain(omObjData *obj) {
    FireWork *work = obj->data;
    s32 i;

    for (i = 0; i < FLAME_NUM; i++) {
        if (work->active[i] != 0) {
            work->pos[i].x += work->vel[i].x;
            work->pos[i].y += work->vel[i].y;
            work->pos[i].z += work->vel[i].z;
            if (work->pos[i].y < 30.0f) {
                work->pos[i].y = 30.0f;
            }
            Hu3DModelPosSet(work->model[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
            work->timer[i] -= 25.0f;
            if (work->timer[i] <= 0.0f) {
                work->active[i] = 0;
                Hu3DModelAttrChange(work->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            work->scale[i] += 0.12f;
            if (work->scale[i] >= 3.0f) {
                work->scale[i] = 3.0f;
            }
            Hu3DModelScaleSet(work->model[i], work->scale[i], work->scale[i], work->scale[i]);
        }
    }
    if (obj->work[0] == 1) {
        if (work->wait == 0) {
            for (i = 0; i < FLAME_NUM; i++) {
                if (work->active[i] == 0) {
                    break;
                }
            }
            if (i != FLAME_NUM) {
                Vec dir;

                work->active[i] = 1;
                work->wait = 1;
                dir.x = sindf(ending_ActorObjs[BOWSER]->rot.y);
                dir.y = 0.0f;
                dir.z = cosdf(ending_ActorObjs[BOWSER]->rot.y);
                work->vel[i].x = dir.x;
                work->vel[i].y = -0.8f;
                work->vel[i].z = dir.z;
                MBVecNormalize(&work->vel[i]);
                work->vel[i].x *= 25.0f;
                work->vel[i].y *= 25.0f;
                work->vel[i].z *= 25.0f;
                work->pos[i].x = ending_ActorObjs[BOWSER]->trans.x + dir.x * 200.0f;
                work->pos[i].z = ending_ActorObjs[BOWSER]->trans.z + dir.z * 200.0f;
                work->pos[i].y = ending_ActorObjs[BOWSER]->trans.y + 150.0f;
                work->timer[i] = 400.0f;
                work->scale[i] = 1.2f;
                Hu3DModelAttrChange(work->model[i], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(work->model[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
                Hu3DModelScaleSet(work->model[i], work->scale[i], work->scale[i], work->scale[i]);
            }
        } else {
            work->wait--;
        }
    }
}

// Is there still a flame.
s16 ending_FireIsActive(void) {
    FireWork *work = ending_FireObj->data;
    s32 i;

    for (i = 0; i < FLAME_NUM; i++) {
        if (work->active[i] != 0) {
            return 1;
        }
    }
    return 0;
}

// Removes the fire.
void ending_FireKill(void) {
    FireWork *work = ending_FireObj->data;
    s32 i;

    for (i = 0; i < FLAME_NUM; i++) {
        HmfSprKill(work->sprModel[i]);
    }
    omDelObj(ending_FireObj);
}

// Starts to make flames.
void ending_FireStart(void) {
    ending_FireObj->work[0] = 1;
}

// Makes no more flames.
void ending_FireStop(void) {
    ending_FireObj->work[0] = 0;
}

// Closes the message.
void ending_MesClose(s16 win) {
    HuWinDispOff(win);
}

// Shows a message.
void ending_MesShow(s16 window, s32 message, s16 x, s16 y) {
    HuWinDispOn(window);
    HuWinMesSet(window, message, x, y);
}

// Gets the memory for the spotlights.
void ending_SpotCreate(void) {
    HuSprite *sprite;
    SpotWork *work;
    s32 *buffer;
    s32 i;
    s32 j;

    ending_SpotAnim = espFileLoad(0x15);
    ending_SpotSpr = InitEspriteSlot(ending_SpotAnim, 0, 1);
    ending_SpotGroup = espData[ending_SpotSpr].sprGrp;
    espDispOff(ending_SpotSpr);
    sprite = HuSprGet(ending_SpotGroup, 0);
    ending_SpotWidth = sprite->res->width;
    ending_SpotHeight = sprite->res->height;
    ending_SpotData = sprite->res->firstPixels;
    for (i = 0; i < FB_NUM; i++) {
        ending_SpotBuf[i] = HuMemAllocTag(FB_WIDTH * FB_HEIGHT, OM_OBJ_TAG);
        buffer = (s32 *)ending_SpotBuf[i];
        for (j = 0; j < FB_WIDTH * FB_HEIGHT / 4; j++) {
            *buffer++ = -1;
        }
        ending_SpotGfx[i] = HuMemAllocTag(0x1000, OM_OBJ_TAG);
        ending_SpotGfxMake(i, 1);
    }
    work = ending_Spot = HuMemAllocTag(sizeof(SpotWork), OM_OBJ_TAG);
    work->count = 0;
    for (i = 0; i < SPOT_NUM; i++) {
        work->flags[i] = 0;
        work->scaleX[i] = work->scaleY[i] = 1.0f;
    }
    work->fadeTime = 0;
    ending_SpotColorR = 0;
    ending_SpotColorG = 0;
    ending_SpotColorB = 0;
    ending_SpotColorA = 0;
    Hu3DHookFuncCreate(0, ending_SpotDraw, 2);
}

// Frees it.
void ending_SpotFree(void) {
    s32 i;

    for (i = 0; i < FB_NUM; i++) {
        HuMemDelayedFree(ending_SpotBuf[i]);
        HuMemDelayedFree(ending_SpotGfx[i]);
    }
    espKill(ending_SpotSpr);
    SprAnimKill(ending_SpotAnim);
}

// Draws the spotlights in the next picture.
void ending_SpotDraw(Gfx **gfx, s32 unused1, s32 unused2) {
    s32 i;

    if (ending_Spot->fadeTime != 0) {
        ending_Spot->color[0] += ending_Spot->colorStep[0];
        ending_SpotColorR = ending_Spot->color[0];
        ending_Spot->color[1] += ending_Spot->colorStep[1];
        ending_SpotColorG = ending_Spot->color[1];
        ending_Spot->color[2] += ending_Spot->colorStep[2];
        ending_SpotColorB = ending_Spot->color[2];
        ending_Spot->color[3] += ending_Spot->colorStep[3];
        ending_SpotColorA = ending_Spot->color[3];
        ending_Spot->fadeTime--;
    }
    ending_SpotMaskClear(Hu3DBufNo);
    for (i = 0; i < SPOT_NUM; i++) {
        if (ending_Spot->flags[i] & SPOT_KILL) {
            ending_Spot->count--;
            ending_Spot->flags[i] = 0;
        }
    }
    for (i = 0; i < SPOT_NUM; i++) {
        if ((ending_Spot->flags[i] & SPOT_USED) && !(ending_Spot->flags[i] & SPOT_HIDE)) {
            ending_SpotMaskDraw(Hu3DBufNo, i);
        }
    }
    ending_SpotGfxMake(Hu3DBufNo, 1);
    gSPDisplayList((*gfx)++, ending_SpotGfx[Hu3DBufNo]);
}

// Writes the display list.
void ending_SpotGfxMake(s32 frame, s16 draw) {
    Gfx *gfx = ending_SpotGfx[frame];
    s32 y;

    if (draw != 0) {
        gDPPipeSync(gfx++);
        gDPSetAlphaDither(gfx++, G_AD_DISABLE);
        gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                        G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
        gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(gfx++, 0, 0, ending_SpotColorR, ending_SpotColorG, ending_SpotColorB, ending_SpotColorA);
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE,
                          TEXEL0, 0, PRIMITIVE, 0);
        gDPSetBlendColor(gfx++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        gDPSetTextureFilter(gfx++, G_TF_BILERP);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, FB_WIDTH, FB_HEIGHT);
        for (y = 0; y < FB_HEIGHT; y += TILE_ROWS) {
            gDPLoadTextureTile(gfx++, ending_SpotBuf[frame], G_IM_FMT_I, G_IM_SIZ_8b, FB_WIDTH, FB_HEIGHT, 0, y,
                               FB_WIDTH, y + TILE_ROWS, 0, G_TX_NOMIRROR | G_TX_WRAP,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle(gfx++, 0, y << 2, (FB_WIDTH << 2) - 1, ((y + TILE_ROWS) << 2) - 1,
                                G_TX_RENDERTILE, 0, y << 5, 1 << 10, 1 << 10);
        }
    }
    gSPEndDisplayList(gfx++);
}

// Draws one spotlight into the mask.
void ending_SpotMaskDraw(s32 frame, s32 index) {
    s32 color;
    f32 startU = 0.0f;
    f32 v = 0.0f;
    f32 u;
    f32 row;
    f32 stepU = 1.0f / ending_Spot->scaleX[index];
    f32 stepV = 1.0f / ending_Spot->scaleY[index];
    f32 halfWidth = ending_SpotWidth / 2.0f * ending_Spot->scaleX[index];
    f32 halfHeight = ending_SpotHeight / 2.0f * ending_Spot->scaleY[index];
    s32 left = ending_Spot->x[index] - halfWidth;
    s32 right = ending_Spot->x[index] + halfWidth;
    s32 top = ending_Spot->y[index] - halfHeight;
    s32 bottom = ending_Spot->y[index] + halfHeight;
    s32 x;
    s32 y;
    s32 value;
    u8 *line;
    u8 *pixel;

    if (left < 0) {
        startU = -left * stepU;
        left = 0;
    }
    if (right > FB_WIDTH) {
        right = FB_WIDTH;
    }
    if (top < 0) {
        v = -top * stepV;
        top = 0;
    }
    if (bottom > FB_HEIGHT) {
        bottom = FB_HEIGHT;
    }
    line = ending_SpotBuf[frame] + left + top * FB_WIDTH;
    if (ending_Spot->count >= 2) {
        for (y = top; y < bottom; y++) {
            pixel = line;
            row = ending_SpotWidth * (s32)v;
            u = startU;
            for (x = left; x < right; x++) {
                color = *pixel;
                value = ending_SpotData[(s32)(row + u)];
                color -= 0xFF;
                value += color;
                value = value & (~value >> 31); // no less than 0
                *pixel = value;
                pixel++;
                u += stepU;
            }
            v += stepV;
            line += FB_WIDTH;
        }
    } else {
        for (y = top; y < bottom; y++) {
            pixel = line;
            row = ending_SpotWidth * (s32)v;
            u = startU;
            for (x = left; x < right; x++) {
                value = ending_SpotData[(s32)(row + u)];
                *pixel++ = value;
                u += stepU;
            }
            v += stepV;
            line += FB_WIDTH;
        }
    }
    ending_Spot->prevX[frame][index] = ending_Spot->x[index];
    ending_Spot->prevY[frame][index] = ending_Spot->y[index];
    ending_Spot->prevScaleX[frame][index] = ending_Spot->scaleX[index];
    ending_Spot->prevScaleY[frame][index] = ending_Spot->scaleY[index];
}

// Clears the mask.
void ending_SpotMaskClear(s32 frame) {
    s32 *buffer = (s32 *)ending_SpotBuf[frame];
    s32 i;

    for (i = 0; i < FB_WIDTH * FB_HEIGHT; i += 4) {
        *buffer++ = -1;
    }
}

// Adds a spotlight; returns its number or -1.
s16 ending_SpotAdd(s32 x, s32 y, f32 scaleX, f32 scaleY) {
    s16 i;
    s16 j;

    for (i = 0; i < SPOT_NUM; i++) {
        if (ending_Spot->flags[i] == 0) {
            break;
        }
    }
    if (i == SPOT_NUM) {
        return -1;
    }
    ending_Spot->count++;
    ending_Spot->flags[i] |= SPOT_USED;
    for (j = 0; j < FB_NUM; j++) {
        ending_Spot->prevX[j][i] = ending_Spot->x[i] = x;
        ending_Spot->prevY[j][i] = ending_Spot->y[i] = y;
        ending_Spot->prevScaleX[j][i] = ending_Spot->scaleX[i] = scaleX;
        ending_Spot->prevScaleY[j][i] = ending_Spot->scaleY[i] = scaleY;
    }
    return i;
}

// Removes a spotlight.
void ending_SpotKill(s16 index) {
    ending_Spot->flags[index] |= SPOT_KILL;
}

// Sets the color outside of the spotlights.
void ending_SpotColorSet(u8 r, u8 g, u8 b, u8 a) {
    ending_SpotColorR = r;
    ending_SpotColorG = g;
    ending_SpotColorB = b;
    ending_SpotColorA = a;
}

// Changes the color in a number of frames.
void ending_SpotFadeSet(s32 time, f32 r, f32 g, f32 b, f32 a) {
    ending_Spot->fadeTime = time;
    ending_Spot->colorStep[0] = r;
    ending_Spot->colorStep[1] = g;
    ending_Spot->colorStep[2] = b;
    ending_Spot->colorStep[3] = a;
    ending_Spot->color[0] = ending_SpotColorR;
    ending_Spot->color[1] = ending_SpotColorG;
    ending_Spot->color[2] = ending_SpotColorB;
    ending_Spot->color[3] = ending_SpotColorA;
}

// Places a spotlight.
void ending_SpotPosSet(s16 index, s16 x, s16 y) {
    ending_Spot->x[index] = x;
    ending_Spot->y[index] = y;
}

// Sets the size of a spotlight.
void ending_SpotScaleSet(s16 index, f32 scaleX, f32 scaleY) {
    ending_Spot->scaleX[index] = scaleX;
    ending_Spot->scaleY[index] = scaleY;
}

// Works out the place on the screen.
void ending_SpotPosFix(Vec2f *pos) {
    f32 posX = pos->x;
    f32 posY = pos->y;
    s32 x = posX;
    s32 y = posY;
    f32 fracX = posX - x;
    f32 fracY = posY - y;

    if (fracX >= 0.5f) {
        pos->x = x + 1.0f;
    }
    if (fracY >= 0.5f) {
        pos->y = y + 1.0f;
    }
}

// Hides a spotlight.
void ending_SpotHide(s16 index) {
    ending_Spot->flags[index] |= SPOT_HIDE;
}

// Shows a spotlight.
void ending_SpotShow(s16 index) {
    ending_Spot->flags[index] &= ~SPOT_HIDE;
}

