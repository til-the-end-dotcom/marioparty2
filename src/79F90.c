/*
 * Music and sound effects for the game (HuAud), a layer over the driver in ECE0.c. It also copies the
 * state of the controllers once per frame.
 *
 * Mario Party 3: src/audio.c.
 */
#include "common.h"
#include "rom.h"
#include "game/audio.h"
#include "game/gamework_data.h"
#include "game/vibrator.h"
#include "game/save.h"
#include "game/sysflag.h"

typedef struct {
    /* 0x00 */ f32 *fxVol;
    /* 0x04 */ f32 *fxStep;
    /* 0x08 */ f32 *pauseVol;
    /* 0x0C */ f32 *pauseStep;
    /* 0x10 */ u8 *fxFlags;
    /* 0x14 */ s16 seqFadeF;
    /* 0x16 */ s16 subFadeF;
    /* 0x18 */ s16 seqFadeTime;
    /* 0x1A */ s16 subFadeTime;
    /* 0x1C */ f32 seqStep;
    /* 0x20 */ f32 subStep;
    /* 0x24 */ f32 seqFullVol;
    /* 0x28 */ f32 subFullVol;
    /* 0x2C */ f32 seqVol;
    /* 0x30 */ f32 subVol;
    /* 0x34 */ s16 resumeTime;
} AudFadeWork;

extern s16 HuAudSeqMusId; // active musId
extern s8 omPadStkX[];
extern s8 omPadStkY[];
extern s16 omPadBtnRep[];
extern s16 HuAudSeqPlayStat[6];


// Starts music on the main sequence slot, unless it is already the current track. Returns the sequence slot, 0 if music is disabled or unchanged, or -1 for id 0. Mario Party 3: HuAudSeqPlay
s16 PlayMusic(s16 musId) {
    if (HuAudSeqEnableF == 0) {
        return 0;
    }
    if (HuAudSeqMusId == musId) {
        return 0;
    }
    HuSndMusStop(HuAudSeqId);
    HuAudSeqMusId = musId;
    HuAudStat |= HUAUD_STAT_PLAY;
    HuAudStat &= ~(HUAUD_STAT_STOP | HUAUD_STAT_FADEOUT);
    HuAudSeqId = HuSndMusStart(musId);
    return HuAudSeqId;
}

// Starts a second sequence, such as a jingle, without stopping the main one. Returns its slot.
s16 HuAudSubSeqPlay(s16 musNo) {
    if (HuAudSeqEnableF == 0) {
        return 0;
    }
    return HuSndMusStart(musNo);
}

// Stops the main music.
void HuAudSeqStop(void) {
    HuAudSeqMusId = -1;
    HuSndMusStop(HuAudSeqId);
    HuAudStat &= ~(HUAUD_STAT_PLAY | HUAUD_STAT_FADEOUT);
    HuAudStat |= HUAUD_STAT_STOP;
}

// Fades the main music out and stops it.
void HuAudSeqFadeOut(s16 speed) {
    HuAudSeqMusId = -1;
    HuSndMusFadeOut(HuAudSeqId, speed);
    HuAudStat |= HUAUD_STAT_FADEOUT;
}

// Sets the main music volume.
void HuAudSeqVolSet(s8 vol) {
    HuSndMusVolSet(HuAudSeqId, (s32)vol);
}

// Sets the volume applied to all sequences and cancels their fade outs.
void HuAudSeqMasterVolSet(s8 vol) {
    HuSndMusMasterVolSet(vol);
    HuAudStat &= ~HUAUD_STAT_FADEOUT;
}

// Sets the main music tempo in beats per minute.
void HuAudSeqTempoSet(s16 bpm) {
    HuSndMusTempoSet(HuAudSeqId, bpm);
}

// Returns the main music tempo in beats per minute.
s16 HuAudSeqTempoGet(void) {
    return HuSndMusTempoGet(HuAudSeqId);
}

// Plays a sound effect. Returns the channel it got.
s16 HuAudFXPlay(s16 seNo) {
    if (HuAudFXEnableF == 0) {
        return 0;
    }
    return HuSndSePlay(seNo);
}

// Sets one channel's volume and remembers it.
void HuAudFXVolSet(s16 channel, s8 vol) {
    HuAudFXVolTbl[channel] = vol;
    HuSndSeVolSet(channel, vol);
}

// Fades out and stops every sound effect channel over the given frames.
void HuAudFXFadeOutAll(s16 frames) {
    s32 i;

    if (HuAudFadeObj != NULL) {
        for (i = 0; i < HuAudFXChanNum; i++) {
            HuAudFXFadeOut(i, frames);
        }
    }
}

// Sets every channel's volume.
void HuAudFXVolSetAll(s8 vol) {
    s32 i;

    for (i = 0; i < HuAudFXChanNum; i++) {
        HuAudFXVolTbl[i] = vol;
    }
    HuSndSeMasterVolSet(vol);
}

// Changes the pitch of a channel.
void HuAudFXPitchSet(s32 channel, s32 pitch) {
    HuSndSePitchSet((s16)channel, (s16)pitch);
}

// Plays a character's voice version of a sound (ids follow the base id in character order).
s16 CharFXPlay(s16 seNo, u8 ofs) {
    if (HuAudFXEnableF == 0) {
        return 0;
    }
    return HuSndSePlay(seNo + ofs);
}

