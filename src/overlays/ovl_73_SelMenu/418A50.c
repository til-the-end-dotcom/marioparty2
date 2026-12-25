/*
 * The debug menu for minigames. include/overlays/ovl_73.h describes its screens. Overlay 00 is another version of it.
 */
#include "common.h"
#include "types.h"
#include "engine/debug.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/save.h"
#include "game/util.h"
#include "game/wipe.h"
#include "libfuncs.h"
#include "overlays/ovl_73.h"
#include "game/sysflag.h"
#include "game/coaster.h"

// Overlay entry: pays out the last game's coins, then loads the menu.
void selMenu_OverlayMain(void) {
    omObjData *obj;
    s32 i;
    u16 slot;

    selMenu_StartF = 0;
    _SetFlag(FLAG_DEBUG_MENU);
    GwSystem.show_minigame_explanations = 0;
    if (omPrevOvlMain < 0x47) {
        for (i = 0; i < 4; i++) {
            gPlayers[i].coins += gPlayers[i].coins_mg;
            if (gPlayers[i].coins >= 1000) {
                gPlayers[i].coins = 999;
            }
            if (gPlayers[i].coins < 0) {
                gPlayers[i].coins = 0;
            }
            gPlayers[i].coins_mg = 0;
        }
    }
    omInitObjMan(50, 0);
    selMenu_SetCamera(2300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0x60, 0x60, 0x10);
    HmfLightDirSet(1, 100.0f, -100.0f, 100.0f);
    omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omAddObj(0, 0, 0, -1, (omObjFunc)selMenu_UpdateInput);
    omAddObj(1, 0, 0, -1, selMenu_Init);
    omMakeGroup(0, 0x20);
    obj = omAddObj(10, 1, 0x50, -1, NULL);
    for (i = 0; i < 6; i++) {
        selMenu_CharModels[i] = ModelRead3(CharFileNoTbl[i].motionDir | CharFileNoTbl[i].model[0], 0x69D);
        HmfModelData[selMenu_CharModels[i]].motionAttr |= 2;
        MotionRead(obj, 0, CharFileNoTbl[i].motionDir);
        selMenu_IdleMotions[i] = obj->motion[0];
        MotionRead(obj, 1, CharFileNoTbl[i].motionDir | 0x4F);
        selMenu_ReadyMotions[i] = obj->motion[1];
    }
    omDelObj(obj);
    for (i = 0; i < 4; i++) {
        selMenu_PrevStickY[i] = 0;
        selMenu_PrevStickX[i] = 0;
    }
    selMenu_BackSprId = espFileLoad(0x3A000D);
    espFilePaletteScale(selMenu_BackSprId, 0.3f, 0.3f, 0.3f);
    for (i = 0; i < 35; i++) {
        slot = InitEspriteSlot(selMenu_BackSprId, i % 6, 1);
        espDispOn(slot);
        espPriSet(slot, 0xFFFF);
        espAttrSet(slot, 0x4000);
        espTPLvlSet(slot, 0xFF);
        espPosSet(slot, (i % 7) * 48, (i / 7) * 48);
    }
    selMenu_CursorSprId = espFileLoad(0xE);
    selMenu_CursorSlot = InitEspriteSlot(selMenu_CursorSprId, 0, 1);
    espDispOn(selMenu_CursorSlot);
    espPosSet(selMenu_CursorSlot, 0x80, 0x80);
    espScaleSet(selMenu_CursorSlot, 0.25f, 0.25f);
    for (i = 0; i < 40; i++) {
        selMenu_SparkleSlots[i] = -1;
    }
    selMenu_SparkleSprId = espFileLoad(0x14);
    for (i = 0; i < 4; i++) {
        selMenu_RepeatTimer[i] = 0;
        selMenu_RepeatWait[i] = 0;
        selMenu_RepeatDir[i] = 0;
    }
    InitFadeIn(0xFF, 16);
    PlayMusic(rand8() & 7);
}

// Sets the camera zoom, rotation and center.
void selMenu_SetCamera(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
}

