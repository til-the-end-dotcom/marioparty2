/*
 * Mini-Game Land: the shop where minigames are bought with the coins of the Coin Box (mgLand_ShopMain), and the choice
 * of the character before Driver's Ed (mgLand_CharacterMain). mgLand_ShopCheckAll opens games when enough boards were
 * played.
 */
#include "common.h"
#include "types.h"
#include "game/sprite.h"
#include "game/hvq.h"
#include "game/board.h"
#include "game/mgmode.h"
#include "game/gamework_data.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"
#include "game/mgno.h"

#define PANEL_X(offset) (screen.x + -90.0f + (offset))
#define PANEL_Y(offset) (screen.y + 32.0f + (offset))
#define CURSOR_Y(row) (PANEL_Y(94.0f) + (row) * 14)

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

typedef struct ModelMoveWork {
    /* 0x00 */ s8 index;
    /* 0x04 */ f32 speed;
    /* 0x08 */ Vec target;
    /* 0x14 */ Vec pos;
} ModelMoveWork;

extern u16 mgLand_CoinNumSpr[5]; // digits of the coins
extern s16 mgLand_CoinIconAnim; // picture of the coin
extern u16 mgLand_CoinIconSpr; // the coin
extern s16 mgLand_CoinNumAnim; // picture of the digits
extern s16 mgLand_ControlPort; // controller that chooses
extern s16 mgLand_CharacterPos[][2]; // places of the faces
extern Vec2f mgLand_HookPos; // place of a part of a model on the screen
extern s16 mgLand_GameBoughtCount; // bought minigames
extern s16 mgLand_ShopTypeOrder[]; // type of minigame at each place of the cursor
extern s16 mgLand_TypeBoughtCount[]; // bought minigames of each type
extern s16 mgLand_TypeTotal[]; // all minigames of each type
extern s16 mgLand_PlaceNo; // place that is chosen
extern s16 mgLand_TypeToBuyCount[]; // how many can be bought of each type
extern s16 mgLand_ShopType; // type that was chosen, below 0 to leave
extern CameraPose *mgLand_ViewWork; // places of the camera in use
extern s16 mgLand_PriceTbl[]; // price of each minigame, 0 when it can't be bought
extern s16 mgLand_GameToBuyCount; // unlocked, but not bought
extern s16 mgLand_GameTotal; // all minigames
extern s16 mgLand_GameUnlockCount; // minigames that are unlocked
extern s16 mgLand_TypeBoughtList[][72]; // bought minigames of each type
extern s16 mgLand_TypeToBuyList[][72]; // minigames of each type that can be bought
extern ModelPose mgLand_ModelTbl[]; // models of the island
extern s16 mgLand_ShopTypeAnim; // pictures of the types: fruits
extern s16 mgLand_ShopTypeIconAnim; // pictures of the types: figures
extern s16 mgLand_ShopPlateAnim; // picture of the plate behind the figures
extern s16 mgLand_ShopArrowAnim[2]; // pictures of the arrows
extern s16 mgLand_ShopCursorAnim; // picture of the hand
extern s16 mgLand_ShopTypeSpr[5]; // the fruits
extern u16 mgLand_ShopTypeIconSpr[5]; // the figures of the chosen type
extern u16 mgLand_ShopPlateSpr; // the plate
extern u16 mgLand_ShopArrowSpr[2]; // the arrows
extern u16 mgLand_ShopCursorSpr[2]; // the hand at the line of the list, solid and see-through
extern s16 mgLand_ShopBoughtF; // a minigame was bought, the settings have to be saved
extern s8 mgLand_ShopPriceText[3][5]; // prices as text
extern s8 mgLand_ShopPriceTextSel[3][5]; // prices as text, other color
extern s16 mgLand_ShopListMotion; // motion of the board with the list
extern u16 mgLand_ShopListModel; // the board with the list, the same as mgLand_Models[29]
extern u16 mgLand_ExitF; // the screen ends
extern f32 mgLand_CameraFar; // farthest distance that is drawn
extern s16 mgLand_NextOvl; // overlay that comes next
extern s16 mgLand_NextEvent; // event of the next overlay
extern s16 mgLand_ExitMode; // how the screen is left
extern f32 mgLand_CameraFov; // field of view
extern s16 mgLand_StadiumModel; // the Mini-Game Stadium, the same as mgLand_Models[6]
extern f32 mgLand_CameraNear; // nearest distance that is drawn
extern ModelMoveWork *mgLand_PlayerModels[]; // the figures of the characters
extern s16 mgLand_ShopTypeSprNo[]; // sprite of each type
extern s16 mgLand_Motions[]; // motions of the models
extern s16 mgLand_Models[]; // models of the screen
extern s16 mgLand_PlayerModelCount; // number for the next model
extern s16 mgLand_CharacterDoneF; // the character is chosen: the end of the background comes
extern s16 mgLand_CursorDispF; // is the cursor shown
extern s16 mgLand_CharacterAgainF; // the character is chosen again: the panel comes from the other side
extern s8 mgLand_PlaceStat[]; // -1 when a place can be chosen, else it is closed or has a cursor
extern f32 mgLand_BackgroundSpeed; // speed of the background
extern s16 mgLand_BackgroundStopF; // the background stands still
extern s16 mgLand_BackgroundEndF; // the last parts of the background are in place
extern s16 mgLand_SceneModelTop; // first model of the scene
extern s16 mgLand_ShopTypeModel; // what the fruits of the types hang on, the same as mgLand_Models[26]
extern ModelPose mgLand_CharacterModelTbl[]; // models of the place where the character is chosen
extern s16 mgLand_ExitReadyF; // can the screen be left
extern s16 mgLand_CursorPlaceBuf[][2]; // places of the cursor
extern s32 mgLand_CharacterFaceFile[]; // faces of the characters
extern s16 mgLand_ShopPictureSpr; // picture of the minigame in the shop
extern s16 mgLand_ShopItemLeftF; // there were item minigames left when the player came

void mgLand_GamesCount(void);
void mgLand_ScreenToWorld(s16 index, f32 depth, Vec2f *screen, Vec *out);
void mgLand_CharacterMain(void);
void mgLand_ShopListWrite(s16 nameWindow, s16 priceWindow, s16 category, s16 top);
void mgLand_CameraSet(s16 index);
void mgLand_ModelSceneShow(ModelPose *models, s16 scene);
void mgLand_PictureKill(void);
void mgLand_CoinWinKill(void);
void mgLand_EspNodePosSet(s16 model, s16 sprite, char *node);
void mgLand_ModelListCreate(ModelPose *models);
s32 mgLand_CharacterSelect(void);
void mgLand_PlayerModelProc(void);
void mgLand_BackgroundProc(void);
void mgLand_ShopTypeMesShow(s16 window);
void mgLand_ModelScreenPosSet(s16 index, s16 model, Vec2f *screen, f32 depth);
s16 mgLand_PlaceNextGet(s16 from, s16 count, s16 stickX, s16 stickY);
void mgLand_CursorJump(s16 index);
void mgLand_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void mgLand_PlaceSprSet(s16 index, s16 sprite, s16 x, s16 y);
void mgLand_CursorPlaceSet(s16 point);
void mgLand_CursorProc(void);
void mgLand_CursorTableSet(CursorPlace *points);
void mgLand_PlacesClear(void);
void mgLand_EspHookPosSet(s16 model, s16 sprite, char *node);
void mgLand_CursorSpeedSet(s16 time);
void mgLand_ModelPoseSet(ModelPose *models, s16 index, s16 model);
void mgLand_CharacterSprPosSet(s16 sprite, s16 index);
void mgLand_SpriteFollow(s16 sprite, s16 index);
void mgLand_PlayerModelMove(s16 index, f32 x, f32 y, f32 z);
s16 mgLand_PictureCreate(void);
s16 mgLand_ShopTypeSelect(s16 window);
s16 mgLand_ShopGameSelect(s16 window);
void mgLand_DriversEdCallback(FrameWork *work);
void mgLand_ShopCheckAll(void);
void mgLand_ShopExit(void);
void mgLand_CoinWinCreate(u32 value);
void mgLand_PictureLoad(s16 no);
void mgLand_ShopCountShow(s16 window);
void mgLand_ShopListUpdate(s16 nameWindow, s16 priceWindow, s16 top);
void mgLand_CoinWinSet(u32 value);
void HuWinStyledTPLvlSet(s32 win, s32 alpha);

