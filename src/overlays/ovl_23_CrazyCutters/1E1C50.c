/*
 * Crazy Cutters, everyone for themselves: the game itself.
 * Each player cuts along the line on a paper. After 30 seconds, or when all are done, the points on the line that were
 * cut give the score, and the picture of the best one flies out.
 * Parts: opening and result, crazyCutters_PlayerCut (cutting), way of the computer players, clock, scores, and the
 * ring that marks a player. The cut in the texture is in 1E7CC0.c.
 */
#include "common.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define PLAYER_NUM 4
#define TRAIL_NUM 60
#define RECENT_NUM 10
#define PATH_NUM 30
#define PATH_END -1
#define PATH_LOOP -2
#define PATH_GOAL -3
#define CUTTER_DONE 0x1
#define CUTTER_LOSE 0x2
#define CUTTER_WIN 0x4
#define CUTTER_POP 0x8
#define CUTTER_REACT 0x10
#define CUTTER_LEFT 0x20
#define CUTTER_ON_LINE 0x40
#define CUTTER_FLY 0x80
#define CUTTER_POPPED 0x100
#define CUTTER_JUMP 0x200
#define CUTTER_WAIT 0x400
#define CUTTER_STUCK 0x800
#define CUTTER_PASSED_MIDDLE 0x1000
#define CUTTER_AT_START 0x2000
#define CUTTER_MOVED 0x8000
#define CUTTER_BEST 0x10000

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

/* crazyCutters_Shake: the best papers shake and then open */
enum { SHAKE_NONE, SHAKE_WEAK, SHAKE_STRONG, SHAKE_OVER };

/* CutterPiece.mode */
enum { PIECE_GONE, PIECE_RISE, PIECE_FALL };

/* what crazyCutters_PointAngleGet and crazyCutters_PosAngleGet give back */
enum { GET_ANGLE, GET_DISTANCE };

typedef struct CutterWork {
    /* 0x000 */ Vec pos;
    /* 0x00C */ f32 prevX;
    /* 0x010 */ f32 prevZ;
    /* 0x014 */ Vec rot;
    /* 0x020 */ f32 velX;
    /* 0x024 */ f32 angle;
    /* 0x028 */ s32 unk28; // only written
    /* 0x02C */ f32 offsetZ;
    /* 0x030 */ s32 playerNo;
    /* 0x034 */ s32 moved;
    /* 0x038 */ s32 trailX[TRAIL_NUM];
    /* 0x128 */ s32 trailY[TRAIL_NUM];
    /* 0x218 */ s32 cutX[TRAIL_NUM];
    /* 0x308 */ s32 cutY[TRAIL_NUM];
    /* 0x3F8 */ s32 recentX[RECENT_NUM];
    /* 0x420 */ s32 recentY[RECENT_NUM];
    /* 0x448 */ s32 unk448; // only written
    /* 0x44C */ s32 unk44C; // only written
    /* 0x450 */ s32 unk450; // only written
    /* 0x454 */ f32 startX;
    /* 0x458 */ f32 startZ;
    /* 0x45C */ f32 velZ;
    /* 0x460 */ s32 timer;
    /* 0x464 */ s32 motion;
    /* 0x468 */ s16 texAnim[2];
    /* 0x46C */ s32 level;
    /* 0x470 */ s32 cutNum;
    /* 0x474 */ s32 pathX[PATH_NUM];
    /* 0x4EC */ s32 pathY[PATH_NUM];
    /* 0x564 */ s32 pathNo;
    /* 0x568 */ s32 rumbleTimer;
    /* 0x56C */ s32 goalX;
    /* 0x570 */ s32 goalY;
} CutterWork; // sizeof 0x574

typedef struct CutterPiece {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec scale;
    /* 0x24 */ s32 playerNo;
    /* 0x28 */ s32 unk28; // only written
    /* 0x2C */ f32 velY;
    /* 0x30 */ s32 mode;
    /* 0x34 */ f32 dist;
    /* 0x38 */ f32 angle;
    /* 0x3C */ s32 timer;
    /* 0x40 */ s16 alpha;
    /* 0x44 */ f32 unk44; // only written
} CutterPiece; // sizeof 0x48

typedef struct CutterPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CutterPoint; // sizeof 4

typedef struct CutterRing {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 step;
    /* 0x0C */ f32 goal;
    /* 0x10 */ s32 width;
    /* 0x14 */ s8 *mask;
    /* 0x18 */ s32 timer;
} CutterRing; // sizeof 0x1C

typedef struct CutterEffect {
    /* 0x00 */ s32 modelId;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 scale;
} CutterEffect; // sizeof 0xC

extern s16 crazyCutters_CutSound;
extern f32 crazyCutters_PointAngleResult;
extern f32 crazyCutters_PosAngleResult;
extern s32 crazyCutters_PaperX[];
extern s32 crazyCutters_PaperY[];
extern f32 crazyCutters_PaperPosX[];
extern f32 crazyCutters_PaperPosZ[];
extern s8 crazyCutters_CutMask[];
extern s8 crazyCutters_PixelMask[];
extern s32 crazyCutters_MotionDirs[];
extern s32 crazyCutters_WaitMotions[];
extern s32 crazyCutters_WalkMotions[];
extern s32 crazyCutters_LoseMotions1[];
extern s32 crazyCutters_LoseMotions2[];
extern s32 crazyCutters_WinMotions1[];
extern s32 crazyCutters_WinMotions2[];
extern s32 crazyCutters_FallMotions[];
extern s32 crazyCutters_PopMotions[];
extern s32 crazyCutters_Path1[];
extern s32 crazyCutters_Path2[];
extern s32 crazyCutters_Path3[];
extern s32 crazyCutters_TimeLimit[];
extern s16 crazyCutters_ScorePos[];
extern s32 crazyCutters_IsVisited;
extern s32 crazyCutters_IsStuck;
extern f32 crazyCutters_ComDir;
extern s32 crazyCutters_LinePointNum;
extern s32 crazyCutters_IsOnLine;
extern s16 crazyCutters_SpriteGroup;
extern u16 crazyCutters_TimeLeft;
extern u16 crazyCutters_SecondTimer;
extern s32 crazyCutters_PathNum;
extern s32 crazyCutters_PathDone[]; // the points of the line that each player has passed, one bit each
extern s16 crazyCutters_PaperAnim[];
extern u16 crazyCutters_PaperSprite[];
extern u16 crazyCutters_BackSprite[];
extern u16 crazyCutters_MiddleSprite;
extern s32 crazyCutters_BackX[];
extern s32 crazyCutters_BackY[];
extern s32 crazyCutters_MiddleX;
extern s32 crazyCutters_MiddleY;
extern s32 crazyCutters_Timer;
extern s32 crazyCutters_IsPlayerInitDone;
extern s32 crazyCutters_PlayerInitTimer;
extern s32 crazyCutters_LineNum[];
extern s32 crazyCutters_Picture; // which of the three pictures is cut
extern s32 crazyCutters_PieceState[];
extern u32 crazyCutters_LineWidth;
extern u32 crazyCutters_LineHeight;
extern u8 *crazyCutters_LineMask[];
extern s32 crazyCutters_IsPlaying;
extern s32 crazyCutters_HitNum[];
extern s32 crazyCutters_MissNum[];
extern s32 crazyCutters_PlayerFlags[];
extern CutterEffect crazyCutters_Effects[];
extern s8 *crazyCutters_OuterMask;
extern s8 *crazyCutters_InnerMask;
extern s32 crazyCutters_OuterWidth;
extern s32 crazyCutters_OuterHeight;
extern s32 crazyCutters_InnerWidth;
extern s32 crazyCutters_InnerHeight;
extern s32 crazyCutters_OuterFile;
extern s32 crazyCutters_PieceFile;
extern s32 crazyCutters_InnerFile;
extern s32 crazyCutters_IdleTime[]; // frames that each player has not cut anything new
extern f32 crazyCutters_CutSpeed;
extern s16 crazyCutters_PieceModel;
extern s16 crazyCutters_EffectModel;
extern s16 crazyCutters_WinnerNum;
extern s32 crazyCutters_Shake;
extern s32 crazyCutters_ShakeTimer;
extern s32 crazyCutters_StartPoint; // number of the point where the players land, which is also the goal
extern s32 crazyCutters_IsCoaster;
extern s32 crazyCutters_PaperNo[];
extern f32 crazyCutters_PieceStartX[];
extern f32 crazyCutters_PieceStartY[];
extern f32 crazyCutters_PieceStartZ[];
extern s16 crazyCutters_ScoreNo[];
extern u16 crazyCutters_IsEndMusicOn;
extern s16 crazyCutters_Scores[];
extern s16 crazyCutters_MiddlePoint; // point that a player must pass before the start counts as the goal
extern s32 crazyCutters_LoseVoice[];
extern omObjData *crazyCutters_PlayerObjs[];
extern s16 crazyCutters_DigitAnim;
extern s16 crazyCutters_ScoreSprite[];
extern s16 crazyCutters_ScoreNum;
extern s16 crazyCutters_PointAnim;
extern s16 crazyCutters_ShakeSound;
extern s16 crazyCutters_CountSound;
extern s16 crazyCutters_PieceSound;
extern s16 crazyCutters_RingSound;
extern s16 crazyCutters_Music;

void crazyCutters_ScoreMain(omObjData *obj);
void crazyCutters_GameExit(omObjData *obj);
void crazyCutters_ExitWait(omObjData *);

