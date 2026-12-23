#include "common.h"
#include "types.h"

typedef struct {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s8 unk24;
    /* 0x25 */ s8 unk25;
    /* 0x26 */ s16 unk26;
} UnkAudioConfig;

typedef struct {
    /* 0x00 */ s8 cmdType;   // cmdType
    /* 0x01 */ s8 voiceSlot; // voiceSlot
    /* 0x04 */ union {
        s32 i;
        f32 f;
    } cmdArg;
} AudioCmd;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
} UnkAudioLink;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s8 unk1A;
    /* 0x1B */ s8 unk1B;
    /* 0x1C */ s8 unk1C;
    /* 0x1D */ s8 unk1D;
    /* 0x1E */ s8 unk1E;
    /* 0x1F */ s8 unk1F;
    /* 0x20 */ UnkAudioLink unk20[16];
    /* 0xA0 */ char unkA0[4];
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ char unkAC[0x50];
} UnkAudioEntry;

typedef struct {
    /* 0x00 */ void *unk00;
    /* 0x04 */ u8 *unk04;
    /* 0x08 */ UnkAudioEntry *unk08;
    /* 0x0C */ u8 **unk0C;
    /* 0x10 */ s32 *unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20; // fade step
    /* 0x24 */ s32 unk24; // fade frames (>0 out, <0 in)
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s8 unk2C;
    /* 0x2D */ s8 unk2D;
    /* 0x2E */ s8 unk2E;
    /* 0x2F */ s8 unk2F;
    /* 0x30 */ s8 unk30;
    /* 0x31 */ s8 unk31; // fade volume
    /* 0x32 */ s8 unk32;
    /* 0x33 */ char unk33[1];
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s32 unk38;           // write index (wraps at 0x80)
    /* 0x3C */ AudioCmd cmds[0x80]; // ring buffer of commands
    /* 0x43C */ f32 unk43C;
    /* 0x440 */ f32 unk440;
    /* 0x444 */ f32 unk444;
    /* 0x448 */ f32 unk448;
    /* 0x44C */ s16 unk44C;
    /* 0x44E */ s16 unk44E;
    /* 0x450 */ f32 unk450;
    /* 0x454 */ f32 unk454;
} UnkAudio;

typedef struct UnkSeqBank {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ s8 unk3;
    /* 0x04 */ char unk4[4];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
} UnkSeqBank;

typedef struct UnkSeqBankInfo {
    /* 0x00 */ s32 romAddr;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 *table;
    /* 0x0C */ char unk0C[4];
} UnkSeqBankInfo;

typedef struct {
    /* 0x00 */ ALSeqPlayer *unk00;
    /* 0x04 */ void *unk04;
    /* 0x08 */ u8 *unk08;
    /* 0x0C */ void *unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char unk1A[6];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char unk24[4];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ char unk2C[1];
    /* 0x2D */ s8 unk2D;
    /* 0x2E */ char unk2E[1];
    /* 0x2F */ s8 unk2F;
    /* 0x30 */ s8 unk30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ char unk32[2];
} UnkSeqEntry;

typedef struct UnkSeqNode {
    /* 0x00 */ struct UnkSeqNode *next;
} UnkSeqNode;

typedef struct UnkSeqEvt {
    /* 0x00 */ UnkSeqNode node;
    /* 0x04 */ char unk04[0x10];
} UnkSeqEvt;

typedef struct UnkSeqMsg {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s32 unk04;
} UnkSeqMsg;

typedef struct {
    /* 0x00 */ UnkSeqEntry *unk00;
    /* 0x04 */ UnkSeqBank *unk04;
    /* 0x08 */ UnkSeqBankInfo *unk08;
    /* 0x0C */ struct UnkSeqEvt *unk0C;
    /* 0x10 */ UnkSeqNode *unk10; // free list
    /* 0x14 */ union {
        s32 word;
        struct {
            s16 unk14;
            s16 unk16;
        } half;
    } unk14;
    /* 0x18 */ s8 unk18;
    /* 0x19 */ s8 unk19;
    /* 0x1A */ s8 unk1A;
    /* 0x1B */ s8 unk1B;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ UnkSeqMsg unk20[64];
} UnkSeq;

typedef struct UnkStruct_8000124C {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ char unk8[4];
    /* 0x0C */ ALSeq *seq;
    /* 0x10 */ char unk10[8];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
} UnkStruct_8000124C;

typedef struct UnkStruct_80001348 {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[0x10];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[8];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s8 unk2C;
} UnkStruct_80001348;

typedef struct UnkStruct_80001ADC {
    /* 0x00 */ ALCSPlayer *seqp;
    /* 0x04 */ char unk04[0x18];
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20;
} UnkStruct_80001ADC;

typedef struct {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[0x10];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} UnkStruct_80001B44;

typedef struct {
    /* 0x00 */ char unk00[0x2C];
    /* 0x2C */ s8 unk2C;
    /* 0x2D */ s8 unk2D;
    /* 0x2E */ s8 unk2E;
    /* 0x2F */ s8 unk2F;
} UnkStruct_800012C4;

typedef struct UnkStruct_80001BEC {
    /* 0x00 */ ALSeqPlayer *seqp;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ ALBankFile *bankFile;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[2];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char unk24[4];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s8 unk2C;
    /* 0x2D */ char unk2D[1];
    /* 0x2E */ s8 unk2E;
    /* 0x2F */ s8 unk2F;
} UnkStruct_80001BEC;

typedef struct UnkSeqPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkSeqPlayParams;

typedef struct UnkAudioSnd {
    /* 0x00 */ u8 *unk00;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ u8 *unk08;
    /* 0x0C */ char unk0C[2];
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ char unk0F[1];
} UnkAudioSnd;

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
} UnkAudioTblHeader;

typedef struct UnkAudioWave {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[5];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkAudioWave;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
} UnkAudioGroupEntry;

typedef struct {
    /* 0x00 */ s8 count;
    /* 0x01 */ char unk01[0xB];
    /* 0x0C */ UnkAudioGroupEntry entries[1];
} UnkAudioGroup;

