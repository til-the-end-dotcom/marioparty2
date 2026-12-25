/*
 * The end of the Mini-Game Coaster. The Easy and the Normal Course end with some words of Toad and coins for the Coin
 * Box.
 * On the Hard Course the Toad who waits there is a fake. He wants the player to start again from World 1, then the
 * real Toad comes, and the Baby Bowser Bunch asks for a game of Shell Shocked against three.
 * coasterFinal_LastGameResult comes after that game: the prize, or the question whether to try again.
 * Mario Party 3 has no coaster.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/coaster.h"
#include "game/gamework_data.h"
#include "game/save.h"
#include "game/mgobj.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/mgno.h"

// CoasterWork.difficulty
#define COURSE_EASY 0
#define COURSE_NORMAL 1
#define COURSE_HARD 2

// flag of the coaster: the fake Toad was found out
#define FLAG_FAKE_TOAD 8

// index of coasterFinal_SceneObjs
#define OBJ_TOAD 0 // on the Hard Course the fake one, after the last minigame the real one
#define OBJ_CAR 3
#define OBJ_REAL_TOAD 4
#define OBJ_BABY_BOWSER 5 // the first of three

/* the place next to a seat of the coaster car */
#define SEAT_POS(out, car, offset) \
    HuVecCopyXYZ(out, (car)->coords.x + (offset), (car)->coords.y * 5.0f + 18.3945f, (car)->coords.z + 0.0f)
#define ADD_COINS(coins)                    \
    GwCommon.totalCoins += (coins);           \
    if (GwCommon.totalCoins > 99999) {        \
        GwCommon.totalCoins = 99999;          \
    }
#define SET_NAME(name)                      \
    (name)[0] = 0x18;                       \
    (name)[1] = gPlayers[0].character;      \
    (name)[2] = 0

extern s32 coasterFinal_CourseClearF; // the course is cleared
extern s32 coasterFinal_LastGameF; // the last minigame comes next
extern s32 coasterFinal_MusicFadeF; // the music fades out at the end; not when the player gives up
extern s32 coasterFinal_BackTbl[]; // background of each course
extern s32 coasterFinal_Models[8]; // models, removed at the end; never used
extern Object *coasterFinal_SceneObjs[8]; // the figures and the car, see OBJ_...
extern omObjData *coasterFinal_WorkObjs[8]; // removed at the end
extern Vec coasterFinal_ToadStartPos; // where Toad starts
extern Vec coasterFinal_ToadGoalPos; // where Toad goes
extern Vec coasterFinal_RealToadStartPos; // where the real Toad starts
extern Vec coasterFinal_RealToadGoalPos; // where the real Toad goes
extern Vec coasterFinal_RealToadOutPos; // where the real Toad steps aside
extern Vec coasterFinal_BabyBowserPos[3]; // places of the Baby Bowsers
extern Vec coasterFinal_BabyBowserOutPos[3]; // where the Baby Bowsers go when they lost
extern Vec coasterFinal_BabyBowserEdgePos[3]; // where the Baby Bowsers go when the player gives up
extern Vec coasterFinal_PlayerPos[2]; // places of player and partner
extern Vec coasterFinal_PlayerSidePos[2]; // their places before the Baby Bowsers
extern Vec coasterFinal_CarStartPos; // where the car starts
extern Vec coasterFinal_CarGoalPos; // where the car stops
extern s32 *coasterFinal_PlayerMotionTbl[]; // motions of each character
extern s32 coasterFinal_ToadMotions[]; // motions of Toad
extern s32 coasterFinal_BabyBowserMotions[]; // motions of the Baby Bowsers
extern s32 coasterFinal_EndMesTbl[]; // message of each character after the normal game
extern s32 coasterFinal_WinMesTbl[]; // message of each character after the last minigame

void coasterFinal_Main(void);
void coasterFinal_ExitCheck(omObjData *obj);
void coasterFinal_ObjInit(void);
void coasterFinal_CameraInit(void);
void coasterFinal_BackKill(void);
void coasterFinal_ObjKill(void);
int sprintf(char *s, const char *fmt, ...);

// Entry of the scene with Toad at the end of the Mini-Game Coaster.
void coasterFinal_OvlEntry(void) {
    GwSystem.current_board_index = 7;
    omInitObjMan(50, 20);
    coasterFinal_CameraInit();
    coasterFinal_ObjInit();
    HuWinInit();
    MBSprSetInit();
    omAddPrcObj(coasterFinal_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, coasterFinal_ExitCheck);
    gPlayers[0].character = coasterWork.character[0];
    gPlayers[1].character = coasterWork.character[1];
    if (coasterWork.difficulty == COURSE_HARD) {
        if (omovlevtno == 0) {
            if (coaster_FlagCheck(FLAG_FAKE_TOAD) != 0) {
                PlayMusic(0x3D);
            } else {
                PlayMusic(0x13);
            }
        }
    } else {
        PlayMusic(15);
    }
}

// Lets only player 1 answer a window.
void coasterFinal_WinPadSet(s16 win) {
    s32 pads = 1 << gPlayers[0].port;
    HuWinPadMaskSet(win, pads);
}

// Shows a message and waits.
void coasterFinal_MesExec(s32 message, s32 x, s32 y) {
    s16 size[2];
    s16 window;

    HuWinMesMaxSizeGet(1, size, message);
    window = MBWinBlankCreate((320 - size[0]) / 2 + x, y, size[0], size[1]);
    HuWinMesSet(window, message, -1, -1);
    HuWinMesSpeedSet(window, 0);
    MBWinSpinOpen(window);
    MBWinInputWait(window, 0);
    MBWinSpinClose(window);
}

// The same with up to two inserted texts.
void coasterFinal_MesInsertExec(s32 message, s32 x, s32 y, char *insert0, char *insert1) {
    s16 size[2];
    s16 window;

    if (insert0 != NULL) {
        HuWinInsertMesSizeSet((u32)insert0, 0);
    }
    if (insert1 != NULL) {
        HuWinInsertMesSizeSet((u32)insert1, 1);
    }
    HuWinMesMaxSizeGet(1, size, message);
    window = MBWinBlankCreate((320 - size[0]) / 2 + x, y, size[0], size[1]);
    if (insert0 != NULL) {
        HuWinInsertMesSet(window, (u32)insert0, 0);
    }
    if (insert1 != NULL) {
        HuWinInsertMesSet(window, (u32)insert1, 1);
    }
    HuWinMesSet(window, message, -1, -1);
    HuWinMesSpeedSet(window, 0);
    MBWinSpinOpen(window);
    MBWinInputWait(window, 0);
    MBWinSpinClose(window);
}