void crazyCutters_Player1Init(omObjData *obj);
void crazyCutters_PlayerInit(omObjData *obj, s32 playerNo);
void crazyCutters_Player2Init(omObjData *obj);
void crazyCutters_Player3Init(omObjData *obj);
void crazyCutters_Player4Init(omObjData *obj);
omObjData *CharVoicePlayEx(u32, s16, s16, s32);
s8 *crazyCutters_MaskCreate(s16, s16, s32 *, s32 *);
s32 crazyCutters_MaskCount(s16, s16, s32, s32, s32, s32, s8 *);
s32 crazyCutters_MaskErase(s16, s16, s32, s32, s32, s32, s8 *);
void crazyCutters_OvlEntry(void);
void crazyCutters_StartShow(omObjData *obj);
void crazyCutters_GameStart(omObjData *obj);
void crazyCutters_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void crazyCutters_PlayerCreate(omObjData *obj);
void crazyCutters_PaperInit(omObjData *obj);
void crazyCutters_PaperShake(omObjData *obj);
void crazyCutters_ResultWait(omObjData *obj);
void crazyCutters_PlayerJump(omObjData *obj);
void crazyCutters_PlayerCut(omObjData *obj);
s32 crazyCutters_PointVisitedCheck(CutterWork *work, s16 *point, s32 mode);
s32 crazyCutters_PlayerStuckCheck(CutterWork *work, s16 *point);
void crazyCutters_PointAdd(CutterWork *work, s16 *point);
void crazyCutters_PlayerWait(omObjData *obj);
f32 crazyCutters_ComDirGet(CutterWork *work);
void crazyCutters_StopCheck(omObjData *obj);
void crazyCutters_PaperPointGet(Vec *pos, s16 *point, s32 slot);
void crazyCutters_TimeStart(void);
void crazyCutters_TimeMain(omObjData *obj);
void crazyCutters_PieceStartSet(CutterWork *work);
void crazyCutters_PieceCreate(omObjData *parent, s32 playerNo);
void crazyCutters_PieceMain(omObjData *obj);
s32 crazyCutters_LinePointCount(s32 slot);
void crazyCutters_ScoreCount(omObjData *obj);
void crazyCutters_ScoreStart(omObjData *obj);
void crazyCutters_ShakeTimeMain(omObjData *obj);
void crazyCutters_FadeOutStart(omObjData *obj);
s32 crazyCutters_PlayerFlagGet(s32 playerNo, s32 flag);
void crazyCutters_PlayerFlagSet(s32 playerNo, s32 flag, s32 on);
f32 crazyCutters_Atan(f32 x);
f32 crazyCutters_PointAngleGet(s16 *from, s16 *to, s32 mode);
f32 crazyCutters_PosAngleGet(Vec *from, Vec *to, s32 mode);
void crazyCutters_PictureCut(s32 file, s32 playerNo);
void crazyCutters_OuterShapeLoad(s32 file);
void crazyCutters_InnerShapeLoad(s32 file);
void crazyCutters_RingCreate(omObjData *parent, s32 outerFile, s32 innerFile, s32 playerNo);
void crazyCutters_RingMain(omObjData *obj);
s32 crazyCutters_LineCheck(CutterWork *work);
s16 crazyCutters_SpriteGroupGet(s32 spriteId);
void crazyCutters_ScoreCreate(void);
s32 crazyCutters_PointCheck(s16 group, s16 member, s32 x, s32 y);
void crazyCutters_DigitsLoad(void);
s16 crazyCutters_ScoreInit(s16 x, s16 y);
void crazyCutters_ScoreHide(s16 group);
void crazyCutters_ScoreSet(s16 group, s16 value);
void crazyCutters_ScoreShrink(s16 group, s16 time);
void crazyCutters_PaperNoInit(void);
s32 crazyCutters_PaperNoGet(s32 playerNo);

// Starts the minigame.
void crazyCutters_OvlEntry(void) {
    s32 types[3] = { 2, 0, 1 };
    s32 i;
    s16 group;

    Hu3DAnimInit(20);
    HmfSprInit(66);
    omInitObjMan(40, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    crazyCutters_IsPlayerInitDone = 0;
    crazyCutters_Shake = SHAKE_NONE;
    crazyCutters_CameraSet(7000.0f, 270.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    omMakeGroup(4, 4);
    crazyCutters_PaperNoInit();
    omAddObj(10, 0, 0, -1, crazyCutters_StopCheck);
    crazyCutters_Picture = types[mgVariantNo];
    crazyCutters_CutSpeed = 2.0f;
    crazyCutters_IsPlaying = 0;
    crazyCutters_OuterFile = -1;
    crazyCutters_PieceFile = -1;
    crazyCutters_InnerFile = -1;
    crazyCutters_Timer = 71;
    omAddObj(12, 0, 0, -1, crazyCutters_PlayerCreate);
    crazyCutters_PlayerInitTimer = 1;
    Hu3DBGColorSet(0, 0, 0);
    crazyCutters_DigitsLoad();
    for (i = 0; i < PLAYER_NUM; i++) {
        s32 slot = crazyCutters_PaperNoGet(i);

        group = crazyCutters_ScoreInit(crazyCutters_ScorePos[slot * 2], crazyCutters_ScorePos[slot * 2 + 1]);
        crazyCutters_ScoreNo[i] = group;
        crazyCutters_ScoreHide(group);
    }
    crazyCutters_IsEndMusicOn = 0;
    crazyCutters_TimeLeft = 30;
    crazyCutters_IsCoaster = _CheckFlag(FLAG_COASTER);
}

/* shows "start" */
void crazyCutters_StartShow(omObjData *obj) {
    if (--crazyCutters_Timer == 0) {
        crazyCutters_Timer = 28;
        crazyCutters_Music = -1;
        GMesCreate(GMES_MES_START_A);
        obj->func = crazyCutters_GameStart;
    }
}

/* starts the music and then the game */
void crazyCutters_GameStart(omObjData *obj) {
    if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
        if (--crazyCutters_Timer == 0) {
            crazyCutters_IsPlaying = 1;
            crazyCutters_TimeStart();
            obj->func = crazyCutters_TimeMain;
        }
    } else if (crazyCutters_Music == -1) {
        if (--crazyCutters_Timer == 0) {
            crazyCutters_Music = PlayMusic(33);
            crazyCutters_Timer = 20;
        }
    }
}

/* sets up the camera */
void crazyCutters_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    Hu3DCamSetPerspective(0, 10.0f, gCameraList->near, gCameraList->far);
}

/* makes the players */
void crazyCutters_PlayerCreate(omObjData *obj) {
    if (--crazyCutters_PlayerInitTimer == 0) {
        crazyCutters_IsPlayerInitDone = 1;
        omAddObj(4, 10, 10, 4, crazyCutters_Player1Init);
        omAddObj(4, 10, 10, 4, crazyCutters_Player2Init);
        omAddObj(4, 10, 10, 4, crazyCutters_Player3Init);
        omAddObj(4, 10, 10, 4, crazyCutters_Player4Init);
        omAddObj(0, 0, 0, -1, crazyCutters_StartShow);
        omAddObj(2, 1, 1, -1, crazyCutters_PaperInit);
        InitFadeIn(0, 16);
        omDelObj(obj);
    }
}

/* makes the background and the four papers */
void crazyCutters_PaperInit(omObjData *obj) {
    s32 paperFiles[3] = { 3, 4, 5 };
    s32 tileFiles[3] = { 25, 26, 27 };
    s16 anim;
    s32 no;
    s32 col;
    s32 row;
    s32 slot;

    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    anim = espFileLoad(tileFiles[crazyCutters_Picture] | 0x330000);
    no = 0;
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 10; col++) {
            crazyCutters_BackSprite[no] = InitEspriteSlot(anim, 0, 1);
            espAttrSet(crazyCutters_BackSprite[no], 0x4008);
            crazyCutters_BackX[no] = col * 32 + 16;
            crazyCutters_BackY[no] = row * 32 + 16;
            espPosSet(crazyCutters_BackSprite[no], crazyCutters_BackX[no], crazyCutters_BackY[no]);
            espDispOn(crazyCutters_BackSprite[no]);
            espScaleSet(crazyCutters_BackSprite[no], 1.0f, 1.0f);
            no++;
        }
    }
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            crazyCutters_PaperAnim[row * 2 + col] = espFileLoad(paperFiles[crazyCutters_Picture] | 0x330000);
            crazyCutters_PaperSprite[row * 2 + col] = InitEspriteSlot(crazyCutters_PaperAnim[row * 2 + col], 0, 1);
            espAttrSet(crazyCutters_PaperSprite[row * 2 + col], 0x4008);
            slot = crazyCutters_PaperNoGet(row * 2 + col);
            espPosSet(crazyCutters_PaperSprite[row * 2 + col], crazyCutters_PaperX[slot], crazyCutters_PaperY[slot]);
            espDispOn(crazyCutters_PaperSprite[row * 2 + col]);
            espScaleSet(crazyCutters_PaperSprite[row * 2 + col], 1.0f, 1.0f);
        }
    }
    crazyCutters_MiddleSprite = InitEspriteSlot(espFileLoad(0x330018), 0, 1);
    espAttrSet(crazyCutters_MiddleSprite, 0x4008);
    crazyCutters_MiddleX = 160;
    crazyCutters_MiddleY = 120;
    espPosSet(crazyCutters_MiddleSprite, crazyCutters_MiddleX, crazyCutters_MiddleY);
    espDispOn(crazyCutters_MiddleSprite);
    espScaleSet(crazyCutters_MiddleSprite, 1.0f, 1.0f);
    obj->func = crazyCutters_PaperShake;
}

/* shakes the picture while the papers shake */
void crazyCutters_PaperShake(omObjData *obj) {
    s32 i;

    if (crazyCutters_Shake == SHAKE_WEAK || crazyCutters_Shake == SHAKE_STRONG) {
        if (crazyCutters_ShakeTimer & 1) {
            for (i = 0; i < 80; i++) {
                espPosSet(crazyCutters_BackSprite[i], crazyCutters_BackX[i], crazyCutters_BackY[i] + crazyCutters_Shake);
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                s32 slot = crazyCutters_PaperNoGet(i);

                espPosSet(crazyCutters_PaperSprite[i], crazyCutters_PaperX[slot], crazyCutters_PaperY[slot] + crazyCutters_Shake);
            }
            espPosSet(crazyCutters_MiddleSprite, crazyCutters_MiddleX, crazyCutters_MiddleY + crazyCutters_Shake);
        } else {
            for (i = 0; i < 80; i++) {
                espPosSet(crazyCutters_BackSprite[i], crazyCutters_BackX[i], crazyCutters_BackY[i]);
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                s32 slot = crazyCutters_PaperNoGet(i);

                espPosSet(crazyCutters_PaperSprite[i], crazyCutters_PaperX[slot], crazyCutters_PaperY[slot]);
            }
            espPosSet(crazyCutters_MiddleSprite, crazyCutters_MiddleX, crazyCutters_MiddleY);
        }
    }
    if (crazyCutters_Shake == SHAKE_OVER) {
        HuAudFXStop(crazyCutters_ShakeSound);
        omAddObj(12, 0, 0, -1, crazyCutters_ResultWait);
        crazyCutters_Timer = 0;
        omDelObj(obj);
    }
}

