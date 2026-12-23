#include "common.h"
#include "game/board.h"
#include "game/gamework_data.h"

typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 stat;
    /* 0x04 */ s8 x;
    /* 0x05 */ s8 y;
    /* 0x06 */ s8 z;
} LightDbgEntry;

typedef struct {
    /* 0x00 */ s16 num;
    /* 0x02 */ LightDbgEntry light[8];
} LightDbgData;

typedef struct {
    u16 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u32 unk_14;
} DbgRect;

void func_8006239C_62F9C(void);
void func_8005E584_5F184(void);
void func_8005E2FC_5EEFC(void);
void func_8004340C_4400C(void);
void func_80054AE8_556E8(void);
void func_8005429C_54E9C(void);
void func_80050E1C_51A1C(void);
void func_80050AE0_516E0(void);
void func_80075688_76288(omObjData *);
s16 func_8007C7F4_7D3F4(s32, s32, s32, s32, s32);
void func_8007C898_7D498(s16);
void func_80026D50_27950(s16 arg0, u8 arg1, u8 arg2);
void func_80075144_75D44(void);
s32 func_80075390_75F90(s32 flag);
void func_80073EA0_74AA0(s32 overlay, s16 event, u16 stat);

extern u16 D_8010163C_10223C[];
extern Vec D_800E2114_E2D14;
extern s8 D_800FD8AD_FE4AD[];
extern s8 D_800FD425_FE025[];
extern s16 D_800E20D0_E2CD0;
extern s32 D_800CD2C0_CDEC0;
extern s16 D_800FD2A2_FDEA2;
extern s16 D_800FD840_FE440;
extern s16 D_800E2104_E2D04;
extern s16 D_800E2106_E2D06;
extern s16 D_800E2108_E2D08;
extern omObjData *D_800CD310_CDF10;
extern s16 D_800CD324_CDF24[];
extern s16 D_800CD316_CDF16;
extern s16 D_800CD330_CDF30[];
extern s16 D_800CD33C_CDF3C[];
extern s16 D_800CD348_CDF48[];
extern u8 D_800CD318_CDF18;
extern u8 D_800CD319_CDF19;
extern char *D_800CD31C_CDF1C[];
extern LightDbgData *D_800FA620_FB220;
extern s16 D_800CD314_CDF14;
extern s32 D_800F8420_F9020;
extern DbgRect D_800F8FE8_F9BE8[];
extern s8 D_800CD31A_CDF1A;
extern u8 D_800FD420_FE020[];
extern u8 D_800FD8A8_FE4A8[];
extern s16 D_800E20D4_E2CD4;
extern omOvlHisData D_800E20D8_E2CD8[];
extern s32 D_800CD2D4_CDED4[];
extern s8 D_800FD8AA_FE4AA;
extern s16 D_800E20D2_E2CD2;

void func_80073EA0_74AA0(s32 overlay, s16 event, u16 stat) {
    omOvlHisData *his = &D_800E20D8_E2CD8[D_800E20D4_E2CD4++];

    his->overlayID = overlay;
    his->event = event;
    his->stat = stat;
    if (D_800E20D4_E2CD4 >= 5) {
        D_800E20D4_E2CD4 = 4;
    }
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80073EF8_74AF8);

void func_80073FE0_74BE0(void) {
    omOvlHisData *overlay;

    if (D_800E20D4_E2CD4 != 0) {
        D_800E20D4_E2CD4--;
        overlay = &D_800E20D8_E2CD8[D_800E20D4_E2CD4];
        omOvlCallEx(overlay->overlayID, overlay->event, overlay->stat);
    } else if (D_800E20D0_E2CD0 != 0) {
        if (func_80075390_75F90(7) != 0) {
            func_80075424_76024(7);
        }
        omOvlCallEx(D_800CD2D4_CDED4[D_800FD8AA_FE4AA], D_800E20D2_E2CD2, 0x192);
        D_800E20D2_E2CD2 = 2;
    } else {
        _ClearFlag(0xC);
        omOvlReturnEx(1);
    }
}

void func_800740AC_74CAC(void) {
    D_800E20D0_E2CD0 = 0;
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_800740B8_74CB8);

