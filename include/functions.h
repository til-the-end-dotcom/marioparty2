#ifndef _FUNCTIONS_H_
#define _FUNCTIONS_H_

#include "ultra64.h"
#include "common_structs.h"
#include "process.h"
#include "game/hmfman.h"

void func_80062B14_63714(void);

void _SetFlag(s32);
void _ClearFlag(s32);
void func_80044F88_45B88(s32, s32);
void func_80045184_45D84(s32, s32);
void func_800451F8_45DF8(s32, s32);
void func_800453C4_45FC4(s32, s16);
void func_80045488_46088(s32, s32);
void func_800455CC_461CC(s32, s32);
Unk3 *func_8004CC7C_4D87C(s16, s16, u8);
void func_8004CD70_4D970(Unk3 *arg0);
void func_80079128_79D28(void);
void func_801028CC_29795C(void);
void func_80088640_89240(void);
void func_8008CE5C_8DA5C(void);

 

void func_80062BE0_637E0(void);

// s16 func_8003F6F0_402F0(s16);
void func_80062A70_63670(s32, s16, s16);
void func_80062CC0_638C0(void);
void func_80063178_63D78(void);
void func_80063844_64444(void);
s32 func_800638C8_644C8(void);

u16 GetSaveFileChecksum(u16 checksumAddrOffset, u16 size);
void func_8001AFD8_1BBD8(s32 arg0, UnkEep* arg1, s16 arg2);

void func_80018E30_19A30(s32);
void func_80050A30_51630(u8*);
void func_80050E00_51A00(s32);

void func_8005E570_5F170(void);
void func_800433D8_43FD8(void);
void func_800581A0_58DA0(void);
void func_800593C0_59FC0(void);
void func_8005965C_5A25C(void);
void func_8005E2B8_5EEB8(void);
void func_8005E260_5EE60(s16);
void func_80050AE0_516E0(void);
void func_80050E1C_51A1C(void);

s32 func_8003F6F0_402F0(s16);

void func_800727F0_733F0(void);
s16 PlayMusic(s16 musId);
s32 func_80018E78_19A78(); // get current cam index (one caller passes an argument)

