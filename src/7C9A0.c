/*
 * Profiler: measures how long parts of a frame take. The drawing of its bars is empty in this build.
 *
 * Mario Party 3: src/profiler.c.
 */
#include "common.h"
#include "engine/debug.h"

#define PROF_MAX_SAMPLES 10

typedef struct
{
    /* 0x00 */ OSTime rspTime;
    /* 0x08 */ s16 sampleCount;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 colors[PROF_MAX_SAMPLES];
    /* 0x38 */ OSTime startTimes[PROF_MAX_SAMPLES];
    /* 0x88 */ OSTime endTimes[PROF_MAX_SAMPLES];
} ProfSampleBuff;

typedef struct
{
    s16 x;
    s16 y;
} ProfTaskConfig;

extern ProfSampleBuff HuProfSampleBuf;
extern ProfSampleBuff HuProfIntSampleBuf;
extern ProfSampleBuff HuProfSampleBufDisp;
// The graphics task of the profiler, a ScTask. Each field is a variable of its own.
extern s32 HuProfTask;
extern u64 *HuProfTaskDramStack;
extern u64 *HuProfTaskOutputBuff;
extern u64 *HuProfTaskOutputBuffSize;
extern u64 *HuProfTaskYieldDataPtr;
extern Gfx HuProfGfxBuf[];
extern u64 *gThreadOutStack;
extern u64 *gThreadOutStackSize;
extern u64 *gThreadYieldStack;
extern ProfTaskConfig HuProfGfxBarPos;
extern ProfTaskConfig HuProfRspBarPos;
extern OSMesgQueue *HuProfTaskMesgQueue;
extern OSMesgQueue HuProfMesgQ;
extern s32 HuProfTaskMesg;
extern s32 HuProfTaskFlags;
extern u8 *HuProfTaskUcodeBoot;
extern s32 HuProfTaskUcodeBootSize;
extern s32 HuProfTaskUcodeSize;
extern s32 HuProfTaskUcodeDataSize;
extern s32 HuProfTaskDramStackSize;
extern u8 *HuProfTaskDataPtr;
extern s32 HuProfTaskDataSize;
extern s32 HuProfTaskYieldDataSize;
extern s32 HuProfTaskUcode;
extern s32 HuProfTaskUcodeData;
extern void *HuProfMesgBuf;
extern OSTime HuProfRspTime;
extern s16 HuProfGfxSampleNo;
extern s16 HuProfIntSampleNo;

s16 HuProfRecordSample(ProfSampleBuff *buffer, s32 red, s32 green, u32 blue);
OSTime HuProfSampleEnd(ProfSampleBuff *buffer, s16 sampleIdx);
Gfx *HuProfBarsDraw(ProfSampleBuff *samples, Gfx *gfx, s32 row);

// Sets up the profiler's graphics task and message queue. The x/y pairs are stored for the two sample buffers (probably where the bars would be drawn).
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY) {
    HuProfGfxBarPos.x = gfxX;
    HuProfGfxBarPos.y = gfxY;
    HuProfRspBarPos.x = intX;
    HuProfRspBarPos.y = intY;
    HuProfTaskMesgQueue = &HuProfMesgQ;
    HuProfTaskMesg = 0;
    HuProfTask = M_GFXTASK;
    HuProfTaskFlags = OS_TASK_DP_WAIT;
    HuProfTaskUcodeBoot = (u8 *)&rspbootTextStart;
    HuProfTaskUcodeBootSize = (u32)&rspbootTextEnd - (u32)&rspbootTextStart;
    HuProfTaskUcodeSize = SP_UCODE_SIZE;
    HuProfTaskUcodeDataSize = SP_UCODE_DATA_SIZE;
    HuProfTaskDramStackSize = SP_DRAM_STACK_SIZE8;
    HuProfTaskDataPtr = (u8 *)&HuProfGfxBuf;
    HuProfTaskDataSize = 0;
    HuProfTaskYieldDataSize = OS_YIELD_DATA_SIZE;
    HuProfTaskUcode = gUCodeAddresses[ucodeNo * 2];
    HuProfTaskUcodeData = gUCodeAddresses[(ucodeNo * 2) | 1];
    osCreateMesgQueue(&HuProfMesgQ, &HuProfMesgBuf, 3);
}