// The shop of Woody.
void mgLand_ShopMain(void) {
    char text[16];
    s16 i;
    s16 count;
    s16 window;
    s16 result;
    u8 greeted;
    f32 posY;
    f32 rate;

    greeted = FALSE;
    PlayMusic(51);
    Hu3DBGColorSet(192, 255, 255);
    mgLand_ModelSceneShow(mgLand_ModelTbl, 1);
    mgLand_CameraSet(4);
    Hu3DFogSet(960, 1000, 255, 255, 255);
    mgLand_ShopCheckAll();
    mgLand_GamesCount();
    if (mgLand_GameBoughtCount == mgLand_GameTotal) {
        Hu3DModelAttrChange(mgLand_Models[30], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelScaleSet(mgLand_Models[30], 0.4f, 0.4f, 1.0f);
        Hu3DMotionTimeSet(mgLand_Models[30], Hu3DModelMotionMaxTimeGet(mgLand_Models[30]));
        for (i = 0; i < 3; i++) {
            Hu3DModelVtxBlend(mgLand_Models[27], mgLand_Models[28], 1.0f);
            HuPrcVSleep();
        }
    }
    mgLand_CameraNear = 80.0f;
    Hu3DCamSetPerspective(0, mgLand_CameraFov, mgLand_CameraNear, mgLand_CameraFar);
    HuPrcSleep(10);
    InitFadeIn(0, 8);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    if (mgLand_TypeBoughtCount[4] == mgLand_TypeTotal[4]) {
        mgLand_ShopItemLeftF = 0;
    } else {
        mgLand_ShopItemLeftF = 1;
    }
    mgLand_ShopBoughtF = 0;
    mgLand_ShopTypeAnim = espFileLoad(0x900C4);
    mgLand_ShopPlateAnim = espFileLoad(0x900C6);
    mgLand_ShopTypeIconAnim = espFileLoad(0x900C5);
    mgLand_ShopArrowAnim[0] = espFileLoad(0x900C7);
    mgLand_ShopArrowAnim[1] = espFileLoad(0x900C8);
    mgLand_ShopCursorAnim = espFileLoad(0x42);
    mgLand_ShopPictureSpr = mgLand_PictureCreate();
    for (i = 0; i < 5; i++) {
        mgLand_ShopTypeSpr[i] = InitEspriteSlot(mgLand_ShopTypeAnim, i, 1);
        espPriSet(mgLand_ShopTypeSpr[i], 5);
        espDispOff(mgLand_ShopTypeSpr[i]);
    }
    mgLand_ShopPlateSpr = InitEspriteSlot(mgLand_ShopPlateAnim, 0, 1);
    espPosSet(mgLand_ShopPlateSpr, 0, -100);
    espDispOff(mgLand_ShopPlateSpr);
    for (i = 0; i < 5; i++) {
        mgLand_ShopTypeIconSpr[i] = InitEspriteSlot(mgLand_ShopTypeIconAnim, i, 1);
        espPriSet(mgLand_ShopTypeIconSpr[i], 5);
        espDispOff(mgLand_ShopTypeIconSpr[i]);
    }
    for (i = 0; i < 2; i++) {
        mgLand_ShopArrowSpr[i] = InitEspriteSlot(mgLand_ShopArrowAnim[i], 0, 1);
        espDispOff(mgLand_ShopArrowSpr[i]);
    }
    mgLand_ShopCursorSpr[0] = InitEspriteSlot(mgLand_ShopCursorAnim, 0, 1);
    espPriSet(mgLand_ShopCursorSpr[0], 100);
    espTPLvlSet(mgLand_ShopCursorSpr[0], 0x100);
    mgLand_ShopCursorSpr[1] = InitEspriteSlot(mgLand_ShopCursorAnim, 0, 1);
    espTPLvlSet(mgLand_ShopCursorSpr[1], 0xD0);
    espDispOff(mgLand_ShopCursorSpr[0]);
    espDispOff(mgLand_ShopCursorSpr[1]);
    mgLand_CoinWinCreate(GwCommon.totalCoins);
    window = HuWinStyledCreate(100, 152, 7);
    HuWinPadMaskSet(window, 1 << mgLand_ControlPort);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinStyledTPLvlSet(window, 192);
    while (TRUE) {
        HuWinMesClear(window);
        HuWinStyledOpen(window, 1);
        mgLand_GamesCount();
        if (mgLand_GameBoughtCount == mgLand_GameTotal) {
            while (TRUE) {
                HuWinMesSet(window, 0x3B9, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(window, 0, 0) != 0) {
                    HuWinMesSet(window, 0x3BA, -1, -1);
                    while (HuWinStatGet(window) != 0) {
                        HuPrcVSleep();
                    }
                    if (HuWinChoiceWait(window, 0, 0) == 0) {
                        break;
                    }
                } else {
                    HuPrcSleep(10);
                    HuWinStyledClose(window, 1);
                    Hu3DMotionAttrChange(mgLand_Models[27], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                    posY = HmfModelData[mgLand_Models[30]].pos.y;
                    for (i = 0; i < 6; i++) {
                        HmfModelData[mgLand_Models[30]].pos.y = posY - (1.0f - cosdf(i * 18.0f)) * 30.0f;
                        HuPrcVSleep();
                    }
                    HmfModelData[mgLand_Models[30]].pos.y = posY - 25.0f;
                    HuPrcSleep(5);
                    for (i = 0; i < 35; i++) {
                        rate = 1.0f - (i / 2) / 15.0f;
                        if (rate < 0.0f) {
                            rate = 0.0f;
                        }
                        Hu3DModelVtxBlend(mgLand_Models[27], mgLand_Models[28], rate);
                        HuPrcVSleep();
                    }
                    mgLand_CameraMoveExec(6, 30, 1, mgLand_DriversEdCallback);
                    HuAudSeqFadeOut(50);
                    HuAudFXFadeOutAll(50);
                    InitFadeOut(0, 10);
                    while (WipeStatGet() != 0) {
                        HuPrcVSleep();
                    }
                    HuPrcSleep(20);
                    mgLand_ExitReadyF = 1;
                    mgLand_ExitF = 1;
                    mgLand_ExitMode = 1;
                    mgLand_NextOvl = OVL_MINIGAME_LAND;
                    mgLand_NextEvent = 1;
                    break;
                }
            }
            HuPrcSleep(10);
            HuWinStyledClose(window, 1);
            HuWinStyledKill(window);
            mgLand_ShopExit();
            return;
        }
        count = mgLand_GameToBuyCount;
        if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0) {
            count -= mgLand_TypeToBuyCount[4];
        }
        if (_CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
            count -= mgLand_TypeToBuyCount[3];
        }
        if (count == 0) {
            if (mgLand_TypeBoughtCount[4] == mgLand_TypeTotal[4] && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                HuWinMesSet(window, 0x3B5, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
            } else if (mgLand_TypeBoughtCount[0] == mgLand_TypeTotal[0] && mgLand_TypeBoughtCount[1] == mgLand_TypeTotal[1] && mgLand_TypeBoughtCount[2] == mgLand_TypeTotal[2] && _CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                HuWinMesSet(window, 0x3B3, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
            } else {
                HuWinMesSet(window, 0x3B2, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
            }
            HuWinStyledClose(window, 1);
            HuWinStyledKill(window);
            mgLand_ShopExit();
            return;
        }
        if (!greeted) {
            greeted = TRUE;
            if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) != 0 && mgLand_TypeBoughtCount[4] == 0 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) != 0 && mgLand_TypeBoughtCount[3] == 0 && _CheckFlag(FLAG_SHOP_ITEM_TOLD) == 0) {
                HuWinMesSet(window, 0x3B7, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                _SetFlag(FLAG_SHOP_BATTLE_TOLD);
            } else if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) != 0 && mgLand_TypeBoughtCount[4] == 0 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                HuWinMesSet(window, 0x3B4, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                _SetFlag(FLAG_SHOP_ITEM_TOLD);
            } else if (_CheckFlag(FLAG_COASTER_HARD_CLEAR) != 0 && mgLand_TypeBoughtCount[3] == 0 && _CheckFlag(FLAG_SHOP_BATTLE_TOLD) == 0) {
                HuWinMesSet(window, 0x3B6, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
            } else {
                count = mgLand_GameUnlockCount - mgLand_GameBoughtCount;
                if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0) {
                    count -= mgLand_TypeToBuyCount[4];
                }
                if (_CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                    count -= mgLand_TypeToBuyCount[3];
                }
                sprintf(text, "%d", count);
                HuWinInsertMesSet(window, (u32)text, 0);
                HuWinMesSet(window, 0x3B0, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
            }
        }
        while (TRUE) {
            HuWinMesSet(window, 0x3B1, -1, -1);
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
            if (HuWinChoiceWait(window, 0, 0) == 0) {
                break;
            }
            HuWinMesSet(window, 0x3BA, -1, -1);
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
            if (HuWinChoiceWait(window, 0, 0) == 0) {
                HuPrcSleep(10);
                HuWinStyledClose(window, 1);
                HuWinStyledKill(window);
                mgLand_ShopExit();
                return;
            }
        }
        HuPrcSleep(10);
        HuWinStyledClose(window, 1);
        mgLand_CameraMoveExec(5, 20, 1, (void *)-1);
        result = 0;
        mgLand_ShopType = 0;
        do {
            mgLand_ShopType = mgLand_ShopTypeSelect(window);
            if (mgLand_ShopType == -1) {
                break;
            }
            result = mgLand_ShopGameSelect(window);
        } while (result == -1);
        HuWinStyledClose(window, 1);
        mgLand_CameraMoveExec(4, 20, 1, (void *)-1);
        if (result == 1000) {
            if (mgLand_TypeBoughtCount[0] == mgLand_TypeTotal[0] && mgLand_TypeBoughtCount[1] == mgLand_TypeTotal[1] && mgLand_TypeBoughtCount[2] == mgLand_TypeTotal[2] && _CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                HuWinMesClear(window);
                HuWinStyledOpen(window, 1);
                HuWinMesSet(window, 0x3B3, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                break;
            }
            if (mgLand_TypeBoughtCount[4] == mgLand_TypeTotal[4] && mgLand_ShopItemLeftF == 1 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                mgLand_ShopItemLeftF = 0;
                HuWinMesClear(window);
                HuWinStyledOpen(window, 1);
                HuWinMesSet(window, 0x3B5, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                break;
            }
            Hu3DModelAttrChange(mgLand_Models[30], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelScaleSet(mgLand_Models[30], 0.4f, 0.4f, 1.0f);
            Hu3DMotionAttrChange(mgLand_Models[30], HU3D_MOTATTR_PAUSE, 0);
            HuPrcSleep(10);
            HuWinMesClear(window);
            HuWinStyledOpen(window, 1);
            HuAudFXPlay(0xD1);
            HuWinMesSet(window, 0x3B8, -1, -1);
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
        }
    }
    HuWinStyledClose(window, 1);
    HuWinStyledKill(window);
    mgLand_ShopExit();
}

// Rumble near the end of the way to Driver's Ed.
void mgLand_DriversEdCallback(FrameWork *work) {
    if (work->count - work->frame == 20) {
        RepeatVibrator(mgLand_ControlPort, 2, 2, 20);
    }
}

// Opens minigames when enough boards were played.
void mgLand_ShopCheckAll(void) {
    s16 total;
    s16 i;

    total = 0;
    for (i = 0; i < 6; i++) {
        total += GwCommon.boardRecord[i].playCount;
    }
    if (total >= 15) {
        for (i = 0; i < 72; i++) {
            if (mgLand_PriceTbl[i] != 0 && (mgInfoTbl[i].type < MG_TYPE_2VS2 || mgInfoTbl[i].type == MG_TYPE_2VS2)) {
                GWMgUnlockSet(i);
            }
        }
    }
}

// Choice of the kind of minigame.
s16 mgLand_ShopTypeSelect(s16 window) {
    Vec2f screen;
    s8 text[8];
    s16 model;
    s16 next;
    s16 result;
    s16 item;
    s16 i;
    f32 depth;

    model = mgLand_ShopTypeModel;
    Hu3DModelScaleSet(model, 0.35f, 0.35f, 0.35f);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    for (i = 0; i < 5; i++) {
        espDispOn(mgLand_ShopTypeSpr[i]);
    }
    if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0) {
        espDispOff(mgLand_ShopTypeSpr[mgLand_ShopTypeSprNo[4]]);
    }
    if (_CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
        espDispOff(mgLand_ShopTypeSpr[mgLand_ShopTypeSprNo[3]]);
    }
    screen.x = 220.0f;
    screen.y = -50.0f;
    depth = 584.0f;
    for (i = 0; i < 11; i++) {
        screen.y = sindf(i * 9.0f) * 96.0f + -50.0f;
        mgLand_ModelScreenPosSet(5, model, &screen, depth);
        mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[0], "item_fook1");
        mgLand_PlaceSprSet(0, mgLand_ShopTypeSpr[0], 0, 16);
        mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[1], "item_fook2");
        mgLand_PlaceSprSet(1, mgLand_ShopTypeSpr[1], 0, 16);
        mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[2], "item_fook3");
        mgLand_PlaceSprSet(2, mgLand_ShopTypeSpr[2], 0, 16);
        mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[3], "item_fook4");
        mgLand_PlaceSprSet(3, mgLand_ShopTypeSpr[3], 0, 16);
        mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[4], "item_fook5");
        mgLand_PlaceSprSet(4, mgLand_ShopTypeSpr[4], 0, 16);
        HuPrcVSleep();
    }
    mgLand_PlacesClear();
    if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0) {
        mgLand_PlaceStat[3] = 0;
    }
    if (_CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
        mgLand_PlaceStat[4] = 0;
    }
    mgLand_CursorJump(mgLand_ShopTypeSprNo[mgLand_ShopType]);
    mgLand_PlaceNo = mgLand_ShopTypeSprNo[mgLand_ShopType];
    HuWinMesClear(window);
    HuWinStyledOpen(window, 1);
    HuWinMesSet(window, 0x3BB, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    mgLand_CursorDispF = 1;
    HuPrcSleep(5);
    mgLand_ShopTypeMesShow(window);
    while (TRUE) {
        if (ABS(HuPadStkX[mgLand_ControlPort]) > 30 || ABS(HuPadStkY[mgLand_ControlPort]) > 30) {
            next = mgLand_PlaceNextGet(mgLand_PlaceNo, 5, -HuPadStkX[mgLand_ControlPort], HuPadStkY[mgLand_ControlPort]);
            if (next != -1) {
                HuAudFXPlay(1);
                mgLand_CursorPlaceSet(next);
                HuPrcSleep(6);
                mgLand_PlaceNo = next;
                mgLand_ShopTypeMesShow(window);
            }
        }
        if (HuPadBtnDown[mgLand_ControlPort] & A_BUTTON) {
            HuAudFXPlay(2);
            mgLand_GamesCount();
            item = mgLand_ShopTypeOrder[mgLand_PlaceNo];
            if (mgLand_TypeToBuyCount[item] == 0) {
                if (mgLand_TypeBoughtCount[item] == mgLand_TypeTotal[item]) {
                    HuWinMesSet(window, 0x3CC, -1, -1);
                } else {
                    sprintf((char *)text, "%d", mgLand_TypeTotal[item] - mgLand_TypeBoughtCount[item]);
                    HuWinInsertMesSet(window, (u32)text, 0);
                    HuWinMesSet(window, 0x3CB, -1, -1);
                }
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                mgLand_ShopTypeMesShow(window);
            } else {
                result = mgLand_ShopTypeOrder[mgLand_PlaceNo];
                break;
            }
        }
        if (HuPadBtnDown[mgLand_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            mgLand_PlaceNo = result = -1;
            break;
        }
        HuPrcVSleep();
    }
    mgLand_CursorDispF = 0;
    screen.x = 220.0f;
    screen.y = -50.0f;
    depth = 584.0f;
    for (i = 0; i < 11; i++) {
        screen.y = cosdf(i * 9.0f) * 96.0f + -50.0f;
        mgLand_ModelScreenPosSet(5, model, &screen, depth);
        if (mgLand_PlaceNo != 0) {
            mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[0], "item_fook1");
        }
        if (mgLand_PlaceNo != 1) {
            mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[1], "item_fook2");
        }
        if (mgLand_PlaceNo != 2) {
            mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[2], "item_fook3");
        }
        if (mgLand_PlaceNo != 3) {
            mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[3], "item_fook4");
        }
        if (mgLand_PlaceNo != 4) {
            mgLand_EspNodePosSet(model, mgLand_ShopTypeSpr[4], "item_fook5");
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    return result;
}

