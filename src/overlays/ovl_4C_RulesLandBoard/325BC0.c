/*
 * The board that explains the rules (board 8, Rules Land). Four computer players walk a short way while the guide
 * explains the dice, the kinds of spaces and the rest, one message after the other (w10_Main).
 * The Toad on a cloud is the guide. START asks whether to leave. Mario Party 3 has the same scene (overlay w10).
 */
#include "common.h"
#include "enums.h"
#include "game/board.h"
#include "game/gamework_data.h"
#include "types.h"
#include "libfuncs.h"
#include "game/ovlno.h"

#define MODEL(id) HmfModelData[id]

typedef struct W10SprWork {
    /* 0x00 */ s16 grpId;
    /* 0x02 */ s16 sprId[3];
} W10SprWork;

extern Object *w10_BowserObj; // Bowser
extern s32 w10_ImageFile[]; // the big pictures
extern s16 w10_ImageGroup; // sprite of the big picture
extern s16 w10_ImageAnim; // that picture
extern s16 w10_CameraMasu; // space the camera goes to, or -1
extern s16 w10_GuideMotionNo; // motion the guide goes to, or -1
extern u8 w10_PlayerStartTbl[][2]; // how the four players start
extern s32 w10_MasuPictureFile[]; // pictures of the kinds of spaces
extern s32 w10_TalkF; // on while the lesson runs
extern event_table_entry w10_MasuEventTbl[]; // events of the spaces
extern s32 w10_BowserMotions[]; // motions of Bowser
extern s16 w10_BranchMasuTbl[]; // spaces the arrows point to
extern s16 w10_BranchComTbl[]; // how many arrows a computer player goes on, one number for each time
extern Object *w10_ToadObj; // the Toad who sells stars
extern Object *w10_BooObj; // boo
extern Object *w10_BabyBowserObj; // baby Bowser
extern MBGuide *w10_Guide; // the guide
extern s32 w10_GuideFaceFile[]; // faces of the guide
extern s32 w10_GuideMotions[]; // number and files of the motions of the guide

void w10_ToadCreate(void);
void w10_BooCreate(void);
void w10_BabyBowserCreate(void);
void w10_BowserCreate(void);
s16 w10_QuitAsk(s32 player);
void w10_Main(void);
void w10_PlayersComSet(void);
void w10_GuideMotionSet(s16 value);
void w10_ExplainHiddenBlock(MBGuide *win);

// Chooses the rules board and goes to the overlay that starts a board.
void w10_Goto(void) {
    GwSystem.current_board_index = 8;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(OVL_BOARD_START, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Clears the players and returns.
void w10_Clear(void) {
    s32 i;
    u8 *tbl;

    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    w10_PlayersComSet();
    for (i = 0, tbl = w10_PlayerStartTbl[0]; i < 4; i++) {
        BoardPlayerGet(i)->character = tbl[i * 2 + 1];
    }
    omOvlReturnEx(1);
}

// Creates Toad on space 19 if he is missing.
void w10_ToadCreate(void) {
    Object *obj;

    if (w10_ToadObj == NULL) {
        obj = MBModelCreate(0x17, NULL);
        MBModelTempAllocFree(obj);
        w10_ToadObj = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &GetSpaceData(19)->coords);
    }
}

// Creates Toad.
void w10_ToadInit(void) {
    w10_ToadObj = 0;
    w10_ToadCreate();
}

// Creates Boo, hidden, on space 21 if it is missing.
void w10_BooCreate(void) {
    Object *obj;

    if (w10_BooObj == NULL) {
        obj = MBModelCreate(8, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        w10_BooObj = obj;
        obj->flags |= 2;
        obj->velocity.x = 10.0f;
        HuVecCopy3F(&obj->coords, &GetSpaceData(0x15)->coords);
        MBModelDispOff(obj);
    }
}

// Creates Boo.
void w10_BooInit(void) {
    w10_BooObj = 0;
    w10_BooCreate();
}

// Creates Baby Bowser on space 20 if he is missing.
void w10_BabyBowserCreate(void) {
    Object *obj;

    if (w10_BabyBowserObj == NULL) {
        obj = MBModelCreate(0x1D, NULL);
        MBModelTempAllocFree(obj);
        w10_BabyBowserObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &GetSpaceData(20)->coords);
    }
}

// Creates Baby Bowser.
void w10_BabyBowserInit(void) {
    w10_BabyBowserObj = 0;
    w10_BabyBowserCreate();
}

// Creates Bowser, hidden, on space 20 if he is missing.
void w10_BowserCreate(void) {
    Object *obj;

    if (w10_BowserObj == NULL) {
        obj = MBModelCreate(6, w10_BowserMotions);
        MBModelTempAllocFree(obj);
        w10_BowserObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &GetSpaceData(20)->coords);
        MBModelDispOff(w10_BowserObj);
    }
}

