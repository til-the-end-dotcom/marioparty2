/*
 * Hudson's sound driver. HuSndMus plays songs (up to one per slot, with fades and pauses), HuSndSe
 * plays sound effects, which are small scripts of commands per channel. The game calls it through the
 * HuAud functions in 79F90.c.
 *
 * Mario Party 3: src/1140.c.
 */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// MusSlot.flags
#define MUS_FLAG_START 0x01      // a song is waiting to be started
#define MUS_FLAG_RESERVED 0x02   // a start command follows, so changes are kept for the new song
#define MUS_FLAG_VOL_SET 0x04    // the volume was given before the start
#define MUS_FLAG_PAUSE 0x08
#define MUS_FLAG_RESUME 0x10
#define MUS_FLAG_FADE_IN 0x20    // the song starts silent
#define MUS_FLAG_WAIT_JINGLE 0x40 // paused until the jingle in waitSlot is over

// SfxChannel.flags
#define SFX_FLAG_START 0x01          // a sound is waiting to be started
#define SFX_FLAG_RESERVED 0x02       // a start command follows, so changes are kept for the new sound
#define SFX_FLAG_IGNORE_PAUSE 0x04
#define SFX_FLAG_STOP_ON_PAUSE 0x08
#define SFX_FLAG_VOL_SET 0x10        // given before the start, so the default is not used
#define SFX_FLAG_PAN_SET 0x20
#define SFX_FLAG_PITCH_SET 0x40
#define SFX_FLAG_FXMIX_SET 0x80
#define SFX_FLAG_DISTVOL_SET 0x100
#define SFX_FLAG_DISTPAN_SET 0x200
#define SFX_FLAG_DISTPITCH_SET 0x400
#define SFX_FLAG_NOTE_ON 0x1000
#define SFX_FLAG_NOTE_OFF 0x2000
#define SFX_FLAG_VOL_CHANGED 0x4000  // has to be sent to the voice
#define SFX_FLAG_PAN_CHANGED 0x8000
#define SFX_FLAG_FXMIX_CHANGED 0x10000
#define SFX_FLAG_PITCH_CHANGED 0x20000
#define SFX_FLAG_END 0x40000         // the script is over
#define SFX_FLAG_ATTACK_VOL 0x100000 // the script gives this value in place of the sample's own
#define SFX_FLAG_DECAY_VOL 0x200000
#define SFX_FLAG_ATTACK_TIME 0x400000
#define SFX_FLAG_DECAY_TIME 0x800000
#define SFX_FLAG_RELEASE_TIME 0x1000000
#define SFX_FLAG_ENVELOPE 0x1F00000  // any of the five above
#define SFX_FLAG_SAMPLE 0x2000000    // a new sample was chosen
#define SFX_FLAG_RATE 0x4000000      // the script gives the sample rate

// SfxMod.type: what the value is added to
#define SFX_MOD_VOL 1
#define SFX_MOD_PAN 2
#define SFX_MOD_PITCH 3
#define SFX_MOD_KEEP 8 // stays on for the next note

// SfxChannel.randFlags
#define SFX_RAND_VOL 1
#define SFX_RAND_PAN 2
#define SFX_RAND_PITCH 4

// SfxChannel.keepFlags
#define SFX_KEEP_SLIDE 8 // the slide goes on when the next note starts

#define MBF_MAGIC 0x4D424630 // "MBF0", music file
#define SBF_MAGIC 0x53424630 // "SBF0", sound effect file
#define FXD_MAGIC 0x46584430 // "FXD0", reverb settings

#define SND_VOL_MAX 0x7F
#define SND_PAN_CENTER 0x40
#define SND_FADE_FULL 0x7F000000 // the full volume as 8.24 fixed point

#define SFX(slot) (&SndSfxWork->channels[slot])

// Commands for the music, written by the game and carried out in the audio thread.
enum {
    MUS_CMD_RESERVE,
    MUS_CMD_PLAY,
    MUS_CMD_VOL,
    MUS_CMD_VOL_ALL,
    MUS_CMD_MASTER_VOL,
    MUS_CMD_STOP = 6,
    MUS_CMD_STOP_ALL,
    MUS_CMD_FADE_OUT,
    MUS_CMD_FADE_OUT_ALL,
    MUS_CMD_PAUSE,
    MUS_CMD_PAUSE_ALL,
    MUS_CMD_RESUME,
    MUS_CMD_RESUME_ALL,
    MUS_CMD_FADE_IN,
    MUS_CMD_PLAY_JINGLE // pauses the other songs until it is over
};

// Commands for the sound effects.
enum {
    SFX_CMD_RESERVE,
    SFX_CMD_PLAY,
    SFX_CMD_VOL,
    SFX_CMD_MASTER_VOL,
    SFX_CMD_VOL_ALL,
    SFX_CMD_PITCH,
    SFX_CMD_PITCH_ALL,
    SFX_CMD_PAN,
    SFX_CMD_PAN_ALL,
    SFX_CMD_FXMIX,
    SFX_CMD_FXMIX_ALL,
    SFX_CMD_STOP,
    SFX_CMD_STOP_ALL,
    SFX_CMD_FADE_OUT,
    SFX_CMD_PAUSE,
    SFX_CMD_RESUME,
    SFX_CMD_DISTVOL,
    SFX_CMD_DISTPAN,
    SFX_CMD_DISTPITCH
};

// Commands in the script of a sound effect. Without bit 7 the length of a wait follows the command byte.
enum {
    SFX_OP_END, // return from a call, or the end of the script
    SFX_OP_WAIT,
    SFX_OP_LOOP,
    SFX_OP_JUMP,
    SFX_OP_CALL,
    SFX_OP_NOTE = 0x10,
    SFX_OP_NOTE_OFF,
    SFX_OP_SAMPLE,
    SFX_OP_SAMPLE_WAIT, // a new note waits until the one before has ended
    SFX_OP_VOL,
    SFX_OP_VOL_ADD,
    SFX_OP_PAN,
    SFX_OP_PAN_ADD,
    SFX_OP_PITCH = 0x19,
    SFX_OP_PITCH_ADD,
    SFX_OP_FXMIX,
    SFX_OP_LFO = 0x20,
    SFX_OP_LFO_DEPTH,
    SFX_OP_SLIDE,
    SFX_OP_ENV, // pitch envelope from the table of the sound file
    SFX_OP_ENV_SCALE,
    SFX_OP_ENV_OFF,
    SFX_OP_ATTACK_VOL = 0x30,
    SFX_OP_DECAY_VOL,
    SFX_OP_ATTACK_TIME,
    SFX_OP_DECAY_TIME,
    SFX_OP_RELEASE_TIME,
    SFX_OP_RATE,
    SFX_OP_VOL_RAND = 0x40,
    SFX_OP_VOL_RAND_OFF,
    SFX_OP_PAN_RAND,
    SFX_OP_PAN_RAND_OFF,
    SFX_OP_PITCH_RAND,
    SFX_OP_PITCH_RAND_OFF,
    SFX_OP_MOD_CLEAR = 0x50,
    SFX_OP_MOD_SET,
    SFX_OP_MOD_ADD,
    SFX_OP_MOD_VOL = 0x58,
    SFX_OP_MOD_PAN,
    SFX_OP_MOD_PITCH
};

// SfxChannel.lfoType
enum {
    SFX_LFO_NONE,
    SFX_LFO_SINE,
    SFX_LFO_TRIANGLE,
    SFX_LFO_SAW,
    SFX_LFO_SQUARE,
    SFX_LFO_RANDOM
};

// Kinds of tremolo and vibrato of an instrument. From 0x80 on they change the pitch, the others the volume.
enum {
    OSC_VOL_SINE = 1,
    OSC_VOL_SQUARE,
    OSC_VOL_SAW_DOWN,
    OSC_VOL_SAW_UP,
    OSC_VOL_TRIANGLE,
    OSC_VOL_SINE_BELOW, // half waves below the full volume
    OSC_VOL_SINE_ABOVE,
    OSC_VOL_TRIANGLE_BELOW,
    OSC_VOL_TRIANGLE_ABOVE,
    OSC_PITCH_SINE = 0x80,
    OSC_PITCH_SQUARE,
    OSC_PITCH_SAW_DOWN,
    OSC_PITCH_SAW_UP,
    OSC_PITCH_TRIANGLE,
    OSC_PITCH_SQUARE_LOW,   // 0x85 to 0x8A begin at the plain pitch or with the other half of the wave
    OSC_PITCH_SQUARE_HIGH,
    OSC_PITCH_SAW_DOWN2,
    OSC_PITCH_SAW_UP2,
    OSC_PITCH_TRIANGLE_LOW,
    OSC_PITCH_SINE_LOW
};

/// A sound of the bank, laid out like the SDK's ALSound, but with the sample rate in place of the key map.
typedef struct SfxSample {
    /* 0x00 */ ALEnvelope *envelope;
    /* 0x04 */ s32 sampleRate;
    /* 0x08 */ ALWaveTable *wavetable;
    /* 0x0C */ ALPan pan;
    /* 0x0D */ u8 vol;
    /* 0x0E */ u8 loadedF;
} SfxSample; // Size 0x10

typedef struct SfxMod {
    /* 0x00 */ s16 value;
    /* 0x02 */ s16 type;
} SfxMod;

typedef struct {
    /* 0x00 */ s32 channel;
    /* 0x04 */ s32 startNo;
} SfxLink;

typedef struct SfxCmd {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 slot;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ union {
        s32 i;
        f32 f;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } arg;
} SfxCmd;

typedef struct SfxChannel {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 playState;
    /* 0x0C */ s16 voiceId;
    /* 0x0E */ s16 soundNo;
    /* 0x10 */ s32 startNo;
    /* 0x14 */ f32 basePitch;
    /* 0x18 */ s16 pitch;
    /* 0x1A */ s8 vol;
    /* 0x1B */ s8 pan;
    /* 0x1C */ s8 fxMix;
    /* 0x1D */ s8 priority;
    /* 0x1E */ s8 partNo;
    /* 0x1F */ s8 linkNum;
    /* 0x20 */ SfxLink links[4];
    /* 0x40 */ u8 *pc;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ s16 sampleNo;
    /* 0x4A */ s16 wait;
    /* 0x4C */ s16 scriptPitch;
    /* 0x4E */ s16 modPitch;
    /* 0x50 */ s8 scriptVol;
    /* 0x51 */ s8 modVol;
    /* 0x52 */ s8 scriptPan;
    /* 0x53 */ s8 modPan;
    /* 0x54 */ s8 scriptFxMix;
    /* 0x55 */ char unk55[3];
    /* 0x58 */ u16 loopPc[3];
    /* 0x5E */ u8 loopCnt[3];
    /* 0x61 */ s8 loopIdx;
    /* 0x64 */ u8 *stack[2];
    /* 0x6C */ s8 sp;
    /* 0x70 */ f32 lfoRand;
    /* 0x74 */ s8 lfoPhase;
    /* 0x75 */ u8 lfoType;
    /* 0x76 */ u8 lfoRate;
    /* 0x77 */ u8 lfoUnk77;
    /* 0x78 */ s16 lfoDepth;
    /* 0x7A */ s16 lfoTime;
    /* 0x7C */ s16 lfoPeriod;
    /* 0x7E */ s16 lfoDelay;
    /* 0x80 */ s16 lfoDelayInit;
    /* 0x82 */ s8 lfoActive;
    /* 0x83 */ char unk83[1];
    /* 0x84 */ s8 keepFlags;
    /* 0x85 */ s8 slideF;
    /* 0x86 */ s16 slideAmount;
    /* 0x88 */ s16 slideTimer;
    /* 0x8A */ s16 slideLength;
    /* 0x8C */ u8 *envData;
    /* 0x90 */ u8 *envPtr;
    /* 0x94 */ f32 envScale;
    /* 0x98 */ s16 envDelay;
    /* 0x9A */ s16 envWait;
    /* 0x9C */ s16 envStep;
    /* 0x9E */ s16 envHold;
    /* 0xA0 */ s8 envCount;
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ f32 unkAC;
    /* 0xB0 */ char unkB0[2];
    /* 0xB2 */ s8 distVol;
    /* 0xB3 */ s8 distPan;
    /* 0xB4 */ f32 distPitch;
    /* 0xB8 */ s32 randFlags;
    /* 0xBC */ s8 volRandMax;
    /* 0xBD */ s8 volRandMin;
    /* 0xBE */ u8 volRandTime;
    /* 0xBF */ u8 volRandTimer;
    /* 0xC0 */ s8 panRandMax;
    /* 0xC1 */ s8 panRandMin;
    /* 0xC2 */ u8 panRandTime;
    /* 0xC3 */ u8 panRandTimer;
    /* 0xC4 */ s16 pitchRandMax;
    /* 0xC6 */ s16 pitchRandMin;
    /* 0xC8 */ u8 pitchRandTime;
    /* 0xC9 */ u8 pitchRandTimer;
    /* 0xCA */ s16 pitchRandValue;
    /* 0xCC */ s32 modMask;
    /* 0xD0 */ SfxMod mods[3];
    /* 0xDC */ SfxSample sample;
    /* 0xEC */ ALEnvelope envelope;
} SfxChannel; // Size 0xFC

typedef struct {
    /* 0x00 */ void *sndp;
    /* 0x04 */ u8 *samples;
    /* 0x08 */ SfxChannel *channels;
    /* 0x0C */ u8 **soundTbl;
    /* 0x10 */ u8 **envTbl;
    /* 0x14 */ s32 channelNum;
    /* 0x18 */ s32 busyNum;
    /* 0x1C */ s32 startCount;
    /* 0x20 */ s32 fadeStep;
    /* 0x24 */ s32 fadeTimer; // fade frames (>0 out, <0 in)
    /* 0x28 */ s16 soundNum;
    /* 0x2A */ s16 defPitch;
    /* 0x2C */ s8 defVol;
    /* 0x2D */ s8 defPan;
    /* 0x2E */ s8 defFxMix;
    /* 0x2F */ s8 masterVol;
    /* 0x30 */ s8 fileVol;
    /* 0x31 */ s8 fadeVol;
    /* 0x32 */ s8 pauseVol;
    /* 0x33 */ s8 busyF; // set while the sound update runs
    /* 0x34 */ s32 cmdNum; // commands waiting in cmds
    /* 0x38 */ SfxCmd cmds[0x80];
    /* 0x438 */ f32 nearDist;
    /* 0x43C */ f32 farDist;
    /* 0x440 */ f32 panNearDist;
    /* 0x444 */ f32 panRange;
    /* 0x448 */ s16 listenerAngle;
    /* 0x44A */ s16 unk44A;
    /* 0x44C */ f32 soundSpeed; // km/h, not used
    /* 0x450 */ f32 unk450;
} SfxWork;

typedef struct MusSong {
    /* 0x00 */ u8 slotType;
    /* 0x01 */ u8 vol;
    /* 0x02 */ u8 instBank;
    /* 0x03 */ s8 bankNo;
    /* 0x04 */ char resumeTime[4];
    /* 0x08 */ s32 romAddr;
    /* 0x0C */ s32 size;
} MusSong;

typedef struct MusBankInfo {
    /* 0x00 */ s32 romAddr;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 *table;
    /* 0x0C */ char unk0C[4];
} MusBankInfo;

typedef struct {
    /* 0x00 */ ALCSPlayer *seqp;
    /* 0x04 */ u8 *seqData;
    /* 0x08 */ ALBankFile *bankFile;
    /* 0x0C */ ALCSeq *seq;
    /* 0x10 */ s32 seqSize;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s16 loadedSong;
    /* 0x1A */ s16 song;
    /* 0x1C */ s32 playerState;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 fadeStep;
    /* 0x28 */ s32 fadeTimer;
    /* 0x2C */ s8 fadeVol;
    /* 0x2D */ s8 bankNo;
    /* 0x2E */ s8 songVol;
    /* 0x2F */ s8 vol;
    /* 0x30 */ s8 waitSlot;
    /* 0x31 */ u8 resumeTime;
    /* 0x32 */ s8 isJingle;
} MusSlot; // Size 0x34

typedef struct OscNode {
    /* 0x00 */ struct OscNode *next;
} OscNode;

typedef struct OscBlock {
    /* 0x00 */ OscNode node;
    /* 0x04 */ char unk04[0x10];
} OscBlock;

typedef struct MusCmd {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 slot;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ union {
        s32 i;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } arg;
} MusCmd;

typedef struct {
    /* 0x00 */ MusSlot *slots;
    /* 0x04 */ MusSong *songs;
    /* 0x08 */ MusBankInfo *banks;
    /* 0x0C */ s32 busyF; // set while the sequence update runs
    /* 0x10 */ s8 slotNum;
    /* 0x11 */ s8 busyNum;
    /* 0x12 */ s8 masterVol;
    /* 0x13 */ s8 fileVol;
    /* 0x14 */ s16 songNum;
    /* 0x16 */ s16 cmdNum;
    /* 0x18 */ MusCmd cmds[64];
} MusWork;