// Opens a message and leaves it open.
s16 coasterFinal_MesInsertOpen(s32 message, s32 x, s32 y, char *insert0, char *insert1) {
    s16 size[2];
    s16 window;

    if (insert0 != NULL) {
        HuWinInsertMesSizeSet((u32)insert0, 0);
    }
    if (insert1 != NULL) {
        HuWinInsertMesSizeSet((u32)insert1, 1);
    }
    HuWinMesMaxSizeGet(1, size, message);
    window = MBWinBlankCreate((320 - size[0]) / 2 + x, y, size[0], size[1]);
    if (insert0 != NULL) {
        HuWinInsertMesSet(window, (u32)insert0, 0);
    }
    if (insert1 != NULL) {
        HuWinInsertMesSet(window, (u32)insert1, 1);
    }
    HuWinMesSet(window, message, -1, -1);
    HuWinMesSpeedSet(window, 0);
    MBWinSpinOpen(window);
    return window;
}

// The car comes in and the players get off.
void coasterFinal_ArriveExec(void) {
    Vec rot;
    Process *proc;
    s32 i;

    if (coasterWork.difficulty == COURSE_HARD) {
        for (i = 0; i < 3; i++) {
            coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i] = MBModelCreate(0x7B, coasterFinal_BabyBowserMotions);
            MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]);
            HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->coords, &coasterFinal_BabyBowserPos[i]);
            MBModelDispOff(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]);
        }
    }
    coasterFinal_SceneObjs[OBJ_CAR] = MBModelCreate(0xAB, NULL);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_CAR]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_CAR]->coords, &coasterFinal_CarStartPos);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_CAR]->rot, -1.0f, 0.0f, 0.0f);
    coasterFinal_SceneObjs[OBJ_TOAD] = MBModelCreate(0xA7, coasterFinal_ToadMotions);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_TOAD]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_TOAD]->coords, &coasterFinal_ToadStartPos);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_TOAD]->rot, 1.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_TOAD]->scale, 0.8f, 0.8f, 0.8f);
    for (i = 0; i < 2; i++) {
        MBPlayerModelCreate(i, coasterFinal_PlayerMotionTbl[gPlayers[i].character], 2);
        HuVecCopyXYZ(&gPlayers[i].player_obj->rot, -1.0f, 0.0f, 0.0f);
        gPlayers[i].player_obj->flags |= 1;
    }
    MBModelHookSet(coasterFinal_SceneObjs[OBJ_CAR], "point1", gPlayers[0].player_obj->omObj1->model[0]);
    MBModelHookSet(coasterFinal_SceneObjs[OBJ_CAR], "point2", gPlayers[1].player_obj->omObj1->model[0]);
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0x456);
    proc = MBPlayerPosMoveCreate(&coasterFinal_SceneObjs[OBJ_CAR]->coords, &coasterFinal_CarGoalPos, &coasterFinal_SceneObjs[OBJ_CAR]->coords, 30);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    HuAudFXPlay(0x451);
    MBPlayerVibrate(-1, 2);
    Hu3DMotionAttrChange(coasterFinal_SceneObjs[OBJ_CAR]->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    SEAT_POS(&gPlayers[0].player_obj->coords, coasterFinal_SceneObjs[OBJ_CAR], -47.7895f);
    SEAT_POS(&gPlayers[1].player_obj->coords, coasterFinal_SceneObjs[OBJ_CAR], 41.230003f);
    gPlayers[0].player_obj->flags &= ~1;
    gPlayers[1].player_obj->flags &= ~1;
    HuPrcVSleep();
    MBModelHookReset(gPlayers[0].player_obj->omObj1->model[0]);
    MBModelHookReset(gPlayers[1].player_obj->omObj1->model[0]);
    HuPrcVSleep();
    MBModelJumpSet(gPlayers[0].player_obj, 60.0f, -4.5f);
    MBModelJumpSet(gPlayers[1].player_obj, 60.0f, -4.5f);
    MBTweenMoveCreate(0, &coasterFinal_PlayerPos[0], 24, gPlayers[0].player_obj);
    MBTweenMoveCreate(0, &coasterFinal_PlayerPos[1], 24, gPlayers[1].player_obj);
    MBMotionSet(gPlayers[0].player_obj, 3, 0);
    MBMotionSet(gPlayers[1].player_obj, 3, 0);
    MBVecForwardSet(&rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 24);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 24);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    MBMotionShiftSet(gPlayers[0].player_obj, 0, 0, 10, 2);
    MBMotionShiftSet(gPlayers[1].player_obj, 0, 0, 10, 2);
    MBTweenMoveCreate(0, &coasterFinal_ToadGoalPos, 20, coasterFinal_SceneObjs[OBJ_TOAD]);
    HuPrcSleep(10);
    MBVecDirGet(&gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    MBVecDirGet(&gPlayers[1].player_obj->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcSleep(10);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_TOAD], 1, 2);
}