// Creates Bowser.
void w10_BowserInit(void) {
    w10_BowserObj = 0;
    w10_BowserCreate();
}

// Moves the player on turn to chain 2, space 8.
void w10_BranchMerge1(void) {
    MBMoveNextMasuSet(-1, 2, 8);
}

// Moves the player on turn to chain 0, space 1.
void w10_BranchMerge2(void) {
    MBMoveNextMasuSet(-1, 0, 1);
}

// Waits until the camera stands still.
void w10_CameraStopWait(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    HuPrcSleep(3);
}

// Empty function.
void w10_Nop(void) {
}

// Lets the player on turn choose the way with the arrows. A computer player goes on as many arrows as the table says.
void w10_BranchSelect(void) {
    MBArrowSel *win;
    s32 sel;
    s32 i;
    s32 count;

    MBPlayerMotionSet(-1, -1, 2);
    w10_CameraStopWait();
    win = MBArrowSelSpacesCreate(-1, w10_BranchMasuTbl);
    MBArrowSelStart(win, -1, 0);
    if (MBPlayerComCheck(-1)) {
        count = w10_BranchComTbl[mbBoardData.data[0]++];
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, MB_ARROW_NEXT);
        }
        MBArrowSelMesgSend(win, MB_ARROW_CONFIRM);
    }
    sel = MBArrowSelWait(win);
    MBArrowSelKill(win);
    w10_Nop();
    if (sel == 0) {
        MBMoveNextMasuSet(-1, 2, 0);
    } else {
        MBMoveNextMasuSet(-1, 1, 0);
    }
    omDelPrcObj(NULL);
}

// Makes all players computer players.
void w10_PlayersComSet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        BoardPlayerGet(i)->flags |= PLAYER_IS_CPU;
    }
}

// Runs MBScissorWipeOut and waits for it.
void w10_WipeOut(void) {
    Process *self;

    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBScissorWipeOut());
    HuPrcChildWatch();
}

// Runs MBScissorWipeIn and waits for it.
void w10_WipeIn(void) {
    Process *self;

    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBScissorWipeIn());
    HuPrcChildWatch();
}

// Creates the picture of a kind of space, in a frame.
W10SprWork *w10_MasuPictureCreate(s16 index, s16 x, s16 y) {
    W10SprWork *work = HuMemMemoryAllocTemp(sizeof(W10SprWork));
    void *data;

    work->grpId = SprCreate(3, 0);
    data = DataRead(0xA0026);
    work->sprId[0] = SprAnimRead(data);
    SprAnimSet(work->grpId, 0, work->sprId[0], 0);
    SprPrioSet(work->grpId, 0, 11);
    SprAttrSet(work->grpId, 0, HUSPR_ATTR_XLU);
    SprPosSet(work->grpId, 0, x + 5, y);
    DataClose(data);
    data = DataRead(0xA0027);
    work->sprId[1] = SprAnimRead(data);
    SprAnimSet(work->grpId, 1, work->sprId[1], 0);
    SprPrioSet(work->grpId, 1, 11);
    SprAttrSet(work->grpId, 1, HUSPR_ATTR_XLU);
    SprPosSet(work->grpId, 1, x + 5, y);
    HuSprAlphaSet(work->grpId, 1, 0xFF);
    HuSprColorSet(work->grpId, 1, 0xFF, 0xD3, 0x4F);
    DataClose(data);
    data = DataRead(w10_MasuPictureFile[index]);
    work->sprId[2] = SprAnimRead(data);
    SprAnimSet(work->grpId, 2, work->sprId[2], 0);
    SprPrioSet(work->grpId, 2, 10);
    SprAttrSet(work->grpId, 2, HUSPR_ATTR_XLU);
    SprPosSet(work->grpId, 2, x, y);
    DataClose(data);
    return work;
}