typedef struct UnkStruct_800048D0 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
} UnkStruct_800048D0;

typedef struct UnkVarLenReader {
    /* 0x00 */ u8 *cur;
} UnkVarLenReader;

typedef struct UnkSndEnv {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ char unkE[2];
} UnkSndEnv;

typedef struct UnkSndModEntry {
    /* 0x00 */ s16 value;
    /* 0x02 */ s16 type;
} UnkSndModEntry;

typedef struct UnkSndVoice {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ char unk0E[6];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s8 unk1A;
    /* 0x1B */ s8 unk1B;
    /* 0x1C */ s8 unk1C;
    /* 0x1D */ char unk1D[0x2B];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ char unk4A[2];
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ s8 unk50;
    /* 0x51 */ s8 unk51;
    /* 0x52 */ s8 unk52;
    /* 0x53 */ s8 unk53;
    /* 0x54 */ s8 unk54;
    /* 0x55 */ char unk55[0x23];
    /* 0x78 */ s16 unk78;
    /* 0x7A */ char unk7A[0xB];
    /* 0x85 */ s8 unk85;
    /* 0x86 */ s16 unk86;
    /* 0x88 */ s16 unk88;
    /* 0x8A */ s16 unk8A;
    /* 0x8C */ u8 *unk8C;
    /* 0x90 */ u8 *unk90;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s8 unkA0;
    /* 0xA1 */ char unkA1[0x11];
    /* 0xB2 */ s8 unkB2;
    /* 0xB3 */ s8 unkB3;
    /* 0xB4 */ f32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s8 unkBC;
    /* 0xBD */ s8 unkBD;
    /* 0xBE */ u8 unkBE;
    /* 0xBF */ u8 unkBF;
    /* 0xC0 */ s8 unkC0;
    /* 0xC1 */ s8 unkC1;
    /* 0xC2 */ u8 unkC2;
    /* 0xC3 */ u8 unkC3;
    /* 0xC4 */ s16 unkC4;
    /* 0xC6 */ s16 unkC6;
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ u8 unkC9;
    /* 0xCA */ s16 unkCA;
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ UnkSndModEntry unkD0[3];
    /* 0xDC */ UnkSndEnv *unkDC;
    /* 0xE0 */ s32 unkE0;
    /* 0xE4 */ char unkE4[5];
    /* 0xE9 */ u8 unkE9;
    /* 0xEA */ char unkEA[2];
    /* 0xEC */ UnkSndEnv unkEC;
} UnkSndVoice;

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ char unk4[4];
} UnkAudioVoiceRec;

typedef struct {
    /* 0x00 */ s8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ char unk2[6];
    /* 0x08 */ UnkAudioVoiceRec recs[1];
} UnkAudioVoiceInfo;

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s8 ids[20];
} UnkVoiceList;

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} UnkStruct_80007A60;

extern str800D5298 D_800D5860_D6460;
extern s32 D_800D587C_D647C;
extern OSMesg D_800D5770_D6370[];
extern OSMesgQueue D_800D5838_D6438;
extern u8 D_800F8428_F9028;
extern OSPiHandle *D_800D58C8_D64C8;
extern s32 D_800D5850_D6450;
extern UnkSeq *D_800D58D8_D64D8;
extern UnkAudio *D_800D58E4_D64E4;

s32 func_8000E3FC_EFFC(str800D5298 *);
str800D5298 *func_8000E9DC_F5DC(void);
UnkSeq *func_80014AFC_156FC(void);
void func_8000EB3C_F73C(s32 arg0, s32 arg1, s32 arg2, s32 chunk);
void *func_8000EC10_F810(s32 arg0);
s32 func_8000EC8C_F88C(s32 arg0, s32 arg1);
void *func_8009EBB0_9F7B0(s32, s32, void *, s32, s32);
void func_8009EC40_9F840(ALSeq *, s32);
s16 func_8000EC94_F894(s32 arg0);
void func_8000ECB8_F8B8(UnkSeqEntry *arg0, s8 bank, s32 arg2);
void func_8000EDA4_F9A4(UnkStruct_8000124C *arg0);
s32 func_8000EE1C_FA1C(UnkStruct_800012C4 *arg0);
UnkSeq *func_800100FC_10CFC(void);
void func_80010108_10D08(void);
f32 func_80010E14_11A14(u8 arg0);
s32 func_80010E58_11A58(s32 arg0);
s32 func_80010E74_11A74(s32, UnkSeqPlayParams *);
void func_8000FE48_10A48(s32, s32, s32);
s32 func_800132A0_13EA0(struct UnkVarLenReader *reader);
s32 func_800A4890_A5490(void);
void func_8001240C_1300C(struct UnkStruct_800048D0 *arg0);
void func_80014B08_15708(void);
s32 func_80014B14_15714(s32 arg0);
s32 func_80014B30_15730(s32, UnkSeqPlayParams *);
s32 func_80014D34_15934(s32, s32, s32, s32);
void func_80014768_15368(s32 voiceSlot, s32 cmdType, s32 cmdArg);

typedef struct UnkSndLfo {
    /* 0x00 */ s32 flags;
    /* 0x04 */ char unk04[0x6C];
    /* 0x70 */ f32 rand;
    /* 0x74 */ s8 phase;
    /* 0x75 */ u8 type;
    /* 0x76 */ u8 rate;
    /* 0x77 */ char unk77[3];
    /* 0x7A */ s16 time;
    /* 0x7C */ s16 period;
    /* 0x7E */ s16 delay;
    /* 0x80 */ s16 delayInit;
    /* 0x82 */ s8 active;
} UnkSndLfo;
typedef struct UnkOsc2A28 {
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
} UnkOsc2A28;
f32 func_800A1CE0_A28E0(s32 cents);
void func_8009F8D0_A04D0(ALSeqPlayer *seqp, s32 tempo);
typedef struct UnkChlInfo {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 program;
    /* 0x08 */ s32 vol;
    /* 0x0C */ s32 pan;
    /* 0x10 */ s32 fxMix;
} UnkChlInfo;
s32 func_8009F780_A0380(ALCSPlayer *seqp, u8 chan);
u8 func_8009F760_A0360(ALCSPlayer *seqp, u8 chan);
ALPan func_8009F740_A0340(ALCSPlayer *seqp, u8 chan);
u8 func_8009F720_A0320(ALCSPlayer *seqp, u8 chan);

