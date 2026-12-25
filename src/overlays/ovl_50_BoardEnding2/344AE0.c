/*
 * The ending of Horror Land: Bowser turns a Koopa Troopa into a frog, duels with the hero in magic and becomes a frog
 * himself.
 * The hero is the winner of the board. Every scene is a function; they run one after the other.
 */
#include "common.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_50.h"
#include "game/careffect.h"
#include "game/effect.h"

/* a flash that sends out rings of light */
typedef struct FlashWork {
    /* 0x000 */ u16 mode; /* bit 0: more rings, bit 1: the rings fly away */
    /* 0x002 */ u16 count;
    /* 0x004 */ s16 file;
    /* 0x006 */ s16 models[8];
    /* 0x016 */ s16 sprites[8];
    /* 0x026 */ u16 active[8];
    /* 0x038 */ f32 length;
    /* 0x03C */ f32 scale[8];
    /* 0x05C */ f32 dist[8];
    /* 0x07C */ Vec pos[8];
    /* 0x0DC */ Vec start;
    /* 0x0E8 */ Vec dir;
    /* 0x0F4 */ f32 angle;
    /* 0x0F8 */ f32 speed;
    /* 0x0FC */ f32 scaleStep;
    /* 0x100 */ u16 timer;
    /* 0x102 */ s16 interval; /* frames between two rings */
    /* 0x104 */ f32 scaleStart;
    /* 0x108 */ f32 scaleEnd;
} FlashWork; // sizeof 0x10C

extern s32 *boardEnding2_HorrorMotionTbl[6]; // motions of each character
extern s32 boardEnding2_HorrorGuideMotions[3]; // motions of the guide
extern s32 boardEnding2_HorrorKoopaMotions[14]; // motions of the Koopa Troopa
extern s32 boardEnding2_HorrorBowserMotions[7]; // motions of Bowser
extern s32 boardEnding2_HorrorGuideFaceFile[2]; // faces of the guide
extern s32 boardEnding2_HorrorKoopaFace; // face of the Koopa Troopa
extern s32 boardEnding2_HorrorBowserFaceFile1[2]; // faces of Bowser
extern s32 boardEnding2_HorrorBowserFaceFile2[3]; // faces of Bowser
extern s32 boardEnding2_HorrorFrogMotions[3]; // motions of the frog
extern ScenePath boardEnding2_HorrorKoopaPath; // way of the Koopa Troopa
extern ScenePath boardEnding2_HorrorGhostPath; // way of the ghost
extern ScenePath boardEnding2_HorrorBowserPath; // way of Bowser
extern ScenePath boardEnding2_HorrorShadowPath; // way of the shadow of the winner
extern s32 boardEnding2_HorrorGhostMotions[2]; // motions of the ghost
extern Vec boardEnding2_HorrorHeroPos; // place of the winner
extern Vec boardEnding2_HorrorGlowPos2[6]; // place of the glow in scene 2, by character
extern Vec boardEnding2_HorrorKoopaOutPos; // where the Koopa Troopa leaves
extern ScenePath boardEnding2_HorrorHeroPath3; // way of the winner in scene 3
extern Vec boardEnding2_HorrorBeamHitPos; // where the beams meet
extern Vec boardEnding2_HorrorGlowPos3[6]; // place of the glow in scene 3, by character
extern Vec boardEnding2_HorrorBowserPos4; // place of Bowser in scene 4
extern Vec boardEnding2_HorrorGlowPos5[6]; // place of the glow in scene 5, by character
extern Vec boardEnding2_HorrorGlowPos6[6]; // place of the glow in scene 6, by character
extern s16 boardEnding2_FlickerF; // on in every second frame
extern s16 boardEnding2_HorrorSe1; // sound that plays
extern s16 boardEnding2_HorrorSe2; // sound that plays
extern omObjData *boardEnding2_StaffLightObj; // light at the end of the staff of Bowser
extern omObjData *boardEnding2_StaffBeamObj; // beam from the staff
extern omObjData *boardEnding2_BeamHitObj; // light where the beam hits
extern omObjData *boardEnding2_ChangePuffObj; // puff over a figure that changes its frog
extern omObjData *boardEnding2_FlashObj; // the flash
extern Vec boardEnding2_KoopaPosSave; // place of the Koopa Troopa, kept for later
extern Vec boardEnding2_KoopaRotSave; // direction of the Koopa Troopa, kept for later

void boardEnding2_StaffLightCreate(f32 x, f32 y, f32 z);
void boardEnding2_StaffBeamCreate(f32 x, f32 y, f32 z, f32 rotZ);
void boardEnding2_BeamHitCreate(f32 x, f32 y, f32 z, u16 white);
void boardEnding2_ChangePuffCreate(f32 x, f32 y, f32 z);
void boardEnding2_FlashCreate(Vec *pos, Vec *dir, f32 length, s16 interval, u16 mode, f32 scaleStart, f32 scaleEnd, f32 speed, f32 angle);
void boardEnding2_HorrorMain(void);
void boardEnding2_HorrorInit(void);
void boardEnding2_HorrorScene1(void);
void boardEnding2_HorrorScene2(void);
void boardEnding2_HorrorScene3(void);
void boardEnding2_HorrorScene4(void);
void boardEnding2_HorrorScene5(void);
void boardEnding2_HorrorScene6(void);
void boardEnding2_HorrorScene7(void);
void boardEnding2_HorrorScene8(void);
void boardEnding2_HorrorScene9(void);
void boardEnding2_StaffLightKill(void);
void boardEnding2_StaffBeamKill(void);
void boardEnding2_BeamHitKill(void);
void boardEnding2_ChangePuffKill(void);
void boardEnding2_FlashMain(omObjData *obj);
void boardEnding2_FlashStop(void);
void boardEnding2_FlashKill(void);
void boardEnding2_FighterFlicker(void);

// Runs the scenes of the ending of Horror Land.
void boardEnding2_HorrorMain(void) {
    Hu3DMatColScale = 0.85f;
    Hu3DAmbColScale = 0.85f;
    MBPlayerModelKill(boardEnding2_HeroNo);
    HmfSprInit(16);
    boardEnding2_HorrorScene1();
    boardEnding2_HorrorScene2();
    boardEnding2_HorrorScene3();
    boardEnding2_HorrorScene4();
    boardEnding2_HorrorScene5();
    boardEnding2_HorrorScene6();
    boardEnding2_HorrorScene7();
    boardEnding2_HorrorScene8();
    boardEnding2_HorrorScene9();
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
}