/* plays the music of the result, then leaves */
void crazyCutters_ResultWait(omObjData *obj) {
    s32 i;

    if (crazyCutters_IsCoaster == 0) {
        crazyCutters_Timer++;
        if (crazyCutters_WinnerNum == PLAYER_NUM) {
            if (crazyCutters_Timer == 15) {
                PlayMusic(82);
            }
            if (crazyCutters_Timer == 55) {
                for (i = 0; i < PLAYER_NUM; i++) {
                    crazyCutters_PlayerFlagSet(i, CUTTER_LOSE, 1);
                }
            }
            if (crazyCutters_Timer == 30) {
                obj->func = crazyCutters_FadeOutStart;
            }
        } else if (crazyCutters_WinnerNum == 0) {
            if (crazyCutters_Timer == 1) {
                PlayMusic(87);
                for (i = 0; i < PLAYER_NUM; i++) {
                    crazyCutters_PlayerFlagSet(i, CUTTER_WIN, 1);
                }
            }
            if (crazyCutters_Timer == 120) {
                obj->func = crazyCutters_FadeOutStart;
            }
        } else {
            if (crazyCutters_Timer == 55) {
                if (crazyCutters_WinnerNum == 1) {
                    PlayMusic(81);
                } else {
                    PlayMusic(82);
                }
                for (i = 0; i < PLAYER_NUM; i++) {
                    if (crazyCutters_PlayerFlagGet(i, CUTTER_BEST) != 0) {
                        crazyCutters_PlayerFlagSet(i, CUTTER_LOSE, 1);
                    } else {
                        crazyCutters_PlayerFlagSet(i, CUTTER_WIN, 1);
                    }
                }
            }
            if (crazyCutters_WinnerNum == 1 && crazyCutters_Timer == 85) {
                obj->func = crazyCutters_FadeOutStart;
            }
            if (crazyCutters_WinnerNum != 1 && crazyCutters_Timer == 133) {
                obj->func = crazyCutters_FadeOutStart;
            }
        }
    } else {
        obj->func = crazyCutters_FadeOutStart;
    }
}

/* sets up a player and the way of a computer player */
void crazyCutters_PlayerInit(omObjData *obj, s32 playerNo) {
    s32 pathX[PATH_NUM];
    s32 pathY[PATH_NUM];
    s32 motions[6] = { 35, 35, 35, 35, 35, 35 };
    Vec pos;
    s32 skipRate[4] = { 16, 8, 4, 2 };
    s32 blurRate[4] = { 24, 18, 12, 6 };
    s16 point[2];
    // Unused in the game: never read, but the ROM fills it in.
    s32 paperFiles[3] = { 9, 10, 11 };
    CutterWork *work;
    s32 *path = NULL;
    void *anim;
    s32 slot;
    s32 dir;
    s32 motion;
    s32 loseMotion;
    s32 i;
    s16 modelId;
    s32 x;

    if (crazyCutters_IsPlayerInitDone != 0) {
        crazyCutters_PlayerObjs[playerNo] = obj;
        obj->data = HuMemAllocTag(sizeof(CutterWork), OM_OBJ_TAG);
        for (i = 0; i < 4; i++) {
            obj->work[i] = 0;
        }
        work = obj->data;
        work->pos.x = 620.0f;
        work->pos.y = 0.0f;
        work->pos.z = 180.0f;
        if (playerNo != 0 && playerNo != 1) {
            work->pos.z = 160.0f;
        }
        work->rot.x = 290.0f;
        work->rot.y = 0.0f;
        work->rot.z = 0.0f;
        work->velX = 0.0f;
        work->angle = 0.0f;
        work->unk28 = 0;
        work->unk448 = -1;
        work->unk44C = -1;
        work->playerNo = playerNo;
        work->offsetZ = 0.0f;
        work->rumbleTimer = 1;
        for (i = 0; i < TRAIL_NUM; i++) {
            work->trailX[i] = 0;
            work->trailY[i] = 0;
            work->cutX[i] = 0;
            work->cutY[i] = 0;
        }
        for (i = 0; i < RECENT_NUM; i++) {
            work->recentX[i] = 0;
            work->recentY[i] = 0;
        }
        work->cutNum = 0;
        crazyCutters_PlayerFlags[playerNo] = 0;
        crazyCutters_HitNum[playerNo] = 0;
        crazyCutters_MissNum[playerNo] = 0;
        work->motion = 0;
        if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU)) {
            work->level = 1;
        } else {
            switch (gPlayers[playerNo].cpu_difficulty) {
            case 0:
                work->level = 0;
                break;
            case 1:
                work->level = 1;
                break;
            case 2:
                work->level = 2;
                break;
            case 3:
                work->level = 3;
                break;
            }
        }
        work->prevX = 0.0f;
        work->prevZ = 0.0f;
        work->unk450 = 0;
        slot = crazyCutters_PaperNoGet(playerNo);
        crazyCutters_LineNum[slot] = crazyCutters_LinePointCount(slot);
        work->startX = work->pos.x;
        work->startZ = work->pos.z;
        do {
            work->startX -= 1.0f;
            pos.x = crazyCutters_PaperPosX[slot] + work->startX - 8.0f;
            pos.y = work->pos.y + 10.0f;
            pos.z = crazyCutters_PaperPosZ[slot] + work->pos.z - 8.0f;
            crazyCutters_PaperPointGet(&pos, point, slot);
            x = point[0];
        } while (*(crazyCutters_LineMask[slot] + point[1] * crazyCutters_LineWidth + x) == 0);
        work->startX -= 15.0f;
        if (crazyCutters_Picture == 1) {
            work->startX -= 15.0f;
        }
        motion = crazyCutters_WaitMotions[(s8)gPlayers[playerNo].character];
        dir = crazyCutters_MotionDirs[(s8)gPlayers[playerNo].character] << 16;
        obj->model[0] = ModelRead3(dir | motion, 0x699);
        omSetTra(obj, crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y, crazyCutters_PaperPosZ[slot] + work->pos.z + -4.0f);
        omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
        Hu3DModelPosSet(obj->model[0], work->pos.x, work->pos.y, work->pos.z);
        motion = motions[playerNo];
        MotionRead(obj, 1, dir | motion);
        motion = crazyCutters_WalkMotions[playerNo];
        MotionRead(obj, 0, dir | motion);
        if (rand8() & 1) {
            motion = crazyCutters_LoseMotions1[playerNo];
        } else {
            motion = crazyCutters_LoseMotions2[playerNo];
        }
        loseMotion = dir | motion;
        MotionRead(obj, 2, loseMotion);
        crazyCutters_LoseVoice[playerNo] = loseMotion;
        if (rand8() & 1) {
            motion = crazyCutters_WinMotions1[playerNo];
        } else {
            motion = crazyCutters_WinMotions2[playerNo];
        }
        MotionRead(obj, 3, dir | motion);
        motion = crazyCutters_FallMotions[playerNo];
        MotionRead(obj, 4, dir | motion);
        motion = crazyCutters_PopMotions[playerNo];
        MotionRead(obj, 5, dir | motion);
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        obj->model[1] = ModelRead3(0x33001E, 0x689);
        modelId = obj->model[1];
        Hu3DModelPosSet(modelId, crazyCutters_PaperPosX[slot] + work->startX, work->pos.y + 30.0f, crazyCutters_PaperPosZ[slot] + work->startZ - 10.0f);
        Hu3DModelRotSet(obj->model[1], work->rot.x, work->rot.y, work->rot.z);
        Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
        anim = DataRead(0x330002);
        work->texAnim[0] = HmfAnimCreate(HmfModelData[(u16)modelId].hmf, anim, 0, "16mt000_DEF");
        Hu3DModelRemakeStatic(modelId);
        Hu3DModelDynamicFree(modelId);
        HuMemMemoryFreePerm(anim);
        HmfAnimFlagSet(work->texAnim[0], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        obj->model[2] = ModelRead3(0x33001E, 0x68D);
        modelId = obj->model[2];
        Hu3DModelPosSet(modelId, crazyCutters_PaperPosX[slot] + work->startX, work->pos.y + 20.0f, crazyCutters_PaperPosZ[slot] + work->startZ + 10.0f);
        Hu3DModelRotSet(obj->model[2], work->rot.x, work->rot.y, work->rot.z);
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
        anim = DataRead(0x330001);
        work->texAnim[1] = HmfAnimCreate(HmfModelData[(u16)modelId].hmf, anim, 0, "16mt000_DEF");
        Hu3DModelRemakeStatic(modelId);
        Hu3DModelDynamicFree(modelId);
        HuMemMemoryFreePerm(anim);
        HmfAnimFlagSet(work->texAnim[1], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        work->moved = 0;
        work->pathNo = 0;
        i = 0;
        switch (crazyCutters_Picture) {
        case 0:
            path = crazyCutters_Path1;
            crazyCutters_MiddlePoint = 6;
            break;
        case 1:
            path = crazyCutters_Path2;
            crazyCutters_MiddlePoint = 6;
            break;
        case 2:
            path = crazyCutters_Path3;
            crazyCutters_MiddlePoint = 8;
            break;
        }
        while (*path != PATH_END) {
            pathX[i] = *path++;
            pathY[i] = *path++;
            if (*path > 0) {
                // The original tests pathX four times (always true); the last two tests were surely meant for pathY.
                if ((rand8() % 32) < blurRate[work->level]
                    && (pathX[i] < 89 || pathX[i] > 114 || pathX[i] < 28 || pathX[i] > 55)) {
                    pathX[i] += rand8() % 11 - 5;
                    if (pathX[i] < 24) {
                        pathX[i] = 24;
                    }
                    if (pathX[i] > 132) {
                        pathX[i] = 132;
                    }
                    pathY[i] += rand8() % 11 - 5;
                    if (pathY[i] < 22) {
                        pathY[i] = 22;
                    }
                    if (pathY[i] > 112) {
                        pathY[i] = 112;
                    }
                }
                if ((rand8() % 32) < skipRate[work->level]) {
                    path += 2;
                }
            }
            i++;
        }
        path -= 2;
        pathX[i] = *path;
        pathY[i] = *path;
        crazyCutters_PathNum = i - 1;
        if (rand8() & 1) {
            s32 j;

            for (j = 0; j < i; j++) {
                work->pathX[j] = pathX[j];
                work->pathY[j] = pathY[j];
            }
        } else {
            s32 j;

            for (j = 0; j < i - 2; j++) {
                work->pathX[j] = pathX[i - j - 3];
                work->pathY[j] = pathY[i - j - 3];
            }
            work->pathX[i - 2] = pathX[i - 2];
            work->pathY[i - 2] = pathY[i - 2];
            work->pathX[i - 1] = pathX[i - 1];
            work->pathY[i - 1] = pathY[i - 1];
        }
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_WAIT, 1);
        work->timer = 1;
        crazyCutters_PieceCreate(obj, playerNo);
        crazyCutters_PathDone[work->playerNo] = 0;
        crazyCutters_IdleTime[work->playerNo] = 0;
        obj->func = crazyCutters_PlayerJump;
    }
}

