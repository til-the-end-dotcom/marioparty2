#include "common.h"
#include "game/board.h"

typedef struct unkProcessStruct {
    u16 stat;
    s16 unk2;
    Process *processInstance;
    void (*destructor)();
} unkProcessStruct;

typedef struct {
    u16 next_idx;
    u16 max_objs;
    u16 num_objs;
    u16 *next;
    omObjData **objs;
} omObjGroup;

void func_80079338_79F38(s32);
void func_8007935C_79F5C(s16 arg0, s16 arg1, s16 arg2);
void func_8001A4C0_1B0C0(void);
void func_80023124_23D24(void);
void func_8002864C_2924C(void);
void func_8002F1A4_2FDA4(void);
void func_80069698_6A298(void);
void func_80076CA0_778A0(u16 group, omObjData *obj);
void func_80076D10_77910(omObjData *obj);
void omDestroyPrcObj(void);
void omInsertObj(omObjData *obj);
void func_80078A08_79608(omObjData *);

extern unkProcessStruct *D_800CD42C_CE02C;
extern omObjGroup D_800F9400_FA000[];
extern s16 D_800CD424_CE024;
extern s16 D_800CD426_CE026;
extern s16 D_800CD428_CE028;
extern s8 D_800FD7F5_FE3F5;
extern s16 D_800F92B0_F9EB0;
extern s16 D_800F92E4_F9EE4;
extern s16 D_801027DA_1033DA;
extern s16 D_800F8FD4_F9BD4;
extern s16 D_80101644_102244;
extern omObjData *D_800FDD98_FE998;
extern u8 D_80102720_103320;
extern omObjData *D_800CD420_CE020;
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern f32 D_800F92E8_F9EE8[];
extern f32 D_80100018_100C18[];
extern s32 D_801026F0_1032F0;
extern s16 D_800E2132_E2D32;
extern u16 D_800E2134_E2D34;
extern s16 D_800E2136_E2D36;
extern s16 D_80101650_102250;

extern u8 D_80102708_103308;
void func_800727F0_733F0(void);
void func_80077EF0_78AF0(void);
void func_8007B9B8_7C5B8(void);
void func_8007BA44_7C644(void);
void func_80079294_79E94(omObjData *);
typedef struct {
    /* 0x00 */ u8 disabled;
    /* 0x01 */ u8 x;
    /* 0x02 */ u8 y;
    /* 0x03 */ u8 color;
    /* 0x04 */ u8 selColor;
    /* 0x08 */ char *name;
} omDebugMenuItem; // sizeof 0xC

extern omDebugMenuItem D_800CD4CC_CE0CC[];
extern u8 D_800FDEAE_FEAAE;
extern u8 D_800CD402_CE002[2];
extern s8 D_800CD435_CE035;
extern s16 D_800CD436_CE036;
extern u16 D_800CD410_CE010;
extern u16 D_800CD520_CE120;
extern u16 D_800CD522_CE122;
extern u16 D_800CD526_CE126;
extern u16 D_800FA19C_FAD9C[];
extern u16 D_800F92D4_F9ED4[];
extern s32 D_800F8420_F9020;
extern s16 D_800E213A_E2D3A;
extern s16 D_800E213C_E2D3C;
void func_80072834_73434(void);
void func_80072E20_73A20(void);
void func_80075560_76160(void);
void func_80075638_76238(void);
void func_80079868_7A468(void);
void func_80079A70_7A670(s16);
void func_80079B88_7A788(void);
s16 func_8007C7F4_7D3F4(s32, s32, s32, s32, s32);
void func_8007C898_7D498(s16);
void func_8007C8E0_7D4E0(void);
void func_8007C91C_7D51C(u8, u8, u8);
void func_8007C94C_7D54C(s8, s8, s8, s8, u8, u8, u8, u8, u8);
void func_8001A6BC_1B2BC(u16, s16);
extern u8 D_800FA62C_FB22C[3];
void func_8007C990_7D590(void);
void func_8007C9A8_7D5A8(void);
void func_8008CE5C_8DA5C(void);
s32 func_80011018_11C18(s32);
extern u16 D_800CD404_CE004;
extern u8 D_800CD41D_CE01D;
extern u8 D_800CD432_CE032;
extern u8 D_800CD433_CE033;
extern u8 D_800CD4C8_CE0C8;
extern u8 D_800CD4C9_CE0C9;
extern s16 D_800CD528_CE128;
extern s16 D_800CD52A_CE12A;
extern s16 D_800CD52C_CE12C;
extern s16 D_800CD52E_CE12E;
extern u8 D_800E2138_E2D38;
extern u8 D_800FD866_FE466;
extern u8 D_800F92B2_F9EB2;
extern void *D_800CB040_CBC40[3];
extern u16 D_800FFDF2_1009F2;
extern u16 D_800F9562_FA162;
extern u16 D_80102702_103302;
extern f32 D_80101300_101F00;
extern f32 D_8010105C_101C5C;
extern u16 D_8010163C_10223C[];
extern s32 D_800F8F28_F9B28;
extern omObjData *D_800FC998_FD598;
extern s16 D_800FA5D0_FB1D0;
extern omObjFunc D_800F8F5C_F9B5C;
s32 func_8000E930_F530(void);
s32 func_8000EA60_F660(s32);
void func_80079920_7A520(void);
void func_80079C60_7A860(void);
u16 func_80079D7C_7A97C(void);
void func_80079DB4_7A9B4(void);
void func_80029558_2A158(void);
void func_8002480C_2540C(void);
void func_800268D0_274D0(void);
void func_8002FB6C_3076C(void);
void func_80072FDC_73BDC(void);
void func_80079518_7A118(s8);
void func_80079684_7A284(s8);
void func_800798D4_7A4D4(s16);
void func_80102800(void);
void func_8001D114_1DD14(void **, u16, u16);
void espInit(void);
void OvlLoad(s32);
void func_80026D50_27950(s16, u8, u8);
void func_8002CD6C_2D96C(s32);
void func_800157BC_163BC(s32, s32);

