#ifndef __MALLOCBLOCK_H
#define __MALLOCBLOCK_H

#include "ultra64.h"

typedef enum
{
    TAG_DELAYED_FREE = -1,
} EHuMemTag;

typedef struct HuMallocHeader
{
    void* data;                    // 0000
    u8 framesLeft;                  // 0004
    s16 tag;                        // 0006
    s32 size;                       // 0008
    s32 creationFrame;              // 000C
    struct HuMallocHeader* prev;   // 0010
    struct HuMallocHeader* next;   // 0014
} HuMallocHeader;

typedef HuMallocHeader *(*HuAllocFunc)(u32 size);
typedef void (*HuFreeFunc)(void* ptr);

extern s16 D_800C9E50_CAA50;
extern s16 D_800C9E52_CAA52;

extern s16 D_800F64C0_F70C0;
extern void* D_800F64D0_F70D0[];

extern HuMallocHeader* D_800FC830_FD430;
extern HuFreeFunc D_800FD440_FE040;
extern HuMallocHeader* D_800FD3E0_FDFE0;
extern u8 D_800FDBCA_FE7CA;

extern void* D_800FDEB0_FEAB0[];
extern HuAllocFunc D_8010164C_10224C;
extern HuMallocHeader* D_801027FC_1033FC;

void func_800270C0_27CC0(HuAllocFunc malloc, HuFreeFunc free);
void* func_80027138_27D38(s32 size);
void* func_80027154_27D54(s32 size, s16 tag);
void func_800271D8_27DD8(void* data);
void func_80027230_27E30(HuMallocHeader* block);
void func_80027274_27E74(s16 tag);
void func_80027340_27F40(void* data);
void func_800273A8_27FA8(s16 arg0);
void func_8002741C_2801C(void);
void func_8002742C_2802C(void);
void func_800274A4_280A4(void);
void func_80027580_28180(void* data, s16 tag);

#endif
