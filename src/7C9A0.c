#include "common.h"

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfInit);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfRecordAwaitRsp);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfRecordSample);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfSampleEnd);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfGfxSampleStart);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfGfxSampleEnd);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfIntSampleStart);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfIntSampleEnd);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfGfxReset);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfGfxCopy);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfIntReset);

void HuProfStub(void) {
}

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfBarsDraw);

INCLUDE_ASM("asm/nonmatchings/7C9A0", HuProfDraw);