// Turns buttons and stick into selMenu_Input, with key repeat.
void selMenu_UpdateInput(void) {
    s32 i;
    s32 stickAbs;
    s8 stickX;
    s8 stickY;

    for (i = 0; i < 4; i++) {
        selMenu_Input[i] = 0;
        if (!HuGetPadInserted(i) || WipeStatGet() == 1) {
            continue;
        }
        stickX = HuPadStkX[i];
        stickY = HuPadStkY[i];
        if (HuPadBtnDown[i] & (U_JPAD | U_CBUTTONS)) {
            selMenu_Input[i] |= INPUT_UP;
        }
        if (HuPadBtnDown[i] & (D_JPAD | D_CBUTTONS)) {
            selMenu_Input[i] |= INPUT_DOWN;
        }
        if (HuPadBtnDown[i] & (L_JPAD | L_CBUTTONS)) {
            selMenu_Input[i] |= INPUT_LEFT;
        }
        if (HuPadBtnDown[i] & (R_JPAD | R_CBUTTONS)) {
            selMenu_Input[i] |= INPUT_RIGHT;
        }
        if (stickY < -10) {
            stickAbs = selMenu_PrevStickY[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                selMenu_Input[i] |= INPUT_DOWN;
            }
        }
        if (stickY > 10) {
            stickAbs = selMenu_PrevStickY[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                selMenu_Input[i] |= INPUT_UP;
            }
        }
        if (stickX < -10) {
            stickAbs = selMenu_PrevStickX[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                selMenu_Input[i] |= INPUT_LEFT;
            }
        }
        if (stickX > 10) {
            stickAbs = selMenu_PrevStickX[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                selMenu_Input[i] |= INPUT_RIGHT;
            }
        }
        selMenu_PrevStickX[i] = stickX;
        selMenu_PrevStickY[i] = stickY;
        if (HuPadBtnDown[i] & Z_TRIG) {
            selMenu_Input[i] |= INPUT_OPTION;
        }
        if ((HuPadBtn[i] & (U_JPAD | U_CBUTTONS)) || stickY > 10) {
            if (selMenu_RepeatDir[i] & INPUT_UP) {
                selMenu_RepeatTimer[i]++;
                if (selMenu_RepeatTimer[i] >= 16) {
                    selMenu_RepeatTimer[i] = 15;
                }
            } else {
                selMenu_RepeatTimer[i] = 0;
            }
            if (selMenu_RepeatDir[i] != INPUT_UP) {
                selMenu_RepeatWait[i] = 0;
                selMenu_RepeatTimer[i] = 0;
            }
            selMenu_RepeatDir[i] = INPUT_UP;
            if (selMenu_RepeatTimer[i] == 15) {
                if (selMenu_RepeatWait[i] == 0) {
                    selMenu_Input[i] |= INPUT_UP;
                    selMenu_RepeatWait[i] = 2;
                } else {
                    selMenu_RepeatWait[i]--;
                }
            }
        } else if ((HuPadBtn[i] & (D_JPAD | D_CBUTTONS)) || stickY < -10) {
            if (selMenu_RepeatDir[i] & INPUT_DOWN) {
                selMenu_RepeatTimer[i]++;
                if (selMenu_RepeatTimer[i] >= 16) {
                    selMenu_RepeatTimer[i] = 15;
                }
            } else {
                selMenu_RepeatTimer[i] = 0;
            }
            if (selMenu_RepeatDir[i] != INPUT_DOWN) {
                selMenu_RepeatWait[i] = 0;
                selMenu_RepeatTimer[i] = 0;
            }
            selMenu_RepeatDir[i] = INPUT_DOWN;
            if (selMenu_RepeatTimer[i] == 15) {
                if (selMenu_RepeatWait[i] == 0) {
                    selMenu_Input[i] |= INPUT_DOWN;
                    selMenu_RepeatWait[i] = 2;
                } else {
                    selMenu_RepeatWait[i]--;
                }
            }
        } else if ((HuPadBtn[i] & (L_JPAD | L_CBUTTONS)) || stickX < -10) {
            if (selMenu_RepeatDir[i] & INPUT_LEFT) {
                selMenu_RepeatTimer[i]++;
                if (selMenu_RepeatTimer[i] >= 16) {
                    selMenu_RepeatTimer[i] = 15;
                }
            } else {
                selMenu_RepeatTimer[i] = 0;
            }
            if (selMenu_RepeatDir[i] != INPUT_LEFT) {
                selMenu_RepeatWait[i] = 0;
                selMenu_RepeatTimer[i] = 0;
            }
            selMenu_RepeatDir[i] = INPUT_LEFT;
            if (selMenu_RepeatTimer[i] == 15) {
                if (selMenu_RepeatWait[i] == 0) {
                    selMenu_Input[i] |= INPUT_LEFT;
                    selMenu_RepeatWait[i] = 2;
                } else {
                    selMenu_RepeatWait[i]--;
                }
            }
        } else if ((HuPadBtn[i] & (R_JPAD | R_CBUTTONS)) || stickX > 10) {
            if (selMenu_RepeatDir[i] & INPUT_RIGHT) {
                selMenu_RepeatTimer[i]++;
                if (selMenu_RepeatTimer[i] >= 16) {
                    selMenu_RepeatTimer[i] = 15;
                }
            } else {
                selMenu_RepeatTimer[i] = 0;
            }
            if (selMenu_RepeatDir[i] != INPUT_RIGHT) {
                selMenu_RepeatWait[i] = 0;
                selMenu_RepeatTimer[i] = 0;
            }
            selMenu_RepeatDir[i] = INPUT_RIGHT;
            if (selMenu_RepeatTimer[i] == 15) {
                if (selMenu_RepeatWait[i] == 0) {
                    selMenu_Input[i] |= INPUT_RIGHT;
                    selMenu_RepeatWait[i] = 2;
                } else {
                    selMenu_RepeatWait[i]--;
                }
            }
        } else {
            selMenu_RepeatTimer[i] = 0;
        }
        if (HuPadBtnDown[i] & A_BUTTON) {
            selMenu_Input[i] |= INPUT_OK;
        }
        if (HuPadBtnDown[i] & B_BUTTON) {
            selMenu_Input[i] |= INPUT_CANCEL;
        }
        if (HuPadBtnDown[i] & START_BUTTON) {
            selMenu_Input[i] |= INPUT_START;
        }
        if ((HuPadBtn[i] & (L_TRIG | R_TRIG)) == (L_TRIG | R_TRIG)) {
            omOvlReturnEx(0);
            return;
        }
    }
}