// Plays a sound on the channels reserved for a player.
s32 HuAudFXPlayPlayer(s16 seId, s16 player) {
    SfxPlayArgs params;

    params.flags = 0x200;
    params.group = player + 1;
    return HuSndSePlayEx(seId, &params);
}

// HuAudFXPlayPlayer, skipped when sound is disabled or the id is 0.
s16 HuAudFXPlayPlayerChecked(s16 seId, s16 player) {
    if (HuAudFXEnableF == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(seId, player);
}

// Plays a player's character voice on that player's channels.
s16 CharFXPlayPlayer(s16 seId, s16 player) {
    if (HuAudFXEnableF == 0) {
        return 0;
    }
    return HuAudFXPlayPlayer(seId + gPlayers[player].character, player);
}

// Stops one channel.
void HuAudFXStop(s16 channel) {
    HuSndSeStop(channel);
}

// Stops every channel.
void HuAudFXStopAll(void) {
    HuSndSeStop(-1);
}

// Stops the channel playing a sound. Returns the channel, or -1.
s16 HuAudFXStopId(s16 seId) {
    s16 ret = HuSndSeChanFind(seId);

    if (ret != -1) {
        HuSndSeStop(ret);
    }
    return ret;
}

// Sets the pan of every channel.
void HuAudFXPanSetAll(s16 pan) {
    HuSndSePanSet(-1, pan);
}

// Sets the pan of one channel.
void HuAudFXPanSet(s16 channel, s16 pan) {
    HuSndSePanSet(channel, pan);
}

// Updates the music status bits from the state of the main music.
void HuAudStateRefresh(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        HuAudSeqPlayStat[i] = -1;
    }
    switch (HuSndMusStateGet(HuAudSeqId)) {
        case SND_STATE_NONE:
            HuAudStat |= HUAUD_STAT_STOP;
            HuAudStat &= ~(HUAUD_STAT_PLAY | HUAUD_STAT_FADEOUT);
            break;
        case SND_STATE_STOPPING:
            break;
        case SND_STATE_PAUSED:
            break;
    }
}

// Starts fading one channel out over the given frames; it is stopped at the end. The fade itself runs in HuAudFadeProc.
void HuAudFXFadeOut(s16 channel, s16 frames) {
    AudFadeWork *p;

    if (HuAudFadeObj != NULL && HuSndSeStateGet(channel) != SND_STATE_NONE) {
        p = HuAudFadeObj->data;
        p->fxFlags[channel] |= 1;
        p->fxVol[channel] = HuAudFXVolTbl[channel];
        p->fxStep[channel] = HuAudFXVolTbl[channel] / (f32)frames;
    }
}

// Fades every channel to silence over the given frames without stopping it.
void HuAudFXPauseAll(s16 frames) {
    AudFadeWork *p;
    s32 i;

    if (HuAudFadeObj != NULL) {
        p = HuAudFadeObj->data;
        for (i = 0; i < HuAudFXChanNum; i++) {
            p->fxFlags[i] |= 6;
            if (p->fxFlags[i] & 1) {
                p->pauseVol[i] = p->fxVol[i];
                p->pauseStep[i] = p->fxVol[i] / frames;
            } else {
                p->pauseVol[i] = HuAudFXVolTbl[i];
                p->pauseStep[i] = HuAudFXVolTbl[i] / (f32)frames;
            }
        }
    }
}

// Cancels HuAudFXPauseAll and restores the channel volumes.
void HuAudFXResumeAll(void) {
    AudFadeWork *p;
    s32 i;
    s16 vol;

    if (HuAudFadeObj != NULL) {
        p = HuAudFadeObj->data;
        for (i = 0; i < HuAudFXChanNum; i++) {
            p->fxFlags[i] &= ~6;
            if (p->fxFlags[i] & 1) {
                vol = p->fxVol[i];
            } else {
                vol = HuAudFXVolTbl[i];
            }
            HuSndSeVolSet(i, vol);
        }
    }
}

// Copies each controller's stick position and button state, so the whole frame sees the same input.
void HuPadStateCopy(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omPadStkX[i] = HuPadStkX[i];
        omPadStkY[i] = HuPadStkY[i];
        omPadBtn[i] = HuPadBtn[i];
        omPadBtnDown[i] = HuPadBtnDown[i];
        omPadBtnRep[i] = HuPadBtnRep[i];
    }
}

// Rumbles a human player's controller. CPU players are skipped.
void omVibrate(s16 player, s16 duration, s16 off, s16 on) {
    if (!(gPlayers[player].flags & PLAYER_IS_CPU)) {
        RepeatVibrator(gPlayers[player].port, duration, off, on);
    }
}

// TRUE if the overlay needs another sound bank than the one that is loaded.
u16 HuAudBankChangeCheck(void) {
    if (omReverbTypeNext == omReverbType) {
        return HuAudBankNext != HuAudBank;
    }
    return 1;
}

// Sets up the sound system with the music and sound banks, in stereo or mono.
void HuAudInit(void) {
    HuAudSettings *info;

    HuSndConfigCopy(&HuAudConfig);
    info = &HuAudConfig;
    info->fxPresetNo = 1;
    if (HuAudBankNext == 0) {
        HuAudConfig.mbf = audio_mbf0_ROM_START;
        HuAudConfig.sbf = audio_sbf0_ROM_START;
    } else {
        HuAudConfig.mbf = audio_mbf0_ROM_START;
        HuAudConfig.sbf = audio_sbf1_ROM_START;
    }
    HuSndConfigSet(&HuAudConfig);
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
}
