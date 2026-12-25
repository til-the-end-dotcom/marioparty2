/*
 * The Mini-Game Land. The places are the shop of Woody (398050.c), the Mini-Game Park, the Mini-Game Stadium, the
 * Mini-Game Coaster, the Coin Box and the Records Bottle. mgLand_Main runs the map; places that are not open yet are
 * hidden or under construction. The characters for the free play are chosen here too.
 *
 * Camera, cursor and pictures are in 395340.c. Mario Party 3 has no such place; the overlay mgmode is the nearest.
 */
#include "common.h"
#include "types.h"
#include "game/sprite.h"
#include "game/hvq.h"
#include "game/board.h"
#include "game/mgmode.h"
#include "game/effect.h"
#include "game/gamework_data.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/mgno.h"

#define SHOW_TIME(minute, second)                                      \
    sprintf(text[i * 3], "\x05%d\x05", value = record / (minute));     \
    HuWinInsertMesSet(window, (u32)text[i * 3], 0);                  \
    rest = record - value * (minute);                                  \
    sprintf(text[i * 3 + 1], "\x05%02d\x05", value = rest / (second)); \
    HuWinInsertMesSet(window, (u32)text[i * 3 + 1], 1);              \
    rest -= value * (second);                                          \
    value = rest * (1.0f / (second)) * 100.0f;                         \
    sprintf(text[i * 3 + 2], "\x05%02d\x05", value);                   \
    HuWinInsertMesSet(window, (u32)text[i * 3 + 2], 2)

typedef struct SharksPathPoint {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 dist;
} SharksPathPoint;

typedef struct PathPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} PathPoint;

typedef struct PlayerCursor {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 port;
    /* 0x02 */ u8 count;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 state;
    /* 0x08 */ s16 next;
    /* 0x0A */ s16 current;
    /* 0x0C */ PathPoint *points;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
} PlayerCursor;

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
    /* 0x04 */ char unk_04[0x28];
} FrameWork;

typedef struct CameraPose {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
} CameraPose;

typedef struct FloatWork {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 subModel;
    /* 0x04 */ s16 baseModel;
    /* 0x06 */ s16 shadow;
    /* 0x08 */ f32 shadowScale;
    /* 0x0C */ f32 angle;
} FloatWork;

typedef struct CameraKey {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ Vec center;
    /* 0x10 */ Vec rot;
    /* 0x1C */ Vec pos;
    /* 0x28 */ f32 dist;
} CameraKey;

extern s16 mgLand_MesWin; // window of the messages
extern s16 mgLand_CursorSpr; // the cursor
extern s16 mgLand_ExitMode; // how the screen is left
extern s16 mgLand_NextOvl; // overlay that comes next
extern s16 mgLand_NextEvent; // event of the next overlay
extern PlayerCursor *mgLand_PlayerCursors[5]; // cursors of the players
extern s8 mgLand_PlaceStat[]; // -1 when a place can be chosen, else it is closed or has a cursor
extern u16 mgLand_ExitF; // the screen ends
extern s16 mgLand_ExitReadyF; // can the screen be left
extern s16 mgLand_ControlPort; // controller that chooses
extern s16 mgLand_GameTenF; // ten or more minigames are bought
extern s16 mgLand_StadiumModel; // the Mini-Game Stadium, the same as mgLand_Models[6]
extern s16 mgLand_CursorPlaceBuf[][2]; // places of the cursor
extern Vec mgLand_HookPos; // place of a part of a model on the screen
extern s16 mgLand_MesWinCloseF; // the window is closed for good
extern s16 mgLand_MesWinF; // does the window of the messages exist
extern s16 mgLand_GameBoughtCount; // bought minigames
extern s16 mgLand_GameAnyF; // at least one minigame is bought
extern s16 mgLand_GameAllF; // all minigames of the first three types are bought
extern s16 mgLand_IslandF; // is the island shown and not the shop
extern f32 mgLand_CameraFov; // field of view
extern f32 mgLand_CameraNear; // nearest distance that is drawn
extern f32 mgLand_CameraFar; // farthest distance that is drawn
extern s16 mgLand_TypeBoughtCount[]; // bought minigames of each type
extern s16 mgLand_TypeTotal[]; // all minigames of each type
extern s16 mgLand_Models[]; // models of the screen
extern s32 mgLand_ParkMes; // message of the Mini-Game Park, depends on the bought minigames
extern s16 mgLand_CoasterModel; // the Mini-Game Coaster, the same as mgLand_Models[8]
extern s16 mgLand_SharkCount; // number for the next shark
extern s16 mgLand_SharkModel; // model of the shark
extern SharksPathPoint *mgLand_SharkPathTbl[]; // ways of the shark
extern CameraPose mgLand_ViewTbl[]; // places of the camera
extern CameraPose *mgLand_ViewWork; // places of the camera in use
extern FloatWork mgLand_SeaWork[]; // the floating islands of the places
extern ModelPose mgLand_ModelTbl[]; // models of the island
extern s32 mgLand_RecordTimeTbl[]; // minigame of each line
extern s16 mgLand_PlaceShadowF; // mark the place that is chosen
extern s16 mgLand_SeaFloatF; // do the things on the water move
extern s16 mgLand_PlayerCursorCount; // number for the next cursor
extern s16 mgLand_PlaceNo; // place that is chosen
extern Vec mgLand_CameraRot; // direction of the camera
extern CameraKey mgLand_ShopInPath[]; // way of the camera into the shop
extern CameraKey mgLand_ShopOutPath[]; // way of the camera back
extern CameraKey mgLand_ParkInPath[]; // way of the camera to the Mini-Game Park
extern CameraKey mgLand_StadiumInPath[]; // way of the camera to the Mini-Game Stadium
extern CameraKey mgLand_CoasterInPath[]; // way of the camera to the Mini-Game Coaster
extern s32 mgLand_PlaceMesTbl[]; // messages of the places
extern Process *mgLand_PlayerProcs[]; // tasks of the cursors and models of the players
extern s16 mgLand_CursorDispF; // is the cursor shown