// Removes that picture.
void w10_MasuPictureKill(W10SprWork *work) {
    SprAnimKill(work->sprId[0]);
    SprAnimKill(work->sprId[1]);
    SprAnimKill(work->sprId[2]);
    SprKill(work->grpId);
    HuMemMemoryFreeTemp(work);
}

// Shows one picture of a list.
void w10_ImageCreate(s16 index, s16 x, s16 y) {
    void *data;

    w10_ImageGroup = SprCreate(1, 0);
    data = DataRead(w10_ImageFile[index]);
    w10_ImageAnim = SprAnimRead(data);
    SprAnimSet(w10_ImageGroup, 0, w10_ImageAnim, 0);
    SprPrioSet(w10_ImageGroup, 0, 11);
    SprAttrSet(w10_ImageGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(w10_ImageGroup, 0, x, y);
    DataClose(data);
}

// Removes it.
void w10_ImageKill(void) {
    SprAnimKill(w10_ImageAnim);
    SprKill(w10_ImageGroup);
}

// Fades in and moves the camera to the space that is wanted.
void w10_CameraMain(void) {
    w10_CameraMasu = -1;
    MBPlayerPosFixSet(0, 1);
    MBPlayerPosFixSet(1, 1);
    MBPlayerPosFixSet(2, 1);
    MBPlayerPosFixSet(3, 1);
    InitFadeIn(2, 16);
    WipeColorSet(255, 255, 255);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    while (TRUE) {
        if (w10_CameraMasu < 0) {
            MBCameraPos3DSet(&BoardPlayerGet(-1)->player_obj->coords);
        } else {
            MBCameraPos3DSet(&GetSpaceData(w10_CameraMasu)->coords);
        }
        HuPrcVSleep();
    }
}

// Chooses the space for the camera.
void w10_CameraMasuSet(s16 value) {
    w10_CameraMasu = value;
    MBCameraSpeedSet(4.0f);
}

// Waits until the camera has arrived.
void w10_CameraWait(void) {
    HuPrcSleep(3);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    MBCameraSpeedSet(-1.0f);
}

// Clears the space color of all players.
void w10_PlayerColorReset(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        GW_PLAYER *player = BoardPlayerGet(i);

        player->player_space_color = 0;
        player->flags &= ~2;
    }
}

// Shows the space color of all players.
void w10_StatusColorUpdate(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBStatusColorSet(i, BoardPlayerGet(i)->player_space_color);
    }
}

// Goes on to the next player.
void w10_PlayerNext(void) {
    GW_PLAYER *player;
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    if (++system->current_player_index >= 4) {
        system->current_player_index = 0;
    }
    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        MBPlayerForwardSet(i);
        MBMotionSet(player->player_obj, -1, 2);
        MBPlayerPosFixSet(i, 1);
    }
    MBCameraZoomSet(1.0f);
}

// Puts the camera to a position at once.
void w10_CameraSnap(Vec *pos) {
    MBCameraViewSnap(pos);
}

// Shows whose turn it is.
void w10_TurnTelopExec(void) {
    Process *self;

    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBTelopCreate(GwSystem.current_player_index));
    HuPrcChildWatch();
}

// Lets the player on turn hit the Dice Block, which gives this number.
void w10_DiceExec(s16 count) {
    GW_SYSTEM *system = &GwSystem;
    Process *self;
    Process *child;

    MBDiceValForceSet(system->current_player_index, count);
    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBCameraZoomMotStart(1.3f));
    child = MBDiceRollCreate(system->current_player_index);
    HuPrcChildWatch();
    HuPrcChildLink(self, child);
    HuPrcChildWatch();
}

