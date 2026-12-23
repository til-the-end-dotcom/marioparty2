#include "common.h"
#include "game/board.h"
#include "game/gamework_data.h"
#include "game/coaster.h"
#include "game/audio.h"
#include "game/wipe.h"
#include "engine/input.h"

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
extern s16 D_800E20D4_E2CD4;
extern omOvlHisData D_800E20D8_E2CD8[];
extern s32 D_800CD2D4_CDED4[];
extern s16 D_800E20D2_E2CD2;

extern u8 D_01164160[];
s32 func_80075478_76078(s32 flag);
extern s32 D_800CD2C4_CDEC4;
extern s32 D_800CD2C8_CDEC8[];
extern Unk3 *D_800CD2D0_CDED0;
extern u8 D_800CD2FF_CDEFF[];
extern s32 D_800E2100_E2D00;
extern s16 D_800E2120_E2D20;
extern u8 D_800F8C56_F9856;
extern Object *D_800FA618_FB218;
extern s16 D_800FDCC8_FE8C8;
void func_8007451C_7511C(void);
void func_8007468C_7528C(void);
void func_80074638_75238(void);
void func_80074808_75408(void);
void func_80074D28_75928(void);
void func_800734E8_740E8(void);
void func_80073D2C_7492C(s32 playerNo);
void func_800498CC_4A4CC(void);
void func_800514F0_520F0(void);
void func_80051500_52100(void);
void func_8005321C_53E1C(f32, f32);
void func_80054228_54E28(void);
s32 func_8005485C_5545C(s32, s32);
void func_800553A8_55FA8(s16 spaceIdx);
void func_8005660C_5720C(s16 playerNo, s16 spaceIdx);
Process *func_80056D80_57980(Vec *from, Vec *to, Vec *out, s32 time);
Process *func_80056FD4_57BD4(Vec *from, Vec *to, Vec *out, f32 speed);
void func_8005AA48_5B648(Object *obj, char *name, s16 model);
void func_8005E154_5ED54(s16 playerNo);
void func_8005E2F4_5EEF4(void);
void func_8005E310_5EF10(void);
void func_80062268_62E68(void);
void func_800B3870_B4470(Mtx *, f32);

void func_80073EA0_74AA0(s32 overlay, s16 event, u16 stat) {
    omOvlHisData *his = &D_800E20D8_E2CD8[D_800E20D4_E2CD4++];

    his->overlayID = overlay;
    his->event = event;
    his->stat = stat;
    if (D_800E20D4_E2CD4 >= 5) {
        D_800E20D4_E2CD4 = 4;
    }
}

void func_80073EF8_74AF8(void) {
    _SetFlag(0xC);
    if (func_80075390_75F90(4) != 0 || func_80075478_76078(4) != 0) {
        func_800753D4_75FD4(6);
    } else {
        func_80075424_76024(6);
    }
    D_800E20D0_E2CD0 = 1;
    D_800E20D4_E2CD4 = 0;
    D_800E20D2_E2CD2 = 2;
    if (func_80075478_76078(4) != 0) {
        func_80073EA0_74AA0(D_800CD2D4_CDED4[D_800FD8A8_FE4A8.world], 4, 0x192);
    }
    if (func_80075390_75F90(6) == 0) {
        func_80073EA0_74AA0(0x6E, 0, 0x192);
        func_80073EA0_74AA0(0x64, 1, 0x192);
    }
    func_8007451C_7511C();
    func_80075424_76024(6);
    _ClearFlag(0x16);
}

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
        omOvlCallEx(D_800CD2D4_CDED4[D_800FD8A8_FE4A8.world], D_800E20D2_E2CD2, 0x192);
        D_800E20D2_E2CD2 = 2;
    } else {
        _ClearFlag(0xC);
        omOvlReturnEx(1);
    }
}

void func_800740AC_74CAC(void) {
    D_800E20D0_E2CD0 = 0;
}

void func_800740B8_74CB8(void) {
    s32 world;

    func_80075424_76024(6);
    _ClearFlag(0x16);
    world = D_800FD8A8_FE4A8.world;
    func_8007451C_7511C();
    D_800FD8A8_FE4A8.world = world;
    func_80073EA0_74AA0(D_800CD2D4_CDED4[world], 1, 0x192);
}

void func_8007411C_74D1C(void) {
    func_8007E128_7ED28();
    D_800FD2A2_FDEA2 = -1;
    D_800FD840_FE440 = -1;
}

void func_8007414C_74D4C(void) {
}

