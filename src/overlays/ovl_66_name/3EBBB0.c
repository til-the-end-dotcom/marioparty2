#include "common.h"
#include "game/board.h"
#include "game/coaster.h"

/* a board space that is replaced once a Mini-Game Coaster flag is set */
typedef struct FlagSpace {
    /* 0x00 */ s16 space;
    /* 0x02 */ u16 flag;
} FlagSpace;

extern s16 D_80106492_3EF842_name_66;
extern Vec D_801064FC_3EF8AC_name_66;
extern Vec D_80106508_3EF8B8_name_66;
extern Vec D_80106514_3EF8C4_name_66;
extern Vec D_80106520_3EF8D0_name_66;
extern Vec D_8010652C_3EF8DC_name_66;
extern Process *D_80106538_3EF8E8_name_66;
extern Process *D_8010653C_3EF8EC_name_66;
extern Object *D_80106540_3EF8F0_name_66;
extern Object *D_80106544_3EF8F4_name_66;
extern Object *D_80106548_3EF8F8_name_66;
extern s32 D_80106458_3EF808_name_66[];
extern UnkBoard8 *D_80106474_3EF824_name_66;
extern CoasterWork D_80106440_3EF7F0_name_66;
extern s16 D_80106494_3EF844_name_66;
extern s32 D_80106270_3EF620_name_66[];
extern u8 D_801063E8_3EF798_name_66[];
extern u8 D_801063EB_3EF79B_name_66[];
extern u8 D_801063EE_3EF79E_name_66[];
extern s16 D_800FD2A6_FDEA6;
extern s16 D_80106496_3EF846_name_66;
extern s16 D_80106498_3EF848_name_66;
extern Object *D_800FA618_FB218;
extern s8 D_8010637A_3EF72A_name_66;
extern s32 D_801064F0_3EF8A0_name_66[];
extern s8 D_80106378_3EF728_name_66;
extern s16 D_8010637E_3EF72E_name_66;
extern s16 D_801063C8_3EF778_name_66[][4];
extern s8 D_801063A8_3EF758_name_66[];
extern u32 *D_800CC8B8_CD4B8[];
extern s32 D_801063B0_3EF760_name_66[];
extern s8 D_8010637C_3EF72C_name_66;
extern s8 D_8010637B_3EF72B_name_66;
extern s32 D_801064A0_3EF850_name_66;
extern s32 D_801064AC_3EF85C_name_66;
extern s8 D_80106379_3EF729_name_66;
extern s32 D_80106234_3EF5E4_name_66[];
extern s32 D_80106470_3EF820_name_66;
extern s16 D_80106294_3EF644_name_66[2];
extern s32 D_8010624C_3EF5FC_name_66[];
extern s16 D_8010627C_3EF62C_name_66[][2];
extern s32 D_80106264_3EF614_name_66[];
extern char D_80106478_3EF828_name_66[];
extern char D_80106480_3EF830_name_66[];
extern char D_80106488_3EF838_name_66[];
extern FlagSpace D_80106220_3EF5D0_name_66[];
extern s32 D_80106490_3EF840_name_66;
extern s32 D_80106360_3EF710_name_66[][2];
extern s32 D_801064A4_3EF854_name_66;
extern s32 D_80106370_3EF720_name_66[];
extern s32 D_801064B0_3EF860_name_66;
extern s32 D_801064B8_3EF868_name_66[];
extern s16 D_80106380_3EF730_name_66[][2];
extern s32 D_801064D0_3EF880_name_66[][4];
extern s16 D_80106388_3EF738_name_66[][4];
extern s32 D_801064C4_3EF874_name_66[];
extern s32 D_8010649C_3EF84C_name_66;
extern event_table_entry D_80106318_3EF6C8_name_66[];

void func_801030B8_3EC468_name_66(s32);
void func_80102CE4_3EC094_name_66(void);
void func_80103274_3EC624_name_66(void);
void func_80105F18_3EF2C8_name_66(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);
void func_8006985C_6A45C(GAMEMES *);
void func_80104EC8_3EE278_name_66(void);
void func_80056188_56D88(s16 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s16 arg7);
void func_80056168_56D68(void);
void func_8007E0C8_7ECC8(CoasterWork *);
void func_801028D0_3EBC80_name_66(void);
void func_8007E018_7EC18(void);
void func_80055F60_56B60(s16 arg0, s32 arg1, s32 arg2);
void func_800744C0_750C0(void);
void func_800740AC_74CAC(void);
s32 func_80075390_75F90(s32);
void func_80103480_3EC830_name_66(void);
void func_800740B8_74CB8(void);
void func_8005AA48_5B648(Object *obj, s32 arg1, s16 model);
s8 func_800734B0_740B0(s16);
void func_8008D9D0_8E5D0(u8 *arg0, s16 arg1);
s16 func_80055A88_56688(s16 arg0, s16 *arg1, s16 arg2);
void func_8008D904_8E504(s16 win_id, u32 arg1, s8 arg2);
void func_80055A38_56638(s32 arg0, s32 arg1);
void func_8007501C_75C1C(void);
Process *func_80056D80_57980(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime);
void func_8005AA98_5B698(s16 arg0);
omObjData* func_800732B0_73EB0(u32 arg0);
UnkBoard8 *func_8005E688_5F288(s32, s32);
s32 func_80057480_58080(s16 x, s16 y, s32 w, s32 h);
void func_80074154_74D54(s32, s32);

void func_80102830_3EBBE0_name_66(void) {
    FlagSpace *entry;

    for (entry = D_80106220_3EF5D0_name_66; entry->space >= 0; entry++) {
        if (func_80075390_75F90(entry->flag)) {
            func_8005521C_55E1C(entry->space, 1);
        }
    }
}

s32 func_8010288C_3EBC3C_name_66(s32 arg0) {
    return D_80106440_3EF7F0_name_66.flags[arg0 / 8] & (1 << (arg0 % 8));
}

