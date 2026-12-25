#ifndef _GAME_PAUSE_H
#define _GAME_PAUSE_H

#include "ultra64.h"
#include "game/object.h"

typedef struct {
    /* 0x00 */ s16 fxNo;
    /* 0x02 */ s16 pan;
    /* 0x04 */ s8 vol;
    /* 0x05 */ u8 channel;
    /* 0x06 */ u8 chr;
    /* 0x07 */ u8 delay;
} CharVoiceLine;

// src/733F0.c
void MGCoinsReset(void);
void PauseInfoCreate(void);
void PauseInfoKill(void);

// src/73BA0.c
void CharVoiceInit(void);
void CharVoicePlay(s32 code);
// CharVoiceDecode and CharVoicePlayEx are declared in the files that call them: some were compiled with other types.
omObjData *CharVoicePlayPan(u32 code, s16 pan);
omObjData *CharVoicePlayPanPlayer(u32 code, s16 pan, s32 channel);
void coaster_MgSet(s16 index);
s8 coaster_MgGet(s16 index);
void coaster_MgWinCheck(void);

#endif
