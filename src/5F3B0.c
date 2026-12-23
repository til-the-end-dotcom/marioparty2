#include "common.h"
#include "game/board.h"
#include "enums.h"
#include "game/sprite.h"

#define ABSF(x) (((x) > 0.0f) ? (x) : (0.0f - (x)))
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
void func_80060034_60C34(u32 playerNo, s32 spaceType);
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
s16 func_80062CCC_638CC(void);
void func_800623C8_62FC8(s32 playerNo);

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
extern u8 D_800CCB34_CD734[];
extern s16 (*D_800CCBAC_CD7AC[])[2];
extern s16 D_800CCAD4_CD6D4[][2];
extern s32 D_800CCB9C_CD79C[];
extern s32 D_800CCB84_CD784[];
extern RGB D_800CCA7C_CD67C[];
extern f32 D_800CCB50_CD750[];

#include "game/gamemes.h"
#include "game/coaster.h"

extern s16 D_800CCB00_CD700[2];
extern s16 D_800CCB04_CD704[][2];
extern s32 D_800CCBC4_CD7C4[];
extern s32 D_800CCBDC_CD7DC[];
extern s16 D_800E1D32_E2932[];
extern s16 D_800E1D3C_E293C;
extern s16 D_800E1D58_E2958;
extern s16 D_800E1D5A_E295A;
extern s16 D_800E1D5C_E295C;
extern s16 D_800E1D5E_E295E;
extern GAMEMES D_800E1D60_E2960;
extern Process *D_800E1DD4_E29D4;
extern s16 D_800E1DD8_E29D8;
extern s16 D_800E1DDA_E29DA;
extern s16 D_800E1DDC_E29DC;
extern s16 D_800E1DDE_E29DE;
extern GAMEMES D_800E1DE0_E29E0;
extern Process *D_800E1E54_E2A54;
extern s16 D_800E1E58_E2A58;
extern s16 D_800E1E5A_E2A5A;
extern GAMEMES D_800E1E60_E2A60;
extern GAMEMES D_800E1ED4_E2AD4;
extern Process *D_800E1F48_E2B48;
extern s16 D_800FD2A2_FDEA2;
extern s16 D_800FD840_FE440;
void func_8005ED40_5F940(void);
void func_8005F954_60554(void);
void func_8005FCE8_608E8(s32 playerNo);
void func_80060DF8_619F8(omObjData *obj);
void func_80062888_63488(s16 group, s16 member, f32 *x, f32 *y);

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
                        if (sprite->unk_36[0] != -1) {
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

void func_8005F210_5FE10(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];
    s16 group = status->spriteGroup;

    SprAnimSet(group, 1, D_800E1D28_E2928[playerNo + 1], 0);
    func_8008225C_82E5C(group, 1, 1);
    SprPrioSet(group, 1, playerNo * 5 + 0x4790);
    SprAttrSet(group, 1, 0x1000);
    SprPosSet(group, 1, D_800CCAD4_CD6D4[1][0], D_800CCAD4_CD6D4[1][1]);
    status->unk_05 = 0;
}

void func_8005F2D8_5FED8(s32 playerNo) {
    s16 group = D_80101510_102110[playerNo].spriteGroup;
    s32 i;

    for (i = 0; i < 2; i++) {
        SprAnimSet(group, i + 2, D_800E1D32_E2932[i], 0);
        SprPrioSet(group, i + 2, playerNo * 5 + 0x4790);
        SprAttrSet(group, i + 2, 0x1000);
        SprRotSet(group, i + 2, 0.0f);
        if (_CheckFlag(0xD) == 0) {
            SprPosSet(group, i + 2, D_800CCAD4_CD6D4[i + 2][0], D_800CCAD4_CD6D4[i + 2][1]);
        } else {
            SprPosSet(group, i + 2, D_800CCB04_CD704[i + 2][0], D_800CCB04_CD704[i + 2][1]);
        }
        func_8008221C_82E1C(group, i + 2, 0.0f);
        func_80082488_83088(group, i + 2, 0x100);
    }
}

void func_8005F454_60054(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];
    void *data;
    s16 group;
    s32 i;

    data = DataRead(0xA016B);
    status->unk_3A = SprAnimRead(data);
    group = status->spriteGroup;
    for (i = 0; i < 5; i++) {
        SprAnimSet(group, i + 4, status->unk_3A, 0);
        func_8008225C_82E5C(group, i + 4, 1);
        func_800822A8_82EA8(group, i + 4, 10, 0);
        SprPrioSet(group, i + 4, playerNo * 5 + 0x4790);
        SprAttrSet(group, i + 4, 0x1000);
        if (_CheckFlag(0xD) == 0) {
            SprPosSet(group, i + 4, D_800CCAD4_CD6D4[i + 4][0], D_800CCAD4_CD6D4[i + 4][1]);
        } else {
            SprPosSet(group, i + 4, D_800CCB04_CD704[i + 4][0], D_800CCB04_CD704[i + 4][1]);
        }
        func_80082450_83050(group, i + 4, 0xFF, 0xFF, 0xFF);
    }
    DataClose(data);
}

