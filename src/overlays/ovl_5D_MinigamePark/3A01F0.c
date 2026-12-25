/*
 * The Mini-Game Park: free play of the minigames that were bought. Trees with faces stand for the kinds of minigames;
 * the player picks a kind, then a game from the list with its picture. The item and battle minigames appear after the
 * Normal and the Hard Course of the coaster. mgmode_TalkExec announces two games that are given away at 34 and 49
 * games.
 *
 * Camera, cursor and pictures are in 3A5AB0.c. Mario Party 3 has the same screen (overlay mgmode).
 */
#include "common.h"
#include "game/malloc.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/mgmode.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"
#include "game/mgno.h"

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

extern s16 mgmode_ArrowLeftX; // x of the left arrow
extern s16 mgmode_ArrowRightX; // x of the right arrow
extern s16 mgmode_ArrowLeftY; // y of the left arrow
extern s16 mgmode_ArrowRightY; // y of the right arrow
extern s16 mgmode_ArrowsMoveF; // the arrows get a new place
extern u16 mgmode_ExitF; // the screen ends
extern s16 mgmode_ExitReadyF; // can the screen be left
extern s16 mgmode_NextOvl; // overlay that comes next
extern s16 mgmode_ExitMode; // how the overlay is left: 0 back, 1 goto, 2 call
extern s16 mgmode_NextEvent; // event of the next overlay
extern s16 mgmode_ArrowsShowF; // shall the arrows come in
extern s16 mgmode_CursorSpr; // the cursor
extern s16 mgmode_Models[]; // models of the screen
extern u16 mgmode_TeamSignSpr[]; // bar, signs of the four players, VS
extern u16 mgmode_PlayerFaceSpr[]; // faces of the players
extern u16 mgmode_PlayerBackSpr[]; // frame of each face
extern s16 mgmode_MesWin; // window of the messages
extern s16 mgmode_TypeBoughtCount[]; // bought minigames of each type
extern s16 mgmode_TypeTotal[]; // all minigames of each type
extern s32 mgmode_TypeMesTbl[]; // six messages for each type
extern s8 mgmode_PlaceStat[]; // -1 when a place can be chosen
extern s16 mgmode_CursorPlaceBuf[][2]; // places of the cursor
extern s16 mgmode_GameBoughtCount; // bought minigames
extern s16 mgmode_TypeToBuyCount[]; // how many can be bought of each type
extern s16 mgmode_GameToBuyCount; // unlocked, but not bought
extern s16 mgmode_GameTotal; // all minigames
extern s16 mgmode_GameUnlockCount; // minigames that are unlocked
extern s16 mgmode_TypeBoughtList[][72]; // bought minigames of each type
extern s16 mgmode_TypeToBuyList[][72]; // minigames of each type that can be bought
extern u8 mgmode_TypeModelNo[]; // tree of each type
extern char **mgmode_FruitNodeTbl[]; // nodes of the fruits at each tree
extern s16 mgmode_FruitAnimNo[]; // picture of the fruit of each type
extern s16 mgmode_FruitAnim; // picture of the fruits, one kind for each type
extern s16 mgmode_FruitSpr[][25]; // fruits on the trees, one for each bought minigame
extern Vec mgmode_FruitPos[][25]; // places of the fruits
extern s32 mgmode_TeamSignFile[]; // bar, signs of the four players, VS
extern s32 mgmode_PlayerFaceFile[]; // faces of the characters
extern s16 mgmode_TeamSignAnim[]; // pictures of these
extern s16 mgmode_PlayerFaceAnim[]; // faces of the players
extern s16 mgmode_PlayerBackAnim[]; // picture of the frame
extern s16 mgmode_TeamVsAnim; // large picture of VS, never shown
extern s16 mgmode_TeamVsSpr; // large picture of VS, never shown
extern s16 mgmode_TalkF; // the walker has a minigame to give away
extern s16 mgmode_TypePlaceTbl[]; // type at each place of the cursor
extern s16 mgmode_TypeNo; // place of the type that is chosen, see mgmode_TypePlaceTbl
extern Vec2f mgmode_FruitScreenPos[]; // places of the fruits on the screen
extern s16 mgmode_ControlPort; // controller that chooses
extern f32 mgmode_CameraFov; // field of view
extern CameraPose mgmode_ViewTbl[]; // places of the camera
extern f32 mgmode_CameraFar; // farthest distance that is drawn
extern f32 mgmode_CameraNear; // nearest distance that is drawn
extern CameraPose *mgmode_ViewWork; // places of the camera in use
extern s16 mgmode_DungeonDashNewF; // dungeon Dash is given away now
extern s16 mgmode_RainbowRunNewF; // rainbow Run is given away now
extern s16 mgmode_ButterflyWaitF; // the butterfly circles over the walker while he talks
extern s16 mgmode_ButterflyModel; // the butterfly, the same as mgmode_Models[6]
extern s16 mgmodeSelPos[]; // last position of the cursor, by minigame type
extern s16 mgmode_TypeMotionNo[]; // tree at each place
extern s16 mgmode_Motions[]; // motions of the models
extern s16 mgmode_BubbleStep; // order for the thought bubble: 0 open, 1 close, 2 show, -1 nothing
extern s16 mgmode_GamePlaceNo; // place of the cursor in the list of minigames
extern s16 mgmode_CursorDispF; // is the cursor shown
extern ModelPose mgmode_ModelTbl[]; // models of the screen
extern s16 mgmode_OneIconX[]; // x of the signs, one against three
extern s16 mgmode_OneFaceX[]; // x of the faces, one against three
extern s16 mgmode_TeamIconX[]; // x of the signs, two against two
extern s16 mgmode_TeamFaceX[]; // x of the faces, two against two
extern s16 mgmode_OrderOneTbl[][4]; // orders for one against three
extern s16 mgmode_OrderTeamTbl[][4]; // orders for two against two
extern BubbleSprite mgmode_BubbleTbl[]; // parts of the thought bubble, 8 is the picture in it

s16 mgmode_PictureCreate(void);
void mgmode_PictureLoad(s16 game);
void mgmode_PictureKill(void);
void mgmode_ExitWait(omObjData *);
void mgmode_FruitPosUpdate(void);
void mgmode_PlacesClear(void);
void mgmode_GamesCount(void);
void mgmode_Main(void);
void mgmode_CameraProc(void);
void mgmode_PlaceSprSet(s16 index, s16 sprite, s16 x, s16 y);
void mgmode_ExitCheck(omObjData *obj);
void mgmode_WorldToScreen(s16 camera, Vec *pos, Vec2f *out);
void mgmode_HookPosGet(s16 model, Vec *out, f32 (*mtx)[4]);
void mgmode_FruitThrow(s16 model, s16 bank);
s16 mgmode_TeamSelect(void);
void mgmode_BubbleProc(void);
void mgmode_CursorProc(void);
void mgmode_TypeMesShow(s16 item);
void mgmode_TextureProc(void);
void mgmode_CameraCallback(FrameWork *work);
void mgmode_GameSelect(void);
void mgmode_GroupsSet(s16 type);
void mgmode_FruitCreate(void);
void mgmode_FruitMove(s16 type, s16 time);
void mgmode_TeamSprCreate(void);
void mgmode_TeamSprFade(void);
void mgmode_ArrowsUpdate(void);
void mgmode_ButterflyProc(void);
void mgmode_WalkerProc(void);
void mgmode_TalkExec(void);
s16 mgmode_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY);
void mgmode_CursorTableSet(CursorPlace *points);
void mgmode_ModelListCreate(ModelPose *models);
void mgmode_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void mgmode_ModelSceneShow(ModelPose *models, s16 scene);
void mgmode_CameraSet(s16 index);
void mgmode_CursorJump(s16 index);
void mgmode_CursorSpeedSet(s16 time);
void mgmode_CursorPlaceSet(s16 point);
void mgmode_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY);

