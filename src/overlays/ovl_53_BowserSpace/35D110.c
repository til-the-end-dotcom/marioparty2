/*
 * Bowser's Space. A roulette picks what Bowser does: Coins for Bowser, Coin Potluck, Chance Time, Bowser Revolution,
 * Appearing Act or Multiplying Toads. koopaEvent_ResultTbl has a function for each result. Event number 1 shows only
 * the last message of the Multiplying Toads (result 10). Mario Party 3 has the same scene (overlay koopa).
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "game/board.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

#define WINDOW_SIZE koopaEvent_MesSize
#define MESSAGE_WINDOW(mes, y)                                                                      \
    HuWinMesMaxSizeGet(1, WINDOW_SIZE, mes);                                                             \
    window = MBWinBlankCreate((320 - WINDOW_SIZE[0]) / 2, y, WINDOW_SIZE[0], WINDOW_SIZE[1])
#define MESSAGE_OPEN(mes, y)                                                                        \
    MESSAGE_WINDOW(mes, y);                                                                         \
    HuWinMesSet(window, mes, -1, -1)
#define ROULETTE_MODE work[0]
#define ROULETTE_CURSOR work[1]
#define ROULETTE_GOAL work[2]
#define ROULETTE_TIMER work[3]
/* scale.x is the speed and scale.y the direction. rot.y is how many windows it goes on after the goal, to and fro */

typedef struct IconFrame {
    /* 0x00 */ s8 time;
    /* 0x01 */ s8 x;
} IconFrame;

typedef struct WindowRect {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} WindowRect;

extern s32 koopaEvent_ResultNo; // result of the roulette
extern s32 koopaEvent_UnusedNo; // never set
extern s16 koopaEvent_PointerGroup; // the pointing hand
extern s16 koopaEvent_PointerAnim; // its picture
extern u32 koopaEvent_TickSoundFrame; // frame of the last tick
extern s16 koopaEvent_PlayerNo; // player who plays
extern s16 koopaEvent_RoulettePanels[5][5]; // windows of the roulette
extern omObjData *koopaEvent_RouletteObj; // object of the roulette
extern s16 koopaEvent_FlameGroup[2]; // the two flames beside the title
extern s16 koopaEvent_FlameAnim; // their picture
extern s16 koopaEvent_TitleAnim; // its picture
extern s16 koopaEvent_TitleGroup; // title above the roulette
extern s16 koopaEvent_FrameAnim; // its picture
extern s16 koopaEvent_FrameGroup; // frame around the roulette
extern s16 koopaEvent_RouletteWin; // window below the roulette
extern u8 koopaEvent_PointerY; // y of the pointer
extern WindowRect koopaEvent_RouletteRects[]; // windows of the roulette
extern IconFrame koopaEvent_PointerAnimTbl[]; // how the pointer moves
extern s32 koopaEvent_BackTbl[]; // background of each board
extern s32 koopaEvent_KoopaFile[]; // bowser, the same model for every board
extern s32 koopaEvent_KoopaMotions[][4]; // motions of Bowser
extern s32 koopaEvent_KoopaFaceFile[]; // face of Bowser
extern void (*koopaEvent_ResultTbl[])(void);
extern s32 koopaEvent_BoardOvlTbl[]; // overlay of each board
extern s32 koopaEvent_RouletteVibrateTbl[]; // vibration for each result, +10: for all players
extern u16 koopaEvent_PriceTbl[][3][4]; // coins by kind (one player, all players), part of the game and place
extern s32 koopaEvent_TurnTbl[][2]; // turns of the parts of the game, by length
extern char koopaEvent_CoinText[]; // number of coins as text
extern u8 koopaEvent_RouletteItems[]; // results in the windows; 6 to 9 are baits that can almost never be won
extern s32 koopaEvent_RoulettePlayer; // player who plays
extern s16 koopaEvent_MesSize[]; // size of the message window
extern s16 koopaEvent_BoardNo; // the board
extern Object *koopaEvent_KoopaObj; // bowser

s32 koopaEvent_PriceGet(s32 type, s32 playerNo);
void koopaEvent_Main(void);
void koopaEvent_QuitCheck(omObjData *obj);
void koopaEvent_Exit(void);
void koopaEvent_RouletteInit(void);
void koopaEvent_PointerKill(void);
void koopaEvent_RouletteKill(void);
void koopaEvent_PointerCreate(void);
void koopaEvent_RouletteCreate(s32 playerNo);
void koopaEvent_RouletteStart(void);
void koopaEvent_StatusShow(void);

