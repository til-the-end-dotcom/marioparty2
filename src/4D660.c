#include "common.h"
#include "game/board.h"
#include "enums.h"

void func_80056800_57400(s16 player1, s16 player2);
void func_8004CBDC_4D7DC(Unk3 *arg0);
void func_8004CA60_4D660(Unk3 *arg0);
void func_8008D530_8E130(s16, u8, u8, u8);
void func_8004CF94_4DB94(void);
void func_8004DF3C_4EB3C(void);
void func_8004E1A8_4EDA8(void);
void func_80046EDC_47ADC(s32 arg0);
void func_80053FBC_54BBC(void);
void func_8004DC0C_4E80C(void);
void func_80053FAC_54BAC(void);
void func_80046F50_47B50(s32 arg0);
void func_8005660C_5720C(s16 playerNo, s16 spaceIdx);
void func_800517C0_523C0(void);
void func_80051788_52388(void);
void func_800514F0_520F0(void);
void func_80051500_52100(void);
void func_80063C40_64840(s32 playerNo, s32 arg1);
void func_80056368_56F68(s16 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80056168_56D68(void);
void func_80064F1C_65B1C(void);
s32 func_80060210_60E10(s32 arg0);
s32 func_800609D8_615D8(void);
void func_8004E484_4F084(s32 arg0);

extern u8 D_80102720_103320;
extern Unk3 *D_800CC03C_CCC3C;
extern Unk3 *D_800CC040_CCC40;
extern Unk3 *D_800CC044_CCC44;
extern s32 D_800CC04C_CCC4C[10];
extern s16 D_800CC074_CCC74[10];
extern s16 D_800DF710_E0310;
extern s16 D_800DF712_E0312;
extern s16 D_8010002A_100C2A;
extern Unk3 *D_800CC038_CCC38;
extern Unk3 *D_800CC048_CCC48;

#include "game/audio.h"
#include "game/window.h"
#include "engine/input.h"
#include "game/gamework_data.h"

typedef struct ItemMessage {
    /* 0x00 */ char *text;
    /* 0x04 */ s16 length;
} ItemMessage; // Size 0x8

extern ItemMessage D_800CBDF0_CC9F0[];
extern ItemMessage D_800CBE90_CCA90[];
extern ItemMessage D_800CBF30_CCB30[];
extern ItemMessage D_800CBF98_CCB98[];
extern s32 (*D_800CC010_CCC10[])(void);
extern s16 D_800F8D16_F9916;
extern s16 D_800F8D1A_F991A[2];
extern s32 D_80100028_100C28;
s32 func_80046D2C_4792C(s32 arg0);
void func_8004655C_4715C(s32 arg0);
void func_80046F98_47B98(s32 arg0);
void func_80047A50_48650(s32 arg0);
void func_800495D8_4A1D8(s32 arg0, s32 arg1);
void func_8006508C_65C8C(void);
s32 func_80064200_64E00(GW_PLAYER *player);
void func_800558E8_564E8(s16 spaceIdx);
void func_80042B38_43738(s32 padNo);
s32 func_8006286C_6346C(s32 arg0);
s32 func_8005DCA0_5E8A0(s16 playerNo);

void func_8004CA60_4D660(Unk3 *arg0) {
    ItemMessage *mess;
    s32 width;
    s32 length;

    switch (D_800F8C60.languageIndex) {
        case 1:
        default:
            mess = &D_800CBDF0_CC9F0[arg0->unk_00];
            break;
        case 2:
            mess = &D_800CBE90_CCA90[arg0->unk_00];
            break;
        case 3:
            mess = &D_800CBF30_CCB30[arg0->unk_00];
            break;
        case 4:
            mess = &D_800CBF98_CCB98[arg0->unk_00];
            break;
    }
    length = mess->length;
    width = length * 11 + 16;
    arg0->winID = func_800888A8_894A8(160 - width / 2, arg0->unk_02, width, 20, 0, 0);
    if (arg0->unk_10 != NULL) {
        func_80089308_89F08(arg0->winID, (u32)arg0->unk_10, 0);
    }
    func_80089A7C_8A67C(arg0->winID, 5);
    func_80089B2C_8A72C(arg0->winID, 0);
    arg0->unk_0C = HuMemMemoryAllocTemp(mess->length * 2 + 1);
    func_8008D4DC_8E0DC(arg0->unk_0C, mess->text);
    func_80089A48_8A648(arg0->winID, 0);
    func_80089284_89E84(arg0->winID, 0, 0x20000);
    func_800890CC_89CCC(arg0->winID, (s32)arg0->unk_0C, -1, -1);
}

void func_8004CBDC_4D7DC(Unk3 *arg0) {
    func_8008CCA8_8D8A8(arg0->winID);
    HuMemMemoryFreeTemp(arg0->unk_0C);
    arg0->winID = -1;
}

void func_8004CC14_4D814(omObjData *arg0) {
    Unk3 *temp_a0;

    temp_a0 = (Unk3 *)arg0->data;
    if ((temp_a0->unk_01 == 1) && (D_80102720_103320 != 0)) {
        if (temp_a0->winID >= 0) {
            func_8004CBDC_4D7DC(temp_a0);
        }
    } else if (temp_a0->winID < 0) {
        func_8004CA60_4D660(temp_a0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2830_D3430);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2840_D3440);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D284C_D344C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2860_D3460);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2878_D3478);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2888_D3488);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2894_D3494);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28A4_D34A4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28BC_D34BC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28CC_D34CC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28E4_D34E4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28FC_D34FC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D291C_D351C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2934_D3534);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2948_D3548);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2960_D3560);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2970_D3570);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2980_D3580);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2990_D3590);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29A0_D35A0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29B0_D35B0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29C8_D35C8);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29DC_D35DC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29F4_D35F4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A0C_D360C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A28_D3628);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A34_D3634);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A44_D3644);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A5C_D365C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A6C_D366C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A94_D3694);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AA4_D36A4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AC0_D36C0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AD8_D36D8);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AE8_D36E8);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AF4_D36F4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B18_D3718);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B2C_D372C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B40_D3740);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B60_D3760);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B78_D3778);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B7C_D377C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B8C_D378C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BA0_D37A0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BB4_D37B4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BC4_D37C4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BD4_D37D4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BE4_D37E4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BFC_D37FC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C1C_D381C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C2C_D382C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C54_D3854);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C68_D3868);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C78_D3878);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C8C_D388C);