void omInitObjMan(s16 numOfObjs, s32 numOfPrcs) {
    s16 prcCount;
    s32 i;
    omObjData *obj;
    unkProcessStruct *prcInfo;

    D_800F92B0_F9EB0 = numOfObjs + 1;
    D_800F92E4_F9EE4 = 0;
    D_801027DA_1033DA = 0;
    D_800F8FD4_F9BD4 = -1;
    D_80101644_102244 = -1;
    D_800FDD98_FE998 = NULL;
    D_801011FC_101DFC = 0;
    D_80102720_103320 = 0;

    if (D_800CD420_CE020 != NULL) {
        HuMemMemoryFreeTemp((void *)D_800CD420_CE020);
    }

    D_800CD420_CE020 = (omObjData *)HuMemMemoryAllocTemp(D_800F92B0_F9EB0 * sizeof(omObjData));

    for (i = 0; i < D_800F92B0_F9EB0; ++i) {
        obj = &D_800CD420_CE020[i];
        obj->stat = 1;
        obj->next = -1;
        obj->prev = -1;
        obj->prio = -1;
        obj->unk10 = 0;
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

    for (i = 0; i < 10; ++i) {
        D_800F9400_FA000[i].max_objs = 0;
        D_800F9400_FA000[i].num_objs = 0;
        D_800F9400_FA000[i].next_idx = 0;
        D_800F9400_FA000[i].objs = NULL;
        D_800F9400_FA000[i].next = 0;
    }

    prcCount = numOfPrcs + 2;
    D_800CD424_CE024 = prcCount;
    D_800CD426_CE026 = 0;
    D_800CD428_CE028 = 0;
    D_800CD42C_CE02C = (unkProcessStruct *)HuMemMemoryAllocTemp(prcCount * sizeof(unkProcessStruct));

    for (i = 0; i < D_800CD424_CE024; ++i) {
        prcInfo = &D_800CD42C_CE02C[i];
        prcInfo->stat = 1;
        prcInfo->unk2 = i + 1;
        prcInfo->processInstance = NULL;
        prcInfo->destructor = NULL;
    }

    D_80101078_101C78 = 20000.0f;
    D_800F8410_F9010 = 10000.0f;

    for (i = 0; i < 4; ++i) {
        D_800F92E8_F9EE8[i] = 20000.0f;
        D_80100018_100C18[i] = 10000.0f;
    }

    D_801026F0_1032F0 = 0;
    D_800F93A0_F9FA0 = 0x5A;
}

void omDestroyObjMan(void) {
    omObjData *obj;
    omObjGroup *group;
    unkProcessStruct *prcInfo;
    s32 i;

    D_800F8FD4_F9BD4 = -1;

    for (i = 0; i < D_800F92B0_F9EB0; i++) {
        obj = &D_800CD420_CE020[i];
        if (obj->stat == 1) {
            continue;
        }
        if (obj->model != NULL) {
            HuMemMemoryFreeTemp(obj->model);
        }
        if (obj->motion != NULL) {
            HuMemMemoryFreeTemp(obj->motion);
        }
        if (obj->data != NULL) {
            func_800271D8_27DD8(obj->data);
        }
    }

    HuMemMemoryFreeTemp(D_800CD420_CE020);
    D_800CD420_CE020 = NULL;
    D_800F92B0_F9EB0 = 0;

    for (i = 0; i < 10; i++) {
        if (D_800F9400_FA000[i].max_objs != 0) {
            if (D_800F9400_FA000[i].objs != NULL) {
                HuMemMemoryFreeTemp(D_800F9400_FA000[i].objs);
                D_800F9400_FA000[i].objs = NULL;
            }
            if (D_800F9400_FA000[i].next != NULL) {
                HuMemMemoryFreeTemp(D_800F9400_FA000[i].next);
                D_800F9400_FA000[i].next = NULL;
            }
            D_800F9400_FA000[i].max_objs = 0;
        }
    }

    for (i = 0; i < D_800CD424_CE024; i++) {
        prcInfo = &D_800CD42C_CE02C[i];
        if (prcInfo->stat != 1) {
            HuPrcDestructorSet2(prcInfo->processInstance, prcInfo->destructor);
            HuPrcKill(prcInfo->processInstance);
        }
    }

    D_800CD424_CE024 = 0;
    D_800CD426_CE026 = 0;
    HuMemMemoryFreeTemp(D_800CD42C_CE02C);
    D_800CD42C_CE02C = NULL;
    func_80027274_27E74(0x7918);
    D_801026F0_1032F0 = 0;
}

omObjData *omAddObj(s16 prio, u16 mdlcnt, u16 mtncnt, s16 group, omObjFunc func) {
    omObjData *object;
    s32 i;

    if (D_800F92E4_F9EE4 == D_800F92B0_F9EB0) {
        return NULL;
    }

    object = &D_800CD420_CE020[D_801027DA_1033DA];
    object->next_idx_alloc = D_801027DA_1033DA;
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
        func_80076CA0_778A0(group, object);
    } else {
        object->group = group;
        object->group_idx = 0;
    }

    object->stat = 4;
    object->unk10 = 0;
    object->func = func;
    object->work[0] = object->work[1] = object->work[2] = object->work[3] = 0;
    D_801027DA_1033DA = object->next_idx;
    ++D_800F92E4_F9EE4;

    return object;
}

void omSetObjPrio(omObjData *obj, s16 prio) {
    obj->prio = prio;

    if (D_800F8FD4_F9BD4 != D_80101644_102244) {
        if (obj->next >= 0) {
            D_800CD420_CE020[obj->next].prev = obj->prev;
        }
        if (obj->prev >= 0) {
            D_800CD420_CE020[obj->prev].next = obj->next;
        }

        if (obj->prev < 0) {
            D_80101644_102244 = D_800CD420_CE020[obj->next].next_idx_alloc;
        }
        if (obj->next < 0) {
            D_800F8FD4_F9BD4 = D_800CD420_CE020[obj->prev].next_idx_alloc;
        }

        omInsertObj(obj);
    }
}

