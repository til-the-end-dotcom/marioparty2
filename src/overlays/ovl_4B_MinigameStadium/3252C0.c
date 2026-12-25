/*
 * The board of the Mini-Game Stadium (board 6), used by the Trial Mode: a game without stars in which only the
 * minigames and the coins count. The rules of a turn are the ones of the shared board code; this file has the entries,
 * the Toads around the track and the events of the spaces.
 * Passing the start pays 10 coins (stadium_TurnShow). Mario Party 3 has no such board.
 */
#include "common.h"
#include "game/board.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

extern Object *stadium_ToadLast; // Toad created last
extern Object *stadium_Toads[]; // the nine Toads who watch
extern event_table_entry stadium_MasuEventTbl; // events of the spaces
extern Object *stadium_ToadObj; // the Toad who explains the board
extern Object *stadium_ObjA5; // object 0xA5
extern s16 stadium_LookWait[]; // frames between two looks, by mode
extern f32 stadium_LookSpeedY[]; // speed upwards, by mode
extern f32 stadium_LookGravity[]; // how fast that speed drops, by mode
extern s16 stadium_ToadMasu[]; // space of each Toad

void stadium_Setup(void);
void stadium_ToadCreate(s16 index);
void stadium_ToadObjCreate(void);
void stadium_ObjA5Create(void);
void stadium_ToadCreateAll(void);

// Chooses the stadium as the board and goes to the overlay that starts a board.
void stadium_Goto(void) {
    GwSystem.current_board_index = 6;
    _SetFlag(FLAG_STADIUM);
    omInitObjMan(10, 0);
    omOvlGotoEx(OVL_BOARD_START, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Clears the four players' windows and returns.
void stadium_Clear(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    omOvlReturnEx(1);
}

// Sets up objects, lights and the figures of the board.
void stadium_Setup(void) {
    omInitObjMan(160, 80);
    HmfLightColorSet(1, 100, 100, 100);
    HmfLightColorSet(2, 200, 200, 200);
    MBObjectSetup(43, 70, 45, 0);
    stadium_ToadObjCreate();
    stadium_ObjA5Create();
    stadium_ToadCreateAll();
}

// Entry: arrives with music.
void stadium_OvlEntry1(void) {
    PlayMusic(0x36);
    Hu3DCamInit(2);
    stadium_Setup();
    MBMasuEventTblAdd(&stadium_MasuEventTbl);
    MBStart(0);
}

// Entry: returns without music.
void stadium_OvlEntry2(void) {
    Hu3DCamInit(1);
    stadium_Setup();
    MBStart(1);
}

// Creates the Toad on space 0x17.
void stadium_ToadObjCreate(void) {
    Object *obj = MBModelCreate(0xA7, NULL);

    MBModelTempAllocFree(obj);
    stadium_ToadObj = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &GetSpaceData(0x17)->coords);
    MBMapFullIconObjAdd(6, obj, 0, 0);
}

// Creates the scenery object 0xA5.
void stadium_ObjA5Create(void) {
    Object *obj = MBModelCreate(0xA5, NULL);

    Hu3DModelAttrChange(obj->omObj1->model[0], HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
    Hu3DModelRemakeStatic(obj->omObj1->model[0]);
    MBModelTempAllocFree(obj);
    stadium_ObjA5 = obj;
    obj->flags |= 2;
}

// Turns a Toad to the player on turn.
void stadium_ToadLookPlayer(void) {
    Vec dir;
    Object *obj = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        MBVecDirGet(&obj->coords, &BoardPlayerGet(-1)->player_obj->coords, &dir);
        MBVecTurnCreate(&obj->rot, &dir, &obj->rot, 6);
        HuPrcSleep(7);
    }
}

// Lets a Toad jump and turn to the player now and then.
void stadium_ToadLookRandom(void) {
    Vec dir;
    Object *obj;
    s32 timer;
    s32 mode;

    timer = 0;
    obj = HuPrcCurrentGet()->user_data;
    while (TRUE) {
        if (timer == 0) {
            mode = rand8() % 3;
            timer = (rand8() % 30) + stadium_LookWait[mode];
            obj->velocity.y = stadium_LookSpeedY[mode] / 10.0f;
            obj->velocity.z = stadium_LookGravity[mode] / 10.0f;
        }
        timer--;
        MBVecDirGet(&obj->coords, &BoardPlayerGet(-1)->player_obj->coords, &dir);
        MBVecTurnCreate(&obj->rot, &dir, &obj->rot, 6);
        HuPrcSleep(7);
    }
}

// Creates one of the nine Toads who watch.
void stadium_ToadCreate(s16 index) {
    Object *obj;

    if (stadium_Toads[index] == NULL) {
        if (stadium_ToadLast == NULL) {
            obj = MBModelCreate(0xA6, NULL);
            MBModelTempAllocFree(obj);
            stadium_ToadLast = obj;
        } else {
            obj = MBModelLinkCreate(stadium_ToadLast);
        }
        stadium_Toads[index] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &GetSpaceData(stadium_ToadMasu[index])->coords);
        omAddPrcObj((index & 1) ? stadium_ToadLookRandom : stadium_ToadLookPlayer, 0x4800, 0, 0)->user_data = obj;
    }
}

// Creates the nine figures.
void stadium_ToadCreateAll(void) {
    s32 i;

    stadium_ToadLast = NULL;
    for (i = 0; i < 9; i++) {
        stadium_Toads[i] = 0;
        stadium_ToadCreate(i);
    }
}

// Event of a space: the player goes on along link 1.
void stadium_EventNextMasu(void) {
    MBMoveNextMasuSet(-1, 1, 0);
}

// Shows turn and rank of the player on turn.
void stadium_TurnShow(void) {
    GW_SYSTEM *system = &GwSystem;
    char turnStr[8];
    char rankStr[8];
    Process *self;

    MBDiceNumberKill(system->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    MBPlayerTurnMasu(-1, 8, 0x17);
    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBCameraZoomMotStart(1.6f));
    HuPrcChildWatch();
    HuAudFXPlay(0x11E);
    MBDlgWinExec(0x29, 0x6C0);
    MBCoinChangeCreate(system->current_player_index, 10);
    MBCoinTakeCreate(system->current_player_index, 10);
    HuPrcSleep(30);
    if (system->total_turns == system->current_turn) {
        MBDlgWinExec(0x29, 0x6C3);
    } else {
        if (system->total_turns - system->current_turn < 5) {
            sprintf(turnStr, "%d", system->total_turns - system->current_turn + 1);
            MBDlgWinInsertCreate(0x29, 0x6C2, (s32)turnStr, NULL, NULL, NULL, NULL);
        } else {
            sprintf(turnStr, "%d", system->current_turn);
            sprintf(rankStr, "%d", MBPlayerRankGet(system->current_player_index) + 1);
            MBDlgWinInsertCreate(0x29, 0x6C1, (s32)turnStr, (s32)rankStr, NULL, NULL, NULL);
        }
        MBDlgWinClose();
        MBDlgWinKill();
    }
    MBDiceNumberDisp(system->current_player_index);
    self = HuPrcCurrentGet();
    HuPrcChildLink(self, MBCameraZoomMotStart(1.3f));
    HuPrcChildWatch();
}

// Hides the figure of the player on turn.
void stadium_PlayerHide(void) {
    BoardPlayerGet(-1)->player_obj->flags |= 1;
}

// Shows the figure of the player on turn.
void stadium_PlayerShow(void) {
    BoardPlayerGet(-1)->player_obj->flags &= ~1;
}