// Overlay entry: the choice of a minigame in the park.
void mgmode_OvlEntry(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omSysObjInit();
    omAddObj(10000, 0, 0, -1, mgmode_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 100, 100, 100);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    mgmode_CameraFar = 8000.0f;
    PlayMusic(52);
    mgmode_CameraFov = 49.0f;
    mgmode_CameraNear = 80.0f;
    omAddPrcObj(mgmode_Main, 0x3F00, 0x1800, 0);
    Hu3DCamSetPerspective(0, mgmode_CameraFov, mgmode_CameraNear, mgmode_CameraFar);
    omPrcSetStatBit(omAddPrcObj(mgmode_CameraProc, 0x1100, 0x800, 0), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    InitFadeIn(0, 16);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    Hu3DFogSet(990, 1000, 255, 255, 255);
    mgmode_ViewWork = mgmode_ViewTbl;
    _ClearFlag(FLAG_COASTER);
    _ClearFlag(FLAG_COASTER_LAST_GAME);
    mgmode_ControlPort = HuBootPadNo;
    mgmode_ExitMode = 0;
    mgmode_NextOvl = OVL_DEBUG_MENU;
    mgmode_NextEvent = 0;
    mgVariantSelNo = -1;
}

// Runs the choice from the trees to the game.
void mgmode_Main(void) {
    s16 size[2];
    s16 order[5];
    s16 count;
    s16 prev;
    s16 index;
    s16 i;

    index = 0;
    mgmode_ModelListCreate(mgmode_ModelTbl);
    mgmode_ModelSceneShow(mgmode_ModelTbl, 0);
    if (!_CheckFlag(FLAG_COASTER_NORMAL_CLEAR)) {
        Hu3DModelAttrChange(mgmode_Models[mgmode_TypeModelNo[MG_TYPE_ITEM]], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (!_CheckFlag(FLAG_COASTER_HARD_CLEAR)) {
        Hu3DModelAttrChange(mgmode_Models[mgmode_TypeModelNo[MG_TYPE_BATTLE]], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    Hu3DBGColorSet(192, 255, 255);
    mgmode_TeamSprCreate();
    omAddPrcObj(mgmode_CursorProc, 0x3F00, 0x800, 0);
    mgmode_CursorTableSet((CursorPlace *)mgmode_CursorPlaceBuf);
    omAddPrcObj(mgmode_TextureProc, 0x3F00, 0x800, 0);
    Hu3DModelVtxBufferCopy(mgmode_Models[0]);
    omAddPrcObj(mgmode_BubbleProc, 0x3F00, 0x800, 0);
    omAddPrcObj(mgmode_WalkerProc, 0x3F00, 0x800, 0);
    omAddPrcObj(mgmode_ButterflyProc, 0x3F00, 0x800, 0);
    omAddPrcObj(mgmode_ArrowsUpdate, 0x3F00, 0x800, 0);
    mgmode_GamesCount();
    mgmode_TalkF = mgmode_DungeonDashNewF = mgmode_RainbowRunNewF = 0;
    i = mgmode_GameBoughtCount - (GWMgPlayedCheck(MG_DUNGEON_DASH) != 0);
    if (GWMgPlayedCheck(MG_DUNGEON_DASH) == 0 && mgmode_GameBoughtCount >= 34) {
        mgmode_TalkF = mgmode_DungeonDashNewF = 1;
        GWMgPlayedSet(MG_DUNGEON_DASH);
    }
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) == 0 && i >= 49) {
        mgmode_TalkF = mgmode_RainbowRunNewF = 1;
        GWMgPlayedSet(MG_RAINBOW_RUN);
    }
    mgmode_GamesCount();
    mgmode_FruitCreate();
    for (i = 0; i < MAX_PLAYERS; i++) {
        gPlayers[i].cpu_difficulty = gPlayers[i].cpu_difficulty2;
    }
    if (mgmodeType == -1) {
        mgmode_CameraSet(15);
        mgmode_CameraMoveExec(14, 20, 1, mgmode_CameraCallback);
        mgmode_TypeNo = 4;
        for (i = 0; i < 5; i++) {
            mgmodeSelPos[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            mgPlayerOrder[i] = i;
        }
    } else {
        mgmode_CameraSet(mgmodeType + 10);
        mgmode_TypeNo = mgmodeType;
        mgmode_FruitPosUpdate();
    }
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    if (mgmode_TalkF != 0) {
        mgmode_TalkExec();
    }
    mgmode_PlacesClear();
    mgmode_CursorPlaceBuf[0][0] = 160;
    mgmode_CursorPlaceBuf[0][1] = 120;
    mgmode_CursorSpeedSet(3);
    mgmode_CursorJump(0);
    for (count = i = 0; i < 5; i++) {
        order[count] = i;
        if (i == mgmode_TypeNo) {
            index = count;
        }
        count++;
        if (mgmode_TypePlaceTbl[i] == MG_TYPE_ITEM && !_CheckFlag(FLAG_COASTER_NORMAL_CLEAR)) {
            count--;
        }
        if (mgmode_TypePlaceTbl[i] == MG_TYPE_BATTLE && !_CheckFlag(FLAG_COASTER_HARD_CLEAR)) {
            count--;
        }
    }
    HuWinMesRangeSizeGet(size, 0x36A, 0x388);
    mgmode_MesWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 204, size[0], size[1], 0);
    HuWinPadMaskSet(mgmode_MesWin, 0x10000 << mgmode_ControlPort >> 16);
    HuWinAttrChange(mgmode_MesWin, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinPortraitOpen(mgmode_MesWin);
    mgmode_TypeMesShow(mgmode_TypePlaceTbl[mgmode_TypeNo]);
    mgmode_CursorDispF = 1;
    HuPrcSleep(5);
    while (TRUE) {
        if (ABS(HuPadStkX[mgmode_ControlPort]) > 30) {
            HuAudFXPlay(1);
            prev = index;
            if (HuPadStkX[mgmode_ControlPort] > 0) {
                index++;
                if (index >= count) {
                    index = 0;
                }
                mgmode_TypeNo = order[index];
            } else {
                index--;
                if (index < 0) {
                    index = count - 1;
                }
                mgmode_TypeNo = order[index];
            }
            HuWinPortraitClose(mgmode_MesWin, 0);
            if (order[prev] == 1 && order[index] == 4) {
                mgmode_ViewWork[mgmode_TypeNo + 10].rot.y -= 360.0f;
                mgmode_CameraMoveExec(mgmode_TypeNo + 10, 20, 1, mgmode_CameraCallback);
                mgmode_ViewWork[mgmode_TypeNo + 10].rot.y += 360.0f;
            }
            if (order[prev] == 4 && order[index] == 1) {
                mgmode_ViewWork[mgmode_TypeNo + 10].rot.y += 360.0f;
                mgmode_CameraMoveExec(mgmode_TypeNo + 10, 20, 1, mgmode_CameraCallback);
                mgmode_ViewWork[mgmode_TypeNo + 10].rot.y -= 360.0f;
            } else {
                mgmode_CameraMoveExec(mgmode_TypeNo + 10, 10, 1, mgmode_CameraCallback);
            }
            mgmode_FruitPosUpdate();
            HuWinMesClear(mgmode_MesWin);
            HuWinPortraitOpen(mgmode_MesWin);
            mgmode_TypeMesShow(mgmode_TypePlaceTbl[mgmode_TypeNo]);
        }
        if (HuPadBtnDown[mgmode_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            HuWinMesSet(mgmode_MesWin, 0x379, -1, -1);
            while (HuWinStatGet(mgmode_MesWin) != 0) {
                HuPrcVSleep();
            }
            if (HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0) {
                mgmode_ExitMode = 0;
                omOvlHisChg(1, OVL_MINIGAME_LAND, 4, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                mgmode_ExitF = 1;
                WipeColorSet(255, 255, 255);
                InitFadeOut(0, 10);
                while (TRUE) {
                    HuPrcVSleep();
                }
            }
            mgmode_TypeMesShow(mgmode_TypePlaceTbl[mgmode_TypeNo]);
        }
        if ((HuPadBtnDown[mgmode_ControlPort] & A_BUTTON) && mgmode_TypeBoughtCount[mgmode_TypePlaceTbl[mgmode_TypeNo]] != 0) {
            HuAudFXPlay(2);
            mgmode_GameSelect();
            mgmode_TypeMesShow(mgmode_TypePlaceTbl[mgmode_TypeNo]);
        }
        mgmode_FruitPosUpdate();
        HuPrcVSleep();
    }
}

// Message for the kind that is chosen.
void mgmode_TypeMesShow(s16 item) {
    s8 text[8];

    if (mgmode_TypeBoughtCount[item] == 0) {
        HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[item * 6], -1, -1);
    } else {
        sprintf((char *)text, "%2d", mgmode_TypeBoughtCount[item]);
        if (text[0] == '0') {
            text[0] = 0x10;
        }
        HuWinInsertMesSet(mgmode_MesWin, (u32)text, 0);
        if (mgmode_TypeBoughtCount[item] != mgmode_TypeTotal[item]) {
            HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[item * 6 + 1], -1, -1);
        } else {
            HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[item * 6 + 2], -1, -1);
        }
    }
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Moves a texture of the ground.
void mgmode_TextureProc(void) {
    f32 offset;

    offset = 0.0f;
    while (TRUE) {
        Hu3DModelObjTexScrollSet(mgmode_Models[0], 0.0f, -offset, 32, 32, "extru1", 0);
        offset += 0.3f;
        if (offset > 32.0f) {
            offset = 0.0f;
        }
        HuPrcVSleep();
    }
}

// Keeps the fruits on their trees while the camera moves.
void mgmode_CameraCallback(FrameWork *work) {
    mgmode_FruitPosUpdate();
}

// Choice of a minigame of this kind, then the start.
void mgmode_GameSelect(void) {
    s16 type = mgmode_TypePlaceTbl[mgmode_TypeNo];
    s16 slot = mgmode_TypeMotionNo[mgmode_TypeNo];
    s16 model = mgmode_Models[slot];
    s16 motion = mgmode_Motions[slot];
    s16 next;
    s16 result;
    s16 game;
    s16 i;

    mgmode_CursorDispF = 0;
    mgmode_CameraMoveExec(mgmode_TypeNo + 16, 20, 1, mgmode_CameraCallback);
    for (i = 0; i < 16; i++) {
        mgmode_FruitMove(type, i);
        HuPrcVSleep();
    }
    HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[type * 6 + 3], -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    mgmode_GamePlaceNo = mgmodeSelPos[type];
    mgmode_CursorJump(mgmode_GamePlaceNo);
    mgmode_CursorDispF = 1;
    mgmode_BubbleStep = 0;
    HuPrcSleep(5);
    HuWinInsertMesSetStrip(mgmode_MesWin, mgmode_TypeBoughtList[type][mgmode_GamePlaceNo] + 0x3D9, 0);
    HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[type * 6 + 4], -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    while (TRUE) {
        if (ABS(HuPadStkX[mgmode_ControlPort]) > 30 || ABS(HuPadStkY[mgmode_ControlPort]) > 30) {
            next = mgmode_PlaceNextGet(mgmode_GamePlaceNo, mgmode_TypeBoughtCount[type], -HuPadStkX[mgmode_ControlPort], HuPadStkY[mgmode_ControlPort]);
            if (next != -1) {
                HuAudFXPlay(1);
                mgmode_CursorPlaceSet(next);
                HuPrcSleep(6);
                mgmode_GamePlaceNo = next;
                HuWinInsertMesSetStrip(mgmode_MesWin, mgmode_TypeBoughtList[type][next] + 0x3D9, 0);
                HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[type * 6 + 4], -1, -1);
                while (HuWinStatGet(mgmode_MesWin) != 0) {
                    HuPrcVSleep();
                }
            }
        }
        if (HuPadBtnDown[mgmode_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            break;
        }
        if (HuPadBtnDown[mgmode_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            mgmodeSelPos[type] = mgmode_GamePlaceNo;
            result = 1;
            if (type == MG_TYPE_1VS3 || type == MG_TYPE_2VS2) {
                result = mgmode_TeamSelect();
            }
            if (result != 0) {
                HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[type * 6 + 5], -1, -1);
                while (HuWinStatGet(mgmode_MesWin) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(mgmode_MesWin, 0, 0) == 0) {
                    HuWinPortraitClose(mgmode_MesWin, 0);
                    mgmode_CursorDispF = 0;
                    mgmode_BubbleStep = 1;
                    mgmode_TeamSprFade();
                    for (i = 15; i >= 0; i--) {
                        mgmode_FruitMove(type, i);
                        HuPrcVSleep();
                    }
                    mgmode_CameraMoveExec(mgmode_TypeNo * 2 + 21, 20, 0, mgmode_CameraCallback);
                    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
                    Hu3DMotionSet(model, motion);
                    while (TRUE) {
                        if (!(Hu3DMotionTimeGet(model) < 15.0f)) {
                            break;
                        }
                        HuPrcVSleep();
                    }
                    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                    if (type != MG_TYPE_ITEM) {
                        for (i = 0; i < MAX_PLAYERS; i++) {
                            if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                                omVibrate(i, 2, 2, 20);
                            }
                        }
                    } else {
                        omVibrate(0, 2, 2, 20);
                    }
                    mgmode_CameraMoveExec(mgmode_TypeNo * 2 + 22, 20, 1, mgmode_CameraCallback);
                    mgmode_GroupsSet(type);
                    GwSystem.show_minigame_explanations = 0;
                    GwSystem.chosenMinigameIndex = game = mgmode_TypeBoughtList[type][mgmode_GamePlaceNo] + 1;
                    mgmodeType = mgmode_TypeNo;
                    mgmode_ExitMode = 2;
                    mgmode_NextOvl = OVL_MINIGAME_ENTER;
                    if (game == MG_TOAD_BANDSTAND + 1 || game == MG_MOVE_TO_THE_MUSIC + 1 || mgInfoTbl[game - 1].picture >> 15 != 0) {
                        mgmode_NextEvent = 0;
                    } else {
                        mgmode_NextEvent = 1;
                    }
                    omOvlHisChg(0, OVL_MINIGAME_PARK, 5, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                    mgmode_ExitF = 1;
                    InitFadeOut(0, 10);
                    while (TRUE) {
                        HuPrcVSleep();
                    }
                }
                mgmode_TeamSprFade();
            }
            HuWinInsertMesSetStrip(mgmode_MesWin, mgmode_TypeBoughtList[type][mgmode_GamePlaceNo] + 0x3D9, 0);
            HuWinMesSet(mgmode_MesWin, mgmode_TypeMesTbl[type * 6 + 4], -1, -1);
        }
        HuPrcVSleep();
    }
    mgmode_CursorDispF = 0;
    for (i = 15; i >= 0; i--) {
        mgmode_FruitMove(type, i);
        HuPrcVSleep();
    }
    mgmode_BubbleStep = 1;
    mgmode_CameraMoveExec(mgmode_TypeNo + 10, 10, 1, mgmode_CameraCallback);
    mgmode_CursorPlaceBuf[0][0] = 160;
    mgmode_CursorPlaceBuf[0][1] = 120;
    mgmode_CursorJump(0);
    mgmode_CursorDispF = 1;
}

// Splits the players in groups for the kind.
void mgmode_GroupsSet(s16 type) {
    s16 groups[4];
    s16 a;
    s16 b;
    s16 temp;
    s16 i;

    mbBattleCoins = 0;
    if (type == MG_TYPE_1VS3 || type == MG_TYPE_2VS2) {
        return;
    }
    if (type == MG_TYPE_4P || type == MG_TYPE_BATTLE) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            gPlayers[i].group = 0;
        }
        return;
    }
    if (type == MG_TYPE_ITEM) {
        GwSystem.current_player_index = 0;
        gPlayers[0].group = 0;
        gPlayers[1].group = gPlayers[2].group = gPlayers[3].group = 1;
        return;
    }
    for (i = 0; i < 20; i++) {
        a = rand8() % 4;
        b = rand8() % 4;
        temp = groups[a]; /* groups is never set in the original */
        groups[a] = groups[b];
        groups[b] = temp;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        gPlayers[i].group = groups[i];
    }
}

// Creates the fruits on the trees.
void mgmode_FruitCreate(void) {
    f32 mtx[4][4];
    Vec2f screen;
    s16 model;
    s16 i;
    s16 j;

    mgmode_FruitAnim = espFileLoad(0x900C4);
    for (i = 0; i < 5; i++) {
        model = mgmode_Models[mgmode_TypeModelNo[i]];
        for (j = 0; j < mgmode_TypeTotal[i]; j++) {
            mgmode_FruitSpr[i][j] = InitEspriteSlot(mgmode_FruitAnim, mgmode_FruitAnimNo[i], 1);
            Hu3DMotionObjMtxGet(model, 0, mgmode_FruitNodeTbl[i][j], mtx);
            mgmode_HookPosGet(mgmode_Models[mgmode_TypeModelNo[i]], &mgmode_FruitPos[i][j], mtx);
            mgmode_WorldToScreen(0, &mgmode_FruitPos[i][j], &screen);
            espPosSet(mgmode_FruitSpr[i][j], screen.x, screen.y);
        }
    }
}

// Keeps the fruits on their trees.
void mgmode_FruitPosUpdate(void) {
    Vec2f screen;
    s16 hidden;
    s16 index;
    s16 i;
    s16 j;

    index = mgmode_TypeNo + 2;
    if (index > 4) {
        index -= 4;
    }
    hidden = mgmode_TypePlaceTbl[index];
    for (i = 0; i < 5; i++) {
        if (i == hidden) {
            for (j = 0; j < mgmode_TypeTotal[i]; j++) {
                espDispOff(mgmode_FruitSpr[i][j]);
            }
        } else if (i == MG_TYPE_ITEM && !_CheckFlag(FLAG_COASTER_NORMAL_CLEAR)) {
            for (j = 0; j < mgmode_TypeTotal[i]; j++) {
                espDispOff(mgmode_FruitSpr[i][j]);
            }
        } else if (i == MG_TYPE_BATTLE && !_CheckFlag(FLAG_COASTER_HARD_CLEAR)) {
            for (j = 0; j < mgmode_TypeTotal[i]; j++) {
                espDispOff(mgmode_FruitSpr[i][j]);
            }
        } else {
            for (j = 0; j < mgmode_TypeTotal[i]; j++) {
                if (j < mgmode_TypeBoughtCount[i]) {
                    espDispOn(mgmode_FruitSpr[i][j]);
                    mgmode_WorldToScreen(0, &mgmode_FruitPos[i][j], &screen);
                    espPosSet(mgmode_FruitSpr[i][j], screen.x, screen.y);
                } else {
                    espDispOff(mgmode_FruitSpr[i][j]);
                }
            }
        }
    }
}

// The fruits of a tree fly to the list; time runs from 0 to 15.
void mgmode_FruitMove(s16 type, s16 time) {
    Vec2f base;
    s16 i;
    f32 rate;
    f32 wave;
    f32 wave2;
    f32 x;
    f32 y;

    if (time == 0) {
        for (i = 0; i < mgmode_TypeTotal[type]; i++) {
            mgmode_FruitScreenPos[i].x = espData[mgmode_FruitSpr[type][i]].x;
            mgmode_FruitScreenPos[i].y = espData[mgmode_FruitSpr[type][i]].y;
        }
    }
    rate = sindf(time * 6.0f);
    wave = sindf(time * 12.0f) * 40.0f;
    wave2 = sindf(time * 12.0f + 180.0f) * 20.0f;
    base.x = 40.0f;
    base.y = 24.0f;
    for (i = 0; i < mgmode_TypeTotal[type]; i++) {
        x = mgmode_FruitScreenPos[i].x + (i % 5 * 30 + base.x - mgmode_FruitScreenPos[i].x) * rate;
        y = mgmode_FruitScreenPos[i].y + (i / 5 * 30 + base.y - mgmode_FruitScreenPos[i].y) * rate;
        if (mgmode_TypeTotal[type] == mgmode_TypeBoughtCount[type]) {
            if (i & 1) {
                x += wave;
                y += wave;
            } else {
                x += wave2;
                y += wave2;
            }
        }
        espPosSet(mgmode_FruitSpr[type][i], x, y);
        mgmode_PlaceSprSet(i, mgmode_FruitSpr[type][i], 0, 16);
    }
}

// Shows a thought bubble with the picture of the chosen minigame.
void mgmode_BubbleProc(void) {
    s16 anims[16];
    s16 sprites[16];
    s16 angles[16];
    Vec2f pos[16];
    Vec2f scale[16];
    s16 count;
    s16 lastItem;
    s16 lastGame;
    s16 state;
    s16 i;
    s16 j;
    s16 k;
    BubbleSprite *card;
    f32 scaleX;
    f32 scaleY;

    count = 0;
    lastItem = -1;
    mgmode_BubbleStep = -1;
    state = -1;
    lastGame = -1;
    while (TRUE) {
        HuPrcVSleep();
        switch (mgmode_BubbleStep) {
            case 0:
                if (state == -1) {
                    lastItem = mgmode_TypeNo;
                    card = mgmode_BubbleTbl;
                    for (i = 0; card->file != 0; i++, card = &mgmode_BubbleTbl[i]) {
                        if (i == 8) {
                            sprites[8] = mgmode_PictureCreate();
                            mgmode_PictureLoad(mgInfoTbl[mgmode_TypeBoughtList[mgmode_TypePlaceTbl[mgmode_TypeNo]][mgmode_GamePlaceNo]].picture & 0xFFF);
                        } else {
                            anims[i] = espFileLoad(card->file);
                            sprites[i] = InitEspriteSlot(anims[i], 0, 1);
                        }
                        espTPLvlSet(sprites[i], 256);
                        espDispOff(sprites[i]);
                        pos[i].x = card->x;
                        pos[i].x += 176.0f;
                        pos[i].y = card->y - 16.0f;
                        scale[i].x = card->scaleX;
                        scale[i].y = card->scaleY;
                        espScaleSet(sprites[i], scale[i].x, scale[i].y);
                        espPosSet(sprites[i], pos[i].x, pos[i].y);
                        espColorSet(sprites[i], 255, 255, 255);
                        angles[i] = i * 90 + i * 5;
                    }
                    count = i;
                    for (i = 0; i < 3; i++) {
                        card = &mgmode_BubbleTbl[i];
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
                            card = &mgmode_BubbleTbl[i];
                            espDispOn(sprites[i]);
                            scale[i].x = sindf(j * 18.0f) * card->scaleX;
                            scale[i].y = sindf(j * 18.0f) * card->scaleY;
                            espScaleSet(sprites[i], scale[i].x, scale[i].y);
                        }
                        WAVE_SPRITES(count)
                        HuPrcVSleep();
                    }
                }
                mgmode_BubbleStep = 2;
                state = 2;
                break;
            case 1:
                // NO-EFFECT-REVIEW: both branches end with these two lines, and the compiler merges them. The ROM loads -1 again before
                // each comparison, which takes this fourth use of it.
                if (state != -1) {
                    for (i = 0; i < 6; i++) {
                        for (j = 0; j < count; j++) {
                            card = &mgmode_BubbleTbl[j];
                            espTPLvlSet(sprites[j], (5 - i) * 51);
                            scale[j].x = i * 0.2f + card->scaleX;
                            scale[j].y = i * 0.2f + card->scaleY;
                            espScaleSet(sprites[j], scale[j].x, scale[j].y);
                        }
                        HuPrcVSleep();
                    }
                    for (j = 0; j < count; j++) {
                        if (j == 8) {
                            mgmode_PictureKill();
                        } else {
                            espKill(sprites[j]);
                            SprAnimKill(anims[j]);
                        }
                    }
                    mgmode_BubbleStep = -1;
                    state = -1;
                } else {
                    mgmode_BubbleStep = -1;
                    state = -1;
                }
                break;
            case 2:
                if (lastItem != mgmode_TypeNo || mgmode_GamePlaceNo != lastGame) {
                    mgmode_PictureLoad(mgInfoTbl[mgmode_TypeBoughtList[mgmode_TypePlaceTbl[mgmode_TypeNo]][mgmode_GamePlaceNo]].picture & 0xFFF);
                    espTPLvlSet(sprites[8], 256);
                    espScaleSet(sprites[8], scale[8].x, scale[8].y);
                    espPosSet(sprites[8], pos[8].x, pos[8].y);
                }
                WAVE_SPRITES(count)
                lastItem = mgmode_TypeNo;
                lastGame = mgmode_GamePlaceNo;
                break;
        }
    }
}

// Creates the sprites of the choice of the teams.
void mgmode_TeamSprCreate(void) {
    s16 i;
    s16 anim;
    s16 sprite;

    for (i = 0; i < 6; i++) {
        mgmode_TeamSignAnim[i] = anim = espFileLoad(mgmode_TeamSignFile[i]);
        mgmode_TeamSignSpr[i] = sprite = InitEspriteSlot(anim, 0, 1);
        espPriSet(sprite, 5);
        espDispOff(sprite);
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        mgmode_PlayerFaceAnim[i] = anim = espFileLoad(mgmode_PlayerFaceFile[gPlayers[i].character]);
        mgmode_PlayerFaceSpr[i] = sprite = InitEspriteSlot(anim, 0, 1);
        espPriSet(sprite, 5);
        espDispOff(sprite);
        mgmode_PlayerBackAnim[i] = anim = espFileLoad(0x90100);
        mgmode_PlayerBackSpr[i] = sprite = InitEspriteSlot(anim, 0, 1);
        espPriSet(sprite, 6);
        espDispOff(sprite);
    }
    mgmode_TeamVsAnim = espFileLoad(0xA0160);
    mgmode_TeamVsSpr = InitEspriteSlot(mgmode_TeamVsAnim, 0, 1);
    espPriSet(mgmode_TeamVsSpr, 5);
    espDispOff(mgmode_TeamVsSpr);
}

// Choice of the teams; 0 after B.
s16 mgmode_TeamSelect(void) {
    s16 row = 0;
    s16 result = 0;
    s8 running = TRUE;
    s8 fromLeft = TRUE;
    s8 lastRow;
    s16 *order = NULL;
    s16 *iconX;
    s16 *faceX;
    s16 type = mgmode_TypePlaceTbl[mgmode_TypeNo];
    s16 stickX;
    s16 stickY;
    s16 x;
    s16 i;
    s16 j;
    u16 sprite;

    HuWinMesSet(mgmode_MesWin, 40, -1, -1);
    while (HuWinStatGet(mgmode_MesWin) != 0) {
        HuPrcVSleep();
    }
    mgmode_ArrowsPosSet(80, 160, 240, 160);
    if (type == MG_TYPE_1VS3) {
        lastRow = 3;
        iconX = mgmode_OneIconX;
        faceX = mgmode_OneFaceX;
    } else {
        lastRow = 2;
        iconX = mgmode_TeamIconX;
        faceX = mgmode_TeamFaceX;
    }
    while (running) {
        if (type == MG_TYPE_1VS3) {
            order = mgmode_OrderOneTbl[row];
        } else {
            order = mgmode_OrderTeamTbl[row];
        }
        for (i = 0; i < 11; i++) {
            if (fromLeft) {
                x = 160.0f - (1.0f - sindf(i * 9.0f)) * 240.0f;
            } else {
                x = 400.0f - sindf(i * 9.0f) * 240.0f;
            }
            sprite = mgmode_TeamSignSpr[0];
            espDispOn(sprite);
            espPosSet(sprite, x, 160);
            espTPLvlSet(sprite, 256);
            sprite = mgmode_TeamSignSpr[5];
            espDispOn(sprite);
            espPosSet(sprite, x + iconX[5], 160);
            espTPLvlSet(sprite, 256);
            for (j = 0; j < 4; j++) {
                sprite = mgmode_TeamSignSpr[order[j] + 1];
                espDispOn(sprite);
                espTPLvlSet(sprite, 256);
                espPosSet(sprite, x + iconX[j + 1], 160);
                sprite = mgmode_PlayerFaceSpr[order[j]];
                espDispOn(sprite);
                espTPLvlSet(sprite, 256);
                espPosSet(sprite, x + faceX[j], 125);
                sprite = mgmode_PlayerBackSpr[order[j]];
                espDispOn(sprite);
                espTPLvlSet(sprite, 256);
                espPosSet(sprite, x + faceX[j], 125);
            }
            HuPrcVSleep();
        }
        mgmode_ArrowsShowF = 1;
        while (TRUE) {
            stickX = HuPadStkX[mgmode_ControlPort];
            stickY = HuPadStkY[mgmode_ControlPort];
            if (ABS(stickX) > 30 || ABS(stickY) > 30) {
                if (stickX > 30 || stickY > 30) {
                    HuAudFXPlay(1);
                    row++;
                    if (row > lastRow) {
                        row = 0;
                    }
                    fromLeft = TRUE;
                } else {
                    HuAudFXPlay(1);
                    row--;
                    if (row < 0) {
                        row = lastRow;
                    }
                    fromLeft = FALSE;
                }
                break;
            }
            if (HuPadBtnDown[mgmode_ControlPort] & A_BUTTON) {
                HuAudFXPlay(3);
                result = 1;
                running = FALSE;
                fromLeft = TRUE;
                break;
            }
            if (HuPadBtnDown[mgmode_ControlPort] & B_BUTTON) {
                HuAudFXPlay(4);
                result = 0;
                running = FALSE;
                break;
            }
            HuPrcVSleep();
        }
        mgmode_ArrowsShowF = 0;
        HuPrcVSleep();
        if (result == 0) {
            for (i = 0; i < 11; i++) {
                x = fromLeft ? (1.0f - sindf((10 - i) * 9.0f)) * 240.0f + 160.0f : 160.0f - (1.0f - sindf((10 - i) * 9.0f)) * 240.0f;
                espPosSet(mgmode_TeamSignSpr[0], x, 160);
                espPosSet(mgmode_TeamSignSpr[5], x + iconX[5], 160);
                for (j = 0; j < 4; j++) {
                    espPosSet(mgmode_TeamSignSpr[order[j] + 1], x + iconX[j + 1], 160);
                    sprite = mgmode_PlayerFaceSpr[order[j]];
                    espDispOn(sprite);
                    espPosSet(sprite, x + faceX[j], 125);
                    sprite = mgmode_PlayerBackSpr[order[j]];
                    espDispOn(sprite);
                    espPosSet(sprite, x + faceX[j], 125);
                }
                HuPrcVSleep();
            }
            espDispOff(mgmode_TeamSignSpr[0]);
            espDispOff(mgmode_TeamSignSpr[5]);
            for (j = 0; j < 4; j++) {
                espDispOff(mgmode_TeamSignSpr[order[j] + 1]);
                espDispOff(mgmode_PlayerFaceSpr[j]);
                espDispOff(mgmode_PlayerBackSpr[j]);
            }
        }
    }
    mgmode_ArrowsShowF = 0;
    if (result) {
        for (j = 0; j < 4; j++) {
            mgPlayerOrder[j] = order[j];
        }
        switch (type) {
            case MG_TYPE_1VS3:
                for (j = 0; j < MAX_PLAYERS; j++) {
                    gPlayers[j].group = 1;
                }
                gPlayers[mgPlayerOrder[0]].group = 0;
                break;
            case MG_TYPE_2VS2:
                gPlayers[mgPlayerOrder[0]].group = 0;
                gPlayers[mgPlayerOrder[1]].group = 0;
                gPlayers[mgPlayerOrder[2]].group = 1;
                gPlayers[mgPlayerOrder[3]].group = 1;
                break;
            case MG_TYPE_4P:
            case MG_TYPE_BATTLE:
                for (j = 0; j < MAX_PLAYERS; j++) {
                    gPlayers[j].group = j;
                }
                break;
        }
    } else {
        for (j = 0; j < 6; j++) {
            sprite = mgmode_TeamSignSpr[j];
            espPosSet(sprite, -80, 120);
            espDispOff(sprite);
        }
    }
    return result;
}

// Fades the sprites of the teams out.
void mgmode_TeamSprFade(void) {
    f32 alpha;
    s16 time;
    s16 i;

    for (time = 0; time < 6; time++) {
        alpha = (5 - time) / 5.0f * 256.0f;
        for (i = 0; i < 6; i++) {
            espTPLvlSet(mgmode_TeamSignSpr[i], alpha);
        }
        for (i = 0; i < 4; i++) {
            espTPLvlSet(mgmode_PlayerFaceSpr[i], alpha);
            espTPLvlSet(mgmode_PlayerBackSpr[i], alpha);
        }
        HuPrcVSleep();
    }
}

// Places the two arrows.
void mgmode_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY) {
    mgmode_ArrowLeftX = leftX;
    mgmode_ArrowRightX = rightX;
    mgmode_ArrowLeftY = leftY;
    mgmode_ArrowRightY = rightY;
    mgmode_ArrowsMoveF = 1;
}

