#include "common.h"

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_OvlCall);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_OvlCallInit);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_OvlCallExec);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_OvlEnd);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_WorldStart);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_SaveLoad);

void coaster_Dummy(void) {
}

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_ObjectSetup);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_Exit);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_StateInit);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_CameraFocusModeSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_CameraFocusModeGet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_CameraFocusPosSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_CameraFocusProc);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_ExitProc);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_MapMain);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_PauseProc);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_MapStart);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_ExitOvlDataSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_ExitWorldSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_ExitEndSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_CarAngleModeSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_ExitMapSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_PosSave);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_PosLoad);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_WorkBackup);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_WorkRestore);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_FlagCheck);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_FlagSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_FlagClear);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_BackupFlagCheck);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_BackupFlagSet);

INCLUDE_ASM("asm/nonmatchings/74AA0", coaster_BackupFlagClear);

INCLUDE_ASM("asm/nonmatchings/74AA0", LightDebugOpen);

INCLUDE_ASM("asm/nonmatchings/74AA0", LightDebugClose);

INCLUDE_RODATA("asm/nonmatchings/74AA0", dbgLightStatStrCamera);

INCLUDE_RODATA("asm/nonmatchings/74AA0", dbgLightStatStrStatus);

INCLUDE_ASM("asm/nonmatchings/74AA0", LightDebugUpdate);