void func_801028D0_3EBC80_name_66(void) {
    s16 size[2];
    void *data;
    s32 i;

    D_80106474_3EF824_name_66 = func_8005E688_5F288(1, 0);
    data = DataRead(D_80106234_3EF5E4_name_66[D_80106440_3EF7F0_name_66.character[0]]);
    D_80106474_3EF824_name_66->model[0] = SprAnimRead(data);
    SprAnimSet(D_80106474_3EF824_name_66->spriteGroup, 0, D_80106474_3EF824_name_66->model[0], 0);
    SprPrioSet(D_80106474_3EF824_name_66->spriteGroup, 0, 16);
    SprAttrSet(D_80106474_3EF824_name_66->spriteGroup, 0, 0x1000);
    SprPosSet(D_80106474_3EF824_name_66->spriteGroup, 0, 62, 95);
    DataClose(data);
    D_80106470_3EF820_name_66 = func_80057480_58080(D_80106294_3EF644_name_66[0], D_80106294_3EF644_name_66[1], 24, 5);
    for (i = 0; i < 4; i++) {
        func_8008DACC_8E6CC(1, size, D_8010624C_3EF5FC_name_66[i]);
        D_80106458_3EF808_name_66[i] = func_800888A8_894A8(D_8010627C_3EF62C_name_66[i][0], D_8010627C_3EF62C_name_66[i][1], size[0], size[1], 0, 0);
        func_80089B2C_8A72C(D_80106458_3EF808_name_66[i], 0);
        func_80089A48_8A648(D_80106458_3EF808_name_66[i], 0);
        func_800890CC_89CCC(D_80106458_3EF808_name_66[i], D_8010624C_3EF5FC_name_66[i], -1, -1);
    }
    i = 4;
    func_8008DACC_8E6CC(1, size, D_80106264_3EF614_name_66[D_80106440_3EF7F0_name_66.difficulty]);
    D_80106458_3EF808_name_66[i] = func_800888A8_894A8(D_8010627C_3EF62C_name_66[i][0], D_8010627C_3EF62C_name_66[i][1], size[0], size[1], 0, 0);
    func_80089B2C_8A72C(D_80106458_3EF808_name_66[i], 0);
    func_80089A48_8A648(D_80106458_3EF808_name_66[i], 0);
    func_800890CC_89CCC(D_80106458_3EF808_name_66[i], D_80106264_3EF614_name_66[D_80106440_3EF7F0_name_66.difficulty], -1, -1);
    sprintf(D_80106478_3EF828_name_66, "%2d", D_80106440_3EF7F0_name_66.minigame);
    func_8008D974_8E574((u32)D_80106478_3EF828_name_66, 0);
    sprintf(D_80106480_3EF830_name_66, "%2d", D_80106440_3EF7F0_name_66.lives);
    func_8008D974_8E574((u32)D_80106480_3EF830_name_66, 1);
    sprintf(D_80106488_3EF838_name_66, "%2d", D_80106440_3EF7F0_name_66.coins);
    func_8008D974_8E574((u32)D_80106488_3EF838_name_66, 2);
    i = 5;
    func_8008DACC_8E6CC(1, size, D_8010624C_3EF5FC_name_66[i]);
    D_80106458_3EF808_name_66[i] = func_800888A8_894A8(D_8010627C_3EF62C_name_66[i][0], D_8010627C_3EF62C_name_66[i][1], size[0], size[1] * 2, 0, 0);
    D_800F920C_F9E0C[D_80106458_3EF808_name_66[i]].unk28 = 18;
    func_80089B2C_8A72C(D_80106458_3EF808_name_66[i], 0);
    func_80089A48_8A648(D_80106458_3EF808_name_66[i], 0);
    func_80089308_89F08(D_80106458_3EF808_name_66[i], (u32)D_80106478_3EF828_name_66, 0);
    func_80089308_89F08(D_80106458_3EF808_name_66[i], (u32)D_80106480_3EF830_name_66, 1);
    func_80089308_89F08(D_80106458_3EF808_name_66[i], (u32)D_80106488_3EF838_name_66, 2);
    func_800890CC_89CCC(D_80106458_3EF808_name_66[i], D_8010624C_3EF5FC_name_66[i], -1, -1);
}

void func_80102C88_3EC038_name_66(void) {
    s32 *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_80106458_3EF808_name_66[i];
        func_8008CCA8_8D8A8(*win);
    }
    func_8005E6E4_5F2E4(D_80106474_3EF824_name_66);
}

void func_80102CE4_3EC094_name_66(void) {
    char str[8];
    s32 choice;

retry:
    sprintf(str, "%d", D_800FD8A8_FE4A8.world + 1);
    func_80056188_56D88(41, 0x5CD, (s32)str, 0, 0, 0, 0, 170);
    choice = func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
    func_80056144_56D44();
    func_80056168_56D68();
    HuPrcVSleep();
    if (choice == 0) {
        func_8007E0C8_7ECC8(&D_80106440_3EF7F0_name_66);
        if (func_8010288C_3EBC3C_name_66(0)) {
            func_801028D0_3EBC80_name_66();
            sprintf(str, "%d", D_80106440_3EF7F0_name_66.world + 1);
            func_80056188_56D88(41, 0x5CF, (s32)str, 0, 0, 0, 0, 170);
            choice = func_8008BB48_8C748(D_800F9052_F9C52, 0, 0);
            func_80056144_56D44();
            func_80056168_56D68();
            HuPrcVSleep();
            func_80102C88_3EC038_name_66();
            if (choice != 0) {
                goto retry;
            }
        }
        func_800753D4_75FD4(0);
        _ClearFlag(0);
        func_8007E018_7EC18();
        func_8007E0C8_7ECC8(&D_80106440_3EF7F0_name_66);
        func_801028D0_3EBC80_name_66();
        func_80056188_56D88(41, 0x5D0, 0, 0, 0, 0, 0, 170);
        choice = func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
        func_80056144_56D44();
        func_80056168_56D68();
        func_80102C88_3EC038_name_66();
        if (choice == 1) {
            func_80055F60_56B60(41, 0x5D1, 170);
            func_800794A8_7A0A8(90);
            InitFadeOut(0, 16);
            HuPrcSleep(17);
            func_800744C0_750C0();
            func_800740AC_74CAC();
            omOvlReturnEx(1);
            omOvlKill();
            HuPrcVSleep();
        }
    } else {
        func_80056188_56D88(41, 0x5CE, 0, 0, 0, 0, 0, 170);
        choice = func_8008BB48_8C748(D_800F9052_F9C52, 0, 0);
        func_80056144_56D44();
        func_80056168_56D68();
        if (choice != 0) {
            goto retry;
        }
    }
    if (D_800FD8A8_FE4A8.difficulty == 0 && D_800FD8A8_FE4A8.world == 2) {
        func_80055F60_56B60(41, 0x5D3, 170);
    } else if (D_800FD8A8_FE4A8.difficulty == 1 && D_800FD8A8_FE4A8.world == 5) {
        func_80055F60_56B60(41, 0x5D5, 170);
    } else if (D_800FD8A8_FE4A8.difficulty == 2 && D_800FD8A8_FE4A8.world == 7) {
        func_80055F60_56B60(41, 0x5D7, 170);
    } else if (D_800FD8A8_FE4A8.difficulty == 2 && D_800FD8A8_FE4A8.world == 8 && !func_80075390_75F90(8)) {
        func_80055F60_56B60(41, 0x5D8, 170);
    } else if (D_800FD8A8_FE4A8.difficulty == 2 && D_800FD8A8_FE4A8.world == 8 && func_80075390_75F90(8)) {
        str[0] = 24;
        str[1] = gPlayers[0].character;
        str[2] = 0;
        func_80056188_56D88(41, 0x5D9, (s32)str, 0, 0, 0, 0, 170);
        func_80056144_56D44();
        func_80056168_56D68();
    } else {
        func_80055F60_56B60(41, D_80106270_3EF620_name_66[D_800FD8A8_FE4A8.difficulty], 170);
    }
}

