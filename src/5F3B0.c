#include "common.h"
#include "game/board.h"
#include "enums.h"
#include "game/sprite.h"

#define ITEMS_POS_OFFSET_X 56
#define ITEMS_POS_OFFSET_Y 19

typedef struct UnkCoinThing {
    u8 unk_00[3];
    char unk_03[5];
    s16 unk_08[2];
} UnkCoinThing;

void func_8005E7B0_5F3B0(s32);                         /* extern */
void func_8005F210_5FE10(s32);
void func_8005F2D8_5FED8(s32);
void func_8005F454_60054(s32);
void func_8005F604_60204(s32);
void func_8005F6C0_602C0(s32);
void func_8005F784_60384(s32);
void func_8005F86C_6046C(s32);
void func_80060034_60C34(s32, s32);
void func_800600F8_60CF8(s32, s16, s16);
s32 func_80059FD0_5ABD0(s32);
void func_8006135C_61F5C(s32 playerIndex, s32 coinAmount, s32 arg2);
void func_8005FEDC_60ADC(s32 playerNo);
void func_8005FC50_60850(void);
void func_80060D94_61994(void);
s32 func_80060210_60E10(s32 arg0);
void func_80061DC4_629C4(void);
void func_80062008_62C08(void);
void func_800622E4_62EE4(void);
void func_80062340_62F40(void);
void func_80062660_63260(s32 playerNo, s32 arg1);
void func_8005DCC8_5E8C8(s32 playerNo, s32 amount);
void func_8006110C_61D0C(omObjData *obj);
void func_8005FAB4_606B4(void);

extern s32 D_800CC990_CD590;
extern s32 D_800CC994_CD594;
extern s16 D_800E1D3E_E293E;
extern f32 D_800E1D44_E2944;
extern s16 D_800FA604_FB204;
extern Vec2f D_800FC990_FD590;
extern Vec2f D_800FC9EC_FD5EC;
extern Vec2f D_800FD854_FE454;
extern BoardStatus D_80101510_102110[];
extern s16 D_800CC99C_CD59C[][2];
extern omObjData* D_800E1D48_E2948[];
extern Process* D_800E1D20_E2920;
extern s16 D_800E1D28_E2928[];
extern s16 D_800CC99A_CD59A;
extern s16 D_800CC998_CD598;
extern s16 D_800E1D40_E2940;

