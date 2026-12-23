#ifndef _SIMAN_H
#define _SIMAN_H

#include "ultra64.h"

#define HOS_PRIORITY_SIMGR 0x5A

typedef s32 (*HuSiFuncVoid)(void);
typedef s32 (*HuSiFunc)(void *);

typedef struct functionListEntryt {
    struct functionListEntryt *child;
    HuSiFuncVoid func;
    s16 type;
} functionListEntry;

typedef struct {
    HuSiFunc func;
    //functionListEntry *pFuncListEntry;
    void* arg;
    s32 ret;
    OSMesgQueue *recvQueue;
} unkMesg;

typedef struct {
    s32 unk0[4];
    unkMesg* unkMsg;
} unkMesgWrapper;

void func_8007EA50_7F650(void);
functionListEntry ** func_8007EAF4_7F6F4(functionListEntry* entry);
s32 func_8007EB2C_7F72C(functionListEntry* node);
void func_8007EB8C_7F78C(functionListEntry* entry, s16 type, void* func);
s32 func_8007EBFC_7F7FC(functionListEntry* arg0);
void func_8007EC68_7F868(void* entry);
void func_8007ECD0_7F8D0(s16 type);
s32 func_8007EE0C_7FA0C(unkMesg* siMessg, void* func, void* arg, s32 type);
void func_8007E4D4_7F0D4(unkMesgWrapper*, OSMesgQueue*, s32);
void func_8007ED44_7F944(void* arg0);

extern OSThread D_800ECC50_ED850;

extern functionListEntry* D_800ED600_EE200;
extern functionListEntry* D_800ED604_EE204;

extern OSMesgQueue D_800FA5E0_FB1E0;
extern OSMesgQueue D_800FD3C8_FDFC8;

#endif
