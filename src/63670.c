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
s16 func_800797DC_7A3DC(s16 arg0, s16 player);
void func_80053A8C_5468C(void);
s32 func_8005485C_5545C(s32 arg0, s32 arg1);
void func_80041AA0_426A0(s32 arg0);
void func_800508B4_514B4(void);
void func_8005E1A0_5EDA0(s16 arg0);
void func_8005E154_5ED54(s16 playerNo);
void func_8004A98C_4B58C(void);
void func_8004C248_4CE48(void);
void func_8004EA50_4F650(void);
void func_80061518_62118(void);
void func_8005ECB8_5F8B8(void);
void func_80046238_46E38(void);
void func_80056530_57130(void);
void func_8005E310_5EF10(void);
Process *func_80056D80_57980(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime);
void func_80067040_67C40(s32 arg0, s16 arg1, s16 arg2);
void func_80049498_4A098(s32 arg0);
void func_8005DA20_5E620(s32 arg0);
void func_8004DE7C_4EA7C(s32 playerNo);
void func_8004E10C_4ED0C(s32 playerNo);
void func_80042B38_43738(s32 playerPadNo);
s32 func_80044DA4_459A4(void);
void func_800494FC_4A0FC(s32 playerNo);
void func_8005660C_5720C(s16 playerNo, s16 spaceIdx);
void func_8005E374_5EF74(void);
void func_80052E68_53A68(f32 zoom);
void func_800650F0_65CF0(void); // CHECK
void func_800498CC_4A4CC(void);
void func_80060034_60C34(u32 playerNo, s32 spaceType);
void func_80054228_54E28(void);
void func_8005FE10_60A10(void);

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
extern s32 D_800CCC18_CD818;
extern u8 D_01164160[]; //?
extern Vec D_800E1FE8_E2BE8[4];
extern f32 D_800CCCD4_CD8D4[][2];
extern f32 D_800CCCB4_CD8B4[][2];
extern f32 D_800CCCEC_CD8EC[][2];
extern f32 D_800CCC8C_CD88C[][2];
extern f32 D_800CCC6C_CD86C[][2];
extern f32 D_800CCCA4_CD8A4[][2];
extern f32 D_800CCD04_CD904[][2];
extern f32 D_800CCD2C_CD92C[][2];
extern u8 D_800F8C56_F9856;
extern s16 D_800F9048_F9C48;
extern f32 D_800E1F84_E2B84;

extern s32 D_800CCC40_CD840[];
extern s8 D_800CCC14_CD814;
extern s8 D_800CCC15_CD815;
extern u8 D_800CCD54_CD954[];
extern s32 D_800CCD5C_CD95C[];
extern s16 D_800E1FE4_E2BE4;
extern s16 D_800E1FE6_E2BE6;
extern s16 D_800F8518_F9118;
extern s16 D_800F8F58_F9B58;
extern s16 D_800F9560_FA160;
extern s16 D_800FA60A_FB20A;
extern s16 D_800FCE80_FDA80;
extern s16 D_800FD2A0_FDEA0;
extern s16 D_800FD2B4_FDEB4;
extern s16 D_800FD898_FE498;
extern s16 D_800FDBD8_FE7D8;
extern s16 D_800FDEAC_FEAAC;
extern s16 D_800FFDF0_1009F0;
extern s16 D_800FFDF8_1009F8;
extern s32 D_80100028_100C28;
extern s16 D_801026D6_1032D6;
extern s16 D_801027D8_1033D8;
extern s16 D_801027F8_1033F8;
void func_80056A3C_5763C(s16);
void func_80063308_63F08(void);
s32 func_8004E94C_4F54C(void);
void func_80047B78_48778(void);
void func_8005FF9C_60B9C(void);
void func_8004EA90_4F690(void);
void func_8004C394_4CF94(void);
void func_8004A9EC_4B5EC(void);
void func_800508C8_514C8(void);
void func_8005E2FC_5EEFC(void);
void func_8004340C_4400C(void);
void func_80041AE4_426E4(void);
void func_80054AE8_556E8(void);
void func_8005429C_54E9C(void);
void func_80050AE0_516E0(void);
void func_80050AD4_516D4(void);
void func_80053DEC_549EC(void);
void func_80053DD0_549D0(void);
void func_80064FF8_65BF8(void);
void func_8004A908_4B508(void);
void func_8005DF18_5EB18(s16);
void func_80055F60_56B60(s16 arg0, s32 arg1, s32 arg2);

