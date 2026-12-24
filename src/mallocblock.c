#include "common.h"

INCLUDE_ASM("asm/nonmatchings/mallocblock", HuMemHeapInitPerm);

INCLUDE_ASM("asm/nonmatchings/mallocblock", HuMemMemoryAllocPerm);

INCLUDE_ASM("asm/nonmatchings/mallocblock", HuMemMemoryFreePerm);

INCLUDE_ASM("asm/nonmatchings/mallocblock", HuMemMemoryReallocPerm);

INCLUDE_ASM("asm/nonmatchings/mallocblock", HuMemHeapAllocPermSizeGet);

INCLUDE_ASM("asm/nonmatchings/mallocblock", HuMemUsedMemoryBlockGetPerm);
