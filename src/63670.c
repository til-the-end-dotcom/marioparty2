#include "common.h"
#include "game/board.h"
#include "game/audio.h"

s16 func_80055900_56500(u8);
void func_8006135C_61F5C(s32, s32, s32);
void func_800537A0_543A0(Vec2f *arg0);
u16 func_800536E4_542E4(Vec2f* arg0);
void func_800517C0_523C0(void);
void func_80051788_52388(void);
void func_800514F0_520F0(void);

extern s16 prevCoinBlockSpaceIndexes[10];
extern u16 D_800FA654_FB254;
extern u16 D_800FC878_FD478;
extern s16 prevStarBlockSpaceIndexes[10];
extern s32 D_800CCC1C_CD81C[];
extern void (*D_800CCC68_CD868)(void);
extern Vec D_800E1FA4_E2BA4;
extern Vec *D_800E1FB0_E2BB0;
extern Object *D_800E2018_E2C18;
extern Object *D_800E201C_E2C1C;
extern Unk3 *D_800CCDD0_CD9D0;
extern Unk3 *D_800CCDD4_CD9D4;
extern Unk3 *D_800CCDD8_CD9D8;
extern Unk3 *D_800CCDDC_CD9DC;
extern s8 D_800CCDE0_CD9E0[];
extern s32 D_800CCC10;
extern s16 D_800E1F82_E2B82;
extern s16 D_800E1F94_E2B94;
extern s16 D_800E1F96_E2B96;
extern s16 D_800E1F98_E2B98;
extern s32 D_800E1F9C_E2B9C;
extern s16 D_800E1FA0_E2BA0;
extern s16 D_800F64B0_F70B0;
extern s16 D_800FA652_FB252;
extern u16 D_801011FC_101DFC;

void func_80062A70_63670(s32 arg0, s16 arg1, s16 arg2) {
    omOvlHisData* temp_v1;
    temp_v1 = &D_800E1F58_E2B58[D_800E1F52_E2B52++];
    
    switch (arg0) {
    case -1:
        arg0 = omovlhis[omovlhisidx].overlayID;
        temp_v1->overlayID = arg0;
        break;
    case -2:
        arg0 = D_800CCC1C_CD81C[GwSystem.current_board_index];
        temp_v1->overlayID = arg0;
        break;
    default:
        temp_v1->overlayID = arg0;
    }
    
    temp_v1->event = arg1;
    temp_v1->stat = arg2;
    if (D_800E1F52_E2B52 >= 5) {
        D_800E1F52_E2B52 = 4;
    }
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80062B14_63714);

void func_80062BE0_637E0(void) {
    omOvlHisData *overlay;

    D_800E1F80_E2B80 = 1;
    if (D_800E1F52_E2B52 != 0) {
        D_800E1F52_E2B52--;
        overlay = &D_800E1F58_E2B58[D_800E1F52_E2B52];
        omOvlCallEx(overlay->overlayID, overlay->event, overlay->stat);
        return;
    }
    if (D_800E1F50_E2B50 != 0) {
        D_800E1F80_E2B80 = 0;
        omOvlCallEx(D_800CCC1C_CD81C[GwSystem.current_board_index], 2, 0x192);
        return;
    }
    _ClearFlag(0xD);
    if (D_800E1F82_E2B82 != 0) {
        _SetFlag(0x12);
    } else {
        _ClearFlag(0x12);
    }
    omOvlReturnEx(1);
}

void func_80062CC0_638C0(void) {
    D_800E1F50_E2B50 = 0;
}

s16 func_80062CCC_638CC(void) {
    return D_800E1F80_E2B80;
}

void func_80062CD8_638D8(s16 arg0) {
    s16 temp_v0 = D_800E1F52_E2B52;

    D_800E1F58_E2B58[D_800E1F52_E2B52].event = arg0;
    D_800E1F52_E2B52 = temp_v0 + 1;
    if (D_800E1F52_E2B52 >= ARRAY_COUNT(D_800E1F58_E2B58)) {
        D_800E1F52_E2B52 = ARRAY_COUNT(D_800E1F58_E2B58) - 1;
    }
    func_80062A70_63670(-2, 3, 0x192);
    omOvlReturnEx(1);
}

s32 func_80062D44_63944(void) {
    return D_800E1F8C_E2B8C;
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80062D50_63950);

INCLUDE_ASM("asm/nonmatchings/63670", func_80062E10_63A10);

