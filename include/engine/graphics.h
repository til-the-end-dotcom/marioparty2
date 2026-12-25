#ifndef __GRAPHICS_H
#define __GRAPHICS_H

#include "ultra64.h"
#include "engine/sched.h"

/// A display list that waits for the graphics thread.
typedef struct GraphicsMessage {
    /* 0x00 */ void *dispList;
    /* 0x04 */ u16 ucode;
    /* 0x08 */ s32 flags; // bit 0: the last task of the frame
    /* 0x0C */ OSMesgQueue *doneQueue; // gets doneMsg when the task is done
    /* 0x10 */ s32 doneMsg;
} GraphicsMessage;

#endif
