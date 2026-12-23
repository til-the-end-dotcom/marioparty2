#include "common.h"
#include "engine/pad.h"

#define PAGES_MAX 7
#define ROWS 10

typedef struct UnkDebug0 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    char pad[4];
} UnkDebug0; //this should have been 0x14 in size, but it needs 0x18?

typedef struct UnkDebug1 {
    char pad[3];
    u8 unk03;
    char unk4[0xBC];
} UnkDebug1;

typedef struct UnkDebug2 {
    u8 groups[4];
    u8 unk_04[4];
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
} UnkDebug2;

typedef struct UnkDebug3 {
    s16 unk_00;
    s16 unk_02;
} UnkDebug3;

typedef struct DebugOverlayData {
    u8 unk0;
    u8 overlayID;
    u16 unk2;
    u32 unk4;
    u16 unk8;
    char* name;
} DebugOverlayData; //size of this is probably wrong?

typedef struct UnkDebug6 {
    u8 unk_00[8];
    u16 unk_08[4];
} UnkDebug6;

extern char* D_801069B4_D99A4_Debug[];
extern s16 D_800FD7FE;
void func_80105C50_D8C40_Debug(void);                      /* extern */

void func_8001A7C8_1B3C8(u16, f32);
void func_8001CA48_1D648(void);
void func_80067D90_68990(void);
void func_80068964_69564(void);
void func_800689A0_695A0(void);
void func_80068A20_69620(void);
void func_80103838_D6828_Debug(omObjData*);
void func_80105B5C_D8B4C_Debug(u16, u16, char*, u16, u16);
void func_80105BDC_D8BCC_Debug(void);
void func_80104FB4_D7FA4_Debug(omObjData* obj);
void func_80102D54_D5D44_Debug(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void func_80076BD0_777D0(s32, s32);
void func_80018CCC_198CC(omObjData*, s32, s32);
void func_8001A340_1AF40(s16, f32, f32, f32);
void func_8001A708_1B308(u16, s16);
void func_8001A6BC_1B2BC(u16, u8);
void func_8001A91C_1B51C(u16, f32, f32);
void func_80103594_D6584_Debug(omObjData* arg0);
void func_80102DEC_D5DDC_Debug(void);
void func_80105A2C_D8A1C_Debug(s32);
void func_80105BDC_D8BCC_Debug(void);
void func_800795D8_7A1D8(s16, s8);
s32 func_8001A8DC_1B4DC(u16);
void func_8001A96C_1B56C(u16, u8, u8, u8);
s32 func_800A5610_A6210(char*);
void func_80103C4C_D6C3C_Debug(omObjData* arg0);
void func_80104FA4_D7F94_Debug(omObjData* obj);
void func_80105964_D8954_Debug(u16 arg0);
void func_801059B0_D89A0_Debug(s16 arg0);
void func_80103E50_D6E40_Debug(omObjData *obj);
void func_80104ADC_D7ACC_Debug(void);

extern GW_PLAYER debug_gPlayers[4];
extern s32 D_800F8420_F9020;
extern char D_80101080_101C80[];
extern u8 D_80107470_DA460_Debug[];
extern u16 D_80107406_DA3F6_Debug;
extern UnkDebug0 D_800CD438_CE038[];
extern s16 D_801073C6_DA3B6_Debug[];
extern s16 D_801073D8_DA3C8_Debug[];
extern s16 D_801073E4_DA3D4_Debug[];
extern s8 D_801073F8_DA3E8_Debug[4];
extern s8 D_801073FC_DA3EC_Debug[4];
extern u8 D_80107400_DA3F0_Debug;
extern s16 D_80107402_DA3F2_Debug;
extern s16 D_80107404_DA3F4_Debug;
extern s16 D_80107408_DA3F8_Debug;
extern s16 D_80107410_DA400_Debug[];
extern u16 D_80107474_DA464_Debug[];
extern u16 D_8010747C_DA46C_Debug[];
extern u16 D_80107484_DA474_Debug[];
extern s16 D_801072A0_DA290_Debug;
extern s16 D_801072A2_DA292_Debug;
extern s16 D_801072A4_DA294_Debug[];
extern u8 D_801073C0_DA3B0_Debug[];
extern s16 D_801073F0_DA3E0_Debug[];
extern f32 D_80107460_DA450_Debug[];
extern GW_PLAYER debug_gPlayers[4];
extern u8 D_801073BC_DA3AC_Debug[];
extern DebugOverlayData debug_ovl_table[];
extern UnkDebug2 debug_unkTable[4];
extern UnkDebug3 D_80106920_D9910_Debug[];
extern s32 D_801069E8_D99D8_Debug;
extern s32 D_801069EC_D99DC_Debug;
extern s32 D_801069F0_D99E0_Debug;
extern u8 D_800CD40E;
extern u16 D_8010163C_10223C[];
extern u16 D_80106934_D9924_Debug[][2];
extern s32 D_801069CC_D99BC_Debug[];
extern u8 D_801069D8_D99C8_Debug;
extern s16 D_801072B2_DA2A2_Debug;
extern s16 D_801072B4_DA2A4_Debug;
extern s16 D_801072B6_DA2A6_Debug;
typedef struct UnkDebug7 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char *fmt;
} UnkDebug7; //sizeof 0x10
extern s8 D_800FD8AC[];
extern UnkDebug7 D_8010693C_D992C_Debug[];
extern char *D_8010699C_D998C_Debug[];
extern char *D_801069A4_D9994_Debug[];
extern char *D_801069DC_D99CC_Debug[];
void func_80105CC0_D8CB0_Debug(void);
void func_80105D9C_D8D8C_Debug(void);

