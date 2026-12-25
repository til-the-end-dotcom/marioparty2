#ifndef __MALLOCBLOCK_H
#define __MALLOCBLOCK_H

#include "ultra64.h"

typedef enum
{
    TAG_DELAYED_FREE = -1,
} EHuMemTag;

typedef struct HuMallocHeader
{
    void* data;                    // 0000
    u8 framesLeft;                  // 0004
    s16 tag;                        // 0006
    s32 size;                       // 0008
    s32 creationFrame;              // 000C
    struct HuMallocHeader* prev;   // 0010
    struct HuMallocHeader* next;   // 0014
} HuMallocHeader;

typedef HuMallocHeader *(*HuAllocFunc)(u32 size);
typedef void (*HuFreeFunc)(void* ptr);

extern s16 gHuMemIsDirty;
extern s16 HuMemDebugCnt;

extern s16 HuMemDelayedFreeNum;
extern void* HuMemDebugTbl[];

extern HuMallocHeader* gLastMallocBlock;
extern HuFreeFunc gFreeFunc;
extern HuMallocHeader* gLastFreedBlock;
extern u8 Hu3DBufNum; // Shared code that has no names yet.

extern void* HuMemDebugPrevTbl[];
extern HuAllocFunc gMallocFunc;
extern HuMallocHeader* gFirstMallocBlock;

#endif
