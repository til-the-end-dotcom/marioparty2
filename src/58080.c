/*
 * Board: many small helpers. Answering windows for players and the computer, objects that move and
 * turn over time (MBTween), slots for sprites, effects and texture animations, camera moves, rank and
 * score, music fades and the face of the guide.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/101840.c.
 */
#include "common.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/window.h"
#include "game/board.h"
#include "game/object.h"
#include "math.h"
#include "game/malloc.h"
#include "game/gamework_data.h"
#include "game/effect.h"
#include "libfuncs.h"

typedef struct MBSprSlot {
    s16 group;
    s16 sprite;
} MBSprSlot;

typedef struct MBEffSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ HuEffPool *work;
} MBEffSlot;

typedef struct MBTexAnimSlot {
    /* 0x00 */ void *data;
    /* 0x04 */ s16 motion;
} MBTexAnimSlot;

extern s32 mbWinComWaitSetting;
extern s32 mbWinComWait;
extern omObjData *mbTweenObj[32];
extern s32 mbMovieSprSlot; // sprite slot of the picture made by MBWipeSprCreate
extern omObjData *mbBackScaleProc; // runs the waving of the flag, the name is wrong
extern s32 mbCameraZoomProc; // model of the flag, the name is wrong
extern MBSprSlot mbSprSlot[16];

extern MBEffSlot mbEffSlot[16];
extern MBTexAnimSlot mbTexAnimSlot[16];
extern s8 mbMusicPauseVolMax; // volume before the fade
extern f32 mbMusicPauseVol;
extern f32 mbMusicPauseVolStep;

void sMBWinComWaitNextSet(s32);
void sMBWinInputExec(s32, s32, s32);
void sMBWinPairInputExec(s32, s32, s32, s32);
void sMBWinAnyInputExec(s32, s32);
void MBTexAnimSlotKill(s32 index);
s32 sMBModelMoveStepMain(Object *, Vec *, f32, Vec *);
void sMBTweenMoveMain(omObjData *obj);
void sMBTweenArcMain(omObjData *obj);
void sMBTweenTurnMain(omObjData *obj);
void sMBMotionEndShiftMain(omObjData *obj);
void sMBFlagWaveMain(omObjData *obj);
void sMBEffSlotMain(omObjData *obj);
void sMBCameraPosMoveMain(omObjData *obj);
void MBWipeSprKill(void);

// Opens an empty window that is w characters wide and h lines high.
s32 MBWinBlankCharCreate(s16 x, s16 y, s32 w, s32 h) {
    s16 win = HuWinCreate(x, y, w * 11 + 8, h * 14 + 6, 0, 0);
    s32 id = win;

    HuWinBGTPLvlSet(id, 200);
    HuWinStub(win);
    HuWinAttrChange(id, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(id, 0);
    return win;
}

// Opens a window that turns and grows out of its middle.
void MBWinSpinOpen(s32 win) {
    s32 i;
    f32 scale;

    HuAudFXPlay(0x31C);
    HuWinInputLockSet(win, 1);
    HuWinCenterPointSet(win, 0, 0);
    HuWinZRotSet(win, 180.0f);
    HuWinScaleSet(win, 0.0f, 0.0f);
    for (i = 0; i <= 180; i += 20) {
        HuPrcVSleep();
        HuWinZRotSet(win, 180.0f - i);
        scale = i / 180.0f;
        HuWinScaleSet(win, scale, scale);
    }
    HuWinInputLockSet(win, 0);
}

// Lets a window turn and shrink away, then removes it.
void MBWinSpinClose(s32 win) {
    s32 i;
    f32 scale;

    HuAudFXPlay(0x31D);
    for (i = 180; i >= 0; i -= 20) {
        HuPrcVSleep();
        HuWinZRotSet(win, (180 - i) * 2);
        scale = i / 180.0f;
        HuWinScaleSet(win, scale, scale);
    }
    HuWinKill(win);
    HuPrcSleep(1);
}

// Set how long the computer player looks at a message.
void MBWinComWaitSet(s32 speed) {
    mbWinComWaitSetting = speed;
    sMBWinComWaitNextSet(speed);
}

// Boards read it at choices.
s32 MBWinComWaitGet(void) {
    return mbWinComWaitSetting;
}

// Set the wait the computer player uses for its next button press.
void sMBWinComWaitNextSet(s32 wait) {
    mbWinComWait = wait;
}

// Wait for one player to close the window.
void MBWinInputWait(s32 winId, s32 playerNo) {
    sMBWinInputExec(winId, playerNo, 0);
}

// Wait for one player while the text prints.
void MBWinInputTextWait(s32 winId, s32 playerNo) {
    sMBWinInputExec(winId, playerNo, 1);
}

const char mbCharNameStrDKJa[] = "\x18\x05";
const char mbCharNameStrWarioJa[] = "\x18\x04";
const char mbCharNameStrYoshiJa[] = "\x18\x03";
const char mbCharNameStrPeachJa[] = "\x18\x02";
const char mbCharNameStrLuigiJa[] = "\x18\x01";
const char mbCharNameStrMarioJa[] = "\x18";
const char mbCharNameStrDK[] = "DK    ";
const char mbCharNameStrWario[] = "Wario ";
const char mbCharNameStrYoshi[] = "Yoshi ";
const char mbCharNameStrPeach[] = "Peach ";
const char mbCharNameStrLuigi[] = "Luigi ";
const char mbCharNameStrMario[] = "Mario ";

// Let one player (or the computer) answer a window.
void sMBWinInputExec(s32 winId, s32 playerNo, s32 textF) {
    s16 inputs[MB_MAX_PLAYERS];
    s32 hasCom = 0;
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 i;

    hasCom = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == playerNo) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                hasCom = 1;
                inputs[gPlayers[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBits[gPlayers[i].port]);
                inputs[gPlayers[i].port] = -1;
            }
        } else {
            inputs[gPlayers[i].port] = 0;
        }
    }

    if (hasCom != 0) {
        HuWinAttrChange(winId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        mbWinComWait = mbWinComWaitSetting;
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    if (textF == 0) {
        while (HuWinStatGet(winId) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
            HuPrcVSleep();
        }
        HuWinData[winId].stat = 7;
    }
    HuWinComKeyReset();
}

// Wait for either of two players to close the window.
void MBWinPairInputWait(s32 winId, s32 playerNo1, s32 playerNo2) {
    sMBWinPairInputExec(winId, playerNo1, playerNo2, 0);
}

// Wait for either of two players while the text prints.
void MBWinPairInputTextWait(s32 winId, s32 playerNo1, s32 playerNo2) {
    sMBWinPairInputExec(winId, playerNo1, playerNo2, 1);
}

// Waits until either of two players answers a window.
void sMBWinPairInputExec(s32 winId, s32 playerNo1, s32 playerNo2, s32 textF) {
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i == playerNo1) || (i == playerNo2)) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                inputs[gPlayers[i].port] = -0x8000;
            } else {
                mask |= padBits[gPlayers[i].port];
                inputs[gPlayers[i].port] = -1;
            }
        } else {
            inputs[gPlayers[i].port] = 0;
        }
    }

    if (mask) {
        HuWinPadMaskSet(winId, mask);
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    } else {
        HuWinAttrChange(winId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        mbWinComWait = mbWinComWaitSetting;
    }

    if (textF == 0) {
        while (HuWinStatGet(winId) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
            HuPrcVSleep();
        }
        HuWinData[winId].stat = 7;
    }
    HuWinComKeyReset();
}

