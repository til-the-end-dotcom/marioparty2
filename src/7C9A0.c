#include "common.h"

#define PROF_MAX_SAMPLES 10

typedef struct
{
    /* 0x00 */ OSTime unk0;
    /* 0x08 */ s16 sampleCount;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 colors[PROF_MAX_SAMPLES];
    /* 0x38 */ OSTime startTimes[PROF_MAX_SAMPLES];
    /* 0x88 */ OSTime endTimes[PROF_MAX_SAMPLES];
} ProfSampleBuff;

extern ProfSampleBuff D_800E2228_E2E28;
extern ProfSampleBuff D_800E2300_E2F00;
extern ProfSampleBuff D_800E2150_E2D50;
extern OSMesg D_800E2408_E3008;
extern u64 *D_800E2428_E3028;
extern s32 D_800E2430_E3030;
extern s32 D_800E2434_E3034;
extern s32 D_800E2440_E3040;
extern Gfx D_800E2450_E3050[];
extern OSMesgQueue D_800F8F68_F9B68;
extern u64 *D_800FC730_FD330;
extern s32 D_800FC98C_FD58C;
extern s32 D_800F8430_F9030;
extern s32 D_800FA638_FB238;

s16 func_8007BF0C_7CB0C(ProfSampleBuff *buffer, s32 red, s32 green, u32 blue);
OSTime func_8007BFD4_7CBD4(ProfSampleBuff *buffer, s16 sampleIdx);
Gfx *func_8007C24C_7CE4C(ProfSampleBuff *arg1, Gfx *arg2, s32 arg3);
typedef struct
{
    s16 unk0;
    s16 unk2;
} ProfTaskConfig;
extern ProfTaskConfig D_800E2232_E2E32;
extern ProfTaskConfig D_800E230A_E2F0A;
extern OSMesgQueue *D_800E2448_E3048;
extern OSMesgQueue D_800E23E0_E2FE0;
extern s32 D_800E244C_E304C;
extern s32 D_800E240C_E300C;
extern u8 *D_800E2410_E3010;
extern long long int D_800B8590_B9190[], D_800B8660_B9260[];
extern s32 D_800E2414_E3014;
extern s32 D_800E241C_E301C;
extern s32 D_800E2424_E3024;
extern s32 D_800E242C_E302C;
extern u8 *D_800E2438_E3038;
extern s32 D_800E243C_E303C;
extern s32 D_800E2444_E3044;
extern s32 D_800E2418_E3018;
extern s32 *D_800FCE7C_FDA7C;
extern s32 D_800E2420_E3020;
extern void *D_800E23F8_E2FF8;
extern OSTime D_800E23D8_E2FD8;
extern s16 D_800E2230_E2E30;
extern s16 D_800E2308_E2F08;

void func_8007BDA0_7C9A0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    D_800E2232_E2E32.unk0 = arg1;
    D_800E2232_E2E32.unk2 = arg2;
    D_800E230A_E2F0A.unk0 = arg3;
    D_800E230A_E2F0A.unk2 = arg4;
    D_800E2448_E3048 = &D_800E23E0_E2FE0;
    D_800E244C_E304C = 0;
    D_800E2408_E3008 = (OSMesg)1;
    D_800E240C_E300C = 2;
    D_800E2410_E3010 = (u8 *)&D_800B8590_B9190;
    D_800E2414_E3014 = (u32)&D_800B8660_B9260 - (u32)&D_800B8590_B9190;
    D_800E241C_E301C = 0x1000;
    D_800E2424_E3024 = 0x800;
    D_800E242C_E302C = 0x400;
    D_800E2438_E3038 = (u8 *)&D_800E2450_E3050;
    D_800E243C_E303C = 0;
    D_800E2444_E3044 = 0xC00;
    D_800E2418_E3018 = D_800FCE7C_FDA7C[arg0 * 2];
    D_800E2420_E3020 = D_800FCE7C_FDA7C[(arg0 * 2) | 1];
    osCreateMesgQueue(&D_800E23E0_E2FE0, &D_800E23F8_E2FF8, 3);
}