void func_8007411C_74D1C(void) {
    func_8007E128_7ED28();
    D_800FD2A2_FDEA2 = -1;
    D_800FD840_FE440 = -1;
}

void func_8007414C_74D4C(void) {
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80074154_74D54);

void func_800744C0_750C0(void) {
    func_8006239C_62F9C();
    func_8008CE5C_8DA5C();
    func_8005E584_5F184();
    func_8005E2FC_5EEFC();
    func_8004340C_4400C();
    func_80054AE8_556E8();
    func_8005429C_54E9C();
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_8007451C_7511C);

void func_800745FC_751FC(s32 arg0) {
    D_800E2112_E2D12 = arg0;
}

s16 func_80074608_75208(void) {
    return D_800E2112_E2D12;
}

void func_80074614_75214(Vec *arg0) {
    D_800E2114_E2D14 = *arg0;
}

void func_80074638_75238(void) {
    while (1) {
        func_80053620_54220(&gPlayers[GwSystem.current_player_index].player_obj->coords);
        HuPrcVSleep();        
    }
}

void func_8007468C_7528C(void) {
    do {
        HuPrcVSleep();
    } while (func_8008F618_90218() != 0);

    while (1) {
        HuPrcVSleep();
        if (D_801011FC_101DFC == 0 && D_800E2104_E2D04 < 0) {
            continue;
        }
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        if (D_800E2108_E2D08 != 0) {
            func_800794A8_7A0A8(0x5A);
        }
        InitFadeOut(D_800E2106_E2D06, 0x10);
        HuPrcSleep(0x11);
        func_800744C0_750C0();
        if (D_800E2104_E2D04 & 0x10) {
            func_800740AC_74CAC();
        }
        if (D_800E2104_E2D04 & 1) {
            func_80073EA0_74AA0(D_800CD2D4_CDED4[D_800FD8AA_FE4AA], 3, 0x192);
            func_80073EA0_74AA0((s16)func_8003F6F0_402F0(GwSystem.chosenMinigameIndex), 0, 0x94);
        }
        if (D_800E2104_E2D04 & 2) {
            func_80073EA0_74AA0(D_800E210C_E2D0C, D_800E2110_E2D10, 0x192);
        }
        _ClearFlag(0x45);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80074808_75408);

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80074D28_75928);

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80074DB8_759B8);

void func_80074F7C_75B7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800E210C_E2D0C = arg0;
    D_800E2110_E2D10 = arg1;
    D_800E2104_E2D04 = 2;
    D_800E2106_E2D06 = arg2;
    D_800E2108_E2D08 = arg3;
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80074FAC_75BAC);

void func_80074FDC_75BDC(s16 arg0, s16 arg1) {
    D_800E2104_E2D04 = 8;
    D_800E2106_E2D06 = arg0;
    D_800E2108_E2D08 = arg1;
    func_800740AC_74CAC();
}

void func_80075010_75C10(s32 arg0) {
    D_800CD2C0_CDEC0 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/74AA0", func_8007501C_75C1C);

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80075060_75C60);

INCLUDE_ASM("asm/nonmatchings/74AA0", func_80075144_75D44);

INCLUDE_ASM("asm/nonmatchings/74AA0", func_800751E0_75DE0);

void func_80075354_75F54(void) {
    bcopy(D_800FD420_FE020, D_800FD8A8_FE4A8, 0x12);
    func_80075144_75D44();
    func_80075424_76024(0);
}

s32 func_80075390_75F90(s32 flag) {
    return D_800FD8AD_FE4AD[flag / 8] & (1 << flag % 8);
}

void func_800753D4_75FD4(s32 flag) {
    D_800FD8AD_FE4AD[flag / 8] |= (1 << flag % 8);
}

void func_80075424_76024(s32 flag) {
    D_800FD8AD_FE4AD[flag / 8] &= ~(1 << flag % 8);
}

s32 func_80075478_76078(s32 flag) {
    return D_800FD425_FE025[flag / 8] & (1 << flag % 8);
}

void func_800754BC_760BC(s32 flag) {
    D_800FD425_FE025[flag / 8] |= (1 << flag % 8);
}

void func_8007550C_7610C(s32 flag) {
    D_800FD425_FE025[flag / 8] &= ~(1 << flag % 8);
}

