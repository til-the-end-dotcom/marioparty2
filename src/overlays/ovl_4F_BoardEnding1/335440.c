/*
 * The endings of Western Land, Pirate Land and Space Land (boards 0, 1 and 3); the other three are in overlay 50.
 * boardEnding1_Main plays the scenes of the board from a table, then the scene with the hero, the star and the Koopa
 * Troopa, and the picture with the last message. START skips an ending that was seen before.
 *
 * The files: 336DE0.c Western Land, 339250.c Pirate Land, 33B540.c Space Land, 33FE50.c drawn effects.
 * Mario Party 3 has no such scenes.
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/util.h"
#include "game/window.h"
#include "overlays/ovl_4F.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/gamework_data.h"

#define SQ(x) ((x) * (x))

extern void (*boardEnding1_InitTbl[6])(void);
extern void (*boardEnding1_MainTbl[6])(void);
extern s32 boardEnding1_HeroMotionTbl[6][5]; // motions of the winner, by board
extern s32 boardEnding1_GuideMotionTbl[6][2]; // motions of the guide, by board
extern s32 boardEnding1_KoopaMotionTbl[6][3]; // motions of the Koopa Troopa, by board
extern s32 boardEnding1_ThankMes1[6]; // first message of thanks, by board
extern s32 boardEnding1_ThankMes2[6]; // second message of thanks, by board
extern s32 boardEnding1_ThankSe1[6]; // sound of the first message or -1
extern s32 boardEnding1_ThankSe2[6]; // sound of the second message or -1
extern ScenePath boardEnding1_ThankPlayerPath[3]; // ways of the other players
extern ScenePath boardEnding1_ThankKoopaPath; // way of the Koopa Troopa
extern ScenePath boardEnding1_GuidePath; // way of the guide
extern Vec boardEnding1_StarStartPos; // place of the star at the start
extern Vec boardEnding1_StarThankPos; // place of the star in the last scene
extern u16 boardEnding1_HeroWaitTbl[6]; // frames to wait, by character
extern s32 boardEnding1_BoardFlagTbl[6]; // flag of each board
extern s32 boardEnding1_TitleEsp[2]; // the two parts of the title
extern omObjData *boardEnding1_TitleObj; // object of the title
extern Process *boardEnding1_StarProc; // task that lets the star float
extern MBTrail *boardEnding1_StarEffect; // effect around the star

void boardEnding1_OvlEntry(void);
void boardEnding1_Main(void);
void boardEnding1_QuitCheck(omObjData *obj);
void boardEnding1_Exit(void);
void boardEnding1_TitleMain(omObjData *obj);
void boardEnding1_TitleCreate(void);
void boardEnding1_TitleKill(void);
void boardEnding1_ThankScene(void);
void boardEnding1_StarCircle(void);
void boardEnding1_StarFloat(void);
void boardEnding1_StarLight(s32 bright);
void boardEnding1_StartCheck(omObjData *obj);
void boardEnding1_DrawInit(void);

// Overlay entry of the endings of Western Land, Pirate Land and Space Land.
void boardEnding1_OvlEntry(void) {
    omInitObjMan(35, 20);
    omSysObjInit();
    boardEnding1_DrawInit();
    boardEnding1_TitleObj = NULL;
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    MBSprSlotInit();
    HuWinInit();
    omAddPrcObj(boardEnding1_Main, 0x5000, 0x2000, 0);
    omAddObj(20000, 0, 0, -1, boardEnding1_StartCheck);
    omAddObj(30000, 0, 0, -1, boardEnding1_QuitCheck);
    boardEnding1_BoardNo = GwSystem.current_board_index;
    boardEnding1_HeroNo = mbBoardData.data[0];
    boardEnding1_LastNo = mbBoardData.data[3];
}

// Plays the ending of this board, then the picture with the message.
void boardEnding1_Main(void) {
    Object *star;

    boardEnding1_StarEffect = NULL;
    boardEnding1_StarProc = NULL;
    boardEnding1_InitTbl[boardEnding1_BoardNo]();
    boardEnding1_MainTbl[boardEnding1_BoardNo]();
    boardEnding1_GuideObj->coords.x = boardEnding1_GuidePath.start.x;
    boardEnding1_GuideObj->coords.y = boardEnding1_GuidePath.start.y;
    boardEnding1_GuideObj->coords.z = boardEnding1_GuidePath.start.z;
    MBVecDirGet(&boardEnding1_GuideObj->coords, &boardEnding1_GuidePath.end, &boardEnding1_GuideObj->rot);
    MBModelDispOff(boardEnding1_KoopaObj);
    boardEnding1_StarObj = star = MBModelCreate(0x16, NULL);
    star->scale.x = star->scale.y = star->scale.z = 0.75f;
    star->coords.x = boardEnding1_StarStartPos.x;
    star->coords.y = boardEnding1_StarStartPos.y;
    star->coords.z = boardEnding1_StarStartPos.z;
    MBVecDirGet(&star->coords, &Hu3DCameraCur->pos, &star->rot);
    boardEnding1_StarObj->omObj1->rot.x = 90.0f;
    boardEnding1_ThankScene();
    boardEnding1_TitleCreate();
    HuPrcSleep(15);
    MBPlayerButtonWait();
    boardEnding1_TitleKill();
    if (boardEnding1_StarEffect != NULL) {
        MBTrailStop(boardEnding1_StarEffect);
        boardEnding1_StarEffect = NULL;
    }
    if (boardEnding1_StarProc != NULL) {
        omDelPrcObj(boardEnding1_StarProc);
    }
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    boardEnding1_Exit();
    omOvlKill();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Leaves when the ending is skipped.
void boardEnding1_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        if (boardEnding1_TitleObj != NULL) {
            boardEnding1_TitleKill();
        }
        boardEnding1_Exit();
        InitFadeOut(0, 1);
        if (boardEnding1_MusicNo != 0x10 && !(HuAudStat & HUAUD_STAT_FADEOUT)) {
            HuAudSeqFadeOut(10);
        }
        HuSndSeFadeOutAll(10);
    }
}

// Frees everything and goes to the results.
void boardEnding1_Exit(void) {
    s32 i;

    MBBackKill();
    MBBackClose();
    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBMotionEndShiftClose();
    HuWinAllKill();
    omOvlGotoEx(OVL_BOARD_RESULT2, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_FRAMEBUF_3);
}

// Lets the second picture swing.
void boardEnding1_TitleMain(omObjData *obj) {
    if (obj->work[0] == 0) {
        obj->trans.x += 20.0f;
        if (obj->trans.x >= 360.0f) {
            obj->trans.x -= 360.0f;
        }
    } else {
        obj->work[0]--;
    }
    MBSprSlotScaleSet(boardEnding1_TitleEsp[1], 1.0f, sinf(obj->trans.x * (M_PI / 180.0)) * 0.2f + 0.9f);
}

// Creates the two pictures at the end.
void boardEnding1_TitleCreate(void) {
    boardEnding1_TitleEsp[0] = MBSprSlotCreate(0xA000E, 5, 78, 202);
    boardEnding1_TitleEsp[1] = MBSprSlotCreate(0xA000F, 4, 216, 201);
    boardEnding1_TitleObj = omAddObj(10000, 0, 0, -1, boardEnding1_TitleMain);
    boardEnding1_TitleObj->trans.x = 0.0f;
    boardEnding1_TitleObj->work[0] = 60;
}

// Removes the two pictures.
void boardEnding1_TitleKill(void) {
    MBSprSlotKill(boardEnding1_TitleEsp[0]);
    MBSprSlotKill(boardEnding1_TitleEsp[1]);
    omDelObj(boardEnding1_TitleObj);
    boardEnding1_TitleObj = NULL;
}

// Last scene: hero, star and Koopa Troopa, with two messages.
void boardEnding1_ThankScene(void) {
    Vec target;
    Vec target2;
    s32 place[4];
    s32 done[4];
    Object *hero;
    Process *process;
    s32 window;
    s32 i;
    s32 no;
    s32 num;
    s32 wait;

    hero = HERO.player_obj;
    Hu3DModelLightCreate(hero->omObj1->model[0], 1);
    Hu3DModelLightCreate(boardEnding1_KoopaObj->omObj1->model[0], 1);
    Hu3DModelLightCreate(boardEnding1_GuideObj->omObj1->model[0], 1);
    MBMotionSet(boardEnding1_KoopaObj, boardEnding1_KoopaMotionTbl[boardEnding1_BoardNo][1], 2);
    boardEnding1_KoopaObj->coords.x = boardEnding1_ThankKoopaPath.start.x;
    boardEnding1_KoopaObj->coords.y = boardEnding1_ThankKoopaPath.start.y;
    boardEnding1_KoopaObj->coords.z = boardEnding1_ThankKoopaPath.start.z;
    MBVecDirGet(&boardEnding1_KoopaObj->coords, &boardEnding1_ThankKoopaPath.end, &boardEnding1_KoopaObj->rot);
    MBModelDispOn(boardEnding1_KoopaObj);
    MBMotionShiftSet(hero, boardEnding1_HeroMotionTbl[boardEnding1_BoardNo][1], 0, 8, 2);
    target.x = -300.0f;
    target.y = 0.0f;
    target.z = 150.0f;
    while (MBModelMoveStepKeep(boardEnding1_KoopaObj, &boardEnding1_ThankKoopaPath.end, 23.0f) == 0) {
        MBModelTurnStep(hero, &target, 2.0f);
        HuPrcVSleep();
    }
    while (MBModelTurnStep(boardEnding1_KoopaObj, &hero->coords, 8.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding1_KoopaObj, boardEnding1_KoopaMotionTbl[boardEnding1_BoardNo][2], 0, 4, 0);
    MBMotionEndShiftSet(boardEnding1_KoopaObj, boardEnding1_KoopaMotionTbl[boardEnding1_BoardNo][0], 2);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, boardEnding1_ThankMes1[boardEnding1_BoardNo]);
    window = MBWinBlankCreate(110, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, boardEnding1_ThankMes1[boardEnding1_BoardNo], -1, -1);
    if (boardEnding1_ThankSe1[boardEnding1_BoardNo] != -1) {
        HuAudFXPlay(boardEnding1_ThankSe1[boardEnding1_BoardNo]);
    }
    HuPrcSleep(44);
    HuPrcSleep(16);
    MBWinSpinClose(window);
    HuWinInsertMesSizeSet(mbCharNameMesTbl[HERO.character], 0);
    HuWinMesMaxSizeGet(1, boardEnding1_MesSize, boardEnding1_ThankMes2[boardEnding1_BoardNo]);
    window = MBWinBlankCreate(110, 50, boardEnding1_MesSize[0], boardEnding1_MesSize[1]);
    HuWinInsertMesSet(window, mbCharNameMesTbl[HERO.character], 0);
    HuWinMesSet(window, boardEnding1_ThankMes2[boardEnding1_BoardNo], -1, -1);
    MBModelDispOn(boardEnding1_GuideObj);
    if (boardEnding1_ThankSe2[boardEnding1_BoardNo] != -1) {
        HuAudFXPlay(boardEnding1_ThankSe2[boardEnding1_BoardNo]);
    }
    MBMotionShiftSet(hero, boardEnding1_HeroMotionTbl[boardEnding1_BoardNo][2], 0, 30, 2);
    MBMotionSet(boardEnding1_GuideObj, boardEnding1_GuideMotionTbl[boardEnding1_BoardNo][1], 2);
    target.x = 300.0f;
    target.y = 0.0f;
    target.z = 150.0f;
    while (MBModelMoveStepKeep(boardEnding1_GuideObj, &boardEnding1_GuidePath.end, 6.0f) == 0) {
        MBModelTurnStep(hero, &target, 4.0f);
        HuPrcVSleep();
    }
    target.x = hero->coords.x;
    target.y = hero->coords.y;
    target.z = hero->coords.z + 80.0f;
    while (MBModelTurnStep(boardEnding1_GuideObj, &target, 4.0f) == 0) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(boardEnding1_GuideObj, boardEnding1_GuideMotionTbl[boardEnding1_BoardNo][0], 0, 5, 2);
    HuPrcSleep(60);
    MBWinSpinClose(window);
    MBMotionShiftSet(hero, boardEnding1_HeroMotionTbl[boardEnding1_BoardNo][0], 0, 30, 2);
    target.x = hero->coords.x;
    target.y = hero->coords.y;
    target.z = hero->coords.z + 100.0f;
    while (MBModelTurnStep(hero, &target, 1.0f) == 0) {
        HuPrcVSleep();
    }
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, omAddPrcObj(boardEnding1_StarCircle, 0x5010, 0x2000, 0));
    target.x = boardEnding1_KoopaObj->coords.x;
    target.y = boardEnding1_KoopaObj->coords.y;
    target.z = 2500.0f;
    target2.x = boardEnding1_GuideObj->coords.x;
    target2.y = boardEnding1_GuideObj->coords.y;
    target2.z = 2500.0f;
    while (TRUE) {
        num = MBModelTurnStep(boardEnding1_KoopaObj, &target, 2.0f) == 1;
        num += MBModelTurnStep(boardEnding1_GuideObj, &target2, 2.0f) == 1;
        if (num == 2) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcChildWatch();
    boardEnding1_StarObj->coords.x = boardEnding1_StarThankPos.x;
    boardEnding1_StarObj->coords.z = boardEnding1_StarThankPos.z;
    boardEnding1_StarObj->rot.x = sindf(0.0f);
    boardEnding1_StarObj->rot.z = cosdf(0.0f);
    num = 0;
    for (i = 0; i < 4; i++) {
        if (i != boardEnding1_HeroNo) {
            if (i == boardEnding1_LastNo) {
                no = 2;
            } else {
                no = num;
                num++;
            }
            place[i] = no;
            MBModelDispOn(gPlayers[i].player_obj);
            gPlayers[i].player_obj->coords.x = boardEnding1_ThankPlayerPath[no].start.x;
            gPlayers[i].player_obj->coords.y = boardEnding1_ThankPlayerPath[no].start.y;
            gPlayers[i].player_obj->coords.z = boardEnding1_ThankPlayerPath[no].start.z;
            MBVecDirGet(&gPlayers[i].player_obj->coords, &boardEnding1_ThankPlayerPath[no].end, &gPlayers[i].player_obj->rot);
            MBMotionSet(gPlayers[i].player_obj, boardEnding1_HeroMotionTbl[boardEnding1_BoardNo][3], 2);
            done[i] = 0;
        } else {
            done[i] = 1;
        }
    }
    wait = boardEnding1_HeroWaitTbl[HERO.character];
    MBPlayerEyeMotionSet(&HERO, 12);
    MBMotionSet(HERO.player_obj, boardEnding1_HeroMotionTbl[boardEnding1_BoardNo][4], 0);
    num = 0;
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            if (done[i] != 1) {
                if (MBModelMoveStepKeep(gPlayers[i].player_obj, &boardEnding1_ThankPlayerPath[place[i]].end, 10.0f) == 1) {
                    MBMotionSet(gPlayers[i].player_obj, boardEnding1_HeroMotionTbl[boardEnding1_BoardNo][0], 2);
                    target.x = gPlayers[i].player_obj->coords.x;
                    target.y = gPlayers[i].player_obj->coords.y;
                    target.z = gPlayers[i].player_obj->coords.z + 500.0f;
                    MBVecDirGet(&gPlayers[i].player_obj->coords, &target, &gPlayers[i].player_obj->rot);
                    done[i] = 1;
                    num++;
                }
            }
        }
        if (--wait == 0) {
            CharFXPlay(0x10A, HERO.character);
        }
        if (num == 3) {
            break;
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        if (boardEnding1_StarObj->coords.y > 230.0f) {
            boardEnding1_StarObj->coords.y -= 4.0f;
        } else {
            boardEnding1_StarObj->coords.y = 230.0f;
            break;
        }
        boardEnding1_StarLight(1);
        if (--wait == 0) {
            CharFXPlay(0x10A, HERO.character);
        }
        HuPrcVSleep();
    }
    boardEnding1_StarProc = omAddPrcObj(boardEnding1_StarFloat, 0x5010, 0x2000, 0);
}

// The star circles around the hero and rises.
void boardEnding1_StarCircle(void) {
    Vec2f screen;
    f32 radius;
    f32 spin;
    f32 angle;
    f32 speed;
    f32 speedY;
    f32 step;
    f32 pan;
    s32 leave;
    s16 sound;

    radius = 350.0f;
    spin = 0.0f;
    speedY = 1.0f;
    speed = 1.0f;
    leave = 0;
    boardEnding1_StarEffect = MBTrailCreate(boardEnding1_StarObj, 1);
    angle = 0.0f;
    step = 5.0f;
    sound = HuAudFXPlay(0x36F);
    do {
        if (leave == 0) {
            boardEnding1_StarObj->coords.x = -cosdf(angle) * radius + boardEnding1_StarThankPos.x;
            boardEnding1_StarObj->coords.y += speedY * 1.304f;
            boardEnding1_StarObj->coords.z = sindf(angle) * radius + boardEnding1_StarThankPos.z;
            Hu3DCam3DToViewport(0, &boardEnding1_StarObj->coords, &screen);
            pan = screen.x * 0.3f + 16.0f;
            if (pan < 16.0f) {
                pan = 16.0f;
            }
            if (pan > 112.0f) {
                pan = 112.0f;
            }
            HuAudFXPanSet(sound, pan);
            angle += step * speed;
            if (angle <= 720.0f) {
                speed += 0.01f;
                radius -= 1.3f;
            } else if (angle < 1090.0f) {
                speed *= 0.99f;
                speedY -= 0.01f;
                radius -= speed * 1.4f;
            } else {
                leave = 1;
            }
        } else {
            boardEnding1_StarObj->coords.x += speed;
            boardEnding1_StarObj->coords.y += speedY;
            if (boardEnding1_StarObj->coords.x >= 20000.0f) {
                boardEnding1_StarObj->coords.x = 20000.0f;
            }
            speed *= 1.15f;
            speedY += 0.5f;
            step = 1.0f;
        }
        spin += 30.0f;
        if (spin >= 360.0f) {
            spin -= 360.0f;
        }
        boardEnding1_StarObj->rot.x = sindf(spin);
        boardEnding1_StarObj->rot.z = cosdf(spin);
        boardEnding1_StarLight(0);
        HuPrcVSleep();
    } while (!(boardEnding1_StarObj->coords.y >= 500.0f));
    boardEnding1_StarObj->coords.y = 500.0f;
    omDelPrcObj(NULL);
}

// The star floats up and down.
void boardEnding1_StarFloat(void) {
    f32 angle;

    angle = 0.0f;
    while (TRUE) {
        boardEnding1_StarObj->coords.y += sindf(angle);
        angle += 9.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        boardEnding1_StarLight(1);
        HuPrcVSleep();
    }
}

// Changes the light on the three figures by the distance of the star.
void boardEnding1_StarLight(s32 bright) {
    Object *objs[3];
    Vec dir;
    s32 i;
    f32 light;

    objs[0] = HERO.player_obj;
    objs[1] = boardEnding1_KoopaObj;
    objs[2] = boardEnding1_GuideObj;
    for (i = 0; i < 3; i++) {
        light = 1.0f - (kmc_sqrtf(SQ(boardEnding1_StarObj->coords.x - objs[i]->coords.x) +
                                            SQ(boardEnding1_StarObj->coords.y - objs[i]->coords.y) +
                                            SQ(boardEnding1_StarObj->coords.z - objs[i]->coords.z)) - 130.9f) / 236.17801f;
        if (light < 0.0f) {
            light = 0.0f;
        }
        dir.x = boardEnding1_StarObj->coords.x - objs[i]->coords.x;
        dir.y = boardEnding1_StarObj->coords.y - objs[i]->coords.y;
        dir.z = boardEnding1_StarObj->coords.z - objs[i]->coords.z;
        MBVecNormalize(&dir);
        if (bright == 1) {
            light *= 2.0f;
            if (light > 1.0f) {
                light = 1.0f;
            }
        }
        Hu3DModelLightDirSet(objs[i]->omObj1->model[0], dir.x, dir.y, dir.z);
        Hu3DModelLightColorSet(objs[i]->omObj1->model[0], light * 255.0f, light * 250.0f, light * 230.0f);
    }
}

// START skips an ending that was seen before.
void boardEnding1_StartCheck(omObjData *obj) {
    s32 i;

    if (_CheckFlag(boardEnding1_BoardFlagTbl[boardEnding1_BoardNo]) != 0 && WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            if (!(gPlayers[i].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[i].port] & START_BUTTON)) {
                omSysExitReq = 1;
            }
        }
    }
}