typedef struct MusPlayParams {
    /* 0x00 */ u32 flags; // which values are given. 1: slot, 2: jingle, 4: vol, 8: fadeIn
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 jingle;
    /* 0x0C */ s32 vol;
    /* 0x10 */ s32 fadeIn;
} MusPlayParams;

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s32 sampleNum;
    /* 0x08 */ s32 sampleTblRom;
    /* 0x0C */ s32 sampleTblSize;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 waveRom;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 soundNum;
    /* 0x20 */ s32 soundTblOfs;
    /* 0x24 */ s32 soundTblSize;
    /* 0x28 */ s32 envNum;
    /* 0x2C */ s32 envTblOfs;
    /* 0x30 */ s32 envTblSize;
} SfxTblHeader;

// One part of a sound. Every part plays on its own channel.
typedef struct {
    /* 0x00 */ char unk00[1];
    /* 0x01 */ u8 groupShift; // low 4 bits: how far chanMask moves for the next channel group
    /* 0x02 */ u16 chanMask;  // channels it may use
    /* 0x04 */ u8 *script;
} SfxPart;

// A sound of the bank.
typedef struct {
    /* 0x00 */ s8 partNum;
    /* 0x01 */ u8 priority;
    /* 0x02 */ u8 flags; // 1: also starts while the sounds are paused
    /* 0x03 */ char unk03[5];
    /* 0x08 */ SfxPart parts[1];
} SfxInfo;

// Start of a sound file (MBF0 for the music, SBF0 for the effects).
typedef struct {
    /* 0x00 */ s32 magic;
    /* 0x04 */ s32 count;
    /* 0x08 */ char unk08[8];
    /* 0x10 */ s16 voiceNum;
    /* 0x12 */ s16 eventNum;
    /* 0x14 */ u16 outputFrequency;
    /* 0x16 */ s16 maxVoices;
    /* 0x18 */ s16 maxUpdates;
    /* 0x1A */ s16 fxPresetNo;
    /* 0x1C */ s32 fxParamsOfs;
    /* 0x20 */ s16 numAiBuffers;
    /* 0x22 */ s16 dmaBufferSize;
    /* 0x24 */ s8 numDmaBuffers;
    /* 0x25 */ s8 bufferLifetime;
    /* 0x26 */ s16 synthFlags;
    /* 0x28 */ s8 vol;
} SoundFileHeader;

typedef struct VarLenReader {
    /* 0x00 */ u8 *cur;
} VarLenReader;

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s8 ids[20];
} SfxChannelList;

typedef struct MusOsc {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 phase;
    /* 0x06 */ u16 period;
    /* 0x08 */ u16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ union {
        struct {
            u8 depth;
            u8 center;
            u8 alt;
        } b;
        f32 f;
        s32 i;
    } a;
    /* 0x10 */ union {
        f32 f;
        s32 i;
    } b;
} MusOsc;

typedef struct {
    /* 0x00 */ s32 flags; // which values are given. 1: angle, 2: distance, 0x10: unk0C, 0x20: unk10
    /* 0x04 */ s32 angle;
    /* 0x08 */ f32 distance;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
} SfxFxParams;

// Default values of the sound effects.
typedef struct SfxDefaults {
    /* 0x00 */ s32 flags; // which values are given. 1: vol, 2: pan, 4: pitch, 8: fxMix
    /* 0x04 */ s32 vol;
    /* 0x08 */ s32 pitch;
    /* 0x0C */ s32 pan;
    /* 0x10 */ s32 fxMix;
} SfxDefaults;

typedef struct Snd3dParams {
    /* 0x00 */ u32 flags; // which values are given, in the order of the fields
    /* 0x04 */ char unk04[2];
    /* 0x06 */ s16 listenerAngle;
    /* 0x08 */ f32 nearDist;
    /* 0x0C */ f32 farDist;
    /* 0x10 */ f32 panNearDist;
    /* 0x14 */ f32 panRange;
    /* 0x18 */ f32 soundSpeed;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ char unk20[2];
    /* 0x22 */ s16 unk22;
} Snd3dParams;

extern HuAudSettings SndConfig;
extern s32 SndConfigFreq; // SndConfig.outputFrequency
extern OSMesg SndDmaMsgs[];
extern OSMesgQueue SndDmaQueue;
extern OSPiHandle *SndPiHandle;
extern ALHeap SndHeap;
extern MusWork *SndMusWork;
extern OscNode *SndOscFree; // free list
extern OscBlock *SndOscWork;
extern SfxWork *SndSfxWork;

ALMicroTime HuSndOscInit(void **oscState, f32 *initVal, u8 type, u8 rate, u8 depth, u8 delay);
ALMicroTime HuSndOscUpdate(void *oscState, f32 *out);
HuAudSettings *HuSndConfigGet(void);
SfxWork *HuSndSeWorkGet(void);
void HuSndRomRead(void *dst, s32 rom, s32 length, s32 chunk);
s32 HuSndStub(s32 unused0, s32 unused);
s16 HuSndVolConvert(s32 vol);
void HuSndMusBankLoad(MusSlot *slot, s8 bank, s32 chunk);
void HuSndMusSeqLoad(MusSlot *slot);
s32 HuSndMusVolCalc(MusSlot *slot);
MusWork *HuSndMusWorkGet(void);
void HuSndMusWorkClear(void);
f32 HuSndOscDepthCents(u8 depth);
s32 HuSndMusStartEx(s32, MusPlayParams *);
void HuSndMusCmdPush(s32, s32, s32);
s32 HuSndSeScriptReadVar(VarLenReader *reader);
void HuSndSeChanStop(SfxChannel *arg0);
void HuSndSeWorkClear(void);
s32 HuSndSeChanAlloc(s32, s32, s32, s32);
void HuSndSeCmdPush(s32 voiceSlot, s32 cmdType, s32 cmdArg);
s32 HuSndMusInit(void *setup, ALHeap *heap, s32 count, s32 fileVol);
s32 HuSndSeInit(void *config, void *heap, s32 count, s8 fileVol);
void HuSndSeVoiceRelease(SfxChannel *channel);
void HuSndSeStartUpdate(SfxChannel *v);
void HuSndSeVoiceParamSet(SfxChannel *v, s32 force);
void HuSndSeVoiceUpdate(SfxChannel *v);
void HuSndSe3DApply(s32, SfxFxParams *);
void HuSndOscStop(OscNode *node);
void HuSndSeChanSetup(s32 soundNo, s32 slot, u8 priority, SfxPlayArgs *params);

// Takes settings from a sound bank header, except those the game has already set itself (flag bits).
void HuSndHeaderConfigApply(SoundFileHeader *cfg, void *base) {
    HuAudSettings *p = &SndConfig;

    if (!(p->flags & SND_CFG_FREQUENCY)) {
        SndConfigFreq = cfg->outputFrequency;
    }
    if (!(p->flags & SND_CFG_MAX_VOICES)) {
        p->maxVoices = cfg->maxVoices;
    }
    if (!(p->flags & SND_CFG_MAX_UPDATES)) {
        p->maxUpdates = cfg->maxUpdates;
    }
    if (!(p->flags & SND_CFG_REVERB_TYPE)) {
        p->fxPresetNo = cfg->fxPresetNo;
    }
    if (!(p->flags & SND_CFG_AI_BUFFERS)) {
        p->numAiBuffers = cfg->numAiBuffers;
    }
    if (!(p->flags & SND_CFG_DMA_BUFFERS)) {
        p->numDmaBuffers = cfg->numDmaBuffers;
    }
    if (!(p->flags & SND_CFG_DMA_SIZE)) {
        p->dmaBufferSize = cfg->dmaBufferSize;
    }
    if (!(p->flags & SND_CFG_BUFFER_LIFE)) {
        p->bufferLifetime = cfg->bufferLifetime;
    }
    if (!(p->flags & SND_CFG_SYNTH_FLAGS)) {
        p->synthFlags = cfg->synthFlags;
    }
    if (!(p->flags & SND_CFG_FX_PARAMS)) {
        p->fxParams = NULL;
        if (cfg->fxParamsOfs != 0) {
            p->fxParams = (s32 *)((u8 *)base + cfg->fxParamsOfs);
        }
    }
}

// GOTO-REVIEW: one of the two ways to get src skips the checks of the other. Tried: a combined condition (tests the flag twice), the checks
// in both branches, and the load at the end in both branches. The compiler does not merge the copies.
s32 HuSndFxParamLoad(void) {
    HuAudSettings *p = &SndConfig;
    s32 *buf = SndConfig.headerBuf;
    s32 *src;
    s32 tmp;
    s32 size;
    s32 n;

    SndConfig.fxPresetNum = SndConfig.fxType = 0;
    p->fxFlags &= ~3;
    if (p->fxd != NULL) {
        HuSndRomRead(buf, (s32)p->fxd, 0x10, 0);
        if (buf[0] == FXD_MAGIC) {
            p->fxPresetNum = ((u16 *)buf)[3];
        }
    }
    if (p->flags & SND_CFG_FX_PARAMS) {
        if (p->fxParams != NULL) {
            p->fxFlags |= 3;
            return 0;
        }
    } else if (p->fxParams != NULL) {
        src = p->fxParams;
        p->fxFlags |= 1;
        goto load;
    }
    if (SndConfig.fxPresetNum == 0 || p->fxPresetNo == 0) {
        return 0;
    }
    if (SndConfig.fxPresetNum < (n = p->fxPresetNo)) {
        return 1;
    }
    src = (s32 *)((u8 *)p->fxd + ((n - 1) * 0x208 + 0x10));
    p->fxFlags |= 2;
load:
    HuSndRomRead(buf, (s32)src, 4, 0);
    SndConfig.fxType = buf[0] >> 16;
    buf[0] = ((u8 *)buf)[3];
    tmp = buf[0] << 5;
    size = tmp | 8;
    if ((p->fxParams = HuSndAlloc(size)) == NULL) {
        return 2;
    }
    HuSndRomRead(p->fxParams, (s32)src, size, 0);
    p->fxParams[0] = ((u8 *)p->fxParams)[3];
    return 0;
}

// Creates the DMA queue, clears the configuration and initializes the sound system.
void HuSndSysInit(HuAudSettings *config) {
    osCreateMesgQueue(&SndDmaQueue, SndDmaMsgs, 0x32);
    bzero(&SndConfig, 0x6C);
    SndConfig.frequencyFactor = 1;
    SndConfig.frequencyDivisor = 60;
    SndMonoF = 0;
    HuSndConfigSet(config);
}

// Returns 0 or an error code.
s32 HuSndConfigSet(HuAudSettings *config) {
    HuAudSettings *cfg = config;
    s32 mbfCount = 0;
    s32 sbfCount = 0;
    HuAudSettings *p = &SndConfig;
    SoundFileHeader *buf;
    s32 mbfArg;
    s32 sbfArg;
    s32 ret;

    // SND_CFG_RESET is the sign bit.
    if ((s32)cfg->flags < 0) {
        p->flags = 0;
        cfg->flags &= ~SND_CFG_RESET;
    }
    if (cfg->flags & SND_CFG_RESET_FX) {
        p->flags &= ~(SND_CFG_FX_PARAMS | SND_CFG_REVERB_TYPE | SND_CFG_FXD);
        cfg->flags &= ~SND_CFG_RESET_FX;
    }
    if (cfg->flags & SND_CFG_HEAP) {
        p->heapStart = cfg->heapStart;
        p->heapSize = cfg->heapSize;
    }
    if (p->heapStart == 0 || p->heapSize == 0) {
        return 1;
    }
    alHeapInit(&SndHeap, (void *)p->heapStart, p->heapSize);
    if (cfg->flags & SND_CFG_PI_HANDLE) {
        p->piHandle = cfg->piHandle;
    } else if (!(p->flags & SND_CFG_PI_HANDLE)) {
        p->piHandle = osCartRomInit();
    }
    buf = HuSndAlloc(0x40);
    SndConfig.headerBuf = buf;
    if (buf == NULL) {
        return 2;
    }
    if (cfg->flags & SND_CFG_MBF) {
        if ((p->mbf = cfg->mbf) != 0) {
            p->flags = 0;
        }
    }
    if (cfg->flags & SND_CFG_SBF) {
        p->sbf = cfg->sbf;
        if (!(cfg->flags & SND_CFG_MBF)) {
            if (p->sbf != 0) {
                p->flags = 0;
            }
        }
    }
    if (p->mbf == 0 && p->sbf == 0) {
        return 3;
    }
    if (p->sbf != 0) {
        HuSndRomRead(buf, (s32)p->sbf, 0x40, 0);
        if (buf->magic == SBF_MAGIC) {
            if (p->mbf == 0) {
                HuSndHeaderConfigApply(buf, p->sbf);
            }
            p->fxChannelNum = buf->voiceNum;
            p->fxEventNum = buf->eventNum;
            sbfArg = buf->vol;
            sbfCount = buf->count;
        }
    }
    if (p->mbf != 0) {
        HuSndRomRead(buf, (s32)p->mbf, 0x40, 0);
        if (buf->magic == MBF_MAGIC) {
            HuSndHeaderConfigApply(buf, p->mbf);
            p->musVoiceNum = buf->voiceNum;
            p->musEventNum = buf->eventNum;
            mbfArg = buf->vol;
            mbfCount = buf->count;
        }
    }
    if (cfg->flags & SND_CFG_FXD) {
        p->fxd = cfg->fxd;
    }
    if (cfg->flags & SND_CFG_FREQUENCY) {
        p->outputFrequency = cfg->outputFrequency;
    }
    if (cfg->flags & SND_CFG_MAX_VOICES) {
        p->maxVoices = cfg->maxVoices;
    }
    if (cfg->flags & SND_CFG_MAX_UPDATES) {
        p->maxUpdates = cfg->maxUpdates;
    }
    if (cfg->flags & SND_CFG_REVERB_TYPE) {
        p->fxPresetNo = cfg->fxPresetNo;
    }
    if (cfg->flags & SND_CFG_FX_PARAMS) {
        p->fxParams = cfg->fxParams;
    }
    if (cfg->flags & SND_CFG_AI_BUFFERS) {
        p->numAiBuffers = cfg->numAiBuffers;
    }
    if (cfg->flags & SND_CFG_DMA_BUFFERS) {
        p->numDmaBuffers = cfg->numDmaBuffers;
    }
    if (cfg->flags & SND_CFG_DMA_SIZE) {
        p->dmaBufferSize = cfg->dmaBufferSize;
    }
    if (cfg->flags & SND_CFG_BUFFER_LIFE) {
        p->bufferLifetime = cfg->bufferLifetime;
    }
    if (cfg->flags & SND_CFG_FREQ_FACTOR) {
        p->frequencyFactor = cfg->frequencyFactor;
    }
    if (cfg->flags & SND_CFG_FREQ_DIVISOR) {
        p->frequencyDivisor = cfg->frequencyDivisor;
    }
    if (cfg->flags & SND_CFG_SYNTH_FLAGS) {
        p->synthFlags = cfg->synthFlags;
    }
    if (cfg->flags & SND_CFG_MUS_VOICES) {
        p->musVoiceNum = cfg->musVoiceNum;
    }
    if (cfg->flags & SND_CFG_MUS_EVENTS) {
        p->musEventNum = cfg->musEventNum;
    }
    if (cfg->flags & SND_CFG_SFX_CHANNELS) {
        p->fxChannelNum = cfg->fxChannelNum;
    }
    if (cfg->flags & SND_CFG_SFX_EVENTS) {
        p->fxEventNum = cfg->fxEventNum;
    }
    if (cfg->flags & SND_CFG_THREAD_PRI) {
        p->threadPriority = cfg->threadPriority;
    }
    if (cfg->flags & SND_CFG_THREAD_ID) {
        p->threadId = cfg->threadId;
    }
    if (cfg->flags & SND_CFG_SCHED_CLIENT) {
        p->schedClient = cfg->schedClient;
    }
    p->flags |= cfg->flags;
    if ((cfg->flags & SND_CFG_FX_PARAMS) && cfg->fxParams == 0) {
        p->flags &= ~SND_CFG_FX_PARAMS;
    }
    // The hundreds of an error code tell which part failed.
    if ((ret = HuSndFxParamLoad()) != 0) {
        return ret + 100;
    }
    if ((ret = HuAudMgrInit(p, &SndHeap)) != 0) {
        return ret + 200;
    }
    if ((ret = HuSndMusInit(&SndConfig, &SndHeap, mbfCount, mbfArg)) != 0) {
        return ret + 300;
    }
    if ((ret = HuSndSeInit(&SndConfig, &SndHeap, sbfCount, sbfArg)) != 0) {
        return ret + 400;
    }
    HuSndStub(100, 0);
    HuAudMgrStart(p);
    return 0;
}

