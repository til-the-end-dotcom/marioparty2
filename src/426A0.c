#include "common.h"
#include "game/board.h"
#include "types.h"

typedef struct UnkBoard6 {
    /* 0x00 */ s8 unk_00;
    /* 0x04 */ Object* unk4;
    /* 0x08 */ Process *process;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ Vec unk10;
} UnkBoard6;

typedef struct StarGlowData {
    s16 x;
    s16 y;
} StarGlowData;

static void func_80041C3C_4283C(void);
static void func_8004232C_42F2C(void);
UnkBoard8 *func_8005E688_5F288(s16 arg0, s16 arg1);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);
f32 func_80052E5C_53A5C(void);
void func_800537A0_543A0(Vec2f *arg0);
void func_80061518_62118(void);
void func_80046E94_47A94(s32 arg0);
s32 func_80046D2C_4792C(s32 arg0);
void func_80050E1C_51A1C(void);
void func_800537F8_543F8(Vec *, Vec2f *);
void func_80052E68_53A68(f32 zoom);
u16 func_800536E4_542E4(Vec2f* arg0);
void func_8004655C_4715C(s32 arg0);
void func_80046EFC_47AFC(s32 arg0);
void func_80061584_62184(void);

extern s32 D_800DEFF0_DFBF0;
extern s16 D_800DEFF4_DFBF4;
extern UnkBoard6 D_800DEFF8_DFBF8[32];
extern s16 D_800CB10C_CBD0C[];
extern s16 D_800CB114_CBD14[];
extern s16 D_800DF378_DFF78[];
extern s16 D_800DF380_DFF80[];
extern UnkBoard8* D_800DF388_DFF88[];
extern s16 D_800DF398_DFF98;
extern s32 D_801027B8_1033B8;
extern s16 D_80101330_101F30;
extern s32 D_800CB0B0_CBCB0[];
extern s32 D_800CB11C_CBD1C[];
extern s32 D_800CB134_CBD34[];
extern s16 D_800CB0EC_CBCEC[][4];
extern u16 D_8010163C_10223C[];

void func_80041AA0_426A0(s32 arg0) {
    s32 i;

    D_800DEFF0_DFBF0 = arg0;
    for (i = 0; i < ARRAY_COUNT(D_800DEFF8_DFBF8); i++) {
        D_800DEFF8_DFBF8[i].unk_00 = -1;
    }

    D_800DEFF4_DFBF4 = 0;
}

void func_80041AE4_426E4(void) {
}

s32 func_80041AEC_426EC(s8 arg0, Object* arg1, s16 arg2, s16 arg3) {
    UnkBoard6* temp_v0;

    temp_v0 = &D_800DEFF8_DFBF8[D_800DEFF4_DFBF4++];
    temp_v0->unk_00 = arg0;
    temp_v0->unk4 = arg1;
    temp_v0->unkC = arg2;
    temp_v0->unkE = arg3;
    return D_800DEFF4_DFBF4 - 1;
}

void func_80041B40_42740(s32 arg0) {
    D_800DEFF8_DFBF8[arg0].unk_00 = -1;
}

void func_80041B60_42760(s8 arg0, Vec* arg1, s16 arg2, s16 arg3) {
    UnkBoard6* temp_v1;

    temp_v1 = &D_800DEFF8_DFBF8[D_800DEFF4_DFBF4++];
    temp_v1->unk_00 = arg0;
    temp_v1->unk4 = 0;
    temp_v1->unkC = arg2;
    temp_v1->unkE = arg3;
    func_800B3170_B3D70(&temp_v1->unk10, arg1);
}

static void func_80041BC0_427C0(void) {
    UnkBoard6 *entry;
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(D_800DEFF8_DFBF8); i++) {
        entry = &D_800DEFF8_DFBF8[i];
        if (entry->unk_00 >= 0) {
            if (entry->process != NULL) {
                omDelPrcObj(entry->process);
            }
            entry->process = NULL;
        }
    }
}

