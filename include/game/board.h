#ifndef _GAME_BOARD_H
#define _GAME_BOARD_H

#include "common.h"
#include "game/object.h"
#include "functions.h"
#include "math.h"
#include "game/data.h"
#include "game/malloc.h"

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
        u8 data_u8[4];
    } node_data2;
} DecisionTreeNonLeafNode; // sizeof 0x0C

typedef struct UnkVibrateProcess {
    s16 playerNo;
    s16 vibrateStrength;
    s16 sleepTime;
    Process *proc;
} UnkVibrateProcess;

/* a player's item window */
typedef struct Unk3 {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    omObjData *unk_04;
    s16 winID;
    char unk_0A[2];
    char *unk_0C;
} Unk3; // sizeof 0x10

/* per-board progress, cleared when a board starts */
typedef struct BoardData {
    /* 0x00 - 800F8CE4 */ s16 data[23]; // meaning depends on the board
    /* 0x2E - 800F8D12 */ s16 unk_2E;
    /* 0x30 - 800F8D14 */ s16 unk_30;
    /* 0x32 - 800F8D16 */ s16 unk_32;
    /* 0x34 - 800F8D18 */ s16 unk_34;
    /* 0x36 - 800F8D1A */ s16 unk_36;
    /* 0x38 - 800F8D1C */ s16 unk_38;
    /* 0x3A - 800F8D1E */ s16 unk_3A;
    /* 0x3C - 800F8D20 */ s16 unk_3C;
} BoardData;

extern BoardData D_800F8CE4_F98E4;

/* a loaded HMF model, indexed by omObjData model id */
typedef struct HmfModelData {
    /* 0x00 */ char unk_00[0x74];
    /* 0x74 */ f32 mtx[4][4];
    /* 0xB4 */ char unk_B4[0xC];
} HmfModelData; // sizeof 0xC0

extern HmfModelData *D_800FC834_FD434;
extern Object *D_800CC1F0_CCDF0; // Bowser suit model
typedef struct UnkBoard {
/* 0x00 */ s16 unk_00;
/* 0x02 */ s16 unk_02;
/* 0x04 */ Object* unk_04;
/* 0x08 */ omObjData* unk_08;
} UnkBoard;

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

extern s8 D_800CCC16;
extern s8 D_800FDC9C_FE89C;
extern s16 D_800FA198_FAD98;
extern s16 D_800FC734_FD334;

SpaceData *GetSpaceData(s16 spaceIdx);
GW_PLAYER *BoardPlayerGet(s32 playerNo);
s16 GetCurrentPlayerIndex(void);

void func_80041B40_42740(s32 arg0);
void func_80041B60_42760(s8 arg0, Vec *arg1, s16 arg2, s16 arg3);
s32 func_80041AEC_426EC(s8 arg0, Object *arg1, s16 arg2, s16 arg3);
f32 func_80042BE0_437E0(Vec *arg0);
Object *func_80043510_44110(s32 modelId, s32 *motions);
Object *MBModelFileCreate(s32 dirAndFile, s32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_80056754_57354(Object *arg0);
void func_800297E8_2A3E8(s16 model, f32 x, f32 y, f32 z);
void func_8002D0A0_2DCA0(s16 model, u8 alpha);
void func_8002D124_2DD24(s16 model);
void *func_80027154_27D54(s32 size, s16 tag);
void func_80043DAC_449AC(Object *arg0);
Object *func_80043F7C_44B7C(Object *src);
void func_80044258_44E58(Object *arg0);
void func_800442DC_44EDC(Object *arg0);
void func_8004430C_44F0C(Object *arg0);
void func_80044494_45094(Object *arg0, s16 arg1, u16 arg2);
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
void func_800556F4_562F4(s16 spaceIdx, s16 arg1);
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
void func_80066F6C_67B6C(board_overlay_entrypoint *arg0, s16 arg1);
s16 func_800670B0_67CB0(void);
void func_80067170_67D70(s16 playerIndex, s16 vibrationStrength);
UnkVibrateProcess *func_800672BC_67EBC(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void func_8006735C_67F5C(UnkVibrateProcess *arg0);
void func_80067C6C_6886C(s32 pad);

void func_80054C78_55878(s16 spaceIdx, s16 *link, s16 *index);
void func_800650BC_65CBC(void);
void func_80078FF8_79BF8(void);
void func_8008F624_90224(u8 r, u8 g, u8 b);
void func_800115B4_121B4(s32 arg0);

void func_800B3B80_B4780(f32 mtx[4][4], f32 angle);
void func_8005070C_5130C(void);
void func_80055E90_56A90(s32 messageId);
void func_80056B78_57778(Vec *arg0, Vec *arg1, Vec *arg2, s16 arg3);
void func_8006296C_6356C(s16 playerNo, f32 *x, f32 *y);
void func_800629AC_635AC(s16 playerNo, s16 x, s16 y);
void func_800636F8_642F8(s32 arg0);
s16 func_800632FC_63EFC(void);

s16 SprCreate(u16 count, u16 prio);
s16 SprAnimRead(void *data);
void SprAnimSet(s16 group, s16 member, s16 anim, u16 arg3);
void SprPrioSet(s16 group, s16 member, u16 prio);
void SprAttrSet(s16 group, s16 member, s32 attr);
void SprKill(s16 group);
void SprAnimKill(s16 anim);
void SprPosSet(s16 group, s16 member, s16 x, s16 y);
void SprScaleSet(s16 group, s16 member, f32 x, f32 y);
void func_8008225C_82E5C(s16 group, s16 member, s32 arg2);
void func_800822A8_82EA8(s16 group, s16 member, u16 arg2, s32 arg3);
void func_80082488_83088(s16 group, s16 member, u16 alpha);

void *func_80041A74_42674(s16 playerNo, s16 *links);
void func_800417EC_423EC(void *arg0, s16 arg1, s16 arg2);
s32 func_80041610_42210(void *arg0, s32 arg1);
s32 func_800418D8_424D8(void *arg0);
void func_8004108C_41C8C(void *arg0);
void func_80053AA0_546A0(s32 arg0);
void func_8005734C_57F4C(s16 playerNo, s16 link, s16 idx);
s32 func_8005DCA0_5E8A0(s16 playerNo);
void func_8005DD68_5E968(s32 playerNo, s16 motion, u16 arg2);
void func_80020070_20C70(u32 camNum);

void omPrcSetStatBit(Process *prc, s32 stat);
void omPrcResetStatBit(Process *prc, s32 stat);
void omDelObj(omObjData *obj);
void func_80089284_89E84(s16 winId, s32 mask, s32 flags);
s32 func_8008BB48_8C748(s16 winId, s16 arg1, s32 arg2);
void func_8008CFD0_8DBD0(s16 key0, s16 key1, s16 key2, s16 key3, u8 arg4);
void func_8008D07C_8DC7C(s16 key0, s16 key1, s16 key2, s16 key3);
void func_8008D854_8E454(s16 winId, s16 choice);
s32 func_80057718_58318(void);
s16 func_8007959C_7A19C(s16 seId);
void func_80079848_7A448(s32 seNo);
void func_800B31C0_B3DC0(Vec *out, Vec *a, Vec *b);
void func_800B3200_B3E00(Vec *out, Vec *a, Vec *b);
void func_800B3240_B3E40(Vec *out, f32 scalar, Vec *a);
f32 func_800B1870_B2470(f32 x, f32 y, f32 z);
f32 func_800A4FA0_A5BA0(f32 x);

#endif