void func_8005E7B0_5F3B0(s32 arg0) {
    UnkCoinThing coinDigits;
    BoardStatus* temp_s2;
    s32 var_v1;
    s32 i;
    
    temp_s2 = &D_80101510_102110[arg0];
    coinDigits.unk_00[0] = gPlayers[arg0].coins / 100;
    coinDigits.unk_00[1] = gPlayers[arg0].coins / 10 % 10;
    coinDigits.unk_00[2] = gPlayers[arg0].coins % 10;

    if (coinDigits.unk_00[0] == 0) {
        if (coinDigits.unk_00[1] == 0) {
            var_v1 = 1;
        } else {
            var_v1 = 2 | (-(coinDigits.unk_00[0] != 0) & 3);
        }
    } else {
        var_v1 = 2 | (-(coinDigits.unk_00[0] != 0) & 3);
    }
    
    if (var_v1 == 1) {
        SprAttrSet(temp_s2->spriteGroup, 6, 0x8000);
        coinDigits.unk_00[1] = coinDigits.unk_00[2];
    } else {
        SprAttrReset(temp_s2->spriteGroup, 6, 0x8000);
    }

    if (coinDigits.unk_00[0] == 0) {
        coinDigits.unk_00[0] = 10;
    }
    for (i = 0; i < 3; i++) {
        func_800822A8_82EA8(temp_s2->spriteGroup, i + 4, coinDigits.unk_00[i], 0);
        func_8008225C_82E5C(temp_s2->spriteGroup, i + 4, 1);
    }

    if (gPlayers[arg0].stars > 99) {
        func_800822A8_82EA8(temp_s2->spriteGroup, 7, 9, 0);
        func_800822A8_82EA8(temp_s2->spriteGroup, 8, 9, 0);
    } else {
        if (gPlayers[arg0].stars > 9) {
            func_800822A8_82EA8(temp_s2->spriteGroup, 7, (gPlayers[arg0].stars / 10), 0);
        } else {
            func_800822A8_82EA8(temp_s2->spriteGroup, 7, 10, 0);
        }
        func_800822A8_82EA8(temp_s2->spriteGroup, 8, gPlayers[arg0].stars % 10, 0);
    }
    func_8008225C_82E5C(temp_s2->spriteGroup, 7, 1);
    func_8008225C_82E5C(temp_s2->spriteGroup, 8, 1);

    coinDigits.unk_08[0] = gPlayers[arg0].coins;
    coinDigits.unk_08[1] = gPlayers[arg0].stars;
    for (i = 0; i < 2; i++) {
        if ((i != 0 && temp_s2->unk_44[i] != coinDigits.unk_08[i]) || (i == 0 && D_800E1D48_E2948[arg0] != 0)) {
            if (temp_s2->unk2[i] == 0) {
                func_8008221C_82E1C(temp_s2->spriteGroup, i + 2, 1.0f);
                temp_s2->unk2[i] = 0xF;
            }
        }

        if (temp_s2->unk2[i] != 0) {
            temp_s2->unk2[i]--;
            if (temp_s2->unk2[i] == 0) {
                if (i != 0 || D_800E1D48_E2948[arg0] == 0) {
                    func_800822A8_82EA8(temp_s2->spriteGroup, i + 2, 0U, 0);
                    func_8008221C_82E1C(temp_s2->spriteGroup, i + 2, 0);
                    func_8008225C_82E5C(temp_s2->spriteGroup, i + 2, 1);                       
                }
            }
        }
        temp_s2->unk_44[i] = coinDigits.unk_08[i];
    }
    if (temp_s2->unk1 != -1) {
        func_800822A8_82EA8(temp_s2->spriteGroup, 0xA, temp_s2->unk1, 0);
    } else {
        s32 temp = func_80059FD0_5ABD0(arg0);
        func_800822A8_82EA8(temp_s2->spriteGroup, 0xA, temp, 0);
    }
    func_8008225C_82E5C(temp_s2->spriteGroup, 0xA, 1);
    if (_CheckFlag(0xD) != 0) {
        SprAttrSet(temp_s2->spriteGroup, 7, 0x8000);
        SprAttrSet(temp_s2->spriteGroup, 8, 0x8000);
        SprAttrSet(temp_s2->spriteGroup, 3, 0x8000);
    }
}

void func_8005ECB8_5F8B8(void) {
    BoardStatus* sprite;
    s32 i, j;

    for (i = 0; i < 4; i++) {
        sprite = &D_80101510_102110[i];
        for (j = 0; j < 12; j++) {
            SprAttrSet(sprite->spriteGroup, j, 0x8000);
        }
    }
}

