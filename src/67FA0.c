/*
 * Board: looking around the map with the stick.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/113750.c.
 */
#include "common.h"
#include "game/board.h"
#include "game/sprite.h"
#include "libfuncs.h"

#include "game/wipe_defs.h"

typedef struct SprPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} SprPos;

extern Object* mbMapViewPlayerObj[];
extern f32 mbMapScrollSaveZoom;
extern Vec2f mbMapScrollSavePos;

extern f32 mbMapPlayerScaleTbl[];
extern SprPos mbMapScrollArrowPosTbl[];
extern f32 mbMapScrollArrowRotTbl[];
extern s32 mbMapPlayerFileTbl[][6];
extern s32 mbMapPlayerFileTbl2[][6];

void sMBMapScrollArrowKill(MBSprSet *sprite);
MBSprSet *sMBMapScrollArrowCreate(void);
void sMBMapScrollFollowProc(void);
void sMBMapScrollProc(void);
void sMBMapScrollEnd(void);

// Create the four direction arrows of the map view, hidden, and the object that animates them.
MBSprSet *sMBMapScrollArrowCreate(void) {
    MBSprSet *sprites = MBSprSetCreate(4, 0);
    void *data = DataRead(0xA00B3);
    s32 i;

    for (i = 0; i < 4; i++) {
        sprites->model[i] = SprAnimRead(data);
        SprAnimSet(sprites->spriteGroup, i, sprites->model[i], 0);
        SprPrioSet(sprites->spriteGroup, i, 0);
        SprAttrSet(sprites->spriteGroup, i, HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF | HUSPR_ATTR_CACHE);
        SprPosSet(sprites->spriteGroup, i, mbMapScrollArrowPosTbl[i].x, mbMapScrollArrowPosTbl[i].y);
        SprRotSet(sprites->spriteGroup, i, mbMapScrollArrowRotTbl[i]);
    }
    DataClose(data);
    return sprites;
}

// Removes the arrows of the map view.
void sMBMapScrollArrowKill(MBSprSet *sprite) {
    MBSprSetKill(sprite);
}

// Hide the arrows whose bit is set (directions the camera cannot move).
void sMBMapScrollArrowDispSet(MBSprSet* arrows, u16 hideMask) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((hideMask >> i) & 1) {
            SprAttrSet(arrows->spriteGroup, i, HUSPR_ATTR_DISPOFF);
        } else {
            SprAttrReset(arrows->spriteGroup, i, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Swap each player's model for the one used while viewing the map.
void MBPlayerMapModelSet(void) {
    GW_PLAYER *player;
    Object *obj;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        MBModelDispOff(player->player_obj);
        if (gPlayers[i].turn_status != 0) {
            mbMapViewPlayerObj[i] = MBModelFileCreate(mbMapPlayerFileTbl2[GwSystem.current_board_index][player->character], 0xD, 1.0f, mbMapPlayerScaleTbl[player->character], NULL);
        } else {
            mbMapViewPlayerObj[i] = MBModelFileCreate(mbMapPlayerFileTbl[GwSystem.current_board_index][player->character], 0xD, 1.0f, mbMapPlayerScaleTbl[player->character], NULL);
        }
        HuVecCopyXYZ(&mbMapViewPlayerObj[i]->scale, 1.2f, 1.2f, 1.2f);
    }
    if (mbKSuitModel != NULL) {
        MBModelDispOff(mbKSuitModel);
    }
    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        obj = player->player_obj;
        player->player_obj = mbMapViewPlayerObj[i];
        mbMapViewPlayerObj[i] = obj;
    }
    for (i = 0; i < 4; i++) {
        MBPlayerPosFixSet(i, 1);
    }
}

// Swap the normal player models back.
void MBPlayerMapModelReset(void) {
    GW_PLAYER* player;
    Object* model;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = BoardPlayerGet(i);
        model = player->player_obj;
        player->player_obj = mbMapViewPlayerObj[i];
        mbMapViewPlayerObj[i] = model;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = BoardPlayerGet(i);
        if (gPlayers[i].turn_status == 0) {
            MBModelDispOn(player->player_obj);
        }
        MBModelKill(mbMapViewPlayerObj[i]);
    }
    
    if (mbKSuitModel != NULL) {
        MBModelDispOn(mbKSuitModel);
    }
}

// Swap in the player models used for viewing the map.
void sMBMapScrollStart(void) {
    MBPlayerMapModelSet();
}

// Swap the normal player models back and show the status boxes again.
void sMBMapScrollEnd(void) {
    MBPlayerMapModelReset();
    MBBackTPLvlSet(0xFF);
    MBStatusShowAll();
}