/* a player jumps to the start of the line */
void crazyCutters_PlayerJump(omObjData *obj) {
    s16 point[2];
    s16 next[2];
    Vec pos;
    CutterWork *work = obj->data;
    s32 slot = crazyCutters_PaperNoGet(work->playerNo);
    s32 i;

    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_WAIT) != 0) {
        if (--work->timer == 0) {
            Hu3DMotionCopy(obj->model[0], obj->motion[4]);
            crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_WAIT, 0);
            crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_JUMP, 1);
            work->velZ = -7.0f;
            work->timer = 20;
            work->velX = (work->startX - work->pos.x) / 30.0f;
            work->rot.z = 90.0f;
            omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
            work->motion = 4;
        }
    }
    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_JUMP) != 0) {
        work->pos.x += work->velX;
        work->pos.z += work->velZ;
        work->timer--;
        omSetTra(obj, crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y, crazyCutters_PaperPosZ[slot] + work->pos.z + -4.0f);
        work->velZ += 0.49f;
        if (work->velZ >= 0.0f && work->motion == 4) {
            Hu3DMotionCopy(obj->model[0], obj->motion[5]);
            work->motion = 5;
        }
        if (work->pos.x <= work->startX + 40.0f) {
            work->pos.x = work->startX;
            work->pos.z = work->startZ;
            work->rot.z = 0.0f;
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            omSetTra(obj, crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y, crazyCutters_PaperPosZ[slot] + work->pos.z + -4.0f);
            omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
            crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_JUMP, 0);
            HmfAnimFlagSet(work->texAnim[0], HMFANIM_ATTR_STOP, 0);
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            HmfAnimFlagSet(work->texAnim[1], HMFANIM_ATTR_STOP, 0);
            HmfAnimFlagSet(work->texAnim[1], HMFANIM_ATTR_ONCE, 0);
            pos.x = crazyCutters_PaperPosX[slot] + work->pos.x - 8.0f;
            pos.y = work->pos.y + 10.0f;
            pos.z = crazyCutters_PaperPosZ[slot] + work->pos.z - 8.0f;
            crazyCutters_PaperPointGet(&pos, point, slot);
            i = 0;
            while (TRUE) {
                if (work->pathX[i] == PATH_GOAL) {
                    break;
                }
                i++;
            }
            work->pathX[i] = point[0];
            work->pathY[i] = point[1];
            work->goalX = point[0];
            work->goalY = point[1];
            crazyCutters_StartPoint = i;
            if (gPlayers[work->playerNo].flags & PLAYER_IS_CPU) {
                next[0] = work->pathX[work->pathNo];
                next[1] = work->pathY[work->pathNo];
                work->angle = crazyCutters_PointAngleGet(point, next, GET_ANGLE);
            }
            obj->func = crazyCutters_PlayerCut;
            if (work->playerNo == 0) {
                crazyCutters_CutSound = HuAudFXPlay(0x25B);
            }
        }
    }
}

/* a player cuts */
void crazyCutters_PlayerCut(omObjData *obj) {
    Vec pos;
    s16 point[2];
    Vec2f from;
    Vec2f to;
    CutterWork *work = obj->data;
    s32 slot = crazyCutters_PaperNoGet(work->playerNo);
    s32 hit;
    s32 x;
    s32 y;
    s32 i;
    s32 wait;
    s32 total;
    f32 dist;
    f32 angle;
    f32 power;
    f32 moveX;
    f32 moveZ;
    f32 padX;
    f32 padY;
    s8 stickX;
    s8 stickY;
    s8 controller;

    omSetTra(obj, crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y, crazyCutters_PaperPosZ[slot] + work->pos.z + work->offsetZ + -4.0f);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelPosSet(obj->model[1], crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y + 30.0f, crazyCutters_PaperPosZ[slot] + work->pos.z + work->offsetZ - 10.0f);
    Hu3DModelRotSet(obj->model[1], work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelPosSet(obj->model[2], crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y + 20.0f, crazyCutters_PaperPosZ[slot] + work->pos.z + work->offsetZ - 12.0f);
    Hu3DModelRotSet(obj->model[2], work->rot.x, work->rot.y, work->rot.z);
    pos.x = crazyCutters_PaperPosX[slot] + work->pos.x - 8.0f;
    pos.y = work->pos.y + 10.0f;
    pos.z = crazyCutters_PaperPosZ[slot] + work->pos.z - 8.0f;
    Hu3DCam3DToScreen(0, &pos, &from);
    point[0] = from.x;
    point[1] = from.y;
    if (slot % 2 != 0) {
        point[0] -= 160;
    }
    if (slot / 2 != 0) {
        point[1] -= 120;
    }
    hit = crazyCutters_MaskErase(crazyCutters_SpriteGroupGet(crazyCutters_PaperSprite[work->playerNo]), 0, point[0], point[1], 3, 3, crazyCutters_CutMask);
    if (work->moved != 0 && crazyCutters_PointVisitedCheck(work, point, 0) == 0) {
        if (hit == 0) {
            crazyCutters_IdleTime[work->playerNo]++;
        } else {
            crazyCutters_IdleTime[work->playerNo] = 0;
        }
    }
    if (work->moved != 0 && hit == 0 && crazyCutters_PointVisitedCheck(work, point, 0) == 0 && crazyCutters_PlayerStuckCheck(work, point) == 0) {
        from.x = point[0];
        from.y = point[1];
        to.x = work->goalX;
        to.y = work->goalY;
        dist = kmc_sqrtf((to.x - from.x) * (to.x - from.x) + (to.y - from.y) * (to.y - from.y));
        wait = 5;
        if (dist < 5.0f) {
            wait = 3;
        }
        total = crazyCutters_HitNum[work->playerNo] + crazyCutters_MissNum[work->playerNo];
        if (crazyCutters_TimeLeft < crazyCutters_TimeLimit[crazyCutters_Picture]) {
            if (crazyCutters_IdleTime[work->playerNo] >= wait) {
                if (dist < 30.0f) {
                    crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_DONE, 1);
                } else {
                    crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_STUCK, 1);
                }
            }
        } else if (dist < 20.0f && total > 10 && crazyCutters_IdleTime[work->playerNo] >= wait) {
            crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_STUCK, 1);
        }
    }
    x = (f32)point[0];
    y = (f32)point[1];
    crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_ON_LINE, 0);
    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_MOVED) != 0) {
        if (crazyCutters_LineCheck(work) != 0 && crazyCutters_PointVisitedCheck(work, point, 1) == 0) {
            crazyCutters_HitNum[work->playerNo]++;
            crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_ON_LINE, 1);
        } else {
            crazyCutters_MissNum[work->playerNo]++;
        }
    }
    from.x = point[0];
    from.y = point[1];
    to.x = work->pathX[crazyCutters_MiddlePoint];
    to.y = work->pathY[crazyCutters_MiddlePoint];
    if (kmc_sqrtf((to.x - from.x) * (to.x - from.x) + (to.y - from.y) * (to.y - from.y)) < 30.0f) {
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_PASSED_MIDDLE, 1);
    }
    if (x >= work->pathX[crazyCutters_StartPoint] - 3 && x <= work->pathX[crazyCutters_StartPoint] + 3
        && y >= work->pathY[crazyCutters_StartPoint] - 3 && y <= work->pathY[crazyCutters_StartPoint] + 3) {
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_AT_START, 1);
    }
    crazyCutters_PointAdd(work, point);
    for (i = 0; i < crazyCutters_PathNum; i++) {
        if (x >= work->pathX[i] - 1 && x <= work->pathX[i] + 1 && y >= work->pathY[i] - 1 && y <= work->pathY[i] + 1) {
            crazyCutters_PathDone[work->playerNo] |= 1 << i;
        }
    }
    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_DONE) != 0 || crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_STUCK) != 0 || crazyCutters_TimeLeft == 0) {
        Hu3DModelKill(obj->model[1]);
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        obj->func = crazyCutters_PlayerWait;
    }
    work->prevX = work->pos.x;
    work->prevZ = work->pos.z;
    controller = gPlayers[work->playerNo].port;
    stickX = 0;
    stickY = 0;
    if (!(gPlayers[work->playerNo].flags & PLAYER_IS_CPU)) {
        if (crazyCutters_IsPlaying != 0) {
            stickX = HuPadStkX[controller];
            stickY = HuPadStkY[controller];
        }
        padX = stickX;
        padY = stickY;
        angle = atan2df(padY, padX) + 90.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        power = __builtin_fabsf(padX * sindf(angle));
        power += __builtin_fabsf(padY * cosdf(angle));
    } else if (crazyCutters_IsPlaying != 0) {
        angle = crazyCutters_ComDirGet(work);
        power = 40.0f;
    } else {
        angle = 0.0f;
        power = 0.0f;
    }
    if (power < 40.0f) {
        angle = work->angle;
    } else {
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_MOVED, 1);
        work->moved = 1;
        work->angle = angle;
    }
    if (--work->rumbleTimer == 0) {
        omVibrate(work->playerNo, 2, 3, 10);
        work->rumbleTimer = 10;
    }
    moveZ = 0.0f;
    moveX = 0.0f;
    if (work->moved != 0) {
        moveX = sindf(angle) * crazyCutters_CutSpeed;
        moveZ = cosdf(angle) * crazyCutters_CutSpeed;
    }
    work->pos.x = moveX + work->pos.x;
    work->pos.z = moveZ + work->pos.z;
    pos.x = crazyCutters_PaperPosX[slot] + work->pos.x;
    pos.y = work->pos.y;
    pos.z = crazyCutters_PaperPosZ[slot] + work->pos.z;
    Hu3DCam3DToScreen(0, &pos, &from);
    if (work->pos.x > 550.0f || work->pos.x < 0.0f) {
        work->pos.x -= moveX;
    }
    if (work->pos.z > 490.0f || work->pos.z < 25.0f) {
        work->pos.z -= moveZ;
    }
}