// Shuts the sound system down. Returns 1 if music or effects are still playing.
s32 HuSndClose(void) {
    MusWork *seq = HuSndMusWorkGet();
    SfxWork *audio;

    if (seq != NULL && seq->busyNum != 0) {
        return 1;
    }
    audio = HuSndSeWorkGet();
    if (audio != NULL) {
        if (audio->busyNum != 0) {
            return 1;
        }
        HuSndSeVoicesStop();
    }
    if (seq != NULL) {
        HuSndMusPlayersKill();
    }
    HuAudMgrStop(HuSndConfigGet());
    if (seq != NULL) {
        HuSndMusWorkClear();
    }
    if (audio != NULL) {
        HuSndSeWorkClear();
    }
    return 0;
}

// Returns the sound configuration.
HuAudSettings *HuSndConfigGet(void) {
    return &SndConfig;
}

// Copies the sound configuration out.
void HuSndConfigCopy(HuAudSettings *settings) {
    u8 *src = (u8 *)HuSndConfigGet();
    u8 *dst = (u8 *)settings;
    u32 i;

    for (i = 0; i < 0x6C; i++) {
        dst[i] = src[i];
    }
}

// Returns the number of reverb presets read from the FXD0 data.
s16 HuSndFxPresetNumGet(void) {
    return HuSndConfigGet()->fxPresetNum;
}

// Returns the version number of the driver, 0x610103.
s32 HuSndVersionGet(void) {
    return 0x610103;
}

// Error report hook. Does nothing and returns 0.
s32 HuSndError(s32 unused) {
    return 0;
}

// Returns a value of the sound configuration that the game never uses.
s16 func_8000EA68_F668(void) {
    return HuSndConfigGet()->unk72;
}

// Sets mono (1) or stereo (0) and marks every effect channel to redo its pan.
void HuSndMonoSet(u32 mono) {
    SfxWork *audio;
    s32 i;

    SndMonoF = mono & 1;
    audio = HuSndSeWorkGet();
    if (audio != NULL) {
        for (i = 0; i < audio->channelNum; i++) {
            if (audio->channels[i].flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                audio->channels[i].flags |= SFX_FLAG_PAN_SET;
            } else {
                audio->channels[i].flags |= SFX_FLAG_PAN_CHANGED;
            }
        }
    }
}

// Returns the upper half of the first word of the reverb settings, which is 0 in the game's data.
s16 func_8000EB1C_F71C(void) {
    return HuSndConfigGet()->fxType;
}

// Reads from cartridge into RAM, in chunks of `chunk` bytes (0 = all at once), and waits for each.
void HuSndRomRead(void *dst, s32 rom, s32 length, s32 chunk) {
    OSIoMesg mb;
    s32 n;
    s32 dev = rom;
    u8 *dram = dst;
    s32 size = length;

    if (chunk == 0) {
        chunk = size;
    }
    chunk += chunk & 1;
    while (size != 0) {
        n = size;
        if (chunk < size) {
            n = chunk;
        }
        mb.hdr.pri = OS_MESG_PRI_NORMAL;
        mb.hdr.retQueue = &SndDmaQueue;
        mb.dramAddr = dram;
        mb.devAddr = dev;
        mb.size = n;
        osInvalDCache(dram, n);
        osEPiStartDma(SndPiHandle, &mb, OS_READ);
        osRecvMesg(&SndDmaQueue, NULL, OS_MESG_BLOCK);
        dev += n;
        size -= n;
        dram += n;
    }
}

// Allocates from the sound heap.
void *HuSndAlloc(s32 size) {
    void *p = alHeapDBAlloc(0, 0, &SndHeap, 1, size);

    if (p == NULL) {
        HuSndStub(0, 1);
    }
    return p;
}

// Sets a value of the sound configuration that the game never uses.
void func_8000EC64_F864(s16 value) {
    HuSndConfigGet()->unk72 = value;
}

// Always returns 0.
s32 HuSndStub(s32 unused0, s32 unused) {
    return 0;
}

// Converts a 0-127 volume to the sequence player's 16-bit scale.
s16 HuSndVolConvert(s32 vol) {
    if (vol <= 0) {
        return 0;
    }
    return (vol << 8) | 0xFF;
}

// Gives a music slot an instrument bank, copying it from another slot if one already has it.
void HuSndMusBankLoad(MusSlot *slot, s8 bank, s32 chunk) {
    MusBankInfo *info;
    MusSlot *entry;
    s32 i;

    if (slot->bankNo != bank) {
        info = &SndMusWork->banks[bank];
        for (i = 0; i < SndMusWork->slotNum; i++) {
            entry = &SndMusWork->slots[i];
            if (entry->bankNo == bank) {
                bcopy(entry->bankFile, slot->bankFile, info->size);
                slot->bankNo = bank;
                return;
            }
        }
        HuSndRomRead(slot->bankFile, info->romAddr, info->size, chunk);
        alBnkfNew((ALBankFile *)slot->bankFile, info->table);
        slot->bankNo = bank;
    }
}

// Loads the requested song into a slot, if it is not already there, and gives it to the player.
void HuSndMusSeqLoad(MusSlot *slot) {
    MusSong *bank;

    if (slot->loadedSong != slot->song) {
        slot->loadedSong = slot->song;
        bank = &SndMusWork->songs[slot->song];
        HuSndRomRead(slot->seqData, bank->romAddr, bank->size, 0x4000);
    }
    alCSeqNew(slot->seq, slot->seqData);
    alCSPSetSeq(slot->seqp, slot->seq);
}

// Combines the song, slot, fade and master volumes.
s32 HuSndMusVolCalc(MusSlot *slot) {
    return SndMusWork->fileVol * slot->vol * slot->songVol * slot->fadeVol / 2048383 * SndMusWork->masterVol / 127;
}

// Resumes a paused slot, fading in over the given frames. Ignored while the slot waits for a jingle (MUS_FLAG_WAIT_JINGLE).
void HuSndMusSlotResume(MusSlot *slot, s32 frames) {
    s32 flags = slot->flags;

    if (!(flags & MUS_FLAG_WAIT_JINGLE)) {
        slot->flags = flags & ~MUS_FLAG_PAUSE;
        if (!(flags & MUS_FLAG_START)) {
            if (frames != 0 && slot->fadeTimer <= 0) {
                slot->fadeTimer = (frames > 0) ? -frames : -1;
                slot->fadeStep = SND_FADE_FULL / -slot->fadeTimer;
                slot->fadeVol = 0;
                alCSPSetVol(slot->seqp, 0);
            }
            slot->flags |= MUS_FLAG_RESUME;
        }
    }
}

// Runs the music commands queued since the last frame.
void HuSndMusCmdExec(void) {
    MusCmd *msg;
    MusSlot *e;
    s32 i;
    s32 n;

    for (n = 0; n < SndMusWork->cmdNum; n++) {
        msg = &SndMusWork->cmds[n];
        e = &SndMusWork->slots[msg->slot];
        switch (msg->type) {
            case MUS_CMD_RESERVE:
                e->flags |= MUS_FLAG_RESERVED;
                break;
            case MUS_CMD_PLAY:
                e->flags = (e->flags & ~(MUS_FLAG_PAUSE | MUS_FLAG_RESUME)) | MUS_FLAG_START;
                e->song = msg->arg.s.lo;
                e->isJingle = 0;
                break;
            case MUS_CMD_VOL:
                e->vol = msg->arg.b.b3;
                if (e->flags & (MUS_FLAG_START | MUS_FLAG_RESERVED)) {
                    e->flags |= MUS_FLAG_VOL_SET;
                } else {
                    alCSPSetVol(e->seqp, HuSndVolConvert(HuSndMusVolCalc(e)));
                }
                break;
            case MUS_CMD_VOL_ALL:
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    e = &SndMusWork->slots[i];
                    e->vol = msg->arg.b.b3;
                    if (e->flags & (MUS_FLAG_START | MUS_FLAG_RESERVED)) {
                        e->flags |= MUS_FLAG_VOL_SET;
                    } else {
                        alCSPSetVol(e->seqp, HuSndVolConvert(HuSndMusVolCalc(e)));
                    }
                }
                break;
            case MUS_CMD_MASTER_VOL:
                SndMusWork->masterVol = msg->arg.b.b3;
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    e = &SndMusWork->slots[i];
                    e->fadeTimer = 0;
                    e->fadeVol = 0x7F;
                    alCSPSetVol(e->seqp, HuSndVolConvert(HuSndMusVolCalc(e)));
                }
                break;
            case MUS_CMD_STOP:
                if (!(e->flags & MUS_FLAG_START)) {
                    alCSPStop(e->seqp);
                    e->state = SND_STATE_STOPPING;
                }
                e->flags = 0;
                break;
            case MUS_CMD_STOP_ALL:
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    e = &SndMusWork->slots[i];
                    if (!(e->flags & MUS_FLAG_START)) {
                        alCSPStop(e->seqp);
                        e->state = SND_STATE_STOPPING;
                    }
                    e->flags = 0;
                }
                break;
            case MUS_CMD_FADE_OUT:
                e->fadeTimer = (msg->arg.i > 0) ? msg->arg.i : 1;
                e->fadeStep = SND_FADE_FULL / e->fadeTimer;
                e->fadeVol = 0x7F;
                break;
            case MUS_CMD_FADE_OUT_ALL:
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    e = &SndMusWork->slots[i];
                    if (e->state >= SND_STATE_STARTING) {
                        e->fadeTimer = (msg->arg.i > 0) ? msg->arg.i : 1;
                        e->fadeStep = SND_FADE_FULL / e->fadeTimer;
                        e->fadeVol = 0x7F;
                    }
                }
                break;
            case MUS_CMD_PAUSE:
                if (!(e->flags & MUS_FLAG_START)) {
                    alCSPStop(e->seqp);
                }
                e->flags = (e->flags | MUS_FLAG_PAUSE) & ~MUS_FLAG_RESUME;
                break;
            case MUS_CMD_PAUSE_ALL:
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    e = &SndMusWork->slots[i];
                    if (!(e->flags & MUS_FLAG_START)) {
                        alCSPStop(e->seqp);
                    }
                    e->flags = (e->flags | MUS_FLAG_PAUSE) & ~MUS_FLAG_RESUME;
                }
                break;
            case MUS_CMD_RESUME:
                HuSndMusSlotResume(e, msg->arg.i);
                break;
            case MUS_CMD_RESUME_ALL:
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    e = &SndMusWork->slots[i];
                    if (e->flags & MUS_FLAG_PAUSE) {
                        HuSndMusSlotResume(e, msg->arg.i);
                    }
                }
                break;
            case MUS_CMD_FADE_IN:
                if (msg->arg.i != 0) {
                    // A timer below 0 is a fade in, above 0 a fade out.
                    e->fadeTimer = (msg->arg.i > 0) ? -msg->arg.i : -1;
                    e->fadeStep = SND_FADE_FULL / -e->fadeTimer;
                    e->fadeVol = 0;
                    if (e->flags & (MUS_FLAG_START | MUS_FLAG_RESERVED)) {
                        e->flags |= MUS_FLAG_FADE_IN;
                    } else {
                        alCSPSetVol(e->seqp, 0);
                    }
                }
                break;
            case MUS_CMD_PLAY_JINGLE:
                e->flags = (e->flags & ~(MUS_FLAG_PAUSE | MUS_FLAG_RESUME)) | MUS_FLAG_START;
                e->song = msg->arg.s.lo;
                e->isJingle = 1;
                for (i = 0; i < SndMusWork->slotNum; i++) {
                    // Everything else pauses until the jingle in this slot is over.
                    if (i != msg->slot) {
                        e = &SndMusWork->slots[i];
                        if (e->state >= SND_STATE_PAUSED) {
                            if (e->state == SND_STATE_PLAYING) {
                                alCSPStop(e->seqp);
                            }
                            e->flags = (e->flags | MUS_FLAG_PAUSE) & ~MUS_FLAG_RESUME;
                            e->fadeTimer = 0;
                            e->waitSlot = msg->slot;
                            e->resumeTime = SndMusWork->songs[e->song].resumeTime[0];
                            e->flags |= MUS_FLAG_WAIT_JINGLE;
                        }
                    }
                }
                break;
        }
    }
    SndMusWork->cmdNum = 0;
}

// Updates a slot's state from its sequence player.
void HuSndMusStateUpdate(MusSlot *slot) {
    s32 state = alCSPGetState(slot->seqp);

    slot->playerState = state;
    switch (state) {
        case AL_PLAYING:
            if (slot->state != SND_STATE_STOPPING) {
                slot->state = SND_STATE_PLAYING;
            }
            break;
        case AL_STOPPING:
            slot->state = SND_STATE_STOPPING;
            break;
        default:
            slot->state = SND_STATE_NONE;
            break;
    }
}

// Applies a slot's pause and resume flags.
void HuSndMusPlayUpdate(MusSlot *slot) {
    if (slot->playerState < 3) {
        if (slot->playerState > 0) {
            if (slot->flags & MUS_FLAG_RESUME) {
                slot->state = SND_STATE_PLAYING;
            }
            if (slot->flags & MUS_FLAG_PAUSE) {
                slot->state = SND_STATE_PAUSED;
            }
            return;
        }
    }
    if (slot->flags & MUS_FLAG_PAUSE) {
        slot->state = SND_STATE_PAUSED;
    }
    if (slot->flags & MUS_FLAG_RESUME) {
        alCSPPlay(slot->seqp);
        slot->flags &= ~MUS_FLAG_RESUME;
        slot->state = SND_STATE_PLAYING;
    }
}

// Starts a requested song. A slot that is still playing is stopped first.
void HuSndMusStartUpdate(MusSlot *slot) {
    MusSong *bank;
    s32 vol;
    s32 flags;

    if (slot->flags & MUS_FLAG_START) {
        slot->state = SND_STATE_STARTING;
        // Tried again every update until the old song has stopped.
        if (slot->playerState == AL_PLAYING) {
            alCSPStop(slot->seqp);
        } else if (slot->playerState != AL_STOPPING) {
            bank = &SndMusWork->songs[slot->song];
            HuSndMusBankLoad(slot, bank->bankNo, 0x4000);
            alCSPSetBank(slot->seqp, slot->bankFile->bankArray[bank->instBank]);
            HuSndMusSeqLoad(slot);
            slot->songVol = bank->vol;
            if (!(slot->flags & MUS_FLAG_VOL_SET)) {
                slot->vol = 0x7F;
            }
            if (!(slot->flags & MUS_FLAG_FADE_IN)) {
                slot->fadeVol = 0x7F;
                slot->fadeTimer = 0;
                vol = HuSndMusVolCalc(slot);
            } else {
                vol = 0;
            }
            alCSPSetVol(slot->seqp, HuSndVolConvert(vol));
            flags = slot->flags;
            slot->flags = flags & ~(MUS_FLAG_START | MUS_FLAG_RESERVED | MUS_FLAG_VOL_SET | MUS_FLAG_FADE_IN | MUS_FLAG_WAIT_JINGLE);
            if (!(flags & MUS_FLAG_PAUSE)) {
                alCSPPlay(slot->seqp);
                slot->state = SND_STATE_PLAYING;
            }
        }
    }
}

// Steps a slot's fade. The player is stopped when a fade out reaches the end.
void HuSndMusFadeUpdate(MusSlot *slot) {
    s32 vol;

    if (slot->fadeTimer > 0) {
        slot->fadeTimer--;
        if (slot->fadeTimer != 0) {
            vol = (slot->fadeStep * slot->fadeTimer) >> 24;
            if (vol != slot->fadeVol) {
                slot->fadeVol = vol;
                alCSPSetVol(slot->seqp, HuSndVolConvert(HuSndMusVolCalc(slot)));
            }
        } else {
            alCSPStop(slot->seqp);
            slot->state = SND_STATE_STOPPING;
        }
    }
    if (slot->fadeTimer < 0) {
        slot->fadeTimer++;
        if (slot->fadeTimer != 0) {
            vol = 0x7F - ((-slot->fadeTimer * slot->fadeStep) >> 24);
        } else {
            vol = 0x7F;
        }
        if (vol != slot->fadeVol) {
            slot->fadeVol = vol;
            alCSPSetVol(slot->seqp, HuSndVolConvert(HuSndMusVolCalc(slot)));
        }
    }
}