// Sets the starting page and cursor (the last game played, if any), then shows the list.
void selMenu_Init(omObjData *obj) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        selMenu_CharUsedF[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        gPlayers[i].character = i;
        selMenu_InitCharNo[i] = i;
        selMenu_ReadyF[i] = 0;
        selMenu_CharRotY[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i)) {
            selMenu_CharUsedF[i] = 1;
        }
    }
    selMenu_Category = -1;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (selMenu_GameTbl[i * 10 + j].state != 1) {
                break;
            }
        }
        if (j == 10) {
            selMenu_CategoryCursor[i] = -1;
        } else {
            selMenu_CategoryCursor[i] = j;
        }
    }
    selMenu_MoveCategory(1);
    if (omPrevOvlMain != 999) {
        for (i = 0; i < 100; i++) {
            if (selMenu_GameTbl[i].ovl == omPrevOvlMain) {
                selMenu_Category = i / 10;
                selMenu_Game = i % 10;
                selMenu_CategoryCursor[selMenu_Category] = selMenu_Game;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        selMenu_PlayerSetup[i] = gPlayers[i];
    }
    selMenu_SetDefaultGroups();
    obj->func = selMenu_UpdateGameList;
}

// Draws the current page and handles its input.
void selMenu_UpdateGameList(omObjData *obj) {
    SelmenuGame *game;
    u16 *colors;
    s32 i;
    s32 x;

    rand8();
    game = &selMenu_GameTbl[selMenu_Category * 10];
    for (i = 0; i < 10; i++, game++) {
        sprintf(omDbgStrBuf, game->name);
        // Unused in the game: the length of the name is worked out and then replaced.
        x = strlen(omDbgStrBuf);
        x = 0x40;
        colors = (selMenu_GameTbl[selMenu_Category * 10 + i].state == 0) ? selMenu_TextColors[0] : selMenu_TextColors[1];
        if (selMenu_Game == i) {
            selMenu_DrawShadowText(x, (i + 10) * 9, omDbgStrBuf, colors[1], colors[0]);
        } else {
            selMenu_DrawShadowText(x, (i + 10) * 9, omDbgStrBuf, colors[0], 0);
        }
    }
    sprintf(omDbgStrBuf, selMenu_CategoryFmt, selMenu_Category + 1, 10);
    selMenu_DrawShadowText(0x80, 0x40, omDbgStrBuf, 0xF, 7);
    sprintf(omDbgStrBuf, selMenu_ModeFmt, selMenu_ModeNames[selMenuMode]);
    selMenu_DrawShadowText(0x80, 0x48, omDbgStrBuf, 0xE, 6);
    espPosSet(selMenu_CursorSlot, 0x3C, (selMenu_Game + 11) * 9 - 1);
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 0) {
            continue;
        }
        if ((selMenu_Input[i] & (INPUT_OK | INPUT_START)) && selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].state == 0) {
            if (selMenu_CharSelectF == 0) {
                omAddObj(2, 0, 0, -1, selMenu_StartCharSelect);
                selMenu_CharSelectF = 1;
                espDispOff(selMenu_CursorSlot);
                obj->func = (omObjFunc)selMenu_UpdateTitleAnim;
                selMenu_PlaySound(1);
            }
        } else if (selMenu_Input[i] & INPUT_UP) {
            selMenu_MoveGameCursor(-1);
            selMenu_SetDefaultGroups();
            selMenu_PlaySound(0);
        } else if (selMenu_Input[i] & INPUT_DOWN) {
            selMenu_MoveGameCursor(1);
            selMenu_SetDefaultGroups();
            selMenu_PlaySound(0);
        } else if (selMenu_Input[i] & INPUT_LEFT) {
            selMenu_MoveCategory(-1);
            selMenu_SetDefaultGroups();
            selMenu_PlaySound(4);
        } else if (selMenu_Input[i] & INPUT_RIGHT) {
            selMenu_MoveCategory(1);
            selMenu_SetDefaultGroups();
            selMenu_PlaySound(4);
        } else if (selMenu_Input[i] & INPUT_OPTION) {
            selMenu_SetupRow = 0;
            selMenu_SetupPlayer = 0;
            selMenu_SetupEditF = 0;
            obj->func = selMenu_UpdatePlayerSetup;
        } else if (HuPadBtnDown[i] & R_TRIG) {
            if (++selMenuMode >= 3) {
                selMenuMode = 0;
            }
        } else if (selMenu_Input[i] & INPUT_CANCEL) {
            espDispOff(selMenu_CursorSlot);
            obj->func = selMenu_UpdateSaveClear;
        }
    }
}