void func_8005F604_60204(s32 playerNo) {
    BoardStatus *temp_s0 = &D_80101510_102110[playerNo];
    s16 temp_v0 = SprCreate(12, 5);

    temp_s0->spriteGroup = temp_v0;
    SprAnimSet(temp_v0, 0, D_800E1D28_E2928[0], 0);
    SprPrioSet(temp_v0, 0, ((playerNo * 5) + 0x4790));
    SprAttrSet(temp_v0, 0, 0x1000);
    SprPosSet(temp_v0, 0, 0, 0);
}

void func_8005F6C0_602C0(s32 playerNo) {
    s16 group = D_80101510_102110[playerNo].spriteGroup;

    SprAnimSet(group, 0xA, D_800E1D28_E2928[8], 0);
    func_8008225C_82E5C(group, 0xA, 1);
    func_800822A8_82EA8(group, 0xA, 0, 0);
    SprPrioSet(group, 0xA, playerNo * 5 + 0x478F);
    SprAttrSet(group, 0xA, 0x1000);
    SprPosSet(group, 0xA, D_800CCAD4_CD6D4[10][0], D_800CCAD4_CD6D4[10][1]);
}

void func_8005F784_60384(s32 playerNo) {
    s16 group = D_80101510_102110[playerNo].spriteGroup;

    SprAnimSet(group, 9, D_800E1D28_E2928[9], 0);
    func_8008225C_82E5C(group, 9, 1);
    SprPrioSet(group, 9, playerNo * 5 + 0x478E);
    SprAttrSet(group, 9, 0x1000);
    SprPosSet(group, 9, D_800CCAD4_CD6D4[9][0], D_800CCAD4_CD6D4[9][1]);
    if (!(gPlayers[playerNo].flags & 1)) {
        SprAttrSet(group, 9, 0x8000);
    }
}

void func_8005F86C_6046C(s32 playerNo) {
    s16 group = D_80101510_102110[playerNo].spriteGroup;

    SprAnimSet(group, 11, D_800E1D3C_E293C, 0);
    func_8008225C_82E5C(group, 11, 1);
    SprPrioSet(group, 11, playerNo * 5 + 0x478E);
    SprAttrSet(group, 11, 0x1000);
    SprPosSet(group, 11, D_800CCB00_CD700[0], D_800CCB00_CD700[1]);
    if (gPlayers[playerNo].item == -1) {
        SprAttrSet(group, 11, 0x8000);
    }
}

void func_8005F954_60554(void) {
    void *data;

    if (D_800CC998_CD598 == -1) {
        D_800CC998_CD598 = SprCreate(1, 5);
    }
    data = DataRead(D_800CCB9C_CD79C[D_800F8CE4_F98E4.data[0]]);
    if (D_800CC99A_CD59A == -1) {
        D_800CC99A_CD59A = SprAnimRead(data);
    }
    DataClose(data);
    SprAnimSet(D_800CC998_CD598, 0, D_800CC99A_CD59A, 0);
    func_8008225C_82E5C(D_800CC998_CD598, 0, 1);
    SprPrioSet(D_800CC998_CD598, 0, 0x4790);
    SprAttrSet(D_800CC998_CD598, 0, 0x1000);
    SprPosSet(D_800CC998_CD598, 0, 0xA0, 0x24);
}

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

void func_8005FAB4_606B4(void) {
    void *data;
    s32 i;
    s16 *anims;
    s32 files[2] = { 0xA0172, 0xA0171 };

    anims = D_800E1D28_E2928;
    data = DataRead(0xA0166);
    anims[0] = SprAnimRead(data);
    DataClose(data);

    // one sprite per player
    for (i = 0; i < 4; i++) {
        data = DataRead(D_800CCB84_CD784[gPlayers[i].character]);
        anims[i + 1] = SprAnimRead(data);
        DataClose(data);
    }

    // coin and star
    for (i = 0; i < ARRAY_COUNT(files); i++) {
        data = DataRead(files[i]);
        anims[i + 5] = SprAnimRead(data);
        DataClose(data);
    }

    // rank
    data = DataRead(0xA0168);
    anims[8] = SprAnimRead(data);
    DataClose(data);

    // COM text
    data = DataRead(0xA0169);
    anims[9] = SprAnimRead(data);
    DataClose(data);

    data = DataRead(0xA016A);
    anims[10] = SprAnimRead(data);
    DataClose(data);
}