Unk3 *func_8004CC7C_4D87C(s16 arg0, s16 arg1, u8 arg2) {
    Unk3 *help;
    char *str;
    omObjData *obj;

    if (GwSystem.current_player_index == 4) {
        return NULL;
    }
    help = HuMemMemoryAllocTemp(sizeof(Unk3));
    if (help != NULL) {
        help->unk_00 = arg0;
        help->unk_02 = arg1;
        help->unk_01 = arg2;
        obj = omAddObj(0x100, 0, 0, -1, func_8004CC14_4D814);
        help->unk_04 = obj;
        obj->data = help;
        omSetStatBit(help->unk_04, 0x80);
        help->winID = -1;
        if (arg0 != 6) {
            help->unk_10 = NULL;
        } else {
            str = HuMemMemoryAllocTemp(8);
            help->unk_10 = str;
            sprintf(str, "\x03%2d\x08", D_8010002A_100C2A);
            return help;
        }
    }
    return help;
}

void func_8004CD70_4D970(Unk3 *arg0) {
    if (arg0 != NULL) {
        arg0->unk_04->data = NULL;
        omDelObj(arg0->unk_04);
        if (arg0->winID >= 0) {
            func_8008CCA8_8D8A8(arg0->winID);
            HuMemMemoryFreeTemp(arg0->unk_0C);
            if (arg0->unk_10 != NULL) {
                HuMemMemoryFreeTemp(arg0->unk_10);
            }
        }
        HuMemMemoryFreeTemp(arg0);
    }
}

void func_8004CDE0_4D9E0(void) {
    D_800DF710_E0310 = -1;
    D_800DF712_E0312 = -1;
}

s32 func_8004CDF8_4D9F8(s16 player1, s16 player2) {
    return player1 != player2;
}

void func_8004CE08_4DA08(s16 arg0, s16 arg1) {
    if (arg1 == GetCurrentPlayerIndex()) {
        D_800DF710_E0310 = arg1;
        D_800DF712_E0312 = arg0;
        return;
    }
    D_800DF710_E0310 = arg0;
    D_800DF712_E0312 = arg1;
}