// Wait for any player to close the window.
void MBWinAnyInputWait(s32 winId) {
    sMBWinAnyInputExec(winId, 0);
}

// Let a player pick a choice in a window.
void MBPlayerChoiceExec(s32 winId) {
    sMBWinAnyInputExec(winId, 1);
}

// Waits until any human player answers a window.
void sMBWinAnyInputExec(s32 winId, s32 textF) {
    s16 padInput[MB_MAX_PLAYERS];
    u8 padBit[MB_MAX_PLAYERS] = {1, 2, 4, 8};
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }

    if (i == MB_MAX_PLAYERS) {
        HuWinAttrChange(winId, WIN_ATTR_COM_KEY, WIN_ATTR_COM_KEY);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        mbWinComWait = mbWinComWaitSetting;
        if (textF == 0) {
            while (HuWinStatGet(winId) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
                HuPrcVSleep();
            }
            HuWinData[winId].stat = 7;
        }
    } else {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                padInput[gPlayers[i].port] = 0;
            } else {
                mask |= padBit[gPlayers[i].port];
                padInput[gPlayers[i].port] = -1;
            }
        }
        HuWinPadMaskSet(winId, mask);
        HuWinComKeyGet(padInput[0], padInput[1], padInput[2], padInput[3]);
        if (textF == 0) {
            while (HuWinStatGet(winId) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
                HuPrcVSleep();
            }
            HuWinData[winId].stat = 7;
        }
    }
    HuWinComKeyReset();
}

// Wait for the choice in a window.
void MBDlgWinChoiceWait(s32 winId) {
    HuWinPadMaskSet(winId, 0xF);
    HuWinComKeyGet(-1, -1, -1, -1);
    while ((HuWinStatGet(winId)) != 0) {
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Empties the list of tween objects.
void MBTweenInit(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        mbTweenObj[i] = NULL;
    }
}

// Deletes the tween objects that have stopped.
void MBTweenStoppedKill(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        omObjData *obj = mbTweenObj[i];

        if (obj == NULL) {
            continue;
        }
        if (obj->func == sMBTweenMoveMain || obj->func == sMBTweenArcMain || obj->func == sMBTweenTurnMain) {
            if (mbTweenObj[i]->stat & 4) {
                mbTweenObj[i]->data = NULL;
                omDelObj(mbTweenObj[i]);
            }
        }
    }
}