void mgLand_PathMove(SharksPathPoint *path, s16 model, f32 total);
void mgLand_HookScreenPosGet(s16 model, Vec *out, f32 (*mtx)[4]);
void mgLand_BoughtCountSet(void);
void mgLand_ExitWait(omObjData *);
f32 mgLand_PathTimesSet(SharksPathPoint *path, f32 speed);
void mgLand_MesSet(s32 mes);
s32 mgLand_MesWait(void);
void mgLand_MesInsert(u32 message, s16 index);
void mgLand_PlacesClear(void);
void mgLand_Main(void);
void mgLand_CameraProc(void);
void mgLand_CharacterMain(void);
void mgLand_ExitCheck(omObjData *obj);
void mgLand_ScreenToWorld(s16 index, f32 depth, Vec2f *screen, Vec *out);
s16 mgLand_RecordTime(void);
s16 mgLand_RecordDriversEd(void);
s16 mgLand_PageWinCreate(s16 x, s16 y);
s16 mgLand_BackWinCreate(s16 x, s16 y);
s16 mgLand_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY);
void mgLand_GamesCheck(void);
void mgLand_ModelListCreate(ModelPose *models);
void mgLand_ModelSceneShow(ModelPose *models, s16 scene);
void mgLand_SeaProc(void);
void mgLand_SharkProc(void);
void mgLand_CameraSet(s16 index);
void mgLand_CursorProc(void);
void mgLand_CursorTableSet(s16 (*points)[2]);
void mgLand_PlayerCursorProc(void);
void mgLand_MesWinCreate(void);
void mgLand_DecorSet(void);
void mgLand_FogOutCallback(FrameWork *work);
void mgLand_FogInCallback(FrameWork *work);
void mgLand_ShopInCallback(s16 count, s16 state, s16 frame);
void mgLand_ShopOutCallback(s16 count, s16 state, s16 frame);
void mgLand_PlaceInCallback(s16 count, s16 state, s16 frame);
void mgLand_PlacesSet(void);
void mgLand_CoinBoxShow(void);
void mgLand_RecordExec(void);
void mgLand_PlaceFloatReset(s16 index);
void mgLand_MesWinShow(void);
void mgLand_MesWinHide(void);
void mgLand_MesClear(void);
void mgLand_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void mgLand_CameraPathExec(CameraKey *keys, f32 speed, void (*callback)(s16 count, s16 index, s16 frame));
void mgLand_CursorJump(s16 index);
void mgLand_CursorSpeedSet(s16 time);
void mgLand_CursorPlaceSet(s16 point);
void mgLand_ShopMain(void);

