#ifndef _GAME_MGOBJ_H
#define _GAME_MGOBJ_H

#include "ultra64.h"
#include "game/object.h"

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ u16 flags;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char unk1E[0x7A];
    /* 0x98 */ f32 unk98;
    /* 0x9C */ f32 radius;
    /* 0xA0 */ f32 minX;
    /* 0xA4 */ f32 minZ;
    /* 0xA8 */ f32 maxX;
    /* 0xAC */ f32 maxZ;
    /* 0xB0 */ void *unkB0;
} MgObjWork; // sizeof 0xB4

/* camera position of a move; a table holds the start and the target */
typedef struct LogJamCamSave {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} LogJamCamSave;

void func_8000BE8C_CA8C(omObjData *, f32);
void func_8000BEA4_CAA4(omObjData *, f32);
void func_8000BF24_CB24(omObjData *, f32, f32, f32, f32, f32);
void func_8000BF54_CB54(omObjData *, f32, f32, f32, f32, f32, f32);
void func_8000BF8C_CB8C(omObjData *, f32, f32);
void func_8000BFA8_CBA8(omObjData *, f32, f32, f32);
void func_8000BFF0_CBF0(omObjData *);

extern u8 D_800BF794_C0394;
extern u8 D_800BF798_C0398;
extern f32 D_800BF7A4_C03A4;
extern f32 D_800F94A0_FA0A0;
extern f32 D_80101308_101F08;
extern s32 D_800F9D30_FA930[];

f32 func_800023CC_2FCC(omObjData *, f32, f32, f32, Vec *);
void func_80005110_5D10(void);
s32 func_8000DC10_E810(Vec *, MgObjWork *);
f32 func_8002DBA4_2E7A4(f32, f32, f32, s16 (*)[3], s16 *);
void func_8002F2C4_2FEC4(s16, void *, void *, f32 *);
s16 *func_8002F848_30448(void *);
void func_8003C984_3D584(s16, Vec *);

#endif