// Toad throws the coins for the course to the player.
void coasterFinal_CourseCoinExec(void) {
    Vec pos;
    Vec2f start;
    Vec2f end;
    Vec rot;
    MBSprSet *sprite;
    Process *proc;
    void *data;
    f32 scale;
    f32 dy;
    s32 i;

    HuAudFXPlay(0x355);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 3, 0, 10, 0);
    HuPrcSleep(10);
    sprite = MBSprSetCreate(2, 0);
    data = DataRead(0x25);
    sprite->model[0] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x14);
    sprite->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprite->spriteGroup, 0, sprite->model[0], 0);
    SprPrioSet(sprite->spriteGroup, 0, 10);
    SprAttrSet(sprite->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprScaleSet(sprite->spriteGroup, 0, 0.0f, 0.0f);
    HuVecCopy3F(&pos, &coasterFinal_SceneObjs[OBJ_TOAD]->coords);
    MBCamera3Dto2D(&pos, &start);
    start.y -= 48.0f;
    SprPosSet(sprite->spriteGroup, 0, start.x, start.y);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
        SprScaleSet(sprite->spriteGroup, 0, scale, scale);
        HuPrcVSleep();
    }
    SprScaleSet(sprite->spriteGroup, 0, 1.0f, 1.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 1, 0, 10, 2);
    HuVecCopy3F(&pos, &gPlayers[0].player_obj->coords);
    MBCamera3Dto2D(&pos, &end);
    end.y -= 48.0f;
    scale = (end.x - start.x) / 40.0f; // from here on the x step
    dy = (end.y - start.y) / 40.0f;
    for (i = 0; i < 40; i++) {
        start.x += scale;
        start.y += dy;
        SprPosSet(sprite->spriteGroup, 0, start.x, start.y - 16.0f - sindf(i * 180 / 40) * 80.0f);
        HuPrcVSleep();
    }
    SprAttrSet(sprite->spriteGroup, 0, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x15);
    SprAnimSet(sprite->spriteGroup, 1, sprite->model[1], 0);
    SprPosSet(sprite->spriteGroup, 1, end.x, end.y - 16.0f);
    SprPrioSet(sprite->spriteGroup, 1, 10);
    SprAttrSet(sprite->spriteGroup, 1, HUSPR_ATTR_XLU);
    HuSprAnmModeSet(sprite->spriteGroup, 1, HUSPR_ANM_FRAMES);
    HuSprColorSet(sprite->spriteGroup, 1, 255, 255, 0);
    SprScaleSet(sprite->spriteGroup, 1, 2.0f, 2.0f);
    HuSprAnmSpeedSet(sprite->spriteGroup, 1, 4.0f);
    HuPrcSleep(2);
    switch (coasterWork.difficulty) {
        case COURSE_EASY:
            MBPlayerVibrate(-1, 3);
            break;
        case COURSE_NORMAL:
            MBPlayerVibrate(-1, 4);
            break;
        case COURSE_HARD:
            MBPlayerVibrate(-1, 5);
            break;
    }
    CharFXPlay(0xF5, gPlayers[0].character);
    MBVecForwardSet(&gPlayers[0].player_obj->rot);
    MBMotionSet(gPlayers[0].player_obj, 4, 0);
    HuPrcSleep(18);
    MBSprSetKill(sprite);
    HuPrcSleep(52);
    MBMotionShiftSet(gPlayers[0].player_obj, 0, 0, 10, 2);
    MBVecDirGet(&gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
}

// Special Bonus: 100 coins for each life that is left, and the coins of the course.
void coasterFinal_BonusCoinExec(void) {
    Vec pos;
    Vec2f start;
    Vec2f end;
    Vec rot;
    char lives[8];
    char coins[8];
    char total[8];
    s16 size[2];
    s16 window;
    MBSprSet *sprite;
    Process *proc;
    void *data;
    f32 scale;
    f32 dy;
    s32 i;

    if (coasterWork.lives == 0 && coasterWork.coins == 0) {
        coasterFinal_MesExec(0x5C4, 0, 60);
        return;
    }
    sprintf(lives, "%d", coasterWork.lives);
    sprintf(coins, "%d", coasterWork.coins);
    sprintf(total, "%d", coasterWork.lives * 100 + coasterWork.coins);
    ADD_COINS(coasterWork.lives * 100 + coasterWork.coins);
    HuWinInsertMesSizeSet((u32)lives, 0);
    HuWinInsertMesSizeSet((u32)coins, 1);
    HuWinInsertMesSizeSet((u32)total, 2);
    HuWinMesMaxSizeGet(1, size, 0x5C3);
    window = MBWinBlankCreate((320 - size[0]) / 2, 60, size[0], size[1]);
    HuWinInsertMesSet(window, (u32)lives, 0);
    HuWinInsertMesSet(window, (u32)coins, 1);
    HuWinInsertMesSet(window, (u32)total, 2);
    HuWinMesSet(window, 0x5C3, -1, -1);
    HuWinMesSpeedSet(window, 0);
    MBWinSpinOpen(window);
    MBWinInputWait(window, 0);
    MBWinSpinClose(window);

    HuAudFXPlay(0x355);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 3, 0, 10, 0);
    HuPrcSleep(10);
    sprite = MBSprSetCreate(2, 0);
    data = DataRead(0x25);
    sprite->model[0] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x14);
    sprite->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprite->spriteGroup, 0, sprite->model[0], 0);
    SprPrioSet(sprite->spriteGroup, 0, 10);
    SprAttrSet(sprite->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprScaleSet(sprite->spriteGroup, 0, 0.0f, 0.0f);
    HuVecCopy3F(&pos, &coasterFinal_SceneObjs[OBJ_TOAD]->coords);
    MBCamera3Dto2D(&pos, &start);
    start.y -= 48.0f;
    SprPosSet(sprite->spriteGroup, 0, start.x, start.y);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
        SprScaleSet(sprite->spriteGroup, 0, scale, scale);
        HuPrcVSleep();
    }
    SprScaleSet(sprite->spriteGroup, 0, 1.0f, 1.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 1, 0, 10, 2);
    HuVecCopy3F(&pos, &gPlayers[0].player_obj->coords);
    MBCamera3Dto2D(&pos, &end);
    end.y -= 48.0f;
    scale = (end.x - start.x) / 40.0f; // from here on the x step
    dy = (end.y - start.y) / 40.0f;
    for (i = 0; i < 40; i++) {
        start.x += scale;
        start.y += dy;
        SprPosSet(sprite->spriteGroup, 0, start.x, start.y - 16.0f - sindf(i * 180 / 40) * 80.0f);
        HuPrcVSleep();
    }
    SprAttrSet(sprite->spriteGroup, 0, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x15);
    SprAnimSet(sprite->spriteGroup, 1, sprite->model[1], 0);
    SprPosSet(sprite->spriteGroup, 1, end.x, end.y - 16.0f);
    SprPrioSet(sprite->spriteGroup, 1, 10);
    SprAttrSet(sprite->spriteGroup, 1, HUSPR_ATTR_XLU);
    HuSprAnmModeSet(sprite->spriteGroup, 1, HUSPR_ANM_FRAMES);
    HuSprColorSet(sprite->spriteGroup, 1, 255, 255, 0);
    SprScaleSet(sprite->spriteGroup, 1, 2.0f, 2.0f);
    HuSprAnmSpeedSet(sprite->spriteGroup, 1, 4.0f);
    HuPrcSleep(2);
    switch (coasterWork.difficulty) {
        case COURSE_EASY:
            MBPlayerVibrate(-1, 3);
            break;
        case COURSE_NORMAL:
            MBPlayerVibrate(-1, 4);
            break;
        case COURSE_HARD:
            MBPlayerVibrate(-1, 5);
            break;
    }
    CharFXPlay(0xF5, gPlayers[0].character);
    MBVecForwardSet(&gPlayers[0].player_obj->rot);
    MBMotionSet(gPlayers[0].player_obj, 4, 0);
    HuPrcSleep(18);
    MBSprSetKill(sprite);
    HuPrcSleep(52);
    MBMotionShiftSet(gPlayers[0].player_obj, 0, 0, 10, 2);
    MBVecDirGet(&gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
}

