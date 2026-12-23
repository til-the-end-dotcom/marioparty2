#include "common.h"
#include "game/board.h"
#include "game/coaster.h"

/* a board space that is replaced once a Mini-Game Coaster flag is set */
typedef struct FlagSpace {
    /* 0x00 */ s16 space;
    /* 0x02 */ u16 flag;
} FlagSpace;

extern s16 D_80106402_3E7F22_name_64;
extern Vec D_8010646C_3E7F8C_name_64;
extern Vec D_80106478_3E7F98_name_64;
extern Vec D_80106484_3E7FA4_name_64;
extern Vec D_80106490_3E7FB0_name_64;
extern Vec D_8010649C_3E7FBC_name_64;
extern CoasterWork D_801063B0_3E7ED0_name_64;
extern Process *D_801064A8_3E7FC8_name_64;
extern Process *D_801064AC_3E7FCC_name_64;
extern Object *D_801064B0_3E7FD0_name_64;
extern Object *D_801064B4_3E7FD4_name_64;
extern Object *D_801064B8_3E7FD8_name_64;
extern s32 D_801063C8_3E7EE8_name_64[];
extern UnkBoard8 *D_801063E4_3E7F04_name_64;
extern FlagSpace D_801061C0_3E7CE0_name_64[];
extern s16 D_80106404_3E7F24_name_64;
extern s32 D_801061D4_3E7CF4_name_64[];
extern s32 D_801061EC_3E7D0C_name_64[];
extern s32 D_80106204_3E7D24_name_64[];
extern s32 D_80106210_3E7D30_name_64[];
extern s16 D_8010621C_3E7D3C_name_64[][2];
extern s16 D_80106234_3E7D54_name_64[2];
extern s32 D_801063E0_3E7F00_name_64;
extern char D_801063E8_3E7F08_name_64[];
extern char D_801063F0_3E7F10_name_64[];
extern char D_801063F8_3E7F18_name_64[];
extern event_table_entry D_80106298_3E7DB8_name_64[];
extern s8 D_801062E8_3E7E08_name_64;
extern s8 D_801062E9_3E7E09_name_64;
extern s8 D_801062EA_3E7E0A_name_64;
extern s8 D_801062EB_3E7E0B_name_64;
extern s8 D_801062EC_3E7E0C_name_64;
extern s16 D_801062EE_3E7E0E_name_64;
extern s32 D_80106460_3E7F80_name_64[];
extern s8 D_80106318_3E7E38_name_64[];
extern s32 D_80106320_3E7E40_name_64[];
extern u8 D_80106358_3E7E78_name_64[];
extern u8 D_8010635B_3E7E7B_name_64[];
extern u8 D_8010635E_3E7E7E_name_64[];
extern s32 D_80106410_3E7F30_name_64;
extern s32 D_8010641C_3E7F3C_name_64;
extern s32 D_8010640C_3E7F2C_name_64;
extern s32 D_80106414_3E7F34_name_64;
extern s32 D_80106420_3E7F40_name_64;
extern s32 D_80106428_3E7F48_name_64[];
extern s32 D_80106434_3E7F54_name_64[];
extern s32 D_80106440_3E7F60_name_64[][4];
extern s16 D_80106406_3E7F26_name_64;
extern s16 D_80106408_3E7F28_name_64;
extern s16 D_800FD2A6_FDEA6;
extern u32 *D_800CC8B8_CD4B8[];
extern Object *D_800FA618_FB218;
extern s16 D_80106338_3E7E58_name_64[][4];
extern s16 D_801062F8_3E7E18_name_64[][4];
extern s32 D_801062D0_3E7DF0_name_64[][2];
extern s32 D_801062E0_3E7E00_name_64[];
extern s16 D_801062F0_3E7E10_name_64[][2];
extern s32 D_80106400_3E7F20_name_64;

void func_801030B8_3E4BD8_name_64(s32);
void func_80103270_3E4D90_name_64(void);
void func_80102CE4_3E4804_name_64(void);
void func_80105EB0_3E79D0_name_64(void);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);
s8 func_800734B0_740B0(s16);
void func_8007501C_75C1C(void);
void func_80074154_74D54(s32, s32);
void func_8007E018_7EC18(void);
void func_8007E0C8_7ECC8(CoasterWork *);
void func_800740B8_74CB8(void);
void func_80102830_3E4350_name_64(void);
void func_801028D0_3E43F0_name_64(void);
void func_80103418_3E4F38_name_64(void);
void func_80104E60_3E6980_name_64(void);
s32 func_80075390_75F90(s32);
UnkBoard8 *func_8005E688_5F288(s32, s32);
s32 func_80057480_58080(s16 x, s16 y, s32 w, s32 h);
void func_80056188_56D88(s16 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s16 arg7);
void func_80056168_56D68(void);
void func_80055F60_56B60(s16 arg0, s32 arg1, s32 arg2);
void func_800744C0_750C0(void);
void func_800740AC_74CAC(void);
void func_8008D9D0_8E5D0(u8 *arg0, s16 arg1);
s16 func_80055A88_56688(s16 arg0, s16 *arg1, s16 arg2);
void func_8008D904_8E504(s16 win_id, u32 arg1, s8 arg2);
void func_80055A38_56638(s32 arg0, s32 arg1);
Process *func_80056D80_57980(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime);
void func_8005AA98_5B698(s16 arg0);
omObjData* func_800732B0_73EB0(u32 arg0);
void func_8005AA48_5B648(Object *obj, s32 arg1, s16 model);
void func_8006985C_6A45C(GAMEMES *);

