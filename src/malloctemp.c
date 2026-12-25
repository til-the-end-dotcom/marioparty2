/*
 * The temporary heap, for memory that is only needed for a short time.
 *
 * Mario Party 3: src/malloctemp.c.
 */
#include "common.h"
#include "game/board.h"

/*
* Temporary heap. Reset occasionally during gameplay.
*/
extern HeapNode* temp_heap_addr;

/*
* Creates the temporary heap.
*/
HeapNode* HuMemHeapInitTemp(void *ptr, u32 size)
{
    temp_heap_addr = (HeapNode *)HuMemHeapInit(ptr, size);
}

/*
* Allocates memory in the temporary heap.
*/
void* HuMemMemoryAllocTemp(u32 size)
{
    HuMemMemoryAlloc(temp_heap_addr, size);
}

/*
* Frees a memory pointer in the temporary heap.
*/
void HuMemMemoryFreeTemp(void *ptr)
{
    HuMemMemoryFree(ptr);
}

/*
* Resizes a previously allocated temporary heap buffer.
*/
void* HuMemMemoryReallocTemp(void *mem, u32 new_size)
{
    return (void *)HuMemMemoryRealloc(temp_heap_addr, mem, new_size);
}

/*
* Returns the total size of allocated buffers in the temporary heap.
*/
u32 HuMemHeapAllocTempSizeGet(void)
{
    return HuMemUsedMemorySizeGet(temp_heap_addr);
}

// Returns the number of blocks in use in the temporary heap.
u32 HuMemUsedMemoryBlockGetTemp(void)
{
    return HuMemUsedMemoryBlockGet(temp_heap_addr);
}