// Loads the figures of the ending of Horror Land.
void boardEnding2_HorrorInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == boardEnding2_HeroNo) {
            MBPlayerModelCreate(i, boardEnding2_HorrorMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            if (boardEnding2_HeroNo == i) {
                Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            }
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    boardEnding2_GuideObj = MBModelFileCreate(0x80028, 0xD, 0.8f, 0.8f, boardEnding2_HorrorGuideMotions);
    MBGuideFaceCreate(boardEnding2_GuideObj, 2, 8, boardEnding2_HorrorGuideFaceFile[0]);
    Hu3DModelLightCreate(boardEnding2_GuideObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_GuideObj);
}

// Bowser changes a Koopa Troopa into a frog; the shadow of the winner appears.
void boardEnding2_HorrorScene1(void) {
    s32 spoken[2]; // Unused in the game: the second one is set, but never read
    Vec dir;
    Object *shadow;
    Object *shadow2;
    Object *ghost;
    Object *frog;
    Object *frog2;
    s32 window;
    s32 window2;
    s32 i;
    s16 alpha;
    s32 delay;
    s32 started;
    s32 count;
    f32 hop;

    MBBackLoad(19);
    alpha = 0;
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBModelKill(boardEnding2_GuideObj);
    boardEnding2_GuideObj = MBModelFileCreate(0x80028, 0xD, 0.8f, 0.8f, boardEnding2_HorrorGuideMotions);
    MBGuideFaceCreate(boardEnding2_GuideObj, 2, 8, boardEnding2_HorrorGuideFaceFile[0]);
    Hu3DModelLightCreate(boardEnding2_GuideObj->omObj1->model[0], 1);
    MBModelDispOff(boardEnding2_GuideObj);
    shadow = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow);
    shadow->coords.x = boardEnding2_HorrorShadowPath.start.x;
    shadow->coords.y = boardEnding2_HorrorShadowPath.start.y;
    shadow->coords.z = boardEnding2_HorrorShadowPath.start.z;
    shadow->flags |= 4;
    shadow2 = MBModelFileCreate(0xA018E, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(shadow2);
    shadow2->coords.x = boardEnding2_HorrorShadowPath.start.x;
    shadow2->coords.y = boardEnding2_HorrorShadowPath.start.y;
    shadow2->coords.z = boardEnding2_HorrorShadowPath.start.z;
    shadow2->flags |= 4;
    boardEnding2_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding2_HorrorKoopaMotions);
    HmfModelObjAttrSet(boardEnding2_KoopaObj->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(boardEnding2_KoopaObj->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(boardEnding2_KoopaObj->omObj1->model[0]);
    MBGuideFaceCreate(boardEnding2_KoopaObj, 2, 7, boardEnding2_HorrorKoopaFace);
    Hu3DModelLightCreate(boardEnding2_KoopaObj->omObj1->model[0], 1);
    boardEnding2_KoopaObj->coords.x = boardEnding2_HorrorKoopaPath.start.x;
    boardEnding2_KoopaObj->coords.y = boardEnding2_HorrorKoopaPath.start.y;
    boardEnding2_KoopaObj->coords.z = boardEnding2_HorrorKoopaPath.start.z;
    MBVecDirGet(&boardEnding2_KoopaObj->coords, &boardEnding2_HorrorKoopaPath.end, &boardEnding2_KoopaObj->rot);
    MBMotionSet(boardEnding2_KoopaObj, 11, 2);
    ghost = MBModelFileCreate(0x800C1, 0xD, 1.0f, 1.2f, boardEnding2_HorrorGhostMotions);
    MBMotionSet(ghost, 0, 2);
    ghost->coords.x = boardEnding2_HorrorGhostPath.start.x;
    ghost->coords.y = 0.0f;
    ghost->coords.z = boardEnding2_HorrorGhostPath.start.z;
    ghost->velocity.x = 275.0f;
    Hu3DModelColorChangeInit(ghost->omObj1->model[0]);
    Hu3DModelColorChangeInit(ghost->omObj2->model[0]);
    Hu3DModelTPLvlSet(ghost->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(ghost->omObj2->model[0], 0);
    MBVecDirGet(&ghost->coords, &boardEnding2_HorrorGhostPath.end, &ghost->rot);
    frog = MBModelFileCreate(0xA022D, 0xD, 1.0f, 1.3f, NULL);
    frog2 = MBModelFileCreate(0xA022D, 0xD, 1.0f, 1.3f, boardEnding2_HorrorFrogMotions);
    HmfModelObjAttrSet(frog->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(frog->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(frog->omObj1->model[0]);
    Hu3DMotionAttrChange(frog2->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    MBModelDispOff(frog);
    MBModelDispOff(frog2);
    boardEnding2_BowserObj = MBModelFileCreate(0x8005A, 0xD, 1.0f, 3.0f, boardEnding2_HorrorBowserMotions);
    HmfModelObjAttrSet(boardEnding2_BowserObj->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(boardEnding2_BowserObj->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(boardEnding2_BowserObj->omObj1->model[0]);
    MBGuideFaceCreate(boardEnding2_BowserObj, 2, 9, boardEnding2_HorrorBowserFaceFile2[0]);
    MBMotionSet(boardEnding2_BowserObj, 0, 2);
    MBModelTempAllocFree(boardEnding2_BowserObj);
    Hu3DModelLightCreate(boardEnding2_BowserObj->omObj1->model[0], 1);
    boardEnding2_BowserObj->coords.x = boardEnding2_HorrorBowserPath.start.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_HorrorBowserPath.start.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_HorrorBowserPath.start.z;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &boardEnding2_KoopaObj->coords, &boardEnding2_BowserObj->rot);
    MBModelDispOff(boardEnding2_BowserObj);
    boardEnding2_BowserItemModel = ModelRead3(0xA0231, 0x489);
    MBModelHookSet(boardEnding2_BowserObj, "item_hook", boardEnding2_BowserItemModel);
    Hu3DModelAttrChange(boardEnding2_BowserItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HmfLightStatSet(1, 1, 1);
    HmfLightDirSet(1, -37.0f, 8.0f, -113.0f);
    HmfLightStatSet(3, 1, 1);
    HmfLightDirSet(3, -5.0f, 109.0f, 48.0f);
    HmfLightColorSet(3, 60, 156, 255);
    HuAudFXPlay(0x3E9);
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    while (MBModelMoveStepKeep(boardEnding2_KoopaObj, &boardEnding2_HorrorKoopaPath.end, 6.0f) == 0) {
        HuPrcVSleep();
    }
    MBVecDirGet(&boardEnding2_KoopaObj->coords, &boardEnding2_HorrorGhostPath.end, &dir);
    dir.x = -dir.x;
    dir.z = -dir.z;
    MBMotionShiftSet(boardEnding2_KoopaObj, -1, 0, 8, 2);
    dir.x = dir.x * 500.0f + boardEnding2_HorrorGhostPath.end.x;
    dir.z = dir.z * 500.0f + boardEnding2_HorrorGhostPath.end.z;
    while (MBModelTurnStep(boardEnding2_KoopaObj, &dir, 5.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding2_KoopaObj, 4, 0, 8, 2);
    HuPrcSleep(15);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2E6);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 60, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2E6, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(30);
    HuWinKill(window);
    while (MBModelMoveStepKeep(ghost, &boardEnding2_HorrorGhostPath.end, 15.0f) == 0) {
        ghost->velocity.x -= 2.4166667f;
        alpha += 11;
        if (alpha > 255) {
            alpha = 255;
        }
        Hu3DModelTPLvlSet(ghost->omObj1->model[0], alpha);
        Hu3DModelTPLvlSet(ghost->omObj2->model[0], alpha);
        HuPrcVSleep();
    }
    HuAudFXPlay(0xEB);
    HuPrcSleep(15);
    MBMotionShiftSet(boardEnding2_KoopaObj, -1, 0, 4, 2);
    while (MBModelTurnStep(boardEnding2_KoopaObj, &ghost->coords, 20.0f) == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2E7);
    window = MBWinBlankCreate(50, 70, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2E7, -1, -1);
    MBMotionShiftSet(boardEnding2_KoopaObj, 7, 0, 2, 2);
    HuAudFXPlay(0xE7);
    HuPrcSleep(10);
    HuAudFXPlay(0xE7);
    HuPrcSleep(10);
    HuAudFXPlay(0xE7);
    HuPrcSleep(20);
    HuWinKill(window);
    MBMotionShiftSet(boardEnding2_KoopaObj, 3, 0, 4, 2);
    HuPrcSleep(20);
    PlayMusic(0x3C);
    for (i = 0; i < 15; i++) {
        alpha -= 16;
        Hu3DModelTPLvlSet(ghost->omObj1->model[0], alpha);
        Hu3DModelTPLvlSet(ghost->omObj2->model[0], alpha);
        HuPrcVSleep();
    }
    MBModelKill(ghost);
    MBModelDispOn(boardEnding2_BowserObj);
    Hu3DModelAttrChange(boardEnding2_BowserItemModel, HU3D_ATTR_DISPOFF, 0);
    while (MBModelMoveStepKeep(boardEnding2_BowserObj, &boardEnding2_HorrorBowserPath.end, 20.0f) == 0) {
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2E8);
    window = MBWinBlankCreate(80, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2E8, -1, -1);
    HuAudFXPlay(0x124);
    HuPrcSleep(20);
    MBMotionShiftSet(boardEnding2_KoopaObj, -1, 0, 4, 2);
    HuPrcSleep(15);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2E9);
    window2 = MBWinBlankCreate(110, 80, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x2E9, -1, -1);
    HuAudFXPlay(0xE7);
    HuPrcSleep(15);
    while (MBModelTurnStep(boardEnding2_KoopaObj, &boardEnding2_BowserObj->coords, 15.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(boardEnding2_BowserObj, 1, 0);
    HuPrcSleep(20);
    HuWinKill(window);
    HuWinKill(window2);
    MBMotionShiftSet(boardEnding2_KoopaObj, 7, 0, 2, 2);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2EA);
    window = MBWinBlankCreate(140, 80, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2EA, -1, -1);
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    HuAudFXPlay(0xE7);
    HuPrcSleep(10);
    HuAudFXPlay(0xE7);
    HuPrcSleep(10);
    HuWinKill(window);
    MBMotionShiftSet(boardEnding2_KoopaObj, 3, 0, 2, 2);
    HuAudFXPlay(0xE7);
    HuPrcSleep(15);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2EB);
    window = MBWinBlankCreate(100, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2EB, -1, -1);
    HuAudFXPlay(0x123);
    MBMotionShiftSet(boardEnding2_BowserObj, 3, 0, 4, 0);
    HuPrcSleep(19);
    HuAudFXPlay(0x3DB);
    boardEnding2_StaffLightCreate(boardEnding2_BowserObj->coords.x + 230.0f, boardEnding2_BowserObj->coords.y + 355.0f, boardEnding2_BowserObj->coords.z + 200.0f);
    HuPrcSleep(10);
    HuWinKill(window);
    boardEnding2_StaffBeamCreate(boardEnding2_BowserObj->coords.x + 230.0f, boardEnding2_BowserObj->coords.y + 355.0f, boardEnding2_BowserObj->coords.z + 200.0f, -66.0f);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 50.0f, 91.0f, -59.0f);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 251, 20, 251);
    for (i = 0; i < 10; i++) {
        boardEnding2_StaffBeamObj->scale.x += 0.4f;
        HuPrcVSleep();
    }
    boardEnding2_BeamHitCreate(boardEnding2_KoopaObj->coords.x, boardEnding2_KoopaObj->coords.y + 45.0f, boardEnding2_KoopaObj->coords.z, 0);
    Hu3DModelLightDirSet(boardEnding2_KoopaObj->omObj1->model[0], 42.0f, 21.0f, 110.0f);
    Hu3DModelLightColorSet(boardEnding2_KoopaObj->omObj1->model[0], 251, 20, 251);
    HuPrcSleep(45);
    // original bug: the number of the sound above was not kept, so this one is not set yet
    HuAudFXStop(boardEnding2_HorrorSe2);
    boardEnding2_BeamHitKill();
    boardEnding2_StaffBeamKill();
    boardEnding2_StaffLightKill();
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding2_KoopaObj->omObj1->model[0], 0, 0, 0);
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 4, 2);
    HuAudFXPlay(0x3DC);
    boardEnding2_ChangePuffCreate(boardEnding2_KoopaObj->coords.x + 70.0f, boardEnding2_KoopaObj->coords.y, boardEnding2_KoopaObj->coords.z + 150.0f);
    HuPrcSleep(5);
    frog->coords = boardEnding2_KoopaObj->coords;
    frog2->coords = frog->coords;
    frog->rot = boardEnding2_KoopaObj->rot;
    frog2->rot = frog->rot;
    boardEnding2_KoopaPosSave = boardEnding2_KoopaObj->coords;
    boardEnding2_KoopaRotSave = boardEnding2_KoopaObj->rot;
    for (i = 0; i < 11; i++) {
        Hu3DModelExplodeSet(boardEnding2_KoopaObj->omObj1->model[0], i * 0.07f, i, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        HuPrcVSleep();
    }
    MBModelKill(boardEnding2_KoopaObj);
    MBModelDispOn(frog);
    for (i = 0; i < 11; i++) {
        Hu3DModelExplodeSet(frog->omObj1->model[0], 1.0f - i * 0.07f, 10.0f - i, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        HuPrcVSleep();
    }
    MBModelKill(frog);
    MBModelDispOn(frog2);
    MBMotionSet(frog2, -1, 2);
    HuPrcSleep(15);
    MBMotionShiftSet(boardEnding2_BowserObj, 2, 0, 4, 2);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2EC);
    window = MBWinBlankCreate(180, 110, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2EC, -1, -1);
    HuAudFXPlay(0x3D8);
    HuPrcSleep(35);
    HuWinKill(window);
    while (MBModelMoveStepKeep(shadow, &boardEnding2_HorrorShadowPath.end, 10.0f) == 0) {
        MBModelMoveStepKeep(shadow2, &boardEnding2_HorrorShadowPath.end, 10.0f);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    delay = 30;
    spoken[0] = spoken[1] = 0;
    started = 0;
    MBMotionShiftSet(boardEnding2_BowserObj, -1, 0, 12, 2);
    MBGuideFaceSet(boardEnding2_BowserObj, boardEnding2_HorrorBowserFaceFile1[0]);
    while (TRUE) {
        count = 0;
        if (MBModelTurnStep(boardEnding2_BowserObj, &shadow->coords, 6.0f) != 0) {
            count = 1;
            if (spoken[0] == 0) {
                spoken[0] = 1;
                HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2ED);
                window = MBWinBlankCreate(120, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
                HuWinMesSet(window, 0x2ED, -1, -1);
                HuAudFXPlay(0x125);
            }
        }
        if (delay == 0) {
            if (started == 0) {
                MBMotionShiftSet(frog2, 0, 0, 4, 0);
                hop = 42.0f;
                started = 1;
            }
            frog2->velocity.x += hop;
            hop -= 6.5f;
            if (frog2->velocity.x < 0.0f) {
                frog2->velocity.x = 0.0f;
            }
            count += MBModelTurnStep(frog2, &shadow->coords, 10.0f) != 0;
        } else {
            delay--;
        }
        if (count == 2) {
            break;
        }
        HuPrcVSleep();
    }
    frog2->velocity.x = 0.0f;
    MBMotionShiftSet(frog2, -1, 0, 4, 2);
    HuPrcSleep(18);
    HuAudSeqFadeOut(120);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2EE);
    window2 = MBWinBlankCreate(126, 90, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window2, 0x2EE, -1, -1);
    HuAudFXPlay(0x3D8);
    HuPrcSleep(80);
    HuWinKill(window);
    HuWinKill(window2);
    boardEnding2_ChangePuffKill();
    MBModelKill(shadow);
    MBModelKill(shadow2);
    MBModelDispOff(boardEnding2_BowserObj);
    MBModelKill(frog2);
    Hu3DModelAttrChange(boardEnding2_BowserItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MBBackKill();
}

// The winner lifts the wand and rings of light fly out.
void boardEnding2_HorrorScene2(void) {
    Vec shift;
    Vec pos;
    Vec dir;
    Object *hero;
    s32 window;

    MBBackLoad(20);
    MBCameraNearFarSet(80.0f, 8000.0f);
    MBPlayerModelCreate(boardEnding2_HeroNo, boardEnding2_HorrorMotionTbl[HERO.character], 2);
    MBPlayerEyeMotionCreate(&HERO, 2, 11);
    MBModelTempAllocFree(HERO.player_obj);
    HERO.flags |= 2;
    Hu3DModelLightCreate(HERO.player_obj->omObj1->model[0], 1);
    hero = HERO.player_obj;
    MBMotionSet(hero, 5, 2);
    boardEnding2_HeroItemModel = ModelRead3(0xA0230, 0x489);
    Hu3DModelLightCreate(boardEnding2_HeroItemModel, 1);
    MBModelHookSet(hero, "item_hook", boardEnding2_HeroItemModel);
    hero->coords.x = boardEnding2_HorrorHeroPos.x;
    hero->coords.y = boardEnding2_HorrorHeroPos.y;
    hero->coords.z = boardEnding2_HorrorHeroPos.z;
    MBModelDispOn(hero);
    HmfLightDirSet(3, 7.0f, 53.0f, 107.0f);
    shift.x = 0.0f;
    shift.y = 105.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 3.0f, 1.0f, 8);
    PlayMusic(0x3B);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2EF);
    window = MBWinBlankCreate(45, 40, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, 0x2EF, -1, -1);
    HuAudFXPlay(0x3D8);
    HuPrcSleep(60);
    HuWinKill(window);
    MBCameraZoomPosMove(&shift, 1.0f, 1.4f, 8);
    MBMotionShiftSet(hero, 6, 0, 2, 0);
    HuPrcSleep(30);
    pos.x = hero->coords.x + boardEnding2_HorrorGlowPos2[HERO.character].x;
    pos.y = hero->coords.y + boardEnding2_HorrorGlowPos2[HERO.character].y;
    pos.z = hero->coords.z + boardEnding2_HorrorGlowPos2[HERO.character].z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_FlashCreate(&pos, &dir, 300.0f, 15, 0, 0.2f, 3.0f, 10.0f, MBVecAngleGet(&dir));
    boardEnding2_HorrorSe1 = HuAudFXPlay(0x3DA);
    Hu3DModelLightDirSet(hero->omObj1->model[0], 9.0f, -8.0f, 119.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 245, 245, 0);
    Hu3DModelLightDirSet(boardEnding2_HeroItemModel, 9.0f, -8.0f, 119.0f);
    Hu3DModelLightColorSet(boardEnding2_HeroItemModel, 245, 245, 0);
    HuPrcSleep(45);
    MBBackKill();
    boardEnding2_FlashKill();
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelLightColorSet(boardEnding2_HeroItemModel, 0, 0, 0);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
}

// The light changes the frog back; then Bowser and the winner fight with magic.
void boardEnding2_HorrorScene3(void) {
    Vec pos;
    Vec dir;
    Object *hero;
    Object *frog;
    s32 window;
    s32 i;
    s32 time; /* later: 1 when the player stands still */

    MBBackLoad(19);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(3, -5.0f, 109.0f, 48.0f);
    boardEnding2_KoopaObj = MBModelFileCreate(0x8008B, 0xD, 1.0f, 1.3f, boardEnding2_HorrorKoopaMotions);
    MBGuideFaceCreate(boardEnding2_KoopaObj, 2, 7, boardEnding2_HorrorKoopaFace);
    Hu3DModelLightCreate(boardEnding2_KoopaObj->omObj1->model[0], 1);
    boardEnding2_KoopaObj->scale.x = boardEnding2_KoopaObj->scale.y = boardEnding2_KoopaObj->scale.z = 0.5f;
    boardEnding2_KoopaObj->coords = boardEnding2_KoopaPosSave;
    boardEnding2_KoopaObj->rot = boardEnding2_KoopaRotSave;
    MBModelDispOff(boardEnding2_KoopaObj);
    hero = HERO.player_obj;
    frog = MBModelFileCreate(0xA022D, 0xD, 1.0f, 1.3f, boardEnding2_HorrorFrogMotions);
    HmfModelObjAttrSet(frog->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(frog->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(frog->omObj1->model[0]);
    frog->coords.x = boardEnding2_HorrorKoopaPath.end.x;
    frog->coords.y = boardEnding2_HorrorKoopaPath.end.y;
    frog->coords.z = boardEnding2_HorrorKoopaPath.end.z;
    MBVecDirGet(&frog->coords, &Hu3DCameraCur->pos, &frog->rot);
    MBVecDirGet(&boardEnding2_BowserObj->coords, &frog->coords, &boardEnding2_BowserObj->rot);
    MBModelDispOn(boardEnding2_BowserObj);
    Hu3DModelAttrChange(boardEnding2_BowserItemModel, HU3D_ATTR_DISPOFF, 0);
    pos.x = frog->coords.x + 40.0f;
    pos.y = frog->coords.y + 45.0f;
    pos.z = frog->coords.z + 80.0f;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_FlashCreate(&pos, &dir, 300.0f, 15, 0, 10.0f, 0.2f, 10.0f, MBVecAngleGet(&dir));
    MBVecDirGet(&frog->coords, &Hu3DCameraCur->pos, &dir);
    Hu3DModelLightDirSet(boardEnding2_KoopaObj->omObj1->model[0], dir.x, dir.y, dir.z);
    Hu3DModelLightColorSet(boardEnding2_KoopaObj->omObj1->model[0], 160, 160, 0);
    MBVecDirGet(&boardEnding2_BowserObj->coords, &Hu3DCameraCur->pos, &dir);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], dir.x, dir.y, dir.z);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 160, 160, 0);
    HuPrcSleep(45);
    boardEnding2_FlashStop();
    while (boardEnding2_FlashObj->work[1] == 1) {
        HuPrcVSleep();
    }
    boardEnding2_FlashKill();
    Hu3DModelLightColorSet(boardEnding2_KoopaObj->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 0, 0, 0);
    HuAudFXPlay(0x3DC);
    MBVecDirGet(&boardEnding2_KoopaObj->coords, &Hu3DCameraCur->pos, &boardEnding2_KoopaObj->rot);
    MBMotionSet(boardEnding2_KoopaObj, 9, 2);
    boardEnding2_ChangePuffCreate(frog->coords.x + 70.0f, frog->coords.y, frog->coords.z + 150.0f);
    HuPrcSleep(5);
    for (i = 0; i < 11; i++) {
        Hu3DModelExplodeSet(frog->omObj1->model[0], i * 0.1f, i, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        if (i >= 6) {
            MBModelDispOn(boardEnding2_KoopaObj);
            boardEnding2_KoopaObj->scale.x += 0.1f;
            boardEnding2_KoopaObj->scale.y += 0.1f;
            boardEnding2_KoopaObj->scale.z += 0.1f;
        }
        HuPrcVSleep();
    }
    MBModelKill(frog);
    HuPrcSleep(40);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2F0);
    window = MBWinBlankCreate(126, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2F0, -1, -1);
    HuAudFXPlay(0xE7);
    hero->coords.x = boardEnding2_HorrorHeroPath3.start.x;
    hero->coords.y = boardEnding2_HorrorHeroPath3.start.y;
    hero->coords.z = boardEnding2_HorrorHeroPath3.start.z;
    MBMotionSet(hero, 1, 2);
    MBVecDirGet(&hero->coords, &boardEnding2_HorrorHeroPath3.end, &hero->rot);
    time = 0;
    MBMotionShiftSet(boardEnding2_KoopaObj, 2, 0, 2, 2);
    while (MBModelTurnStep(boardEnding2_KoopaObj, &boardEnding2_HorrorKoopaOutPos, 12.0f) == 0) {
        time++;
        if (time == 10) {
            HuAudFXPlay(0xE7);
            time = 0;
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    MBModelDispOn(hero);
    while (MBModelMoveStepKeep(boardEnding2_KoopaObj, &boardEnding2_HorrorKoopaOutPos, 19.0f) == 0) {
        MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 4.0f);
        if (MBModelMoveStepKeep(hero, &boardEnding2_HorrorHeroPath3.end, 16.0f) == 1) {
            if (MBModelTurnStep(hero, &boardEnding2_BowserObj->coords, 15.0f) == 1) {
                time = 1;
                MBMotionShiftSet(hero, -1, 0, 4, 2);
            }
        }
        HuPrcVSleep();
    }
    HuWinKill(window);
    while (MBModelMoveStepKeep(hero, &boardEnding2_HorrorHeroPath3.end, 16.0f) == 0) {
        MBModelTurnStep(boardEnding2_BowserObj, &hero->coords, 3.0f);
        HuPrcVSleep();
    }
    while (MBModelTurnStep(hero, &boardEnding2_BowserObj->coords, 15.0f) == 0) {
        HuPrcVSleep();
    }
    if (time == 0) {
        MBMotionShiftSet(hero, -1, 0, 4, 2);
    }
    MBMotionShiftSet(boardEnding2_BowserObj, 3, 0, 4, 0);
    MBMotionShiftSet(hero, 6, 0, 4, 0);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2F2);
    window = MBWinBlankCreate(160, 50, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2F2, -1, -1);
    HuAudFXPlay(0x125);
    HuPrcSleep(30);
    HuWinKill(window);
    boardEnding2_StaffLightCreate(boardEnding2_BowserObj->coords.x + 245.0f, boardEnding2_BowserObj->coords.y + 355.0f, boardEnding2_BowserObj->coords.z + 200.0f);
    boardEnding2_StaffBeamCreate(boardEnding2_BowserObj->coords.x + 245.0f, boardEnding2_BowserObj->coords.y + 355.0f, boardEnding2_BowserObj->coords.z + 200.0f, -40.0f);
    pos.x = hero->coords.x + boardEnding2_HorrorGlowPos3[HERO.character].x;
    pos.y = hero->coords.y + boardEnding2_HorrorGlowPos3[HERO.character].y;
    pos.z = hero->coords.z + boardEnding2_HorrorGlowPos3[HERO.character].z;
    MBVecDirGet(&pos, &boardEnding2_HorrorBeamHitPos, &dir);
    boardEnding2_FlashCreate(&pos, &dir, 350.0f, 6, 2, 0.5f, 3.0f, 40.0f, 90.0f);
    boardEnding2_HorrorSe1 = HuAudFXPlay(0x3E3);
    boardEnding2_HorrorSe2 = HuAudFXPlay(0x3E5);
    for (i = 0; i < 10; i++) {
        boardEnding2_StaffBeamObj->scale.x += 0.25f;
        HuPrcVSleep();
    }
    boardEnding2_BeamHitCreate(boardEnding2_HorrorBeamHitPos.x + 60.0f, boardEnding2_HorrorBeamHitPos.y - 0.0f, boardEnding2_HorrorBeamHitPos.z + 150.0f, 1);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 114.0f, 23.0f, -28.0f);
    Hu3DModelLightDirSet(hero->omObj1->model[0], -59.0f, 95.0f, 42.0f);
    for (i = 0; i < 60; i++) {
        boardEnding2_FighterFlicker();
        HuPrcVSleep();
    }
    boardEnding2_FlashStop();
    while (boardEnding2_FlashObj->work[1] == 1) {
        HuPrcVSleep();
    }
    boardEnding2_FlashKill();
    boardEnding2_StaffLightKill();
    boardEnding2_StaffBeamKill();
    boardEnding2_BeamHitKill();
    HuAudFXStop(boardEnding2_HorrorSe1);
    HuAudFXStop(boardEnding2_HorrorSe2);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 0, 0, 0);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    HuPrcSleep(20);
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    boardEnding2_ChangePuffKill();
    MBBackKill();
}

