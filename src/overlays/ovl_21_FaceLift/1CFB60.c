/*
 * Face Lift, everyone for themselves: the whole minigame.
 * The face in the middle is pulled into a shape, and each player pulls the points of the own face with a hand to make
 * the same shape. After 30 seconds the scores show how close each one is.
 * Parts: faces and hands (faceLift_FaceMain), vertices that follow a point, the model face, computer players, lights,
 * sprite effects and the display of the scores.
 */
#include "common.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/careffect.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define PLAYER_NUM 4
#define FACE_MASTER 4
#define FACE_NUM 5
#define PART_MAX 4
#define POINT_MAX 6
#define EFFECT_NUM 20
#define LIGHT_COLOR_NUM 8

typedef enum FaceGameState {
    FACE_STATE_INIT,
    FACE_STATE_READY,
    FACE_STATE_PLAY,
    FACE_STATE_FINISH,
    FACE_STATE_RESULT = 5
} FaceGameState;

/* FaceWork.mode: what a computer player does */
enum { COM_GO_TO_POINT, COM_PULL, COM_WAIT, COM_ALL_DONE };

/* a part of the face that can be pulled */
typedef struct FacePoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ s16 partNo;
    /* 0x0C */ f32 minX;
    /* 0x10 */ f32 maxY;
    /* 0x14 */ f32 maxX;
    /* 0x18 */ f32 minY;
    /* 0x1C */ s16 vtxNum;
    /* 0x20 */ s16 *vtxList;
    /* 0x24 */ f32 radius;
    /* 0x28 */ s16 seId;
} FacePoint; // sizeof 0x2C

typedef struct FaceData {
    /* 0x00 */ u8 partNum;
    /* 0x01 */ u8 pointNum;
    /* 0x04 */ s32 partFile[PART_MAX];
    /* 0x14 */ s32 touchFile[PART_MAX];
    /* 0x24 */ s32 eyeFile[2];
    /* 0x2C */ FacePoint *point;
    /* 0x30 */ Vec2f (*goal)[POINT_MAX];
} FaceData; // sizeof 0x34

typedef struct FaceWork {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ s16 holding;
    /* 0x04 */ s16 pointNo;
    /* 0x06 */ s16 sePlaying;
    /* 0x08 */ s16 returning[POINT_MAX];
    /* 0x14 */ s16 blink;
    /* 0x16 */ s16 seNo;
    /* 0x18 */ Vec cursor;
    /* 0x24 */ Vec point[POINT_MAX];
    /* 0x6C */ char unk6C[0x18];
    /* 0x84 */ s16 order[POINT_MAX];
    /* 0x90 */ s16 mode;
    /* 0x92 */ s16 orderNo;
    /* 0x94 */ s16 wait;
    /* 0x96 */ s16 tries;
    /* 0x98 */ Vec goal[POINT_MAX];
} FaceWork; // sizeof 0xE0

typedef struct FaceLight {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s16 modelId;
    /* 0x16 */ s16 timer;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 fade;
} FaceLight; // sizeof 0x1C

typedef struct FaceVtxPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} FaceVtxPos; // sizeof 6

extern s16 faceLift_Timer;
extern Vec faceLift_ModelPoint[];
extern u16 faceLift_IsLeaving;
extern FaceData faceLift_FaceTable[]; // the faces: points that can be pulled, and three goals for each
extern Vec faceLift_ViewportScale[];
extern Vec faceLift_ViewportTrans[];
extern RectF faceLift_Scissors[];
extern s16 faceLift_ViewOffset[][2];
extern s32 faceLift_HandSpriteFiles[];
extern char *faceLift_Names[];
extern f32 faceLift_ComRange[];
extern s16 faceLift_ScorePos[];
extern s16 faceLift_StartPoint[];
extern Gfx faceLift_DepthClearDl[];
extern Gfx faceLift_BackDl[];
extern u8 faceLift_LightColors[][3];
extern s16 faceLift_BackSprite;
extern s16 faceLift_State;
extern s8 faceLift_FaceNo;
extern s8 faceLift_GoalNo;
extern s16 faceLift_WinnerNum;
extern s16 faceLift_IsWinner[];
extern omObjData *faceLift_PlayerObjs[];
extern omObjData *faceLift_EffectObj;
extern omObjData *faceLift_GameObj;
extern s16 faceLift_ResultTimer;
extern s16 faceLift_ScoreNo[];
extern s16 faceLift_Place[]; // 0 for the best face
extern s16 faceLift_IsCoaster;
extern s16 faceLift_ComLevel[];
extern FacePoint *faceLift_Points;
extern FaceData *faceLift_Face;
extern Vec2f *faceLift_Goal;
extern s16 faceLift_Lights[][POINT_MAX];
extern omObjData *faceLift_WinnerLightObjs[];
extern omObjData *faceLift_ModelLightObj;
extern s16 faceLift_DigitAnim;
extern s16 faceLift_ScoreSprite[];
extern s16 faceLift_ScoreNum;
extern s16 faceLift_PointAnim;
extern Vec faceLift_EyeGoal[];
extern s16 faceLift_PartVtxNum[];
extern u8 *faceLift_PartVtxUsed[];
extern Vec faceLift_PointPos[];
extern FaceVtxPos *faceLift_PartVtxPos[];
extern s16 faceLift_Scores[];

void faceLift_ExitWait(omObjData *obj);
void faceLift_ScoreShow(omObjData *obj);
void faceLift_FaceVtxMove(omObjData *obj, Vec *point0, Vec *point1, Vec *point2, Vec *point3, Vec *point4, Vec *point5);
void faceLift_OvlEntry(void);
void faceLift_FaceMain(omObjData *obj);
void faceLift_ComPlan(FaceWork *work, f32 range);
void faceLift_FaceStep(omObjData *obj);
void faceLift_HandMove(s16 no, FaceWork *work);
void faceLift_ComPadSet(s16 no, FaceWork *work, Vec2f *move, u16 *trigger, u16 *button);
void faceLift_EyesSet(omObjData *obj, f32 x, f32 y, s16 isLight);
void faceLift_FaceLoad(omObjData *obj, s16 no);
void faceLift_ShapeInit(omObjData *obj);
void faceLift_FaceCreate(omObjData *obj);
void faceLift_NameShow(omObjData *obj);
void faceLift_StartShow(omObjData *obj);
void faceLift_PlayMain(omObjData *obj);
void faceLift_FinishShow(omObjData *obj);
void faceLift_FinishWait(omObjData *obj);
void faceLift_ResultWait(omObjData *obj);
void faceLift_CoasterEnd(omObjData *obj);
void faceLift_ModelFaceInit(omObjData *obj);
void faceLift_ModelFaceGrow(omObjData *obj);
void faceLift_ModelFaceWait(omObjData *obj);
void faceLift_ModelFacePull(omObjData *obj);
void faceLift_ModelFaceMain(omObjData *obj);
void faceLift_DepthClearGfxMake(Gfx **gfx, s32, s32);
void faceLift_BackgroundInit(omObjData *obj);
void faceLift_TimeMain(omObjData *obj);
void faceLift_BackgroundDraw(void);
void faceLift_CameraMain(omObjData *obj);
s32 faceLift_ScreenPosCheck(s16 no, Vec *pos);
void faceLift_PointVtxFind(omObjData *obj);
s16 faceLift_FixedVtxFind(s16 modelId, FaceVtxPos *list);
s16 faceLift_PointInTriangle(Vec *a, Vec *b, Vec *c, f32 x, f32 y);
void faceLift_GameExit(omObjData *obj);
omObjData *faceLift_LightCreate(s16 no, u8 isWin);
void faceLift_LightKill(omObjData *obj);
void faceLift_LightInit(omObjData *obj);
void faceLift_LightMain(omObjData *obj);
void faceLift_EffectMain(omObjData *obj);
void faceLift_EffectMoveMain(omObjData *obj);
void faceLift_EffectAdd(s16 no, f32 x, f32 y, f32 z, u16 mode);
s16 faceLift_ScoreGet(void);
void faceLift_DigitsLoad(void);
s16 faceLift_ScoreCreate(s16 x, s16 y);
void faceLift_ScoreHide(s16 group);
void faceLift_ScoreDispOn(s16 group);
void faceLift_ScoreSet(s16 group, s16 value);
void faceLift_ScoreShrink(s16 group, s16 time);
void faceLift_ScorePosSet(s16 group, s16 x, s16 y);