// Moves a model, or a player when there is no model, one step toward the target.
void sMBTweenMoveMain(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            gPlayers[obj->work[0]].player_obj->coords.x = obj->trans.x;
            gPlayers[obj->work[0]].player_obj->coords.y = obj->trans.y;
            gPlayers[obj->work[0]].player_obj->coords.z = obj->trans.z;
            omDelObj(obj);
            return;
        }
        gPlayers[obj->work[0]].player_obj->coords.x += obj->scale.x;
        gPlayers[obj->work[0]].player_obj->coords.y += obj->scale.y;
        gPlayers[obj->work[0]].player_obj->coords.z += obj->scale.z;
        return;
    }
    if (obj->work[1] == 0) {
        target->coords.x = obj->trans.x;
        target->coords.y = obj->trans.y;
        target->coords.z = obj->trans.z;
        obj->data = NULL;
        omDelObj(obj);
        return;
    }
    target->coords.x += obj->scale.x;
    target->coords.y += obj->scale.y;
    target->coords.z += obj->scale.z;
}

// Starts a straight move to a position that takes the given number of frames.
omObjData *MBTweenMoveCreate(s32 player, Vec *pos, s32 time, Object *target) {
    omObjData *obj = omAddObj(0x1000, 0, 0, -1, sMBTweenMoveMain);
    s32 i;

    obj->work[0] = player;
    obj->work[1] = time;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (target == NULL) {
        obj->scale.x = (pos->x - gPlayers[player].player_obj->coords.x) / time;
        obj->scale.y = (pos->y - gPlayers[player].player_obj->coords.y) / time;
        obj->scale.z = (pos->z - gPlayers[player].player_obj->coords.z) / time;
    } else {
        obj->scale.x = (pos->x - target->coords.x) / time;
        obj->scale.y = (pos->y - target->coords.y) / time;
        obj->scale.z = (pos->z - target->coords.z) / time;
    }
    obj->data = target;
    for (i = 0; i < 32; i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            break;
        }
    }
    return obj;
}