INCLUDE_ASM("asm/nonmatchings/63670", func_80063178_63D78);

void func_800632E4_63EE4(void (*arg0)(void)) {
    D_800CCC68_CD868 = arg0;
}

void func_800632F0_63EF0(s32 arg0) {
    D_800E1F88_E2B88 = arg0;
}

s16 func_800632FC_63EFC(void) {
    return D_800E1F88_E2B88;
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80063308_63F08);

void func_800636F8_642F8(s32 arg0) {
    D_800E1FA2_E2BA2 = arg0;
}

s16 func_80063704_64304(void) {
    return D_800E1FA2_E2BA2;
}

void func_80063710_64310(Vec *arg0) {
    D_800E1FA4_E2BA4 = *arg0;
}

void func_80063734_64334(Vec *arg0) {
    D_800E1FB0_E2BB0 = arg0;
}

void func_80063740_64340(void) {
    Vec2f sp10;

    while (1) {
        switch (D_800E1FA2_E2BA2) {
            case 1:
                func_80053620_54220(&gPlayers[GwSystem.current_player_index].player_obj->coords);
                break;
            case 2:
                func_80053620_54220(&D_800E1FA4_E2BA4);
                break;
            case 4:
                func_80053620_54220(D_800E1FB0_E2BB0);
                break;
            case 3:
                func_800537A0_543A0(&sp10);
                func_800536E4_542E4(&sp10);
                break;
        }
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80063844_64444);

INCLUDE_ASM("asm/nonmatchings/63670", func_800638C8_644C8);


void func_80063950_64550(void) {
    s16 minigameOverlayID;

    do {
        HuPrcVSleep();
    } while (func_8008F618_90218() != 0);
    while (1) {
        HuPrcVSleep();
        if (D_801011FC_101DFC == 0) {
            if (D_800E1F94_E2B94 < 0) {
                continue;
            }
        }
        D_800CCC10 = 0;
    
        while (func_8008F618_90218() != 0) {
            HuPrcVSleep();
        }
        
        if (D_800E1F98_E2B98 != 0) {
            func_800794A8_7A0A8(0x5A);
            if (D_800F64B0_F70B0 != -1) {
                func_800114E8_120E8(D_800F64B0_F70B0, 0x5A);
                D_800F64B0_F70B0 = -1;
                func_80079464_7A064();
            }
            if (D_800FA652_FB252 != 0) {
                func_80079464_7A064();
                D_800FA652_FB252 = 0;
            }
        }
        D_800CCC10 = 0x64;
        InitFadeOut(D_800E1F96_E2B96, 0x10);
        HuPrcSleep(17);
        D_800CCC10 = 0x65;
        func_80063178_63D78();
        D_800CCC10 = 0x66;
        
        if (D_800E1F94_E2B94 & 0x20) {
            D_800E1F82_E2B82 = 1;
            if ((GwSystem.current_board_index == 5) && (_CheckFlag(0xB) == 0)) {
                func_80062A70_63670(0x61, 0, 0x192);
            }
            func_80062A70_63670(0x52, 0, 0x192);
            func_80062CC0_638C0();
        }
        
        if (D_800E1F94_E2B94 & 1) {
            if (func_800638C8_644C8() != 0) {
                func_80062A70_63670(0x40, 0, 0x192);
            }
            func_80063844_64444();
        }
        
        D_800CCC10 = 0x67;
        
        if (D_800E1F94_E2B94 & 2) {
            minigameOverlayID = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
            func_80062A70_63670(minigameOverlayID, 0, 0x94);
        }
        
        D_800CCC10 = 0x68;
        
        if (D_800E1F94_E2B94 & 8) {
            func_80062A70_63670(D_800E1F9C_E2B9C, D_800E1FA0_E2BA0, 0x192);
        }
        
        D_800CCC10 = 0x69;
        _ClearFlag(0x45);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

void func_80063BBC_647BC(s16 arg0) {
    switch (--arg0) {
        case 3:
            func_8007959C_7A19C(0x334);
            break;
        case 0:
            func_8007959C_7A19C(0x316);
            break;
        case 1:
            func_8007959C_7A19C(0x317);
            break;
        case 11:
            func_8007959C_7A19C(0x344);
            break;
        case 4:
        case 5:
            func_8007959C_7A19C(0x371);
            break;
        case 8:
            func_8007959C_7A19C(0x372);
            break;
        case 6:
            func_8007959C_7A19C(0x373);
            break;
        case 13:
            func_8007959C_7A19C(0x341);
            break;
    }
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80063C40_64840);

INCLUDE_ASM("asm/nonmatchings/63670", func_80063F88_64B88);

INCLUDE_ASM("asm/nonmatchings/63670", func_80064134_64D34);

void func_80064184_64D84(omObjData *arg0) {
    D_800E2018_E2C18->coords.y = func_800B83C0_B8FC0(arg0->rot.x) * 3.0f;
    D_800E201C_E2C1C->coords.y = func_800B83C0_B8FC0(arg0->rot.x) * 3.0f;
    arg0->rot.x += 10.0f;
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80064200_64E00);

INCLUDE_ASM("asm/nonmatchings/63670", func_800645C8_651C8);

void func_80064C98_65898(void) {
    s32 var_a0;
    s32 var_s2;
    s32 i;

    var_s2 = -1;
    var_a0 = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (var_a0 < gPlayers[i].coins_mg_bonus) {
            var_s2 = i;
            var_a0 = gPlayers[i].coins_mg_bonus;
        }
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].coins_mg_bonus != 0) {
            func_8004CA14_4D614(i, gPlayers[i].coins_mg_bonus);
            if (var_s2 == i) {
                func_8006135C_61F5C(i, gPlayers[i].coins_mg_bonus, 1);
            } else {
                func_8006135C_61F5C(i, gPlayers[i].coins_mg_bonus, 0);    
            }            
        }
    }
    HuPrcSleep(30);
}