// Asks whether the save data may be cleared: A clears it, B goes back. Mario Party 3 has no such page.
void selMenu_UpdateSaveClear(omObjData *obj) {
    s32 i;

    rand8();
    sprintf(omDbgStrBuf, selMenu_ClearTitle);
    selMenu_DrawShadowText(0x60, 0x58, omDbgStrBuf, 0xE, 6);
    sprintf(omDbgStrBuf, selMenu_ClearYes);
    selMenu_DrawShadowText(0x70, 0x68, omDbgStrBuf, 0xD, 5);
    sprintf(omDbgStrBuf, selMenu_ClearNo);
    selMenu_DrawShadowText(0x70, 0x70, omDbgStrBuf, 0xD, 5);
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 0) {
            continue;
        }
        if (selMenu_Input[i] & INPUT_CANCEL) {
            espDispOn(selMenu_CursorSlot);
            obj->func = selMenu_UpdateGameList;
        } else if (selMenu_Input[i] & INPUT_OK) {
            GWInit();
            MBSaveCommonWrite();
            espDispOn(selMenu_CursorSlot);
            GWInitSaveData();
            MBSaveSettingsWrite();
            MBSaveBoardWrite();
            for (i = 0; i < 4; i++) {
                selMenu_PlayerSetup[i] = gPlayers[i];
            }
            selMenu_SetDefaultGroups();
            obj->func = selMenu_UpdateGameList;
        }
    }
}