void func_80074154_74D54(s32 arg0, s16 arg1) {
    Vec angle;
    GW_PLAYER *player;
    SpaceData *space;
    SpaceData *next;

    func_80050A30_51630(D_01164160);
    if (arg0 >= 0) {
        func_80050E00_51A00(arg0);
    }
    func_80054228_54E28();
    if (arg1 >= 0) {
        func_8005485C_5545C(10, arg1);
        func_800542B8_54EB8(2);
    }
    gPlayers[0].character = D_800FD8A8_FE4A8.character[0];
    gPlayers[1].character = D_800FD8A8_FE4A8.character[1];
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_8005E2F4_5EEF4();
    func_8005E570_5F170();
    func_80088640_89240();
    func_80062268_62E68();
    D_800FA618_FB218 = func_80043510_44110(0xA9, D_800CD2C8_CDEC8);
    func_8005E154_5ED54(1);
    player = BoardPlayerGet(1);
    player->player_obj->flags |= 1;
    func_80043DAC_449AC(player->player_obj);
    func_8005AA48_5B648(D_800FA618_FB218, "point2", player->player_obj->omObj1->model[0]);
    player->player_obj->flags |= 2;
    func_8005E154_5ED54(0);
    player = BoardPlayerGet(0);
    player->player_obj->flags |= 1;
    func_80043DAC_449AC(player->player_obj);
    player->player_obj->flags |= 2;
    func_8005AA48_5B648(D_800FA618_FB218, "point1", player->player_obj->omObj1->model[0]);
    if (player->cur_space_index != 0 && D_800CD2C0_CDEC0 != 0) {
        space = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index - 1));
        next = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));
        if (!(next->unk_02 & 1)) {
            func_80056658_57258(&space->coords, &next->coords, &angle);
            func_800B3870_B4470(&D_800FC834_FD434[D_800FA618_FB218->omObj1->model[0]].mtx, func_800B727C_B7E7C(func_800B1830_B2430(angle.x * angle.x + angle.z * angle.z), angle.y) + -90.0);
        }
    }
    if (player->cur_space_index != 0) {
        space = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index - 1));
        next = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));
    } else {
        space = GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));
        next = GetSpaceData(func_80054BB0_557B0(player->next_chain_index, player->next_space_index));
    }
    func_80056658_57258(&space->coords, &next->coords, &D_800FA618_FB218->rot);
    omAddObj(1000, 0, 0, -1, (omObjFunc)func_8007414C_74D4C);
    D_800E2104_E2D04 = -1;
    D_800E2106_E2D06 = 0;
    D_800E2108_E2D08 = 0;
    func_800734E8_740E8();
    func_8005E310_5EF10();
    func_8005321C_53E1C(2000.0f, 4000.0f);
}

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

void func_8007451C_7511C(void) {
    CoasterWork *work = &D_800FD8A8_FE4A8;
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    system->current_player_index = 0;
    system->chosenMinigameIndex = -1;
    system->unk_25 = 0;
    func_80075144_75D44();
    func_80073410_74010(-1);
    D_800E2120_E2D20 = -1;
    D_800CD2C0_CDEC0 = 1;
    D_800CD2C4_CDEC4 = 0;
    D_800CD2D0_CDED0 = NULL;
    if (func_80075390_75F90(6) == 0) {
        work->world = 0;
        work->coins = 0;
        work->lives = 3;
        work->winStreak = 0;
        for (i = 0; i < 52; i++) {
            if (i >= 4) {
                func_80075424_76024(i);
            }
        }
        for (i = 0; i < 4; i++) {
            BoardPlayerGet(i)->coins = 0;
        }
    }
}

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
            func_80073EA0_74AA0(D_800CD2D4_CDED4[D_800FD8A8_FE4A8.world], 3, 0x192);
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

