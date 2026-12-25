/*
 * Board: the picture of the whole map with its icons and the lines to the players.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/EB2F0.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "libfuncs.h"

#include "game/wipe_defs.h"

typedef struct MBMapIcon {
    /* 0x00 */ s8 type;
    /* 0x04 */ Object* obj;
    /* 0x08 */ Process *process;
    /* 0x0C */ s16 ofsX;
    /* 0x0E */ s16 ofsY;
    /* 0x10 */ Vec pos;
} MBMapIcon;

typedef struct StarGlowData {
    s16 sprGrp;
    s16 sprNo;
} StarGlowData;

extern s32 mbMapFullBackNo;
extern s16 mbMapFullIconNum;
extern MBMapIcon mbMapFullIconTbl[32];
extern s16 mbMapFullLineXTbl[];
extern s16 mbMapFullLineYTbl[];
extern s16 mbMapFullPlayerX[];
extern s16 mbMapFullPlayerY[];
extern MBSprSet* mbMapFullLineTbl[];
extern s16 mbMapFullSelPlayer;
extern s32 MBMapFullIconSprTbl[];
extern s32 MBMapFullCharIconSprTbl[];
extern s32 MBMapFullCharNameSprTbl[];
extern s16 MBMapFullSelMoveTbl[][4];

static void MBMapFullStarGrow(void);
static void MBMapFullMain(void);

void MBMapFullLineFlash(void);

// Set the board's map picture and empty the icon list.
void MBMapFullInit(s32 backNo) {
    s32 i;

    mbMapFullBackNo = backNo;
    for (i = 0; i < ARRAY_COUNT(mbMapFullIconTbl); i++) {
        mbMapFullIconTbl[i].type = -1;
    }

    mbMapFullIconNum = 0;
}

// Empty.
void MBMapFullClose(void) {
}

// Register a map icon that follows an object, with a screen offset. Returns its index.
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY) {
    MBMapIcon* entry;

    entry = &mbMapFullIconTbl[mbMapFullIconNum++];
    entry->type = type;
    entry->obj = obj;
    entry->ofsX = ofsX;
    entry->ofsY = ofsY;
    return mbMapFullIconNum - 1;
}

// Remove a map icon.
void MBMapFullIconKill(s32 iconNo) {
    mbMapFullIconTbl[iconNo].type = -1;
}

// Register a map icon at a fixed board position.
void MBMapFullIconPosAdd(s8 type, Vec* pos, s16 ofsX, s16 ofsY) {
    MBMapIcon* entry;

    entry = &mbMapFullIconTbl[mbMapFullIconNum++];
    entry->type = type;
    entry->obj = NULL;
    entry->ofsX = ofsX;
    entry->ofsY = ofsY;
    HuVecCopy3F(&entry->pos, pos);
}

// Delete the glow processes of the full map icons.
static void MBMapFullStarGlowKill(void) {
    MBMapIcon *entry;
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mbMapFullIconTbl); i++) {
        entry = &mbMapFullIconTbl[i];
        if (entry->type >= 0) {
            if (entry->process != NULL) {
                omDelPrcObj(entry->process);
            }
            entry->process = NULL;
        }
    }
}

// Flash and pulse the star icon's glow.
static void MBMapFullStarGrow(void) {
    f32 wave;
    f32 scaleAngle;
    f32 flashAngle;
    StarGlowData* work;
    s32 temp;

    work = HuPrcCurrentGet()->user_data;
    scaleAngle = 0.0f;
    flashAngle = 0.0f;
    while (1) {
        wave = sindf(flashAngle);
        wave = ((wave < 0.0f)) ? -wave : wave;

        temp = (s32) (wave * 255.0f);
        flashAngle += 6.0f;
        
        if (flashAngle > 360.0f) {
            flashAngle -= 360.0f;
        }
        
        HuSprColorAlphaSet(work->sprGrp, work->sprNo, 0xFF, temp, 0, 0xC0);

        wave = sindf(scaleAngle);
        wave = (wave < 0.0f) ? 0.0f : 0.2f;
        
        scaleAngle += 15.0f;
        if (scaleAngle > 360.0f) {
            scaleAngle -= 360.0f;
        }

        SprScaleSet(work->sprGrp, work->sprNo, wave + 1.0f, wave + 1.0f);
        HuPrcVSleep();        
    }
}