// Player setup screen: control, group, COM level, coins, controller and board.
void selMenu_UpdatePlayerSetup(omObjData *obj) {
    SelmenuItem *item;
    s32 i;
    s32 j;
    u16 *colors;
    s32 x;
    s32 line;
    s32 y;

    rand8();
    sprintf(omDbgStrBuf, selMenu_SetupTitle);
    selMenu_DrawShadowText(0x70, 0x40, omDbgStrBuf, 0xF, 7);
    for (i = 0; i < 5; i++) {
        item = selMenu_SetupRows;
        if (i == 4) {
            if (selMenuMode == 2) {
                sprintf(omDbgStrBuf, selMenu_QuestLevelFmt, selMenu_QuestLevelNames[coasterWork.difficulty]);
            } else {
                sprintf(omDbgStrBuf, selMenu_BoardFmt, GwSystem.current_board_index);
            }
            colors = selMenu_TextColors[0];
            if (i == selMenu_SetupPlayer) {
                selMenu_DrawShadowText(0x80, 0x50, omDbgStrBuf, colors[1], colors[0]);
            } else {
                selMenu_DrawShadowText(0x80, 0x50, omDbgStrBuf, colors[0], 0);
            }
        } else {
            for (j = 0; j < 6; j++, item++) {
                x = (i % 2) * 144 + 40;
                y = ((i / 2) * 7 + (line = j + 12)) * 8;
                switch (j) {
                    case 0:
                        sprintf(omDbgStrBuf, item->fmt, i);
                        break;
                    case 1:
                        sprintf(omDbgStrBuf, item->fmt, selMenu_PlayerSetup[i].port, selMenu_ControlNames[selMenu_PlayerSetup[i].flags & 1]);
                        break;
                    case 2:
                        sprintf(omDbgStrBuf, item->fmt, selMenu_PlayerSetup[i].group);
                        break;
                    case 3:
                        sprintf(omDbgStrBuf, item->fmt, selMenu_LevelNames[selMenu_PlayerSetup[i].cpu_difficulty]);
                        break;
                    case 4:
                        sprintf(omDbgStrBuf, item->fmt, selMenu_PlayerSetup[i].coins);
                        break;
                    case 5:
                        sprintf(omDbgStrBuf, item->fmt, selMenu_PlayerSetup[i].port);
                        break;
                }
                switch (selMenu_SetupEditF) {
                    case 0:
                        if (j == 0) {
                            colors = selMenu_TextColors[0];
                            if (i == selMenu_SetupPlayer) {
                                selMenu_DrawShadowText(x, y, omDbgStrBuf, colors[1], colors[0]);
                            } else {
                                selMenu_DrawShadowText(x, y, omDbgStrBuf, colors[0], 0);
                            }
                        } else {
                            colors = selMenu_TextColors[1];
                            selMenu_DrawShadowText(x, y, omDbgStrBuf, colors[0], 0);
                        }
                        break;
                    case 1:
                        if (i == selMenu_SetupPlayer) {
                            colors = selMenu_TextColors[0];
                            if (j == selMenu_SetupRow) {
                                selMenu_DrawShadowText(x, y, omDbgStrBuf, colors[1], colors[0]);
                            } else {
                                selMenu_DrawShadowText(x, y, omDbgStrBuf, colors[0], 0);
                            }
                        } else {
                            colors = selMenu_TextColors[1];
                            selMenu_DrawShadowText(x, y, omDbgStrBuf, colors[0], 0);
                        }
                        break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) && (selMenu_Input[i] & INPUT_OPTION)) {
            obj->func = selMenu_UpdateGameList;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (!HuGetPadInserted(i)) {
            continue;
        }
        switch (selMenu_SetupEditF) {
            case 0:
                if (selMenu_SetupPlayer < 2 && (selMenu_Input[i] & INPUT_UP)) {
                    selMenu_SetupPlayer = 4;
                } else if (selMenu_SetupPlayer == 4 && (selMenu_Input[i] & INPUT_DOWN)) {
                    selMenu_SetupPlayer = 0;
                } else if (selMenu_SetupPlayer == 4 && (selMenu_Input[i] & INPUT_LEFT)) {
                    if (selMenuMode != 2) {
                        if (--GwSystem.current_board_index < 0) {
                            GwSystem.current_board_index = 6;
                        }
                    } else {
                        if (--coasterWork.difficulty < 0) {
                            coasterWork.difficulty = 2;
                        }
                    }
                } else if (selMenu_SetupPlayer == 4 && (selMenu_Input[i] & INPUT_RIGHT)) {
                    if (selMenuMode != 2) {
                        if (++GwSystem.current_board_index >= 7) {
                            GwSystem.current_board_index = 0;
                        }
                    } else {
                        if (++coasterWork.difficulty >= 3) {
                            coasterWork.difficulty = 0;
                        }
                    }
                } else if (selMenu_SetupPlayer != 4) {
                    if (selMenu_Input[i] & (INPUT_LEFT | INPUT_RIGHT)) {
                        selMenu_SetupPlayer ^= 1;
                    } else if (selMenu_Input[i] & (INPUT_UP | INPUT_DOWN)) {
                        selMenu_SetupPlayer ^= 2;
                    }
                    if (selMenu_Input[i] & INPUT_CANCEL) {
                        obj->func = selMenu_UpdateGameList;
                        return;
                    }
                    if (selMenu_Input[i] & INPUT_OK) {
                        selMenu_SetupEditF = 1;
                        return;
                    }
                    if (selMenu_Input[i] & INPUT_START) {
                        selMenu_ShuffleGroups();
                        selMenu_ShufflePads();
                    }
                }
                break;
            case 1:
                if (selMenu_Input[i] & INPUT_UP) {
                    if (--selMenu_SetupRow < 0) {
                        selMenu_SetupRow = 5;
                    }
                } else if (selMenu_Input[i] & INPUT_DOWN) {
                    if (++selMenu_SetupRow >= 6) {
                        selMenu_SetupRow = 0;
                    }
                }
                if (selMenu_Input[i] & INPUT_RIGHT) {
                    switch (selMenu_SetupRow) {
                        case 0:
                            break;
                        case 1:
                            selMenu_PlayerSetup[selMenu_SetupPlayer].flags ^= 1;
                            break;
                        case 2:
                            if (++selMenu_PlayerSetup[selMenu_SetupPlayer].group >= 4) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].group = 0;
                            }
                            break;
                        case 3:
                            if (++selMenu_PlayerSetup[selMenu_SetupPlayer].cpu_difficulty >= 4) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].cpu_difficulty = 0;
                            }
                            break;
                        case 4:
                            if (++selMenu_PlayerSetup[selMenu_SetupPlayer].coins >= 1000) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].coins = 0;
                            }
                            break;
                        case 5:
                            if (++selMenu_PlayerSetup[selMenu_SetupPlayer].port == 4) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].port = 0;
                            }
                            break;
                    }
                } else if (selMenu_Input[i] & INPUT_LEFT) {
                    switch (selMenu_SetupRow) {
                        case 0:
                            break;
                        case 1:
                            selMenu_PlayerSetup[selMenu_SetupPlayer].flags ^= 1;
                            break;
                        case 2:
                            if (selMenu_PlayerSetup[selMenu_SetupPlayer].group == 0) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].group = 3;
                            } else {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].group--;
                            }
                            break;
                        case 3:
                            if (selMenu_PlayerSetup[selMenu_SetupPlayer].cpu_difficulty == 0) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].cpu_difficulty = 3;
                            } else {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].cpu_difficulty--;
                            }
                            break;
                        case 4:
                            if (--selMenu_PlayerSetup[selMenu_SetupPlayer].coins < 0) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].coins = 999;
                            }
                            break;
                        case 5:
                            if (--selMenu_PlayerSetup[selMenu_SetupPlayer].port == 0xFF) {
                                selMenu_PlayerSetup[selMenu_SetupPlayer].port = 3;
                            }
                            break;
                    }
                } else if (selMenu_Input[i] & (INPUT_OK | INPUT_CANCEL)) {
                    selMenu_SetupEditF = 0;
                    selMenu_SetupRow = 0;
                    return;
                } else if (selMenu_Input[i] & INPUT_START) {
                    switch (selMenu_SetupRow) {
                        case 2:
                            selMenu_ShuffleGroups();
                            break;
                        case 5:
                            selMenu_ShufflePads();
                            break;
                    }
                }
                break;
        }
    }
    if (selMenu_SetupPlayer != 4) {
        x = (s16)(selMenu_SetupPlayer % 2) * 144;
        x += 40;
        y = ((selMenu_SetupPlayer / 2) * 7 + (line = selMenu_SetupRow + 12) + 1) * 8;
    } else {
        x = 0x80;
        y = 0x58;
    }
    espPosSet(selMenu_CursorSlot, x - 4, y);
}