// Bowser says his strongest spell.
void boardEnding2_HorrorScene4(void) {
    Vec shift;
    s32 window;

    MBBackLoad(20);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(3, 7.0f, 53.0f, 107.0f);
    boardEnding2_BowserObj->coords.x = boardEnding2_HorrorBowserPos4.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_HorrorBowserPos4.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_HorrorBowserPos4.z;
    MBMotionSet(boardEnding2_BowserObj, -1, 2);
    MBVecDirGet(&boardEnding2_BowserObj->coords, &Hu3DCameraCur->pos, &boardEnding2_BowserObj->rot);
    shift.x = 0.0f;
    shift.y = 600.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 1.0f, 1.3f, 8);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2F3);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 160, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2F3, -1, -1);
    HuAudFXPlay(0x124);
    HuPrcSleep(30);
    HuAudFXPlay(0x125);
    MBMotionShiftSet(boardEnding2_BowserObj, 3, 0, 4, 0);
    HuPrcSleep(19);
    HuAudFXPlay(0x3E6);
    boardEnding2_StaffLightCreate(boardEnding2_BowserObj->coords.x - 55.0f, boardEnding2_BowserObj->coords.y + 375.0f, boardEnding2_BowserObj->coords.z + 200.0f);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], -55.0f, 95.0f, 47.0f);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 220, 40, 220);
    HuPrcSleep(30);
    HuWinKill(window);
    boardEnding2_StaffLightKill();
    MBModelDispOff(boardEnding2_BowserObj);
    Hu3DModelAttrChange(boardEnding2_BowserItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 0, 0, 0);
    MBBackKill();
}

