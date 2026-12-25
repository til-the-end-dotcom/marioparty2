/*
 * Object manager: objects and processes of an overlay with an update function that runs every frame,
 * the change from one overlay to another (omOvl), and the pause of the minigames.
 *
 * Mario Party 3: src/objmain.c.
 */
#include "common.h"
#include "game/board.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/ovlno.h"

#define OM_GROUP_MAX 10

#define AUD_WAIT_TIME 90 // longest wait for the music to fade out before a new overlay

#define REVERB_AMOUNT_DEFAULT 20

// omDebugPauseProc: work[0]. The other bits belong to the colors of the border.
#define DBGPAUSE_OPEN 0x1
#define DBGPAUSE_LIGHT 0x4 // the light settings are open

// Lines of the debug menu.
enum {
    DBGMENU_CANCEL,
    DBGMENU_RESET,
    DBGMENU_LIGHT,
    DBGMENU_INFO,
    DBGMENU_MUS_STOP,
    DBGMENU_SE_STOP,
    DBGMENU_MAX
};

typedef struct HuOmPrcEntry {
    u16 stat;
    s16 next;
    Process *processInstance;
    void (*destructor)();
} HuOmPrcEntry;

typedef struct {
    u16 next_idx;
    u16 max_objs;
    u16 num_objs;
    u16 *next;
    omObjData **objs;
} omObjGroup;

typedef struct {
    /* 0x00 */ u8 disabled;
    /* 0x01 */ u8 x;
    /* 0x02 */ u8 y;
    /* 0x03 */ u8 color;
    /* 0x04 */ u8 selColor;
    /* 0x08 */ char *name;
} omDebugMenuItem; // sizeof 0xC

extern HuOmPrcEntry *omPrcStatTbl;
extern omObjGroup omgroup[];
extern s16 omPrcNum;
extern s16 omPrcUsedNum;
extern s16 omPrcNextIdx;
extern s16 ommaxobjs;
extern s16 omnumobjs;
extern s16 omnextidx;
extern s16 omobjlast;
extern s16 omobjfirst;
extern omObjData *omSysPauseObj;
extern omObjData *omobjall;
extern s16 omPauseMarkerFileId;
extern u16 omPauseMarkerSprId;
extern s16 omPracticeMarkAlpha;
extern s16 omPracticeMarkY;

extern omDebugMenuItem omDbgMenuTbl[];
extern u8 omPauseHmfSaveTbl[2];
extern s8 omDebugMusPauseF;
extern s16 omDbgMenuWinNo;
extern s16 omDbgMenuWinNo2;
extern u8 omSndResetWaitF;
extern u8 omAudVolRestoreF;
extern u8 omSndCloseDelay;
extern u8 omSndCloseStat;
extern u8 omReverbWaitTimer;
extern s32 omObjExecCnt;
extern omObjData *omObjCur;

void omVideoModeRequest(s32);
void omBufferSizeRequest(s16 vtxBufNum, s16 gfxBufNum, s16 mtxBufNum);
void omAddMember(u16 group, omObjData *obj);
void omDelMember(omObjData *obj);
void omDestroyPrcObj(void);
void omInsertObj(omObjData *obj);
void omSysPauseProc(omObjData *obj);

void omSysPauseCreate(void);
void omPracticeMarkProc(omObjData *obj);
void func_80102800(void);

// Set up the object, group and process tables for a new overlay.
void omInitObjMan(s16 numOfObjs, s32 numOfPrcs) {
    s16 prcCount;
    s32 i;
    omObjData *obj;
    HuOmPrcEntry *prcInfo;

    ommaxobjs = numOfObjs + 1;
    omnumobjs = 0;
    omnextidx = 0;
    omobjlast = -1;
    omobjfirst = -1;
    omSysPauseObj = NULL;
    omSysExitReq = 0;
    omAllPauseF = 0;

    if (omobjall != NULL) {
        HuMemMemoryFreeTemp((void *)omobjall);
    }

    omobjall = (omObjData *)HuMemMemoryAllocTemp(ommaxobjs * sizeof(omObjData));

    for (i = 0; i < ommaxobjs; ++i) {
        obj = &omobjall[i];
        obj->stat = OM_STAT_FREE;
        obj->next = -1;
        obj->prev = -1;
        obj->prio = -1;
        obj->signals = 0;
        obj->rot.x =
            obj->rot.y =
                obj->rot.z = 0.0f;
        obj->trans.x =
            obj->trans.y =
                obj->trans.z = 0.0f;
        obj->scale.x =
            obj->scale.y =
                obj->scale.z = 1.0f;
        obj->motion = NULL;
        obj->model = NULL;
        obj->data = NULL;
        obj->func = NULL;
        obj->next_idx = i + 1;
        obj->mtncnt = 0;
        obj->motion = NULL;
    }

    for (i = 0; i < OM_GROUP_MAX; ++i) {
        omgroup[i].max_objs = 0;
        omgroup[i].num_objs = 0;
        omgroup[i].next_idx = 0;
        omgroup[i].objs = NULL;
        omgroup[i].next = 0;
    }

    prcCount = numOfPrcs + 2;
    omPrcNum = prcCount;
    omPrcUsedNum = 0;
    omPrcNextIdx = 0;
    omPrcStatTbl = (HuOmPrcEntry *)HuMemMemoryAllocTemp(prcCount * sizeof(HuOmPrcEntry));

    for (i = 0; i < omPrcNum; ++i) {
        prcInfo = &omPrcStatTbl[i];
        prcInfo->stat = OM_STAT_FREE;
        prcInfo->next = i + 1;
        prcInfo->processInstance = NULL;
        prcInfo->destructor = NULL;
    }

    omOutViewDist = 20000.0f;
    omOutViewBack = 10000.0f;

    for (i = 0; i < 4; ++i) {
        omOutViewDistM[i] = 20000.0f;
        omOutViewBackM[i] = 10000.0f;
    }

    HuAudFadeObj = 0;
    omOvlAudWaitTime = AUD_WAIT_TIME;
}