s32 func_80078EC8_79AC8(void);
void func_80078FF8_79BF8(void);
void func_800794F0_7A0F0(s8);
void func_8001122C_11E2C(s32, s32);
void func_800116B4_122B4(s32, s32);
void func_80066F6C_67B6C(OvlEntrypoint*, s16);
s32 func_80020EBC_21ABC(void*, s32, u8);
s32 func_8003D8F0_3E4F0(HmfData*, void*, s32, char*);
void func_8007C668_7D268(void);
s32 GWBoardFlagCheck(s32);
void func_8000E38C_EF8C(str800D5298* arg0);
void func_8000EA88_F688(u32 arg0);
void func_80020E70_21A70(void);
void func_80021490_22090(s32 arg0);
void GWInit(void);
void func_80068088_68C88(s16 arg0, u16 arg1);
void func_80068B80_69780(u32 stringsRomPtr);
void func_8007C5D0_7D1D0(void);
void SLCurBoxNoSet(u32 arg0);
void* func_800B0EF0_B1AF0(void *dest, int ch, unsigned int n);
s32 DrawDebugText(u16 x, u16 y, char* src);
void GWBoardFlagClear(s32 flag);
void GWBoardFlagSet(s32 flag);
void func_80020D20_21920(s32);
void func_80068C14_69814(u32);
void func_8003E888_3F488(s16);
void func_800B3200_B3E00(Vec * dest, Vec * a, Vec * b);
void func_800B31C0_B3DC0(Vec* out, Vec* a, Vec* b);
s32 func_80068448_69048(void);
void func_80068410_69010(void);
void func_8002D4D0_2E0D0(s16);
s16 func_80067F4C_68B4C(s16 arg0);
s32 _CheckFlag(s32);
void func_80067EF8_68AF8(s16 bitPos);
void func_80075424_76024(s32 flag);
void func_800753D4_75FD4(s32 flag);
void func_800B3B80_B4780(f32(*)[], f32);
void func_80089284_89E84(s16, s32, s32);
s32 func_8008BB48_8C748(s16, s16, s32);
void func_8008CFD0_8DBD0(s16, s16, s16, s16, u8);
void func_8008D07C_8DC7C(s16, s16, s16, s16);
void func_8008D59C_8E19C(s16, s16);
void func_8008D854_8E454(s32, s16);
void func_800207C4_213C4(s16 camIndex, Vec * worldPos, Vec2f * outPos);
void func_800114E8_120E8(s32, s32);
void func_8008D4DC_8E0DC(u8*, s32);
s32 func_8008E73C_8F33C(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5);
void func_8008DBE0_8E7E0(s16*, s16, s16);
void func_8008EED8_8FAD8(s16, s16);
void func_80039018_39C18(s16);
void func_8002D0A0_2DCA0(s16, u8);
void func_8002D124_2DD24(s16);
void func_800B3240_B3E40(Vec*, f32, Vec*);
void func_800B39F0_B45F0(f32*, f32);
void func_8008E2DC_8EEDC(s32, s32);
void func_8008E4D0_8F0D0(s32, s32);
s32 func_800892D8_89ED8(s16);
s16 func_8008BA30_8C630(s16);
void func_8003E8E4_3F4E4(s16);
s16 func_8008D894_8E494(s32);
void func_8003E52C_3F12C(s32, u8);
void func_8003E560_3F160(s32, u8);
void func_8003E964_3F564(s16);
void func_8002AC10_2B810(s16, f32, f32, s32);
void func_80028334_28F34(s16, u8);
void func_80025554_26154(s16, s16, s16, s16);
void func_80089764_8A364(s16, f32, f32);
void func_80089DA0_8A9A0(s16, s32, s32, s32);
void GWMgNoSet(s8);
void func_800824B4_830B4(s16 group, s16 member, u8 arg2, u8 arg3, u8 arg4, u16 arg5);
s16 func_8007C058_7CC58(u8, u8, u8);
void func_80025770_26370(Mtx*, f32, f32, f32);
void func_80026104_26D04(Mtx*, f32);
void func_800B3040_B3C40(Mtx*, Mtx*);
void func_8003FB9C_4079C(Gfx**, void*, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8002D018_2DC18(s16, void* func);
void func_8007C094_7CC94(s16 sampleIdx);
void func_8008E6AC_8F2AC(s16);
void func_80079464_7A064(void);
void func_800884AC_890AC(s16);
void func_8008D808_8E408(s16 winId, s32 arg1);
s32 func_80011308_11F08(s32);

void func_80061BD8_627D8(void);
void func_80062294_62E94(void);

void func_80011128_11D28(s32);

s16 func_80025384_25F84(s16 model, s16 arg1, s16 arg2, s32 arg3);

s16 func_8003DBE8_3E7E8(HmfData*, u16, s16, char*);

void func_8002FB6C_3076C(void);

s32 func_80018F58_19B58(s32);
void func_80021160_21D60(s16, s32, s32);
void func_800211E8_21DE8(s16, u8);
void func_80021250_21E50(s16, s32, s32, s32);
void func_80023124_23D24(void);
void func_8002DA3C_2E63C(s16 *, s16 *, s16 *, Vec *);
s16 func_8003DF08_3EB08(void *);
void func_80042D38_43938(Vec *);
void func_80057534_58134(s32);
void func_8005762C_5822C(s32);
void func_80057730_58330(s32, s32);
void func_8005E584_5F184(void);
s32 func_800696E4_6A2E4(void);
s16 func_80079798_7A398(s16, s16);
void func_8002308C_23C8C(s32);
void func_8000C018_CC18(u16);

s32 func_8007DD68_7E968(void);
void func_8001C8E0_1D4E0(void);
void func_8000E9E8_F5E8(str800D5298* arg0);

s16 func_80049ED4_4AAD4(s32, s32);
void func_80049F90_4AB90(s16);
s16 func_80079428_7A028(s16);

#endif