// Starts the glow of the star icon.
static Process* MBMapFullStarGlowCreate(s16 sprGrp, s16 sprNo) {
    StarGlowData* starGlowData;
    Process* starGlowProc;

    starGlowProc = omAddPrcObj(MBMapFullStarGrow, 0x1005, 0, 0x40);
    starGlowData = HuMemMemoryAlloc(starGlowProc->heap, sizeof(StarGlowData));
    starGlowProc->user_data = starGlowData;
    starGlowData->sprGrp = sprGrp;
    starGlowData->sprNo = sprNo;
    return starGlowProc;
}

// Stretch and turn a line so it runs from the player's box to their position.
static void MBMapFullLinePosFix(MBSprSet* line, s16 playerNo) {
    Vec diff;
    f32 vecAngle;

    SprPosSet(line->spriteGroup, 0, mbMapFullLineXTbl[playerNo], mbMapFullLineYTbl[playerNo]);
    SprPosSet(line->spriteGroup, 1, mbMapFullLineXTbl[playerNo], mbMapFullLineYTbl[playerNo]);
    diff.x = mbMapFullPlayerX[playerNo] - mbMapFullLineXTbl[playerNo];
    diff.y = 0;
    diff.z = mbMapFullPlayerY[playerNo] - mbMapFullLineYTbl[playerNo];
    vecAngle = MBVecAngleGet(&diff);
    SprScaleSet(line->spriteGroup, 0, 0.25f, kmc_sqrtf((diff.x * diff.x) + (diff.z * diff.z)) / 32.0f);
    SprRotSet(line->spriteGroup, 0, vecAngle);
}

// Creates the four lines that lead from the players' boxes to their places.
void MBMapFullLineCreate(void) {
    MBSprSet* line;
    s32 i;
    void* data;
    void* data2;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        line = MBSprSetCreate(2, 0);
        data = DataRead(0xA00B4);
        line->model[0] = SprAnimRead(data);
        SprAnimSet(line->spriteGroup, 0, line->model[0], 0);
        SprAttrSet(line->spriteGroup, 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPrioSet(line->spriteGroup, 0, 2);
        HuSprColorAlphaSet(line->spriteGroup, 0, 0, 0, 0xFF, 0x80);
        DataClose(data);
        data2 = DataRead(0xA0018);
        line->model[1] = SprAnimRead(data2);
        SprAnimSet(line->spriteGroup, 1, line->model[1], 0);
        SprAttrSet(line->spriteGroup, 1, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPrioSet(line->spriteGroup, 1, 2);
        HuSprColorAlphaSet(line->spriteGroup, 1, 0, 0, 0xFF, 0x80);
        DataClose(data2);
        MBMapFullLinePosFix(line, i);
        mbMapFullLineTbl[i] = line;
    }
}

// Removes the four lines.
void MBMapFullLineKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBSprSetKill(mbMapFullLineTbl[i]);
    }
}

// Flash the selected player's line and draw the others behind it.
void MBMapFullLineFlash(void) {
    MBSprSet *entry;
    s16 sel;
    s32 i;
    s16 alpha;
    f32 angle;

    sel = -1;
    angle = 90.0f;

    while (1) {
        // NO-EFFECT-REVIEW: both branches do the same, and entry has no value yet the first time. With one plain call the
        // ROM's registers don't match.
        if (entry->spriteGroup) {
            HuPrcVSleep();
        } else {
            HuPrcVSleep();
        }
        
        if (sel != mbMapFullSelPlayer) {
            sel = mbMapFullSelPlayer;
            for (i = 0; i < 4; i++) {
                entry = mbMapFullLineTbl[i];
                if (i == sel) {
                    SprPrioSet(entry->spriteGroup, 0, 2);
                    SprPrioSet(entry->spriteGroup, 1, 2);
                } else {
                    HuSprColorAlphaSet(entry->spriteGroup, 0, 0, 0, 0xFF, 0xA0);
                    HuSprColorAlphaSet(entry->spriteGroup, 1, 0, 0, 0xFF, 0xFF);
                    SprPrioSet(entry->spriteGroup, 0, 3);
                    SprPrioSet(entry->spriteGroup, 1, 3);
                }
                
                SprAttrReset(entry->spriteGroup, 0, HUSPR_ATTR_DISPOFF);
                SprAttrReset(entry->spriteGroup, 1, HUSPR_ATTR_DISPOFF);
            }
        }

        entry = mbMapFullLineTbl[sel];
        alpha = (sindf(angle) * 255.0f);
        alpha = (alpha < 0) ? -alpha : alpha;
        
        angle += 6.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
 
        HuSprColorAlphaSet(entry->spriteGroup, 0, 0xFF, alpha, 0, 0xA0);
        HuSprColorAlphaSet(entry->spriteGroup, 1, 0xFF, alpha, 0, 0xFF);
    }
}

