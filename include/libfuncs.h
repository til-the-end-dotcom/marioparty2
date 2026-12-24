#ifndef _LIBFUNCS_H
#define _LIBFUNCS_H

#include "ultra64.h"
#include "common_structs.h"

/// Input of HuMtxLookAtCamAxesF.
typedef struct {
    Vec pos;
    Vec at;
    Vec up;
} LookAtCam;

/// Input of HuMtxPerspectiveParamsF.
typedef struct {
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    f32 scale;
} PerspParams;

// src/B4070.c
f32 HuVecDistanceSqr(Vec *a, Vec *b);

// src/B24A0.c
void HuMtxLookAtF(f32 mf[4][4], f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);

// src/B1DB0.c
f64 _mathErrorSet(s32 type, char *name, f64 arg1, f64 arg2, f64 retval);

// src/A61D0.c
unsigned int strlen(const char *s);

// src/A3220.c
void guLookAt(Mtx *m, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);

// src/B3FB0.c
f32 HuVecGetLength3F(Vec *vec);

// src/B7010.c
void HuMtxCatF(f32 a[4][4], f32 b[4][4], f32 res[4][4]);

// src/B4780.c
void HuMtxRotZF(f32 m[4][4], f32 angle);

// src/A4980.c
void guMtxCatF(f32 m[4][4], f32 n[4][4], f32 r[4][4]);

// src/B1AF0.c
void *memset(void *dst, int c, unsigned int n);

// src/B1CE0.c
char *strcpy(char *dst, const char *src);

// src/A0380.c
s32 alCSPGetChlProgram(ALCSPlayer *seqp, u8 chan);

// src/B3000.c
void HuMtxRotScaleTransF(f32 mf[4][4], f32 rx, f32 ry, f32 rz, f32 scale, f32 tx, f32 ty, f32 tz);

// src/B1350.c
f64 kmc_asin(f64 x);
f64 kmc_acos(f64 x); // acos

// src/A1AD0.c
void alSndpSetPan(HuSndpPlayer *sndp, ALPan pan);

// src/B8920.c
f64 log(f64 x);

// src/A54C0.c
void guRotateF(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z);

// src/B4420.c
void HuMtxIdent(Mtx *mtx);

// src/B43C0.c
void HuMtxIdentF(f32 mtx[4][4]);

// src/9F840.c
void alCSeqNew(ALCSeq *seq, u8 *ptr);
void alCSPDelete(ALCSPlayer *seqp);
u8 alCSPGetChlFXMix(ALCSPlayer *seqp, u8 chan);

// src/A0360.c
u8 alCSPGetChlVol(ALCSPlayer *seqp, u8 chan);

// src/A1A80.c
void alSndpSetVol(HuSndpPlayer *sndp, s16 vol);

// src/9F6C0.c
void alInit(ALGlobals *g, ALSynConfig *c);
void alClose(ALGlobals *glob);
void alLink(ALLink *ln, ALLink *to);
void alUnlink(ALLink *ln);

// src/B4470.c
void HuMtxRotXF(f32 m[4][4], f32 angle);

// src/A1B20.c
void alSndpSetFXMix(HuSndpPlayer *sndp, u8 mix);

// src/B2430.c
f32 kmc_sqrtf(f32 x);

// src/A28E0.c
f32 alCents2Ratio(s32 cents);

// src/A4390.c
void guLookAtReflect(Mtx *m, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);

// src/B8FC0.c
f32 sindf(f32 angle);

// src/A4E90.c
void guOrtho(Mtx *m, float l, float r, float b, float t, float n, float f, float scale);

// src/B3FE0.c
void HuVecNormalize3F(Vec *vec);

// src/B7B50.c
f64 atan2(f64 y, f64 x);
f64 atan2d(f64 y, f64 x);

// src/B2420.c
f64 kmc_sqrt(f64 x);

// src/B3DC0.c
void HuVecAdd(Vec *out, Vec *a, Vec *b);

// src/B81D0.c
f64 cosd(f64 angle);

// src/A57A0.c
void guRotateRPYF(float mf[4][4], float r, float p, float h);

// src/A1A50.c
void alSndpSetPriority(HuSndpPlayer *sndp, ALSndId id, u8 priority);

// src/B8AC0.c
f32 logf(f32 x);

// src/A5BA0.c
void guTranslateF(f32 mf[4][4], f32 x, f32 y, f32 z);

// src/B8C70.c
void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// src/B2C60.c
void HuMtxRotXYZF(f32 mf[4][4], f32 x, f32 y, f32 z);

// src/A0470.c
void alCSPSetBank(ALCSPlayer *seqp, ALBank *b);
void alCSPSetSeq(ALCSPlayer *seqp, ALCSeq *seq);
void alCSPPlay(ALCSPlayer *seqp);
s32 alCSPGetState(ALCSPlayer *seqp);
s32 alCSPGetTempo(ALCSPlayer *seqp);
void alCSPSetTempo(ALCSPlayer *seqp, s32 tempo);
void alCSPSetVol(ALCSPlayer *seqp, s16 vol);
void alCSPStop(ALCSPlayer *seqp);

// src/B8490.c
f32 cosdf(f32 angle);

// src/B87C0.c
f32 expf(f32 x);