void func_8005FC50_60850(void) {
    s32 i;
    s16 *anims = D_800E1D28_E2928;

    SprAnimKill(anims[0]);
    for (i = 0; i < 4; i++) {
        SprAnimKill(anims[i + 1]);
    }
    for (i = 0; i < 2; i++) {
        SprAnimKill(anims[i + 5]);
    }
    SprAnimKill(anims[8]);
    SprAnimKill(anims[9]);
    SprAnimKill(anims[10]);
}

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

void func_8005FE10_60A10(void) {
    s32 i;

    func_8005FAB4_606B4();
    for (i = 0; i < 4; i++) {
        func_8005FCE8_608E8(i);
    }
    D_800E1D20_E2920 = omAddPrcObj(func_8005ED40_5F940, 0, 0x2000, 0);
    omPrcSetStatBit(D_800E1D20_E2920, 0x80);
    D_800E1D40_E2940 = -1;
    D_800E1D3E_E293E = -1;
    D_800CC990_CD590 = -1;
    D_800CC994_CD594 = -1;
    if (GwSystem.current_board_index == 2 && func_80062CCC_638CC() == 0 && _CheckFlag(0x17) != 0) {
        func_8005F954_60554();
    }
}

void func_8005FEDC_60ADC(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];

    switch (status->unk_00) {
        case 0:
            SprAnimKill(status->unk_3A);
            break;
        case 1:
            if (status->unk_36[0] != -1) {
                SprAnimKill(status->unk_36[0]);
            }
            break;
    }
    SprKill(status->spriteGroup);
    if (status->unk30 != NULL) {
        omDelObj(status->unk30);
        status->unk30 = NULL;
    }
    if (D_800E1D48_E2948[playerNo] != NULL) {
        omDelObj(D_800E1D48_E2948[playerNo]);
        D_800E1D48_E2948[playerNo] = NULL;
    }
}

void func_8005FF9C_60B9C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_8005FEDC_60ADC(i);
    }
    func_8005FC50_60850();
    HuPrcKill(D_800E1D20_E2920);
    func_80060D94_61994();
    D_800CC990_CD590 = -1;
    D_800CC994_CD594 = -1;
    if (GwSystem.current_board_index == 2 && func_80062CCC_638CC() == 0) {
        func_8005FA50_60650();
    }
}

void func_80060034_60C34(u32 playerNo, s32 spaceType) {
    if (playerNo < 4) {
        func_80082450_83050(D_80101510_102110[playerNo].spriteGroup, 0, D_800CCA7C_CD67C[spaceType].r, D_800CCA7C_CD67C[spaceType].g, D_800CCA7C_CD67C[spaceType].b);
        D_80101510_102110[playerNo].spaceType = spaceType;
    }
}

s32 func_800600C0_60CC0(s32 playerNo) {
    return D_80101510_102110[playerNo].spaceType;
}

void func_800600DC_60CDC(s32 playerNo, s8 value) {
    D_80101510_102110[playerNo].unk1 = value;
}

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