// The winner lifts the wand once more.
void boardEnding2_HorrorScene5(void) {
    Vec shift;
    Vec pos;
    Vec dir;
    Object *hero;

    MBBackLoad(20);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero = HERO.player_obj;
    hero->coords.x = boardEnding2_HorrorHeroPos.x;
    hero->coords.y = boardEnding2_HorrorHeroPos.y;
    hero->coords.z = boardEnding2_HorrorHeroPos.z;
    MBVecDirGet(&hero->coords, &Hu3DCameraCur->pos, &hero->rot);
    MBModelDispOn(hero);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    shift.x = 0.0f;
    shift.y = 105.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 2.0f, 1.2f, 1);
    MBMotionShiftSet(hero, 7, 0, 2, 0);
    HuPrcSleep(30);
    pos.x = hero->coords.x + boardEnding2_HorrorGlowPos5[HERO.character].x;
    pos.y = hero->coords.y + boardEnding2_HorrorGlowPos5[HERO.character].y;
    pos.z = hero->coords.z + boardEnding2_HorrorGlowPos5[HERO.character].z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_FlashCreate(&pos, &dir, 300.0f, 8, 1, 0.2f, 3.0f, 20.0f, 0.0f);
    boardEnding2_HorrorSe1 = HuAudFXPlay(0x3E4);
    Hu3DModelLightDirSet(hero->omObj1->model[0], -3.0f, -35.0f, 114.0f);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 240, 240, 60);
    Hu3DModelLightDirSet(boardEnding2_HeroItemModel, -3.0f, -35.0f, 114.0f);
    Hu3DModelLightColorSet(boardEnding2_HeroItemModel, 240, 240, 60);
    HuPrcSleep(60);
    MBBackKill();
    boardEnding2_FlashKill();
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