void func_8005ED40_5F940(void) {
    s32 i, j;
    BoardStatus* sprite;

    while (1) {
        if (D_800FDC9C_FE89C == 0) {
            for (i = 0; i < 4; i++) {
                if (D_800CC990_CD590 != -1) {
                    if ((D_800CC994_CD594 != -1) && (i != D_800CC990_CD590) && (i != D_800CC994_CD594)) {
                        continue;
                    }
                }
                
                sprite = &D_80101510_102110[i];
                if (sprite->unk_00 == 0) {
                    if (sprite->uiVisible & 1) {
                        for (j = 0; j < 12; j++) {
                            SprAttrSet(sprite->spriteGroup, j, 0x8000);
                        }
                        continue;
                    } else {
                        for (j = 0; j < 12; j++) {
                            SprAttrReset(sprite->spriteGroup, j, 0x8000);
                        }
                        if ((gPlayers[i].flags & 1) && !(sprite->uiVisible & 1)) {
                            SprAttrReset(sprite->spriteGroup, 9, 0x8000);
                        } else {
                            SprAttrSet(sprite->spriteGroup, 9, 0x8000);
                        }

                        if ((gPlayers[i].item != -1) && !(sprite->uiVisible & 1)) {
                            SprAttrReset(sprite->spriteGroup, 0xB, 0x8000);
                        } else {
                            SprAttrSet(sprite->spriteGroup, 0xB, 0x8000);
                        }
                        func_8005E7B0_5F3B0(i);
                    }
                } else {
                    if (sprite->uiVisible & 1) {
                        for (j = 0; j < 3; j++) {
                            SprAttrSet(sprite->spriteGroup, j, 0x8000);
                        }
                        SprAttrSet(sprite->spriteGroup, 9, 0x8000);
                        continue;
                    } else {
                        for (j = 0; j < 2; j++) {
                            SprAttrReset(sprite->spriteGroup, j, 0x8000);
                        }
                        if (sprite->unk_36 != -1) {
                            SprAttrReset(sprite->spriteGroup, j, 0x8000);
                        }
                        if ((gPlayers[i].flags) & 1 && !(sprite->uiVisible & 1)) {
                            SprAttrReset(sprite->spriteGroup, 9, 0x8000);
                        } else {
                            SprAttrSet(sprite->spriteGroup, 9, 0x8000);
                        }
                    }
                }
                if (sprite->unk_0C > 0) {
                    sprite->unk_0C--;
                    sprite->xPos += sprite->unk_20;
                    sprite->yPos += sprite->unk_24;
                    sprite->unk_20 += sprite->unk_28;
                    sprite->unk_24 += sprite->unk_2C;
                } else if (sprite->unk_0C == -1) {
                    sprite->unk_0C = -2;
                } else if (sprite->unk_0C != -2) {
                    sprite->xPos = sprite->unk_18;
                    sprite->yPos = sprite->unk_1C;
                    sprite->unk_0C = -1;
                }
                SprPosSet(sprite->spriteGroup, 0, ((s32) (sprite->xPos + 0.5f) + 56), ((s32) (sprite->yPos + 0.5f) + 19));     
            }
            if (D_800E1D3E_E293E != -1) {
                D_800E1D44_E2944 += 0.1f;
                if (D_800E1D44_E2944 > 1.0f) {
                    D_800E1D44_E2944 = 1.0f;
                }
                SprScaleSet(D_800E1D3E_E293E, 0, D_800E1D44_E2944, D_800E1D44_E2944);
                if (D_800FA604_FB204 > 0) {
                    D_800FA604_FB204--;
                    D_800FC9EC_FD5EC.x += D_800FD854_FE454.x;
                    D_800FC9EC_FD5EC.y += D_800FD854_FE454.y;
                    D_800FD854_FE454.x += D_800FC990_FD590.x;
                    D_800FD854_FE454.y += D_800FC990_FD590.y;
                    SprPosSet(D_800E1D3E_E293E, 0, D_800FC9EC_FD5EC.x, D_800FC9EC_FD5EC.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F210_5FE10);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F2D8_5FED8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F454_60054);

void func_8005F604_60204(s32 playerNo) {
    BoardStatus *temp_s0 = &D_80101510_102110[playerNo];
    s16 temp_v0 = SprCreate(12, 5);

    temp_s0->spriteGroup = temp_v0;
    SprAnimSet(temp_v0, 0, D_800E1D28_E2928[0], 0);
    SprPrioSet(temp_v0, 0, ((playerNo * 5) + 0x4790));
    SprAttrSet(temp_v0, 0, 0x1000);
    SprPosSet(temp_v0, 0, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F6C0_602C0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F784_60384);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F86C_6046C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005F954_60554);

void func_8005FA50_60650(void) {
    if (D_800CC99A_CD59A != -1) {
        SprAnimKill(D_800CC99A_CD59A);
        D_800CC99A_CD59A = -1;
    }
    if (D_800CC998_CD598 != -1) {
        SprKill(D_800CC998_CD598);
        D_800CC998_CD598 = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FAB4_606B4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FC50_60850);

void func_8005FCE8_608E8(s32 arg0) {
    BoardStatus* sprite;
    s32 i;

    sprite = &D_80101510_102110[arg0];
    for (i = 0; i < 2; i++) {
        sprite->unk2[i] = 0;
    }

    sprite->unk_44[0] = gPlayers[arg0].coins;
    sprite->unk_44[1] = gPlayers[arg0].stars;
    sprite->uiVisible = 0;
    sprite->unk1 = -1;
    sprite->unk_00 = 0;
    func_8005F604_60204(arg0);
    func_80060034_60C34(arg0, 0);
    func_800600F8_60CF8(arg0, D_800CC99C_CD59C[arg0][0], D_800CC99C_CD59C[arg0][1]);
    func_8005F210_5FE10(arg0);
    func_8005F2D8_5FED8(arg0);
    func_8005F454_60054(arg0);
    func_8005F6C0_602C0(arg0);
    func_8005F784_60384(arg0);
    func_8005F86C_6046C(arg0);
    func_8005E7B0_5F3B0(arg0);
    D_800E1D48_E2948[arg0] = 0;
    sprite->unk30 = 0;
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FE10_60A10);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FEDC_60ADC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FF9C_60B9C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060034_60C34);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800600C0_60CC0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800600DC_60CDC);

void func_800600F8_60CF8(s32 playerIndex, s16 arg1, s16 arg2) {
    BoardStatus *boardStatus;
    f32 temp_f0;
    f32 temp_f0_2;

    boardStatus = &D_80101510_102110[playerIndex];
    boardStatus->unk_18 = arg1;
    boardStatus->xPos = arg1;
    boardStatus->unk_1C = arg2;
    boardStatus->yPos = arg2;
    boardStatus->unk_20 = boardStatus->unk_24 = 0;
    boardStatus->unk_0C = -2;
    SprPosSet(boardStatus->spriteGroup, 0, arg1 + ITEMS_POS_OFFSET_X, arg2 + ITEMS_POS_OFFSET_Y);
}

void func_800601A0_60DA0(s32 playerNo, s32 arg1) {
    s32 index = (arg1 * 4) + playerNo;
    func_800600F8_60CF8(playerNo, D_800CC99C_CD59C[index][0], D_800CC99C_CD59C[index][1]);
}

void func_800601DC_60DDC(s32 playerNo, s32 arg1) {
    func_800600F8_60CF8(playerNo, D_800CC99C_CD59C[arg1][0], D_800CC99C_CD59C[arg1][1]);
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060210_60E10);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800609D8_615D8);

s32 func_80060A1C_6161C(void) {
    u8 type1Indices[4];
    u8 type2Indices[4];
    u8 otherCount = 0;
    u8 redCount = 0;
    u8 blueCount = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (D_80101510_102110[i].spaceType) {
            case SPACE_BLUE:
                type1Indices[blueCount++] = i;
                break;
            case SPACE_RED:
                type2Indices[redCount++] = i;
                break;
            default:
                otherCount++;
        }
    }

    // Determine result based on counts
    if (otherCount > 0) {
        return -1;
    }

    if (blueCount == 0 || blueCount == 4) {
        return 0;
    }

    if (blueCount == 1) {
        D_800F8708_F9308 = type1Indices[0];
        return 1;
    }

    if (blueCount == 3) {
        D_800F8708_F9308 = type2Indices[0];
        return 1;
    }

    return 2;
}

void func_80060B04_61704(void) {
    void *temp_s0;

    if (D_800E1D3E_E293E == -1) {
        D_800E1D3E_E293E = SprCreate(1, 5);
        temp_s0 = DataRead(0xA0160);
        D_800FC9EC_FD5EC.y = 158.0f;
        D_800E1D40_E2940 = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        SprAnimSet(D_800E1D3E_E293E, 0, D_800E1D40_E2940, 0);
        SprPrioSet(D_800E1D3E_E293E, 0, 0x4780);
        SprAttrSet(D_800E1D3E_E293E, 0, 0x1000);
        SprPosSet(D_800E1D3E_E293E, 0, 0xA0, D_800FC9EC_FD5EC.y);
        SprScaleSet(D_800E1D3E_E293E, 0, 0.0f, 0.0f);
        D_800E1D44_E2944 = 0.0f;
        D_800FC9EC_FD5EC.x = 160.0f;
        D_800FD854_FE454.x = D_800FD854_FE454.y = 0.0f;

        D_800FA604_FB204 = 0;
    }
}

void func_80060C4C_6184C(f32 arg0, f32 arg1) {
    void *temp_s0;

    if (D_800E1D3E_E293E == -1) {
        D_800E1D3E_E293E = SprCreate(1, 5);
        temp_s0 = DataRead(0xA0160);
        D_800FC9EC_FD5EC.y = arg1;
        D_800E1D40_E2940 = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        SprAnimSet(D_800E1D3E_E293E, 0, D_800E1D40_E2940, 0);
        SprPrioSet(D_800E1D3E_E293E, 0, 0x4780);
        SprAttrSet(D_800E1D3E_E293E, 0, 0x1000);
        SprPosSet(D_800E1D3E_E293E, 0, 0xA0, D_800FC9EC_FD5EC.y);
        SprScaleSet(D_800E1D3E_E293E, 0, 0.0f, 0.0f);
        D_800E1D44_E2944 = 0.0f;
        D_800FC9EC_FD5EC.x = arg0;
        D_800FD854_FE454.x = D_800FD854_FE454.y = 0.0f;
        D_800FA604_FB204 = 0;
    }
}

void func_80060D94_61994(void) {
    if (D_800E1D3E_E293E != -1) {
        SprKill(D_800E1D3E_E293E);
        D_800E1D3E_E293E = -1;
    }
    if (D_800E1D40_E2940 != -1) {
        SprAnimKill(D_800E1D40_E2940);
        D_800E1D40_E2940 = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060DF8_619F8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060F90_61B90);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061078_61C78);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006110C_61D0C);

