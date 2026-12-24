#ifndef _INPUT_H
#define _INPUT_H

extern u16 ContBtnDown[];
extern s16 ContBtnRep[];
extern s16 HuPadRepeatTimerTbl[];
extern u16 ContBtnPrev[];
extern u16 ContBtn[];

extern s8 HuPadStkX[]; // pad
extern u16 HuPadBtn[]; // pad
extern s8 HuPadStkY[];

// src/17EF0.c
void ContDataInit(void);
void ContDataUpdate(void);

#endif