/* returns whether a player was at a place a short time ago */
s32 crazyCutters_PointVisitedCheck(CutterWork *work, s16 *point, s32 mode) {
    s32 num;
    s32 i;

    crazyCutters_IsVisited = 0;
    if (gPlayers[work->playerNo].flags & PLAYER_IS_CPU) {
        num = 20;
    } else {
        num = 10;
        if (mode != 0) {
            num = 60;
        }
    }
    for (i = 1; i < num; i++) {
        if (point[0] == work->trailX[i] && point[1] == work->trailY[i]) {
            crazyCutters_IsVisited = 1;
            break;
        }
    }
    return crazyCutters_IsVisited;
}

/* returns whether a player has not moved for 10 frames */
s32 crazyCutters_PlayerStuckCheck(CutterWork *work, s16 *point) {
    s32 i;

    crazyCutters_IsStuck = 0;
    for (i = 0; i < RECENT_NUM; i++) {
        if (point[0] != work->recentX[i] || point[1] != work->recentY[i]) {
            break;
        }
    }
    if (i == RECENT_NUM) {
        crazyCutters_IsStuck = 1;
    }
    return crazyCutters_IsStuck;
}

/* notes the place of a player */
void crazyCutters_PointAdd(CutterWork *work, s16 *point) {
    s32 found;
    s32 i;

    if (work->trailX[0] != point[0] || work->trailY[0] != point[1]) {
        for (i = 1; i < TRAIL_NUM; i++) {
            work->trailX[TRAIL_NUM - i] = work->trailX[TRAIL_NUM - 1 - i];
            work->trailY[TRAIL_NUM - i] = work->trailY[TRAIL_NUM - 1 - i];
        }
        work->trailX[0] = point[0];
        work->trailY[0] = point[1];
    }
    found = 0;
    if (work->cutNum < 30) {
        for (i = 0; i < 30; i++) {
            if (work->cutX[i] == point[0] && work->cutY[i] == point[1]) {
                found++;
                break;
            }
        }
        if (found == 0) {
            work->cutX[work->cutNum] = point[0];
            work->cutY[work->cutNum] = point[1];
            work->cutNum++;
        }
    }
    for (i = 1; i < RECENT_NUM; i++) {
        work->recentX[RECENT_NUM - i] = work->recentX[RECENT_NUM - 1 - i];
        work->recentY[RECENT_NUM - i] = work->recentY[RECENT_NUM - 1 - i];
    }
    work->recentX[0] = point[0];
    work->recentY[0] = point[1];
}

/* a player after the cutting: waits, is glad or sad */
void crazyCutters_PlayerWait(omObjData *obj) {
    s32 innerFiles[3] = { 12, 13, 14 };
    s32 outerFiles[3] = { 15, 16, 17 };
    CutterWork *work = obj->data;
    s32 slot = crazyCutters_PaperNoGet(work->playerNo);
    f32 time;
    s32 i;

    if (crazyCutters_IsCoaster == 0 && crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_LOSE) != 0) {
        Hu3DMotionCopy(obj->model[0], obj->motion[2]);
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_REACT, 1);
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_LOSE, 0);
        CharVoicePlayEx(crazyCutters_LoseVoice[work->playerNo], -1, 122, work->playerNo);
    }
    if (crazyCutters_IsCoaster == 0 && crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_WIN) != 0) {
        for (i = 0; i < PLAYER_NUM; i++) {
            // The answer is not used.
            crazyCutters_PlayerFlagGet(i, CUTTER_FLY);
        }
        Hu3DMotionCopy(obj->model[0], obj->motion[3]);
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_REACT, 1);
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_WIN, 0);
        if (crazyCutters_IsEndMusicOn == 0) {
            crazyCutters_ScoreCreate();
            crazyCutters_IsEndMusicOn++;
        }
    }
    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_POP) != 0) {
        crazyCutters_RingCreate(obj, outerFiles[crazyCutters_Picture], innerFiles[crazyCutters_Picture], work->playerNo);
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_POP, 0);
    }
    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_POPPED) != 0 && crazyCutters_Shake < SHAKE_STRONG) {
        crazyCutters_Shake = SHAKE_STRONG;
        crazyCutters_ShakeTimer = 30;
    }
    if (crazyCutters_Shake == SHAKE_WEAK || crazyCutters_Shake == SHAKE_STRONG) {
        if (--work->rumbleTimer == 0) {
            omVibrate(work->playerNo, 10, 0, 10);
            work->rumbleTimer = 5;
        }
        if (crazyCutters_ShakeTimer & 1) {
            omSetTra(obj, crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y,
                crazyCutters_PaperPosZ[slot] + work->pos.z + work->offsetZ + -4.0f + crazyCutters_Shake * 5.0f);
        } else {
            omSetTra(obj, crazyCutters_PaperPosX[slot] + work->pos.x, work->pos.y,
                crazyCutters_PaperPosZ[slot] + work->pos.z + work->offsetZ + -4.0f);
        }
    }
    if (crazyCutters_Shake == SHAKE_OVER && crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_POPPED) != 0) {
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_POPPED, 0);
        crazyCutters_PieceStartSet(work);
    }
    time = Hu3DMotionTimeGet(obj->model[0]);
    if (Hu3DModelMotionMaxTimeGet(obj->model[0]) <= time && crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_REACT) != 0) {
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_REACT, 0);
        crazyCutters_PlayerFlagSet(work->playerNo, CUTTER_LEFT, 1);
        omDelObj(obj);
    }
}

// Sets up the first player.
void crazyCutters_Player1Init(omObjData *obj) {
    crazyCutters_PlayerInit(obj, 0);
}

// Sets up the second player.
void crazyCutters_Player2Init(omObjData *obj) {
    crazyCutters_PlayerInit(obj, 1);
}

// Sets up the third player.
void crazyCutters_Player3Init(omObjData *obj) {
    crazyCutters_PlayerInit(obj, 2);
}

// Sets up the fourth player.
void crazyCutters_Player4Init(omObjData *obj) {
    crazyCutters_PlayerInit(obj, 3);
}

/* the direction that a computer player cuts in */
f32 crazyCutters_ComDirGet(CutterWork *work) {
    Vec pos;
    s16 point[2];
    s16 next[2];
    s32 slot = crazyCutters_PaperNoGet(work->playerNo);

    pos.x = crazyCutters_PaperPosX[slot] + work->pos.x - 8.0f;
    pos.y = work->pos.y + 10.0f;
    pos.z = crazyCutters_PaperPosZ[slot] + work->pos.z - 8.0f;
    crazyCutters_PaperPointGet(&pos, point, slot);
    if (point[0] == work->pathX[work->pathNo] && point[1] == work->pathY[work->pathNo]) {
        work->pathNo++;
        if (work->pathX[work->pathNo] == PATH_LOOP) {
            work->pathNo = 0;
        }
    }
    next[0] = work->pathX[work->pathNo];
    next[1] = work->pathY[work->pathNo];
    crazyCutters_ComDir = crazyCutters_PointAngleGet(point, next, GET_ANGLE);
    return crazyCutters_ComDir;
}

/* leaves when the game is stopped */
void crazyCutters_StopCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 20);
        HuAudFXStop(crazyCutters_CutSound);
        HuAudSeqFadeOut(40);
        obj->func = crazyCutters_ExitWait;
    }
}

// Leaves the minigame after the picture is dark.
void crazyCutters_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

/* the point of the paper under a place */
void crazyCutters_PaperPointGet(Vec *pos, s16 *point, s32 slot) {
    Vec2f screen;

    Hu3DCam3DToScreen(0, pos, &screen);
    point[0] = screen.x;
    point[1] = screen.y;
    if (slot % 2 != 0) {
        point[0] -= 160;
    }
    if (slot / 2 != 0) {
        point[1] -= 120;
    }
    point[0] = (f32)point[0];
    point[1] = (f32)point[1];
}

/* starts the clock: 30 seconds */
void crazyCutters_TimeStart(void) {
    crazyCutters_TimeLeft = 30;
    crazyCutters_SecondTimer = 30;
    GMesCreate(GMES_MES_TIMER, 30, 160, 32);
}