// Toad throws the sign of a group of minigames that can now be bought: 0 is Item, 1 Battle.
void coasterFinal_ShopUnlockExec(s32 item) {
    Vec pos;
    Vec2f start;
    Vec2f end;
    s32 files[2] = { 0xA025D, 0xA025C };
    MBSprSet *sprite;
    void *data;
    f32 scale;
    f32 dy;
    s32 i;

    HuAudFXPlay(0x355);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 3, 0, 10, 0);
    HuPrcSleep(10);
    sprite = MBSprSetCreate(2, 0);
    data = DataRead(files[item]);
    sprite->model[0] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x14);
    sprite->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprite->spriteGroup, 0, sprite->model[0], 0);
    SprPrioSet(sprite->spriteGroup, 0, 10);
    SprAttrSet(sprite->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprScaleSet(sprite->spriteGroup, 0, 0.0f, 0.0f);
    HuVecCopy3F(&pos, &coasterFinal_SceneObjs[OBJ_TOAD]->coords);
    MBCamera3Dto2D(&pos, &start);
    start.y -= 48.0f;
    SprPosSet(sprite->spriteGroup, 0, start.x, start.y);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
        SprScaleSet(sprite->spriteGroup, 0, scale, scale);
        HuPrcVSleep();
    }
    SprScaleSet(sprite->spriteGroup, 0, 1.0f, 1.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 1, 0, 10, 2);
    HuVecCopy3F(&pos, &gPlayers[0].player_obj->coords);
    MBCamera3Dto2D(&pos, &end);
    end.y -= 48.0f;
    scale = (end.x - start.x) / 40.0f;
    dy = (end.y - start.y) / 40.0f;
    for (i = 0; i < 40; i++) {
        start.x += scale;
        start.y += dy;
        SprPosSet(sprite->spriteGroup, 0, start.x, start.y - 16.0f - sindf(i * 180 / 40) * 80.0f);
        HuPrcVSleep();
    }
    SprAttrSet(sprite->spriteGroup, 0, HUSPR_ATTR_DISPOFF);
    MBPlayerVibrate(-1, 3);
    HuAudFXPlay(0x37D);
    SprAnimSet(sprite->spriteGroup, 1, sprite->model[1], 0);
    SprPosSet(sprite->spriteGroup, 1, end.x, end.y - 16.0f);
    SprPrioSet(sprite->spriteGroup, 1, 10);
    SprAttrSet(sprite->spriteGroup, 1, HUSPR_ATTR_XLU);
    HuSprAnmModeSet(sprite->spriteGroup, 1, HUSPR_ANM_FRAMES);
    HuSprColorSet(sprite->spriteGroup, 1, 255, 255, 0);
    SprScaleSet(sprite->spriteGroup, 1, 2.0f, 2.0f);
    HuSprAnmSpeedSet(sprite->spriteGroup, 1, 4.0f);
    HuPrcSleep(20);
    MBSprSetKill(sprite);
}

// Words of Toad after the easy course.
void coasterFinal_EndEasy(void) {
    char name[8];

    HuAudFXPlay(0x11F);
    coasterFinal_MesExec(0x595, 0, 60);
    coasterFinal_CourseCoinExec();
    coasterFinal_BonusCoinExec();
    SET_NAME(name);
    coasterFinal_MesInsertExec(0x596, 0, 60, name, NULL);
}

// Words of Toad after the normal course.
void coasterFinal_EndNormal(void) {
    HuAudFXPlay(0x11F);
    coasterFinal_MesExec(0x597, 0, 60);
    coasterFinal_CourseCoinExec();
    if (!_CheckFlag(FLAG_COASTER_NORMAL_CLEAR)) {
        coasterFinal_MesExec(0x598, 0, 60);
        coasterFinal_ShopUnlockExec(0);
        coasterFinal_MesExec(0x599, 0, 60);
    }
    coasterFinal_BonusCoinExec();
    coasterFinal_MesExec(coasterFinal_EndMesTbl[gPlayers[0].character], 0, 60);
    coasterFinal_MesExec(0x5A0, 0, 60);
}