void func_80102800_D57F0_Debug(void) {
    omObjData* temp_s3;
    s32 temp_s0_2;
    s32 i;
    
    D_80107400_DA3F0_Debug = 0;
    _SetFlag(0x19);
    GwSystem.unk_25 = 0;
    if (D_800CD408_CE008 < 0x47) {
        //award players coins collected during minigame
        for (i = 0; i < 4; i++) {
            s16 totalCoins = gPlayers[i].coins + gPlayers[i].coins_mg;
            gPlayers[i].coins = totalCoins;
            if (totalCoins > 999) {
                gPlayers[i].coins = 999;
            }
            if (gPlayers[i].coins < 0) {
                gPlayers[i].coins = 0;
            }
            gPlayers[i].coins_mg = 0;
        }
    }
    
    omInitObjMan(0x32, 0);
    func_80102D54_D5D44_Debug(2300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_80026D28_27928(1);
    func_80026DAC_279AC(0, 0x80, 0x80, 0x80);
    func_80026DAC_279AC(1, 0x60, 0x60, 0x10);
    func_80026E00_27A00(1, 100.0f, -100.0f, 100.0f);
    omAddObj(0x7FDA, 0U, 0U, -1, &func_80079E60_7AA60);
    omAddObj(0, 0U, 0U, -1, &func_80102DEC_D5DDC_Debug);
    omAddObj(1, 0U, 0U, -1, &func_80103594_D6584_Debug);
    func_80076BD0_777D0(0, 0x20);
    temp_s3 = omAddObj(0xA, 1U, 0x50U, -1, NULL);
    
    for (i = 0; i < 6; i++) {
        s16 temp = func_80018A98_19698(D_800CD438_CE038[i].unk4 | D_800CD438_CE038[i].unk8, 0x69D);
        D_801073C6_DA3B6_Debug[i] = temp;
        D_800FC834_FD434[temp].unk03 = (D_800FC834_FD434[temp].unk03 | 2);

        func_80018CCC_198CC(temp_s3, 0, D_800CD438_CE038[i].unk4);
        D_801073D8_DA3C8_Debug[i] = temp_s3->motion[0];

        func_80018CCC_198CC(temp_s3, 1, D_800CD438_CE038[i].unk4 | 0x4F);
        D_801073E4_DA3D4_Debug[i] = temp_s3->motion[1];
    }
    
    omDelObj(temp_s3);
    
    for (i = 0; i < 4; i++) {
        D_801073FC_DA3EC_Debug[i] = 0;
        D_801073F8_DA3E8_Debug[i] = 0;
    }

    D_80107402_DA3F2_Debug = func_8001A2F8_1AEF8(0x3A000D);
    func_8001A340_1AF40(D_80107402_DA3F2_Debug, 0.3f, 0.3f, 0.3f);
    
    for (i = 0; i < 0x23; i++) {
        temp_s0_2 = func_8001AAAC_1B6AC(D_80107402_DA3F2_Debug, i % 6, 1);
        espDispOn(temp_s0_2);
        func_8001A788_1B388(temp_s0_2, 0xFFFF);
        func_8001A708_1B308(temp_s0_2, 0x4000);
        func_8001A6BC_1B2BC(temp_s0_2, -1);
        espPosSet(temp_s0_2, ((i % 7) * 0x30), ((i / 7) * 0x30));
    }

    D_80107404_DA3F4_Debug = func_8001A2F8_1AEF8(0xE);
    D_80107406_DA3F6_Debug = func_8001AAAC_1B6AC(D_80107404_DA3F4_Debug, 0, 1);
    espDispOn(D_80107406_DA3F6_Debug);
    espPosSet(D_80107406_DA3F6_Debug, 0x80, 0x80);
    func_8001A91C_1B51C(D_80107406_DA3F6_Debug, 0.25f, 0.25f);

    for (i = 0; i < 0x28; i++) {
        D_80107410_DA400_Debug[i] = -1;
    }

    D_80107408_DA3F8_Debug = func_8001A2F8_1AEF8(0x14);

    for (i = 0; i < 4; i++) {
        D_8010747C_DA46C_Debug[i] = 0;
        D_80107484_DA474_Debug[i] = 0;
        D_80107474_DA464_Debug[i] = 0;
    }

    InitFadeIn(255, 16);
    PlayMusic(rand8() & 7);
}

void func_80102D54_D5D44_Debug(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    func_80018E30_19A30(1);
    D_800FA610_FB210 = arg0;
    D_800FD474_FE074.x = arg1;
    D_800FD474_FE074.y = arg2;
    D_800FD474_FE074.z = arg3;
    D_8010274C_10334C.x = arg4;
    D_8010274C_10334C.y = arg5;
    D_8010274C_10334C.z = arg6;
}

//always running
void func_80102DEC_D5DDC_Debug(void) {
    s32 i;
    s32 t;
    s8 x;
    s8 y;

    for (i = 0; i < 4; i++) {
        D_80107470_DA460_Debug[i] = 0;
        if (!HuGetPadInserted(i) || func_8008F618_90218() == 1) {
            continue;
        }
        x = D_800F870C_F930C[i];
        y = D_800FDC94_FE894[i];
        if (D_8010163C_10223C[i] & 0x808) {
            D_80107470_DA460_Debug[i] |= 1;
        }
        if (D_8010163C_10223C[i] & 0x404) {
            D_80107470_DA460_Debug[i] |= 2;
        }
        if (D_8010163C_10223C[i] & 0x202) {
            D_80107470_DA460_Debug[i] |= 4;
        }
        if (D_8010163C_10223C[i] & 0x101) {
            D_80107470_DA460_Debug[i] |= 8;
        }
        if (y < -10) {
            t = D_801073FC_DA3EC_Debug[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                D_80107470_DA460_Debug[i] |= 2;
            }
        }
        if (y > 10) {
            t = D_801073FC_DA3EC_Debug[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                D_80107470_DA460_Debug[i] |= 1;
            }
        }
        if (x < -10) {
            t = D_801073F8_DA3E8_Debug[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                D_80107470_DA460_Debug[i] |= 4;
            }
        }
        if (x > 10) {
            t = D_801073F8_DA3E8_Debug[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                D_80107470_DA460_Debug[i] |= 8;
            }
        }
        D_801073F8_DA3E8_Debug[i] = x;
        D_801073FC_DA3EC_Debug[i] = y;
        if (D_8010163C_10223C[i] & 0x2000) {
            D_80107470_DA460_Debug[i] |= 0x40;
        }
        if ((D_800F9D24_FA924[i] & 0x808) || y > 10) {
            if (D_80107474_DA464_Debug[i] & 1) {
                D_8010747C_DA46C_Debug[i]++;
                if (D_8010747C_DA46C_Debug[i] >= 16) {
                    D_8010747C_DA46C_Debug[i] = 15;
                }
            } else {
                D_8010747C_DA46C_Debug[i] = 0;
            }
            if (D_80107474_DA464_Debug[i] != 1) {
                D_80107484_DA474_Debug[i] = 0;
                D_8010747C_DA46C_Debug[i] = 0;
            }
            D_80107474_DA464_Debug[i] = 1;
            if (D_8010747C_DA46C_Debug[i] == 15) {
                if (D_80107484_DA474_Debug[i] == 0) {
                    D_80107470_DA460_Debug[i] |= 1;
                    D_80107484_DA474_Debug[i] = 2;
                } else {
                    D_80107484_DA474_Debug[i]--;
                }
            }
        } else if ((D_800F9D24_FA924[i] & 0x404) || y < -10) {
            if (D_80107474_DA464_Debug[i] & 2) {
                D_8010747C_DA46C_Debug[i]++;
                if (D_8010747C_DA46C_Debug[i] >= 16) {
                    D_8010747C_DA46C_Debug[i] = 15;
                }
            } else {
                D_8010747C_DA46C_Debug[i] = 0;
            }
            if (D_80107474_DA464_Debug[i] != 2) {
                D_80107484_DA474_Debug[i] = 0;
                D_8010747C_DA46C_Debug[i] = 0;
            }
            D_80107474_DA464_Debug[i] = 2;
            if (D_8010747C_DA46C_Debug[i] == 15) {
                if (D_80107484_DA474_Debug[i] == 0) {
                    D_80107470_DA460_Debug[i] |= 2;
                    D_80107484_DA474_Debug[i] = 2;
                } else {
                    D_80107484_DA474_Debug[i]--;
                }
            }
        } else if ((D_800F9D24_FA924[i] & 0x202) || x < -10) {
            if (D_80107474_DA464_Debug[i] & 4) {
                D_8010747C_DA46C_Debug[i]++;
                if (D_8010747C_DA46C_Debug[i] >= 16) {
                    D_8010747C_DA46C_Debug[i] = 15;
                }
            } else {
                D_8010747C_DA46C_Debug[i] = 0;
            }
            if (D_80107474_DA464_Debug[i] != 4) {
                D_80107484_DA474_Debug[i] = 0;
                D_8010747C_DA46C_Debug[i] = 0;
            }
            D_80107474_DA464_Debug[i] = 4;
            if (D_8010747C_DA46C_Debug[i] == 15) {
                if (D_80107484_DA474_Debug[i] == 0) {
                    D_80107470_DA460_Debug[i] |= 4;
                    D_80107484_DA474_Debug[i] = 2;
                } else {
                    D_80107484_DA474_Debug[i]--;
                }
            }
        } else if ((D_800F9D24_FA924[i] & 0x101) || x > 10) {
            if (D_80107474_DA464_Debug[i] & 8) {
                D_8010747C_DA46C_Debug[i]++;
                if (D_8010747C_DA46C_Debug[i] >= 16) {
                    D_8010747C_DA46C_Debug[i] = 15;
                }
            } else {
                D_8010747C_DA46C_Debug[i] = 0;
            }
            if (D_80107474_DA464_Debug[i] != 8) {
                D_80107484_DA474_Debug[i] = 0;
                D_8010747C_DA46C_Debug[i] = 0;
            }
            D_80107474_DA464_Debug[i] = 8;
            if (D_8010747C_DA46C_Debug[i] == 15) {
                if (D_80107484_DA474_Debug[i] == 0) {
                    D_80107470_DA460_Debug[i] |= 8;
                    D_80107484_DA474_Debug[i] = 2;
                } else {
                    D_80107484_DA474_Debug[i]--;
                }
            }
        } else {
            D_8010747C_DA46C_Debug[i] = 0;
        }
        if (D_8010163C_10223C[i] & 0x8000) {
            D_80107470_DA460_Debug[i] |= 0x10;
        }
        if (D_8010163C_10223C[i] & 0x4000) {
            D_80107470_DA460_Debug[i] |= 0x20;
        }
        if (D_8010163C_10223C[i] & 0x1000) {
            D_80107470_DA460_Debug[i] |= 0x80;
        }
        if ((D_800F9D24_FA924[i] & 0x30) == 0x30) {
            omOvlReturnEx(0);
            return;
        }
    }
}

void func_80103594_D6584_Debug(omObjData* arg0) {
    s32 i, j;

    for (i = 0; i < 6; i++) {
        D_801073C0_DA3B0_Debug[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        gPlayers[i].character = i;
        D_801073F0_DA3E0_Debug[i] = i;
        D_801073BC_DA3AC_Debug[i] = 0;
        D_80107460_DA450_Debug[i] = 0.0f;
    }

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            D_801073C0_DA3B0_Debug[i] = 1;
        }        
    }

    D_801072A0_DA290_Debug = -1;

    for (i = 0; i < PAGES_MAX; i++, j = 0) {
        for (j = 0; j < ROWS; j++) {
            //this seems kind of odd...
            if (debug_ovl_table[i * ROWS + j].unk0 != 1) {
                break;
            }        
        }

        if (j == ROWS) {
            D_801072A4_DA294_Debug[i] = -1;
        } else {
            D_801072A4_DA294_Debug[i] = j;
        }
    }

    func_80105A2C_D8A1C_Debug(1);

    if (D_800CD408_CE008 != 999) {
        for (i = 0; i < 0x46; i++) {
            if (debug_ovl_table[i].unk4 == D_800CD408_CE008) {
                D_801072A0_DA290_Debug = i / ROWS;
                D_801072A2_DA292_Debug = i % ROWS;
                D_801072A4_DA294_Debug[D_801072A0_DA290_Debug] = D_801072A2_DA292_Debug;
            }            
        }
    }

    for (i = 0; i < 4; i++) {
        debug_gPlayers[i] = gPlayers[i];
    }

    func_80105BDC_D8BCC_Debug();
    arg0->func = &func_80103838_D6828_Debug;
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A00_D99F0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A0C_D99FC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A14_D9A04_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A28_D9A18_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A34_D9A24_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A40_D9A30_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A50_D9A40_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A5C_D9A4C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A68_D9A58_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A74_D9A64_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A80_D9A70_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A8C_D9A7C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106A98_D9A88_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106AA4_D9A94_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106AB8_D9AA8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106AC8_D9AB8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106AD8_D9AC8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106AF0_D9AE0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B08_D9AF8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B18_D9B08_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B2C_D9B1C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B3C_D9B2C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B58_D9B48_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B70_D9B60_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106B88_D9B78_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106BA4_D9B94_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106BA8_D9B98_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106BB4_D9BA4_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106BCC_D9BBC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106BE0_D9BD0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106BF8_D9BE8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C10_D9C00_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C28_D9C18_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C3C_D9C2C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C50_D9C40_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C68_D9C58_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C7C_D9C6C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106C94_D9C84_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106CA8_D9C98_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106CC0_D9CB0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106CD8_D9CC8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106CF0_D9CE0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D00_D9CF0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D14_D9D04_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D28_D9D18_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D3C_D9D2C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D50_D9D40_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D64_D9D54_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D74_D9D64_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D80_D9D70_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106D98_D9D88_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106DAC_D9D9C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106DC0_D9DB0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106DD0_D9DC0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106DE8_D9DD8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106DFC_D9DEC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E0C_D9DFC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E24_D9E14_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E38_D9E28_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E50_D9E40_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E64_D9E54_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E78_D9E68_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106E94_D9E84_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106EA8_D9E98_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106EBC_D9EAC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106ED0_D9EC0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106EE0_D9ED0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106EF8_D9EE8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F08_D9EF8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F20_D9F10_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F38_D9F28_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F4C_D9F3C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F6C_D9F5C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F80_D9F70_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106F98_D9F88_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106FB0_D9FA0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106FC4_D9FB4_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106FD8_D9FC8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80106FF4_D9FE4_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_8010700C_D9FFC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107020_DA010_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_8010703C_DA02C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107054_DA044_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107068_DA058_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107084_DA074_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801070A0_DA090_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801070B4_DA0A4_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801070D0_DA0C0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801070E4_DA0D4_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801070F8_DA0E8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_8010710C_DA0FC_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107120_DA110_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107138_DA128_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107148_DA138_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107150_DA140_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107158_DA148_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107160_DA150_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107168_DA158_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107174_DA164_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107180_DA170_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107184_DA174_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_8010718C_DA17C_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_80107198_DA188_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071A0_DA190_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071A8_DA198_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071B0_DA1A0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071B8_DA1A8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071C0_DA1B0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071C8_DA1B8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071D0_DA1C0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071D8_DA1C8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071E0_DA1D0_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071E8_DA1D8_Debug);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_00_Debug/D57F0", D_801071F0_DA1E0_Debug);