static void func_80041C3C_4283C(void) {
    f32 temp_f0;
    f32 var_f20;
    f32 var_f22;
    StarGlowData* temp_s0;
    s32 temp;

    temp_s0 = HuPrcCurrentGet()->user_data;
    var_f20 = 0.0f;
    var_f22 = 0.0f;
    while (1) {
        temp_f0 = func_800B83C0_B8FC0(var_f22);
        temp_f0 = ((temp_f0 < 0.0f)) ? -temp_f0 : temp_f0;

        temp = (s32) (temp_f0 * 255.0f);
        var_f22 += 6.0f;
        
        if (var_f22 > 360.0f) {
            var_f22 -= 360.0f;
        }
        
        func_800824B4_830B4(temp_s0->x, temp_s0->y, 0xFF, temp, 0, 0xC0);

        temp_f0 = func_800B83C0_B8FC0(var_f20);
        temp_f0 = (temp_f0 < 0.0f) ? 0.0f : 0.2f;
        
        var_f20 += 15.0f;
        if (var_f20 > 360.0f) {
            var_f20 -= 360.0f;
        }

        SprScaleSet(temp_s0->x, temp_s0->y, temp_f0 + 1.0f, temp_f0 + 1.0f);
        HuPrcVSleep();        
    }
}

static Process* func_80041DA0_429A0(s16 xPos, s16 yPos) {
    StarGlowData* starGlowData;
    Process* starGlowProc;

    starGlowProc = omAddPrcObj(func_80041C3C_4283C, 0x1005, 0, 0x40);
    starGlowData = HuMemMemoryAlloc(starGlowProc->heap, sizeof(StarGlowData));
    starGlowProc->user_data = starGlowData;
    starGlowData->x = xPos;
    starGlowData->y = yPos;
    return starGlowProc;
}

static void func_80041E0C_42A0C(UnkBoard8* arg0, s16 arg1) {
    Vec sp10;
    f32 vecAngle;

    SprPosSet(arg0->spriteGroup, 0, D_800CB10C_CBD0C[arg1], D_800CB114_CBD14[arg1]);
    SprPosSet(arg0->spriteGroup, 1, D_800CB10C_CBD0C[arg1], D_800CB114_CBD14[arg1]);
    sp10.x = D_800DF378_DFF78[arg1] - D_800CB10C_CBD0C[arg1];
    sp10.y = 0;
    sp10.z = D_800DF380_DFF80[arg1] - D_800CB114_CBD14[arg1];
    vecAngle = func_80042BE0_437E0(&sp10);
    SprScaleSet(arg0->spriteGroup, 0, 0.25f, func_800B1830_B2430((sp10.x * sp10.x) + (sp10.z * sp10.z)) / 32.0f);
    SprRotSet(arg0->spriteGroup, 0, vecAngle);
}

void func_80042120_42D20(void);

void func_80041F3C_42B3C(void) {
    UnkBoard8* temp_s0;
    s32 i;
    void* temp_v0;
    void* temp_v0_2;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        temp_s0 = func_8005E688_5F288(2, 0);
        temp_v0 = DataRead(0xA00B4);
        temp_s0->model[0] = SprAnimRead(temp_v0);
        SprAnimSet(temp_s0->spriteGroup, 0, temp_s0->model[0], 0);
        SprAttrSet(temp_s0->spriteGroup, 0, 0x01001808);
        SprPrioSet(temp_s0->spriteGroup, 0, 2);
        func_800824B4_830B4(temp_s0->spriteGroup, 0, 0, 0, 0xFF, 0x80);
        DataClose(temp_v0);
        temp_v0_2 = DataRead(0xA0018);
        temp_s0->model[1] = SprAnimRead(temp_v0_2);
        SprAnimSet(temp_s0->spriteGroup, 1, temp_s0->model[1], 0);
        SprAttrSet(temp_s0->spriteGroup, 1, 0x01001808);
        SprPrioSet(temp_s0->spriteGroup, 1, 2);
        func_800824B4_830B4(temp_s0->spriteGroup, 1, 0, 0, 0xFF, 0x80);
        DataClose(temp_v0_2);
        func_80041E0C_42A0C(temp_s0, i);
        D_800DF388_DFF88[i] = temp_s0;
    }
}

void func_800420D0_42CD0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_8005E6E4_5F2E4(D_800DF388_DFF88[i]);
    }
}

