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

typedef struct OvlEntrypoint {
/* 0x00 */ s16 index;
/* 0x04 */ void (*fn)(void);
} OvlEntrypoint;

typedef struct GW_SYSTEM {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 current_board_index;
    /* 0x04 */ s16 current_game_length; // 00=Lite Play,01=Standard Play,02=Full Play,03=Custom Play
    /* 0x06 */ s16 total_turns;
    /* 0x08 */ s16 current_turn;
    /* 0x0A */ s16 current_star_spawn;
    /* 0x0C */ s16 star_spawn_indices[7];
    /* 0x1A */ s16 star_flag;
    /* 0x1C */ s16 current_star_space;
    /* 0x1E */ s16 current_player_index;
    /* 0x20 */ s16 chosenMinigameIndex;
    /* 0x22 */ s16 curPlayerAbsSpaceIndex;
    /* 0x24 */ char save_mode[1];
    /* 0x25 */ s8 show_minigame_explanations;
    /* 0x26 */ s8 message_speed;
    /* 0x27 */ char unk_27[1];
} GW_SYSTEM; //sizeof 0x28?

typedef struct omOvlHisData { //Object Manager History Data
/* 0x00 */ s32 overlayID;
/* 0x04 */ s16 event;
/* 0x06 */ u16 stat;
} omOvlHisData; //sizeof 0x08

struct Object_s;

// Flags of GW_PLAYER.
enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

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
/* 0x20 */ void* scale_proc;
/* 0x24 */ struct Object_s* player_obj;
/* 0x28 */ s16 coins_total;
/* 0x2A */ s16 coins_max; //used for coin star
/* 0x2C */ s8 happening_spaces_landed_on;
/* 0x2D */ s8 red_spaces_landed_on;
/* 0x2E */ s8 blue_spaces_landed_on;
/* 0x2F */ s8 chance_spaces_landed_on;
/* 0x30 */ s8 bowser_spaces_landed_on;
/* 0x31 */ s8 battle_spaces_landed_on;
/* 0x32 */ s8 item_spaces_landed_on;
/* 0x33 */ s8 bank_spaces_landed_on;
} GW_PLAYER __attribute__((aligned(4))); //sizeof 0x34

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
/* 0x00 */ s8 flags;
/* 0x01 */ u8 space_type; // enum board_space_type
/* 0x02 */ s16 attr;
/* 0x04 */ s32 unk_04;
/* 0x08 */ Vec coords;
/* 0x14 */ Vec rot;
/* 0x20 */ void* event_list;
} SpaceData;

typedef struct MgInfo {
    /* 0x00 */ s32 ovlNo;
    /* 0x04 */ u8 type; // minigame type
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u16 picture; // bits 0-11: picture in the data, 12-14: number of versions - 1, 15: set for minigames that are not on the list
} MgInfo; //sizeof 8

#include "game/object.h"

#define DICE_TOTAL 3

typedef struct MBDiceWork {
    /* 0x00 */ s8         eventFace;      // dice number is shown even when the value is 0
    /* 0x01 */ s8         eventResult;
    /* 0x02 */ s8         predecidedRollValue[DICE_TOTAL];   // forced roll values, indexed by rollValueIdx
    /* 0x05 */ s8         rollValue[DICE_TOTAL];   // rolled values, indexed by rollValueIdx
    /* 0x08 */ s8         rollValueIdx;      // current roll index (0-2)
    /* 0x09 */ s8         nextType;
    /* 0x0A */ s8         type;      // dice mode; 5 = blank face
    /* 0x0B */ s8         numberDispF;
    /* 0x0C */ s8         numberAnimUse;
    /* 0x0D */ s8         unk_0D;
    /* 0x0E */ s16        sprites[DICE_TOTAL];   // sprite groups, indexed by rollValueIdx
    /* 0x14 */ s16        numberAnim;
    /* 0x16 */ s16        blockModel;      // model/anim handle, -1 = none
    /* 0x18 */ s16        model2;      // model/anim handle, -1 = none
    /* 0x1A */ s16        texAnim[6];   // sub-handles, -1 = none
    /* 0x26 */ s16        texAnimData;      // handle, -1 = none
    /* 0x28 */ s16        se;      // sound handle, -1 = none
    /* 0x2A */ s16        seStopF;
    /* 0x2C */ void      *texFile;      // DataRead blob
    /* 0x30 */ void      *texFile2;      // DataRead blob
    /* 0x34 */ omObjData *dice;
    /* 0x38 */ omObjData *obj2;
    /* 0x3C */ omObjData *omObj;
    /* 0x40 */ f32 explodeShrink;                           /* inferred */
    /* 0x44 */ f32 explodeSpread;                           /* inferred */
    /* 0x48 */ f32 swing;                           /* inferred */
} MBDiceWork;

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

