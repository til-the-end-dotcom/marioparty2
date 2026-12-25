/*
 * The main menu: the map with the six boards, the Mini-Game Land, the rules and the Option Laboratory. When Bowser
 * Land has just opened, Bowser comes with three Baby Bowsers and throws the guide Toad out (modesel_BowserComeExec).
 * If a saved game exists the menu first asks whether to go on with it.
 *
 * Entries: modesel_Init from the title screen, modesel_OvlEntry1 with a white picture, modesel_OvlEntry2 into the
 * options.
 * This file has the map, the camera, the cursor and the start of a game; the Option Laboratory is in 3875F0.c.
 * Mario Party 3 has the same screen (overlay modesel).
 */
#include "common.h"
#include "game/mgmode.h"
#include "types.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

#define PANEL_SPRITES_SET()                                                                                                                        \
    Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), "panelhook", hook);                                                                  \
    modesel_HookScreenPosGet(model, &panel, hook);                                                                                               \
    espPosSet(sprite, panel.x, panel.y + 60.0f);                                                                                                     \
    espPosSet(bowserSprite, modesel_PanelPos[5].x + panel.x - 100.0f, panel.y + 60.0f + modesel_PanelPos[5].y - 80.0f);               \
    espPosSet(modesel_SaveNoteSpr, modesel_PanelPos[9].x + panel.x - 100.0f, panel.y + 60.0f + modesel_PanelPos[9].y - 80.0f)

#define WAVE_SPRITES(num)                                                                                                              \
    for (k = 0; k < (num); k++) {                                                                                                      \
        espPosSet(sprites[k], pos[k].x + 2.0f * sindf(angles[k]), pos[k].y + 2.0f * cosdf(angles[k] * 2)); \
        angles[k] += 10;                                                                                                               \
        if (angles[k] > 360) {                                                                                                         \
            angles[k] -= 360;                                                                                                          \
        }                                                                                                                              \
    }

typedef struct CameraPose {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
} CameraPose;

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
    /* 0x04 */ char unk_04[0x28];
} FrameWork;

typedef struct BubbleSprite {
    /* 0x00 */ s32 file;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
} BubbleSprite;

typedef struct BoardPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} BoardPoint;

extern s16 modesel_CursorSpr; // the cursor
extern s16 modesel_CursorDispF; // is the cursor shown
extern u16 modesel_CursorX; // x of the cursor
extern u16 modesel_CursorY; // y of the cursor
extern s16 modesel_CursorPlaceNo; // place of the cursor
extern CursorPlace *modesel_CursorPlaces; // places of the cursor
extern s16 modesel_CursorSpeed; // frames of a move of the cursor
extern u16 modesel_ExitF; // the screen ends
extern s16 modesel_ExitReadyF; // can the screen be left
extern s16 modesel_FadeColor; // brightness of the fade
extern s16 modesel_Models[]; // models of the screen
extern s16 modesel_Motions[]; // their motions
extern Vec modesel_CameraRot; // direction of the camera
extern f32 modesel_CameraFov; // field of view
extern f32 modesel_CameraNear; // nearest distance that is drawn
extern f32 modesel_CameraFar; // farthest distance that is drawn
extern s8 modesel_CameraFixF; // the camera doesn't move
extern Vec modesel_CameraPos; // position of the camera
extern Vec modesel_CameraAt; // what the camera looks at
extern s16 modesel_ControlPort; // controller that chooses
extern s16 modesel_EntryMode; // how the screen was entered
extern CameraPose *modesel_ViewWork; // places of the camera in use
extern s16 modesel_SavedBoardNo; // board of the saved game when it goes on, or -1
extern s16 modesel_PanelStep; // order for the panel: 0 open, 1 close, -1 nothing
extern s16 modesel_SelectNo; // entry that was chosen
extern s16 modesel_NextOvl; // overlay that comes next
extern s16 modesel_ExitMode; // how the screen is left
extern s16 modesel_NextEvent; // event of the next overlay
extern s16 modesel_AllBoardsF; // all five boards are won, the sixth opens now
extern s16 modesel_BowserLandF; // flag 1: the sixth board is open
extern s16 modesel_BowserLandSeenF; // flag 0xA: the opening of the sixth board was shown
extern BoardPoint modesel_PanelPosWork[]; // places of the marks on the screen
extern CameraPose modesel_ViewTbl[]; // places of the camera
extern s16 modesel_CreditsF; // flag 0xB: the Credits Machine is finished
extern s16 modesel_CreditsFirstF; // the Credits Machine still has to be shown
extern s16 modesel_MonoF; // is the sound mono
extern s32 modesel_BoardMesTbl[][2]; // messages of each place: text of the choice, name of the board
extern s32 modesel_BoardMesTblBaby[][2]; // the same when Baby Bowser is the guide
extern s16 modesel_MesStep; // order for the messages: 0 open, 1 close, 2 show, -1 nothing
extern s16 modesel_BubbleStep; // order for the thought bubble: 0 open, 1 close, 2 show, -1 nothing
extern s16 modesel_MesWin; // window of the messages
extern s16 modesel_GreetF; // the guide says hello first
extern s32 modesel_MarkFile[]; // marks of the places that light up
extern u8 modesel_MarkColorTbl[][3]; // colors of the light
extern s16 modesel_MarkStep; // order for the marks: 0 load, 1 delete, 2 light up, -1 nothing
extern s16 modesel_SaveNoteSpr; // note on the panel: there is a saved game
extern BoardPoint modesel_PanelPos[]; // places of the marks on the panel
extern s16 modesel_SaveNoteAnim; // picture of the note
extern s16 modesel_SelectLast; // entry that was chosen last
extern ModelPose modesel_ModelTbl[]; // models of the screen
extern s16 modesel_ChoiceNo; // part of the menu: 1 map, 3 and 6 Option Laboratory
extern BubbleSprite modesel_BubbleTbl[]; // parts of the thought bubble, 8 is the picture in it
extern s32 modesel_BubblePicFile[]; // picture of each place
extern s32 modesel_BoardHostFile[]; // the guide in the costume of each board
extern s32 modesel_BoardHostMotionFile[]; // motion of each of these

void modesel_CursorFadeProc(void);
void modesel_CursorTableSet(CursorPlace *points);
void modesel_ExitWait(omObjData *);
void modesel_ModelPoseSet(ModelPose *, s16, s16);
void modesel_Init(void);
void modesel_BoardStart(void);
void modesel_Main(void);
void modesel_BowserComeExec(void);
void modesel_PanelProc(void);
void modesel_MarkProc(void);
void modesel_BubbleProc(void);
s32 modesel_BoardEntryGet(s16);
void modesel_MesProc(void);
void modesel_CursorProc(void);
void modesel_ExitCheck(omObjData *obj);
void modesel_CameraProc(void);
void modesel_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void modesel_CameraSet(s16 index);
void modesel_CursorJump(s16 index);
void modesel_CursorSpeedSet(s16 time);
void modesel_HookScreenPosGet(s16 mdl, Vec2f *out, f32 (*hook)[4]);
void modesel_OptionInit(void);
void modesel_OptionMain(void);
void modesel_RumbleCallback(FrameWork *work);
void modesel_SavedGameStart(void);
void modesel_ZoomInCallback(FrameWork *work);
s16 modesel_PlaceNextGet(s16 stickX, s16 stickY);
void modesel_MenuOpen(void);
void modesel_BabyBowserGuideSet(void);
void modesel_WaterProc(void);
void modesel_CursorPlaceSet(s16 point);
void modesel_ModelListCreate(ModelPose *poses);

// Creates camera, tasks and lights for all entries.
void modesel_Init(void) {
    modesel_EntryMode = 0;
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 15);
    HuWinInit();
    omSysObjInit();
    SLInit();
    _ClearFlag(FLAG_DEBUG_MENU);
    modesel_CameraNear = 80.0f;
    modesel_CameraFar = 8000.0f;
    modesel_CameraFov = 58.0f;
    Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
    omAddObj(10000, 0, 0, -1, modesel_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 240, 240, 240);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    omAddPrcObj(modesel_Main, 0x3F00, 0x1800, 0);
    omAddPrcObj(modesel_CursorProc, 0x3F00, 0x800, 0);
    omPrcSetStatBit(omAddPrcObj(modesel_CameraProc, 0x1100, 0x800, 0), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    modesel_FadeColor = 255;
    InitFadeIn(modesel_FadeColor, 16);
    Hu3DBackClearSet(1);
    modesel_ViewWork = modesel_ViewTbl;
    _ClearFlag(FLAG_MG_FREE);
    _ClearFlag(FLAG_BOARD_GAME);
    _ClearFlag(FLAG_BOARD_SAVED);
    _ClearFlag(FLAG_COASTER);
    _ClearFlag(FLAG_ENDING_REPLAY);
    _ClearFlag(FLAG_COASTER_LAST_GAME);
    if (_CheckFlag(FLAG_STEREO) != 0) {
        modesel_MonoF = 0;
    } else {
        modesel_MonoF = 1;
    }
    modesel_CreditsF = 0;
    modesel_CreditsFirstF = 0;
    modesel_AllBoardsF = 0;
    modesel_BowserLandF = 0;
    modesel_BowserLandSeenF = 0;
    mgVariantSelNo = -1;
    if (_CheckFlag(FLAG_WESTERN_LAND_CLEAR) != 0 && _CheckFlag(FLAG_PIRATE_LAND_CLEAR) != 0 && _CheckFlag(FLAG_HORROR_LAND_CLEAR) != 0 && _CheckFlag(FLAG_SPACE_LAND_CLEAR) != 0 && _CheckFlag(FLAG_MYSTERY_LAND_CLEAR) != 0 && _CheckFlag(FLAG_BOWSER_LAND_OPEN) == 0) {
        modesel_AllBoardsF = 1;
    }
    if (_CheckFlag(FLAG_BOWSER_LAND_OPEN) != 0) {
        modesel_BowserLandF = 1;
    }
    if (_CheckFlag(FLAG_BOWSER_LAND_CLEAR) != 0) {
        modesel_BowserLandF = 1;
        modesel_BowserLandSeenF = 1;
    }
    if (_CheckFlag(FLAG_CREDITS_SEEN) != 0) {
        if (_CheckFlag(FLAG_OPTION_EXTRA_SEEN) == 0) {
            modesel_CreditsFirstF = 1;
        }
        modesel_CreditsF = 1;
    }
    for (HuBootPadNo = 0; HuBootPadNo < 4; HuBootPadNo++) {
        if (HuGetPadInserted(HuBootPadNo) != 0) {
            break;
        }
    }
    if (HuBootPadNo == 4) {
        HuBootPadNo = -1;
    }
    modesel_ControlPort = HuBootPadNo;
    modesel_ExitMode = 0;
    modesel_NextOvl = OVL_DEBUG_MENU;
    modesel_NextEvent = 0;
    omOvlHisChg(0, OVL_MODE_SELECT, 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_5);
}