// Sets up the music part of the sound driver.
s32 HuSndMusInit(void *setup, ALHeap *heap, s32 count, s32 fileVol) {
    HuAudSettings *cfg = setup;
    s32 rom;
    s32 sizes[5];
    ALSeqpConfig config;
    MusSlot *e;
    MusSong *b;
    MusBankInfo *info;
    OscNode *node;
    u8 *buf;
    s32 i;
    s32 nbanks;
    s32 nslots;
    s32 maxSize;
    s32 tmp;

    if (count == 0) {
        SndMusWork = NULL;
        return 0;
    }
    SndMusWork = HuSndAlloc(sizeof(MusWork));
    if (SndMusWork == NULL) {
        return 1;
    }
    bzero(sizes, sizeof(sizes));
    tmp = count * sizeof(MusSong);
    SndMusWork->songs = HuSndAlloc(tmp);
    if (SndMusWork->songs == NULL) {
        return 2;
    }
    rom = (s32)cfg->mbf + 0x40;
    HuSndRomRead(SndMusWork->songs, rom, tmp, 0);
    nbanks = 0;
    nslots = 0;
    for (i = 0; i < count; i++) {
        b = &SndMusWork->songs[i];
        if (b->romAddr != 0 && b->size != 0) {
            b->romAddr += (s32)cfg->mbf;
            // The slot count and the size of each slot's buffer come from the songs that use it.
            tmp = b->slotType & 0xF;
            if (nslots < tmp) {
                nslots = tmp;
            }
            if (sizes[tmp] < b->size) {
                sizes[tmp] = b->size;
            }
            if (nbanks < b->bankNo) {
                nbanks = b->bankNo;
            }
        }
    }
    nbanks++;
    nslots++;
    tmp = nbanks * sizeof(MusBankInfo);
    SndMusWork->banks = HuSndAlloc(tmp);
    if (SndMusWork->banks == NULL) {
        return 3;
    }
    rom = (s32)cfg->mbf + 0x40 + count * sizeof(MusSong);
    HuSndRomRead(SndMusWork->banks, rom, tmp, 0);
    maxSize = 0;
    for (i = 0; i < nbanks; i++) {
        info = &SndMusWork->banks[i];
        info->romAddr += (s32)cfg->mbf;
        info->table += (s32)cfg->mbf;
        if (maxSize < info->size) {
            maxSize = info->size;
        }
    }
    // With a single bank all slots share it, otherwise every slot has room for the largest one.
    if (nbanks == 1) {
        buf = HuSndAlloc(maxSize);
        if (buf == NULL) {
            return 4;
        }
        HuSndRomRead(buf, info->romAddr, info->size, 0);
        alBnkfNew((ALBankFile *)buf, info->table);
    } else {
        buf = NULL;
    }
    config.maxVoices = cfg->musVoiceNum;
    config.maxEvents = cfg->musEventNum;
    config.maxChannels = 16;
    config.debugFlags = 0;
    config.heap = heap;
    config.initOsc = HuSndOscInit;
    config.updateOsc = HuSndOscUpdate;
    config.stopOsc = HuSndOscStop;
    SndMusWork->slots = HuSndAlloc(nslots * sizeof(MusSlot));
    if (SndMusWork->slots == NULL) {
        return 5;
    }
    for (i = 0; i < nslots; i++) {
        e = &SndMusWork->slots[i];
        e->flags = 0;
        e->state = SND_STATE_NONE;
        e->fadeTimer = 0;
        e->loadedSong = -1;
        e->seqp = HuSndAlloc(0x7C);
        if (e->seqp == NULL) {
            return 6;
        }
        alCSPNew(e->seqp, &config);
        e->seq = HuSndAlloc(0xF8);
        if (e->seq == NULL) {
            return 7;
        }
        if (sizes[i] & 1) {
            sizes[i]++;
        }
        e->seqData = HuSndAlloc(sizes[i]);
        if (e->seqData == NULL) {
            return 8;
        }
        e->seqSize = sizes[i];
        if (buf != NULL) {
            e->bankFile = (ALBankFile *)buf;
            e->bankNo = 0;
        } else {
            e->bankFile = HuSndAlloc(maxSize);
            if (e->bankFile == NULL) {
                return 9;
            }
            e->bankNo = -1;
            SndMusWork->slotNum = i;
            HuSndMusBankLoad(e, 0, 0);
        }
    }
    tmp = nslots * cfg->musVoiceNum;
    SndOscWork = HuSndAlloc(tmp * sizeof(OscBlock));
    if (SndOscWork == NULL) {
        return 10;
    }
    // Chain the oscillators into a free list.
    node = (OscNode *)SndOscWork;
    SndOscFree = node;
    tmp--;
    for (i = 0; i < tmp; i++) {
        node->next = (OscNode *)&SndOscWork[i + 1];
        node = node->next;
    }
    node->next = NULL;
    SndMusWork->slotNum = nslots;
    SndMusWork->songNum = count;
    SndMusWork->fileVol = fileVol;
    SndMusWork->masterVol = 0x7F;
    SndMusWork->cmdNum = 0;
    SndMusWork->busyF = 0;
    return 0;
}

// Queues a music command for the sound update.
void HuSndMusCmdPush(s32 slot, s32 type, s32 arg) {
    s32 mask = osSetIntMask(OS_IM_NONE);
    MusCmd *msg = &SndMusWork->cmds[SndMusWork->cmdNum];

    msg->type = type;
    msg->slot = slot;
    msg->arg.i = arg;
    if (++SndMusWork->cmdNum >= 64) {
        HuSndStub(0, 0x100);
        SndMusWork->cmdNum = 0;
    }
    osSetIntMask(mask);
}

// Per-frame music update: commands, then state, start, pause and fade for each slot.
void HuSndMusUpdate(void) {
    MusSlot *e;
    s32 i;

    if (SndMusWork != NULL && SndMusWork->busyF == 0) {
        SndMusWork->busyF = 1;
        HuSndMusCmdExec();
        SndMusWork->busyNum = 0;
        for (i = 0; i < SndMusWork->slotNum; i++) {
            e = &SndMusWork->slots[i];
            HuSndMusStateUpdate(e);
            HuSndMusStartUpdate(e);
            HuSndMusPlayUpdate(e);
            if ((e->flags & MUS_FLAG_WAIT_JINGLE) && SndMusWork->slots[e->waitSlot].state < SND_STATE_PAUSED) {
                e->flags &= ~MUS_FLAG_WAIT_JINGLE;
                HuSndMusSlotResume(e, e->resumeTime * 10);
            }
            if (e->state >= SND_STATE_PAUSED) {
                SndMusWork->busyNum++;
            }
            if (e->state >= SND_STATE_STARTING) {
                HuSndMusFadeUpdate(e);
            }
        }
        SndMusWork->busyF = 0;
    }
}

// Stops and deletes every sequence player.
void HuSndMusPlayersKill(void) {
    MusSlot *entry;
    s32 i;

    if (SndMusWork != NULL) {
        for (i = 0; i < SndMusWork->slotNum; i++) {
            entry = &SndMusWork->slots[i];
            alCSPStop(entry->seqp);
            alCSPDelete(entry->seqp);
        }
    }
}

// Returns the music driver's work area.
MusWork *HuSndMusWorkGet(void) {
    return SndMusWork;
}

// Forgets the music driver's work area.
void HuSndMusWorkClear(void) {
    SndMusWork = NULL;
}

// Starts a vibrato or tremolo oscillator for the sequence player.
ALMicroTime HuSndOscInit(void **oscState, f32 *initVal, u8 type, u8 rate, u8 depth, u8 delay) {
    OscNode *node;
    MusOsc *osc;
    ALMicroTime deltaTime = 0;
    s32 cents;

    node = SndOscFree;
    if (node != NULL) {
        osc = (MusOsc *)node;
        SndOscFree = node->next;
        osc->type = type;
        *oscState = osc;
        deltaTime = delay << 14;
        switch (type) {
            case OSC_VOL_SINE:
                osc->count = 0;
                osc->period = 259 - rate;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127 - osc->a.b.depth;
                *initVal = osc->a.b.center;
                break;
            case OSC_VOL_SQUARE:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                osc->a.b.alt = 127 - depth;
                osc->a.b.depth = osc->a.b.center = 127;
                *initVal = 127.0f;
                break;
            case OSC_VOL_SAW_DOWN:
                osc->period = 256 - rate;
                osc->count = 0;
                osc->a.b.center = depth;
                osc->a.b.depth = 127;
                *initVal = 127.0f;
                break;
            case OSC_VOL_SAW_UP:
                osc->period = 256 - rate;
                osc->count = 0;
                osc->a.b.center = depth;
                osc->a.b.depth = 127 - depth;
                *initVal = osc->a.b.depth;
                break;
            case OSC_VOL_TRIANGLE:
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127 - osc->a.b.depth;
                osc->phase = 0;
                *initVal = osc->a.b.center;
                break;
            case OSC_VOL_SINE_BELOW:
            case OSC_VOL_SINE_ABOVE:
                osc->count = 0;
                osc->period = 259 - rate;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127;
                *initVal = 127.0f;
                break;
            case OSC_VOL_TRIANGLE_BELOW:
            case OSC_VOL_TRIANGLE_ABOVE:
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127;
                osc->phase = 0;
                *initVal = osc->a.b.center;
                break;
            case OSC_PITCH_SINE:
            case OSC_PITCH_SINE_LOW:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->count = 0;
                osc->period = 259 - rate;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SQUARE:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-cents);
                *initVal = osc->b.f = alCents2Ratio(cents);
                break;
            case OSC_PITCH_SAW_DOWN:
                osc->count = osc->period = 256 - rate;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = cents;
                osc->b.i = cents * 2;
                *initVal = alCents2Ratio(osc->a.i);
                break;
            case OSC_PITCH_SAW_UP:
                osc->count = osc->period = 256 - rate;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = -cents;
                osc->b.i = cents * 2;
                *initVal = alCents2Ratio(osc->a.i);
                break;
            case OSC_PITCH_TRIANGLE:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->phase = 0;
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SQUARE_LOW:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-cents);
                osc->b.f = alCents2Ratio(cents);
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SQUARE_HIGH:
                osc->count = osc->period = 256 - rate;
                osc->phase = 1;
                cents = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-cents);
                osc->b.f = alCents2Ratio(cents);
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SAW_DOWN2:
                osc->period = 256 - rate;
                osc->count = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = cents;
                osc->b.i = cents * 2;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SAW_UP2:
                osc->period = 256 - rate;
                osc->count = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = -cents;
                osc->b.i = cents * 2;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_TRIANGLE_LOW:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->phase = 2;
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                *initVal = 1.0f;
                break;
            default:
                deltaTime = 0xFF << 14;
                break;
        }
    }
    return deltaTime;
}

// Advances an oscillator and returns the time until its next update.
ALMicroTime HuSndOscUpdate(void *oscState, f32 *out) {
    MusOsc *osc = oscState;
    f32 t;
    s32 delta = 16000;

    switch (osc->type) {
        case OSC_VOL_SINE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * osc->a.b.depth;
            *out = osc->a.b.center + t;
            break;
        case OSC_VOL_SQUARE:
            if (osc->phase == 0) {
                *out = osc->a.b.alt;
                osc->phase = 1;
            } else {
                *out = osc->a.b.center;
                osc->phase = 0;
            }
            delta *= osc->period;
            break;
        case OSC_VOL_SAW_DOWN:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * osc->a.b.center;
            *out = osc->a.b.depth - t;
            break;
        case OSC_VOL_SAW_UP:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * osc->a.b.center;
            *out = osc->a.b.depth + t;
            break;
        case OSC_VOL_TRIANGLE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 3;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = t * osc->a.b.depth;
                    break;
                case 1:
                    t = (1.0f - t) * osc->a.b.depth;
                    break;
                case 2:
                    t = -t * osc->a.b.depth;
                    break;
                case 3:
                    t = (t - 1.0f) * osc->a.b.depth;
                    break;
            }
            *out = osc->a.b.center + t;
            break;
        case OSC_VOL_SINE_BELOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 3.1415927f) * osc->a.b.depth;
            if (t < 0.0f) {
                *out = osc->a.b.center + t;
            } else {
                *out = osc->a.b.center - t;
            }
            break;
        case OSC_VOL_SINE_ABOVE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 3.1415927f) * osc->a.b.depth;
            if (t < 0.0f) {
                *out = osc->a.b.center - t;
            } else {
                *out = osc->a.b.center + t;
            }
            break;
        case OSC_VOL_TRIANGLE_BELOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 1;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = -t * osc->a.b.depth;
                    break;
                case 1:
                    t = (t - 1.0f) * osc->a.b.depth;
                    break;
            }
            *out = osc->a.b.center + t;
            break;
        case OSC_VOL_TRIANGLE_ABOVE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 1;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = t * osc->a.b.depth;
                    break;
                case 1:
                    t = (1.0f - t) * osc->a.b.depth;
                    break;
            }
            *out = osc->a.b.center + t;
            break;
        case OSC_PITCH_SINE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * osc->a.f;
            *out = alCents2Ratio(t);
            break;
        case OSC_PITCH_SQUARE:
        case OSC_PITCH_SQUARE_LOW:
        case OSC_PITCH_SQUARE_HIGH:
            if (osc->phase == 0) {
                osc->phase = 1;
                *out = osc->a.f;
            } else {
                osc->phase = 0;
                *out = osc->b.f;
            }
            delta *= osc->period;
            break;
        case OSC_PITCH_SAW_DOWN:
        case OSC_PITCH_SAW_DOWN2:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * (f32)osc->b.i;
            t = (f32)osc->a.i - t;
            *out = alCents2Ratio(t);
            break;
        case OSC_PITCH_SAW_UP:
        case OSC_PITCH_SAW_UP2:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * (f32)osc->b.i;
            t = t + (f32)osc->a.i;
            *out = alCents2Ratio(t);
            break;
        case OSC_PITCH_TRIANGLE:
        case OSC_PITCH_TRIANGLE_LOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase = (osc->phase + 1) & 3;
            }
            t = (f32)osc->count / (f32)osc->period;
            switch (osc->phase) {
                case 0:
                    t = osc->a.f * t;
                    break;
                case 1:
                    t = 1.0f - t;
                    t = osc->a.f * t;
                    break;
                case 2:
                    t = -t;
                    t = osc->a.f * t;
                    break;
                case 3:
                    t = t - 1.0f;
                    t = osc->a.f * t;
                    break;
            }
            *out = alCents2Ratio(t);
            break;
        case OSC_PITCH_SINE_LOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * -osc->a.f;
            *out = alCents2Ratio(t);
            break;
    }
    return delta;
}

// Returns an oscillator to the free list.
void HuSndOscStop(OscNode *node) {
    node->next = SndOscFree;
    SndOscFree = node;
}

// Converts an oscillator depth value to an amount in cents.
f32 HuSndOscDepthCents(u8 depth) {
    f32 base = 1.0309929847717285f;
    f32 result = 1.0f;

    while (depth != 0) {
        if (depth & 1) {
            result *= base;
        }
        depth >>= 1;
        base *= base;
    }
    return result;
}

// Starts a song in its default slot.
s32 HuSndMusStart(s32 songNo) {
    return HuSndMusStartEx(songNo, NULL);
}

// Starts a song with optional slot, volume and fade-in. Returns the slot, or -1.
s32 HuSndMusStartEx(s32 id, MusPlayParams *params) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;
    s32 slot;
    s32 type;

    if (seq == NULL) {
        return 0;
    }
    if (id >= seq->songNum) {
        return -1;
    }
    slot = seq->songs[id].slotType & 0xF;
    type = (seq->songs[id].slotType & 0xF0) ? MUS_CMD_PLAY_JINGLE : MUS_CMD_PLAY;
    entry = &seq->slots[slot];
    if (seq->songs[id].size > entry->seqSize) {
        return -1;
    }
    if (params != NULL) {
        if (params->flags & 1) {
            slot = params->slot;
            if (slot >= seq->slotNum) {
                return -1;
            }
            entry = &seq->slots[slot];
        }
        if (params->flags & 2) {
            type = params->jingle ? MUS_CMD_PLAY_JINGLE : MUS_CMD_PLAY;
        }
        HuSndMusCmdPush(slot, MUS_CMD_RESERVE, 0);
        if (params->flags & 4) {
            entry->vol = params->vol;
            HuSndMusCmdPush(slot, MUS_CMD_VOL, params->vol);
        }
        if (params->flags & 8) {
            HuSndMusCmdPush(slot, MUS_CMD_FADE_IN, params->fadeIn);
        }
    }
    seq->busyF = 1;
    HuSndMusCmdPush(slot, type, id);
    entry->state = SND_STATE_STARTING;
    seq->busyF = 0;
    return slot;
}

// Returns a slot's state (0 idle, 1 stopping, 2 paused, 3 starting, 4 playing).
s32 HuSndMusStateGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].state;
}

// Returns the number of songs.
s16 HuSndMusNumGet(void) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->songNum;
}

// Returns the song loaded in a slot.
s16 HuSndMusSlotSongGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].loadedSong;
}

// Returns the number of music slots.
s8 HuSndMusSlotNumGet(void) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slotNum;
}

// Returns how many slots are busy.
s8 HuSndMusBusyNumGet(void) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->busyNum;
}

// Stops a slot, or all of them if slot is negative.
void HuSndMusStop(s32 slot) {
    MusWork *seq;
    MusSlot *e;
    s32 i;

    seq = HuSndMusWorkGet();
    if (seq != NULL) {
        if (slot < 0) {
            HuSndMusCmdPush(0, MUS_CMD_STOP_ALL, 0);
            seq->busyF = 1;
            for (i = 0; i < seq->slotNum; i++) {
                e = &seq->slots[i];
                if (e->state >= SND_STATE_PAUSED) {
                    e->state = SND_STATE_STOPPING;
                }
            }
        } else {
            e = &seq->slots[slot];
            if (e->state < SND_STATE_PAUSED) {
                return;
            }
            seq->busyF = 1;
            HuSndMusCmdPush(slot, MUS_CMD_STOP, 0);
            e->state = SND_STATE_STOPPING;
        }
        seq->busyF = 0;
    }
}