// The beams push each other to and fro until the winner is stronger.
void boardEnding2_HorrorScene6(void) {
    Vec end;
    Vec pos;
    Vec dir;
    Object *hero;
    FlashWork *flash;
    s32 i;
    s32 j;

    MBBackLoad(19);
    MBCameraNearFarSet(80.0f, 8000.0f);
    HmfLightDirSet(3, -5.0f, 109.0f, 48.0f);
    hero = HERO.player_obj;
    hero->coords.x = boardEnding2_HorrorHeroPath3.end.x;
    hero->coords.y = boardEnding2_HorrorHeroPath3.end.y;
    hero->coords.z = boardEnding2_HorrorHeroPath3.end.z;
    boardEnding2_BowserObj->coords.x = boardEnding2_HorrorBowserPath.end.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_HorrorBowserPath.end.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_HorrorBowserPath.end.z;
    MBVecDirGet(&hero->coords, &boardEnding2_BowserObj->coords, &hero->rot);
    MBVecDirGet(&boardEnding2_BowserObj->coords, &hero->coords, &boardEnding2_BowserObj->rot);
    Hu3DModelAttrChange(boardEnding2_BowserItemModel, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    MBModelDispOn(boardEnding2_BowserObj);
    MBModelDispOn(hero);
    HuAudFXPlay(0x3E7);
    boardEnding2_StaffLightCreate(boardEnding2_BowserObj->coords.x + 238.0f, boardEnding2_BowserObj->coords.y + 355.0f, boardEnding2_BowserObj->coords.z + 200.0f);
    boardEnding2_StaffBeamCreate(boardEnding2_BowserObj->coords.x + 238.0f, boardEnding2_BowserObj->coords.y + 355.0f, boardEnding2_BowserObj->coords.z + 200.0f, -41.0f);
    pos.x = hero->coords.x + boardEnding2_HorrorGlowPos6[HERO.character].x;
    pos.y = hero->coords.y + boardEnding2_HorrorGlowPos6[HERO.character].y;
    pos.z = hero->coords.z + boardEnding2_HorrorGlowPos6[HERO.character].z;
    MBVecDirGet(&pos, &boardEnding2_HorrorBeamHitPos, &dir);
    boardEnding2_FlashCreate(&pos, &dir, 350.0f, 2, 2, 0.5f, 3.0f, 60.0f, 90.0f);
    for (i = 0; i < 10; i++) {
        boardEnding2_StaffBeamObj->scale.x += 0.2f;
        HuPrcVSleep();
    }
    boardEnding2_BeamHitCreate(boardEnding2_HorrorBeamHitPos.x + 90.0f, boardEnding2_HorrorBeamHitPos.y - 40.0f, boardEnding2_HorrorBeamHitPos.z + 150.0f, 1);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], 114.0f, 23.0f, -28.0f);
    Hu3DModelLightDirSet(hero->omObj1->model[0], -59.0f, 95.0f, 42.0f);
    for (i = 0; i < 15; i++) {
        boardEnding2_FighterFlicker();
        HuPrcVSleep();
    }
    flash = boardEnding2_FlashObj->data;
    for (i = 0; i < 20; i++) {
        flash->length -= 10.0f;
        boardEnding2_StaffBeamObj->scale.x += 0.12f;
        end = pos;
        end.x += dir.x * flash->length + 90.0f;
        end.y += dir.y * flash->length - 40.0f;
        end.z += dir.z * flash->length + 150.0f;
        omSetTra(boardEnding2_BeamHitObj, end.x, end.y, end.z);
        boardEnding2_FighterFlicker();
        HuPrcVSleep();
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 20; i++) {
            flash->length += 10.0f;
            boardEnding2_StaffBeamObj->scale.x -= 0.12f;
            end = pos;
            end.x += dir.x * flash->length + 90.0f;
            end.y += dir.y * flash->length - 40.0f;
            end.z += dir.z * flash->length + 150.0f;
            omSetTra(boardEnding2_BeamHitObj, end.x, end.y, end.z);
            boardEnding2_FighterFlicker();
            HuPrcVSleep();
        }
        for (i = 0; i < 20; i++) {
            flash->length -= 10.0f;
            boardEnding2_StaffBeamObj->scale.x += 0.12f;
            end = pos;
            end.x += dir.x * flash->length + 90.0f;
            end.y += dir.y * flash->length - 40.0f;
            end.z += dir.z * flash->length + 150.0f;
            omSetTra(boardEnding2_BeamHitObj, end.x, end.y, end.z);
            boardEnding2_FighterFlicker();
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 30; i++) {
        flash->length += 10.0f;
        boardEnding2_StaffBeamObj->scale.x -= 0.12f;
        end = pos;
        end.x += dir.x * flash->length + 90.0f;
        end.y += dir.y * flash->length - 40.0f;
        end.z += dir.z * flash->length + 150.0f;
        omSetTra(boardEnding2_BeamHitObj, end.x, end.y, end.z);
        boardEnding2_FighterFlicker();
        HuPrcVSleep();
    }
    HuAudFXStop(boardEnding2_HorrorSe2);
    MBModelDispOff(hero);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    boardEnding2_FlashKill();
    boardEnding2_StaffLightKill();
    boardEnding2_StaffBeamKill();
    boardEnding2_BeamHitKill();
    MBBackKill();
}