void func_80103838_D6828_Debug(omObjData* arg0) {
    u16* colors;
    DebugOverlayData* var_s1;
    s32 i;
    s32 x;

    rand8();
    var_s1 = &debug_ovl_table[D_801072A0_DA290_Debug * ROWS];
    for (i = 0; i < ROWS; i++, var_s1++) {
        sprintf(D_80101080_101C80, var_s1->name);
        x = func_800A5610_A6210(D_80101080_101C80); // the length is not used
        x = 0x40;
        colors = (debug_ovl_table[(D_801072A0_DA290_Debug * ROWS) + i].unk0 == 0) ? D_80106934_D9924_Debug[0] : D_80106934_D9924_Debug[1];
        if (D_801072A2_DA292_Debug == i) {
            func_80105B5C_D8B4C_Debug(x, (i + 0xA) * 9, D_80101080_101C80, colors[1], colors[0]);
        } else {
            func_80105B5C_D8B4C_Debug(x, (i + 0xA) * 9, D_80101080_101C80, colors[0], 0);
        }
    }

    sprintf(D_80101080_101C80, "PAGE:%d/%d", D_801072A0_DA290_Debug + 1, 7);
    func_80105B5C_D8B4C_Debug(0x80U, 0x40U, D_80101080_101C80, 0xFU, 7U);
    sprintf(D_80101080_101C80, "MODE:%s", D_801069CC_D99BC_Debug[D_800CD40E]);
    func_80105B5C_D8B4C_Debug(0x80U, 0x48U, D_80101080_101C80, 0xEU, 6U);
    espPosSet(D_80107406_DA3F6_Debug, 0x3C, (s16) (((D_801072A2_DA292_Debug + 0xB) * 9) - 1));
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            if ((D_80107470_DA460_Debug[i] & 0x90) && (debug_ovl_table[(D_801072A0_DA290_Debug * ROWS) + D_801072A2_DA292_Debug].unk0 == 0)) {
                if (D_801069D8_D99C8_Debug == 0) {
                    omAddObj(2, 0U, 0U, -1, &func_80104FA4_D7F94_Debug);
                    D_801069D8_D99C8_Debug = 1;
                    espDispOff(D_80107406_DA3F6_Debug);
                    arg0->func = &func_80104ADC_D7ACC_Debug;
                    func_80105964_D8954_Debug(1);
                }
            } else {
                if (D_80107470_DA460_Debug[i] & 1) {
                    func_801059B0_D89A0_Debug(-1);
                    func_80105BDC_D8BCC_Debug();
                    func_80105964_D8954_Debug(0);
                } else if (D_80107470_DA460_Debug[i] & 2) {
                    func_801059B0_D89A0_Debug(1);
                    func_80105BDC_D8BCC_Debug();
                    func_80105964_D8954_Debug(0);                    
                }
                else {
                    if (D_80107470_DA460_Debug[i] & 4) {
                        func_80105A2C_D8A1C_Debug(-1);
                        func_80105BDC_D8BCC_Debug();
                        func_80105964_D8954_Debug(4);
                    } else if (D_80107470_DA460_Debug[i] & 8) {
                        func_80105A2C_D8A1C_Debug(1);
                        func_80105BDC_D8BCC_Debug();
                        func_80105964_D8954_Debug(4);                        
                    } else {
                        if (D_80107470_DA460_Debug[i] & 0x40) {
                            D_801072B2_DA2A2_Debug = 0;
                            D_801072B4_DA2A4_Debug = 0;
                            D_801072B6_DA2A6_Debug = 0;
                            arg0->func = func_80103E50_D6E40_Debug;
                        }
                        else if (D_8010163C_10223C[i] & 0x10) {
                            if (++D_800CD40E >= 3U) {
                                D_800CD40E = 0;
                            }
                        } else {
                            if (D_80107470_DA460_Debug[i] & 0x20) {
                                espDispOff(D_80107406_DA3F6_Debug);
                                arg0->func = &func_80103C4C_D6C3C_Debug;
                            }
                        }
                    }
                }
            }
        }
    } 
}