void func_8000E0E0_ECE0(UnkAudioConfig *cfg, s32 base) {
    str800D5298 *p = &D_800D5860_D6460;

    if (!(p->unk0 & 0x10)) {
        D_800D587C_D647C = cfg->unk14;
    }
    if (!(p->unk0 & 0x20)) {
        p->unks1C24[1] = cfg->unk16;
    }
    if (!(p->unk0 & 0x40)) {
        p->unks1C24[2] = cfg->unk18;
    }
    if (!(p->unk0 & 0x80)) {
        p->unk28 = cfg->unk1A;
    }
    if (!(p->unk0 & 0x200)) {
        p->unks3040[0] = cfg->unk20;
    }
    if (!(p->unk0 & 0x400)) {
        p->unks3040[1] = cfg->unk24;
    }
    if (!(p->unk0 & 0x800)) {
        p->unks3040[2] = cfg->unk22;
    }
    if (!(p->unk0 & 0x1000)) {
        p->unks3040[3] = cfg->unk25;
    }
    if (!(p->unk0 & 0x8000)) {
        p->unks4858[0] = cfg->unk26;
    }
    if (!(p->unk0 & 0x100)) {
        p->unk2C = 0;
        if (cfg->unk1C != 0) {
            p->unk2C = base + cfg->unk1C;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000E1F0_EDF0);

void func_8000E38C_EF8C(str800D5298 *arg0) {
    osCreateMesgQueue(&D_800D5838_D6438, D_800D5770_D6370, 0x32);
    func_800A5530_A6130(&D_800D5860_D6460, 0x6C);
    D_800D5860_D6460.unk40 = 1;
    D_800D5860_D6460.unk44 = 60;
    D_800F8428_F9028 = 0;
    func_8000E3FC_EFFC(arg0);
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000E3FC_EFFC);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000E930_F530);

str800D5298 *func_8000E9DC_F5DC(void) {
    return &D_800D5860_D6460;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000E9E8_F5E8);

s16 func_8000EA34_F634(void) {
    return func_8000E9DC_F5DC()->unk70;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000EA54_F654);

s32 func_8000EA60_F660(s32 arg0) {
    return 0;
}

s16 func_8000EA68_F668(void) {
    return func_8000E9DC_F5DC()->unk72;
}

void func_8000EA88_F688(u32 arg0) {
    UnkAudio *audio;
    s32 i;

    D_800F8428_F9028 = arg0 & 1;
    audio = func_80014AFC_156FC();
    if (audio != NULL) {
        for (i = 0; i < audio->unk14; i++) {
            if (audio->unk08[i].unk00 & 3) {
                audio->unk08[i].unk00 |= 0x20;
            } else {
                audio->unk08[i].unk00 |= 0x8000;
            }
        }
    }
}

s16 func_8000EB1C_F71C(void) {
    return func_8000E9DC_F5DC()->unk74;
}

void func_8000EB3C_F73C(s32 arg0, s32 arg1, s32 arg2, s32 chunk) {
    OSIoMesg mb;
    s32 n;
    s32 dev = arg1;
    s32 dram = arg0;
    s32 size = arg2;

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
        mb.hdr.retQueue = &D_800D5838_D6438;
        mb.dramAddr = (void *)dram;
        mb.devAddr = dev;
        mb.size = n;
        osInvalDCache((void *)dram, n);
        osEPiStartDma(D_800D58C8_D64C8, &mb, OS_READ);
        osRecvMesg(&D_800D5838_D6438, NULL, OS_MESG_BLOCK);
        dev += n;
        size -= n;
        dram += n;
    }
}

void *func_8000EC10_F810(s32 arg0) {
    void *p = func_8009EBB0_9F7B0(0, 0, &D_800D5850_D6450, 1, arg0);

    if (p == NULL) {
        func_8000EC8C_F88C(0, 1);
    }
    return p;
}

void func_8000EC64_F864(s16 arg0) {
    func_8000E9DC_F5DC()->unk72 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000EC8C_F88C);

s16 func_8000EC94_F894(s32 arg0) {
    if (arg0 <= 0) {
        return 0;
    }
    return (arg0 << 8) | 0xFF;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000ECB8_F8B8);

void func_8000EDA4_F9A4(UnkStruct_8000124C *arg0) {
    UnkSeqBank *bank;

    if (arg0->unk18 != arg0->unk1A) {
        arg0->unk18 = arg0->unk1A;
        bank = &D_800D58D8_D64D8->unk04[arg0->unk1A];
        func_8000EB3C_F73C(arg0->unk4, bank->unk8, bank->unkC, 0x4000);
    }
    func_8009EC40_9F840(arg0->seq, arg0->unk4);
    func_8009F8A0_A04A0(arg0->seqp, arg0->seq);
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000EE1C_FA1C);