// Lets the player on turn walk as far as the dice says.
void w10_PlayerWalk(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = BoardPlayerGet(-1);
    SpaceData *space;
    Vec pos;
    s16 spaceIdx = 0;
    s16 steps = MBDiceValGet(system->current_player_index);
    u16 chain;
    s32 i;

    MBPlayerMotionSet(-1, 0, 2);
    while (steps != 0) {
        chain = player->cur_chain_index;
        spaceIdx = player->cur_space_index;
        player->cur_chain_index = player->next_chain_index;
        player->cur_space_index = player->next_space_index;
        for (i = 0; i < 4; i++) {
            MBPlayerPosFixSet(i, 10);
        }
        player->cur_chain_index = chain;
        player->cur_space_index = spaceIdx;
        space = GetSpaceData(MBMasuLinkMasuIdGet(player->next_chain_index, player->next_space_index));
        if (((u16) space->attr & 0x8000) || MBPlayerJumpCheck(system->current_player_index)) {
            CharFXPlayPlayer(0x42, system->current_player_index);
            MBPlayerMotionSet(-1, 2, 0);
            player->player_obj->velocity.y = 4.0f;
            player->player_obj->velocity.z = -0.5f;
            MBPlayerPosMoveSet(system->current_player_index, 15);
        } else {
            if (player->player_obj->motionNo != 0) {
                MBPlayerMotionSet(-1, 0, 2);
            }
            MBPlayerPosMoveSet(system->current_player_index, 10);
        }
        player->cur_chain_index = player->next_chain_index;
        player->cur_space_index = player->next_space_index;
        player->next_space_index++;
        spaceIdx = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        space = GetSpaceData(spaceIdx);
        MBMasuCurSet(spaceIdx);
        switch (space->space_type) {
            case SPACE_BLUE:
            case SPACE_RED:
            case SPACE_HAPPENING:
            case SPACE_CHANCE_TIME:
            case SPACE_ITEM:
            case SPACE_BANK:
            case SPACE_BATTLE:
            case SPACE_BOWSER:
                MBDiceNumberDec(system->current_player_index);
                steps--;
                MBMasuPopStart(spaceIdx);
                break;
        }
        if (steps != 0) {
            switch (space->space_type) {
                case SPACE_BLUE:
                case SPACE_RED:
                case SPACE_HAPPENING:
                case SPACE_CHANCE_TIME:
                case SPACE_ITEM:
                case SPACE_BANK:
                case SPACE_BATTLE:
                case SPACE_BOWSER:
                    HuAudFXPlay(0x315);
                    break;
                case SPACE_STAR:
                    HuAudFXPlay(0x315);
                    break;
            }
        } else {
            switch (space->space_type) {
                case SPACE_HAPPENING:
                    HuAudFXPlay(0x334);
                    break;
                case SPACE_BLUE:
                    HuAudFXPlay(0x316);
                    break;
                case SPACE_RED:
                    HuAudFXPlay(0x317);
                    break;
                case SPACE_BOWSER:
                    HuAudFXPlay(0x344);
                    break;
                case SPACE_CHANCE_TIME:
                case SPACE_ITEM:
                    HuAudFXPlay(0x371);
                    break;
                case SPACE_BATTLE:
                    HuAudFXPlay(0x372);
                    break;
                case SPACE_BANK:
                    HuAudFXPlay(0x373);
                    break;
                case SPACE_STAR:
                    HuAudFXPlay(0x341);
                    break;
            }
        }
        MBMasuEventCall(spaceIdx, 1);
    }
    MBPlayerMotionSet(-1, -1, 2);
    MBMasuEventCall(spaceIdx, 3);
    MBVecForwardSet(&pos);
    MBVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
    MBStatusPulseStop(system->current_player_index);
}

// The player lands on a space.
void w10_PlayerLand(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = BoardPlayerGet(-1);
    SpaceData *space = GetSpaceData(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));

    MBPlayerMasuColorSet(-1, space->space_type);
    MBStatusColorSet(system->current_player_index, player->player_space_color);
    switch (space->space_type) {
        case SPACE_BLUE:
            MBCoinChangeCreate(system->current_player_index, 3);
            MBCoinTakeCreate(system->current_player_index, 3);
            HuAudFXPlay(0x316);
            HuPrcSleep(30);
            break;
        case SPACE_RED:
            MBCoinChangeCreate(system->current_player_index, -3);
            MBCoinTakeCreate(system->current_player_index, -3);
            HuAudFXPlay(0x317);
            HuPrcSleep(30);
            break;
    }
}

// Shows a message and waits for a button.
void w10_MesExec(MBGuide *win, s32 mesNo) {
    HuWinMesSet(win->winId, mesNo, -1, -1);
    HuWinStyledOpen(win->winId, 1);
    MBDlgWinChoiceWait(win->winId);
    HuWinStyledClose(win->winId, 1);
    HuWinMesClear(win->winId);
    HuPrcVSleep();
}

