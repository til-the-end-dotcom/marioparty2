#ifndef _GAME_MGPLAYER_H
#define _GAME_MGPLAYER_H

#include "ultra64.h"
#include "common_structs.h"

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ s32 unk08;
} MgPlayerMotion;

typedef struct MinigameTimerC {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ f32 unk0C;
} MinigameTimerC;

typedef struct {
    /* 0x000 */ u8 unk00[6];
    /* 0x006 */ u16 unk06;
    /* 0x008 */ s32 unk08;
    /* 0x00C */ s32 unk0C;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ char unk18[9];
    /* 0x021 */ u8 unk21[0x13];
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ f32 unk40;
    /* 0x044 */ f32 unk44;
    /* 0x048 */ f32 unk48;
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ u16 unk50;
    /* 0x052 */ s8 unk52;
    /* 0x053 */ s8 unk53;
    /* 0x054 */ s8 unk54;
    /* 0x055 */ u8 unk55;
    /* 0x056 */ char unk56[1];
    /* 0x057 */ s8 unk57;
    /* 0x058 */ char unk58[1];
    /* 0x059 */ s8 unk59;
    /* 0x05A */ s8 unk5A;
    /* 0x05B */ s8 unk5B;
    /* 0x05C */ char unk5C[4];
    /* 0x060 */ s32 unk60;
    /* 0x064 */ f32 unk64;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ f32 unk6C;
    /* 0x070 */ f32 unk70;
    /* 0x074 */ f32 unk74;
    /* 0x078 */ char unk78[0x14];
    /* 0x08C */ f32 unk8C;
    /* 0x090 */ f32 unk90;
    /* 0x094 */ f32 unk94;
    /* 0x098 */ f32 unk98;
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ s16 unkA8;
    /* 0x0AA */ char unkAA[2];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ f32 unkB8;
    /* 0x0BC */ char unkBC[7];
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ s8 unkC4;
    /* 0x0C5 */ char unkC5[3];
    /* 0x0C8 */ omObjData *unkC8;
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ u16 unkD2;
    /* 0x0D4 */ char unkD4[2];
    /* 0x0D6 */ u16 unkD6;
    /* 0x0D8 */ MinigameTimerC timer;
    /* 0x0E8 */ MgPlayerMotion *unkE8;
    /* 0x0EC */ char unkEC[6];
    /* 0x0F2 */ u8 unkF2[0x12];
    /* 0x104 */ s32 unk104[21];
    /* 0x158 */ s32 unk158;
} MgPlayerData;

extern u16 D_800F8FE0_F9BE0;
extern omObjData *D_800FC7B0_FD3B0[];

extern s32 D_800CD438_CE038[][6];

extern u16 D_800FC87A_FD47A;
extern omObjData *D_800FFFD8_100BD8[];

s32 func_80019B9C_1A79C(omObjData *, u16);

void func_8000C460_D060(void);
void func_8000C38C_CF8C(void);
void func_8000C578_D178(u8);
extern omObjData *D_800F9CE0_FA8E0[];
extern u16 D_800FA606_FB206;

#endif