void func_80074808_75408(void) {
    Vec angle;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = BoardPlayerGet(0);
    Process *process;
    Object *coaster;
    SpaceData *space;
    Vec *to;
    s16 spaceIdx;
    u16 chain;
    u16 index;

    func_80051500_52100();
    func_80053608_54208(3.0f);
    while (func_8008F618_90218() != 0) {
        HuPrcVSleep();
    }
    func_80075424_76024(5);
    D_800FDCC8_FE8C8 = 1;
    while (TRUE) {
        system->chosenMinigameIndex = -1;
        spaceIdx = func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index);
        space = GetSpaceData(spaceIdx);
        D_800E2100_E2D00 = func_800556F4_562F4(spaceIdx, 1);
        if (D_800E2104_E2D04 >= 0) {
            HuPrcSleep(-1);
        }
        while (TRUE) {
            if ((D_8010163C_10223C[player->port] & 0x8000) || space->space_type == 3) {
                if (D_800CD2D0_CDED0 != NULL) {
                    func_8004CD70_4D970(D_800CD2D0_CDED0);
                    D_800CD2D0_CDED0 = NULL;
                }
                chain = player->next_chain_index;
                index = player->next_space_index;
                if (space->space_type == 2 && func_80054BB0_557B0(chain, index) != D_800E2120_E2D20) {
                    continue;
                }
                D_800E2120_E2D20 = spaceIdx;
                spaceIdx = func_80054BB0_557B0(chain, index);
                space = GetSpaceData(spaceIdx);
                if (space->unk_02 & 1) {
                    Vec *pos;
                    Process *jump;

                    func_80044530_45130(D_800FA618_FB218, -1, (s16)func_80029CE4_2A8E4(D_800FA618_FB218->omObj1->model[0]), 1, 2);
                    D_800FA618_FB218->velocity.y = 4.0f;
                    D_800FA618_FB218->velocity.z = -0.4f;
                    pos = &D_800FA618_FB218->coords;
                    jump = func_80056D80_57980(pos, &GetSpaceData(func_80054BB0_557B0(player->next_chain_index, player->next_space_index))->coords, pos, 20);
                    HuPrcChildLink(HuPrcCurrentGet(), jump);
                    HuPrcChildWatch();
                    func_80067170_67D70(-1, 2);
                } else {
                    func_80044530_45130(D_800FA618_FB218, 0, (s16)func_80029CE4_2A8E4(D_800FA618_FB218->omObj1->model[0]), 1, 2);
                    coaster = D_800FA618_FB218;
                    to = &GetSpaceData(func_80054BB0_557B0(player->next_chain_index, player->next_space_index))->coords;
                    process = func_80056FD4_57BD4(&coaster->coords, to, &coaster->coords, 1.9f);
                    HuPrcChildLink(HuPrcCurrentGet(), process);
                    func_80056658_57258(&coaster->coords, to, &angle);
                    func_80056B78_57778(&coaster->rot, &angle, &coaster->rot, (s32)func_800B34B0_B40B0(&coaster->coords, to) / 1.9f);
                    if (D_800CD2C0_CDEC0 != 0) {
                        func_800B3870_B4470(&D_800FC834_FD434[coaster->omObj1->model[0]].mtx, func_800B727C_B7E7C(func_800B1830_B2430(angle.x * angle.x + angle.z * angle.z), angle.y) + -90.0);
                    }
                    HuPrcChildWatch();
                    func_80044530_45130(D_800FA618_FB218, -1, (s16)func_80029CE4_2A8E4(D_800FA618_FB218->omObj1->model[0]), 1, 2);
                }
                player->cur_chain_index = player->next_chain_index;
                player->cur_space_index = player->next_space_index;
                player->next_space_index++;
                switch (space->space_type) {
                    case 1:
                    case 2:
                        func_800553A8_55FA8(spaceIdx);
                        func_8007959C_7A19C(0x315);
                        break;
                    case 0:
                        func_800553A8_55FA8(spaceIdx);
                        func_8007959C_7A19C(0x371);
                        break;
                }
                switch (space->space_type) {
                    case 0:
                    case 2:
                        func_80067170_67D70(-1, 0);
                        break;
                }
                func_800753D4_75FD4(5);
                break;
            }
            if (D_800CD2D0_CDED0 == NULL) {
                D_800CD2D0_CDED0 = func_8004CC7C_4D87C(0x12, 0xA0, 1);
            }
            HuPrcVSleep();
        }
    }
}

void func_80074D28_75928(void) {
    s32 port;

    do {
        HuPrcVSleep();
        if (func_8008F618_90218() != 0 || D_800FDCC8_FE8C8 == 0 || D_800F8C56_F9856 == 3) {
            continue;
        }
        port = gPlayers[0].port;
        if (D_800F6098_F6C98[port] & 0x1000) {
            break;
        }
    } while (TRUE);
    func_80073D2C_7492C(port);
}

void func_80074DB8_759B8(s32 arg0) {
    GW_PLAYER *player = BoardPlayerGet(0);

    func_8005660C_5720C(0, func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));
    func_800B3170_B3D70(&D_800FA618_FB218->coords, &player->player_obj->coords);
    func_800514F0_520F0();
    func_80053608_54208(1.0f);
    func_80053980_54580(-1.0f);
    func_80029708_2A308(1);
    InitFadeIn(0xFF, 16);
    func_80053620_54220(&gPlayers[GwSystem.current_player_index].player_obj->coords);
    switch (arg0) {
        case 0:
            omAddPrcObj(func_80074808_75408, 0xEFFF, 0, 0);
            omAddPrcObj(func_8007468C_7528C, 0x1005, 0, 0);
            omAddPrcObj(func_80074638_75238, 0x1005, 0, 0);
            omPrcSetStatBit(omAddPrcObj(func_80074D28_75928, 0x1005, 0, 0), 0x80);
            D_800FDCC8_FE8C8 = 0;
            func_800745FC_751FC(1);
            if (func_80011308_11F08(D_800FA188_FAD88) < 0x7F) {
                func_800498CC_4A4CC();
            }
            break;
        case 1:
            omAddPrcObj(func_8007468C_7528C, 0x1005, 0, 0);
            omAddPrcObj(func_80074638_75238, 0x1005, 0, 0);
            func_800745FC_751FC(1);
            break;
    }
}