// src/A17E0.c
void alSndpDelete(HuSndpPlayer *sndp);

// src/B3F80.c
f32 HuVecGetLengthSqr3F(Vec *vec);

// src/B2470.c
f32 HuVecGetLengthXYZF(f32 x, f32 y, f32 z);

// src/B7EB0.c
f32 atan2f(f32 y, f32 x);
f32 atan2df(f32 y, f32 x);

// src/A7670.c
void *osViGetNextFramebuffer(void);

// src/B3C40.c
void HuMtxF2L(f32 mf[4][4], Mtx *m);

// src/9F7B0.c
void *alHeapDBAlloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size);

// src/B6F40.c
void HuMtxCatTransF(const f32 src[4][4], const Vec *v, f32 dst[4][4]);

// src/B4910.c
void HuMtxTransVecF(f32 mf[4][4], Vec *t);

// src/A5490.c
int guRandom(void);

// src/A1B70.c
s32 _timeToSamples(ALSynth *synth, s32 micros);

// src/B8640.c
f64 exp(f64 x);

// src/B3E40.c
void HuVecMulScalar(Vec *out, f32 scalar, Vec *a);
void HuVecAddScaled(Vec *out, Vec *a, f32 scalar, Vec *b);

// src/A0580.c
void alCSPNew(ALCSPlayer *seqp, ALSeqpConfig *c);

// src/B40B0.c
f32 HuVecDistance(Vec *posA, Vec *posB);
f32 HuVecDot3F(Vec *a, Vec *b);
void HuVecCross(Vec *out, Vec *a, Vec *b);

// src/7FAE0.c
void HuSndpNew(HuSndpPlayer *sndp, HuSndpConfig *c);

// src/9F770.c
void alEvtqPostEvent(ALEventQueue *evtq, ALEvent *evt, ALMicroTime delta);
void alHeapInit(ALHeap *hp, u8 *base, s32 len);

// src/A4B10.c
void guMtxCatL(Mtx *m, Mtx *n, Mtx *res);
void guMtxF2L(f32 mf[4][4], Mtx *m);
void guMtxL2F(f32 mf[4][4], Mtx *m);
void guMtxIdentF(f32 mf[4][4]);

// src/B8C00.c
void sincosd(f64 angle, f64 *sine, f64 *cosine);

// src/9F0A0.c
void alBnkfNew(ALBankFile *file, u8 *table);

// src/B8CD0.c
f64 sind(f64 angle);

// src/B1910.c
double fmod(double x, double y);
double kmc_floor(double x);

// src/A8880.c
void __osSpPcClear(void);

// src/B2870.c
void HuMtxPerspective(Mtx *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);
void HuMtxPerspectiveF(f32 mf[4][4], u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);

// src/A18D0.c
void alSndpDeallocate(HuSndpPlayer *sndp, ALSndId id);

// src/A1810.c
ALSndId alSndpAllocate(HuSndpPlayer *sndp, ALSound *sound);

// src/A1920.c
void alSndpSetSound(HuSndpPlayer *sndp, ALSndId id);
void alSndpPlay(HuSndpPlayer *sndp);
void alSndpStop(HuSndpPlayer *sndp);

// src/A0340.c
ALPan alCSPGetChlPan(ALCSPlayer *seqp, u8 chan);

// src/B3CD0.c
void HuMtxLookAtCamAxesF(f32 m[4][4], LookAtCam *cam, Vec *axes);
void HuMtxPerspectiveParamsF(f32 mf[4][4], u16 *perspNorm, const PerspParams *p);
void HuMtxCatScaleF(const f32 src[4][4], const Vec *scale, f32 dst[4][4]);
void HuMtxL2F(f32 mf[4][4], Mtx *m);
void HuVecCopyXYZ(Vec *out, f32 x, f32 y, f32 z);
void HuVecCopy3F(Vec *out, Vec *a);

// src/A19E0.c
s32 alSndpGetState(HuSndpPlayer *sndp);
void alSndpSetPitch(HuSndpPlayer *sndp, f32 pitch);

// src/A5110.c
void guPerspective(Mtx *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);

// src/B28C0.c
void HuMtxRotAxisF(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z);
void HuMtxScaleF(f32 mf[4][4], f32 x, f32 y, f32 z);
void HuMtxTransF(f32 mf[4][4], f32 x, f32 y, f32 z);
void HuMtxTrans(Mtx *m, f32 x, f32 y, f32 z);

// src/A3930.c
void guLookAtHilite(Mtx *m, LookAt *l, Hilite *h, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp, f32 xl1, f32 yl1, f32 zl1, /*light 1 direction */ f32 xl2, f32 yl2, f32 zl2, /*light 2 direction */ int twidth, int theight);

// src/B45F0.c
void HuMtxRotYF(f32 m[4][4], f32 angle);

// src/B3E00.c
void HuVecSubtract(Vec *out, Vec *a, Vec *b);

// src/B2440.c
f32 HuVecGetLengthSqXYZF(f32 x, f32 y, f32 z);

// src/B3B70.c
s32 HuIsWithin(f32 value, f32 limit);

// src/B3BB0.c
s32 HuIsZeroEps(f32 x);

// src/B14D0.c
f64 kmc_atan2(f64 y, f64 x);

#endif
