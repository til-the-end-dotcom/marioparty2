#include "common.h"

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcInit);

INCLUDE_ASM("asm/nonmatchings/game/process", HuLinkProcess);

INCLUDE_ASM("asm/nonmatchings/game/process", HuUnlinkPrc);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcCreate);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcChildLink);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcChildUnlink);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcChildCreate);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcChildWatch);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcCurrentGet);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcChildProcCntGet);

INCLUDE_ASM("asm/nonmatchings/game/process", SetKillStatusProcess);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcKill);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcChildKill);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcTerminate);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcEnd);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcSleep);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcVSleep);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcWakeup);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcDestructorSet2);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcDestructorSet);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcCall);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcMemAlloc);

INCLUDE_ASM("asm/nonmatchings/game/process", HuPrcMemFree);