// Overlay entry: a player landed on Bowser's Space.
void koopaEvent_OvlEntry(void) {
    omInitObjMan(30, 20);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    HmfLightDirSet(1, 16.0f, 71.0f, -94.0f);
    HmfLightDirSet(2, 9.0f, 109.0f, 48.0f);
    HmfLightColorSet(2, 226, 251, 35);
    HmfLightStatSet(1, 1, 1);
    HmfLightStatSet(2, 1, 1);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    MBSprSlotInit();
    MBStatusInit();
    MBStatusColorSet(0, gPlayers[0].player_space_color);
    MBStatusColorSet(1, gPlayers[1].player_space_color);
    MBStatusColorSet(2, gPlayers[2].player_space_color);
    MBStatusColorSet(3, gPlayers[3].player_space_color);
    MBStatusDispSideSet(0, 1);
    MBStatusDispSideSet(1, 1);
    MBStatusDispSideSet(2, 1);
    MBStatusDispSideSet(3, 1);
    HuWinInit();
    omAddPrcObj(koopaEvent_Main, 0x5000, 0x2000, 0);
    omAddObj(1000, 0, 0, -1, koopaEvent_QuitCheck);
    koopaEvent_BoardNo = GwSystem.current_board_index;
    koopaEvent_PlayerNo = GwSystem.current_player_index;
}

// Runs the scene.
void koopaEvent_Main(void) {
    s32 window;

    MBBackLoad(koopaEvent_BackTbl[koopaEvent_BoardNo]);
    MBCameraNearFarSet(80.0f, 8000.0f);
    koopaEvent_KoopaObj = MBModelFileCreate(koopaEvent_KoopaFile[koopaEvent_BoardNo], 13, 1.0f, 3.0f, koopaEvent_KoopaMotions[koopaEvent_BoardNo]);
    MBGuideFaceCreate(koopaEvent_KoopaObj, 2, 9, koopaEvent_KoopaFaceFile[0]);
    MBModelTempAllocFree(koopaEvent_KoopaObj);
    koopaEvent_KoopaObj->coords.x = 0.0f;
    koopaEvent_KoopaObj->coords.y = 0.0f;
    koopaEvent_KoopaObj->coords.z = 0.0f;
    koopaEvent_KoopaObj->scale.x = koopaEvent_KoopaObj->scale.y = koopaEvent_KoopaObj->scale.z = 2.0f;
    MBMotionSet(koopaEvent_KoopaObj, 0, 2);
    koopaEvent_RouletteInit();
    koopaEvent_RouletteCreate(koopaEvent_PlayerNo);
    PlayMusic(0x12);
    InitFadeIn(3, 16);
    HuPrcSleep(16);
    if (omovlevtno == 1) {
        koopaEvent_ResultNo = 10;
    } else {
        HuAudFXPlay(0x333);
        HuWinInsertMesSizeSet(mbCharNameMesTbl[gPlayers[koopaEvent_PlayerNo].character], 0);
        MESSAGE_WINDOW(0x262, 45);
        HuWinInsertMesSet(window, mbCharNameMesTbl[gPlayers[koopaEvent_PlayerNo].character], 0);
        HuWinMesSet(window, 0x262, -1, -1);
        MBWinSpinOpen(window);
        MBWinInputWait(window, koopaEvent_PlayerNo);
        MBWinSpinClose(window);
        HuAudFXPlay(0x123);
        MBMotionShiftSet(koopaEvent_KoopaObj, 1, 0, 8, 0);
        MBMotionEndShiftSet(koopaEvent_KoopaObj, 0, 2);
        HuPrcSleep(20);
        koopaEvent_RouletteStart();
        while (koopaEvent_RouletteObj != NULL) {
            HuPrcVSleep();
        }
    }
    koopaEvent_ResultTbl[koopaEvent_ResultNo]();
    InitFadeOut(3, 20);
    HuAudSeqFadeOut(60);
    HuPrcSleep(20);
    koopaEvent_Exit();
    omOvlKill();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Leaves when the scene is stopped.
void koopaEvent_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        koopaEvent_Exit();
    }
}