// Free every object, group and process.
void omDestroyObjMan(void) {
    omObjData *obj;
    HuOmPrcEntry *prcInfo;
    s32 i;

    omobjlast = -1;

    for (i = 0; i < ommaxobjs; i++) {
        obj = &omobjall[i];
        if (obj->stat == OM_STAT_FREE) {
            continue;
        }
        if (obj->model != NULL) {
            HuMemMemoryFreeTemp(obj->model);
        }
        if (obj->motion != NULL) {
            HuMemMemoryFreeTemp(obj->motion);
        }
        if (obj->data != NULL) {
            HuMemFree(obj->data);
        }
    }

    HuMemMemoryFreeTemp(omobjall);
    omobjall = NULL;
    ommaxobjs = 0;

    for (i = 0; i < OM_GROUP_MAX; i++) {
        if (omgroup[i].max_objs != 0) {
            if (omgroup[i].objs != NULL) {
                HuMemMemoryFreeTemp(omgroup[i].objs);
                omgroup[i].objs = NULL;
            }
            if (omgroup[i].next != NULL) {
                HuMemMemoryFreeTemp(omgroup[i].next);
                omgroup[i].next = NULL;
            }
            omgroup[i].max_objs = 0;
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        prcInfo = &omPrcStatTbl[i];
        if (prcInfo->stat != OM_STAT_FREE) {
            HuPrcDestructorSet2(prcInfo->processInstance, prcInfo->destructor);
            HuPrcKill(prcInfo->processInstance);
        }
    }

    omPrcNum = 0;
    omPrcUsedNum = 0;
    HuMemMemoryFreeTemp(omPrcStatTbl);
    omPrcStatTbl = NULL;
    HuMemFreeAllWithTag(OM_OBJ_TAG);
    HuAudFadeObj = 0;
}

// Make an object with room for models and motions, in a group if group >= 0.
omObjData *omAddObj(s16 prio, u16 mdlcnt, u16 mtncnt, s16 group, omObjFunc func) {
    omObjData *object;
    s32 i;

    if (omnumobjs == ommaxobjs) {
        return NULL;
    }

    object = &omobjall[omnextidx];
    object->next_idx_alloc = omnextidx;
    object->prio = prio;

    omInsertObj(object);

    if (mdlcnt != 0) {
        object->model = HuMemMemoryAllocTemp(mdlcnt * sizeof(s16));
        object->mdlcnt = mdlcnt;
        for (i = 0; i < mdlcnt; ++i) {
            object->model[i] = -1;
        }
    } else {
        object->model = NULL;
        object->mdlcnt = 0;
    }

    if (mtncnt != 0) {
        object->motion = HuMemMemoryAllocTemp(mtncnt * sizeof(s16));
        object->mtncnt = mtncnt;
    } else {
        object->motion = NULL;
        object->mtncnt = 0;
    }

    if (group >= 0) {
        omAddMember(group, object);
    } else {
        object->group = group;
        object->group_idx = 0;
    }

    object->stat = OM_STAT_USED;
    object->signals = 0;
    object->func = func;
    object->work[0] = object->work[1] = object->work[2] = object->work[3] = 0;
    omnextidx = object->next_idx;
    ++omnumobjs;

    return object;
}

// Change an object's priority and re-sort it.
void omSetObjPrio(omObjData *obj, s16 prio) {
    obj->prio = prio;

    if (omobjlast != omobjfirst) {
        if (obj->next >= 0) {
            omobjall[obj->next].prev = obj->prev;
        }
        if (obj->prev >= 0) {
            omobjall[obj->prev].next = obj->next;
        }

        if (obj->prev < 0) {
            omobjfirst = omobjall[obj->next].next_idx_alloc;
        }
        if (obj->next < 0) {
            omobjlast = omobjall[obj->prev].next_idx_alloc;
        }

        omInsertObj(obj);
    }
}

// Put an object into the run list, kept sorted by priority.
void omInsertObj(omObjData *obj) {
    s16 next_idx_alloc;
    s16 prio;
    s16 obj_idx;
    omObjData *obj_new;
    s16 prev_idx;

    next_idx_alloc = obj->next_idx_alloc;
    prio = obj->prio;

    if (omobjfirst == -1) {
        obj->prev = -1;
        obj->next = -1;
        omobjfirst = next_idx_alloc;
        omobjlast = next_idx_alloc;
        return;
    }
    for (obj_idx = omobjfirst; obj_idx != -1; obj_idx = obj_new->next) {
        obj_new = &omobjall[obj_idx];
        if (obj_new->prio <= prio) {
            break;
        }
        prev_idx = obj_idx;
    }
    if (obj_idx != -1) {
        obj->prev = obj_new->prev;
        obj->next = obj_idx;
        if (obj_new->prev != -1) {
            omobjall[obj_new->prev].next = next_idx_alloc;
        } else {
            omobjfirst = next_idx_alloc;
        }
        obj_new->prev = next_idx_alloc;
    } else {
        obj->next = -1;
        obj->prev = prev_idx;
        obj_new->next = next_idx_alloc;
        omobjlast = next_idx_alloc;
    }
}

// Delete an object and return its slot to the free list.
void omDelObj(omObjData *obj) {
    u16 idx = obj->next_idx_alloc;

    if (omnumobjs != 0) {
        omnumobjs--;

        if (obj->group >= 0) {
            omDelMember(obj);
        }
        if (obj->motion != NULL) {
            HuMemMemoryFreeTemp(obj->motion);
            obj->motion = NULL;
        }
        if (obj->model != NULL) {
            HuMemMemoryFreeTemp(obj->model);
            obj->model = NULL;
        }
        if (obj->data != NULL) {
            HuMemFree(obj->data);
            obj->data = NULL;
        }

        obj->stat = OM_STAT_FREE;

        if (obj->next >= 0) {
            omobjall[obj->next].prev = obj->prev;
        }

        if (obj->prev < 0 || (omobjall[obj->prev].next = obj->next, obj->prev < 0)) {
            omobjfirst = omobjall[obj->next].next_idx_alloc;
        }
        if (obj->next < 0) {
            omobjlast = omobjall[obj->prev].next_idx_alloc;
        }

        obj->next_idx = omnextidx;
        omnextidx = idx;
    }
}

// Replace an object's stat.
void omSetStat(omObjData *obj, u16 stat) {
    obj->stat = stat;
}

// Set stat bits of an object.
void omSetStatBit(omObjData *obj, u16 stat) {
    obj->stat |= stat;
}

// Clear stat bits of an object.
void omResetStatBit(omObjData *obj, u16 stat) {
    obj->stat &= ~stat;
}

// Replace the stat of a managed process.
void omPrcSetStat(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat = stat;
}

// Set stat bits of a managed process.
void omPrcSetStatBit(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat |= stat;
}

// Clear stat bits of a managed process.
void omPrcResetStatBit(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat &= ~stat;
}

// Set object position.
void omSetTra(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Set object rotation.
void omSetRot(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Set object scale.
void omSetSca(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

// Create (or recreate) an object group with room for max_objs members.
void omMakeGroup(u16 group, u16 max_objs) {
    omObjGroup *grp = &omgroup[group];
    s32 i;

    if (grp->objs != NULL) {
        HuMemMemoryFreeTemp(grp->objs);
    }
    if (grp->next != NULL) {
        HuMemMemoryFreeTemp(grp->next);
    }

    grp->next_idx = 0;
    grp->max_objs = max_objs;
    grp->num_objs = 0;
    grp->objs = HuMemMemoryAllocTemp(max_objs * sizeof(omObjData *));
    grp->next = HuMemMemoryAllocTemp(max_objs * sizeof(u16));

    for (i = 0; i < max_objs; i++) {
        grp->objs[i] = NULL;
        grp->next[i] = i + 1;
    }
}

// Add an object to a group, if there is room.
void omAddMember(u16 group, omObjData *obj) {
    omObjGroup *group_ptr = &omgroup[group];

    if (group_ptr->num_objs != group_ptr->max_objs) {
        obj->group = group;
        obj->group_idx = group_ptr->next_idx;
        group_ptr->objs[group_ptr->next_idx] = obj;
        group_ptr->next_idx = group_ptr->next[group_ptr->next_idx];
        ++group_ptr->num_objs;
    }
}

// Remove an object from its group.
void omDelMember(omObjData *obj) {
    omObjGroup *grp;

    if (obj->group != -1) {
        grp = &omgroup[obj->group];
        grp->objs[obj->group_idx] = NULL;
        grp->next[obj->group_idx] = grp->next_idx;
        grp->next_idx = obj->group_idx;
        obj->group = -1;
        grp->num_objs--;
    }
}

// Member array of a group.
omObjData **omGetGroupMemberList(s16 group) {
    return omgroup[group].objs;
}

// One member of a group.
omObjData *omGetGroupMember(s16 group, u16 idx) {
    return omgroup[group].objs[idx];
}

// Set signal bits in every member of a group.
void omSetGroupFlagBit(s16 group, u32 stat) {
    omObjGroup *grp = &omgroup[group];
    s32 i;

    for (i = 0; i < grp->max_objs; i++) {
        if (grp->objs[i] != NULL) {
            grp->objs[i]->signals |= stat;
        }
    }
}

// Set signal bits in one group member.
void omSetMemberFlagBit(s16 group, u16 idx, s32 flags) {
    omgroup[group].objs[idx]->signals |= flags;
}

// Set an object's signal bits.
void omSetObjFlagBit(omObjData *obj, s32 bits) {
    obj->signals |= bits;
}

// Start a process that the object manager tracks, so it ends with the overlay.
Process *omAddPrcObj(process_func func, u16 priority, s32 stackSize, s32 extDataSize) {
    s16 prevIdx;
    Process *newPrc;
    HuOmPrcEntry *info;

    if (omPrcUsedNum == omPrcNum) {
        return NULL;
    }

    prevIdx = omPrcNextIdx;
    info = &omPrcStatTbl[omPrcNextIdx];
    info->stat = OM_STAT_USED;
    omPrcNextIdx = info->next;

    newPrc = HuPrcCreate(func, priority, stackSize, extDataSize);

    info->processInstance = newPrc;
    newPrc->dtor_idx = prevIdx;
    HuPrcDestructorSet2(info->processInstance, omDestroyPrcObj);

    info->destructor = NULL;
    ++omPrcUsedNum;

    return info->processInstance;
}

// As omAddPrcObj, but the new process is a child of parent.
Process *omAddChildPrcObj(process_func func, s32 priority, s32 stack_size, s32 extra_data_size, Process *parent) {
    HuOmPrcEntry *prcInfo;
    Process *process;
    s16 prevIdx;

    if (omPrcUsedNum == omPrcNum) {
        return NULL;
    }

    prevIdx = omPrcNextIdx;
    prcInfo = &omPrcStatTbl[omPrcNextIdx];
    prcInfo->stat = OM_STAT_USED;
    omPrcNextIdx = prcInfo->next;
    process = HuPrcChildCreate(func, priority, stack_size, extra_data_size, parent);
    prcInfo->processInstance = process;
    process->dtor_idx = prevIdx;
    HuPrcDestructorSet2(prcInfo->processInstance, omDestroyPrcObj);
    prcInfo->destructor = NULL;
    omPrcUsedNum++;
    return prcInfo->processInstance;
}

// Kill a process, or the current one if prc is NULL.
s32 omDelPrcObj(Process *prc) {
    if (prc != NULL) {
        return HuPrcKill(prc);
    } else if (HuPrcKill(HuPrcCurrentGet()) == 0) {
        HuPrcVSleep();
    }
    return -1;
}

// Destructor of managed processes: run the user's destructor and free the entry.
void omDestroyPrcObj(void) {
    Process *currPrc;
    HuOmPrcEntry *info;

    currPrc = HuPrcCurrentGet();
    info = &omPrcStatTbl[currPrc->dtor_idx];
    if (info->destructor != NULL) {
        info->destructor();
    }
    info->stat = OM_STAT_FREE;
    info->next = omPrcNextIdx;
    omPrcNextIdx = currPrc->dtor_idx;
    --omPrcUsedNum;
}

// Set the destructor of the current process.
void omPrcSetDestructor(s32 unused, void *destructorFunc) {
    HuOmPrcEntry *info = &omPrcStatTbl[HuPrcCurrentGet()->dtor_idx];
    info->destructor = destructorFunc;
}

// Go to another overlay, remembering it so that omOvlReturnEx can come back.
s32 omOvlCallEx(s32 overlayID, s16 event, u16 stat) {
    omOvlHisData* history;
    s32 result;

    if (omovlhisidx < ARRAY_COUNT(omovlhis)) {
        history = &omovlhis[++omovlhisidx];
        history->overlayID = overlayID;
        history->event = event;
        history->stat = stat;
        omOvlGotoEx(overlayID, event, stat);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// Go back level entries in the overlay history.
s32 omOvlReturnEx(s16 level) {
    omovlhisidx -= level;
    
    if (omovlhisidx < 0) {
        omovlhisidx = 0;
        omOvlGotoEx(omovlhis[0].overlayID, omovlhis[0].event, omovlhis[0].stat);
        return 0;
    }
    omOvlGotoEx(omovlhis[omovlhisidx].overlayID, omovlhis[omovlhisidx].event, omovlhis[omovlhisidx].stat);
    return 1;
}

// Request a switch to another overlay. omMain carries it out. stat bits pick the video mode, the buffer sizes and the reverb of the sound effects.
void omOvlGotoEx(s32 overlayID, s16 event, u16 stat) {
    u8 reverbType;
    u8 reverbAmount;
    s32 defaultReverbF;

    if ((omovl != OVL_DEBUG_MENU) && (omovl != OVL_DEBUG_MENU2)) {
        if ((omovl != OVL_INSTRUCTIONS) && (omovl != OVL_BATTLE_RESULTS) && (omovl != OVL_RESULTS)) {
            omPrevOvlMain = omovl;
        }
        if ((omovl != OVL_DEBUG_MENU) && (omovl != OVL_DEBUG_MENU2)) {
            omOvlPrev = omOvlEvent;
        }
    }

    omOvlChangeF = 1;
    omovl = overlayID;
    omovlevtno = event;
    omovlstat = stat;
    omOvlChangeDelay = 0;

    if (stat & OM_OVLSTAT_FRAMEBUF_2 && omVideoModeCur != 2) {
        omVideoModeRequest(2);
    } else if (stat & OM_OVLSTAT_FRAMEBUF_3 && (omVideoModeCur != 3)) {
        omVideoModeRequest(3);
    }

    if ((stat & OM_OVLSTAT_LARGE_BUF) && (HuGfxVtxBufNum != 0x1000 || (HuGfxBufNum != 0x2004) || (HuGfxMtxBufNum != 0x180))) {
        omBufferSizeRequest(0x1000, 0x2004, 0x180);
    } else if ((stat & OM_OVLSTAT_BOARD) && (HuGfxVtxBufNum != 0x800 || (HuGfxBufNum != 0x1000) || (HuGfxMtxBufNum != 0x180))) {
        omBufferSizeRequest(0x800, 0x1000, 0x180);
    } else if (stat & OM_OVLSTAT_MINIGAME && (HuGfxVtxBufNum != 0x1000 || (HuGfxBufNum != 0x2004) || (HuGfxMtxBufNum != 0x180))) {
        omBufferSizeRequest(0x1000, 0x2004, 0x180);
    }

    if (!(stat & OM_OVLSTAT_REVERB_KEEP)) {
        if (stat & OM_OVLSTAT_BOARD) {
            reverbType = omBoardReverbTbl[GwSystem.current_board_index][0];
            reverbAmount = omBoardReverbTbl[GwSystem.current_board_index][1];
            defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
        } else if (stat & OM_OVLSTAT_MINIGAME) {
            reverbType = 1;
            if ((overlayID == OVL_INSTRUCTIONS) || (overlayID == OVL_BATTLE_RESULTS)) {
                reverbAmount = REVERB_AMOUNT_DEFAULT;
                defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
            } else {
                reverbType = omMgReverbTbl[GwSystem.chosenMinigameIndex - 1][0];
                reverbAmount = omMgReverbTbl[GwSystem.chosenMinigameIndex - 1][1];
                defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
            }
        } else {
            reverbType = 1;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
            defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
        }

        if (defaultReverbF) {
            reverbType = 1;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_2) {
            reverbType = 2;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_3) {
            reverbType = 3;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_4) {
            reverbType = 4;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_5) {
            reverbType = 5;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        }

        omReverbAmount = reverbAmount;
        omReverbTypeNext = reverbType & 0xFF;
    }

    if (
        (overlayID == OVL_SAVE_ERROR) ||
        (overlayID == OVL_MODE_SELECT) ||
        (overlayID == OVL_MINIGAME_LAND) ||
        (overlayID == OVL_MINIGAME_PARK) ||
        (overlayID == OVL_TITLE) ||
        (overlayID == OVL_MINIGAME_SETUP)) {
        HuAudBankNext = 1;
        return;
    }
    HuAudBankNext = 0;
}

// Edit an entry of the overlay history.
void omOvlHisChg(s16 level, s32 overlay, s16 event, s16 stat) {
    s32 ovlhisIndex = omovlhisidx - level;
    omOvlHisData* history;

    if (ovlhisIndex >= 0) {
        history = &omovlhis[ovlhisIndex];
        history->overlayID = overlay;
        history->event = event;
        history->stat = stat;
    }
}

// Tear down the current overlay: models, sprites, objects and processes.
void omOvlKill(void) {
    omOvlKillWaitCnt = 4;
    omOvlAudWaitTimer = omOvlAudWaitTime;
    GMesClose();
    Hu3DModelAllKill();
    Hu3DGridKillAll();
    omDestroyObjMan();
    espClose();
    HmfSprClose();
    Hu3DBackClearSet(1);
}

// Main loop step. Finish a pending overlay change in stages (video mode, sound, heaps, lights, then the overlay's entry function), otherwise run every object.
void omMain(void) {
    omObjData *obj;
    omObjFunc func;
    s16 profile;
    s16 objIdx;
    s32 i;
    u32 size;

    // Free memory, overlay, objects and processes for the debug menu.
    if (omdispinfo != 0) {
        fontcolor = 0xE;
        size = HuMemHeapAllocPermSizeGet();
        sprintf(omDbgStrBuf, "%8lX(%ld)", size, HuMemUsedMemoryBlockGetPerm());
        DrawDebugText(0x10, 0x18, omDbgStrBuf);
        size = HuMemHeapAllocTempSizeGet();
        sprintf(omDbgStrBuf, "%8lX(%ld)", size, HuMemUsedMemoryBlockGetTemp());
        DrawDebugText(0x10, 0x20, omDbgStrBuf);
        sprintf(omDbgStrBuf, "OVL:%d(%ld<%ld)", omovlhisidx, omovl, (s32)(s16)omOvlPrev);
        DrawDebugText(0x18, 0x28, omDbgStrBuf);
        sprintf(omDbgStrBuf, "OBJ:%d/%d", omnumobjs, ommaxobjs);
        DrawDebugText(0x18, 0x30, omDbgStrBuf);
        sprintf(omDbgStrBuf, "PRC:%d/%d", omPrcUsedNum, omPrcNum);
        DrawDebugText(0x18, 0x38, omDbgStrBuf);
        sprintf(omDbgStrBuf, "%02X", HuAudStat);
        DrawDebugText(0x70, 0x38, omDbgStrBuf);
        i = HuSndError(6);
        sprintf(omDbgStrBuf, "C:%04X D:%02X", i, HuSndError(5));
        DrawDebugText(0x28, 0x40, omDbgStrBuf);
        if (omDbgWinNo == -1) {
            omDbgWinNo = pfWinOpen(0xE, 0x16, 0x82, 0x4A, 0xFF70);
        }
    }
    HuPadStateCopy();
    HuAudStateRefresh();
    // Change to the next overlay. Every step that needs time returns, and the next frame goes on from there.
    if (omOvlChangeF != 0) {
        if (HuAudStat & HUAUD_STAT_FADEOUT) {
            omAudVolRestoreF = 1;
            if (!(HuAudStat & HUAUD_STAT_STOP) && omOvlAudWaitTimer != 0) {
                omOvlAudWaitTimer--;
                if (omOvlKillWaitCnt != 0) {
                    omOvlKillWaitCnt--;
                }
                return;
            }
        }
        if (omOvlKillWaitCnt == 0) {
            if (omPauseEnableF != 1) {
                if (omVideoModeChangeF == 1) {
                    if (omOvlChangeDelay == 4) {
                        Hu3DReset();
                    }
                    if (omOvlChangeDelay != 0) {
                        omOvlChangeDelay--;
                        return;
                    }
                    omVideoModeCur = omVideoModeReq;
                    HuGfxFrameBufferSet(HuFrameBufTbl, (u8)omVideoModeReq, 2);
                    Hu3DInit(HuMemMemoryAllocPerm, HuMemMemoryFreePerm, HuGfxVtxBufNum, HuGfxBufNum, HuGfxMtxBufNum, omVideoModeReq);
                    Hu3DFrameBufferSwap();
                    Hu3DFrameBufferClear(0x02000000, 0x3D0800);
                    Hu3DCamInit(1);
                }
                omVideoModeChangeF = 0;
                if (omSndResetWaitF == 0) {
                    if (omSndCloseDelay != 0) {
                        if (--omSndCloseDelay == 0) {
                            omSndCloseStat = 1;
                        }
                        return;
                    }
                    omReverbWaitTimer = 0;
                    if (HuAudBankChangeCheck() == 1) {
                        HuAudSeqStop();
                        HuSndMusStop(0);
                        HuSndMusStop(1);
                        HuAudFXStopAll();
                        if (omSndCloseStat == 0) {
                            omSndCloseDelay = 5;
                            return;
                        }
                        if (omSndCloseStat != 1 || HuSndClose() != 0) {
                            return;
                        }
                        omReverbWaitTimer = 1;
                        omSndResetWaitF = 1;
                        return;
                    }
                } else {
                    if (--omReverbWaitTimer != 0) {
                        return;
                    }
                    HuAudInit();
                    omReverbType = omReverbTypeNext;
                    HuAudBank = HuAudBankNext;
                    omSndResetWaitF = 0;
                    omSndCloseStat = 0;
                }
            }
            // The old overlay is gone: set everything back and start the new one.
            HuMemHeapInitTemp((void *)0x80128000, 0x18000);
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0) {
                    ResetVibrator(i);
                }
            }
            omPauseDisableF = 0;
            espInit();
            HuCharTexAnimInit();
            omOvlChangeF = 0;
            OvlLoad(omovl);
            HmfLightInit();
            Hu3DMatColScale = 1.0f;
            Hu3DAmbColScale = 1.0f;
            HmfLightMaxSet(3);
            HmfLightColorSet(0, 0x40, 0x40, 0x40);
            HmfLightColorSet(1, 0x40, 0x40, 0x60);
            HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
            HmfLightColorSet(2, 0, 0, 0);
            HmfLightDirSet(2, 100.0f, 100.0f, 100.0f);
            HmfLightColorSet(3, 0, 0, 0);
            HmfLightDirSet(3, 100.0f, 100.0f, 100.0f);
            HmfLightStatSet(0, 0, 0);
            HmfLightStatSet(1, 0, 0);
            HmfLightStatSet(2, 0, 0);
            HmfLightStatSet(3, 0, 0);
            Hu3DBGColorSet(0, 0, 0);
            Hu3DBackClearSet(1);
            Hu3DClipRatioSet(1);
            CharVoiceInit();
            if (omKeepSoundF == 0) {
                HuAudFXStopAll();
                if (omAudVolRestoreF == 1) {
                    HuAudFXVolSetAll(0x7F);
                }
                HuAudFXPanSetAll(0x40);
                HuSndSeFxMixSet(-1, omReverbAmount);
            }
            if (omAudVolRestoreF == 1) {
                HuAudSeqMasterVolSet(0x7F);
            }
            omAudVolRestoreF = 0;
            omPauseEnableF = 0;
            func_80102800();
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0) {
                    HuPadBtnDown[i] = 0;
                }
            }
            if (omOvlChangeF != 0) {
                omOvlKill();
                omOvlKillWaitCnt = 0;
                return;
            }
        } else {
            omOvlKillWaitCnt--;
            return;
        }
    }
    profile = HuProfGfxSampleStart(0, 0, 0xFF);
    omObjExecCnt = 0;
    omObjCur = NULL;
    // Run the objects.
    for (objIdx = omobjlast; objIdx != -1; objIdx = obj->prev) {
        obj = &omobjall[objIdx];
        omOvlChangeStage = 0;
        omObjExecCnt++;
        omObjCur = obj;
        if (!(obj->stat & 3)) {
            omObjFuncCur = obj->func;
            func = obj->func;
            if (func != NULL && !(obj->stat & (OM_STAT_ALL_PAUSE | OM_STAT_PAUSE | OM_STAT_NO_FUNC))) {
                func(obj);
            }
            if (omobjlast == -1) {
                break;
            }
            if (obj->stat != OM_STAT_FREE) {
                omOvlChangeStage = 1;
                if (obj->model != NULL && *obj->model != -1) {
                    Hu3DModelPosSet(*obj->model, obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelRotSet(*obj->model, obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelScaleSet(*obj->model, obj->scale.x, obj->scale.y, obj->scale.z);
                }
                omOvlChangeStage = 2;
            }
        }
    }
    omOvlChangeStage = 4;
    HuProfGfxSampleEnd(profile);
    omOvlChangeStage = 5;
    if (omOvlChangeF != 0) {
        omOvlChangeStage = 6;
        omOvlKill();
        omOvlChangeStage = 7;
    }
    omOvlChangeStage = 8;
}

// Create the object that runs the minigame pause.
void omSysPauseCreate(void) {
    omObjData *obj;

    obj = omAddObj(0x7FD9, 0, 0, -1, omSysPauseProc);
    omSysPauseObj = obj;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
}

const char omDbgMenuStrSeStop[] = " SE STP";
const char omDbgMenuStrMusStop[] = " MUSSTP";
const char omDbgMenuStrInfo[] = " INFO  ";
const char omDbgMenuStrLight[] = " LIGHT ";
const char omDbgMenuStrReset[] = " RESET ";
const char omDbgMenuStrCancel[] = " CANCEL";

// Unused in the game: a debug menu ("- PAUSE -") that stops everything and offers settings for tests. L opens and closes it.
void omDebugPauseProc(omObjData *obj) {
    u8 pad;
    s32 i;
    u8 close = FALSE;

    if (obj->work[0] & DBGPAUSE_OPEN) {
        pad = obj->work[1];
        if (!(obj->work[0] & DBGPAUSE_LIGHT)) {
            sprintf(omDbgStrBuf, "- PAUSE -");
            fontcolor = 4;
            DrawDebugText(0x7D, 0x61, omDbgStrBuf);
            fontcolor = 0xC;
            DrawDebugText(0x7C, 0x60, omDbgStrBuf);
            for (i = 0; i < DBGMENU_MAX; i++) {
                sprintf(omDbgStrBuf, omDbgMenuTbl[i].name);
                if (i == obj->work[2]) {
                    fontcolor = omDbgMenuTbl[i].color;
                    DrawDebugText(omDbgMenuTbl[i].x + 1, omDbgMenuTbl[i].y + 1, omDbgStrBuf);
                    fontcolor = omDbgMenuTbl[i].selColor;
                    DrawDebugText(omDbgMenuTbl[i].x, omDbgMenuTbl[i].y, omDbgStrBuf);
                } else {
                    fontcolor = 0;
                    DrawDebugText(omDbgMenuTbl[i].x + 1, omDbgMenuTbl[i].y + 1, omDbgStrBuf);
                    fontcolor = omDbgMenuTbl[i].color;
                    DrawDebugText(omDbgMenuTbl[i].x, omDbgMenuTbl[i].y, omDbgStrBuf);
                }
            }
            sprintf(omDbgStrBuf, ">");
            fontcolor = 8;
            DrawDebugText(omDbgMenuTbl[obj->work[2]].x + 1, omDbgMenuTbl[obj->work[2]].y + 1, omDbgStrBuf);
            fontcolor = 0xF;
            DrawDebugText(omDbgMenuTbl[obj->work[2]].x, omDbgMenuTbl[obj->work[2]].y, omDbgStrBuf);
            if (omPadBtnDown[pad] & D_JPAD) {
                HuAudFXPlay(1);
                do {
                    if (++obj->work[2] >= DBGMENU_MAX) {
                        obj->work[2] = 0;
                    }
                } while (omDbgMenuTbl[obj->work[2]].disabled == 1);
            } else if (omPadBtnDown[pad] & U_JPAD) {
                HuAudFXPlay(1);
                do {
                    if ((s8)--obj->work[2] < 0) {
                        obj->work[2] = DBGMENU_MAX - 1;
                    }
                } while (omDbgMenuTbl[obj->work[2]].disabled == 1);
            } else if (omPadBtnDown[pad] & U_CBUTTONS) {
                obj->work[0] ^= 8;
                if (obj->work[0] & 8) {
                    pfBorderBlinkSet(1, 1, -1, 0x60, 0x80, 0xFF, 0, 0, 0x64);
                } else {
                    pfBorderBlinkOff();
                    pfBorderColor.r = pfBorderColor.g = 0;
                    pfBorderColor.b = 0x90;
                }
            } else if (omPadBtnDown[pad] & D_CBUTTONS) {
                obj->work[0] ^= 0x20;
                if (obj->work[0] & 0x20) {
                    pfBorderColor.g = 0xFF;
                } else {
                    pfBorderColor.g = 0;
                }
            } else if (omPadBtnDown[pad] & L_CBUTTONS) {
                obj->work[0] ^= 0x10;
                if (obj->work[0] & 0x10) {
                    pfBorderColor.r = 0xFF;
                } else {
                    pfBorderColor.r = 0;
                }
            } else if (omPadBtnDown[pad] & R_CBUTTONS) {
                obj->work[0] ^= 0x40;
                if (obj->work[0] & 0x40) {
                    pfBorderColor.b = 0xFF;
                } else {
                    pfBorderColor.b = 0;
                }
            } else if (omPadBtnDown[pad] & A_BUTTON) {
                omPadBtnDown[pad] = 0;
                HuAudFXPlay(2);
                switch (obj->work[2]) {
                    case DBGMENU_CANCEL:
                        omPadBtnDown[pad] |= L_TRIG;
                        break;
                    case DBGMENU_RESET:
                        omSysExitReq = 1;
                        omPadBtnDown[pad] |= L_TRIG;
                        if (omSysPauseObj->work[0] & 1) {
                            omSysPauseObj->work[0] &= ~1;
                            HuWinAllKill();
                        }
                        break;
                    case DBGMENU_LIGHT:
                        pfWinCloseAll();
                        omdispinfo = 0;
                        omDbgWinNo = -1;
                        pfBorderOff();
                        obj->work[0] |= DBGPAUSE_LIGHT;
                        LightDebugOpen();
                        break;
                    case DBGMENU_INFO:
                        if ((omdispinfo ^= 1) == 0) {
                            pfWinClose(omDbgWinNo);
                            omDbgWinNo = -1;
                        }
                        break;
                    case DBGMENU_MUS_STOP:
                        if ((HuAudSeqEnableF ^= 1) == 0) {
                            HuAudSeqStop();
                        }
                        break;
                    case DBGMENU_SE_STOP:
                        if ((HuAudFXEnableF ^= 1) == 0) {
                            HuAudFXStopAll();
                        }
                        break;
                }
            }
        }
        if (omPadBtnDown[pad] & L_TRIG) {
            close = TRUE;
        }
        if (omOvlChangeF == 1) {
            close = TRUE;
        }
        if (close == TRUE) {
            obj->work[0] &= ~DBGPAUSE_OPEN;
            if (!(omSysPauseObj->work[0] & 1)) {
                HmfPauseF = omPauseHmfSaveTbl[0];
                for (i = 0; i < ommaxobjs; i++) {
                    if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omResetStatBit(&omobjall[i], OM_STAT_PAUSE);
                    }
                }
                for (i = 0; i < omPrcNum; i++) {
                    if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omPrcResetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_PAUSE);
                        if (!(omPrcStatTbl[i].stat & OM_STAT_ALL_PAUSE)) {
                            omPrcStatTbl[i].processInstance->stat &= ~PRC_STAT_PAUSE;
                        }
                    }
                }
                HuSndMusResume(HuAudSeqId, 0);
                if (omDebugMusPauseF == 1) {
                    HuSndMusResume(1, 0);
                    omDebugMusPauseF = 0;
                }
                HuAudFXResumeAll();
                if (HuAudStat & HUAUD_STAT_FADEOUT) {
                    HuAudStat &= ~HUAUD_STAT_FADEOUT;
                }
                for (i = 0; i < 4; i++) {
                    if (HuGetPadInserted(i)) {
                        ResetVibrator(i);
                    }
                }
            }
            if (!(obj->work[0] & DBGPAUSE_LIGHT)) {
                pfWinClose(omDbgMenuWinNo);
                pfWinClose(omDbgMenuWinNo2);
            }
            obj->work[0] &= ~DBGPAUSE_LIGHT;
            pfBorderOff();
            LightDebugClose();
        }
    } else if (WipeStatGet() != 1 && omOvlChangeF != 1) {
        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) && (omPadBtnDown[i] & L_TRIG) && !((omPadBtn[i] | omPadBtnDown[i]) & R_TRIG)) {
                omPauseHmfSaveTbl[0] = HmfPauseF;
                HmfPauseF = 1;
                obj->work[0] = DBGPAUSE_OPEN;
                obj->work[1] = i;
                for (i = 0; i < ommaxobjs; i++) {
                    if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omSetStatBit(&omobjall[i], OM_STAT_PAUSE);
                    }
                }
                for (i = 0; i < omPrcNum; i++) {
                    if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omPrcSetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_PAUSE);
                        omPrcStatTbl[i].processInstance->stat |= PRC_STAT_PAUSE;
                    }
                }
                omDbgMenuWinNo = pfWinOpen(0x78, 0x60, 0xD0, 0xA8, 0x40FF);
                omDbgMenuWinNo2 = pfWinOpen(0x74, 0x5C, 0xCC, 0xA4, 0x90FF);
                pfBorderOn(0, 0, 0x90);
                HuSndMusPause(HuAudSeqId);
                if (HuSndMusStateGet(1) == SND_STATE_PLAYING) {
                    HuSndMusPause(1);
                    omDebugMusPauseF = 1;
                }
                HuAudFXPauseAll(4);
                for (i = 0; i < 4; i++) {
                    if (HuGetPadInserted(i)) {
                        ResetVibrator(i);
                    }
                }
                return;
            }
        }
    }
}

