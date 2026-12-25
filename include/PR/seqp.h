#ifndef _PR_SEQP_H_
#define _PR_SEQP_H_

#include "PR/libaudio.h"

// Functions of the sequence player that the compact sequence player uses too. Both player structs are the same up to the oscillators.
ALVoiceState *__mapVoice(ALSeqPlayer *seqp, u8 key, u8 vel, u8 channel);
void __unmapVoice(ALSeqPlayer *seqp, ALVoice *voice);
ALVoiceState *__lookupVoice(ALSeqPlayer *seqp, u8 key, u8 channel);
ALSound *__lookupSoundQuick(ALSeqPlayer *seqp, u8 key, u8 vel, u8 chan);
s16 __vsVol(ALVoiceState *vs, ALSeqPlayer *seqp);
ALMicroTime __vsDelta(ALVoiceState *vs, ALMicroTime t);
ALPan __vsPan(ALVoiceState *vs, ALSeqPlayer *seqp);
void __seqpReleaseVoice(ALSeqPlayer *seqp, ALVoice *voice, ALMicroTime deltaTime);
char __voiceNeedsNoteKill(ALSeqPlayer *seqp, ALVoice *voice, ALMicroTime killTime);
void __initFromBank(ALSeqPlayer *seqp, ALBank *b);
void __setInstChanState(ALSeqPlayer *seqp, ALInstrument *inst, s32 chan);
void __resetPerfChanState(ALSeqPlayer *seqp, s32 chan);
void __initChanState(ALSeqPlayer *seqp);
void __seqpStopOsc(ALSeqPlayer *seqp, ALVoiceState *vs);

char __alSeqNextDelta(ALSeq *seq, s32 *pDeltaTicks);
char __alCSeqNextDelta(ALCSeq *seq, s32 *pDeltaTicks);

#endif