s32 func_8004CE80_4DA80(void) {
    s16 order[4];
    GW_PLAYER *player = BoardPlayerGet(-1);
    s32 i;
    s32 a;
    s32 b;
    s16 temp;

    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 30; i++) {
        a = rand8() & 3;
        b = rand8() & 3;
        temp = order[a];
        order[a] = order[b];
        order[b] = temp;
    }
    for (i = 0; i < 4; i++) {
        a = order[i];
        if (player->turn != a && func_8004CDF8_4D9F8(player->turn, a) != 0) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    func_8004CE08_4DA08(player->turn, a);
    return 1;
}

void func_8004CF94_4DB94(void) {
    GW_PLAYER *player1;
    GW_PLAYER *player2;
    GW_PLAYER *player;
    Object *obj1;
    Object *obj2;
    Object *warp;
    Vec *pos;
    f32 camSpeed;
    f32 zoom;
    f32 rise;
    f32 shrink;
    s32 i;
    char name1[16];
    char name2[16];

    func_800636F8_642F8(0);
    player1 = BoardPlayerGet(D_800DF710_E0310);
    player2 = BoardPlayerGet(D_800DF712_E0312);
    player1->flags |= 4;
    player2->flags |= 4;
    obj1 = player1->player_obj;
    obj2 = player2->player_obj;
    func_8007959C_7A19C(0x32E);
    warp = func_80043510_44110(0x1B, NULL);
    func_80044494_45094(warp, -1, 0);
    func_800B3170_B3D70(&warp->coords, &obj1->coords);

    for (i = 0; i < 15; i++) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj1->scale.x = shrink;
        obj1->scale.y = rise;
        obj1->scale.z = shrink;
        obj1->velocity.x += 6.0f;
        HuPrcVSleep();
    }

    obj1->scale.x = 0.0f;
    obj1->scale.y = 0.0f;
    obj1->scale.z = 0.0f;
    HuPrcVSleep();
    obj1->flags &= ~2;
    func_800442DC_44EDC(obj1);
    func_8004430C_44F0C(warp);
    func_8007959C_7A19C(0x32E);
    warp = func_80043510_44110(0x1B, NULL);
    func_80044494_45094(warp, -1, 0);
    func_800B3170_B3D70(&warp->coords, &obj2->coords);

    for (i = 0; i < 15; i++) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj2->scale.x = shrink;
        obj2->scale.y = rise;
        obj2->scale.z = shrink;
        obj2->velocity.x += 6.0f;
        HuPrcVSleep();
    }

    player = player1;
    func_8004430C_44F0C(warp);
    func_80056800_57400(D_800DF710_E0310, D_800DF712_E0312);
    func_8005660C_5720C(D_800DF710_E0310, func_80054BB0_557B0(player->cur_chain_index, player1->cur_space_index));
    func_8005660C_5720C(D_800DF712_E0312, func_80054BB0_557B0(player2->cur_chain_index, player2->cur_space_index));
    func_8007959C_7A19C(0x32E);
    warp = func_80043510_44110(0x1B, NULL);
    func_80044494_45094(warp, -1, 0);
    func_800B3170_B3D70(&warp->coords, &obj2->coords);

    for (i = 14; i >= 0; i--) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj2->scale.x = shrink;
        obj2->scale.y = rise;
        obj2->scale.z = shrink;
        obj2->velocity.x -= 6.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(warp);
    func_80067170_67D70(D_800DF712_E0312, 3);
    InitFadeOut(6, 16);
    HuPrcSleep(16);
    pos = &obj1->coords;
    func_800517C0_523C0();
    func_80051788_52388();
    camSpeed = func_8005398C_5458C();
    func_80053980_54580(-1.0f);
    zoom = func_80053614_54214();
    func_80053608_54208(1.0f);
    func_800514F0_520F0();
    func_80053620_54220(pos);
    HuPrcVSleep();
    func_80051500_52100();
    func_80053608_54208(zoom);
    func_80053980_54580(camSpeed);
    func_80063C40_64840(0, 1);
    func_80063C40_64840(1, 1);
    func_80063C40_64840(2, 1);
    func_80063C40_64840(3, 1);
    InitFadeIn(6, 16);
    HuPrcSleep(16);
    func_8007959C_7A19C(0x32E);
    obj1->flags |= 2;
    func_80044258_44E58(obj1);
    warp = func_80043510_44110(0x1B, NULL);
    func_80044494_45094(warp, -1, 0);
    func_800B3170_B3D70(&warp->coords, pos);

    for (i = 14; i >= 0; i--) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj1->scale.x = shrink;
        obj1->scale.y = rise;
        obj1->scale.z = shrink;
        obj1->velocity.x -= 6.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(warp);
    player->flags &= ~4;
    player2->flags &= ~4;

    if (D_800DF710_E0310 != GetCurrentPlayerIndex()) {
        HuPrcSleep(15);
        InitFadeOut(6, 16);
        HuPrcSleep(16);
        func_800517C0_523C0();
        func_80051788_52388();
        camSpeed = func_8005398C_5458C();
        func_80053980_54580(-1.0f);
        zoom = func_80053614_54214();
        func_80053608_54208(1.0f);
        func_800514F0_520F0();
        func_80053620_54220(&BoardPlayerGet(CUR_PLAYER)->player_obj->coords);
        HuPrcVSleep();
        func_80051500_52100();
        func_80053608_54208(zoom);
        func_80053980_54580(camSpeed);
        InitFadeIn(6, 16);
        HuPrcSleep(16);
    }

    HuPrcSleep(15);
    name1[0] = 0x18;
    name1[1] = gPlayers[D_800DF710_E0310].character;
    name1[2] = 0;
    name2[0] = 0x18;
    name2[1] = gPlayers[D_800DF712_E0312].character;
    name2[2] = 0;
    func_80056368_56F68(-1, 0x1E5, (s32)name1, (s32)name2, 0, 0, 0);
    func_80056144_56D44();
    func_80056168_56D68();
    func_800636F8_642F8(1);
    func_8004CDE0_4D9E0();
    omDelPrcObj(NULL);
}