// Minigame pause: Start freezes objects and processes and shows the pause windows.
void omSysPauseProc(omObjData *obj) {
    s32 i;
    s32 j;

    if (omPauseDisableF != 0) {
        return;
    }
    // work[0] is 1 while the pause is open, work[1] is the controller that opened it.
    if (obj->work[0] & 1) {
        if (pauseInfoDispF == 0) {
            return;
        }
        if ((omPadBtnDown[obj->work[1]] & START_BUTTON) || omOvlChangeF == 1 || omPauseHmfSaveTbl[1] == 1) {
            omPauseHmfSaveTbl[1] = 0;
            HmfPauseF = 0;
            obj->work[0] &= ~1;
            for (i = 0; i < ommaxobjs; i++) {
                if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                    omResetStatBit(&omobjall[i], OM_STAT_PAUSE);
                }
            }
            for (i = 0; i < omPrcNum; i++) {
                if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                    omPrcResetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_PAUSE);
                    if (!(omPrcStatTbl[i].stat & OM_STAT_ALL_PAUSE)) {
                        omPrcStatTbl[i].processInstance->stat &= ~PRC_STAT_PAUSE;
                    }
                }
            }
            if (_CheckFlag(FLAG_PRACTICE)) {
                espDispOn(omPauseMarkerSprId);
            }
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i)) {
                    ResetVibrator(i);
                }
            }
            HuWinAllKill();
            PauseInfoKill();
            HuSndMusResume(HuAudSeqId, 0);
            if (omDebugMusPauseF == 1) {
                HuSndMusResume(1, 0);
                omDebugMusPauseF = 0;
            }
            HuAudFXResumeAll();
            if (HuAudStat & HUAUD_STAT_FADEOUT) {
                HuAudStat &= ~HUAUD_STAT_FADEOUT;
            }
        }
        return;
    }
    if (WipeStatGet() == 1 || omOvlChangeF == 1 || !(omovlstat & OM_OVLSTAT_MINIGAME)) {
        return;
    }
    for (j = 0; j < 4; j++) {
        if (!HuGetPadInserted(j)) {
            continue;
        }
        if (omPadBtnDown[j] & START_BUTTON) {
            pauseInfoDispF = 0;
            omPauseHmfSaveTbl[1] = 0;
            HmfPauseF = 1;
            obj->work[0] = 1;
            obj->work[1] = j;
            for (i = 0; i < ommaxobjs; i++) {
                if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                    omSetStatBit(&omobjall[i], OM_STAT_PAUSE);
                }
            }
            for (i = 0; i < omPrcNum; i++) {
                if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                    omPrcSetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_PAUSE);
                    omPrcStatTbl[i].processInstance->stat |= PRC_STAT_PAUSE;
                }
            }
            HuWinInit();
            PauseInfoCreate();
            if (_CheckFlag(FLAG_PRACTICE)) {
                espDispOff(omPauseMarkerSprId);
            }
            HuSndMusPause(HuAudSeqId);
            if (HuSndMusStateGet(1) == SND_STATE_PLAYING) {
                HuSndMusPause(1);
                omDebugMusPauseF = 1;
            }
            HuAudFXPauseAll(4);
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i)) {
                    ResetVibrator(i);
                }
            }
            return;
        }
        // R leaves the practice.
        if (_CheckFlag(FLAG_PRACTICE) && (omPadBtnDown[j] & R_TRIG)) {
            omSysExitReq = 1;
            return;
        }
    }
}