void func_80042120_42D20(void) {
    UnkBoard8 *entry;
    s16 sel;
    s32 i;
    s16 alpha;
    f32 angle;

    sel = -1;
    angle = 90.0f;

    while (1) {
        //TODO: matching hack
        if (entry->spriteGroup) {
            HuPrcVSleep();
        } else {
            HuPrcVSleep();
        }
        
        if (sel != D_800DF398_DFF98) {
            sel = D_800DF398_DFF98;
            for (i = 0; i < 4; i++) {
                entry = D_800DF388_DFF88[i];
                if (i == sel) {
                    SprPrioSet(entry->spriteGroup, 0, 2);
                    SprPrioSet(entry->spriteGroup, 1, 2);
                } else {
                    func_800824B4_830B4(entry->spriteGroup, 0, 0, 0, 0xFF, 0xA0);
                    func_800824B4_830B4(entry->spriteGroup, 1, 0, 0, 0xFF, 0xFF);
                    SprPrioSet(entry->spriteGroup, 0, 3);
                    SprPrioSet(entry->spriteGroup, 1, 3);
                }
                
                SprAttrReset(entry->spriteGroup, 0, 0x8000);
                SprAttrReset(entry->spriteGroup, 1, 0x8000);
            }
        }

        entry = D_800DF388_DFF88[sel];
        alpha = (func_800B83C0_B8FC0(angle) * 255.0f);
        alpha = (alpha < 0) ? -alpha : alpha;
        
        angle += 6.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
 
        func_800824B4_830B4(entry->spriteGroup, 0, 0xFF, alpha, 0, 0xA0);
        func_800824B4_830B4(entry->spriteGroup, 1, 0xFF, alpha, 0, 0xFF);
    }
}