void omInsertObj(omObjData *obj) {
    s16 next_idx_alloc;
    s16 prio;
    s16 obj_idx;
    omObjData *obj_new;
    s16 prev_idx;

    next_idx_alloc = obj->next_idx_alloc;
    prio = obj->prio;

    if (D_80101644_102244 == -1) {
        obj->prev = -1;
        obj->next = -1;
        D_80101644_102244 = next_idx_alloc;
        D_800F8FD4_F9BD4 = next_idx_alloc;
        return;
    }
    for (obj_idx = D_80101644_102244; obj_idx != -1; obj_idx = obj_new->next) {
        obj_new = &D_800CD420_CE020[obj_idx];
        if (obj_new->prio <= prio) {
            break;
        }
        prev_idx = obj_idx;
    }
    if (obj_idx != -1) {
        obj->prev = obj_new->prev;
        obj->next = obj_idx;
        if (obj_new->prev != -1) {
            D_800CD420_CE020[obj_new->prev].next = next_idx_alloc;
        } else {
            D_80101644_102244 = next_idx_alloc;
        }
        obj_new->prev = next_idx_alloc;
    } else {
        obj->next = -1;
        obj->prev = prev_idx;
        obj_new->next = next_idx_alloc;
        D_800F8FD4_F9BD4 = next_idx_alloc;
    }
}

void omDelObj(omObjData *obj) {
    u16 idx = obj->next_idx_alloc;

    if (D_800F92E4_F9EE4 != 0) {
        D_800F92E4_F9EE4--;

        if (obj->group >= 0) {
            func_80076D10_77910(obj);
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
            func_800271D8_27DD8(obj->data);
            obj->data = NULL;
        }

        obj->stat = 1;

        if (obj->next >= 0) {
            D_800CD420_CE020[obj->next].prev = obj->prev;
        }

        if (obj->prev < 0 || (D_800CD420_CE020[obj->prev].next = obj->next, obj->prev < 0)) {
            D_80101644_102244 = D_800CD420_CE020[obj->next].next_idx_alloc;
        }

        if (obj->next < 0) {
            D_800F8FD4_F9BD4 = D_800CD420_CE020[obj->prev].next_idx_alloc;
        }

        obj->next_idx = D_801027DA_1033DA;
        D_801027DA_1033DA = idx;
    }
}

void omSetStat(omObjData *obj, u16 stat) {
    obj->stat = stat;
}

void omSetStatBit(omObjData *obj, u16 stat) {
    obj->stat |= stat;
}

void omResetStatBit(omObjData *obj, u16 stat) {
    obj->stat &= ~stat;
}

void omPrcSetStat(Process *prc, s32 stat) {
    D_800CD42C_CE02C[prc->dtor_idx].stat = stat;
}

void omPrcSetStatBit(Process *prc, s32 stat) {
    D_800CD42C_CE02C[prc->dtor_idx].stat |= stat;
}

void omPrcResetStatBit(Process *prc, s32 stat) {
    D_800CD42C_CE02C[prc->dtor_idx].stat &= ~stat;
}