// True while the game is paused.
u16 omPauseChk(void) {
    if (omSysPauseObj == NULL) {
        return 0;
    }
    return omSysPauseObj->work[0] & 1;
}

// Freeze all objects and processes, except those with OM_STAT_NO_ALL_PAUSE.
s32 omAllPause(void) {
    s32 i;

    if (WipeStatGet() == 1 || omOvlChangeF == 1) {
        return 0;
    }
    omAllPauseF = 1;
    for (i = 0; i < ommaxobjs; i++) {
        if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omSetStatBit(&omobjall[i], OM_STAT_ALL_PAUSE);
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omPrcSetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_ALL_PAUSE);
            omPrcStatTbl[i].processInstance->stat |= PRC_STAT_PAUSE;
        }
    }
    return 1;
}

// Undo omAllPause.
void omAllResume(void) {
    s32 i;

    omAllPauseF = 0;
    for (i = 0; i < ommaxobjs; i++) {
        if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omResetStatBit(&omobjall[i], OM_STAT_ALL_PAUSE);
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omPrcResetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_ALL_PAUSE);
            if (!(omPrcStatTbl[i].stat & OM_STAT_PAUSE)) {
                omPrcStatTbl[i].processInstance->stat &= ~PRC_STAT_PAUSE;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        ResetVibrator(i);
    }
}