// Sets a slot's volume (all slots if negative).
void HuSndMusVolSet(s32 slotNo, s32 vol) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;
    s32 i;

    if (seq != NULL) {
        if (slotNo < 0) {
            HuSndMusCmdPush(0, MUS_CMD_VOL_ALL, vol);
            for (i = 0; i < seq->slotNum; i++) {
                entry = &seq->slots[i];
                if (entry->state >= SND_STATE_PAUSED) {
                    entry->vol = vol;
                }
            }
        } else {
            seq->slots[slotNo].vol = vol;
            HuSndMusCmdPush(slotNo, MUS_CMD_VOL, vol);
        }
    }
}

// Returns a slot's volume.
s32 HuSndMusVolGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].vol;
}

// Sets the volume applied to all slots and cancels their fades.
void HuSndMusMasterVolSet(s32 vol) {
    if (HuSndMusWorkGet() != 0) {
        HuSndMusCmdPush(0, MUS_CMD_MASTER_VOL, vol);
    }
}

// Sets a slot's tempo in beats per minute.
void HuSndMusTempoSet(s32 slotNo, s32 bpm) {
    MusWork *seq = HuSndMusWorkGet();
    f32 tempo;

    if (seq != NULL) {
        if (bpm <= 0) {
            bpm = 1;
        }
        tempo = 60.0f / bpm * 1000.0f * 1000.0f;
        alCSPSetTempo(seq->slots[slotNo].seqp, tempo);
    }
}

// Returns a playing slot's tempo in beats per minute, else 0.
s32 HuSndMusTempoGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;
    s32 tempo;

    if (seq == NULL) {
        return 0;
    }
    entry = &seq->slots[slotNo];
    if (entry->state != SND_STATE_PLAYING) {
        return 0;
    }
    tempo = alCSPGetTempo(entry->seqp);
    if (tempo != 0) {
        tempo = 60.0f / (tempo / 1000000.0f);
    }
    return tempo;
}

// Fades a slot (or all) out over the given frames and stops it.
void HuSndMusFadeOut(s32 slotNo, s32 frames) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq != NULL) {
        if (slotNo < 0) {
            HuSndMusCmdPush(0, MUS_CMD_FADE_OUT_ALL, frames);
        } else if (seq->slots[slotNo].state >= SND_STATE_STARTING) {
            HuSndMusCmdPush(slotNo, MUS_CMD_FADE_OUT, frames);
        }
    }
}

// Returns a slot's remaining fade frames.
s32 HuSndMusFadeTimeGet(s32 slotNo) {
    MusWork *seq = HuSndMusWorkGet();

    if (seq == NULL) {
        return 0;
    }
    return seq->slots[slotNo].fadeTimer;
}

// Pauses a slot, or all of them if slot is negative.
void HuSndMusPause(s32 slot) {
    MusWork *seq;
    MusSlot *e;
    s32 i;

    seq = HuSndMusWorkGet();
    if (seq == NULL) {
        return;
    }
    if (slot < 0) {
        HuSndMusCmdPush(0, MUS_CMD_PAUSE_ALL, 0);
        seq->busyF = 1;
        for (i = 0; i < seq->slotNum; i++) {
            e = &seq->slots[i];
            if (e->state >= SND_STATE_STARTING) {
                e->state = SND_STATE_PAUSED;
            }
        }
    } else {
        e = &seq->slots[slot];
        if (e->state < SND_STATE_STARTING) {
            return;
        }
        seq->busyF = 1;
        HuSndMusCmdPush(slot, MUS_CMD_PAUSE, 0);
        e->state = SND_STATE_PAUSED;
    }
    seq->busyF = 0;
}

// Resumes a paused slot (or all), fading in over the given frames.
void HuSndMusResume(s32 slotNo, s32 frames) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *e;

    if (seq != NULL) {
        if (slotNo < 0) {
            HuSndMusCmdPush(0, MUS_CMD_RESUME_ALL, frames);
        } else {
            e = &seq->slots[slotNo];
            if (e->state == SND_STATE_PAUSED) {
                HuSndMusCmdPush(slotNo, MUS_CMD_RESUME, frames);
            }
        }
    }
}

// Reads a MIDI channel's program, volume, pan and reverb amount while a song plays.
void HuSndMusChanInfoGet(s32 slotNo, s32 chan, SfxChlInfo *info) {
    MusWork *seq = HuSndMusWorkGet();
    MusSlot *entry;

    if (seq != NULL) {
        entry = &seq->slots[slotNo];
        if (entry->state == SND_STATE_PLAYING) {
            info->program = alCSPGetChlProgram(entry->seqp, chan);
            info->vol = alCSPGetChlVol(entry->seqp, chan);
            info->pan = alCSPGetChlPan(entry->seqp, chan);
            info->fxMix = alCSPGetChlFXMix(entry->seqp, chan);
        }
    }
}

// Loads the sound effect sample table and turns its offsets into pointers.
s32 HuSndSeSampleTblLoad(s32 base, SfxTblHeader *hdr) {
    SfxSample *snd;
    ALWaveTable *wave;
    s32 i;

    if ((SndSfxWork->samples = HuSndAlloc(hdr->sampleTblSize)) == NULL) {
        return 1;
    }
    hdr->sampleTblRom += base;
    HuSndRomRead(SndSfxWork->samples, hdr->sampleTblRom, hdr->sampleTblSize, 0);
    hdr->waveRom += base;
    for (i = 0; i < hdr->sampleNum; i++) {
        snd = &((SfxSample *)SndSfxWork->samples)[i];
        if (snd->loadedF == 0) {
            snd->loadedF = 1;
            snd->envelope = (ALEnvelope *)((u8 *)snd->envelope + (s32)SndSfxWork->samples);
            wave = snd->wavetable = (ALWaveTable *)((u8 *)snd->wavetable + (s32)SndSfxWork->samples);
            if (wave->flags == 0) {
                wave->flags = 1;
                wave->base += hdr->waveRom;
                wave->waveInfo.adpcmWave.book = (ALADPCMBook *)((u8 *)wave->waveInfo.adpcmWave.book + (s32)SndSfxWork->samples);
                if (wave->waveInfo.adpcmWave.loop != NULL) {
                    wave->waveInfo.adpcmWave.loop = (ALADPCMloop *)((u8 *)wave->waveInfo.adpcmWave.loop + (s32)SndSfxWork->samples);
                }
            }
        }
    }
    return 0;
}

// Loads the table that describes each sound effect.
s32 HuSndSeTblLoad(s32 base, SfxTblHeader *hdr) {
    SfxInfo *grp;
    s32 i;
    s32 j;
    s32 rom;

    if ((SndSfxWork->soundTbl = HuSndAlloc(hdr->soundTblSize)) == NULL) {
        return 1;
    }
    rom = base + hdr->soundTblOfs;
    HuSndRomRead(SndSfxWork->soundTbl, rom, hdr->soundTblSize, 0);
    for (i = 0; i < hdr->soundNum; i++) {
        if (SndSfxWork->soundTbl[i] != NULL) {
            grp = (SfxInfo *)(SndSfxWork->soundTbl[i] += (s32)SndSfxWork->soundTbl);
            for (j = 0; j < grp->partNum; j++) {
                grp->parts[j].script += (s32)SndSfxWork->soundTbl;
            }
        }
    }
    return 0;
}

// Loads the pitch envelope table, if the file has one.
s32 HuSndSeEnvTblLoad(s32 base, SfxTblHeader *hdr) {
    s32 i;
    s32 rom;

    if (hdr->envNum == 0) {
        SndSfxWork->envTbl = NULL;
        return 0;
    }
    if ((SndSfxWork->envTbl = HuSndAlloc(hdr->envTblSize)) == NULL) {
        return 1;
    }
    rom = base + hdr->envTblOfs;
    HuSndRomRead(SndSfxWork->envTbl, rom, hdr->envTblSize, 0);
    for (i = 0; i < hdr->envNum; i++) {
        if (SndSfxWork->envTbl[i] != NULL) {
            SndSfxWork->envTbl[i] += (s32)SndSfxWork->envTbl;
        }
    }
    return 0;
}

// Runs the sound effect commands queued since the last frame.
void HuSndSeCmdExec(void) {
    SfxCmd *msg;
    SfxChannel *e;
    SfxChannel *e2;
    s32 i;
    s32 n;

    for (n = 0; n < SndSfxWork->cmdNum; n++) {
        msg = &SndSfxWork->cmds[n];
        e = SFX(msg->slot);
        switch (msg->type) {
            case SFX_CMD_RESERVE:
                e->flags |= SFX_FLAG_RESERVED;
                e->state = SND_STATE_STARTING;
                break;
            case SFX_CMD_PLAY:
                e->flags |= SFX_FLAG_START;
                // A sound can have several parts, each on its own channel. The first one knows the others.
                e->partNo = msg->arg.b.b3 & 0xF;
                e->linkNum = msg->arg.i >> 4;
                break;
            case SFX_CMD_VOL:
                e->vol = msg->arg.b.b3;
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_VOL_SET;
                } else {
                    e->flags |= SFX_FLAG_VOL_CHANGED;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].channel);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->vol = msg->arg.b.b3;
                                e2->flags |= SFX_FLAG_VOL_CHANGED;
                            }
                        }
                    }
                }
                break;
            case SFX_CMD_VOL_ALL:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    e2->vol = msg->arg.b.b3;
                    if (e2->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                        e2->flags |= SFX_FLAG_VOL_SET;
                    } else {
                        e2->flags |= SFX_FLAG_VOL_CHANGED;
                    }
                }
                break;
            case SFX_CMD_MASTER_VOL:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    if (e2->state == SND_STATE_PLAYING) {
                        e2->flags |= SFX_FLAG_VOL_CHANGED;
                    }
                }
                SndSfxWork->masterVol = msg->arg.b.b3;
                SndSfxWork->fadeVol = 0x7F;
                SndSfxWork->fadeTimer = 0;
                break;
            case SFX_CMD_PITCH:
                e->pitch = msg->arg.s.lo;
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_PITCH_SET;
                } else {
                    e->flags |= SFX_FLAG_PITCH_CHANGED;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].channel);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->pitch = msg->arg.s.lo;
                                e2->flags |= SFX_FLAG_PITCH_CHANGED;
                            }
                        }
                    }
                }
                break;
            case SFX_CMD_PITCH_ALL:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    e2->pitch = msg->arg.s.lo;
                    if (e2->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                        e2->flags |= SFX_FLAG_PITCH_SET;
                    } else {
                        e2->flags |= SFX_FLAG_PITCH_CHANGED;
                    }
                }
                break;
            case SFX_CMD_PAN:
                e->pan = msg->arg.b.b3;
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_PAN_SET;
                } else {
                    e->flags |= SFX_FLAG_PAN_CHANGED;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].channel);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->pan = msg->arg.b.b3;
                                e2->flags |= SFX_FLAG_PAN_CHANGED;
                            }
                        }
                    }
                }
                break;
            case SFX_CMD_PAN_ALL:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    e2->pan = msg->arg.b.b3;
                    if (e2->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                        e2->flags |= SFX_FLAG_PAN_SET;
                    } else {
                        e2->flags |= SFX_FLAG_PAN_CHANGED;
                    }
                }
                break;
            case SFX_CMD_FXMIX:
                e->fxMix = msg->arg.b.b3;
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_FXMIX_SET;
                } else {
                    e->flags |= SFX_FLAG_FXMIX_CHANGED;
                    if (e->linkNum != 0) {
                        for (i = 0; i < e->linkNum; i++) {
                            e2 = SFX(e->links[i].channel);
                            if (e2->startNo == e->links[i].startNo) {
                                e2->fxMix = msg->arg.b.b3;
                                e2->flags |= SFX_FLAG_FXMIX_CHANGED;
                            }
                        }
                    }
                }
                break;
            case SFX_CMD_FXMIX_ALL:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    e2->fxMix = msg->arg.b.b3;
                    if (e2->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                        e2->flags |= SFX_FLAG_FXMIX_SET;
                    } else {
                        e2->flags |= SFX_FLAG_FXMIX_CHANGED;
                    }
                }
                break;
            case SFX_CMD_STOP:
                HuSndSeChanStop(e);
                if (e->linkNum != 0) {
                    for (i = 0; i < e->linkNum; i++) {
                        e2 = SFX(e->links[i].channel);
                        if (e2->startNo == e->links[i].startNo) {
                            HuSndSeChanStop(e2);
                        }
                    }
                }
                break;
            case SFX_CMD_STOP_ALL:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    HuSndSeChanStop(SFX(i));
                }
                break;
            case SFX_CMD_FADE_OUT:
                SndSfxWork->fadeTimer = (msg->arg.i <= 0) ? 1 : msg->arg.i;
                SndSfxWork->fadeStep = SND_FADE_FULL / SndSfxWork->fadeTimer;
                SndSfxWork->fadeVol = 0x7F;
                break;
            case SFX_CMD_PAUSE:
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    if (e2->state > SND_STATE_STOPPING) {
                        e2->state = SND_STATE_PAUSED;
                    }
                    if (e2->flags & SFX_FLAG_STOP_ON_PAUSE) {
                        HuSndSeChanStop(e2);
                    }
                }
                SndSfxWork->pauseVol = 0x7E;
                break;
            case SFX_CMD_RESUME:
                SndSfxWork->pauseVol = 0x7F;
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    e2 = SFX(i);
                    if (e2->state == SND_STATE_PAUSED) {
                        e2->state = SND_STATE_PLAYING;
                        e2->flags |= SFX_FLAG_VOL_CHANGED;
                    }
                }
                if (msg->arg.i != 0 && SndSfxWork->fadeTimer <= 0) {
                    SndSfxWork->fadeTimer = -msg->arg.i;
                    SndSfxWork->fadeStep = SND_FADE_FULL / msg->arg.i;
                    SndSfxWork->fadeVol = 0;
                }
                break;
            case SFX_CMD_DISTVOL:
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_DISTVOL_SET;
                } else {
                    e->flags |= SFX_FLAG_VOL_CHANGED;
                }
                e->distVol = msg->arg.b.b3;
                break;
            case SFX_CMD_DISTPAN:
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_DISTPAN_SET;
                } else {
                    e->flags |= SFX_FLAG_PAN_CHANGED;
                }
                e->distPan = msg->arg.b.b3;
                break;
            case SFX_CMD_DISTPITCH:
                if (e->flags & (SFX_FLAG_START | SFX_FLAG_RESERVED)) {
                    e->flags |= SFX_FLAG_DISTPITCH_SET;
                } else {
                    e->flags |= SFX_FLAG_PITCH_CHANGED;
                }
                e->distPitch = msg->arg.f;
                break;
        }
    }
    SndSfxWork->cmdNum = 0;
}

// Stops a channel and its hardware voice.
void HuSndSeChanStop(SfxChannel *channel) {
    s32 state;

    channel->flags = 0;
    channel->state = SND_STATE_NONE;
    if (channel->voiceId >= 0) {
        alSndpSetSound(SndSfxWork->sndp, channel->voiceId);
        state = alSndpGetState(SndSfxWork->sndp);
        if (state == AL_PLAYING) {
            alSndpStop(SndSfxWork->sndp);
            channel->state = state;
        }
    }
}

// Frees a stopped channel's hardware voice once it has gone silent.
void HuSndSeVoiceRelease(SfxChannel *channel) {
    if (channel->voiceId >= 0) {
        alSndpSetSound(SndSfxWork->sndp, channel->voiceId);
        channel->playState = alSndpGetState(SndSfxWork->sndp);
        if (channel->playState == AL_STOPPED) {
            alSndpDeallocate(SndSfxWork->sndp, channel->voiceId);
            channel->voiceId = -1;
        }
    }
}

// Counts the channel if it is busy.
void HuSndSeChanCount(SfxChannel *ch) {
    switch (ch->state) {
        case SND_STATE_PAUSED:
        case SND_STATE_STARTING:
        case SND_STATE_PLAYING:
            SndSfxWork->busyNum++;
            break;
        case SND_STATE_STOPPING:
            if (ch->voiceId < 0) {
                ch->state = SND_STATE_NONE;
            }
            break;
    }
}