/* counts the time down, and ends the game when all are done */
void crazyCutters_TimeMain(omObjData *obj) {
    s32 num;
    s32 i;

    crazyCutters_SecondTimer--;
    if (crazyCutters_SecondTimer == 0) {
        crazyCutters_SecondTimer = 30;
        crazyCutters_TimeLeft--;
    }
    GMesTimerValueSet(crazyCutters_TimeLeft);
    num = 0;
    for (i = 0; i < PLAYER_NUM; i++) {
        num += crazyCutters_PlayerFlagGet(i, CUTTER_DONE) | crazyCutters_PlayerFlagGet(i, CUTTER_STUCK);
    }
    if (crazyCutters_TimeLeft == 0 || num == PLAYER_NUM) {
        GMesTimerEnd();
        HuAudFXStop(crazyCutters_CutSound);
        obj->func = crazyCutters_ScoreCount;
    }
}

/* notes from where the piece of the best player flies away */
void crazyCutters_PieceStartSet(CutterWork *work) {
    s32 slot = crazyCutters_PaperNoGet(work->playerNo);

    crazyCutters_PieceState[work->playerNo] = 1;
    crazyCutters_PieceStartX[work->playerNo] = crazyCutters_PaperPosX[slot] + work->pos.x;
    crazyCutters_PieceStartY[work->playerNo] = work->pos.y;
    crazyCutters_PieceStartZ[work->playerNo] = crazyCutters_PaperPosZ[slot] + work->pos.z + -4.0f;
    crazyCutters_PieceSound = HuAudFXPlay(0x25E);
}

/* makes the picture that is cut out */
void crazyCutters_PieceCreate(omObjData *parent, s32 playerNo) {
    f32 posX[4] = { -400.0f, 400.0f, -400.0f, 400.0f };
    f32 posZ[4] = { -250.0f, -250.0f, 350.0f, 350.0f };
    f32 scaleX[3] = { 4.2f, 4.5f, 4.0f };
    f32 scaleY[3] = { 4.2f, 4.5f, 4.0f };
    f32 scaleZ[3] = { 4.2f, 4.5f, 4.0f };
    f32 offsetZ[3] = { -30.0f, 0.0f, -100.0f };
    s32 files[3] = { 0x330015, 0x330016, 0x330017 };
    CutterPiece *piece;
    omObjData *obj;
    s32 slot;
    s32 i;

    obj = omAddObj(12, 5, 2, -1, crazyCutters_PieceMain);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->data = HuMemAllocTag(sizeof(CutterPiece), OM_OBJ_TAG);
    for (i = 0; i < 4; i++) {
        obj->work[i] = 0;
    }
    slot = crazyCutters_PaperNoGet(playerNo);
    piece = obj->data;
    piece->pos.x = posX[slot];
    piece->pos.y = 0.0f;
    piece->pos.z = posZ[slot] + offsetZ[crazyCutters_Picture];
    piece->rot.x = 270.0f;
    piece->rot.y = 0.0f;
    piece->rot.z = 0.0f;
    piece->scale.x = scaleX[crazyCutters_Picture];
    piece->scale.y = scaleY[crazyCutters_Picture];
    piece->scale.z = scaleZ[crazyCutters_Picture];
    piece->playerNo = playerNo;
    piece->unk28 = 60;
    piece->velY = 200.0f;
    piece->mode = PIECE_RISE;
    piece->timer = 0;
    piece->alpha = 255;
    piece->unk44 = 0.0f;
    crazyCutters_PieceState[playerNo] = 0;
    if (crazyCutters_PieceFile != files[crazyCutters_Picture]) {
        obj->model[0] = ModelRead3(files[crazyCutters_Picture], 0x68D);
        crazyCutters_PieceModel = obj->model[0];
        crazyCutters_Effects[piece->playerNo].modelId = ModelRead3(0x33001D, 0x68D);
        crazyCutters_EffectModel = crazyCutters_Effects[piece->playerNo].modelId;
        crazyCutters_PieceFile = files[crazyCutters_Picture];
    } else {
        obj->model[0] = Hu3DModelLink(crazyCutters_PieceModel);
        crazyCutters_Effects[piece->playerNo].modelId = Hu3DModelLink(crazyCutters_EffectModel);
    }
    Hu3DModelColorChangeInit(obj->model[0]);
    omSetTra(obj, piece->pos.x, piece->pos.y, piece->pos.z);
    omSetRot(obj, piece->rot.x, piece->rot.y, piece->rot.z);
    omSetSca(obj, piece->scale.x, piece->scale.y, piece->scale.z);
    HmfModelObjAttrSet(crazyCutters_Effects[piece->playerNo].modelId, 0x22000, 0x20000);
    Hu3DModelRemakeStatic(crazyCutters_Effects[piece->playerNo].modelId);
    Hu3DModelVtxBufferCopy(crazyCutters_Effects[piece->playerNo].modelId);
    Hu3DModelPosSet(crazyCutters_Effects[piece->playerNo].modelId, piece->pos.x, piece->pos.y + 500.0f, piece->pos.z);
    Hu3DModelRotSet(crazyCutters_Effects[piece->playerNo].modelId, 270.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(crazyCutters_Effects[piece->playerNo].modelId, 5.0f, 5.0f, 5.0f);
    crazyCutters_Effects[piece->playerNo].speed = 0.1f;
    crazyCutters_Effects[piece->playerNo].scale = 2.0f;
}

/* the picture that is cut out flies up and falls */
void crazyCutters_PieceMain(omObjData *obj) {
    Vec from;
    Vec to;
    s16 fromPoint[2];
    s16 toPoint[2];
    s32 files[3] = { 18, 19, 20 };
    CutterPiece *piece = obj->data;

    if (crazyCutters_PieceState[piece->playerNo] != 0) {
        if (omPauseChk() + omAllPauseF != 0) {
            Hu3DModelExplodeSet(crazyCutters_Effects[piece->playerNo].modelId, crazyCutters_Effects[piece->playerNo].speed,
                crazyCutters_Effects[piece->playerNo].scale, 1);
            return;
        }
        Hu3DModelTPLvlSet(obj->model[0], piece->alpha);
        piece->unk44 += 0.1f;
        piece->alpha -= 4;
        piece->timer++;
        if (piece->alpha < 0) {
            piece->alpha = 0;
        }
        switch (piece->mode) {
        case PIECE_RISE:
            if (crazyCutters_PieceState[piece->playerNo] == piece->playerNo * 2 + 2) {
                crazyCutters_PictureCut(files[crazyCutters_Picture], piece->playerNo);
            }
            crazyCutters_PieceState[piece->playerNo]++;
            omSetTra(obj, piece->pos.x, piece->pos.y, piece->pos.z);
            omSetRot(obj, piece->rot.x, piece->rot.y, piece->rot.z);
            Hu3DModelAttrChange(crazyCutters_Effects[piece->playerNo].modelId, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            piece->pos.y += piece->velY;
            piece->velY += -2.0f;
            if (piece->velY <= 0.0f) {
                piece->mode = PIECE_FALL;
                fromPoint[0] = crazyCutters_PieceStartX[piece->playerNo];
                fromPoint[1] = crazyCutters_PieceStartZ[piece->playerNo];
                toPoint[0] = piece->pos.x;
                toPoint[1] = piece->pos.z;
                piece->dist = crazyCutters_PointAngleGet(fromPoint, toPoint, GET_DISTANCE);
                from.x = crazyCutters_PieceStartX[piece->playerNo];
                from.y = crazyCutters_PieceStartY[piece->playerNo];
                from.z = crazyCutters_PieceStartZ[piece->playerNo];
                to.x = piece->pos.x;
                to.y = piece->pos.y;
                to.z = piece->pos.z;
                piece->angle = crazyCutters_PosAngleGet(&from, &to, GET_ANGLE);
                from.y = to.y;
                piece->dist = crazyCutters_PosAngleGet(&from, &to, GET_DISTANCE);
                Hu3DModelKill(crazyCutters_Effects[piece->playerNo].modelId);
            }
            Hu3DModelExplodeSet(crazyCutters_Effects[piece->playerNo].modelId, crazyCutters_Effects[piece->playerNo].speed,
                crazyCutters_Effects[piece->playerNo].scale, 1);
            if (crazyCutters_Effects[piece->playerNo].speed < 1.0f) {
                crazyCutters_Effects[piece->playerNo].speed += 0.02f;
            }
            crazyCutters_Effects[piece->playerNo].scale += 0.4f;
            break;
        case PIECE_FALL:
            omSetTra(obj, piece->pos.x, piece->pos.y, piece->pos.z);
            piece->pos.y += piece->velY;
            piece->velY += -2.0f;
            if (piece->pos.y < 0.0f) {
                Hu3DModelKill(obj->model[0]);
                piece->mode = PIECE_GONE;
                crazyCutters_PlayerFlagSet(piece->playerNo, CUTTER_FLY, 0);
                omDelObj(obj);
            }
            break;
        }
        if (piece->velY <= 0.0f) {
            piece->mode = PIECE_FALL;
            fromPoint[0] = crazyCutters_PieceStartX[piece->playerNo];
            fromPoint[1] = crazyCutters_PieceStartZ[piece->playerNo];
            toPoint[0] = piece->pos.x;
            toPoint[1] = piece->pos.z;
            piece->dist = crazyCutters_PointAngleGet(fromPoint, toPoint, GET_DISTANCE);
            from.x = crazyCutters_PieceStartX[piece->playerNo];
            from.y = crazyCutters_PieceStartY[piece->playerNo];
            from.z = crazyCutters_PieceStartZ[piece->playerNo];
            to.x = piece->pos.x;
            to.y = piece->pos.y;
            to.z = piece->pos.z;
            piece->angle = crazyCutters_PosAngleGet(&from, &to, GET_ANGLE);
            from.y = to.y;
            piece->dist = crazyCutters_PosAngleGet(&from, &to, GET_DISTANCE);
        }
    }
}

/* counts the points on the line of a paper */
s32 crazyCutters_LinePointCount(s32 slot) {
    s32 files[3] = { 9, 10, 11 };
    s8 anim = espFileLoad(files[crazyCutters_Picture] | 0x330000);
    s8 group = SprCreate(1, 0);
    s32 x;
    s32 y;

    HuSprAlphaSet(group, 0, 255);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    SprAnimSet(group, 0, anim, 0);
    crazyCutters_LineMask[slot] = crazyCutters_MaskCreate(group, 0, &crazyCutters_LineWidth, &crazyCutters_LineHeight);
    crazyCutters_LinePointNum = 0;
    for (y = 0; y < crazyCutters_LineHeight; y++) {
        for (x = 0; x < crazyCutters_LineWidth; x++) {
            if (*(crazyCutters_LineMask[slot] + y * crazyCutters_LineWidth + x) != 0) {
                crazyCutters_LinePointNum++;
            }
        }
    }
    SprKill(group);
    return crazyCutters_LinePointNum;
}

/* works out the scores */
void crazyCutters_ScoreCount(omObjData *obj) {
    s32 i;
    s32 bits;
    s32 total;
    f32 rate;
    f32 score;
    f32 bonus;
    f32 half;
    f32 percent;

    GMesCreate(GMES_MES_FINISH_A);
    HuAudSeqFadeOut(45);
    crazyCutters_IsPlaying = 0;
    for (i = 0; i < PLAYER_NUM; i++) {
        // The bits are counted down, but nothing is done with them.
        for (bits = crazyCutters_PathDone[i]; bits != 0; bits >>= 1) {
        }
        total = crazyCutters_HitNum[i] + crazyCutters_MissNum[i];
        rate = total / 500.0f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        if (total != 0) {
            percent = 100.0f;
            half = 0.5f;
            score = crazyCutters_HitNum[i] * rate * percent / total + half;
        } else {
            score = 0.0f;
        }
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            if (score < 95.0f) {
                bonus = score;
                if (bonus < 80.0f) {
                    bonus = 80.0f;
                }
                bonus = (95.0f - bonus) / 150.0f + 1.0f;
                score *= bonus;
            }
        } else {
            bonus = 0.95f;
            score *= bonus;
        }
        if (score > 100.0f) {
            score = 100.0f;
        }
        if (score < 0.0f) {
            score = 0.0f;
        }
        crazyCutters_Scores[i] = score;
        if (crazyCutters_PlayerFlagGet(i, CUTTER_DONE) == 0 || crazyCutters_PlayerFlagGet(i, CUTTER_PASSED_MIDDLE) == 0) {
            crazyCutters_Scores[i] = 0;
        }
    }
    obj->func = crazyCutters_ScoreStart;
}

/* shows the scores after the text "finish" */
void crazyCutters_ScoreStart(omObjData *obj) {
    if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
        if (crazyCutters_IsEndMusicOn == 0) {
            crazyCutters_ScoreCreate();
            crazyCutters_IsEndMusicOn++;
        }
        obj->func = crazyCutters_ShakeTimeMain;
    }
}