// Leaves to Chance Time, to the board where the Toads multiply, or back to the board.
void koopaEvent_Exit(void) {
    s32 i;

    MBBackKill();
    MBBackClose();
    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBMotionEndShiftClose();
    HuWinAllKill();
    if (koopaEvent_ResultNo == 2) {
        _SetFlag(FLAG_KOOPA_CHANCE_TIME);
        omOvlGotoEx(OVL_CHANCE_TIME, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
        for (i = 0; i < 4; i++) {
            gPlayers[i].group = 1;
        }
        gPlayers[koopaEvent_PlayerNo].group = 0;
    } else if (koopaEvent_ResultNo == 5) {
        omOvlCallEx(koopaEvent_BoardOvlTbl[koopaEvent_BoardNo], 4,
                    OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
        omOvlHisChg(1, OVL_KOOPA_EVENT, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
    } else {
        omOvlReturnEx(1);
    }
}

// Sound of the pointer, at most every four frames.
void koopaEvent_TickSoundPlay(void) {
    if (nnRetraceCount >= (koopaEvent_TickSoundFrame + 4)) {
        HuAudFXPlay(0x324);
        koopaEvent_TickSoundFrame = nnRetraceCount;
    }
}

// The roulette comes in, runs until A is pressed and shows the result.
void koopaEvent_RouletteMain(omObjData *obj) {
    s16 *panel;
    s32 i;
    s32 value;
    s32 goal;
    s32 lucky;

    switch (obj->ROULETTE_MODE) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < 5; i++) {
                panel = koopaEvent_RoulettePanels[i];
                HuWinPosSet(panel[0], panel[1] + panel[3] / 2, panel[2] + panel[4] / 2 + (s16)obj->trans.y);
            }
            if (koopaEvent_FrameGroup != -1) {
                SprPosSet(koopaEvent_FrameGroup, 0, koopaEvent_RoulettePanels[0][1] + 100, (s32)obj->trans.y + koopaEvent_RoulettePanels[0][2] + 50);
            }
            if (koopaEvent_TitleGroup != -1) {
                SprPosSet(koopaEvent_TitleGroup, 0, koopaEvent_RoulettePanels[0][1] + 100, (s32)obj->trans.y + koopaEvent_RoulettePanels[0][2] - 30);
            }
            for (i = 0; i < 2; i++) {
                if (koopaEvent_FlameGroup[i] != -1) {
                    SprPosSet(koopaEvent_FlameGroup[i], 0, koopaEvent_RoulettePanels[0][1] + i * 200, (s32)obj->trans.y + koopaEvent_RoulettePanels[0][2] - 40);
                }
            }
            if (obj->trans.y >= 288.0f) {
                koopaEvent_TickSoundPlay();
                HuWinDispOn(koopaEvent_RouletteWin);
                obj->ROULETTE_MODE = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->ROULETTE_CURSOR = 0;
                obj->ROULETTE_TIMER = 0;
                obj->trans.z = 0.0f;
                for (i = 0; i < 5; i++) {
                    // Unused in the game: this loop does nothing.
                }
                lucky = rand8() % 50;
                i = rand8();
                if (i < 76.8) {
                    obj->rot.y = 0.0f;
                } else if (i < 115.2) {
                    obj->rot.y = 1.0f;
                } else if (i < 161.28) {
                    obj->rot.y = 2.0f;
                } else if (i < 186.88) {
                    obj->rot.y = 3.0f;
                } else if (i < 199.68) {
                    obj->rot.y = 4.0f;
                } else if (i < 225.28) {
                    obj->rot.y = -1.0f;
                } else if (i < 243.20000000000002) {
                    obj->rot.y = -2.0f;
                } else {
                    obj->rot.y = -3.0f;
                }
                if (lucky == 25) {
                    for (i = 0; i < 5; i++) {
                        if (koopaEvent_RouletteItems[i] >= 6) {
                            goal = i - (s32)obj->rot.y;
                            break;
                        }
                    }
                    if (goal < 0) {
                        goal += 5;
                    } else {
                        goal %= 5;
                    }
                } else {
                    do {
                        goal = (rand8() % 5) - (s32)obj->rot.y;
                        if (goal < 0) {
                            goal += 5;
                        } else {
                            goal %= 5;
                        }
                    } while (koopaEvent_RouletteItems[goal] >= 6);
                }
                obj->ROULETTE_GOAL = goal;
                i = rand8();
                if (i < 153.6) {
                    obj->mdlcnt = 20;
                } else if (i < 230.4) {
                    obj->mdlcnt = 14;
                } else {
                    obj->mdlcnt = 8;
                }
                obj->mtncnt = 0;
                koopaEvent_PointerCreate();
            }
            break;
        case 1:
            if (gPlayers[koopaEvent_RoulettePlayer].flags & PLAYER_IS_CPU) {
                obj->trans.z = 1.0f;
            } else if (HuPadBtnDown[gPlayers[koopaEvent_RoulettePlayer].port] & A_BUTTON) {
                obj->trans.z = 1.0f;
            }
            if (obj->mtncnt != 0) {
                obj->scale.x = obj->mdlcnt / 100.0f;
            }
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->ROULETTE_TIMER != 0 && obj->scale.x <= 0.08f) {
                    obj->ROULETTE_TIMER--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->ROULETTE_CURSOR++;
                    obj->ROULETTE_CURSOR %= 5;
                } else {
                    obj->ROULETTE_CURSOR--;
                    if (obj->ROULETTE_CURSOR >= 0x80) {
                        obj->ROULETTE_CURSOR = 4;
                    }
                }
                koopaEvent_TickSoundPlay();
            }
            for (i = 0; i < 5; i++) {
                panel = koopaEvent_RoulettePanels[i];
                if (i == obj->ROULETTE_CURSOR) {
                    HuWinBGColSet(panel[0], 0, 200, 0);
                    HuWinBGTPLvlSet(panel[0], 0x100);
                    HuWinPriSet(panel[0], 9000);
                } else {
                    HuWinBGColSet(panel[0], 64, 64, 128);
                    HuWinBGTPLvlSet(panel[0], 0);
                    HuWinPriSet(panel[0], 10000);
                }
            }
            if (obj->ROULETTE_CURSOR == obj->ROULETTE_GOAL || obj->scale.x < 1.0f) {
                if (obj->trans.z != 0.0f && obj->mtncnt == 0) {
                    obj->scale.x -= 0.02;
                }
            }
            if (obj->scale.x <= 0.08f || obj->mtncnt != 0) {
                if (obj->mtncnt == 0) {
                    obj->scale.x = 0.08f;
                }
                if (obj->ROULETTE_CURSOR == obj->ROULETTE_GOAL && obj->ROULETTE_TIMER == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((obj->rot.y > 0.0f) ? (obj->rot.y <= 0.5f) : (0.0f - obj->rot.y <= 0.5f)) {
                        HuAudFXPlay(0x325);
                        obj->ROULETTE_MODE = 2;
                        obj->ROULETTE_TIMER = 60;
                        HuWinMesClear(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0]);
                        if (koopaEvent_RouletteItems[obj->ROULETTE_CURSOR] == 0) {
                            HuWinInsertMesSet(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0], (u32)koopaEvent_CoinText, 0);
                            HuWinInsertMesSizeSet((u32)koopaEvent_CoinText, 0);
                        }
                        HuWinMesSet(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0], koopaEvent_RouletteItems[obj->ROULETTE_CURSOR] + 0x258, -2, 4);
                        HuWinMesColSet(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0], 1);
                        HuWinMesPalFirstSet(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0], 160, 160, 160);
                        HuWinBGColSet(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0], 254, 255, 208);
                        HuWinMesSpeedSet(koopaEvent_RoulettePanels[obj->ROULETTE_CURSOR][0], 0);
                        value = koopaEvent_RouletteVibrateTbl[koopaEvent_RouletteItems[obj->ROULETTE_GOAL]];
                        if (value != 0) {
                            if (value > 10) {
                                for (i = 0; i < 4; i++) {
                                    switch (value - 10) {
                                        case 3:
                                            MBPlayerVibrateSet(i, 3);
                                            break;
                                        case 4:
                                            MBPlayerVibrateSet(i, 4);
                                            break;
                                        case 5:
                                            MBPlayerVibrateSet(i, 5);
                                            break;
                                    }
                                }
                            } else {
                                switch (value) {
                                    case 3:
                                        MBPlayerVibrateSet(koopaEvent_PlayerNo, 3);
                                        break;
                                    case 4:
                                        MBPlayerVibrateSet(koopaEvent_PlayerNo, 4);
                                        break;
                                    case 5:
                                        MBPlayerVibrateSet(koopaEvent_PlayerNo, 5);
                                        break;
                                }
                            }
                        }
                    } else {
                        obj->mtncnt = 1;
                        if (obj->rot.y >= 0.5f) {
                            obj->rot.y -= 1.0f;
                            obj->ROULETTE_GOAL++;
                            obj->ROULETTE_GOAL %= 5;
                        } else {
                            obj->rot.y += 1.0f;
                            obj->scale.y = 1.0f;
                            obj->ROULETTE_GOAL--;
                            if (obj->ROULETTE_GOAL >= 0x80) {
                                obj->ROULETTE_GOAL = 4;
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->ROULETTE_TIMER == 0) {
                obj->ROULETTE_MODE = 4;
                koopaEvent_PointerKill();
            } else {
                obj->ROULETTE_TIMER--;
                obj->rot.z += 1.0f;
                if (obj->rot.z >= 13.0f) {
                    obj->rot.z -= 13.0f;
                }
            }
            break;
        case 3:
            break;
        case 4:
            obj->trans.y -= 32.0f;
            for (i = 0; i < 5; i++) {
                panel = koopaEvent_RoulettePanels[i];
                HuWinPosSet(panel[0], panel[1] + panel[3] / 2, panel[2] + panel[4] / 2 + (s16)obj->trans.y);
            }
            if (koopaEvent_FrameGroup != -1) {
                SprPosSet(koopaEvent_FrameGroup, 0, koopaEvent_RoulettePanels[0][1] + 100, (s32)obj->trans.y + koopaEvent_RoulettePanels[0][2] + 50);
            }
            if (koopaEvent_TitleGroup != -1) {
                SprPosSet(koopaEvent_TitleGroup, 0, koopaEvent_RoulettePanels[0][1] + 100, (s32)obj->trans.y + koopaEvent_RoulettePanels[0][2] - 30);
            }
            for (i = 0; i < 2; i++) {
                if (koopaEvent_FlameGroup[i] != -1) {
                    SprPosSet(koopaEvent_FlameGroup[i], 0, koopaEvent_RoulettePanels[0][1] + i * 200, (s32)obj->trans.y + koopaEvent_RoulettePanels[0][2] - 40);
                }
            }
            if (obj->trans.y <= 0.0f) {
                koopaEvent_ResultNo = koopaEvent_RouletteItems[obj->ROULETTE_GOAL];
                koopaEvent_RouletteKill();
            }
            break;
    }
    if (koopaEvent_PointerGroup != -1) {
        for (i = 0; !(obj->rot.z < (&koopaEvent_PointerAnimTbl[i])->time); i++) {
        }
        SprPosSet(koopaEvent_PointerGroup, 0, koopaEvent_PointerAnimTbl[i].x + 50, koopaEvent_PointerY + obj->ROULETTE_CURSOR * 20);
    }
}