extern u16 D_800CCD74_CD974[];
extern u8 D_800CCD7C_CD97C[][3];
extern u16 D_800CCDB8_CD9B8[];
extern u8 *D_800CCDC0_CD9C0[];
extern s16 D_800F9208_F9E08;
void func_80056068_56C68(s16, s32, s32);
void func_80056168_56D68(void);
void func_800563FC_56FFC(s16, s32, char *, char *, char *, char *, char *, s32);
void func_800564B4_570B4(void);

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

void func_80062B14_63714(void) {
    D_800E1F50_E2B50 = 1;
    D_800E1F52_E2B52 = 0;
    if (_CheckFlag(0x41) == 0) {
        switch (GwSystem.current_board_index) {
            case 6:
            case 8:
                break;
            default:
                func_80062A70_63670(-2, 4, 0x192);
                break;
        }
        if (D_800CCC40_CD840[GwSystem.current_board_index] != 0) {
            func_80062A70_63670(D_800CCC40_CD840[GwSystem.current_board_index], 0, 0x192);
        }
        func_80062A70_63670(-2, 1, 0x192);
    }
    GwSystem.unk_00 = 2;
    func_80063308_63F08();
    func_80056A3C_5763C(GwSystem.unk_26);
    _ClearFlag(0x12);
    D_800E1F82_E2B82 = 0;
}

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

void func_80062D50_63950(void) {
    s32 *playerNo = HuPrcCurrentGet()->user_data;

    while (1) {
        if (func_8005DCA0_5E8A0(*playerNo) == 0 &&
            (GwSystem.current_player_index != *playerNo || D_800CCC18_CD818 == 0) &&
            (D_800F6098_F6C98[gPlayers[*playerNo].port] & 0x20)) {
            func_800797DC_7A3DC(0x4B6, *playerNo);
        }
        HuPrcVSleep();
    }
}

void func_80062E10_63A10(s32 bgNo, s16 mapNo, s32 arg2, s32 unused) {
    GW_SYSTEM *system;
    Process *process;
    UnkOvl81_1 *work;
    s16 playerNo;
    s32 i;

    func_80053A8C_5468C();
    func_80050A30_51630(D_01164160);
    if (bgNo >= 0) {
        func_80050E00_51A00(bgNo);
    }
    func_80054228_54E28();
    if (mapNo >= 0) {
        func_8005485C_5545C(10, mapNo);
    }
    func_80041AA0_426A0(arg2);
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800508B4_514B4();

    if (GwSystem.current_player_index == 4) {
        func_8005E1A0_5EDA0(0);
        func_8005E1A0_5EDA0(1);
        func_8005E1A0_5EDA0(2);
        func_8005E1A0_5EDA0(3);
        func_8005070C_5130C();
    } else {
        func_8005E154_5ED54(0);
        func_8005E154_5ED54(1);
        func_8005E154_5ED54(2);
        func_8005E154_5ED54(3);
    }

    func_80043DAC_449AC(BoardPlayerGet(0)->player_obj);
    func_80043DAC_449AC(BoardPlayerGet(1)->player_obj);
    func_80043DAC_449AC(BoardPlayerGet(2)->player_obj);
    func_80043DAC_449AC(BoardPlayerGet(3)->player_obj);
    BoardPlayerGet(0)->player_obj->flags |= 2;
    BoardPlayerGet(1)->player_obj->flags |= 2;
    BoardPlayerGet(2)->player_obj->flags |= 2;
    BoardPlayerGet(3)->player_obj->flags |= 2;

    system = &GwSystem;
    playerNo = system->current_player_index;
    if (playerNo >= 0 && playerNo < 4 && gPlayers[playerNo].turn_status != 0) {
        func_8005070C_5130C();
        func_800442DC_44EDC(gPlayers[system->current_player_index].player_obj);
    }

    func_8002D4A0_2E0A0(BoardPlayerGet(0)->player_obj->omObj1->model[0]);
    func_8002D4A0_2E0A0(BoardPlayerGet(1)->player_obj->omObj1->model[0]);
    func_8002D4A0_2E0A0(BoardPlayerGet(2)->player_obj->omObj1->model[0]);
    func_8002D4A0_2E0A0(BoardPlayerGet(3)->player_obj->omObj1->model[0]);
    func_8005E570_5F170();
    func_8004A98C_4B58C();
    func_8004C248_4CE48();
    func_8004EA50_4F650();
    func_8005FE10_60A10();
    if (GwSystem.current_board_index == 5) {
        func_80061518_62118();
        func_8005ECB8_5F8B8();
    }
    func_80046238_46E38();
    func_80088640_89240();
    func_80056530_57130();
    D_800E1F94_E2B94 = -1;
    D_800E1F96_E2B96 = 0;
    D_800E1F98_E2B98 = 0;
    func_8005E310_5EF10();
    D_800CCC68_CD868 = NULL;

    for (i = 0; i < 4; i++) {
        process = omAddPrcObj(func_80062D50_63950, 0, 0, 0x40);
        work = HuMemMemoryAlloc(process->heap, sizeof(UnkOvl81_1));
        process->user_data = work;
        work->unk_00 = i;
        omPrcSetStatBit(process, 0xA0);
    }
}