// Message for the kind that is chosen.
void mgLand_ShopTypeMesShow(s16 window) {
    s8 text[8];
    s16 item;

    item = mgLand_ShopTypeOrder[mgLand_PlaceNo];
    mgLand_GamesCount();
    if (mgLand_TypeToBuyCount[item] == 0) {
        if (mgLand_TypeBoughtCount[item] == mgLand_TypeTotal[item]) {
            HuWinMesSet(window, item + 0x3C6, -1, -1);
        } else {
            HuWinMesSet(window, item + 0x3BC, -1, -1);
        }
    } else {
        sprintf((char *)text, "%d", mgLand_TypeToBuyCount[item]);
        HuWinInsertMesSet(window, (u32)text, 0);
        HuWinMesSet(window, item + 0x3C1, -1, -1);
    }
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
}

// The list of minigames with their prices.
s16 mgLand_ShopGameSelect(s16 window) {
    Vec2f screen;
    Vec2f from;
    Vec2f to;
    char text[8];
    f32 scale = 0.5f;
    s16 i;
    s16 cursor = 0;
    s16 top = 0;
    s16 titleWindow;
    s16 nameWindow;
    s16 priceWindow;
    s16 prevTop = 0;
    s16 prevCursor;
    s16 model;
    s16 slot = mgLand_ShopTypeSprNo[mgLand_ShopType];
    s16 price;
    s16 step;
    s16 changed;

    model = mgLand_Models[29];
    Hu3DModelScaleSet(model, scale, scale, scale);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    espDispOn(mgLand_ShopPlateSpr);
    espDispOn(mgLand_ShopTypeIconSpr[slot]);
    espScaleSet(mgLand_ShopTypeIconSpr[slot], 1.0f, 0.0f);
    mgLand_GamesCount();
    titleWindow = HuWinCreate(0, 0, 100, 50, 0, WIN_CREATE_FREE);
    HuWinAttrChange(titleWindow, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
    HuWinMesSpeedSet(titleWindow, 0);
    HuWinBGTPLvlSet(titleWindow, 0);
    HuWinPosSet(titleWindow, -200, 0);
    mgLand_ShopCountShow(titleWindow);
    nameWindow = HuWinCreate(0, 0, 120, 50, 0, WIN_CREATE_FREE);
    HuWinAttrChange(nameWindow, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinPriSet(nameWindow, 20000);
    HuWinBGTPLvlSet(nameWindow, 0);
    HuWinMesColSet(nameWindow, 1);
    HuWinMesSpeedSet(nameWindow, 0);
    HuWinMesPalFirstSet(nameWindow, 0xC0, 0xC0, 0xC0);
    priceWindow = HuWinCreate(0, 0, 48, 50, 0, WIN_CREATE_FREE);
    HuWinAttrChange(priceWindow, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
    HuWinPriSet(priceWindow, 20000);
    HuWinBGTPLvlSet(priceWindow, 0);
    HuWinMesColSet(priceWindow, 1);
    HuWinMesSpeedSet(priceWindow, 0);
    HuWinMesPalFirstSet(priceWindow, 0xC0, 0xC0, 0xC0);
    mgLand_ShopListWrite(nameWindow, priceWindow, mgLand_ShopType, 0);
    HuWinMesSet(nameWindow, 0x3D3, -1, -1);
    HuWinMesSet(priceWindow, 0x3D3, -1, -1);
    espDispOff(mgLand_ShopArrowSpr[0]);
    if (mgLand_TypeToBuyCount[mgLand_ShopType] - 3 <= 0) {
        espDispOff(mgLand_ShopArrowSpr[1]);
    } else {
        espDispOn(mgLand_ShopArrowSpr[1]);
    }
    mgLand_PictureLoad(mgInfoTbl[mgLand_TypeToBuyList[mgLand_ShopType][0]].picture & 0xFFF);
    espDispOn(mgLand_ShopPictureSpr);
    espScaleSet(mgLand_ShopPictureSpr, 0.6f, 0.6f);
    screen.x = 200.0f;
    for (i = 0; i < 11; i++) {
        screen.y = sindf(i * 9.0f) * 216.0f + -170.0f;
        mgLand_ModelScreenPosSet(5, model, &screen, 588.0f);
        espPosSet(mgLand_ShopPlateSpr, PANEL_X(48.0f), PANEL_Y(15.0f));
        HuWinPosSet(titleWindow, PANEL_X(10.0f), PANEL_Y(28.0f));
        HuWinPosSet(nameWindow, PANEL_X(20.0f), PANEL_Y(83.0f));
        HuWinPosSet(priceWindow, PANEL_X(130.0f), PANEL_Y(83.0f));
        espPosSet(mgLand_ShopArrowSpr[0], PANEL_X(2.0f), PANEL_Y(108.0f));
        espPosSet(mgLand_ShopArrowSpr[1], PANEL_X(178.0f), PANEL_Y(108.0f));
        espPosSet(mgLand_ShopPictureSpr, PANEL_X(132.0f), PANEL_Y(42.0f));
        HuPrcVSleep();
    }
    from.x = espData[mgLand_ShopTypeSpr[slot]].x;
    from.y = espData[mgLand_ShopTypeSpr[slot]].y;
    to.x = PANEL_X(14.0f);
    to.y = PANEL_Y(2.0f);
    for (i = 0; i < 11; i++) {
        espPosSet(mgLand_ShopTypeSpr[slot], sindf(i * 9.0f) * (to.x - from.x) + from.x, sindf(i * 9.0f) * (to.y - from.y) + from.y);
        step = i - 5;
        if (step > 0) {
            espPosSet(mgLand_ShopTypeIconSpr[slot], PANEL_X(48.0f), PANEL_Y(15.0f));
            espScaleSet(mgLand_ShopTypeIconSpr[slot], 1.0f, step * 0.2f * 1.1f);
        }
        HuPrcVSleep();
    }
    espScaleSet(mgLand_ShopTypeIconSpr[slot], 1.0f, 1.0f);
    for (i = 0; i < 11; i++) {
        screen.y = sindf(i * 9.0f) * -46.0f + 46.0f;
        mgLand_ModelScreenPosSet(5, model, &screen, 588.0f);
        espPosSet(mgLand_ShopTypeSpr[slot], PANEL_X(14.0f), PANEL_Y(2.0f));
        espPosSet(mgLand_ShopPlateSpr, PANEL_X(48.0f), PANEL_Y(15.0f));
        espPosSet(mgLand_ShopTypeIconSpr[slot], PANEL_X(48.0f), PANEL_Y(15.0f));
        espPosSet(mgLand_ShopArrowSpr[0], PANEL_X(2.0f), PANEL_Y(108.0f));
        espPosSet(mgLand_ShopArrowSpr[1], PANEL_X(178.0f), PANEL_Y(108.0f));
        HuWinPosSet(titleWindow, PANEL_X(10.0f), PANEL_Y(28.0f));
        HuWinPosSet(nameWindow, PANEL_X(20.0f), PANEL_Y(83.0f));
        HuWinPosSet(priceWindow, PANEL_X(130.0f), PANEL_Y(83.0f));
        espPosSet(mgLand_ShopPictureSpr, PANEL_X(132.0f), PANEL_Y(42.0f));
        HuPrcVSleep();
    }
    HuWinMesClear(window);
    HuWinStyledOpen(window, 1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    prevCursor = -1;
    cursor = 0;
    changed = FALSE;
    espDispOn(mgLand_ShopCursorSpr[0]);
    espDispOn(mgLand_ShopCursorSpr[1]);
    espPosSet(mgLand_ShopCursorSpr[0], PANEL_X(12.0f), PANEL_Y(94.0f));
    espPosSet(mgLand_ShopCursorSpr[1], PANEL_X(12.0f), PANEL_Y(94.0f));
    while (TRUE) {
        if (ContBtnRep[mgLand_ControlPort] & U_JPAD) {
            if (cursor != 0) {
                HuAudFXPlay(1);
                cursor--;
            }
        } else if (ContBtnRep[mgLand_ControlPort] & D_JPAD) {
            if (cursor < 2 && top + cursor < mgLand_TypeToBuyCount[mgLand_ShopType] - 1) {
                HuAudFXPlay(1);
                cursor++;
            }
        } else if (ContBtnRep[mgLand_ControlPort] & L_JPAD) {
            if (top != 0) {
                HuAudFXPlay(1);
                top -= 3;
            }
        } else if (ContBtnRep[mgLand_ControlPort] & R_JPAD) {
            if (top < mgLand_TypeToBuyCount[mgLand_ShopType] - 3) {
                HuAudFXPlay(1);
                top += 3;
            }
        } else if (HuPadBtnDown[mgLand_ControlPort] & A_BUTTON) {
            price = mgLand_PriceTbl[mgLand_TypeToBuyList[mgLand_ShopType][cursor + top]];
            if (GwCommon.totalCoins >= price) {
                HuAudFXPlay(2);
                HuWinInsertMesSet(window, (u32)mgLand_ShopPriceTextSel[cursor], 0);
                HuWinData[window].sfxId = -1;
                HuWinMesSet(window, 0x3D0, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(window, 0, 0) == 0) {
                    HuAudFXPlay(3);
                    HuWinData[window].sfxId = 300;
                    mgLand_ShopBoughtF = 1;
                    GwCommon.totalCoins -= price;
                    mgLand_CoinWinSet(GwCommon.totalCoins);
                    GWMgPlayedSet(mgLand_TypeToBuyList[mgLand_ShopType][top + cursor]);
                    mgLand_GamesCount();
                    if (mgLand_TypeToBuyCount[mgLand_ShopType] != 0) {
                        if (top + cursor >= mgLand_TypeToBuyCount[mgLand_ShopType]) {
                            if (top >= mgLand_TypeToBuyCount[mgLand_ShopType]) {
                                top -= 3;
                                mgLand_ShopListUpdate(nameWindow, priceWindow, top);
                                prevTop = top;
                            } else {
                                cursor--;
                            }
                        }
                        if (top >= mgLand_TypeToBuyCount[mgLand_ShopType] - 3) {
                            espDispOff(mgLand_ShopArrowSpr[1]);
                        } else {
                            espDispOn(mgLand_ShopArrowSpr[1]);
                        }
                        mgLand_ShopListWrite(nameWindow, priceWindow, mgLand_ShopType, top);
                        HuWinMesSet(nameWindow, 0x3D3, -1, -1);
                        HuWinMesSet(priceWindow, 0x3D3, -1, -1);
                        while (HuWinStatGet(nameWindow) != 0) {
                            HuPrcVSleep();
                        }
                        mgLand_PictureLoad(mgInfoTbl[mgLand_TypeToBuyList[mgLand_ShopType][top + cursor]].picture & 0xFFF);
                    } else {
                        espDispOff(mgLand_ShopCursorSpr[0]);
                        espDispOff(mgLand_ShopCursorSpr[1]);
                        HuWinMesClear(nameWindow);
                        HuWinMesClear(priceWindow);
                        espDispOff(mgLand_ShopPictureSpr);
                    }
                    mgLand_ShopCountShow(titleWindow);
                    prevCursor = -1;
                    if (mgLand_GameBoughtCount == mgLand_GameTotal) {
                        GWMgPlayedSet(MG_DRIVERS_ED);
                        GWMgUnlockSet(MG_DRIVERS_ED);
                        HuWinMesSet(window, 0x3D5, -1, -1);
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                        cursor = 1000;
                        break;
                    }
                    if (mgLand_TypeBoughtCount[0] == mgLand_TypeTotal[0] && mgLand_TypeBoughtCount[1] == mgLand_TypeTotal[1] && mgLand_TypeBoughtCount[2] == mgLand_TypeTotal[2] && _CheckFlag(FLAG_COASTER_NORMAL_CLEAR) == 0 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                        HuWinMesSet(window, 0x3D5, -1, -1);
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                        cursor = 1000;
                        break;
                    }
                    if (mgLand_TypeBoughtCount[4] == mgLand_TypeTotal[4] && mgLand_ShopItemLeftF == 1 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) == 0) {
                        HuWinMesSet(window, 0x3D5, -1, -1);
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                        cursor = 1000;
                        break;
                    }
                    HuWinMesSet(window, 0x3D1, -1, -1);
                    while (HuWinStatGet(window) != 0) {
                        HuPrcVSleep();
                    }
                    if (HuWinChoiceWait(window, 0, 0) != 0) {
                        cursor = -1;
                        break;
                    }
                    if (mgLand_TypeToBuyCount[mgLand_ShopType] == 0) {
                        HuWinMesSet(window, 0x3D4, -1, -1);
                        while (HuWinStatGet(window) != 0) {
                            HuPrcVSleep();
                        }
                        cursor = -1;
                        break;
                    }
                } else {
                    HuAudFXPlay(4);
                    HuWinData[window].sfxId = 300;
                    HuWinInsertMesSetStrip(window, mgLand_TypeToBuyList[mgLand_ShopType][top + cursor] + 0x3D9, 0);
                    sprintf(text, "%3d", mgLand_PriceTbl[mgLand_TypeToBuyList[mgLand_ShopType][top + cursor]]);
                    HuWinInsertMesSet(window, (u32)text, 1);
                    HuWinMesSet(window, 0x3CD, -1, -1);
                    while (HuWinStatGet(window) != 0) {
                        HuPrcVSleep();
                    }
                }
            } else {
                HuAudFXPlay(5);
            }
        }
        if (prevTop != top) {
            prevTop = top;
            espDispOff(mgLand_ShopPictureSpr);
            cursor = 0;
            mgLand_ShopListUpdate(nameWindow, priceWindow, top);
            prevCursor = -1;
            espPosSet(mgLand_ShopCursorSpr[0], PANEL_X(12.0f), CURSOR_Y(0));
            espPosSet(mgLand_ShopCursorSpr[1], PANEL_X(12.0f), CURSOR_Y(0));
            changed = TRUE;
        }
        if (cursor != prevCursor) {
            prevCursor = cursor;
            espPosSet(mgLand_ShopCursorSpr[0], PANEL_X(12.0f), CURSOR_Y(cursor));
            espPosSet(mgLand_ShopCursorSpr[1], PANEL_X(12.0f), CURSOR_Y(cursor));
            HuWinInsertMesSetStrip(window, mgLand_TypeToBuyList[mgLand_ShopType][top + cursor] + 0x3D9, 0);
            sprintf(text, "%3d", mgLand_PriceTbl[mgLand_TypeToBuyList[mgLand_ShopType][top + cursor]]);
            HuWinInsertMesSet(window, (u32)text, 1);
            HuWinMesSet(window, 0x3CD, -1, -1);
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
            changed = TRUE;
        }
        if (changed) {
            espDispOn(mgLand_ShopPictureSpr);
            mgLand_PictureLoad(mgInfoTbl[mgLand_TypeToBuyList[mgLand_ShopType][top + cursor]].picture & 0xFFF);
            changed = FALSE;
        }
        if (HuPadBtnDown[mgLand_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            cursor = -1;
            break;
        }
        HuPrcVSleep();
    }
    espDispOff(mgLand_ShopCursorSpr[0]);
    espDispOff(mgLand_ShopCursorSpr[1]);
    for (i = 0; i < 11; i++) {
        screen.y = cosdf(i * 9.0f) * 170.0f + -170.0f;
        mgLand_ModelScreenPosSet(5, model, &screen, 588.0f);
        espPosSet(mgLand_ShopTypeSpr[slot], PANEL_X(14.0f), PANEL_Y(2.0f));
        espPosSet(mgLand_ShopPlateSpr, PANEL_X(48.0f), PANEL_Y(15.0f));
        espPosSet(mgLand_ShopTypeIconSpr[slot], PANEL_X(48.0f), PANEL_Y(15.0f));
        espPosSet(mgLand_ShopArrowSpr[0], PANEL_X(2.0f), PANEL_Y(108.0f));
        espPosSet(mgLand_ShopArrowSpr[1], PANEL_X(178.0f), PANEL_Y(108.0f));
        HuWinPosSet(titleWindow, PANEL_X(10.0f), PANEL_Y(28.0f));
        HuWinPosSet(nameWindow, PANEL_X(20.0f), PANEL_Y(83.0f));
        HuWinPosSet(priceWindow, PANEL_X(130.0f), PANEL_Y(83.0f));
        espPosSet(mgLand_ShopPictureSpr, PANEL_X(132.0f), PANEL_Y(42.0f));
        HuPrcVSleep();
    }
    HuWinKill(titleWindow);
    HuWinKill(nameWindow);
    HuWinKill(priceWindow);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    return cursor;
}

// Message with the number of games before and after.
void mgLand_ShopCountShow(s16 window) {
    s8 before[8];
    s8 added[8];
    s8 after[8];

    sprintf((char *)before, "%2d", mgLand_TypeBoughtCount[mgLand_ShopType]);
    if (before[0] == ' ') {
        before[0] = 0x1A;
    }
    HuWinInsertMesSet(window, (u32)before, 0);
    sprintf((char *)added, "%2d", mgLand_TypeToBuyCount[mgLand_ShopType]);
    if (added[0] == ' ') {
        added[0] = 0x1A;
    }
    HuWinInsertMesSet(window, (u32)added, 1);
    sprintf((char *)after, "%2d", mgLand_TypeBoughtCount[mgLand_ShopType] + mgLand_TypeToBuyCount[mgLand_ShopType]);
    if (after[0] == ' ') {
        after[0] = 0x1A;
    }
    HuWinInsertMesSet(window, (u32)after, 2);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
    HuWinMesSet(window, 0x3D2, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    HuWinAttrChange(window, WIN_ATTR_OVERWRITE, WIN_ATTR_OVERWRITE);
}

// Shows the next lines of the list.
void mgLand_ShopListUpdate(s16 nameWindow, s16 priceWindow, s16 top) {
    s16 model = mgLand_ShopListModel;

    HuWinDispOff(nameWindow);
    HuWinDispOff(priceWindow);
    espDispOff(mgLand_ShopCursorSpr[0]);
    espDispOff(mgLand_ShopCursorSpr[1]);
    Hu3DMotionSet(model, mgLand_ShopListMotion);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    mgLand_ShopListWrite(nameWindow, priceWindow, mgLand_ShopType, top);
    HuWinMesSet(nameWindow, 0x3D3, -1, -1);
    HuWinMesSet(priceWindow, 0x3D3, -1, -1);
    while (TRUE) {
        if (HuWinStatGet(nameWindow) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        if (!(Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model))) {
            break;
        }
        HuPrcVSleep();
    }
    if (top == 0) {
        espDispOff(mgLand_ShopArrowSpr[0]);
    } else {
        espDispOn(mgLand_ShopArrowSpr[0]);
    }
    if (top >= mgLand_TypeToBuyCount[mgLand_ShopType] - 3) {
        espDispOff(mgLand_ShopArrowSpr[1]);
    } else {
        espDispOn(mgLand_ShopArrowSpr[1]);
    }
    HuWinDispOn(nameWindow);
    HuWinDispOn(priceWindow);
    espDispOn(mgLand_ShopCursorSpr[0]);
    espDispOn(mgLand_ShopCursorSpr[1]);
}

// Writes three lines of names and prices.
void mgLand_ShopListWrite(s16 nameWindow, s16 priceWindow, s16 category, s16 top) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (top + i >= mgLand_TypeToBuyCount[category]) {
            HuWinInsertMesSetStrip(nameWindow, (u32)"", i);
            HuWinInsertMesSetStrip(priceWindow, (u32)"", i);
        } else {
            HuWinInsertMesSetStrip(nameWindow, mgLand_TypeToBuyList[category][top + i] + 0x3D9, i);
            sprintf((char *)mgLand_ShopPriceText[i], "%3d", mgLand_PriceTbl[mgLand_TypeToBuyList[category][top + i]]);
            strcpy((char *)mgLand_ShopPriceTextSel[i], (char *)mgLand_ShopPriceText[i]);
            if (mgLand_ShopPriceText[i][0] == ' ') {
                mgLand_ShopPriceText[i][0] = 0x1A;
            }
            HuWinInsertMesSetStrip(priceWindow, (u32)mgLand_ShopPriceText[i], i);
            if (GwCommon.totalCoins < mgLand_PriceTbl[mgLand_TypeToBuyList[category][top + i]]) {
                HuWinInsertMesColSet(nameWindow, i, 2);
                HuWinInsertMesColSet(priceWindow, i, 2);
            }
        }
    }
}

// Counts the minigames that are bought and those that can be bought.
void mgLand_GamesCount(void) {
    s16 i;
    s16 type;

    for (i = 0; i < 9; i++) {
        mgLand_TypeToBuyCount[i] = mgLand_TypeTotal[i] = mgLand_TypeBoughtCount[i] = 0;
    }
    mgLand_GameToBuyCount = mgLand_GameBoughtCount = mgLand_GameTotal = mgLand_GameUnlockCount = 0;
    for (i = 0; i < 72; i++) {
        if (mgLand_PriceTbl[i] != 0) {
            type = mgInfoTbl[i].type;
            if (GWMgUnlockCheck(i) != 0) {
                if (GWMgPlayedCheck(i) != 0) {
                    mgLand_TypeBoughtList[type][mgLand_TypeBoughtCount[type]] = i;
                    mgLand_TypeBoughtCount[type]++;
                    mgLand_GameBoughtCount++;
                } else {
                    mgLand_TypeToBuyList[type][mgLand_TypeToBuyCount[type]] = i;
                    mgLand_TypeToBuyCount[type]++;
                    mgLand_GameToBuyCount++;
                }
                mgLand_GameUnlockCount++;
            }
            mgLand_GameTotal++;
            mgLand_TypeTotal[type]++;
        }
    }
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        mgLand_TypeBoughtList[MG_TYPE_1VS3][mgLand_TypeBoughtCount[MG_TYPE_1VS3]] = MG_RAINBOW_RUN;
        mgLand_TypeBoughtCount[MG_TYPE_1VS3]++;
        mgLand_GameBoughtCount++;
        mgLand_GameUnlockCount++;
        mgLand_GameTotal++;
        mgLand_TypeTotal[MG_TYPE_1VS3]++;
    }
    if (GWMgPlayedCheck(MG_DUNGEON_DASH) != 0) {
        mgLand_TypeBoughtList[MG_TYPE_2VS2][mgLand_TypeBoughtCount[MG_TYPE_2VS2]] = MG_DUNGEON_DASH;
        mgLand_TypeBoughtCount[MG_TYPE_2VS2]++;
        mgLand_GameBoughtCount++;
        mgLand_GameUnlockCount++;
        mgLand_GameTotal++;
        mgLand_TypeTotal[MG_TYPE_2VS2]++;
    }
}

// The same, but the count of the bought ones is without two special minigames.
void mgLand_BoughtCountSet(void) {
    mgLand_GamesCount();
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        mgLand_GameBoughtCount--;
    }
    if (GWMgPlayedCheck(MG_DUNGEON_DASH) != 0) {
        mgLand_GameBoughtCount--;
    }
}

// Removes the shop and goes back to the island.
void mgLand_ShopExit(void) {
    s16 i;

    if (mgLand_ExitF == 0) {
        HuAudSeqFadeOut(30);
        InitFadeOut(0, 8);
        while (TRUE) {
            if (WipeStatGet() == 0) {
                break;
            }
            HuPrcVSleep();
        }
        do {
            HuAudStateRefresh();
        } while (HuAudStat & HUAUD_STAT_FADEOUT);
    }
    for (i = 0; i < 5; i++) {
        espKill(mgLand_ShopTypeSpr[i]);
    }
    SprAnimKill(mgLand_ShopTypeAnim);
    espKill(mgLand_ShopPlateSpr);
    SprAnimKill(mgLand_ShopPlateAnim);
    for (i = 0; i < 5; i++) {
        espKill(mgLand_ShopTypeIconSpr[i]);
    }
    SprAnimKill(mgLand_ShopTypeIconAnim);
    espKill(mgLand_ShopArrowSpr[0]);
    SprAnimKill(mgLand_ShopArrowAnim[0]);
    espKill(mgLand_ShopArrowSpr[1]);
    SprAnimKill(mgLand_ShopArrowAnim[1]);
    espKill(mgLand_ShopCursorSpr[0]);
    espKill(mgLand_ShopCursorSpr[1]);
    SprAnimKill(mgLand_ShopCursorAnim);
    mgLand_CoinWinKill();
    mgLand_PictureKill();
    if (mgLand_ShopBoughtF != 0) {
        SLSaveSettings();
    }
    if (mgLand_ExitF != 0) {
        while (TRUE) {
            HuPrcVSleep();
        }
    }
    Hu3DFogSet(990, 1000, 255, 255, 255);
    mgLand_CameraNear = 500.0f;
    Hu3DCamSetPerspective(0, mgLand_CameraFov, mgLand_CameraNear, mgLand_CameraFar);
    mgLand_ModelSceneShow(mgLand_ModelTbl, 0);
    mgLand_CameraSet(3);
    Hu3DModelAttrChange(mgLand_StadiumModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    PlayMusic(50);
    InitFadeIn(0, 8);
}


// Creates the counter of the coins.
void mgLand_CoinWinCreate(u32 value) {
    s8 text[8];
    s16 i;

    mgLand_CoinIconAnim = espFileLoad(0x2E);
    mgLand_CoinIconSpr = InitEspriteSlot(mgLand_CoinIconAnim, 0, 1);
    espPosSet(mgLand_CoinIconSpr, 39, 24);
    mgLand_CoinNumAnim = espFileLoad(0x38);
    if (value > 99999) {
        value = 99999;
    }
    sprintf((char *)text, "%5d", value);
    for (i = 0; i < 5; i++) {
        mgLand_CoinNumSpr[i] = InitEspriteSlot(mgLand_CoinNumAnim, text[i] & 0xF, 0);
        espPosSet(mgLand_CoinNumSpr[i], i * 12 + 63, 24);
        if (text[i] < '0') {
            espDispOff(mgLand_CoinNumSpr[i]);
        } else {
            espDispOn(mgLand_CoinNumSpr[i]);
        }
    }
}

// Shows a number of coins.
void mgLand_CoinWinSet(u32 value) {
    s8 text[8];
    s16 i;

    if (value > 99999) {
        value = 99999;
    }
    sprintf((char *)text, "%5d", value);
    for (i = 0; i < 5; i++) {
        if (text[i] < '0') {
            espDispOff(mgLand_CoinNumSpr[i]);
        } else {
            espDispOn(mgLand_CoinNumSpr[i]);
            espImageSet(mgLand_CoinNumSpr[i], text[i] & 0xF);
        }
    }
}

// Removes the counter.
void mgLand_CoinWinKill(void) {
    s16 i;

    espKill(mgLand_CoinIconSpr);
    SprAnimKill(mgLand_CoinIconAnim);
    for (i = 0; i < 5; i++) {
        espKill(mgLand_CoinNumSpr[i]);
    }
    SprAnimKill(mgLand_CoinNumAnim);
}

// Places a model behind a point on the screen.
void mgLand_ModelScreenPosSet(s16 index, s16 model, Vec2f *screen, f32 depth) {
    CameraPose *pose = &mgLand_ViewWork[index];
    Vec pos;

    mgLand_ScreenToWorld(index, depth, screen, &pos);
    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(model, pose->rot.x, pose->rot.y, pose->rot.z);
}

// Before Driver's Ed: the player chooses a character.
void mgLand_CharacterMain(void) {
    s16 size[2];
    s16 window;
    s16 i;

    Hu3DBGColorSet(0, 0, 0);
    mgLand_ModelListCreate(mgLand_CharacterModelTbl);
    mgLand_ModelSceneShow(mgLand_CharacterModelTbl, 0);
    omAddPrcObj(mgLand_CursorProc, 0x3F00, 0x800, 0);
    mgLand_CursorTableSet((CursorPlace *)mgLand_CursorPlaceBuf);
    mgLand_CameraSet(7);
    mgLand_BackgroundStopF = 0;
    mgLand_CharacterDoneF = 0;
    mgLand_SceneModelTop = 0;
    mgLand_BackgroundSpeed = 60.0f;
    omAddPrcObj(mgLand_BackgroundProc, 0x3F00, 0x800, 0);
    mgLand_PlayerModelCount = 0;
    for (i = 0; i < 6; i++) {
        omAddPrcObj(mgLand_PlayerModelProc, 0x3F00, 0x800, 0);
    }
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuWinMesRangeSizeGet(size, 0x3D6, 0x3D8);
    window = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 204, size[0], size[1], 0);
    HuWinPadMaskSet(window, 1 << mgLand_ControlPort);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinPortraitOpen(window);
    mgLand_CharacterAgainF = 0;
    while (TRUE) {
        HuWinMesSet(window, 0x3D6, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        if (mgLand_CharacterSelect() == 0) {
            HuWinPortraitClose(window, 0);
            HuAudSeqFadeOut(40);
            HuAudFXFadeOutAll(40);
            InitFadeOut(0, 20);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            HuPrcSleep(10);
            mgLand_ExitReadyF = 1;
            mgLand_ExitMode = 1;
            mgLand_NextOvl = OVL_MINIGAME_LAND;
            mgLand_NextEvent = 2;
            mgLand_ExitF = 1;
            while (TRUE) {
                HuPrcVSleep();
            }
        }
        HuWinMesSet(window, 0x3D7, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        if (HuWinChoiceWait(window, 0, 0) == 0) {
            break;
        }
        mgLand_CharacterAgainF = 1;
    }
    HuWinMesSet(window, 0x3D8, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    HuWinPortraitClose(window, 0);
    HuWinKill(window);
    mgLand_CharacterDoneF = 1;
    HuPrcSleep(10);
    mgLand_BackgroundSpeed *= 1.5f;
    while (TRUE) {
        if (HmfModelData[mgLand_Models[4]].pos.z < 4000.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xAD);
    HuAudSeqFadeOut(120);
    mgLand_CameraMoveExec(8, 30, 1, (void *)-1);
    HuPrcSleep(10);
    mgLand_CameraMoveExec(9, 20, 2, (void *)-1);
    while (TRUE) {
        if (HmfModelData[mgLand_Models[4]].pos.z < 350.0f) {
            break;
        }
        HuPrcVSleep();
    }
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 15);
    RepeatVibrator(mgLand_ControlPort, 2, 3, 10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    RepeatVibrator(mgLand_ControlPort, 2, 2, 20);
    HuPrcSleep(30);
    mgLand_ExitReadyF = 1;
    for (i = 1; i < 4; i++) {
        gPlayers[i].group = 1;
    }
    gPlayers[0].group = 0;
    gPlayers[0].port = mgLand_ControlPort;
    gPlayers[0].flags = 0;
    GwSystem.current_player_index = 0;
    GwSystem.chosenMinigameIndex = MG_DRIVERS_ED + 1;
    mgLand_ExitMode = 2;
    mgLand_NextOvl = OVL_MINIGAME_ENTER;
    omOvlHisChg(0, OVL_MINIGAME_LAND, 2, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_1);
    mgLand_ExitF = 1;
    GwSystem.show_minigame_explanations = 0;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Choice of the character; FALSE after B.
s32 mgLand_CharacterSelect(void) {
    s16 anims[6];
    s16 sprites[6];
    Vec pos;
    s16 i;
    s16 j;
    s16 next;
    s16 result;
    s16 model;
    s16 panel;
    s16 panelAnim;
    s16 cursorAnim;
    s16 cursor;
    f32 dir;

    model = mgLand_Models[24];
    if (mgLand_CharacterAgainF == 0) {
        Hu3DMotionSet(model, mgLand_Motions[25]);
    } else {
        Hu3DMotionSet(model, mgLand_Motions[26]);
    }
    Hu3DMotionTimeSet(model, 30.0f);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosGet(model, &pos);
    panelAnim = espFileLoad(0x90084);
    panel = InitEspriteSlot(panelAnim, 0, 1);
    espTPLvlSet(panel, 0x100);
    espPosSet(panel, -100, -100);
    for (i = 0; i < 6; i++) {
        anims[i] = espFileLoad(mgLand_CharacterFaceFile[i]);
        sprites[i] = InitEspriteSlot(anims[i], 0, 1);
        espTPLvlSet(sprites[i], 0x100);
        espPosSet(sprites[i], -100, -100);
        if (i & 1) {
            HuPrcVSleep();
        }
        mgLand_PlayerModelMove(i, 0.0f, 0.0f, -300.0f);
    }
    HuPrcVSleep();
    cursorAnim = espFileLoad(0x90093);
    cursor = InitEspriteSlot(cursorAnim, 0, 1);
    espTPLvlSet(cursor, 0x80);
    espDispOff(cursor);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    HuAudFXPlay(0xAC);
    dir = mgLand_CharacterAgainF == 0 ? 1.0f : -1.0f;
    for (j = 0; j < 20; j++) {
        HmfModelData[model].pos.z = pos.z + (1.0f - sindf(j * 4.5f)) * 600.0f * dir;
        if (j == 15) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
        }
        mgLand_EspHookPosSet(model, panel, "c_panel");
        for (i = 0; i < 6; i++) {
            mgLand_CharacterSprPosSet(sprites[i], i);
        }
        HuPrcVSleep();
    }
    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        mgLand_EspHookPosSet(model, panel, "c_panel");
        for (i = 0; i < 6; i++) {
            mgLand_CharacterSprPosSet(sprites[i], i);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0xB1);
    Hu3DMotionSet(model, mgLand_Motions[24]);
    while (Hu3DMotionTimeGet(model) < 30.0f) {
        mgLand_EspHookPosSet(model, panel, "c_panel");
        for (i = 0; i < 6; i++) {
            mgLand_CharacterSprPosSet(sprites[i], i);
            mgLand_PlaceSprSet(i, sprites[i], 10, -6);
        }
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    mgLand_CursorSpeedSet(5);
    mgLand_PlacesClear();
    mgLand_CursorJump(0);
    mgLand_PlaceNo = 0;
    mgLand_CursorDispF = 1;
    HuPrcSleep(5);
    while (TRUE) {
        if (ABS(HuPadStkX[mgLand_ControlPort]) > 30 || ABS(HuPadStkY[mgLand_ControlPort]) > 30) {
            next = mgLand_PlaceNextGet(mgLand_PlaceNo, 6, -HuPadStkX[mgLand_ControlPort], HuPadStkY[mgLand_ControlPort]);
            if (next != -1) {
                mgLand_CursorPlaceSet(next);
                HuPrcSleep(6);
                mgLand_PlaceNo = next;
            }
        }
        if (HuPadBtnDown[mgLand_ControlPort] & A_BUTTON) {
            HuAudFXPlay(mgLand_PlaceNo + 0x107);
            HuAudFXPlay(2);
            RepeatVibrator(mgLand_ControlPort, 2, 3, 10);
            espAnimFrameSet(sprites[mgLand_PlaceNo], 1, 0);
            espAnimTypeSet(sprites[mgLand_PlaceNo], 1);
            mgLand_PlayerModelMove(mgLand_PlaceNo, 0.0f, 0.0f, 0.0f);
            mgLand_CursorDispF = 0;
            mgLand_SpriteFollow(cursor, sprites[mgLand_PlaceNo]);
            espDispOn(cursor);
            result = 1;
            gPlayers[0].character = mgLand_PlaceNo;
            break;
        }
        if (HuPadBtnDown[mgLand_ControlPort] & B_BUTTON) {
            HuAudFXPlay(4);
            mgLand_CursorDispF = 0;
            result = 0;
            break;
        }
        for (i = 0; i < 6; i++) {
            if (mgLand_PlaceNo != i) {
                espAnimFrameSet(sprites[i], 0, 0);
            } else {
                espAnimFrameSet(sprites[i], 1, 0);
            }
            espAnimTypeSet(sprites[i], 1);
        }
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionSpeedSet(model, 2.0f);
    HuAudFXPlay(0xB1);
    if (result) {
        for (j = 0; j < 15; j++) {
            mgLand_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                mgLand_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < 4; i++) {
                mgLand_SpriteFollow(cursor, sprites[mgLand_PlaceNo]);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, mgLand_Motions[25]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (j = 0; j < 10; j++) {
            HmfModelData[model].pos.z = pos.z - j * 100;
            mgLand_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                mgLand_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < 4; i++) {
                mgLand_SpriteFollow(cursor, sprites[mgLand_PlaceNo]);
            }
            HuPrcVSleep();
        }
    } else {
        for (j = 0; j < 15; j++) {
            mgLand_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                mgLand_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < 4; i++) {
                mgLand_SpriteFollow(cursor, sprites[mgLand_PlaceNo]);
            }
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, mgLand_Motions[26]);
        Hu3DMotionSpeedSet(model, 1.5f);
        for (j = 0; j < 11; j++) {
            HmfModelData[model].pos.z = pos.z + (1.0f - cosdf(j * 9.0f)) * 600.0f;
            mgLand_EspHookPosSet(model, panel, "c_panel");
            for (i = 0; i < 6; i++) {
                mgLand_CharacterSprPosSet(sprites[i], i);
            }
            for (i = 0; i < 4; i++) {
                mgLand_SpriteFollow(cursor, sprites[mgLand_PlaceNo]);
            }
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    espKill(panel);
    SprAnimKill(panelAnim);
    for (i = 0; i < 6; i++) {
        espKill(sprites[i]);
        SprAnimKill(anims[i]);
    }
    SprAnimKill(cursorAnim);
    espKill(cursor);
    mgLand_ModelPoseSet(mgLand_CharacterModelTbl, 24, model);
    return result;
}

// Places a face on the panel.
void mgLand_CharacterSprPosSet(s16 sprite, s16 index) {
    espPosSet(sprite, mgLand_CharacterPos[index][0] + mgLand_HookPos.x - 68.0f, mgLand_CharacterPos[index][1] + mgLand_HookPos.y - 3.0f);
}

// Places a sprite on another one.
void mgLand_SpriteFollow(s16 sprite, s16 index) {
    EspData *data = &espData[index];

    espPosSet(sprite, data->x, data->y);
}

// Moves the figure of a character to its goal.
void mgLand_PlayerModelProc(void) {
    ModelMoveWork *work;
    Vec *pos;
    Vec *target;
    s16 index;
    s16 model;
    s16 shadow;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    mgLand_PlayerModels[mgLand_PlayerModelCount] = HuMemAllocTag(sizeof(ModelMoveWork), OM_OBJ_TAG);
    work = mgLand_PlayerModels[mgLand_PlayerModelCount];
    index = mgLand_PlayerModelCount++;
    work->index = index;
    pos = &work->pos;
    target = &work->target;
    model = mgLand_Models[index * 3 + 6];
    shadow = mgLand_Models[index * 3 + 8];
    Hu3DMatColScale = 0.1f;
    Hu3DAmbColScale = 0.3f;
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    Hu3DModelLightCreate(model, 1);
    Hu3DModelLightColorSet(model, 255, 255, 192);
    Hu3DModelLightDirSet(model, 0.0f, 100.0f, 0.0f);
    Hu3DAmbColScale = 1.0f;
    Hu3DMatColScale = 1.0f;
    Hu3DMotionSet(model, mgLand_Motions[index * 3 + 7]);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(model, 0.0f, 0.0f, -300.0f);
    Hu3DModelPosSet(shadow, 0.0f, 0.0f, -300.0f);
    Hu3DModelPosGet(model, pos);
    work->target = work->pos;
    while (TRUE) {
        if (pos->z < 250.0f && pos->z > -250.0f) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(shadow, HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(shadow, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (pos->x != target->x || pos->y != target->y || pos->z != target->z) {
            dx = target->x - pos->x;
            dy = target->y - pos->y;
            dz = target->z - pos->z;
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist < work->speed) {
                work->pos = work->target;
            } else {
                pos->x += dx / dist * work->speed;
                pos->y += dy / dist * work->speed;
                pos->z += dz / dist * work->speed;
            }
            work->speed += 0.5f;
        }
        Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
        Hu3DModelPosSet(shadow, pos->x, 0.0f, pos->z);
        HuPrcVSleep();
    }
}

// Sends a figure to a place.
void mgLand_PlayerModelMove(s16 index, f32 x, f32 y, f32 z) {
    mgLand_PlayerModels[index]->target.x = x;
    mgLand_PlayerModels[index]->target.y = y;
    mgLand_PlayerModels[index]->target.z = z;
    mgLand_PlayerModels[index]->speed = 5.0f;
}

// Lets the parts of the background pass by.
void mgLand_BackgroundProc(void) {
    f32 z[8];
    s16 i;
    s16 model;
    Vec *pos;
    s16 stopped = FALSE;

    z[0] = -3000.0f;
    z[1] = -1000.0f;
    z[2] = 1000.0f;
    z[3] = 3000.0f;
    z[4] = 3000.0f;
    z[5] = 0.0f;
    Hu3DModelAttrChange(mgLand_Models[mgLand_SceneModelTop + 4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(mgLand_Models[mgLand_SceneModelTop + 5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    while (TRUE) {
        for (i = 0; i < 6; i++) {
            model = mgLand_Models[mgLand_SceneModelTop + i];
            pos = &mgLand_CharacterModelTbl[mgLand_SceneModelTop + i].pos;
            z[i] -= mgLand_BackgroundSpeed;
            if (z[i] < -3000.0f && !stopped) {
                z[i] += 8000.0f;
            }
            if (z[i] > 5000.0f && !stopped) {
                z[i] -= 8000.0f;
            }
            Hu3DModelPosSet(model, pos->x * 0.5f, pos->y * 0.5f, z[i] * 0.5f);
        }
        if (mgLand_BackgroundStopF != 0) {
            if (mgLand_BackgroundSpeed <= 0.0f && !stopped) {
                stopped = TRUE;
                mgLand_BackgroundEndF = 1;
                z[0] -= (s16)(z[0] / 2000.0f) * 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop]].pos.z = z[0] * 0.5f;
                if (z[0] <= 0.0f) {
                    z[3] = z[0] + 2000.0f;
                    HmfModelData[mgLand_Models[mgLand_SceneModelTop + 3]].pos.z = z[3] * 0.5f;
                } else {
                    Hu3DModelAttrChange(mgLand_Models[mgLand_SceneModelTop + 3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                z[1] = z[0] - 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 1]].pos.z = z[1] * 0.5f;
                z[2] = z[1] - 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 2]].pos.z = z[2] * 0.5f;
                z[5] = z[2] - 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 5]].pos.z = z[5] * 0.5f;
                Hu3DModelAttrChange(mgLand_Models[mgLand_SceneModelTop + 5], HU3D_ATTR_DISPOFF, 0);
            }
        }
        if (mgLand_CharacterDoneF != 0 && !stopped) {
            stopped = TRUE;
            mgLand_BackgroundEndF = 1;
            z[0] -= (s16)(z[0] / 2000.0f) * 2000.0f;
            HmfModelData[mgLand_Models[mgLand_SceneModelTop]].pos.z = z[0] * 0.5f;
            if (z[0] >= 0.0f) {
                z[3] = z[0] - 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 3]].pos.z = z[3] * 0.5f;
                z[1] = z[0] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 1]].pos.z = z[1] * 0.5f;
                z[2] = z[1] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 2]].pos.z = z[2] * 0.5f;
                z[4] = z[2] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 4]].pos.z = z[4] * 0.5f;
            } else {
                z[1] = z[0] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 1]].pos.z = z[1] * 0.5f;
                z[2] = z[1] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 2]].pos.z = z[2] * 0.5f;
                z[3] = z[2] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 3]].pos.z = z[3] * 0.5f;
                z[4] = z[3] + 2000.0f;
                HmfModelData[mgLand_Models[mgLand_SceneModelTop + 4]].pos.z = z[4] * 0.5f;
            }
            Hu3DModelAttrChange(mgLand_Models[mgLand_SceneModelTop + 4], HU3D_ATTR_DISPOFF, 0);
        }
        HuPrcVSleep();
    }
}