// Notes the time and waits for the profiler's task to finish.
void HuProfRecordAwaitRsp(void) {
    HuProfRspTime = osGetTime();
    while (osRecvMesg(&HuProfMesgQ, NULL, OS_MESG_NOBLOCK) == 0)
        ;
}

// Starts a timing sample shown in the given color. Returns its index, or -1 if full.
s16 HuProfRecordSample(ProfSampleBuff *buffer, s32 red, s32 green, u32 blue) {

    if (buffer->sampleCount >= PROF_MAX_SAMPLES) {
        return -1;
    }

    buffer->startTimes[buffer->sampleCount] = osGetTime();
    buffer->colors[buffer->sampleCount] = (GPACK_RGBA5551(red, green, blue, 1) << 16) | GPACK_RGBA5551(red, green, blue, 1);

    return buffer->sampleCount++;
}

// Ends a sample and returns how long it took.
OSTime HuProfSampleEnd(ProfSampleBuff *buffer, s16 sampleIdx) {

    if (sampleIdx >= 0) {
        buffer->endTimes[sampleIdx] = osGetTime();
    }

    return buffer->endTimes[sampleIdx] - buffer->startTimes[sampleIdx];
}

// Starts a sample in the first buffer.
s16 HuProfGfxSampleStart(u8 red, u8 green, u8 blue) {
    return HuProfRecordSample(&HuProfSampleBuf, red, green, blue);
}

// Ends a sample in the first buffer.
void HuProfGfxSampleEnd(s16 sampleIdx) {
    HuProfSampleEnd(&HuProfSampleBuf, sampleIdx);
}

// Starts a sample in the second buffer with interrupts off.
s16 HuProfIntSampleStart(u8 red, u8 green, u8 blue) {
    s16 sampleIdx;
    u32 mask;

    mask = osSetIntMask(OS_IM_NONE);
    sampleIdx = HuProfRecordSample(&HuProfIntSampleBuf, red, green, blue);
    osSetIntMask(mask);
    return sampleIdx;
}

// Ends a sample in the second buffer with interrupts off.
void HuProfIntSampleEnd(s16 sampleIdx) {
    u32 mask;

    mask = osSetIntMask(OS_IM_NONE);
    HuProfSampleEnd(&HuProfIntSampleBuf, sampleIdx);
    osSetIntMask(mask);
}

// Empties the first buffer and stamps the frame time.
void HuProfGfxReset(void) {
    u32 mask;

    HuProfGfxSampleNo = 0;
    mask = osSetIntMask(OS_IM_NONE);
    HuProfSampleBuf.rspTime = HuProfRspTime;
    osSetIntMask(mask);
}

// Copies the first buffer for display.
void HuProfGfxCopy(void) {
    u32 mask;

    mask = osSetIntMask(OS_IM_NONE);
    bcopy(&HuProfSampleBuf, &HuProfSampleBufDisp, sizeof(ProfSampleBuff));
    osSetIntMask(mask);
}

// Empties the second buffer and stamps the frame time.
void HuProfIntReset(void) {
    HuProfIntSampleNo = 0;
    HuProfIntSampleBuf.rspTime = HuProfRspTime;
}

// Empty.
void HuProfStub(void) {
}

// Would draw the bars of the samples; empty in this build.
Gfx *HuProfBarsDraw(ProfSampleBuff *samples, Gfx *gfx, s32 row) {
    return gfx;
}

// Builds the profiler's display list and hands it to the scheduler.
void HuProfDraw(void) {
    Gfx *gfx = HuProfGfxBuf;

    HuProfTaskDramStack = gThread3Stack;
    HuProfTaskYieldDataPtr = gThreadYieldStack;
    HuProfTaskOutputBuff = gThreadOutStack;
    HuProfTaskOutputBuffSize = gThreadOutStackSize;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gfx = HuProfBarsDraw(&HuProfSampleBufDisp, gfx, 0);
    gfx = HuProfBarsDraw(&HuProfIntSampleBuf, gfx, 2);
    gDPFullSync(gfx++);
    gSPEndDisplayList(gfx++);
    osJamMesg(&HuSchedTaskMesgQ, &HuProfTask, OS_MESG_NOBLOCK);
}
