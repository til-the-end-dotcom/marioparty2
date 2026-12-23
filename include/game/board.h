#ifndef _GAME_BOARD_H
#define _GAME_BOARD_H

#include "common.h"

#include "game/hvq.h"

#define CUR_PLAYER -1

typedef struct event_list_entry {
    s16 activation_type;
    s16 execution_type;
    void (*event_fn)();
} event_list_entry;

typedef struct event_table_entry {
    s16 space_index;
    event_list_entry *event_list;
} event_table_entry;

/* node of a CPU player's decision tree */
typedef struct DecisionTreeNonLeafNode {
    u8 type;
    union {
        s32 (*func)();
        u32 data;
        s32 signed_data;
        u16 data_u16[2];
        u8 data_u8[4];
        s8 data_s8[4];
    } node_data1;
    union {
        u32 data;
        struct DecisionTreeNonLeafNode *node_data;
        u16 data_u16[2];
        u8 data_u8[4];
    } node_data2;
} DecisionTreeNonLeafNode; // sizeof 0x0C

typedef struct UnkVibrateProcess {
    s16 playerNo;
    s16 vibrateStrength;
    s16 sleepTime;
    Process *proc;
} UnkVibrateProcess;

#define STARS_MAX 99

#define COINS_MAX 999

#define MINIGAME_ID(id) ((id) + 1)

typedef struct LinkData {
/* 0x00 */ s16 chainIndicies;
/* 0x02 */ s16 unk2;
/* 0x04 */ s16* spaces;
} LinkData;

typedef struct Unk800CD2A0 {
    u8 unk_00;
    s16 unk_02;
} Unk800CD2A0;

typedef struct UnkMBGuideData {
    Object* obj;
    Process* unk_04;
    s16 amount;
    s16 spriteGroup;
} UnkMBGuideData;
typedef struct ScreenPos {
    f32 x;
    f32 y;
} ScreenPos;
typedef struct UnkBoard8 {
    struct UnkBoard8* unk_00; //double check this
    struct UnkBoard8* unk_04; //?
    s16 amount; //number of entries for model, rot, scale, x/y positions
    s16 spriteGroup;
    s16* model;
    f32* unk_10; //rot?
    f32* unk_14; //scale?
    s16* xPositions;
    s16* yPositions;
} UnkBoard8;

typedef struct UnkBoard {
/* 0x00 */ s16 unk_00;
/* 0x02 */ s16 unk_02;
/* 0x04 */ Object* unk_04;
/* 0x08 */ omObjData* unk_08;
} UnkBoard;

typedef struct UnkBoard2 {
/* 0x00 */ s16 unk_00;
/* 0x04 */ Object* obj;
} UnkBoard2;

typedef struct UnkEA790Struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ UnkBoard2** unk_04;
    /* 0x08 */ Process* proc;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unkE;                            /* inferred */
    /* 0x10 */ OSMesgQueue unk10;                   /* inferred */
    /* 0x28 */ void* unk28;                         /* inferred */
    /* 0x2C */ char pad2C[0x3C];                    /* maybe part of unk28[0x10]? */
    /* 0x68 */ GW_PLAYER* player;
} UnkEA790Struct;

typedef struct Name81Alloc {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ Vec *unk0C;
} Name81Alloc;

typedef struct BoardStatus {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ u8 spaceType;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 uiVisible;
    /* 0x07 */ char pad7[1];
    /* 0x08 */ s16 spriteGroup;
    /* 0x0A */ char padA[2];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ char padE[2];
    /* 0x10 */ f32 xPos;
    /* 0x14 */ f32 yPos;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ omObjData* unk30;
    /* 0x34 */ char pad34[2];
    /* 0x36 */ s16 unk_36[2];
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ char unk_3E[4];
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 unk_44[2];
} BoardStatus; // sizeof 0x48

typedef struct HvqHeader {
    u32 magic;
    /* The compressed payload follows the tag inline. */
    union {
        HvqImageHeader image;
        /* SLIDE metadata word; the compressed byte stream follows it. */
        u8 slide[4];
    } data;
} HvqHeader;