void func_801030B8_3EC468_name_66(s32 arg0) {
    s16 size[2];
    s32 name;
    s16 win;

    if (!func_80075390_75F90(arg0 + 9)) {
        name = func_800734B0_740B0(arg0) + 0x3D8;
        func_8008D9D0_8E5D0((u8 *)name, 0);
        func_8008DACC_8E6CC(1, size, 0x5C5);
        win = func_80055A88_56688(-1, size, 170);
        D_800F9052_F9C52 = win;
        func_8008D904_8E504(win, name, 0);
        func_800890CC_89CCC(win, 0x5C5, -1, -1);
        func_8008E978_8F578(win);
        func_80055A38_56638(win, GwSystem.current_player_index);
        while (1) {
            if (D_8010163C_10223C[gPlayers[0].port] & 0x8000) {
                break;
            }
            HuPrcVSleep();
        }
        func_80056144_56D44();
        func_80056168_56D68();
        func_8007501C_75C1C();
    }
}

void func_801031D0_3EC580_name_66(void) {
    D_800FD8A8_FE4A8.world = 2;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x66, 1, 0x192);
}

void func_8010320C_3EC5BC_name_66(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 2, 0);
    func_80075424_76024(18);
    func_80075424_76024(19);
    func_80075424_76024(20);
    func_80075424_76024(21);
    func_800753D4_75FD4(17);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

void func_80103274_3EC624_name_66(void) {
    omInitObjMan(80, 40);
    func_80020070_20C70(2);
    func_80026D28_27928(1);
    func_80026DAC_279AC(0, 120, 120, 120);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, -100.0f, 100.0f, 300.0f);
    func_80074154_74D54(49, 73);
    func_8005568C_5628C(D_80106318_3EF6C8_name_66);
    func_80102830_3EBBE0_name_66();
}

void func_80103300_3EC6B0_name_66(void) {
    func_80103274_3EC624_name_66();
    func_80074DB8_759B8(0);
    PlayMusic(74);
}

void func_8010332C_3EC6DC_name_66(void) {
    func_80073410_74010(9);
    func_801030B8_3EC468_name_66(9);
}

void func_80103350_3EC700_name_66(void) {
    func_80073410_74010(10);
    func_801030B8_3EC468_name_66(10);
}

void func_80103374_3EC724_name_66(void) {
    func_80073410_74010(11);
    func_801030B8_3EC468_name_66(11);
}

void func_80103398_3EC748_name_66(void) {
    func_80073410_74010(12);
    func_801030B8_3EC468_name_66(12);
}

void func_801033BC_3EC76C_name_66(void) {
    func_80073410_74010(-2);
    func_80102CE4_3EC094_name_66();
}

void func_801033E0_3EC790_name_66(void) {
    if (D_800FD8A8_FE4A8.difficulty == 0) {
        func_8007959C_7A19C(286);
        func_8005600C_56C0C(41, 0x5CB);
        func_8005734C_57F4C(CUR_PLAYER, 1, 0);
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 0, 0);
    }
}

void func_80103430_3EC7E0_name_66(void) {
    func_80074FAC_75BAC(8, 0, 1, 0);
}

void func_80103458_3EC808_name_66(void) {
    func_80074FAC_75BAC(3, 0, 1, 1);
}