void func_8000EEA0_FAA0(UnkStruct_80001348 *arg0, s32 arg1) {
    s32 flags = arg0->unk14;

    if (!(flags & 0x40)) {
        arg0->unk14 = flags & ~8;
        if (!(flags & 1)) {
            if (arg1 != 0 && arg0->unk28 <= 0) {
                arg0->unk28 = (arg1 > 0) ? -arg1 : -1;
                arg0->unk24 = 0x7F000000 / -arg0->unk28;
                arg0->unk2C = 0;
                func_8009F920_A0520(arg0->seqp, 0);
            }
            arg0->unk14 |= 0x10;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000EF60_FB60);

void func_8000F634_10234(UnkStruct_80001ADC *arg0) {
    s32 state = func_8009F830_A0430(arg0->seqp);

    arg0->state = state;
    switch (state) {
        case 1:
            if (arg0->unk20 != 1) {
                arg0->unk20 = 4;
            }
            break;
        case 2:
            arg0->unk20 = 1;
            break;
        default:
            arg0->unk20 = 0;
            break;
    }
}

void func_8000F69C_1029C(UnkStruct_80001B44 *arg0) {
    if (arg0->unk1C < 3) {
        if (arg0->unk1C > 0) {
            if (arg0->unk14 & 0x10) {
                arg0->unk20 = 4;
            }
            if (arg0->unk14 & 8) {
                arg0->unk20 = 2;
            }
            return;
        }
    }
    if (arg0->unk14 & 8) {
        arg0->unk20 = 2;
    }
    if (arg0->unk14 & 0x10) {
        func_8009F840_A0440(arg0->seqp);
        arg0->unk14 &= ~0x10;
        arg0->unk20 = 4;
    }
}

void func_8000F744_10344(UnkStruct_80001BEC *arg0) {
    UnkSeqBank *bank;
    s32 vol;
    s32 flags;

    if (arg0->unk14 & 1) {
        arg0->unk20 = 3;
        if (arg0->unk1C == 1) {
            func_8009F950_A0550(arg0->seqp);
        } else if (arg0->unk1C != 2) {
            bank = &D_800D58D8_D64D8->unk04[arg0->unk1A];
            func_8000ECB8_F8B8((UnkSeqEntry *)arg0, bank->unk3, 0x4000);
            func_8009F870_A0470(arg0->seqp, arg0->bankFile->bankArray[bank->unk2]);
            func_8000EDA4_F9A4((UnkStruct_8000124C *)arg0);
            arg0->unk2E = bank->unk1;
            if (!(arg0->unk14 & 4)) {
                arg0->unk2F = 0x7F;
            }
            if (!(arg0->unk14 & 0x20)) {
                arg0->unk2C = 0x7F;
                arg0->unk28 = 0;
                vol = func_8000EE1C_FA1C((UnkStruct_800012C4 *)arg0);
            } else {
                vol = 0;
            }
            func_8009F920_A0520(arg0->seqp, func_8000EC94_F894(vol));
            flags = arg0->unk14;
            arg0->unk14 = flags & ~0x67;
            if (!(flags & 8)) {
                func_8009F840_A0440(arg0->seqp);
                arg0->unk20 = 4;
            }
        }
    }
}

void func_8000F878_10478(UnkStruct_80001348 *arg0) {
    s32 vol;

    if (arg0->unk28 > 0) {
        arg0->unk28--;
        if (arg0->unk28 != 0) {
            vol = (arg0->unk24 * arg0->unk28) >> 24;
            if (vol != arg0->unk2C) {
                arg0->unk2C = vol;
                func_8009F920_A0520(arg0->seqp, func_8000EC94_F894(func_8000EE1C_FA1C((UnkStruct_800012C4 *)arg0)));
            }
        } else {
            func_8009F950_A0550(arg0->seqp);
            arg0->unk20 = 1;
        }
    }
    if (arg0->unk28 < 0) {
        arg0->unk28++;
        if (arg0->unk28 != 0) {
            vol = 0x7F - ((-arg0->unk28 * arg0->unk24) >> 24);
        } else {
            vol = 0x7F;
        }
        if (vol != arg0->unk2C) {
            arg0->unk2C = vol;
            func_8009F920_A0520(arg0->seqp, func_8000EC94_F894(func_8000EE1C_FA1C((UnkStruct_800012C4 *)arg0)));
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000F968_10568);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000FE48_10A48);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8000FEFC_10AFC);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80010070_10C70);

UnkSeq *func_800100FC_10CFC(void) {
    return D_800D58D8_D64D8;
}

void func_80010108_10D08(void) {
    D_800D58D8_D64D8 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80010114_10D14);

ALMicroTime func_80010570_11170(void *oscState, f32 *out) {
    UnkOsc2A28 *osc = oscState;
    f32 t;
    s32 delta = 16000;

    switch (osc->type) {
        case 1:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * osc->a.b.depth;
            *out = osc->a.b.center + t;
            break;
        case 2:
            if (osc->phase == 0) {
                *out = osc->a.b.alt;
                osc->phase = 1;
            } else {
                *out = osc->a.b.center;
                osc->phase = 0;
            }
            delta *= osc->period;
            break;
        case 3:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * osc->a.b.center;
            *out = osc->a.b.depth - t;
            break;
        case 4:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * osc->a.b.center;
            *out = osc->a.b.depth + t;
            break;
        case 5:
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
        case 6:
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
        case 7:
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
        case 8:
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
        case 9:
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
        case 0x80:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * osc->a.f;
            *out = func_800A1CE0_A28E0(t);
            break;
        case 0x81:
        case 0x85:
        case 0x86:
            if (osc->phase == 0) {
                osc->phase = 1;
                *out = osc->a.f;
            } else {
                osc->phase = 0;
                *out = osc->b.f;
            }
            delta *= osc->period;
            break;
        case 0x82:
        case 0x87:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * (f32)osc->b.i;
            t = (f32)osc->a.i - t;
            *out = func_800A1CE0_A28E0(t);
            break;
        case 0x83:
        case 0x88:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            t = (f32)osc->count / (f32)osc->period * (f32)osc->b.i;
            t = t + (f32)osc->a.i;
            *out = func_800A1CE0_A28E0(t);
            break;
        case 0x84:
        case 0x89:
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
            *out = func_800A1CE0_A28E0(t);
            break;
        case 0x8A:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            t = sinf((f32)osc->count / (f32)osc->period * 6.2831855f) * -osc->a.f;
            *out = func_800A1CE0_A28E0(t);
            break;
    }
    return delta;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80010DFC_119FC);

f32 func_80010E14_11A14(u8 arg0) {
    f32 base = 1.0309929847717285f;
    f32 result = 1.0f;

    while (arg0 != 0) {
        if (arg0 & 1) {
            result *= base;
        }
        arg0 >>= 1;
        base *= base;
    }
    return result;
}

s32 func_80010E58_11A58(s32 arg0) {
    return func_80010E74_11A74(arg0, 0);
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80010E74_11A74);

s32 func_80011018_11C18(s32 arg0) {
    UnkSeq *seq = func_800100FC_10CFC();

    if (seq == NULL) {
        return 0;
    }
    return seq->unk00[arg0].unk20;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80011064_11C64);

s16 func_8001108C_11C8C(s32 arg0) {
    UnkSeq *seq = func_800100FC_10CFC();

    if (seq == NULL) {
        return 0;
    }
    return seq->unk00[arg0].unk18;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_800110D8_11CD8);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80011100_11D00);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80011128_11D28);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8001122C_11E2C);

