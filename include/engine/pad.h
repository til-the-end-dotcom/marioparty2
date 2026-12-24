#ifndef __PAD_H
#define __PAD_H

#include "engine/siman.h"
#include "engine/input.h"

#define PAD_NOT_INSERTED 0

typedef struct {
    OSContPad pad;
    s32 unk[4];
} HuPad;

extern s16 HuPadReadCnt;
extern s16 HuPadTakeNo;
extern s16 HuPadReadNo;
extern u8 HuPadConnectedF[];
extern u16 HuPadBtnPrev[];
extern s16 HuPadStkXAccum[];
extern u16 HuPadBtnRep[];
extern s16 HuPadStkYAccum[];
extern s16 gNumOfControllers;

extern s16 HuPadAutoReadF;
extern OSMesgQueue HuPadSerialMesgQ;

extern functionListEntry HuPadAutoReadClient;

extern OSContPad HuPadContData[8];

extern s8 HuPadStkLimitX;
extern s8 HuPadStkLimitY;

extern s8 HuPadRepTimer[];

#endif