void func_80064DA8_659A8(void) {
    s32 i;

    if (_CheckFlag(0xD) == 0 && _CheckFlag(0x4E) != 0) {
        while (coinBlockSpaceIndex == -1 || coinBlockSpaceIndex == starBlockSpaceIndex) {
            coinBlockSpaceIndex = func_80055900_56500(D_800FC878_FD478);
            D_800FC878_FD478 += 1;
            for (i = 0; i < ARRAY_COUNT(prevCoinBlockSpaceIndexes); i++) {
                if (coinBlockSpaceIndex == prevCoinBlockSpaceIndexes[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(prevCoinBlockSpaceIndexes)) {
                coinBlockSpaceIndex = -1;
            }
        }
        while (starBlockSpaceIndex == -1 || coinBlockSpaceIndex == starBlockSpaceIndex) {
            starBlockSpaceIndex = func_80055900_56500(D_800FA654_FB254);
            D_800FA654_FB254 += 1;
            for (i = 0; i < ARRAY_COUNT(prevStarBlockSpaceIndexes); i++) {
                if (starBlockSpaceIndex == prevStarBlockSpaceIndexes[i]) {
                    break;
                }
            }
            if (i != ARRAY_COUNT(prevStarBlockSpaceIndexes)) {
                starBlockSpaceIndex = -1;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/63670", func_80064F1C_65B1C);

void func_80064FF8_65BF8(void) {
    if (D_800CCDD0_CD9D0 != NULL) {
        func_8004CD70_4D970(D_800CCDD0_CD9D0);
        D_800CCDD0_CD9D0 = NULL;
    }
    if (D_800CCDD4_CD9D4 != NULL) {
        func_8004CD70_4D970(D_800CCDD4_CD9D4);
        D_800CCDD4_CD9D4 = NULL;
    }
    if (D_800CCDD8_CD9D8 != NULL) {
        func_8004CD70_4D970(D_800CCDD8_CD9D8);
        D_800CCDD8_CD9D8 = NULL;
    }
    if (D_800CCDDC_CD9DC != NULL) {
        func_8004CD70_4D970(D_800CCDDC_CD9DC);
        D_800CCDDC_CD9DC = NULL;
    }
}

void func_8006508C_65C8C(void) {
    D_800E1F8C_E2B8C = 0xA;
    D_800E1F96_E2B96 = 11;
    func_80064FF8_65BF8();
}

INCLUDE_ASM("asm/nonmatchings/63670", func_800650BC_65CBC);

INCLUDE_ASM("asm/nonmatchings/63670", func_800650F0_65CF0);

INCLUDE_ASM("asm/nonmatchings/63670", func_8006692C_6752C);

INCLUDE_ASM("asm/nonmatchings/63670", func_80066994_67594);

INCLUDE_ASM("asm/nonmatchings/63670", func_80066C34_67834);

void func_80066F6C_67B6C(OvlEntrypoint *arg0, s16 arg1) {
    OvlEntrypoint *entry = arg0;

    for (; entry->index >= 0; entry++) {
        if (entry->index == arg1) {
            entry->fn();
        }
    }
}

void func_80066FD8_67BD8(s16 arg0) {
    D_800E1F50_E2B50 = 1;
    D_800E1F94_E2B94 = 0x40;
    D_800E1F96_E2B96 = arg0;
    D_800E1F98_E2B98 = 0;
}

void func_80067004_67C04(s32 arg0) {
    D_800CCC64_CD864 = arg0;
}

void func_80067010_67C10(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800E1F9C_E2B9C = arg0;
    D_800E1FA0_E2BA0 = arg1;
    D_800E1F94_E2B94 = 8;
    D_800E1F96_E2B96 = arg2;
    D_800E1F98_E2B98 = arg3;
}

void func_80067040_67C40(s32 arg0, s16 arg1, s16 arg2) {
    func_80067010_67C10(arg0, arg1, arg2, 0);
}

void func_8006706C_67C6C(s32 arg0) {
    D_801011FC_101DFC = 1;
}

void func_8006707C_67C7C(s16 arg0, s16 arg1) {
    D_800E1F94_E2B94 = 0x10;
    D_800E1F96_E2B96 = arg0;
    D_800E1F98_E2B98 = arg1;
    func_80062CC0_638C0();
}

s16 func_800670B0_67CB0(void) {
    return D_800E1F94_E2B94;
}

void func_800670BC_67CBC(Vec *arg0) {
    f32 temp_f20;
    f32 temp_f22;

    func_800517C0_523C0();
    func_80051788_52388();
    temp_f22 = func_8005398C_5458C();
    func_80053980_54580(-1.0f);
    temp_f20 = func_80053614_54214();
    func_80053608_54208(1.0f);
    func_800514F0_520F0();

    if (arg0 == NULL) {
        arg0 = &BoardPlayerGet(CUR_PLAYER)->player_obj->coords;
    }

    func_80053620_54220(arg0);
    HuPrcVSleep();
    func_80053608_54208(temp_f20);
    func_80053980_54580(temp_f22);
}

void func_80067170_67D70(s16 playerIndex, s16 vibrationStrength) {
    if (playerIndex == CUR_PLAYER) {
        playerIndex = GetCurrentPlayerIndex();
    }
    if (playerIndex != 4) {
        switch (vibrationStrength) {
            case 0:
                func_80079D10_7A910(playerIndex, 5, 0, 5);
                break;
            case 1:
                func_80079D10_7A910(playerIndex, 2, 3, 10);
                break;
            case 2:
                func_80079D10_7A910(playerIndex, 10, 0, 10);
                break;
            case 3:
                func_80079D10_7A910(playerIndex, 2, 2, 20);
                break;
            case 4:
                func_80079D10_7A910(playerIndex, 20, 0, 20);
                break;
            case 5:
                func_80079D10_7A910(playerIndex, 30, 0, 30);
                break;
        }
    }
}

void func_8006727C_67E7C(void) {
    UnkVibrateProcess* temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;
    while (1) {
        func_80067170_67D70(temp_s0->playerNo, temp_s0->vibrateStrength);
        HuPrcSleep(temp_s0->sleepTime);        
    }
}

UnkVibrateProcess* func_800672BC_67EBC(s16 playerNo, s16 vibrateStrength, s32 sleepTime) {
    Process* temp_v0_2;
    s16 temp_s1;
    UnkVibrateProcess* temp_v0;
    s8 temp;

    temp_s1 = D_800CCDE0_CD9E0[vibrateStrength] + sleepTime;
    temp_v0 = HuMemMemoryAllocTemp(sizeof(UnkVibrateProcess));
    if (temp_v0 != NULL) {
        temp_v0->playerNo = playerNo;
        temp_v0->vibrateStrength = vibrateStrength;
        temp_v0->sleepTime = (temp_s1 - 1);
        temp_v0_2 = omAddPrcObj(func_8006727C_67E7C, 0x1005, 0, 0);
        temp_v0->proc = temp_v0_2;
        temp_v0_2->user_data = temp_v0;
    }
    return temp_v0;
}

void func_8006735C_67F5C(UnkVibrateProcess* arg0) {
    if (arg0 != NULL) {
        omDelPrcObj(arg0->proc);
        HuMemMemoryFreeTemp(arg0);
    }
}