// Show the map until a button is pressed, letting the stick pick a player, then restore the board view.
static void MBMapFullMain(void) {
    Vec2f camPos;
    Vec2f pos;
    s32 padNo;
    s32 savedBack;
    s16 sel;
    Process *lineFlash;
    GW_PLAYER *player;
    MBMapIcon *entry;
    MBSprSet *iconGrp;
    MBSprSet *charGrp;
    MBHelpWin *help0;
    MBHelpWin *help1;
    f32 savedZoom;
    s16 x;
    s16 y;
    s16 dir;
    s32 i;
    s32 j;
    void *data;

    padNo = (s32)HuPrcCurrentGet()->user_data;
    savedBack = mbBackNo;
    // Start with the player who opened the map.
    sel = 0;
    for (i = 0; i < 4; i++) {
        if (MBPlayerComCheck(i) != 0) {
            continue;
        }
        if (gPlayers[i].port == padNo) {
            sel = i;
            break;
        }
    }

    mbMapFullSelPlayer = sel;
    savedZoom = MBCameraZoomGet();
    MBCameraPos2DGet(&camPos);
    InitFadeOut(WIPE_MASK26, 8);
    HuPrcSleep(8);
    MBStatusHideAll();
    MBDiceBlockDispOff(padNo);
    HuPrcVSleep();
    HmfPauseF = 1;
    mbMapFullStat &= ~1;
    MBDiceNumberKill(GwSystem.current_player_index);
    MBDiceBlockDispOff(GwSystem.current_player_index);
    if (mbBoardData.starModeF != 0) {
        MBMasuBmpChange(4);
    } else {
        MBMasuBmpChange(1);
    }
    MBBackKill();
    MBBackLoad(mbMapFullBackNo);
    iconGrp = MBSprSetCreate(0x20, 0);

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        MBCamera3Dto2D(&GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index))->coords, &pos);
        mbMapFullPlayerX[i] = pos.x;
        mbMapFullPlayerY[i] = pos.y;
    }

    for (i = 0, j = 0; j < ARRAY_COUNT(mbMapFullIconTbl); i++, j++) {
        entry = &mbMapFullIconTbl[j];
        if (entry->type >= 0) {
            // Icon 11 is drawn as the star while starModeF is set.
            if (mbBoardData.starModeF != 0 && entry->type == 11) {
                data = DataRead(MBMapFullIconSprTbl[6]);
            } else {
                data = DataRead(MBMapFullIconSprTbl[entry->type]);
            }
            iconGrp->model[i] = SprAnimRead(data);
            SprAnimSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
            SprAttrSet(iconGrp->spriteGroup, i, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
            if (entry->obj != NULL) {
                MBCamera3Dto2D(&entry->obj->coords, &pos);
            } else {
                MBCamera3Dto2D(&entry->pos, &pos);
            }
            x = (s32)pos.x + entry->ofsX;
            y = (s32)pos.y + entry->ofsY;
            SprPosSet(iconGrp->spriteGroup, i, x, y);
            SprPrioSet(iconGrp->spriteGroup, i, ~y);
            DataClose(data);
            // The place of the star gets a glow behind it.
            if (entry->type == 6 || (entry->type == 11 && mbBoardData.starModeF != 0)) {
                i++;
                data = DataRead(0xA00CD);
                iconGrp->model[i] = SprAnimRead(data);
                SprAnimSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
                SprAttrSet(iconGrp->spriteGroup, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
                SprPosSet(iconGrp->spriteGroup, i, x, y - 1);
                SprPrioSet(iconGrp->spriteGroup, i, 0xFFFF);
                DataClose(data);
                entry->process = MBMapFullStarGlowCreate(iconGrp->spriteGroup, i);
            }
        }
    }

    MBMapFullLineCreate();
    lineFlash = omAddPrcObj(MBMapFullLineFlash, 0x1005, 0, 0);
    charGrp = MBSprSetCreate(8, 0);

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        data = DataRead(MBMapFullCharIconSprTbl[player->character]);
        charGrp->model[i] = SprAnimRead(data);
        SprAnimSet(charGrp->spriteGroup, i, charGrp->model[i], 0);
        SprPrioSet(charGrp->spriteGroup, i, 1);
        SprAttrSet(charGrp->spriteGroup, i, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPosSet(charGrp->spriteGroup, i, mbMapFullLineXTbl[i] - 30, mbMapFullLineYTbl[i]);
        DataClose(data);

        data = DataRead(MBMapFullCharNameSprTbl[player->character]);
        charGrp->model[i + 4] = SprAnimRead(data);
        SprAnimSet(charGrp->spriteGroup, i + 4, charGrp->model[i + 4], 0);
        SprPrioSet(charGrp->spriteGroup, i + 4, 1);
        SprAttrSet(charGrp->spriteGroup, i + 4, HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPosSet(charGrp->spriteGroup, i + 4, mbMapFullLineXTbl[i] + 8, mbMapFullLineYTbl[i]);
        DataClose(data);
    }

    HuAudSeqVolSet(0x60);
    InitFadeIn(WIPE_MASK26, 8);
    HuPrcSleep(7);
    if (GwSystem.current_board_index == 6) {
        help0 = MBHelpWinCreate(0, 0xBC, 0);
        help1 = MBHelpWinCreate(4, 0xCA, 0);
    } else {
        help0 = MBHelpWinCreate(0, 0x14, 0);
        help1 = MBHelpWinCreate(4, 0x22, 0);
    }

    do {
        u16 pad;

        HuPrcVSleep();
        pad = ContBtnDown[padNo];
        dir = -((pad & U_JPAD) == 0);
        if (pad & D_JPAD) {
            dir = 1;
        }
        if (ContBtnDown[padNo] & L_JPAD) {
            dir = 2;
        }
        if (ContBtnDown[padNo] & R_JPAD) {
            dir = 3;
        }
        if (dir != -1) {
            sel += MBMapFullSelMoveTbl[sel][dir];
        }
        mbMapFullSelPlayer = sel;
    } while (!(HuPadBtnDown[padNo] & (A_BUTTON | B_BUTTON | Z_TRIG | R_TRIG)));

    InitFadeOut(WIPE_MASK26, 8);
    HuPrcSleep(8);
    HmfPauseF = 0;
    MBBackKill();
    MBBackLoad(savedBack);
    MBCameraZoomSet(savedZoom);
    MBCameraPos2DSet(&camPos);
    HuPrcVSleep();
    mbMapFullStat |= 1;
    MBDiceNumberDisp(GwSystem.current_player_index);
    MBDiceBlockDispOn(GwSystem.current_player_index);
    MBHelpWinKill(help0);
    MBHelpWinKill(help1);
    omDelPrcObj(lineFlash);
    MBSprSetKill(charGrp);
    MBSprSetKill(iconGrp);
    MBMapFullLineKill();
    MBMapFullStarGlowKill();
    MBDiceBlockDispOn(padNo);
    MBStatusShowAll();
    if (mbBoardData.starModeF != 0) {
        MBMasuBmpChange(3);
    } else {
        MBMasuBmpChange(0);
    }
    HuAudSeqVolSet(0x7F);
    InitFadeIn(WIPE_MASK26, 8);
    HuPrcSleep(8);
    omDelPrcObj(NULL);
}

// Open the map for the given controller and wait until it is closed.
void MBMapFullExec(s32 playerPadNo) {
    Process* parent;
    Process* proc;

    HuWinPauseF = 1;
    omAllPause();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBMapFullMain, 0x1005, 0, 0);
    proc->user_data = (void*)playerPadNo;
    omPrcSetStatBit(proc, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(parent, proc);
    HuPrcChildWatch();
    omAllResume();
    HuWinPauseF = 0;
}