void func_80103480_3EC830_name_66(void) {
    s16 digitCount[2];
    s16 digits[2][4];
    s16 value[2];
    void *data;
    s16 i;
    s16 j;
    s16 member;
    s32 group;

    D_80106490_3EF840_name_66 = func_800888A8_894A8(0, 0, 320, 240, 0, 4);
    func_80089B2C_8A72C(D_80106490_3EF840_name_66, 200);
    func_8008D530_8E130(D_80106490_3EF840_name_66, 0, 0, 0);
    D_801064A0_3EF850_name_66 = SprCreate(3, 5);
    SprPosSet(D_801064A0_3EF850_name_66, 0, 0, 0);
    data = DataRead(D_80106360_3EF710_name_66[D_80106494_3EF844_name_66][0]);
    D_801064A4_3EF854_name_66 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_801064A0_3EF850_name_66, 1, D_801064A4_3EF854_name_66, 0);
    func_8008225C_82E5C(D_801064A0_3EF850_name_66, 1, 1);
    SprPrioSet(D_801064A0_3EF850_name_66, 1, 16);
    SprAttrSet(D_801064A0_3EF850_name_66, 1, 0x9000);
    SprPosSet(D_801064A0_3EF850_name_66, 1, 160, 170);
    func_8008221C_82E1C(D_801064A0_3EF850_name_66, 1, 0.0f);
    D_801064AC_3EF85C_name_66 = SprCreate(3, 5);
    SprPosSet(D_801064AC_3EF85C_name_66, 0, 0, 0);
    data = DataRead(D_80106370_3EF720_name_66[0]);
    D_801064B0_3EF860_name_66 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_801064AC_3EF85C_name_66, 1, D_801064B0_3EF860_name_66, 0);
    func_8008225C_82E5C(D_801064AC_3EF85C_name_66, 1, 1);
    SprPrioSet(D_801064AC_3EF85C_name_66, 1, 16);
    SprAttrSet(D_801064AC_3EF85C_name_66, 1, 0x9000);
    SprPosSet(D_801064AC_3EF85C_name_66, 1, 160, 160);
    func_8008221C_82E1C(D_801064A0_3EF850_name_66, 1, 0.0f);
    value[0] = D_800FD8A8_FE4A8.lives - D_80106498_3EF848_name_66;
    value[1] = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;
    for (i = 0; i < 2; i++) {
        digits[i][0] = ABS(value[i]) / 1000;
        digits[i][1] = (ABS(value[i]) - digits[i][0] * 1000) / 100;
        digits[i][2] = (ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100) / 10;
        digits[i][3] = ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100 - digits[i][2] * 10;
        digitCount[i] = 0;
        if (ABS(value[i]) >= 10) {
            digitCount[i] = 1;
        }
        if (ABS(value[i]) >= 100) {
            digitCount[i] = 2;
        }
        if (ABS(value[i]) >= 1000) {
            digitCount[i] = 3;
        }
    }
    for (i = 0; i < 2; i++) {
        member = 0;
        group = SprCreate(7, 5);
        D_801064F0_3EF8A0_name_66[i] = group;
        if (i != 0) {
            if (value[i] >= 0) {
                data = DataRead(0xD0005);
            } else {
                data = DataRead(0xD0004);
            }
        } else {
            data = DataRead(0xD0004);
        }
        D_801064B8_3EF868_name_66[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, D_801064B8_3EF868_name_66[i], 0);
        func_800824F4_830F4(group, member, -1);
        SprAttrSet(group, member, 0x8000);
        SprPosSet(group, member, D_80106380_3EF730_name_66[i][0], D_80106380_3EF730_name_66[i][1]);
        member++;
        SprAnimSet(group, member, D_801064B8_3EF868_name_66[i], 0);
        func_8008225C_82E5C(group, member, 1);
        SprPrioSet(group, member, 15);
        SprAttrSet(group, member, 0x9000);
        SprPosSet(group, member, 0, 0);
        func_800824F4_830F4(group, member, 0);
        member++;
        for (j = 0; j < 4; j++) {
            data = DataRead(0xC000D);
            D_801064D0_3EF880_name_66[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(group, member, D_801064D0_3EF880_name_66[i][j], 0);
            func_8008225C_82E5C(group, member, 1);
            SprPrioSet(group, member, 14);
            SprAttrSet(group, member, 0x9000);
            func_800822A8_82EA8(group, member, digits[i][j], 0);
            func_800824F4_830F4(group, member, 0);
            func_8008221C_82E1C(group, member, 0.0f);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[0]][j], 2);
                } else {
                    SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[i]][j] + 4, 2);
                }
            } else if (D_80106494_3EF844_name_66 == 0) {
                if (value[i] == 0) {
                    SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[i]][j], 2);
                } else {
                    SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[i]][j] + 4, 2);
                }
            } else {
                func_80082450_83050(group, member, 255, 0, 0);
                SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[i]][j], 2);
            }
            member++;
        }
        data = DataRead(0xC000D);
        D_801064C4_3EF874_name_66[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, D_801064C4_3EF874_name_66[i], 0);
        func_8008225C_82E5C(group, member, 1);
        SprPrioSet(group, member, 14);
        SprAttrSet(group, member, 0x9000);
        func_800824F4_830F4(group, member, 0);
        func_8008221C_82E1C(group, member, 0.0f);
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(group, member, -1000, 2);
                func_800822A8_82EA8(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(group, member, 11, 0);
                } else {
                    func_800822A8_82EA8(group, member, 12, 0);
                }
                SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (D_80106494_3EF844_name_66 == 0) {
            if (value[i] == 0) {
                SprPosSet(group, member, -1000, 2);
                func_800822A8_82EA8(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(group, member, 11, 0);
                } else {
                    func_800822A8_82EA8(group, member, 12, 0);
                }
                SprPosSet(group, member, D_80106388_3EF738_name_66[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(group, member, -1000, 2);
            func_800822A8_82EA8(group, member, 10, 0);
        }
    }
    group = SprCreate(7, 5);
    D_801064F0_3EF8A0_name_66[2] = group;
    data = DataRead(0xD0005);
    D_801064B8_3EF868_name_66[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, D_801064B8_3EF868_name_66[2], 0);
    func_800824F4_830F4(group, 0, -1);
    SprAttrSet(group, 0, 0x8000);
    SprPosSet(group, 0, D_80106380_3EF730_name_66[0][0], D_80106380_3EF730_name_66[0][1]);
    SprAnimSet(group, 1, D_801064B8_3EF868_name_66[2], 0);
    func_8008225C_82E5C(group, 1, 1);
    SprPrioSet(group, 1, 15);
    SprAttrSet(group, 1, 0x9000);
    SprPosSet(group, 1, 0, 0);
    func_800824F4_830F4(group, 1, 0);
    data = DataRead(0xD0006);
    D_8010649C_3EF84C_name_66 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 2, D_8010649C_3EF84C_name_66, 0);
    func_8008225C_82E5C(group, 2, 1);
    SprPrioSet(group, 2, 14);
    SprAttrSet(group, 2, 0x9000);
    func_800824F4_830F4(group, 2, 0);
    SprPosSet(group, 2, 0, 2);
}

void func_80104244_3ED5F4_name_66(void) {
    func_8008CCA8_8D8A8(D_80106492_3EF842_name_66);
}