void func_80075560_76160(void) {
    s16 *work;

    D_800CD310_CDF10 = omAddObj(0x7FD0, 0, 0, -1, func_80075688_76288);
    omSetStatBit(D_800CD310_CDF10, 0xA0);
    work = OM_GET_WORK_PTR(D_800CD310_CDF10, s16);
    work[0] = func_8007C7F4_7D3F4(14, 14, 0x132, 0x22, 0xDF70);
    work[1] = func_8007C7F4_7D3F4(D_800CD324_CDF24[D_800CD316_CDF16], D_800CD330_CDF30[D_800CD316_CDF16], D_800CD33C_CDF3C[D_800CD316_CDF16],
                                 D_800CD348_CDF48[D_800CD316_CDF16], (D_800CD318_CDF18 << 24) | 0x80);
    D_800CD319_CDF19 = 0;
}

void func_80075638_76238(void) {
    omObjData *obj = D_800CD310_CDF10;

    if (obj != NULL) {
        s16 *work = OM_GET_WORK_PTR(obj, s16);

        func_8007C898_7D498(work[0]);
        func_8007C898_7D498(work[1]);
        omDelObj(D_800CD310_CDF10);
        D_800CD310_CDF10 = NULL;
    }
}

INCLUDE_RODATA("asm/nonmatchings/74AA0", D_800D34E0_D40E0);

INCLUDE_RODATA("asm/nonmatchings/74AA0", D_800D34E8_D40E8);

