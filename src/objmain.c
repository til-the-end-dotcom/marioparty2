#include "common.h"

void func_80079338_79F38(s32);
void func_8007935C_79F5C(s16 arg0, s16 arg1, s16 arg2);
void func_8001A4C0_1B0C0(void);
void func_80023124_23D24(void);
void func_8002864C_2924C(void);
void func_80029708_2A308(s32);
void func_8002F1A4_2FDA4(void);
void func_80069698_6A298(void);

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

extern unkProcessStruct *D_800CD42C_CE02C;
extern omObjGroup D_800F9400_FA000[];
extern s16 D_800CD424_CE024;
extern s16 D_800CD426_CE026;
extern s16 D_800CD428_CE028;
extern s8 D_800FD7F5_FE3F5;

void func_80076CA0_778A0(u16 group, omObjData *obj);
void func_80076D10_77910(omObjData *obj);
void omDestroyPrcObj(void);

INCLUDE_ASM("asm/nonmatchings/objmain", omInitObjMan);

INCLUDE_ASM("asm/nonmatchings/objmain", omDestroyObjMan);

INCLUDE_ASM("asm/nonmatchings/objmain", omAddObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetObjPrio);

INCLUDE_ASM("asm/nonmatchings/objmain", omInsertObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omDelObj);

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

INCLUDE_ASM("asm/nonmatchings/objmain", omMain);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80077EF0_78AF0);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D359C_D419C);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35A4_D41A4);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35AC_D41AC);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35B4_D41B4);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35BC_D41BC);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800D35C4_D41C4);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80077F50_78B50);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80078A08_79608);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80078EA8_79AA8);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80078EC8_79AC8);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80078FF8_79BF8);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80079128_79D28);

INCLUDE_ASM("asm/nonmatchings/objmain", func_80079294_79E94);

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