void func_80063178_63D78(void) {
    D_800CCC10 = 1;
    func_80047B78_48778();
    D_800CCC10 = 2;
    func_8005FF9C_60B9C();
    D_800CCC10 = 3;
    func_8004EA90_4F690();
    D_800CCC10 = 4;
    func_8004C394_4CF94();
    D_800CCC10 = 5;
    func_8004A9EC_4B5EC();
    D_800CCC10 = 6;
    func_8005E584_5F184();
    D_800CCC10 = 7;
    func_8008CE5C_8DA5C();
    D_800CCC10 = 8;
    func_800508C8_514C8();
    D_800CCC10 = 9;
    func_8005E2FC_5EEFC();
    D_800CCC10 = 10;
    func_8004340C_4400C();
    D_800CCC10 = 11;
    func_80041AE4_426E4();
    D_800CCC10 = 12;
    func_80054AE8_556E8();
    D_800CCC10 = 13;
    func_8005429C_54E9C();
    D_800CCC10 = 14;
    func_80050E1C_51A1C();
    D_800CCC10 = 15;
    func_80050AE0_516E0();
    D_800CCC10 = 16;
    func_80050AD4_516D4();
    D_800CCC10 = 17;
    func_80053DEC_549EC();
    D_800CCC10 = 18;
    func_80053DD0_549D0();
    D_800CCC10 = 19;
    if (D_800CCC68_CD868 != NULL) {
        D_800CCC68_CD868();
    }
    func_80064FF8_65BF8();
    D_800CCC10 = 20;
}

void func_800632E4_63EE4(void (*arg0)(void)) {
    D_800CCC68_CD868 = arg0;
}

void func_800632F0_63EF0(s32 arg0) {
    D_800E1F88_E2B88 = arg0;
}

s16 func_800632FC_63EFC(void) {
    return D_800E1F88_E2B88;
}

void func_80063308_63F08(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    D_801027D8_1033D8 = 0;
    D_800FD898_FE498 = 0;
    D_800FA60A_FB20A = 0;
    D_801026D6_1032D6 = 0;
    D_800FD2A0_FDEA0 = 0;
    D_800FCE80_FDA80 = 0;
    D_800F8518_F9118 = 0;
    D_800F8F58_F9B58 = 0;
    D_801027F8_1033F8 = 0;
    D_800FDBD8_FE7D8 = 0;
    D_800FFDF8_1009F8 = 0;
    D_800FD2B4_FDEB4 = 0;
    D_800F9560_FA160 = 0;
    D_800E1F8C_E2B8C = 0;
    D_80100028_100C28 = 0;
    D_800FA654_FB254 = 0;
    D_800FC878_FD478 = 0;
    starBlockSpaceIndex = -1;
    coinBlockSpaceIndex = -1;
    D_800FFDF0_1009F0 = 0;
    D_800FDEAC_FEAAC = 0;
    for (i = 0; i < 10; i++) {
        prevCoinBlockSpaceIndexes[i] = prevStarBlockSpaceIndexes[i] = -1;
    }
    D_800E1FE6_E2BE6 = 0;
    D_800E1FE4_E2BE4 = 0;
    D_800E1F84_E2B84 = 1.0f;
    func_8004A908_4B508();
    D_800CCC64_CD864 = -1;
    D_800F64B0_F70B0 = -1;
    D_800FA652_FB252 = 0;
    D_800CCC18_CD818 = 1;
    func_8005DF18_5EB18(0);
    func_8005DF18_5EB18(1);
    func_8005DF18_5EB18(2);
    func_8005DF18_5EB18(3);
    if (_CheckFlag(0x41) != 0) {
        D_800CCC14_CD814 = system->unk_25;
        D_800CCC15_CD815 = system->unk_26;
        return;
    }
    system->unk_0A = 0;
    system->current_turn = 1;
    system->current_player_index = 0;
    system->chosenMinigameIndex = 0;
    system->unk_1C = -1;
    if (_CheckFlag(0xD) == 0) {
        switch (system->current_game_length) {
            case 0:
                system->total_turns = 20;
                break;
            case 1:
                system->total_turns = 35;
                break;
            case 2:
                system->total_turns = 50;
                break;
        }
    } else {
        switch (system->current_game_length) {
            case 0:
                system->total_turns = 10;
                break;
            case 1:
                system->total_turns = 20;
                break;
            case 2:
                system->total_turns = 30;
                break;
        }
    }
    system->unk_24[0] = 2;
    if (D_800CCC14_CD814 == -1) {
        system->unk_25 = 0;
    } else {
        system->unk_25 = D_800CCC14_CD814;
    }
    if (D_800CCC15_CD815 == -1) {
        system->unk_26 = 1;
    } else {
        system->unk_26 = D_800CCC15_CD815;
    }
    for (i = 0; i < 5; i++) {
        GW_PLAYER *player = BoardPlayerGet(i);

        player->stars = 0;
        player->unk_18 = 0;
        player->coins_total = 0;
        player->coins_max = 0;
        player->happening_spaces_landed_on = 0;
        player->red_spaces_landed_on = 0;
        player->blue_spaces_landed_on = 0;
        player->chance_spaces_landed_on = 0;
        player->bowser_spaces_landed_on = 0;
        player->battle_spaces_landed_on = 0;
        player->item_spaces_landed_on = 0;
        player->bank_spaces_landed_on = 0;
        player->item = -1;
        player->turn_status = 0;
    }
    for (i = 0; i < 32; i++) {
        D_800F8CE4_F98E4.data[i] = 0;
    }
    _ClearFlag(0x46);
    _ClearFlag(0x47);
    _ClearFlag(0x48);
    _ClearFlag(0x49);
    _ClearFlag(0x4A);
    _ClearFlag(0x4B);
    _ClearFlag(0x4C);
    _ClearFlag(0x50);
    _ClearFlag(0x51);
    _ClearFlag(0x52);
    _ClearFlag(0x53);
    _ClearFlag(0x54);
    _ClearFlag(0x55);
    _ClearFlag(0x56);
    _ClearFlag(0x57);
    _ClearFlag(0x58);
    _ClearFlag(0x59);
    _ClearFlag(0x5A);
    _ClearFlag(0x5B);
    _ClearFlag(0x5C);
    _ClearFlag(0x5D);
    _ClearFlag(0x5E);
    _ClearFlag(0x42);
    _ClearFlag(0x43);
    _ClearFlag(0x44);
    _ClearFlag(0x4D);
    _ClearFlag(0x41);
}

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