// Result of the roulette.
s32 koopaEvent_ResultGet(void) {
    return koopaEvent_ResultNo;
}

// Returns a value that is never set.
s32 koopaEvent_UnusedNoGet(void) {
    return koopaEvent_UnusedNo;
}

// State of the roulette, -1 without one.
s32 koopaEvent_RouletteModeGet(void) {
    if (koopaEvent_RouletteObj == NULL) {
        return -1;
    }
    return koopaEvent_RouletteObj->ROULETTE_MODE;
}

// Clears the windows of the roulette.
void koopaEvent_RouletteInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(koopaEvent_RoulettePanels); i++) {
        koopaEvent_RoulettePanels[i][0] = -1;
    }

    koopaEvent_RouletteObj = NULL;

    for (i = 0; i < ARRAY_COUNT(koopaEvent_FlameGroup); i++) {
        koopaEvent_FlameGroup[i] = -1;
    }

    koopaEvent_FlameAnim = -1;
    koopaEvent_TitleAnim = -1;
    koopaEvent_TitleGroup = -1;
    koopaEvent_FrameAnim = -1;
    koopaEvent_FrameGroup = -1;
    koopaEvent_PointerAnim = -1;
    koopaEvent_PointerGroup = -1;
    koopaEvent_ResultNo = -1;
    koopaEvent_RouletteWin = -1;
}