// On the Hard Course the Toad is a fake: the real one comes, and the Baby Bowser Bunch wants a game of Shell Shocked.
void coasterFinal_FakeToadExec(void) {
    char name[8];
    char text[8];
    Vec rot;
    Process *proc;
    Object *smoke;
    s16 window;
    f32 angle;
    f32 scale;
    s32 i;

    SET_NAME(name);
    HuAudFXPlay(0x11F);
    switch (rand8() & 3) {
        case 0:
            window = coasterFinal_MesInsertOpen(0x5A1, 0, 60, name, NULL);
            break;
        case 1:
            sprintf(text, "%d", coasterWork.lives + 1);
            window = coasterFinal_MesInsertOpen(0x5A2, 0, 60, name, text);
            break;
        case 2:
            sprintf(text, "%d", coasterWork.coins + 1);
            window = coasterFinal_MesInsertOpen(0x5A3, 0, 60, name, text);
            break;
        default:
            SET_NAME(text);
            window = coasterFinal_MesInsertOpen(0x5A4, 0, 60, name, text);
            break;
    }
    MBWinInputTextWait(window, 0);
    HuWinData[window].stat = 1;
    HuPrcVSleep();
    MBWinInputTextWait(window, 0);
    HuWinData[window].stat = 1;
    HuPrcVSleep();
    MBWinInputTextWait(window, 0);
    HuWinData[window].stat = 1;
    HuPrcVSleep();
    HuAudFXPlay(0x120);
    MBWinInputTextWait(window, 0);
    MBWinSpinClose(window);
    window = coasterFinal_MesInsertOpen(0x5A5, 0, 60, NULL, NULL);
    coasterFinal_WinPadSet(window);
    HuWinChoiceWait(window, 0, 1);
    MBWinSpinClose(window);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_TOAD], 0, 0, 10, 2);
    coasterFinal_SceneObjs[OBJ_REAL_TOAD] = MBModelCreate(0xA7, coasterFinal_ToadMotions);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_REAL_TOAD]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_REAL_TOAD]->coords, &coasterFinal_RealToadStartPos);
    MBVecDirGet(&coasterFinal_SceneObjs[OBJ_REAL_TOAD]->coords, &gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_REAL_TOAD]->rot);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_REAL_TOAD]->scale, 0.8f, 0.8f, 0.8f);
    MBTweenMoveCreate(0, &coasterFinal_RealToadGoalPos, 20, coasterFinal_SceneObjs[OBJ_REAL_TOAD]);
    HuPrcSleep(20);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_REAL_TOAD], 1, 2);
    MBVecDirGet(&gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_REAL_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    MBVecDirGet(&gPlayers[1].player_obj->coords, &coasterFinal_SceneObjs[OBJ_REAL_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuAudSeqFadeOut(120);
    HuAudFXPlay(0x11E);
    coasterFinal_MesInsertExec(0x5A6, 30, 60, name, NULL);
    MBMotionShiftSet(coasterFinal_SceneObjs[OBJ_REAL_TOAD], 0, 0, 10, 2);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_TOAD], 1, 2);
    MBVecDirGet(&gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    MBVecDirGet(&gPlayers[1].player_obj->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords, &rot);
    proc = MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    coasterFinal_MesExec(0x5A7, -30, 60);
    MBTweenMoveCreate(0, &coasterFinal_PlayerSidePos[0], 10, gPlayers[0].player_obj);
    MBTweenMoveCreate(0, &coasterFinal_PlayerSidePos[1], 10, gPlayers[1].player_obj);
    MBTweenMoveCreate(0, &coasterFinal_RealToadOutPos, 10, coasterFinal_SceneObjs[OBJ_REAL_TOAD]);
    MBMotionSet(gPlayers[0].player_obj, 1, 6);
    MBMotionSet(gPlayers[1].player_obj, 1, 6);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_REAL_TOAD], 1, 6);
    HuAudFXPlay(0x36C);
    smoke = MBModelCreate(0x6F, NULL);
    HuVecCopy3F(&smoke->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->coords);
    smoke->coords.z += 200.0f;
    smoke->coords.y += 70.0f;
    smoke->coords.x += 80.0f;
    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    MBMotionSet(gPlayers[0].player_obj, 0, 2);
    MBMotionSet(gPlayers[1].player_obj, 0, 2);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_REAL_TOAD], 0, 2);
    MBModelKill(coasterFinal_SceneObjs[OBJ_TOAD]);
    coasterFinal_SceneObjs[OBJ_TOAD] = NULL;
    for (i = 0; i < 3; i++) {
        MBModelDispOn(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]);
        MBVecDirGet(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->coords, &gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->rot);
    }
    for (; scale >= 1.0f; scale -= 1.0) {
        HuVecCopyXYZ(&smoke->scale, scale, scale, scale);
        HuMtxRotZF(HmfModelData[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    MBModelKill(smoke);
    PlayMusic(0x3D);
    HuAudFXPlay(0x455);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER], 0, 2);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1], 0, 2);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2], 0, 2);
    coasterFinal_MesInsertExec(0x5A8, 0, 60, name, NULL);
}