const char faceLift_Name5[] = "\x82\x63\x82\x6A"; // ＤＫ
const char faceLift_Name4[] = "\x82\x76\x82\x60\x82\x71\x82\x68\x82\x6E"; // ＷＡＲＩＯ
const char faceLift_Name3[] = "\x82\x78\x82\x6E\x82\x72\x82\x67\x82\x68"; // ＹＯＳＨＩ
const char faceLift_Name2[] = "\x82\x6F\x82\x64\x82\x60\x82\x62\x82\x67"; // ＰＥＡＣＨ
const char faceLift_Name1[] = "\x82\x6B\x82\x74\x82\x68\x82\x66\x82\x68"; // ＬＵＩＧＩ
const char faceLift_Name0[] = "\x82\x6C\x82\x60\x82\x71\x82\x68\x82\x6E"; // ＭＡＲＩＯ

// Starts the minigame.
void faceLift_OvlEntry(void) {
    omObjData *obj;
    s32 i;

    Hu3DCamInit(5);
    Hu3DAnimInit(1);
    HmfSprInit(70);
    omInitObjMan(101, 0);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, faceLift_CameraMain);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(10000, 0, 0, -1, faceLift_GameExit);
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2200.0f;
    Center.x = Center.y = Center.z = CRot.x;
    for (i = 0; i < FACE_NUM; i++) {
        Hu3DCamSetPerspective(i, 5.0f, 500.0f, 2800.0f);
        CameraViewportSet(i, &faceLift_ViewportScale[i], &faceLift_ViewportTrans[i]);
        CameraScissorSet(i, &faceLift_Scissors[i]);
    }
    faceLift_CameraMain(obj);
    HmfLightMaxSet(4);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightColorSet(4, 0, 0, 120);
    HmfLightColorSet(4, 64, 0, 0);
    faceLift_GameObj = omAddObj(1000, 0, 0, -1, faceLift_ShapeInit);
    obj = omAddObj(2000, 10, 1, -1, faceLift_ModelFaceInit);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj = omAddObj(5000, 0, 0, -1, faceLift_BackgroundInit);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    for (i = 0; i < PLAYER_NUM; i++) {
        faceLift_WinnerLightObjs[i] = NULL;
    }
    faceLift_DigitsLoad();
    for (i = 0; i < PLAYER_NUM; i++) {
        faceLift_ScoreNo[i] = faceLift_ScoreCreate(faceLift_ScorePos[i * 2], faceLift_ScorePos[i * 2 + 1]);
        faceLift_ScoreHide(faceLift_ScoreNo[i]);
    }
    faceLift_IsCoaster = _CheckFlag(FLAG_COASTER);
    GMesPreload("\x82\x60\x82\x61\x82\x62", 0); // "ABC" in full width letters (Shift-JIS)
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ABC" in full width letters (Shift-JIS)
    faceLift_State = FACE_STATE_INIT;
    for (i = 0; i < PLAYER_NUM; i++) {
        faceLift_ComLevel[i] = gPlayers[i].cpu_difficulty;
    }
}

/* the face of a player */
void faceLift_FaceMain(omObjData *obj) {
    FaceWork *work = obj->data = HuMemAllocTag(sizeof(FaceWork), OM_OBJ_TAG);
    s16 no = obj->work[0];
    Vec2f pos;
    s16 i;

    obj->work[2] = 0;
    obj->work[1] = 0;
    faceLift_FaceLoad(obj, no);
    work->sprite = InitEspriteSlot(espFileLoad(faceLift_HandSpriteFiles[gPlayers[no].character]), 0, 1);
    espDispOff(work->sprite);
    work->cursor.x = faceLift_Points[faceLift_StartPoint[faceLift_FaceNo]].x;
    work->cursor.y = faceLift_Points[faceLift_StartPoint[faceLift_FaceNo]].y;
    work->cursor.z = 0.0f;
    Hu3DCam3DToScreen(no, &work->cursor, &pos);
    pos.x = pos.x / 2.0f + faceLift_ViewOffset[no][0];
    pos.y = pos.y / 2.0f + faceLift_ViewOffset[no][1];
    espPosSet(work->sprite, pos.x, pos.y);
    for (i = 0; i < faceLift_Face->pointNum; i++) {
        work->returning[i] = 0;
        work->point[i].x = faceLift_Points[i].x;
        work->point[i].y = faceLift_Points[i].y;
        work->point[i].z = 0.0f;
    }
    work->holding = 0;
    work->pointNo = 0;
    faceLift_ComPlan(work, faceLift_ComRange[faceLift_ComLevel[no]]);
    work->tries = 0;
    obj->func = faceLift_FaceStep;
}

/* decides where a computer player pulls the points to, and in which order */
void faceLift_ComPlan(FaceWork *work, f32 range) {
    s16 i;
    s16 order;
    s32 no;

    work->orderNo = 0;
    work->mode = COM_GO_TO_POINT;
    for (i = 0; i < faceLift_Face->pointNum; i++) {
        work->order[i] = i;
        work->goal[i].x = faceLift_Goal[i].x + (rand8() * range / 256.0f - range / 2.0f);
        work->goal[i].y = faceLift_Goal[i].y + (rand8() * range / 256.0f - range / 2.0f);
        if (work->goal[i].x <= faceLift_Points[i].minX || work->goal[i].x >= faceLift_Points[i].maxX || work->goal[i].y <= faceLift_Points[i].minY || work->goal[i].y >= faceLift_Points[i].maxY) {
            i--;
        }
    }
    for (i = 0; i < 20; i++) {
        no = (rand8() * (faceLift_Face->pointNum - 1)) >> 8;
        order = work->order[no];
        work->order[no] = work->order[no + 1];
        work->order[no + 1] = order;
    }
}

/* one step of the face of a player */
void faceLift_FaceStep(omObjData *obj) {
    s16 no = obj->work[0];
    FaceWork *work = obj->data;
    Vec2f pos;
    f32 dx;
    f32 dy;
    s16 num;
    s16 i;

    faceLift_FaceVtxMove(obj, &work->point[0], &work->point[1], &work->point[2], &work->point[3], &work->point[4], &work->point[5]);
    if (HmfPauseF == 0) {
        if (faceLift_State == FACE_STATE_PLAY) {
            espDispOn(work->sprite);
            faceLift_HandMove(no, work);
        }
        Hu3DCam3DToScreen(no, &work->cursor, &pos);
        pos.x = pos.x / 2.0f + faceLift_ViewOffset[no][0];
        pos.y = pos.y / 2.0f + faceLift_ViewOffset[no][1];
        espPosSet(work->sprite, pos.x, pos.y);
        if (faceLift_State == FACE_STATE_FINISH) {
            if (obj->work[1] == 0 && work->sePlaying != 0) {
                HuAudFXStop(work->seNo);
            }
            if (obj->work[1] == 20) {
                espDispOff(work->sprite);
            }
            if (obj->work[1] < 20) {
                espScaleSet(work->sprite, (20 - obj->work[1]) / 20.0f, (20 - obj->work[1]) / 20.0f);
                obj->work[1]++;
            }
            num = 0;
            for (i = 0; i < faceLift_Face->pointNum; i++) {
                if (work->returning[i] == 1) {
                    num++;
                    dx = faceLift_Points[i].x - work->point[i].x;
                    dy = faceLift_Points[i].y - work->point[i].y;
                    work->point[i].x += dx / 4.0f;
                    work->point[i].y += dy / 4.0f;
                    if (dx * dx + dy * dy < 1.0f) {
                        work->point[i].x = faceLift_Points[i].x;
                        work->point[i].y = faceLift_Points[i].y;
                        work->returning[i] = 0;
                    }
                }
            }
            if (num != 0) {
                faceLift_FaceVtxMove(obj, &work->point[0], &work->point[1], &work->point[2], &work->point[3], &work->point[4], &work->point[5]);
            }
        }
        if (faceLift_WinnerLightObjs[no] != NULL) {
            faceLift_EyesSet(obj, faceLift_EyeGoal[no].x, faceLift_EyeGoal[no].y, 1);
        } else {
            faceLift_EyesSet(obj, work->cursor.x, work->cursor.y, 0);
        }
    }
}