void func_80102830_3E4350_name_64(void) {
    FlagSpace *entry;

    for (entry = D_801061C0_3E7CE0_name_64; entry->space >= 0; entry++) {
        if (func_80075390_75F90(entry->flag)) {
            func_8005521C_55E1C(entry->space, 1);
        }
    }
}

s32 func_8010288C_3E43AC_name_64(s32 arg0) {
    return D_801063B0_3E7ED0_name_64.flags[arg0 / 8] & (1 << (arg0 % 8));
}

void func_801028D0_3E43F0_name_64(void) {
    s16 size[2];
    void *data;
    s32 i;

    D_801063E4_3E7F04_name_64 = func_8005E688_5F288(1, 0);
    data = DataRead(D_801061D4_3E7CF4_name_64[D_801063B0_3E7ED0_name_64.character[0]]);
    D_801063E4_3E7F04_name_64->model[0] = SprAnimRead(data);
    SprAnimSet(D_801063E4_3E7F04_name_64->spriteGroup, 0, D_801063E4_3E7F04_name_64->model[0], 0);
    SprPrioSet(D_801063E4_3E7F04_name_64->spriteGroup, 0, 16);
    SprAttrSet(D_801063E4_3E7F04_name_64->spriteGroup, 0, 0x1000);
    SprPosSet(D_801063E4_3E7F04_name_64->spriteGroup, 0, 62, 95);
    DataClose(data);
    D_801063E0_3E7F00_name_64 = func_80057480_58080(D_80106234_3E7D54_name_64[0], D_80106234_3E7D54_name_64[1], 24, 5);
    for (i = 0; i < 4; i++) {
        func_8008DACC_8E6CC(1, size, D_801061EC_3E7D0C_name_64[i]);
        D_801063C8_3E7EE8_name_64[i] = func_800888A8_894A8(D_8010621C_3E7D3C_name_64[i][0], D_8010621C_3E7D3C_name_64[i][1], size[0], size[1], 0, 0);
        func_80089B2C_8A72C(D_801063C8_3E7EE8_name_64[i], 0);
        func_80089A48_8A648(D_801063C8_3E7EE8_name_64[i], 0);
        func_800890CC_89CCC(D_801063C8_3E7EE8_name_64[i], D_801061EC_3E7D0C_name_64[i], -1, -1);
    }
    i = 4;
    func_8008DACC_8E6CC(1, size, D_80106204_3E7D24_name_64[D_801063B0_3E7ED0_name_64.difficulty]);
    D_801063C8_3E7EE8_name_64[i] = func_800888A8_894A8(D_8010621C_3E7D3C_name_64[i][0], D_8010621C_3E7D3C_name_64[i][1], size[0], size[1], 0, 0);
    func_80089B2C_8A72C(D_801063C8_3E7EE8_name_64[i], 0);
    func_80089A48_8A648(D_801063C8_3E7EE8_name_64[i], 0);
    func_800890CC_89CCC(D_801063C8_3E7EE8_name_64[i], D_80106204_3E7D24_name_64[D_801063B0_3E7ED0_name_64.difficulty], -1, -1);
    sprintf(D_801063E8_3E7F08_name_64, "%2d", D_801063B0_3E7ED0_name_64.minigame);
    func_8008D974_8E574((u32)D_801063E8_3E7F08_name_64, 0);
    sprintf(D_801063F0_3E7F10_name_64, "%2d", D_801063B0_3E7ED0_name_64.lives);
    func_8008D974_8E574((u32)D_801063F0_3E7F10_name_64, 1);
    sprintf(D_801063F8_3E7F18_name_64, "%2d", D_801063B0_3E7ED0_name_64.coins);
    func_8008D974_8E574((u32)D_801063F8_3E7F18_name_64, 2);
    i = 5;
    func_8008DACC_8E6CC(1, size, D_801061EC_3E7D0C_name_64[i]);
    D_801063C8_3E7EE8_name_64[i] = func_800888A8_894A8(D_8010621C_3E7D3C_name_64[i][0], D_8010621C_3E7D3C_name_64[i][1], size[0], size[1] * 2, 0, 0);
    D_800F920C_F9E0C[D_801063C8_3E7EE8_name_64[i]].unk28 = 18;
    func_80089B2C_8A72C(D_801063C8_3E7EE8_name_64[i], 0);
    func_80089A48_8A648(D_801063C8_3E7EE8_name_64[i], 0);
    func_80089308_89F08(D_801063C8_3E7EE8_name_64[i], (u32)D_801063E8_3E7F08_name_64, 0);
    func_80089308_89F08(D_801063C8_3E7EE8_name_64[i], (u32)D_801063F0_3E7F10_name_64, 1);
    func_80089308_89F08(D_801063C8_3E7EE8_name_64[i], (u32)D_801063F8_3E7F18_name_64, 2);
    func_800890CC_89CCC(D_801063C8_3E7EE8_name_64[i], D_801061EC_3E7D0C_name_64[i], -1, -1);
}