// What follows after the last minigame: prize, or the question to try again.
void coasterFinal_LastGameResult(void) {
    Vec rot;
    char name[8];
    Vec seats[2];
    Process *proc;
    s16 window;
    s32 answer;
    s32 message;
    s32 i;

    for (i = 0; i < 3; i++) {
        coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i] = MBModelCreate(0x7B, coasterFinal_BabyBowserMotions);
        MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]);
        HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->coords, &coasterFinal_BabyBowserPos[i]);
    }
    coasterFinal_SceneObjs[OBJ_CAR] = MBModelCreate(0xAB, NULL);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_CAR]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_CAR]->coords, &coasterFinal_CarGoalPos);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_CAR]->rot, -1.0f, 0.0f, 0.0f);
    Hu3DMotionAttrChange(coasterFinal_SceneObjs[OBJ_CAR]->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    coasterFinal_SceneObjs[OBJ_TOAD] = MBModelCreate(0xA7, coasterFinal_ToadMotions);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_TOAD]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_TOAD]->coords, &coasterFinal_RealToadOutPos);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_TOAD]->scale, 0.8f, 0.8f, 0.8f);
    for (i = 0; i < 2; i++) {
        MBPlayerModelCreate(i, coasterFinal_PlayerMotionTbl[gPlayers[i].character], 2);
        HuVecCopy3F(&gPlayers[i].player_obj->coords, &coasterFinal_PlayerSidePos[i]);
        HuVecCopyXYZ(&gPlayers[i].player_obj->rot, -1.0f, 0.0f, 0.0f);
    }
    MBVecDirGet(&coasterFinal_SceneObjs[OBJ_TOAD]->coords, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER]->coords, &coasterFinal_SceneObjs[OBJ_TOAD]->rot);
    for (i = 0; i < 3; i++) {
        MBVecDirGet(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->coords, &gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->rot);
    }
    if (gPlayers[0].coins_mg_bonus != 0) {
        PlayMusic(16);
    }
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    if (gPlayers[0].coins_mg_bonus != 0) {
        HuAudFXPlay(0x455);
        coasterFinal_MesExec(0x5B8, 0, 60);
        MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER], 0, 2);
        MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1], 0, 2);
        MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2], 0, 2);
        HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER]->rot, -1.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->rot, -1.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]->rot, -1.0f, 0.0f, 0.0f);
        MBTweenMoveCreate(0, &coasterFinal_BabyBowserOutPos[0], 60, coasterFinal_SceneObjs[OBJ_BABY_BOWSER]);
        MBTweenMoveCreate(0, &coasterFinal_BabyBowserOutPos[1], 60, coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]);
        MBTweenMoveCreate(0, &coasterFinal_BabyBowserOutPos[2], 60, coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]);
        HuPrcSleep(30);
        MBModelKill(coasterFinal_SceneObjs[OBJ_BABY_BOWSER]);
        MBModelKill(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]);
        MBModelKill(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]);
        coasterFinal_SceneObjs[OBJ_BABY_BOWSER] = NULL;
        coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1] = NULL;
        coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2] = NULL;
        MBMotionSet(coasterFinal_SceneObjs[OBJ_TOAD], 1, 2);
        MBTweenMoveCreate(0, &coasterFinal_ToadGoalPos, 30, coasterFinal_SceneObjs[OBJ_TOAD]);
        HuPrcSleep(20);
        MBTweenMoveCreate(0, &coasterFinal_PlayerPos[0], 10, gPlayers[0].player_obj);
        MBTweenMoveCreate(0, &coasterFinal_PlayerPos[1], 10, gPlayers[1].player_obj);
        MBMotionSet(gPlayers[0].player_obj, 1, 2);
        MBMotionSet(gPlayers[1].player_obj, 1, 2);
        HuPrcSleep(10);
        MBMotionSet(gPlayers[0].player_obj, 0, 2);
        MBMotionSet(gPlayers[1].player_obj, 0, 2);
        MBVecDirGet(&coasterFinal_SceneObjs[OBJ_TOAD]->coords, &gPlayers[0].player_obj->coords, &rot);
        proc = MBVecTurnCreate(&coasterFinal_SceneObjs[OBJ_TOAD]->rot, &rot, &coasterFinal_SceneObjs[OBJ_TOAD]->rot, 10);
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcChildWatch();
        HuAudFXPlay(0x11F);
        SET_NAME(name);
        coasterFinal_MesInsertExec(0x5B9, 0, 60, name, NULL);
        coasterFinal_CourseCoinExec();
        if (!_CheckFlag(FLAG_COASTER_HARD_CLEAR)) {
            coasterFinal_MesExec(0x5BA, 0, 60);
            coasterFinal_ShopUnlockExec(1);
            coasterFinal_MesExec(0x5BB, 0, 60);
        }
        coasterFinal_BonusCoinExec();
        coasterFinal_MesExec(coasterFinal_WinMesTbl[gPlayers[0].character], 0, 60);
        coasterFinal_MesExec(0x5C2, 0, 60);
        coasterFinal_CourseClearF = 1;
        ADD_COINS(1000);
        coaster_FlagSet(3);
        _SetFlag(FLAG_COASTER_HARD_CLEAR);
    } else {
        PlayMusic(0x3D);
        HuAudFXPlay(0x455);
        MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER], 0, 2);
        MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1], 0, 2);
        MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2], 0, 2);
        if (coasterFinalCnt < 4) {
            gPlayers[1].cpu_difficulty = 3;
            gPlayers[2].cpu_difficulty = 3;
            gPlayers[3].cpu_difficulty = 3;
            coasterFinal_MesExec(0x5A9, 0, 60);
            window = coasterFinal_MesInsertOpen(0x5AA, 0, 60, NULL, NULL);
            coasterFinal_WinPadSet(window);
            answer = HuWinChoiceWait(window, 0, 1);
            MBWinSpinClose(window);
            message = 0x5AB;
            if (answer == 0) {
                coasterFinal_MesExec(message, 0, 60);
                coasterFinal_LastGameF = 1;
                return;
            }
        } else if (coasterFinalCnt < 7) {
            gPlayers[1].cpu_difficulty = 2;
            gPlayers[2].cpu_difficulty = 2;
            gPlayers[3].cpu_difficulty = 2;
            coasterFinal_MesExec(0x5AC, 0, 60);
            window = coasterFinal_MesInsertOpen(0x5AD, 0, 60, NULL, NULL);
            coasterFinal_WinPadSet(window);
            answer = HuWinChoiceWait(window, 0, 1);
            MBWinSpinClose(window);
            message = 0x5AE;
            if (answer == 0) {
                coasterFinal_MesExec(message, 0, 60);
                coasterFinal_LastGameF = 1;
                return;
            }
        } else if (coasterFinalCnt < 10) {
            gPlayers[1].cpu_difficulty = 1;
            gPlayers[2].cpu_difficulty = 1;
            gPlayers[3].cpu_difficulty = 1;
            coasterFinal_MesExec(0x5AF, 0, 60);
            window = coasterFinal_MesInsertOpen(0x5B0, 0, 60, NULL, NULL);
            coasterFinal_WinPadSet(window);
            answer = HuWinChoiceWait(window, 0, 1);
            MBWinSpinClose(window);
            message = 0x5B1;
            if (answer == 0) {
                coasterFinal_MesExec(message, 0, 60);
                coasterFinal_LastGameF = 1;
                return;
            }
        } else {
            gPlayers[1].cpu_difficulty = 0;
            gPlayers[2].cpu_difficulty = 0;
            gPlayers[3].cpu_difficulty = 0;
            coasterFinal_MesExec(0x5B2, 0, 60);
            window = coasterFinal_MesInsertOpen(0x5B3, 0, 60, NULL, NULL);
            coasterFinal_WinPadSet(window);
            answer = HuWinChoiceWait(window, 0, 1);
            MBWinSpinClose(window);
            message = 0x5B4;
            if (answer == 0) {
                coasterFinal_MesExec(message, 0, 60);
                coasterFinal_LastGameF = 1;
                return;
            }
        }
        window = coasterFinal_MesInsertOpen(0x5B5, 0, 60, NULL, NULL);
        coasterFinal_WinPadSet(window);
        answer = HuWinChoiceWait(window, 0, 1);
        MBWinSpinClose(window);
        if (answer == 0) {
            coasterFinal_MesExec(0x5B6, 0, 60);
            SEAT_POS(&seats[0], coasterFinal_SceneObjs[OBJ_CAR], -47.7895f);
            SEAT_POS(&seats[1], coasterFinal_SceneObjs[OBJ_CAR], 41.230003f);
            MBModelJumpSet(gPlayers[0].player_obj, 60.0f, -4.5f);
            MBModelJumpSet(gPlayers[1].player_obj, 60.0f, -4.5f);
            MBTweenMoveCreate(0, &seats[0], 24, gPlayers[0].player_obj);
            MBTweenMoveCreate(0, &seats[1], 24, gPlayers[1].player_obj);
            MBMotionSet(gPlayers[0].player_obj, 3, 0);
            MBMotionSet(gPlayers[1].player_obj, 3, 0);
            HuVecCopyXYZ(&rot, -1.0f, 0.0f, 0.0f);
            proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 24);
            HuPrcChildLink(HuPrcCurrentGet(), proc);
            proc = MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 24);
            HuPrcChildLink(HuPrcCurrentGet(), proc);
            HuPrcChildWatch();
            MBMotionShiftSet(gPlayers[0].player_obj, 0, 0, 10, 2);
            MBMotionShiftSet(gPlayers[1].player_obj, 0, 0, 10, 2);
            MBModelHookSet(coasterFinal_SceneObjs[OBJ_CAR], "point1", gPlayers[0].player_obj->omObj1->model[0]);
            MBModelHookSet(coasterFinal_SceneObjs[OBJ_CAR], "point2", gPlayers[1].player_obj->omObj1->model[0]);
            HuPrcSleep(10);
            MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER], 1, 2);
            MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1], 1, 2);
            MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2], 1, 2);
            MBTweenMoveCreate(0, &coasterFinal_BabyBowserEdgePos[0], 10, coasterFinal_SceneObjs[OBJ_BABY_BOWSER]);
            MBTweenMoveCreate(0, &coasterFinal_BabyBowserEdgePos[1], 10, coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]);
            MBTweenMoveCreate(0, &coasterFinal_BabyBowserEdgePos[2], 10, coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]);
            HuPrcSleep(10);
            MBPlayerVibrate(-1, 5);
            MBPlayerPosMoveCreate(&coasterFinal_SceneObjs[OBJ_CAR]->coords, &coasterFinal_CarStartPos, &coasterFinal_SceneObjs[OBJ_CAR]->coords, 10);
            HuPrcSleep(20);
            coasterFinal_MusicFadeF = 0;
        } else {
            coasterFinal_MesExec(message, 0, 60);
            coasterFinal_LastGameF = 1;
        }
    }
}