void func_8004D5B0_4E1B0(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(func_8004CF94_4DB94, 0x1003, 0, 0));
    HuPrcChildWatch();
}

s16 func_8004D600_4E200(void) {
    return D_800DF710_E0310;
}

void func_8004D60C_4E20C(s32 idx, void (*func)()) {
    D_800DF718_E0318[idx] = func;
}

s32 func_8004D620_4E220(void) {
    char name[16];

    name[0] = 0x18;
    name[1] = gPlayers[GwSystem.current_player_index].character;
    name[2] = 0;
    func_80056368_56F68(-1, 0x1EB, (s32)name, 0, 0, 0, 0);
    func_80056144_56D44();
    func_80056168_56D68();
    return 1;
}

s32 func_8004D6A0_4E2A0(void) {
    func_80047A50_48650(GwSystem.current_player_index);
    D_800DF718_E0318[6]();
    gPlayers[GwSystem.current_player_index].item = -1;
    func_800495D8_4A1D8(GwSystem.current_player_index, 2);
    func_80067170_67D70(-1, 2);
    func_80046F98_47B98(GwSystem.current_player_index);
    HuPrcSleep(15);
    return 1;
}

s32 func_8004D734_4E334(void) {
    func_8005600C_56C0C(9, 0x1DF);
    return 1;
}

s32 func_8004D758_4E358(void) {
    D_800DF718_E0318[3]();
    return 1;
}

s32 func_8004D780_4E380(void) {
    func_80055E90_56A90(0x1E4);
    return 1;
}

s32 func_8004D7A0_4E3A0(void) {
    D_800DF718_E0318[7]();
    gPlayers[GwSystem.current_player_index].item = -1;
    D_800F8D1A_F991A[0] = ~(1 << GetCurrentPlayerIndex());
    D_800F8D1A_F991A[1] = 1 << GetCurrentPlayerIndex();
    if (func_80064200_64E00(BoardPlayerGet(-1)) != 0) {
        func_8006508C_65C8C();
        func_80078FF8_79BF8();
        HuPrcSleep(-1);
    }
    return 1;
}

s32 func_8004D858_4E458(void) {
    gPlayers[GwSystem.current_player_index].item = -1;
    func_8006508C_65C8C();
    D_800DF718_E0318[2]();
    return 1;
}

s32 func_8004D8B0_4E4B0(void) {
    func_80047A50_48650(GwSystem.current_player_index);
    D_800DF718_E0318[6]();
    gPlayers[GwSystem.current_player_index].item = -1;
    func_800495D8_4A1D8(GwSystem.current_player_index, 3);
    func_80067170_67D70(-1, 3);
    func_80046F98_47B98(GwSystem.current_player_index);
    HuPrcSleep(15);
    return 1;
}