// Set up the standard objects an overlay asks for in its stat bits, and the blinking marker during practice.
void omSysObjInit(void) {
    MGCoinsReset();
    if (omovlstat & OM_OVLSTAT_PAUSE) {
        omSysPauseCreate();
        if (omovlstat & OM_OVLSTAT_MINIGAME) {
            omPauseDisableF = 1;
        }
    }
    if (omovlstat & OM_OVLSTAT_PRACTICE_QUIT) {
        omPracticeQuitCreate();
    }
    HuAudFadeCreate();
    if (_CheckFlag(FLAG_PRACTICE) != 0) {
        omPauseMarkerFileId = espFileLoad(0x900FB);
        omPauseMarkerSprId = InitEspriteSlot(omPauseMarkerFileId, 0, 1);
        espTPLvlSet(omPauseMarkerSprId, 0x100);
        espPriSet(omPauseMarkerSprId, 1);
        switch ((u32)omovl) {
            default:
                omPracticeMarkY = 216;
                break;
            case OVL_HANDCAR_HAVOC:
                omPracticeMarkY = 196;
                break;
            case OVL_MOVE_TO_THE_MUSIC:
            case OVL_TOAD_BANDSTAND:
                omPracticeMarkY = 24;
                break;
        }
        espPosSet(omPauseMarkerSprId, 160, omPracticeMarkY);
        omPracticeMarkAlpha = 0;
        omSetStatBit(omAddObj(10, 0, 0, -1, omPracticeMarkProc), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

// Fades the marker sprite in and out.
void omPracticeMarkProc(omObjData *obj) {
    omPracticeMarkAlpha += 10;
    if (omPracticeMarkAlpha > 180) {
        omPracticeMarkAlpha -= 180;
    }
    espTPLvlSet(omPauseMarkerSprId, sindf(omPracticeMarkAlpha) * 255.0f);
    espPosSet(omPauseMarkerSprId, 160, omPracticeMarkY);
}

// Request a change of video mode before the next overlay starts.
void omVideoModeRequest(s32 videoMode) {
    omVideoModeChangeF = 1;
    omOvlChangeDelay = 4;
    omVideoModeReq = videoMode;
}

// Request new graphics buffer sizes before the next overlay starts.
void omBufferSizeRequest(s16 vtxBufNum, s16 gfxBufNum, s16 mtxBufNum) {
    HuGfxVtxBufNum = vtxBufNum;
    HuGfxBufNum = gfxBufNum;
    HuGfxMtxBufNum = mtxBufNum;
    omVideoModeChangeF = 1;
    omOvlChangeDelay = 4;
}
