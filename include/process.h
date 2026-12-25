#ifndef __PROCESS_H
#define __PROCESS_H

#include "ultra64.h"
#include "PR/os.h"

typedef struct jump_buf
{
    void *sp;
    void *func;
    u32 regs[21];
} jmp_buf;

typedef void (*process_func)();

// Process.stat
#define PRC_STAT_PAUSE 0x1 // does not run

// The names of the links are those of Mario Party 3. The comments say what they are.
typedef struct Process {
/* 0x00 */ struct Process *next; // next process of the run list
/* 0x04 */ struct Process *youngest_child; // process before this one in the run list
/* 0x08 */ struct Process *oldest_child; // the child that was added last
/* 0x0C */ struct Process *relative; // parent
/* 0x10 */ struct Process *parent_oldest_child; // child of the same parent that was added before this one
/* 0x14 */ struct Process *new_process; // child of the same parent that was added after this one
/* 0x18 */ void *heap;
/* 0x1C */ u16 exec_mode;
/* 0x1E */ u16 stat;
/* 0x20 */ u16 priority;
/* 0x22 */ s16 dtor_idx;
/* 0x24 */ s32 sleep_time;
/* 0x28 */ void *base_sp;
/* 0x2C */ jmp_buf prc_jump;
/* 0x88 */ process_func destructor;
/* 0x8C */ void *user_data;
} Process; //sizeof 0x90

void HuPrcSetStat(Process *process, u16 value);
void HuPrcResetStat(Process *process, u16 value);
void HuPrcAllPause(s32 flag);
void HuPrcAllUPause(s32 flag);
s32 setjmp(jmp_buf* jump_buf);
s32 longjmp(jmp_buf* jump_buf, s32 val);

// src/game/process.c
void HuPrcInit(void);
Process *HuPrcCreate(void (*func)(void), u16 priority, u32 stack_size, s32 extra_size);
void HuPrcChildLink(Process *process, Process *child);
void HuPrcChildUnlink(Process *process);
Process *HuPrcChildCreate(void (*func)(void), u16 prio, u32 stack_size, s32 extra_data_size, Process *parent);
void HuPrcChildWatch(void);
Process *HuPrcCurrentGet(void);
s32 HuPrcKill(Process *process);
void HuPrcChildKill(Process *process);
void HuPrcEnd(void);
void HuPrcSleep(s32 time);
void HuPrcVSleep();
void HuPrcWakeup(Process *process);
void HuPrcDestructorSet2(Process *process, process_func destructor);
void HuPrcDestructorSet(process_func destructor);
void HuPrcCall(s32 time);
void *HuPrcMemAlloc(s32 size);
void HuPrcMemFree(void *ptr);

#endif