s32 func_8004D944_4E544(void) {
    GW_PLAYER *player = BoardPlayerGet(-1);

    D_800DF718_E0318[7]();
    func_800558E8_564E8(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index));
    func_80060210_60E10(0x19);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    func_80062824_63424(0);
    func_80060210_60E10(0x1A);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    D_800DF718_E0318[0]();
    gPlayers[GwSystem.current_player_index].item = -1;
    return 1;
}

s32 func_8004DA2C_4E62C(void) {
    D_800DF718_E0318[6]();
    D_800DF718_E0318[4]();
    gPlayers[GwSystem.current_player_index].turn_status = 1;
    gPlayers[GwSystem.current_player_index].item = -1;
    return 1;
}

s32 func_8004DAC4_4E6C4(void) {
    gPlayers[GwSystem.current_player_index].item = -1;
    func_8006508C_65C8C();
    D_800DF718_E0318[1]();
    return 1;
}

void func_8004DB1C_4E71C(void) {
    D_800CC038_CCC38 = func_8004CC7C_4D87C(0xE, 0x92, 0);
    D_800CC03C_CCC3C = func_8004CC7C_4D87C(4, 0xA0, 0);
    D_800CC040_CCC40 = func_8004CC7C_4D87C(3, 0xAE, 0);
    D_800CC044_CCC44 = func_8004CC7C_4D87C(0xB, 0xBC, 0);
    D_800CC048_CCC48 = func_8004CC7C_4D87C(0xF, 0xCA, 0);
}

void func_8004DBA8_4E7A8(void) {
    if (D_800CC038_CCC38 != NULL) {
        func_8004CD70_4D970(D_800CC038_CCC38);
        func_8004CD70_4D970(D_800CC03C_CCC3C);
        func_8004CD70_4D970(D_800CC040_CCC40);
        func_8004CD70_4D970(D_800CC044_CCC44);
        func_8004CD70_4D970(D_800CC048_CCC48);
        D_800CC038_CCC38 = NULL;
    }
}

void func_8004DC0C_4E80C(void) {
    s32 playerNo = (s32)HuPrcCurrentGet()->user_data;
    s32 padNo = gPlayers[playerNo].port;

    func_80060210_60E10(0x19);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    func_80062824_63424(1);
    func_80060210_60E10(0x1A);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    func_8004DB1C_4E71C();
    while (1) {
        if ((D_800F6098_F6C98[padNo] & 0x8000) || func_8005DCA0_5E8A0(playerNo) != 0) {
            func_8004DBA8_4E7A8();
            if ((*D_800CC010_CCC10[gPlayers[playerNo].item])() != 0) {
                break;
            }
            func_8004DB1C_4E71C();
        }
        if (D_800F6098_F6C98[padNo] & 0x4000) {
            break;
        }
        if (D_800F6098_F6C98[padNo] & 8) {
            func_8004DBA8_4E7A8();
            func_8004E484_4F084(playerNo);
            func_8004DB1C_4E71C();
        }
        if (D_800F6098_F6C98[padNo] & 0x10) {
            func_8004DBA8_4E7A8();
            func_80067C6C_6886C(padNo);
            func_8004DB1C_4E71C();
            D_800F851A_F911A = 1;
            func_80078EC8_79AC8();
        }
        if (D_800F6098_F6C98[padNo] & 0x2000) {
            func_8004DBA8_4E7A8();
            func_80042B38_43738(padNo);
            func_8004DB1C_4E71C();
            D_800F851A_F911A = 1;
            func_80078EC8_79AC8();
        }
        HuPrcVSleep();
    }
    func_8004DBA8_4E7A8();
    if (func_8006286C_6346C(0) != 0) {
        func_80060210_60E10(0x19);
        while (func_800609D8_615D8() != 0) {
            HuPrcVSleep();
        }
        func_80062824_63424(0);
        func_80060210_60E10(0x1A);
        while (func_800609D8_615D8() != 0) {
            HuPrcVSleep();
        }
    }
    omDelPrcObj(NULL);
}

void func_8004DE7C_4EA7C(s32 playerNo) {
    Process *current;
    Process *process;

    func_80046EDC_47ADC(playerNo);
    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    func_80053FBC_54BBC();
    current = HuPrcCurrentGet();
    process = omAddPrcObj(func_8004DC0C_4E80C, 0x1005, 0x1000, 0);
    process->user_data = (void *)playerNo;
    omPrcSetStatBit(process, 0x80);
    HuPrcChildLink(current, process);
    HuPrcChildWatch();
    func_80053FAC_54BAC();
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
    func_80046F50_47B50(playerNo);
    func_80064F1C_65B1C();
}