// Overlay entry: creates the tasks of this visit.
void mgLand_OvlEntry(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omSysObjInit();
    omAddObj(10000, 0, 0, -1, mgLand_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 100, 100, 100);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    mgLand_CameraFar = 8000.0f;
    switch (omovlevtno) {
        case 0:
        case 2:
        case 4:
            _ClearFlag(FLAG_MG_FREE);
            if (omovlevtno == 2 || omovlevtno == 4) {
                SLSaveSettings();
            }
            mgLand_CameraFov = 17.0f;
            mgLand_CameraNear = 500.0f;
            if (omovlevtno != 2) {
                PlayMusic(50);
            }
            omAddPrcObj(mgLand_Main, 0x3F00, 0x1800, 0);
            break;
        case 1:
            _ClearFlag(FLAG_MG_FREE);
            mgLand_CameraFov = 49.0f;
            mgLand_CameraNear = 80.0f;
            PlayMusic(7);
            omAddPrcObj(mgLand_CharacterMain, 0x3F00, 0x1800, 0);
            break;
    }
    Hu3DCamSetPerspective(0, mgLand_CameraFov, mgLand_CameraNear, mgLand_CameraFar);
    omPrcSetStatBit(omAddPrcObj(mgLand_CameraProc, 0x1100, 0x800, 0), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    InitFadeIn(0, 16);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(255, 255, 255);
    Hu3DFogSet(990, 1000, 255, 255, 255);
    mgLand_ViewWork = mgLand_ViewTbl;
    _ClearFlag(FLAG_COASTER);
    _ClearFlag(FLAG_COASTER_LAST_GAME);
    mgLand_ControlPort = HuBootPadNo;
    mgLand_ExitMode = 0;
    mgLand_NextOvl = OVL_DEBUG_MENU;
    mgLand_NextEvent = 0;
    mgVariantSelNo = -1;
}

// Finds out which places are open.
void mgLand_GamesCheck(void) {
    mgLand_BoughtCountSet();
    if (mgLand_GameBoughtCount != 0) {
        mgLand_GameAnyF = 1;
    } else {
        mgLand_GameAnyF = 0;
    }
    if (mgLand_GameBoughtCount < 10) {
        mgLand_GameTenF = 0;
    } else {
        mgLand_GameTenF = 1;
    }
    if (mgLand_TypeBoughtCount[0] == mgLand_TypeTotal[0] && mgLand_TypeBoughtCount[1] == mgLand_TypeTotal[1] && mgLand_TypeBoughtCount[2] == mgLand_TypeTotal[2]) {
        mgLand_GameAllF = 1;
    } else {
        mgLand_GameAllF = 0;
    }
    mgLand_IslandF = 1;
}

// Runs the menu of the land.
void mgLand_Main(void) {
    s16 i;
    s16 count;
    s16 total;
    s16 choice;
    s16 shown;

    mgLand_GamesCheck();
    mgLand_ModelListCreate(mgLand_ModelTbl);
    Hu3DModelVtxBufferCopy(mgLand_Models[0]);
    Hu3DModelVtxBufferCopy(mgLand_Models[25]);
    Hu3DModelVtxBufferCopy(mgLand_Models[27]);
    HmfModelObjAttrSet(mgLand_Models[11], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(mgLand_Models[11]);
    Hu3DModelDynamicFree(mgLand_Models[11]);
    HuMtxScaleF(HmfModelData[mgLand_Models[11]].mtx, 1.0f, 0.9f, 1.0f);
    Hu3DModelVtxBufferCopy(mgLand_Models[11]);
    HmfModelObjAttrSet(mgLand_Models[12], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(mgLand_Models[12]);
    Hu3DModelDynamicFree(mgLand_Models[12]);
    omAddPrcObj(mgLand_SeaProc, 0x3F00, 0x800, 0);
    for (i = 0; i < 2; i++) {
        omAddPrcObj(mgLand_SharkProc, 0x3F00, 0x2000, 0);
        omAddPrcObj(mgLand_SharkProc, 0x3F00, 0x2000, 0);
        omAddPrcObj(mgLand_SharkProc, 0x3F00, 0x2000, 0);
        omAddPrcObj(mgLand_SharkProc, 0x3F00, 0x2000, 0);
    }
    mgLand_CameraSet(1);
    omAddPrcObj(mgLand_CursorProc, 0x3F00, 0x800, 0);
    mgLand_CursorTableSet(mgLand_CursorPlaceBuf);
    mgLand_PlayerCursorCount = 0;
    for (i = 0; i < 5; i++) {
        mgLand_PlayerProcs[i] = omAddPrcObj(mgLand_PlayerCursorProc, 0x3F00, 0x800, 0);
    }
    omAddPrcObj(mgLand_MesWinCreate, 0x3F00, 0x800, 0);
    mgLand_PlaceNo = 0;
    if (omovlevtno != 2) {
        mgLand_ModelSceneShow(mgLand_ModelTbl, 0);
        mgLand_DecorSet();
        mgLand_SeaFloatF = 1;
        if (omovlevtno != 4) {
            mgLand_CameraMoveExec(0, 20, 1, mgLand_FogOutCallback);
        } else {
            mgLand_CameraSet(0);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
        }
        mgLand_MesWinShow();
        mgLand_MesSet(_CheckFlag(FLAG_MG_LAND_SEEN) == 0 ? 0x389 : 0x38A);
        mgLand_MesWait();
        mgLand_PlacesSet();
        mgLand_CursorSpeedSet(5);
        mgLand_CursorJump(0);
        mgLand_CursorDispF = 1;
        mgLand_PlaceShadowF = 1;
        mgLand_MesSet(mgLand_PlaceMesTbl[0]);
        mgLand_MesWait();
        HuPrcSleep(5);
        _SetFlag(FLAG_MG_LAND_SEEN);
    } else {
        mgLand_CameraSet(4);
        mgLand_ModelSceneShow(mgLand_ModelTbl, 1);
        mgLand_ShopMain();
        mgLand_SeaFloatF = 1;
        mgLand_CameraPathExec(mgLand_ShopOutPath, 100.0f, mgLand_ShopOutCallback);
        mgLand_PlacesSet();
        mgLand_CursorJump(0);
        mgLand_CursorSpeedSet(5);
        mgLand_CursorDispF = 1;
        mgLand_MesWinShow();
        mgLand_MesSet(mgLand_PlaceMesTbl[0]);
        mgLand_MesWait();
        mgLand_PlaceShadowF = 1;
    }
    mgLand_PlacesSet();
    mgLand_BoughtCountSet();
    total = mgLand_GameBoughtCount;
    while (TRUE) {
        if (ABS(HuPadStkX[mgLand_ControlPort]) > 30 || ABS(HuPadStkY[mgLand_ControlPort]) > 30) {
            i = mgLand_PlaceNextGet(mgLand_PlaceNo, 6, -HuPadStkX[mgLand_ControlPort], HuPadStkY[mgLand_ControlPort]);
            if (i != -1) {
                HuAudFXPlay(1);
                mgLand_CursorPlaceSet(i);
                HuPrcSleep(6);
                mgLand_PlaceNo = i;
                mgLand_PlaceFloatReset(i);
                mgLand_MesSet(mgLand_PlaceMesTbl[mgLand_PlaceNo]);
                mgLand_MesWait();
            }
        }
        if (HuPadBtnDown[mgLand_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            mgLand_PlaceShadowF = 0;
            choice = mgLand_PlaceNo;
            switch (choice) {
                case 0:
                    mgLand_CursorDispF = 0;
                    mgLand_MesWinHide();
                    mgLand_CameraPathExec(mgLand_ShopInPath, 100.0f, mgLand_ShopInCallback);
                    HuAudSeqFadeOut(30);
                    mgLand_SeaFloatF = 0;
                    do {
                        HuAudStateRefresh();
                    } while (HuAudStat & HUAUD_STAT_FADEOUT);
                    mgLand_IslandF = 0;
                    mgLand_ShopMain();
                    mgLand_IslandF = 1;
                    mgLand_SeaFloatF = 1;
                    mgLand_BoughtCountSet();
                    if (mgLand_GameBoughtCount != 0) {
                        mgLand_GameAnyF = 1;
                    } else {
                        mgLand_GameAnyF = 0;
                    }
                    if (mgLand_TypeBoughtCount[0] == mgLand_TypeTotal[0] && mgLand_TypeBoughtCount[1] == mgLand_TypeTotal[1] && mgLand_TypeBoughtCount[2] == mgLand_TypeTotal[2]) {
                        mgLand_GameAllF = 1;
                    } else {
                        mgLand_GameAllF = 0;
                    }
                    if (total < mgLand_GameBoughtCount) {
                        if (total < 10 && mgLand_GameBoughtCount >= 10) {
                            mgLand_GameTenF = 1;
                        }
                    }
                    mgLand_DecorSet();
                    mgLand_CameraPathExec(mgLand_ShopOutPath, 100.0f, mgLand_ShopOutCallback);
                    break;
                case 1:
                    if (mgLand_GameAnyF == 0) {
                        mgLand_MesSet(0x398);
                        mgLand_MesWait();
                        mgLand_MesSet(mgLand_PlaceMesTbl[mgLand_PlaceNo]);
                        mgLand_MesWait();
                        break;
                    }
                    mgLand_CursorDispF = 0;
                    mgLand_MesWinHide();
                    mgLand_CameraPathExec(mgLand_ParkInPath, 100.0f, mgLand_PlaceInCallback);
                    mgLand_ExitReadyF = 1;
                    mgLand_ExitF = 1;
                    mgmodeType = -1;
                    _SetFlag(FLAG_MG_FREE);
                    mgLand_ExitMode = 2;
                    mgLand_NextOvl = OVL_MINIGAME_SETUP;
                    mgLand_NextEvent = 1;
                    omOvlHisChg(0, OVL_MINIGAME_LAND, 4, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
                    while (TRUE) {
                        HuPrcVSleep();
                    }
                case 2:
                    mgLand_CursorDispF = 0;
                    mgLand_MesWinHide();
                    mgLand_CameraPathExec(mgLand_StadiumInPath, 100.0f, mgLand_PlaceInCallback);
                    _ClearFlag(FLAG_MG_FREE);
                    mgLand_ExitReadyF = 1;
                    mgLand_ExitF = 1;
                    mgmodeType = -1;
                    mgLand_ExitMode = 2;
                    mgLand_NextOvl = OVL_MINIGAME_SETUP;
                    mgLand_NextEvent = 2;
                    omOvlHisChg(0, OVL_MINIGAME_LAND, 4, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
                    while (TRUE) {
                        HuPrcVSleep();
                    }
                case 3:
                    mgLand_CursorDispF = 0;
                    _SetFlag(FLAG_MG_FREE);
                    mgLand_MesWinHide();
                    mgLand_CameraPathExec(mgLand_CoasterInPath, 100.0f, mgLand_PlaceInCallback);
                    mgLand_ExitReadyF = 1;
                    mgLand_ExitF = 1;
                    mgLand_ExitMode = 2;
                    mgLand_NextOvl = OVL_MINIGAME_SETUP;
                    mgLand_NextEvent = 3;
                    omOvlHisChg(0, OVL_MINIGAME_LAND, 4, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
                    while (TRUE) {
                        HuPrcVSleep();
                    }
                case 4:
                    mgLand_CoinBoxShow();
                    break;
                case 5:
                    mgLand_CursorDispF = 0;
                    mgLand_MesWinHide();
                    mgLand_RecordExec();
                    break;
            }
            mgLand_PlacesSet();
            mgLand_CursorJump(choice);
            mgLand_PlaceNo = choice;
            mgLand_MesClear();
            mgLand_MesWinShow();
            shown = FALSE;
            if (total < mgLand_GameBoughtCount) {
                for (i = 0, count = 0; i < 72; i++) {
                    if (mgInfoTbl[i].type == MG_TYPE_BOARD_DUEL && GWMgUnlockCheck(i) != 0) {
                        count++;
                    }
                }
                if (total < 10 && mgLand_GameBoughtCount >= 10) {
                    mgLand_MesSet(0x38B);
                    mgLand_MesWait();
                    mgLand_MesSet(0x38C);
                    shown = TRUE;
                    mgLand_MesWait();
                } else if ((total < 20 && mgLand_GameBoughtCount >= 20) || (total < 30 && mgLand_GameBoughtCount >= 30 && count != 0)) {
                    mgLand_MesSet(0x38B);
                    mgLand_MesWait();
                    mgLand_MesSet(0x38D);
                    shown = TRUE;
                    mgLand_MesWait();
                }
                if (total < 42 && mgLand_GameBoughtCount >= 42) {
                    if (!shown) {
                        mgLand_MesSet(0x38B);
                        mgLand_MesWait();
                    }
                    mgLand_MesSet(0x38E);
                    mgLand_MesWait();
                }
            }
            mgLand_MesSet(mgLand_PlaceMesTbl[mgLand_PlaceNo]);
            mgLand_MesWait();
            mgLand_CursorDispF = 1;
            mgLand_PlaceShadowF = 1;
            HuPrcSleep(5);
            total = mgLand_GameBoughtCount;
        }
        if (HuPadBtnDown[mgLand_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            mgLand_CursorDispF = 0;
            mgLand_MesSet(0x38F);
            if (mgLand_MesWait() != 0) {
                HuPrcSleep(3);
                mgLand_CursorDispF = 1;
                HuPrcSleep(5);
                mgLand_MesSet(mgLand_PlaceMesTbl[mgLand_PlaceNo]);
                mgLand_MesWait();
            } else {
                mgLand_MesSet(0x390);
                mgLand_MesWait();
                mgLand_PlaceShadowF = 0;
                HuPrcSleep(10);
                mgLand_MesWinHide();
                Hu3DBGColorSet(255, 255, 255);
                HuAudSeqFadeOut(30);
                mgLand_CameraMoveExec(1, 20, 1, mgLand_FogInCallback);
                mgLand_ExitMode = 0;
                omOvlHisChg(1, OVL_MODE_SELECT, 1, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_5);
                WipeColorSet(255, 255, 255);
                mgLand_ExitReadyF = 1;
                mgLand_ExitF = 1;
                _ClearFlag(FLAG_MG_FREE);
                while (TRUE) {
                    HuPrcVSleep();
                }
            }
        }
        HuPrcVSleep();
    }
}

// Hides what is not open yet.
void mgLand_DecorSet(void) {
    if (mgLand_GameTenF == 0) {
        Hu3DModelAttrChange(mgLand_StadiumModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (mgLand_GameAnyF == 0) {
        mgLand_ParkMes = 0x393;
    } else {
        mgLand_ParkMes = 0x394;
    }
    if (mgLand_GameAllF == 0) {
        Hu3DModelAttrChange(mgLand_CoasterModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0) {
        HuMtxScaleF(((HmfNodeData *)Hu3DModelObjGroupGet(mgLand_Models[4], "item"))->mtx, 0.0f, 0.0f, 0.0f);
        HuMtxScaleF(((HmfNodeData *)Hu3DModelObjGroupGet(mgLand_Models[4], "bmerge3"))->mtx, 0.0f, 0.0f, 0.0f);
    }
    if (_CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
        HuMtxScaleF(((HmfNodeData *)Hu3DModelObjGroupGet(mgLand_Models[4], "battle"))->mtx, 0.0f, 0.0f, 0.0f);
        HuMtxScaleF(((HmfNodeData *)Hu3DModelObjGroupGet(mgLand_Models[4], "bmerge4"))->mtx, 0.0f, 0.0f, 0.0f);
    }
}

// The fog moves away during a camera move.
void mgLand_FogOutCallback(FrameWork *work) {
    s16 depth = (f32)work->frame / work->count * 700.0f + 290.0f;

    Hu3DFogSet(depth, 1000, 255, 255, 255);
}

// The fog comes closer during a camera move.
void mgLand_FogInCallback(FrameWork *work) {
    s16 depth = 990.0f - (f32)work->frame / work->count * 990.0f;

    Hu3DFogSet(depth, 1000, 255, 255, 255);
}

// Way into the shop: fades out and hides the Mini-Game Stadium.
void mgLand_ShopInCallback(s16 count, s16 state, s16 frame) {
    if (count - frame == 5) {
        InitFadeOut(0, 5);
    }
    if (state == 3) {
        Hu3DModelAttrChange(mgLand_StadiumModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Way back from the shop: shows the Mini-Game Stadium again.
void mgLand_ShopOutCallback(s16 count, s16 state, s16 frame) {
    if (state == 2 && mgLand_GameTenF != 0) {
        Hu3DModelAttrChange(mgLand_StadiumModel, HU3D_ATTR_DISPOFF, 0);
    }
}

// Way to another place: fades out and narrows the field of view.
void mgLand_PlaceInCallback(s16 count, s16 state, s16 frame) {
    s16 step;

    if (count - frame == 5) {
        InitFadeOut(0, 5);
        HuAudSeqFadeOut(30);
    }
    if (count - frame < 10) {
        step = frame + 10;
        step -= count;
        mgLand_CameraFov = step * -0.7f + 17.0f;
        Hu3DCamSetPerspective(0, mgLand_CameraFov, mgLand_CameraNear, mgLand_CameraFar);
    }
}

// Places for the cursor from six models.
void mgLand_PlacesSet(void) {
    s16 models[6] = { 2, 4, 6, 8, 9, 10 };
    Vec offsets[6] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 51.375f, 152.5f }, { 0.0f, 51.375f, 148.25f }, { 0.0f, 51.375f, 73.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    Vec pos;
    Vec2f screen;
    s16 i;

    mgLand_PlacesClear();
    for (i = 0; i < 6; i++) {
        Hu3DModelPosGet(mgLand_Models[models[i]], &pos);
        pos.x += offsets[i].x;
        pos.y += offsets[i].y;
        pos.z += offsets[i].z;
        Hu3DCam3DToScreen(0, &pos, &screen);
        mgLand_CursorPlaceBuf[i][0] = screen.x;
        mgLand_CursorPlaceBuf[i][1] = screen.y;
    }
    if (mgLand_GameTenF == 0) {
        mgLand_PlaceStat[2] = 0;
    }
    if (mgLand_GameAllF == 0) {
        mgLand_PlaceStat[3] = 0;
    }
}

// Message with the number of coins in the Coin Box.
void mgLand_CoinBoxShow(void) {
    s8 text[8];
    s16 i;
    s32 total = GwCommon.totalCoins;

    if (total == 0) {
        mgLand_MesSet(0x39F);
    } else if (total == 7) {
        mgLand_MesSet(0x39A);
    } else if (total == 77) {
        mgLand_MesSet(0x39B);
    } else if (total == 777) {
        mgLand_MesSet(0x39C);
    } else if (total == 7777) {
        mgLand_MesSet(0x39D);
    } else if (total == 77777) {
        mgLand_MesSet(0x39E);
    } else if (total == 99999) {
        mgLand_MesSet(0x3A0);
    } else {
        sprintf((char *)text, "%5d", total);
        for (i = 0; i < 4; i++) {
            if (text[i] != ' ') {
                break;
            }
        }
        mgLand_MesInsert((u32)&text[i], 0);
        mgLand_MesSet(0x399);
    }
    mgLand_MesWait();
    mgLand_MesSet(0x392);
    mgLand_MesWait();
}

// The Records Bottle: opens the note in it and shows the two pages of records.
void mgLand_RecordExec(void) {
    Vec2f screen;
    Vec target;
    Vec pos;
    Vec start;
    Vec startRot;
    Vec targetRot;
    s16 model;
    s16 other;
    s16 i;
    f32 rate;

    model = mgLand_Models[11];
    other = mgLand_Models[12];
    mgLand_SeaWork[5].subModel = -1;
    screen.x = 160.0f;
    screen.y = 120.0f;
    mgLand_ScreenToWorld(0, 260.0f, &screen, &target);
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    for (i = 0; i < 11; i++) {
        rate = sindf(i * 9.0f) * 70.0f;
        pos.y = start.y + rate;
        HmfModelData[model].pos.y = pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    start.y = HmfModelData[model].pos.y;
    startRot = mgLand_ModelTbl[11].rot;
    if (mgLand_CameraRot.x > 180.0f) {
        targetRot.x = mgLand_CameraRot.x - 360.0f;
    } else {
        targetRot.x = mgLand_CameraRot.x;
    }
    if (mgLand_CameraRot.y > 180.0f) {
        targetRot.y = mgLand_CameraRot.y - 360.0f;
    } else {
        targetRot.y = mgLand_CameraRot.y;
    }
    if (mgLand_CameraRot.z > 180.0f) {
        targetRot.z = mgLand_CameraRot.z - 360.0f;
    } else {
        targetRot.z = mgLand_CameraRot.z;
    }
    HuAudFXPlay(0x9F);
    for (i = 0; i < 11; i++) {
        Hu3DModelVtxBlend(model, other, 1.0f - i * 0.1f);
        rate = i * 0.1f;
        pos.x = (target.x - start.x) * rate + start.x;
        pos.y = (target.y - start.y) * rate + start.y;
        pos.z = (target.z - start.z) * rate + start.z;
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        pos.x = (targetRot.x - startRot.x) * rate + startRot.x;
        pos.y = (targetRot.y - startRot.y) * rate + startRot.y;
        pos.z = (targetRot.z - startRot.z) * rate + startRot.z;
        Hu3DModelRotSet(model, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelVtxBlend(model, other, 0.0f);
        HuPrcVSleep();
    }
    while (TRUE) {
        if (mgLand_RecordTime() & B_BUTTON) {
            break;
        }
        HuPrcSleep(5);
        if (mgLand_RecordDriversEd() & B_BUTTON) {
            break;
        }
        HuPrcSleep(5);
    }
    HuPrcSleep(5);
    HuAudFXPlay(0x12B);
    for (i = 0; i < 11; i++) {
        Hu3DModelVtxBlend(model, other, i * 0.1f);
        rate = 1.0f - i * 0.1f;
        pos.x = (target.x - start.x) * rate + start.x;
        pos.y = (target.y - start.y) * rate + start.y;
        pos.z = (target.z - start.z) * rate + start.z;
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        pos.x = (targetRot.x - startRot.x) * rate + startRot.x;
        pos.y = (targetRot.y - startRot.y) * rate + startRot.y;
        pos.z = (targetRot.z - startRot.z) * rate + startRot.z;
        Hu3DModelRotSet(model, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelVtxBlend(model, other, 1.0f);
        HuPrcVSleep();
    }
    for (i = 0; i < 11; i++) {
        rate = sindf(i * 9.0f) * 70.0f;
        pos.y = start.y - rate;
        HmfModelData[model].pos.y = pos.y;
        HuPrcVSleep();
    }
    mgLand_SeaWork[5].subModel = 11;
}

// Page: records of the minigames.
s16 mgLand_RecordTime(void) {
    s16 windows[7];
    char text[21][32];
    s16 anim;
    s16 sprite;
    s16 window;
    s16 pageWindow;
    s16 guideWindow;
    s16 record;
    s16 value;
    s16 rest;
    s16 mask;
    s16 i;
    s16 j;
    u16 buttons;
    f32 alpha;

    anim = espFileLoad(0x90052);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(sprite, 160, 38);
    espTPLvlSet(sprite, 0);
    for (i = 0; i < 7; i++) {
        windows[i] = window = HuWinCreate(54, i * 17 + 58, 260, 22, 0, WIN_CREATE_NO_BG);
        HuWinPriSet(window, 5);
        HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalSet(window, 4, 0, 160, 0);
        HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
        if (GWMgUnlockCheck(mgLand_RecordTimeTbl[i]) == 0) {
            HuWinMesSet(window, 0x3A2, -1, -1);
        } else {
            switch (i) {
                case 0:
                    record = GWMgRecordGet(1);
                    SHOW_TIME(3600, 60);
                    break;
                case 1:
                    record = GWMgRecordGet(2);
                    SHOW_TIME(3600, 60);
                    break;
                case 2:
                    record = GWMgRecordGet(3);
                    SHOW_TIME(3600, 60);
                    break;
                case 3:
                    record = GWMgRecordGet(4);
                    if (record == 0) {
                        record = 0x1400;
                    }
                    value = record >> 8;
                    sprintf(text[i * 3], "\x05%d\x05", value);
                    HuWinInsertMesSet(window, (u32)text[i * 3], 0);
                    value = record & 0xFF;
                    sprintf(text[i * 3 + 1], "\x05%02d\x05", value);
                    HuWinInsertMesSet(window, (u32)text[i * 3 + 1], 1);
                    break;
                case 4:
                    record = GWMgRecordGet(5);
                    SHOW_TIME(1800, 30);
                    break;
                case 5:
                    record = GWMgRecordGet(6);
                    SHOW_TIME(1800, 30);
                    break;
                case 6:
                    record = GWMgRecordGet(7);
                    SHOW_TIME(1800, 30);
                    break;
            }
            HuWinMesSet(window, i + 0x3A3, -1, -1);
        }
    }
    pageWindow = mgLand_PageWinCreate(60, 184);
    guideWindow = mgLand_BackWinCreate(60, 196);
    HuPrcVSleep();
    if (GWMgPlayedCheck(MG_DRIVERS_ED) != 0) {
        HuWinDispOn(pageWindow);
    }
    HuWinDispOn(guideWindow);
    for (i = 0; i < 6; i++) {
        alpha = i * 51.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 7; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        if (GWMgPlayedCheck(MG_DRIVERS_ED) != 0) {
            HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        }
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    mask = (GWMgPlayedCheck(MG_DRIVERS_ED) != 0) ? (A_BUTTON | B_BUTTON) : B_BUTTON;
    while (TRUE) {
        buttons = HuPadBtnDown[mgLand_ControlPort];
        if (buttons & mask) {
            if (buttons == A_BUTTON) {
                HuAudFXPlay(1);
            } else {
                HuAudFXPlay(4);
            }
            break;
        }
        HuPrcVSleep();
    }
    for (i = 1; i < 6; i++) {
        alpha = i * -50.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 7; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        if (GWMgPlayedCheck(MG_DRIVERS_ED) != 0) {
            HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        }
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    for (i = 0; i < 7; i++) {
        HuWinKill(windows[i]);
    }
    HuWinKill(pageWindow);
    HuWinKill(guideWindow);
    return buttons;
}

// Page: records of the five courses of Driver's Ed.
s16 mgLand_RecordDriversEd(void) {
    s16 windows[5];
    char text[15][32];
    s16 anim;
    s16 sprite;
    s16 window;
    s16 pageWindow;
    s16 guideWindow;
    s16 record;
    s16 value;
    s16 i;
    s16 j;
    u16 buttons;
    f32 alpha;

    anim = espFileLoad(0x90053);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(sprite, 160, 38);
    espTPLvlSet(sprite, 0);
    for (i = 0; i < 5; i++) {
        windows[i] = window = HuWinCreate(35, i * 20 + 58, 250, 22, 0, WIN_CREATE_NO_BG);
        HuWinPriSet(window, 5);
        HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalSet(window, 4, 0, 160, 0);
        HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
        record = GWMgRecordGet(i + 8);
        value = record == 0;
        sprintf(text[i * 3], "\x05%d\x05", value);
        HuWinInsertMesSet(window, (u32)text[i * 3], 0);
        value = (record >> 12) * 10 + ((record & 0xF00) >> 8);
        sprintf(text[i * 3 + 1], "\x05%02d\x05", value);
        HuWinInsertMesSet(window, (u32)text[i * 3 + 1], 1);
        value = ((record & 0xF0) >> 4) * 10 + (record & 0xF);
        sprintf(text[i * 3 + 2], "\x05%02d\x05", value);
        HuWinInsertMesSet(window, (u32)text[i * 3 + 2], 2);
        HuWinMesSet(window, i + 0x3AA, -1, -1);
    }
    pageWindow = mgLand_PageWinCreate(60, 184);
    guideWindow = mgLand_BackWinCreate(60, 196);
    HuPrcVSleep();
    HuWinDispOn(pageWindow);
    HuWinDispOn(guideWindow);
    for (i = 0; i < 6; i++) {
        alpha = i * 51.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 5; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    while (TRUE) {
        buttons = HuPadBtnDown[mgLand_ControlPort];
        if (buttons & (A_BUTTON | B_BUTTON)) {
            if (buttons == A_BUTTON) {
                HuAudFXPlay(1);
            } else {
                HuAudFXPlay(4);
            }
            break;
        }
        HuPrcVSleep();
    }
    for (i = 1; i < 6; i++) {
        alpha = i * -50.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 5; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    for (i = 0; i < 5; i++) {
        HuWinKill(windows[i]);
    }
    HuWinKill(pageWindow);
    HuWinKill(guideWindow);
    return buttons;
}

// Creates the line that tells how to turn the page.
s16 mgLand_PageWinCreate(s16 x, s16 y) {
    s16 window;

    window = HuWinCreate(x, y, 200, 32, 0, WIN_CREATE_NO_BG);
    HuWinPriSet(window, 5);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinMesTPLvlSet(window, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinDispOff(window);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
    HuWinMesSet(window, 0x3AF, -2, -1);
    return window;
}

// Creates the line that tells how to go back.
s16 mgLand_BackWinCreate(s16 x, s16 y) {
    s16 window;

    window = HuWinCreate(x, y, 200, 20, 0, WIN_CREATE_NO_BG);
    HuWinPriSet(window, 5);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinDispOff(window);
    HuWinMesTPLvlSet(window, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
    HuWinMesSet(window, 0x535, -2, -1);
    return window;
}

// Moves the water and the floating islands of the places.
void mgLand_SeaProc(void) {
    s16 count;
    s16 i;
    s16 model;
    s16 shadow;
    s16 phase;
    f32 scroll;
    f32 scale;
    f32 y;

    for (count = 0; mgLand_SeaWork[count].model != -1; count++) {
        mgLand_SeaWork[count].angle = rand8();
        if (mgLand_SeaWork[count].shadow != -1) {
            Hu3DModelColorChangeInit(mgLand_Models[mgLand_SeaWork[count].shadow]);
            Hu3DModelDynamicFree(mgLand_Models[mgLand_SeaWork[count].shadow]);
        }
    }
    scroll = 0.0f;
    while (TRUE) {
        Hu3DModelObjTexScrollSet(mgLand_Models[0], 0.0f, -scroll, 32, 32, "sea_un_a", 0);
        Hu3DModelObjTexScrollSet(mgLand_Models[0], 0.0f, -scroll, 32, 32, "sea_un_b", 0);
        Hu3DModelObjTexScrollSet(mgLand_Models[0], 0.0f, -scroll, 32, 32, "sea_ov_a", 0);
        Hu3DModelObjTexScrollSet(mgLand_Models[0], 0.0f, -scroll, 32, 32, "sea_ov_b", 0);
        Hu3DModelObjTexScrollSet(mgLand_Models[25], 0.0f, -scroll, 32, 32, "taki", 0);
        scroll += 0.3f;
        if (scroll > 32.0f) {
            scroll = 0.0f;
        }
        for (i = 0; i < count; i++) {
            model = mgLand_Models[mgLand_SeaWork[i].model];
            if (mgLand_SeaWork[i].shadow != -1) {
                shadow = mgLand_Models[mgLand_SeaWork[i].shadow];
                phase = (s16)((mgLand_SeaWork[i].angle + 90.0f) / 4.0f) % 90;
                if (phase >= 80.0f && (i != mgLand_PlaceNo || mgLand_PlaceShadowF == 0)) {
                    Hu3DModelAttrChange(shadow, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                if (i == mgLand_PlaceNo && mgLand_PlaceShadowF != 0) {
                    Hu3DModelAttrChange(shadow, HU3D_ATTR_DISPOFF, 0);
                }
                scale = mgLand_SeaWork[i].shadowScale + sindf(phase) * 0.3f;
                Hu3DModelPosSet(shadow, HmfModelData[model].pos.x, 50.0f, HmfModelData[model].pos.z);
                Hu3DModelScaleSet(shadow, scale, 1.0f, scale);
                Hu3DModelTPLvlSet(shadow, (90 - phase) * (255.0f / 90.0f));
            }
            if (mgLand_SeaFloatF != 0) {
                y = cosdf(mgLand_SeaWork[i].angle) * 5.0f;
            } else {
                y = 0.0f;
            }
            if (i == mgLand_PlaceNo && mgLand_PlaceShadowF != 0) {
                scale = cosdf(mgLand_SeaWork[i].angle) * 0.05f + 0.5f;
            } else {
                scale = 0.5f;
            }
            mgLand_SeaWork[i].angle += 15.0f;
            if (mgLand_SeaWork[i].angle > 360.0f) {
                mgLand_SeaWork[i].angle -= 360.0f;
            }
            y += mgLand_ModelTbl[mgLand_SeaWork[i].model].pos.y * 5.0f * 0.5f;
            HmfModelData[model].pos.y = y;
            Hu3DModelScaleSet(model, scale, scale, scale);
            if (mgLand_SeaWork[i].subModel != -1) {
                HmfModelData[mgLand_Models[mgLand_SeaWork[i].subModel]].pos.y = y;
                Hu3DModelScaleSet(mgLand_Models[mgLand_SeaWork[i].subModel], scale, scale, scale);
            }
            if (mgLand_SeaWork[i].baseModel != -1) {
                Hu3DModelScaleSet(mgLand_Models[mgLand_SeaWork[i].baseModel], scale, scale, scale);
            }
        }
        HuPrcVSleep();
    }
}

// Lets the island of a place start its movement again.
void mgLand_PlaceFloatReset(s16 index) {
    mgLand_SeaWork[index].angle = 270.0f;
}

// Moves the cursor of a player between the characters.
void mgLand_PlayerCursorProc(void) {
    PlayerCursor *work;
    s16 index;
    s16 sprite;
    s16 shown;
    s16 i;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 rate;

    mgLand_PlayerCursors[mgLand_PlayerCursorCount] = HuMemAllocTag(sizeof(PlayerCursor), OM_OBJ_TAG);
    work = mgLand_PlayerCursors[mgLand_PlayerCursorCount];
    index = mgLand_PlayerCursorCount++;
    work->index = index;
    shown = FALSE;
    work->active = FALSE;
    sprite = InitEspriteSlot(espFileLoad(0x900F9), work->index, 1);
    espPriSet(sprite, 1);
    espPosSet(sprite, 160, 120);
    espDispOff(sprite);
    work->x = 160.0f;
    work->y = 120.0f;
    work->state = 0;
    work->next = 0;
    work->current = 0;
    while (TRUE) {
        HuPrcVSleep();
        espPosSet(sprite, work->x, work->y);
        if (shown && !work->active) {
            work->current = work->next;
            for (i = 0; i < 3; i++) {
                espTPLvlSet(sprite, 255.0f - i * 127.5f);
                HuPrcVSleep();
            }
            espDispOff(sprite);
            shown = FALSE;
        }
        if (work->active) {
            if (!shown && work->active) {
                work->state = 0;
                espDispOn(sprite);
                for (i = 0; i < 5; i++) {
                    espTPLvlSet(sprite, i * 63.75f);
                    HuPrcVSleep();
                }
                shown = TRUE;
                continue;
            }
            if (HuPadBtnDown[work->port] & A_BUTTON) {
                work->state = 1;
                continue;
            }
            if (work->state != 1) {
                if (ABS(HuPadStkX[work->port]) > 30 || ABS(HuPadStkY[work->port]) > 30) {
                    i = mgLand_PlaceNextGet(work->next, work->count, -HuPadStkX[work->port], HuPadStkY[work->port]);
                    if (i != -1) {
                        work->next = i;
                    }
                }
            }
            if (work->current == work->next) {
                continue;
            }
            if (mgLand_PlaceStat[work->current] != 16) {
                mgLand_PlaceStat[work->current] = -1;
            }
            mgLand_PlaceStat[work->next] = index;
            x = work->x;
            y = work->y;
            dx = work->points[work->next].x - x;
            dy = work->points[work->next].y - y;
            for (i = 1; i < 6; i++) {
                rate = sindf(i * 18.0f);
                work->x = x + dx * rate;
                work->y = y + dy * rate;
                espPosSet(sprite, work->x, work->y);
                HuPrcVSleep();
            }
        }
        work->current = work->next;
    }
}

// Switches a cursor on or off.
void mgLand_PlayerCursorActiveSet(s16 slot, s8 active) {
    mgLand_PlayerCursors[slot]->active = active;
}

// Puts a cursor to a place at once.
void mgLand_PlayerCursorPlaceSet(s16 slot, s16 point) {
    PlayerCursor *obj = mgLand_PlayerCursors[slot];

    obj->x = obj->points[point].x;
    obj->y = obj->points[point].y;
    obj->next = obj->current = point;
    mgLand_PlayerCursors[slot]->state = 0;
    mgLand_PlaceStat[point] = slot;
}

// Sends a cursor to a place.
void mgLand_PlayerCursorNextSet(s16 slot, s16 point) {
    mgLand_PlayerCursors[slot]->next = point;
    mgLand_PlaceStat[point] = slot;
}

// State of a cursor.
s16 mgLand_PlayerCursorStateGet(s16 slot) {
    return mgLand_PlayerCursors[slot]->state;
}

// Sets the state of a cursor.
void mgLand_PlayerCursorStateSet(s16 slot, u16 state) {
    mgLand_PlayerCursors[slot]->state = state;
}

// Place a cursor is going to.
s16 mgLand_PlayerCursorNextGet(s16 slot) {
    return mgLand_PlayerCursors[slot]->next;
}

// Sets the list of places for all cursors.
void mgLand_PlayerCursorPlacesSet(PathPoint *points, s8 count) {
    s16 i;

    for (i = 0; i < 5; i++) {
        mgLand_PlayerCursors[i]->points = points;
        mgLand_PlayerCursors[i]->count = count;
    }
}

// Creates the window for messages.
void mgLand_MesWinCreate(void) {
    s16 window;

    window = HuWinStyledCreate(85, 72, 5);
    mgLand_MesWin = window;
    HuWinPadMaskSet(window, 1 << mgLand_ControlPort);
    HuWinAttrChange(mgLand_MesWin, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinStyledTPLvlSet(mgLand_MesWin, 0xC0);
    mgLand_MesWinF = 1;
    while (TRUE) {
        if (mgLand_MesWinCloseF != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuWinStyledClose(mgLand_MesWin, 1);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Shows a message.
void mgLand_MesSet(s32 mes) {
    HuWinMesSet(mgLand_MesWin, mes, -1, -1);
}

// Waits for the answer.
s32 mgLand_MesWait(void) {
    while (HuWinStatGet(mgLand_MesWin) != 0) {
        HuPrcVSleep();
    }
    if (HuWinData[mgLand_MesWin].choiceNum != 0) {
        return HuWinChoiceWait(mgLand_MesWin, 0, 0);
    }
    return 0;
}

// Opens the window.
void mgLand_MesWinShow(void) {
    HuWinStyledOpen(mgLand_MesWin, 1);
}

// Closes the window.
void mgLand_MesWinHide(void) {
    HuWinStyledClose(mgLand_MesWin, 1);
}

// Sets a text to insert into the message.
void mgLand_MesInsert(u32 message, s16 index) {
    HuWinInsertMesSet(mgLand_MesWin, message, 0);
}

// Clears the window.
void mgLand_MesClear(void) {
    HuWinMesClear(mgLand_MesWin);
}

// Places an esprite on a part of a model.
void mgLand_EspHookPosSet(s16 model, u16 sprite, char *node) {
    f32 mtx[4][4];

    Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), node, mtx);
    mgLand_HookScreenPosGet(model, &mgLand_HookPos, mtx);
    espPosSet(sprite, mgLand_HookPos.x, mgLand_HookPos.y);
}

// Places an esprite on a node, found by its matrix.
void mgLand_EspNodePosSet(s16 model, s16 sprite, char *node) {
    if (HmfModelData[model].hmf->nodes != -1) {
        mgLand_HookScreenPosGet(model, &mgLand_HookPos, ((HmfNodeData *)Hu3DModelObjGroupGet(model, node))->mtx);
    } else {
        mgLand_HookScreenPosGet(model, &mgLand_HookPos, (f32 (*)[4])((HmfHierNode *)Hu3DModelObjGroupGet(model, node))->mtx);
    }
    espPosSet(sprite, mgLand_HookPos.x, mgLand_HookPos.y);
}

// Adds a place for the cursor from an esprite.
void mgLand_PlaceSprSet(s16 index, s16 sprite, s16 x, s16 y) {
    mgLand_CursorPlaceBuf[index][0] = espData[sprite].x + x;
    mgLand_CursorPlaceBuf[index][1] = espData[sprite].y + y;
}

// Adds a place for the cursor.
void mgLand_PlacePosSet(s16 index, Vec2f *pos, s16 x, s16 y) {
    mgLand_CursorPlaceBuf[index][0] = x + pos->x;
    mgLand_CursorPlaceBuf[index][1] = y + pos->y;
}

// Allows all places.
void mgLand_PlacesClear(void) {
    s16 i;

    for (i = 0; i < 30; i++) {
        mgLand_PlaceStat[i] = -1;
    }
}

// Next place in the direction of the stick.
s16 mgLand_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY) {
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
        if (i == from || mgLand_PlaceStat[i] != -1) {
            dists[i] = -1.0f;
        } else {
            dx = mgLand_CursorPlaceBuf[from][0] - mgLand_CursorPlaceBuf[i][0];
            dy = mgLand_CursorPlaceBuf[from][1] - mgLand_CursorPlaceBuf[i][1];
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

// Moves a picture with controller 3 and prints its place.
void mgLand_DebugSprMove(void) {
    s16 sprite;
    s16 x;
    s16 y;
    s16 step;

    x = 160;
    y = 120;
    sprite = InitEspriteSlot(espFileLoad(0x900FF), 0, 1);
    espPosSet(sprite, x, y);
    espDispOff(sprite);
    while (TRUE) {
        if (HuPadBtnDown[2] & Z_TRIG) {
            break;
        }
        HuPrcVSleep();
    }
    espDispOn(sprite);
    while (TRUE) {
        step = 1;
        if (HuPadBtn[2] & Z_TRIG) {
            step = 5;
        }
        if (HuPadBtn[2] & L_JPAD) {
            x -= step;
        }
        if (HuPadBtn[2] & R_JPAD) {
            x += step;
        }
        if (HuPadBtn[2] & U_JPAD) {
            y -= step;
        }
        if (HuPadBtn[2] & D_JPAD) {
            y += step;
        }
        if (HuPadBtnDown[2] & A_BUTTON) {
            osSyncPrintf("XY = %d,%d\n", x, y);
        }
        espPosSet(sprite, x, y);
        HuPrcVSleep();
    }
}

// Fades out when the scene ends.
void mgLand_ExitCheck(omObjData *obj) {
    if (mgLand_ExitF != 0 || omSysExitReq != 0) {
        if (mgLand_ExitReadyF == 0) {
            InitFadeOut(0, 8);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
        }
        obj->func = mgLand_ExitWait;
    }
}

// Leaves the overlay or starts the chosen one.
void mgLand_ExitWait(omObjData *obj) {
    s32 stat;

    if (WipeStatGet() == 0) {
        espKill(mgLand_CursorSpr);
        HuWinAllKill();
        stat = 0x100;
        if (mgLand_NextOvl == OVL_MINIGAME_SETUP) {
            stat = 0x1000;
        }
        switch (mgLand_ExitMode) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(mgLand_NextOvl, mgLand_NextEvent, stat | OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                break;
            case 1:
                omOvlGotoEx(mgLand_NextOvl, mgLand_NextEvent, stat | OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_PAUSE);
                break;
        }
    }
}

// Lets a shark swim along its path.
void mgLand_SharkProc(void) {
    s16 model;
    s16 count;
    s16 kind;
    f32 y;

    if (mgLand_SharkCount == 0) {
        mgLand_SharkModel = ModelRead3(0x900B8, 0x299);
        model = mgLand_SharkModel;
    } else {
        model = Hu3DModelLink(mgLand_SharkModel);
    }
    count = mgLand_SharkCount++;
    kind = count % 4;
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(model, 0.3f, 0.3f, 0.3f);
    Hu3DModelPosSet(model, 0.0f, -100.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 90.0f, 0.0f);
    y = mgLand_PathTimesSet(mgLand_SharkPathTbl[kind], 8.0f);
    if (count >= 4) {
        HuPrcSleep(count / 4 * 30);
    }
    while (TRUE) {
        mgLand_PathMove(mgLand_SharkPathTbl[kind], model, y);
        HuPrcVSleep();
    }
}

// Works out the time for each point of a path.
f32 mgLand_PathTimesSet(SharksPathPoint *path, f32 speed) {
    SharksPathPoint *prev = NULL;
    f32 total = 0.0f;
    SharksPathPoint *p;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s16 i;

    for (i = 0, p = path; p->pos.x != 0.0f || p->pos.y != 0.0f || p->pos.z != 0.0f; i++, p = &path[i]) {
        if (i > 0) {
            dx = prev->pos.x - p->pos.x;
            dy = prev->pos.y - p->pos.y;
            dz = prev->pos.z - p->pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (len == 0.0f) {
                len = speed * 10.0f;
            }
            total += len / speed;
            p->dist = total;
        }
        prev = p;
    }
    return total;
}

// Moves a model along a path.
void mgLand_PathMove(SharksPathPoint *path, s16 model, f32 total) {
    f32 values[4];
    f32 times[4];
    Vec pos;
    f32 x;
    f32 z;
    s16 i;
    s16 index;

    total -= 10.0f;
    index = 1;
    for (i = 10; i < total; i++) {
        if (mgLand_IslandF != 0) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (i > path[index + 1].dist) {
            index++;
        }
        Hu3DModelPosGet(model, &pos);
        times[0] = path[index - 1].dist;
        times[1] = path[index].dist;
        times[2] = path[index + 1].dist;
        times[3] = path[index + 2].dist;
        values[0] = path[index - 1].pos.x;
        values[1] = path[index].pos.x;
        values[2] = path[index + 1].pos.x;
        values[3] = path[index + 2].pos.x;
        x = HuCurveInterp(values, times, i);
        values[0] = path[index - 1].pos.z;
        values[1] = path[index].pos.z;
        values[2] = path[index + 1].pos.z;
        values[3] = path[index + 2].pos.z;
        z = HuCurveInterp(values, times, i);
        Hu3DModelPosSet(model, x, path[index].pos.y, z);
        Hu3DModelRotSet(model, 0.0f, atan2df(x - pos.x, z - pos.z), 0.0f);
        HuPrcVSleep();
    }
    index++;
    Hu3DModelPosSet(model, path[index].pos.x, path[index].pos.y, path[index].pos.z);
}