// Moves a model or a player one step along a curve.
void sMBTweenArcMain(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            gPlayers[obj->work[0]].player_obj->coords.x = obj->trans.x;
            gPlayers[obj->work[0]].player_obj->coords.y = obj->trans.y;
            gPlayers[obj->work[0]].player_obj->coords.z = obj->trans.z;
            omDelObj(obj);
            return;
        }
        gPlayers[obj->work[0]].player_obj->coords.x += obj->scale.x;
        gPlayers[obj->work[0]].player_obj->coords.y += obj->scale.y;
        gPlayers[obj->work[0]].player_obj->coords.z += obj->scale.z;
        gPlayers[obj->work[0]].player_obj->coords.x += sinf(obj->work[1] * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.x - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.x;
        gPlayers[obj->work[0]].player_obj->coords.y += sinf(obj->work[1] * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.y - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.y;
        gPlayers[obj->work[0]].player_obj->coords.z += sinf(obj->work[1] * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.z - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.z;
    } else {
        if (obj->work[1] == 0) {
            target->coords.x = obj->trans.x;
            target->coords.y = obj->trans.y;
            target->coords.z = obj->trans.z;
            obj->data = NULL;
            omDelObj(obj);
            return;
        }
        target->coords.x += obj->scale.x;
        target->coords.y += obj->scale.y;
        target->coords.z += obj->scale.z;
        target->coords.x += sinf(obj->work[1] * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.x - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.x;
        target->coords.y += sinf(obj->work[1] * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.y - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.y;
        target->coords.z += sinf(obj->work[1] * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.z - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI / 180.0)) * obj->rot.z;
    }
}

// Starts a curved move of a player (number 0 or more) or a model.
omObjData *MBTweenArcCreate(s32 target, Vec *pos, s32 time, Vec *rot) {
    s32 player = -1;
    omObjData *obj = omAddObj(0x1000, 0, 0, -1, sMBTweenArcMain);
    s32 i;

    if (target >= 0) {
        player = target;
        target = 0;
        obj->work[0] = player;
    }
    obj->work[1] = time;
    obj->work[2] = time;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (target == 0) {
        obj->scale.x = (pos->x - gPlayers[player].player_obj->coords.x) / time;
        obj->scale.y = (pos->y - gPlayers[player].player_obj->coords.y) / time;
        obj->scale.z = (pos->z - gPlayers[player].player_obj->coords.z) / time;
    } else {
        obj->scale.x = (pos->x - ((Object *)target)->coords.x) / time;
        obj->scale.y = (pos->y - ((Object *)target)->coords.y) / time;
        obj->scale.z = (pos->z - ((Object *)target)->coords.z) / time;
    }
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    obj->data = (void *)target;
    for (i = 0; i < 32; i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            break;
        }
    }
    return obj;
}

// Turns a model or a player one step toward the final direction.
void sMBTweenTurnMain(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            gPlayers[obj->work[0]].player_obj->rot.x = obj->rot.x;
            gPlayers[obj->work[0]].player_obj->rot.y = obj->rot.y;
            gPlayers[obj->work[0]].player_obj->rot.z = obj->rot.z;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
        gPlayers[obj->work[0]].player_obj->rot.x = sinf(obj->scale.y * (M_PI / 180.0));
        gPlayers[obj->work[0]].player_obj->rot.y = 0.0f;
        gPlayers[obj->work[0]].player_obj->rot.z = cosf(obj->scale.y * (M_PI / 180.0));
    } else {
        if (obj->work[1] == 0) {
            target->rot.x = obj->rot.x;
            target->rot.y = obj->rot.y;
            target->rot.z = obj->rot.z;
            obj->data = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
        target->rot.x = sinf(obj->scale.y * (M_PI / 180.0));
        target->rot.y = 0.0f;
        target->rot.z = cosf(obj->scale.y * (M_PI / 180.0));
    }
}

// Starts turning a model or a player toward a point, the shorter way round.
omObjData *MBTweenTurnCreate(s32 player, Vec *target, s32 time, Object *model) {
    Vec dir;
    omObjData *obj;
    f32 start;
    f32 end;
    s32 i;

    if (model == NULL) {
        MBVecDirGet(&gPlayers[player].player_obj->coords, target, &dir);
    } else {
        MBVecDirGet(&model->coords, target, &dir);
    }
    obj = omAddObj(0x1000, 0, 0, -1, sMBTweenTurnMain);
    obj->work[0] = player;
    obj->work[1] = time;
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    if (model == NULL) {
        start = MBVecAngleGet(&gPlayers[player].player_obj->rot);
        end = MBVecAngleGet(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    } else {
        start = MBVecAngleGet(&model->rot);
        end = MBVecAngleGet(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    }
    obj->scale.y = start;
    obj->scale.x = (end - start) / time;
    obj->data = model;
    for (i = 0; i < 32; i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            break;
        }
    }
    return obj;
}

// Start a jump with the given speed and gravity.
void MBModelJumpSet(Object *obj, f32 speed, f32 gravity) {
    obj->velocity.y = speed;
    obj->velocity.z = gravity;
}

// 1 while the jump is going on.
s32 MBModelJumpCheck(Object *obj) {
    if (obj->velocity.z == 0.0f) {
        return 0;
    } else {
        return 1;
    }
}

// Wait for the jump to end.
void MBModelJumpWait(Object *obj) {
    while (MBModelJumpCheck(obj) != 0) {
        HuPrcVSleep();
    }
}

// Object function: lets the flag of the start model wave.
void sMBFlagWaveMain(omObjData *obj) {
    Hu3DModelObjVtxBlendEx(obj->mdlcnt, obj->mtncnt, sinf(obj->trans.x * (M_PI / 180.0)) / 2.0f + 0.5f, "030-hata1", "hata2", 0);
    obj->trans.x += 20.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
}

// Starts the waving of the flag on a model.
void MBFlagWaveCreate(s32 model) {
    mbCameraZoomProc = (u16)ModelRead3(0xA0075, 0x2AD);
    Hu3DModelVtxBufferCopy(model);
    mbBackScaleProc = omAddObj(0x1000, 0, 0, -1, sMBFlagWaveMain);
    mbBackScaleProc->trans.x = 0.0f;
    mbBackScaleProc->mdlcnt = model;
    mbBackScaleProc->mtncnt = mbCameraZoomProc;
    omSetStatBit(mbBackScaleProc, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Stops the waving of the flag. The name is wrong: it has nothing to do with the camera.
void MBCameraProcKill(void) {
    if (mbBackScaleProc != NULL) {
        omDelObj(mbBackScaleProc);
        mbBackScaleProc = NULL;
    }
    if (mbCameraZoomProc != -1) {
        Hu3DModelKill(mbCameraZoomProc);
        mbCameraZoomProc = -1;
    }
}

// Makes the model of a star.
s32 MBStarModelCreate(void) {
    return (u16)ModelRead3(0xA0158, 0x2B9);
}

// Makes the model of a coin.
s32 MBCoinModelCreate(void) {
    return (u16)ModelRead3(0xA0155, 0x2A9);
}

// Does nothing.
void func_80059398_59F98(void) {
}

// Leaves the board for the last overlay with a new event (see sMBOvlEventCall). The name and the second
// parameter, which is the event, are wrong.
void MBPtclModelKill(s32 unused, s16 model) {
    sMBOvlEventCall(model);
}

// Empties the list of waiting motion changes. Nothing calls it.
void MBMotionEndShiftInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbMotionEndShiftObjs[i].object = NULL;
        mbMotionEndShiftObjs[i].obj = NULL;
    }
}

// Cancels every waiting motion change. Nothing calls it.
void MBMotionEndShiftClose(void) {
    MBMotionShift *follow;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMotionEndShiftObjs); i++) {
        follow = &mbMotionEndShiftObjs[i];
        if (follow->obj != NULL) {
            omDelObj(follow->obj);
            follow->obj = NULL;
        }
    }
}

// When the current motion ends, blend to the stored next motion.
void sMBMotionEndShiftMain(omObjData *obj) {
    MBMotionShift *entry = &mbMotionEndShiftObjs[obj->work[0]];

    if (Hu3DMotionTimeGet(entry->object->omObj1->model[0]) == Hu3DModelMotionMaxTimeGet(entry->object->omObj1->model[0])) {
        MBMotionShiftSet(entry->object, entry->motionNo, 0, 10, entry->attr);
        entry->object = NULL;
        entry->obj = NULL;
        omDelObj(obj);
    }
}

