#ifndef _ENGINE_SCHED_H
#define _ENGINE_SCHED_H

#include "ultra64.h"

/// A message queue that the scheduler notifies about the events in `mask`.
typedef struct SchedClient {
    /* 0x00 */ struct SchedClient *next;
    /* 0x04 */ OSMesgQueue *mq;
    /* 0x08 */ s32 mask;
} SchedClient;

void func_8007E4D4_7F0D4(SchedClient *client, OSMesgQueue *mq, s32 mask);
void func_8007E560_7F160(SchedClient *client);

#endif