/* moves the hand of a player */
void faceLift_HandMove(s16 no, FaceWork *work) {
    s16 port = gPlayers[no].port;
    s16 pointNo = work->pointNo;
    Vec next;
    Vec2f move;
    u16 trigger;
    u16 button;
    f32 moveX;
    f32 moveY;
    f32 dx;
    f32 dy;
    s16 seNo;
    s16 i;

    if (!(gPlayers[no].flags & PLAYER_IS_CPU)) {
        moveX = HuPadStkX[port] / 10;
        moveY = HuPadStkY[port] / 10;
        trigger = HuPadBtnDown[port];
        button = HuPadBtn[port];
    } else {
        faceLift_ComPadSet(no, work, &move, &trigger, &button);
        moveX = move.x;
        moveY = move.y;
    }
    if (work->holding != 0) {
        if (moveX + work->cursor.x < faceLift_Points[pointNo].minX) {
            moveX = 0.0f;
            work->cursor.x = faceLift_Points[pointNo].minX;
        }
        if (moveX + work->cursor.x > faceLift_Points[pointNo].maxX) {
            moveX = 0.0f;
            work->cursor.x = faceLift_Points[pointNo].maxX;
        }
        if (moveY + work->cursor.y > faceLift_Points[pointNo].maxY) {
            moveY = 0.0f;
            work->cursor.y = faceLift_Points[pointNo].maxY;
        }
        if (moveY + work->cursor.y < faceLift_Points[pointNo].minY) {
            moveY = 0.0f;
            work->cursor.y = faceLift_Points[pointNo].minY;
        }
    }
    next.x = moveX + work->cursor.x;
    next.y = moveY + work->cursor.y;
    next.z = work->cursor.z;
    if (faceLift_ScreenPosCheck(no, &next)) {
        work->cursor.x = moveX + work->cursor.x;
        work->cursor.y = moveY + work->cursor.y;
    }
    if (trigger & B_BUTTON) {
        for (i = 0; i < faceLift_Face->pointNum; i++) {
            dx = work->cursor.x - work->point[i].x;
            dy = work->cursor.y - work->point[i].y;
            if (kmc_sqrtf(dx * dx + dy * dy) < 20.0f) {
                omVibrate(no, 2, 3, 10);
                work->returning[i] = 1;
                break;
            }
        }
    }
    for (i = 0; i < faceLift_Face->pointNum; i++) {
        if (work->returning[i] == 1) {
            moveX = faceLift_Points[i].x - work->point[i].x;
            moveY = faceLift_Points[i].y - work->point[i].y;
            work->point[i].x += moveX / 4.0f;
            work->point[i].y += moveY / 4.0f;
            dy = moveX * moveX + moveY * moveY;
            if (dy < 1.0f) {
                work->point[i].x = faceLift_Points[i].x;
                work->point[i].y = faceLift_Points[i].y;
                work->returning[i] = 0;
            }
        }
    }
    if (trigger & A_BUTTON) {
        if (!(gPlayers[no].flags & PLAYER_IS_CPU)) {
            for (i = 0; i < faceLift_Face->pointNum; i++) {
                dx = work->cursor.x - work->point[i].x;
                dy = work->cursor.y - work->point[i].y;
                if (kmc_sqrtf(dx * dx + dy * dy) < 20.0f) {
                    break;
                }
            }
        } else {
            i = work->order[work->orderNo];
        }
        if (i != faceLift_Face->pointNum) {
            work->pointNo = i;
            work->returning[i] = 0;
            work->cursor = work->point[i];
            work->holding = 1;
            work->sePlaying = 0;
            faceLift_EffectAdd(no, work->cursor.x, work->cursor.y, faceLift_PointPos[i].z, 2);
            espAnimFrameSet(work->sprite, 1, 0);
            HuSprAnmModeSet(espData[work->sprite].sprGrp, 0, HUSPR_ANM_FRAMES);
            seNo = HuAudFXPlayPlayerChecked(0x24E, no);
            omVibrate(no, 5, 0, 5);
            HuAudFXPitchSet(seNo, ((rand8() * 35) >> 7) * 10 - 400);
        }
    } else if (button & A_BUTTON) {
        if (work->holding != 0 && (work->cursor.x != faceLift_Points[pointNo].x || work->cursor.y != faceLift_Points[pointNo].y)) {
            work->point[pointNo] = work->cursor;
            if ((moveX == 0.0f) & (moveY == 0.0f)) {
                if (work->sePlaying != 0) {
                    HuAudFXStop(work->seNo);
                }
                work->sePlaying = 0;
            }
            if ((moveX != 0.0f) | (moveY != 0.0f)) {
                if (work->sePlaying == 0) {
                    work->seNo = HuAudFXPlayPlayerChecked(faceLift_Points[pointNo].seId, no);
                    work->sePlaying = 1;
                }
            }
            dx = work->cursor.x - faceLift_Points[pointNo].x;
            dy = work->cursor.y - faceLift_Points[pointNo].y;
            if ((dx != 0.0f) | (dy != 0.0f)) {
                HuAudFXPitchSet(work->seNo, (s16)(kmc_sqrtf(dx * dx + dy * dy) * 26.666666f + -1200.0f));
            } else {
                HuAudFXPitchSet(work->seNo, 0);
            }
        }
    } else if (work->holding != 0) {
        work->holding = 0;
        espAnimFrameSet(work->sprite, 0, 0);
        HuSprAnmModeSet(espData[work->sprite].sprGrp, 0, HUSPR_ANM_FRAMES);
        HuAudFXStop(work->seNo);
        omVibrate(no, 5, 0, 5);
    }
    if (!(button & (A_BUTTON | B_BUTTON))) {
        for (i = 0; i < faceLift_Face->pointNum; i++) {
            dx = work->cursor.x - work->point[i].x;
            dy = work->cursor.y - work->point[i].y;
            if (kmc_sqrtf(dx * dx + dy * dy) < 20.0f) {
                break;
            }
        }
        if (i == faceLift_Face->pointNum && (work->blink & 3) == 3) {
            espTPLvlSet(work->sprite, 0xD0);
        } else {
            espTPLvlSet(work->sprite, 0x100);
        }
        work->blink++;
    }
}

/* the stick and the buttons of a computer player */
void faceLift_ComPadSet(s16 no, FaceWork *work, Vec2f *move, u16 *trigger, u16 *button) {
    f32 dx;
    f32 dy;
    f32 dist;

    *button = 0;
    *trigger = 0;
    switch (work->mode) {
    case COM_GO_TO_POINT:
        if (work->tries != 0 && (rand8() & 0xF) == 0) {
            faceLift_ComPlan(work, faceLift_ComRange[faceLift_ComLevel[no]] * 0.7f);
            work->wait = (rand8() >> 4) + 5;
            work->mode = COM_WAIT;
            break;
        }
        dx = work->point[work->order[work->orderNo]].x - work->cursor.x;
        dy = work->point[work->order[work->orderNo]].y - work->cursor.y;
        dist = kmc_sqrtf(dx * dx + dy * dy);
        if (dist < 4.0f) {
            move->x = dx;
            move->y = dy;
            work->mode = COM_PULL;
            *trigger = A_BUTTON;
        } else {
            move->x = 4.0f / dist * dx;
            move->y = 4.0f / dist * dy;
        }
        return;
    case COM_PULL:
        dx = work->goal[work->order[work->orderNo]].x - work->cursor.x;
        dy = work->goal[work->order[work->orderNo]].y - work->cursor.y;
        dist = kmc_sqrtf(dx * dx + dy * dy);
        if (dist <= 0.8f) {
            move->x = dx;
            move->y = dy;
            work->orderNo++;
            if (work->orderNo >= faceLift_Face->pointNum) {
                work->mode = COM_ALL_DONE;
                work->tries++;
            } else {
                work->mode = COM_WAIT;
            }
            work->wait = (rand8() >> 3) + 10;
        } else {
            move->x = 0.8f / dist * dx;
            move->y = 0.8f / dist * dy;
        }
        *button = A_BUTTON;
        return;
    case COM_WAIT:
        work->wait--;
        if (work->wait == 0) {
            work->mode = COM_GO_TO_POINT;
        }
        break;
    case COM_ALL_DONE:
        faceLift_ComPlan(work, faceLift_ComRange[faceLift_ComLevel[no]] * 0.7f);
        work->wait = (rand8() >> 3) + 30;
        work->mode = COM_WAIT;
        break;
    }
    move->x = move->y = 0.0f;
}