// The player gave up before and comes again: the Baby Bowsers still wait.
void coasterFinal_ReturnExec(void) {
    Vec rot;
    Process *proc;
    s32 i;

    for (i = 0; i < 3; i++) {
        coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i] = MBModelCreate(0x7B, coasterFinal_BabyBowserMotions);
        MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]);
        HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->coords, &coasterFinal_BabyBowserPos[i]);
        HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + i]->rot, 1.0f, 0.0f, 0.0f);
    }
    coasterFinal_SceneObjs[OBJ_CAR] = MBModelCreate(0xAB, NULL);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_CAR]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_CAR]->coords, &coasterFinal_CarStartPos);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_CAR]->rot, -1.0f, 0.0f, 0.0f);
    coasterFinal_SceneObjs[OBJ_TOAD] = MBModelCreate(0xA7, coasterFinal_ToadMotions);
    MBModelTempAllocFree(coasterFinal_SceneObjs[OBJ_TOAD]);
    HuVecCopy3F(&coasterFinal_SceneObjs[OBJ_TOAD]->coords, &coasterFinal_RealToadOutPos);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_TOAD]->rot, 0.0f, 0.0f, -1.0f);
    HuVecCopyXYZ(&coasterFinal_SceneObjs[OBJ_TOAD]->scale, 0.8f, 0.8f, 0.8f);
    for (i = 0; i < 2; i++) {
        MBPlayerModelCreate(i, coasterFinal_PlayerMotionTbl[gPlayers[i].character], 2);
        HuVecCopyXYZ(&gPlayers[i].player_obj->rot, -1.0f, 0.0f, 0.0f);
        gPlayers[i].player_obj->flags |= 1;
    }
    MBModelHookSet(coasterFinal_SceneObjs[OBJ_CAR], "point1", gPlayers[0].player_obj->omObj1->model[0]);
    MBModelHookSet(coasterFinal_SceneObjs[OBJ_CAR], "point2", gPlayers[1].player_obj->omObj1->model[0]);
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0x456);
    proc = MBPlayerPosMoveCreate(&coasterFinal_SceneObjs[OBJ_CAR]->coords, &coasterFinal_CarGoalPos, &coasterFinal_SceneObjs[OBJ_CAR]->coords, 30);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    HuAudFXPlay(0x451);
    MBPlayerVibrate(-1, 2);
    Hu3DMotionAttrChange(coasterFinal_SceneObjs[OBJ_CAR]->omObj1->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    SEAT_POS(&gPlayers[0].player_obj->coords, coasterFinal_SceneObjs[OBJ_CAR], -47.7895f);
    SEAT_POS(&gPlayers[1].player_obj->coords, coasterFinal_SceneObjs[OBJ_CAR], 41.230003f);
    gPlayers[0].player_obj->flags &= ~1;
    gPlayers[1].player_obj->flags &= ~1;
    HuPrcVSleep();
    MBModelHookReset(gPlayers[0].player_obj->omObj1->model[0]);
    MBModelHookReset(gPlayers[1].player_obj->omObj1->model[0]);
    HuPrcVSleep();
    MBModelJumpSet(gPlayers[0].player_obj, 60.0f, -4.5f);
    MBModelJumpSet(gPlayers[1].player_obj, 60.0f, -4.5f);
    MBTweenMoveCreate(0, &coasterFinal_PlayerSidePos[0], 24, gPlayers[0].player_obj);
    MBTweenMoveCreate(0, &coasterFinal_PlayerSidePos[1], 24, gPlayers[1].player_obj);
    MBMotionSet(gPlayers[0].player_obj, 3, 0);
    MBMotionSet(gPlayers[1].player_obj, 3, 0);
    MBVecForwardSet(&rot);
    proc = MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 24);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 24);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    MBMotionShiftSet(gPlayers[0].player_obj, 0, 0, 10, 2);
    MBMotionShiftSet(gPlayers[1].player_obj, 0, 0, 10, 2);
    MBVecDirGet(&gPlayers[0].player_obj->coords, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->coords, &rot);
    MBVecTurnCreate(&gPlayers[0].player_obj->rot, &rot, &gPlayers[0].player_obj->rot, 10);
    MBVecDirGet(&gPlayers[1].player_obj->coords, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->coords, &rot);
    MBVecTurnCreate(&gPlayers[1].player_obj->rot, &rot, &gPlayers[1].player_obj->rot, 10);
    MBVecDirGet(&coasterFinal_SceneObjs[OBJ_TOAD]->coords, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->coords, &rot);
    MBVecTurnCreate(&coasterFinal_SceneObjs[OBJ_TOAD]->rot, &rot, &coasterFinal_SceneObjs[OBJ_TOAD]->rot, 10);
    MBVecDirGet(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER]->coords, &gPlayers[0].player_obj->coords, &rot);
    MBVecTurnCreate(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER]->rot, &rot, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER]->rot, 10);
    MBVecDirGet(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->coords, &gPlayers[0].player_obj->coords, &rot);
    MBVecTurnCreate(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->rot, &rot, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1]->rot, 10);
    MBVecDirGet(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]->coords, &gPlayers[0].player_obj->coords, &rot);
    MBVecTurnCreate(&coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]->rot, &rot, &coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2]->rot, 10);
    HuPrcSleep(10);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER], 0, 2);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 1], 0, 2);
    MBMotionSet(coasterFinal_SceneObjs[OBJ_BABY_BOWSER + 2], 0, 2);
    HuAudFXPlay(0x455);
    coasterFinal_MesExec(0x5B7, 0, 60);
}