void omSetTra(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

void omSetRot(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

void omSetSca(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

void func_80076BD0_777D0(u16 group, u16 max_objs) {
    omObjGroup *grp = &D_800F9400_FA000[group];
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

void func_80076CA0_778A0(u16 group, omObjData *obj) {
    omObjGroup *group_ptr = &D_800F9400_FA000[group];

    if (group_ptr->num_objs != group_ptr->max_objs) {
        obj->group = group;
        obj->group_idx = group_ptr->next_idx;
        group_ptr->objs[group_ptr->next_idx] = obj;
        group_ptr->next_idx = group_ptr->next[group_ptr->next_idx];
        ++group_ptr->num_objs;
    }
}

void func_80076D10_77910(omObjData *obj) {
    omObjGroup *grp;

    if (obj->group != -1) {
        grp = &D_800F9400_FA000[obj->group];
        grp->objs[obj->group_idx] = NULL;
        grp->next[obj->group_idx] = grp->next_idx;
        grp->next_idx = obj->group_idx;
        obj->group = -1;
        grp->num_objs--;
    }
}

omObjData **func_80076D80_77980(s16 arg0) {
    return D_800F9400_FA000[arg0].objs;
}

omObjData *func_80076D98_77998(s16 arg0, u16 arg1) {
    return D_800F9400_FA000[arg0].objs[arg1];
}

void func_80076DC0_779C0(s16 group, u32 stat) {
    omObjGroup *grp = &D_800F9400_FA000[group];
    s32 i;

    for (i = 0; i < grp->max_objs; i++) {
        if (grp->objs[i] != NULL) {
            grp->objs[i]->unk10 |= stat;
        }
    }
}

void func_80076E20_77A20(s16 group, u16 idx, s32 flags) {
    D_800F9400_FA000[group].objs[idx]->unk10 |= flags;
}

void func_80076E54_77A54(omObjData *obj, s32 arg1) {
    obj->unk10 |= arg1;
}

Process *omAddPrcObj(process_func func, u16 priority, s32 stackSize, s32 extDataSize) {
    s16 prevIdx;
    Process *newPrc;
    unkProcessStruct *temp_s0;

    if (D_800CD426_CE026 == D_800CD424_CE024) {
        return NULL;
    }

    prevIdx = D_800CD428_CE028;
    temp_s0 = &D_800CD42C_CE02C[D_800CD428_CE028];
    temp_s0->stat = 4;
    D_800CD428_CE028 = temp_s0->unk2;

    newPrc = HuPrcCreate(func, priority, stackSize, extDataSize);

    temp_s0->processInstance = newPrc;
    newPrc->dtor_idx = prevIdx;
    HuPrcDestructorSet2(temp_s0->processInstance, omDestroyPrcObj);

    temp_s0->destructor = NULL;
    ++D_800CD426_CE026;

    return temp_s0->processInstance;
}

Process *func_80076F14_77B14(process_func func, s32 priority, s32 stack_size, s32 extra_data_size, Process *parent) {
    unkProcessStruct *prcInfo;
    Process *process;
    s16 prevIdx;

    if (D_800CD426_CE026 == D_800CD424_CE024) {
        return NULL;
    }

    prevIdx = D_800CD428_CE028;
    prcInfo = &D_800CD42C_CE02C[D_800CD428_CE028];
    prcInfo->stat = 4;
    D_800CD428_CE028 = prcInfo->unk2;
    process = HuPrcChildCreate(func, priority, stack_size, extra_data_size, parent);
    prcInfo->processInstance = process;
    process->dtor_idx = prevIdx;
    HuPrcDestructorSet2(prcInfo->processInstance, omDestroyPrcObj);
    prcInfo->destructor = NULL;
    D_800CD426_CE026++;
    return prcInfo->processInstance;
}

s32 omDelPrcObj(Process *arg0) {
    if (arg0 != NULL) {
        return HuPrcKill(arg0);
    } else if (HuPrcKill(HuPrcCurrentGet()) == 0) {
        HuPrcVSleep();
    }
    return -1;
}

void omDestroyPrcObj(void) {
    Process *currPrc;
    unkProcessStruct *temp_s0;

    currPrc = HuPrcCurrentGet();
    temp_s0 = &D_800CD42C_CE02C[currPrc->dtor_idx];
    if (temp_s0->destructor != NULL) {
        temp_s0->destructor();
    }
    temp_s0->stat = 1;
    temp_s0->unk2 = D_800CD428_CE028;
    D_800CD428_CE028 = currPrc->dtor_idx;
    --D_800CD426_CE026;
}

void omPrcSetDestructor(s32 arg0, void *arg1) {
    unkProcessStruct *unk = &D_800CD42C_CE02C[HuPrcCurrentGet()->dtor_idx];
    unk->destructor = arg1;
}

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

void omOvlGotoEx(s32 arg0, s16 arg1, u16 arg2) {
    u8 var_a0_3;
    u8 var_v1_2;
    s32 var_v0_3;

    if ((D_800FA63C_FB23C != 0x73) && (D_800FA63C_FB23C != 0)) {
        if ((D_800FA63C_FB23C != 0x5F) && (D_800FA63C_FB23C != 0x6F) && (D_800FA63C_FB23C != 0x70)) {
            D_800CD408_CE008 = D_800FA63C_FB23C;
        }
        if ((D_800FA63C_FB23C != 0x73) && (D_800FA63C_FB23C != 0)) {
            D_800CD404_CE004 = D_800FA63E_FB23E;
        }
    }

    D_800CD41C_CE01C = 1;
    D_800FA63C_FB23C = arg0;
    D_800CD414_CE014 = arg1;
    D_800CD416_CE016 = arg2;
    D_800FCE84_FDA84 = 0;

    if (arg2 & 0x40 && D_800F92B2_F9EB2 != 2) {
        func_80079338_79F38(2);
    } else if (arg2 & 0x80 && (D_800F92B2_F9EB2 != 3)) {
        func_80079338_79F38(3);
    }

    if ((arg2 & 1) && (D_800FFDF2_1009F2 != 0x1000 || (D_800F9562_FA162 != 0x2004) || (D_80102702_103302 != 0x180))) {
        func_8007935C_79F5C(0x1000, 0x2004, 0x180);
    } else if ((arg2 & 2) && (D_800FFDF2_1009F2 != 0x800 || (D_800F9562_FA162 != 0x1000) || (D_80102702_103302 != 0x180))) {
        func_8007935C_79F5C(0x800, 0x1000, 0x180);
    } else if (arg2 & 4 && (D_800FFDF2_1009F2 != 0x1000 || (D_800F9562_FA162 != 0x2004) || (D_80102702_103302 != 0x180))) {
        func_8007935C_79F5C(0x1000, 0x2004, 0x180);
    }

    if (!(arg2 & 0x2000)) {
        if (arg2 & 2) {
            var_a0_3 = D_800CD3F0_CDFF0[GwSystem.current_board_index][0];
            var_v1_2 = D_800CD3F0_CDFF0[GwSystem.current_board_index][1];
            var_v0_3 = arg2 & 0x100;
        } else if (arg2 & 4) {
            var_a0_3 = 1;
            if ((arg0 == 0x5F) || (arg0 == 0x6F)) {
                var_v1_2 = 0x14;
                var_v0_3 = arg2 & 0x100;
            } else {
                var_a0_3 = D_800CD360_CDF60[GwSystem.chosenMinigameIndex - 1][0];
                var_v1_2 = D_800CD360_CDF60[GwSystem.chosenMinigameIndex - 1][1];
                var_v0_3 = arg2 & 0x100;
            }
        } else {
            var_a0_3 = 1;
            var_v1_2 = 0x14;
            var_v0_3 = arg2 & 0x100;
        }

        if (var_v0_3) {
            var_a0_3 = 1;
            var_v1_2 = 0x14;
        } else if (arg2 & 0x200) {
            var_a0_3 = 2;
            var_v1_2 = 0x14;
        } else if (arg2 & 0x400) {
            var_a0_3 = 3;
            var_v1_2 = 0x14;
        } else if (arg2 & 0x800) {
            var_a0_3 = 4;
            var_v1_2 = 0x14;
        } else if (arg2 & 0x1000) {
            var_a0_3 = 5;
            var_v1_2 = 0x14;
        }

        D_800CD434_CE034 = var_v1_2;
        D_800CD528_CE128 = var_a0_3 & 0xFF;
    }

    if (
    (arg0 == 0x5A) || 
    (arg0 == 0x5B) || 
    (arg0 == 0x5C) || 
    (arg0 == 0x5D) || 
    (arg0 == 0x62) || 
    (arg0 == 0x58))
    {
        D_800CD52C_CE12C = 1;
        return;
    }
    D_800CD52C_CE12C = 0;
}

void omOvlHisChg(s16 arg0, s32 overlay, s16 event, s16 stat) {
    s32 ovlhisIndex = omovlhisidx - arg0;
    omOvlHisData* history;

    if (ovlhisIndex >= 0) {
        history = &omovlhis[ovlhisIndex];
        history->overlayID = overlay;
        history->event = event;
        history->stat = stat;
    }
}

void omOvlKill(void) {
    D_800CD412_CE012 = 4;
    D_800E2130_E2D30 = D_800F93A0_F9FA0;
    func_80069698_6A298();
    func_8002864C_2924C();
    func_8002F1A4_2FDA4();
    omDestroyObjMan();
    func_8001A4C0_1B0C0();
    func_80023124_23D24();
    func_80029708_2A308(1);
}

void omMain(void) {
    omObjData *obj;
    omObjFunc func;
    s16 profile;
    s16 objIdx;
    s32 i;
    u32 size;

    if (D_800CD410_CE010 != 0) {
        D_800F8420_F9020 = 0xE;
        size = HuMemHeapAllocPermSizeGet();
        sprintf(D_80101080_101C80, "%8lX(%ld)", size, HuMemUsedMemoryBlockGetPerm());
        DrawDebugText(0x10, 0x18, D_80101080_101C80);
        size = HuMemHeapAllocTempSizeGet();
        sprintf(D_80101080_101C80, "%8lX(%ld)", size, HuMemUsedMemoryBlockGetTemp());
        DrawDebugText(0x10, 0x20, D_80101080_101C80);
        sprintf(D_80101080_101C80, "OVL:%d(%ld<%ld)", omovlhisidx, D_800FA63C_FB23C, (s32)(s16)D_800CD404_CE004);
        DrawDebugText(0x18, 0x28, D_80101080_101C80);
        sprintf(D_80101080_101C80, "OBJ:%d/%d", D_800F92E4_F9EE4, D_800F92B0_F9EB0);
        DrawDebugText(0x18, 0x30, D_80101080_101C80);
        sprintf(D_80101080_101C80, "PRC:%d/%d", D_800CD426_CE026, D_800CD424_CE024);
        DrawDebugText(0x18, 0x38, D_80101080_101C80);
        sprintf(D_80101080_101C80, "%02X", D_800CD526_CE126);
        DrawDebugText(0x70, 0x38, D_80101080_101C80);
        i = func_8000EA60_F660(6);
        sprintf(D_80101080_101C80, "C:%04X D:%02X", i, func_8000EA60_F660(5));
        DrawDebugText(0x28, 0x40, D_80101080_101C80);
        if (D_800CD436_CE036 == -1) {
            D_800CD436_CE036 = func_8007C7F4_7D3F4(0xE, 0x16, 0x82, 0x4A, 0xFF70);
        }
    }
    func_80079C60_7A860();
    func_80079920_7A520();
    if (D_800CD41C_CE01C != 0) {
        if (D_800CD526_CE126 & 8) {
            D_800CD433_CE033 = 1;
            if (!(D_800CD526_CE126 & 1) && D_800E2130_E2D30 != 0) {
                D_800E2130_E2D30--;
                if (D_800CD412_CE012 != 0) {
                    D_800CD412_CE012--;
                }
                return;
            }
        }
        if (D_800CD412_CE012 == 0) {
            if (D_800FD866_FE466 != 1) {
                if (D_800CD430_CE030 == 1) {
                    if (D_800FCE84_FDA84 == 4) {
                        func_80029558_2A158();
                    }
                    if (D_800FCE84_FDA84 != 0) {
                        D_800FCE84_FDA84--;
                        return;
                    }
                    D_800F92B2_F9EB2 = D_800FD7F5_FE3F5;
                    func_8001D114_1DD14(D_800CB040_CBC40, (u8)D_800FD7F5_FE3F5, 2);
                    func_800277B0_283B0(HuMemMemoryAllocPerm, HuMemMemoryFreePerm, D_800FFDF2_1009F2, D_800F9562_FA162, D_80102702_103302, D_800FD7F5_FE3F5);
                    func_8002FB6C_3076C();
                    func_800295D4_2A1D4(0x02000000, 0x3D0800);
                    func_80020070_20C70(1);
                }
                D_800CD430_CE030 = 0;
                if (D_800CD432_CE032 == 0) {
                    if (D_800CD4C8_CE0C8 != 0) {
                        if (--D_800CD4C8_CE0C8 == 0) {
                            D_800CD4C9_CE0C9 = 1;
                        }
                        return;
                    }
                    D_800E2138_E2D38 = 0;
                    if (func_80079D7C_7A97C() == 1) {
                        func_80079464_7A064();
                        func_80011128_11D28(0);
                        func_80011128_11D28(1);
                        func_80079868_7A468();
                        if (D_800CD4C9_CE0C9 == 0) {
                            D_800CD4C8_CE0C8 = 5;
                            return;
                        }
                        if (D_800CD4C9_CE0C9 != 1 || func_8000E930_F530() != 0) {
                            return;
                        }
                        D_800E2138_E2D38 = 1;
                        D_800CD432_CE032 = 1;
                        return;
                    }
                } else {
                    if (--D_800E2138_E2D38 != 0) {
                        return;
                    }
                    func_80079DB4_7A9B4();
                    D_800CD52A_CE12A = D_800CD528_CE128;
                    D_800CD52E_CE12E = D_800CD52C_CE12C;
                    D_800CD432_CE032 = 0;
                    D_800CD4C9_CE0C9 = 0;
                }
            }
            HuMemHeapInitTemp((void *)0x80128000, 0x18000);
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0) {
                    func_800884AC_890AC(i);
                }
            }
            D_80102708_103308 = 0;
            espInit();
            func_8002480C_2540C();
            D_800CD41C_CE01C = 0;
            OvlLoad(D_800FA63C_FB23C);
            func_800268D0_274D0();
            D_80101300_101F00 = 1.0f;
            D_8010105C_101C5C = 1.0f;
            func_80026D28_27928(3);
            func_80026DAC_279AC(0, 0x40, 0x40, 0x40);
            func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
            func_80026E00_27A00(1, 0.0f, 0.0f, 100.0f);
            func_80026DAC_279AC(2, 0, 0, 0);
            func_80026E00_27A00(2, 100.0f, 100.0f, 100.0f);
            func_80026DAC_279AC(3, 0, 0, 0);
            func_80026E00_27A00(3, 100.0f, 100.0f, 100.0f);
            func_80026D50_27950(0, 0, 0);
            func_80026D50_27950(1, 0, 0);
            func_80026D50_27950(2, 0, 0);
            func_80026D50_27950(3, 0, 0);
            func_8002CA48_2D648(0, 0, 0);
            func_80029708_2A308(1);
            func_8002CD6C_2D96C(1);
            func_80072FDC_73BDC();
            if (D_800CD41D_CE01D == 0) {
                func_80079868_7A468();
                if (D_800CD433_CE033 == 1) {
                    func_80079684_7A284(0x7F);
                }
                func_800798D4_7A4D4(0x40);
                func_800157BC_163BC(-1, D_800CD434_CE034);
            }
            if (D_800CD433_CE033 == 1) {
                func_80079518_7A118(0x7F);
            }
            D_800CD433_CE033 = 0;
            D_800FD866_FE466 = 0;
            func_80102800();
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0) {
                    D_8010163C_10223C[i] = 0;
                }
            }
            if (D_800CD41C_CE01C != 0) {
                omOvlKill();
                D_800CD412_CE012 = 0;
                return;
            }
        } else {
            D_800CD412_CE012--;
            return;
        }
    }
    profile = func_8007C058_7CC58(0, 0, 0xFF);
    D_800F8F28_F9B28 = 0;
    D_800FC998_FD598 = NULL;
    for (objIdx = D_800F8FD4_F9BD4; objIdx != -1; objIdx = obj->prev) {
        obj = &D_800CD420_CE020[objIdx];
        D_800FA5D0_FB1D0 = 0;
        D_800F8F28_F9B28++;
        D_800FC998_FD598 = obj;
        if (!(obj->stat & 3)) {
            D_800F8F5C_F9B5C = obj->func;
            func = obj->func;
            if (func != NULL && !(obj->stat & (0x40 | 0x10 | 0x08))) {
                func(obj);
            }
            if (D_800F8FD4_F9BD4 == -1) {
                break;
            }
            if (obj->stat != 1) {
                D_800FA5D0_FB1D0 = 1;
                if (obj->model != NULL && *obj->model != -1) {
                    func_80029714_2A314(*obj->model, obj->trans.x, obj->trans.y, obj->trans.z);
                    func_8002979C_2A39C(*obj->model, obj->rot.x, obj->rot.y, obj->rot.z);
                    func_800297E8_2A3E8(*obj->model, obj->scale.x, obj->scale.y, obj->scale.z);
                }
                D_800FA5D0_FB1D0 = 2;
            }
        }
    }
    D_800FA5D0_FB1D0 = 4;
    func_8007C094_7CC94(profile);
    D_800FA5D0_FB1D0 = 5;
    if (D_800CD41C_CE01C != 0) {
        D_800FA5D0_FB1D0 = 6;
        omOvlKill();
        D_800FA5D0_FB1D0 = 7;
    }
    D_800FA5D0_FB1D0 = 8;
}