void func_8006135C_61F5C(s32 playerIndex, s32 coinAmount, s32 arg2) {
    if (coinAmount != 0) {
        if (D_800E1D48_E2948[playerIndex] != NULL) {
            func_8005DCC8_5E8C8(playerIndex, coinAmount);
            return;
        }

        if ((gPlayers[playerIndex].coins == 0) && (coinAmount < 0)) {
            return;
        }

        D_800E1D48_E2948[playerIndex] = omAddObj(-0x8000, 0, 0, -1, func_8006110C_61D0C);
        D_800E1D48_E2948[playerIndex]->work[0] = playerIndex;
        D_800E1D48_E2948[playerIndex]->trans.x = coinAmount;

        D_800E1D48_E2948[playerIndex]->scale.x = coinAmount > 0.0f ? (30.0f / coinAmount) : (30.0f / (0.0f - coinAmount));

        (D_800E1D48_E2948[playerIndex])->scale.y = 0.0f;
        (D_800E1D48_E2948[playerIndex])->scale.z = 3.0f;
        (D_800E1D48_E2948[playerIndex])->work[3] = arg2;
    }
}

void func_800614B4_620B4(s32 playerNo, s32 arg1) {
    func_8006135C_61F5C(playerNo, arg1, 1);
}

s32 func_800614D0_620D0(s32 playerNo) {
    if (D_800E1D48_E2948[playerNo]) {
        return TRUE;
    } else {
        return FALSE;
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800614E8_620E8);

s32 func_80061504_62104(void) {
    if (D_80101510_102110->uiVisible & 1) {
        return FALSE;
    } else {
        return TRUE;
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061518_62118);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061584_62184);

void func_800615F0_621F0(s32 arg0) {
    D_800CC994_CD594 = arg0;
}

void func_800615FC_621FC(void) {
    s32 i;

    func_8005FAB4_606B4();
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        func_8005FCE8_608E8(i);
        func_800600F8_60CF8(i, D_800CC99C_CD59C[i + 4][0], D_800CC99C_CD59C[i + 4][1]);
        func_80060034_60C34(i, gPlayers[i].player_space_color);
    }

    D_800E1D20_E2920 = omAddPrcObj(func_8005ED40_5F940, 0, 0x2000, 0);
    omPrcSetStatBit(D_800E1D20_E2920, 0x80);
    D_800E1D40_E2940 = -1;
    D_800E1D3E_E293E = -1;
}