// Queue a motion to blend into when the current one ends. Returns the slot, or -1.
u32 MBMotionEndShiftSet(Object *model, s16 motion, s16 attr) {
    omObjData *obj;
    MBMotionShift *follow;
    s32 i;
    s32 ret;

    for (i = 0; i < ARRAY_COUNT(mbMotionEndShiftObjs); i++) {
        follow = &mbMotionEndShiftObjs[i];
        if (follow->obj == NULL) {
            break;
        }
    }

    if (i != ARRAY_COUNT(mbMotionEndShiftObjs)) {
        obj = omAddObj(0x2000, 0, 0, -1, sMBMotionEndShiftMain);
        follow->obj = obj;
        obj->work[0] = i;
        follow->object = model;
        follow->motionNo = motion;
        follow->attr = attr;
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

// Blends to a motion in a fixed time. Nothing calls it.
void MBMotionShiftSetQuick(Object *obj, s16 motion, s32 attr) {
    MBMotionShiftSet(obj, motion, 0, 10, attr & 0xFFFF);
}

// Wait for a model's motion to reach its end.
void MBModelMotionWait(Object *obj) {
    while (!(MBMotionCheck(obj) & 1)) {
        HuPrcVSleep();
    }
}

// Marks the sprite slots of the board as free.
void MBSprSlotInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbSprSlot[i].group = -1;
        mbSprSlot[i].sprite = -1;
    }
}

// Removes the sprite of a slot.
void MBSprSlotKill(s32 index) {
    MBSprSlot *entry = &mbSprSlot[index];

    if (entry->group != -1) {
        SprKill(entry->group);
        entry->group = -1;
    }
    if (entry->sprite != -1) {
        SprAnimKill(entry->sprite);
        entry->sprite = -1;
    }
}

// Removes the sprites of every slot.
void MBSprSlotKillAll(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        MBSprSlotKill(i);
    }
}

// Shows a picture as a sprite and returns its slot.
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y) {
    MBSprSlot *entry;
    void *data;
    s32 i;
    s32 ret;

    for (i = 0; i < 16; i++) {
        entry = &mbSprSlot[i];
        if (entry->group == -1) {
            break;
        }
    }
    if (i != 16) {
        entry->group = SprCreate(1, 5);
        data = DataRead(dataNum);
        entry->sprite = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(entry->group, 0, entry->sprite, 0);
        HuSprAnmModeSet(entry->group, 0, HUSPR_ANM_FRAMES);
        SprPrioSet(entry->group, 0, prio);
        SprAttrSet(entry->group, 0, HUSPR_ATTR_XLU);
        SprPosSet(entry->group, 0, x, y);
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

// Moves the sprite of a slot.
void MBSprSlotPosSet(s32 index, s32 x, s16 y) {
    SprPosSet(mbSprSlot[index].group, 0, x, y);
}

// Sets how solid the sprite of a slot is.
void MBSprSlotTPLvlSet(s32 index, u8 alpha) {
    HuSprAlphaSet(mbSprSlot[index].group, 0, alpha);
}

// Sets the size of the sprite of a slot.
void MBSprSlotScaleSet(s32 index, f32 x, f32 y) {
    SprScaleSet(mbSprSlot[index].group, 0, x, y);
}

// Sets attribute bits of the sprite of a slot.
void MBSprSlotAttrSet(s32 index, s32 attr) {
    SprAttrSet(mbSprSlot[index].group, 0, attr);
}

// Clears attribute bits of the sprite of a slot.
void MBSprSlotAttrReset(s32 index, s32 attr) {
    SprAttrReset(mbSprSlot[index].group, 0, attr);
}

// Sets the animation speed of the sprite of a slot.
void MBSprSlotAnmSpeedSet(s32 index, f32 speed) {
    HuSprAnmSpeedSet(mbSprSlot[index].group, 0, speed);
}

// Sets the color of the sprite of a slot.
void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b) {
    HuSprColorSet(mbSprSlot[index].group, 0, r, g, b);
}

// Marks the effect slots of the board as free.
void MBEffSlotInit(void) {
    s32 i;

    HmfSprInit(32);
    for (i = 0; i < 16; i++) {
        mbEffSlot[i].work = NULL;
        mbEffSlot[i].obj = NULL;
    }
}

// Object function: updates the effects of a slot.
void sMBEffSlotMain(omObjData *obj) {
    HuEffPoolUpdate(mbEffSlot[obj->work[0]].work);
}

// Creates a pool of effects and returns its slot, or -1.
s32 MBEffSlotCreate(s32 dataNum, s16 count) {
    MBEffSlot *slot;
    s32 i;

    for (i = 0; i < 16; i++) {
        slot = &mbEffSlot[i];
        if (slot->work == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
        slot->work = HuEffPoolCreate(dataNum, count);
        slot->obj = omAddObj(0x3000, 0, 0, -1, sMBEffSlotMain);
        slot->obj->work[0] = i;
    return i;
}

// Starts an effect of a slot at a position.
void MBEffSlotStart(s32 index, f32 x, f32 y, f32 z, s16 mode) {
    HuEffPoolStart(mbEffSlot[index].work, 0, x, y, z, mode);
}

// Starts an effect of a slot that only one camera shows.
void MBEffSlotStartCamera(s32 index, s16 camera, f32 x, f32 y, f32 z, s16 mode) {
    HuEffPoolStart(mbEffSlot[index].work, camera, x, y, z, mode);
}

// Sets the size of the effects of a slot.
void MBEffSlotScaleSet(s32 index, f32 x, f32 y, f32 z) {
    HuEffPoolScaleSet(mbEffSlot[index].work, x, y, z);
}

// Removes the effects of a slot.
void MBEffSlotKill(s32 index) {
    MBEffSlot *slot = &mbEffSlot[index];

    if (slot->work != NULL) {
        HuEffPoolKill(slot->work);
        slot->work = NULL;
    }
    if (slot->obj != NULL) {
        omDelObj(slot->obj);
        slot->obj = NULL;
    }
}

// Marks the slots for animated textures as free.
void MBTexAnimSlotInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbTexAnimSlot[i].data = NULL;
        mbTexAnimSlot[i].motion = -1;
    }
}

// Removes the animated texture of a slot.
void MBTexAnimSlotKill(s32 index) {
    MBTexAnimSlot *slot = &mbTexAnimSlot[index];

    if (slot->motion != -1) {
        HmfAnimKill2(slot->motion);
        slot->motion = -1;
    }
    if (slot->data != NULL) {
        DataClose(slot->data);
        slot->data = NULL;
    }
}

// Removes the animated textures of every slot.
void MBTexAnimSlotKillAll(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        MBTexAnimSlotKill(i);
    }
}