// Removes the hand.
void koopaEvent_PointerKill(void) {
    if (koopaEvent_PointerGroup != -1) {
        SprKill(koopaEvent_PointerGroup);
        koopaEvent_PointerGroup = -1;
    }
    if (koopaEvent_PointerAnim != -1) {
        SprAnimKill(koopaEvent_PointerAnim);
        koopaEvent_PointerAnim = -1;
    }
}

// Removes the roulette.
void koopaEvent_RouletteKill(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(koopaEvent_RoulettePanels); i++) {
        s16 *temp = koopaEvent_RoulettePanels[i];
        if (temp[0] != -1) {
            HuWinKill(temp[0]);
            temp[0] = -1;
        }
    }

    if (koopaEvent_RouletteWin != -1) {
        HuWinKill(koopaEvent_RouletteWin);
        koopaEvent_RouletteWin = -1;
    }

    if (koopaEvent_RouletteObj != NULL) {
        omDelObj(koopaEvent_RouletteObj);
        koopaEvent_RouletteObj = NULL;
    }

    if (koopaEvent_FrameGroup != -1) {
        SprKill(koopaEvent_FrameGroup);
        koopaEvent_FrameGroup = -1;
    }

    if (koopaEvent_FrameAnim != -1) {
        SprAnimKill(koopaEvent_FrameAnim);
        koopaEvent_FrameAnim = -1;
    }

    if (koopaEvent_TitleGroup != -1) {
        SprKill(koopaEvent_TitleGroup);
        koopaEvent_TitleGroup = -1;
    }

    if (koopaEvent_TitleAnim != -1) {
        SprAnimKill(koopaEvent_TitleAnim);
        koopaEvent_TitleAnim = -1;
    }

    for (i = 0; i < ARRAY_COUNT(koopaEvent_FlameGroup); i++) {
        if (koopaEvent_FlameGroup[i] != -1) {
            SprKill(koopaEvent_FlameGroup[i]);
            koopaEvent_FlameGroup[i] = -1;
        }
    }

    if (koopaEvent_FlameAnim != -1) {
        SprAnimKill(koopaEvent_FlameAnim);
        koopaEvent_FlameAnim = -1;
    }

    koopaEvent_PointerKill();
}

