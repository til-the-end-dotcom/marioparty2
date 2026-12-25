/*
 * Processes: functions with a stack of their own that take turns within one thread. A process gives up
 * control with HuPrcVSleep and continues at that point in the next frame.
 *
 * Mario Party 3: src/process.c.
 */
#include "process.h"
#include "game/malloc.h"
#include "game/board.h"

#define EXEC_PROCESS_DEFAULT 0
#define EXEC_PROCESS_SLEEPING 1
#define EXEC_PROCESS_WATCH 2
#define EXEC_PROCESS_DEAD 3

extern s16 processcnt;
extern Process* processtop;
extern Process* processcur;
extern jmp_buf process_jmp_buf;

// Empty the process list. Mario Party 3: HuPrcSysInit
void HuPrcInit(void) {
    processcnt = 0;
    processtop = NULL;
}

// Insert into the run list after the processes of the same or higher priority. Mario Party 3: LinkProcess
void HuLinkProcess(Process** root, Process* process) {
    Process* src_process = *root;

    if (src_process != NULL && (src_process->priority >= process->priority)) {
        while (src_process->next != NULL) {
            if (src_process->next->priority < process->priority) {
                break;
            }
            src_process = src_process->next;
        }

        process->next = src_process->next;
        process->youngest_child = src_process;
        src_process->next = process;
        if (process->next) {
            process->next->youngest_child = process;
        }
    } else {
        process->next = (*root);
        process->youngest_child = NULL;
        *root = process;
        if (src_process != NULL) {
            src_process->youngest_child = process;
        }
    }
}

// Take out of the run list. Mario Party 3: UnlinkProcess
void HuUnlinkPrc(Process **root, Process *process) {
    if (process->next) {
        process->next->youngest_child = process->youngest_child;
    }

    if (process->youngest_child) {
        process->youngest_child->next = process->next;
    }

    else {
        *root = process->next;
    }
}

// Make a process that starts at func. Its heap holds the struct, stack and extra data.
Process* HuPrcCreate(void (*func)(void), u16 priority, u32 stack_size, s32 extra_size) {
    HeapNode* process_heap;
    Process* process;
    s32 alloc_size;

    if (stack_size == 0) {
        stack_size = 2048;
    }

    alloc_size = HuMemMemoryAllocSizeGet(sizeof(Process))
        + HuMemMemoryAllocSizeGet(stack_size)
        + HuMemMemoryAllocSizeGet(extra_size);

    process_heap = (HeapNode*)HuMemMemoryAllocPerm(alloc_size);

    if (process_heap == NULL) {
        return NULL;
    }

    HuMemHeapInit(process_heap, alloc_size);

    process = (Process*)HuMemMemoryAlloc(process_heap, sizeof(Process));
    process->heap = process_heap;
    process->exec_mode = EXEC_PROCESS_DEFAULT;
    process->stat = 0;
    process->priority = priority;
    process->sleep_time = 0;
    process->base_sp = HuMemMemoryAlloc(process_heap, stack_size) + stack_size - 8;
    process->prc_jump.func = func;
    process->prc_jump.sp = process->base_sp;
    process->destructor = NULL;
    process->user_data = NULL;
    process->dtor_idx = 0;
    HuLinkProcess(&processtop, process);
    process->oldest_child = NULL;
    process->relative = NULL;
    processcnt++;
    return process;
}

// Make child a child of process.
void HuPrcChildLink(Process* process, Process* child) {
    HuPrcChildUnlink(child);

    if (process->oldest_child) {
        process->oldest_child->new_process = child;
    }

    child->parent_oldest_child = process->oldest_child;
    child->new_process = NULL;
    process->oldest_child = child;
    child->relative = process;
}

// Detach a process from its parent.
void HuPrcChildUnlink(Process* process) {
    if (process->relative) {
        if (process->parent_oldest_child) {
            process->parent_oldest_child->new_process = process->new_process;
        }

        if (process->new_process) {
            process->new_process->parent_oldest_child = process->parent_oldest_child;
        } else {
            process->relative->oldest_child = process->parent_oldest_child;
        }

        process->relative = NULL;
    }
}

// Make a process and attach it to a parent. Mario Party 3: HuPrcCreateChild
Process* HuPrcChildCreate(void (*func)(void), u16 prio, u32 stack_size, s32 extra_data_size, Process* parent) {
    Process* child = HuPrcCreate(func, prio, stack_size, extra_data_size);
    HuPrcChildLink(parent, child);
    return child;
}

// Sleep until the current process has no children. Mario Party 3: HuPrcChildWait
void HuPrcChildWatch(void) {
    Process* process = HuPrcCurrentGet();
    if (process->oldest_child) {
        process->exec_mode = EXEC_PROCESS_WATCH;
        
        if (!setjmp(&process->prc_jump)) {
            longjmp(&process_jmp_buf, 1);
        }
    }
}

// The running process.
Process* HuPrcCurrentGet(void) {
    return processcur;
}