// Starts a requested sound once the channels linked to it have finished.
void HuSndSeStartUpdate(SfxChannel *v) {
    SfxInfo *group;
    SfxLink *links;
    SfxChannel *entry;
    s32 count;
    s32 flags;
    s32 i;

    if (!(v->flags & SFX_FLAG_START)) {
        return;
    }
    group = (SfxInfo *)SndSfxWork->soundTbl[v->soundNo];
    if (SndSfxWork->pauseVol < 0x7F && !(group->flags & 1)) {
        return;
    }
    v->state = SND_STATE_STARTING;
    if (v->playState == AL_PLAYING) {
        // The old sound is cut off first; the start is tried again in the next update.
        v->envelope.releaseTime = 4000;
        alSndpStop(SndSfxWork->sndp);
        return;
    }
    if (v->playState == AL_STOPPING || v->partNo > 0) {
        return;
    }
    count = v->linkNum;
    links = v->links;
    if (count != 0) {
        for (i = 0; i < count; i++) {
            entry = &SndSfxWork->channels[links[i].channel];
            if (entry->startNo == links[i].startNo && entry->voiceId >= 0) {
                return;
            }
        }
    }
    flags = 0;
    i = 0;
    if (group->flags & 1) {
        flags |= SFX_FLAG_IGNORE_PAUSE;
    }
    if (group->flags & 2) {
        flags |= SFX_FLAG_STOP_ON_PAUSE;
    }
    // All parts of the sound start together.
    do {
        v->pc = group->parts[v->partNo].script;
        v->wait = 0;
        v->scriptVol = SND_VOL_MAX;
        v->scriptPan = SND_PAN_CENTER;
        v->scriptFxMix = 0;
        v->lfoType = 0;
        v->envData = NULL;
        v->envScale = 1.0f;
        v->keepFlags = 0;
        v->slideF = 0;
        v->loopIdx = 0;
        v->loopCnt[0] = 0;
        v->sp = 0;
        v->randFlags = 0;
        v->modMask = 0;
        if (!(v->flags & SFX_FLAG_VOL_SET)) {
            v->vol = SndSfxWork->defVol;
        }
        if (!(v->flags & SFX_FLAG_PAN_SET)) {
            v->pan = SndSfxWork->defPan;
        }
        if (!(v->flags & SFX_FLAG_PITCH_SET)) {
            v->pitch = SndSfxWork->defPitch;
        }
        if (!(v->flags & SFX_FLAG_FXMIX_SET)) {
            v->fxMix = SndSfxWork->defFxMix;
        }
        if (!(v->flags & SFX_FLAG_DISTVOL_SET)) {
            v->distVol = SND_VOL_MAX;
        }
        if (!(v->flags & SFX_FLAG_DISTPAN_SET)) {
            v->distPan = SND_PAN_CENTER;
        }
        if (!(v->flags & SFX_FLAG_DISTPITCH_SET)) {
            v->distPitch = 1.0f;
        }
        v->unkAC = -1.0f;
        v->flags = flags;
        v->state = SND_STATE_PLAYING;
        for (; i < count; i++) {
            v = &SndSfxWork->channels[links[i].channel];
            if (v->startNo == links[i].startNo) {
                break;
            }
        }
        i++;
    } while (i <= count);
}

// Runs a sound effect's script: notes, waits, loops, calls, volume, pan and pitch changes.
void HuSndSeScriptExec(SfxChannel *e) {
    u8 *p;
    u8 *op;
    u8 *cnt;
    s8 i;
    u16 bit;

    if (e->flags & SFX_FLAG_NOTE_ON) {
        return;
    }
    if (e->wait != 0) {
        e->wait--;
        return;
    }
    p = e->pc;
    while (e->wait == 0) {
        op = p++;
        if (!(*op & 0x80)) {
            e->wait = HuSndSeScriptReadVar((VarLenReader *)&p);
        }
        switch (*op & 0x7F) {
            case SFX_OP_LOOP:
                // Count and 16 bit offset follow. Up to three loops can be nested; a loop is known by its place in the script. Count 0 is skipped.
                cnt = &e->loopCnt[e->loopIdx];
                if (*cnt != 0) {
                    if (((u32)p & 0xFFFF) != e->loopPc[e->loopIdx]) {
                        if (e->loopIdx == 2) {
                            p += 3;
                            break;
                        }
                        e->loopIdx++;
                        cnt = &e->loopCnt[e->loopIdx];
                        *cnt = 0;
                    } else if (*cnt == 1) {
                        (*cnt)--;
                        if (e->loopIdx != 0) {
                            e->loopIdx--;
                        }
                        p += 3;
                        break;
                    } else {
                        (*cnt)--;
                    }
                }
                if (*cnt == 0) {
                    if (*p == 0) {
                        p += 3;
                        break;
                    }
                    *cnt = *p;
                    e->loopPc[e->loopIdx] = (u16)(u32)p;
                }
                p++;
                p = op + (s16)((p[0] << 8) | p[1]);
                break;
            case SFX_OP_JUMP:
                p = op + ((p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]);
                break;
            case SFX_OP_CALL: {
                s32 off = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];

                p += 4;
                if (e->sp < 2) {
                    e->stack[e->sp++] = p;
                    p = op + off;
                }
                break;
            }
            case SFX_OP_NOTE:
                // A sample with bit 15 (below 0) waits here until the voice is silent.
                if (e->sampleNo < 0 && ((e->flags & SFX_FLAG_NOTE_ON) || e->playState != AL_STOPPED)) {
                    p = op;
                    e->wait = 1;
                    break;
                }
                e->scriptPitch = (p[0] << 8) | p[1];
                p += 2;
                e->flags |= SFX_FLAG_NOTE_ON;
                if (e->keepFlags & SFX_KEEP_SLIDE) {
                    e->keepFlags &= ~SFX_KEEP_SLIDE;
                } else {
                    e->slideF = 0;
                }
                if (e->modMask != 0) {
                    for (i = 0; i < 3; i++) {
                        bit = 1 << i;
                        if (bit & e->modMask) {
                            if (e->mods[i].type & SFX_MOD_KEEP) {
                                e->mods[i].type &= ~SFX_MOD_KEEP;
                            } else {
                                e->modMask &= ~bit;
                            }
                        }
                    }
                }
                break;
            case SFX_OP_NOTE_OFF:
                e->flags |= SFX_FLAG_NOTE_OFF;
                break;
            case SFX_OP_SAMPLE:
                e->sampleNo = (p[0] << 8) | p[1];
                p += 2;
                e->flags = (e->flags & ~(SFX_FLAG_ENVELOPE | SFX_FLAG_RATE)) | SFX_FLAG_SAMPLE;
                break;
            case SFX_OP_SAMPLE_WAIT:
                e->sampleNo = ((p[0] << 8) | p[1]) | 0x8000;
                p += 2;
                e->flags = (e->flags & ~(SFX_FLAG_ENVELOPE | SFX_FLAG_RATE)) | SFX_FLAG_SAMPLE;
                break;
            case SFX_OP_VOL:
                e->scriptVol = *p++ & 0x7F;
                e->flags |= SFX_FLAG_VOL_CHANGED;
                break;
            case SFX_OP_VOL_ADD:
                i = *p++;
                e->scriptVol += i;
                if (e->scriptVol < 0) {
                    if (i < 0) {
                        e->scriptVol = 0;
                    } else {
                        e->scriptVol = 0x7F;
                    }
                }
                e->flags |= SFX_FLAG_VOL_CHANGED;
                break;
            case SFX_OP_PAN:
                e->scriptPan = *p++ & 0x7F;
                e->flags |= SFX_FLAG_PAN_CHANGED;
                break;
            case SFX_OP_PAN_ADD:
                i = *p++;
                e->scriptPan += i;
                if (e->scriptPan < 0) {
                    if (i < 0) {
                        e->scriptPan = 0;
                    } else {
                        e->scriptPan = 0x7F;
                    }
                }
                e->flags |= SFX_FLAG_PAN_CHANGED;
                break;
            case SFX_OP_PITCH:
                e->scriptPitch = (p[0] << 8) | p[1];
                p += 2;
                e->flags |= SFX_FLAG_PITCH_CHANGED;
                break;
            case SFX_OP_PITCH_ADD:
                e->scriptPitch += (p[0] << 8) | p[1];
                p += 2;
                e->flags |= SFX_FLAG_PITCH_CHANGED;
                break;
            case SFX_OP_FXMIX:
                e->scriptFxMix = *p++ & 0x7F;
                e->flags |= SFX_FLAG_FXMIX_CHANGED;
                break;
            case SFX_OP_LFO:
                e->lfoType = p[0];
                e->lfoRate = p[1];
                e->lfoDelay = (p[2] << 8) | p[3];
                e->lfoDepth = 0;
                e->lfoUnk77 = 0;
                e->lfoActive = 0;
                p += 4;
                break;
            case SFX_OP_LFO_DEPTH:
                e->lfoDepth = (p[0] << 8) | p[1];
                p += 2;
                break;
            case SFX_OP_SLIDE:
                e->slideF = p[0];
                e->slideAmount = (p[1] << 8) | p[2];
                e->slideLength = (p[3] << 8) | p[4];
                e->slideTimer = 0;
                e->keepFlags |= SFX_KEEP_SLIDE;
                p += 5;
                break;
            case SFX_OP_ENV:
                if (SndSfxWork->envTbl != NULL) {
                    e->envData = SndSfxWork->envTbl[p[0]];
                    e->envDelay = (p[1] << 8) | p[2];
                    e->envWait = -1;
                }
                p += 3;
                break;
            case SFX_OP_ENV_SCALE:
                e->envScale = ((p[0] << 8) | p[1]) / 100.0f;
                p += 2;
                break;
            case SFX_OP_ENV_OFF:
                e->envData = 0;
                break;
            case SFX_OP_ATTACK_VOL:
                e->envelope.attackVolume = *p++ & 0x7F;
                if (e->flags & SFX_FLAG_SAMPLE) {
                    e->flags |= SFX_FLAG_ATTACK_VOL;
                }
                break;
            case SFX_OP_DECAY_VOL:
                e->envelope.decayVolume = *p++ & 0x7F;
                if (e->flags & SFX_FLAG_SAMPLE) {
                    e->flags |= SFX_FLAG_DECAY_VOL;
                }
                break;
            case SFX_OP_ATTACK_TIME:
                e->envelope.attackTime = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
                p += 4;
                if (e->flags & SFX_FLAG_SAMPLE) {
                    e->flags |= SFX_FLAG_ATTACK_TIME;
                }
                break;
            case SFX_OP_DECAY_TIME:
                e->envelope.decayTime = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
                p += 4;
                if (e->flags & SFX_FLAG_SAMPLE) {
                    e->flags |= SFX_FLAG_DECAY_TIME;
                }
                break;
            case SFX_OP_RELEASE_TIME:
                if (e->sampleNo < 0) {
                    e->envelope.releaseTime = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
                    if (e->flags & SFX_FLAG_SAMPLE) {
                        e->flags |= SFX_FLAG_RELEASE_TIME;
                    }
                }
                p += 4;
                break;
            case SFX_OP_RATE:
                bit = (p[0] << 8) | p[1];
                p += 2;
                e->basePitch = (f32)bit / (f32)HuSndConfigGet()->outputFrequency;
                if (e->flags & SFX_FLAG_SAMPLE) {
                    e->flags |= SFX_FLAG_RATE;
                }
                break;
            case SFX_OP_VOL_RAND:
                e->volRandMin = p[0];
                e->volRandMax = p[1];
                e->volRandTime = p[2];
                e->randFlags |= SFX_RAND_VOL;
                p += 3;
                break;
            case SFX_OP_VOL_RAND_OFF:
                e->randFlags &= ~SFX_RAND_VOL;
                break;
            case SFX_OP_PAN_RAND:
                e->panRandMin = p[0];
                e->panRandMax = p[1];
                e->panRandTime = p[2];
                e->randFlags |= SFX_RAND_PAN;
                p += 3;
                break;
            case SFX_OP_PAN_RAND_OFF:
                e->randFlags &= ~SFX_RAND_PAN;
                break;
            case SFX_OP_PITCH_RAND:
                e->pitchRandMin = (p[0] << 8) | p[1];
                e->pitchRandMax = (p[2] << 8) | p[3];
                e->pitchRandTime = p[4];
                e->randFlags |= SFX_RAND_PITCH;
                p += 5;
                break;
            case SFX_OP_PITCH_RAND_OFF:
                e->randFlags &= ~SFX_RAND_PITCH;
                break;
            case SFX_OP_MOD_CLEAR:
                i = *p++;
                e->mods[i].value = 0;
                break;
            case SFX_OP_MOD_SET:
                i = p[0];
                e->mods[i].value = (p[1] << 8) | p[2];
                p += 3;
                break;
            case SFX_OP_MOD_ADD:
                i = p[0];
                e->mods[i].value += (p[1] << 8) | p[2];
                p += 3;
                break;
            case SFX_OP_MOD_VOL:
                i = *p++;
                e->mods[i].type = SFX_MOD_KEEP | SFX_MOD_VOL;
                e->modMask |= 1 << i;
                break;
            case SFX_OP_MOD_PAN:
                i = *p++;
                e->mods[i].type = SFX_MOD_KEEP | SFX_MOD_PAN;
                e->modMask |= 1 << i;
                break;
            case SFX_OP_MOD_PITCH:
                i = *p++;
                e->mods[i].type = SFX_MOD_KEEP | SFX_MOD_PITCH;
                e->modMask |= 1 << i;
                break;
            case SFX_OP_WAIT:
                break;
            case SFX_OP_END:
                // At the end of a called part the script goes on after the call.
                if (e->sp != 0) {
                    p = e->stack[--e->sp];
                    e->wait = 0;
                    break;
                }
                if (e->sampleNo < 0 && ((e->flags & SFX_FLAG_NOTE_ON) || e->playState != AL_STOPPED)) {
                    p = op;
                    e->wait = 1;
                    break;
                }
            default:
                e->flags |= SFX_FLAG_END;
                e->wait = 1;
                break;
        }
    }
    e->pc = p;
    e->wait--;
}

// Reads a variable length number from a sound script.
s32 HuSndSeScriptReadVar(VarLenReader *reader) {
    s32 value = 0;
    s32 c;

    for (c = *reader->cur++; c & 0x80; c = *reader->cur++) {
        value = ((c & 0x7F) | value) << 7;
    }
    return value + c;
}

// Returns the next value of a channel's low frequency oscillator.
f32 HuSndSeLfoUpdate(SfxChannel *lfo) {
    f32 v;
    f32 half;

    if (lfo->lfoType == SFX_LFO_NONE) {
        return 0.0f;
    }
    if (lfo->flags & SFX_FLAG_NOTE_ON) {
        switch (lfo->lfoType) {
            case SFX_LFO_SQUARE:
                lfo->lfoPhase = 1;
                lfo->lfoPeriod = 0x105 - lfo->lfoRate;
                break;
            case SFX_LFO_TRIANGLE:
                lfo->lfoPhase = 0;
            case SFX_LFO_SINE:
            case SFX_LFO_SAW:
                lfo->lfoPeriod = 0x105 - lfo->lfoRate;
                break;
            case SFX_LFO_RANDOM:
                lfo->lfoPeriod = (0x105 - lfo->lfoRate) / 2;
                lfo->lfoRand = 0.0f;
                break;
        }
        lfo->lfoTime = 0;
        lfo->lfoDelayInit = lfo->lfoDelay;
        lfo->lfoActive = 1;
    }
    if (lfo->lfoActive == 0) {
        return 0.0f;
    }
    if (lfo->lfoDelay != 0) {
        lfo->lfoDelay--;
        return 0.0f;
    }
    switch (lfo->lfoType) {
        case SFX_LFO_SINE:
            if (lfo->lfoTime >= lfo->lfoPeriod) {
                lfo->lfoTime = 0;
            }
            v = (f32)lfo->lfoTime / (f32)lfo->lfoPeriod;
            v = sinf(v * 6.2831855f);
            break;
        case SFX_LFO_TRIANGLE:
            if (lfo->lfoTime >= lfo->lfoPeriod / 4) {
                lfo->lfoPhase++;
                if (lfo->lfoPhase >= 4) {
                    lfo->lfoPhase = 0;
                }
                lfo->lfoTime = 0;
            }
            v = (f32)lfo->lfoTime / (f32)(lfo->lfoPeriod / 4);
            switch (lfo->lfoPhase) {
                case 1:
                    v = 1.0f - v;
                    break;
                case 3:
                    v = 1.0f - v;
                case 2:
                    v = -v;
                    break;
            }
            break;
        case SFX_LFO_SAW:
            if (lfo->lfoTime > lfo->lfoPeriod) {
                lfo->lfoTime = 0;
            }
            half = (f32)lfo->lfoPeriod / 2.0f;
            v = ((f32)lfo->lfoTime - half) / half;
            break;
        case SFX_LFO_SQUARE:
            if (lfo->lfoTime >= lfo->lfoPeriod) {
                lfo->lfoTime = 0;
                lfo->lfoPhase *= -1;
            }
            v = lfo->lfoPhase;
            break;
        case SFX_LFO_RANDOM:
            if (lfo->lfoTime >= lfo->lfoPeriod) {
                lfo->lfoTime = 0;
                lfo->lfoRand = (100 - guRandom() % 201) / 100.0f;
            }
            v = lfo->lfoRand;
            break;
    }
    lfo->lfoTime += 2;
    return v;
}