// Shows the two arrows.
void mgmode_ArrowsUpdate(void) {
    s8 cur = 0;
    s16 active = 0;
    u16 spr1;
    u16 spr2;
    s16 alpha;
    s16 prev;
    s16 delta;
    s16 id1;
    s16 id2;

    mgmode_ArrowsShowF = 0;
    mgmode_ArrowsMoveF = 0;
    id1 = espFileLoad(0x900C7);
    id2 = espFileLoad(0x900C8);
    spr1 = InitEspriteSlot(id1, 0, 1);
    spr2 = InitEspriteSlot(id2, 0, 1);
    espPriSet(spr1, 0x4800);
    espPriSet(spr2, 0x4800);
    espPosSet(spr1, 160, 120);
    espPosSet(spr2, 160, 120);
    espDispOff(spr1);
    espDispOff(spr2);
    alpha = 0;
    delta = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (cur != mgmode_ArrowsShowF) {
            cur = mgmode_ArrowsShowF;
            active = 1;
            delta = (mgmode_ArrowsShowF != 0) ? 63 : -63;
        }
        if (active) {
            prev = alpha;
            alpha += delta;
            if (alpha >= 255) {
                active = 0;
                alpha = 255;
            } else if (alpha <= 0) {
                active = 0;
                alpha = 0;
            }
            if (alpha != 0) {
                if (prev == 0) {
                    espDispOn(spr1);
                    espDispOn(spr2);
                }
                espTPLvlSet(spr1, alpha);
                espTPLvlSet(spr2, alpha);
            } else {
                espDispOff(spr1);
                espDispOff(spr2);
            }
        }
        if (mgmode_ArrowsMoveF != 0) {
            espPosSet(spr1, mgmode_ArrowLeftX, mgmode_ArrowLeftY);
            espPosSet(spr2, mgmode_ArrowRightX, mgmode_ArrowRightY);
            mgmode_ArrowsMoveF = 0;
        }
    }
}