/* the time that the papers shake */
void crazyCutters_ShakeTimeMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++) {
        // The answer is not used.
        crazyCutters_PlayerFlagGet(i, CUTTER_LEFT);
    }
    if (crazyCutters_Shake == SHAKE_WEAK || crazyCutters_Shake == SHAKE_STRONG) {
        if (--crazyCutters_ShakeTimer == 0 && crazyCutters_Shake == SHAKE_STRONG) {
            crazyCutters_Shake = SHAKE_OVER;
        }
    }
}

/* fades out */
void crazyCutters_FadeOutStart(omObjData *obj) {
    if (GMesBusyCheck() == 0) {
        InitFadeOut(0, 20);
        obj->func = crazyCutters_GameExit;
    }
}

/* gives the places to the players and leaves */
void crazyCutters_GameExit(omObjData *obj) {
    s32 placed[PLAYER_NUM];
    s32 best;
    s32 max;
    s32 place;
    s32 i;

    if (WipeStatGet() == 0) {
        for (i = 0; i < PLAYER_NUM; i++) {
            placed[i] = 0;
        }
        for (place = 0; place < PLAYER_NUM;) {
            best = 0;
            max = -1;
            for (i = 0; i < PLAYER_NUM; i++) {
                if (placed[i] == 0 && max < crazyCutters_Scores[i]) {
                    max = crazyCutters_Scores[i];
                    best = i;
                }
            }
            if (max == 0) {
                place = 3;
            }
            gPlayers[best].coins_mg_bonus = place;
            placed[best] = 1;
            for (i = 0; i < PLAYER_NUM; i++) {
                if (placed[i] == 0 && crazyCutters_Scores[i] == max) {
                    gPlayers[i].coins_mg_bonus = place;
                    placed[i] = 1;
                }
            }
            place = 0;
            for (i = 0; i < PLAYER_NUM; i++) {
                if (placed[i] == 1) {
                    place++;
                }
            }
        }
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
        omDelObj(obj);
    }
}

/* returns whether a flag of a player is set */
s32 crazyCutters_PlayerFlagGet(s32 playerNo, s32 flag) {
    return (crazyCutters_PlayerFlags[playerNo] & flag) != 0;
}

/* sets or clears a flag of a player */
void crazyCutters_PlayerFlagSet(s32 playerNo, s32 flag, s32 on) {
    if (on) {
        crazyCutters_PlayerFlags[playerNo] |= flag;
    } else {
        crazyCutters_PlayerFlags[playerNo] &= ~flag;
    }
}

/* arc tangent, in radians */
f32 crazyCutters_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (region > 0) {
        return 1.5707963267948966 - x / (t + 1.0f);
    }
    if (region < 0) {
        return -1.5707963267948966 - x / (t + 1.0f);
    }
    return x / (t + 1.0f);
}

/* the direction or the distance from one point to another */
f32 crazyCutters_PointAngleGet(s16 *from, s16 *to, s32 mode) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from[0];
    a.y = 0.0f;
    a.z = from[1];
    b.x = to[0];
    b.y = 0.0f;
    b.z = to[1];
    d.x = b.x - a.x;
    d.y = a.y;
    d.z = b.z - a.z;
    len = sqrtf(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        yaw = crazyCutters_Atan(d.x / d.z) * 57.29577951308232;
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = crazyCutters_Atan(d.y / len) * 57.29577951308232;
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    if (mode == GET_ANGLE) {
        crazyCutters_PointAngleResult = yaw;
    } else {
        crazyCutters_PointAngleResult = len;
    }
    return crazyCutters_PointAngleResult;
}

/* the same for two places */
f32 crazyCutters_PosAngleGet(Vec *from, Vec *to, s32 mode) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = sqrtf(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        yaw = crazyCutters_Atan(d.x / d.z) * 57.29577951308232;
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = crazyCutters_Atan(d.y / len) * 57.29577951308232;
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    if (mode == GET_ANGLE) {
        crazyCutters_PosAngleResult = yaw;
    } else {
        crazyCutters_PosAngleResult = len;
    }
    return crazyCutters_PosAngleResult;
}

/* cuts the picture out of a paper */
void crazyCutters_PictureCut(s32 file, s32 playerNo) {
    s32 x;
    s32 y;
    s32 px;
    s32 py;

    crazyCutters_OuterShapeLoad(file);
    // The files 9 to 11 are never given here.
    if (file != 9 && file != 10 && file != 11) {
        crazyCutters_MaskErase(crazyCutters_SpriteGroupGet(crazyCutters_PaperSprite[playerNo]), 0, 0, 0, crazyCutters_OuterWidth, crazyCutters_OuterHeight, crazyCutters_OuterMask);
    } else {
        for (y = 0; y < 120; y++) {
            for (x = 0; x < 160; x++) {
                px = (f32)x;
                py = (f32)y;
                if (*(crazyCutters_OuterMask + py * crazyCutters_OuterWidth + px) != 0) {
                    crazyCutters_MaskErase(crazyCutters_SpriteGroupGet(crazyCutters_PaperSprite[playerNo]), 0, x, y, 1, 1, crazyCutters_PixelMask);
                }
            }
        }
    }
}

/* loads the shape that is cut out */
void crazyCutters_OuterShapeLoad(s32 file) {
    s8 group;
    s8 anim;

    if (file != crazyCutters_OuterFile) {
        crazyCutters_OuterFile = file;
        anim = espFileLoad(file | 0x330000);
        group = SprCreate(1, 0);
        HuSprAlphaSet(group, 0, 255);
        SprAttrReset(group, 0, 0xFFFF);
        SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprScaleSet(group, 0, 1.0f, 1.0f);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        SprAnimSet(group, 0, anim, 0);
        crazyCutters_OuterMask = crazyCutters_MaskCreate(group, 0, &crazyCutters_OuterWidth, &crazyCutters_OuterHeight);
        SprKill(group);
    }
}

/* loads the shape of the inner part */
void crazyCutters_InnerShapeLoad(s32 file) {
    s8 group;
    s8 anim;

    if (file != crazyCutters_InnerFile) {
        crazyCutters_InnerFile = file;
        anim = espFileLoad(file | 0x330000);
        group = SprCreate(1, 0);
        HuSprAlphaSet(group, 0, 255);
        SprAttrReset(group, 0, 0xFFFF);
        SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprScaleSet(group, 0, 1.0f, 1.0f);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        SprAnimSet(group, 0, anim, 0);
        crazyCutters_InnerMask = crazyCutters_MaskCreate(group, 0, &crazyCutters_InnerWidth, &crazyCutters_InnerHeight);
        SprKill(group);
    }
}

/* cuts the picture out with two rings: one grows, the other shrinks */
void crazyCutters_RingCreate(omObjData *parent, s32 outerFile, s32 innerFile, s32 playerNo) {
    omObjData *obj;
    omObjData *inner;
    CutterRing *ring;
    CutterRing *innerRing;

    crazyCutters_OuterShapeLoad(outerFile);
    obj = omAddObj(13, 0, 0, -1, crazyCutters_RingMain);
    ring = obj->data = HuMemAllocTag(sizeof(CutterRing), OM_OBJ_TAG);
    ring->radius = 0.0f;
    ring->step = 1.0f;
    ring->goal = 80.0f;
    ring->mask = crazyCutters_OuterMask;
    ring->width = crazyCutters_OuterWidth;
    ring->playerNo = playerNo;
    crazyCutters_InnerShapeLoad(innerFile);
    inner = omAddObj(13, 0, 0, -1, crazyCutters_RingMain);
    innerRing = inner->data = HuMemAllocTag(sizeof(CutterRing), OM_OBJ_TAG);
    innerRing->radius = 80.0f;
    innerRing->step = -1.0f;
    innerRing->goal = 0.0f;
    innerRing->mask = crazyCutters_InnerMask;
    innerRing->width = crazyCutters_InnerWidth;
    innerRing->playerNo = playerNo;
    innerRing->timer = 0;
    crazyCutters_RingSound = -1;
}

