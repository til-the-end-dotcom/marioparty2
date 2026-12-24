#ifndef __MALLOC_H
#define __MALLOC_H

#include "common_structs.h"

// src/mallocblock.c
HeapNode *HuMemHeapInitPerm(void *ptr, u32 size);
void *HuMemMemoryAllocPerm(u32 size);
void HuMemMemoryFreePerm(void *ptr);
void *HuMemMemoryReallocPerm(void *mem, u32 new_size);
u32 HuMemHeapAllocPermSizeGet(void);
u32 HuMemUsedMemoryBlockGetPerm(void);

// src/malloctemp.c
HeapNode *HuMemHeapInitTemp(void *ptr, u32 size);
void *HuMemMemoryAllocTemp(u32 size);
void HuMemMemoryFreeTemp(void *ptr);
void *HuMemMemoryReallocTemp(void *mem, u32 new_size);
u32 HuMemHeapAllocTempSizeGet(void);
u32 HuMemUsedMemoryBlockGetTemp(void);

#endif