// The light flies at Bowser.
void boardEnding2_HorrorScene7(void) {
    Vec shift;
    Vec pos;
    Vec dir;
    s32 window;

    MBBackLoad(20);
    MBCameraNearFarSet(80.0f, 8000.0f);
    boardEnding2_BowserObj->coords.x = boardEnding2_HorrorBowserPos4.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_HorrorBowserPos4.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_HorrorBowserPos4.z + 250.0f;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &Hu3DCameraCur->pos, &boardEnding2_BowserObj->rot);
    shift.x = 0.0f;
    shift.y = 600.0f;
    shift.z = 0.0f;
    MBCameraZoomPosMove(&shift, 1.0f, 1.3f, 1);
    pos.x = boardEnding2_BowserObj->coords.x + 0.0f;
    pos.y = boardEnding2_BowserObj->coords.y + 170.0f;
    pos.z = boardEnding2_BowserObj->coords.z + 250.0f;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_FlashCreate(&pos, &dir, 300.0f, 4, 0, 10.0f, 0.2f, 30.0f, 0.0f);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], 240, 240, 180);
    Hu3DModelLightDirSet(boardEnding2_BowserObj->omObj1->model[0], -5.0f, -13.0f, 119.0f);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2F4);
    window = MBWinBlankCreate((320 - boardEnding2_MesSize[0]) / 2, 160, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2F4, -1, -1);
    HuAudFXPlay(0x123);
    HuPrcSleep(30);
    HuWinKill(window);
    MBBackKill();
    boardEnding2_FlashKill();
    HuAudFXStop(boardEnding2_HorrorSe1);
}