void func_80063844_64444(void) {
    GW_SYSTEM *system = &GwSystem;

    system->current_player_index++;
    if (system->current_player_index >= 4 && func_8004E94C_4F54C() == 0) {
        system->current_player_index = 0;
        system->current_turn++;
        if (system->current_turn >= 99) {
            system->current_turn = 99;
        }
    }
}

s32 func_800638C8_644C8(void) {
    GW_SYSTEM *system = &GwSystem;

    if (_CheckFlag(0xD) != 0) {
        return 0;
    }
    if ((system->current_player_index == 3 && func_8004E94C_4F54C() == 0) || system->current_player_index < 0 || system->current_player_index >= 4) {
        if (system->total_turns >= 0) {
            if (system->current_turn == system->total_turns - 5) {
                return 1;
            }
        }
    }
    return 0;
}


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

void func_80063C40_64840(s32 playerNo, s32 arg1) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    GW_PLAYER *playerCur;
    GW_PLAYER *other;
    SpaceData *space;
    s32 sharing;
    s32 order;
    s32 sameAsCurrent;
    s32 i;

    player = BoardPlayerGet(playerNo);
    space = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));
    if (system->current_player_index == playerNo) {
        func_800B3170_B3D70(&player->player_obj->coords, &space->coords);
        return;
    }

    playerCur = BoardPlayerGet(system->current_player_index);
    order = 0;
    sameAsCurrent = FALSE;
    if (player->cur_chain_index == playerCur->cur_chain_index && player->cur_space_index == playerCur->cur_space_index) {
        sameAsCurrent = TRUE;
    }

    sharing = 0;
    for (i = 0; i < 4; i++) {
        if (playerNo != i && i != system->current_player_index) {
            other = BoardPlayerGet(i);
            if (player->cur_chain_index == other->cur_chain_index && player->cur_space_index == other->cur_space_index) {
                sharing += 1;
                order += i < playerNo;
            }
        }
    }

    if (sameAsCurrent == TRUE) {
        if (sharing == 2) {
            func_800B3160_B3D60(&D_800E1FE8_E2BE8[playerNo], space->coords.x + D_800CCCD4_CD8D4[order][0], space->coords.y, space->coords.z + D_800CCCD4_CD8D4[order][1]);
        } else if (sharing == 3) {
            func_800B3160_B3D60(&D_800E1FE8_E2BE8[playerNo], space->coords.x + D_800CCCB4_CD8B4[order][0], space->coords.y, space->coords.z + D_800CCCB4_CD8B4[order][1]);
        } else {
            func_800B3160_B3D60(&D_800E1FE8_E2BE8[playerNo], space->coords.x + D_800CCCEC_CD8EC[order][0], space->coords.y, space->coords.z + D_800CCCEC_CD8EC[order][1]);
        }
    } else {
        if (sharing == 0) {
            func_800B3170_B3D70(&D_800E1FE8_E2BE8[playerNo], &space->coords);
        } else if (sharing == 2) {
            func_800B3160_B3D60(&D_800E1FE8_E2BE8[playerNo], space->coords.x + D_800CCC8C_CD88C[order][0], space->coords.y, space->coords.z + D_800CCC8C_CD88C[order][1]);
        } else if (sharing == 3) {
            func_800B3160_B3D60(&D_800E1FE8_E2BE8[playerNo], space->coords.x + D_800CCC6C_CD86C[order][0], space->coords.y, space->coords.z + D_800CCC6C_CD86C[order][1]);
        } else {
            func_800B3160_B3D60(&D_800E1FE8_E2BE8[playerNo], space->coords.x + D_800CCCA4_CD8A4[order][0], space->coords.y, space->coords.z + D_800CCCA4_CD8A4[order][1]);
        }
    }

    if (arg1 < 2) {
        func_800B3170_B3D70(&player->player_obj->coords, &D_800E1FE8_E2BE8[playerNo]);
        return;
    }
    func_80056D80_57980(&player->player_obj->coords, &D_800E1FE8_E2BE8[playerNo], &player->player_obj->coords, arg1);
}