/* one step of a ring */
void crazyCutters_RingMain(omObjData *obj) {
    CutterRing *ring = obj->data;
    f32 angle;
    f32 posX;
    f32 posY;
    s32 x;
    s32 y;

    for (angle = 0.0f; angle <= 360.0f; angle += 1.0f) {
        posX = sindf(angle) * ring->radius;
        posY = cosdf(angle) * ring->radius;
        x = posX + 80.0f;
        y = posY + 68.0f;
        if (x >= 0 && x < 160 && y >= 0 && y < 120) {
            if (*(ring->mask + y * ring->width + x) != 0) {
                if (crazyCutters_MaskErase(crazyCutters_SpriteGroupGet(crazyCutters_PaperSprite[ring->playerNo]), 0, x, y, 1, 1, crazyCutters_PixelMask) != 0
                    && crazyCutters_RingSound == -1) {
                    crazyCutters_RingSound = HuAudFXPlay(0x25D);
                }
            }
        }
    }
    ring->radius += ring->step;
    if (ring->radius == ring->goal) {
        crazyCutters_PlayerFlagSet(ring->playerNo, CUTTER_POPPED, 1);
        omDelObj(obj);
    }
    ring->timer++;
}

/* returns whether a player is on the line */
s32 crazyCutters_LineCheck(CutterWork *work) {
    Vec pos;
    s16 point[2];
    s32 slot;
    s32 px;
    s32 py;
    f32 dist;
    f32 x;
    f32 z;

    if (crazyCutters_PlayerFlagGet(work->playerNo, CUTTER_MOVED) == 0) {
        return 0;
    }
    crazyCutters_IsOnLine = 0;
    dist = 0.0f;
    slot = crazyCutters_PaperNoGet(work->playerNo);
    for (; dist <= crazyCutters_CutSpeed; dist += 0.5f) {
        x = dist * sindf(work->angle);
        z = dist * cosdf(work->angle);
        x += work->prevX;
        z += work->prevZ;
        pos.x = x + crazyCutters_PaperPosX[slot] - 8.0f;
        pos.y = work->pos.y + 10.0f;
        pos.z = z + crazyCutters_PaperPosZ[slot] - 8.0f;
        crazyCutters_PaperPointGet(&pos, point, slot);
        px = point[0];
        py = point[1];
        if (*(crazyCutters_LineMask[slot] + py * crazyCutters_LineWidth + px) != 0) {
            crazyCutters_IsOnLine = 1;
            break;
        }
    }
    return crazyCutters_IsOnLine;
}

/* the sprite group of a sprite */
s16 crazyCutters_SpriteGroupGet(s32 spriteId) {
    EspData *sprite = &espData[spriteId];

    crazyCutters_SpriteGroup = sprite->sprGrp;
    return crazyCutters_SpriteGroup;
}

/* starts to show the scores */
void crazyCutters_ScoreCreate(void) {
    omObjData *obj = omAddObj(12, 0, 0, -1, crazyCutters_ScoreMain);
    s32 *timer = HuMemAllocTag(sizeof(s32), OM_OBJ_TAG);

    obj->data = timer;
    *timer = 90;
}

/* shows the scores, first with random numbers, and picks the best players */
void crazyCutters_ScoreMain(omObjData *obj) {
    s32 *timer = obj->data;
    s16 max;
    s16 score;
    s32 i;

    if (--*timer == 88) {
        crazyCutters_CountSound = HuAudFXPlay(0x260);
    }
    if (*timer == 60) {
        HuAudFXStop(crazyCutters_CountSound);
        HuAudFXPlay(0x261);
    }
    if (*timer > 60) {
        score = rand8() * 101 >> 8;
        for (i = 0; i < PLAYER_NUM; i++) {
            crazyCutters_ScoreSet(crazyCutters_ScoreNo[i], score);
        }
    } else if (*timer < 10) {
        for (i = 0; i < PLAYER_NUM; i++) {
            crazyCutters_ScoreShrink(crazyCutters_ScoreNo[i], *timer);
        }
    } else if (*timer > 0) {
        for (i = 0; i < PLAYER_NUM; i++) {
            crazyCutters_ScoreSet(crazyCutters_ScoreNo[i], crazyCutters_Scores[i]);
        }
    }
    if (*timer == 0) {
        max = 1;
        crazyCutters_WinnerNum = 0;
        for (i = 0; i < PLAYER_NUM; i++) {
            if (crazyCutters_Scores[i] >= max) {
                max = crazyCutters_Scores[i];
            }
        }
        for (i = 0; i < PLAYER_NUM; i++) {
            if (crazyCutters_Scores[i] == max) {
                crazyCutters_PlayerFlagSet(i, CUTTER_POP, 1);
                crazyCutters_PlayerFlagSet(i, CUTTER_FLY, 1);
                crazyCutters_PlayerFlagSet(i, CUTTER_BEST, 1);
                crazyCutters_WinnerNum++;
            } else {
                // this flag is never set, so clearing it does nothing
                crazyCutters_PlayerFlagSet(i, 0x4000, 0);
            }
        }
        if (crazyCutters_WinnerNum == 0) {
            omAddObj(12, 0, 0, -1, crazyCutters_ResultWait);
        } else if (crazyCutters_Shake <= SHAKE_NONE) {
            crazyCutters_Shake = SHAKE_WEAK;
            crazyCutters_ShakeTimer = 30;
            crazyCutters_ShakeSound = HuAudFXPlay(0x25C);
            for (i = 0; i < PLAYER_NUM; i++) {
                ((CutterWork *)crazyCutters_PlayerObjs[i]->data)->rumbleTimer = 1;
            }
        }
        omDelObj(obj);
    }
}

/* not used */
s32 crazyCutters_PointCheck(s16 group, s16 member, s32 x, s32 y) {
    return crazyCutters_MaskCount(group, 0, x + 3, y, 3, 3, crazyCutters_CutMask) + crazyCutters_MaskCount(group, 0, x - 3, y, 3, 3, crazyCutters_CutMask)
        + crazyCutters_MaskCount(group, 0, x, y + 3, 3, 3, crazyCutters_CutMask) + crazyCutters_MaskCount(group, 0, x, y - 3, 3, 3, crazyCutters_CutMask) >= 18;
}

/* loads the digits */
void crazyCutters_DigitsLoad(void) {
    void *data;

    data = DataRead(0x3A);
    crazyCutters_DigitAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x10017);
    crazyCutters_PointAnim = SprAnimRead(data);
    DataClose(data);
    crazyCutters_ScoreNum = 0;
}

/* makes the display of a score */
s16 crazyCutters_ScoreInit(s16 x, s16 y) {
    s16 group;
    s16 i;
    s16 spriteX;

    crazyCutters_ScoreSprite[crazyCutters_ScoreNum] = SprCreate(4, 5);
    group = crazyCutters_ScoreSprite[crazyCutters_ScoreNum];
    SprAnimSet(group, 0, crazyCutters_DigitAnim, 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, x - 16, y);
    spriteX = 24;
    for (i = 1; i < 3; i++) {
        SprAnimSet(group, i, crazyCutters_DigitAnim, 0);
        SprPosSet(group, i, spriteX, 0.0f);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        spriteX += 24;
    }
    SprAnimSet(group, i, crazyCutters_PointAnim, 0);
    SprPosSet(group, i, spriteX - 4, 6.0f);
    SprAttrReset(group, i, 0xFFFF);
    SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 1, 0);
    HuSprParentSet(group, 2, 0);
    HuSprParentSet(group, 3, 0);
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
    crazyCutters_ScoreNum++;
    return group;
}

/* hides a score */
void crazyCutters_ScoreHide(s16 group) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    }
}

/* sets the number of a score */
void crazyCutters_ScoreSet(s16 group, s16 value) {
    s16 shown = 0;
    s16 digit;

    if (value >= 100) {
        SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(group, 0, 1, 0);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        value -= 100;
        shown = 1;
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    }
    if (shown != 0 || (value / 10) != 0) {
        SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
        digit = value / 10;
        HuSprAnmSet(group, 1, digit, 0);
        HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
        value -= digit * 10;
    } else {
        SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
    }
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 2, value, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
}

/* makes a score smaller (time: 10 to 0) */
void crazyCutters_ScoreShrink(s16 group, s16 time) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprScaleSet(group, i, time / 10.0f, time / 10.0f);
    }
}

/* gives the four papers to the players */
void crazyCutters_PaperNoInit(void) {
    s32 order[PLAYER_NUM];
    s32 temp;
    s32 i;
    s32 j;

    for (i = 0; i < PLAYER_NUM; i++) {
        order[i] = gPlayers[i].coins_mg_bonus * 4 + i;
        crazyCutters_PaperNo[i] = i;
    }
    for (i = 0; i < PLAYER_NUM - 1; i++) {
        for (j = i; j < PLAYER_NUM; j++) {
            if (order[i] > order[j]) {
                temp = order[j];
                order[j] = order[i];
                order[i] = temp;
                temp = crazyCutters_PaperNo[j];
                crazyCutters_PaperNo[j] = crazyCutters_PaperNo[i];
                crazyCutters_PaperNo[i] = temp;
            }
        }
    }
}

/* the paper of a player */
s32 crazyCutters_PaperNoGet(s32 playerNo) {
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++) {
        if (playerNo == crazyCutters_PaperNo[i]) {
            break;
        }
    }
    return i;
}