void func_800616C4_622C4(void) {
    func_8005FEDC_60ADC(D_800CC990_CD590);
    func_8005FEDC_60ADC(D_800CC994_CD594);
    func_8005FC50_60850();
    HuPrcKill(D_800E1D20_E2920);
    func_80060D94_61994();
    D_800CC990_CD590 = -1;
    D_800CC994_CD594 = -1;
}

void func_80061720_62320(s32 arg0, s32 arg1) {
    D_800CC990_CD590 = arg0;
    D_800CC994_CD594 = arg1;
}

void func_80061734_62334(void) {
    func_80060210_60E10(0x16);
}

void func_80061750_62350(void) {
    func_80060210_60E10(0x17);
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006176C_6236C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800618F8_624F8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061A68_62668);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061BD8_627D8);

INCLUDE_RODATA("asm/nonmatchings/5F3B0", D_800D2FE0_D3BE0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061DC4_629C4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062008_62C08);

void func_80062268_62E68(void) {
    func_80061DC4_629C4();
    func_80062008_62C08();
    func_80061BD8_627D8();
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062294_62E94);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800622E4_62EE4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062340_62F40);

void func_8006239C_62F9C(void) {
    func_800622E4_62EE4();
    func_80062340_62F40();
    func_80062294_62E94();
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800623C8_62FC8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062588_63188);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062660_63260);

void func_80062824_63424(s32 arg0) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        func_80062660_63260(i, arg0);
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006286C_6346C);

void func_80062888_63488(s16 arg0, s16 arg1, f32 *arg2, f32 *arg3) {
    HuSprite *sprite = D_800FA1B0_FADB0[arg0]->members[arg1];

    *arg2 = sprite->unk_48;
    *arg3 = sprite->unk_4C;
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800628C0_634C0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006296C_6356C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800629AC_635AC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800629F0_635F0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062A28_63628);