typedef struct OverlayBgEntry {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u16 *pixels;
    /* 0x08 */ HvqHeader *compressedData;
    /* 0x0C */ s32 compressedSize;
    /* 0x10 */ u32 romAddr;
} OverlayBgEntry;

typedef struct UnkBoard7 {
    /* 0x00 */ s8  unk_00;
    /* 0x01 */ s8  unk_01;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec vel;
} UnkBoard7;

extern u8 D_800F94C0_FA0C0;
extern s16 D_800F9052_F9C52;
extern s16 D_800E1F52_E2B52;
extern s32 D_800E1F8C_E2B8C;
extern s16 D_800FD80A_FE40A;
extern omOvlHisData D_800E1F58_E2B58[5];
extern Object* D_800CC1F0_CCDF0;
extern s8 D_800FDC9C_FE89C;
extern s16 coinBlockSpaceIndex;
extern s16 starBlockSpaceIndex;
extern s8 D_800CCC16;
extern s16 D_800FA198_FAD98;
extern s16 D_800FC734_FD334;

SpaceData *GetSpaceData(s16 spaceIdx);
GW_PLAYER *BoardPlayerGet(s32 playerNo);
s16 GetCurrentPlayerIndex(void);

void func_80041B40_42740(s32 arg0);
void func_80041B60_42760(s8 arg0, Vec *arg1, s16 arg2, s16 arg3);
s32 func_80041AEC_426EC(s8 arg0, Object *arg1, s16 arg2, s16 arg3);
f32 func_80042BE0_437E0(Vec *arg0);
Object *func_80043510_44110(u8 type, s32 *motions);
Object *MBModelFileCreate(s32 dirAndFile, s32 arg1, f32 arg2, f32 arg3, s32 *arg4);
void func_80056754_57354(Object *arg0);

void func_80043DAC_449AC(Object *arg0);
Object *func_80043F7C_44B7C(Object *src);
void func_80044258_44E58(Object *arg0);
void func_800442DC_44EDC(Object *arg0);
void func_8004430C_44F0C(Object *arg0);
void func_80044494_45094(Object *arg0, s16 arg1, u16 arg2);
void func_800505C4_511C4(UnkMBGuideData *arg0, s16 arg1, s16 arg2);
void func_80044530_45130(Object *arg0, s16 arg1, s32 arg2, s32 arg3, u16 arg4);
s16 func_80044800_45400(DecisionTreeNonLeafNode *tree);
void func_8004B224_4BE24(u8 *output, s32 count);
void func_8004CA14_4D614(s32 playerNo, s32 coins);
void func_8004CA34_4D634(s32 playerNo, s32 coins);
void func_8004D60C_4E20C(s32 idx, void (*func)());
void func_80050860_51460(void);
void func_800508E4_514E4(s16 arg0, s32 arg1);
void func_800509C4_515C4(s16 arg0);
Process *func_80052F70_53B70(f32 arg0);
void func_80053608_54208(f32 arg0);
f32 func_80053614_54214(void);
u16 func_80053620_54220(Vec *arg0);
void func_80053980_54580(f32 arg0);
f32 func_8005398C_5458C(void);
s32 func_80053998_54598(void);
void func_80054268_54E68(f32 arg0);
void func_800542B8_54EB8(s16 arg0);
void func_800542E8_54EE8(s32 arg0, s16 arg1);
s16 func_80054BB0_557B0(u16 linkIdx, u16 spaceIdx);
void func_8005521C_55E1C(s16 spaceIdx, s32 newSpaceType);
void func_8005568C_5628C(event_table_entry *arg0);
s32 func_800556F4_562F4(s16 spaceIdx, s16 arg1);
void func_80055928_56528(s16 *arg0);
void func_8005600C_56C0C(s32 arg0, s32 arg1);
void func_800560A4_56CA4(s32 arg0, s32 arg1);
void func_80056124_56D24(void);
void func_80056144_56D44(void);
void func_80056658_57258(Vec *arg0, Vec *arg1, Vec *arg2);
void func_8005670C_5730C(Vec *out);
s16 func_8005694C_5754C(s8 arg0);
void func_800572E0_57EE0(s16 playerNo, s16 link, s16 idx);
s32 func_8005A358_5AF58(f32 arg0);
void func_800614B4_620B4(s32 playerNo, s32 arg1);
void func_80062824_63424(s32 arg0);
void func_800632F0_63EF0(s32 arg0);
void func_80066C34_67834(u32 arg0);

