#ifndef _AUDIO_H
#define _AUDIO_H

#include "ultra64.h"

s16 HuAudSeqPlay(s16 musId);

void func_800794A8_7A0A8(s16 speed);
s16 func_8007959C_7A19C(s16 seId);

void func_80079614_7A214(s16);
void func_800796F0_7A2F0(s32 seNo, s32 pitch);
s16 CharFXPlay(s16 seId, u8 charNo);
s32 func_8007975C_7A35C(s16 arg0, s16 arg1);

void func_80079848_7A448(s32 seNo);

void func_80079D10_7A910(s16 player, s16 duration, s16 off, s16 on);

void func_800799A4_7A5A4(s16, s16);

s16 func_80079718_7A318(s16 seNo, u8 ofs);

#endif