// Creates the frame, the title and the flames.
void koopaEvent_SpritesCreate(void) {
    void *data;
    s32 i;

    if (koopaEvent_FrameGroup == -1) {
        koopaEvent_FrameGroup = SprCreate(1, 5);
        data = DataRead(0xA0019);
        koopaEvent_FrameAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(koopaEvent_FrameGroup, 0, koopaEvent_FrameAnim, 0);
        SprPrioSet(koopaEvent_FrameGroup, 0, 0x4770);
        SprAttrSet(koopaEvent_FrameGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(koopaEvent_FrameGroup, 0, koopaEvent_RoulettePanels[0][1] + 100, koopaEvent_RoulettePanels[0][2] + 50);
        HuSprColorSet(koopaEvent_FrameGroup, 0, 0, 0, 0);
        koopaEvent_TitleGroup = SprCreate(1, 5);
        data = DataRead(0xA001C);
        koopaEvent_TitleAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(koopaEvent_TitleGroup, 0, koopaEvent_TitleAnim, 0);
        SprPrioSet(koopaEvent_TitleGroup, 0, 0x4770);
        SprAttrSet(koopaEvent_TitleGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(koopaEvent_TitleGroup, 0, koopaEvent_RoulettePanels[0][1] + 100, koopaEvent_RoulettePanels[0][2] - 30);
        data = DataRead(0xA010D);
        koopaEvent_FlameAnim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 2; i++) {
            koopaEvent_FlameGroup[i] = SprCreate(1, 5);
            SprAnimSet(koopaEvent_FlameGroup[i], 0, koopaEvent_FlameAnim, 1);
            SprPrioSet(koopaEvent_FlameGroup[i], 0, 0x4770);
            SprAttrSet(koopaEvent_FlameGroup[i], 0, HUSPR_ATTR_XLU);
            SprPosSet(koopaEvent_FlameGroup[i], 0, koopaEvent_RoulettePanels[0][1] + i * 200, koopaEvent_RoulettePanels[0][2] - 40);
            HuSprColorSet(koopaEvent_FlameGroup[i], 0, 0xFF, 0, 0);
        }
    }
}

// Creates the hand.
void koopaEvent_PointerCreate(void) {
    void *data;

    if (koopaEvent_PointerGroup == -1) {
        koopaEvent_PointerGroup = SprCreate(1, 5);
        data = DataRead(0xA001D);
        koopaEvent_PointerAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(koopaEvent_PointerGroup, 0, koopaEvent_PointerAnim, 0);
        SprPrioSet(koopaEvent_PointerGroup, 0, 0x100);
        SprAttrSet(koopaEvent_PointerGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(koopaEvent_PointerGroup, 0, 0x32, koopaEvent_PointerY);
    }
}

// Creates the five windows: twice Coins for Bowser, a bait and two others, mixed.
void koopaEvent_RouletteCreate(s32 playerNo) {
    s16 *panel;
    WindowRect *rects;
    omObjData *obj;
    s32 i;
    s32 a;
    s32 b;
    u8 temp;

    rects = koopaEvent_RouletteRects;
    b = 0xFF;
    for (i = 0; i < 5; i++) {
        panel = koopaEvent_RoulettePanels[i];
        panel[1] = rects[i].x;
        panel[2] = rects[i].y;
        panel[3] = rects[i].w;
        panel[4] = rects[i].h;
        panel[0] = HuWinCreate(panel[1] + panel[3] / 2, panel[2] + panel[4] / 2, panel[3], panel[4], 0, WIN_CREATE_FREE);
        HuWinStub(panel[0]);
        HuWinCenterPointSet(panel[0], panel[3] / 2, panel[4] / 2);
        HuWinBGTPLvlSet(panel[0], 0);
        if (i < 2) {
            koopaEvent_RouletteItems[i] = 0;
        } else if (i == 2) {
            koopaEvent_RouletteItems[2] = (rand8() & 3) + 6;
        } else {
            do {
                a = rand8() % 150;
                if (a < 50) {
                    koopaEvent_RouletteItems[i] = 1;
                } else if (a < 90) {
                    koopaEvent_RouletteItems[i] = 2;
                } else if (a < 120) {
                    koopaEvent_RouletteItems[i] = 3;
                } else if (MBItemKoopaBombCheck()) {
                    koopaEvent_RouletteItems[i] = 5;
                } else if (a < 140) {
                    koopaEvent_RouletteItems[i] = 5;
                } else {
                    koopaEvent_RouletteItems[i] = 4;
                }
            } while (i == 4 && koopaEvent_RouletteItems[4] == b);
            if (i == 3) {
                b = koopaEvent_RouletteItems[3];
            }
        }
    }
    for (i = 0; i < 10; i++) {
        do {
            a = rand8() % 5;
            b = rand8() % 5;
        } while (a == b);
        temp = koopaEvent_RouletteItems[a];
        koopaEvent_RouletteItems[a] = koopaEvent_RouletteItems[b];
        koopaEvent_RouletteItems[b] = temp;
    }
    for (i = 0; i < 5; i++) {
        panel = koopaEvent_RoulettePanels[i];
        if (koopaEvent_RouletteItems[i] == 0) {
            sprintf(koopaEvent_CoinText, "%d", koopaEvent_PriceGet(0, koopaEvent_PlayerNo));
            HuWinInsertMesSet(panel[0], (u32)koopaEvent_CoinText, 0);
            HuWinInsertMesSizeSet((u32)koopaEvent_CoinText, 0);
        }
        HuWinMesSet(panel[0], koopaEvent_RouletteItems[i] + 0x258, -2, 4);
        HuWinMesSpeedSet(panel[0], 0);
    }
    koopaEvent_RouletteObj = obj = omAddObj(-0x8000, 0, 0, -1, koopaEvent_RouletteMain);
    obj->ROULETTE_MODE = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    koopaEvent_SpritesCreate();
    koopaEvent_RoulettePlayer = playerNo;
    koopaEvent_RouletteWin = HuWinCreate(95, 200, 130, 20, 0, 0);
    HuWinBGTPLvlSet(koopaEvent_RouletteWin, 0);
    HuWinMesSet(koopaEvent_RouletteWin, 0x27C, -1, -1);
    HuWinMesSpeedSet(koopaEvent_RouletteWin, 0);
    MBWinInputWait(koopaEvent_RouletteWin, koopaEvent_PlayerNo);
    HuWinDispOff(koopaEvent_RouletteWin);
}

// Lets the roulette come in.
void koopaEvent_RouletteStart(void) {
    koopaEvent_RouletteObj->ROULETTE_MODE = 0;
}

// Price for a player, by turn and rank.
s32 koopaEvent_PriceGet(s32 type, s32 playerNo) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (GwSystem.current_turn <= koopaEvent_TurnTbl[GwSystem.current_game_length][i]) {
            break;
        }
    }
    return koopaEvent_PriceTbl[type][i][MBPlayerRankGet(playerNo)];
}