// Raises the chosen game's name up the screen, with sparkles.
void selMenu_UpdateTitleAnim(void) {
    s32 i;
    s32 y;
    u32 x;
    s32 t;
    s32 trail2;
    s32 trail1;

    trail1 = 12;
    trail2 = 6;
    // NO-EFFECT-REVIEW: the do { } while (0) does nothing; without it trail2 is 6 in the sums below. Overlay 00 has the same.
    do {
        rand8();
    } while (0);
    sprintf(omDbgStrBuf, selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].name);
    x = (320 - strlen(omDbgStrBuf) * 8) / 2;
    y = (selMenu_Game + 10) * 9;
    if (y - selMenu_TitleRise > 48) {
        if (--selMenu_SparkleWait == 0) {
            selMenu_SparkleSlots[selMenu_SparkleNum] = InitEspriteSlot(selMenu_SparkleSprId, 0, 1);
            espAttrSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0x4000);
            espPriSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0x8000);
            espScaleSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0.75f, 0.75f);
            espSpeedSet(selMenu_SparkleSlots[selMenu_SparkleNum], 8.0f);
            espPosSet(selMenu_SparkleSlots[selMenu_SparkleNum], x, y - selMenu_TitleRiseLow[0] + trail2 + 8);
            espColorSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0xFF, 0xFF, 0xBE);
            selMenu_SparkleNum++;
            selMenu_SparkleSlots[selMenu_SparkleNum] = InitEspriteSlot(selMenu_SparkleSprId, 0, 1);
            espAttrSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0x4000);
            espPriSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0x8000);
            espScaleSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0.75f, 0.75f);
            espSpeedSet(selMenu_SparkleSlots[selMenu_SparkleNum], 8.0f);
            espPosSet(selMenu_SparkleSlots[selMenu_SparkleNum], x + strlen(selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].name) * 8, y - selMenu_TitleRiseLow[0] + trail2 + 8);
            espColorSet(selMenu_SparkleSlots[selMenu_SparkleNum], 0xFF, 0xFF, 0xBE);
            selMenu_SparkleNum++;
            selMenu_SparkleWait = 4;
        }
        selMenu_TitleRise += 4;
        t = y - selMenu_TitleRise;
        if (t + trail1 > y) {
            trail1 = t + trail1 - y;
        }
        t = y - selMenu_TitleRise;
        if (t + trail2 > y) {
            trail2 = t + trail2 - y;
        }
        fontcolor = 9;
        DrawDebugText(x, y - selMenu_TitleRiseLow[0] + trail1, omDbgStrBuf);
        fontcolor = 13;
        DrawDebugText(x, y - selMenu_TitleRiseLow[0] + trail2, omDbgStrBuf);
    }
    for (i = 0; i < selMenu_SparkleNum; i++) {
        if (selMenu_SparkleSlots[i] != -1 && (espAttrGet(selMenu_SparkleSlots[i]) & 6)) {
            espKill(selMenu_SparkleSlots[i]);
            selMenu_SparkleSlots[i] = -1;
        }
    }
    x = (320 - strlen(omDbgStrBuf) * 8) / 2;
    fontcolor = 7;
    DrawDebugText(x + 1, y + 1 - selMenu_TitleRiseLow[0], omDbgStrBuf);
    fontcolor = 15;
    DrawDebugText(x, y - selMenu_TitleRiseLow[0], omDbgStrBuf);
}

// Waits one frame, then switches to the character screen.
void selMenu_StartCharSelect(omObjData *obj) {
    obj->func = selMenu_UpdateCharSelect;
}