void func_80077EF0_78AF0(void) {
    omObjData *temp_v0;

    temp_v0 = omAddObj(0x7FD9, 0, 0, -1, func_80078A08_79608);
    D_800FDD98_FE998 = temp_v0;
    omSetStatBit(temp_v0, 0xA0);
    temp_v0->work[0] = 0;
    temp_v0->work[1] = 0;
    temp_v0->work[2] = 0;
}

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D359C_D419C);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35A4_D41A4);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35AC_D41AC);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35B4_D41B4);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35BC_D41BC);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35C4_D41C4);

void func_80077F50_78B50(omObjData *obj) {
    u8 pad;
    s32 i;
    u8 close = 0;

    if (obj->work[0] & 1) {
        pad = obj->work[1];
        if (!(obj->work[0] & 4)) {
            sprintf(D_80101080_101C80, "- PAUSE -");
            D_800F8420_F9020 = 4;
            DrawDebugText(0x7D, 0x61, D_80101080_101C80);
            D_800F8420_F9020 = 0xC;
            DrawDebugText(0x7C, 0x60, D_80101080_101C80);
            for (i = 0; i < 6; i++) {
                sprintf(D_80101080_101C80, D_800CD4CC_CE0CC[i].name);
                if (i == obj->work[2]) {
                    D_800F8420_F9020 = D_800CD4CC_CE0CC[i].color;
                    DrawDebugText(D_800CD4CC_CE0CC[i].x + 1, D_800CD4CC_CE0CC[i].y + 1, D_80101080_101C80);
                    D_800F8420_F9020 = D_800CD4CC_CE0CC[i].selColor;
                    DrawDebugText(D_800CD4CC_CE0CC[i].x, D_800CD4CC_CE0CC[i].y, D_80101080_101C80);
                } else {
                    D_800F8420_F9020 = 0;
                    DrawDebugText(D_800CD4CC_CE0CC[i].x + 1, D_800CD4CC_CE0CC[i].y + 1, D_80101080_101C80);
                    D_800F8420_F9020 = D_800CD4CC_CE0CC[i].color;
                    DrawDebugText(D_800CD4CC_CE0CC[i].x, D_800CD4CC_CE0CC[i].y, D_80101080_101C80);
                }
            }
            sprintf(D_80101080_101C80, ">");
            D_800F8420_F9020 = 8;
            DrawDebugText(D_800CD4CC_CE0CC[obj->work[2]].x + 1, D_800CD4CC_CE0CC[obj->work[2]].y + 1, D_80101080_101C80);
            D_800F8420_F9020 = 0xF;
            DrawDebugText(D_800CD4CC_CE0CC[obj->work[2]].x, D_800CD4CC_CE0CC[obj->work[2]].y, D_80101080_101C80);
            if (D_800FA19C_FAD9C[pad] & 0x400) {
                func_8007959C_7A19C(1);
                do {
                    if (++obj->work[2] >= 6) {
                        obj->work[2] = 0;
                    }
                } while (D_800CD4CC_CE0CC[obj->work[2]].disabled == 1);
            } else if (D_800FA19C_FAD9C[pad] & 0x800) {
                func_8007959C_7A19C(1);
                do {
                    if ((s8)--obj->work[2] < 0) {
                        obj->work[2] = 5;
                    }
                } while (D_800CD4CC_CE0CC[obj->work[2]].disabled == 1);
            } else if (D_800FA19C_FAD9C[pad] & 8) {
                obj->work[0] ^= 8;
                if (obj->work[0] & 8) {
                    func_8007C94C_7D54C(1, 1, -1, 0x60, 0x80, 0xFF, 0, 0, 0x64);
                } else {
                    func_8007C990_7D590();
                    D_800FA62C_FB22C[0] = D_800FA62C_FB22C[1] = 0;
                    D_800FA62C_FB22C[2] = 0x90;
                }
            } else if (D_800FA19C_FAD9C[pad] & 4) {
                obj->work[0] ^= 0x20;
                if (obj->work[0] & 0x20) {
                    D_800FA62C_FB22C[1] = 0xFF;
                } else {
                    D_800FA62C_FB22C[1] = 0;
                }
            } else if (D_800FA19C_FAD9C[pad] & 2) {
                obj->work[0] ^= 0x10;
                if (obj->work[0] & 0x10) {
                    D_800FA62C_FB22C[0] = 0xFF;
                } else {
                    D_800FA62C_FB22C[0] = 0;
                }
            } else if (D_800FA19C_FAD9C[pad] & 1) {
                obj->work[0] ^= 0x40;
                if (obj->work[0] & 0x40) {
                    D_800FA62C_FB22C[2] = 0xFF;
                } else {
                    D_800FA62C_FB22C[2] = 0;
                }
            } else if (D_800FA19C_FAD9C[pad] & 0x8000) {
                D_800FA19C_FAD9C[pad] = 0;
                func_8007959C_7A19C(2);
                switch (obj->work[2]) {
                    case 0:
                        D_800FA19C_FAD9C[pad] |= 0x20;
                        break;
                    case 1:
                        D_801011FC_101DFC = 1;
                        D_800FA19C_FAD9C[pad] |= 0x20;
                        if (D_800FDD98_FE998->work[0] & 1) {
                            D_800FDD98_FE998->work[0] &= ~1;
                            func_8008CE5C_8DA5C();
                        }
                        break;
                    case 2:
                        func_8007C8E0_7D4E0();
                        D_800CD410_CE010 = 0;
                        D_800CD436_CE036 = -1;
                        func_8007C9A8_7D5A8();
                        obj->work[0] |= 4;
                        func_80075560_76160();
                        break;
                    case 3:
                        if ((D_800CD410_CE010 ^= 1) == 0) {
                            func_8007C898_7D498(D_800CD436_CE036);
                            D_800CD436_CE036 = -1;
                        }
                        break;
                    case 4:
                        if ((D_800CD520_CE120 ^= 1) == 0) {
                            func_80079464_7A064();
                        }
                        break;
                    case 5:
                        if ((D_800CD522_CE122 ^= 1) == 0) {
                            func_80079868_7A468();
                        }
                        break;
                }
            }
        }
        if (D_800FA19C_FAD9C[pad] & 0x20) {
            close = 1;
        }
        if (D_800CD41C_CE01C == 1) {
            close = 1;
        }
        if (close == 1) {
            obj->work[0] &= ~1;
            if (!(D_800FDD98_FE998->work[0] & 1)) {
                D_800FDC9C_FE89C = D_800CD402_CE002[0];
                for (i = 0; i < D_800F92B0_F9EB0; i++) {
                    if (!(D_800CD420_CE020[i].stat & 0x21)) {
                        omResetStatBit(&D_800CD420_CE020[i], 0x10);
                    }
                }
                for (i = 0; i < D_800CD424_CE024; i++) {
                    if (!(D_800CD42C_CE02C[i].stat & 0x21)) {
                        omPrcResetStatBit(D_800CD42C_CE02C[i].processInstance, 0x10);
                        if (!(D_800CD42C_CE02C[i].stat & 0x40)) {
                            D_800CD42C_CE02C[i].processInstance->stat &= ~1;
                        }
                    }
                }
                func_800116B4_122B4(D_800FA188_FAD88, 0);
                if (D_800CD435_CE035 == 1) {
                    func_800116B4_122B4(1, 0);
                    D_800CD435_CE035 = 0;
                }
                func_80079B88_7A788();
                if (D_800CD526_CE126 & 8) {
                    D_800CD526_CE126 &= ~8;
                }
                for (i = 0; i < 4; i++) {
                    if (HuGetPadInserted(i)) {
                        func_800884AC_890AC(i);
                    }
                }
            }
            if (!(obj->work[0] & 4)) {
                func_8007C898_7D498(D_800E213A_E2D3A);
                func_8007C898_7D498(D_800E213C_E2D3C);
            }
            obj->work[0] &= ~4;
            func_8007C9A8_7D5A8();
            func_80075638_76238();
        }
    } else if (func_8008F618_90218() != 1 && D_800CD41C_CE01C != 1) {
        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) && (D_800FA19C_FAD9C[i] & 0x20) && !((D_800F92D4_F9ED4[i] | D_800FA19C_FAD9C[i]) & 0x10)) {
                D_800CD402_CE002[0] = D_800FDC9C_FE89C;
                D_800FDC9C_FE89C = 1;
                obj->work[0] = 1;
                obj->work[1] = i;
                for (i = 0; i < D_800F92B0_F9EB0; i++) {
                    if (!(D_800CD420_CE020[i].stat & 0x21)) {
                        omSetStatBit(&D_800CD420_CE020[i], 0x10);
                    }
                }
                for (i = 0; i < D_800CD424_CE024; i++) {
                    if (!(D_800CD42C_CE02C[i].stat & 0x21)) {
                        omPrcSetStatBit(D_800CD42C_CE02C[i].processInstance, 0x10);
                        D_800CD42C_CE02C[i].processInstance->stat |= 1;
                    }
                }
                D_800E213A_E2D3A = func_8007C7F4_7D3F4(0x78, 0x60, 0xD0, 0xA8, 0x40FF);
                D_800E213C_E2D3C = func_8007C7F4_7D3F4(0x74, 0x5C, 0xCC, 0xA4, 0x90FF);
                func_8007C91C_7D51C(0, 0, 0x90);
                func_800115B4_121B4(D_800FA188_FAD88);
                if (func_80011018_11C18(1) == 4) {
                    func_800115B4_121B4(1);
                    D_800CD435_CE035 = 1;
                }
                func_80079A70_7A670(4);
                for (i = 0; i < 4; i++) {
                    if (HuGetPadInserted(i)) {
                        func_800884AC_890AC(i);
                    }
                }
                return;
            }
        }
    }
}