void func_80074F7C_75B7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800E210C_E2D0C = arg0;
    D_800E2110_E2D10 = arg1;
    D_800E2104_E2D04 = 2;
    D_800E2106_E2D06 = arg2;
    D_800E2108_E2D08 = arg3;
}

void func_80074FAC_75BAC(s32 world, s32 event, s32 arg2, s32 arg3) {
    D_800E2104_E2D04 = 4;
    D_800FD8A8_FE4A8.world = world;
    D_800E20D2_E2CD2 = event;
    D_800E2106_E2D06 = arg2;
    D_800E2108_E2D08 = arg3;
}

void func_80074FDC_75BDC(s16 arg0, s16 arg1) {
    D_800E2104_E2D04 = 8;
    D_800E2106_E2D06 = arg0;
    D_800E2108_E2D08 = arg1;
    func_800740AC_74CAC();
}

void func_80075010_75C10(s32 arg0) {
    D_800CD2C0_CDEC0 = arg0;
}

void func_8007501C_75C1C(void) {
    D_800E2104_E2D04 = 1;
    D_800E2108_E2D08 = 1;
    D_800E2106_E2D06 = 9;
    func_8007959C_7A19C(0x325);
    HuPrcSleep(-1);
}

void func_80075060_75C60(void) {
    CoasterWork *work = &D_800FD8A8_FE4A8;

    work->chainIndex = gPlayers[0].cur_chain_index;
    work->spaceIndex = gPlayers[0].cur_space_index;
    if (func_80075390_75F90(0x32) != 0) {
        work->minigame = 9;
    } else if (func_80075390_75F90(0x2C) != 0) {
        work->minigame = 8;
    } else if (func_80075390_75F90(0x26) != 0) {
        work->minigame = 7;
    } else if (func_80075390_75F90(0x20) != 0) {
        work->minigame = 6;
    } else if (func_80075390_75F90(0x1A) != 0) {
        work->minigame = 5;
    } else if (func_80075390_75F90(0x15) != 0) {
        work->minigame = 4;
    } else if (func_80075390_75F90(0x11) != 0) {
        work->minigame = 3;
    } else if (func_80075390_75F90(0xC) != 0) {
        work->minigame = 2;
    } else {
        work->minigame = 1;
    }
    work->unk_11 = -1;
}

void func_80075144_75D44(void) {
    CoasterWork *work = &D_800FD8A8_FE4A8;
    GW_PLAYER *player1 = &gPlayers[0];
    GW_PLAYER *player2 = &gPlayers[1];

    player1->cur_chain_index = work->chainIndex;
    player1->cur_space_index = work->spaceIndex;
    player1->next_chain_index = work->chainIndex;
    player1->next_space_index = work->spaceIndex + 1;
    player1->character = work->character[0];
    player2->character = work->character[1];
    D_800FD2A2_FDEA2 = work->minigame;
    D_800FD840_FE440 = work->unk_11;
}

void func_800751E0_75DE0(void) {
    CoasterWork *work = &D_800FD8A8_FE4A8;

    work->chainIndex = gPlayers[0].cur_chain_index;
    work->spaceIndex = gPlayers[0].cur_space_index;
    work->minigame = D_800FD2A2_FDEA2;
    work->unk_11 = D_800FD840_FE440;
    if (D_800FD2A2_FDEA2 == -1) {
        if (func_80075390_75F90(0x32) != 0) {
            work->minigame = 9;
        } else if (func_80075390_75F90(0x2C) != 0) {
            work->minigame = 8;
        } else if (func_80075390_75F90(0x26) != 0) {
            work->minigame = 7;
        } else if (func_80075390_75F90(0x20) != 0) {
            work->minigame = 6;
        } else if (func_80075390_75F90(0x1A) != 0) {
            work->minigame = 5;
        } else if (func_80075390_75F90(0x15) != 0) {
            work->minigame = 4;
        } else if (func_80075390_75F90(0x11) != 0) {
            work->minigame = 3;
        } else if (func_80075390_75F90(0xC) != 0) {
            work->minigame = 2;
        } else {
            work->minigame = 1;
        }
    }
    if (D_800FD840_FE440 == -1) {
        work->unk_11 = 0;
    } else if (func_80075390_75F90(D_800CD2FF_CDEFF[work->minigame] + work->unk_11 - 1) == 0) {
        work->unk_11--;
    }
    bcopy(&D_800FD8A8_FE4A8, D_800FD420_FE020, sizeof(CoasterWork));
}

void func_80075354_75F54(void) {
    bcopy(D_800FD420_FE020, &D_800FD8A8_FE4A8, sizeof(CoasterWork));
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
