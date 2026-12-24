#include "common.h"

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudMgrInit);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudMgrStart);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudMgrStop);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudThreadProc);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudFrameBuild);

void HuAudFrameDone(void) {
}

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudDmaCallback);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudDmaNew);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudDmaClean);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudSchedClientSet);

INCLUDE_ASM("asm/nonmatchings/169B0", HuAudTaskBuild);

INCLUDE_ASM("asm/nonmatchings/169B0", _InitController);

INCLUDE_ASM("asm/nonmatchings/169B0", InitController);

INCLUDE_ASM("asm/nonmatchings/169B0", _ReadController);

INCLUDE_ASM("asm/nonmatchings/169B0", ReadController);

INCLUDE_ASM("asm/nonmatchings/169B0", SetStickValueLimit);

INCLUDE_ASM("asm/nonmatchings/169B0", UpdateController);

INCLUDE_ASM("asm/nonmatchings/169B0", FlushController);

INCLUDE_ASM("asm/nonmatchings/169B0", _AutoReadController);

INCLUDE_ASM("asm/nonmatchings/169B0", SetAutoReadController);

INCLUDE_ASM("asm/nonmatchings/169B0", ResetAutoReadController);

INCLUDE_ASM("asm/nonmatchings/169B0", HuGetPadInserted);