// Coins for Bowser: the player pays.
void koopaEvent_CoinTake(void) {
    s32 window;
    s32 coins;
    s32 mes;
    s32 mesAfter;

    coins = koopaEvent_PriceGet(0, koopaEvent_PlayerNo);
    if (gPlayers[koopaEvent_PlayerNo].coins >= coins) {
        mes = 0x263;
        mesAfter = 0x264;
    } else if (gPlayers[koopaEvent_PlayerNo].coins > 0) {
        mes = 0x265;
        mesAfter = 0x266;
    } else {
        mes = 0x267;
        coins = -10;
        mesAfter = 0x268;
    }
    HuWinInsertMesSizeSet((u32)koopaEvent_CoinText, 0);
    MESSAGE_WINDOW(mes, 80);
    HuWinInsertMesSet(window, (u32)koopaEvent_CoinText, 0);
    HuWinMesSet(window, mes, -1, -1);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    HuWinKill(window);
    koopaEvent_StatusShow();
    MBMotionSet(koopaEvent_KoopaObj, 1, 0);
    MBMotionEndShiftSet(koopaEvent_KoopaObj, 0, 2);
    HuPrcSleep(14);
    MBPlayerVibrateSet(koopaEvent_PlayerNo, 4);
    MBCoinTakeCreate(koopaEvent_PlayerNo, -coins);
    HuPrcSleep(45);
    MESSAGE_OPEN(mesAfter, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    HuAudFXPlay(0x332);
    MBMotionShiftSet(koopaEvent_KoopaObj, 2, 0, 6, 2);
    HuPrcSleep(30);
}

// Bowser's Coin Potluck: all players pay.
void koopaEvent_CoinTakeAll(void) {
    s32 best;
    s32 isBest;
    s32 i;
    s32 mes;
    s32 coins;
    s32 mesAfter;
    s32 window;
    s32 bestNo;

    best = 0;
    mes = 0x269;
    mesAfter = 0x26A;
    coins = koopaEvent_PriceGet(1, koopaEvent_PlayerNo);
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins < coins) {
            mesAfter = 0x26C;
            mes = 0x26B;
        }
        best += gPlayers[i].coins == 0;
    }
    if (best == 4) {
        coins = -10;
        mes = 0x26D;
        mesAfter = 0x26E;
    }
    sprintf(koopaEvent_CoinText, "%d", coins);
    HuWinInsertMesSizeSet((u32)koopaEvent_CoinText, 0);
    MESSAGE_WINDOW(mes, 80);
    HuWinInsertMesSet(window, (u32)koopaEvent_CoinText, 0);
    HuWinMesSet(window, mes, -1, -1);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    HuWinKill(window);
    MBStatusDispMoveSet(0);
    HuPrcSleep(20);
    best = 0;
    bestNo = 0;
    for (i = 0; i < 4; i++) {
        s32 diff = gPlayers[i].coins - coins;

        if (best < diff) {
            best = diff;
            bestNo = i;
        }
    }
    MBMotionSet(koopaEvent_KoopaObj, 1, 0);
    MBMotionEndShiftSet(koopaEvent_KoopaObj, 0, 2);
    HuPrcSleep(14);
    for (i = 0; i < 4; i++) {
        isBest = i == bestNo;
        MBPlayerVibrateSet(i, 4);
        MBCoinTakeCreateSound(i, -coins, isBest);
    }
    HuPrcSleep(45);
    MESSAGE_OPEN(mesAfter, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    HuAudFXPlay(0x332);
    MBMotionShiftSet(koopaEvent_KoopaObj, 2, 0, 6, 2);
    HuPrcSleep(30);
}