s32 func_80063F88_64B88(s32 playerNo) {
    Vec dir;
    GW_PLAYER *curPlayer;
    GW_PLAYER *player;
    SpaceData *space;
    f32 angle;
    s32 onNext;
    s32 onSame;
    s32 i;

    curPlayer = BoardPlayerGet(playerNo);
    onNext = 0;
    onSame = 0;

    for (i = 0; i < 4; i++) {
        if (i == playerNo) {
            continue;
        }
        player = BoardPlayerGet(i);
        onSame += curPlayer->cur_chain_index == player->cur_chain_index && curPlayer->cur_space_index == player->cur_space_index;
        onNext += curPlayer->next_chain_index == player->cur_chain_index && curPlayer->next_space_index == player->cur_space_index;
    }

    space = GetSpaceData(func_80054BB0_557B0(curPlayer->cur_chain_index, curPlayer->cur_space_index));
    func_800B3200_B3E00(&dir, &GetSpaceData(func_80054BB0_557B0(curPlayer->next_chain_index, curPlayer->next_space_index))->coords, &space->coords);
    angle = func_80042BE0_437E0(&dir);
    if (onSame != 0) {
        if (D_800CCD04_CD904[onSame][0] < angle && angle <= D_800CCD04_CD904[onSame][1]) {
            return 1;
        }
    }
    if (onNext != 0) {
        if (D_800CCD2C_CD92C[onNext][0] < 0.0f) {
            angle -= 360.0f;
        }
        if (D_800CCD2C_CD92C[onNext][0] < angle && angle <= D_800CCD2C_CD92C[onNext][1]) {
            return 1;
        }
    }
    return 0;
}

void func_80064134_64D34(void) {
    HuPrcSleep(30);
    if (D_800F64B0_F70B0 == -1) {
        func_800116B4_122B4(D_800FA188_FAD88, 60);
        D_800FA652_FB252 = 0;
    }
    omDelPrcObj(NULL);
}

void func_80064184_64D84(omObjData *arg0) {
    D_800E2018_E2C18->coords.y = func_800B83C0_B8FC0(arg0->rot.x) * 3.0f;
    D_800E201C_E2C1C->coords.y = func_800B83C0_B8FC0(arg0->rot.x) * 3.0f;
    arg0->rot.x += 10.0f;
}