// Adds up the pitch changes: LFO, slide, envelope, random and modifiers. scale is the current LFO value, which is multiplied by the depth.
void HuSndSePitchUpdate(SfxChannel *v, f32 scale) {
    f32 pitch = 0.0f;
    s32 i;
    s32 n;

    if (v->flags & SFX_FLAG_NOTE_ON) {
        v->modPitch = 0;
    }
    if (v->lfoDepth != 0) {
        pitch = v->lfoDepth * scale + 1e-05f;
    }
    if (v->slideF == 1) {
        if (v->slideTimer >= v->slideLength) {
            v->slideF = 0;
            v->scriptPitch += v->slideAmount;
            // The tiny amount makes sure that the pitch is sent even if the sum is 0.
            pitch += 1e-05f;
        } else {
            pitch += (f32)v->slideTimer / (f32)v->slideLength * v->slideAmount;
        }
        v->slideTimer++;
    }
    // The envelope is a list of a time and an amount: a time above 0 holds the pitch at the amount, one below 0 moves on by the amount every step, -0x80 ends it and 0 begins again.
    if (v->envData != NULL) {
        if (v->flags & SFX_FLAG_NOTE_ON) {
            v->envWait = v->envDelay;
            v->envPtr = v->envData;
            v->envCount = 0;
            v->envHold = 0;
            v->envStep = 0;
        }
        if (v->envWait >= 0) {
            if (v->envWait != 0) {
                v->envWait--;
            } else {
                if (v->envCount == 0) {
                    if ((v->envCount = *v->envPtr++) == 0) {
                        v->envPtr = v->envData;
                        v->envCount = *v->envPtr++;
                        v->envHold = 0;
                    }
                    if (v->envCount == -0x80) {
                        if (v->envStep == v->envHold) {
                            v->scriptPitch += v->envStep;
                        } else {
                            v->scriptPitch += v->envHold;
                        }
                        v->envWait = -1;
                        v->envCount = 0;
                    } else {
                        v->envStep = ((v->envPtr[0] << 8) | v->envPtr[1]) * v->envScale;
                        v->envPtr += 2;
                        if (v->envCount < 0) {
                            v->envHold += v->envStep;
                        }
                        if (v->envCount > 0) {
                            v->envHold = v->envStep;
                        }
                        if (v->envCount == 0) {
                            v->envData = NULL;
                        }
                    }
                }
                if (v->envCount > 0) {
                    v->envCount--;
                    pitch += v->envStep;
                }
                if (v->envCount < 0) {
                    v->envCount++;
                    pitch += v->envHold;
                }
                pitch += 1e-05f;
            }
        }
    }
    if (v->randFlags & SFX_RAND_PITCH) {
        v->pitchRandTimer--;
        if ((v->flags & SFX_FLAG_NOTE_ON) || (v->pitchRandTimer == 0 && v->pitchRandTime != 0)) {
            v->pitchRandTimer = v->pitchRandTime;
            n = v->pitchRandMax - v->pitchRandMin + 1;
            v->pitchRandValue = guRandom() % n + v->pitchRandMin;
        }
        pitch += v->pitchRandValue + 1e-05f;
    }
    if (v->modMask != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->modMask) && v->mods[i].type == SFX_MOD_PITCH) {
                pitch += v->mods[i].value + 1e-05f;
            }
        }
    }
    if (pitch != 0.0f) {
        v->modPitch = pitch;
        v->flags |= SFX_FLAG_PITCH_CHANGED;
    }
}

// Applies random pan and pan modifiers.
void HuSndSePanModUpdate(SfxChannel *v) {
    s32 sum = 0;
    s32 found = 0;
    s32 i;
    s32 n;

    if (v->flags & SFX_FLAG_NOTE_ON) {
        v->modPan = 0;
    }
    if (v->randFlags & SFX_RAND_PAN) {
        v->panRandTimer--;
        if ((v->flags & SFX_FLAG_NOTE_ON) || (v->panRandTimer == 0 && v->panRandTime != 0)) {
            v->panRandTimer = v->panRandTime;
            n = v->panRandMax - v->panRandMin + 1;
            v->scriptPan = v->panRandMin + guRandom() % n;
            v->flags |= SFX_FLAG_PAN_CHANGED;
        }
    }
    if (v->modMask != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->modMask) && v->mods[i].type == SFX_MOD_PAN) {
                sum += v->mods[i].value;
                found = 1;
            }
        }
    }
    if (found) {
        v->modPan = sum;
        v->flags |= SFX_FLAG_PAN_CHANGED;
    }
}

// Applies random volume and volume modifiers.
void HuSndSeVolModUpdate(SfxChannel *v) {
    s32 sum = 0;
    s32 found = 0;
    s32 i;
    s32 n;

    if (v->flags & SFX_FLAG_NOTE_ON) {
        v->modVol = 0;
    }
    if (v->randFlags & SFX_RAND_VOL) {
        v->volRandTimer--;
        if ((v->flags & SFX_FLAG_NOTE_ON) || (v->volRandTimer == 0 && v->volRandTime != 0)) {
            v->volRandTimer = v->volRandTime;
            n = v->volRandMax - v->volRandMin + 1;
            v->scriptVol = v->volRandMin + guRandom() % n;
            v->flags |= SFX_FLAG_VOL_CHANGED;
        }
    }
    if (v->modMask != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->modMask) && v->mods[i].type == SFX_MOD_VOL) {
                sum += v->mods[i].value;
                found = 1;
            }
        }
    }
    if (found) {
        v->modVol = sum;
        v->flags |= SFX_FLAG_VOL_CHANGED;
    }
}

// Gets a hardware voice for a starting sound and updates it, or releases it when the script ends.
void HuSndSeVoiceUpdate(SfxChannel *v) {
    s32 start;
    s32 rate;
    s16 id;

    if (v->flags & SFX_FLAG_END) {
        switch (v->playState) {
            case AL_PLAYING:
                v->envelope.releaseTime = 4000;
                alSndpStop(SndSfxWork->sndp);
            case AL_STOPPING:
                v->state = SND_STATE_STOPPING;
                break;
            default:
                v->state = SND_STATE_NONE;
                break;
        }
        v->flags = 0;
        return;
    }
    start = 0;
    if (v->flags & SFX_FLAG_NOTE_ON) {
        if (v->playState == AL_STOPPED) {
            start = 1;
            v->flags &= ~SFX_FLAG_NOTE_ON;
        } else if (v->sampleNo >= 0 && v->playState == AL_PLAYING) {
            alSndpStop(SndSfxWork->sndp);
        }
    }
    if (start) {
        if (v->flags & SFX_FLAG_SAMPLE) {
            rate = v->sampleNo & 0x7FFF;
            bcopy(&((SfxSample *)SndSfxWork->samples)[rate], &v->sample.envelope, 0x10);
            if (v->flags & SFX_FLAG_ENVELOPE) {
                if (!(v->flags & SFX_FLAG_ATTACK_VOL)) {
                    v->envelope.attackVolume = v->sample.envelope->attackVolume;
                }
                if (!(v->flags & SFX_FLAG_DECAY_VOL)) {
                    v->envelope.decayVolume = v->sample.envelope->decayVolume;
                }
                if (!(v->flags & SFX_FLAG_ATTACK_TIME)) {
                    v->envelope.attackTime = v->sample.envelope->attackTime;
                }
                if (!(v->flags & SFX_FLAG_DECAY_TIME)) {
                    v->envelope.decayTime = v->sample.envelope->decayTime;
                }
                if (!(v->flags & SFX_FLAG_RELEASE_TIME)) {
                    v->envelope.releaseTime = v->sample.envelope->releaseTime;
                }
            } else {
                bcopy(v->sample.envelope, &v->envelope, 0x10);
            }
            v->sample.envelope = &v->envelope;
            if (v->sampleNo >= 0) {
                v->envelope.releaseTime = 4000;
            }
            if (!(v->flags & SFX_FLAG_RATE)) {
                rate = v->sample.sampleRate;
                v->basePitch = (f32)rate / (f32)HuSndConfigGet()->outputFrequency;
            }
            v->sample.sampleRate = 0;
            v->flags &= ~(SFX_FLAG_ENVELOPE | SFX_FLAG_SAMPLE | SFX_FLAG_RATE);
        }
        v->voiceId = id = alSndpAllocate(SndSfxWork->sndp, (ALSound *)&v->sample.envelope);
        if (id >= 0) {
            alSndpSetPriority(SndSfxWork->sndp, id, 20);
        }
    }
    HuSndSeVoiceParamSet(v, start);
}

// Sends changed volume, pan, pitch and reverb amount to the hardware voice.
void HuSndSeVoiceParamSet(SfxChannel *v, s32 force) {
    s32 val;
    s32 tmp;
    s32 tmp2;
    s32 tmp3;

    if (v->voiceId >= 0) {
        alSndpSetSound(SndSfxWork->sndp, v->voiceId);
        if ((v->flags & SFX_FLAG_VOL_CHANGED) || force) {
            val = v->modVol + v->scriptVol;
            if (val >= 0x80) {
                val = 0x7F;
            }
            if (val < 0) {
                val = 0;
            }
            // Three more volumes of 0 to 127 are multiplied in, hence 127 * 127 * 127 = 2048383.
            val = val * SndSfxWork->fadeVol * v->vol * v->sample.vol / 2048383;
            val = val * SndSfxWork->masterVol * SndSfxWork->fileVol * v->distVol / 2048383;
            if (!(v->flags & SFX_FLAG_IGNORE_PAUSE)) {
                val = val * SndSfxWork->pauseVol / 127;
            }
            alSndpSetVol(SndSfxWork->sndp, HuSndVolConvert(val));
        }
        if ((v->flags & SFX_FLAG_PAN_CHANGED) || force) {
            val = SND_PAN_CENTER;
            if (!(SndMonoF & 1)) {
                val = v->modPan + v->scriptPan;
                tmp = v->distPan;
                tmp2 = v->pan - SND_PAN_CENTER;
                tmp += tmp2;
                tmp3 = val - SND_PAN_CENTER;
                val = tmp + tmp3;
                if (val < 0) {
                    val = 0;
                }
                if (val >= 0x80) {
                    val = 0x7F;
                }
            }
            alSndpSetPan(SndSfxWork->sndp, val);
        }
        if ((v->flags & SFX_FLAG_PITCH_CHANGED) || force) {
            val = v->pitch + v->modPitch;
            alSndpSetPitch(SndSfxWork->sndp, alCents2Ratio(val + v->scriptPitch) * v->basePitch * v->distPitch);
        }
        if ((v->flags & SFX_FLAG_FXMIX_CHANGED) || force) {
            if (v->scriptFxMix != 0) {
                val = v->scriptFxMix;
            } else {
                val = v->fxMix;
            }
            alSndpSetFXMix(SndSfxWork->sndp, val);
        }
        if (force && v->playState == AL_STOPPED) {
            alSndpPlay(SndSfxWork->sndp);
        }
        if (v->flags & SFX_FLAG_NOTE_OFF) {
            alSndpStop(SndSfxWork->sndp);
        }
        v->flags &= ~(SFX_FLAG_NOTE_OFF | SFX_FLAG_VOL_CHANGED | SFX_FLAG_PAN_CHANGED | SFX_FLAG_FXMIX_CHANGED | SFX_FLAG_PITCH_CHANGED);
    }
}

// Lowers the volume in steps while effects are being paused.
void HuSndSePauseRampStep(void) {
    switch (SndSfxWork->pauseVol) {
        case 0x7e:
            SndSfxWork->pauseVol = 0x40;
            break;
        case 0x40:
            SndSfxWork->pauseVol = 10;
            break;
        case 10:
            SndSfxWork->pauseVol = 0;
            break;
        case 0:
            SndSfxWork->pauseVol = -1;
            break;
    }
}

// Steps the fade of all sound effects. They are stopped when a fade out ends.
void HuSndSeFadeUpdate(void) {
    s32 i;
    SfxChannel *entry;

    if (SndSfxWork->fadeTimer > 0) {
        if (--SndSfxWork->fadeTimer != 0) {
            i = (SndSfxWork->fadeStep * SndSfxWork->fadeTimer) >> 24;
            if (i != SndSfxWork->fadeVol) {
                SndSfxWork->fadeVol = i;
                for (i = 0; i < SndSfxWork->channelNum; i++) {
                    entry = &SndSfxWork->channels[i];
                    if (entry->state == SND_STATE_PLAYING) {
                        entry->flags |= SFX_FLAG_VOL_CHANGED;
                    }
                }
            }
        } else {
            for (i = 0; i < SndSfxWork->channelNum; i++) {
                HuSndSeChanStop(&SndSfxWork->channels[i]);
            }
            SndSfxWork->fadeVol = 0x7F;
        }
    }
    if (SndSfxWork->fadeTimer < 0) {
        if (++SndSfxWork->fadeTimer != 0) {
            i = 0x7F - ((-SndSfxWork->fadeTimer * SndSfxWork->fadeStep) >> 24);
        } else {
            i = 0x7F;
        }
        if (i != SndSfxWork->fadeVol) {
            SndSfxWork->fadeVol = i;
            for (i = 0; i < SndSfxWork->channelNum; i++) {
                entry = &SndSfxWork->channels[i];
                if (entry->state == SND_STATE_PLAYING) {
                    entry->flags |= SFX_FLAG_VOL_CHANGED;
                }
            }
        }
    }
}

// Loads the SBF0 tables and creates the channels and the hardware sound player.
s32 HuSndSeInit(void *config, void *heap, s32 count, s8 fileVol) {
    HuAudSettings *init = config;
    SfxTblHeader *hdr = init->headerBuf;
    HuSndpConfig c;
    s32 size;

    if (count == 0) {
        SndSfxWork = NULL;
        return 0;
    }
    if ((SndSfxWork = HuSndAlloc(sizeof(SfxWork))) == NULL) {
        return 1;
    }
    bzero(SndSfxWork, sizeof(SfxWork));
    HuSndRomRead(hdr, (s32)init->sbf + 0x40, 0x34, 0);
    if (HuSndSeSampleTblLoad((s32)init->sbf, hdr) != 0) {
        return 2;
    }
    if (HuSndSeTblLoad((s32)init->sbf, hdr) != 0) {
        return 3;
    }
    if (HuSndSeEnvTblLoad((s32)init->sbf, hdr) != 0) {
        return 4;
    }
    size = init->fxChannelNum * sizeof(SfxChannel);
    if ((SndSfxWork->channels = HuSndAlloc(size)) == NULL) {
        return 5;
    }
    bzero(SndSfxWork->channels, size);
    c.maxSounds = init->fxChannelNum;
    c.maxEvents = init->fxEventNum;
    c.heap = heap;
    if ((SndSfxWork->sndp = HuSndAlloc(0x54)) == NULL) {
        return 6;
    }
    HuSndpNew(SndSfxWork->sndp, &c);
    SndSfxWork->channelNum = init->fxChannelNum;
    SndSfxWork->soundNum = count;
    SndSfxWork->fileVol = fileVol;
    SndSfxWork->defPan = SND_PAN_CENTER;
    SndSfxWork->masterVol = SndSfxWork->fadeVol = SndSfxWork->pauseVol = SndSfxWork->defVol = 0x7F;
    SndSfxWork->nearDist = 50.0f;
    SndSfxWork->farDist = 500.0f;
    SndSfxWork->unk44A = 10;
    SndSfxWork->soundSpeed = 1224.0f;
    SndSfxWork->unk450 = 1.0f;
    for (size = 0; size < SndSfxWork->channelNum; size++) {
        SndSfxWork->channels[size].voiceId = -1;
    }
    return 0;
}

// Queues a sound effect command.
void HuSndSeCmdPush(s32 voiceSlot, s32 cmdType, s32 cmdArg) {
    u32 mask;
    SfxCmd *cmd;

    mask = osSetIntMask(OS_IM_NONE);
    cmd = &SndSfxWork->cmds[SndSfxWork->cmdNum];
    cmd->type = cmdType;
    cmd->slot = voiceSlot;
    cmd->arg.i = cmdArg;
    if (++SndSfxWork->cmdNum >= 128) {
        HuSndStub(0, 0x200);
        SndSfxWork->cmdNum = 0;
    }
    osSetIntMask(mask);
}

// Queues a sound effect command with a float argument.
void HuSndSeCmdPushF(s32 voiceSlot, s32 cmdType, f32 cmdArg) {
    u32 mask;
    SfxCmd *cmd;

    mask = osSetIntMask(OS_IM_NONE);
    cmd = &SndSfxWork->cmds[SndSfxWork->cmdNum];
    cmd->type = cmdType;
    cmd->slot = voiceSlot;
    cmd->arg.f = cmdArg;
    if (++SndSfxWork->cmdNum >= 128) {
        HuSndStub(0, 0x200);
        SndSfxWork->cmdNum = 0;
    }
    osSetIntMask(mask);
}