void func_80104264_3ED614_name_66(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_801064FC_3EF8AC_name_66, &D_80106508_3EF8B8_name_66, &D_80106514_3EF8C4_name_66);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106520_3EF8D0_name_66, &D_8010652C_3EF8DC_name_66);
}

void func_801042CC_3ED67C_name_66(void) {
    while (1) {
        func_80104264_3ED614_name_66();
        HuPrcVSleep();
    }
}

void func_801042F8_3ED6A8_name_66(void) {
    Vec pos;
    Process *proc;

    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_800B3160_B3D60(&pos, 0.0f, 0.0f, 0.0f);
    proc = func_80056D80_57980(&D_80106548_3EF8F8_name_66->coords, &pos, &D_80106548_3EF8F8_name_66->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    func_80029E80_2AA80(D_80106548_3EF8F8_name_66->omObj1->model[0], 2, 1);
    func_800B3160_B3D60(&D_80106540_3EF8F0_name_66->coords, -6.27895f, 19.16755f, 0.0f);
    func_800B3160_B3D60(&D_80106544_3EF8F4_name_66->coords, 5.623f, 19.16755f, 0.0f);
    HuPrcVSleep();
    func_8005AA98_5B698(D_80106540_3EF8F0_name_66->omObj1->model[0]);
    func_8005AA98_5B698(D_80106544_3EF8F4_name_66->omObj1->model[0]);
    HuPrcVSleep();
    func_8005670C_5730C(&pos);
    proc = func_80056B78_57778(&D_80106540_3EF8F0_name_66->rot, &pos, &D_80106540_3EF8F0_name_66->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = func_80056B78_57778(&D_80106544_3EF8F4_name_66->rot, &pos, &D_80106544_3EF8F4_name_66->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    if (D_80106494_3EF844_name_66 == 0) {
        func_80044494_45094(D_80106540_3EF8F0_name_66, 6, 0);
        func_80044494_45094(D_80106544_3EF8F4_name_66, 6, 0);
        func_800732B0_73EB0(D_801063B0_3EF760_name_66[D_800FD8A8_FE4A8.character[0]] | 0x54);
    } else {
        func_80044494_45094(D_80106540_3EF8F0_name_66, 3, 0);
        func_80044494_45094(D_80106544_3EF8F4_name_66, 3, 0);
    }
    while (1) {
        if (D_8010637C_3EF72C_name_66 != 0) {
            func_80044494_45094(D_80106540_3EF8F0_name_66, 5, 0);
            func_80044494_45094(D_80106544_3EF8F4_name_66, 5, 0);
            HuPrcSleep(30);
            break;
        }
        if (D_8010637B_3EF72B_name_66 != 0) {
            break;
        }
        HuPrcVSleep();
    }
    func_80044530_45130(D_80106540_3EF8F0_name_66, -1, 0, 10, 2);
    func_80044530_45130(D_80106544_3EF8F4_name_66, -1, 0, 10, 2);
    func_800B3160_B3D60(&pos, -1.0f, 0.0f, 0.0f);
    proc = func_80056B78_57778(&D_80106540_3EF8F0_name_66->rot, &pos, &D_80106540_3EF8F0_name_66->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = func_80056B78_57778(&D_80106544_3EF8F4_name_66->rot, &pos, &D_80106544_3EF8F4_name_66->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    func_8005AA48_5B648(D_80106548_3EF8F8_name_66, "point1", D_80106540_3EF8F0_name_66->omObj1->model[0]);
    func_8005AA48_5B648(D_80106548_3EF8F8_name_66, "point2", D_80106544_3EF8F4_name_66->omObj1->model[0]);
    func_80029E80_2AA80(D_80106548_3EF8F8_name_66->omObj1->model[0], 1, 2);
    func_800B3160_B3D60(&pos, -100.0f, 0.0f, 0.0f);
    proc = func_80056D80_57980(&D_80106548_3EF8F8_name_66->coords, &pos, &D_80106548_3EF8F8_name_66->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    while (1) {
        HuPrcVSleep();
    }
}

void func_801046F8_3EDAA8_name_66(void) {
    D_80106538_3EF8E8_name_66 = omAddPrcObj(func_801042CC_3ED67C_name_66, 0x4000, 0, 0);
    D_801064FC_3EF8AC_name_66.x = 0.0f;
    D_801064FC_3EF8AC_name_66.y = 250.0f;
    D_801064FC_3EF8AC_name_66.z = 200.0f;
    D_80106508_3EF8B8_name_66.x = 0.0f;
    D_80106508_3EF8B8_name_66.y = 0.0f;
    D_80106508_3EF8B8_name_66.z = 0.0f;
    D_80106514_3EF8C4_name_66.x = 0.0f;
    D_80106514_3EF8C4_name_66.y = 1.0f;
    D_80106514_3EF8C4_name_66.z = 0.0f;
    D_80106520_3EF8D0_name_66.x = 1280.0f;
    D_80106520_3EF8D0_name_66.y = 960.0f;
    D_80106520_3EF8D0_name_66.z = 511.0f;
    D_8010652C_3EF8DC_name_66.x = 640.0f;
    D_8010652C_3EF8DC_name_66.y = 480.0f;
    D_8010652C_3EF8DC_name_66.z = 511.5f;
    func_80104264_3ED614_name_66();
    D_80106548_3EF8F8_name_66 = func_80043510_44110(170, NULL);
    func_800B3160_B3D60(&D_80106548_3EF8F8_name_66->rot, -1.0f, 0.0f, 0.0f);
    func_800B3160_B3D60(&D_80106548_3EF8F8_name_66->coords, 100.0f, 0.0f, 0.0f);
    D_80106548_3EF8F8_name_66->flags |= 1;
    func_80029EDC_2AADC(D_80106548_3EF8F8_name_66->omObj1->model[0], 2);
    D_80106540_3EF8F0_name_66 = func_80043510_44110(D_801063A8_3EF758_name_66[D_800FD8A8_FE4A8.character[0]], D_800CC8B8_CD4B8[D_800FD8A8_FE4A8.character[0]]);
    func_800B3160_B3D60(&D_80106540_3EF8F0_name_66->rot, -1.0f, 0.0f, 0.0f);
    D_80106540_3EF8F0_name_66->flags |= 1;
    func_80029EDC_2AADC(D_80106540_3EF8F0_name_66->omObj1->model[0], 2);
    D_80106544_3EF8F4_name_66 = func_80043510_44110(D_801063A8_3EF758_name_66[D_800FD8A8_FE4A8.character[1]], D_800CC8B8_CD4B8[D_800FD8A8_FE4A8.character[1]]);
    func_800B3160_B3D60(&D_80106544_3EF8F4_name_66->rot, -1.0f, 0.0f, 0.0f);
    D_80106544_3EF8F4_name_66->flags |= 1;
    func_80029EDC_2AADC(D_80106544_3EF8F4_name_66->omObj1->model[0], 2);
    func_8005AA48_5B648(D_80106548_3EF8F8_name_66, "point1", D_80106540_3EF8F0_name_66->omObj1->model[0]);
    func_8005AA48_5B648(D_80106548_3EF8F8_name_66, "point2", D_80106544_3EF8F4_name_66->omObj1->model[0]);
    D_8010653C_3EF8EC_name_66 = omAddPrcObj(func_801042F8_3ED6A8_name_66, 0x4000, 0, 0);
}

void func_801049C4_3EDD74_name_66(void) {
    omDelPrcObj(D_80106538_3EF8E8_name_66);
    omDelPrcObj(D_8010653C_3EF8EC_name_66);
    func_8004430C_44F0C(D_80106540_3EF8F0_name_66);
    func_8004430C_44F0C(D_80106544_3EF8F4_name_66);
    func_8004430C_44F0C(D_80106548_3EF8F8_name_66);
}

void func_80104A14_3EDDC4_name_66(void) {
    switch (D_80106494_3EF844_name_66) {
    case 0:
        HuPrcSleep(12);
        break;
    case 1:
        HuPrcSleep(12);
        func_80079718_7A318(252, D_800FD8A8_FE4A8.character[0]);
        break;
    }
    while (1) {
        HuPrcVSleep();
    }
}

void func_80104A80_3EDE30_name_66(s8 arg0) {
    s32 index = arg0;
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(D_801064F0_3EF8A0_name_66[index], i + 1, 0x8000);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(D_801064F0_3EF8A0_name_66[index], i + 1, scale, scale);
        }
        if (D_80106378_3EF728_name_66 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(D_801064F0_3EF8A0_name_66[index], i + 1, 1.0f, 1.0f);
    }
}

void func_80104BC8_3EDF78_name_66(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(D_801064F0_3EF8A0_name_66[0], i + 1, 0x8000);
        SprAttrReset(D_801064F0_3EF8A0_name_66[1], i + 1, 0x8000);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(D_801064F0_3EF8A0_name_66[0], i + 1, scale, scale);
            SprScaleSet(D_801064F0_3EF8A0_name_66[1], i + 1, scale, scale);
        }
        if (D_80106378_3EF728_name_66 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(D_801064F0_3EF8A0_name_66[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(D_801064F0_3EF8A0_name_66[1], i + 1, 1.0f, 1.0f);
    }
}

void func_80104D48_3EE0F8_name_66(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprScaleSet(D_801064F0_3EF8A0_name_66[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(D_801064F0_3EF8A0_name_66[1], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(D_801064F0_3EF8A0_name_66[0], i + 1, scale, scale);
            SprScaleSet(D_801064F0_3EF8A0_name_66[1], i + 1, scale, scale);
        }
        if (D_80106378_3EF728_name_66 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprAttrSet(D_801064F0_3EF8A0_name_66[0], i + 1, 0x8000);
        SprAttrSet(D_801064F0_3EF8A0_name_66[1], i + 1, 0x8000);
    }
}

void func_80104EC8_3EE278_name_66(void) {
    s16 value[4];
    s16 digitCount[4];
    s16 digits[4][4];
    s32 i;
    s32 j;
    s16 member;

    value[0] = D_800FD8A8_FE4A8.lives - D_80106498_3EF848_name_66;
    if (D_800FD8A8_FE4A8.winStreak > 0) {
        value[1] = (gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus) * D_800FD8A8_FE4A8.winStreak - D_8010637E_3EF72E_name_66;
    } else {
        value[1] = gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus - D_8010637E_3EF72E_name_66;
    }
    for (i = 0; i < 2; i++) {
        digits[i][0] = ABS(value[i]) / 1000;
        digits[i][1] = (ABS(value[i]) - digits[i][0] * 1000) / 100;
        digits[i][2] = (ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100) / 10;
        digits[i][3] = ABS(value[i]) - digits[i][0] * 1000 - digits[i][1] * 100 - digits[i][2] * 10;
        digitCount[i] = 0;
        if (ABS(value[i]) >= 10) {
            digitCount[i] = 1;
        }
        if (ABS(value[i]) >= 100) {
            digitCount[i] = 2;
        }
        if (ABS(value[i]) >= 1000) {
            digitCount[i] = 3;
        }
    }
    for (i = 0; i < 2; i++) {
        member = 2;
        for (j = 0; j < 4; j++) {
            func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, digits[i][j], 0);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(D_801064F0_3EF8A0_name_66[0], member, D_801063C8_3EF778_name_66[digitCount[0]][j], 2);
                } else {
                    SprPosSet(D_801064F0_3EF8A0_name_66[i], member, D_801063C8_3EF778_name_66[digitCount[i]][j] + 4, 2);
                }
            } else if (D_80106494_3EF844_name_66 == 0) {
                if (value[i] == 0) {
                    SprPosSet(D_801064F0_3EF8A0_name_66[i], member, D_801063C8_3EF778_name_66[digitCount[i]][j], 2);
                } else {
                    SprPosSet(D_801064F0_3EF8A0_name_66[i], member, D_801063C8_3EF778_name_66[digitCount[i]][j] + 4, 2);
                }
            } else {
                SprPosSet(D_801064F0_3EF8A0_name_66[i], member, D_801063C8_3EF778_name_66[digitCount[i]][j], 2);
            }
            member++;
        }
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(D_801064F0_3EF8A0_name_66[0], member, -1000, -2);
                func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[0], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, 11, 0);
                } else {
                    func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, 12, 0);
                }
                SprPosSet(D_801064F0_3EF8A0_name_66[i], member, D_801063C8_3EF778_name_66[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (D_80106494_3EF844_name_66 == 0) {
            if (value[i] == 0) {
                SprPosSet(D_801064F0_3EF8A0_name_66[i], member, -1000, -2);
                func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, 11, 0);
                } else {
                    func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, 12, 0);
                }
                SprPosSet(D_801064F0_3EF8A0_name_66[i], member, D_801063C8_3EF778_name_66[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(D_801064F0_3EF8A0_name_66[i], member, -1000, -2);
            func_800822A8_82EA8(D_801064F0_3EF8A0_name_66[i], member, 10, 0);
        }
    }
}

void func_80105550_3EE900_name_66(void) {
    s16 coins;
    s32 step;
    s8 count;

    coins = (gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg) * D_800FD8A8_FE4A8.winStreak;
    if (coins < 31) {
        step = (coins < 0) ? -1 : 1;
    } else if (coins >= 0) {
        step = 2;
        if (coins >= 100) {
            step = 4;
        }
    } else {
        step = coins / 30.0f - 0.5f;
    }
    count = 0;
    while (coins > D_8010637E_3EF72E_name_66) {
        D_8010637E_3EF72E_name_66 += step;
        if (coins <= D_8010637E_3EF72E_name_66) {
            D_800FD8A8_FE4A8.coins += step - (D_8010637E_3EF72E_name_66 - coins);
            D_8010637E_3EF72E_name_66 = coins;
            break;
        }
        D_800FD8A8_FE4A8.coins = step + D_800FD8A8_FE4A8.coins;
        if (D_800FD8A8_FE4A8.coins >= 100) {
            if (D_800FD8A8_FE4A8.lives >= 99) {
                D_800FD8A8_FE4A8.coins = 99;
                D_800FD8A8_FE4A8.lives = 99;
            } else {
                D_800FD8A8_FE4A8.coins -= 100;
                if (++D_800FD8A8_FE4A8.lives >= 100) {
                    D_800FD8A8_FE4A8.lives = 99;
                }
                func_80104A80_3EDE30_name_66(2);
                func_8007959C_7A19C(24);
            }
        }
        if (coins > 0) {
            if (count < 2) {
                func_8007959C_7A19C(9);
            }
            if (++count >= 3) {
                count = 0;
            }
        }
        func_80104EC8_3EE278_name_66();
        HuPrcVSleep();
    }
    if (D_800FD8A8_FE4A8.coins >= 100) {
        if (D_800FD8A8_FE4A8.lives >= 99) {
            D_800FD8A8_FE4A8.coins = 99;
            D_800FD8A8_FE4A8.lives = 99;
        } else {
            D_800FD8A8_FE4A8.coins -= 100;
            if (++D_800FD8A8_FE4A8.lives >= 100) {
                D_800FD8A8_FE4A8.lives = 99;
            }
            func_8007959C_7A19C(24);
            func_80104A80_3EDE30_name_66(2);
        }
    }
    func_80104EC8_3EE278_name_66();
}

void func_80105828_3EEBD8_name_66(void) {
    s16 size[2];
    s32 win;
    s8 choice;

    SprAttrSet(D_801064A0_3EF850_name_66, 1, 0x8000);
    HuPrcSleep(30);
    PlayMusic(20);
    SprAttrReset(D_801064AC_3EF85C_name_66, 1, 0x8000);
    func_8008DACC_8E6CC(1, size, 0x5E2);
    win = func_800888A8_894A8(160 - size[0] / 2, 170, size[0], size[1], 0, 0);
    func_800890CC_89CCC(win, 0x5E2, -1, -1);
    func_80089B2C_8A72C(win, 0);
    func_800890CC_89CCC(win, 0x5E2, -1, -1);
    func_80089A48_8A648(win, 0);
    while (func_8008BA30_8C630(win)) {
        HuPrcVSleep();
    }
    func_8008D59C_8E19C(win, 1);
    func_8008D07C_8DC7C(-1, 0, 0, 0);
    choice = func_8008BB48_8C748(win, 0, 1);
    if (choice == 0) {
        D_8010637C_3EF72C_name_66 = 1;
        HuPrcSleep(30);
    }
    D_8010637A_3EF72A_name_66 = choice;
    D_80106379_3EF729_name_66 = 1;
}

void func_801059A8_3EED58_name_66(void) {
    s16 size[2];
    char str[8];
    GAMEMES mesX;
    GAMEMES mesCount;
    s16 win;

    if (D_800FD8A8_FE4A8.winStreak >= 2) {
        sprintf(str, "%d", D_800FD8A8_FE4A8.winStreak);
        func_8008D974_8E574((u32)str, 0);
        func_8008DACC_8E6CC(1, size, 0x5E3);
        win = func_800888A8_894A8(260 - size[0] / 2, 80, size[0], size[1], 0, 0);
        func_80089308_89F08(win, (u32)str, 0);
        func_800890CC_89CCC(win, 0x5E3, -1, -1);
        func_80089B2C_8A72C(win, 0);
        func_80089A48_8A648(win, 0);
        func_8007959C_7A19C(0x355);
        HuPrcSleep(25);
        func_8008CCA8_8D8A8(win);
        func_8006A608_6B208(&mesX, "X", 0, -1, -1);
        SprPosSet(mesX.strGId[0], 0, 250, 70);
        func_8006A608_6B208(&mesCount, str, 0, -1, -1);
        if (D_800FD8A8_FE4A8.winStreak < 10) {
            SprPosSet(mesCount.strGId[0], 0, 266, 70);
        } else {
            SprPosSet(mesCount.strGId[0], 0, 274, 70);
        }
        HuPrcSleep(25);
        func_8006985C_6A45C(&mesX);
        func_8006985C_6A45C(&mesCount);
        func_80104EC8_3EE278_name_66();
        func_8007959C_7A19C(0x33D);
        HuPrcSleep(25);
    }
}

void func_80105B58_3EEF08_name_66(void) {
    s16 i;
    s8 gameOver;

    switch (D_80106494_3EF844_name_66) {
    case 0:
        HuPrcSleep(36);
        func_80079428_7A028(68);
        break;
    case 1:
        HuPrcSleep(36);
        func_80079428_7A028(69);
        break;
    }
    SprAttrReset(D_801064A0_3EF850_name_66, 1, 0x8000);
    omAddPrcObj(func_80104A14_3EDDC4_name_66, 0x300, 0x2500, 0);
    HuPrcSleep(60);
    if (D_80106494_3EF844_name_66 == 0) {
        HuPrcSleep(30);
    } else {
        HuPrcSleep(20);
    }
    gameOver = FALSE;
    switch (D_80106494_3EF844_name_66) {
    case 0:
        func_80104A80_3EDE30_name_66(1);
        for (i = 0; i < 30 && D_80106378_3EF728_name_66 != 1; i++) {
            HuPrcVSleep();
        }
        func_801059A8_3EED58_name_66();
        func_80105550_3EE900_name_66();
        func_80104D48_3EE0F8_name_66();
        break;
    case 1:
        if (D_800FD8A8_FE4A8.lives <= 0) {
            gameOver = TRUE;
        }
        D_800FD8A8_FE4A8.lives--;
        func_80104EC8_3EE278_name_66();
        if (D_800FD8A8_FE4A8.lives < 0) {
            D_800FD8A8_FE4A8.lives = 0;
        }
        func_80104BC8_3EDF78_name_66();
        for (i = 0; i < 30 && D_80106378_3EF728_name_66 != 1; i++) {
            HuPrcVSleep();
        }
        func_80104D48_3EE0F8_name_66();
        break;
    }
    if (gameOver) {
        func_80105828_3EEBD8_name_66();
    } else {
        D_8010637B_3EF72B_name_66 = 1;
    }
}

s32 func_80105D34_3EF0E4_name_66(s16 minigame) {
    s32 coins = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;

    switch (minigame) {
    case 36:
        if (coins < D_801063E8_3EF798_name_66[D_800FD8A8_FE4A8.difficulty]) {
            return FALSE;
        }
        break;
    case 71:
        if (coins < D_801063EB_3EF79B_name_66[D_800FD8A8_FE4A8.difficulty]) {
            return FALSE;
        }
        break;
    case 72:
        if (coins < D_801063EE_3EF79E_name_66[D_800FD8A8_FE4A8.difficulty]) {
            return FALSE;
        }
        break;
    default:
        if (gPlayers[0].coins_mg_bonus < 10) {
            return FALSE;
        }
        break;
    }
    return TRUE;
}

void func_80105E00_3EF1B0_name_66(void) {
    s32 i;
    s32 j;

    SprKill(D_801064A0_3EF850_name_66);
    SprKill(D_801064AC_3EF85C_name_66);
    for (i = 0; i < 3; i++) {
        SprKill(D_801064F0_3EF8A0_name_66[i]);
        SprAnimKill(D_801064B8_3EF868_name_66[i]);
    }
    SprAnimKill(D_8010649C_3EF84C_name_66);
    for (i = 0; i < 2; i++) {
        SprAnimKill(D_801064C4_3EF874_name_66[i]);
        for (j = 0; j < 4; j++) {
            SprAnimKill(D_801064D0_3EF880_name_66[i][j]);
        }
    }
    SprAnimKill(D_801064A4_3EF854_name_66);
    SprAnimKill(D_801064B0_3EF860_name_66);
}

void func_80105F18_3EF2C8_name_66(void) {
    func_80028334_28F34(D_800FD2A6_FDEA6, 2);
    func_80029EDC_2AADC(D_800FD2A6_FDEA6, 1);
    if (func_80105D34_3EF0E4_name_66(GwSystem.chosenMinigameIndex)) {
        D_80106494_3EF844_name_66 = 0;
        _SetFlag(22);
        D_800FD8A8_FE4A8.winStreak++;
        PlayMusic(66);
    } else {
        D_80106494_3EF844_name_66 = 1;
        _ClearFlag(22);
        D_800FD8A8_FE4A8.winStreak = 0;
        PlayMusic(67);
    }
    D_80106496_3EF846_name_66 = D_800FD8A8_FE4A8.coins;
    D_80106498_3EF848_name_66 = D_800FD8A8_FE4A8.lives;
    func_80103480_3EC830_name_66();
    func_801046F8_3EDAA8_name_66();
    func_80029E80_2AA80(D_800FA618_FB218->omObj1->model[0], 2, 1);
    func_80029E80_2AA80(gPlayers[0].player_obj->omObj1->model[0], 2, 1);
    func_80029E80_2AA80(gPlayers[1].player_obj->omObj1->model[0], 2, 1);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_80105B58_3EEF08_name_66();
    HuPrcSleep(30);
    func_800794A8_7A0A8(90);
    InitFadeOut(0, 16);
    HuPrcSleep(17);
    func_80104244_3ED5F4_name_66();
    func_801049C4_3EDD74_name_66();
    func_80105E00_3EF1B0_name_66();
    switch (D_8010637A_3EF72A_name_66) {
    case 0:
        func_800740B8_74CB8();
        break;
    case 1:
        func_800740AC_74CAC();
        break;
    }
    func_80028334_28F34(D_800FD2A6_FDEA6, 6);
    func_800744C0_750C0();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

void func_80106118_3EF4C8_name_66(void) {
    func_80103274_3EC624_name_66();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105F18_3EF2C8_name_66, 4101, 4096, 0);
}

void func_80106154_3EF504_name_66(void) {
    if (func_80075390_75F90(21)) {
        func_800572E0_57EE0(0, 2, 17);
    } else if (func_80075390_75F90(20)) {
        func_800572E0_57EE0(0, 2, 13);
    } else if (func_80075390_75F90(19)) {
        func_800572E0_57EE0(0, 2, 10);
    } else if (func_80075390_75F90(18)) {
        func_800572E0_57EE0(0, 2, 3);
    } else {
        func_800572E0_57EE0(0, 2, 0);
    }
    omOvlReturnEx(1);
}