// Steps through the child list to its end, so it always returns NULL. Mario Party 3: HuPrcChildGet
Process* GetChildProcess(Process* process) {
    Process* curr_child = process->oldest_child;

    while(curr_child) {
        curr_child = curr_child->parent_oldest_child;
    }

    return curr_child;
}

// Mark for death: it exits when next run. Returns -1 if already marked. Mario Party 3: HuPrcStatKill
s32 SetKillStatusProcess(Process* process) {
    if (process->exec_mode != EXEC_PROCESS_DEAD) {
        HuPrcWakeup(process);
        process->exec_mode = EXEC_PROCESS_DEAD;
        return 0;
    } else {
        return -1;
    }
}

// Kill a process and its descendants.
s32 HuPrcKill(Process* process) {
    HuPrcChildKill(process);
    HuPrcChildUnlink(process);
    return SetKillStatusProcess(process);
}

// Kill all descendants.
void HuPrcChildKill(Process* process) {
    Process* curr_child = process->oldest_child;

    while (curr_child != NULL) {
        if (curr_child->oldest_child != NULL) {
            HuPrcChildKill(curr_child);
        }

        SetKillStatusProcess(curr_child);

        curr_child = curr_child->parent_oldest_child;
    }

    process->oldest_child = NULL;
}

// Run the destructor and leave the run list. HuPrcCall then frees the process.
void HuPrcTerminate(Process* process) {
    if (process->destructor) {
        process->destructor();
    }

    HuUnlinkPrc(&processtop, process);
    processcnt--;
    longjmp(&process_jmp_buf, 2);
}

// End the current process and its descendants. Mario Party 3: HuPrcExit
void HuPrcEnd(void) {
    Process* process = HuPrcCurrentGet();
    HuPrcChildKill(process);
    HuPrcChildUnlink(process);
    HuPrcTerminate(process);
}

// Give up the CPU, for at least this many frames if time is not 0.
void HuPrcSleep(s32 time) {
    Process* process = HuPrcCurrentGet();
    if (time != 0 && process->exec_mode != EXEC_PROCESS_DEAD) {
        process->exec_mode = EXEC_PROCESS_SLEEPING;
        process->sleep_time = time;
    }

    if (!setjmp(&process->prc_jump)) {
        longjmp(&process_jmp_buf, 1);
    }
}

// Wait for the next frame.
void HuPrcVSleep(void) {
    HuPrcSleep(0);
}

// Clear the remaining sleep time. Mario Party 3: HuPrcAwake
void HuPrcWakeup(Process* process) {
    process->sleep_time = 0;
}

// Set the function to run when the process ends. Mario Party 3: HuPrcDtor
void HuPrcDestructorSet2(Process* process, process_func destructor) {
    process->destructor = destructor;
}

// Set the destructor of the current process. Mario Party 3: HuPrcCurrentDtor
void HuPrcDestructorSet(process_func destructor) {
    Process* process = HuPrcCurrentGet();
    HuPrcDestructorSet2(process, destructor);
}

// Run every process once. time is the number of frames that passed. Paused processes are skipped unless they are dying.
void HuPrcCall(s32 time) {
    Process* cur_proc_local;
    s32 ret;

    processcur = processtop;
    ret = setjmp(&process_jmp_buf);
    while (1) {
        switch (ret) {
            case 2:
                HuMemMemoryFreePerm(processcur->heap);
                processcur = processcur->next;
                break;
            case 1:
                processcur = processcur->next;
                break;
        }

        cur_proc_local = processcur;

        if (cur_proc_local == NULL) {
            break;
        }
         
        if ((cur_proc_local->stat & PRC_STAT_PAUSE)) {
            if (cur_proc_local->exec_mode != EXEC_PROCESS_DEAD) {
                ret = 1;
                continue;
            }
        }

        switch (cur_proc_local->exec_mode) {
            case EXEC_PROCESS_SLEEPING:
                if (cur_proc_local->sleep_time > 0 && (cur_proc_local->sleep_time -= time) <= 0) {
                    cur_proc_local->sleep_time = 0;
                    cur_proc_local->exec_mode = EXEC_PROCESS_DEFAULT;
                }

                ret = 1;
                break;

            case EXEC_PROCESS_WATCH:
                if (cur_proc_local->oldest_child != NULL) {
                    ret = 1;
                } else {
                    cur_proc_local->exec_mode = EXEC_PROCESS_DEFAULT;
                    ret = 0;
                }

                break;

            case EXEC_PROCESS_DEAD:
                cur_proc_local->prc_jump.func = HuPrcEnd;

            case EXEC_PROCESS_DEFAULT:
                longjmp(&cur_proc_local->prc_jump, 1);
                break;
        }
    }
}

// Allocate from the current process's heap. Mario Party 3: HuPrcAllocMem
void* HuPrcMemAlloc(s32 size) {
    Process* process = HuPrcCurrentGet();
    return (void*)HuMemMemoryAlloc((HeapNode*)process->heap, size);
}

// Free memory from a process heap. Mario Party 3: HuPrcFreeMem
void HuPrcMemFree(void* ptr) {
    HuMemMemoryFree(ptr);
}
