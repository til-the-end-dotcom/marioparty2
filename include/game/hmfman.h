#ifndef _GAME_HMFMAN_H
#define _GAME_HMFMAN_H

#include "ultra64.h"
#include "common_structs.h"

#define HU3D_MODEL_MAX 128

typedef struct {
    Gfx* unk00[4];
    void* unk10;
    void* unk14;
    void* unk18;
} HmfModelData_Unk64_Unk3C_Struct;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ s16 unk04[4];
    /* 0x0C */ f32 unk0C[4];
    /* 0x1C */ f32 unk1C[4];
    /* 0x2C */ u8 unk2C[4];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
} HmfModelData_Unk64_Unk60_Unk54_Struct; // size: 0x34

typedef struct {
    /* 0x00 */ s16 unk1E;
    /* 0x02 */ s16 unk20;
    /* 0x04 */ s16 unk22;
    /* 0x06 */ s16 unk24;
    /* 0x08 */ s16 unk26;
    /* 0x0A */ s16 unk28;
    /* 0x0C */ s16 unk2A;
    /* 0x0E */ u16 unk2C;
    /* 0x10 */ u16 unk2E;
    /* 0x12 */ char unk00[0x1C];
    /* 0x2E */ u8 unk1C;
    /* 0x2F */ u8 unk1D;
    /* 0x30 */ char unk30[0x12];
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ char unk4E[2];
    /* 0x50 */ s32 unk50;
    /* 0x54 */ HmfModelData_Unk64_Unk60_Unk54_Struct* unk54;
    /* 0x58 */ void *unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ char unk64[4];
} HmfModelData_Unk64_Unk60_Struct;

typedef struct {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[0x18];
} HmfModelData_Unk64_Unk8C_Struct; // size: 0x1C

typedef struct {
    char unk00[2];
    s16 unk02;
    s16 unk04;
    char unk06[2];
    f32 unk08;
} HmfModelData_Unk64_Unk98_Struct;

typedef struct HmfData_Unk84_Entry2 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E; // width
    /* 0x1F */ u8 unk_1F; // height
    /* 0x20 */ char unk_20[4];
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ struct HmfData_Unk84_Entry2 *unk_30;
} HmfData_Unk84_Entry2; // size: 0x34

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x26];
    /* 0x28 */ Vec unk28;
    /* 0x34 */ Vec unk34;
    /* 0x40 */ Vec unk40;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 *unk50;
    /* 0x54 */ void *unk54;
    /* 0x58 */ f32 unk58[4][4];
} HmfData_Unk80_Entry; // size: 0x98

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x46];
    /* 0x48 */ void *unk48;
    /* 0x4C */ char unk4C[0x40];
} HmfData_Unk68_Entry; // size: 0x8C

// New struct for the array at unk84 (0x10 bytes per entry)
typedef struct {
    u8 unk0[3];
    s8 unk3;
    s8 unk4;
    u8 unk5[4];
    u8 unk9;
    u8 unkA[2];
    HmfData_Unk84_Entry2* unkC;  // Pointer to something with unk30 field
} HmfData_Unk84_Entry;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk0B[3];
    /* 0x0C */ u8 unk09;
    /* 0x0D */ u8 unk0A;
} HmfData_Unk88_Entry; // size: 0xE

typedef struct {
    /* 0x00 */ s8 unk00; // UnkLightData_unk02?
    /* 0x01 */ s8 unk01;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ s8 unk03;
    /* 0x04 */ s8 unk04;
    /* 0x05 */ s8 unk05;
    /* 0x06 */ s8 unk06;
    /* 0x07 */ char unk07[1];
    /* 0x08 */ Light unk08[1]; // length unknown
} HmfData_UnkD0; // Size unknown

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ char unk02[8];
    /* 0x0A */ u8 unk0A;
    /* 0x0B */ u8 unk0B;
    /* 0x0C */ s8 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;  // Changed from char[2] since it's used as s16
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ char unk22[4];
    /* 0x26 */ s16 unk28;
    /* 0x28 */ s16 unk2A;
    /* 0x2A */ char unk2A_pad[0xE];
    /* 0x38 */ s32 unk38;
    /* 0x3C */ HmfModelData_Unk64_Unk3C_Struct* unk3C;
    /* 0x40 */ void* unk40;
    /* 0x44 */ Vtx* unk44[4];
    /* 0x54 */ void* unk50;
    /* 0x58 */ void *unk54;
    /* 0x5C */ void *unk58;
    /* 0x60 */ u16 *unk5C;
    /* 0x64 */ HmfModelData_Unk64_Unk60_Struct* unk60;
    /* 0x68 */ s16 unk64;
    /* 0x6A */ char unk66[2];
    /* 0x6C */ HmfData_Unk68_Entry* unk68;
    /* 0x70 */ char unk6C[0x14];
    /* 0x84 */ HmfData_Unk80_Entry* unk80;
    /* 0x88 */ HmfData_Unk84_Entry* unk84;  // Array of entries
    /* 0x8C */ HmfData_Unk88_Entry* unk88;
    /* 0x90 */ HmfModelData_Unk64_Unk8C_Struct* unk8C;
    /* 0x94 */ HmfModelData_Unk64_Unk8C_Struct* unk90;
    /* 0x98 */ HmfModelData_Unk64_Unk8C_Struct* unk94;
    /* 0x9C */ HmfModelData_Unk64_Unk98_Struct* unk98;
    /* 0xA0 */ void *unk9C;
    /* 0xA4 */ f32 unkA0;
    /* 0xA8 */ f32 unkA4;
    /* 0xAC */ f32 unkA8;
    /* 0xB0 */ f32 unkAC;
    /* 0xB4 */ void *unkB0;
    /* 0xB8 */ s32 unkB4;
    /* 0xBC */ void *unkBC;
    /* 0xC0 */ void* unkC0; // light data only?
    /* 0xC4 */ void *unkC4;
    /* 0xC8 */ u8 *unkC8;
    /* 0xCC */ Gfx ***unkCC;
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ void (*unkD4)(f32 (*)[4], f32, f32, f32);
    /* 0xD8 */ void (*unkD8)(f32 (*)[4], f32, f32, f32);
    /* 0xDC */ s32 unkDC;
} HmfData; // size: 0xE0

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
} HmfModelData_UnkBC_Unk58_Struct; // size: 0x30

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ void (*unk18)(s16);
    /* 0x1C */ Vec unk1C;
    /* 0x28 */ Vec unk28[4];
    /* 0x58 */ HmfModelData_UnkBC_Unk58_Struct *unk58;
} HmfModelData_UnkBC_Struct; // size: 0x5C