void func_80103C4C_D6C3C_Debug(omObjData* arg0) {
    s32 i;

    rand8();
    sprintf(D_80101080_101C80, "SAVE DATA CLEAR?");
    func_80105B5C_D8B4C_Debug(0x60, 0x58, D_80101080_101C80, 0xE, 6);
    sprintf(D_80101080_101C80, "A: OK");
    func_80105B5C_D8B4C_Debug(0x70, 0x68, D_80101080_101C80, 0xD, 5);
    sprintf(D_80101080_101C80, "B: NO");
    func_80105B5C_D8B4C_Debug(0x70, 0x70, D_80101080_101C80, 0xD, 5);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (HuGetPadInserted(i) == 0) {
            continue;
        }
        
        if (D_80107470_DA460_Debug[i] & 0x20) {
            espDispOn(D_80107406_DA3F6_Debug);
            arg0->func = &func_80103838_D6828_Debug;
            continue;
        }
        
        if (D_80107470_DA460_Debug[i] & 0x10) {
            func_80067D90_68990();
            func_800689A0_695A0();
            espDispOn(D_80107406_DA3F6_Debug);
            func_8001CA48_1D648();
            func_80068964_69564();
            func_80068A20_69620();
            for (i = 0; i < MAX_PLAYERS; i++) {
                debug_gPlayers[i] = gPlayers[i];
            }
            func_80105BDC_D8BCC_Debug();
            arg0->func = &func_80103838_D6828_Debug;
        }
    }
}