// A butterfly flies around.
void mgmode_ButterflyProc(void) {
    s16 model;
    s16 angle;
    s16 height;
    s16 dist;
    s16 x;
    s16 z;
    s16 startX;
    s16 startZ;
    s16 i;

    angle = 0;
    model = mgmode_ButterflyModel;
    Hu3DModelScaleSet(model, 0.4f, 0.4f, 0.4f);
    Hu3DModelPosSet(model, sindf(angle) * 300.0f, sindf(angle * 4) * 20.0f + 80.0f, cosdf(angle) * 300.0f);
    HmfModelData[model].rot.y = angle + 90;
    if (mgmode_TalkF != 0) {
        mgmode_ButterflyWaitF = 1;
        for (; angle < 224; angle += 2) {
            x = sindf(angle) * 300.0f - sindf(224.0f) * 300.0f;
            z = cosdf(angle) * 300.0f - cosdf(224.0f) * 300.0f;
            dist = kmc_sqrtf(x * x + z * z);
            if (dist > 200) {
                height = 0;
            } else {
                height = (200 - dist) / 2;
            }
            Hu3DModelPosSet(model, sindf(angle) * 300.0f, sindf(angle * 4) * 5.0f + 80.0f + height, cosdf(angle) * 300.0f);
            HmfModelData[model].rot.y = angle + 90;
            HuPrcVSleep();
            if (dist <= 50) {
                break;
            }
        }
        angle -= 90;
        x = sindf(224.0f) * 300.0f;
        z = cosdf(224.0f) * 300.0f;
        while (TRUE) {
            Hu3DModelPosSet(model, x + sindf(angle) * 50.0f, height + 80, z + cosdf(angle) * 50.0f);
            HmfModelData[model].rot.y = angle + 90;
            if (mgmode_ButterflyWaitF == 0) {
                break;
            }
            angle += 5;
            if (angle > 360) {
                angle -= 360;
            }
            HuPrcVSleep();
        }
        startX = x + sindf(angle) * 50.0f;
        startZ = z + cosdf(angle) * 50.0f;
        for (i = 0; i < 11; i++) {
            Hu3DModelPosSet(model, startX + (x - startX) * (i / 10.0f), sindf(angle * 4) * 5.0f + 80.0f + height, startZ + (z - startZ) * (i / 10.0f));
            HuPrcVSleep();
        }
        angle = 224;
        while (mgmode_TalkF != 0) {
            if (height > 0) {
                height -= 2;
            } else {
                height = 0;
            }
            Hu3DModelPosSet(model, sindf(angle) * 300.0f, sindf(angle * 4) * 20.0f + 80.0f + height, cosdf(angle) * 300.0f);
            HmfModelData[model].rot.y = angle + 90;
            angle++;
            if (angle > 280) {
                angle = 280;
            }
            HuPrcVSleep();
        }
    } else {
        height = 0;
        angle = 135;
    }
    while (TRUE) {
        if (height > 0) {
            height -= 2;
        } else {
            height = 0;
        }
        Hu3DModelPosSet(model, sindf(angle) * 300.0f, sindf(angle * 4) * 20.0f + 80.0f + height, cosdf(angle) * 300.0f);
        HmfModelData[model].rot.y = angle + 90;
        angle++;
        if (angle > 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

// An animal walks around; it is gone after it gave Rainbow Run away.
void mgmode_WalkerProc(void) {
    s16 model;
    s16 shadow;
    s16 angle;

    angle = 0;
    model = mgmode_Models[angle + 7];
    shadow = mgmode_Models[angle + 9];
    Hu3DModelScaleSet(model, 0.4f, 0.4f, 0.4f);
    Hu3DModelScaleSet(shadow, 0.7f, 0.7f, 0.7f);
    Hu3DModelPosSet(model, sindf(angle + 90) * 300.0f, 0.0f, cosdf(angle + 90) * 300.0f);
    Hu3DModelPosSet(shadow, sindf(angle + 90) * 300.0f, 0.0f, cosdf(angle + 90) * 300.0f);
    HmfModelData[model].rot.y = angle + 180;
    if (mgmode_TalkF != 0) {
        while (mgmode_TalkF != 0) {
            HuPrcVSleep();
        }
        angle = 133;
    }
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(shadow, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    while (TRUE) {
        Hu3DModelPosSet(model, sindf(angle + 90) * 300.0f, 0.0f, cosdf(angle + 90) * 300.0f);
        Hu3DModelPosSet(shadow, sindf(angle + 90) * 300.0f, 0.0f, cosdf(angle + 90) * 300.0f);
        HmfModelData[model].rot.y = angle + 180;
        angle++;
        if (angle > 360) {
            angle -= 360;
        }
        HuPrcVSleep();
    }
}

// The walker comes, talks and gives one or two minigames away.
void mgmode_TalkExec(void) {
    s16 size[2];
    s16 model;
    s16 shadow;
    s16 window;
    s16 angle;
    s16 i;

    angle = 0;
    model = mgmode_Models[angle + 7];
    shadow = mgmode_Models[angle + 9];
    for (i = 0; i < 134; i += 2) {
        angle += 2;
        if (angle > 360) {
            angle -= 360;
        }
        Hu3DModelPosSet(model, sindf(i + 90) * 300.0f, 0.0f, cosdf(i + 90) * 300.0f);
        Hu3DModelPosSet(shadow, sindf(i + 90) * 300.0f, 0.0f, cosdf(i + 90) * 300.0f);
        HmfModelData[model].rot.y = i + 180;
        HuPrcVSleep();
    }
    angle = 134;
    for (i = 0; i < 11; i++) {
        HmfModelData[model].rot.y = angle + i / 10.0f * 90.0f + 180.0f;
        HuPrcVSleep();
    }
    HuWinMesRangeSizeGet(size, 0x4BB, 0x4BF);
    window = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 190, size[0], size[1], 0);
    HuWinPadMaskSet(window, 0x10000 << mgmode_ControlPort >> 16);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinPriSet(window, 1);
    HuWinPortraitOpen(window);
    if (mgmode_DungeonDashNewF != 0 && mgmode_RainbowRunNewF != 0) {
        HuWinMesSet(window, 0x4BF, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        mgmode_FruitThrow(model, 2);
        HuWinMesSet(window, 0x4C0, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        mgmode_ButterflyWaitF = 0;
        mgmode_FruitThrow(model, 1);
        HuWinMesSet(window, 0x4C1, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
    } else if (mgmode_DungeonDashNewF != 0) {
        HuWinMesSet(window, 0x4BB, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        mgmode_ButterflyWaitF = 0;
        mgmode_FruitThrow(model, 2);
        HuWinMesSet(window, 0x4BC, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
    } else {
        HuWinMesSet(window, 0x4BD, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        mgmode_ButterflyWaitF = 0;
        mgmode_FruitThrow(model, 1);
        HuWinMesSet(window, 0x4BE, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
    }
    angle = 134;
    for (i = 0; i < 11; i++) {
        HmfModelData[model].rot.y = angle + (1.0f - i / 10.0f) * 90.0f + 180.0f;
        HuPrcVSleep();
    }
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        while (TRUE) {
            Hu3DModelPosSet(model, sindf(angle + 90) * 300.0f, 0.0f, cosdf(angle + 90) * 300.0f);
            Hu3DModelPosSet(shadow, sindf(angle + 90) * 300.0f, 0.0f, cosdf(angle + 90) * 300.0f);
            HmfModelData[model].rot.y = angle + 180;
            angle++;
            if (angle > 170) {
                break;
            }
            HuPrcVSleep();
        }
    }
    HuWinPortraitClose(window, 0);
    HuWinKill(window);
    mgmode_TalkF = 0;
}

// The walker throws a fruit into the middle.
void mgmode_FruitThrow(s16 model, s16 bank) {
    Vec pos;
    Vec start;
    Vec2f screen;
    s16 sprite;
    s16 i;
    f32 scale;

    HuAudFXPlay(0xC7);
    sprite = InitEspriteSlot(mgmode_FruitAnim, bank, 1);
    Hu3DModelPosGet(model, &start);
    for (i = 0; i < 24; i++) {
        pos.x = (0.0f - start.x) * (i / 20.0f) + start.x;
        pos.y = sindf((i / 20.0f) * 180.0f) * 200.0f + 100.0f;
        pos.z = (0.0f - start.z) * (i / 20.0f) + start.z;
        mgmode_WorldToScreen(0, &pos, &screen);
        espPosSet(sprite, screen.x, screen.y);
        scale = 1.0f - cosdf((i / 20.0f) * 90.0f) + 0.7f;
        espScaleSet(sprite, scale, scale);
        if (i == 20) {
            RepeatVibrator(mgmode_ControlPort, 2, 2, 20);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xC6);
}

// Counts the minigames that are bought and those that can be bought.
void mgmode_GamesCount(void) {
    s16 i;
    s16 type;

    for (i = 0; i < 9; i++) {
        mgmode_TypeToBuyCount[i] = mgmode_TypeTotal[i] = mgmode_TypeBoughtCount[i] = 0;
    }
    mgmode_GameToBuyCount = mgmode_GameBoughtCount = mgmode_GameTotal = mgmode_GameUnlockCount = 0;
    for (i = 0; i < 72; i++) {
        if (mgInfoTbl[i].ovlNo == 0 || i == MG_RAINBOW_RUN || i == MG_DUNGEON_DASH) {
            continue;
        }
        type = mgInfoTbl[i].type;
        if (GWMgUnlockCheck(i) != 0) {
            if (GWMgPlayedCheck(i) != 0) {
                mgmode_TypeBoughtList[type][mgmode_TypeBoughtCount[type]] = i;
                mgmode_TypeBoughtCount[type]++;
                mgmode_GameBoughtCount++;
            } else {
                mgmode_TypeToBuyList[type][mgmode_TypeToBuyCount[type]] = i;
                mgmode_TypeToBuyCount[type]++;
                mgmode_GameToBuyCount++;
            }
            mgmode_GameUnlockCount++;
        }
        mgmode_GameTotal++;
        mgmode_TypeTotal[type]++;
    }
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        mgmode_TypeBoughtList[MG_TYPE_1VS3][mgmode_TypeBoughtCount[MG_TYPE_1VS3]] = MG_RAINBOW_RUN;
        mgmode_TypeBoughtCount[MG_TYPE_1VS3]++;
        mgmode_GameBoughtCount++;
        mgmode_GameUnlockCount++;
        mgmode_GameTotal++;
        mgmode_TypeTotal[MG_TYPE_1VS3]++;
    }
    if (GWMgPlayedCheck(MG_DUNGEON_DASH) != 0) {
        mgmode_TypeBoughtList[MG_TYPE_2VS2][mgmode_TypeBoughtCount[MG_TYPE_2VS2]] = MG_DUNGEON_DASH;
        mgmode_TypeBoughtCount[MG_TYPE_2VS2]++;
        mgmode_GameBoughtCount++;
        mgmode_GameUnlockCount++;
        mgmode_GameTotal++;
        mgmode_TypeTotal[MG_TYPE_2VS2]++;
    }
}

// The same, but the count of the bought ones is without two special minigames.
void mgmode_BoughtCountSet(void) {
    mgmode_GamesCount();
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        mgmode_GameBoughtCount--;
    }
    if (GWMgPlayedCheck(MG_DUNGEON_DASH) != 0) {
        mgmode_GameBoughtCount--;
    }
}

// Adds a place for the cursor from an esprite.
void mgmode_PlaceSprSet(s16 index, s16 sprite, s16 x, s16 y) {
    mgmode_CursorPlaceBuf[index][0] = espData[sprite].x + x;
    mgmode_CursorPlaceBuf[index][1] = espData[sprite].y + y;
}

// Allows all places.
void mgmode_PlacesClear(void) {
    s16 i;

    for (i = 0; i < 30; i++) {
        mgmode_PlaceStat[i] = -1;
    }
}

// Next place in the direction of the stick.
s16 mgmode_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY) {
    Vec2f dirs[30];
    f32 dists[30];
    f32 dx;
    f32 dy;
    f32 dirX;
    f32 dirY;
    f32 len;
    s16 i;
    s16 best;

    for (i = 0; i < count; i++) {
        if (i == from || mgmode_PlaceStat[i] != -1) {
            dists[i] = -1.0f;
        } else {
            dx = mgmode_CursorPlaceBuf[from][0] - mgmode_CursorPlaceBuf[i][0];
            dy = mgmode_CursorPlaceBuf[from][1] - mgmode_CursorPlaceBuf[i][1];
            dists[i] = kmc_sqrtf(dx * dx + dy * dy);
            len = dists[i];
            dirs[i].x = dx / len;
            dirs[i].y = dy / len;
        }
    }
    len = kmc_sqrtf(stickX * stickX + stickY * stickY);
    dirX = stickX / len;
    dirY = stickY / len;
    for (i = 0; i < count; i++) {
        if (!(dists[i] < 0.0f)) {
            dx = dirX - dirs[i].x;
            dy = dirY - dirs[i].y;
            if (kmc_sqrtf(dx * dx + dy * dy) > 0.5f) {
                dists[i] = -1.0f;
            }
        }
    }
    len = 100000.0f;
    best = -1;
    for (i = 0; i < count; i++) {
        if (!(dists[i] < 0.0f) && dists[i] < len) {
            len = dists[i];
            best = i;
        }
    }
    return best;
}

// Fades out when the scene ends.
void mgmode_ExitCheck(omObjData *obj) {
    if (mgmode_ExitF != 0 || omSysExitReq != 0) {
        if (mgmode_ExitReadyF == 0) {
            InitFadeOut(0, 8);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
        }
        obj->func = mgmode_ExitWait;
    }
}

// Leaves the overlay or starts the chosen one.
void mgmode_ExitWait(omObjData *obj) {
    s32 stat;

    if (WipeStatGet() == 0) {
        espKill(mgmode_CursorSpr);
        HuWinAllKill();
        stat = 0x100;
        if (mgmode_NextOvl == OVL_MINIGAME_SETUP) {
            stat = 0x1000;
        }
        switch (mgmode_ExitMode) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(mgmode_NextOvl, mgmode_NextEvent, stat | OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                break;
            case 1:
                omOvlGotoEx(mgmode_NextOvl, mgmode_NextEvent, stat | OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                break;
        }
    }
}

// Text that the tables of this overlay point to
const char mgmode_Str_item_fook_5_23[] = "item_fook_5_23";
const char mgmode_Str_item_fook_5_22[] = "item_fook_5_22";
const char mgmode_Str_item_fook_5_21[] = "item_fook_5_21";
const char mgmode_Str_item_fook_5_16[] = "item_fook_5_16";
const char mgmode_Str_item_fook_5_20[] = "item_fook_5_20";
const char mgmode_Str_item_fook_5_4[] = "item_fook_5_4";
const char mgmode_Str_item_fook_5_15[] = "item_fook_5_15";
const char mgmode_Str_item_fook_5_12[] = "item_fook_5_12";
const char mgmode_Str_item_fook_5_19[] = "item_fook_5_19";
const char mgmode_Str_item_fook_5_5[] = "item_fook_5_5";
const char mgmode_Str_item_fook_5_17[] = "item_fook_5_17";
const char mgmode_Str_item_fook_5_7[] = "item_fook_5_7";
const char mgmode_Str_item_fook_5_18[] = "item_fook_5_18";
const char mgmode_Str_item_fook_5_9[] = "item_fook_5_9";
const char mgmode_Str_item_fook_5_1[] = "item_fook_5_1";
const char mgmode_Str_item_fook_5_11[] = "item_fook_5_11";
const char mgmode_Str_item_fook_5_8[] = "item_fook_5_8";
const char mgmode_Str_item_fook_5_6[] = "item_fook_5_6";
const char mgmode_Str_item_fook_5_14[] = "item_fook_5_14";
const char mgmode_Str_item_fook_5_2[] = "item_fook_5_2";
const char mgmode_Str_item_fook_5_13[] = "item_fook_5_13";
const char mgmode_Str_item_fook_5_10[] = "item_fook_5_10";
const char mgmode_Str_item_fook_5_3[] = "item_fook_5_3";
const char mgmode_Str_item_fook_1_12[] = "item_fook_1_12";
const char mgmode_Str_item_fook_1_11[] = "item_fook_1_11";
const char mgmode_Str_item_fook_1_5[] = "item_fook_1_5";
const char mgmode_Str_item_fook_1_3[] = "item_fook_1_3";
const char mgmode_Str_item_fook_1_10[] = "item_fook_1_10";
const char mgmode_Str_item_fook_1_9[] = "item_fook_1_9";
const char mgmode_Str_item_fook_1_2[] = "item_fook_1_2";
const char mgmode_Str_item_fook_1_8[] = "item_fook_1_8";
const char mgmode_Str_item_fook_1_4[] = "item_fook_1_4";
const char mgmode_Str_item_fook_1_7[] = "item_fook_1_7";
const char mgmode_Str_item_fook_1_6[] = "item_fook_1_6";
const char mgmode_Str_item_fook_1_1[] = "item_fook_1_1";
const char mgmode_Str_item_fook_2_14[] = "item_fook_2_14";
const char mgmode_Str_item_fook_2_13[] = "item_fook_2_13";
const char mgmode_Str_item_fook_2_12[] = "item_fook_2_12";
const char mgmode_Str_item_fook_2_11[] = "item_fook_2_11";
const char mgmode_Str_item_fook_2_5[] = "item_fook_2_5";
const char mgmode_Str_item_fook_2_4[] = "item_fook_2_4";
const char mgmode_Str_item_fook_2_7[] = "item_fook_2_7";
const char mgmode_Str_item_fook_2_10[] = "item_fook_2_10";
const char mgmode_Str_item_fook_2_6[] = "item_fook_2_6";
const char mgmode_Str_item_fook_2_2[] = "item_fook_2_2";
const char mgmode_Str_item_fook_2_3[] = "item_fook_2_3";
const char mgmode_Str_item_fook_2_9[] = "item_fook_2_9";
const char mgmode_Str_item_fook_2_8[] = "item_fook_2_8";
const char mgmode_Str_item_fook_2_1[] = "item_fook_2_1";
const char mgmode_Str_item_fook_3_9[] = "item_fook_3_9";
const char mgmode_Str_item_fook_3_8[] = "item_fook_3_8";
const char mgmode_Str_item_fook_3_2[] = "item_fook_3_2";
const char mgmode_Str_item_fook_3_7[] = "item_fook_3_7";
const char mgmode_Str_item_foo_3_6[] = "item_foo_3_6";
const char mgmode_Str_item_fook_3_3[] = "item_fook_3_3";
const char mgmode_Str_item_fook_3_5[] = "item_fook_3_5";
const char mgmode_Str_item_fook_3_4[] = "item_fook_3_4";
const char mgmode_Str_item_fook_3_1[] = "item_fook_3_1";
const char mgmode_Str_item_fook_4_4[] = "item_fook_4_4";
const char mgmode_Str_item_fook_4_6[] = "item_fook_4_6";
const char mgmode_Str_item_fook_4_2[] = "item_fook_4_2";
const char mgmode_Str_item_fook_4_5[] = "item_fook_4_5";
const char mgmode_Str_item_fook_4_3[] = "item_fook_4_3";
const char mgmode_Str_item_fook_4_1[] = "item_fook_4_1";