// Entry that starts with a white picture.
void modesel_OvlEntry1(void) {
    modesel_Init();
    modesel_EntryMode = 1;
    modesel_CameraFov = 38.0f;
    Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
    Hu3DBGColorSet(255, 255, 255);
}

// Entry that starts with the close camera.
void modesel_OvlEntry2(void) {
    modesel_Init();
    modesel_EntryMode = 2;
    modesel_CameraFov = 38.0f;
    Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
}

// Runs the menu from the opening to the choice.
void modesel_Main(void) {
    char text[16];
    s16 model;
    s16 next;
    void *data;

    modesel_ModelListCreate(modesel_ModelTbl);
    modesel_OptionInit();
    Hu3DModelVtxBufferCopy(modesel_Models[0]);
    Hu3DModelVtxBufferCopy(modesel_Models[7]);
    if (modesel_CreditsF == 0) {
        Hu3DModelAttrChange(modesel_Models[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(modesel_Models[8], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    omAddPrcObj(modesel_WaterProc, 0x3F00, 0x800, 0);
    model = modesel_Models[43];
    data = DataRead(0x9005B);
    HmfAnimCreate(HmfModelData[model].hmf, data, 0, "c170n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
        modesel_SelectLast = 5;
    } else {
        modesel_SelectLast = 8;
    }
    modesel_SelectNo = modesel_SelectLast;
    modesel_ChoiceNo = 1;
    if (modesel_EntryMode == 0) {
        if (modesel_AllBoardsF == 0) {
            PlayMusic(3);
        } else {
            modesel_SelectLast = 5;
            PlayMusic(0x5B);
        }
        if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
            modesel_BabyBowserGuideSet();
        }
        modesel_CameraSet(0);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(20);
        if (modesel_AllBoardsF == 0) {
            modesel_CameraMoveExec(1, 50, 1, modesel_ZoomInCallback);
        }
        modesel_GreetF = 1;
    } else if (modesel_EntryMode == 1) {
        PlayMusic(3);
        if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
            modesel_BabyBowserGuideSet();
        }
        Hu3DModelPosSet(modesel_Models[43], -223.0f, 6.0f, 80.0f);
        HmfModelData[modesel_Models[43]].rot.y = 20.0f;
        Hu3DModelPosSet(modesel_Models[50], -223.0f, 6.0f, 80.0f);
        Hu3DMotionSet(model, modesel_Motions[45]);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrChange(modesel_Models[5], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(modesel_Models[2], HU3D_ATTR_DISPOFF, 0);
        modesel_CameraSet(24);
        modesel_CameraMoveExec(25, 20, 1, (void *)-1);
        modesel_CameraMoveExec(26, 30, 0, modesel_RumbleCallback);
        modesel_CameraMoveExec(1, 20, 1, (void *)-1);
        Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(modesel_Models[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(modesel_Models[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        modesel_GreetF = 0;
    } else if (modesel_EntryMode == 2) {
        PlayMusic(4);
        modesel_CameraSet(13);
        Hu3DModelAttrChange(modesel_Models[5], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(modesel_Models[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(modesel_Models[43], -223.0f, 6.0f, 80.0f);
        HmfModelData[modesel_Models[43]].rot.y = 20.0f;
        Hu3DModelPosSet(modesel_Models[50], -223.0f, 6.0f, 80.0f);
        Hu3DMotionSet(model, modesel_Motions[45]);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        modesel_SelectNo = 6;
        modesel_ChoiceNo = 3;
        modesel_OptionMain();
        PlayMusic(3);
        modesel_CameraMoveExec(1, 20, 1, (void *)-1);
        Hu3DModelAttrChange(modesel_Models[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(modesel_Models[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(modesel_Models[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        modesel_ChoiceNo = 1;
        modesel_SelectNo = modesel_SelectLast;
    }
    modesel_MenuOpen();
    if (modesel_SavedBoardNo != -1) {
        modesel_SavedGameStart();
    }
    modesel_BubbleStep = 0;
    if (Hu3DModelMotionGet(model) != modesel_Motions[46]) {
        Hu3DMotionShiftSet(model, modesel_Motions[46], 0, 5, 0);
    }
    while (modesel_ExitF == 0) {
        HuPrcVSleep();
        if (ABS(HuPadStkX[modesel_ControlPort]) > 30 || ABS(HuPadStkY[modesel_ControlPort]) > 30) {
            next = modesel_PlaceNextGet(-HuPadStkX[modesel_ControlPort], HuPadStkY[modesel_ControlPort]);
            if (next != -1) {
                modesel_CursorPlaceSet(next);
                HuPrcSleep(6);
                modesel_SelectNo = next;
                if (modesel_BubbleStep == -1) {
                    modesel_BubbleStep = 0;
                }
            }
        }
        if (HuPadBtnDown[modesel_ControlPort] & A_BUTTON) {
            HuAudFXPlay(0xAF);
            while (modesel_BubbleStep != -1 && modesel_BubbleStep != 2) {
                HuPrcVSleep();
            }
            if (modesel_SelectNo == 8) {
                HuWinMesSet(modesel_MesWin, 0xCE, -1, -1);
                while (HuWinStatGet(modesel_MesWin) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(modesel_MesWin, 0, 0) != 0) {
                    HuWinMesSet(modesel_MesWin, 0xCD, -1, -1);
                    while (HuWinStatGet(modesel_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    continue;
                }
            }
            if (modesel_SelectNo == 9) {
                HuWinInsertMesSet(modesel_MesWin, GwSystem.current_board_index + 0xBE, 0);
                HuWinInsertMesSet(modesel_MesWin, GwSystem.current_game_length + 0xBB, 1);
                sprintf(text, "%d", GwSystem.current_turn);
                HuWinInsertMesSet(modesel_MesWin, (u32)text, 2);
                if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
                    HuWinMesSet(modesel_MesWin, 0xE1, -1, -1);
                } else {
                    HuWinMesSet(modesel_MesWin, 0xD0, -1, -1);
                }
                while (HuWinStatGet(modesel_MesWin) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(modesel_MesWin, 0, 0) != 0) {
                    if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
                        HuWinMesSet(modesel_MesWin, 0xE0, -1, -1);
                    } else {
                        HuWinMesSet(modesel_MesWin, 0xCF, -1, -1);
                    }
                    while (HuWinStatGet(modesel_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    continue;
                }
                modesel_SavedBoardNo = GwSystem.current_board_index;
                modesel_SelectNo = modesel_BoardEntryGet(GwSystem.current_board_index);
                modesel_SavedGameStart();
            }
            modesel_PanelStep = 1;
            Hu3DMotionShiftSet(model, modesel_Motions[48], 0, 5, 2);
            while (modesel_PanelStep != -1) {
                HuPrcVSleep();
            }
            switch (modesel_SelectNo) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 8:
                    GwSystem.current_board_index = modesel_SelectNo;
                    if (modesel_SelectNo == 8) {
                        GwSystem.current_board_index = 8;
                    }
                    modesel_CameraMoveExec(4, 20, 1, (void *)-1);
                    Hu3DModelAttrChange(modesel_Models[3], HU3D_ATTR_DISPOFF, 0);
                    _SetFlag(FLAG_BOARD_GAME);
                    modesel_BoardStart();
                    while (TRUE) {
                        HuPrcVSleep();
                    }
                case 6:
                    Hu3DModelAttrChange(modesel_Models[5], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(modesel_Models[1], HU3D_ATTR_DISPOFF, 0);
                    modesel_CameraMoveExec(3, 20, 1, (void *)-1);
                    HuAudSeqFadeOut(20);
                    modesel_CameraMoveExec(5, 20, 0, (void *)-1);
                    PlayMusic(4);
                    modesel_CameraMoveExec(7, 20, 1, (void *)-1);
                    Hu3DMotionSet(model, modesel_Motions[44]);
                    modesel_ChoiceNo = 6;
                    modesel_OptionMain();
                    PlayMusic(3);
                    break;
                case 7:
                    Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelAttrChange(modesel_Models[2], HU3D_ATTR_DISPOFF, 0);
                    Hu3DBGColorSet(255, 255, 255);
                    modesel_CameraMoveExec(2, 20, 0, (void *)-1);
                    modesel_CameraMoveExec(21, 20, 0, (void *)-1);
                    modesel_CameraMoveExec(22, 40, 0, modesel_RumbleCallback);
                    HuAudSeqFadeOut(60);
                    modesel_CameraMoveExec(23, 20, 1, (void *)-1);
                    HuPrcSleep(10);
                    modesel_ExitF = 1;
                    modesel_ExitReadyF = 1;
                    modesel_ExitMode = 2;
                    modesel_NextOvl = OVL_MINIGAME_LAND;
                    WipeColorSet(255, 255, 255);
                    while (TRUE) {
                        HuPrcVSleep();
                    }
            }
            Hu3DMotionSet(model, modesel_Motions[45]);
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            modesel_CameraMoveExec(1, 20, 1, (void *)-1);
            Hu3DModelAttrChange(modesel_Models[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(modesel_Models[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(modesel_Models[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            modesel_ChoiceNo = 1;
            if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) != 0) {
                modesel_SelectNo = 9;
            } else {
                modesel_SelectNo = modesel_SelectLast;
            }
            modesel_PanelStep = 0;
            do {
                HuPrcVSleep();
            } while (modesel_PanelStep == 0);
            if (modesel_SavedBoardNo != -1) {
                modesel_SavedGameStart();
            }
            modesel_BubbleStep = 0;
            if (Hu3DModelMotionGet(model) != modesel_Motions[46]) {
                Hu3DMotionShiftSet(model, modesel_Motions[46], 0, 5, 0);
            }
        }
    }
    modesel_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Short rumble every eight frames of a camera move.
void modesel_RumbleCallback(FrameWork *work) {
    if (!(work->frame & 7)) {
        RepeatVibrator(modesel_ControlPort, 5, 0, 5);
    }
}

// Goes on with the saved game.
void modesel_SavedGameStart(void) {
    s16 model = modesel_Models[43];

    modesel_PanelStep = 1;
    _SetFlag(FLAG_BOARD_GAME);
    Hu3DMotionShiftSet(model, modesel_Motions[48], 0, 5, 2);
    while (modesel_PanelStep != -1) {
        HuPrcVSleep();
    }
    modesel_CameraMoveExec(4, 20, 1, (void *)-1);
    Hu3DModelAttrChange(modesel_Models[3], HU3D_ATTR_DISPOFF, 0);
    modesel_SelectNo = modesel_BoardEntryGet(modesel_SavedBoardNo);
    modesel_BoardStart();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Narrows the field of view at the opening.
void modesel_ZoomInCallback(FrameWork *work) {
    modesel_CameraFov = sindf(work->frame * 90.0f / work->count) * -20.0f + 58.0f;
    Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
    if (work->frame == 20) {
        Hu3DMotionSet(modesel_Models[43], modesel_Motions[44]);
    }
}

// Next place in the direction of the stick.
s16 modesel_PlaceNextGet(s16 stickX, s16 stickY) {
    Vec2f dir[10];
    f32 dist[10];
    f32 dx;
    f32 dy;
    f32 len;
    f32 stickDirX;
    f32 stickDirY;
    f32 min;
    s16 nearest;
    s16 i;

    for (i = 0; i < 10; i++) {
        if (i == modesel_SelectNo) {
            dist[i] = -1.0f;
        } else {
            dx = modesel_PanelPosWork[modesel_SelectNo].x - modesel_PanelPosWork[i].x;
            dy = modesel_PanelPosWork[modesel_SelectNo].y - modesel_PanelPosWork[i].y;
            len = dist[i] = kmc_sqrtf(dx * dx + dy * dy);
            dir[i].x = dx / len;
            dir[i].y = dy / len;
        }
    }
    if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) == 0) {
        dist[9] = -1.0f;
    }
    if (modesel_BowserLandF == 0) {
        dist[5] = -1.0f;
    } else if (modesel_BowserLandSeenF == 0) {
        dist[0] = dist[1] = dist[2] = dist[3] = dist[8] = dist[4] = -1.0f;
    }
    len = kmc_sqrtf(stickX * stickX + stickY * stickY);
    stickDirX = stickX / len;
    stickDirY = stickY / len;
    for (i = 0; i < 10; i++) {
        if (!(dist[i] < 0.0f)) {
            dx = stickDirX - dir[i].x;
            dy = stickDirY - dir[i].y;
            if (kmc_sqrtf(dx * dx + dy * dy) > 0.5f) {
                dist[i] = -1.0f;
            }
        }
    }
    min = 100000.0f;
    nearest = -1;
    for (i = 0; i < 10; i++) {
        if (!(dist[i] < 0.0f) && dist[i] < min) {
            min = dist[i];
            nearest = i;
        }
    }
    return nearest;
}

// Starts the tasks of the menu; the guide jumps to its place.
void modesel_MenuOpen(void) {
    Vec start;
    Vec pos;
    s16 model = modesel_Models[43];
    s16 shadow = modesel_Models[50];
    s16 i;

    omAddPrcObj(modesel_PanelProc, 0x3F00, 0x800, 0);
    omAddPrcObj(modesel_MesProc, 0x3F00, 0x800, 0);
    omAddPrcObj(modesel_BubbleProc, 0x3F00, 0x800, 0);
    omAddPrcObj(modesel_MarkProc, 0x3F00, 0x800, 0);
    if (modesel_EntryMode == 0) {
        if (modesel_AllBoardsF != 0) {
            modesel_BowserComeExec();
            _SetFlag(FLAG_BOWSER_LAND_OPEN);
            modesel_BowserLandF = 1;
            modesel_PanelStep = 0;
            i = 0;
            do {
                if (i == 10) {
                    HuAudFXPlay(0xBF);
                }
                i++;
                HuPrcVSleep();
            } while (modesel_PanelStep == 0);
            return;
        }
        if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            HuPrcVSleep();
            modesel_PanelStep = 0;
            do {
                HuPrcVSleep();
            } while (modesel_PanelStep == 0);
            return;
        }
        while (Hu3DMotionTimeGet(model) < 60.0f) {
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        HuAudFXPlay(0x122);
        start.x = HmfModelData[model].pos.x;
        start.y = HmfModelData[model].pos.y;
        start.z = HmfModelData[model].pos.z;
        for (i = 0; i < 16; i++) {
            pos.x = (-223.0f - start.x) / 15.0f * i + start.x;
            pos.y = (6.0f - start.y) / 15.0f * i + start.y;
            pos.y += sindf(i * 12.0f) * 200.0f;
            pos.z = (80.0f - start.z) / 15.0f * i + start.z;
            HmfModelData[model].rot.y = i * 1.3333334f;
            Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
            if (pos.y < start.y) {
                Hu3DModelPosSet(shadow, pos.x, 6.0f, pos.z);
            } else {
                Hu3DModelPosSet(shadow, pos.x, 15.0f, pos.z);
            }
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
        modesel_PanelStep = 0;
        while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
            HuPrcVSleep();
        }
    } else {
        HuPrcVSleep();
        modesel_PanelStep = 0;
    }
    Hu3DMotionSet(model, modesel_Motions[45]);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    while (modesel_PanelStep == 0) {
        HuPrcVSleep();
    }
}

// Bowser Land has just opened: Bowser and three Baby Bowsers walk in and throw Toad out. One of them stays as the guide.
void modesel_BowserComeExec(void) {
    s16 models[3];
    s16 shadows[3];
    s16 motModels[3];
    s16 bowserMotModels[2];
    s16 mots[7];
    Vec modelPos[3];
    Vec start;
    Vec bowserPos;
    s16 bowser;
    s16 bowserShadow;
    s16 oldModel = modesel_Models[43];
    s16 shadow = modesel_Models[50];
    s16 shadowFile;
    s16 i;
    s16 j;
    f32 x;
    f32 y;

    for (i = 0; i < 11; i++) {
        modesel_CameraFov = i / 10.0f * -20.0f + 58.0f;
        Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
        HuPrcVSleep();
    }
    HuAudFXPlay(0xBF);
    shadowFile = ModelRead3(13, 0x22B9);
    bowser = ModelRead3(0x8003C, 0x26B9);
    bowserShadow = Hu3DModelLink(shadowFile);
    mots[4] = Hu3DModelMotionGet(bowser);
    bowserMotModels[0] = ModelRead3(0x80043, 0x288);
    mots[5] = Hu3DModelMotionGet(bowserMotModels[0]);
    bowserMotModels[1] = ModelRead3(0x8003F, 0x288);
    mots[6] = Hu3DModelMotionGet(bowserMotModels[1]);
    Hu3DModelPosSet(bowser, 1500.0f, 22.0f, 50.0f);
    Hu3DModelRotSet(bowser, 0.0f, -90.0f, 0.0f);
    Hu3DMotionSet(bowser, mots[5]);
    Hu3DMotionAttrChange(bowser, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(bowserShadow, 1500.0f, 22.0f, 50.0f);
    Hu3DModelScaleSet(bowserShadow, 3.0f, 3.0f, 3.0f);
    motModels[0] = ModelRead3(0x800B3, 0x288);
    mots[1] = Hu3DModelMotionGet(motModels[0]);
    motModels[1] = ModelRead3(0x800B8, 0x288);
    mots[2] = Hu3DModelMotionGet(motModels[1]);
    motModels[2] = ModelRead3(0x800B9, 0x288);
    mots[3] = Hu3DModelMotionGet(motModels[2]);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            models[0] = ModelRead3(0x800B0, 0x22B9);
            mots[0] = Hu3DModelMotionGet(models[0]);
        } else {
            models[i] = Hu3DModelLink(models[0]);
        }
        Hu3DModelPosSet(models[i], i * 150 + 900, 22.0f, 80.0f);
        Hu3DModelRotSet(models[i], 0.0f, -90.0f, 0.0f);
        Hu3DMotionSet(models[i], mots[1]);
        Hu3DMotionAttrChange(models[i], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        shadows[i] = Hu3DModelLink(shadowFile);
        Hu3DModelPosSet(shadows[i], i * 150 + 900, 22.0f, 80.0f);
    }
    Hu3DMotionSet(oldModel, modesel_Motions[44]);
    for (i = 0; i < 10; i++) {
        y = i * 9.0f;
        HmfModelData[oldModel].rot.y = y;
        HuPrcVSleep();
    }
    for (i = 0; i < 35; i++) {
        x = 900.0f - sindf(i * 2.5714285f) * 1050.0f;
        for (j = 0; j < 3; j++) {
            HmfModelData[models[j]].pos.x = x + j * 150;
            HmfModelData[shadows[j]].pos.x = x + j * 150;
        }
        HmfModelData[bowser].pos.x = x + 600.0f;
        HmfModelData[bowserShadow].pos.x = x + 600.0f;
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(bowser, mots[4], 0, 5, 2);
    for (i = 0; i < 11; i++) {
        y = -90.0f - i * 9.0f;
        for (j = 0; j < 3; j++) {
            HmfModelData[models[j]].rot.y = y;
            if (i == 5) {
                Hu3DMotionShiftSet(models[j], mots[0], 0, 5, 2);
            }
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(models[0], mots[1], 0, 3, 2);
    Hu3DModelPosGet(models[0], &modelPos[0]);
    Hu3DMotionShiftSet(models[2], mots[1], 0, 3, 2);
    Hu3DModelPosGet(models[2], &modelPos[2]);
    for (i = 0; i < 10; i++) {
        x = modelPos[0].z - modelPos[0].z / 10.0f * i;
        HmfModelData[models[0]].pos.z = x;
        HmfModelData[models[2]].pos.z = x;
        HmfModelData[shadows[0]].pos.z = x;
        HmfModelData[shadows[2]].pos.z = x;
        x = i * 7.0f + modelPos[0].x;
        HmfModelData[models[0]].pos.x = x;
        HmfModelData[shadows[0]].pos.x = x;
        x = modelPos[2].x - i * 7.0f;
        HmfModelData[models[2]].pos.x = x;
        HmfModelData[shadows[2]].pos.x = x;
        HmfModelData[models[0]].rot.y = -180.0f - i * 9.0f;
        HmfModelData[models[2]].rot.y = i * 9.0f + -180.0f;
        if (i == 5) {
            Hu3DMotionShiftSet(models[0], mots[0], 0, 5, 2);
            Hu3DMotionShiftSet(models[2], mots[0], 0, 5, 2);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        Hu3DMotionSet(models[i], mots[2]);
        Hu3DMotionSpeedSet(models[i], 1.5f);
    }
    Hu3DModelPosGet(oldModel, &start);
    Hu3DMotionSet(oldModel, modesel_Motions[52]);
    Hu3DMotionAttrChange(oldModel, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(oldModel, 4.0f);
    Hu3DMotionSet(bowser, mots[6]);
    HuAudFXPlay(0x124);
    for (i = 0; i < 20; i++) {
        y = sindf(i * 9.0f) * 350.0f;
        if (i > 15 && y + start.y < 170.0f) {
            y = 170.0f - start.x; // original bug: should be y
        }
        if (i == 5) {
            HuAudFXPlay(0x126);
        }
        HmfModelData[oldModel].pos.y = y + start.y;
        x = i * 2.5f;
        HmfModelData[oldModel].pos.x = start.x - x;
        HmfModelData[shadow].pos.x = start.x - x;
        HmfModelData[oldModel].rot.x = i * -4.5f;
        HmfModelData[oldModel].rot.y = i * -22.5f;
        HuPrcVSleep();
    }
    for (i = 0; i < 11; i++) {
        y = i * 18.0f + -270.0f;
        HmfModelData[models[0]].rot.y = y;
        y = i * 9.0f + -180.0f;
        HmfModelData[models[1]].rot.y = y;
        HuPrcVSleep();
    }
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(models[j], mots[3], 0, 5, 2);
        Hu3DModelPosGet(models[j], &modelPos[j]);
    }
    Hu3DMotionShiftSet(bowser, mots[5], 0, 5, 2);
    Hu3DModelPosGet(oldModel, &start);
    Hu3DModelPosGet(bowser, &bowserPos);
    for (i = 0; i < 60; i++) {
        x = (sindf(i * 1.5f + 270.0f) + 1.0f) * 1500.0f;
        for (j = 0; j < 3; j++) {
            HmfModelData[models[j]].pos.x = modelPos[j].x - x;
            HmfModelData[shadows[j]].pos.x = modelPos[j].x - x;
        }
        HmfModelData[oldModel].pos.x = start.x - x;
        HmfModelData[oldModel].pos.y = sindf(i * 40) * (x / 50.0f) + start.y;
        HmfModelData[shadow].pos.x = start.x - x;
        HmfModelData[bowser].pos.x = bowserPos.x - x;
        HmfModelData[bowserShadow].pos.x = bowserPos.x - x;
        Hu3DMotionSpeedSet(bowser, i * 0.03f + 1.0f);
        HuPrcVSleep();
    }
    Hu3DModelKill(bowser);
    Hu3DModelKill(bowserShadow);
    Hu3DModelKill(bowserMotModels[0]);
    Hu3DModelKill(bowserMotModels[1]);
    for (i = 1; i < 3; i++) {
        Hu3DModelKill(models[i]);
        Hu3DModelKill(shadows[i]);
    }
    Hu3DModelKill(oldModel);
    Hu3DModelKill(shadow);
    modesel_Models[43] = oldModel = models[0];
    modesel_Models[50] = shadow = shadows[0];
    modesel_Motions[44] = mots[0];
    modesel_Motions[45] = mots[0];
    modesel_Motions[46] = mots[0];
    modesel_Motions[48] = mots[0];
    modesel_Motions[52] = mots[1];
    Hu3DMotionSet(oldModel, mots[1]);
    Hu3DMotionAttrChange(oldModel, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelPosGet(oldModel, &start);
    HmfModelData[oldModel].rot.y = 90.0f;
    for (i = 0; i < 31; i++) {
        Hu3DModelPosSet(oldModel, (-223.0f - start.x) / 30.0f * i + start.x, (6.0f - start.y) / 30.0f * i + start.y, (80.0f - start.z) / 30.0f * i + start.z);
        Hu3DModelPosSet(shadow, (-223.0f - start.x) / 30.0f * i + start.x, (6.0f - start.y) / 30.0f * i + start.y, (80.0f - start.z) / 30.0f * i + start.z);
        HuPrcVSleep();
    }
    for (i = 0; i < 11; i++) {
        y = i * -7.0f + 90.0f;
        HmfModelData[oldModel].rot.y = y;
        if (i == 5) {
            Hu3DMotionShiftSet(oldModel, mots[0], 0, 5, 2);
        }
        HuPrcVSleep();
    }
    modesel_CameraMoveExec(1, 10, 1, (void *)-1);
}

// Puts a Baby Bowser in the place of Toad as the guide.
void modesel_BabyBowserGuideSet(void) {
    s16 oldModel = modesel_Models[43];
    s16 shadow = modesel_Models[50];
    s16 motModels[2];
    s16 mots[2];
    s16 model;

    model = ModelRead3(0x800B0, 0x22B9);
    mots[0] = Hu3DModelMotionGet(model);
    motModels[0] = ModelRead3(0x800B3, 0x288);
    mots[1] = Hu3DModelMotionGet(motModels[0]);
    Hu3DModelPosSet(model, -223.0f, 6.0f, 80.0f);
    HmfModelData[model].rot.y = 20.0f;
    Hu3DModelPosSet(shadow, -223.0f, 6.0f, 80.0f);
    modesel_Models[43] = model;
    modesel_Motions[44] = mots[0];
    modesel_Motions[45] = mots[0];
    modesel_Motions[46] = mots[0];
    modesel_Motions[48] = mots[0];
    modesel_Motions[52] = mots[1];
    Hu3DModelKill(oldModel);
}

// Opens and closes the wooden panel with the marks of the places.
void modesel_PanelProc(void) {
    f32 hook[4][4];
    Vec2f panel;
    Vec start;
    Vec pos;
    s16 model;
    s16 anim = 0;
    s16 sprite = 0;
    s16 bowserAnim = 0;
    s16 bowserSprite = 0;
    s16 i;

    model = modesel_Models[51];
    modesel_PanelStep = -1;
    while (TRUE) {
        HuPrcVSleep();
        switch (modesel_PanelStep) {
            case 0:
                HuAudFXPlay(0xAE);
                modesel_SelectNo = modesel_SelectLast;
                modesel_CursorTableSet((CursorPlace *)modesel_PanelPosWork);
                modesel_CursorSpeedSet(5);
                if (modesel_GreetF != 0) {
                    modesel_MesStep = 0;
                }
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                anim = espFileLoad(0x9000F);
                sprite = InitEspriteSlot(anim, 0, 1);
                espTPLvlSet(sprite, 256);
                espPriSet(sprite, 20000);
                bowserAnim = espFileLoad(0x9001D);
                bowserSprite = InitEspriteSlot(bowserAnim, 0, 1);
                espTPLvlSet(bowserSprite, 256);
                espPriSet(bowserSprite, 20000);
                if (modesel_BowserLandF == 0) {
                    espDispOff(bowserSprite);
                }
                espPriSet(sprite, 20000);
                modesel_SaveNoteAnim = espFileLoad(0x90027);
                modesel_SaveNoteSpr = InitEspriteSlot(modesel_SaveNoteAnim, 0, 1);
                espTPLvlSet(modesel_SaveNoteSpr, 256);
                espPriSet(modesel_SaveNoteSpr, 20000);
                if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) == 0) {
                    espDispOff(modesel_SaveNoteSpr);
                }
                start.x = 120.0f;
                start.y = 760.0f;
                start.z = 0.0f;
                Hu3DMotionSet(model, modesel_Motions[51]);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                for (i = 0; i < 6; i++) {
                    pos.x = (120.0f - start.x) / 5.0f * i + start.x;
                    pos.y = (80.0f - start.y) / 5.0f * i + start.y;
                    pos.z = (0.0f - start.z) / 5.0f * i + start.z;
                    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
                    if (i == 5) {
                        Hu3DMotionSet(model, modesel_Motions[51]);
                    }
                    PANEL_SPRITES_SET();
                    HuPrcVSleep();
                }
                while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
                    if (Hu3DMotionTimeGet(model) == 6.0f) {
                        RepeatVibrator(modesel_ControlPort, 5, 0, 5);
                    }
                    if (Hu3DMotionTimeGet(model) == 26.0f) {
                        RepeatVibrator(modesel_ControlPort, 5, 0, 10);
                    }
                    PANEL_SPRITES_SET();
                    HuPrcVSleep();
                }
                for (i = 0; i < 10; i++) {
                    modesel_PanelPosWork[i].x = modesel_PanelPos[i].x + panel.x - 100.0f;
                    modesel_PanelPosWork[i].y = modesel_PanelPos[i].y + panel.y + 60.0f - 80.0f;
                }
                modesel_MarkStep = 0;
                if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) != 0) {
                    HuPrcVSleep();
                    modesel_SelectNo = 9;
                    modesel_MarkStep = 2;
                    modesel_CursorJump(9);
                } else {
                    modesel_CursorJump(modesel_SelectLast);
                }
                if (modesel_GreetF == 0 && modesel_MesStep != 2) {
                    modesel_MesStep = 0;
                }
                while (modesel_MesStep != 2) {
                    HuPrcVSleep();
                }
                if (modesel_SavedBoardNo != -1) {
                    while (modesel_BubbleStep == 0) {
                        HuPrcVSleep();
                    }
                    modesel_PanelStep = 1;
                } else {
                    modesel_CursorDispF = 1;
                    HuPrcSleep(5);
                    modesel_PanelStep = -1;
                    modesel_MarkStep = 2;
                }
                break;
            case 1:
                modesel_MesStep = 1;
                modesel_BubbleStep = 1;
                modesel_MarkStep = 1;
                modesel_CursorDispF = 0;
                start.x = HmfModelData[model].pos.x;
                start.y = HmfModelData[model].pos.y;
                start.z = HmfModelData[model].pos.z;
                for (i = 0; i < 6; i++) {
                    pos.x = (120.0f - start.x) / 5.0f * i + start.x;
                    pos.y = (800.0f - start.y) / 5.0f * i + start.y;
                    pos.z = (0.0f - start.z) / 5.0f * i + start.z;
                    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
                    PANEL_SPRITES_SET();
                    if (i == 5) {
                        Hu3DMotionSet(model, modesel_Motions[51]);
                    }
                    HuPrcVSleep();
                }
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                espKill(modesel_SaveNoteSpr);
                SprAnimKill(modesel_SaveNoteAnim);
                espKill(bowserSprite);
                SprAnimKill(bowserAnim);
                espKill(sprite);
                SprAnimKill(anim);
                modesel_PanelStep = -1;
                break;
        }
    }
}

// Lights up the mark of the chosen place and swings the note of the saved game.
void modesel_MarkProc(void) {
    s16 sprites[10];
    s16 anims[10];
    f32 waveAngle = 0.0f;
    f32 angle = 0.0f;
    f32 swing = 0.0f;
    u8 time = 0;
    f32 scale;
    u8 alpha;
    u8 r;
    u8 g;
    u8 b;
    u8 step;
    s16 sprite;
    u32 file;
    s16 i;

    modesel_MarkStep = -1;
    while (TRUE) {
        HuPrcVSleep();
        switch (modesel_MarkStep) {
            case 0:
                for (i = 0; i < 10; i++) {
                    file = modesel_MarkFile[i];
                    if (file == -1 || file == 0 || (i == 5 && modesel_BowserLandF == 0)) {
                        sprites[i] = -1;
                    } else {
                        anims[i] = espFileLoad(modesel_MarkFile[i]);
                        sprite = InitEspriteSlot(anims[i], 0, 1);
                        sprites[i] = sprite;
                        espTPLvlSet(sprite, 256);
                        espPriSet(sprite, 0x4A38);
                        espDispOff(sprite);
                    }
                }
                for (i = 0; i < 10; i++) {
                    if (sprites[i] != -1) {
                        espPosSet(sprites[i], modesel_PanelPosWork[i].x, modesel_PanelPosWork[i].y);
                    }
                }
                modesel_MarkStep = -1;
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    if (sprites[i] != -1) {
                        espKill(sprites[i]);
                        SprAnimKill(anims[i]);
                    }
                }
                modesel_MarkStep = -1;
                break;
            case 2:
                scale = sindf(angle) * 0.2f + 1.0;
                alpha = sindf(angle * 2) * 255.0f;
                angle += 5.0f;
                if (angle > 90.0f) {
                    angle = 0.0f;
                }
                step = time / 20;
                i = time - step * 20;
                r = modesel_MarkColorTbl[step][0] * 0.05f * i + modesel_MarkColorTbl[step + 1][0] * 0.05f * (20 - i);
                g = modesel_MarkColorTbl[step][1] * 0.05f * i + modesel_MarkColorTbl[step + 1][1] * 0.05f * (20 - i);
                b = modesel_MarkColorTbl[step][2] * 0.05f * i + modesel_MarkColorTbl[step + 1][2] * 0.05f * (20 - i);
                for (i = 0; i < 10; i++) {
                    if (i == 9) {
                        if (i != modesel_SelectNo) {
                            swing -= 2.0f;
                            if (swing < 0.0f) {
                                swing = 0.0f;
                            }
                        } else {
                            swing += 2.0f;
                            if (swing > 20.0f) {
                                swing = 20.0f;
                            }
                        }
                        espZRotSet(modesel_SaveNoteSpr, sindf(waveAngle) * swing);
                        waveAngle += 10.0f;
                        if (waveAngle > 360.0f) {
                            waveAngle -= 360.0f;
                        }
                    } else if (sprites[i] != -1) {
                        if (i == modesel_SelectNo) {
                            espDispOn(sprites[i]);
                        } else {
                            espDispOff(sprites[i]);
                        }
                        espScaleSet(sprites[i], scale, scale);
                        espColorSet(sprites[i], r, g, b);
                        espTPLvlSet(sprites[i], alpha);
                    }
                }
                time++;
                if (time > 100) {
                    time = 0;
                }
                break;
        }
    }
}

// Entry of the menu for a board.
s32 modesel_BoardEntryGet(s16 board) {
    switch (board) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 4;
        case 5:
            return 5;
        case 0:
        default:
            return 0;
    }
}

// Shows the messages of the guide.
void modesel_MesProc(void) {
    char text[16];
    s16 window = 0;
    s16 shown = -1;

    modesel_MesStep = -1;
    while (TRUE) {
        HuPrcVSleep();
        switch (modesel_MesStep) {
            case 0:
                window = modesel_MesWin = HuWinStyledCreate(64, 200, 3);
                HuWinPadMaskSet(window, 1 << modesel_ControlPort);
                HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
                HuWinStyledTPLvlSet(window, 240);
                HuWinStyledPriSet(window, 10000);
                HuWinStyledOpen(window, 1);
                if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) == 0) {
                    if (modesel_BowserLandF == 0 || modesel_BowserLandSeenF != 0) {
                        if (modesel_GreetF != 0) {
                            HuWinMesSet(window, 0xB9, -1, -1);
                        } else {
                            HuWinMesSet(window, 0xC4, -1, -1);
                        }
                    } else {
                        HuAudFXPlay(0xBF);
                        // Both messages are the same
                        if (modesel_GreetF != 0) {
                            HuWinMesSet(window, 0xD9, -1, -1);
                        } else {
                            HuWinMesSet(window, 0xD9, -1, -1);
                        }
                    }
                } else {
                    HuWinInsertMesSet(window, GwSystem.current_board_index + 0xBE, 0);
                    HuWinInsertMesSet(window, GwSystem.current_game_length + 0xBB, 1);
                    sprintf(text, "%d", GwSystem.current_turn);
                    HuWinInsertMesSet(window, (u32)text, 2);
                    if (modesel_BowserLandF == 0 || modesel_BowserLandSeenF != 0) {
                        HuWinMesSet(window, 0xBA, -1, -1);
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                        if (HuWinChoiceWait(window, 0, 0) != 0) {
                            HuWinMesSet(window, 0xC4, -1, -1);
                            Hu3DMotionShiftSet(modesel_Models[43], modesel_Motions[46], 0, 5, 0);
                            modesel_BubbleStep = 0;
                        } else {
                            modesel_SavedBoardNo = GwSystem.current_board_index;
                        }
                    } else {
                        HuAudFXPlay(0xBF);
                        if (modesel_AllBoardsF != 0) {
                            HuWinMesSet(window, 0xD9, -1, -1);
                        } else {
                            HuWinMesSet(window, 0xDA, -1, -1);
                        }
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                        if (HuWinChoiceWait(window, 0, 0) != 0) {
                            HuWinMesSet(window, 0xDB, -1, -1);
                        } else {
                            modesel_SavedBoardNo = GwSystem.current_board_index;
                        }
                    }
                }
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                modesel_GreetF = 0;
                modesel_MesStep = 2;
                break;
            case 1:
                HuWinStyledClose(window, 1);
                HuWinStyledKill(window);
                modesel_MesStep = -1;
                break;
            case 2:
                if (modesel_SavedBoardNo == -1) {
                    if (shown != modesel_SelectNo) {
                        if (modesel_BowserLandF == 0 || modesel_BowserLandSeenF != 0) {
                            HuWinMesSet(window, modesel_BoardMesTbl[modesel_SelectNo][0], -1, -1);
                        } else {
                            HuWinMesSet(window, modesel_BoardMesTblBaby[modesel_SelectNo][0], -1, -1);
                        }
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                    }
                    shown = modesel_SelectNo;
                }
                break;
        }
    }
}

// Shows the thought bubble of the guide with a picture of the chosen place.
void modesel_BubbleProc(void) {
    s16 anims[16];
    s16 sprites[16];
    s16 angles[16];
    Vec2f pos[16];
    Vec2f scale[16];
    s16 count;
    s16 lastItem;
    s16 state;
    s16 i;
    s16 j;
    s16 k;
    BubbleSprite *card;
    f32 scaleX;
    f32 scaleY;

    count = 0;
    lastItem = -1;
    modesel_BubbleStep = -1;
    state = -1;
    if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) != 0) {
        modesel_BubblePicFile[9] = modesel_BubblePicFile[modesel_BoardEntryGet(GwSystem.current_board_index)];
    }
    while (TRUE) {
        HuPrcVSleep();
        switch (modesel_BubbleStep) {
            case 0:
                if (state == -1) {
                    lastItem = modesel_SelectNo;
                    card = modesel_BubbleTbl;
                    for (i = 0; card->file != 0; i++, card = &modesel_BubbleTbl[i]) {
                        if (i == 8) {
                            anims[8] = espFileLoad(modesel_BubblePicFile[modesel_SelectNo]);
                        } else {
                            anims[i] = espFileLoad(card->file);
                        }
                        sprites[i] = InitEspriteSlot(anims[i], 0, 1);
                        espTPLvlSet(sprites[i], 256);
                        espDispOff(sprites[i]);
                        pos[i].x = card->x;
                        pos[i].y = card->y;
                        scale[i].x = card->scaleX;
                        scale[i].y = card->scaleY;
                        espScaleSet(sprites[i], scale[i].x, scale[i].y);
                        espPosSet(sprites[i], pos[i].x, pos[i].y);
                        espColorSet(sprites[i], 255, 255, 255);
                        angles[i] = i * 90 + i * 5;
                    }
                    count = i;
                    for (i = 0; i < 3; i++) {
                        card = &modesel_BubbleTbl[i];
                        espDispOn(sprites[i]);
                        scaleX = card->scaleX;
                        scaleY = card->scaleY;
                        for (j = 0; j < 3; j++) {
                            scale[i].x = scaleX * sindf(j * 45.0f);
                            scale[i].y = scaleY * sindf(j * 45.0f);
                            espScaleSet(sprites[i], scale[i].x, scale[i].y);
                            WAVE_SPRITES(i)
                            HuPrcVSleep();
                        }
                    }
                    for (j = 0; j < 6; j++) {
                        for (i = 3; i < count; i++) {
                            card = &modesel_BubbleTbl[i];
                            espDispOn(sprites[i]);
                            scale[i].x = sindf(j * 18.0f) * card->scaleX;
                            scale[i].y = sindf(j * 18.0f) * card->scaleY;
                            espScaleSet(sprites[i], scale[i].x, scale[i].y);
                        }
                        WAVE_SPRITES(count)
                        HuPrcVSleep();
                    }
                }
                modesel_BubbleStep = 2;
                state = 2;
                break;
            case 1:
                // NO-EFFECT-REVIEW: both branches end with these two lines, and the compiler merges them. The ROM loads -1 again before
                // each comparison, which takes this fourth use of it.
                if (state != -1) {
                    for (i = 0; i < 6; i++) {
                        for (j = 0; j < count; j++) {
                            card = &modesel_BubbleTbl[j];
                            espTPLvlSet(sprites[j], (5 - i) * 51);
                            scale[j].x = i * 0.2f + card->scaleX;
                            scale[j].y = i * 0.2f + card->scaleY;
                            espScaleSet(sprites[j], scale[j].x, scale[j].y);
                        }
                        HuPrcVSleep();
                    }
                    for (j = 0; j < count; j++) {
                        espKill(sprites[j]);
                        SprAnimKill(anims[j]);
                    }
                    modesel_BubbleStep = -1;
                    state = -1;
                } else {
                    modesel_BubbleStep = -1;
                    state = -1;
                }
                break;
            case 2:
                if (lastItem != modesel_SelectNo && modesel_BubblePicFile[modesel_SelectNo] != 0) {
                    espKill(sprites[8]);
                    SprAnimKill(anims[8]);
                    anims[8] = espFileLoad(modesel_BubblePicFile[modesel_SelectNo]);
                    sprites[8] = InitEspriteSlot(anims[8], 0, 1);
                    espTPLvlSet(sprites[8], 256);
                    espScaleSet(sprites[8], scale[8].x, scale[8].y);
                    espPosSet(sprites[8], pos[8].x, pos[8].y);
                }
                WAVE_SPRITES(count)
                lastItem = modesel_SelectNo;
                break;
        }
    }
}

// The guide walks to the board and changes its clothes, then the game starts.
void modesel_BoardStart(void) {
    Vec start;
    Vec pos;
    f32 dist;
    f32 startZ = 0.0f;
    f32 speed;
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    f32 limit;
    f32 fov;
    s16 step;
    s16 fall;
    s16 landed;
    s16 i;
    s16 j;
    s16 model;
    s16 mot;
    s16 bodyMot;
    s16 boardModel;
    s16 sound;
    s16 window;
    void *data;

    modesel_CameraSet(6);
    HuAudFXPlay(0xA5);
    dist = -860.0f - modesel_ModelTbl[3].pos.z * 5.0f;
    limit = -1475.0f;
    speed = 1.0f;
    landed = 0;
    angle = 0.0f;
    step = 0;
    fall = 0;
    for (i = 0; i < 36; i++) {
        HuPrcVSleep();
        if (i & 3) {
            step++;
        }
        if (!(i & 7)) {
            RepeatVibrator(modesel_ControlPort, 2, 3, 10);
        }
        z = modesel_ModelTbl[3].pos.z * 5.0f + dist / 20.0f * step;
        Hu3DModelPosSet(modesel_Models[3], 0.0f, modesel_ModelTbl[3].pos.y * 5.0f, z);
        if (z > limit - 10.0f) {
            fall++;
            x = HmfModelData[modesel_Models[4]].pos.x;
            y = HmfModelData[modesel_Models[4]].pos.y - fall * 5;
            if (y > 150.0f) {
                z += 10.0f;
            } else if (landed == 0) {
                if (angle == 0.0f) {
                    startZ = HmfModelData[modesel_Models[4]].pos.z;
                }
                angle += speed * 10.0f;
                speed += 1.0f;
                if (angle >= 90.0f) {
                    angle = 90.0f;
                    landed = 1;
                }
                y = cosdf(angle) * 150.0f + 10.0f;
                z = startZ + sindf(angle) * 150.0f;
                Hu3DModelRotSet(modesel_Models[4], angle, 0.0f, 0.0f);
                if (landed != 0) {
                    HuAudFXPlay(0xA6);
                    start.x = x;
                    start.y = y;
                    start.z = z;
                    angle = 45.0f;
                    speed = 10.0f;
                }
            } else {
                x = start.x;
                y = start.y + sindf(angle) * speed;
                z = start.z;
                angle += 45.0f;
                if (angle > 180.0f) {
                    y = start.y;
                }
            }
            Hu3DModelPosSet(modesel_Models[4], x, y, z);
        }
    }
    HuPrcSleep(15);
    modesel_CameraSet(4);
    if (GwSystem.current_board_index != 5) {
        if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
            model = ModelRead(0x800B0, 0xAA8);
            sound = 0xBF;
        } else {
            model = ModelRead(0x90054, 0xAA8);
            sound = 0xB0;
        }
        HmfModelObjAttrSet(model, 0x22000, 0x20000);
        Hu3DModelRemakeStatic(model);
        Hu3DModelDynamicFree(model);
        Hu3DModelVtxBufferCopy(model);
        Hu3DModelScaleSet(model, 1.3f, 1.3f, 1.3f);
        Hu3DModelPosSet(model, -284.0f, 6.0f, -700.0f);
        Hu3DModelPosGet(model, &start);
        mot = modesel_Motions[45];
        boardModel = ModelRead(modesel_BoardHostFile[GwSystem.current_board_index], 0xAAC);
        data = DataRead(0x80039);
        HmfAnimCreate(HmfModelData[boardModel].hmf, data, 0, "c160n_0_DEF");
        DataClose(data);
        Hu3DModelRemakeStatic(boardModel);
        Hu3DModelDynamicFree(boardModel);
        Hu3DModelScaleSet(boardModel, 1.3f, 1.3f, 1.3f);
        Hu3DModelPosSet(boardModel, -284.0f, 6.0f, -700.0f);
        Hu3DMotionCopy(boardModel, MotionModelRead(modesel_BoardHostMotionFile[GwSystem.current_board_index]));
        Hu3DMotionAttrChange(boardModel, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DMotionSet(model, modesel_Motions[52]);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(model, 4.0f);
        y = -atan2df(start.z + 200.0f, start.x - 200.0f);
        HmfModelData[model].rot.y = y;
        for (i = 1; i < 16; i++) {
            pos.x = start.x - (1.0f - sindf(i * 6.0f)) * 200.0f;
            pos.z = (1.0f - sindf(i * 6.0f)) * 200.0f + start.z;
            Hu3DModelPosSet(model, pos.x, start.y, pos.z);
            Hu3DModelPosSet(modesel_Models[50], pos.x, 0.0f, pos.z);
            HuPrcVSleep();
        }
        for (i = 1; i < 11; i++) {
            HmfModelData[model].rot.y = y + (20.0f - y) * (i / 10.0f);
            HuPrcVSleep();
        }
        HmfModelData[model].rot.y = 20.0f;
        Hu3DMotionSet(model, mot);
        HuPrcSleep(5);
        for (i = 1; i < 21; i++) {
            HmfModelData[boardModel].rot.y = i * 18.0f + 20.0f;
            if (i == 10) {
                HuAudFXPlay(sound);
                Hu3DModelAttrChange(boardModel, HU3D_ATTR_DISPOFF, 0);
            }
            if (i >= 10) {
                HmfModelData[model].rot.y = 20.0f;
                j = i - 9;
                Hu3DModelScaleSet(model, 1.3f, 1.3f - j * 0.1f, 1.3f);
                Hu3DModelPosSet(model, start.x, start.y - j * 3, start.z);
                Hu3DModelExplodeSet(model, j / 15.0f, j * 0.8f, 0);
            } else {
                HmfModelData[model].rot.y = i * 18.0f + 20.0f;
            }
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HmfModelData[boardModel].rot.y = 20.0f;
    } else {
        model = ModelRead3(0x800B0, 0x22B9);
        bodyMot = Hu3DModelMotionGet(model);
        boardModel = ModelRead3(0x800B3, 0x288);
        mot = Hu3DModelMotionGet(boardModel);
        Hu3DModelPosSet(model, -284.0f, 6.0f, -700.0f);
        Hu3DModelPosGet(model, &start);
        Hu3DMotionSet(model, mot);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        y = -atan2df(start.z + 200.0f, start.x - 200.0f);
        HmfModelData[model].rot.y = y;
        for (i = 1; i < 16; i++) {
            pos.x = start.x - (1.0f - sindf(i * 6.0f)) * 200.0f;
            pos.z = (1.0f - sindf(i * 6.0f)) * 200.0f + start.z;
            Hu3DModelPosSet(model, pos.x, start.y, pos.z);
            Hu3DModelPosSet(modesel_Models[50], pos.x, 0.0f, pos.z);
            HuPrcVSleep();
        }
        for (i = 1; i < 11; i++) {
            HmfModelData[model].rot.y = y + (20.0f - y) * (i / 10.0f);
            HuPrcVSleep();
        }
        HmfModelData[model].rot.y = 20.0f;
        Hu3DMotionSet(model, bodyMot);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        HuPrcSleep(5);
    }
    window = HuWinStyledCreate(66, 198, 2);
    HuWinPadMaskSet(window, 1 << modesel_ControlPort);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinStyledTPLvlSet(window, 240);
    HuWinStyledPriSet(window, 10000);
    HuWinStyledOpen(window, 1);
    if (GwSystem.current_board_index != 5) {
        HuWinInsertMesSet(window, modesel_BoardMesTbl[modesel_SelectNo][1], 0);
        if (modesel_BowserLandF != 0 && modesel_BowserLandSeenF == 0) {
            HuWinMesSet(window, 0xE4, -1, -1);
        } else {
            HuWinMesSet(window, 0xD1, -1, -1);
        }
    } else {
        if (modesel_BowserLandSeenF == 0) {
            HuWinMesSet(window, 0xE2, -1, -1);
        } else {
            HuWinMesSet(window, 0xE3, -1, -1);
        }
        HuAudFXPlay(0xC4);
    }
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(25);
    HuWinStyledClose(window, 1);
    HuWinStyledKill(window);
    HuPrcSleep(10);
    HuAudFXPlay(0xA7);
    HuAudSeqFadeOut(120);
    fov = modesel_CameraFov - 1.0f;
    for (i = 0; i < 40; i++) {
        modesel_CameraFov = cosdf(i * 2) * fov + 1.0f;
        Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
        HuPrcVSleep();
        if (i == 30) {
            InitFadeOut(0, 10);
            modesel_ExitReadyF = 1;
        }
    }
    if (modesel_SavedBoardNo == -1) {
        modesel_ExitMode = 2;
        modesel_NextOvl = OVL_MINIGAME_SETUP;
    } else {
        _SetFlag(FLAG_BOARD_SAVED);
        modesel_ExitMode = 2;
        modesel_NextOvl = OVL_BOARD_START;
    }
    modesel_NextEvent = 0;
    modesel_ExitF = 1;
}

// Moves the textures of the water and the belt.
void modesel_WaterProc(void) {
    f32 waterX = 0.0f;
    f32 beltX = 0.0f;

    while (TRUE) {
        Hu3DModelObjTexScrollSet(modesel_Models[0], waterX, 0, 32, 32, "lay", 0);
        waterX += 0.5f;
        if (waterX > 32.0f) {
            waterX = 0.0f;
        }
        Hu3DModelObjTexScrollSet(modesel_Models[7], beltX, 0, 16, 16, "a002_010-belt", 0);
        beltX += 3.2f;
        if (beltX >= 16.0f) {
            beltX = 0.0f;
        }
        HuPrcVSleep();
    }
}

// Puts the camera to a stored view.
void modesel_CameraSet(s16 index) {
    modesel_CameraRot = CRot = modesel_ViewWork[index].rot;
    Center = modesel_ViewWork[index].center;
    CZoom = modesel_ViewWork[index].zoom;
}

// Moves the camera to a stored view.
void modesel_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work)) {
    void (*func)(FrameWork *) = callback;
    Vec rotDiff;
    Vec centerDiff;
    Vec rot;
    Vec center;
    FrameWork work;
    f32 zoomDiff;
    f32 zoom;
    f32 diff;
    f32 rate;
    s16 i;

    diff = modesel_ViewWork[index].rot.x - CRot.x;
    if (ABS(diff) > 180.0f) {
        if (modesel_ViewWork[index].rot.x < CRot.x) {
            rotDiff.x = diff + 360.0f;
        } else {
            rotDiff.x = diff - 360.0f;
        }
    } else {
        rotDiff.x = diff;
    }
    diff = modesel_ViewWork[index].rot.y - CRot.y;
    if (ABS(diff) > 180.0f) {
        if (modesel_ViewWork[index].rot.y < CRot.y) {
            rotDiff.y = diff + 360.0f;
        } else {
            rotDiff.y = diff - 360.0f;
        }
    } else {
        rotDiff.y = diff;
    }
    diff = modesel_ViewWork[index].rot.z - CRot.z;
    if (ABS(diff) > 180.0f) {
        if (modesel_ViewWork[index].rot.z < CRot.z) {
            rotDiff.z = diff + 360.0f;
        } else {
            rotDiff.z = diff - 360.0f;
        }
    } else {
        rotDiff.z = diff;
    }
    centerDiff.x = modesel_ViewWork[index].center.x - Center.x;
    centerDiff.y = modesel_ViewWork[index].center.y - Center.y;
    centerDiff.z = modesel_ViewWork[index].center.z - Center.z;
    zoomDiff = modesel_ViewWork[index].zoom - CZoom;
    center = Center;
    rot = CRot;
    zoom = CZoom;
    work.count = count;
    if (mode == 1 || mode == 2) {
        for (i = 0; i < count; i++) {
            if (mode != 2) {
                rate = sindf(i * 90.0f / count);
            } else if (i <= count / 2) {
                rate = (1.0f - cosdf(i * 180.0f / count)) * 0.5f;
            } else {
                rate = -cosdf(i * 180.0f / count) * 0.5f + 0.5f;
            }
            modesel_CameraRot.x = CRot.x = rate * rotDiff.x + rot.x;
            modesel_CameraRot.y = CRot.y = rate * rotDiff.y + rot.y;
            modesel_CameraRot.z = CRot.z = rate * rotDiff.z + rot.z;
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i <= count; i++) {
            rate = 1.0f / count * i;
            modesel_CameraRot.x = CRot.x = rate * rotDiff.x + rot.x;
            modesel_CameraRot.y = CRot.y = rate * rotDiff.y + rot.y;
            modesel_CameraRot.z = CRot.z = rate * rotDiff.z + rot.z;
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    }
    modesel_CameraSet(index);
}

// Moves the cursor to its place.
void modesel_CursorProc(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    modesel_CursorDispF = 0;
    modesel_CursorSpr = InitEspriteSlot(espFileLoad(0x900F8), 0, 1);
    espPriSet(modesel_CursorSpr, 1);
    espPosSet(modesel_CursorSpr, 160, 120);
    espDispOff(modesel_CursorSpr);
    modesel_CursorX = 160;
    modesel_CursorY = 120;
    modesel_CursorSpeed = 10;
    omAddPrcObj(modesel_CursorFadeProc, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (modesel_CursorDispF != 0) {
            if (prev != modesel_CursorPlaceNo && modesel_CursorPlaceNo != -1) {
                if ((s16)modesel_CursorPlaces[modesel_CursorPlaceNo].x != (s16)modesel_CursorX || (s16)modesel_CursorPlaces[modesel_CursorPlaceNo].y != (s16)modesel_CursorY) {
                    x0 = modesel_CursorX;
                    y0 = modesel_CursorY;
                    dx = modesel_CursorPlaces[modesel_CursorPlaceNo].x - modesel_CursorX;
                    dy = modesel_CursorPlaces[modesel_CursorPlaceNo].y - modesel_CursorY;
                    for (i = 1; i <= modesel_CursorSpeed; i++) {
                        s = sindf(90.0f / modesel_CursorSpeed * i);
                        modesel_CursorX = (s16)(x0 + dx * s);
                        modesel_CursorY = (s16)(y0 + dy * s);
                        espPosSet(modesel_CursorSpr, modesel_CursorX, modesel_CursorY);
                        HuPrcVSleep();
                    }
                }
                prev = modesel_CursorPlaceNo;
            }
        } else {
            prev = modesel_CursorPlaceNo;
        }
        espPosSet(modesel_CursorSpr, modesel_CursorX, modesel_CursorY);
    }
}

// Shows and hides the cursor.
void modesel_CursorFadeProc(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == modesel_CursorDispF) {
            continue;
        }
        if (modesel_CursorDispF != 0) {
            espDispOn(modesel_CursorSpr);
            for (i = 0; i < 5; i++) {
                espTPLvlSet(modesel_CursorSpr, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                espTPLvlSet(modesel_CursorSpr, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(modesel_CursorSpr);
        }
        prev = modesel_CursorDispF;
    }
}

// Puts the cursor to a place.
void modesel_CursorJump(s16 index) {
    modesel_CursorX = modesel_CursorPlaces[index].x;
    modesel_CursorY = modesel_CursorPlaces[index].y;
    modesel_CursorPlaceNo = index;
}

/* set the list of places for the cursor */
void modesel_CursorTableSet(CursorPlace *points) {
    modesel_CursorPlaces = points;
}

// Frames for a move of the cursor.
void modesel_CursorSpeedSet(s16 time) {
    modesel_CursorSpeed = time;
}

// Chooses the place of the cursor.
void modesel_CursorPlaceSet(s16 point) {
    modesel_CursorPlaceNo = point;
}

// Fades out when the menu ends.
void modesel_ExitCheck(omObjData *obj) {
    if (modesel_ExitF != 0 || omSysExitReq != 0) {
        if (modesel_ExitReadyF == 0) {
            InitFadeOut(modesel_FadeColor, 8);
            HuAudSeqFadeOut(15);
        }
        obj->func = modesel_ExitWait;
    }
}

// Leaves the overlay or starts the chosen one.
void modesel_ExitWait(omObjData *obj) {
    u16 stat;

    if (WipeStatGet() == 0) {
        if (modesel_AllBoardsF != 0 && _CheckFlag(FLAG_BOWSER_LAND_OPEN) != 0) {
            SLSaveSettings();
        }
        espKill(modesel_CursorSpr);
        HuWinAllKill();
        stat = 0x14;
        if (modesel_NextOvl == OVL_ENDING) {
            stat = 0x12;
        }
        if (modesel_NextOvl == OVL_MINIGAME_SETUP) {
            stat |= 0x1000;
        }
        switch (modesel_ExitMode) {
            case 2:
                omOvlCallEx(modesel_NextOvl, modesel_NextEvent, stat);
                break;
            case 1:
                omOvlGotoEx(modesel_NextOvl, modesel_NextEvent, stat);
                break;
            default:
                omOvlReturnEx(1);
                break;
        }
    }
}

// Moves the camera with controller 2.
void modesel_DebugCameraControl(omObjData *obj) {
    f32 spd;
    f32 rx;
    f32 ry;
    f32 len;
    f32 s;

    if (HuPadBtn[1] & L_TRIG) {
        CZoom = (HuPadBtn[0] & Z_TRIG) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((HuPadBtn[1] & R_TRIG) && CZoom - 10.0f != 0.0f) {
        CZoom = (HuPadBtn[1] & Z_TRIG) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = modesel_CameraRot.x;
    ry = modesel_CameraRot.y;
    spd = (HuPadBtn[1] & Z_TRIG) ? 5.0f : 2.0f;
    ry += (-HuPadStkX[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    modesel_CameraRot.y = ry;
    rx += (HuPadStkY[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    modesel_CameraRot.x = rx;
    CRot.x = (s16)modesel_CameraRot.x;
    CRot.y = (s16)modesel_CameraRot.y;
    spd = (HuPadBtn[1] & Z_TRIG) ? 10.0f : 2.0f;
    if (HuPadBtn[1] & U_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * -spd;
        Center.y += cosdf(rx) * -spd;
        Center.z += cosdf(ry) * sindf(rx) * -spd;
    } else if (HuPadBtn[1] & D_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * spd;
        Center.y += cosdf(rx) * spd;
        Center.z += cosdf(ry) * sindf(rx) * spd;
    } else if (HuPadBtn[1] & L_JPAD) {
        rx = gCameraList->pos.z - Center.z;
        s = -(gCameraList->pos.x - Center.x);
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    } else if (HuPadBtn[1] & R_JPAD) {
        rx = -(gCameraList->pos.z - Center.z);
        s = gCameraList->pos.x - Center.x;
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    }
    if (HuPadBtn[1] & L_CBUTTONS) {
        modesel_CameraFov += 1.0f;
    }
    if (HuPadBtn[1] & R_CBUTTONS) {
        modesel_CameraFov -= 1.0f;
    }
    Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
    if (HuPadBtnDown[1] & B_BUTTON) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", CRot.x, CRot.y, CRot.z);
        osSyncPrintf("Center (%f,%f,%f)\n", Center.x, Center.y, Center.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", CZoom, modesel_CameraFov);
    }
}

// Sets the camera each frame.
void modesel_CameraProc(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (modesel_CameraFixF == 0) {
            rx = CRot.x;
            ry = CRot.y;
            rz = CRot.z;
            pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
            pos.y = -sindf(rx) * CZoom + Center.y;
            pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
            at.x = Center.x;
            at.y = Center.y;
            at.z = Center.z;
            ux = sindf(ry) * sindf(rx);
            uy = cosdf(rx);
            uz = cosdf(ry) * sindf(rx);
            dx = at.x - pos.x;
            dy = at.y - pos.y;
            dz = at.z - pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = modesel_CameraPos;
            at = modesel_CameraAt;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        omOutViewDataSingle.x = pos.x;
        omOutViewDataSingle.z = pos.z;
        omOutViewDataSingle.rot = CRot.y;
        omOutViewDataSingle.fov = gCameraList->fov;
        omOutViewDataSingle.len = omOutViewDist;
        omOutViewDataSingle.dist = omOutViewBack;
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Loads a list of models.
void modesel_ModelListCreate(ModelPose *poses) {
    ModelPose *pose = poses;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; pose++, i++) {
        model = ModelRead3(pose->file, pose->attr | 0x288);
        modesel_Models[i] = model;
        modesel_ModelPoseSet(poses, i, model);
        modesel_Motions[i] = Hu3DModelMotionGet(model);
        if (modesel_Motions[i] != -1) {
            Hu3DMotionAttrChange(model, -1, pose->motAttr);
        }
    }
}

// Places a model of the list.
void modesel_ModelPoseSet(ModelPose *poses, s16 index, s16 model) {
    ModelPose *pose = &poses[index];
    f32 x;
    f32 z;

    switch (pose->scene) {
        case 1:
            Hu3DModelPosSet(model, pose->pos.x * 5.0f, pose->pos.y * 5.0f, pose->pos.z * 5.0f);
            Hu3DModelRotSet(model, pose->rot.x, pose->rot.y, pose->rot.z);
            break;
        case 3:
            x = cosdf(-119.289f) * pose->pos.x + sindf(-119.289f) * pose->pos.z;
            z = pose->pos.x * -sindf(-119.289f) + cosdf(-119.289f) * pose->pos.z;
            Hu3DModelPosSet(model, (-sindf(-119.289f) * 136.8f + 259.0f) * 5.0f + x * 5.0f, pose->pos.y * 5.0f, (-cosdf(-119.289f) * 136.8f + 147.0f) * 5.0f + z * 5.0f);
            Hu3DModelRotSet(model, pose->rot.x, pose->rot.y + -119.289f, pose->rot.z);
            break;
        case 2:
            x = cosdf(119.289f) * pose->pos.x + sindf(119.289f) * pose->pos.z;
            z = pose->pos.x * -sindf(119.289f) + cosdf(119.289f) * pose->pos.z;
            Hu3DModelPosSet(model, x * 5.0f + -1295.0f, pose->pos.y * 5.0f, z * 5.0f + 755.0f);
            Hu3DModelRotSet(model, pose->rot.x, pose->rot.y + 119.289f, pose->rot.z);
            break;
    }
}

// Point in the world behind a place on the screen.
void modesel_ScreenToWorld(s16 index, f32 dist, Vec2f *screen, Vec *out) {
    f32 view[4][4];
    Vec eye;
    Vec center;
    Vec up;
    CameraPose *pose = &modesel_ViewWork[index];
    f32 rotX = pose->rot.x;
    f32 rotY = pose->rot.y;
    f32 zoom = pose->zoom;
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 z;
    f32 rateX;
    f32 rateY;

    eye.x = sindf(rotY) * cosdf(rotX) * zoom + pose->center.x;
    eye.y = -sindf(rotX) * zoom + pose->center.y;
    eye.z = cosdf(rotY) * cosdf(rotX) * zoom + pose->center.z;
    center = pose->center;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    z = -dist;
    HuMtxLookAtF(view, eye.x, eye.y, eye.z, center.x, center.y, center.z, up.x, up.y, up.z);
    height = sindf(modesel_CameraFov / 2.0f) / cosdf(modesel_CameraFov / 2.0f) * z;
    width = height * 1.3333334f;
    x = 320.0f - screen->x;
    y = 240.0f - screen->y;
    rateX = x / 320.0f;
    rateY = (240.0f - y) / 240.0f;
    x = 2.0f * width * rateX - width;
    y = 2.0f * height * rateY - height;
    out->x = x * view[0][0] + y * view[0][1] + z * view[0][2] + eye.x;
    out->y = x * view[1][0] + y * view[1][1] + z * view[1][2] + eye.y;
    out->z = x * view[2][0] + y * view[2][1] + z * view[2][2] + eye.z;
}

// Position of a node in the world.
void modesel_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &HmfModelData[mdl];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

// Position of a node on the screen.
void modesel_HookScreenPosGet(s16 mdl, Vec2f *out, f32 (*hook)[4]) {
    Vec pos;

    modesel_HookPosGet(mdl, &pos, hook);
    Hu3DCam3DToScreen(0, &pos, out);
}