s32 func_80064200_64E00(GW_PLAYER *player) {
    omObjData *obj;
    Process *process;
    s32 count;
    s32 i;

    func_800115B4_121B4(D_800FA188_FAD88);
    D_800F64B0_F70B0 = func_80079428_7A028(0x3D);
    D_800E2018_E2C18 = func_80043510_44110(0xA, NULL);
    func_800297E8_2A3E8(D_800E2018_E2C18->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    func_8002D4A0_2E0A0(D_800E2018_E2C18->omObj1->model[0]);
    D_800E2018_E2C18->flags |= 1;
    D_800E201C_E2C1C = func_80043510_44110(0x6D, NULL);
    func_800297E8_2A3E8(D_800E201C_E2C1C->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    func_800B3170_B3D70(&D_800E2018_E2C18->coords, &player->player_obj->coords);
    func_800B3170_B3D70(&D_800E201C_E2C1C->coords, &player->player_obj->coords);
    D_800E2018_E2C18->velocity.x = 120.0f;
    D_800E201C_E2C1C->velocity.x = 122.0f;
    while (D_800E2018_E2C18->velocity.x > 30.0f) {
        HuPrcVSleep();
        D_800E2018_E2C18->velocity.x -= 1.0f;
        D_800E201C_E2C1C->velocity.x -= 1.0f;
    }
    obj = omAddObj(500, 0, 0, -1, func_80064184_64D84);
    obj->rot.x = 180.0f;
    func_8007959C_7A19C(0xE8);
    if (gPlayers[player->turn].coins != 0) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if ((D_800F8CE4_F98E4.unk_36 >> i) & 1) {
                if (gPlayers[i].coins != 0) {
                    count++;
                }
            }
        }
        if (count == 0) {
            func_80055F60_56B60(6, 0x211, 0x88);
        } else {
            func_80055F60_56B60(6, 0x20F, 0x88);
            goto success;
        }
    } else {
        func_80055F60_56B60(6, 0x210, 0x88);
    }
    omDelObj(obj);
    while (D_800E2018_E2C18->velocity.x <= 120.0f) {
        HuPrcVSleep();
        D_800E2018_E2C18->velocity.x += 3.0f;
        D_800E201C_E2C1C->velocity.x += 3.0f;
    }
    func_8004430C_44F0C(D_800E2018_E2C18);
    func_8004430C_44F0C(D_800E201C_E2C1C);
    func_800114E8_120E8(D_800F64B0_F70B0, 60);
    D_800F64B0_F70B0 = -1;
    D_800FA652_FB252 = 1;
    process = omAddPrcObj(func_80064134_64D34, 0, 0, 0);
    omPrcSetStatBit(process, 0xA0);
    return 0;

success:
    func_80067010_67C10(D_800CCD5C_CD95C[GwSystem.current_board_index], 0, 0, 1);
    func_80067EF8_68AF8(D_800CCD54_CD954[GwSystem.current_board_index]);
    return 1;
}