void func_80103E50_D6E40_Debug(omObjData *obj) {
    UnkDebug7 *item;
    s32 i;
    s32 j;
    u16 *pal;
    s32 x;
    s32 line;
    s32 y;

    rand8();
    sprintf(D_80101080_101C80, "* OPTION *");
    func_80105B5C_D8B4C_Debug(0x70, 0x40, D_80101080_101C80, 0xF, 7);
    for (i = 0; i < 5; i++) {
        item = D_8010693C_D992C_Debug;
        if (i == 4) {
            if (D_800CD40E == 2) {
                sprintf(D_80101080_101C80, "QUESTLVL:%s", D_801069DC_D99CC_Debug[D_800FD8AC[0]]);
            } else {
                sprintf(D_80101080_101C80, "MAP:%d", GwSystem.current_board_index);
            }
            pal = D_80106934_D9924_Debug[0];
            if (i == D_801072B4_DA2A4_Debug) {
                func_80105B5C_D8B4C_Debug(0x80, 0x50, D_80101080_101C80, pal[1], pal[0]);
            } else {
                func_80105B5C_D8B4C_Debug(0x80, 0x50, D_80101080_101C80, pal[0], 0);
            }
        } else {
            for (j = 0; j < 6; j++, item++) {
                x = (i % 2) * 144 + 40;
                y = ((i / 2) * 7 + (line = j + 12)) * 8;
                switch (j) {
                    case 0:
                        sprintf(D_80101080_101C80, item->fmt, i);
                        break;
                    case 1:
                        sprintf(D_80101080_101C80, item->fmt, debug_gPlayers[i].port, D_8010699C_D998C_Debug[debug_gPlayers[i].flags & 1]);
                        break;
                    case 2:
                        sprintf(D_80101080_101C80, item->fmt, debug_gPlayers[i].group);
                        break;
                    case 3:
                        sprintf(D_80101080_101C80, item->fmt, D_801069A4_D9994_Debug[debug_gPlayers[i].cpu_difficulty]);
                        break;
                    case 4:
                        sprintf(D_80101080_101C80, item->fmt, debug_gPlayers[i].coins);
                        break;
                    case 5:
                        sprintf(D_80101080_101C80, item->fmt, debug_gPlayers[i].port);
                        break;
                }
                switch (D_801072B6_DA2A6_Debug) {
                    case 0:
                        if (j == 0) {
                            pal = D_80106934_D9924_Debug[0];
                            if (i == D_801072B4_DA2A4_Debug) {
                                func_80105B5C_D8B4C_Debug(x, y, D_80101080_101C80, pal[1], pal[0]);
                            } else {
                                func_80105B5C_D8B4C_Debug(x, y, D_80101080_101C80, pal[0], 0);
                            }
                        } else {
                            pal = D_80106934_D9924_Debug[1];
                            func_80105B5C_D8B4C_Debug(x, y, D_80101080_101C80, pal[0], 0);
                        }
                        break;
                    case 1:
                        if (i == D_801072B4_DA2A4_Debug) {
                            pal = D_80106934_D9924_Debug[0];
                            if (j == D_801072B2_DA2A2_Debug) {
                                func_80105B5C_D8B4C_Debug(x, y, D_80101080_101C80, pal[1], pal[0]);
                            } else {
                                func_80105B5C_D8B4C_Debug(x, y, D_80101080_101C80, pal[0], 0);
                            }
                        } else {
                            pal = D_80106934_D9924_Debug[1];
                            func_80105B5C_D8B4C_Debug(x, y, D_80101080_101C80, pal[0], 0);
                        }
                        break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) && (D_80107470_DA460_Debug[i] & 0x40)) {
            obj->func = func_80103838_D6828_Debug;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (!HuGetPadInserted(i)) {
            continue;
        }
        switch (D_801072B6_DA2A6_Debug) {
            case 0:
                if (D_801072B4_DA2A4_Debug < 2 && (D_80107470_DA460_Debug[i] & 1)) {
                    D_801072B4_DA2A4_Debug = 4;
                } else if (D_801072B4_DA2A4_Debug == 4 && (D_80107470_DA460_Debug[i] & 2)) {
                    D_801072B4_DA2A4_Debug = 0;
                } else if (D_801072B4_DA2A4_Debug == 4 && (D_80107470_DA460_Debug[i] & 4)) {
                    if (D_800CD40E != 2) {
                        if (--GwSystem.current_board_index < 0) {
                            GwSystem.current_board_index = 5;
                        }
                    } else {
                        if (--D_800FD8AC[0] < 0) {
                            D_800FD8AC[0] = 2;
                        }
                    }
                } else if (D_801072B4_DA2A4_Debug == 4 && (D_80107470_DA460_Debug[i] & 8)) {
                    if (D_800CD40E != 2) {
                        if (++GwSystem.current_board_index >= 6) {
                            GwSystem.current_board_index = 0;
                        }
                    } else {
                        if (++D_800FD8AC[0] >= 3) {
                            D_800FD8AC[0] = 0;
                        }
                    }
                } else if (D_801072B4_DA2A4_Debug != 4) {
                    if (D_80107470_DA460_Debug[i] & 0xC) {
                        D_801072B4_DA2A4_Debug ^= 1;
                    } else if (D_80107470_DA460_Debug[i] & 3) {
                        D_801072B4_DA2A4_Debug ^= 2;
                    }
                    if (D_80107470_DA460_Debug[i] & 0x20) {
                        obj->func = func_80103838_D6828_Debug;
                        return;
                    }
                    if (D_80107470_DA460_Debug[i] & 0x10) {
                        D_801072B6_DA2A6_Debug = 1;
                        return;
                    }
                    if (D_80107470_DA460_Debug[i] & 0x80) {
                        func_80105CC0_D8CB0_Debug();
                        func_80105D9C_D8D8C_Debug();
                    }
                }
                break;
            case 1:
                if (D_80107470_DA460_Debug[i] & 1) {
                    if (--D_801072B2_DA2A2_Debug < 0) {
                        D_801072B2_DA2A2_Debug = 5;
                    }
                } else if (D_80107470_DA460_Debug[i] & 2) {
                    if (++D_801072B2_DA2A2_Debug >= 6) {
                        D_801072B2_DA2A2_Debug = 0;
                    }
                }
                if (D_80107470_DA460_Debug[i] & 8) {
                    switch (D_801072B2_DA2A2_Debug) {
                        case 0:
                            break;
                        case 1:
                            debug_gPlayers[D_801072B4_DA2A4_Debug].flags ^= 1;
                            break;
                        case 2:
                            if (++debug_gPlayers[D_801072B4_DA2A4_Debug].group >= 4) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].group = 0;
                            }
                            break;
                        case 3:
                            if (++debug_gPlayers[D_801072B4_DA2A4_Debug].cpu_difficulty >= 4) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].cpu_difficulty = 0;
                            }
                            break;
                        case 4:
                            if (++debug_gPlayers[D_801072B4_DA2A4_Debug].coins >= 1000) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].coins = 0;
                            }
                            break;
                        case 5:
                            if (++debug_gPlayers[D_801072B4_DA2A4_Debug].port == 4) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].port = 0;
                            }
                            break;
                    }
                } else if (D_80107470_DA460_Debug[i] & 4) {
                    switch (D_801072B2_DA2A2_Debug) {
                        case 0:
                            break;
                        case 1:
                            debug_gPlayers[D_801072B4_DA2A4_Debug].flags ^= 1;
                            break;
                        case 2:
                            if (debug_gPlayers[D_801072B4_DA2A4_Debug].group == 0) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].group = 3;
                            } else {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].group--;
                            }
                            break;
                        case 3:
                            if (debug_gPlayers[D_801072B4_DA2A4_Debug].cpu_difficulty == 0) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].cpu_difficulty = 3;
                            } else {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].cpu_difficulty--;
                            }
                            break;
                        case 4:
                            if (--debug_gPlayers[D_801072B4_DA2A4_Debug].coins < 0) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].coins = 999;
                            }
                            break;
                        case 5:
                            if (--debug_gPlayers[D_801072B4_DA2A4_Debug].port == 0xFF) {
                                debug_gPlayers[D_801072B4_DA2A4_Debug].port = 3;
                            }
                            break;
                    }
                } else if (D_80107470_DA460_Debug[i] & 0x30) {
                    D_801072B6_DA2A6_Debug = 0;
                    D_801072B2_DA2A2_Debug = 0;
                    return;
                } else if (D_80107470_DA460_Debug[i] & 0x80) {
                    switch (D_801072B2_DA2A2_Debug) {
                        case 2:
                            func_80105CC0_D8CB0_Debug();
                            break;
                        case 5:
                            func_80105D9C_D8D8C_Debug();
                            break;
                    }
                }
                break;
        }
    }
    if (D_801072B4_DA2A4_Debug != 4) {
        x = (s16)(D_801072B4_DA2A4_Debug % 2) * 144;
        x += 40;
        y = ((D_801072B4_DA2A4_Debug / 2) * 7 + (line = D_801072B2_DA2A2_Debug + 12) + 1) * 8;
    } else {
        x = 0x80;
        y = 0x58;
    }
    espPosSet(D_80107406_DA3F6_Debug, x - 4, y);
}