// Bowser's Chance Time: announces it.
void koopaEvent_ChanceTime(void) {
    s32 window;

    MESSAGE_OPEN(0x26F, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    MBMotionSet(koopaEvent_KoopaObj, 1, 0);
    MBMotionEndShiftSet(koopaEvent_KoopaObj, 0, 2);
    HuPrcSleep(20);
}

// Bowser Revolution: all players get the same number of coins.
void koopaEvent_CoinShare(void) {
    s32 best;
    s32 isBest;
    s32 i;
    s32 coins;
    s32 bestNo;
    s32 mes;
    s32 window;

    coins = 0;
    for (i = 0; i < 4; i++) {
        coins += gPlayers[i].coins;
    }
    mes = -1;
    if (coins == 0) {
        MESSAGE_OPEN(0x274, 80);
        MBWinSpinOpen(window);
        MBWinInputWait(window, koopaEvent_PlayerNo);
        mes = 0x275;
    } else {
        MESSAGE_OPEN(0x272, 80);
        MBWinSpinOpen(window);
        MBWinInputWait(window, koopaEvent_PlayerNo);
        MBWinSpinClose(window);
        MBStatusDispMoveSet(0);
        HuPrcSleep(20);
        MBMotionSet(koopaEvent_KoopaObj, 1, 0);
        MBMotionEndShiftSet(koopaEvent_KoopaObj, 0, 2);
        HuPrcSleep(20);
        coins /= 4;
        best = 0;
        for (i = 0; i < 4; i++) {
            s32 diff;

            MBStatusPulseStart(i);
            diff = coins - gPlayers[i].coins;
            if (best < diff) {
                best = diff;
                bestNo = i;
            }
        }
        HuAudFXPlay(0x33B);
        for (i = 0; i < 60; i++) {
            MBStatusColorSet(0, i % 5);
            MBStatusColorSet(1, i % 5);
            MBStatusColorSet(2, i % 5);
            MBStatusColorSet(3, i % 5);
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            isBest = i == bestNo;
            if (gPlayers[i].coins > coins) {
                MBPlayerVibrateSet(i, 4);
            }
            MBCoinTakeCreateSound(i, coins - gPlayers[i].coins, isBest);
        }
        for (i = 0; i < 30; i++) {
            MBStatusColorSet(0, i % 5);
            MBStatusColorSet(1, i % 5);
            MBStatusColorSet(2, i % 5);
            MBStatusColorSet(3, i % 5);
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            MBStatusColorSet(i, gPlayers[i].player_space_color);
            MBStatusPulseStop(i);
        }
        HuPrcSleep(45);
        MESSAGE_OPEN(0x273, 80);
        MBWinSpinOpen(window);
        MBWinInputWait(window, koopaEvent_PlayerNo);
    }
    if (mes != -1) {
        HuWinKill(window);
        MESSAGE_OPEN(0x275, 80);
        MBWinInputWait(window, koopaEvent_PlayerNo);
    }
    MBWinSpinClose(window);
    HuAudFXPlay(0x332);
    MBMotionShiftSet(koopaEvent_KoopaObj, 2, 0, 6, 2);
    HuPrcSleep(30);
}

// Bowser's Appearing Act: he leaves and will come to the board at the end of the turn.
void koopaEvent_BoardAppear(void) {
    s32 i;
    s32 window;

    MESSAGE_OPEN(0x276, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    HuWinKill(window);
    MESSAGE_OPEN(0x277, 80);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    HuAudFXPlay(0x350);
    MBMotionShiftSet(koopaEvent_KoopaObj, 1, 0, 2, 0);
    HuPrcSleep(18);
    for (i = 0; i < 20; i++) {
        koopaEvent_KoopaObj->velocity.x += 120.0f;
        HuPrcVSleep();
    }
    MBModelDispOff(koopaEvent_KoopaObj);
    MESSAGE_OPEN(0x278, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    mbBoardData.koopaTalkF = 1;
}

// Bowser's Multiplying Toads: from now on there are two Toads.
void koopaEvent_ToadAdd(void) {
    s32 window;

    MESSAGE_OPEN(0x279, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    HuAudFXPlay(0x122);
    MBMotionSet(koopaEvent_KoopaObj, 1, 0);
    MBMotionEndShiftSet(koopaEvent_KoopaObj, 0, 2);
    HuPrcSleep(20);
    MBMasuStarModeSet();
}

// Last message of the Multiplying Toads, when the event is entered again.
void koopaEvent_ToadAddEnd(void) {
    s32 window;

    MESSAGE_OPEN(0x27A, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
    HuAudFXPlay(0x332);
    MBMotionShiftSet(koopaEvent_KoopaObj, 2, 0, 6, 2);
    HuPrcSleep(30);
}

// One of the baits was won: Bowser runs away without doing anything.
void koopaEvent_RunAway(void) {
    s32 i;
    s32 window;

    HuPrcSleep(60);
    HuAudFXPlay(0x350);
    MBMotionShiftSet(koopaEvent_KoopaObj, 1, 0, 2, 0);
    HuPrcSleep(18);
    for (i = 0; i < 20; i++) {
        koopaEvent_KoopaObj->velocity.x += 120.0f;
        HuPrcVSleep();
    }
    MBModelDispOff(koopaEvent_KoopaObj);
    MESSAGE_OPEN(0x27B, 80);
    MBWinSpinOpen(window);
    MBWinInputWait(window, koopaEvent_PlayerNo);
    MBWinSpinClose(window);
}

// Shows the coins of the player.
void koopaEvent_StatusShow(void) {
    MBStatusDuelRivalSet(koopaEvent_PlayerNo);
    MBStatusDispMoveSet(0x18);
    MBStatusDuelRivalSet(-1);
    HuPrcSleep(20);
}