void func_80102C88_3E47A8_name_64(void) {
    s32 *win;
    s32 i;

    for (i = 0; i < 7; i++) {
        win = &D_801063C8_3E7EE8_name_64[i];
        func_8008CCA8_8D8A8(*win);
    }
    func_8005E6E4_5F2E4(D_801063E4_3E7F04_name_64);
}

void func_80102CE4_3E4804_name_64(void) {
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
        func_8007E0C8_7ECC8(&D_801063B0_3E7ED0_name_64);
        if (func_8010288C_3E43AC_name_64(0)) {
            func_801028D0_3E43F0_name_64();
            sprintf(str, "%d", D_801063B0_3E7ED0_name_64.world + 1);
            func_80056188_56D88(41, 0x5CF, (s32)str, 0, 0, 0, 0, 170);
            choice = func_8008BB48_8C748(D_800F9052_F9C52, 0, 0);
            func_80056144_56D44();
            func_80056168_56D68();
            HuPrcVSleep();
            func_80102C88_3E47A8_name_64();
            if (choice != 0) {
                goto retry;
            }
        }
        func_800753D4_75FD4(0);
        _ClearFlag(0);
        func_8007E018_7EC18();
        func_8007E0C8_7ECC8(&D_801063B0_3E7ED0_name_64);
        func_801028D0_3E43F0_name_64();
        func_80056188_56D88(41, 0x5D0, 0, 0, 0, 0, 0, 170);
        choice = func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
        func_80056144_56D44();
        func_80056168_56D68();
        func_80102C88_3E47A8_name_64();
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
        func_80055F60_56B60(41, D_80106210_3E7D30_name_64[D_800FD8A8_FE4A8.difficulty], 170);
    }
}

void func_801030B8_3E4BD8_name_64(s32 arg0) {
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

void func_801031D0_3E4CF0_name_64(void) {
    D_800FD8A8_FE4A8.world = 0;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x63, 0, 0x192);
}

void func_80103208_3E4D28_name_64(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_80075010_75C10(0);
    func_80075424_76024(9);
    func_80075424_76024(10);
    func_80075424_76024(11);
    func_80075424_76024(12);
    func_80073410_74010(-1);
    omOvlReturnEx(1);
}

void func_80103270_3E4D90_name_64(void) {
    omInitObjMan(80, 40);
    func_80020070_20C70(2);
    func_80026D28_27928(1);
    func_80026DAC_279AC(0, 120, 120, 120);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, -100.0f, 100.0f, 300.0f);
    func_80074154_74D54(47, 71);
    func_8005568C_5628C(D_80106298_3E7DB8_name_64);
    func_80102830_3E4350_name_64();
}

void func_801032FC_3E4E1C_name_64(void) {
    func_80103270_3E4D90_name_64();
    func_80074DB8_759B8(0);
    PlayMusic(56);
}

void func_80103328_3E4E48_name_64(void) {
    func_80073410_74010(0);
    func_801030B8_3E4BD8_name_64(0);
}

void func_8010334C_3E4E6C_name_64(void) {
    func_80073410_74010(1);
    func_801030B8_3E4BD8_name_64(1);
}

void func_80103370_3E4E90_name_64(void) {
    func_80073410_74010(2);
    func_801030B8_3E4BD8_name_64(2);
}

void func_80103394_3E4EB4_name_64(void) {
    func_80073410_74010(3);
    func_801030B8_3E4BD8_name_64(3);
}

void func_801033B8_3E4ED8_name_64(void) {
    func_80067170_67D70(-1, 3);
    func_80075010_75C10(1);
    func_80073410_74010(-2);
    func_80102CE4_3E4804_name_64();
}

void func_801033F0_3E4F10_name_64(void) {
    func_80074FAC_75BAC(1, 0, 1, 1);
}

