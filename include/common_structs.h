#ifndef _COMMON_STRUCTS_H_
#define _COMMON_STRUCTS_H_

#include "ultra64.h"

#ifndef __GNUC__
#define __attribute__(x) // libm is compiled with IDO, which has no attributes
#endif

typedef struct Vec{
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct unkfunc_8001AFD8 {
    s16 unk0;
    struct unkfunc_8001AFD8* unk4; //is this correct?
    s16 unk8;
} unkfunc_8001AFD8;

typedef struct unkfunc_8007EE0C {
    void* GetEepTypeFunc; //func pointer
    unkfunc_8001AFD8* unk4; //is this correct?
    s32 unk8;
    OSMesgQueue* mesgQueue;
} unkfunc_8007EE0C;

typedef struct UnkEep {
    u16 unk0;
    char unk2[2];
    u8* unk4;
    u16 unk8;
} UnkEep;

typedef struct OvlEntrypoint {
/* 0x00 */ s16 index;
/* 0x04 */ void (*fn)(void);
} OvlEntrypoint;

typedef struct GW_SYSTEM {
    /* 0x00 - 800F93A8 */ s16 unk_00;
    /* 0x02 - 800F93AA */ s16 current_board_index;
    /* 0x04 - 800F93AC */ s16 current_game_length; // 00=Lite Play,01=Standard Play,02=Full Play,03=Custom Play
    /* 0x06 - 800F93AE */ s16 total_turns;
    /* 0x08 - 800F93B0 */ s16 current_turn;
    /* 0x0A - 800F93B2 */ s16 unk_0A;
    /* 0x0C - 800F93B4 */ s16 star_spawn_indices[7];
    /* 0x1A - 800F93C2 */ s16 unk_1A;
    /* 0x1C - 800F93C4 */ s16 unk_1C;
    /* 0x1E - 800F93C6 */ s16 current_player_index;
    /* 0x20 - 800F93C8 */ s16 chosenMinigameIndex;
    /* 0x22 - 800F93CA */ s16 curPlayerAbsSpaceIndex;
    /* 0x24 - 800F93CC */ char unk_24[1];
    /* 0x25 - 800F93CD */ s8 unk_25;
    /* 0x26 - 800F93CE */ s8 unk_26;
    /* 0x27 - 800F93CF */ char unk_27[1];
} GW_SYSTEM; //sizeof 0x28?

typedef struct omOvlHisData { //Object Manager History Data
/* 0x00 */ s32 overlayID;
/* 0x04 */ s16 event;
/* 0x06 */ u16 stat;
} omOvlHisData; //sizeof 0x08

struct Object_s;

typedef struct GW_PLAYER {
/* 0x00 */ u8 group; //for which group you belong to in a minigame
/* 0x01 */ u8 cpu_difficulty;
/* 0x02 */ u8 cpu_difficulty2; //copied from 0x01 for some reason..?
/* 0x03 */ u8 port;
/* 0x04 */ u8 character;
/* 0x05 */ char unk_05; //likely padding
/* 0x06 */ u16 flags;
/* 0x08 */ s16 coins;
/* 0x0A */ s16 coins_mg;
/* 0x0C */ s16 coins_mg_bonus; //coins won on current minigame, also stores battle placement briefly
/* 0x0E */ s16 stars;
/* 0x10 */ s16 cur_chain_index;
/* 0x12 */ s16 cur_space_index;
/* 0x14 */ s16 next_chain_index;
/* 0x16 */ s16 next_space_index;
/* 0x18 */ char unk_18;
/* 0x19 */ s8 item;
/* 0x1A */ s8 turn_status;
/* 0x1B */ u8 player_space_color; //(color for minigame dividing)
/* 0x1C */ u8 turn; //player index
/* 0x1D */ char unk_1D[3];
/* 0x20 */ void* unk_20;
/* 0x24 */ struct Object_s* player_obj;
/* 0x28 */ s16 coins_total;
/* 0x2A */ s16 coins_max; //used for coin star
/* 0x2C */ u8 happening_spaces_landed_on;
/* 0x2D */ u8 red_spaces_landed_on;
/* 0x2E */ u8 blue_spaces_landed_on;
/* 0x2F */ u8 chance_spaces_landed_on;
/* 0x30 */ u8 bowser_spaces_landed_on;
/* 0x31 */ u8 battle_spaces_landed_on;
/* 0x32 */ u8 item_spaces_landed_on;
/* 0x33 */ u8 bank_spaces_landed_on;
} GW_PLAYER __attribute__((aligned(4))); //sizeof 0x34
//P1 800FD2C0, P2 800FD2F4, P3 800FD328, P4 800FD35C

typedef struct SpriteStuff {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk1;                             /* inferred */
    /* 0x02 */ s8 unk2[2];                             /* inferred */
    /* 0x04 */ char pad4[2];                        /* maybe part of unk2[4]? */
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ char pad7[1];
    /* 0x08 */ s16 unk_08;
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
    /* 0x30 */ s32 unk30;                           /* inferred */
    /* 0x34 */ char pad34[2];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[12];
    /* 0x44 */ s16 unk_44[2];
} SpriteStuff;                                      /* size = 0x48 */

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f; //sizeof 0x8

typedef struct HeapNode {
    s32 size;
    u8 heap_constant;
    u8 active; // bool
    struct HeapNode* prev;
    struct HeapNode* next;
} HeapNode;

typedef struct SpaceData {
/* 0x00 */ s8 unk_00;
/* 0x01 */ u8 space_type; // enum board_space_type
/* 0x02 */ s16 unk_02;
/* 0x04 */ s32 unk_04;
/* 0x08 */ Vec coords;
/* 0x14 */ Vec rot;
/* 0x20 */ void* event_list;
} SpaceData;

typedef struct UnkomOvl {
    s32 unk_00; //overlay number
    u8 type;
    u8 unk_05;
    u16 unk_06;
} UnkomOvl; //sizeof 8

#include "game/object.h"

#define DICE_TOTAL 3

typedef struct UnkDiceRelated {
    /* 0x00 */ s8         unk_00;      // dice number is shown even when the value is 0
    /* 0x01 */ s8         unk_01;
    /* 0x02 */ s8         predecidedRollValue[DICE_TOTAL];   // forced roll values, indexed by unk_08
    /* 0x05 */ s8         rollValue[DICE_TOTAL];   // rolled values, indexed by unk_08
    /* 0x08 */ s8         rollValueIdx;      // current roll index (0-2)
    /* 0x09 */ s8         unk_09;
    /* 0x0A */ s8         unk_0A;      // dice mode; 5 = blank face
    /* 0x0B */ s8         unk_0B;
    /* 0x0C */ s8         unk_0C;
    /* 0x0D */ s8         unk_0D;
    /* 0x0E */ s16        sprites[DICE_TOTAL];   // sprite groups, indexed by unk_08
    /* 0x14 */ s16        unk_14;
    /* 0x16 */ s16        unk_16;      // model/anim handle, -1 = none
    /* 0x18 */ s16        unk_18;      // model/anim handle, -1 = none
    /* 0x1A */ s16        unk_1A[6];   // sub-handles, -1 = none
    /* 0x26 */ s16        unk_26;      // handle, -1 = none
    /* 0x28 */ s16        unk28;      // sound handle, -1 = none
    /* 0x2A */ s16        unk2A;
    /* 0x2C */ void      *unk_2C;      // DataRead blob
    /* 0x30 */ void      *unk_30;      // DataRead blob
    /* 0x34 */ omObjData *dice;
    /* 0x38 */ omObjData *unk_38;
    /* 0x3C */ omObjData *omObj;
    /* 0x40 */ f32 unk40;                           /* inferred */
    /* 0x44 */ f32 unk44;                           /* inferred */
    /* 0x48 */ f32 unk48;                           /* inferred */
} UnkDiceRelated;

typedef struct MinigameTable {
    /* 0x00 */ u8 minigameType;
    /* 0x01 */ char unk_01[5];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ char unk_0E[6];
} MinigameTable;

typedef struct RGB2 {
    s32 r;
    s32 g;
    s32 b;
} RGB2;

typedef struct RGB {
/* 0x00 */ u8 r;
/* 0x01 */ u8 g;
/* 0x02 */ u8 b;
} RGB;

typedef struct str800D5298 {
    s32 unk0;
    s32 unk4;
    void *unk8; // mbf0 rom
    void *unkC; // sbf0 rom
    void *unk10; // fxd0 rom
    void *unk14; // audio ram location?
    s32 unk18; // audio ram size?
    s32 unks1C24[3];
    s32 unk28;
    s32 unk2C;
    s32 unks3040[4];
    s32 unk40;
    s32 unk44;
    s32 unks4858[3];
    s16 unk54;
    s16 unk56;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s16 unk70;
    s16 unk72;
    s16 unk74;
} str800D5298;

typedef struct UnkOvl81 {
/* 0x00 */ void* unk0;
/* 0x04 */ void* unk4;
/* 0x08 */ void* unk8;
/* 0x0C */ char unk_0C[0x14];
/* 0x20 */ s16 unk_20;
/* 0x22 */ char unk_22[2];
} UnkOvl81;

typedef struct UnkOvl81_1 {
    s32 unk_00;
    char unk_04[0xC];
} UnkOvl81_1;

typedef struct Unk800D6B48 {
    void* unk_00;
    void* unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s16 unk_18;
} Unk800D6B48;

typedef struct Unk3 {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    omObjData* unk_04;
    s16 winID;
    char unk_0A[2];
    char* unk_0C; //messageID / pointer to message?
    char* unk_10;
} Unk3;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ void **unk08;
    /* 0x0C */ void *unk0C;
    /* 0x10 */ void *unk10;
    /* 0x14 */ void *unk14;
} EspriteBankData;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ void **unk08;
    /* 0x0C */ void *unk0C;
    /* 0x10 */ void *unk10;
    /* 0x14 */ void *unk14;
    /* 0x18 */ s32 unk18;
} D_800CCF58_main_Struct; // sizeof 0x1C

#endif