// Bowser changes into a frog and hops away.
void boardEnding2_HorrorScene8(void) {
    Object *hero;
    Object *frog;
    Object *frog2;
    s32 window;
    s32 i;
    s32 j;

    MBBackLoad(19);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero = HERO.player_obj;
    MBMotionSet(hero, -1, 2);
    boardEnding2_BowserObj->coords.x = boardEnding2_HorrorBowserPath.end.x;
    boardEnding2_BowserObj->coords.y = boardEnding2_HorrorBowserPath.end.y;
    boardEnding2_BowserObj->coords.z = boardEnding2_HorrorBowserPath.end.z;
    MBVecDirGet(&boardEnding2_BowserObj->coords, &hero->coords, &boardEnding2_BowserObj->rot);
    MBModelDispOn(hero);
    Hu3DModelAttrChange(boardEnding2_HeroItemModel, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelLightColorSet(hero->omObj1->model[0], 0, 0, 0);
    frog = MBModelFileCreate(0xA022D, 0xD, 1.0f, 1.3f, NULL);
    HmfModelObjAttrSet(frog->omObj1->model[0], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(frog->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(frog->omObj1->model[0]);
    Hu3DMotionAttrChange(frog->omObj1->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    MBModelDispOff(frog);
    HuAudFXPlay(0x3DC);
    boardEnding2_ChangePuffCreate(boardEnding2_BowserObj->coords.x + 70.0f, boardEnding2_BowserObj->coords.y, boardEnding2_BowserObj->coords.z + 150.0f);
    HuPrcSleep(5);
    frog->coords = boardEnding2_BowserObj->coords;
    frog->rot = boardEnding2_BowserObj->rot;
    MBModelHookReset(boardEnding2_BowserItemModel);
    Hu3DModelKill(boardEnding2_BowserItemModel);
    for (i = 0; i < 11; i++) {
        Hu3DModelExplodeSet(boardEnding2_BowserObj->omObj1->model[0], i * 0.07f, i, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        HuPrcVSleep();
    }
    MBModelKill(boardEnding2_BowserObj);
    MBModelDispOn(frog);
    for (i = 0; i < 11; i++) {
        Hu3DModelExplodeSet(frog->omObj1->model[0], 1.0f - i * 0.07f, 10.0f - i, 2);
        Hu3DExplodeSpinAngle += 24.0f;
        if (Hu3DExplodeSpinAngle >= 360.0f) {
            Hu3DExplodeSpinAngle -= 360.0f;
        }
        // original bug: Bowser is removed already, so nothing is seen of this
        if (i >= 6) {
            boardEnding2_BowserObj->scale.x -= 0.2f;
            boardEnding2_BowserObj->scale.y -= 0.2f;
            boardEnding2_BowserObj->scale.z -= 0.2f;
        }
        HuPrcVSleep();
    }
    MBModelKill(frog);
    frog2 = MBModelFileCreate(0xA022D, 0xD, 1.0f, 1.3f, boardEnding2_HorrorFrogMotions);
    frog2->coords.x = boardEnding2_HorrorBowserPath.end.x;
    frog2->coords.y = boardEnding2_HorrorBowserPath.end.y;
    frog2->coords.z = boardEnding2_HorrorBowserPath.end.z;
    MBVecDirGet(&frog2->coords, &hero->coords, &frog2->rot);
    HuPrcSleep(30);
    HuWinMesMaxSizeGet(1, boardEnding2_MesSize, 0x2F5);
    window = MBWinBlankCreate(140, 120, boardEnding2_MesSize[0], boardEnding2_MesSize[1]);
    HuWinMesSet(window, 0x2F5, -1, -1);
    HuAudFXPlay(0x3D8);
    MBMotionShiftSet(frog2, 1, 0, 2, 0);
    HuAudFXPlay(0x3D9);
    for (i = 0; i < 15; i++) {
        if (frog2->velocity.x < 0.0f) {
            frog2->velocity.x = 0.0f;
        }
        MBModelMoveStepKeep(frog2, &hero->coords, 20.0f);
        HuPrcVSleep();
    }
    frog2->velocity.x = 0.0f;
    frog2->rot.x = -frog2->rot.x;
    HuPrcSleep(4);
    for (j = 0; j < 2; j++) {
        Hu3DMotionTimeSet(frog2->omObj1->model[0], 0.0f);
        HuAudFXPlay(0x3D9);
        for (i = 0; i < 15; i++) {
            if (frog2->velocity.x < 0.0f) {
                frog2->velocity.x = 0.0f;
            }
            frog2->coords.x += frog2->rot.x * 20.0f;
            frog2->coords.y += frog2->rot.y * 20.0f;
            frog2->coords.z += frog2->rot.z * 20.0f;
            HuPrcVSleep();
        }
        frog2->velocity.x = 0.0f;
        HuPrcSleep(4);
    }
    HuAudSeqFadeOut(60);
    MBModelKill(frog2);
    HuPrcSleep(30);
    boardEnding2_ChangePuffKill();
    HuWinKill(window);
    MBBackKill();
}

// The winner stands at the place for the last scene; the others are loaded.
void boardEnding2_HorrorScene9(void) {
    Vec pos;
    Object *hero;
    s32 i;

    MBBackLoad(20);
    MBCameraNearFarSet(80.0f, 8000.0f);
    hero = HERO.player_obj;
    for (i = 0; i < 4; i++) {
        if (i != boardEnding2_HeroNo) {
            MBPlayerModelCreate(i, boardEnding2_HorrorMotionTbl[gPlayers[i].character], 2);
            MBPlayerEyeMotionCreate(&gPlayers[i], 2, 0);
            MBModelTempAllocFree(gPlayers[i].player_obj);
            gPlayers[i].flags |= 2;
            MBMotionSet(gPlayers[i].player_obj, 0, 2);
            if (boardEnding2_HeroNo == i) {
                Hu3DModelLightCreate(gPlayers[i].player_obj->omObj1->model[0], 1);
            }
            MBModelDispOff(gPlayers[i].player_obj);
        }
    }
    PlayMusic(0x10);
    boardEnding2_MusicNo = 0x10;
    pos.x = pos.y = 0.0f;
    pos.z = 2500.0f;
    hero->coords.x = boardEnding2_HeroEndPos.x;
    hero->coords.y = boardEnding2_HeroEndPos.y;
    hero->coords.z = boardEnding2_HeroEndPos.z;
    MBVecDirGet(&hero->coords, &pos, &hero->rot);
    MBPlayerEyeMotionSet(&HERO, 0);
    HmfLightDirSet(1, -8.0f, 76.0f, 91.0f);
}

// Creates the light at the end of the staff of Bowser.
void boardEnding2_StaffLightCreate(f32 x, f32 y, f32 z) {
    void *data;
    s16 file;

    data = DataRead(0xA0249);
    file = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    boardEnding2_StaffLightObj = omAddObj(500, 2, 0, -1, NULL);
    boardEnding2_StaffLightObj->model[1] = HmfSprModelCreate((void *)-1, 0x689, 8);
    HmfSprData[boardEnding2_StaffLightObj->model[1]].texture = file;
    HmfSprAttrChange(boardEnding2_StaffLightObj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    boardEnding2_StaffLightObj->model[0] = HmfSprData[boardEnding2_StaffLightObj->model[1]].model;
    HmfModelObjAttrSet(boardEnding2_StaffLightObj->model[0], 0x70000000, 0x70000000);
    HmfSprColorSet(boardEnding2_StaffLightObj->model[1], 255, 0, 230);
    omSetSca(boardEnding2_StaffLightObj, 2.0f, 2.0f, 2.0f);
    omSetTra(boardEnding2_StaffLightObj, x, y, z);
}

// Removes it.
void boardEnding2_StaffLightKill(void) {
    HmfSprKill(boardEnding2_StaffLightObj->model[1]);
    omDelObj(boardEnding2_StaffLightObj);
}

// Creates the beam from the staff.
void boardEnding2_StaffBeamCreate(f32 x, f32 y, f32 z, f32 rotZ) {
    Vec pos;
    Vec dir;
    void *data;
    s16 file;

    data = DataRead(0xA024A);
    file = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    boardEnding2_StaffBeamObj = omAddObj(500, 2, 0, -1, NULL);
    boardEnding2_StaffBeamObj->model[1] = HmfSprModelCreate((void *)-1, 0x689, 8);
    HmfSprData[boardEnding2_StaffBeamObj->model[1]].texture = file;
    HmfSprAttrChange(boardEnding2_StaffBeamObj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    boardEnding2_StaffBeamObj->model[0] = HmfSprData[boardEnding2_StaffBeamObj->model[1]].model;
    HmfSprColorSet(boardEnding2_StaffBeamObj->model[1], 255, 0, 230);
    omSetSca(boardEnding2_StaffBeamObj, 1.0f, 2.0f, 1.0f);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_StaffBeamObj->rot.y = MBVecAngleGet(&dir);
    omSetTra(boardEnding2_StaffBeamObj, x, y, z);
    boardEnding2_StaffBeamObj->rot.z = rotZ;
}

// Removes it.
void boardEnding2_StaffBeamKill(void) {
    HmfSprKill(boardEnding2_StaffBeamObj->model[1]);
    omDelObj(boardEnding2_StaffBeamObj);
}

// Creates the light where the beam hits.
void boardEnding2_BeamHitCreate(f32 x, f32 y, f32 z, u16 white) {
    Vec pos;
    Vec dir;
    void *data;
    s16 file;

    data = DataRead(0xA024B);
    file = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    boardEnding2_BeamHitObj = omAddObj(500, 2, 0, -1, NULL);
    boardEnding2_BeamHitObj->model[1] = HmfSprModelCreate((void *)-1, 0x689, 8);
    HmfSprData[boardEnding2_BeamHitObj->model[1]].texture = file;
    HmfSprAttrChange(boardEnding2_BeamHitObj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    boardEnding2_BeamHitObj->model[0] = HmfSprData[boardEnding2_BeamHitObj->model[1]].model;
    if (white == 0) {
        HmfSprColorSet(boardEnding2_BeamHitObj->model[1], 255, 0, 230);
    } else {
        HmfSprColorSet(boardEnding2_BeamHitObj->model[1], 255, 164, 230);
    }
    omSetSca(boardEnding2_BeamHitObj, 6.5f, 3.5f, 6.5f);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_BeamHitObj->rot.y = MBVecAngleGet(&dir);
    omSetTra(boardEnding2_BeamHitObj, x, y, z);
}

// Removes it.
void boardEnding2_BeamHitKill(void) {
    HmfSprKill(boardEnding2_BeamHitObj->model[1]);
    omDelObj(boardEnding2_BeamHitObj);
}

// Creates the puff over a figure that changes its frog.
void boardEnding2_ChangePuffCreate(f32 x, f32 y, f32 z) {
    Vec pos;
    Vec dir;
    void *data;
    s16 file;

    data = DataRead(0xA024F);
    file = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    boardEnding2_ChangePuffObj = omAddObj(500, 2, 0, -1, NULL);
    boardEnding2_ChangePuffObj->model[1] = HmfSprModelCreate((void *)-1, 0x689, 8);
    HmfSprData[boardEnding2_ChangePuffObj->model[1]].texture = file;
    HmfSprAttrChange(boardEnding2_ChangePuffObj->model[1], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
    boardEnding2_ChangePuffObj->model[0] = HmfSprData[boardEnding2_ChangePuffObj->model[1]].model;
    HmfSprColorSet(boardEnding2_ChangePuffObj->model[1], 255, 255, 255);
    omSetSca(boardEnding2_ChangePuffObj, 8.0f, 8.0f, 8.0f);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    MBVecDirGet(&pos, &Hu3DCameraCur->pos, &dir);
    boardEnding2_ChangePuffObj->rot.y = MBVecAngleGet(&dir);
    omSetTra(boardEnding2_ChangePuffObj, x, y, z);
}

// Removes it.
void boardEnding2_ChangePuffKill(void) {
    HmfSprKill(boardEnding2_ChangePuffObj->model[1]);
    omDelObj(boardEnding2_ChangePuffObj);
}

// Creates a row of flying flashes.
void boardEnding2_FlashCreate(Vec *pos, Vec *dir, f32 length, s16 interval, u16 mode, f32 scaleStart, f32 scaleEnd, f32 speed, f32 angle) {
    FlashWork *work;
    void *data;
    s32 i;

    boardEnding2_FlashObj = omAddObj(500, 0, 0, -1, boardEnding2_FlashMain);
    work = boardEnding2_FlashObj->data = HuMemAllocTag(sizeof(FlashWork), OM_OBJ_TAG);
    data = DataRead(0xA024D);
    work->file = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    work->length = length;
    work->mode = mode;
    work->count = (mode & 1) ? 8 : 4;
    for (i = 0; i < work->count; i++) {
        work->sprites[i] = HmfSprModelCreate((void *)-1, 0x68D, 8);
        HmfSprData[work->sprites[i]].texture = work->file;
        HmfSprAttrChange(work->sprites[i], HMFSPR_ATTR_HOLD | HMFSPR_ATTR_HIDE_END, 0);
        work->models[i] = HmfSprData[work->sprites[i]].model;
        HmfSprColorSet(work->sprites[i], 255, 230, 0);
        HmfModelObjAttrSet(work->models[i], 0x70000000, 0);
    }
    for (i = 0; i < 8; i++) {
        work->active[i] = 0;
    }
    work->start = *pos;
    work->dir = *dir;
    work->angle = angle;
    work->scaleStart = scaleStart;
    work->scaleEnd = scaleEnd;
    work->speed = speed;
    work->timer = 0;
    work->interval = interval;
    work->scaleStep = (work->scaleEnd - scaleStart) / (length / speed);
    boardEnding2_FlashObj->work[0] = 1;
}

// Moves the flashes.
void boardEnding2_FlashMain(omObjData *obj) {
    FlashWork *work = boardEnding2_FlashObj->data;
    s32 idle = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (work->active[i] == 0) {
            idle++;
        } else {
            work->dist[i] += work->speed;
            if (work->dist[i] >= work->length) {
                work->active[i] = 0;
                Hu3DModelAttrChange(work->models[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                if (work->mode & 2) {
                    work->pos[i].x += work->dir.x * work->speed;
                    work->pos[i].y += work->dir.y * work->speed;
                    work->pos[i].z += work->dir.z * work->speed;
                }
                Hu3DModelPosSet(work->models[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
                work->scale[i] += work->scaleStep;
                Hu3DModelScaleSet(work->models[i], work->scale[i], work->scale[i], 1.0f);
            }
        }
    }
    if (work->timer == 0) {
        if (boardEnding2_FlashObj->work[0] == 1) {
            boardEnding2_FlashObj->work[1] = 1;
            work->timer = work->interval;
            for (i = 0; i < 8; i++) {
                if (work->active[i] == 0) {
                    break;
                }
            }
            if (i != 8) {
                work->active[i] = 1;
                Hu3DModelAttrChange(work->models[i], HU3D_ATTR_DISPOFF, 0);
                work->scale[i] = work->scaleStart;
                work->dist[i] = 0.0f;
                work->pos[i] = work->start;
                Hu3DModelPosSet(work->models[i], work->pos[i].x, work->pos[i].y, work->pos[i].z);
                Hu3DModelScaleSet(work->models[i], work->scale[i], work->scale[i], 1.0f);
                Hu3DModelRotSet(work->models[i], 0.0f, work->angle, 0.0f);
            }
        }
    } else {
        work->timer--;
    }
    if (idle == 8 && boardEnding2_FlashObj->work[0] == 0) {
        boardEnding2_FlashObj->work[1] = 0;
    }
}

// Starts no more flashes.
void boardEnding2_FlashStop(void) {
    boardEnding2_FlashObj->work[0] = 0;
}

// Removes the flashes.
void boardEnding2_FlashKill(void) {
    FlashWork *work = boardEnding2_FlashObj->data;
    s32 i;

    for (i = 0; i < work->count; i++) {
        HmfSprKill(work->sprites[i]);
    }
    omDelObj(boardEnding2_FlashObj);
}

/* let the light on the two fighters flicker */
void boardEnding2_FighterFlicker(void) {
    s32 r;
    s32 g;
    s32 b;

    if (boardEnding2_FlickerF != 0) {
        r = 245;
        g = 200;
        b = 245;
    } else {
        r = 120;
        g = 100;
        b = 245;
    }
    Hu3DModelLightColorSet(HERO.player_obj->omObj1->model[0], r, g, b);
    Hu3DModelLightColorSet(boardEnding2_BowserObj->omObj1->model[0], r, g, b);
    boardEnding2_FlickerF ^= 1;
}