void func_80075688_76288(omObjData *obj) {
    s16 *work0;
    s16 *work1;
    char *str;
    s16 row;
    s16 col;
    u16 btn;
    f32 x;
    f32 y;
    f32 z;
    f32 rotY;
    f32 rotX;
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;

    work0 = OM_GET_WORK_PTR(D_800CD310_CDF10, s16);
    work1 = &work0[1];
    str = D_800CD31C_CDF1C[(D_800FA620_FB220->light[D_800CD314_CDF14].stat ^ 1) & 1];
    D_800F8420_F9020 = 14;
    sprintf(D_80101080_101C80, "LIGHT%1d DIR%4d,%4d,%4d  STAT %s", D_800CD314_CDF14,
            D_800FA620_FB220->light[D_800CD314_CDF14].x, D_800FA620_FB220->light[D_800CD314_CDF14].y,
            D_800FA620_FB220->light[D_800CD314_CDF14].z, str);
    DrawDebugText(16, 16, D_80101080_101C80);
    sprintf(D_80101080_101C80, "COLOR    RED %3d GREEN %3d BLUE %3d", D_800FA620_FB220->light[D_800CD314_CDF14].r,
            D_800FA620_FB220->light[D_800CD314_CDF14].g, D_800FA620_FB220->light[D_800CD314_CDF14].b);
    DrawDebugText(16, 24, D_80101080_101C80);
    switch (D_800CD319_CDF19) {
        case 0:
            if ((D_8010163C_10223C[0] & 0x8000) && D_800CD316_CDF16 == 1) {
                D_800F8FE8_F9BE8[work0[0]].unk_14 = 0x7070;
                D_800CD318_CDF18 = 0xF0;
                D_800CD31A_CDF1A = -4;
                D_800CD319_CDF19 = 1;
                break;
            }
            D_800CD318_CDF18 += D_800CD31A_CDF1A;
            if (D_800CD31A_CDF1A < 0) {
                if (D_800CD318_CDF18 <= 0x80) {
                    D_800CD31A_CDF1A = 4;
                }
            } else if (D_800CD318_CDF18 >= 0xF0) {
                D_800CD31A_CDF1A = -4;
            }
            btn = D_800FC9E0_FD5E0[0];
            row = D_800CD316_CDF16 / 3;
            col = D_800CD316_CDF16 % 3;
            if (btn & 0x200) {
                if (col == 0) {
                    D_800CD316_CDF16 = row * 3 + 2;
                } else {
                    D_800CD316_CDF16--;
                }
            } else if (btn & 0x100) {
                if (col == 2) {
                    D_800CD316_CDF16 = row * 3;
                } else {
                    D_800CD316_CDF16++;
                }
            } else if (btn & 0x800) {
                if (row == 0) {
                    D_800CD316_CDF16 = col + 3;
                } else {
                    D_800CD316_CDF16 -= 3;
                }
            } else if (btn & 0x400) {
                if (row == 1) {
                    D_800CD316_CDF16 = col;
                } else {
                    D_800CD316_CDF16 += 3;
                }
            }
            switch (D_800CD316_CDF16) {
                case 0:
                    if ((D_800FD410_FE010[0] & 4) && D_800CD314_CDF14 >= 2) {
                        D_800CD314_CDF14--;
                    }
                    if ((D_800FD410_FE010[0] & 8) && D_800CD314_CDF14 < D_800FA620_FB220->num) {
                        D_800CD314_CDF14++;
                    }
                    break;
                case 2:
                    if (D_800FD410_FE010[0] & 0x800C) {
                        if (D_800FA620_FB220->light[D_800CD314_CDF14].stat & 1) {
                            func_80026D50_27950(D_800CD314_CDF14, 1, 0);
                        } else {
                            func_80026D50_27950(D_800CD314_CDF14, 1, 1);
                        }
                    }
                    break;
                case 3:
                    if (D_800FD410_FE010[0] & 4) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].r--;
                    }
                    if (D_800FD410_FE010[0] & 8) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].r++;
                    }
                    if (D_800FD410_FE010[0] & 2) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].r -= 5;
                    }
                    if (D_800FD410_FE010[0] & 1) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].r += 5;
                    }
                    break;
                case 4:
                    if (D_800FD410_FE010[0] & 4) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].g--;
                    }
                    if (D_800FD410_FE010[0] & 8) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].g++;
                    }
                    if (D_800FD410_FE010[0] & 2) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].g -= 5;
                    }
                    if (D_800FD410_FE010[0] & 1) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].g += 5;
                    }
                    break;
                case 5:
                    if (D_800FD410_FE010[0] & 4) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].b--;
                    }
                    if (D_800FD410_FE010[0] & 8) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].b++;
                    }
                    if (D_800FD410_FE010[0] & 2) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].b -= 5;
                    }
                    if (D_800FD410_FE010[0] & 1) {
                        D_800FA620_FB220->light[D_800CD314_CDF14].b += 5;
                    }
                    break;
            }
            break;
        case 1:
            if (D_8010163C_10223C[0] & 0xC000) {
                D_800CD319_CDF19 = 0;
                D_800F8FE8_F9BE8[work0[0]].unk_14 = 0xDF70;
            }
            x = D_800FA620_FB220->light[D_800CD314_CDF14].x;
            y = D_800FA620_FB220->light[D_800CD314_CDF14].y;
            z = D_800FA620_FB220->light[D_800CD314_CDF14].z;
            rotY = -D_800F870C_F930C[0] / 10;
            if (rotY >= 360.0f) {
                rotY -= 360.0f;
            } else if (rotY < 0.0f) {
                rotY += 360.0f;
            }
            rotX = -D_800FDC94_FE894[0] / 10;
            if (rotX >= 360.0f) {
                rotX -= 360.0f;
            } else if (rotX < 0.0f) {
                rotX += 360.0f;
            }
            sinX = func_800B83C0_B8FC0(rotX);
            cosX = func_800B7890_B8490(rotX);
            sinY = func_800B83C0_B8FC0(rotY);
            cosY = func_800B7890_B8490(rotY);
            x = x * cosY - z * sinY;
            y = x * sinX * sinY + y * cosX + z * sinX * cosY;
            z = x * cosX * sinY - y * sinX + z * cosX * cosY;
            func_80026E00_27A00(D_800CD314_CDF14, x, y, z);
            break;
    }
    D_800F8FE8_F9BE8[work1[0]].unk_14 = (D_800CD318_CDF18 << 24) | 0x80;
    D_800F8FE8_F9BE8[work1[0]].unk_04 = D_800CD324_CDF24[D_800CD316_CDF16];
    D_800F8FE8_F9BE8[work1[0]].unk_08 = D_800CD330_CDF30[D_800CD316_CDF16];
    D_800F8FE8_F9BE8[work1[0]].unk_0C = D_800CD33C_CDF3C[D_800CD316_CDF16];
    D_800F8FE8_F9BE8[work1[0]].unk_10 = D_800CD348_CDF48[D_800CD316_CDF16];
}