typedef struct HmfModel {
    /* 0x00 */ s8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ s8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec rot;
    /* 0x34 */ Vec scale;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ HmfData* hmf;
    /* 0x68 */ HmfData* unk68;
    /* 0x6C */ HmfData* unk6C;
    /* 0x70 */ void (*unk70)(Gfx**, s32, s32);
    /* 0x74 */ f32 mtx[16];
    /* 0xB4 */ struct HmfModel* unkB4;
    /* 0xB8 */ void *unkB8;
    /* 0xBC */ HmfModelData_UnkBC_Struct* unkBC;
} HmfModel; // Size 0xC0

s16 Hu3DModelCreate(u8*, u32);
s32 func_80027D3C_2893C(s16 linkMdlId);
 // unsure about second arg. Gfx*?
s16 func_8002838C_28F8C(s32 arg0, void (*arg1)(Gfx**, s32, s32), u8 arg2);
void func_800283DC_28FDC(s16);

void func_800295D4_2A1D4(u32 arg0, u32 arg1);
void func_80029708_2A308(u8 arg0);
void func_80029714_2A314(s16 arg0, f32 x, f32 y, f32 z);
void func_8002979C_2A39C(s16 arg0, f32 x, f32 y, f32 z);
void func_800297E8_2A3E8(s16 arg0, f32 x, f32 y, f32 z);
void func_800298A4_2A4A4(s16 arg0, s32 arg1, s32 arg2);
void HmfModelObjAttrSet(s16 arg0, s32 arg1, s32 arg2);
void func_80029A8C_2A68C(s16);
s32 func_80029AFC_2A6FC(s16);
void func_80029B80_2A780(s16, s16);
void func_80029BF0_2A7F0(s16, s16, s16, s16, s16);
void func_80029C74_2A874(s16, f32);
f32 func_80029CE4_2A8E4(s16 modelId);
f32 func_80029D0C_2A90C(s16 modelId);
s16 func_80029E14_2AA14(s16 modelId);
f32 func_80029E3C_2AA3C(s16 arg0);
void func_80029FBC_2ABBC(s16 modelId, f32 arg1);
void func_8002C570_2D170(s16 modelId);
void func_80029E80_2AA80(s16, s16, s16);

void func_80029FE4_2ABE4(s16, f32);
void func_8002A00C_2AC0C(s16);
void func_8002C59C_2D19C(s32, s32, s32, s32, u8);
s32 func_8002C8B8_2D4B8(void*, s32);
void func_8002C9C0_2D5C0(s16, s16);
void func_8002CA48_2D648(s32, s32, s32);

void func_8002D4A0_2E0A0(s16);

extern HmfModel* D_800FC834_FD434;

void func_80062CD8_638D8(s16);

void func_80029EDC_2AADC(s16, s16);

void Hu3DModelScaleSet(s16 arg0, f32 x, f32 y, f32 z);

void func_800277B0_283B0(void* arg0, void* arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5);

typedef struct UnkStruct_800CBB60 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s32 unk20;
} UnkStruct_800CBB60;

typedef struct UnkStruct_80016784 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} UnkStruct_80016784;

UnkStruct_80016784 *func_800231D8_23DD8(s16 arg0, s16 arg1);
void func_80023A08_24608(s16 arg0, UnkStruct_80016784 *arg1, s16 arg2);

#endif