/* turns the eyes to a place */
void faceLift_EyesSet(omObjData *obj, f32 x, f32 y, s16 isLight) {
    f32 dx;
    f32 dy;
    f32 rotX;
    f32 temp;

    if (!isLight) {
        Hu3DModelPosSet(obj->model[5], HmfModelData[obj->model[5]].pos.x * 0.8f, HmfModelData[obj->model[5]].pos.y * 0.8f, 0.0f);
        Hu3DModelPosSet(obj->model[6], HmfModelData[obj->model[6]].pos.x * 0.8f, HmfModelData[obj->model[6]].pos.y * 0.8f, 0.0f);
    } else {
        dx = -9.0f - x;
        temp = 0.0f;
        dy = temp - y;
        temp = atan2df(80.0f, dx);
        rotX = -cosdf(temp);
        rotX *= 4.0f;
        temp = 0.0f;
        dy = atan2df(80.0f, dy);
        Hu3DModelPosSet(obj->model[5], rotX, -cosdf(dy) * 4.0f, temp);

        dx = 9.0f - x;
        temp = 0.0f;
        dy = temp - y;
        temp = atan2df(80.0f, dx);
        rotX = -cosdf(temp);
        rotX *= 4.0f;
        temp = 0.0f;
        dy = atan2df(80.0f, dy);
        Hu3DModelPosSet(obj->model[6], rotX, -cosdf(dy) * 4.0f, temp);
    }
}

/* loads the models of a face */
void faceLift_FaceLoad(omObjData *obj, s16 no) {
    s16 model;
    s16 i;

    for (i = 0; i < faceLift_Face->partNum; i++) {
        obj->model[i + 1] = model = ModelRead3(faceLift_Face->partFile[i], 0x2B9);
        Hu3DModelVtxBufferCopy(model);
        Hu3DModelCameraSet(model, 1 << no);
        Hu3DModelLightCreate(model, 0);
        faceLift_Lights[no][i] = model;
    }
    for (i = 0; i < 2; i++) {
        obj->model[i + 5] = model = ModelRead3(faceLift_Face->eyeFile[i], 0x2B9);
        Hu3DModelCameraSet(model, 1 << no);
        Hu3DModelLightCreate(model, 0);
        faceLift_Lights[no][i + 4] = model;
    }
}

/* picks the face and the shape to make */
void faceLift_ShapeInit(omObjData *obj) {
    faceLift_FaceNo = mgVariantNo;
    faceLift_GoalNo = rand8() * 3 / 256;
    faceLift_Face = &faceLift_FaceTable[faceLift_FaceNo];
    faceLift_Points = faceLift_FaceTable[faceLift_FaceNo].point;
    faceLift_Goal = faceLift_FaceTable[faceLift_FaceNo].goal[faceLift_GoalNo];
    faceLift_EffectObj = omAddObj(5000, 0, 0, -1, faceLift_EffectMain);
    PlayMusic(0x1D);
    obj->func = faceLift_FaceCreate;
}