s32 func_80011308_11F08(s32 arg0) {
    UnkSeq *seq = func_800100FC_10CFC();

    if (seq == NULL) {
        return 0;
    }
    return seq->unk00[arg0].unk2F;
}

void func_80011354_11F54(s32 arg0) {
    if (func_800100FC_10CFC() != 0) {
        func_8000FE48_10A48(0, 4, arg0);
    }
}

void func_8001138C_11F8C(s32 arg0, s32 arg1) {
    UnkSeq *seq = func_800100FC_10CFC();
    f32 tempo;

    if (seq != NULL) {
        if (arg1 <= 0) {
            arg1 = 1;
        }
        tempo = 60.0f / arg1 * 1000.0f * 1000.0f;
        func_8009F8D0_A04D0(seq->unk00[arg0].unk00, tempo);
    }
}

s32 func_80011430_12030(s32 arg0) {
    UnkSeq *seq = func_800100FC_10CFC();
    UnkSeqEntry *entry;
    s32 tempo;

    if (seq == NULL) {
        return 0;
    }
    entry = &seq->unk00[arg0];
    if (entry->unk20 != 4) {
        return 0;
    }
    tempo = func_8009F800_A0400((ALCSPlayer *)entry->unk00);
    if (tempo != 0) {
        tempo = 60.0f / (tempo / 1000000.0f);
    }
    return tempo;
}

void func_800114E8_120E8(s32 arg0, s32 arg1) {
    UnkSeq *seq = func_800100FC_10CFC();

    if (seq != NULL) {
        if (arg0 < 0) {
            func_8000FE48_10A48(0, 9, arg1);
        } else if (seq->unk00[arg0].unk20 >= 3) {
            func_8000FE48_10A48(arg0, 8, arg1);
        }
    }
}

s32 func_80011568_12168(s32 arg0) {
    UnkSeq *seq = func_800100FC_10CFC();

    if (seq == NULL) {
        return 0;
    }
    return seq->unk00[arg0].unk28;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_800115B4_121B4);

void func_800116B4_122B4(s32 arg0, s32 arg1) {
    UnkSeq *seq = func_800100FC_10CFC();
    UnkSeqEntry *e;

    if (seq != NULL) {
        if (arg0 < 0) {
            func_8000FE48_10A48(0, 13, arg1);
        } else {
            e = &seq->unk00[arg0];
            if (e->unk20 == 2) {
                func_8000FE48_10A48(arg0, 12, arg1);
            }
        }
    }
}

void func_80011738_12338(s32 arg0, s32 chan, UnkChlInfo *info) {
    UnkSeq *seq = func_800100FC_10CFC();
    UnkSeqEntry *entry;

    if (seq != NULL) {
        entry = &seq->unk00[arg0];
        if (entry->unk20 == 4) {
            info->program = func_8009F780_A0380((ALCSPlayer *)entry->unk00, chan);
            info->vol = func_8009F760_A0360((ALCSPlayer *)entry->unk00, chan);
            info->pan = func_8009F740_A0340((ALCSPlayer *)entry->unk00, chan);
            info->fxMix = func_8009F720_A0320((ALCSPlayer *)entry->unk00, chan);
        }
    }
}

// size: 0x10

s32 func_800117FC_123FC(s32 base, UnkAudioTblHeader *hdr) {
    UnkAudioSnd *snd;
    UnkAudioWave *wave;
    s32 i;

    if ((D_800D58E4_D64E4->unk04 = func_8000EC10_F810(hdr->unk0C)) == NULL) {
        return 1;
    }
    hdr->unk08 += base;
    func_8000EB3C_F73C((s32)D_800D58E4_D64E4->unk04, hdr->unk08, hdr->unk0C, 0);
    hdr->unk14 += base;
    for (i = 0; i < hdr->unk04; i++) {
        snd = &((UnkAudioSnd *)D_800D58E4_D64E4->unk04)[i];
        if (snd->unk0E == 0) {
            snd->unk0E = 1;
            snd->unk00 += (s32)D_800D58E4_D64E4->unk04;
            wave = (UnkAudioWave *)(snd->unk08 += (s32)D_800D58E4_D64E4->unk04);
            if (wave->unk09 == 0) {
                wave->unk09 = 1;
                wave->unk00 += hdr->unk14;
                wave->unk10 += (s32)D_800D58E4_D64E4->unk04;
                if (wave->unk0C != 0) {
                    wave->unk0C += (s32)D_800D58E4_D64E4->unk04;
                }
            }
        }
    }
    return 0;
}

s32 func_80011938_12538(u8 *base, UnkAudioTblHeader *hdr) {
    UnkAudioGroup *grp;
    s32 i;
    s32 j;
    u8 *src;

    if ((D_800D58E4_D64E4->unk0C = func_8000EC10_F810(hdr->unk24)) == NULL) {
        return 1;
    }
    src = base + hdr->unk20;
    func_8000EB3C_F73C((s32)D_800D58E4_D64E4->unk0C, (s32)src, hdr->unk24, 0);
    for (i = 0; i < hdr->unk1C; i++) {
        if (D_800D58E4_D64E4->unk0C[i] != NULL) {
            grp = (UnkAudioGroup *)(D_800D58E4_D64E4->unk0C[i] += (s32)D_800D58E4_D64E4->unk0C);
            for (j = 0; j < grp->count; j++) {
                grp->entries[j].unk00 += (s32)D_800D58E4_D64E4->unk0C;
            }
        }
    }
    return 0;
}