// Character screen. When everyone is ready, fills in the rest and starts the game.
void selMenu_UpdateCharSelect(omObjData *obj) {
    u8 freeChars[6];
    u16 comPlayers[4];
    s32 readyNum;
    s32 i;
    s32 j;
    u8 comNum;
    u8 k;
    u8 freeNum;
    s32 chr;
    s16 color;
    u8 randNo;

    readyNum = 0;
    if (selMenu_StartF == 1) {
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            selMenu_ApplyPlayerSetup();
            GwSystem.chosenMinigameIndex = selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].mgNo;
            GwSystem.current_player_index = 0;
            if (selMenuMode == 0 || selMenuMode == 2) {
                if (selMenuMode == 0) {
                    _ClearFlag(FLAG_COASTER);
                } else {
                    _SetFlag(FLAG_COASTER);
                }
                if (selMenuExplainF == 0) {
                    omOvlCallEx(selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].ovl, 0,
                                OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
                } else {
                    omOvlCallEx(MgExplanationOvlGet(GwSystem.chosenMinigameIndex), 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_FRAMEBUF_3);
                }
            } else if (selMenuMode == 1) {
                _ClearFlag(FLAG_COASTER);
                omOvlCallEx(selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].ovl, 0,
                            OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
            }
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        readyNum += selMenu_ReadyF[i] == 1;
    }
    comNum = 0;
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 0) {
            comPlayers[comNum++] = i;
        }
    }
    if (readyNum == gNumOfControllers) {
        if (readyNum < 4) {
            for (k = 0; k < comNum; k++) {
                freeNum = 0;
                for (i = 0; i < 6; i++) {
                    freeChars[i] = 0;
                }
                for (i = 0; i < 6; i++) {
                    if (selMenu_CharUsedF[i] == 0) {
                        freeChars[freeNum++] = i;
                    }
                }
                if (freeNum == 1) {
                    gPlayers[comPlayers[k]].character = freeChars[0];
                    selMenu_CharUsedF[freeChars[0]] = 1;
                } else {
                    randNo = rand8();
                    randNo %= freeNum;
                    gPlayers[comPlayers[k]].character = freeChars[randNo];
                    selMenu_CharUsedF[freeChars[randNo]] = 1;
                }
            }
        }
        WipeColorSet(0, 0, 0);
        InitFadeOut(0, 20);
        selMenu_StartF = 1;
        selMenuExplainF = 0;
        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) && (HuPadBtn[i] & L_TRIG)) {
                selMenuExplainF = 1;
                break;
            }
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) && (HuPadBtnDown[i] & START_BUTTON)) {
            for (j = 0; j < 4; j++) {
                if (HuGetPadInserted(j)) {
                    selMenu_Input[j] |= INPUT_OK;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 0) {
            sprintf(omDbgStrBuf, "------");
            selMenu_DrawShadowText(i * 56 + 56, 0x90, omDbgStrBuf, 15, 7);
            continue;
        }
        Hu3DModelAttrChange(selMenu_CharModels[gPlayers[i].character], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(selMenu_CharModels[gPlayers[i].character], i * 420 - 650.0f, -120.0f, 0.0f);
        Hu3DModelScaleSet(selMenu_CharModels[gPlayers[i].character], 2.0f, 2.0f, 2.0f);
        if (selMenu_ReadyF[i] == 1) {
            selMenu_CharRotY[i] = 0.0f;
        }
        Hu3DModelRotSet(selMenu_CharModels[gPlayers[i].character], 0.0f, selMenu_CharRotY[i], 0.0f);
        selMenu_CharRotY[i] += 1.0f;
        if (selMenu_CharRotY[i] >= 360.0f) {
            selMenu_CharRotY[i] -= 360.0f;
        }
        color = selMenu_ReadyF[i] ? 15 : 12;
        sprintf(omDbgStrBuf, selMenu_CharNames[gPlayers[i].character]);
        selMenu_DrawShadowText(i * 56 + 56, 0x90, omDbgStrBuf, color, color - 8);
        if ((selMenu_Input[i] & INPUT_OK) && selMenu_ReadyF[i] == 0) {
            selMenu_ReadyF[i] = 1;
            Hu3DMotionCopy(selMenu_CharModels[gPlayers[i].character], selMenu_ReadyMotions[gPlayers[i].character]);
            Hu3DMotionAttrChange(selMenu_CharModels[gPlayers[i].character], HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(selMenu_CharModels[gPlayers[i].character], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            selMenu_PlaySound(2);
        } else if (selMenu_Input[i] & INPUT_CANCEL) {
            if (selMenu_ReadyF[i] == 1) {
                selMenu_ReadyF[i] = 0;
                Hu3DMotionCopy(selMenu_CharModels[gPlayers[i].character], selMenu_IdleMotions[gPlayers[i].character]);
                Hu3DMotionAttrChange(selMenu_CharModels[gPlayers[i].character], HU3D_MOTATTR_PAUSE, 0);
                Hu3DMotionAttrChange(selMenu_CharModels[gPlayers[i].character], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                selMenu_PlaySound(3);
            }
        }
        if (selMenu_ReadyF[i] == 0) {
            if (selMenu_Input[i] & INPUT_LEFT) {
                chr = gPlayers[i].character - 1;
                selMenu_PlaySound(0);
                while (TRUE) {
                    if (chr < 0) {
                        chr = 5;
                    }
                    if (selMenu_CharUsedF[chr] == 0) {
                        break;
                    }
                    chr--;
                }
            } else if (selMenu_Input[i] & INPUT_RIGHT) {
                chr = gPlayers[i].character + 1;
                selMenu_PlaySound(0);
                while (TRUE) {
                    if (chr >= 6) {
                        chr = 0;
                    }
                    if (selMenu_CharUsedF[chr] == 0) {
                        break;
                    }
                    chr++;
                }
            } else {
                continue;
            }
            selMenu_CharUsedF[gPlayers[i].character] = 0;
            Hu3DModelAttrChange(selMenu_CharModels[gPlayers[i].character], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            gPlayers[i].character = chr;
            selMenu_CharUsedF[gPlayers[i].character] = 1;
            selMenu_CharRotY[i] = 0.0f;
        }
    }
}

// Plays one of the menu sounds.
void selMenu_PlaySound(u16 index) {
    HuAudFXVolSet(HuAudFXPlay(selMenu_SoundTbl[index].seNo), selMenu_SoundTbl[index].vol);
}

// Moves the cursor by dir, skipping empty entries.
void selMenu_MoveGameCursor(s32 dir) {
    s16 game = selMenu_Game;

    do {
        game += dir;
        if (game >= 10) {
            game = 0;
        } else if (game < 0) {
            game = 9;
        }
    } while (selMenu_GameTbl[selMenu_Category * 10 + game].state == 1);
    selMenu_Game = game;
}

// Changes page by dir, remembering the cursor position of each page.
void selMenu_MoveCategory(s32 dir) {
    s16 prevCategory;
    s16 category;
    u16 found;
    s32 i;

    found = 0;
    prevCategory = category = selMenu_Category;
    do {
        category += dir;
        if (category >= 10) {
            category = 0;
        } else if (category < 0) {
            category = 9;
        }
        for (i = 0; i < 10; i++) {
            if (selMenu_GameTbl[category * 10 + i].state == 0) {
                found = 1;
                break;
            }
        }
    } while (!found);
    selMenu_Category = category;
    if (prevCategory == -1) {
        selMenu_Game = -1;
        selMenu_MoveGameCursor(1);
        selMenu_CategoryCursor[selMenu_Category] = selMenu_Game;
    } else {
        selMenu_CategoryCursor[prevCategory] = selMenu_Game;
        selMenu_Game = selMenu_CategoryCursor[selMenu_Category];
    }
}

// Prints text with a shadow one pixel down and right.
void selMenu_DrawShadowText(u16 x, u16 y, char *str, u16 color, u16 shadow) {
    fontcolor = shadow;
    DrawDebugText(x + 1, y + 1, str);
    fontcolor = color;
    DrawDebugText(x, y, str);
}

// Gives the players the team layout of the highlighted game.
void selMenu_SetDefaultGroups(void) {
    u8 *groups = selMenu_GroupPatterns[selMenu_GameTbl[selMenu_Category * 10 + selMenu_Game].mgNo];
    GW_PLAYER *player = selMenu_PlayerSetup;

    (player++)->group = groups[0];
    (player++)->group = groups[1];
    (player++)->group = groups[2];
    player->group = groups[3];
}

// Copies the setup screen's settings to gPlayers.
void selMenu_ApplyPlayerSetup(void) {
    GW_PLAYER *src;
    GW_PLAYER *dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        src = &selMenu_PlayerSetup[i];
        dst = &gPlayers[i];
        dst->flags = src->flags;
        dst->group = src->group;
        dst->port = src->port;
        dst->cpu_difficulty = src->cpu_difficulty;
        dst->coins = src->coins;
    }
}

// Deals the four groups to the players at random.
void selMenu_ShuffleGroups(void) {
    u8 groups[4];
    u8 used[4];
    s32 i;
    s32 r;

    for (i = 0; i < 4; i++) {
        groups[i] = selMenu_PlayerSetup[i].group;
        used[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        do {
            r = rand8() & 3;
        } while (used[r] == 1);
        used[r] = 1;
        selMenu_PlayerSetup[i].group = groups[r];
    }
}

// Deals the four controllers to the players at random.
void selMenu_ShufflePads(void) {
    u8 used[4];
    s32 i;
    s32 pad;

    for (i = 0; i < 4; i++) {
        used[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        do {
            pad = rand8() & 3;
        } while (used[pad] == 1);
        used[pad] = 1;
        selMenu_PlayerSetup[i].port = pad;
    }
}
