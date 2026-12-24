#ifndef _SIMAN_H
#define _SIMAN_H

#include "ultra64.h"
#include "engine/sched.h"
struct CoasterWork;

#define HOS_PRIORITY_SIMGR 0x5A

// Lists of functions that the SI thread calls (functionListEntry.type).
#define SI_CLIENT_RETRACE 0 // after every retrace
#define SI_CLIENT_RESET 1 // when the reset button is pressed

// How RequestSIFunction waits for its function.
#define SI_WAIT_NONE 0
#define SI_WAIT_BLOCK 1 // the whole thread waits
#define SI_WAIT_SLEEP 2 // the process sleeps

typedef s32 (*HuSiFuncVoid)(void);
typedef s32 (*HuSiFunc)(void *);

typedef struct functionListEntryt {
    struct functionListEntryt *child;
    HuSiFuncVoid func;
    s16 type;
} functionListEntry;

typedef struct {
    HuSiFunc func;
    void *arg;
    s32 ret;
    OSMesgQueue *recvQueue;
} HuSiMessage;

extern OSThread HuSiThread;

extern functionListEntry *siClientList; // called after every retrace
extern functionListEntry *siClientListHead; // called when the reset button is pressed

extern OSMesgQueue siEventMesgQ;
extern OSMesgQueue HuSiMesgQ;

// src/7E850.c
void SLInitData(void);
s32 SLInit(void);
void SLSaveSettings(void);
void SLSaveCommon(void);
void SLSaveCoaster(void);
void SLSaveCoasterBackup(void);
void SLReadCoaster(struct CoasterWork *data);
void SLReadCoasterBackup(void *data);
void SLLoadCoaster(void);
void SLLoadCoasterBackup(); // one caller passes a different number of arguments
void SLSaveCommonAll(void);
void SLSaveAll(void);
void InitSchedulerEvent(void);
void InitScheduler(u8 mode, u8 retrace);
void AddSchedulerClient(SchedClient *c, OSMesgQueue *mq, s32 mask);
void RemoveSchedulerClient(SchedClient *c);
void InitSI(void);
functionListEntry **GetSIClientListTable(functionListEntry *entry);
s32 _AddSIClient(functionListEntry *node);
void AddSIClient(functionListEntry *entry, s16 type, void *func);
s32 _RemoveSIClient(functionListEntry *entry);
void RemoveSIClient(void *entry);
void CallSIClient(s16 type);
void SIProc(void *unused);
s32 RequestSIFunction(HuSiMessage *msg, void *func, void *arg, s32 type);

extern u32 _osPreNMI; // the reset button was pressed
extern OSMesgQueue nnAudioTaskMesgQ;
extern OSMesgQueue HuSchedTaskMesgQ; // the scheduler's task queue

#endif