s32 func_800645C8_651C8(GW_PLAYER *player) {
    char str[16];
    GW_SYSTEM *system = &GwSystem;
    omObjData *obj;
    Process *process;
    s32 i;
    s32 rank;
    s32 phase;
    s32 richest;
    s32 coins;
    s32 total;
    s32 min;

    func_800115B4_121B4(D_800FA188_FAD88);
    D_800F64B0_F70B0 = func_80079428_7A028(0x3D);
    D_800E2018_E2C18 = func_80043510_44110(0xA, NULL);
    func_800297E8_2A3E8(D_800E2018_E2C18->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    func_8002D4A0_2E0A0(D_800E2018_E2C18->omObj1->model[0]);
    D_800E2018_E2C18->flags |= 1;
    D_800E201C_E2C1C = func_80043510_44110(0x6D, NULL);
    func_800297E8_2A3E8(D_800E201C_E2C1C->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    func_800B3170_B3D70(&D_800E2018_E2C18->coords, &player->player_obj->coords);
    func_800B3170_B3D70(&D_800E201C_E2C1C->coords, &player->player_obj->coords);
    D_800E2018_E2C18->velocity.x = 120.0f;
    D_800E201C_E2C1C->velocity.x = 122.0f;
    while (D_800E2018_E2C18->velocity.x > 30.0f) {
        HuPrcVSleep();
        D_800E2018_E2C18->velocity.x -= 1.0f;
        D_800E201C_E2C1C->velocity.x -= 1.0f;
    }
    obj = omAddObj(500, 0, 0, -1, func_80064184_64D84);
    obj->rot.x = 180.0f;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins >= 10) {
            break;
        }
    }
    func_8007959C_7A19C(0xE8);
    if (i == 4) {
        func_80056068_56C68(6, 0x23, 0x88);
        omDelObj(obj);
        while (D_800E2018_E2C18->velocity.x <= 120.0f) {
            HuPrcVSleep();
            D_800E2018_E2C18->velocity.x += 3.0f;
            D_800E201C_E2C1C->velocity.x += 3.0f;
        }
        func_8004430C_44F0C(D_800E2018_E2C18);
        func_8004430C_44F0C(D_800E201C_E2C1C);
        func_800114E8_120E8(D_800F64B0_F70B0, 60);
        D_800F64B0_F70B0 = -1;
        D_800FA652_FB252 = 1;
        process = omAddPrcObj(func_80064134_64D34, 0, 0, 0);
        omPrcSetStatBit(process, 0xA0);
        return 0;
    }
    for (phase = 0; phase < 2; phase++) {
        if (system->current_turn >= D_800CCD7C_CD97C[system->current_game_length][phase] &&
            system->current_turn < D_800CCD7C_CD97C[system->current_game_length][phase + 1]) {
            break;
        }
    }
    coins = 999;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins < coins) {
            coins = gPlayers[i].coins;
        }
    }
    for (rank = 0; rank < 3; rank++) {
        if (coins < D_800CCD74_CD974[rank]) {
            break;
        }
    }
    total = func_8005A358_5AF58(100.0f);
    for (i = 0; i < 4; i++) {
        if (total < D_800CCDC0_CD9C0[rank][phase * 4 + i]) {
            break;
        }
    }
    coins = D_800CCDB8_CD9B8[i];
    sprintf(str, "%d", coins);
    func_800563FC_56FFC(6, 0x20, str, NULL, NULL, NULL, NULL, 0x88);
    func_800564B4_570B4();
    func_80056144_56D44();
    func_80056168_56D68();
    HuPrcVSleep();
    richest = -1;
    min = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins >= coins) {
            richest = i;
            break;
        }
        if (gPlayers[i].coins > min) {
            richest = i;
            min = gPlayers[i].coins;
        }
    }
    total = 0;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].coins < coins) {
            total += gPlayers[i].coins;
            func_8004CA14_4D614(i, -gPlayers[i].coins);
            if (i == richest) {
                func_8006135C_61F5C(i, -gPlayers[i].coins, 1);
            } else {
                func_8006135C_61F5C(i, -gPlayers[i].coins, 0);
            }
        } else {
            total += coins;
            func_8004CA14_4D614(i, -coins);
            if (i == richest) {
                func_8006135C_61F5C(i, -coins, 1);
            } else {
                func_8006135C_61F5C(i, -coins, 0);
            }
        }
    }
    HuPrcSleep(30);
    sprintf(str, "%d", total);
    if (total < coins * 4) {
        func_800563FC_56FFC(6, 0x22, str, NULL, NULL, NULL, NULL, 0x88);
        func_800564B4_570B4();
    } else {
        func_800563FC_56FFC(6, 0x21, str, NULL, NULL, NULL, NULL, 0x88);
    }
    func_800564B4_570B4();
    func_80056144_56D44();
    func_80056168_56D68();
    D_800F9208_F9E08 = total;
    return 1;
}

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

void func_80064F1C_65B1C(void) {
    if (_CheckFlag(0xD) == 0) {
        if (D_800CCDD0_CD9D0 == NULL) {
            D_800CCDD0_CD9D0 = func_8004CC7C_4D87C(2, 0xA0, 1);
        }
        if (D_800CCDD4_CD9D4 == NULL) {
            D_800CCDD4_CD9D4 = func_8004CC7C_4D87C(0xD, 0xAE, 1);
        }
    } else {
        if (D_800CCDD0_CD9D0 == NULL) {
            D_800CCDD0_CD9D0 = func_8004CC7C_4D87C(2, 0xAE, 1);
        }
    }
    if (D_800CCDD8_CD9D8 == NULL) {
        D_800CCDD8_CD9D8 = func_8004CC7C_4D87C(3, 0xBC, 1);
    }
    if (D_800CCDDC_CD9DC == NULL) {
        D_800CCDDC_CD9DC = func_8004CC7C_4D87C(0xB, 0xCA, 1);
    }
}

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