void func_80078A08_79608(omObjData *obj) {
    s32 i;
    s32 j;

    if (D_80102708_103308 != 0) {
        return;
    }
    if (obj->work[0] & 1) {
        if (D_800FDEAE_FEAAE == 0) {
            return;
        }
        if ((D_800FA19C_FAD9C[obj->work[1]] & 0x1000) || D_800CD41C_CE01C == 1 || D_800CD402_CE002[1] == 1) {
            D_800CD402_CE002[1] = 0;
            D_800FDC9C_FE89C = 0;
            obj->work[0] &= ~1;
            for (i = 0; i < D_800F92B0_F9EB0; i++) {
                if (!(D_800CD420_CE020[i].stat & 0x21)) {
                    omResetStatBit(&D_800CD420_CE020[i], 0x10);
                }
            }
            for (i = 0; i < D_800CD424_CE024; i++) {
                if (!(D_800CD42C_CE02C[i].stat & 0x21)) {
                    omPrcResetStatBit(D_800CD42C_CE02C[i].processInstance, 0x10);
                    if (!(D_800CD42C_CE02C[i].stat & 0x40)) {
                        D_800CD42C_CE02C[i].processInstance->stat &= ~1;
                    }
                }
            }
            if (_CheckFlag(0x15)) {
                espDispOn(D_800E2134_E2D34);
            }
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i)) {
                    func_800884AC_890AC(i);
                }
            }
            func_8008CE5C_8DA5C();
            func_80072E20_73A20();
            func_800116B4_122B4(D_800FA188_FAD88, 0);
            if (D_800CD435_CE035 == 1) {
                func_800116B4_122B4(1, 0);
                D_800CD435_CE035 = 0;
            }
            func_80079B88_7A788();
            if (D_800CD526_CE126 & 8) {
                D_800CD526_CE126 &= ~8;
            }
        }
        return;
    }
    if (func_8008F618_90218() == 1 || D_800CD41C_CE01C == 1 || !(D_800CD416_CE016 & 4)) {
        return;
    }
    for (j = 0; j < 4; j++) {
        if (!HuGetPadInserted(j)) {
            continue;
        }
        if (D_800FA19C_FAD9C[j] & 0x1000) {
            D_800FDEAE_FEAAE = 0;
            D_800CD402_CE002[1] = 0;
            D_800FDC9C_FE89C = 1;
            obj->work[0] = 1;
            obj->work[1] = j;
            for (i = 0; i < D_800F92B0_F9EB0; i++) {
                if (!(D_800CD420_CE020[i].stat & 0x21)) {
                    omSetStatBit(&D_800CD420_CE020[i], 0x10);
                }
            }
            for (i = 0; i < D_800CD424_CE024; i++) {
                if (!(D_800CD42C_CE02C[i].stat & 0x21)) {
                    omPrcSetStatBit(D_800CD42C_CE02C[i].processInstance, 0x10);
                    D_800CD42C_CE02C[i].processInstance->stat |= 1;
                }
            }
            func_80088640_89240();
            func_80072834_73434();
            if (_CheckFlag(0x15)) {
                espDispOff(D_800E2134_E2D34);
            }
            func_800115B4_121B4(D_800FA188_FAD88);
            if (func_80011018_11C18(1) == 4) {
                func_800115B4_121B4(1);
                D_800CD435_CE035 = 1;
            }
            func_80079A70_7A670(4);
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i)) {
                    func_800884AC_890AC(i);
                }
            }
            return;
        }
        if (_CheckFlag(0x15) && (D_800FA19C_FAD9C[j] & 0x10)) {
            D_801011FC_101DFC = 1;
            return;
        }
    }
}