void func_80104ADC_D7ACC_Debug(void) {
    s32 temp_s2;
    s32 i;
    s32 var_s4;
    s32 var_s5;
    u32 temp_s3;

    var_s5 = 0xC;
    var_s4 = 6;
    rand8();
    sprintf(D_80101080_101C80, debug_ovl_table[D_801072A0_DA290_Debug * ROWS + D_801072A2_DA292_Debug].name);
    
    temp_s3 = (u32) (0x140 - (func_800A5610_A6210(D_80101080_101C80) * 8)) >> 1;
    temp_s2 = (D_801072A2_DA292_Debug + 0xA) * 9;
    //required to match. this prevents the compiler from making a small optimization
    do { } while (0);
    if ((temp_s2 - D_801069E8_D99D8_Debug) >= 0x31) {
        if (--D_801069F0_D99E0_Debug == 0) {
            D_80107410_DA400_Debug[D_801069EC_D99DC_Debug] = func_8001AAAC_1B6AC(D_80107408_DA3F8_Debug, 0, 1);
            func_8001A708_1B308(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0x4000);
            func_8001A788_1B388(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0x8000U);
            func_8001A91C_1B51C(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0.75f, 0.75f);
            func_8001A7C8_1B3C8(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 8.0f);
            espPosSet(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], temp_s3, ((temp_s2 - D_801069E8_D99D8_Debug) + var_s4 + 8));
            func_8001A96C_1B56C(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0xFF, 0xFF, 0xBE);
            D_801069EC_D99DC_Debug += 1;
            D_80107410_DA400_Debug[D_801069EC_D99DC_Debug] = func_8001AAAC_1B6AC(D_80107408_DA3F8_Debug, 0, 1U);
            func_8001A708_1B308(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0x4000);
            func_8001A788_1B388(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0x8000U);
            func_8001A91C_1B51C(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 0.75f, 0.75f);
            func_8001A7C8_1B3C8(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 8.0f);
            espPosSet(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], (temp_s3 + (func_800A5610_A6210(debug_ovl_table[D_801072A0_DA290_Debug * ROWS + D_801072A2_DA292_Debug].name) * 8)), ((temp_s2 - D_801069E8_D99D8_Debug) + var_s4) + 8);
            func_8001A96C_1B56C(D_80107410_DA400_Debug[D_801069EC_D99DC_Debug], 255, 255, 0xBE);
            D_801069EC_D99DC_Debug += 1;
            D_801069F0_D99E0_Debug = 4;
        }
        
        D_801069E8_D99D8_Debug += 4;
        
        if (temp_s2 < (temp_s2 - D_801069E8_D99D8_Debug) + var_s5) {
            var_s5 = (temp_s2 - D_801069E8_D99D8_Debug) + var_s5 - temp_s2;
        }
        if (temp_s2 < (temp_s2 - D_801069E8_D99D8_Debug) + var_s4) {
            var_s4 = (temp_s2 - D_801069E8_D99D8_Debug) + var_s4 - temp_s2;
        }
        D_800F8420_F9020 = 9;
        DrawDebugText(temp_s3, ((temp_s2 - D_801069E8_D99D8_Debug) + var_s5), D_80101080_101C80);
        D_800F8420_F9020 = 0xD;
        DrawDebugText(temp_s3, ((temp_s2 - D_801069E8_D99D8_Debug) + var_s4), D_80101080_101C80);
    }

    for (i = 0; i < D_801069EC_D99DC_Debug; i++) {
        if ((D_80107410_DA400_Debug[i] != -1) && (func_8001A8DC_1B4DC(D_80107410_DA400_Debug[i]) & 6)) {
            var_s4 = D_80107410_DA400_Debug[i];
            func_8001AC44_1B844(var_s4);
            D_80107410_DA400_Debug[i] = -1;
        }        
    }
    temp_s3 = func_800A5610_A6210(D_80101080_101C80) * 8 - 0xA0;
    temp_s3 = 0xA0 - temp_s3;
    temp_s3 >>= 1;
    D_800F8420_F9020 = 7;
    DrawDebugText((temp_s3 + 1), ((temp_s2 + 1) - D_801069E8_D99D8_Debug), D_80101080_101C80);
    D_800F8420_F9020 = 0xF;
    DrawDebugText(temp_s3, (temp_s2 - D_801069E8_D99D8_Debug), D_80101080_101C80);
}