s32 func_80060210_60E10(s32 arg0) {
    u8 slot[8];
    u8 group1[8];
    u8 group2[8];
    BoardStatus *status;
    s32 i;
    u8 group1Count;
    u8 group2Count;
    u8 otherCount;

    group1Count = 0;
    group2Count = 0;

    if (arg0 == 2) {
        otherCount = 0;
        group1Count = 0;
        for (i = 0; i < 4; i++) {
            switch (D_80101510_102110[i].spaceType) {
            case 1:
                group1[group1Count++] = i;
                break;
            case 2:
                group2[group2Count++] = i;
                break;
            default:
                otherCount++;
                break;
            }
        }

        if (otherCount != 0) {
            for (i = 0; i < 5; i++) {
                group1[i] = i;
            }
            group1Count = 5;
            group2Count = 0;
        }
        otherCount = 0;
        for (i = 0; i < group1Count; i++) {
            slot[group1[i]] = otherCount++;
        }
        for (i = 0; i < group2Count; i++) {
            slot[group2[i]] = otherCount++;
        }
    }

    for (i = 0; i < 4; i++) {
        status = &D_80101510_102110[i];

        /* Modes 10-13, 14-17 and 18-21 target one specific player only. */
        if ((arg0 >= 10) && (arg0 <= 13) && (i != arg0 - 10)) continue;
        if ((arg0 >= 14) && (arg0 <= 17) && (i != arg0 - 14)) continue;
        if ((arg0 >= 18) && (arg0 <= 21) && (i != arg0 - 18)) continue;
        if ((arg0 == 22) && (i != D_800CC990_CD590)) continue;
        if ((arg0 == 23) && (i != D_800CC994_CD594)) continue;
        if ((arg0 == 24) && (i != D_800CC994_CD594)) continue;

        switch (arg0) {
        case 0:
        case 10:
        case 11:
        case 12:
        case 13:
            func_800600F8_60CF8(i, D_800CC99C_CD59C[i + 4][0],
                              D_800CC99C_CD59C[i + 4][1]);
            break;
        case 22:
            func_800600F8_60CF8(D_800CC990_CD590,
                           D_800CC99C_CD59C[4][0],
                           D_800CC99C_CD59C[4][1]);
            break;
        case 23:
            func_800600F8_60CF8(D_800CC994_CD594,
                           D_800CC99C_CD59C[7][0],
                           D_800CC99C_CD59C[7][1]);
            break;
        case 24:
            func_800600F8_60CF8(D_800CC994_CD594,
                           D_800CC99C_CD59C[5][0],
                           D_800CC99C_CD59C[5][1]);
            break;
        }

        status->unk_0C = 19;
        switch (arg0) {
        case 25:
        case 26:
            status->unk_0C = 5;
            goto dummy;
        case 6:
        case 7:
        case 8:
        case 9:
            status->unk_0C = 15;
            goto dummy;
        case 0:
        case 1:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
        case 13:
            dummy:
            status->unk_18 = D_800CC99C_CD59C[D_800CCB34_CD734[arg0] + i][0];
            status->unk_1C = D_800CC99C_CD59C[D_800CCB34_CD734[arg0] + i][1];
            break;
        case 2:
            status->unk_18 = D_800CCBAC_CD7AC[group1Count][slot[i]][0];
            status->unk_1C = D_800CCBAC_CD7AC[group1Count][slot[i]][1];
            status->unk_0C = 9;
            break;
        case 5:
            /* Slide off whichever side of the screen it is already on. */
            if (status->xPos >= 160.0f) {
                status->unk_18 = status->xPos + 1920.0f;
            } else {
                status->unk_18 = status->xPos - 1920.0f;
            }
            status->unk_1C = status->yPos;
            status->unk_0C = 19;
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            status->unk_18 = D_800CC99C_CD59C[D_800CCB34_CD734[arg0] + i][0];
            status->unk_1C = status->yPos;
            break;
        case 22:
            status->unk_18 = D_800CC99C_CD59C[0][0];
            status->unk_1C = D_800CC99C_CD59C[0][1];
            break;
        case 23:
            status->unk_18 = D_800CC99C_CD59C[3][0];
            status->unk_1C = D_800CC99C_CD59C[3][1];
            break;
        case 24:
            status->unk_18 = D_800CC99C_CD59C[1][0];
            status->unk_1C = D_800CC99C_CD59C[1][1];
            break;
        }

        status->unk_20 = status->unk_28 = (2.0f * (status->unk_18 - status->xPos)) / (f32) ((status->unk_0C + 1) * (status->unk_0C + 1));
        status->unk_24 = status->unk_2C = (2.0f * (status->unk_1C - status->yPos)) / (f32) ((status->unk_0C + 1) * (status->unk_0C + 1));

        if (arg0 == 5) {
            D_800FD854_FE454.x = D_800FC990_FD590.x = 0.0f;
            D_800FD854_FE454.y = D_800FC990_FD590.y = 2.0f;
            D_800FA604_FB204 = status->unk_0C;
        }
    }

    if ((arg0 == 2) && (group1Count != 5)) {
        if ((group1Count == 4) || (group1Count == 0)) {
            /* Free-for-all: everyone in their own group. */
            for (i = 0; i < 4; i++) {
                gPlayers[i].group = i;
            }
        } else if (group1Count == 3) {
            for (i = 0; i < group1Count; i++) {
                gPlayers[group1[i]].group = 1;
            }
            for (i = 0; i < group2Count; i++) {
                gPlayers[group2[i]].group = 0;
            }
        } else {
            for (i = 0; i < group1Count; i++) {
                gPlayers[group1[i]].group = 0;
            }
            for (i = 0; i < group2Count; i++) {
                gPlayers[group2[i]].group = 1;
            }
        }
    }

    if ((arg0 == 6) || (arg0 == 7) || (arg0 == 8) || (arg0 == 9)) {
        for (i = 0; i < 4; i++) {
            if (i == arg0 - 6) {
                gPlayers[i].group = 0;
            } else {
                gPlayers[i].group = 1;
            }
        }
    }

    return 0;
}

s32 func_800609D8_615D8(void) {
    s32 moving = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80101510_102110[i].unk_0C != -2) {
            moving = TRUE;
        }
    }
    return moving;
}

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

