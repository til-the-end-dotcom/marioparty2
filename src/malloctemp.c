#include "common.h"

INCLUDE_ASM("asm/nonmatchings/malloctemp", HuMemHeapInitTemp);

INCLUDE_ASM("asm/nonmatchings/malloctemp", HuMemMemoryAllocTemp);

INCLUDE_ASM("asm/nonmatchings/malloctemp", HuMemMemoryFreeTemp);

INCLUDE_ASM("asm/nonmatchings/malloctemp", HuMemMemoryReallocTemp);

INCLUDE_ASM("asm/nonmatchings/malloctemp", HuMemHeapAllocTempSizeGet);

INCLUDE_ASM("asm/nonmatchings/malloctemp", HuMemUsedMemoryBlockGetTemp);