void func_80104FA4_D7F94_Debug(omObjData* obj) {
    obj->func = func_80104FB4_D7FA4_Debug;
}

//used after minigame is selected, character select is on screen
void func_80104FB4_D7FA4_Debug(omObjData * obj) {
    UnkDebug6 sp18;
    s16 temp_s0_3;
    s32 var_s0;
    u8 var_s0_4;
    u8 var_s3;
    u8 var_s4;
    s32 var_s1;
    s32 i, j;

    var_s0 = 0;
    if (D_80107400_DA3F0_Debug == 1) {
        if (func_8008F618_90218() == 0) {
            func_800794A8_7A0A8(0x28);
            func_80105C50_D8C40_Debug();
            GwSystem.chosenMinigameIndex = debug_ovl_table[D_801072A0_DA290_Debug * 10 + D_801072A2_DA292_Debug].overlayID;
            GwSystem.current_player_index = 0;
            if (((D_800CD40E == 0) || (D_800CD40E == 2))) {
                if (D_800CD40E == 0) {
                    _ClearFlag(0xC);
                } else {
                    _SetFlag(0xC);
                }
                omOvlCallEx(func_8003F6F0_402F0(GwSystem.chosenMinigameIndex), 0, 0x84); // intentionally implicit
                return;
            }
            if (D_800CD40E == 1) {
                _ClearFlag(0xC);
                omOvlCallEx(debug_ovl_table[D_801072A0_DA290_Debug * 10 + D_801072A2_DA292_Debug].unk4, 0, 0x92);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            var_s0 += D_801073BC_DA3AC_Debug[i] == 1;
        }
        var_s4 = 0;

        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) == 0) {
                sp18.unk_08[var_s4++] = i;
            }
        }

        if (var_s0 == gNumOfControllers) {
            if (var_s0 < 4) {
                for (var_s3 = 0; var_s3 < var_s4; var_s3++) {
                    var_s0_4 = 0;
                    for (i = 0; i < 6; i++) {
                        sp18.unk_00[i] = 0;
                    }

                    for (i = 0; i < 6; i++) {
                        if (D_801073C0_DA3B0_Debug[i] == 0) {
                            sp18.unk_00[var_s0_4++] = i;
                        }
                    }

                    if (var_s0_4 == 1) {
                        gPlayers[sp18.unk_08[var_s3]].character = sp18.unk_00[0];
                        D_801073C0_DA3B0_Debug[sp18.unk_00[0]] = 1;
                    } else {
                        u8 a0 = rand8() % var_s0_4;
                        gPlayers[sp18.unk_08[var_s3]].character = sp18.unk_00[a0];
                        D_801073C0_DA3B0_Debug[sp18.unk_00[a0]] = 1;
                    }
                    
                    var_s0_4 = 0;
                }
            }
            func_8008F624_90224(0, 0, 0);
            InitFadeOut(0, 0x14);
            D_80107400_DA3F0_Debug = 1;
            D_800FD7FE = 0;
            for (i = 0; i < 4; i++) {
                if ((HuGetPadInserted(i) != 0) && (D_800F9D24_FA924[i] & 0x20)) {
                    D_800FD7FE = 1;
                    break;
                }
            }            
        } else {
            for (i = 0; i < 4; i++) {
                if ((HuGetPadInserted(i) != 0) && ((u16) D_8010163C_10223C[i] & 0x1000)) {
                    for (j = 0; j < 4; j++) {
                        if (HuGetPadInserted(j) != 0) {
                            D_80107470_DA460_Debug[j] = D_80107470_DA460_Debug[j] | 0x10;
                        }
                    }
                }
            }

            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) == 0) {
                    sprintf(D_80101080_101C80, "------");
                    func_80105B5C_D8B4C_Debug(((i * 0x38) + 0x38) & 0xFFFF, 0x90U, D_80101080_101C80, 0xFU, 7U);
                } else {
                    func_800298A4_2A4A4(D_801073C6_DA3B6_Debug[gPlayers[i].character], 4, 0);
                    func_80029714_2A314(D_801073C6_DA3B6_Debug[gPlayers[i].character], (f32)(i * 0x1A4) - 650.0f, -120.0f, 0.0f);
                    func_800297E8_2A3E8(D_801073C6_DA3B6_Debug[gPlayers[i].character], 2.0f, 2.0f, 2.0f);
                    if (D_801073BC_DA3AC_Debug[i] == 1) {
                        D_80107460_DA450_Debug[i] = 0.0f;
                    }
                    func_8002979C_2A39C(D_801073C6_DA3B6_Debug[gPlayers[i].character], 0.0f, D_80107460_DA450_Debug[i], 0.0f);
                    D_80107460_DA450_Debug[i] += 1.0f;
                    if (D_80107460_DA450_Debug[i] >= 360.0f) {
                        D_80107460_DA450_Debug[i] -= 360.0f;
                    }
                    temp_s0_3 = (D_801073BC_DA3AC_Debug[i] != 0) ? 0xF : 0xC;
                    sprintf(D_80101080_101C80, D_801069B4_D99A4_Debug[gPlayers[i].character]);
                    func_80105B5C_D8B4C_Debug((i * 0x38 + 0x38), 0x90U, D_80101080_101C80, temp_s0_3, temp_s0_3 - 8);
                    if ((D_80107470_DA460_Debug[i] & 0x10) && (D_801073BC_DA3AC_Debug[i] == 0)) {
                        D_801073BC_DA3AC_Debug[i] = 1;
                        func_80029B80_2A780(D_801073C6_DA3B6_Debug[gPlayers[i].character], D_801073E4_DA3D4_Debug[gPlayers[i].character]);
                        func_80029E80_2AA80(D_801073C6_DA3B6_Debug[gPlayers[i].character], 1, 0);
                        func_80029E80_2AA80(D_801073C6_DA3B6_Debug[gPlayers[i].character], 2, 2);
                        func_80105964_D8954_Debug(2);
                    } else if (D_80107470_DA460_Debug[i] & 0x20) {
                        if (D_801073BC_DA3AC_Debug[i] == 1) {
                            D_801073BC_DA3AC_Debug[i] = 0;
                            func_80029B80_2A780(D_801073C6_DA3B6_Debug[gPlayers[i].character], D_801073D8_DA3C8_Debug[gPlayers[i].character]);
                            func_80029E80_2AA80(D_801073C6_DA3B6_Debug[gPlayers[i].character], 1, 0);
                            func_80029E80_2AA80(D_801073C6_DA3B6_Debug[gPlayers[i].character], 2, 2);
                            func_80105964_D8954_Debug(3);
                        }
                    }
                    if (D_801073BC_DA3AC_Debug[i] == 0) {
                        if (D_80107470_DA460_Debug[i] & 4) {
                            var_s1 = gPlayers[i].character - 1;
                            func_80105964_D8954_Debug(0);

                            while (1) {
                                if (var_s1 < 0) {
                                    var_s1 = 5;
                                }
                                if (D_801073C0_DA3B0_Debug[var_s1] == 0) {
                                    break;
                                }
                                var_s1--;
                            }
                        } else if (D_80107470_DA460_Debug[i] & 8) {
                            var_s1 = gPlayers[i].character + 1;
                            func_80105964_D8954_Debug(0);

                            while (1) {
                                if (var_s1 > 5) {
                                    var_s1 = 0;
                                }
                                if (D_801073C0_DA3B0_Debug[var_s1] == 0) {
                                    break;
                                }
                                var_s1++;
                            }
                        } else {
                            continue;
                        }

                        D_801073C0_DA3B0_Debug[gPlayers[i].character] = 0;
                        func_800298A4_2A4A4(D_801073C6_DA3B6_Debug[gPlayers[i].character], 4, 4);
                        gPlayers[i].character = var_s1;
                        D_801073C0_DA3B0_Debug[gPlayers[i].character] = 1;
                        D_80107460_DA450_Debug[i] = 0.0f;
                    }
                }
            }
        }
    }
}

