#ifndef _AUDIO_H
#define _AUDIO_H

#include "ultra64.h"

// Settings for a sound. The flags say which fields are used.
typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 channel;
    /* 0x08 */ s32 group;
    /* 0x0C */ s32 vol;
    /* 0x10 */ s32 pitch;
    /* 0x14 */ s32 pan;
    /* 0x18 */ s32 fxMix;
    /* 0x1C */ s32 angle;
    /* 0x20 */ f32 distance;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
} SfxPlayArgs;

// State of a MIDI channel (HuSndMusChanInfoGet, which does not set the flags).
typedef struct SfxChlInfo {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 program;
    /* 0x08 */ s32 vol;
    /* 0x0C */ s32 pan;
    /* 0x10 */ s32 fxMix;
} SfxChlInfo;

// States of a music slot and of a sound effect channel.
enum {
    SND_STATE_NONE,
    SND_STATE_STOPPING,
    SND_STATE_PAUSED,
    SND_STATE_STARTING,
    SND_STATE_PLAYING
};

// HuAudStat: state of the main music. Sneak 'n' Snore also tests 0x4, which nothing sets.
#define HUAUD_STAT_STOP 0x1
#define HUAUD_STAT_PLAY 0x2
#define HUAUD_STAT_FADEOUT 0x8

// src/79F90.c
s16 PlayMusic(s16 musId);
s16 HuAudSubSeqPlay(s16 musNo);
void HuAudSeqStop(void);
void HuAudSeqFadeOut(s16 speed);
void HuAudSeqVolSet(s8 vol);
void HuAudSeqMasterVolSet(s8 vol);
void HuAudSeqTempoSet(s16 bpm);
s16 HuAudSeqTempoGet(void);
s16 HuAudFXPlay(s16 seNo);
void HuAudFXVolSet(s16 index, s8 val);
void HuAudFXFadeOutAll(s16 frames);
void HuAudFXVolSetAll(s8 vol);
void HuAudFXPitchSet(s32 seNo, s32 pitch);
s16 CharFXPlay(s16 seNo, u8 ofs);
s32 HuAudFXPlayPlayer(s16 seId, s16 player);
s16 HuAudFXPlayPlayerChecked(s16 seId, s16 player);
s16 CharFXPlayPlayer(s16 seId, s16 player);
void HuAudFXStop(s16 seNo);
void HuAudFXStopAll(void);
void HuAudFXPanSetAll(s16 pan);
void HuAudFXPanSet(s16 seNo, s16 pitch);
void HuAudStateRefresh(void);
void HuAudFXFadeOut(s16 channel, s16 frames);
void HuAudFXPauseAll(s16 frames);
void HuAudFXResumeAll(void);
void HuPadStateCopy(void);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
u16 HuAudBankChangeCheck(void);
void HuAudInit(void);

// src/169B0.c
s32 HuAudMgrInit(HuAudSettings *config, ALHeap *heap);
void HuAudMgrStart(HuAudSettings *config);
void HuAudMgrStop(HuAudSettings *config);
s32 _InitController(u16 *channel);
s16 InitController(s16 ch, s32 flags);
s32 _ReadController(s32 unused);
void SetStickValueLimit(s8 limitX, s8 limitY);
s16 UpdateController(void);
s16 FlushController(void);
void _AutoReadController(void);
void SetAutoReadController(void);
void ResetAutoReadController(void);
s32 HuGetPadInserted(s16 padNum);

// src/ECE0.c
void HuSndSysInit(HuAudSettings *config);
s32 HuSndConfigSet(HuAudSettings *config);
s32 HuSndClose(void);
void HuSndConfigCopy(HuAudSettings *settings);
s32 HuSndError(s32 unused);
void HuSndMonoSet(u32 mono);
void *HuSndAlloc(s32 size);
void HuSndMusUpdate(void);
void HuSndMusPlayersKill(void);
s32 HuSndMusStart(s32 songNo);
s32 HuSndMusStateGet(s32 slotNo);
void HuSndMusStop(s32 slot);
void HuSndMusVolSet(s32 slotNo, s32 vol);
s32 HuSndMusVolGet(s32 slotNo);
void HuSndMusMasterVolSet(s32 vol);
void HuSndMusTempoSet(s32 slotNo, s32 bpm);
s32 HuSndMusTempoGet(s32 slotNo);
void HuSndMusFadeOut(s32 slotNo, s32 frames);
void HuSndMusPause(s32 slot);
void HuSndMusResume(s32 slotNo, s32 frames);
void HuSndMusChanInfoGet(s32 slotNo, s32 chan, SfxChlInfo *info);
void HuSndSeUpdate(void);
void HuSndSeVoicesStop(void);
s32 HuSndSePlay(s32 soundNo);
s32 HuSndSePlayEx(s32 soundNo, SfxPlayArgs *params);
s32 HuSndSeStateGet(s32 channel);
s32 HuSndSeChanFind(s32 soundNo);
void HuSndSeMasterVolSet(s32 vol);
void HuSndSeVolSet(s32 channel, s32 vol);
void HuSndSePitchSet(s32 channel, s32 pitch);
void HuSndSePanSet(s32 channel, s32 pan);
void HuSndSeFxMixSet(s32 channel, s32 fxMix);
void HuSndSeStop(s32 channel);
void HuSndSeFadeOutAll(s32 frames);

extern u16 HuAudSeqEnableF;
extern u16 HuAudFXEnableF;
extern u16 HuAudStat; // HUAUD_STAT_*
extern s16 omReverbType;
extern s16 HuAudBank; // sound bank in use
extern u8 SndMonoF;
extern u16 omPadBtn[];
extern omObjData *HuAudFadeObj;

#endif