void func_8004DF3C_4EB3C(void) {
    s32 playerNo;
    s32 padNo;

    playerNo = (s32)HuPrcCurrentGet()->user_data;
    padNo = gPlayers[playerNo].port;
    func_80060210_60E10(0x19);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    func_80062824_63424(1);
    func_80060210_60E10(0x1A);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    D_800CC03C_CCC3C = func_8004CC7C_4D87C(4, 0xA0, 0);
    D_800CC048_CCC48 = func_8004CC7C_4D87C(0xF, 0xAE, 0);
    while (1) {
        if (D_800F6098_F6C98[padNo] & 0x4000) {
            break;
        }
        if (D_800F6098_F6C98[padNo] & 8) {
            func_8004CD70_4D970(D_800CC03C_CCC3C);
            func_8004CD70_4D970(D_800CC048_CCC48);
            func_8004E484_4F084(playerNo);
            D_800CC03C_CCC3C = func_8004CC7C_4D87C(4, 0xA0, 0);
            D_800CC048_CCC48 = func_8004CC7C_4D87C(0xF, 0xAE, 0);
        }
        HuPrcVSleep();
    }

    func_8004CD70_4D970(D_800CC03C_CCC3C);
    func_8004CD70_4D970(D_800CC048_CCC48);
    func_80060210_60E10(0x19);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    func_80062824_63424(0);
    func_80060210_60E10(0x1A);
    while (func_800609D8_615D8() != 0) {
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void func_8004E10C_4ED0C(s32 playerNo) {
    Process* temp_s1;
    Process* temp_v0;

    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    temp_s1 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(func_8004DF3C_4EB3C, 0x1005, 0, 0);
    temp_v0->user_data = (void*)playerNo;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s1, temp_v0);
    HuPrcChildWatch();
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
}

void func_8004E1A8_4EDA8(void) {
    s16 sp18[2];
    s16 win;
    s32 playerNo;
    s8 itemID;
    s32 savedItemID;
    s32 padNo;

    playerNo = (s32)(HuPrcCurrentGet()->user_data);
    padNo = gPlayers[playerNo].port;
    savedItemID = 0;

    itemID = gPlayers[playerNo].item;
    if (itemID != -1) {
        savedItemID = itemID;
    }

    func_8008DBE0_8E7E0(sp18, 506, 516);
    win = func_8008E73C_8F33C(D_800CC074_CCC74[savedItemID], 0xA0 - (sp18[0] / 2), 0x3C, sp18[0], sp18[1], 0);
    func_8008D530_8E130(win, 0, 0x78, 0);
    func_800890CC_89CCC(win, D_800CC04C_CCC4C[savedItemID], -1, -1);
    func_8008E978_8F578(win);
    D_800CC03C_CCC3C = func_8004CC7C_4D87C(0x10, 0xA0, 0);
    D_800CC040_CCC40 = func_8004CC7C_4D87C(0x11, 0xAE, 0);
    D_800CC044_CCC44 = func_8004CC7C_4D87C(4, 0xBC, 0);

    while (1) {
        if ((D_800F6098_F6C98[padNo] & B_BUTTON)) {
            break;
        }
        if (D_800FC9E0_FD5E0[padNo] & R_CBUTTONS) {
            savedItemID++;
            savedItemID %= 10;
            func_8008AD44_8B944(win);
            func_800890CC_89CCC(win, D_800CC04C_CCC4C[savedItemID], -1, -1);
            func_8008EBE4_8F7E4(win, D_800CC074_CCC74[savedItemID]);
        }
        if (D_800FC9E0_FD5E0[padNo] & L_CBUTTONS) {
            savedItemID -= 1;
            if (savedItemID < 0) {
                savedItemID = 9;
            }
            func_8008AD44_8B944(win);
            func_800890CC_89CCC(win, D_800CC04C_CCC4C[savedItemID], -1, -1);
            func_8008EBE4_8F7E4(win, D_800CC074_CCC74[savedItemID]);
        }
        HuPrcVSleep();
    }

    func_8004CD70_4D970(D_800CC03C_CCC3C);
    func_8004CD70_4D970(D_800CC040_CCC40);
    func_8004CD70_4D970(D_800CC044_CCC44);
    func_8008EED8_8FAD8(win, 0);
    func_8008CCA8_8D8A8(win);
    omDelPrcObj(NULL);
}

void func_8004E484_4F084(s32 arg0) {
    Process* temp_s2;
    Process* temp_v0;

    temp_s2 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(func_8004E1A8_4EDA8, 0x1005, 0, 0);
    temp_v0->user_data = (void*)arg0;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s2, temp_v0);
    HuPrcChildWatch();
}

