#ifndef __PAD_H
#define __PAD_H

#include "engine/siman.h"
#include "engine/input.h"

#define PAD_NOT_INSERTED 0

typedef struct {
    OSContPad pad;
    s32 unk[4];
} HuPad;

extern s16 D_800D8180_D8D80;
extern s16 D_800D8182_D8D82;
extern s16 D_800D8184_D8D84;
extern u8 D_800D818A_D8D8A[];
extern u16 D_800F8700_F9300[];
extern u16 D_800F9D24_FA924[];
extern s16 D_800FC9BE_FD5BE[];
extern u16 D_800FD410_FE010[];
extern s16 D_800FD468_FE068[];
extern s16 gNumOfControllers;
extern s8 D_800FDC94_FE894[];

extern s16 D_800D819C_D8D9C;
extern OSMesgQueue D_800D81A0_D8DA0;

extern functionListEntry D_800D8190_D8D90;

extern OSContPad D_800D8040_D8C40[8];

extern s8 D_800D818E_D8D8E;
extern s8 D_800D818F_D8D8F;

extern s8 D_800D8186_D8D86[];

s32 func_80016840_17440(u16* channel);
s16 func_800169AC_175AC(s16 ch, s32 arg1);
s32 func_80016A44_17644(s32 arg0);
void func_80016BBC_177BC(s8 arg0, s8 arg1);
s16 func_80016BD0_177D0(void);
void func_80017228_17E28(void);
void func_80017244_17E44(void);
void func_80017294_17E94(void);
s32 HuGetPadInserted(s16 padNum);

#endif
