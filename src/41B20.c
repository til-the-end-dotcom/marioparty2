/*
 * Board: arrows around a player at a branch, and choosing one of them with the stick.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/EA790.c and EAB00.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "libfuncs.h"

MBArrow *MBArrowCreate(void);
MBArrow *MBArrowKeyCreate(void);

// Makes one arrow model.
MBArrow *MBArrowCreate(void) {
    MBArrow *work = HuMemMemoryAllocTemp(sizeof(MBArrow));

    work->flags = 0;
    work->obj = MBModelCreate(0x15, NULL);
    Hu3DModelAttrChange(work->obj->omObj1->model[0], HU3D_ATTR_ZBUF_MASK, 0);
    Hu3DModelRemakeStatic(work->obj->omObj1->model[0]);
    Hu3DModelTaskModeSet(work->obj->omObj1->model[0], 0x1400);
    return work;
}

// Makes one arrow with the other arrow model.
MBArrow *MBArrowKeyCreate(void) {
    MBArrow *work = HuMemMemoryAllocTemp(sizeof(MBArrow));

    work->flags = 0;
    work->obj = MBModelCreate(0x9F, NULL);
    Hu3DModelAttrChange(work->obj->omObj1->model[0], HU3D_ATTR_ZBUF_MASK, 0);
    Hu3DModelRemakeStatic(work->obj->omObj1->model[0]);
    Hu3DModelTaskModeSet(work->obj->omObj1->model[0], 0x1400);
    return work;
}

// Delete an arrow's model and free its memory.
static void sMBArrowKill(MBArrow* arrow) {
    MBModelKill(arrow->obj);
    HuMemMemoryFreeTemp(arrow);
}

// Make an empty arrow selector.
MBArrowSel* MBArrowSelCreate(void) {
    MBArrowSel* sel;

    sel = HuMemMemoryAllocTemp(sizeof(MBArrowSel));
    sel->flags = 0;
    sel->num = 0;
    sel->arrows = NULL;
    sel->proc = NULL;
    sel->selected = 0;
    sel->player = NULL;
    return sel;
}

// Remove the selector with all of its arrows.
void MBArrowSelKill(MBArrowSel* sel) {
    MBArrow** arrows;
    s32 i;

    if (sel->num != 0) {
        arrows = sel->arrows;
        for (i = 0; i < sel->num; i++) {
            sMBArrowKill(*arrows++);
        }
        HuMemMemoryFreeTemp(sel->arrows);
    }
    
    if (sel->proc != NULL) {
        omDelPrcObj(sel->proc);
    }
    
    HuMemMemoryFreeTemp(sel);
}

// Add an arrow to the selector. Flag 1 makes it the one selected at the start.
void MBArrowSelAdd(MBArrowSel *sel, MBArrow *arrow, u16 flags) {
    MBArrow **newList;
    MBArrow **dst;
    MBArrow **src;
    s32 i;

    newList = HuMemMemoryAllocTemp(++sel->num * sizeof(MBArrow *));
    dst = newList;
    if (sel->arrows != NULL) {
        src = sel->arrows;
        for (i = 0; i < sel->num - 1; i++) {
            *dst++ = *src++;
        }
    }

    *dst = arrow;

    if (sel->arrows != NULL) {
        HuMemMemoryFreeTemp(sel->arrows);
    }
    
    sel->arrows = newList;

    arrow->flags = flags;
    if (flags & 1) {
        sel->selected = sel->num - 1;
    }
}

// Unused in the game: take one arrow out of the list.
void MBArrowSelRemove(MBArrowSel *sel, MBArrow* arrow) {
    MBArrow **newList;
    MBArrow **dst;
    MBArrow **src;
    s16 count;
    s32 i;

    count = sel->num;
    newList = NULL;
    if (count >= 2) {
        count--;
        sel->num = count;
        newList = HuMemMemoryAllocTemp(count * sizeof(MBArrow *));
        dst = newList;
        src = sel->arrows;
        for (i = 0; i <= sel->num; i++) {
            if (*src == arrow) {
                src++;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
    } else {
        sel->num = 0;
    }

    if (sel->arrows != NULL) {
        HuMemMemoryFreeTemp(sel->arrows);
    }
    sel->arrows = newList;
}

// Return the arrow at this index of an arrow selection.
MBArrow* MBArrowSelArrowGet(MBArrowSel* sel, s16 index) {
    return sel->arrows[index];
}

// Apply selector messages and make the selected arrow pulse. After a confirm, the other arrows shrink away over 30 frames and the process ends.
void sMBArrowSelProc(void) {
    s32 mesg;
    s32 ret;
    MBArrowSel *work;
    Vec *scale;
    f32 scaleZ;
    f32 speed;
    f32 angle;
    s16 timer;
    s16 sel;
    s16 delay;
    s32 i;

    timer = -1;
    work = HuPrcCurrentGet()->user_data;
    sel = work->selected;
    angle = 0.0f;
    delay = 0;

    while (timer != 0) {
        HuPrcVSleep();

        if (timer < 0) {
            if (delay == 0) {
                ret = osRecvMesg(&work->mesgQueue, (OSMesg *)&mesg, 0);
                if (ret == -1) {
                    mesg = ret;
                }
                if (work->flags & 1) {
                    delay = 8;
                }
            } else {
                mesg = -1;
                delay--;
            }

            switch (mesg) {
                case -1:
                    break;
                case MB_ARROW_NEXT:
                    work->selected++;
                    if (work->selected >= work->num) {
                        work->selected = 0;
                    }
                    break;
                case MB_ARROW_PREV:
                    work->selected--;
                    if (work->selected < 0) {
                        work->selected = work->num - 1;
                    }
                    break;
                case MB_ARROW_CONFIRM:
                    if (work->selected >= 0) {
                        HuAudFXPlay(3);
                        mbCameraBtnF = 0;
                        mbBranchHelpF = 0;
                        timer = 30;
                    }
                    break;
                case MB_ARROW_CANCEL:
                    HuAudFXPlay(4);
                    work->selected = -1;
                    timer = 0;
                    break;
                case MB_ARROW_NONE:
                    work->selected = -1;
                    break;
                default:
                    if (mesg < work->num) {
                        work->selected = mesg;
                    }
                    break;
            }

            if (sel != work->selected) {
                HuAudFXPlay(1);
                if (sel >= 0) {
                    HuVecCopyXYZ(&MBArrowSelArrowGet(work, sel)->obj->scale, 1.0f, 1.0f, 1.0f);
                    angle = 0.0f;
                }
                sel = work->selected;
            }
        }

        if (sel >= 0) {
            f32 temp;
            if (timer >= 0) {
                speed = 50.0f;
            } else {
                speed = 15.0f;
            }
            angle += speed;
            temp = 360.0f;
            if (angle > temp) {
                angle -= temp;
            }
            scaleZ = (cosdf(angle) * 0.3f) + 1.2f;
            HuVecCopyXYZ(&MBArrowSelArrowGet(work, sel)->obj->scale, scaleZ, 1.0f, scaleZ);
        }

        if (timer > 0) {
            timer--;
            scaleZ = timer * (1.0f / 30.0f);
            for (i = 0; i < work->num; i++) {
                if (i != sel) {
                    scale = &MBArrowSelArrowGet(work, i)->obj->scale;
                    HuVecMulScalar(scale, scaleZ, scale);
                }
            }
        }
    }
    omDelPrcObj(NULL);
}

// Send a message to the selector. Returns -1 if it is not running.
s32 MBArrowSelMesgSend(MBArrowSel* sel, s32 mesg) {
    if (sel->proc != NULL) {
        return osSendMesg(&sel->mesgQueue, (void* ) mesg, 0);
    }
    return - 1;
}

// Read the player's stick and pick the arrow within 38 degrees of it. A confirms.
void sMBArrowSelPadProc(void) {
    Vec stick;
    Vec diff;
    MBArrowSel *work;
    GW_PLAYER *player;
    s32 sel;
    s32 i;
    s16 run;

    run = 1;
    work = HuPrcCurrentGet()->user_data;
    player = work->player;
    sel = work->selected;

    while (run) {
        HuPrcVSleep();

        stick.x = HuPadStkX[work->padNo];
        stick.z = HuPadStkY[work->padNo];
        stick.z = -stick.z;
        stick.y = 0.0f;

        if (MBPadStickTiltCheck(work->padNo, 40.0f) != 0) {
            for (i = 0; i < work->num; i++) {
                HuVecSubtract(&diff,
                              &MBArrowSelArrowGet(work, i)->obj->coords,
                              &player->player_obj->coords);
                diff.y = 0.0f;
                if (MBVecAngleBetweenGet(&stick, &diff) <= 38.0f) {
                    if (sel != i) {
                        sel = i;
                        MBArrowSelMesgSend(work, sel);
                    }
                    break;
                }
            }
        }

        if ((ContBtnDown[work->padNo] & A_BUTTON) && (sel >= 0)) {
            sel = MB_ARROW_CONFIRM;
            MBArrowSelMesgSend(work, sel);
            run = 0;
        }
    }
    omDelPrcObj(NULL);
}

// Start the selector for a player. Returns 1 if that player is computer controlled, in which case the caller has to send the choice itself.
s32 MBArrowSelStart(MBArrowSel* sel, s16 playerNo, s32 flags) {
    GW_PLAYER* player;
    Process* proc;

    if (sel->proc == NULL) {
        proc = omAddPrcObj(sMBArrowSelProc, 0xEFFF, 0, 0);
        sel->proc = proc;
        proc->user_data = sel;
        osCreateMesgQueue(&sel->mesgQueue, sel->mesgBuf, 0x10);
        sel->flags = flags | sel->flags;
        player = BoardPlayerGet(playerNo);
        if (player->flags & PLAYER_IS_CPU) {
            sel->flags |= 1;
            MBArrowSelMesgSend(sel, -1);
        } else {
            sel->padNo = player->port;
            omAddPrcObj(sMBArrowSelPadProc, 0xEFFF, 0, 0)->user_data = sel;
        }
        return player->flags & PLAYER_IS_CPU;
    }
    return -1;
}

// Wait until the choice is made and return the arrow's index (-1 if canceled).
s32 MBArrowSelWait(MBArrowSel *work) {
    if (work->proc != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), work->proc);
        HuPrcChildWatch();
    }
    return work->selected;
}

// Put the arrow a set distance from one point toward another, facing that way.
void MBArrowPlace(MBArrow* arrow, Vec* from, Vec* to, f32 dist) {
    Vec dir;

    MBVecDirGet(from, to, &dir);
    HuVecCopy3F(&arrow->obj->rot, &dir);
    HuVecMulScalar(&dir, dist, &dir);
    HuVecAdd(&arrow->obj->coords, &dir, from);
}

// Make a selector with one arrow around the player for each space in the list (a negative entry ends the list).
MBArrowSel* sMBArrowSelSpacesCreate(s16 playerNo, s16* spaces, s32 modelNo) {
    GW_PLAYER* player;
    MBArrow* arrow;
    MBArrowSel* sel;

    player = BoardPlayerGet(playerNo);
    sel = MBArrowSelCreate();
    sel->player = player;
    for (; *spaces >= 0; spaces++) {
        if (modelNo == 0) {
            arrow = MBArrowCreate();
        } else {
            arrow = MBArrowKeyCreate();
        }
        MBArrowPlace(arrow, &player->player_obj->coords, &GetSpaceData(*spaces)->coords, 18.0f);
        MBArrowSelAdd(sel, arrow, 0);
    }
    
    return sel;
}

// A selector over the listed spaces, with the default arrow model.
MBArrowSel* MBArrowSelSpacesCreate(s16 playerNo, s16* spaces) {
    return sMBArrowSelSpacesCreate(playerNo, spaces, 0);
}