// Replaces the named texture of a model with an animated one and returns the slot, or -1.
s32 MBTexAnimSlotCreate(s32 dataNum, s32 model, char *name) {
    MBTexAnimSlot *slot;
    s32 i;

    for (i = 0; i < 16; i++) {
        slot = &mbTexAnimSlot[i];
        if (slot->data == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    slot->data = DataRead(dataNum);
    slot->motion = HmfAnimCreate(HmfModelData[model].hmf, slot->data, 0, name);
    Hu3DModelRemakeStatic(model);
    return i;
}

// Object function: moves the view one step.
void sMBCameraPosMoveMain(omObjData *obj) {
    Vec pos;

    if (obj->mdlcnt == 0) {
        obj->trans.x = obj->rot.x;
        obj->trans.y = obj->rot.y;
        obj->trans.z = obj->rot.z;
    } else {
        obj->trans.x += obj->scale.x;
        obj->trans.y += obj->scale.y;
        obj->trans.z += obj->scale.z;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    MBCameraPos3DSet(&pos);
    if (obj->mdlcnt == 0) {
        omDelObj(obj);
    }
    obj->mdlcnt--;
}

// Starts to move the view from one point to another. Returns the number of frames.
s32 MBCameraPosMoveStart(Vec *from, Vec *to, f32 speed) {
    omObjData *obj;
    Vec dir;
    Vec step;
    f32 angle;
    f32 time;
    s32 frames;

    dir.x = to->x - from->x;
    dir.y = to->y - from->y;
    dir.z = to->z - from->z;
    angle = MBVecAngleGet(&dir) * (M_PI / 180.0);
    step.x = sinf(angle) * speed;
    step.y = 0.0f;
    step.z = cosf(angle) * speed;
    time = dir.x / step.x;
    obj = omAddObj(0x5000, 0, 0, -1, sMBCameraPosMoveMain);
    obj->trans.x = from->x;
    obj->trans.y = from->y;
    obj->trans.z = from->z;
    obj->scale.x = step.x;
    obj->scale.y = step.y;
    obj->scale.z = step.z;
    obj->rot.x = to->x;
    obj->rot.y = to->y;
    obj->rot.z = to->z;
    frames = time;
    obj->mdlcnt = frames;
    return frames;
}

// Moves the view from one point to another at speed 30.
s32 MBCameraPosMoveFast(Vec *from, Vec *to) {
    return MBCameraPosMoveStart(from, to, 30.0f);
}

// Rank of a player: the number of players with more stars and coins.
s32 MBPlayerRankGet(s32 player) {
    s32 score[4];
    s32 i;
    s32 rank;

    for (i = 0; i < 4; i++) {
        score[i] = gPlayers[i].stars * 1000 + gPlayers[i].coins;
    }
    for (i = 0, rank = 0; i < 4; i++) {
        if (i != player && score[player] < score[i]) {
            rank++;
        }
    }
    return rank;
}

// Stars and coins as one number.
s32 MBPlayerScoreGet(s32 player) {
    return gPlayers[player].stars * 1000 + gPlayers[player].coins;
}

// Waits for a human player to press A or B (30 frames if all are computers). Nothing calls it.
void MBPlayerButtonWait(void) {
    s32 i;

    HuPrcSleep(2);
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            break;
        }
    }

    if (i == MB_MAX_PLAYERS) {
        HuPrcSleep(30);
        return;
    }

    while (1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (!(gPlayers[i].flags & PLAYER_IS_CPU) &&
                (HuPadBtnDown[gPlayers[i].port] & (A_BUTTON | B_BUTTON))) {
                break;
            }
        }

        if (i == MB_MAX_PLAYERS) {
            HuPrcVSleep();
        } else {
            break;
        }
    }
}