void func_80060DF8_619F8(omObjData *obj) {
    BoardStatus *status = &D_80101510_102110[obj->work[0]];
    f32 xScale;
    f32 yScale;
    s32 i;

    for (i = 0; i < 12; i++) {
        xScale = ABSF(func_800B83C0_B8FC0(obj->rot.x) * 0.15f) + D_800CCB50_CD750[i];
        yScale = ABSF(func_800B83C0_B8FC0(obj->rot.x) * 0.15f) + D_800CCB50_CD750[i];
        SprScaleSet(status->spriteGroup, i, xScale, yScale);
    }
    obj->rot.x += 10.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

void func_80060F90_61B90(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];
    omObjData *obj;
    s32 i;
    s32 j;

    if (status->unk30 == NULL) {
        obj = omAddObj(-0x8000, 0, 0, -1, func_80060DF8_619F8);
        status->unk30 = obj;
        obj->rot.x = 0.0f;
        obj->work[0] = playerNo;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 12; j++) {
                SprScaleSet(D_80101510_102110[i].spriteGroup, j, D_800CCB50_CD750[j], D_800CCB50_CD750[j]);
            }
        }
    }
}

void func_80061078_61C78(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];
    s32 i;

    if (status->unk30 != NULL) {
        omDelObj(status->unk30);
        status->unk30 = NULL;
        for (i = 0; i < 12; i++) {
            SprScaleSet(status->spriteGroup, i, D_800CCB50_CD750[i], D_800CCB50_CD750[i]);
        }
    }
}

void func_8006110C_61D0C(omObjData *obj) {
    s32 played = 0;

    while (obj->scale.y <= 0.0f) {
        if (obj->trans.x > 0.0f) {
            func_8005DCC8_5E8C8(obj->work[0], 1);
            if (((obj->work[3] != 0) & (played == 0)) && (obj->scale.z >= 3.0f)) {
                func_8007959C_7A19C(0x32B);
                played = 1;
                obj->scale.z -= 3.0f;
            }
            obj->trans.x -= 1.0f;

        } else {
            func_8005DCC8_5E8C8(obj->work[0], -1);
            obj->trans.x += 1.0f;
            if (obj->work[3] != 0) {
                if ((played == 0) && (obj->scale.z >= 3.0f)) {
                    func_8007959C_7A19C(0x33C);
                    played = 1;
                    obj->scale.z -= 3.0f;
                }
                if ((obj->trans.x == 0.0f) || (gPlayers[obj->work[0]].coins == 0)) {
                    func_8007959C_7A19C(0x33D);
                }
            }
        }

        if ((obj->trans.x == 0.0f) || (gPlayers[obj->work[0]].coins == 0)) {
            D_800E1D48_E2948[obj->work[0]] = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
    }

    obj->scale.y -= 1.0f;
    obj->scale.z += 2.0f;
}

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

void func_800614E8_620E8(s32 playerNo) {
    D_80101510_102110[playerNo].unk_05 = 0;
}

s32 func_80061504_62104(void) {
    if (D_80101510_102110->uiVisible & 1) {
        return FALSE;
    } else {
        return TRUE;
    }
}

void func_80061518_62118(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80101510_102110[i].uiVisible |= 1;
    }
    if (D_800CC998_CD598 != -1) {
        SprAttrSet(D_800CC998_CD598, 0, 0x8000);
    }
}

void func_80061584_62184(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80101510_102110[i].uiVisible &= ~1;
    }
    if (D_800CC998_CD598 != -1) {
        SprAttrReset(D_800CC998_CD598, 0, 0x8000);
    }
}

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

void func_8006176C_6236C(void) {
    s32 i;

    while (TRUE) {
        if (D_800FD2A2_FDEA2 == -1 || D_800FD840_FE440 == -1) {
            SprAttrSet(D_800E1E58_E2A58, 0, 0x8000);
            SprAttrSet(D_800E1E58_E2A58, 1, 0x8000);
            for (i = 0; i < 5; i++) {
                SprAttrSet(D_800E1E60_E2A60.strGId[0], i + 1, 0x8000);
            }
            SprAttrSet(D_800E1ED4_E2AD4.strGId[0], 1, 0x8000);
        } else {
            SprAttrReset(D_800E1E58_E2A58, 0, 0x8000);
            SprAttrReset(D_800E1E58_E2A58, 1, 0x8000);
            for (i = 0; i < 5; i++) {
                SprAttrReset(D_800E1E60_E2A60.strGId[0], i + 1, 0x8000);
            }
            SprAttrReset(D_800E1ED4_E2AD4.strGId[0], 1, 0x8000);
            func_8008225C_82E5C(D_800E1E58_E2A58, 0, 1);
            func_800822A8_82EA8(D_800E1E58_E2A58, 0, D_800FD2A2_FDEA2, 0);
            func_8008225C_82E5C(D_800E1E58_E2A58, 1, 1);
            func_800822A8_82EA8(D_800E1E58_E2A58, 1, D_800FD840_FE440, 0);
        }
        HuPrcVSleep();
    }
}