// Picks the scene by difficulty and by what happened before.
void coasterFinal_Main(void) {
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    switch (omovlevtno) {
        case 0:
            switch (coasterWork.difficulty) {
                case COURSE_EASY:
                    coasterFinal_ArriveExec();
                    coasterFinal_EndEasy();
                    coasterFinal_CourseClearF = 1;
                    ADD_COINS(100);
                    coaster_FlagSet(1);
                    _SetFlag(FLAG_COASTER_EASY_CLEAR);
                    break;
                case COURSE_NORMAL:
                    coasterFinal_ArriveExec();
                    coasterFinal_EndNormal();
                    coasterFinal_CourseClearF = 1;
                    ADD_COINS(500);
                    coaster_FlagSet(2);
                    _SetFlag(FLAG_COASTER_NORMAL_CLEAR);
                    break;
                case COURSE_HARD:
                    if (coaster_FlagCheck(FLAG_FAKE_TOAD) != 0) {
                        coasterFinal_ReturnExec();
                    } else {
                        coaster_FlagSet(FLAG_FAKE_TOAD);
                        coasterFinal_ArriveExec();
                        coasterFinal_FakeToadExec();
                    }
                    coasterFinal_LastGameF = 1;
                    break;
            }
            break;
        case 1:
            coasterFinal_LastGameResult();
            break;
    }
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and goes to the next overlay.
void coasterFinal_ExitWait(omObjData *obj) {
    s16 minigameOverlayID;

    if (WipeStatGet() == 0) {
        if (coasterFinal_CourseClearF != 0) {
            coaster_FlagClear(0);
            _ClearFlag(FLAG_BOARD_SAVED);
            SLSaveCoaster();
            SLSaveCoasterBackup();
            coaster_OvlEnd();
        }
        coasterFinal_BackKill();
        coasterFinal_ObjKill();
        HuWinAllKill();
        MBSprSetCloseAll();
        if (coasterFinal_LastGameF != 0) {
            _SetFlag(FLAG_COASTER_LAST_GAME);
            coasterFinalCnt++;
            GWMgNoSet(MG_SHELL_SHOCKED + 1);
            minigameOverlayID = MgExplanationOvlGet(GwSystem.chosenMinigameIndex);
            omOvlCallEx(minigameOverlayID, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
            omOvlHisChg(1, OVL_COASTER_FINAL, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
            return;
        }
        _ClearFlag(FLAG_COASTER_LAST_GAME);
        omOvlReturnEx(1);
    }
}

// Fades out once the scene is over.
void coasterFinal_ExitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 16);
        if (coasterFinal_MusicFadeF != 0) {
            HuAudSeqFadeOut(60);
        }
        obj->func = coasterFinal_ExitWait;
    }
}

// Clears the lists of figures and sprites.
void coasterFinal_ObjInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    MBTweenInit();
}

// Removes the figures and sprites.
void coasterFinal_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    for (i = 0; i < 8; i++) {
        if (coasterFinal_Models[i] != -1) {
            Hu3DModelKill(coasterFinal_Models[i]);
            coasterFinal_Models[i] = -1;
        }
        if (coasterFinal_SceneObjs[i] != NULL) {
            MBModelKill(coasterFinal_SceneObjs[i]);
            coasterFinal_SceneObjs[i] = NULL;
        }
        if (coasterFinal_WorkObjs[i] != NULL) {
            omDelObj(coasterFinal_WorkObjs[i]);
            coasterFinal_WorkObjs[i] = NULL;
        }
    }
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
    MBTweenStoppedKill();
}

// Sets the camera and loads the background.
void coasterFinal_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBBackLoad(coasterFinal_BackTbl[coasterWork.difficulty]);
}

// Frees the background.
void coasterFinal_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
