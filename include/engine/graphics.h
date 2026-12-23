#ifndef __GRAPHICS_H
#define __GRAPHICS_H

#include "ultra64.h"

typedef struct {
    s32 unk00;
    u16 unk04;
    s32 unk08;
    OSMesgQueue *unk0C;
    s32 unk10; // OSMesg to send to unk0C
} graphicsMessage; // OSMesg

typedef struct combinedStruct {
    OSTask task;
    OSMesgQueue mesgQueue;
} swapChainTaskQueue;

 // Init graphics frame buffer pool
void func_8001D13C_1DD3C(u64**); // Set gThreadStacks
 // Set graphics state
 // Set unk swap chain state
void func_8001CCDC_1D8DC(void*); // Swap Chain Loop

/* TODO: Where is the libultra header for this? */
extern void		*osViGetCurrentFramebuffer(void);
extern void		*func_800A6A70_A7670(void);
extern void		osViSwapBuffer(void *);
extern void		osViBlack(u8);
extern void		osViSetYScale(f32);

// TODO: Move to respective header files
typedef struct {
    s32 unk00;
    OSMesgQueue *unk04;
    s32 unk08;
} unkSchedStruct;

typedef struct {
    u8 unk00[0x20];
} unkGraphicsMessage2; // OSMesg

void func_8007E4D4_7F0D4(unkSchedStruct*, OSMesgQueue*, s32);

#endif