void func_800618F8_624F8(void) {
    s32 value;

    while (TRUE) {
        value = D_800FD8A8_FE4A8.lives;
        if (value < 0) {
            value = 0;
        }
        if (value >= 100) {
            value = 99;
        }
        if (value >= 10) {
            func_8008225C_82E5C(D_800E1D5C_E295C, 0, 1);
            func_800822A8_82EA8(D_800E1D5C_E295C, 0, value / 10, 0);
            SprAttrReset(D_800E1D5C_E295C, 1, 0x8000);
        } else {
            func_8008225C_82E5C(D_800E1D5C_E295C, 0, 1);
            func_800822A8_82EA8(D_800E1D5C_E295C, 0, value % 10, 0);
            SprAttrSet(D_800E1D5C_E295C, 1, 0x8000);
        }
        func_8008225C_82E5C(D_800E1D5C_E295C, 1, 1);
        func_800822A8_82EA8(D_800E1D5C_E295C, 1, value % 10, 0);
        HuPrcVSleep();
    }
}

void func_80061A68_62668(void) {
    s32 value;

    while (TRUE) {
        value = D_800FD8A8_FE4A8.coins;
        if (value < 0) {
            value = 0;
        }
        if (value >= 100) {
            value = 99;
        }
        if (value >= 10) {
            func_8008225C_82E5C(D_800E1DD8_E29D8, 0, 1);
            func_800822A8_82EA8(D_800E1DD8_E29D8, 0, value / 10, 0);
            SprAttrReset(D_800E1DD8_E29D8, 1, 0x8000);
        } else {
            func_8008225C_82E5C(D_800E1DD8_E29D8, 0, 1);
            func_800822A8_82EA8(D_800E1DD8_E29D8, 0, value % 10, 0);
            SprAttrSet(D_800E1DD8_E29D8, 1, 0x8000);
        }
        func_8008225C_82E5C(D_800E1DD8_E29D8, 1, 1);
        func_800822A8_82EA8(D_800E1DD8_E29D8, 1, value % 10, 0);
        HuPrcVSleep();
    }
}

void func_80061BD8_627D8(void) {
    void *data;
    s32 i;

    func_8006A608_6B208(&D_800E1E60_E2A60, "WORLD", 0, -1, -1);
    SprPosSet(D_800E1E60_E2A60.strGId[0], 0, 160, 24);
    for (i = 1; i < 6; i++) {
        SprPrioSet(D_800E1E60_E2A60.strGId[0], i, 10);
    }
    func_8006A608_6B208(&D_800E1ED4_E2AD4, "=", 0, -1, -1);
    SprPosSet(D_800E1ED4_E2AD4.strGId[0], 0, 160, 40);
    SprPrioSet(D_800E1ED4_E2AD4.strGId[0], 1, 10);
    data = DataRead(0x38);
    D_800E1E5A_E2A5A = SprAnimRead(data);
    DataClose(data);
    D_800E1E58_E2A58 = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(D_800E1E58_E2A58, i, D_800E1E5A_E2A5A, 0);
        func_8008225C_82E5C(D_800E1E58_E2A58, i, 1);
        SprPrioSet(D_800E1E58_E2A58, i, 10);
        SprAttrSet(D_800E1E58_E2A58, i, 0x1000);
        if (i == 0) {
            SprPosSet(D_800E1E58_E2A58, i, 144, 40);
        } else {
            SprPosSet(D_800E1E58_E2A58, i, 32, 0);
        }
    }
    D_800E1F48_E2B48 = omAddPrcObj(func_8006176C_6236C, 0, 0, 0);
    omPrcSetStatBit(D_800E1F48_E2B48, 0x80);
}