void func_80103418_3E4F38_name_64(void) {
    s16 digitCount[2];
    s16 digits[2][4];
    s16 value[2];
    void *data;
    s16 i;
    s16 j;
    s16 member;
    s32 group;

    D_80106400_3E7F20_name_64 = func_800888A8_894A8(0, 0, 320, 240, 0, 4);
    func_80089B2C_8A72C(D_80106400_3E7F20_name_64, 200);
    func_8008D530_8E130(D_80106400_3E7F20_name_64, 0, 0, 0);
    D_80106410_3E7F30_name_64 = SprCreate(3, 5);
    SprPosSet(D_80106410_3E7F30_name_64, 0, 0, 0);
    data = DataRead(D_801062D0_3E7DF0_name_64[D_80106404_3E7F24_name_64][0]);
    D_80106414_3E7F34_name_64 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_80106410_3E7F30_name_64, 1, D_80106414_3E7F34_name_64, 0);
    func_8008225C_82E5C(D_80106410_3E7F30_name_64, 1, 1);
    SprPrioSet(D_80106410_3E7F30_name_64, 1, 16);
    SprAttrSet(D_80106410_3E7F30_name_64, 1, 0x9000);
    SprPosSet(D_80106410_3E7F30_name_64, 1, 160, 170);
    func_8008221C_82E1C(D_80106410_3E7F30_name_64, 1, 0.0f);
    D_8010641C_3E7F3C_name_64 = SprCreate(3, 5);
    SprPosSet(D_8010641C_3E7F3C_name_64, 0, 0, 0);
    data = DataRead(D_801062E0_3E7E00_name_64[0]);
    D_80106420_3E7F40_name_64 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_8010641C_3E7F3C_name_64, 1, D_80106420_3E7F40_name_64, 0);
    func_8008225C_82E5C(D_8010641C_3E7F3C_name_64, 1, 1);
    SprPrioSet(D_8010641C_3E7F3C_name_64, 1, 16);
    SprAttrSet(D_8010641C_3E7F3C_name_64, 1, 0x9000);
    SprPosSet(D_8010641C_3E7F3C_name_64, 1, 160, 160);
    func_8008221C_82E1C(D_80106410_3E7F30_name_64, 1, 0.0f);
    value[0] = D_800FD8A8_FE4A8.lives - D_80106408_3E7F28_name_64;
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
        D_80106460_3E7F80_name_64[i] = group;
        if (i != 0) {
            if (value[i] >= 0) {
                data = DataRead(0xD0005);
            } else {
                data = DataRead(0xD0004);
            }
        } else {
            data = DataRead(0xD0004);
        }
        D_80106428_3E7F48_name_64[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, D_80106428_3E7F48_name_64[i], 0);
        func_800824F4_830F4(group, member, -1);
        SprAttrSet(group, member, 0x8000);
        SprPosSet(group, member, D_801062F0_3E7E10_name_64[i][0], D_801062F0_3E7E10_name_64[i][1]);
        member++;
        SprAnimSet(group, member, D_80106428_3E7F48_name_64[i], 0);
        func_8008225C_82E5C(group, member, 1);
        SprPrioSet(group, member, 15);
        SprAttrSet(group, member, 0x9000);
        SprPosSet(group, member, 0, 0);
        func_800824F4_830F4(group, member, 0);
        member++;
        for (j = 0; j < 4; j++) {
            data = DataRead(0xC000D);
            D_80106440_3E7F60_name_64[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(group, member, D_80106440_3E7F60_name_64[i][j], 0);
            func_8008225C_82E5C(group, member, 1);
            SprPrioSet(group, member, 14);
            SprAttrSet(group, member, 0x9000);
            func_800822A8_82EA8(group, member, digits[i][j], 0);
            func_800824F4_830F4(group, member, 0);
            func_8008221C_82E1C(group, member, 0.0f);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[0]][j], 2);
                } else {
                    SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[i]][j] + 4, 2);
                }
            } else if (D_80106404_3E7F24_name_64 == 0) {
                if (value[i] == 0) {
                    SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[i]][j], 2);
                } else {
                    SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[i]][j] + 4, 2);
                }
            } else {
                func_80082450_83050(group, member, 255, 0, 0);
                SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[i]][j], 2);
            }
            member++;
        }
        data = DataRead(0xC000D);
        D_80106434_3E7F54_name_64[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, member, D_80106434_3E7F54_name_64[i], 0);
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
                SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (D_80106404_3E7F24_name_64 == 0) {
            if (value[i] == 0) {
                SprPosSet(group, member, -1000, 2);
                func_800822A8_82EA8(group, member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(group, member, 11, 0);
                } else {
                    func_800822A8_82EA8(group, member, 12, 0);
                }
                SprPosSet(group, member, D_801062F8_3E7E18_name_64[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(group, member, -1000, 2);
            func_800822A8_82EA8(group, member, 10, 0);
        }
    }
    group = SprCreate(7, 5);
    D_80106460_3E7F80_name_64[2] = group;
    data = DataRead(0xD0005);
    D_80106428_3E7F48_name_64[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, D_80106428_3E7F48_name_64[2], 0);
    func_800824F4_830F4(group, 0, -1);
    SprAttrSet(group, 0, 0x8000);
    SprPosSet(group, 0, D_801062F0_3E7E10_name_64[0][0], D_801062F0_3E7E10_name_64[0][1]);
    SprAnimSet(group, 1, D_80106428_3E7F48_name_64[2], 0);
    func_8008225C_82E5C(group, 1, 1);
    SprPrioSet(group, 1, 15);
    SprAttrSet(group, 1, 0x9000);
    SprPosSet(group, 1, 0, 0);
    func_800824F4_830F4(group, 1, 0);
    data = DataRead(0xD0006);
    D_8010640C_3E7F2C_name_64 = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 2, D_8010640C_3E7F2C_name_64, 0);
    func_8008225C_82E5C(group, 2, 1);
    SprPrioSet(group, 2, 14);
    SprAttrSet(group, 2, 0x9000);
    func_800824F4_830F4(group, 2, 0);
    SprPosSet(group, 2, 0, 2);
}