void func_8004E4FC_4F0FC(void) {
    s8 others[4];
    Vec camera;
    char name1[16];
    char coinText[16];
    char name2[16];
    s32 playerNo = GwSystem.current_player_index;
    GW_PLAYER *player = BoardPlayerGet(-1);
    s32 diceShown;
    s32 count;
    s32 total;
    s32 coins;
    s32 loss;
    s32 i;

    if (gPlayers[playerNo].turn_status != 0) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (i != playerNo && func_80054BB0_557B0(gPlayers[playerNo].cur_chain_index, gPlayers[playerNo].cur_space_index) == func_80054BB0_557B0(gPlayers[i].cur_chain_index, gPlayers[i].cur_space_index)) {
                others[count] = i;
                count++;
            }
        }
        if (count != 0) {
            diceShown = func_80046D2C_4792C(playerNo);
            func_800508E4_514E4(-1, 2);
            func_8005670C_5730C(&camera);
            func_80056B78_57778(&player->player_obj->rot, &camera, &player->player_obj->rot, 8);
            HuPrcSleep(8);
            total = 0;
            for (i = 0; i < count; i++) {
                if (gPlayers[others[i]].coins != 0) {
                    if (gPlayers[others[i]].coins < 20) {
                        coins = gPlayers[others[i]].coins;
                    } else {
                        coins = 20;
                    }
                    name1[0] = 0x18;
                    name1[1] = gPlayers[others[i]].character;
                    name1[2] = 0;
                    sprintf(coinText, "%2d", coins);
                    name2[0] = 0x18;
                    name2[1] = gPlayers[playerNo].character;
                    name2[2] = 0;
                    func_80056368_56F68(-1, 0x1E7, (s32)name1, (s32)coinText, (s32)name2, 0, 0);
                    func_80056144_56D44();
                    func_80056168_56D68();
                    loss = -coins;
                    total += coins;
                    func_800797DC_7A3DC(0xFC, others[i]);
                    func_8004CA14_4D614(others[i], loss);
                    func_800614B4_620B4(others[i], loss);
                    HuPrcSleep(30);
                } else {
                    name1[0] = 0x18;
                    name1[1] = gPlayers[others[i]].character;
                    name1[2] = 0;
                    func_80056368_56F68(-1, 0x1E8, (s32)name1, 0, 0, 0, 0);
                    func_80056144_56D44();
                    func_80056168_56D68();
                }
            }
            if (total != 0) {
                func_8004CA34_4D634(playerNo, total);
                func_800614B4_620B4(playerNo, total);
                HuPrcSleep(30);
            }
            if (diceShown != 0) {
                func_8004655C_4715C(GwSystem.current_player_index);
            }
            func_800508E4_514E4(0, 2);
        }
    }
    if (D_80100028_100C28 == 0) {
        func_8004E89C_4F49C();
    }
}

void func_8004E89C_4F49C(void) {
    s32 curPlayerIndex = GwSystem.current_player_index;
    if (gPlayers[curPlayerIndex].turn_status) {
        D_800DF718_E0318[5]();
        gPlayers[curPlayerIndex].turn_status = 0;
    }
}

void func_8004E904_4F504(void) {
    D_800DF718_E0318[8]();
}

void func_8004E928_4F528(void) {
    D_800DF718_E0318[9]();
}

s32 func_8004E94C_4F54C(void) {
    s32 i;

    if (D_800F8D16_F9916 != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].item == 3) {
            return 1;
        }
    }
    return 0;
}

void func_8004E9A8_4F5A8(void) {
    D_800DF718_E0318[10]();
}

void func_8004E9CC_4F5CC(void) {
    D_800DF718_E0318[12]();
}

void func_8004E9F0_4F5F0(void) {
    if (GwSystem.current_player_index == 4) {
        D_800DF718_E0318[11]();
    }
}

void func_8004EA28_4F628(void) {
    D_800DF718_E0318[13]();
}
