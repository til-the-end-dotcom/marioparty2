#ifndef _ENGINE_SCHED_H
#define _ENGINE_SCHED_H

#include "ultra64.h"

// Events of the scheduler: bits of SchedClient.mask, and the message that the client gets.
#define SCHED_EVENT_RETRACE 1
#define SCHED_EVENT_RESET 2 // the reset button was pressed

// Message of the graphics task when a frame is drawn, to the queue of the game thread.
#define GFX_MESG_FRAME_DONE 777

/// A message queue that the scheduler notifies about the events in `mask`.
typedef struct SchedClient {
    /* 0x00 */ struct SchedClient *next;
    /* 0x04 */ OSMesgQueue *mq;
    /* 0x08 */ s32 mask;
} SchedClient;

/// A task for the audio or graphics microcode. The scheduler sends `msg` to `msgQ` when it is done.
typedef struct ScTask {
    /* 0x00 */ OSTask list;
    /* 0x40 */ OSMesgQueue *msgQ;
    /* 0x44 */ OSMesg msg;
} ScTask;

#endif