void func_801041DC_3E5CFC_name_64(void) {
    func_8008CCA8_8D8A8(D_80106402_3E7F22_name_64);
}

void func_801041FC_3E5D1C_name_64(void) {
    func_800202DC_20EDC(1, 40.0f, 200.0f, 8000.0f);
    func_80020260_20E60(1, &D_8010646C_3E7F8C_name_64, &D_80106478_3E7F98_name_64, &D_80106484_3E7FA4_name_64);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_80106490_3E7FB0_name_64, &D_8010649C_3E7FBC_name_64);
}

void func_80104264_3E5D84_name_64(void) {
    while (1) {
        func_801041FC_3E5D1C_name_64();
        HuPrcVSleep();
    }
}

void func_80104290_3E5DB0_name_64(void) {
    Vec pos;
    Process *proc;

    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_800B3160_B3D60(&pos, 0.0f, 0.0f, 0.0f);
    proc = func_80056D80_57980(&D_801064B8_3E7FD8_name_64->coords, &pos, &D_801064B8_3E7FD8_name_64->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    func_80029E80_2AA80(D_801064B8_3E7FD8_name_64->omObj1->model[0], 2, 1);
    func_800B3160_B3D60(&D_801064B0_3E7FD0_name_64->coords, -6.27895f, 19.16755f, 0.0f);
    func_800B3160_B3D60(&D_801064B4_3E7FD4_name_64->coords, 5.623f, 19.16755f, 0.0f);
    HuPrcVSleep();
    func_8005AA98_5B698(D_801064B0_3E7FD0_name_64->omObj1->model[0]);
    func_8005AA98_5B698(D_801064B4_3E7FD4_name_64->omObj1->model[0]);
    HuPrcVSleep();
    func_8005670C_5730C(&pos);
    proc = func_80056B78_57778(&D_801064B0_3E7FD0_name_64->rot, &pos, &D_801064B0_3E7FD0_name_64->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = func_80056B78_57778(&D_801064B4_3E7FD4_name_64->rot, &pos, &D_801064B4_3E7FD4_name_64->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    if (D_80106404_3E7F24_name_64 == 0) {
        func_80044494_45094(D_801064B0_3E7FD0_name_64, 6, 0);
        func_80044494_45094(D_801064B4_3E7FD4_name_64, 6, 0);
        func_800732B0_73EB0(D_80106320_3E7E40_name_64[D_800FD8A8_FE4A8.character[0]] | 0x54);
    } else {
        func_80044494_45094(D_801064B0_3E7FD0_name_64, 3, 0);
        func_80044494_45094(D_801064B4_3E7FD4_name_64, 3, 0);
    }
    while (1) {
        if (D_801062EC_3E7E0C_name_64 != 0) {
            func_80044494_45094(D_801064B0_3E7FD0_name_64, 5, 0);
            func_80044494_45094(D_801064B4_3E7FD4_name_64, 5, 0);
            HuPrcSleep(30);
            break;
        }
        if (D_801062EB_3E7E0B_name_64 != 0) {
            break;
        }
        HuPrcVSleep();
    }
    func_80044530_45130(D_801064B0_3E7FD0_name_64, -1, 0, 10, 2);
    func_80044530_45130(D_801064B4_3E7FD4_name_64, -1, 0, 10, 2);
    func_800B3160_B3D60(&pos, -1.0f, 0.0f, 0.0f);
    proc = func_80056B78_57778(&D_801064B0_3E7FD0_name_64->rot, &pos, &D_801064B0_3E7FD0_name_64->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    proc = func_80056B78_57778(&D_801064B4_3E7FD4_name_64->rot, &pos, &D_801064B4_3E7FD4_name_64->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    func_8005AA48_5B648(D_801064B8_3E7FD8_name_64, "point1", D_801064B0_3E7FD0_name_64->omObj1->model[0]);
    func_8005AA48_5B648(D_801064B8_3E7FD8_name_64, "point2", D_801064B4_3E7FD4_name_64->omObj1->model[0]);
    func_80029E80_2AA80(D_801064B8_3E7FD8_name_64->omObj1->model[0], 1, 2);
    func_800B3160_B3D60(&pos, -100.0f, 0.0f, 0.0f);
    proc = func_80056D80_57980(&D_801064B8_3E7FD8_name_64->coords, &pos, &D_801064B8_3E7FD8_name_64->coords, 20);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWatch();
    while (1) {
        HuPrcVSleep();
    }
}

void func_80104690_3E61B0_name_64(void) {
    D_801064A8_3E7FC8_name_64 = omAddPrcObj(func_80104264_3E5D84_name_64, 0x4000, 0, 0);
    D_8010646C_3E7F8C_name_64.x = 0.0f;
    D_8010646C_3E7F8C_name_64.y = 250.0f;
    D_8010646C_3E7F8C_name_64.z = 200.0f;
    D_80106478_3E7F98_name_64.x = 0.0f;
    D_80106478_3E7F98_name_64.y = 0.0f;
    D_80106478_3E7F98_name_64.z = 0.0f;
    D_80106484_3E7FA4_name_64.x = 0.0f;
    D_80106484_3E7FA4_name_64.y = 1.0f;
    D_80106484_3E7FA4_name_64.z = 0.0f;
    D_80106490_3E7FB0_name_64.x = 1280.0f;
    D_80106490_3E7FB0_name_64.y = 960.0f;
    D_80106490_3E7FB0_name_64.z = 511.0f;
    D_8010649C_3E7FBC_name_64.x = 640.0f;
    D_8010649C_3E7FBC_name_64.y = 480.0f;
    D_8010649C_3E7FBC_name_64.z = 511.5f;
    func_801041FC_3E5D1C_name_64();
    D_801064B8_3E7FD8_name_64 = func_80043510_44110(170, NULL);
    func_800B3160_B3D60(&D_801064B8_3E7FD8_name_64->rot, -1.0f, 0.0f, 0.0f);
    func_800B3160_B3D60(&D_801064B8_3E7FD8_name_64->coords, 100.0f, 0.0f, 0.0f);
    D_801064B8_3E7FD8_name_64->flags |= 1;
    func_80029EDC_2AADC(D_801064B8_3E7FD8_name_64->omObj1->model[0], 2);
    D_801064B0_3E7FD0_name_64 = func_80043510_44110(D_80106318_3E7E38_name_64[D_800FD8A8_FE4A8.character[0]], D_800CC8B8_CD4B8[D_800FD8A8_FE4A8.character[0]]);
    func_800B3160_B3D60(&D_801064B0_3E7FD0_name_64->rot, -1.0f, 0.0f, 0.0f);
    D_801064B0_3E7FD0_name_64->flags |= 1;
    func_80029EDC_2AADC(D_801064B0_3E7FD0_name_64->omObj1->model[0], 2);
    D_801064B4_3E7FD4_name_64 = func_80043510_44110(D_80106318_3E7E38_name_64[D_800FD8A8_FE4A8.character[1]], D_800CC8B8_CD4B8[D_800FD8A8_FE4A8.character[1]]);
    func_800B3160_B3D60(&D_801064B4_3E7FD4_name_64->rot, -1.0f, 0.0f, 0.0f);
    D_801064B4_3E7FD4_name_64->flags |= 1;
    func_80029EDC_2AADC(D_801064B4_3E7FD4_name_64->omObj1->model[0], 2);
    func_8005AA48_5B648(D_801064B8_3E7FD8_name_64, "point1", D_801064B0_3E7FD0_name_64->omObj1->model[0]);
    func_8005AA48_5B648(D_801064B8_3E7FD8_name_64, "point2", D_801064B4_3E7FD4_name_64->omObj1->model[0]);
    D_801064AC_3E7FCC_name_64 = omAddPrcObj(func_80104290_3E5DB0_name_64, 0x4000, 0, 0);
}

void func_8010495C_3E647C_name_64(void) {
    omDelPrcObj(D_801064A8_3E7FC8_name_64);
    omDelPrcObj(D_801064AC_3E7FCC_name_64);
    func_8004430C_44F0C(D_801064B0_3E7FD0_name_64);
    func_8004430C_44F0C(D_801064B4_3E7FD4_name_64);
    func_8004430C_44F0C(D_801064B8_3E7FD8_name_64);
}

void func_801049AC_3E64CC_name_64(void) {
    switch (D_80106404_3E7F24_name_64) {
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

void func_80104A18_3E6538_name_64(s8 arg0) {
    s32 index = arg0;
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(D_80106460_3E7F80_name_64[index], i + 1, 0x8000);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(D_80106460_3E7F80_name_64[index], i + 1, scale, scale);
        }
        if (D_801062E8_3E7E08_name_64 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(D_80106460_3E7F80_name_64[index], i + 1, 1.0f, 1.0f);
    }
}

void func_80104B60_3E6680_name_64(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprAttrReset(D_80106460_3E7F80_name_64[0], i + 1, 0x8000);
        SprAttrReset(D_80106460_3E7F80_name_64[1], i + 1, 0x8000);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(D_80106460_3E7F80_name_64[0], i + 1, scale, scale);
            SprScaleSet(D_80106460_3E7F80_name_64[1], i + 1, scale, scale);
        }
        if (D_801062E8_3E7E08_name_64 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprScaleSet(D_80106460_3E7F80_name_64[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(D_80106460_3E7F80_name_64[1], i + 1, 1.0f, 1.0f);
    }
}

void func_80104CE0_3E6800_name_64(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 6; i++) {
        SprScaleSet(D_80106460_3E7F80_name_64[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(D_80106460_3E7F80_name_64[1], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 6; i++) {
            SprScaleSet(D_80106460_3E7F80_name_64[0], i + 1, scale, scale);
            SprScaleSet(D_80106460_3E7F80_name_64[1], i + 1, scale, scale);
        }
        if (D_801062E8_3E7E08_name_64 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 6; i++) {
        SprAttrSet(D_80106460_3E7F80_name_64[0], i + 1, 0x8000);
        SprAttrSet(D_80106460_3E7F80_name_64[1], i + 1, 0x8000);
    }
}

void func_80104E60_3E6980_name_64(void) {
    s16 value[4];
    s16 digitCount[4];
    s16 digits[4][4];
    s32 i;
    s32 j;
    s16 member;

    value[0] = D_800FD8A8_FE4A8.lives - D_80106408_3E7F28_name_64;
    if (D_800FD8A8_FE4A8.winStreak > 0) {
        value[1] = (gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus) * D_800FD8A8_FE4A8.winStreak - D_801062EE_3E7E0E_name_64;
    } else {
        value[1] = gPlayers[0].coins_mg + gPlayers[0].coins_mg_bonus - D_801062EE_3E7E0E_name_64;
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
            func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, digits[i][j], 0);
            if (i == 0) {
                if (value[0] == 0) {
                    SprPosSet(D_80106460_3E7F80_name_64[0], member, D_80106338_3E7E58_name_64[digitCount[0]][j], 2);
                } else {
                    SprPosSet(D_80106460_3E7F80_name_64[i], member, D_80106338_3E7E58_name_64[digitCount[i]][j] + 4, 2);
                }
            } else if (D_80106404_3E7F24_name_64 == 0) {
                if (value[i] == 0) {
                    SprPosSet(D_80106460_3E7F80_name_64[i], member, D_80106338_3E7E58_name_64[digitCount[i]][j], 2);
                } else {
                    SprPosSet(D_80106460_3E7F80_name_64[i], member, D_80106338_3E7E58_name_64[digitCount[i]][j] + 4, 2);
                }
            } else {
                SprPosSet(D_80106460_3E7F80_name_64[i], member, D_80106338_3E7E58_name_64[digitCount[i]][j], 2);
            }
            member++;
        }
        if (i == 0) {
            if (value[0] == 0) {
                SprPosSet(D_80106460_3E7F80_name_64[0], member, -1000, -2);
                func_800822A8_82EA8(D_80106460_3E7F80_name_64[0], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, 11, 0);
                } else {
                    func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, 12, 0);
                }
                SprPosSet(D_80106460_3E7F80_name_64[i], member, D_80106338_3E7E58_name_64[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else if (D_80106404_3E7F24_name_64 == 0) {
            if (value[i] == 0) {
                SprPosSet(D_80106460_3E7F80_name_64[i], member, -1000, -2);
                func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, 10, 0);
            } else {
                if (value[i] > 0) {
                    func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, 11, 0);
                } else {
                    func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, 12, 0);
                }
                SprPosSet(D_80106460_3E7F80_name_64[i], member, D_80106338_3E7E58_name_64[digitCount[i]][3 - digitCount[i]] - 4, 2);
            }
        } else {
            SprPosSet(D_80106460_3E7F80_name_64[i], member, -1000, -2);
            func_800822A8_82EA8(D_80106460_3E7F80_name_64[i], member, 10, 0);
        }
    }
}

void func_801054E8_3E7008_name_64(void) {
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
    while (coins > D_801062EE_3E7E0E_name_64) {
        D_801062EE_3E7E0E_name_64 += step;
        if (coins <= D_801062EE_3E7E0E_name_64) {
            D_800FD8A8_FE4A8.coins += step - (D_801062EE_3E7E0E_name_64 - coins);
            D_801062EE_3E7E0E_name_64 = coins;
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
                func_80104A18_3E6538_name_64(2);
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
        func_80104E60_3E6980_name_64();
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
            func_80104A18_3E6538_name_64(2);
        }
    }
    func_80104E60_3E6980_name_64();
}

void func_801057C0_3E72E0_name_64(void) {
    s16 size[2];
    s32 win;
    s8 choice;

    SprAttrSet(D_80106410_3E7F30_name_64, 1, 0x8000);
    HuPrcSleep(30);
    PlayMusic(20);
    SprAttrReset(D_8010641C_3E7F3C_name_64, 1, 0x8000);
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
        D_801062EC_3E7E0C_name_64 = 1;
        HuPrcSleep(30);
    }
    D_801062EA_3E7E0A_name_64 = choice;
    D_801062E9_3E7E09_name_64 = 1;
}

void func_80105940_3E7460_name_64(void) {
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
        func_80104E60_3E6980_name_64();
        func_8007959C_7A19C(0x33D);
        HuPrcSleep(25);
    }
}

void func_80105AF0_3E7610_name_64(void) {
    s16 i;
    s8 gameOver;

    switch (D_80106404_3E7F24_name_64) {
    case 0:
        HuPrcSleep(36);
        func_80079428_7A028(68);
        break;
    case 1:
        HuPrcSleep(36);
        func_80079428_7A028(69);
        break;
    }
    SprAttrReset(D_80106410_3E7F30_name_64, 1, 0x8000);
    omAddPrcObj(func_801049AC_3E64CC_name_64, 0x300, 0x2500, 0);
    HuPrcSleep(60);
    if (D_80106404_3E7F24_name_64 == 0) {
        HuPrcSleep(30);
    } else {
        HuPrcSleep(20);
    }
    gameOver = FALSE;
    switch (D_80106404_3E7F24_name_64) {
    case 0:
        func_80104A18_3E6538_name_64(1);
        for (i = 0; i < 30 && D_801062E8_3E7E08_name_64 != 1; i++) {
            HuPrcVSleep();
        }
        func_80105940_3E7460_name_64();
        func_801054E8_3E7008_name_64();
        func_80104CE0_3E6800_name_64();
        break;
    case 1:
        if (D_800FD8A8_FE4A8.lives <= 0) {
            gameOver = TRUE;
        }
        D_800FD8A8_FE4A8.lives--;
        func_80104E60_3E6980_name_64();
        if (D_800FD8A8_FE4A8.lives < 0) {
            D_800FD8A8_FE4A8.lives = 0;
        }
        func_80104B60_3E6680_name_64();
        for (i = 0; i < 30 && D_801062E8_3E7E08_name_64 != 1; i++) {
            HuPrcVSleep();
        }
        func_80104CE0_3E6800_name_64();
        break;
    }
    if (gameOver) {
        func_801057C0_3E72E0_name_64();
    } else {
        D_801062EB_3E7E0B_name_64 = 1;
    }
}

s32 func_80105CCC_3E77EC_name_64(s16 minigame) {
    s32 coins = gPlayers[0].coins_mg_bonus + gPlayers[0].coins_mg;

    switch (minigame) {
    case 36:
        if (coins < D_80106358_3E7E78_name_64[D_800FD8A8_FE4A8.difficulty]) {
            return FALSE;
        }
        break;
    case 71:
        if (coins < D_8010635B_3E7E7B_name_64[D_800FD8A8_FE4A8.difficulty]) {
            return FALSE;
        }
        break;
    case 72:
        if (coins < D_8010635E_3E7E7E_name_64[D_800FD8A8_FE4A8.difficulty]) {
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

void func_80105D98_3E78B8_name_64(void) {
    s32 i;
    s32 j;

    SprKill(D_80106410_3E7F30_name_64);
    SprKill(D_8010641C_3E7F3C_name_64);
    for (i = 0; i < 3; i++) {
        SprKill(D_80106460_3E7F80_name_64[i]);
        SprAnimKill(D_80106428_3E7F48_name_64[i]);
    }
    SprAnimKill(D_8010640C_3E7F2C_name_64);
    for (i = 0; i < 2; i++) {
        SprAnimKill(D_80106434_3E7F54_name_64[i]);
        for (j = 0; j < 4; j++) {
            SprAnimKill(D_80106440_3E7F60_name_64[i][j]);
        }
    }
    SprAnimKill(D_80106414_3E7F34_name_64);
    SprAnimKill(D_80106420_3E7F40_name_64);
}

void func_80105EB0_3E79D0_name_64(void) {
    func_80028334_28F34(D_800FD2A6_FDEA6, 2);
    func_80029EDC_2AADC(D_800FD2A6_FDEA6, 1);
    if (func_80105CCC_3E77EC_name_64(GwSystem.chosenMinigameIndex)) {
        D_80106404_3E7F24_name_64 = 0;
        _SetFlag(22);
        D_800FD8A8_FE4A8.winStreak++;
        PlayMusic(66);
    } else {
        D_80106404_3E7F24_name_64 = 1;
        _ClearFlag(22);
        D_800FD8A8_FE4A8.winStreak = 0;
        PlayMusic(67);
    }
    D_80106406_3E7F26_name_64 = D_800FD8A8_FE4A8.coins;
    D_80106408_3E7F28_name_64 = D_800FD8A8_FE4A8.lives;
    func_80103418_3E4F38_name_64();
    func_80104690_3E61B0_name_64();
    func_80029E80_2AA80(D_800FA618_FB218->omObj1->model[0], 2, 1);
    func_80029E80_2AA80(gPlayers[0].player_obj->omObj1->model[0], 2, 1);
    func_80029E80_2AA80(gPlayers[1].player_obj->omObj1->model[0], 2, 1);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_80105AF0_3E7610_name_64();
    HuPrcSleep(30);
    func_800794A8_7A0A8(90);
    InitFadeOut(0, 16);
    HuPrcSleep(17);
    func_801041DC_3E5CFC_name_64();
    func_8010495C_3E647C_name_64();
    func_80105D98_3E78B8_name_64();
    switch (D_801062EA_3E7E0A_name_64) {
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

void func_801060B0_3E7BD0_name_64(void) {
    func_80103270_3E4D90_name_64();
    func_80074DB8_759B8(1);
    omAddPrcObj(func_80105EB0_3E79D0_name_64, 4101, 4096, 0);
}

void func_801060EC_3E7C0C_name_64(void) {
    if (func_80075390_75F90(12)) {
        func_800572E0_57EE0(0, 0, 15);
    } else if (func_80075390_75F90(11)) {
        func_800572E0_57EE0(0, 0, 11);
    } else if (func_80075390_75F90(10)) {
        func_800572E0_57EE0(0, 0, 9);
    } else if (func_80075390_75F90(9)) {
        func_800572E0_57EE0(0, 0, 6);
    } else {
        func_800572E0_57EE0(0, 0, 0);
    }
    omOvlReturnEx(1);
}