s32 func_80078EA8_79AA8(void) {
    if (D_800FDD98_FE998 == NULL) {
        return 0;
    }
    return D_800FDD98_FE998->work[0] & 1;
}

s32 func_80078EC8_79AC8(void) {
    s32 i;

    if (func_8008F618_90218() == 1 || D_800CD41C_CE01C == 1) {
        return 0;
    }
    D_80102720_103320 = 1;
    for (i = 0; i < D_800F92B0_F9EB0; i++) {
        if (!(D_800CD420_CE020[i].stat & 0x81)) {
            omSetStatBit(&D_800CD420_CE020[i], 0x40);
        }
    }
    for (i = 0; i < D_800CD424_CE024; i++) {
        if (!(D_800CD42C_CE02C[i].stat & 0x81)) {
            omPrcSetStatBit(D_800CD42C_CE02C[i].processInstance, 0x40);
            D_800CD42C_CE02C[i].processInstance->stat |= 1;
        }
    }
    return 1;
}

void func_80078FF8_79BF8(void) {
    s32 i;

    D_80102720_103320 = 0;
    for (i = 0; i < D_800F92B0_F9EB0; i++) {
        if (!(D_800CD420_CE020[i].stat & 0x81)) {
            omResetStatBit(&D_800CD420_CE020[i], 0x40);
        }
    }
    for (i = 0; i < D_800CD424_CE024; i++) {
        if (!(D_800CD42C_CE02C[i].stat & 0x81)) {
            omPrcResetStatBit(D_800CD42C_CE02C[i].processInstance, 0x40);
            if (!(D_800CD42C_CE02C[i].stat & 0x10)) {
                D_800CD42C_CE02C[i].processInstance->stat &= ~1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        func_800884AC_890AC(i);
    }
}

void func_80079128_79D28(void) {
    func_800727F0_733F0();
    if (D_800CD416_CE016 & 0x10) {
        func_80077EF0_78AF0();
        if (D_800CD416_CE016 & 4) {
            D_80102708_103308 = 1;
        }
    }
    if (D_800CD416_CE016 & 0x20) {
        func_8007B9B8_7C5B8();
    }
    func_8007BA44_7C644();
    if (_CheckFlag(0x15) != 0) {
        D_800E2132_E2D32 = func_8001A2F8_1AEF8(0x900FB);
        D_800E2134_E2D34 = func_8001AAAC_1B6AC(D_800E2132_E2D32, 0, 1);
        func_8001A6BC_1B2BC(D_800E2134_E2D34, 0x100);
        func_8001A788_1B388(D_800E2134_E2D34, 1);
        switch ((u32)D_800FA63C_FB23C) {
            default:
                D_80101650_102250 = 216;
                break;
            case 0x1A:
                D_80101650_102250 = 196;
                break;
            case 0x11:
            case 0x18:
                D_80101650_102250 = 24;
                break;
        }
        espPosSet(D_800E2134_E2D34, 160, D_80101650_102250);
        D_800E2136_E2D36 = 0;
        omSetStatBit(omAddObj(10, 0, 0, -1, func_80079294_79E94), 0xA0);
    }
}

void func_80079294_79E94(omObjData *arg0) {
    D_800E2136_E2D36 += 10;
    if (D_800E2136_E2D36 > 180) {
        D_800E2136_E2D36 -= 180;
    }
    func_8001A6BC_1B2BC(D_800E2134_E2D34, func_800B83C0_B8FC0(D_800E2136_E2D36) * 255.0f);
    espPosSet(D_800E2134_E2D34, 160, D_80101650_102250);
}

void func_80079338_79F38(s32 arg0) {
    D_800CD430_CE030 = 1;
    D_800FCE84_FDA84 = 4;
    D_800FD7F5_FE3F5 = arg0;
}

void func_8007935C_79F5C(s16 arg0, s16 arg1, s16 arg2) {
    D_800FFDF2_1009F2 = arg0;
    D_800F9562_FA162 = arg1;
    D_80102702_103302 = arg2;
    D_800CD430_CE030 = 1;
    D_800FCE84_FDA84 = 4;
}