void func_80105964_D8954_Debug(u16 arg0) {
    func_800795D8_7A1D8(func_8007959C_7A19C(D_80106920_D9910_Debug[arg0].unk_00), D_80106920_D9910_Debug[arg0].unk_02);
}

void func_801059B0_D89A0_Debug(s16 arg0) {
    s16 var_a1;

    var_a1 = D_801072A2_DA292_Debug;
    //real do-while?
    do {
        var_a1 += arg0;
        if (var_a1 >= 0xA) {
            var_a1 = 0;
        } else if (var_a1 < 0) {
            var_a1 = 9;
        }
    } while (debug_ovl_table[(D_801072A0_DA290_Debug * 0xA) + var_a1].unk0 == 1);
    D_801072A2_DA292_Debug = var_a1;
}

void func_80105A2C_D8A1C_Debug(s32 arg0) {
    u16 var_a3;
    s32 j;
    s16 temp;
    s16 var_a2;
    
    var_a3 = 0;
    temp = var_a2 = D_801072A0_DA290_Debug;
    do {
        var_a2 += arg0;
        if (var_a2 >= PAGES_MAX) {
            var_a2 = 0;
        } else if (var_a2 < 0) {
            var_a2 = 6;
        }
        for (j = 0; j < ROWS; j++) {
            if (debug_ovl_table[var_a2 * ROWS + j].unk0 == 0) {
                var_a3 = 1;
                break;
            }
        }
    } while(!(var_a3));
    
    D_801072A0_DA290_Debug = var_a2;
    
    if (temp == -1) {
        D_801072A2_DA292_Debug = -1;
        func_801059B0_D89A0_Debug(1);
        D_801072A4_DA294_Debug[D_801072A0_DA290_Debug] = D_801072A2_DA292_Debug;
        return;
    }
    
    D_801072A4_DA294_Debug[temp] = D_801072A2_DA292_Debug;
    D_801072A2_DA292_Debug = D_801072A4_DA294_Debug[D_801072A0_DA290_Debug];
}

void func_80105B5C_D8B4C_Debug(u16 arg0, u16 arg1, char* arg2, u16 arg3, u16 arg4) {
    D_800F8420_F9020 = arg4;
    DrawDebugText((arg0 + 1), (arg1 + 1), arg2);
    D_800F8420_F9020 = arg3;
    DrawDebugText(arg0, arg1, arg2);
}

void func_80105BDC_D8BCC_Debug(void) {
    GW_PLAYER* temp_v0;
    u8* temp_v1;

    temp_v1 = debug_unkTable[debug_ovl_table[D_801072A0_DA290_Debug * ROWS + D_801072A2_DA292_Debug].overlayID - 1].groups;
    //surely this is fake...
    temp_v0 = &debug_gPlayers[0];
    (temp_v0++)->group = temp_v1[0];
    (temp_v0++)->group = temp_v1[1];
    (temp_v0++)->group = temp_v1[2];
    (temp_v0++)->group = temp_v1[3];
}

void func_80105C50_D8C40_Debug(void) {
    s32 i;
    GW_PLAYER* player;
    GW_PLAYER* debugPlayer;

    for (i = 0; i < MAX_PLAYERS; i++, player++, debugPlayer++) {
        debugPlayer = &debug_gPlayers[i];
        player = &gPlayers[i];
        
        player->flags = debugPlayer->flags;
        player->group = debugPlayer->group;
        player->port = debugPlayer->port;
        player->cpu_difficulty = debugPlayer->cpu_difficulty;
        player->coins = debugPlayer->coins;
    }
}

void func_80105CC0_D8CB0_Debug(void) {
    u8 playerGroups[MAX_PLAYERS];
    u8 sp18[MAX_PLAYERS];
    s32 i;
    s32 randInt;

    for (i = 0; i < MAX_PLAYERS; i++) {
        playerGroups[i] = debug_gPlayers[i].group;
        sp18[i] = 0;
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        while (1) {
            randInt = rand8() & 3;
            if (sp18[randInt] != 1) {
                break;
            }
        }
        sp18[randInt] = 1;
        debug_gPlayers[i].group = playerGroups[randInt];
    }
}

void func_80105D9C_D8D8C_Debug(void) {
    u8 sp10[MAX_PLAYERS];
    s32 i;
    s32 randInt;

    for (i = 0; i < MAX_PLAYERS; i++) {
        sp10[i] = 0;
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        while (1) {
            randInt = rand8() & 3;
            if (sp10[randInt] != 1) {
                break;
            }
        }
        sp10[randInt] = 1;
        debug_gPlayers[i].port = randInt;
    }
}