void func_8007BEC4_7CAC4(void) {
    D_800E23D8_E2FD8 = osGetTime();
    while (osRecvMesg(&D_800E23E0_E2FE0, NULL, 0) == 0)
        ;
}

s16 func_8007BF0C_7CB0C(ProfSampleBuff *buffer, s32 red, s32 green, u32 blue) {

    if (buffer->sampleCount >= PROF_MAX_SAMPLES) {
        return -1;
    }

    buffer->startTimes[buffer->sampleCount] = osGetTime();
    buffer->colors[buffer->sampleCount] = (((((red << 8) & 0xF800) | ((green * 8) & 0x7C0) | ((blue >> 2) & 0x3E)) | 1) << 0x10) | (((red << 8) & 0xF800) | ((green * 8) & 0x7C0) | ((blue >> 2) & 0x3E) | 1);

    return buffer->sampleCount++;
}

OSTime func_8007BFD4_7CBD4(ProfSampleBuff *buffer, s16 sampleIdx) {

    if (sampleIdx >= 0) {
        buffer->endTimes[sampleIdx] = osGetTime();
    }

    return buffer->endTimes[sampleIdx] - buffer->startTimes[sampleIdx];
}

s16 func_8007C058_7CC58(u8 red, u8 green, u8 blue) {
    return func_8007BF0C_7CB0C(&D_800E2228_E2E28, red, green, blue);
}

void func_8007C094_7CC94(s16 sampleIdx) {
    func_8007BFD4_7CBD4(&D_800E2228_E2E28, sampleIdx);
}

s16 func_8007C0BC_7CCBC(u8 arg0, u8 arg1, u8 arg2) {
    s16 temp_s0;
    u32 temp_s3;

    temp_s3 = osSetIntMask(1U);
    temp_s0 = func_8007BF0C_7CB0C(&D_800E2300_E2F00, arg0, arg1, arg2);
    osSetIntMask(temp_s3);
    return temp_s0;
}

void func_8007C134_7CD34(s16 sampleIdx) {
    u32 temp_s1;

    temp_s1 = osSetIntMask(1U);
    func_8007BFD4_7CBD4(&D_800E2300_E2F00, sampleIdx);
    osSetIntMask(temp_s1);
}

void func_8007C184_7CD84(void) {
    u32 temp_v0;

    D_800E2230_E2E30 = 0;
    temp_v0 = osSetIntMask(1U);
    D_800E2228_E2E28.unk0 = D_800E23D8_E2FD8;
    osSetIntMask(temp_v0);
}

void func_8007C1D0_7CDD0(void) {
    u32 temp_s0;

    temp_s0 = osSetIntMask(1);
    bcopy(&D_800E2228_E2E28, &D_800E2150_E2D50, sizeof(ProfSampleBuff));
    osSetIntMask(temp_s0);
}

void func_8007C218_7CE18(void) {
    D_800E2308_E2F08 = 0;
    D_800E2300_E2F00.unk0 = D_800E23D8_E2FD8;
}

void func_8007C244_7CE44(void) {
}

// profiler rendering code was stubbed out
Gfx *func_8007C24C_7CE4C(ProfSampleBuff *arg1, Gfx *arg2, s32 arg3) {
    return arg2;
}

void func_8007C254_7CE54(void) {
    Gfx *gfx = D_800E2450_E3050;

    D_800E2428_E3028 = D_800FC730_FD330;
    D_800E2440_E3040 = D_800FA638_FB238;
    D_800E2430_E3030 = D_800FC98C_FD58C;
    D_800E2434_E3034 = D_800F8430_F9030;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gfx = func_8007C24C_7CE4C(&D_800E2150_E2D50, gfx, 0);
    gfx = func_8007C24C_7CE4C(&D_800E2300_E2F00, gfx, 2);
    gDPFullSync(gfx++);
    gSPEndDisplayList(gfx++);
    osJamMesg(&D_800F8F68_F9B68, &D_800E2408_E3008, 0);
}