void func_80061DC4_629C4(void) {
    void *data;
    s32 i;

    D_800E1D58_E2958 = SprCreate(1, 5);
    SprPosSet(D_800E1D58_E2958, 0, 34, 26);
    data = DataRead(D_800CCBC4_CD7C4[D_800FD8A8_FE4A8.character[0]]);
    D_800E1D5A_E295A = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_800E1D58_E2958, 0, D_800E1D5A_E295A, 0);
    func_8008225C_82E5C(D_800E1D58_E2958, 0, 1);
    SprPrioSet(D_800E1D58_E2958, 0, 16);
    SprAttrSet(D_800E1D58_E2958, 0, 0x1000);
    func_8006A608_6B208(&D_800E1D60_E2960, "X", 0, -1, -1);
    SprPosSet(D_800E1D60_E2960.strGId[0], 0, 50, 26);
    SprPrioSet(D_800E1D60_E2960.strGId[0], 1, 10);
    data = DataRead(0x38);
    D_800E1D5E_E295E = SprAnimRead(data);
    DataClose(data);
    D_800E1D5C_E295C = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(D_800E1D5C_E295C, i, D_800E1D5E_E295E, 0);
        func_8008225C_82E5C(D_800E1D5C_E295C, i, 1);
        SprPrioSet(D_800E1D5C_E295C, i, 10);
        SprAttrSet(D_800E1D5C_E295C, i, 0x1000);
        if (i == 0) {
            SprPosSet(D_800E1D5C_E295C, i, 66, 26);
        } else {
            SprPosSet(D_800E1D5C_E295C, i, i * 16, 0);
        }
    }
    D_800E1DD4_E29D4 = omAddPrcObj(func_800618F8_624F8, 0, 0, 0);
    omPrcSetStatBit(D_800E1DD4_E29D4, 0x80);
}

void func_80062008_62C08(void) {
    void *data;
    s32 i;

    data = DataRead(0xA0010);
    D_800E1DDE_E29DE = SprAnimRead(data);
    DataClose(data);
    D_800E1DDC_E29DC = SprCreate(1, 5);
    SprAnimSet(D_800E1DDC_E29DC, 0, D_800E1DDE_E29DE, 0);
    func_8008225C_82E5C(D_800E1DDC_E29DC, 0, 1);
    SprPrioSet(D_800E1DDC_E29DC, 0, 17);
    SprAttrSet(D_800E1DDC_E29DC, 0, 0x1000);
    SprScaleSet(D_800E1DDC_E29DC, 0, 0.5f, 0.5f);
    SprPosSet(D_800E1DDC_E29DC, 0, 240, 26);
    func_8008221C_82E1C(D_800E1DDC_E29DC, 0, 0.0f);
    func_8006A608_6B208(&D_800E1DE0_E29E0, "X", 0, -1, -1);
    SprPosSet(D_800E1DE0_E29E0.strGId[0], 0, 256, 26);
    SprPrioSet(D_800E1DE0_E29E0.strGId[0], 1, 10);
    data = DataRead(0x38);
    D_800E1DDA_E29DA = SprAnimRead(data);
    DataClose(data);
    D_800E1DD8_E29D8 = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(D_800E1DD8_E29D8, i, D_800E1DDA_E29DA, 0);
        func_8008225C_82E5C(D_800E1DD8_E29D8, i, 1);
        SprPrioSet(D_800E1DD8_E29D8, i, 10);
        SprAttrSet(D_800E1DD8_E29D8, i, 0x1000);
        if (i == 0) {
            SprPosSet(D_800E1DD8_E29D8, i, 272, 26);
        } else {
            SprPosSet(D_800E1DD8_E29D8, i, i * 16, 0);
        }
    }
    D_800E1E54_E2A54 = omAddPrcObj(func_80061A68_62668, 0, 0, 0);
    omPrcSetStatBit(D_800E1E54_E2A54, 0x80);
}

void func_80062268_62E68(void) {
    func_80061DC4_629C4();
    func_80062008_62C08();
    func_80061BD8_627D8();
}

void func_80062294_62E94(void) {
    func_8006AE14_6BA14(&D_800E1E60_E2A60);
    func_8006AE14_6BA14(&D_800E1ED4_E2AD4);
    SprAnimKill(D_800E1E5A_E2A5A);
    SprKill(D_800E1E58_E2A58);
    omDelPrcObj(D_800E1F48_E2B48);
}

void func_800622E4_62EE4(void) {
    SprAnimKill(D_800E1D5A_E295A);
    SprKill(D_800E1D58_E2958);
    func_8006AE14_6BA14(&D_800E1D60_E2960);
    SprAnimKill(D_800E1D5E_E295E);
    SprKill(D_800E1D5C_E295C);
    omDelPrcObj(D_800E1DD4_E29D4);
}

void func_80062340_62F40(void) {
    func_8006AE14_6BA14(&D_800E1DE0_E29E0);
    SprAnimKill(D_800E1DDA_E29DA);
    SprKill(D_800E1DD8_E29D8);
    SprAnimKill(D_800E1DDE_E29DE);
    SprKill(D_800E1DDC_E29DC);
    omDelPrcObj(D_800E1E54_E2A54);
}

void func_8006239C_62F9C(void) {
    func_800622E4_62EE4();
    func_80062340_62F40();
    func_80062294_62E94();
}