/* makes the faces of the players */
void faceLift_FaceCreate(omObjData *obj) {
    omObjData *player;
    s16 i;

    if (obj->signals & 1) {
        for (i = 0; i < PLAYER_NUM; i++) {
            faceLift_PlayerObjs[i] = player = omAddObj(2000, 10, 1, -1, faceLift_FaceMain);
            omSetStatBit(player, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
            player->signals = 0;
            player->work[0] = i;
            player->model[0] = -1;
            faceLift_IsWinner[i] = 0;
        }
        faceLift_State = FACE_STATE_READY;
        faceLift_Timer = 30;
        obj->func = faceLift_NameShow;
    }
}

/* shows the names of the players */
void faceLift_NameShow(omObjData *obj) {
    if (faceLift_Timer != 0 && --faceLift_Timer == 0) {
        GMesCreate(GMES_MES_TEXT_ZOOM, faceLift_Names[gPlayers[0].character], 80, 80, 1.0f, 1.0f, 0);
        GMesCreate(GMES_MES_TEXT_ZOOM, faceLift_Names[gPlayers[1].character], 240, 80, 1.0f, 1.0f, 0);
        GMesCreate(GMES_MES_TEXT_ZOOM, faceLift_Names[gPlayers[2].character], 80, 200, 1.0f, 1.0f, 0);
        GMesCreate(GMES_MES_TEXT_ZOOM, faceLift_Names[gPlayers[3].character], 240, 200, 1.0f, 1.0f, 0);
        obj->func = faceLift_StartShow;
        faceLift_Timer = 30;
    }
}

/* shows "start" */
void faceLift_StartShow(omObjData *obj) {
    s16 state;

    if (faceLift_Timer != 0) {
        if (--faceLift_Timer == 0) {
            GMesCreate(GMES_MES_START_A);
            obj->work[0] = 0;
        }
    } else {
        state = GMesStatGet();
        if (state == 0) {
            faceLift_State = FACE_STATE_PLAY;
            faceLift_Timer = 900;
            GMesCreate(GMES_MES_TIMER, 30, 160, 28);
            obj->func = faceLift_PlayMain;
        }
        if (state == 2 && obj->work[0] == 0) {
            obj->work[0] = 1;
        }
    }
}

/* 30 seconds of play */
void faceLift_PlayMain(omObjData *obj) {
    if (faceLift_Timer > 0 && --faceLift_Timer == 0) {
        faceLift_State = FACE_STATE_FINISH;
        GMesTimerValueSet(0);
        faceLift_Timer = 15;
        obj->func = faceLift_FinishShow;
    }
}

/* works out the scores and shows "finish" */
void faceLift_FinishShow(omObjData *obj) {
    if (--faceLift_Timer <= 0) {
        faceLift_WinnerNum = faceLift_ScoreGet();
        GMesCreate(GMES_MES_FINISH_A);
        GMesTimerEnd();
        obj->func = faceLift_FinishWait;
        HuAudSeqFadeOut(90);
    }
}

/* waits for the text "finish" */
void faceLift_FinishWait(omObjData *obj) {
    if (GMesStatGet() == 2) {
        faceLift_Timer = 40;
        HuAudFXPlay(0x253);
        obj->func = faceLift_ScoreShow;
    }
}

/* shows the scores, first with random numbers */
void faceLift_ScoreShow(omObjData *obj) {
    s16 i;
    s16 score;

    if (--faceLift_Timer == 10) {
        HuAudFXPlay(0x254);
        for (i = 0; i < PLAYER_NUM; i++) {
            faceLift_ScoreSet(faceLift_ScoreNo[i], faceLift_Scores[i]);
        }
    } else if (faceLift_Timer > 10) {
        score = (rand8() * 25) >> 6;
        for (i = 0; i < PLAYER_NUM; i++) {
            faceLift_ScoreSet(faceLift_ScoreNo[i], score);
        }
    }
    if (faceLift_Timer == 0) {
        if (faceLift_IsCoaster != 0) {
            obj->func = faceLift_CoasterEnd;
            faceLift_Timer = 60;
        } else {
            if (faceLift_WinnerNum == 1) {
                PlayMusic(0x51);
                faceLift_ResultTimer = 120;
            } else {
                PlayMusic(0x52);
                faceLift_ResultTimer = 168;
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                gPlayers[i].coins_mg_bonus = faceLift_Place[i];
                if (faceLift_Place[i] == 0) {
                    faceLift_WinnerLightObjs[i] = faceLift_LightCreate(i, 1);
                }
            }
            faceLift_State = FACE_STATE_RESULT;
            obj->func = faceLift_ResultWait;
        }
    }
}

/* waits for the music of the result */
void faceLift_ResultWait(omObjData *obj) {
    if (--faceLift_ResultTimer <= 0) {
        faceLift_IsLeaving = 1;
    }
}

/* the end of a game in the Mini-Game Coaster */
void faceLift_CoasterEnd(omObjData *obj) {
    if (--faceLift_Timer == 0 || GMesBusyCheck() == 0) {
        faceLift_IsLeaving = 1;
    }
}

/* the face in the middle, which shows what to make */
void faceLift_ModelFaceInit(omObjData *obj) {
    s16 i;

    faceLift_FaceLoad(obj, FACE_MASTER);
    faceLift_PointVtxFind(obj);
    for (i = 0; i < faceLift_Face->partNum; i++) {
        Hu3DModelAttrChange(obj->model[i + 1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->model[7] = ModelRead3(0x310000, 0x219);
    Hu3DModelCameraSet(obj->model[7], 0x10);
    Hu3DModelScaleSet(obj->model[7], 0.8f, 0.8f, 0.8f);
    for (i = 0; i < faceLift_Face->pointNum; i++) {
        faceLift_ModelPoint[i].x = faceLift_Points[i].x;
        faceLift_ModelPoint[i].y = faceLift_Points[i].y;
        faceLift_ModelPoint[i].z = 0.0f;
    }
    HmfLightDirSet(1, 0.0f, 119.0f, 0.0f);
    HmfLightDirSet(3, 0.0f, -117.0f, 22.0f);
    HmfLightColorSet(3, 192, 192, 192);
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, faceLift_DepthClearGfxMake, 0), 0x10);
    obj->work[0] = 0;
    InitFadeIn(0, 16);
    for (i = 0; i < faceLift_Face->partNum; i++) {
        Hu3DModelAttrChange(obj->model[i + 1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelScaleSet(obj->model[i + 1], 0.0f, 0.0f, 0.0f);
    }
    Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelScaleSet(obj->model[5], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelScaleSet(obj->model[6], 0.0f, 0.0f, 0.0f);
    obj->func = faceLift_ModelFaceGrow;
}

/* the face in the middle grows */
void faceLift_ModelFaceGrow(omObjData *obj) {
    f32 scale;
    s16 i;

    if (HmfPauseF == 0) {
        obj->work[0]++;
    }
    if (obj->work[0] >= 20) {
        if (obj->work[0] == 20) {
            faceLift_ModelLightObj = faceLift_LightCreate(FACE_MASTER, 0);
        }
        scale = sindf((obj->work[0] - 20) * 12.857142f);
        scale += 1.0f - sindf(128.57143f);
        for (i = 0; i < faceLift_Face->partNum; i++) {
            Hu3DModelScaleSet(obj->model[i + 1], scale, scale, scale);
        }
        Hu3DModelScaleSet(obj->model[5], scale, scale, scale);
        Hu3DModelScaleSet(obj->model[6], scale, scale, scale);
        faceLift_EyesSet(obj, faceLift_EyeGoal[FACE_MASTER].x, faceLift_EyeGoal[FACE_MASTER].y, 1);
        if (obj->work[0] >= 30) {
            obj->work[0] = 0;
            obj->func = faceLift_ModelFaceWait;
        }
    }
}

/* waits before the face is pulled */
void faceLift_ModelFaceWait(omObjData *obj) {
    if (HmfPauseF == 0) {
        obj->work[0]++;
    }
    faceLift_EyesSet(obj, faceLift_EyeGoal[FACE_MASTER].x, faceLift_EyeGoal[FACE_MASTER].y, 1);
    if (obj->work[0] >= 30) {
        obj->work[0] = 0;
        HuAudFXPlay(0x24D);
        obj->func = faceLift_ModelFacePull;
    }
}

/* the face is pulled into its shape and then becomes small */
void faceLift_ModelFacePull(omObjData *obj) {
    f32 rate;
    s16 i;

    if (obj->work[0] < 50) {
        for (i = 0; i < faceLift_Face->pointNum; i++) {
            rate = obj->work[0] / 50.0f;
            faceLift_ModelPoint[i].x = rate * faceLift_Goal[i].x + faceLift_Points[i].x * (1.0f - rate);
            faceLift_ModelPoint[i].y = rate * faceLift_Goal[i].y + faceLift_Points[i].y * (1.0f - rate);
        }
    } else {
        rate = (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 0.7f + 0.3f;
        for (i = 0; i < faceLift_Face->partNum; i++) {
            Hu3DModelScaleSet(obj->model[i + 1], rate, rate, rate);
        }
        Hu3DModelScaleSet(obj->model[5], rate, rate, rate);
        Hu3DModelScaleSet(obj->model[6], rate, rate, rate);
        rate = (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 0.65f + 0.15f;
        Hu3DModelScaleSet(obj->model[7], rate, rate, rate);
        faceLift_GameObj->signals |= 1;
        HmfLightDirSet(1, 64.0f - (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 64.0f, 119.0f - (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 55.0f, 96.0f - (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 96.0f);
        rate = (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 192.0f;
        HmfLightColorSet(3, rate, rate, rate);
    }
    if (obj->work[0] == 40) {
        faceLift_LightKill(faceLift_ModelLightObj);
    }
    if (obj->work[0] < 40) {
        faceLift_EyesSet(obj, faceLift_EyeGoal[FACE_MASTER].x, faceLift_EyeGoal[FACE_MASTER].y, 1);
    } else {
        faceLift_EyesSet(obj, 0.0f, 0.0f, 0);
    }
    if (HmfPauseF == 0) {
        obj->work[0]++;
    }
    if (obj->work[0] > 80.0f) {
        for (i = 0; i < faceLift_Face->partNum; i++) {
            Hu3DModelScaleSet(obj->model[i + 1], 0.3f, 0.3f, 0.3f);
        }
        Hu3DModelScaleSet(obj->model[5], 0.3f, 0.3f, 0.3f);
        Hu3DModelScaleSet(obj->model[6], 0.3f, 0.3f, 0.3f);
        Hu3DModelScaleSet(obj->model[7], 0.15f, 0.15f, 0.15f);
        obj->func = faceLift_ModelFaceMain;
    }
    faceLift_FaceVtxMove(obj, &faceLift_ModelPoint[0], &faceLift_ModelPoint[1], &faceLift_ModelPoint[2], &faceLift_ModelPoint[3], &faceLift_ModelPoint[4], &faceLift_ModelPoint[5]);
}

/* the small face in the middle, during the game */
void faceLift_ModelFaceMain(omObjData *obj) {
    faceLift_FaceVtxMove(obj, &faceLift_ModelPoint[0], &faceLift_ModelPoint[1], &faceLift_ModelPoint[2], &faceLift_ModelPoint[3], &faceLift_ModelPoint[4], &faceLift_ModelPoint[5]);
}

/* clears the depth buffer, so that the face in the middle is in front */
void faceLift_DepthClearGfxMake(Gfx **gfx, s32 camera, s32 layer) {
    gDPSetDepthImage((*gfx)++, 0x3D0800);
    gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x3D0800);
    gSPDisplayList((*gfx)++, faceLift_DepthClearDl);
}

// Loads the picture behind the faces.
void faceLift_BackgroundInit(omObjData *obj) {
    faceLift_BackSprite = InitEspriteSlot(espFileLoad(0x310031), 0, 1);
    espDispOff(faceLift_BackSprite);
    obj->work[1] = 0;
    obj->func = faceLift_TimeMain;
}

/* shows the time that is left */
void faceLift_TimeMain(omObjData *obj) {
    if (faceLift_State == FACE_STATE_PLAY) {
        GMesTimerValueSet((faceLift_Timer + 29) / 30);
    }
    faceLift_BackgroundDraw();
}

/* draws the background in strips of 8 lines, once for each player */
void faceLift_BackgroundDraw(void) {
    HuSprite *sprite = HuSprGet(espData[faceLift_BackSprite].sprGrp, 0);
    HuSprBitmap *bitmap = &sprite->res->images[sprite->imageNo];
    s16 y;

    gSPDisplayList(gMainGfxPos++, faceLift_BackDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, sprite->res->palette);
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    for (y = 0; y < 120; y += 8) {
        gDPLoadTextureTile(gMainGfxPos++, bitmap->pixels + y * 160, G_IM_FMT_CI, G_IM_SIZ_8b, 160, 0, 0, 0, 160, 8, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(gMainGfxPos++, 0 << 2, y << 2, 160 << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        gSPTextureRectangle(gMainGfxPos++, 160 << 2, y << 2, 320 << 2, (y + 8) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        gSPTextureRectangle(gMainGfxPos++, 0 << 2, (y + 120) << 2, 160 << 2, (y + 128) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        gSPTextureRectangle(gMainGfxPos++, 160 << 2, (y + 120) << 2, 320 << 2, (y + 128) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
}

/* moves the cameras */
void faceLift_CameraMain(omObjData *obj) {
    Vec pos, at, up;
    f32 rotX = CRot.x;
    f32 rotY = CRot.y;
    s16 i;

    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    for (i = 0; i < FACE_NUM; i++) {
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

/* returns whether a place is on the screen of a player */
s32 faceLift_ScreenPosCheck(s16 no, Vec *pos) {
    HuCamera *camera = &gCameraList[no];
    f32 mtx[4][4];
    Vec2f screen;
    f32 width;
    f32 height;
    f32 depth;
    f32 x;
    f32 y;

    HuMtxLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    Hu3DMtxTransApply(mtx, pos->x, pos->y, pos->z);
    x = mtx[3][0];
    y = mtx[3][1];
    depth = -mtx[3][2];
    if (depth < camera->near || depth > camera->far) {
        return FALSE;
    }
    height = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * depth;
    width = height * 1.3333334f;
    Hu3DCam3DToScreen(no, pos, &screen);
    screen.x = screen.x / 2.0f + faceLift_ViewOffset[no][0];
    screen.y = screen.y / 2.0f + faceLift_ViewOffset[no][1];
    if (screen.x < 20.0f || screen.x > 300.0f || screen.y < 16.0f || screen.y > 236.0f) {
        return FALSE;
    }
    if (ABS(x) < ABS(width) && ABS(y) < ABS(height)) {
        return TRUE;
    }
    return FALSE;
}

/* finds the vertices that each point moves */
void faceLift_PointVtxFind(omObjData *obj) {
    s16 touchModel[PART_MAX];
    Vec poly[4];
    HmfData *hmf;
    HmfExplodeGroup *face;
    Vtx *vtx;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 minDist;
    f32 nearX;
    f32 nearY;
    f32 nearZ;
    f32 radius;
    s16 vtxNum;
    s16 polyVtxNum = 0;
    s16 partNo;
    s16 model;
    s16 count;
    s16 i;
    s16 j;
    s16 k;
    s16 *vtxNo;

    for (j = 0; j < faceLift_Face->partNum; j++) {
        touchModel[j] = model = ModelRead3(faceLift_Face->touchFile[j], 0x288);
        hmf = HmfModelData[model].hmf;
        faceLift_PartVtxPos[j] = HuMemAllocTag(hmf->srcVtxNum * sizeof(FaceVtxPos), OM_OBJ_TAG);
        faceLift_PartVtxNum[j] = faceLift_FixedVtxFind(model, faceLift_PartVtxPos[j]);
        HmfModelObjAttrSet(model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(model);
        faceLift_PartVtxUsed[j] = HuMemAllocTag(hmf->vtxNum * 2, OM_OBJ_TAG);
        memset(faceLift_PartVtxUsed[j], 0, hmf->vtxNum * 2);
    }
    for (i = 0; i < faceLift_Face->pointNum; i++) {
        x = faceLift_Points[i].x;
        y = faceLift_Points[i].y;
        partNo = faceLift_Points[i].partNo;
        hmf = HmfModelData[touchModel[partNo]].hmf;
        face = hmf->explodeGroups;
        for (j = 0; j < hmf->polyNum; j++, face++) {
            vtxNo = &face->vtxNo[0];
            polyVtxNum = face->vtxNum & 0x7F;
            for (k = 0; k < polyVtxNum; k++) {
                vtx = &((Vtx *)hmf->vtx)[(*vtxNo)++];
                poly[k].x = vtx->v.ob[0];
                poly[k].y = vtx->v.ob[1];
                poly[k].z = vtx->v.ob[2];
            }
            if (polyVtxNum == 3) {
                if (faceLift_PointInTriangle(&poly[0], &poly[1], &poly[2], x, y)) {
                    break;
                }
            } else {
                if (faceLift_PointInTriangle(&poly[0], &poly[1], &poly[2], x, y)) {
                    break;
                }
                if (faceLift_PointInTriangle(&poly[0], &poly[2], &poly[3], x, y)) {
                    break;
                }
            }
        }
        if (j == hmf->polyNum) {
            osSyncPrintf("No Hit TouchNo.%d\n", i);
        }
        minDist = 100000.0f;
        nearX = nearY = nearZ = 0.0f;
        for (j = 0; j < polyVtxNum; j++) {
            dx = x - poly[j].x;
            dy = y - poly[j].y;
            dist = kmc_sqrtf(dx * dx + dy * dy);
            if (dist < minDist) {
                minDist = dist;
                nearX = x;
                nearY = y;
                nearZ = poly[j].z;
            }
        }
        faceLift_PointPos[i].x = nearX;
        faceLift_PointPos[i].y = nearY;
        faceLift_PointPos[i].z = nearZ;
        hmf = HmfModelData[obj->model[partNo + 1]].hmf;
        vtx = hmf->vtx;
        radius = faceLift_Points[i].radius;
        vtxNum = hmf->vtxNum;
        faceLift_Points[i].vtxList = HuMemAllocTag(vtxNum * sizeof(s16), OM_OBJ_TAG);
        for (j = 0, count = 0; j < vtxNum; j++, vtx++) {
            for (k = 0; k < faceLift_PartVtxNum[partNo]; k++) {
                if (faceLift_PartVtxPos[partNo][k].x == vtx->v.ob[0] && faceLift_PartVtxPos[partNo][k].y == vtx->v.ob[1] && faceLift_PartVtxPos[partNo][k].z == vtx->v.ob[2]) {
                    break;
                }
            }
            dx = nearX - vtx->v.ob[0];
            dy = nearY - vtx->v.ob[1];
            dz = nearZ - vtx->v.ob[2];
            if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < radius && k == faceLift_PartVtxNum[partNo]) {
                faceLift_Points[i].vtxList[count++] = j;
                faceLift_PartVtxUsed[partNo][j] |= 1 << i;
            }
        }
        faceLift_Points[i].vtxNum = count;
    }
    for (j = 0; j < faceLift_Face->partNum; j++) {
        Hu3DModelKill(touchModel[j]);
    }
}

/* lists the vertices that are painted red, which do not move */
s16 faceLift_FixedVtxFind(s16 modelId, FaceVtxPos *list) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfObjData *mesh;
    HmfObjFace *poly;
    s16 num;
    s16 x;
    s16 y;
    s16 z;
    s16 i;
    s16 j;
    s16 k;
    s16 n;

    num = 0;
    mesh = hmf->objs;
    for (i = 0; i < hmf->objNum; i++, mesh++) {
        poly = mesh->faces;
        for (j = 0; j < mesh->faceNum; j++, poly++) {
            if (poly->vtxNum & 0x80) {
                for (k = 0; k < (poly->vtxNum & 0xF); k++) {
                    if (poly->vtxMatNo[k] != 0xFF) {
                        if (hmf->materials[poly->vtxMatNo[k]].ambR > 0xF0 && hmf->materials[poly->vtxMatNo[k]].ambG < 0x20 && hmf->materials[poly->vtxMatNo[k]].ambB < 0x20) {
                            x = ((FaceVtxPos *)hmf->srcVtx)[poly->vtxNo[k]].x;
                            y = ((FaceVtxPos *)hmf->srcVtx)[poly->vtxNo[k]].y;
                            z = ((FaceVtxPos *)hmf->srcVtx)[poly->vtxNo[k]].z;
                            for (n = 0; n < num; n++) {
                                if (x == list[n].x && y == list[n].y && z == list[n].z) {
                                    break;
                                }
                            }
                            if (num == n) {
                                list[num].x = x;
                                list[num].y = y;
                                list[num].z = z;
                                num++;
                            }
                        }
                    }
                }
            }
        }
    }
    return num;
}

/* returns whether a place is inside of a triangle */
s16 faceLift_PointInTriangle(Vec *a, Vec *b, Vec *c, f32 x, f32 y) {
    Vec base;
    Vec side1;
    Vec side2;
    Vec normal;
    f32 det;
    f32 s;
    f32 t;

    base.x = a->x;
    base.y = a->y;
    base.z = a->z;
    side1.x = b->x - a->x;
    side1.y = b->y - a->y;
    side1.z = b->z - a->z;
    side2.x = c->x - a->x;
    side2.y = c->y - a->y;
    side2.z = c->z - a->z;
    normal.x = side1.y * side2.z - side1.z * side2.y;
    normal.y = side1.z * side2.x - side1.x * side2.z;
    normal.z = side1.x * side2.y - side1.y * side2.x;
    if (normal.z == 0.0f) {
        return FALSE;
    }
    det = -side1.y * side2.x + side1.x * side2.y;
    if (det == 0.0f) {
        return FALSE;
    }
    det = 1.0f / det;
    s = -(y * side2.x - base.y * side2.x - x * side2.y + base.x * side2.y) * det;
    t = -(-y * side1.x + base.y * side1.x + x * side1.y - base.x * side1.y) * det;
    if (((t < 0.0f) | (s < 0.0f)) || s + t > 1.0f) {
        return FALSE;
    }
    return TRUE;
}

/* moves the vertices of a face after its points */
void faceLift_FaceVtxMove(omObjData *obj, Vec *point0, Vec *point1, Vec *point2, Vec *point3, Vec *point4, Vec *point5) {
    Vec point[POINT_MAX];
    HmfData *hmf;
    Vtx *src;
    Vtx *dst;
    f32 moveX;
    f32 moveY;
    f32 sumX;
    f32 sumY;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;
    f32 rate;
    f32 angle;
    s16 model;
    s16 num;
    s16 i;
    s16 j;
    s16 k;
    u8 flag;

    if (point0 != (Vec *)-1) {
        point[0] = *point0;
    }
    if (point1 != (Vec *)-1) {
        point[1] = *point1;
    }
    if (point2 != (Vec *)-1) {
        point[2] = *point2;
    }
    if (point3 != (Vec *)-1) {
        point[3] = *point3;
    }
    if (point4 != (Vec *)-1) {
        point[4] = *point4;
    }
    if (point5 != (Vec *)-1) {
        point[5] = *point5;
    }
    for (i = 0; i < faceLift_Face->partNum; i++) {
        model = obj->model[i + 1];
        hmf = HmfModelData[model].hmf;
        src = hmf->vtx;
        dst = hmf->vtxBuf[Hu3DBufNo];
        for (j = 0; j < hmf->vtxNum; j++, src++) {
            if (faceLift_PartVtxUsed[i][j] == 0) {
                dst++;
                continue;
            } else {
                flag = faceLift_PartVtxUsed[i][j];
                num = 0;
                sumX = sumY = 0.0f;
                for (k = 0; k < POINT_MAX; k++) {
                    if ((flag >> k) & 1) {
                        dx = faceLift_Points[k].x - HmfModelData[model].pos.x;
                        dy = faceLift_Points[k].y - HmfModelData[model].pos.y;
                        dz = faceLift_PointPos[k].z - HmfModelData[model].pos.z;
                        moveX = point[k].x - faceLift_Points[k].x;
                        moveY = point[k].y - faceLift_Points[k].y;
                        radius = faceLift_Points[k].radius;
                        radius = radius * (radius * radius);
                        dx -= src->v.ob[0];
                        dy -= src->v.ob[1];
                        dz -= src->v.ob[2];
                        rate = (radius - (dx * dx + dy * dy + dz * dz)) / radius;
                        if (rate > 0.0f) {
                            angle = rate * 90.0f + 270.0f;
                            sumX += moveX * (sindf(angle) + 1.0f);
                            sumY += moveY * (sindf(angle) + 1.0f);
                            num++;
                        }
                    }
                }
                if (num != 0) {
                    dst->v.ob[0] = src->v.ob[0] + sumX / num;
                    dst->v.ob[1] = src->v.ob[1] + sumY / num;
                }
                dst++;
            }
        }
    }
}

/* leaves when the game is over */
void faceLift_GameExit(omObjData *obj) {
    if (faceLift_IsLeaving != 0 || omSysExitReq != 0) {
        InitFadeOut(0, 20);
        obj->func = faceLift_ExitWait;
        HuAudSeqFadeOut(40);
    }
}

// Leaves the minigame after the picture is dark.
void faceLift_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

/* the light that flies around a face */
omObjData *faceLift_LightCreate(s16 no, u8 isWin) {
    omObjData *obj;
    u8 playerNo = no;
    s16 model = ModelRead3(0xA00E3, 0xA89);

    Hu3DModelColorChangeInit(model);
    Hu3DModelTPLvlSet(model, 255);
    Hu3DModelDynamicFree(model);
    Hu3DModelCameraSet(model, 1 << no);
    obj = omAddObj(2000, 0, 0, -1, faceLift_LightInit);
    obj->work[0] = playerNo;
    obj->work[1] = isWin;
    obj->work[2] = model;
    obj->work[3] = 1;
    faceLift_EyeGoal[no].x = faceLift_EyeGoal[no].y = faceLift_EyeGoal[no].z = 0.0f;
    return obj;
}

// Takes the light away.
void faceLift_LightKill(omObjData *obj) {
    obj->work[3] = 0;
}

// Sets up the light that turns around a face.
void faceLift_LightInit(omObjData *obj) {
    FaceLight *light = obj->data = HuMemAllocTag(sizeof(FaceLight), OM_OBJ_TAG);

    light->speed = 20.0f;
    light->pos.y = 100.0f;
    light->pos.x = light->pos.z = 0.0f;
    light->angle = obj->work[0];
    light->timer = 0;
    light->fade = 0;
    light->modelId = obj->work[2];
    Hu3DModelCameraSet(light->modelId, 1 << obj->work[0]);
    obj->func = faceLift_LightMain;
}

// Turns the light around a face and changes its color.
void faceLift_LightMain(omObjData *obj) {
    s16 no = obj->work[0];
    FaceLight *light = obj->data;
    s16 model = light->modelId;
    HmfData *hmf;
    HmfMaterial *material;
    f32 x;
    f32 y;
    f32 z;
    f32 rate;
    u8 r;
    u8 g;
    u8 b;
    s16 i;

    light->pos.x = x = sindf(light->angle) * 100.0f;
    light->pos.z = z = cosdf(light->angle) * 100.0f;
    light->angle += 5.0f;
    y = cosdf(2.0f * light->angle) * 10.0f;
    if (obj->work[1] != 0) {
        rate = (light->timer % 15) / 15.0f;
        i = (light->timer / 15) & 7;
        r = (1.0f - rate) * faceLift_LightColors[i][0] + rate * faceLift_LightColors[i + 1][0];
        g = (1.0f - rate) * faceLift_LightColors[i][1] + rate * faceLift_LightColors[i + 1][1];
        b = (1.0f - rate) * faceLift_LightColors[i][2] + rate * faceLift_LightColors[i + 1][2];
    } else {
        r = faceLift_LightColors[0][0];
        g = faceLift_LightColors[0][1];
        b = faceLift_LightColors[0][2];
    }
    light->timer++;
    if (light->speed > 0.0f) {
        r = r - light->speed * 10.0f;
        g = g - light->speed * 10.0f;
        b = b - light->speed * 10.0f;
        light->pos.y -= light->speed;
        light->speed -= 2.0f;
    }
    if (obj->work[3] == 0) {
        light->fade++;
        rate = cosdf(light->fade * 9.0f);
        Hu3DModelScaleSet(model, rate, rate, rate);
        r = r * rate;
        g = g * rate;
        b = b * rate;
    } else {
        rate = (light->timer & 1) ? 0.8f : 0.5f;
        Hu3DModelScaleSet(model, rate, rate, rate);
    }
    Hu3DModelPosSet(model, x, y + light->pos.y, z);
    faceLift_EyeGoal[no].x = x;
    faceLift_EyeGoal[no].y = y + light->pos.y;
    faceLift_EyeGoal[no].z = z;
    if (light->fade > 10) {
        r = g = b = 0;
    }
    for (i = 0; i < faceLift_Face->partNum; i++) {
        Hu3DModelLightColorSet(faceLift_Lights[obj->work[0]][i], r, g, b);
        Hu3DModelLightDirSet(faceLift_Lights[obj->work[0]][i], x, y + light->pos.y, z);
    }
    Hu3DModelLightColorSet(faceLift_Lights[obj->work[0]][4], r, g, b);
    // The original sets the color of one eye and the place of the light for the other one.
    Hu3DModelLightDirSet(faceLift_Lights[obj->work[0]][5], x, y + light->pos.y, z);
    if (obj->work[1] == 0) {
        r = g = b = 255;
    }
    hmf = HmfModelData[light->modelId].hmf;
    for (i = 0; i < hmf->objNum; i++) {
        material = &hmf->materials[hmf->objs[i].matNo];
        if (r + 0x40 < 0x100) {
            material->ambR = r + 0x40;
        } else {
            material->ambR = 0xFF;
        }
        if (g + 0x40 < 0x100) {
            material->ambG = g + 0x40;
        } else {
            material->ambG = 0xFF;
        }
        if (b + 0x40 < 0x100) {
            material->ambB = b + 0x40;
        } else {
            material->ambB = 0xFF;
        }
        hmf->objs[i].tpLvl = 0xFF;
    }
    if (light->fade > 10) {
        Hu3DModelKill(light->modelId);
        HuMemFree(obj->data);
        omDelObj(obj);
    }
}

/* sprite effects */
void faceLift_EffectMain(omObjData *obj) {
    CarEffectWork *work = obj->data = HuMemAllocTag(sizeof(CarEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x310035);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemMemoryFreePerm(data);
    for (i = 0; i < EFFECT_NUM; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 128);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END | HMFSPR_ATTR_NO_ZBUF, HMFSPR_ATTR_HIDE_END | HMFSPR_ATTR_NO_ZBUF);
        work->mode[i] = 0;
    }
    obj->func = faceLift_EffectMoveMain;
}

// Moves the effects and hides them at their end.
void faceLift_EffectMoveMain(omObjData *obj) {
    CarEffectWork *work = obj->data;
    CarEffect *effect;
    u16 model;
    s16 i;

    for (i = 0; i < EFFECT_NUM; i++) {
        if (work->mode[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->sprite].model;
            switch (work->mode[i]) {
            case 1:
                break;
            case 2:
                effect->pos.y += effect->velY;
                effect->velY -= 0.3f;
                Hu3DModelPosSet(model, effect->pos.x, effect->pos.y, effect->pos.z);
                break;
            }
            effect->alpha -= 10;
            HmfSprAlphaSet(effect->sprite, effect->alpha);
            if (HmfModelData[(s16)model].attr & 4) {
                work->mode[i] = 0;
            }
        }
    }
}

/* starts an effect */
void faceLift_EffectAdd(s16 no, f32 x, f32 y, f32 z, u16 mode) {
    CarEffectWork *work = faceLift_EffectObj->data;
    CarEffect *effect;
    s16 model;
    s16 i;

    for (i = 0; i < EFFECT_NUM; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != EFFECT_NUM) {
        effect = &work->effect[i];
        model = HmfSprData[effect->sprite].model;
        effect->pos.x = x;
        effect->pos.y = y;
        effect->pos.z = z;
        effect->velY = 2.0f;
        effect->alpha = 255;
        work->mode[i] = mode;
        effect->unk02 = no;
        HmfSprAlphaSet(effect->sprite, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->sprite].frameNo = 0;
        Hu3DModelPosSet(model, x, y, z);
        Hu3DModelScaleSet(model, 1.4f, 1.4f, 1.4f);
        Hu3DModelCameraSet(model, 1 << no);
    }
}

/* works out the scores, the ranking and the winners */
s16 faceLift_ScoreGet(void) {
    s16 rank[PLAYER_NUM];
    f32 dist[PLAYER_NUM];
    FaceWork *work;
    f32 dx;
    f32 dy;
    s16 best;
    s16 num;
    s16 temp;
    s16 no;
    s16 pointNo;
    s16 i;
    s16 j;

    for (no = 0; no < PLAYER_NUM; no++) {
        dist[no] = 0.0f;
        for (pointNo = 0, num = 0; pointNo < faceLift_Face->pointNum; pointNo++) {
            work = faceLift_PlayerObjs[no]->data;
            if ((work->point[pointNo].x == faceLift_Points[pointNo].x && work->point[pointNo].y == faceLift_Points[pointNo].y) || (faceLift_Points[pointNo].x == faceLift_Goal[pointNo].x && faceLift_Points[pointNo].y == faceLift_Goal[pointNo].y && (work->point[pointNo].x != faceLift_Points[pointNo].x || work->point[pointNo].y != faceLift_Points[pointNo].y))) {
                num++;
            }
            dx = work->point[pointNo].x - faceLift_Goal[pointNo].x;
            dy = work->point[pointNo].y - faceLift_Goal[pointNo].y;
            dist[no] += kmc_sqrtf(dx * dx + dy * dy);
        }
        if (num == faceLift_Face->pointNum) {
            dist[no] = 10000.0f;
            faceLift_Scores[no] = 0;
        } else {
            faceLift_Scores[no] = (s32)((200.0f - dist[no]) / 2.0f) + 3;
        }
        if (faceLift_Scores[no] < 0) {
            faceLift_Scores[no] = 0;
        }
        if (faceLift_Scores[no] > 100) {
            faceLift_Scores[no] = 100;
        }
    }
    for (i = 0, best = 0; i < PLAYER_NUM; i++) {
        if (best < faceLift_Scores[i]) {
            best = faceLift_Scores[i];
        }
    }
    for (i = 0; i < PLAYER_NUM; i++) {
        rank[i] = i;
    }
    for (i = 0; i < PLAYER_NUM - 1; i++) {
        for (j = i + 1; j < PLAYER_NUM; j++) {
            if (faceLift_Scores[rank[i]] < faceLift_Scores[rank[j]]) {
                temp = rank[j];
                rank[j] = rank[i];
                rank[i] = temp;
            }
        }
    }
    for (i = 0, j = 0; i < PLAYER_NUM - 1; i++) {
        faceLift_Place[rank[i]] = j;
        if (faceLift_Scores[rank[i]] != faceLift_Scores[rank[i + 1]]) {
            j++;
        }
    }
    faceLift_Place[rank[PLAYER_NUM - 1]] = j;
    if (faceLift_IsCoaster == 0) {
        for (i = 0, num = 0; i < PLAYER_NUM; i++) {
            if (faceLift_Scores[i] == best) {
                faceLift_IsWinner[i] = 1;
                num++;
            } else {
                faceLift_IsWinner[i] = 0;
            }
        }
    } else {
        for (i = 0, num = 0; i < PLAYER_NUM; i++) {
            if (faceLift_Scores[i] >= 90) {
                faceLift_IsWinner[i] = 1;
                num++;
            } else {
                faceLift_IsWinner[i] = 0;
            }
        }
    }
    return num;
}

/* loads the digits */
void faceLift_DigitsLoad(void) {
    void *data;

    data = DataRead(0x3A);
    faceLift_DigitAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x10017);
    faceLift_PointAnim = SprAnimRead(data);
    DataClose(data);
    faceLift_ScoreNum = 0;
}

/* makes the display of a score */
s16 faceLift_ScoreCreate(s16 x, s16 y) {
    s16 group;
    s16 i;
    s16 spriteX;

    faceLift_ScoreSprite[faceLift_ScoreNum] = SprCreate(4, 5);
    group = faceLift_ScoreSprite[faceLift_ScoreNum];
    SprAnimSet(group, 0, faceLift_DigitAnim, 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, x - 16, y);
    spriteX = 24;
    for (i = 1; i < 3; i++) {
        SprAnimSet(group, i, faceLift_DigitAnim, 0);
        SprPosSet(group, i, spriteX, 0);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        spriteX += 24;
    }
    SprAnimSet(group, i, faceLift_PointAnim, 0);
    SprPosSet(group, i, spriteX - 4, 6);
    SprAttrReset(group, i, 0xFFFF);
    SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 1, 0);
    HuSprParentSet(group, 2, 0);
    HuSprParentSet(group, 3, 0);
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
    faceLift_ScoreNum++;
    return group;
}

/* hides a score */
void faceLift_ScoreHide(s16 group) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    }
}

/* shows a score */
void faceLift_ScoreDispOn(s16 group) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprAttrReset(group, i, HUSPR_ATTR_DISPOFF);
    }
}

/* sets the number of a score */
void faceLift_ScoreSet(s16 group, s16 value) {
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
void faceLift_ScoreShrink(s16 group, s16 time) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprScaleSet(group, i, time / 10.0f, time / 10.0f);
    }
}

/* moves a score */
void faceLift_ScorePosSet(s16 group, s16 x, s16 y) {
    SprPosSet(group, 0, x, y);
}
