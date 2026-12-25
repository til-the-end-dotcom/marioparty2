#ifndef _FUNCTIONS_H_
#define _FUNCTIONS_H_

#include "ultra64.h"
#include "common_structs.h"
#include "process.h"
#include "game/hmfman.h"

s32 GWBoardFlagCheck(s32);
void SLCurBoxNoSet(u32 arg0);
void GWBoardFlagClear(s32 flag);
void GWBoardFlagSet(s32 flag);

// src/415E0.c
void HuMainThread(void);

extern s32 Hu3DDrawCnt;
extern void *HuFrameBufTbl[3];
extern OSMesgQueue HuGameThreadMesgQ;
extern s32 Hu3DModelFrameCnt;
extern u32 nnRetraceCount;

#endif