// Lowers the music to silence and remembers its volume.
void MBMusicPauseFadeDown(void) {
    mbMusicPauseVolMax = HuSndMusVolGet(HuAudSeqId);
    mbMusicPauseVol = mbMusicPauseVolMax;
    mbMusicPauseVolStep = mbMusicPauseVolMax / 15.0f;
    while (TRUE) {
        mbMusicPauseVol -= mbMusicPauseVolStep;
        if (mbMusicPauseVol <= 0.0f) {
            break;
        }
        HuAudSeqVolSet(mbMusicPauseVol);
        HuPrcVSleep();
    }
    HuAudSeqVolSet(0);
}

// Raises the music back to the remembered volume.
void MBMusicPauseFadeUp(void) {
    mbMusicPauseVol = 0.0f;
    mbMusicPauseVolStep = mbMusicPauseVolMax / 75.0f;
    while (TRUE) {
        mbMusicPauseVol += mbMusicPauseVolStep;
        if (mbMusicPauseVolMax <= mbMusicPauseVol) {
            break;
        }
        HuAudSeqVolSet(mbMusicPauseVol);
        HuPrcVSleep();
    }
    HuAudSeqVolSet(mbMusicPauseVolMax);
}

// Random number from 0 to one less than max.
s32 MBRand(f32 max) {
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * max;
    
    return scaledRandom;
}

// Unused in the game: shows picture wipeNo in the middle of the screen and returns its sprite group. The file number is read
// from behind mbMovieSprSlot: three empty words, then mbPauseBoardFileTbl.
s16 MBWipeSprCreate(void) {
    s32 index = GwCommon.wipeNo;

    if (index == -1) {
        index = 6;
    }
    MBSprSlotInit();
    if (mbMovieSprSlot != -1) {
        MBWipeSprKill();
    }
    mbMovieSprSlot = MBSprSlotCreate((&mbMovieSprSlot)[index], 10, 160, 120);
    SprAttrSet(mbSprSlot[mbMovieSprSlot].group, 0, HUSPR_ATTR_BACK);
    return mbSprSlot[mbMovieSprSlot].group;
}

// Removes that picture.
void MBWipeSprKill(void) {
    MBSprSlotKill(mbMovieSprSlot);
    mbMovieSprSlot = -1;
    MBSprSlotKillAll();
}

// Hides that picture.
void MBWipeSprDispOff(void) {
    MBSprSlotAttrSet(mbMovieSprSlot, 0x8000);
}

// Shows that picture again.
void MBWipeSprDispOn(void) {
    MBSprSlotAttrReset(mbMovieSprSlot, 0x8000);
}

// Rumbles a human player's controller with one of the preset patterns.
void MBPlayerVibrateSet(s32 player, s32 strength) {
    if (!(gPlayers[player].flags & PLAYER_IS_CPU)) {
        switch (strength) {
            case 1:
                omVibrate(player, 5, 0, 5);
                break;
            case 2:
                omVibrate(player, 2, 3, 10);
                break;
            case 3:
                omVibrate(player, 10, 0, 10);
                break;
            case 4:
                omVibrate(player, 2, 2, 20);
                break;
            case 5:
                omVibrate(player, 20, 0, 20);
                break;
            case 6:
                omVibrate(player, 30, 0, 30);
                break;
        }
    }
}

// Does nothing.
void func_8005A5E0_5B1E0(void) {
}

// Moves an object one step toward a target. The direction is kept in the object.
s32 MBModelMoveStepKeep(Object *obj, Vec *target, f32 speed) {
    return sMBModelMoveStepMain(obj, target, speed, &obj->rot);
}

// Moves an object one step toward a target.
s32 MBModelMoveStep(Object *obj, Vec *target, f32 speed) {
    Vec dir;

    return sMBModelMoveStepMain(obj, target, speed, &dir);
}

// Moves an object one step toward a target and turns it that way. Returns 1 on arrival.
s32 sMBModelMoveStepMain(Object *obj, Vec *target, f32 speed, Vec *dir) {
    f32 dist = HuVecDistance(&obj->coords, target);

    if (dist == 0.0f) {
        return 1;
    }
    MBVecDirGet(&obj->coords, target, dir);
    if (speed <= dist) {
        obj->coords.x += speed * dir->x;
        obj->coords.y += speed * dir->y;
        obj->coords.z += speed * dir->z;
        return 0;
    }
    HuVecCopy3F(&obj->coords, target);
    return 1;
}

// Makes a path of points for an object.
MBModelPath *MBModelPathCreate(Object *obj, f32 speed, u16 num, Vec *points) {
    MBModelPath *p = HuMemMemoryAllocPerm(sizeof(MBModelPath));

    p->obj = obj;
    p->num = num;
    p->no = 0;
    p->speed = speed;
    p->points = points;
    return p;
}