static void func_8004232C_42F2C(void) {
    Vec2f camPos;
    Vec2f pos;
    s32 padNo;
    s32 savedBack;
    s16 sel;
    Process *lineFlash;
    GW_PLAYER *player;
    UnkBoard6 *entry;
    UnkBoard8 *iconGrp;
    UnkBoard8 *charGrp;
    Unk3 *help0;
    Unk3 *help1;
    f32 savedZoom;
    s16 x;
    s16 y;
    s16 dir;
    s32 i;
    s32 j;
    void *data;

    padNo = (s32)HuPrcCurrentGet()->user_data;
    savedBack = D_801027B8_1033B8;
    sel = 0;
    for (i = 0; i < 4; i++) {
        if (func_8005DCA0_5E8A0(i) != 0) {
            continue;
        }
        if (gPlayers[i].port == padNo) {
            sel = i;
            break;
        }
    }

    D_800DF398_DFF98 = sel;
    savedZoom = func_80052E5C_53A5C();
    func_800537A0_543A0(&camPos);
    InitFadeOut(6, 8);
    HuPrcSleep(8);
    func_80061518_62118();
    func_80046E94_47A94(padNo);
    HuPrcVSleep();
    D_800FDC9C_FE89C = 1;
    D_80101330_101F30 &= ~1;
    func_80046D2C_4792C(GwSystem.current_player_index);
    func_80046E94_47A94(GwSystem.current_player_index);
    if (D_800F8CE4_F98E4.unk_2E != 0) {
        func_800542B8_54EB8(4);
    } else {
        func_800542B8_54EB8(1);
    }
    func_80050E1C_51A1C();
    func_80050E00_51A00(D_800DEFF0_DFBF0);
    iconGrp = func_8005E688_5F288(0x20, 0);

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        func_800537F8_543F8(&GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index))->coords, &pos);
        D_800DF378_DFF78[i] = pos.x;
        D_800DF380_DFF80[i] = pos.y;
    }

    for (i = 0, j = 0; j < ARRAY_COUNT(D_800DEFF8_DFBF8); i++, j++) {
        entry = &D_800DEFF8_DFBF8[j];
        if (entry->unk_00 >= 0) {
            if (D_800F8CE4_F98E4.unk_2E != 0 && entry->unk_00 == 11) {
                data = DataRead(D_800CB0B0_CBCB0[6]);
            } else {
                data = DataRead(D_800CB0B0_CBCB0[entry->unk_00]);
            }
            iconGrp->model[i] = SprAnimRead(data);
            SprAnimSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
            SprAttrSet(iconGrp->spriteGroup, i, 0x01001000);
            if (entry->unk4 != NULL) {
                func_800537F8_543F8(&entry->unk4->coords, &pos);
            } else {
                func_800537F8_543F8(&entry->unk10, &pos);
            }
            x = (s32)pos.x + entry->unkC;
            y = (s32)pos.y + entry->unkE;
            SprPosSet(iconGrp->spriteGroup, i, x, y);
            SprPrioSet(iconGrp->spriteGroup, i, ~y);
            DataClose(data);
            if (entry->unk_00 == 6 || (entry->unk_00 == 11 && D_800F8CE4_F98E4.unk_2E != 0)) {
                i++;
                data = DataRead(0xA00CD);
                iconGrp->model[i] = SprAnimRead(data);
                SprAnimSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
                SprAttrSet(iconGrp->spriteGroup, i, 0x01001808);
                SprPosSet(iconGrp->spriteGroup, i, x, y - 1);
                SprPrioSet(iconGrp->spriteGroup, i, 0xFFFF);
                DataClose(data);
                entry->process = func_80041DA0_429A0(iconGrp->spriteGroup, i);
            }
        }
    }

    func_80041F3C_42B3C();
    lineFlash = omAddPrcObj(func_80042120_42D20, 0x1005, 0, 0);
    charGrp = func_8005E688_5F288(8, 0);

    for (i = 0; i < 4; i++) {
        player = BoardPlayerGet(i);
        data = DataRead(D_800CB11C_CBD1C[player->character]);
        charGrp->model[i] = SprAnimRead(data);
        SprAnimSet(charGrp->spriteGroup, i, charGrp->model[i], 0);
        SprPrioSet(charGrp->spriteGroup, i, 1);
        SprAttrSet(charGrp->spriteGroup, i, 0x01001000);
        SprPosSet(charGrp->spriteGroup, i, D_800CB10C_CBD0C[i] - 30, D_800CB114_CBD14[i]);
        DataClose(data);

        data = DataRead(D_800CB134_CBD34[player->character]);
        charGrp->model[i + 4] = SprAnimRead(data);
        SprAnimSet(charGrp->spriteGroup, i + 4, charGrp->model[i + 4], 0);
        SprPrioSet(charGrp->spriteGroup, i + 4, 1);
        SprAttrSet(charGrp->spriteGroup, i + 4, 0x01001000);
        SprPosSet(charGrp->spriteGroup, i + 4, D_800CB10C_CBD0C[i] + 8, D_800CB114_CBD14[i]);
        DataClose(data);
    }

    func_800794F0_7A0F0(0x60);
    InitFadeIn(6, 8);
    HuPrcSleep(7);
    if (GwSystem.current_board_index == 6) {
        help0 = func_8004CC7C_4D87C(0, 0xBC, 0);
        help1 = func_8004CC7C_4D87C(4, 0xCA, 0);
    } else {
        help0 = func_8004CC7C_4D87C(0, 0x14, 0);
        help1 = func_8004CC7C_4D87C(4, 0x22, 0);
    }

    do {
        u16 pad;

        HuPrcVSleep();
        pad = D_800F6098_F6C98[padNo];
        dir = -((pad & 0x800) == 0);
        if (pad & 0x400) {
            dir = 1;
        }
        if (D_800F6098_F6C98[padNo] & 0x200) {
            dir = 2;
        }
        if (D_800F6098_F6C98[padNo] & 0x100) {
            dir = 3;
        }
        if (dir != -1) {
            sel += D_800CB0EC_CBCEC[sel][dir];
        }
        D_800DF398_DFF98 = sel;
    } while (!(D_8010163C_10223C[padNo] & 0xE010));

    InitFadeOut(6, 8);
    HuPrcSleep(8);
    D_800FDC9C_FE89C = 0;
    func_80050E1C_51A1C();
    func_80050E00_51A00(savedBack);
    func_80052E68_53A68(savedZoom);
    func_800536E4_542E4(&camPos);
    HuPrcVSleep();
    D_80101330_101F30 |= 1;
    func_8004655C_4715C(GwSystem.current_player_index);
    func_80046EFC_47AFC(GwSystem.current_player_index);
    func_8004CD70_4D970(help0);
    func_8004CD70_4D970(help1);
    omDelPrcObj(lineFlash);
    func_8005E6E4_5F2E4(charGrp);
    func_8005E6E4_5F2E4(iconGrp);
    func_800420D0_42CD0();
    func_80041BC0_427C0();
    func_80046EFC_47AFC(padNo);
    func_80061584_62184();
    if (D_800F8CE4_F98E4.unk_2E != 0) {
        func_800542B8_54EB8(3);
    } else {
        func_800542B8_54EB8(0);
    }
    func_800794F0_7A0F0(0x7F);
    InitFadeIn(6, 8);
    HuPrcSleep(8);
    omDelPrcObj(NULL);
}

void func_80042B38_43738(s32 playerPadNo) {
    Process* temp_s1;
    Process* temp_v0;

    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    temp_s1 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(func_8004232C_42F2C, 0x1005, 0, 0);
    temp_v0->user_data = (void*)playerPadNo;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s1, temp_v0);
    HuPrcChildWatch();
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
}