void func_800650BC_65CBC(void) {
    D_800E1F8C_E2B8C = 0xB;
    func_80064FF8_65BF8();
    func_80067040_67C40(0x54, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/63670", func_800650F0_65CF0);

void func_8006692C_6752C(void) {
    HuPrcVSleep();
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    func_80063178_63D78();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

void func_80066994_67594(void) {
    Vec2f pos;
    s32 curPlayerNo;
    s32 i;
    s32 padNo;

    while (1) {
        HuPrcVSleep();
        if (func_8008F618_90218() != 0) {
            continue;
        }
        if (D_800FC734_FD334 == 0) {
            continue;
        }
        if (D_800F8C56_F9856 == 3) {
            continue;
        }
        curPlayerNo = GetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if ((D_800F6098_F6C98[i] & START_BUTTON) && gPlayers[GwSystem.current_player_index].turn_status == 0) {
                func_80049498_4A098(curPlayerNo);
                func_800537A0_543A0(&pos);
                func_800536E4_542E4(&pos);
                func_8005DA20_5E620(i);
                func_800494FC_4A0FC(curPlayerNo);
                break;
            }
            if (func_8005DCA0_5E8A0(i) == 0) {
                padNo = gPlayers[i].port;
                if (i == curPlayerNo) {
                    if (D_800FA1A4_FADA4 != 0 && (D_800F6098_F6C98[padNo] & B_BUTTON)) {
                        func_80049498_4A098(i);
                        func_8004DE7C_4EA7C(i);
                        func_800494FC_4A0FC(i);
                        break;
                    }
                    if (D_80101058_101C58 != 0 && (D_800F6098_F6C98[padNo] & B_BUTTON)) {
                        func_80049498_4A098(curPlayerNo);
                        func_8004E10C_4ED0C(curPlayerNo);
                        func_800494FC_4A0FC(curPlayerNo);
                        break;
                    }
                    if (D_800FA198_FAD98 != 0 && (D_800F6098_F6C98[padNo] & R_TRIG)) {
                        func_80049498_4A098(curPlayerNo);
                        func_80067C6C_6886C(padNo);
                        func_800494FC_4A0FC(curPlayerNo);
                        break;
                    }
                    if (D_800FA198_FAD98 != 0 && (D_800F6098_F6C98[padNo] & Z_TRIG)) {
                        func_80049498_4A098(curPlayerNo);
                        func_80042B38_43738(padNo);
                        func_800494FC_4A0FC(curPlayerNo);
                        break;
                    }
                }
            } else if (D_800FA1A4_FADA4 != 0 && D_800F9048_F9C48 != 0) {
                if (i == curPlayerNo) {
                    if (func_80044DA4_459A4() == 0) {
                        D_800F9048_F9C48 = 0;
                    } else {
                        func_80049498_4A098(curPlayerNo);
                        func_8004DE7C_4EA7C(curPlayerNo);
                        func_800494FC_4A0FC(curPlayerNo);
                    }
                }
            }
        }
    }
}

void func_80066C34_67834(u32 arg0) {
    GW_PLAYER *player;
    Process *process;
    s16 spaceNo;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        spaceNo = func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index);
        func_8005660C_5720C(i, spaceNo);
    }
    func_800514F0_520F0();
    func_80053608_54208(1.0f);
    func_80053980_54580(-1.0f);
    func_80029708_2A308(1);

    switch (arg0) {
        case 0:
            switch (D_800E1F8C_E2B8C) {
                case 0:
                case 1:
                    InitFadeIn(0, 0);
                    func_8005E374_5EF74();
                    break;
                default:
                    if (D_800CCC64_CD864 != -1) {
                        if (D_800CCC64_CD864 == 13) {
                            func_8008F624_90224(0xFF, 0xFF, 0xFF);
                        } else {
                            func_8008F624_90224(0, 0, 0);
                        }
                        InitFadeIn(D_800CCC64_CD864, 16);
                        D_800CCC64_CD864 = -1;
                        func_80067170_67D70(0, 0);
                        func_80067170_67D70(1, 0);
                        func_80067170_67D70(2, 0);
                        func_80067170_67D70(3, 0);
                    } else {
                        InitFadeIn(0xFF, 16);
                    }
                    func_80052E68_53A68(D_800E1F84_E2B84);
                    func_8005E310_5EF10();
                    break;
            }
            func_80053620_54220(&gPlayers[GwSystem.current_player_index].player_obj->coords);
            omAddPrcObj(func_800650F0_65CF0, 0xEFFF, 0x2000, 0);
            omAddPrcObj(func_80063950_64550, 0x1005, 0, 0);
            process = omAddPrcObj(func_80066994_67594, 0x1005, 0, 0);
            omPrcSetStatBit(process, 0x80);
            D_800FA198_FAD98 = 0;
            D_800FC734_FD334 = 0;
            D_800FA1A4_FADA4 = 0;
            D_80101058_101C58 = 0;
            omAddPrcObj(func_80063740_64340, 0x1005, 0, 0);
            func_800636F8_642F8(1);
            if (func_80011308_11F08(D_800FA188_FAD88) < 0x7F) {
                func_800498CC_4A4CC();
            }
            break;
        case 1:
            func_80053620_54220(&gPlayers[GwSystem.current_player_index].player_obj->coords);
            for (i = 0; i < 4; i++) {
                func_80060034_60C34(i, BoardPlayerGet(i)->player_space_color);
            }
            omAddPrcObj(func_80063950_64550, 0x1005, 0, 0);
            process = omAddPrcObj(func_8006692C_6752C, 0x1005, 0, 0);
            omPrcSetStatBit(process, 0x80);
            D_800FA198_FAD98 = 1;
            break;
        case 2:
            func_80061518_62118();
            func_800636F8_642F8(0);
            break;
    }
}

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
