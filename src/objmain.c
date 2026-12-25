#include "common.h"

INCLUDE_ASM("asm/nonmatchings/objmain", omInitObjMan);

INCLUDE_ASM("asm/nonmatchings/objmain", omDestroyObjMan);

INCLUDE_ASM("asm/nonmatchings/objmain", omAddObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetObjPrio);

INCLUDE_ASM("asm/nonmatchings/objmain", omInsertObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omDelObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetStat);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omResetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcSetStat);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcSetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcResetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetTra);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetRot);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetSca);

INCLUDE_ASM("asm/nonmatchings/objmain", omMakeGroup);

INCLUDE_ASM("asm/nonmatchings/objmain", omAddMember);

INCLUDE_ASM("asm/nonmatchings/objmain", omDelMember);

INCLUDE_ASM("asm/nonmatchings/objmain", omGetGroupMemberList);

INCLUDE_ASM("asm/nonmatchings/objmain", omGetGroupMember);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetGroupFlagBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetMemberFlagBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetObjFlagBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omAddPrcObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omAddChildPrcObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omDelPrcObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omDestroyPrcObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcSetDestructor);

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlCallEx);

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlReturnEx);

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlGotoEx);

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlHisChg);

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlKill);

INCLUDE_ASM("asm/nonmatchings/objmain", omMain);

INCLUDE_ASM("asm/nonmatchings/objmain", omSysPauseCreate);

INCLUDE_RODATA("asm/nonmatchings/objmain", omDbgMenuStrSeStop);

INCLUDE_RODATA("asm/nonmatchings/objmain", omDbgMenuStrMusStop);

INCLUDE_RODATA("asm/nonmatchings/objmain", omDbgMenuStrInfo);

INCLUDE_RODATA("asm/nonmatchings/objmain", omDbgMenuStrLight);

INCLUDE_RODATA("asm/nonmatchings/objmain", omDbgMenuStrReset);

INCLUDE_RODATA("asm/nonmatchings/objmain", omDbgMenuStrCancel);

INCLUDE_ASM("asm/nonmatchings/objmain", omDebugPauseProc);

INCLUDE_ASM("asm/nonmatchings/objmain", omSysPauseProc);

INCLUDE_ASM("asm/nonmatchings/objmain", omPauseChk);

INCLUDE_ASM("asm/nonmatchings/objmain", omAllPause);

INCLUDE_ASM("asm/nonmatchings/objmain", omAllResume);

INCLUDE_ASM("asm/nonmatchings/objmain", omSysObjInit);

INCLUDE_ASM("asm/nonmatchings/objmain", omPracticeMarkProc);

INCLUDE_ASM("asm/nonmatchings/objmain", omVideoModeRequest);

INCLUDE_ASM("asm/nonmatchings/objmain", omBufferSizeRequest);