s32 func_80011A28_12628(u8 *base, UnkAudioTblHeader *hdr) {
    s32 i;
    u8 *src;

    if (hdr->unk28 == 0) {
        D_800D58E4_D64E4->unk10 = NULL;
        return 0;
    }
    if ((D_800D58E4_D64E4->unk10 = func_8000EC10_F810(hdr->unk30)) == NULL) {
        return 1;
    }
    src = base + hdr->unk2C;
    func_8000EB3C_F73C((s32)D_800D58E4_D64E4->unk10, (s32)src, hdr->unk30, 0);
    for (i = 0; i < hdr->unk28; i++) {
        if (D_800D58E4_D64E4->unk10[i] != 0) {
            D_800D58E4_D64E4->unk10[i] += (s32)D_800D58E4_D64E4->unk10;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80011AF8_126F8);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8001240C_1300C);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_8001248C_1308C);

void func_800124FC_130FC(UnkStruct_800048D0 *arg0) {
    switch (arg0->unk4) {
        case 2:
        case 3:
        case 4:
            D_800D58E4_D64E4->unk18++;
            break;
        case 1:
            if (arg0->unkC < 0) {
                arg0->unk4 = 0;
            }
            break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80012548_13148);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80012800_13400);

s32 func_800132A0_13EA0(UnkVarLenReader *reader) {
    s32 value = 0;
    s32 c;

    for (c = *reader->cur++; c & 0x80; c = *reader->cur++) {
        value = ((c & 0x7F) | value) << 7;
    }
    return value + c;
}

f32 func_800132EC_13EEC(UnkSndLfo *lfo) {
    f32 v;
    f32 half;

    if (lfo->type == 0) {
        return 0.0f;
    }
    if (lfo->flags & 0x1000) {
        switch (lfo->type) {
            case 4:
                lfo->phase = 1;
                lfo->period = 0x105 - lfo->rate;
                break;
            case 2:
                lfo->phase = 0;
            case 1:
            case 3:
                lfo->period = 0x105 - lfo->rate;
                break;
            case 5:
                lfo->period = (0x105 - lfo->rate) / 2;
                lfo->rand = 0.0f;
                break;
        }
        lfo->time = 0;
        lfo->delayInit = lfo->delay;
        lfo->active = 1;
    }
    if (lfo->active == 0) {
        return 0.0f;
    }
    if (lfo->delay != 0) {
        lfo->delay--;
        return 0.0f;
    }
    switch (lfo->type) {
        case 1:
            if (lfo->time >= lfo->period) {
                lfo->time = 0;
            }
            v = (f32)lfo->time / (f32)lfo->period;
            v = sinf(v * 6.2831855f);
            break;
        case 2:
            if (lfo->time >= lfo->period / 4) {
                lfo->phase++;
                if (lfo->phase >= 4) {
                    lfo->phase = 0;
                }
                lfo->time = 0;
            }
            v = (f32)lfo->time / (f32)(lfo->period / 4);
            switch (lfo->phase) {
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
        case 3:
            if (lfo->time > lfo->period) {
                lfo->time = 0;
            }
            half = (f32)lfo->period / 2.0f;
            v = ((f32)lfo->time - half) / half;
            break;
        case 4:
            if (lfo->time >= lfo->period) {
                lfo->time = 0;
                lfo->phase *= -1;
            }
            v = lfo->phase;
            break;
        case 5:
            if (lfo->time >= lfo->period) {
                lfo->time = 0;
                lfo->rand = (100 - func_800A4890_A5490() % 201) / 100.0f;
            }
            v = lfo->rand;
            break;
    }
    lfo->time += 2;
    return v;
}

void func_80013648_14248(UnkSndVoice *v, f32 scale) {
    f32 pitch = 0.0f;
    s32 i;
    s32 n;

    if (v->flags & 0x1000) {
        v->unk4E = 0;
    }
    if (v->unk78 != 0) {
        pitch = v->unk78 * scale + 1e-05f;
    }
    if (v->unk85 == 1) {
        if (v->unk88 >= v->unk8A) {
            v->unk85 = 0;
            v->unk4C += v->unk86;
            pitch += 1e-05f;
        } else {
            pitch += (f32)v->unk88 / (f32)v->unk8A * v->unk86;
        }
        v->unk88++;
    }
    if (v->unk8C != NULL) {
        if (v->flags & 0x1000) {
            v->unk9A = v->unk98;
            v->unk90 = v->unk8C;
            v->unkA0 = 0;
            v->unk9E = 0;
            v->unk9C = 0;
        }
        if (v->unk9A >= 0) {
            if (v->unk9A != 0) {
                v->unk9A--;
            } else {
                if (v->unkA0 == 0) {
                    if ((v->unkA0 = *v->unk90++) == 0) {
                        v->unk90 = v->unk8C;
                        v->unkA0 = *v->unk90++;
                        v->unk9E = 0;
                    }
                    if (v->unkA0 == -0x80) {
                        if (v->unk9C == v->unk9E) {
                            v->unk4C += v->unk9C;
                        } else {
                            v->unk4C += v->unk9E;
                        }
                        v->unk9A = -1;
                        v->unkA0 = 0;
                    } else {
                        v->unk9C = ((v->unk90[0] << 8) | v->unk90[1]) * v->unk94;
                        v->unk90 += 2;
                        if (v->unkA0 < 0) {
                            v->unk9E += v->unk9C;
                        }
                        if (v->unkA0 > 0) {
                            v->unk9E = v->unk9C;
                        }
                        if (v->unkA0 == 0) {
                            v->unk8C = NULL;
                        }
                    }
                }
                if (v->unkA0 > 0) {
                    v->unkA0--;
                    pitch += v->unk9C;
                }
                if (v->unkA0 < 0) {
                    v->unkA0++;
                    pitch += v->unk9E;
                }
                pitch += 1e-05f;
            }
        }
    }
    if (v->unkB8 & 4) {
        v->unkC9--;
        if ((v->flags & 0x1000) || (v->unkC9 == 0 && v->unkC8 != 0)) {
            v->unkC9 = v->unkC8;
            n = v->unkC4 - v->unkC6 + 1;
            v->unkCA = func_800A4890_A5490() % n + v->unkC6;
        }
        pitch += v->unkCA + 1e-05f;
    }
    if (v->unkCC != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->unkCC) && v->unkD0[i].type == 3) {
                pitch += v->unkD0[i].value + 1e-05f;
            }
        }
    }
    if (pitch != 0.0f) {
        v->unk4E = pitch;
        v->flags |= 0x20000;
    }
}