void func_800623C8_62FC8(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];
    s16 group = status->spriteGroup;
    void *data;

    if (gPlayers[playerNo].item != -1) {
        data = DataRead(D_800CCBDC_CD7DC[gPlayers[playerNo].item]);
    } else {
        data = DataRead(0xA0132);
    }
    status->unk_36[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 2, status->unk_36[0], 0);
    SprPrioSet(group, 2, playerNo * 5 + 0x478D);
    SprAttrSet(group, 2, 0x1000);
    SprRotSet(group, 2, 0.0f);
    if (gPlayers[playerNo].item != -1) {
        SprPosSet(group, 2, 24, 0);
    } else {
        SprPosSet(group, 2, 22, 0);
    }
    SprScaleSet(group, 2, 1.0f, 1.0f);
    func_8008221C_82E1C(group, 2, 0.0f);
    if (playerNo == GwSystem.current_player_index) {
        func_80082488_83088(group, 2, 0x100);
    } else {
        func_80082488_83088(group, 2, 0x80);
    }
}

void func_80062588_63188(s32 playerNo) {
    BoardStatus *status = &D_80101510_102110[playerNo];
    s16 group = status->spriteGroup;
    void *data;

    if (status->unk_36[0] != -1) {
        SprAnimKill(status->unk_36[0]);
        status->unk_36[0] = -1;
    }
    if (gPlayers[playerNo].item != -1) {
        data = DataRead(D_800CCBDC_CD7DC[gPlayers[playerNo].item]);
        status->unk_36[0] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, 2, status->unk_36[0], 0);
    }
}

void func_80062660_63260(s32 playerNo, s32 arg1) {
    BoardStatus *status;
    s32 i;

    status = &D_80101510_102110[playerNo];
    if (status->unk_00 != arg1) {
        status->unk_00 = arg1;
        switch (arg1) {
            case FALSE:
                if (status->unk_36[0] != -1) {
                    SprAnimKill(status->unk_36[0]);
                    status->unk_36[0] = -1;
                    SprAttrSet(status->spriteGroup, 2, 0x8000);
                }
                func_8005F2D8_5FED8(playerNo);
                func_8005F454_60054(playerNo);
                func_8005F6C0_602C0(playerNo);
                func_8005F86C_6046C(playerNo);
                break;

            case TRUE:
                for (i = 0; i < 2; i++) {
                    status->unk_36[i] = -1;
                    SprAttrSet(status->spriteGroup, i + 2, 0x8000);
                    func_8008225C_82E5C(status->spriteGroup, i + 2, 0);
                }
                SprAnimKill(status->unk_3A);
                for (i = 0; i < 5; i++) {
                    SprAttrSet(status->spriteGroup, i + 4, 0x8000);
                    func_8008225C_82E5C(status->spriteGroup, i + 4, 0);
                }
                status->unk_3A = -1;
                SprAttrSet(status->spriteGroup, 0xA, 0x8000);
                func_8008225C_82E5C(status->spriteGroup, 0xA, 0);
                status->unk_3C = -1;
                SprAttrSet(status->spriteGroup, 0xB, 0x8000);
                func_8008225C_82E5C(status->spriteGroup, 0xB, 0);
                status->unk_42 = -1;
                func_800623C8_62FC8(playerNo);
                break;
        }
    }
}

void func_80062824_63424(s32 arg0) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        func_80062660_63260(i, arg0);
    }
}

s8 func_8006286C_6346C(s32 playerNo) {
    return D_80101510_102110[playerNo].unk_00;
}

void func_80062888_63488(s16 arg0, s16 arg1, f32 *arg2, f32 *arg3) {
    HuSprite *sprite = D_800FA1B0_FADB0[arg0]->members[arg1];

    *arg2 = sprite->unk_48;
    *arg3 = sprite->unk_4C;
}

void func_800628C0_634C0(s32 playerNo, f32 xOfs, f32 yOfs) {
    f32 x;
    f32 y;
    s16 group;

    group = D_80101510_102110[playerNo].spriteGroup;
    func_80062888_63488(group, 2, &x, &y);
    x += xOfs;
    y += yOfs;
    SprPosSet(group, 2, x, y);
}

void func_8006296C_6356C(s32 playerNo, f32 *x, f32 *y) {
    func_80062888_63488(D_80101510_102110[playerNo].spriteGroup, 2, x, y);
}

void func_800629AC_635AC(s32 playerNo, s16 x, s16 y) {
    SprPosSet(D_80101510_102110[playerNo].spriteGroup, 2, x, y);
}

void func_800629F0_635F0(s32 playerNo, u16 arg1) {
    func_80082488_83088(D_80101510_102110[playerNo].spriteGroup, 2, arg1);
}

void func_80062A28_63628(s32 playerNo, f32 rot) {
    SprRotSet(D_80101510_102110[playerNo].spriteGroup, 2, rot);
}