// Move the view with the D-pad/stick until the player leaves, then restore the camera.
void sMBMapScrollProc(void) {
    Vec2f pos;
    f32 camSpeed;
    f32 div;
    s16 step;
    s16 moveTimer;
    s32 pad;
    MBSprSet *icons;
    MBHelpWin *help2;
    MBHelpWin *help1;
    s32 hidden;

    help2 = NULL;
    pad = (s32)HuPrcCurrentGet()->user_data;
    hidden = 0;
    moveTimer = 0;
    camSpeed = MBCameraSpeedGet();
    if (MBOvlReturnCheck() == 0) {
        InitFadeOut(WIPE_MASK26, 8);
        HuPrcSleep(8);
        hidden = MBDiceNumberKill(GwSystem.current_player_index);
        MBDiceBlockDispOff(GwSystem.current_player_index);
        HuAudSeqVolSet(0x60);
    }
    sMBMapScrollStart();
    InitFadeIn(WIPE_MASK26, 8);
    HuPrcSleep(7);
    icons = sMBMapScrollArrowCreate();
    help1 = MBHelpWinCreate(4, 0xA0, 0);
    if (mbDiceMoveNum != 0) {
        help2 = MBHelpWinCreate(6, 0x3C, 0);
    }
    MBCameraSpeedSet(3.5f);

    do {
        step = 16;
        HuPrcVSleep();
        MBCameraPos2DGet(&pos);
        sMBMapScrollArrowDispSet(icons, MBCameraPos2DSet(&pos));

        if (ContBtn[pad] & L_JPAD) {
            pos.x -= step;
            moveTimer = 15;
        }
        if (ContBtn[pad] & R_JPAD) {
            pos.x += step;
            moveTimer = 15;
        }
        if (ContBtn[pad] & U_JPAD) {
            pos.y -= step;
            moveTimer = 15;
        }
        if (ContBtn[pad] & D_JPAD) {
            pos.y += step;
            moveTimer = 15;
        }
        MBCameraPos2DSet(&pos);

        if (moveTimer != 0) {
            moveTimer--;
            MBStatusHideAll();
        } else {
            MBStatusShowAll();
        }

        if (gPlayers[GwSystem.current_player_index].flags & PLAYER_IS_CPU) {
            HuWinComKeyReset();
            break;
        }
    } while (mbCameraBtnF != 0 && !(ContBtnDown[pad] & (A_BUTTON | B_BUTTON | Z_TRIG | R_TRIG)));

    MBHelpWinKill(help1);
    if (help2 != NULL) {
        MBHelpWinKill(help2);
    }
    sMBMapScrollArrowKill(icons);
    InitFadeOut(WIPE_MASK26, 8);
    HuPrcSleep(8);
    if (MBOvlReturnCheck() == 0) {
        MBBackDecodeStop();
        MBBackDecodeStart();
        MBCameraSpeedSet(-1.0f);
        div = MBCameraScrollDivGet();
        MBCameraScrollDivSet(1.0f);
        MBBackDecodeFast();
        MBCameraZoomSet(mbMapScrollSaveZoom);
        MBCameraPos2DSet(&mbMapScrollSavePos);
        HuPrcVSleep();
        MBCameraScrollDivSet(div);
        if (hidden != 0) {
            MBDiceNumberDisp(GwSystem.current_player_index);
        }
        MBDiceBlockDispOn(GwSystem.current_player_index);
        sMBMapScrollEnd();
        HuAudSeqVolSet(0x7F);
        InitFadeIn(WIPE_MASK26, 8);
        HuPrcSleep(7);
    } else {
        sMBMapScrollEnd();
    }
    MBCameraSpeedSet(camSpeed);
    omDelPrcObj(NULL);
}

// Keep the camera on the current player while zooming out.
void sMBMapScrollFollowProc(void) {
    while (1) {
        MBCameraPos3DSet(&gPlayers[GwSystem.current_player_index].player_obj->coords);
        HuPrcVSleep();        
    }
}

// Zoom out, let the player on padNo scroll the board, and wait until they leave.
void MBMapScrollExec(s32 padNo) {
    Process* parent;
    Process* proc;

    mbMapScrollSaveZoom = MBCameraZoomGet();
    MBCameraPos2DGet(&mbMapScrollSavePos);
    HuWinPauseF = 1;
    omAllPause();
    proc = omAddPrcObj(sMBMapScrollFollowProc, 0x1005, 0, 0);
    omPrcSetStatBit(proc, OM_STAT_NO_PAUSE);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.0f));
    HuPrcChildWatch();
    omDelPrcObj(proc);
    MBBackAnimOff();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(sMBMapScrollProc, 0x1005, 0, 0);
    proc->user_data = (void*)padNo;
    omPrcSetStatBit(proc, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(parent, proc);
    HuPrcChildWatch();
    omAllResume();
    HuWinPauseF = 0;
    MBBackAnimOn();
}