// Moves the object one step along its path.
s32 MBModelPathStep(MBModelPath *p) {
    u16 prev;

    if (MBModelMoveStepKeep(p->obj, &p->points[p->no], p->speed) == 0) {
        return FALSE;
    }
    prev = p->no;
    if (++p->no >= p->num) {
        p->no = prev;
    }
    return TRUE;
}

// Turns an object one step toward a point.
s32 MBModelTurnStep(Object *obj, Vec *target, f32 speed) {
    Vec dir;
    f32 goal;
    f32 angle;
    f32 diff;

    MBVecDirGet(&obj->coords, target, &dir);
    goal = MBVecAngleGet(&dir);
    angle = MBVecAngleGet(&obj->rot);
    diff = goal - angle;
    if (fabs(diff) > speed) {
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff < 180.0f) {
            if (speed < diff) {
                angle += speed;
            } else {
                angle += diff;
            }
        } else {
            if (speed < 360.0f - diff) {
                angle -= speed;
            } else {
                angle -= 360.0f - diff;
            }
        }
    } else {
        angle = goal;
    }
    dir.x = sindf(angle);
    dir.z = cosdf(angle);
    obj->rot = dir;
    return angle == goal;
}

// Changes the zoom step by step while the view stays on a position.
void MBCameraZoomPosMove(Vec *pos, f32 from, f32 to, u32 time) {
    f32 step = (to - from) / time;

    while (TRUE) {
        from += step;
        if (step >= 0.0f) {
            if (from >= to) {
                from = to;
            }
        } else {
            if (from <= to) {
                from = to;
            }
        }
        MBCameraZoomSet(from);
        MBCameraPos3DSet(pos);
        if (((step >= 0.0f) ? (from >= to) : (from <= to))) {
            break;
        }
        HuPrcVSleep();
    }
}

// Attach a model to another model's hook.
void MBModelHookSet(Object *obj, const char *hook, s16 model) {
    Hu3DModelHookSet(model, obj->omObj1->model[0], hook);
    Hu3DModelAttrChange(model, HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
}

// Lets a model draw on its own again.
void MBModelHookReset(s16 model) {
    Hu3DModelAttrChange(model, HU3D_ATTR_HOOK, 0);
}

// Opens an empty window of the given size.
s32 MBWinBlankCreate(s32 x, s32 y, s16 w, s16 h) {
    s16 win = HuWinCreate(x, y, w, h, 0, 0);
    s32 id = win;

    HuWinBGTPLvlSet(id, 200);
    HuWinStub(win);
    HuWinAttrChange(id, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    HuWinMesSpeedSet(id, 0);
    return win;
}

// Loads a face animation for a board object and remembers it with the object.
void MBGuideFaceCreate(Object *obj, s16 motion, s16 chr, s32 dataNum) {
    obj->omObj1->work[0] = HuCharTexAnimLoad(obj->omObj1->model[0], motion, chr, dataNum);
    obj->omObj1->work[1] = motion;
    obj->omObj1->work[2] = chr;
}

// Create a player's eye animation.
void MBPlayerEyeMotionCreate(GW_PLAYER *player, s16 anim, s16 motion) {
    s16 chr = player->character;
    Object *obj = player->player_obj;
    s32 r = HuCharFaceDataNo2Get(chr, anim, motion);

    if (r != -1) {
        obj->omObj1->work[0] = (u8)HuCharTexAnimLoad(obj->omObj1->model[0], anim, chr, r);
        obj->omObj1->work[1] = (u8)anim;
        obj->omObj1->work[2] = (u8)chr;
    }
}

// Does nothing.
void func_8005AC64_5B864(void) {
}

// Replaces the face animation of a board object.
void MBGuideFaceSet(Object *obj, s32 dataNum) {
    HuAnimDataRelease(obj->omObj1->work[0]);
    obj->omObj1->work[0] = HuSprAnimDataLoad(dataNum);
    HuCharTexAnimStart(obj->omObj1->model[0], obj->omObj1->work[1], obj->omObj1->work[2], obj->omObj1->work[0]);
}

// Change a player's eye animation.
void MBPlayerEyeMotionSet(GW_PLAYER *player, s16 motion) {
    Object *obj = player->player_obj;
    s32 r = HuCharFaceDataNo2Get((s16)obj->omObj1->work[2], (s16)obj->omObj1->work[1], motion);

    if (r != -1) {
        HuAnimDataRelease(obj->omObj1->work[0]);
        obj->omObj1->work[0] = HuSprAnimDataLoad(r);
        HuCharTexAnimStart(obj->omObj1->model[0], obj->omObj1->work[1], obj->omObj1->work[2], obj->omObj1->work[0]);
    }
}

// Holds the face animation of a board object.
void MBGuideFaceStop(Object *obj) {
    HuCharTexAnimAttrChange(obj->omObj1->work[1], obj->omObj1->work[2], 1, 1);
}

// Lets the face animation of a board object run.
void MBGuideFaceStart(Object *obj) {
    HuCharTexAnimAttrChange(obj->omObj1->work[1], obj->omObj1->work[2], 1, 0);
}