void func_80013A80_14680(UnkSndVoice *v) {
    s32 sum = 0;
    s32 found = 0;
    s32 i;
    s32 n;

    if (v->flags & 0x1000) {
        v->unk53 = 0;
    }
    if (v->unkB8 & 2) {
        v->unkC3--;
        if ((v->flags & 0x1000) || (v->unkC3 == 0 && v->unkC2 != 0)) {
            v->unkC3 = v->unkC2;
            n = v->unkC0 - v->unkC1 + 1;
            v->unk52 = v->unkC1 + func_800A4890_A5490() % n;
            v->flags |= 0x8000;
        }
    }
    if (v->unkCC != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->unkCC) && v->unkD0[i].type == 2) {
                sum += v->unkD0[i].value;
                found = 1;
            }
        }
    }
    if (found) {
        v->unk53 = sum;
        v->flags |= 0x8000;
    }
}

void func_80013BE4_147E4(UnkSndVoice *v) {
    s32 sum = 0;
    s32 found = 0;
    s32 i;
    s32 n;

    if (v->flags & 0x1000) {
        v->unk51 = 0;
    }
    if (v->unkB8 & 1) {
        v->unkBF--;
        if ((v->flags & 0x1000) || (v->unkBF == 0 && v->unkBE != 0)) {
            v->unkBF = v->unkBE;
            n = v->unkBC - v->unkBD + 1;
            v->unk50 = v->unkBD + func_800A4890_A5490() % n;
            v->flags |= 0x4000;
        }
    }
    if (v->unkCC != 0) {
        for (i = 0; i < 3; i++) {
            n = 1 << i;
            if ((n & v->unkCC) && v->unkD0[i].type == 1) {
                sum += v->unkD0[i].value;
                found = 1;
            }
        }
    }
    if (found) {
        v->unk51 = sum;
        v->flags |= 0x4000;
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80013D44_14944);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80013FD0_14BD0);

void func_800142C4_14EC4(void) {
    switch (D_800D58E4_D64E4->unk32) {
        case 0x7e:
            D_800D58E4_D64E4->unk32 = 0x40;
            break;
        case 0x40:
            D_800D58E4_D64E4->unk32 = 10;
            break;
        case 10:
            D_800D58E4_D64E4->unk32 = 0;
            break;
        case 0:
            D_800D58E4_D64E4->unk32 = -1;
            break;
    }
}

void func_8001434C_14F4C(void) {
    s32 i;
    UnkAudioEntry *entry;

    if (D_800D58E4_D64E4->unk24 > 0) {
        if (--D_800D58E4_D64E4->unk24 != 0) {
            i = (D_800D58E4_D64E4->unk20 * D_800D58E4_D64E4->unk24) >> 24;
            if (i != D_800D58E4_D64E4->unk31) {
                D_800D58E4_D64E4->unk31 = i;
                for (i = 0; i < D_800D58E4_D64E4->unk14; i++) {
                    entry = &D_800D58E4_D64E4->unk08[i];
                    if (entry->unk04 == 4) {
                        entry->unk00 |= 0x4000;
                    }
                }
            }
        } else {
            for (i = 0; i < D_800D58E4_D64E4->unk14; i++) {
                func_8001240C_1300C((UnkStruct_800048D0 *)&D_800D58E4_D64E4->unk08[i]);
            }
            D_800D58E4_D64E4->unk31 = 0x7F;
        }
    }
    if (D_800D58E4_D64E4->unk24 < 0) {
        if (++D_800D58E4_D64E4->unk24 != 0) {
            i = 0x7F - ((-D_800D58E4_D64E4->unk24 * D_800D58E4_D64E4->unk20) >> 24);
        } else {
            i = 0x7F;
        }
        if (i != D_800D58E4_D64E4->unk31) {
            D_800D58E4_D64E4->unk31 = i;
            for (i = 0; i < D_800D58E4_D64E4->unk14; i++) {
                entry = &D_800D58E4_D64E4->unk08[i];
                if (entry->unk04 == 4) {
                    entry->unk00 |= 0x4000;
                }
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80014520_15120);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80014768_15368);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80014814_15414);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_800148C4_154C4);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80014A60_15660);

UnkSeq *func_80014AFC_156FC(void) {
    return D_800D58E4_D64E4;
}

void func_80014B08_15708(void) {
    D_800D58E4_D64E4 = NULL;
}

s32 func_80014B14_15714(s32 arg0) {
    return func_80014B30_15730(arg0, 0);
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80014B30_15730);

// size: 0x18