// Per-frame sound effect update.
void HuSndSeUpdate(void) {
    s32 i;
    SfxChannel *entry;

    if (SndSfxWork == NULL || SndSfxWork->busyF != 0) {
        return;
    }
    SndSfxWork->busyF = 1;
    SndSfxWork->busyNum = 0;
    HuSndSeCmdExec();
    HuSndSePauseRampStep();
    for (i = 0; i < SndSfxWork->channelNum; i++) {
        entry = &SndSfxWork->channels[i];
        HuSndSeVoiceRelease(entry);
        HuSndSeStartUpdate(entry);
        HuSndSeChanCount(entry);
        if (entry->state != SND_STATE_PLAYING) {
            if (entry->state == SND_STATE_PAUSED) {
                if (SndSfxWork->pauseVol >= 0) {
                    entry->flags |= SFX_FLAG_VOL_CHANGED;
                    HuSndSeVoiceParamSet(entry, 0);
                }
            }
        } else {
            HuSndSeScriptExec(entry);
            HuSndSePitchUpdate(entry, HuSndSeLfoUpdate(entry));
            HuSndSePanModUpdate(entry);
            HuSndSeVolModUpdate(entry);
            HuSndSeVoiceUpdate(entry);
            if (entry->state < SND_STATE_PAUSED) {
                SndSfxWork->busyNum--;
            }
        }
    }
    if (SndSfxWork->pauseVol == 0x7F) {
        HuSndSeFadeUpdate();
    }
    SndSfxWork->busyF = 0;
}

// Stops every hardware voice and removes the sound player.
void HuSndSeVoicesStop(void) {
    SfxChannel *entry;
    s32 i;

    if (SndSfxWork != NULL) {
        for (i = 0; i < SndSfxWork->channelNum; i++) {
            entry = &SndSfxWork->channels[i];
            if (entry->voiceId >= 0) {
                alSndpSetSound(SndSfxWork->sndp, entry->voiceId);
                alSndpStop(SndSfxWork->sndp);
            }
        }
        alSndpDelete(SndSfxWork->sndp);
    }
}

// Returns the sound effect driver's work area.
SfxWork *HuSndSeWorkGet(void) {
    return SndSfxWork;
}

// Forgets the sound effect driver's work area.
void HuSndSeWorkClear(void) {
    SndSfxWork = NULL;
}

// Plays a sound effect with default settings. Returns its channel.
s32 HuSndSePlay(s32 soundNo) {
    return HuSndSePlayEx(soundNo, NULL);
}

// Plays a sound effect with optional settings. A sound with several parts takes several linked channels.
s32 HuSndSePlayEx(s32 soundNo, SfxPlayArgs *params) {
    s32 ids[4];
    SfxWork *audio;
    SfxChannel *entry;
    SfxInfo *info;
    s32 mode;
    s32 i;
    s32 n;
    s32 id;

    audio = HuSndSeWorkGet();
    if (audio == NULL) {
        return 0;
    }
    if (soundNo >= audio->soundNum) {
        return -1;
    }
    info = (SfxInfo *)audio->soundTbl[soundNo];
    if (info == NULL) {
        return -1;
    }
    id = -1;
    if (params != NULL && (params->flags & 0x100)) {
        id = params->channel;
    }
    mode = 0;
    if (params != NULL && (params->flags & 0x200)) {
        mode = params->group;
    }
    ids[0] = HuSndSeChanAlloc(soundNo, 0, id, mode);
    if (ids[0] < 0) {
        return -1;
    }
    HuSndSeChanSetup(soundNo, ids[0], 0xFF, params);
    entry = &audio->channels[ids[0]];
    n = 0;
    for (i = info->partNum - 1; i > 0; i--) {
        id = ids[i] = HuSndSeChanAlloc(soundNo, i, -1, mode);
        if (id >= 0) {
            HuSndSeChanSetup(soundNo, id, info->priority, params);
            entry->links[n].channel = id;
            entry->links[n].startNo = audio->channels[id].startNo;
            n++;
        }
    }
    entry->priority = info->priority;
    for (i = info->partNum - 1; i > 0; i--) {
        if (ids[i] >= 0) {
            HuSndSeCmdPush(ids[i], SFX_CMD_PLAY, i);
        }
    }
    HuSndSeCmdPush(ids[0], SFX_CMD_PLAY, n * 16);
    return ids[0];
}

// Chooses a channel: a free one, else one it has the priority to take over. Returns -1 if none. mode selects a player's group of channels.
s32 HuSndSeChanAlloc(s32 soundNo, s32 partNo, s32 id, s32 mode) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxInfo *info = (SfxInfo *)audio->soundTbl[soundNo];
    u32 mask = info->parts[partNo].chanMask;
    SfxChannelList freeList;
    SfxChannelList sameList;
    SfxChannelList otherList;
    SfxChannel *e;
    s32 count;
    s32 i;
    s32 j;
    u32 best;

    if (id >= 0) {
        if (id < audio->channelNum) {
            e = &audio->channels[id];
            if (e->state >= SND_STATE_PAUSED && info->priority < (u8)e->priority) {
                return -1;
            }
            return id;
        }
        return -1;
    }
    // Bit mask of the channels that the part may use.
    if (mode != 0) {
        j = (mode - 1) * (info->parts[partNo].groupShift & 0xF);
        mask <<= j;
    }
    freeList.n = sameList.n = otherList.n = 0;
    i = ((mask & 0x1F) == 0) ? 5 : 0;
    count = 0;
    for (; i < audio->channelNum && mask != 0; i++) {
        j = 1 << i;
        if (mask & j) {
            e = &audio->channels[i];
            if (e->state >= SND_STATE_PAUSED) {
                if (e->soundNo == soundNo) {
                    sameList.ids[sameList.n++] = i;
                } else {
                    otherList.ids[otherList.n++] = i;
                }
            } else {
                freeList.ids[freeList.n++] = i;
            }
            count++;
            mask &= ~j;
        }
    }
    // The same sound requested twice at once is played only once.
    if (count >= 2) {
        for (j = 0; j < sameList.n; j++) {
            e = &audio->channels[sameList.ids[j]];
            if (e->state == SND_STATE_STARTING && e->soundNo == soundNo) {
                return -1;
            }
        }
    }
    // Order of choice: a free channel, the oldest other sound that is not more important, the oldest copy of the same sound.
    if (freeList.n != 0) {
        return freeList.ids[0];
    }
    if (otherList.n != 0) {
        if (otherList.n == 1) {
            i = otherList.ids[0];
            if (info->priority >= (u8)audio->channels[i].priority) {
                return i;
            }
        } else {
            for (i = 0; i < otherList.n - 1; i++) {
                best = audio->channels[otherList.ids[i]].startNo;
                for (j = i + 1; j < otherList.n; j++) {
                    e = &audio->channels[otherList.ids[j]];
                    if (e->startNo < best) {
                        best = e->startNo;
                        mask = otherList.ids[i];
                        otherList.ids[i] = otherList.ids[j];
                        otherList.ids[j] = mask;
                    }
                }
            }
            for (j = 0; j < otherList.n; j++) {
                i = otherList.ids[j];
                if (info->priority >= (u8)audio->channels[i].priority) {
                    return i;
                }
            }
        }
    }
    if (sameList.n != 0) {
        best = audio->channels[sameList.ids[0]].startNo;
        i = 0;
        for (j = 1; j < sameList.n; j++) {
            e = &audio->channels[sameList.ids[j]];
            if (e->startNo < best) {
                best = e->startNo;
                i = j;
            }
        }
        return sameList.ids[i];
    }
    return -1;
}

// Prepares a channel for a sound and applies the optional settings.
void HuSndSeChanSetup(s32 soundNo, s32 slot, u8 priority, SfxPlayArgs *params) {
    SfxFxParams fx;
    SfxWork *audio;
    SfxChannel *entry;

    audio = HuSndSeWorkGet();
    HuSndSeCmdPush(slot, SFX_CMD_RESERVE, 0);
    entry = &audio->channels[slot];
    entry->state = SND_STATE_STARTING;
    entry->soundNo = soundNo;
    entry->startNo = audio->startCount++;
    entry->priority = priority;
    entry->linkNum = 0;
    entry->unkA4 = entry->unkA8 = 0.0f;
    if (params != NULL) {
        if (params->flags & 1) {
            entry->vol = params->vol;
            HuSndSeCmdPush(slot, SFX_CMD_VOL, params->vol);
        }
        if (params->flags & 2) {
            entry->pan = params->pan;
            HuSndSeCmdPush(slot, SFX_CMD_PAN, params->pan);
        }
        if (params->flags & 4) {
            entry->pitch = params->pitch;
            HuSndSeCmdPush(slot, SFX_CMD_PITCH, params->pitch);
        }
        if (params->flags & 8) {
            entry->fxMix = params->fxMix;
            HuSndSeCmdPush(slot, SFX_CMD_FXMIX, params->fxMix);
        }
        fx.flags = 0;
        if (params->flags & 0x20) {
            fx.flags = 2;
            fx.distance = params->distance;
        }
        if (params->flags & 0x10) {
            fx.flags |= 1;
            fx.angle = params->angle;
        }
        if (params->flags & 0x40) {
            fx.flags |= 0x10;
            fx.unk0C = params->unk24;
        }
        if (params->flags & 0x80) {
            fx.flags |= 0x20;
            fx.unk10 = params->unk28;
        }
        if (fx.flags & 0x33) {
            HuSndSe3DApply(slot, &fx);
        }
    }
}

// Returns the number of sound effects.
s16 HuSndSeNumGet(void) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->soundNum;
}

// Returns how many channels are busy.
s32 HuSndSeBusyNumGet(void) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->busyNum;
}

// Returns a channel's state (below 2 means it is not playing).
s32 HuSndSeStateGet(s32 channel) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->channels[channel].state;
}

// Returns the channel playing the sound, or -1.
s32 HuSndSeChanFind(s32 soundNo) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxChannel *entry;
    s32 i;

    if (audio == NULL) {
        return 0;
    }
    for (i = 0; i < audio->channelNum; i++) {
        entry = &audio->channels[i];
        if (entry->state >= SND_STATE_PAUSED && entry->soundNo == soundNo && entry->partNo == 0) {
            return i;
        }
    }
    return -1;
}

// Fourth byte of a sound effect in the table. Nothing calls it.
u8 HuSndSeTblByte3Get(s32 soundNo) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->soundTbl[soundNo][3];
}

// Returns the default volume, pitch, pan and reverb amount.
void HuSndSeDefaultGet(SfxDefaults *defaults) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        defaults->vol = audio->defVol;
        defaults->pitch = audio->defPitch;
        defaults->pan = audio->defPan;
        defaults->fxMix = audio->defFxMix;
    }
}

// Sets the defaults named by the flags.
void HuSndSeDefaultSet(SfxDefaults *defaults) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (defaults->flags & 1) {
            audio->defVol = defaults->vol;
        }
        if (defaults->flags & 4) {
            audio->defPitch = defaults->pitch;
        }
        if (defaults->flags & 2) {
            audio->defPan = defaults->pan;
        }
        if (defaults->flags & 8) {
            audio->defFxMix = defaults->fxMix;
        }
    }
}

// Sets the volume applied to all sound effects.
void HuSndSeMasterVolSet(s32 vol) {
    if (HuSndSeWorkGet() != NULL) {
        HuSndSeCmdPush(0, SFX_CMD_MASTER_VOL, vol);
    }
}

// Sets a channel's volume (all channels if negative).
void HuSndSeVolSet(s32 channel, s32 vol) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].vol = vol;
            }
            HuSndSeCmdPush(0, SFX_CMD_VOL_ALL, vol);
        } else {
            audio->channels[channel].vol = vol;
            HuSndSeCmdPush(channel, SFX_CMD_VOL, vol);
        }
    }
}

// Sets a channel's pitch offset (all channels if negative).
void HuSndSePitchSet(s32 channel, s32 pitch) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].pitch = pitch;
            }
            HuSndSeCmdPush(0, SFX_CMD_PITCH_ALL, pitch);
        } else {
            audio->channels[channel].pitch = pitch;
            HuSndSeCmdPush(channel, SFX_CMD_PITCH, pitch);
        }
    }
}

// Sets a channel's pan (all channels if negative).
void HuSndSePanSet(s32 channel, s32 pan) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].pan = pan;
            }
            HuSndSeCmdPush(0, SFX_CMD_PAN_ALL, pan);
        } else {
            audio->channels[channel].pan = pan;
            HuSndSeCmdPush(channel, SFX_CMD_PAN, pan);
        }
    }
}

// Sets a channel's reverb amount (all channels if negative).
void HuSndSeFxMixSet(s32 channel, s32 fxMix) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (channel < 0) {
            for (channel = 0; channel < audio->channelNum; channel++) {
                audio->channels[channel].fxMix = fxMix;
            }
            HuSndSeCmdPush(0, SFX_CMD_FXMIX_ALL, fxMix);
        } else {
            audio->channels[channel].fxMix = fxMix;
            HuSndSeCmdPush(channel, SFX_CMD_FXMIX, fxMix);
        }
    }
}

// Stops a channel, or all of them if negative.
void HuSndSeStop(s32 channel) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxChannel *entry;
    s32 i;

    if (audio != NULL) {
        audio->busyF = 1;
        if (channel < 0) {
            HuSndSeCmdPush(0, SFX_CMD_STOP_ALL, 0);
            for (i = 0; i < audio->channelNum; i++) {
                entry = &audio->channels[i];
                if (entry->state >= SND_STATE_PAUSED) {
                    entry->state = SND_STATE_STOPPING;
                }
            }
        } else {
            entry = &audio->channels[channel];
            if (entry->state >= SND_STATE_PAUSED) {
                HuSndSeCmdPush(channel, SFX_CMD_STOP, 0);
                entry->state = SND_STATE_STOPPING;
            }
        }
        audio->busyF = 0;
    }
}

// Fades all sound effects out over the given frames, then stops them.
void HuSndSeFadeOutAll(s32 frames) {
    if (HuSndSeWorkGet() != NULL) {
        HuSndSeCmdPush(0, SFX_CMD_FADE_OUT, frames);
    }
}

// Returns the frames left in the fade of all sound effects.
s32 HuSndSeFadeTimeGet(void) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio == NULL) {
        return 0;
    }
    return audio->fadeTimer;
}

// Pauses all sound effects.
void HuSndSePauseAll(void) {
    SfxWork *audio = HuSndSeWorkGet();
    SfxChannel *entry;
    s32 i;

    if (audio != NULL && audio->pauseVol >= 0x7F) {
        HuSndSeCmdPush(0, SFX_CMD_PAUSE, 0);
        audio->busyF = 1;
        for (i = 0; i < SndSfxWork->channelNum; i++) {
            entry = &SndSfxWork->channels[i];
            if (entry->state >= SND_STATE_PAUSED) {
                entry->state = SND_STATE_PAUSED;
            }
        }
        audio->busyF = 0;
    }
}

// Resumes paused sound effects, fading in over the given frames.
void HuSndSeResumeAll(s32 frames) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL && audio->pauseVol != 0x7F) {
        HuSndSeCmdPush(0, SFX_CMD_RESUME, frames);
    }
}

// Sets the listener angle and distance limits used for positioned sounds.
void HuSndSe3DConfigSet(Snd3dParams *params) {
    SfxWork *audio = HuSndSeWorkGet();

    if (audio != NULL) {
        if (params->flags & 1) {
            audio->listenerAngle = params->listenerAngle;
        }
        if (params->flags & 2) {
            audio->nearDist = params->nearDist;
        }
        if (params->flags & 4) {
            audio->farDist = params->farDist;
        }
        if (params->flags & 8) {
            audio->panNearDist = params->panNearDist;
        }
        if (params->flags & 0x10) {
            audio->panRange = params->panRange;
        }
        if (params->flags & 0x20) {
            audio->soundSpeed = params->soundSpeed;
        }
        if (params->flags & 0x40) {
            audio->unk450 = params->unk1C;
        }
        if (params->flags & 0x80) {
            audio->unk44A = params->unk22;
        }
    }
}

// Turns a sound's distance into volume and its angle into pan.
void HuSndSe3DApply(s32 slot, SfxFxParams *params) {
    SfxWork *audio = HuSndSeWorkGet();
    f32 dist;
    f32 range;
    s32 val;

    if (audio == NULL) {
        return;
    }
    if (params->flags & 2) {
        dist = params->distance;
        if (dist < 0.0f) {
            dist = -dist;
        }
        dist -= audio->nearDist;
        if (dist < 0.0f) {
            dist = 0.0f;
        }
        range = audio->farDist - audio->nearDist;
        val = 0;
        if (dist <= range) {
            val = (range - dist) * 128.0f / range;
            if (val >= 0x80) {
                val = 0x7F;
            }
        }
        HuSndSeCmdPush(slot, SFX_CMD_DISTVOL, val);
    }
    if (params->flags & 1) {
        val = audio->listenerAngle + params->angle;
        if (val >= 360) {
            val -= 360;
        }
        if (val >= 181) {
            val = 360 - val;
        }
        val = (val * 128) / 180;
        if (val >= 0x80) {
            val = 0x7F;
        }
        range = audio->panRange;
        if (range != 0.0f) {
            dist = params->distance;
            if (dist < 0.0f) {
                dist = -dist;
            }
            dist -= audio->panNearDist;
            if (dist < 0.0f) {
                dist = 0.0f;
            }
            if (dist < range) {
                val = 64.0f - (64 - val) * (dist / range);
            }
        }
        HuSndSeCmdPush(slot, SFX_CMD_DISTPAN, val);
    }
}