// HuAudSettings.flags: which values were given. The two highest bits are requests.
#define SND_CFG_MBF 0x1
#define SND_CFG_SBF 0x2
#define SND_CFG_FXD 0x4
#define SND_CFG_HEAP 0x8
#define SND_CFG_FREQUENCY 0x10
#define SND_CFG_MAX_VOICES 0x20
#define SND_CFG_MAX_UPDATES 0x40
#define SND_CFG_REVERB_TYPE 0x80
#define SND_CFG_FX_PARAMS 0x100
#define SND_CFG_AI_BUFFERS 0x200
#define SND_CFG_DMA_BUFFERS 0x400
#define SND_CFG_DMA_SIZE 0x800
#define SND_CFG_BUFFER_LIFE 0x1000
#define SND_CFG_FREQ_FACTOR 0x2000
#define SND_CFG_FREQ_DIVISOR 0x4000
#define SND_CFG_SYNTH_FLAGS 0x8000
#define SND_CFG_MUS_VOICES 0x10000
#define SND_CFG_MUS_EVENTS 0x20000
#define SND_CFG_SFX_CHANNELS 0x40000
#define SND_CFG_SFX_EVENTS 0x80000
#define SND_CFG_THREAD_PRI 0x100000
#define SND_CFG_THREAD_ID 0x200000
#define SND_CFG_SCHED_CLIENT 0x400000
#define SND_CFG_PI_HANDLE 0x800000
#define SND_CFG_RESET_FX 0x40000000 // forget the reverb settings
#define SND_CFG_RESET 0x80000000    // forget all settings

// Settings of the sound driver. The flags say which fields HuSndConfigSet takes over.
typedef struct HuAudSettings {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 fxFlags;
    /* 0x08 */ void *mbf; // ROM address of the samples and music
    /* 0x0C */ void *sbf; // ROM address of the sound effects
    /* 0x10 */ void *fxd; // ROM address of the effect settings
    /* 0x14 */ void *heapStart;
    /* 0x18 */ s32 heapSize;
    /* 0x1C */ s32 outputFrequency;
    /* 0x20 */ s32 maxVoices;
    /* 0x24 */ s32 maxUpdates;
    /* 0x28 */ s32 fxPresetNo;
    /* 0x2C */ s32 *fxParams;
    /* 0x30 */ s32 numAiBuffers;
    /* 0x34 */ s32 numDmaBuffers;
    /* 0x38 */ s32 dmaBufferSize;
    /* 0x3C */ s32 bufferLifetime;
    /* 0x40 */ s32 frequencyFactor;
    /* 0x44 */ s32 frequencyDivisor;
    /* 0x48 */ u32 synthFlags;
    /* 0x4C */ s32 musVoiceNum;
    /* 0x50 */ s32 musEventNum;
    /* 0x54 */ s32 fxChannelNum;
    /* 0x58 */ s32 fxEventNum;
    /* 0x5C */ s32 threadPriority;
    /* 0x60 */ s32 threadId;
    /* 0x64 */ s32 schedClient;
    /* 0x68 */ OSPiHandle *piHandle;
    /* 0x6C */ void *headerBuf; // start of the sound file, 0x40 bytes
    /* 0x70 */ s16 fxPresetNum;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 fxType;
} HuAudSettings;

typedef struct MBHelpWin {
    u8 type;
    u8 hideF;
    s16 y;
    omObjData* obj;
    s16 winID;
    char unk_0A[2];
    char* mesBuf; //messageID / pointer to message?
    char* insertMes;
} MBHelpWin;

#endif