// Opens a message.
void w10_MesSet(MBGuide *win, s32 mesNo) {
    HuWinMesSet(win->winId, mesNo, -1, -1);
    HuWinStyledOpen(win->winId, 1);
}

// Waits for a button and closes the message.
void w10_MesWait(MBGuide *args) {
    MBDlgWinChoiceWait(args->winId);
    HuWinStyledClose(args->winId, 1);
    HuWinMesClear(args->winId);
    HuPrcVSleep();
}

// The guide jumps at its place.
void w10_GuideJump(MBGuide *guide) {
    Object *obj = guide->obj;

    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;
    MBMotionSet(guide->obj, 0, 0);
    HuPrcSleep(3);
    while (!MBMotionCheck(guide->obj)) {
        HuPrcVSleep();
    }
    MBMotionSet(guide->obj, -1, 2);
}

// The guide jumps to another place.
void w10_GuideJumpTo(MBGuide *guide, s16 target) {
    s32 i;
    Object *obj;
    s16 step;
    s16 pos = guide->y;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    MBMotionSet(guide->obj, 0, 0);
    step = (target - pos) / 14;

    for (i = 0; i < 14; i++) {
        pos = guide->y;
        MBGuidePosSet(guide, pos + step, 8);
        HuPrcVSleep();
    }
    MBGuidePosSet(guide, target, 8);
    while (MBMotionCheck(guide->obj) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(guide->obj, -1, 2);
}

// Plays the motion of the guide that is wanted.
void w10_GuideMotionProc(void) {
    MBGuide *guide = HuPrcCurrentGet()->user_data;
    s16 request;

    while (TRUE) {
        HuPrcVSleep();
        if (w10_GuideMotionNo == -1) {
            continue;
        }
        if (w10_GuideMotionNo == -2) {
            w10_GuideMotionNo = -1;
            MBMotionShiftSet(guide->obj, -1, 0, 10, 0);
        } else {
            MBMotionShiftSet(guide->obj, w10_GuideMotionNo, 0, 10, 0);
        }
        request = w10_GuideMotionNo;
        w10_GuideMotionNo = -1;
        while (!MBMotionCheck(guide->obj) && w10_GuideMotionNo == -1) {
            HuPrcVSleep();
        }
        switch (request) {
            case 1:
                MBMotionSet(guide->obj, 3, 2);
                break;
            case 2:
                MBMotionSet(guide->obj, 4, 2);
                break;
            default:
                MBMotionSet(guide->obj, -1, 2);
                break;
        }
    }
}

// Chooses the motion of the guide.
void w10_GuideMotionSet(s16 value) {
    w10_GuideMotionNo = value;
}

// Explains the rules step by step.
void w10_Main(void) {
    Process *self = HuPrcCurrentGet();
    W10SprWork *spr;
    Object *effect;
    s32 i;
    f32 angle;
    f32 scale;

    mbBoardData.data[0] = 0;
    w10_PlayersComSet();
    w10_Guide = MBGuideCreate(w10_GuideMotions, 0);
    HuVecCopyXYZ(&w10_Guide->obj->scale, 1.1f, 1.1f, 1.1f);
    w10_Guide->obj->coords.x -= 1.0f;
    w10_Guide->obj->coords.y -= 2.0f;
    MBGuideFaceCreate(w10_Guide->obj, 2, 8, w10_GuideFaceFile[0]);
    MBGuidePosSet(w10_Guide, 0x42, 8);
    omAddPrcObj(w10_GuideMotionProc, 0x4800, 0, 0)->user_data = w10_Guide;
    HuWinAttrChange(w10_Guide->winId, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    w10_PlayerColorReset();
    w10_StatusColorUpdate();
    HuPrcSleep(3);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    HuPrcSleep(3);
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x624);
    w10_TurnTelopExec();
    w10_DiceExec(1);
    w10_MesExec(w10_Guide, 0x625);
    w10_PlayerWalk();
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x626);
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(0, 100, 100);
    w10_MesExec(w10_Guide, 0x627);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(2);
    w10_PlayerWalk();
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(1, 100, 100);
    w10_MesExec(w10_Guide, 0x628);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(3);
    w10_PlayerWalk();
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(3, 100, 100);
    w10_MesExec(w10_Guide, 0x629);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(5);
    w10_PlayerWalk();
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(4, 100, 100);
    w10_MesExec(w10_Guide, 0x62A);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    HuPrcSleep(10);
    w10_MesExec(w10_Guide, 0x62B);
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_PlayerColorReset();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(5);
    w10_PlayerWalk();
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(7, 100, 100);
    w10_MesExec(w10_Guide, 0x62C);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(5);
    w10_PlayerWalk();
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(8, 100, 100);
    w10_MesExec(w10_Guide, 0x62D);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(2);
    w10_PlayerWalk();
    w10_GuideMotionSet(1);
    HuPrcVSleep();
    spr = w10_MasuPictureCreate(9, 100, 100);
    w10_MesExec(w10_Guide, 0x62E);
    w10_GuideMotionSet(-2);
    w10_MasuPictureKill(spr);
    w10_PlayerLand();
    w10_WipeOut();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_WipeIn();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(1);
    w10_PlayerWalk();
    w10_ExplainHiddenBlock(w10_Guide);
    w10_PlayerLand();
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x632);
    MBStatusDispMoveSet(4);
    w10_GuideJumpTo(w10_Guide, -30);
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    w10_GuideMotionSet(2);
    w10_MesExec(w10_Guide, 0x633);
    w10_GuideMotionSet(-2);
    HuPrcChildLink(self, MBMgCallTutorialCreate());
    HuPrcChildWatch();
    w10_MesExec(w10_Guide, 0x634);
    MBStatusColorSet(0, 2);
    MBStatusColorSet(1, 2);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 2);
    HuPrcSleep(30);
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 1);
    MBStatusColorSet(3, 1);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    w10_GuideMotionSet(2);
    w10_MesExec(w10_Guide, 0x635);
    MBVsSprKill();
    MBStatusColorSet(0, 2);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 1);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    w10_MesExec(w10_Guide, 0x636);
    MBVsSprKill();
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 2);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 2);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck()) {
        HuPrcVSleep();
    }
    w10_MesExec(w10_Guide, 0x637);
    MBStatusColorSet(0, 2);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 1);
    MBStatusColorSet(3, 1);
    w10_MesExec(w10_Guide, 0x638);
    w10_GuideMotionSet(-2);
    HuPrcSleep(15);
    w10_MesExec(w10_Guide, 0x639);
    w10_TalkF = 0;
    HuPrcSleep(1);
    GwSystem.chosenMinigameIndex = -1;
    MBMgCallListCreate(-1);
    MBMgCallListStart();
    MBStatusDispMoveSet(5);
    while (GwSystem.chosenMinigameIndex == -1) {
        HuPrcVSleep();
    }
    MBVsSprKill();
    w10_MesExec(w10_Guide, 0x63A);
    MBMgCallClose();
    w10_TalkF = 1;
    MBStatusHideAll();
    MBBackDecodeSlow();
    Hu3DMotionClear(BoardPlayerGet(0)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(BoardPlayerGet(1)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(BoardPlayerGet(2)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(BoardPlayerGet(3)->player_obj->omObj1->model[0]);
    w10_GuideJumpTo(w10_Guide, 0x69);
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x63B);
    w10_TalkF = 0;
    w10_CameraMasuSet(0x12);
    w10_CameraWait();
    w10_TalkF = 1;
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x63C);
    w10_GuideMotionSet(-2);
    HuPrcSleep(10);
    w10_TalkF = 0;
    w10_CameraMasuSet(0x1C);
    w10_CameraWait();
    w10_TalkF = 1;
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x63D);
    w10_GuideMotionSet(-2);
    HuPrcSleep(10);
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x63E);
    w10_TalkF = 0;
    w10_CameraMasuSet(0x13);
    w10_CameraWait();
    w10_TalkF = 1;
    HuAudFXPlay(0x11E);
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x63F);
    w10_GuideMotionSet(-2);
    HuPrcSleep(10);
    w10_TalkF = 0;
    w10_CameraMasuSet(0x15);
    w10_CameraWait();
    w10_TalkF = 1;
    HuAudFXPlay(0xEB);
    MBModelDispOn(w10_BooObj);
    for (i = 0; i < 256; i += 12) {
        Hu3DModelTPLvlSet(w10_BooObj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(w10_BooObj->omObj2->model[0], i);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(w10_BooObj->omObj1->model[0], 255);
    Hu3DModelTPLvlSet(w10_BooObj->omObj2->model[0], 255);
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x640);
    w10_GuideMotionSet(-2);
    for (i = 255; i >= 0; i -= 12) {
        Hu3DModelTPLvlSet(w10_BooObj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(w10_BooObj->omObj2->model[0], i);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(w10_BooObj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(w10_BooObj->omObj2->model[0], 0);
    MBModelDispOff(w10_BooObj);
    w10_TalkF = 0;
    w10_CameraMasuSet(0x14);
    w10_CameraWait();
    w10_TalkF = 1;
    HuAudFXPlay(0x363);
    MBModelJumpSet(w10_BabyBowserObj, 2.0f, -0.5f);
    MBModelJumpWait(w10_BabyBowserObj);
    MBModelJumpSet(w10_BabyBowserObj, 2.0f, -0.5f);
    MBModelJumpWait(w10_BabyBowserObj);
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x641);
    w10_GuideMotionSet(-2);
    HuAudFXPlay(0x36C);
    effect = MBModelCreate(0x6F, NULL);
    HuVecCopy3F(&effect->coords, &w10_BabyBowserObj->coords);
    effect->coords.z += 20.0f;
    effect->coords.y += 30.0f;
    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        HuVecCopyXYZ(&effect->scale, scale, scale, scale);
        HuMtxRotZF(MODEL(effect->omObj1->model[0]).mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    MBModelDispOff(w10_BabyBowserObj);
    MBModelDispOn(w10_BowserObj);
    for (; scale >= 1.0f; scale -= 1.0) {
        HuVecCopyXYZ(&effect->scale, scale, scale, scale);
        HuMtxRotZF(MODEL(effect->omObj1->model[0]).mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    MBModelKill(effect);
    HuAudFXPlay(0x123);
    MBMotionSet(w10_BowserObj, 0, 2);
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x642);
    w10_GuideMotionSet(-2);
    HuAudFXPlay(0x122);
    MBMotionShiftSet(w10_BowserObj, 1, 0, 10, 2);
    HuPrcSleep(30);
    w10_TalkF = 0;
    w10_CameraMasuSet(0x18);
    w10_CameraWait();
    w10_TalkF = 1;
    w10_GuideMotionSet(-2);
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x643);
    w10_ImageCreate(0, 160, 80);
    w10_GuideMotionSet(1);
    w10_MesExec(w10_Guide, 0x644);
    w10_ImageKill();
    w10_ImageCreate(1, 160, 80);
    w10_MesExec(w10_Guide, 0x645);
    w10_ImageKill();
    w10_ImageCreate(2, 160, 80);
    w10_MesExec(w10_Guide, 0x646);
    w10_GuideMotionSet(-2);
    w10_ImageKill();
    HuPrcSleep(10);
    w10_MesExec(w10_Guide, 0x647);
    w10_GuideJump(w10_Guide);
    w10_MesExec(w10_Guide, 0x648);
    HuAudSeqFadeOut(60);
    InitFadeOut(2, 16);
    WipeColorSet(255, 255, 255);
    HuPrcSleep(16);
    MBGuideKill(w10_Guide);
    MBExit();
    MBOvlBoardEnd();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Explains the hidden blocks: the coins, then the star.
void w10_ExplainHiddenBlock(MBGuide *win) {
    GW_SYSTEM *system = &GwSystem;
    Process *self = HuPrcCurrentGet();
    Process *child;

    HuPrcChildLink(self, MBCameraZoomMotStart(1.6f));
    child = MBKakusiCoinCreate(system->current_player_index);
    MBHitBlockWaitSet();
    HuPrcChildWatch();
    w10_GuideMotionSet(1);
    w10_MesExec(win, 0x62F);
    w10_GuideMotionSet(-2);
    MBHitBlockWaitReset();
    while (!MBHitBlockWaitGet()) {
        HuPrcVSleep();
    }
    HuPrcChildLink(self, child);
    HuPrcChildWatch();
    w10_MesExec(win, 0x630);
    child = MBKakusiStarCreate(system->current_player_index);
    MBHitBlockWaitSet();
    MBHitBlockWaitReset();
    while (!MBHitBlockWaitGet()) {
        HuPrcVSleep();
    }
    w10_MesSet(win, 0x631);
    MBHitBlockWaitReset();
    HuPrcChildLink(self, child);
    HuPrcChildWatch();
    w10_MesWait(win);
    w10_GuideMotionSet(-2);
    HuPrcChildLink(self, MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
    HuPrcSleep(1);
}

// Asks whether to leave; returns the answer.
s16 w10_QuitAsk(s32 player) {
    MBSprSet *back;
    MBSprSet *frame;
    void *data;
    s16 size[2];
    s16 win;
    s16 choice;

    HuAudSeqVolSet(0x60);
    back = MBSprSetCreate(1, 0);
    data = DataRead(0xA00D6);
    back->model[0] = SprAnimRead(data);
    SprAnimSet(back->spriteGroup, 0, back->model[0], 0);
    SprPrioSet(back->spriteGroup, 0, 9);
    SprAttrSet(back->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(back->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(back->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(back->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    frame = MBSprSetCreate(2, 0);
    data = DataRead(0xA01E0);
    frame->model[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(frame->spriteGroup, 0, frame->model[0], 0);
    SprPrioSet(frame->spriteGroup, 0, 8);
    SprAttrSet(frame->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(frame->spriteGroup, 0, 0x9E, 0x78);
    HuSprColorSet(frame->spriteGroup, 0, 0x0, 0x0, 0xFF);
    data = DataRead(0xA01E1);
    frame->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(frame->spriteGroup, 1, frame->model[1], 0);
    SprPrioSet(frame->spriteGroup, 1, 7);
    SprAttrSet(frame->spriteGroup, 1, HUSPR_ATTR_XLU);
    SprPosSet(frame->spriteGroup, 1, 0x9E, 0x78);
    HuWinMesMaxSizeGet(1, size, 0x649);
    win = HuWinCreate(0x49, 0x4B, size[0], size[1], 0, WIN_CREATE_CENTER);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinStub(win);
    HuWinMesSet(win, 0x649, -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(win, 1 << player);
    choice = HuWinChoiceWait(win, 0, 0);
    HuWinKill(win);
    HuAudSeqVolSet(0x7F);
    MBSprSetKill(back);
    MBSprSetKill(frame);
    return choice == 1;
}

// Asks to leave when start is pressed.
void w10_QuitCheck(void) {
    Vec2f pos;
    s32 turn;
    s32 i;

    while (TRUE) {
        HuPrcVSleep();
        if (WipeStatGet() != 0 || WipeState == 3) {
            continue;
        }
        turn = GetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if (!(ContBtnDown[i] & START_BUTTON) || w10_TalkF == 0) {
                continue;
            }
            MBDiceSoundStop(turn);
            MBCameraPos2DGet(&pos);
            MBCameraPos2DSet(&pos);
            HuWinPauseF = 1;
            omAllPause();
            HmfPauseF = 1;
            if (w10_QuitAsk(i)) {
                HuAudSeqFadeOut(90);
                InitFadeOut(0, 16);
                HuPrcSleep(17);
                MBExit();
                MBOvlBoardEnd();
                omOvlReturnEx(1);
                omOvlKill();
                HuPrcVSleep();
            }
            HmfPauseF = 0;
            omAllResume();
            HuWinPauseF = 0;
            MBDiceSoundResume(turn);
            break;
        }
    }
}

// Entry: creates figures and tasks.
void w10_OvlEntry0(void) {
    Vec dir;
    SpaceData *space;
    GW_PLAYER *player;
    s16 masu;
    s32 i;

    PlayMusic(5);
    Hu3DCamInit(2);
    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBObjectSetup(0x3B, 0x50, 0, 0);
    space = GetSpaceData(0x1C);
    MBVecDirGet(&space->coords, &GetSpaceData(0x17)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    for (i = 0; i < 4; i++) {
        BoardPlayerGet(i)->coins = 10;
    }
    w10_ToadInit();
    w10_BooInit();
    w10_BabyBowserInit();
    w10_BowserInit();
    MBMasuEventTblAdd(w10_MasuEventTbl);
    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        masu = MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index);
        MBPlayerPosMasuSet(i, masu);
        MBPlayerForwardSet(i);
    }
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    MBCameraPos3DSet(&BoardPlayerGet(-1)->player_obj->coords);
    omAddPrcObj(w10_Main, 0xEFFF, 0, 0);
    omAddPrcObj(w10_CameraMain, 0x1005, 0, 0);
    omPrcSetStatBit(omAddPrcObj(w10_QuitCheck, 0x1005, 0, 0), OM_STAT_NO_ALL_PAUSE);
}