s16 func_800670B0_67CB0(void);
void func_80067170_67D70(s16 playerIndex, s16 vibrationStrength);
UnkVibrateProcess *func_800672BC_67EBC(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void func_8006735C_67F5C(UnkVibrateProcess *arg0);
void func_80067C6C_6886C(s32 pad);

void func_80054C78_55878(s16 spaceIdx, s16 *link, s16 *index);
void func_800650BC_65CBC(void);

void func_800115B4_121B4(s32 arg0);

s32 func_80057718_58318(void);

f32 func_800B1870_B2470(f32 x, f32 y, f32 z);

Object *func_8005070C_5130C(void);
void func_80055E90_56A90(s32 messageId);
Process *func_80056B78_57778(Vec *arg0, Vec *arg1, Vec *arg2, s32 arg3);
void func_8006296C_6356C(s32 playerNo, f32 *x, f32 *y);
void func_800629AC_635AC(s32 playerNo, s16 x, s16 y);
void func_800636F8_642F8(s32 arg0);
s16 func_800632FC_63EFC(void);

typedef struct BoardData {
    /* 0x00 - 800F8CE4 */ s16 data[23]; // meaning depends on the board
    /* 0x2E - 800F8D12 */ s16 unk_2E;
    /* 0x30 - 800F8D14 */ s16 unk_30;
    /* 0x32 - 800F8D16 */ s16 unk_32;
    /* 0x34 - 800F8D18 */ s16 unk_34;
    /* 0x36 - 800F8D1A */ s16 unk_36;
    /* 0x38 - 800F8D1C */ s16 unk_38;
    /* 0x3A - 800F8D1E */ s16 bank_coins;
    /* 0x3C - 800F8D20 */ s16 unk_3C;
} BoardData;
extern BoardData D_800F8CE4_F98E4;
UnkEA790Struct *func_80041A74_42674(s16 playerNo, s16 *links);
s32 func_800417EC_423EC(UnkEA790Struct *arg0, s16 playerNo, s32 arg2);
s32 func_80041610_42210(UnkEA790Struct *arg0, s32 arg1);
s32 func_800418D8_424D8(UnkEA790Struct *arg0);
void func_8004108C_41C8C(UnkEA790Struct *arg0);
void func_80053AA0_546A0(s32 arg0);
void func_8005734C_57F4C(s16 playerNo, s16 link, s16 idx);
s32 func_8005DCA0_5E8A0(s16 playerNo);
void func_8005DD68_5E968(s32 playerNo, s16 motion, u16 arg2);
void func_80055C88_56888(s32 messageId, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
void func_80055E3C_56A3C(s32 playerNo);
void func_80055E60_56A60(void);
void func_80073410_74010(s16 arg0);
void func_80074DB8_759B8(s32 arg0);
void func_80074FAC_75BAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80075010_75C10(s32 arg0);
void func_80062E10_63A10(s32 bgNo, s16 mapNo, s32 arg2, s32 unused);
void func_80055980_56580(s16 *arg0);
void func_80044D98_45998(void *arg0);

extern s32 D_800E210C_E2D0C;
extern s16 D_800E2110_E2D10;

extern void (*D_800DF718_E0318[14])(void); // item event hooks, set by the board overlays

extern s32 D_800DFE5C_E0A5C;

/* work of the process that func_80049ED4_4AAD4 starts to follow an object */
typedef struct UnkStruct80049ED4 {
    /* 0x00 */ Process *process;
    /* 0x04 */ Object *unk04;
    /* 0x08 */ Object *target;
    /* 0x0C */ Vec unk0C;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u16 unk1E;
} UnkStruct80049ED4;    /* 0x20 */

UnkStruct80049ED4 *func_80049ED4_4AAD4(Object *target, s16 arg1);
void func_80049F90_4AB90(UnkStruct80049ED4 *arg0);

#endif