s32 func_80014D34_15934(s32 arg0, s32 arg1, s32 id, s32 mode) {
    UnkAudio *audio = func_80014AFC_156FC();
    UnkAudioVoiceInfo *info = (UnkAudioVoiceInfo *)audio->unk0C[arg0];
    u32 mask = info->recs[arg1].unk2;
    UnkVoiceList freeList;
    UnkVoiceList sameList;
    UnkVoiceList otherList;
    UnkAudioEntry *e;
    s32 count;
    s32 i;
    s32 j;
    u32 best;

    if (id >= 0) {
        if (id < audio->unk14) {
            e = &audio->unk08[id];
            if (e->unk04 >= 2 && info->unk1 < (u8)e->unk1D) {
                return -1;
            }
            return id;
        }
        return -1;
    }
    if (mode != 0) {
        j = (mode - 1) * (info->recs[arg1].unk1 & 0xF);
        mask <<= j;
    }
    freeList.n = sameList.n = otherList.n = 0;
    i = ((mask & 0x1F) == 0) ? 5 : 0;
    count = 0;
    for (; i < audio->unk14 && mask != 0; i++) {
        j = 1 << i;
        if (mask & j) {
            e = &audio->unk08[i];
            if (e->unk04 >= 2) {
                if (e->unk0E == arg0) {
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
    if (count >= 2) {
        for (j = 0; j < sameList.n; j++) {
            e = &audio->unk08[sameList.ids[j]];
            if (e->unk04 == 3 && e->unk0E == arg0) {
                return -1;
            }
        }
    }
    if (freeList.n != 0) {
        return freeList.ids[0];
    }
    if (otherList.n != 0) {
        if (otherList.n == 1) {
            i = otherList.ids[0];
            if (info->unk1 >= (u8)audio->unk08[i].unk1D) {
                return i;
            }
        } else {
            for (i = 0; i < otherList.n - 1; i++) {
                best = audio->unk08[otherList.ids[i]].unk10;
                for (j = i + 1; j < otherList.n; j++) {
                    e = &audio->unk08[otherList.ids[j]];
                    if (e->unk10 < best) {
                        best = e->unk10;
                        mask = otherList.ids[i];
                        otherList.ids[i] = otherList.ids[j];
                        otherList.ids[j] = mask;
                    }
                }
            }
            for (j = 0; j < otherList.n; j++) {
                i = otherList.ids[j];
                if (info->unk1 >= (u8)audio->unk08[i].unk1D) {
                    return i;
                }
            }
        }
    }
    if (sameList.n != 0) {
        best = audio->unk08[sameList.ids[0]].unk10;
        i = 0;
        for (j = 1; j < sameList.n; j++) {
            e = &audio->unk08[sameList.ids[j]];
            if (e->unk10 < best) {
                best = e->unk10;
                i = j;
            }
        }
        return sameList.ids[i];
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80015148_15D48);

s16 func_80015334_15F34(void) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio == NULL) {
        return 0;
    }
    return audio->unk28;
}

s32 func_8001535C_15F5C(void) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio == NULL) {
        return 0;
    }
    return audio->unk18;
}

s32 func_80015388_15F88(s32 arg0) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio == NULL) {
        return 0;
    }
    return audio->unk08[arg0].unk04;
}

s32 func_800153CC_15FCC(s32 arg0) {
    UnkAudio *audio = func_80014AFC_156FC();
    UnkAudioEntry *entry;
    s32 i;

    if (audio == NULL) {
        return 0;
    }
    for (i = 0; i < audio->unk14; i++) {
        entry = &audio->unk08[i];
        if (entry->unk04 >= 2 && entry->unk0E == arg0 && entry->unk1E == 0) {
            return i;
        }
    }
    return -1;
}

u8 func_8001545C_1605C(s32 arg0) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio == NULL) {
        return 0;
    }
    return audio->unk0C[arg0][3];
}

void func_800154A0_160A0(s32 *arg0) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL) {
        arg0[1] = audio->unk2C;
        arg0[2] = audio->unk2A;
        arg0[3] = audio->unk2D;
        arg0[4] = audio->unk2E;
    }
}

void func_800154F0_160F0(UnkStruct_80007A60 *arg0) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL) {
        if (arg0->flags & 1) {
            audio->unk2C = arg0->unk4;
        }
        if (arg0->flags & 4) {
            audio->unk2A = arg0->unk8;
        }
        if (arg0->flags & 2) {
            audio->unk2D = arg0->unkC;
        }
        if (arg0->flags & 8) {
            audio->unk2E = arg0->unk10;
        }
    }
}

void func_80015580_16180(s32 arg0) {
    if (func_80014AFC_156FC() != NULL) {
        func_80014768_15368(0, 3, arg0);
    }
}

void func_800155B8_161B8(s32 arg0, s32 arg1) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL) {
        if (arg0 < 0) {
            for (arg0 = 0; arg0 < audio->unk14; arg0++) {
                audio->unk08[arg0].unk1A = arg1;
            }
            func_80014768_15368(0, 4, arg1);
        } else {
            audio->unk08[arg0].unk1A = arg1;
            func_80014768_15368(arg0, 2, arg1);
        }
    }
}

void func_80015664_16264(s32 arg0, s32 arg1) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL) {
        if (arg0 < 0) {
            for (arg0 = 0; arg0 < audio->unk14; arg0++) {
                audio->unk08[arg0].unk18 = arg1;
            }
            func_80014768_15368(0, 6, arg1);
        } else {
            audio->unk08[arg0].unk18 = arg1;
            func_80014768_15368(arg0, 5, arg1);
        }
    }
}

void func_80015710_16310(s32 arg0, s32 arg1) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL) {
        if (arg0 < 0) {
            for (arg0 = 0; arg0 < audio->unk14; arg0++) {
                audio->unk08[arg0].unk1B = arg1;
            }
            func_80014768_15368(0, 8, arg1);
        } else {
            audio->unk08[arg0].unk1B = arg1;
            func_80014768_15368(arg0, 7, arg1);
        }
    }
}

void func_800157BC_163BC(s32 arg0, s32 arg1) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL) {
        if (arg0 < 0) {
            for (arg0 = 0; arg0 < audio->unk14; arg0++) {
                audio->unk08[arg0].unk1C = arg1;
            }
            func_80014768_15368(0, 10, arg1);
        } else {
            audio->unk08[arg0].unk1C = arg1;
            func_80014768_15368(arg0, 9, arg1);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80015868_16468);

void func_80015950_16550(s32 arg0) {
    if (func_80014AFC_156FC() != NULL) {
        func_80014768_15368(0, 0xD, arg0);
    }
}

s32 func_80015988_16588(void) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio == NULL) {
        return 0;
    }
    return audio->unk24;
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_800159B4_165B4);

void func_80015A64_16664(s32 arg0) {
    UnkAudio *audio = func_80014AFC_156FC();

    if (audio != NULL && audio->unk32 != 0x7F) {
        func_80014768_15368(0, 0xF, arg0);
    }
}

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80015AAC_166AC);

INCLUDE_ASM("asm/nonmatchings/ECE0", func_80015B9C_1679C);
