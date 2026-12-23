#include "common.h"
#include "game/board.h"

typedef struct WarpBlockSwapWork {
    /* 0x00 */ s16 startX;
    /* 0x02 */ s16 startY;
    /* 0x04 */ s16 endX;
    /* 0x06 */ s16 endY;
    /* 0x08 */ s16 duration;
    /* 0x0A */ s16 spriteGroup;
} WarpBlockSwapWork;

typedef struct PadMaskTbl {
    u8 mask[MAX_PLAYERS];
} PadMaskTbl;

/* sparkle particle flying away from its start point */
typedef struct SparkleWork {
    /* 0x00 */ Vec dir;
    /* 0x0C */ f32 alpha;
    /* 0x10 */ f32 scaleSpeed;
    /* 0x14 */ f32 speed;
    /* 0x18 */ Object *obj;
    /* 0x1C */ u16 life;
} SparkleWork;

typedef struct VecTbl8 {
    Vec v[8];
} VecTbl8;

/* child process that follows one board object */
typedef struct FollowWork {
    /* 0x00 */ void *target;
    /* 0x04 */ char unk_04[0xC];
} FollowWork;

typedef struct IntTbl4 {
    s32 v[4];
} IntTbl4;

typedef struct PathEntry {
    /* 0x00 */ s16 *path;
    /* 0x04 */ s32 unk_04;
} PathEntry;

typedef struct EscapeWork {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 start;
    /* 0x08 */ s32 path;
    /* 0x0C */ s32 order;
} EscapeWork;

extern const char D_80112EF8_2F1628_name_45[];
extern s16 D_80110D24_2EF454_name_45[];
extern s16 D_80110D34_2EF464_name_45[];
extern Object *D_8011304C_2F177C_name_45;
extern Object *D_80113050_2F1780_name_45[];
extern s16 D_80110E04_2EF534_name_45[];
extern Object *D_800F64C8_F70C8;
extern s32 D_80110E14_2EF544_name_45;
extern s32 D_80110EF0_2EF620_name_45[];
extern s32 D_80110ECC_2EF5FC_name_45[];
extern Object *D_801130AC_2F17DC_name_45[];
extern s32 D_80110EA8_2EF5D8_name_45[];
extern s16 D_80110F3C_2EF66C_name_45;
extern s16 D_80110DE0_2EF510_name_45[][2];
extern u8 *D_801130C8_2F17F8_name_45;
extern s8 D_80111610_2EFD40_name_45[][5];
extern s32 D_801130C4_2F17F4_name_45;
extern s32 D_80112DE8_2F1518_name_45;
extern DecisionTreeNonLeafNode D_80112DC4_2F14F4_name_45[];
extern s32 D_80113040_2F1770_name_45;
extern DecisionTreeNonLeafNode D_80111484_2EFBB4_name_45[];
extern DecisionTreeNonLeafNode D_80111964_2F0094_name_45[];
extern DecisionTreeNonLeafNode D_801119A0_2F00D0_name_45[];
extern Object *D_801130B4_2F17E4_name_45;
extern Object *D_801130B8_2F17E8_name_45[];
extern s16 D_80110F40_2EF670_name_45[];
extern s16 D_80110F44_2EF674_name_45[][2];
// sizeof 0x20
extern s16 D_80110DF4_2EF524_name_45[];
extern s16 D_80110DB4_2EF4E4_name_45[][2];
extern Object *D_801130A8_2F17D8_name_45;
extern u8 D_80110E9D_2EF5CD_name_45[][2];
extern s16 D_80110E98_2EF5C8_name_45[];
extern s16 D_80110DEC_2EF51C_name_45[][2];
extern s16 D_80110DE4_2EF514_name_45[][2];
extern s16 D_800FA188_FAD88;
/* 0.5 / 1.0 step constants, still in the overlay's rodata */
extern s32 D_801118B4_2EFFE4_name_45[];
extern s16 D_80111428_2EFB58_name_45[];
extern DecisionTreeNonLeafNode D_80110F9C_2EF6CC_name_45[];
extern DecisionTreeNonLeafNode D_80111398_2EFAC8_name_45[];
extern s16 D_801114AC_2EFBDC_name_45[];
extern DecisionTreeNonLeafNode D_801110E0_2EF810_name_45[];
extern DecisionTreeNonLeafNode D_801113D4_2EFB04_name_45[];
extern s16 D_801114DC_2EFC0C_name_45[];
extern DecisionTreeNonLeafNode D_8011117C_2EF8AC_name_45[];
extern DecisionTreeNonLeafNode D_80111404_2EFB34_name_45[];
extern event_table_entry D_801117B4_2EFEE4_name_45[];
extern event_table_entry D_80111B04_2F0234_name_45[];
extern event_table_entry D_8011181C_2EFF4C_name_45[];
extern s16 D_80110D44_2EF474_name_45[];
extern s16 D_80110D90_2EF4C0_name_45[];
extern s16 D_80110DA4_2EF4D4_name_45[];
// buttons pressed this frame, per pad
extern ScreenPos D_8011166C_2EFD9C_name_45[];
extern s32 D_801116AC_2EFDDC_name_45[];
extern ScreenPos D_8011168C_2EFDBC_name_45[];
extern u16 D_800F6098_F6C98[];
extern u8 D_801116C4_2EFDF4_name_45[6][3];
extern u8 D_801116D8_2EFE08_name_45[14][3];
extern RectF D_80111BFC_2F032C_name_45;
extern s32 D_80113004_2F1734_name_45;
extern Unk3 *D_80113008_2F1738_name_45;
extern Unk3 *D_8011300C_2F173C_name_45;
extern Unk3 *D_80113018_2F1748_name_45;
extern Unk3 *D_80113010_2F1740_name_45;
extern Unk3 *D_80113014_2F1744_name_45;
extern s16 D_80110F38_2EF668_name_45[];
extern s16 D_80110DD8_2EF508_name_45[][2];
extern Object *D_8011306C_2F179C_name_45;
extern Object *D_80113070_2F17A0_name_45[];
extern Object *D_801130CC_2F17FC_name_45;
extern Object *D_80113080_2F17B0_name_45[10];
extern Object *D_80113078_2F17A8_name_45;
extern s16 D_80110E1C_2EF54C_name_45[];
extern Vec D_80110E20_2EF550_name_45[];
extern Vec D_80110E5C_2EF58C_name_45[];
// set when the second star greeting is used
extern s16 D_80110E18_2EF548_name_45[];
extern s16 D_80110DD0_2EF500_name_45[][2];
extern u8 *D_80110F4C_2EF67C_name_45;
extern s16 D_80110F50_2EF680_name_45;
extern Object *D_801130C0_2F17F0_name_45;
extern ScreenPos D_80111894_2EFFC4_name_45[];
extern ScreenPos D_80111834_2EFF64_name_45[];
extern s32 D_80110D80_2EF4B0_name_45;
extern HuCamera *D_800C9B80_CA780;
extern ScreenPos D_80111854_2EFF84_name_45[];
extern s32 D_800CCBDC_CD7DC[];
extern u16 D_800CAFD8[];
extern s32 D_80113030_2F1760_name_45[4];
extern s32 D_80110F14_2EF644_name_45[];
/* COINS and turns: chance of asking a boo for a star, by turn range and coin range */
extern u8 D_80110D84_2EF4B4_name_45[][4];
extern s32 D_80113044_2F1774_name_45;
extern Process *D_80113000_2F1730_name_45;
extern DecisionTreeNonLeafNode D_80112770_2F0EA0_name_45[];
extern DecisionTreeNonLeafNode D_801127D0_2F0F00_name_45[];
extern DecisionTreeNonLeafNode D_80112B00_2F1230_name_45[];
extern DecisionTreeNonLeafNode D_80112CE0_2F1410_name_45[];
extern ScreenPos D_80111874_2EFFA4_name_45[];
extern PadMaskTbl D_80112EC0_2F15F0_name_45;
extern s16 D_801118CC_2EFFFC_name_45[];
extern s32 D_80113020_2F1750_name_45[4];
extern s32 D_80113048_2F1778_name_45;
extern u8 D_80112EAC_2F15DC_name_45[];
extern u8 *D_80112E34_2F1564_name_45[];
extern u8 D_800CC000[];
extern s8 *D_80112E94_2F15C4_name_45[];
extern DecisionTreeNonLeafNode D_80112D40_2F1470_name_45[];
extern DecisionTreeNonLeafNode D_80112D58_2F1488_name_45[];
extern s16 D_800F64B0_F70B0;
extern u8 D_801115D4_2EFD04_name_45[];
extern s32 D_800CCC18_CD818;
extern s32 D_800CC6A8_CD2A8[];
extern f32 D_800CC6C4_CD2C4[];
extern s32 D_80110D54_2EF484_name_45;
extern f32 D_80110D5C_2EF48C_name_45[];
extern s32 D_80110D58_2EF488_name_45;
extern s16 D_80111440_2EFB70_name_45[];
extern DecisionTreeNonLeafNode D_80111374_2EFAA4_name_45[];
extern DecisionTreeNonLeafNode D_80111068_2EF798_name_45[];
extern s16 D_801114C4_2EFBF4_name_45[];
extern DecisionTreeNonLeafNode D_80111110_2EF840_name_45[];
extern u8 D_80111604_2EFD34_name_45[][3];
extern u8 D_801115F8_2EFD28_name_45[][4];
extern s32 D_80111634_2EFD64_name_45[];
extern Vec D_801130D0_2F1800_name_45;
extern DecisionTreeNonLeafNode D_80111224_2EF954_name_45[];
extern DecisionTreeNonLeafNode D_8011129C_2EF9CC_name_45[];
extern DecisionTreeNonLeafNode D_80111344_2EFA74_name_45[];
extern s16 D_801118D8_2F0008_name_45[];
extern s16 D_801119C4_2F00F4_name_45[];
extern PathEntry D_80111A90_2F01C0_name_45[];
extern u8 D_80111A9C_2F01CC_name_45[];
extern u8 D_80111AA4_2F01D4_name_45[];
extern s16 *D_80111A8C_2F01BC_name_45[];
extern s16 D_80111AAC_2F01DC_name_45[];
extern Vec D_80111AB4_2F01E4_name_45[];
extern Object *D_801130DC_2F180C_name_45;

Process* func_80056FD4_57BD4(Vec* arg0, Vec* arg1, Vec* arg2, f32 arg3);
Process* func_80057150_57D50(Vec* arg0, Vec* arg1, Vec* arg2, f32 arg3);

void func_8005B338_5BF38(Object **arg0);
void func_80105D38_2E4468_name_45(s16 arg0);
void func_80106600_2E4D30_name_45(void);
void func_8010B9AC_2EA0DC_name_45(void);
s32 func_80110908_2EF038_name_45(void);
s32 func_80110C84_2EF3B4_name_45(void);
void func_80104F7C_2E36AC_name_45(void);
void func_8010B29C_2E99CC_name_45(omObjData *arg0);
void func_800632E4_63EE4(void (*func)(void));
void func_8010C054_2EA784_name_45(void);
void func_80105EC4_2E45F4_name_45(void);
void func_80103BC4_2E22F4_name_45(void);
void func_80103C94_2E23C4_name_45(void);
void func_8010FBD8_2EE308_name_45(void);
void func_801059C4_2E40F4_name_45(void);
void func_8010285C_2E0F8C_name_45(void);
void func_80102A44_2E1174_name_45(void);
void func_80102AB0_2E11E0_name_45(void);
void func_80102B54_2E1284_name_45(void);
void func_80105E3C_2E456C_name_45(void);
void func_80106114_2E4844_name_45(void);
void func_801063DC_2E4B0C_name_45(void);
void func_801065A0_2E4CD0_name_45(void);
void func_8010676C_2E4E9C_name_45(void);
void func_801067E4_2E4F14_name_45(void);
void func_80106954_2E5084_name_45(void);
void func_80106A74_2E51A4_name_45(void);
void func_8010A724_2E8E54_name_45(void);
void func_8010B3B4_2E9AE4_name_45(void);
void func_8010B750_2E9E80_name_45(void);
void func_8010B7C0_2E9EF0_name_45(void);
void func_8010BCA4_2EA3D4_name_45(void);
void func_8010C6CC_2EADFC_name_45(void);
void func_8010CB30_2EB260_name_45(void);
void func_8010D0A8_2EB7D8_name_45(void);
void func_8010D318_2EBA48_name_45(void);
void func_8010D54C_2EBC7C_name_45(void);
void func_8010D860_2EBF90_name_45(void);
void func_8010DED4_2EC604_name_45(void);
void func_8010E108_2EC838_name_45(void);
void func_8010E618_2ECD48_name_45(void);
s32 func_801106E4_2EEE14_name_45(void);
f32 sinf(f32 x);
void func_80109834_2E7F64_name_45(void);
void func_80106700_2E4E30_name_45(s32);
void func_8011012C_2EE85C_name_45(s32);
void func_80102FFC_2E172C_name_45(void);
void func_80103548_2E1C78_name_45(void);
void func_80105FF4_2E4724_name_45(s16 arg0);
void func_80047A50_48650(s32 arg0);
s16 func_80046F98_47B98(s32 arg0);
void func_80064FF8_65BF8(void);
void func_80059120_59D20(Object* arg0, f32 arg1, f32 arg2);
void func_80047BB8_487B8(s32 arg0);
void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4);
void func_80053F7C_54B7C(void);
void func_8004CDE0_4D9E0(void);
void func_8004CE80_4DA80(void);
void func_8004D5B0_4E1B0(void);
void func_80053F54_54B54(void);
void func_80046EDC_47ADC(s32 arg0);
s32 func_80060210_60E10(s32 arg0);
s32 func_800609D8_615D8(void);
void func_80047D78_48978(s32 arg0, s32 arg1);
void func_800558E8_564E8(s16 arg0);
void func_80045650_46250(s32 arg0);
Process *func_80056D80_57980(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime);
void func_800629F0_635F0(s32 playerNo, s16 arg1);
s32 func_80059FD0_5ABD0(s32);
void func_800628C0_634C0(s32 playerNo, f32 xOfs, f32 yOfs);
void func_80062A28_63628(s32 playerNo, f32 rot);
void func_800509FC_515FC(void);
s32 func_8006286C_6346C(s32 arg0);
void func_800495D8_4A1D8(s32 arg0, s32 arg1);
void func_80104778_2E2EA8_name_45(void);
s16 func_800558F4_564F4(void);
s32 func_80046D2C_4792C(s32 playerNo);
void func_80056C30_57830(s16 playerNo, s32 time, s16 space);
void func_80056368_56F68(s16 window, u32 mesId, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80056458_57058(void);
void func_80056168_56D68(void);
s32 func_800573AC_57FAC(void);
void func_8006706C_67C6C(s32 arg0);
void func_80059158_59D58(Object*);
void func_8004655C_4715C(s32 playerNo);
void func_80062588_63188(s32 playerNo);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);
void func_8006135C_61F5C(s32 playerIndex, s32 coinAmount, s32 arg2);
UnkMBGuideData *func_80050304_50F04(s32, s32);
void func_8005AB50_5B750(Object *obj, s16 arg1, s16 arg2, s32 file);
void func_80067558_68158(void);
void func_80051500_52100(void);
void func_80057DC0_589C0(s32 arg0);
void func_8005AC6C_5B86C(Object *obj, s32 file);
void func_80067720_68320(void);
void func_8005057C_5117C(UnkMBGuideData* arg0);
void func_8008DAC0_8E6C0(s8);
void func_80056524_57124(s32 arg0);
void func_8004E484_4F084(s32 arg0);
s32 func_80047DE8_489E8(s32 playerNo);
void func_80106174_2E48A4_name_45(void);

s16 func_80102830_2E0F60_name_45(void) {
    return D_80110D44_2EF474_name_45[GwSystem.star_spawn_indices[GwSystem.unk_0A]];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010285C_2E0F8C_name_45);

void func_80102A44_2E1174_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    u8 order[16];
    s32 i;

    func_8004B224_4BE24(order, 6);
    system->unk_0A = 0;
    for (i = 0; i < 7; i++) {
        system->star_spawn_indices[i] = order[i];
    }
    system->unk_1C = system->star_spawn_indices[6];
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102AB0_2E11E0_name_45);

void func_80102B54_2E1284_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(D_80110D24_2EF454_name_45[i]);
    }
    func_8005521C_55E1C(D_80110D34_2EF464_name_45[system->star_spawn_indices[system->unk_0A]], 14);
    _ClearFlag(D_80110D24_2EF454_name_45[system->star_spawn_indices[system->unk_0A]]);
    if (system->unk_1C != -1) {
        func_8005521C_55E1C(D_80110D34_2EF464_name_45[system->unk_1C], 15);
        func_800509C4_515C4(D_80110D34_2EF464_name_45[system->unk_1C]);
    }
}

s16 func_80102C3C_2E136C_name_45(s16 space) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 7; i++) {
        if (space == D_80110D34_2EF464_name_45[i]) {
            if (i == system->star_spawn_indices[system->unk_0A]) {
                system->unk_1A = D_80110D24_2EF454_name_45[i];
                return 1;
            }
            if (i == system->unk_1C) {
                return 2;
            }
            if (_CheckFlag(68)) {
                count = 7;
            } else {
                count = system->unk_0A;
            }
            for (j = 0; j < count; j++) {
                if (i == system->star_spawn_indices[j]) {
                    return 3;
                }
            }
            return 0;
        }
    }
    return 0;
}

void func_80102D28_2E1458_name_45(void) {
    SpaceData *space;
    Object *obj;
    UnkStruct80049ED4 *follow;
    f32 scale;
    f32 angle;
    s32 i;

    space = HuPrcCurrentGet()->user_data;
    func_8007959C_7A19C(846);
    obj = func_80043510_44110(25, NULL);
    obj->flags |= 4;
    func_80056754_57354(obj);
    func_800B3170_B3D70(&obj->coords, &space->coords);
    obj->velocity.x = 50.0f;
    follow = func_80049ED4_4AAD4(obj, 0);
    follow->unk18 = 0.1f;
    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    func_8007959C_7A19C(812);
    angle = 0.0f;
    while (1) {
        func_800B39F0_B45F0(D_800FC834_FD434[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.04f;
        if (scale < 0.0f) {
            break;
        }
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        obj->velocity.x -= 1.2f;
        HuPrcVSleep();
    }
    func_80049F90_4AB90(follow);
    func_8004430C_44F0C(obj);
    D_80113000_2F1730_name_45 = NULL;
    omDelPrcObj(NULL);
}

void func_80102F4C_2E167C_name_45(Object **arg0) {
    Object *obj = *arg0;

    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;
    HuPrcSleep(3);
    while (obj->velocity.z != 0.0f) {
        HuPrcVSleep();
    }
    func_80044494_45094(*arg0, 0, 2);
    func_8005B338_5BF38(arg0);
}

void func_80102FFC_2E172C_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    UnkMBGuideData *guide;
    SpaceData *space;
    s32 message;
    u8 swapped;

    swapped = 0;
    D_800CCC18_CD818 = 0;
    guide = func_80050304_50F04(D_800CC6A8_CD2A8[system->current_board_index], 0);
    guide->obj->rot.x = func_800B83C0_B8FC0(D_800CC6C4_CD2C4[system->current_board_index]);
    guide->obj->rot.z = func_800B7890_B8490(D_800CC6C4_CD2C4[system->current_board_index]);
    func_8005B338_5BF38((Object **)guide);
    PlayMusic(17);
    func_8005AB50_5B750(guide->obj, 2, 8, D_80110D54_2EF484_name_45);
    func_80067558_68158();
    InitFadeIn(2, 16);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_80051500_52100();
    func_80053608_54208(3.0f);
    func_80102F4C_2E167C_name_45((Object **)guide);
    if (system->unk_0A == 0 && !_CheckFlag(68)) {
        message = 0x6AF;
        if (D_800F8CE4_F98E4.unk_2E != 0) {
            message = 0x6B1;
        }
    } else {
        message = (D_800F8CE4_F98E4.unk_2E != 0) ? 0x6B1 : 0x6B0;
    }
    func_800890CC_89CCC(guide->amount, message, -1, -1);
    func_8008E2DC_8EEDC(guide->amount, 1);
    func_8007959C_7A19C(286);
    func_80057DC0_589C0(guide->amount);
    func_80044530_45130(guide->obj, -1, 0, 6, 2);
    func_8005B338_5BF38((Object **)guide);
    func_8008E4D0_8F0D0(guide->amount, 1);
    func_8002D4A0_2E0A0(guide->obj->omObj1->model[0]);
    if (D_800F8CE4_F98E4.unk_2E != 0 && (swapped = rand8() & 1, swapped == 0)) {
        space = GetSpaceData(D_80110D44_2EF474_name_45[system->unk_1C]);
    } else {
        space = GetSpaceData(D_80110D44_2EF474_name_45[system->star_spawn_indices[system->unk_0A]]);
    }
    func_80053620_54220(&space->coords);
    func_80053980_54580(3.5f);
    HuPrcSleep(5);
    while (func_80053998_54598()) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    func_80044494_45094(guide->obj, 0, 2);
    func_8005B338_5BF38((Object **)guide);
    if (D_800F8CE4_F98E4.unk_2E == 0) {
        D_80113000_2F1730_name_45 = omAddPrcObj(func_80102D28_2E1458_name_45, 0x4800, 0, 0);
        D_80113000_2F1730_name_45->user_data = space;
        HuPrcSleep(30);
    } else {
        D_80113000_2F1730_name_45 = NULL;
    }
    D_800F920C_F9E0C[guide->amount].unk20 = 1;
    HuPrcVSleep();
    func_8008E2DC_8EEDC(guide->amount, 1);
    func_80057DC0_589C0(guide->amount);
    func_80044530_45130(guide->obj, -1, 0, 6, 2);
    func_8005B338_5BF38((Object **)guide);
    func_8008E4D0_8F0D0(guide->amount, 1);
    func_8002D4A0_2E0A0(guide->obj->omObj1->model[0]);
    if (system->unk_1C != -1) {
        while (D_80113000_2F1730_name_45 != NULL) {
            HuPrcVSleep();
        }
        if (D_800F8CE4_F98E4.unk_2E != 0) {
            if (swapped == 0) {
                space = GetSpaceData(D_80110D44_2EF474_name_45[system->star_spawn_indices[system->unk_0A]]);
            } else {
                space = GetSpaceData(D_80110D44_2EF474_name_45[system->unk_1C]);
            }
        } else {
            space = GetSpaceData(D_80110D44_2EF474_name_45[system->unk_1C]);
        }
        func_80053620_54220(&space->coords);
        func_80053980_54580(3.5f);
        HuPrcSleep(5);
        while (func_80053998_54598()) {
            HuPrcVSleep();
        }
        HuPrcSleep(5);
        func_80044494_45094(guide->obj, 0, 2);
        func_80029FE4_2ABE4(guide->obj->omObj1->model[0], D_80110D5C_2EF48C_name_45[system->current_board_index]);
        func_8005B338_5BF38((Object **)guide);
        func_8005AC6C_5B86C(guide->obj, D_80110D58_2EF488_name_45);
        D_800F920C_F9E0C[guide->amount].unk20 = 1;
        HuPrcVSleep();
        func_8008E2DC_8EEDC(guide->amount, 1);
        func_80057DC0_589C0(guide->amount);
        func_8008E4D0_8F0D0(guide->amount, 1);
    }
    func_800794A8_7A0A8(90);
    HuPrcSleep(30);
    InitFadeOut(2, 16);
    HuPrcSleep(17);
    D_800CCC18_CD818 = 1;
    func_80067720_68320();
    func_8005057C_5117C(guide);
    func_80063178_63D78();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

void func_80103548_2E1C78_name_45(void) {
    Vec pos;
    SpaceData *space;
    GW_PLAYER *player;
    Object *obj;
    UnkStruct80049ED4 *follow;
    f32 scale;
    f32 angle;
    s32 i;

    space = HuPrcCurrentGet()->user_data;
    player = BoardPlayerGet(CUR_PLAYER);
    if (D_80110D80_2EF4B0_name_45 == 0) {
        func_8007959C_7A19C(853);
    } else {
        func_8007959C_7A19C(846);
    }
    if (D_80113004_2F1734_name_45 == 0) {
        obj = func_80043510_44110(25, NULL);
    } else {
        obj = func_80043510_44110(13, NULL);
    }
    obj->flags |= 4;
    func_80056754_57354(obj);
    func_800B3160_B3D60(&obj->coords, space->coords.y, space->coords.z + 10.0f, space->rot.x);
    func_800B3160_B3D60(&pos, D_800C9B80_CA780->pos.x, D_800C9B80_CA780->pos.y, D_800C9B80_CA780->pos.z);
    obj->velocity.x = 15.0f;
    follow = func_80049ED4_4AAD4(obj, 0);
    follow->unk18 = 0.1f;
    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        scale += 0.5f;
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    func_8007959C_7A19C(812);
    angle = 0.0f;
    func_800B3160_B3D60(&pos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    func_80056D80_57980(&obj->coords, &pos, &obj->coords, 40);
    for (i = 0; i < 40; i++) {
        func_800B39F0_B45F0(D_800FC834_FD434[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    func_8004430C_44F0C(obj);
    func_80049F90_4AB90(follow);
    func_8005670C_5730C(&player->player_obj->rot);
    if (D_80113004_2F1734_name_45 == 0) {
        func_80067170_67D70(CUR_PLAYER, 5);
        if (D_80110D80_2EF4B0_name_45 != 0) {
            func_80079428_7A028(92);
        } else {
            PlayMusic(92);
        }
        gPlayers[GwSystem.current_player_index].stars++;
        if (gPlayers[GwSystem.current_player_index].stars > STARS_MAX) {
            gPlayers[GwSystem.current_player_index].stars = STARS_MAX;
        }
        func_8005DD68_5E968(CUR_PLAYER, 6, 0);
        func_80079718_7A318(245, gPlayers[GwSystem.current_player_index].character);
    } else {
        func_80067170_67D70(CUR_PLAYER, 5);
        func_80079428_7A028(93);
        func_8005DD68_5E968(CUR_PLAYER, 3, 0);
        func_80079718_7A318(273, gPlayers[GwSystem.current_player_index].character);
        HuPrcSleep(30);
    }
    HuPrcSleep(60);
    omDelPrcObj(NULL);
}

void func_80103968_2E2098_name_45(void *arg0) {
    Process *process;

    D_800FC734_FD334 = 0;
    D_80113004_2F1734_name_45 = 0;
    process = omAddPrcObj(func_80103548_2E1C78_name_45, 0x4800, 0, 0);
    process->user_data = arg0;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    D_800FC734_FD334 = 1;
}

void func_801039E4_2E2114_name_45(void *arg0) {
    Process *process;

    D_800FC734_FD334 = 0;
    D_80113004_2F1734_name_45 = 1;
    process = omAddPrcObj(func_80103548_2E1C78_name_45, 0x4800, 0, 0);
    process->user_data = arg0;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    D_800FC734_FD334 = 1;
}

void func_80103A64_2E2194_name_45(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

void func_80103AF4_2E2224_name_45(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

s32 func_80103B70_2E22A0_name_45(void) {
    return rand8() / 256.0f * 100.0f;
}

void func_80103BC4_2E22F4_name_45(void) {
    while (func_80053998_54598() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    D_80113008_2F1738_name_45 = func_8004CC7C_4D87C(0, 0x92, 1);
    D_8011300C_2F173C_name_45 = func_8004CC7C_4D87C(1, 0xA0, 1);
    D_80113018_2F1748_name_45 = func_8004CC7C_4D87C(0xD, 0xAE, 1);
    D_80113010_2F1740_name_45 = func_8004CC7C_4D87C(3, 0xBC, 1);
    D_80113014_2F1744_name_45 = func_8004CC7C_4D87C(0xB, 0xCA, 1);
    HuPrcSleep(3);
    D_800FA198_FAD98 = 1;
    D_80101058_101C58 = 1;
}

void func_80103C94_2E23C4_name_45(void) {
    D_800FA198_FAD98 = 0;
    D_80101058_101C58 = 0;
    func_8004CD70_4D970(D_80113008_2F1738_name_45);
    func_8004CD70_4D970(D_8011300C_2F173C_name_45);
    func_8004CD70_4D970(D_80113018_2F1748_name_45);
    func_8004CD70_4D970(D_80113010_2F1740_name_45);
    func_8004CD70_4D970(D_80113014_2F1744_name_45);
}

s32 func_80103CF4_2E2424_name_45(u8 *arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = func_80110908_2EF038_name_45();
                keys[gPlayers[GwSystem.current_player_index].port] = 0x400;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = -0x8000;
            }
            if (j == 0) {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], func_80057718_58318());
            } else {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }

    for (i = 0; i < 2; i++) {
        if (arg0[i] == 0) {
            func_8008D854_8E454(D_800F9052_F9C52, i);
        }
    }

    i = 0;
    do {
        i = func_8008BB48_8C748(D_800F9052_F9C52, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (arg0[i] == 0);
    return i;
}

s32 func_80103FB0_2E26E0_name_45(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = func_80110C84_2EF3B4_name_45();
                keys[gPlayers[i].port] = 0x400;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = -0x8000;
            }
            if (j == 0) {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], func_80057718_58318());
            } else {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }

    return func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

s32 func_801041D4_2E2904_name_45(void) {
    s32 isCpu = FALSE;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                isCpu = TRUE;
                keys[gPlayers[i].port] = -0x8000;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }
    if (isCpu) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], func_80057718_58318());
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }
    return func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

void func_80104380_2E2AB0_name_45(void) {
    s32 i;
    s32 j;
    s32 turnRange;
    s32 coinRange;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && gPlayers[i].stars != 0) {
            break;
        }
    }
    if (i != MAX_PLAYERS && gPlayers[GwSystem.current_player_index].coins >= 50) {
        if (GwSystem.total_turns == GwSystem.current_turn) {
            D_80113040_2F1770_name_45 = 1;
            return;
        }
        if (GwSystem.current_turn < 10) {
            turnRange = 0;
        } else if (GwSystem.current_turn < 30) {
            turnRange = 1;
        } else {
            turnRange = 2;
        }
        if (gPlayers[GwSystem.current_player_index].coins < 61) {
            coinRange = 0;
        } else if (gPlayers[GwSystem.current_player_index].coins < 71) {
            coinRange = 1;
        } else if (gPlayers[GwSystem.current_player_index].coins < 101) {
            coinRange = 2;
        } else {
            coinRange = 3;
        }
        if (func_80103B70_2E22A0_name_45() >= D_80110D84_2EF4B4_name_45[turnRange][coinRange]) {
            goto coins;
        }
        D_80113040_2F1770_name_45 = 1;
    }
    if (D_80113040_2F1770_name_45 != 1) {
coins:
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (j != GwSystem.current_player_index && gPlayers[j].coins != 0) {
                break;
            }
        }
        if (j != MAX_PLAYERS) {
            D_80113040_2F1770_name_45 = 0;
        } else {
            D_80113040_2F1770_name_45 = 2;
        }
    }
}

s32 func_801045C0_2E2CF0_name_45(void) {
    IntTbl4 near = { { 0, 0, 0, 0 } };
    s32 coins;
    s32 i;
    s32 rank;

    if (GwSystem.current_player_index != D_80113030_2F1760_name_45[0]) {
        coins = gPlayers[D_80113030_2F1760_name_45[0]].coins;
        i = 1;
        near.v[0] = 1;
    } else {
        coins = gPlayers[D_80113030_2F1760_name_45[1]].coins;
        i = 2;
        near.v[1] = 1;
    }
    for (; i < MAX_PLAYERS; i++) {
        if (GwSystem.current_player_index != D_80113030_2F1760_name_45[i] && gPlayers[D_80113030_2F1760_name_45[i]].coins + 5 >= coins) {
            near.v[i] = 1;
        }
    }
    rank = 4;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (near.v[i] != 0 && func_80059FD0_5ABD0(D_80113030_2F1760_name_45[i]) < rank) {
            rank = func_80059FD0_5ABD0(D_80113030_2F1760_name_45[i]);
        }
    }
    return rank;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80104778_2E2EA8_name_45);

void func_80104F7C_2E36AC_name_45(void) {
    s32 starRanks[4];
    s32 coinRanks[4];
    s32 i;
    s32 j;
    s32 rank;
    s32 ownRank;

    for (i = 0; i < MAX_PLAYERS; i++) {
        starRanks[i] = 0;
        coinRanks[i] = 0;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        starRanks[func_80059FD0_5ABD0(i)]++;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        coinRanks[rank]++;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        D_80113020_2F1750_name_45[i] = -1;
        D_80113030_2F1760_name_45[i] = -1;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        j = func_80059FD0_5ABD0(i);
        while (1) {
            if (D_80113020_2F1750_name_45[j] == -1) {
                break;
            }
            j++;
        }
        D_80113020_2F1750_name_45[j] = i;
        rank = 0;
        for (j = 0; j < MAX_PLAYERS; j++) {
            if (i != j) {
                rank += gPlayers[i].coins < gPlayers[j].coins;
            }
        }
        while (1) {
            if (D_80113030_2F1760_name_45[rank] == -1) {
                break;
            }
            rank++;
        }
        D_80113030_2F1760_name_45[rank] = i;
    }
    D_80113048_2F1778_name_45 = -1;
    D_80113044_2F1774_name_45 = -1;
    D_80113040_2F1770_name_45 = -1;
    func_80104380_2E2AB0_name_45();
    if (D_80113048_2F1778_name_45 == -1) {
        func_80104778_2E2EA8_name_45();
    }
    while (starRanks[D_80113048_2F1778_name_45] == 0) {
        D_80113048_2F1778_name_45--;
    }
    ownRank = func_80059FD0_5ABD0(GwSystem.current_player_index);
    if (ownRank == D_80113048_2F1778_name_45) {
        starRanks[ownRank]--;
    }
    rank = rand8() % starRanks[D_80113048_2F1778_name_45];
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index && D_80113048_2F1778_name_45 == func_80059FD0_5ABD0(i)) {
            if (rank == 0) {
                D_80113044_2F1774_name_45 = i;
                break;
            }
            rank--;
        }
    }
    if (D_80113040_2F1770_name_45 == 0 && gPlayers[D_80113044_2F1774_name_45].coins == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i != GwSystem.current_player_index && gPlayers[i].coins != 0) {
                D_80113044_2F1774_name_45 = i;
                break;
            }
        }
    }
}

s32 func_8010537C_2E3AAC_name_45(u8 *arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                func_80104F7C_2E36AC_name_45();
                steps = D_80113040_2F1770_name_45 + 1;
                keys[gPlayers[GwSystem.current_player_index].port] = 0x400;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = -0x8000;
            }
            if (j == 0) {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], func_80057718_58318());
            } else {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }

    for (i = 0; i < 2; i++) {
        if (arg0[i] == 0) {
            func_8008D854_8E454(D_800F9052_F9C52, i);
        }
    }

    i = 0;
    do {
        i = func_8008BB48_8C748(D_800F9052_F9C52, i, 1);
    } while (arg0[i] == 0);
    return i;
}

s32 func_80105630_2E3D60_name_45(s32 arg0, u8 *enabled) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = D_80113044_2F1774_name_45;
                steps += (D_80113044_2F1774_name_45 < i);
                keys[gPlayers[i].port] = 0x400;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }
    if (steps != 0) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        while (steps != 0) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = -0x8000;
            }
            func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], 0x10);
        }
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }
    for (i = 0; i < 3; i++) {
        if (enabled[i] == 0) {
            func_8008D854_8E454(D_800F9052_F9C52, i);
        }
    }
    i = 0;
    do {
        i = func_8008BB48_8C748(D_800F9052_F9C52, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

void func_801058A4_2E3FD4_name_45(void) {
    GwSystem.current_board_index = 3;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x3D, 0, 0x192);
}

void func_801058E0_2E4010_name_45(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_800572E0_57EE0(1, 0, 0);
    func_800572E0_57EE0(2, 0, 0);
    func_800572E0_57EE0(3, 0, 0);
    func_8005734C_57F4C(0, 1, 2);
    func_8005734C_57F4C(1, 1, 2);
    func_8005734C_57F4C(2, 1, 2);
    func_8005734C_57F4C(3, 1, 2);
    _SetFlag(0x43);
    func_8010285C_2E0F8C_name_45();
    D_800F8CE4_F98E4.unk_3C = 0;
    D_800F8CE4_F98E4.bank_coins = 0;
    D_800F8CE4_F98E4.unk_34 = 0;
    D_800F8CE4_F98E4.unk_32 = 0;
    D_800F8CE4_F98E4.unk_2E = 0;
    D_800F8CE4_F98E4.data[0] = 5;
    D_800F8CE4_F98E4.data[1] = 0;
    D_800F8CE4_F98E4.data[2] = 0;
    omOvlReturnEx(1);
}

void func_801059C4_2E40F4_name_45(void) {
    SpaceData *space;
    Vec dir;
    s32 i;

    omInitObjMan(160, 40);
    func_80026DAC_279AC(1, 100, 100, 100);
    func_80026DAC_279AC(2, 200, 200, 200);
    func_80062E10_63A10(24, 0x43, 29, 0);
    func_80055928_56528(D_80110D90_2EF4C0_name_45);
    func_80055980_56580(D_80110DA4_2EF4D4_name_45);

    space = GetSpaceData(2);
    func_80056658_57258(&space->coords, &GetSpaceData(111)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);
    space = GetSpaceData(3);
    func_80056658_57258(&space->coords, &GetSpaceData(110)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);
    space = GetSpaceData(7);
    func_80056658_57258(&space->coords, &GetSpaceData(109)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);

    func_8004D60C_4E20C(0, func_8010A724_2E8E54_name_45);
    func_8004D60C_4E20C(1, func_8010B3B4_2E9AE4_name_45);
    func_8004D60C_4E20C(8, func_8010B750_2E9E80_name_45);
    func_8004D60C_4E20C(2, func_8010B7C0_2E9EF0_name_45);
    func_8004D60C_4E20C(3, func_8010CB30_2EB260_name_45);
    func_8004D60C_4E20C(4, func_8010D0A8_2EB7D8_name_45);
    func_8004D60C_4E20C(5, func_8010D318_2EBA48_name_45);
    func_8004D60C_4E20C(6, func_8010BCA4_2EA3D4_name_45);
    func_8004D60C_4E20C(7, func_8010C6CC_2EADFC_name_45);
    func_8004D60C_4E20C(9, func_8010D54C_2EBC7C_name_45);
    func_8004D60C_4E20C(10, func_8010D860_2EBF90_name_45);
    func_8004D60C_4E20C(12, func_8010DED4_2EC604_name_45);
    func_8004D60C_4E20C(11, func_8010E108_2EC838_name_45);
    func_8004D60C_4E20C(13, func_8010E618_2ECD48_name_45);
    func_80044D98_45998(func_801106E4_2EEE14_name_45);

    for (i = 0; i < 7; i++) {
        func_800542E8_54EE8(i, D_80110D44_2EF474_name_45[i]);
    }

    if (_CheckFlag(0x4D)) {
        _ClearFlag(0x4D);
        if (D_800F8CE4_F98E4.unk_2E != 0) {
            func_80102A44_2E1174_name_45();
        } else {
            func_80102AB0_2E11E0_name_45();
        }
    }
    func_80102B54_2E1284_name_45();
    func_80105EC4_2E45F4_name_45();
    func_80105E3C_2E456C_name_45();
    func_80106114_2E4844_name_45();
    func_801063DC_2E4B0C_name_45();
    func_801065A0_2E4CD0_name_45();
    func_8010676C_2E4E9C_name_45();
    func_801067E4_2E4F14_name_45();
    func_80106954_2E5084_name_45();
    func_80106A74_2E51A4_name_45();
}

void func_80105CA4_2E43D4_name_45(void) {
    PlayMusic(10);
    func_800632F0_63EF0(10);
    func_80020070_20C70(2);
    func_801059C4_2E40F4_name_45();
    func_80053AA0_546A0(3);
    func_8005568C_5628C(D_801117B4_2EFEE4_name_45);
    func_8005568C_5628C(D_80111B04_2F0234_name_45);
    func_8005568C_5628C(D_8011181C_2EFF4C_name_45);
    func_80066C34_67834(0);
}

void func_80105D0C_2E443C_name_45(void) {
    func_80020070_20C70(1U);
    func_801059C4_2E40F4_name_45();
    func_80066C34_67834(1U);
}

void func_80105D38_2E4468_name_45(s16 arg0) {
    Object *obj;

    if (D_80113050_2F1780_name_45[arg0] == NULL) {
        if (D_8011304C_2F177C_name_45 == NULL) {
            obj = func_80043510_44110(0x17, NULL);
            func_80043DAC_449AC(obj);
            D_8011304C_2F177C_name_45 = obj;
        } else {
            obj = func_80043F7C_44B7C(D_8011304C_2F177C_name_45);
        }
        D_80113050_2F1780_name_45[arg0] = obj;
        obj->flags |= 2;
        func_80056754_57354(obj);
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110DF4_2EF524_name_45[arg0])->coords);
        func_80041AEC_426EC(6, obj, D_80110DB4_2EF4E4_name_45[arg0][0], D_80110DB4_2EF4E4_name_45[arg0][1]);
    }
}

void func_80105E3C_2E456C_name_45(void) {
    s32 i;

    D_8011304C_2F177C_name_45 = NULL;
    for (i = 0; i < 7; i++) {
        D_80113050_2F1780_name_45[i] = NULL;
        if (_CheckFlag(D_80110E04_2EF534_name_45[i]) == 0) {
            func_80105D38_2E4468_name_45(i);
        }
    }
}

void func_80105EC4_2E45F4_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    Object *obj;

    if (system->unk_1C != -1) {
        if (D_800F8CE4_F98E4.unk_2E != 0) {
            obj = func_80043510_44110(23, NULL);
        } else {
            obj = func_80043510_44110(29, NULL);
        }
        func_80043DAC_449AC(obj);
        D_800F64C8_F70C8 = obj;
        obj->flags |= 2;
        func_80056754_57354(obj);
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110DF4_2EF524_name_45[system->unk_1C])->coords);
        D_80110E14_2EF544_name_45 = func_80041AEC_426EC(11, obj, D_80110DB4_2EF4E4_name_45[system->unk_1C][0], D_80110DB4_2EF4E4_name_45[system->unk_1C][1]);
    } else {
        D_800F64C8_F70C8 = NULL;
    }
}

void func_80105FAC_2E46DC_name_45(void) {
    if (D_800F64C8_F70C8 != NULL) {
        func_8004430C_44F0C(D_800F64C8_F70C8);
    }
    if (D_80110E14_2EF544_name_45 != -1) {
        func_80041B40_42740(D_80110E14_2EF544_name_45);
    }
}

void func_80105FF4_2E4724_name_45(s16 arg0) {
    Object *obj;

    if (D_80113070_2F17A0_name_45[arg0] != NULL) {
        return;
    }
    if (D_8011306C_2F179C_name_45 == NULL) {
        obj = func_80043510_44110(8, NULL);
        func_8002D124_2DD24(obj->omObj1->model[0]);
        func_8002D124_2DD24(obj->omObj2->model[0]);
        D_8011306C_2F179C_name_45 = obj;
    } else {
        obj = func_80043F7C_44B7C(D_8011306C_2F179C_name_45);
    }
    func_800442DC_44EDC(obj);
    D_80113070_2F17A0_name_45[arg0] = obj;
    obj->flags |= 2;
    obj->velocity.x = 10.0f;
    func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110E18_2EF548_name_45[arg0])->coords);
    func_80041AEC_426EC(8, obj, D_80110DD0_2EF500_name_45[arg0][0], D_80110DD0_2EF500_name_45[arg0][1]);
}

void func_80106114_2E4844_name_45(void) {
    s32 i;

    D_8011306C_2F179C_name_45 = NULL;
    for (i = 0; i < 2; i++) {
        D_80113070_2F17A0_name_45[i] = 0;
        func_80105FF4_2E4724_name_45(i);
    }
}

void func_80106174_2E48A4_name_45(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (D_800F8CE4_F98E4.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            func_80044258_44E58(D_80113080_2F17B0_name_45[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            func_800442DC_44EDC(D_80113080_2F17B0_name_45[(bank * 5) + i]);
        }
    }
}

void func_80106270_2E49A0_name_45(s16 arg0) {
    Object *obj;

    if (D_80113080_2F17B0_name_45[arg0] != NULL) {
        return;
    }
    if (D_80113078_2F17A8_name_45 == NULL) {
        obj = func_80043510_44110(0x6C, NULL);
        func_80043DAC_449AC(obj);
        D_80113078_2F17A8_name_45 = obj;
    } else {
        obj = func_80043F7C_44B7C(D_80113078_2F17A8_name_45);
    }
    D_80113080_2F17B0_name_45[arg0] = obj;
    obj->flags |= 2;
    func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110E1C_2EF54C_name_45[arg0 / 5])->coords);
    func_800B31C0_B3DC0(&obj->coords, &D_80110E20_2EF550_name_45[arg0 % 5], &obj->coords);
    obj->omObj1->rot.x = D_80110E5C_2EF58C_name_45[arg0 % 5].x;
    obj->omObj1->rot.z = D_80110E5C_2EF58C_name_45[arg0 % 5].z;
    func_800442DC_44EDC(obj);
}

void func_801063DC_2E4B0C_name_45(void) {
    s32 i;

    D_80113078_2F17A8_name_45 = NULL;
    for (i = 0; i < 10; i++) {
        D_80113080_2F17B0_name_45[i] = NULL;
        func_80106270_2E49A0_name_45(i);
    }
    func_80106174_2E48A4_name_45();
}

void func_80106444_2E4B74_name_45(s16 arg0) {
    Object *obj;
    SpaceData *space;
    s32 pad[2]; // unused: the original stack frame has 8 spare bytes here

    if (D_801130AC_2F17DC_name_45[arg0] == NULL) {
        if (D_801130A8_2F17D8_name_45 == NULL) {
            obj = func_80043510_44110(D_80110E9D_2EF5CD_name_45[GwSystem.current_board_index][0], NULL);
            func_80043DAC_449AC(obj);
            D_801130A8_2F17D8_name_45 = obj;
        } else {
            obj = func_80043F7C_44B7C(D_801130A8_2F17D8_name_45);
        }
        D_801130AC_2F17DC_name_45[arg0] = obj;
        obj->flags |= 2;
        func_80029E80_2AA80(obj->omObj1->model[0], 2, 1);
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110E98_2EF5C8_name_45[arg0])->coords);

        space = GetSpaceData(D_80110DEC_2EF51C_name_45[arg0][0]);
        func_80056658_57258(&GetSpaceData(D_80110DEC_2EF51C_name_45[arg0][1])->coords, &space->coords, &obj->rot);
        func_80041AEC_426EC(12, obj, D_80110DE4_2EF514_name_45[arg0][0], D_80110DE4_2EF514_name_45[arg0][1]);
    }
}

void func_801065A0_2E4CD0_name_45(void) {
    s32 i;

    D_801130A8_2F17D8_name_45 = NULL;
    for (i = 0; i < 2; i++) {
        D_801130AC_2F17DC_name_45[i] = 0;
        func_80106444_2E4B74_name_45(i);
    }
}

void func_80106600_2E4D30_name_45(void) {
    HuPrcSleep(D_80110EF0_2EF620_name_45[GwSystem.current_board_index]);
    func_8007959C_7A19C(D_80110ECC_2EF5FC_name_45[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

void func_8010665C_2E4D8C_name_45(s32 arg0) {
    func_80029E80_2AA80(D_801130AC_2F17DC_name_45[arg0]->omObj1->model[0], 5, 0);
    if (D_80110EA8_2EF5D8_name_45[GwSystem.current_board_index] != -1) {
        func_8007959C_7A19C(D_80110EA8_2EF5D8_name_45[GwSystem.current_board_index]);
    }
    if (D_80110ECC_2EF5FC_name_45[GwSystem.current_board_index] != -1) {
        omAddPrcObj(func_80106600_2E4D30_name_45, 0x1000, 0, 0);
    }
}

void func_80106700_2E4E30_name_45(s32 index) {
    func_80029E80_2AA80(D_801130AC_2F17DC_name_45[index]->omObj1->model[0], 1, 4);
    if (D_80110F14_2EF644_name_45[GwSystem.current_board_index] != -1) {
        func_8007959C_7A19C(D_80110F14_2EF644_name_45[GwSystem.current_board_index]);
    }
}

void func_8010676C_2E4E9C_name_45(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_80041B60_42760(10, &GetSpaceData(D_80110F38_2EF668_name_45[i])->coords, D_80110DD8_2EF508_name_45[i][0], D_80110DD8_2EF508_name_45[i][1]);
    }
}

void func_801067E4_2E4F14_name_45(void) {
    func_80041B60_42760(9, &GetSpaceData(D_80110F3C_2EF66C_name_45)->coords, D_80110DE0_2EF510_name_45[0][0], D_80110DE0_2EF510_name_45[0][1]);
}

void func_80106820_2E4F50_name_45(s16 arg0) {
    Object *obj;
    SpaceData *space;
    s32 pad[2]; // unused: the original stack frame has 8 spare bytes here

    if (D_801130B8_2F17E8_name_45[arg0] == NULL) {
        if (D_801130B4_2F17E4_name_45 == NULL) {
            obj = func_80043510_44110(0x84, NULL);
            func_80043DAC_449AC(obj);
            D_801130B4_2F17E4_name_45 = obj;
        } else {
            obj = func_80043F7C_44B7C(D_801130B4_2F17E4_name_45);
        }
        D_801130B8_2F17E8_name_45[arg0] = obj;
        obj->flags |= 2;
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110F40_2EF670_name_45[arg0])->coords);
        obj->velocity.x = 5.0f;
        space = GetSpaceData(D_80110F44_2EF674_name_45[arg0][0]);
        func_80056658_57258(&space->coords, &GetSpaceData(D_80110F44_2EF674_name_45[arg0][1])->coords, &obj->rot);
    } else {
        func_80044258_44E58(D_801130B8_2F17E8_name_45[arg0]);
    }
}

void func_80106954_2E5084_name_45(void) {
    s32 i;

    D_801130B4_2F17E4_name_45 = NULL;
    for (i = 0; i < 2; i++) {
        D_801130B8_2F17E8_name_45[i] = NULL;
        if (D_800F8CE4_F98E4.data[i + 1] != 0) {
            func_80106820_2E4F50_name_45(i);
        }
    }
}

void func_801069D8_2E5108_name_45(void) {
    func_8003E52C_3F12C(D_80110F50_2EF680_name_45, (u8)D_800F8CE4_F98E4.data[0]);
    func_80029A8C_2A68C(D_801130C0_2F17F0_name_45->omObj1->model[0]);
}

void func_80106A18_2E5148_name_45(void) {
    if (D_80110F4C_2EF67C_name_45 != NULL) {
        DataClose(D_80110F4C_2EF67C_name_45);
        D_80110F4C_2EF67C_name_45 = NULL;
    }
    if (D_80110F50_2EF680_name_45 != -1) {
        func_8003E964_3F564(D_80110F50_2EF680_name_45);
        D_80110F50_2EF680_name_45 = -1;
    }
}

void func_80106A74_2E51A4_name_45(void) {
    Object *obj;

    obj = func_80043510_44110(0x87, NULL);
    D_801130C0_2F17F0_name_45 = obj;
    obj->flags |= 2;
    func_800B3170_B3D70(&obj->coords, &GetSpaceData(0x78)->coords);
    func_800B3160_B3D60(&obj->scale, 0.6f, 0.6f, 0.6f);
    obj->coords.y = -5.0f;
    D_80110F4C_2EF67C_name_45 = DataRead(0xA01E8);
    D_80110F50_2EF680_name_45 = func_8003D8F0_3E4F0(D_800FC834_FD434[*obj->omObj1->model].hmf, D_80110F4C_2EF67C_name_45, 0, "b004_0400_DEF");
    func_801069D8_2E5108_name_45();
    func_800632E4_63EE4(func_80106A18_2E5148_name_45);
}

void func_80106B58_2E5288_name_45(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    func_80103BC4_2E22F4_name_45();
    win = func_80041A74_42674(GwSystem.current_player_index, D_80111428_2EFB58_name_45);
    func_800417EC_423EC(win, GwSystem.current_player_index, 0);
    if (func_8005DCA0_5E8A0(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = func_80044800_45400(D_80111398_2EFAC8_name_45);
        } else {
            count = func_80044800_45400(D_80110F9C_2EF6CC_name_45);
        }
        for (i = 0; i < count; i++) {
            func_80041610_42210(win, -2);
        }
        func_80041610_42210(win, -4);
    }
    result = func_800418D8_424D8(win);
    func_8004108C_41C8C(win);
    func_80103C94_2E23C4_name_45();
    if (result == 0) {
        func_8005734C_57F4C(CUR_PLAYER, 3, 0);
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 9, 0);
    }
    omDelPrcObj(NULL);
}

s32 func_80106C70_2E53A0_name_45(s32 arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = 1;
                if (arg0 != 0) {
                    steps = func_80044800_45400(D_80111484_2EFBB4_name_45) + 1;
                }
                keys[gPlayers[i].port] = 0x400;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = -0x8000;
            }
            if (j == 0) {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], func_80057718_58318());
            } else {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }

    return func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

void func_80106EC8_2E55F8_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    UnkVibrateProcess *vib;
    UnkEA790Struct *junction;
    s32 choice;
    s32 link;
    s32 i;
    s32 steps;

    if (gPlayers[system->current_player_index].item == 1) {
        func_80046D2C_4792C(system->current_player_index);
        func_8005DD68_5E968(CUR_PLAYER, -1, 2);
        func_80056C30_57830(CUR_PLAYER, 8, 121);
        HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.6f));
        HuPrcChildWatch();
        func_80067170_67D70(CUR_PLAYER, 1);
retry:
        func_800560A4_56CA4(20, 19);
        choice = func_80106C70_2E53A0_name_45(0);
        func_80056144_56D44();
        func_80056168_56D68();
        switch (choice) {
        case 0:
            gPlayers[system->current_player_index].item = -1;
            func_8005600C_56C0C(20, 20);
            func_8010665C_2E4D8C_name_45(0);
            vib = func_800672BC_67EBC(CUR_PLAYER, 2, 5);
            HuPrcSleep(20);
            func_8006735C_67F5C(vib);
            func_80103BC4_2E22F4_name_45();
            junction = func_80041A74_42674(GwSystem.current_player_index, D_80111440_2EFB70_name_45);
            func_800417EC_423EC(junction, GwSystem.current_player_index, 0);
            if (func_8005DCA0_5E8A0(CUR_PLAYER)) {
                if (GwSystem.current_player_index == 4) {
                    steps = func_80044800_45400(D_80111374_2EFAA4_name_45);
                } else {
                    steps = func_80044800_45400(D_80111068_2EF798_name_45);
                }
                for (i = 0; i < steps; i++) {
                    func_80041610_42210(junction, -2);
                }
                func_80041610_42210(junction, -4);
            }
            link = func_800418D8_424D8(junction);
            func_8004108C_41C8C(junction);
            func_80103C94_2E23C4_name_45();
            if (link == 0) {
                func_8005734C_57F4C(CUR_PLAYER, 11, 0);
            } else {
                func_8005734C_57F4C(CUR_PLAYER, 5, 0);
                func_80106700_2E4E30_name_45(0);
            }
            break;
        case 1:
            func_8005600C_56C0C(20, 21);
            func_8005734C_57F4C(CUR_PLAYER, 5, 0);
            break;
        case 2:
            func_80103A64_2E2194_name_45();
            goto retry;
        }
        func_8004655C_4715C(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.3f));
        HuPrcChildWatch();
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 5, 0);
    }
    omDelPrcObj(NULL);
}

void func_801071C0_2E58F0_name_45(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    func_80103BC4_2E22F4_name_45();
    win = func_80041A74_42674(GwSystem.current_player_index, D_801114AC_2EFBDC_name_45);
    func_800417EC_423EC(win, GwSystem.current_player_index, 0);
    if (func_8005DCA0_5E8A0(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = func_80044800_45400(D_801113D4_2EFB04_name_45);
        } else {
            count = func_80044800_45400(D_801110E0_2EF810_name_45);
        }
        for (i = 0; i < count; i++) {
            func_80041610_42210(win, -2);
        }
        func_80041610_42210(win, -4);
    }
    result = func_800418D8_424D8(win);
    func_8004108C_41C8C(win);
    func_80103C94_2E23C4_name_45();
    if (result == 0) {
        func_8005734C_57F4C(CUR_PLAYER, 6, 0);
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 13, 0);
    }
    omDelPrcObj(NULL);
}

void func_801072D8_2E5A08_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    UnkVibrateProcess *vib;
    UnkEA790Struct *junction;
    s32 choice;
    s32 link;
    s32 i;
    s32 steps;

    if (gPlayers[system->current_player_index].item == 1) {
        func_80046D2C_4792C(system->current_player_index);
        func_8005DD68_5E968(CUR_PLAYER, -1, 2);
        func_80056C30_57830(CUR_PLAYER, 8, 122);
        HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.6f));
        HuPrcChildWatch();
        func_80067170_67D70(CUR_PLAYER, 1);
retry:
        func_800560A4_56CA4(20, 19);
        choice = func_80106C70_2E53A0_name_45(1);
        func_80056144_56D44();
        func_80056168_56D68();
        switch (choice) {
        case 0:
            gPlayers[system->current_player_index].item = -1;
            func_8005600C_56C0C(20, 20);
            func_8010665C_2E4D8C_name_45(1);
            vib = func_800672BC_67EBC(CUR_PLAYER, 2, 5);
            HuPrcSleep(20);
            func_8006735C_67F5C(vib);
            func_80103BC4_2E22F4_name_45();
            junction = func_80041A74_42674(GwSystem.current_player_index, D_801114C4_2EFBF4_name_45);
            func_800417EC_423EC(junction, GwSystem.current_player_index, 0);
            if (func_8005DCA0_5E8A0(CUR_PLAYER)) {
                if (GwSystem.current_player_index == 4) {
                    steps = func_80044800_45400(D_80111374_2EFAA4_name_45);
                } else {
                    steps = func_80044800_45400(D_80111110_2EF840_name_45);
                }
                for (i = 0; i < steps; i++) {
                    func_80041610_42210(junction, -2);
                }
                func_80041610_42210(junction, -4);
            }
            link = func_800418D8_424D8(junction);
            func_8004108C_41C8C(junction);
            func_80103C94_2E23C4_name_45();
            if (link == 0) {
                func_8005734C_57F4C(CUR_PLAYER, 16, 0);
            } else {
                func_8005734C_57F4C(CUR_PLAYER, 19, 0);
                func_80106700_2E4E30_name_45(1);
            }
            break;
        case 1:
            func_8005600C_56C0C(20, 21);
            func_8005734C_57F4C(CUR_PLAYER, 19, 0);
            break;
        case 2:
            func_80103A64_2E2194_name_45();
            goto retry;
        }
        func_8004655C_4715C(system->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.3f));
        HuPrcChildWatch();
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 19, 0);
    }
    omDelPrcObj(NULL);
}

void func_801075D0_2E5D00_name_45(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    func_80103BC4_2E22F4_name_45();
    win = func_80041A74_42674(GwSystem.current_player_index, D_801114DC_2EFC0C_name_45);
    func_800417EC_423EC(win, GwSystem.current_player_index, 0);
    if (func_8005DCA0_5E8A0(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = func_80044800_45400(D_80111404_2EFB34_name_45);
        } else {
            count = func_80044800_45400(D_8011117C_2EF8AC_name_45);
        }
        for (i = 0; i < count; i++) {
            func_80041610_42210(win, -2);
        }
        func_80041610_42210(win, -4);
    }
    result = func_800418D8_424D8(win);
    func_8004108C_41C8C(win);
    func_80103C94_2E23C4_name_45();
    if (result == 0) {
        func_8005734C_57F4C(CUR_PLAYER, 1, 0);
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 18, 0);
    }
    omDelPrcObj(NULL);
}

void func_801076E8_2E5E18_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 1, 4);
}

void func_8010770C_2E5E3C_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 2, 0);
}

void func_80107730_2E5E60_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 4, 0);
}

void func_80107754_2E5E84_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 7, 0);
}

void func_80107778_2E5EA8_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 2, 0);
}

void func_8010779C_2E5ECC_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 17, 0);
}

void func_801077C0_2E5EF0_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 3, 6);
}

void func_801077E4_2E5F14_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 17, 0);
}

void func_80107808_2E5F38_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 5, 2);
}

void func_8010782C_2E5F5C_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 14, 0);
}

void func_80107850_2E5F80_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 17, 0);
}

void func_80107874_2E5FA4_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 14, 0);
}

void func_80107898_2E5FC8_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 7, 0);
}

void func_801078BC_2E5FEC_name_45(void) {
    func_8005734C_57F4C(CUR_PLAYER, 17, 0);
}

void func_801078E0_2E6010_name_45(void) {
    Object *smoke;
    f32 scale;
    f32 angle;

    func_8007959C_7A19C(0x36C);
    smoke = func_80043510_44110(0x6F, NULL);
    func_800B3170_B3D70(&smoke->coords, &D_800F64C8_F70C8->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_80105FAC_2E46DC_name_45();
    D_800F8CE4_F98E4.unk_2E = 0;
    func_800542B8_54EB8(0);
    func_80105EC4_2E45F4_name_45();

    for (; scale >= 1.0f; scale -= 1.0) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_45_name/2E0F30", D_80112EF8_2F1628_name_45);

void func_80107AE0_2E6210_name_45(void) {
    GW_SYSTEM *system;
    char str[16];
    s16 space;
    s16 choice;
    s32 isHidden;
    s32 chance;

    space = func_800558F4_564F4();
    system = &GwSystem;
    isHidden = FALSE;
    if (system->current_player_index == 4) {
        return;
    }
    if (func_80102C3C_2E136C_name_45(space) == 1) {
        func_80046D2C_4792C(system->current_player_index);
        func_8005DD68_5E968(CUR_PLAYER, -1, 2);
        func_80056C30_57830(CUR_PLAYER, 8, func_80102830_2E0F60_name_45());
        HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.6f));
        HuPrcChildWatch();
        if (gPlayers[system->current_player_index].turn_status != 0) {
            str[0] = 24;
            str[1] = gPlayers[system->current_player_index].character;
            str[2] = 0;
            func_80056368_56F68(3, 0x231, (s32)str, 0, 0, 0, 0);
            func_80056458_57058();
            func_80056144_56D44();
            func_80056168_56D68();
        } else {
shop:
            if (D_800F8CE4_F98E4.unk_2E != 0) {
                func_8005600C_56C0C(3, 0x22C);
            }
        }
        if (gPlayers[system->current_player_index].stars >= STARS_MAX) {
            func_8007959C_7A19C(288);
            func_8005600C_56C0C(3, 0x22B);
            if (D_800CCC16 != 0) {
                func_800114E8_120E8(D_800F64B0_F70B0, 60);
                D_800F64B0_F70B0 = -1;
            }
            goto end;
        }
        if (gPlayers[system->current_player_index].coins >= 20) {
            func_8007959C_7A19C(286);
retry:
            func_800560A4_56CA4(3, 0x227);
            choice = func_801041D4_2E2904_name_45();
            func_80056144_56D44();
            func_80056168_56D68();
            switch (choice) {
            case 0:
                func_8004CA34_4D634(system->current_player_index, -20);
                func_800614B4_620B4(system->current_player_index, -20);
                HuPrcSleep(30);
                if (!isHidden) {
                    func_8005600C_56C0C(3, 0x229);
                    if (D_800CCC16 != 0) {
                        func_80079464_7A064();
                        func_800114E8_120E8(D_800F64B0_F70B0, 60);
                        D_800F64B0_F70B0 = -1;
                    } else {
                        func_800794A8_7A0A8(90);
                    }
                    func_80103968_2E2098_name_45(D_8011304C_2F177C_name_45);
                    func_800573AC_57FAC();
                    func_8006706C_67C6C(2);
                    return;
                }
                func_8005600C_56C0C(3, 0x22D);
                func_801078E0_2E6010_name_45();
                HuPrcSleep(30);
                func_801039E4_2E2114_name_45(D_800F64C8_F70C8);
                func_8005600C_56C0C(5, 0x22E);
                goto end;
            case 1:
                if (D_800CCC16 != 0) {
                    func_800114E8_120E8(D_800F64B0_F70B0, 60);
                    D_800F64B0_F70B0 = -1;
                }
                func_8005600C_56C0C(3, 0x22A);
                goto end;
            case 2:
                func_80103A64_2E2194_name_45();
                goto retry;
            default:
                return;
            }
        } else {
            func_8007959C_7A19C(288);
            func_8005600C_56C0C(3, 0x228);
            if (D_800CCC16 != 0) {
                func_800114E8_120E8(D_800F64B0_F70B0, 60);
                D_800F64B0_F70B0 = -1;
            }
        }
    } else if (func_80102C3C_2E136C_name_45(space) == 2) {
        func_80046D2C_4792C(system->current_player_index);
        func_8005DD68_5E968(CUR_PLAYER, -1, 2);
        func_80056C30_57830(CUR_PLAYER, 8, D_80110D44_2EF474_name_45[system->unk_1C]);
        HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.6f));
        HuPrcChildWatch();
        if (D_800F8CE4_F98E4.unk_2E == 0) {
            func_8007959C_7A19C(867);
        }
        if (gPlayers[system->current_player_index].turn_status != 0) {
            if (D_800F8CE4_F98E4.unk_2E != 0) {
                func_8005600C_56C0C(3, 0x22F);
                func_801078E0_2E6010_name_45();
                HuPrcSleep(30);
                func_8005600C_56C0C(5, 0x230);
                func_8004CA34_4D634(system->current_player_index, 20);
                func_800614B4_620B4(system->current_player_index, 20);
            } else if (D_800F8CE4_F98E4.unk_34 == 0) {
                func_8005600C_56C0C(5, 0x427);
                func_8004CA34_4D634(system->current_player_index, 20);
                func_800614B4_620B4(system->current_player_index, 20);
            } else {
                sprintf(str, D_80112EF8_2F1628_name_45, D_800F8CE4_F98E4.unk_34);
                func_80056368_56F68(5, 0x426, (s32)str, 0, 0, 0, 0);
                func_80056458_57058();
                func_80056144_56D44();
                func_80056168_56D68();
                func_8004CA34_4D634(system->current_player_index, D_800F8CE4_F98E4.unk_34);
                func_800614B4_620B4(system->current_player_index, D_800F8CE4_F98E4.unk_34);
                D_800F8CE4_F98E4.unk_34 = 0;
            }
            goto wait;
        }
        if (D_800F8CE4_F98E4.unk_2E == 0) {
            if (gPlayers[system->current_player_index].coins == 0) {
                func_8005600C_56C0C(5, 0x422);
                goto end;
            }
            func_8005600C_56C0C(5, 0x421);
            func_80059120_59D20(D_800F64C8_F70C8, 2.0f, -0.5f);
            func_80059158_59D58(D_800F64C8_F70C8);
            func_80059120_59D20(D_800F64C8_F70C8, 2.0f, -0.5f);
            func_80059158_59D58(D_800F64C8_F70C8);
            chance = func_80103B70_2E22A0_name_45();
            if (chance >= D_801115D4_2EFD04_name_45[func_80059FD0_5ABD0(system->current_player_index)]) {
                if (gPlayers[system->current_player_index].coins >= 5) {
                    func_8005600C_56C0C(5, 0x423);
                    D_800F8CE4_F98E4.unk_34 += 5;
                    func_8004CA34_4D634(system->current_player_index, -5);
                    func_800614B4_620B4(system->current_player_index, -5);
                } else {
                    sprintf(str, D_80112EF8_2F1628_name_45, gPlayers[system->current_player_index].coins);
                    func_80056368_56F68(5, 0x425, (s32)str, 0, 0, 0, 0);
                    func_80056144_56D44();
                    func_80056168_56D68();
                    D_800F8CE4_F98E4.unk_34 += gPlayers[system->current_player_index].coins;
                    func_8004CA34_4D634(system->current_player_index, -gPlayers[system->current_player_index].coins);
                    func_800614B4_620B4(system->current_player_index, -gPlayers[system->current_player_index].coins);
                }
wait:
                HuPrcSleep(30);
            } else {
                func_80056368_56F68(5, 0x424, 0, 0, 0, 0, 0);
                func_80056144_56D44();
                func_8004CA34_4D634(system->current_player_index, 5);
                func_800614B4_620B4(system->current_player_index, 5);
                HuPrcSleep(30);
                func_80056124_56D24();
                func_80056458_57058();
                func_80056144_56D44();
                func_80056168_56D68();
            }
            goto end;
        }
        isHidden = TRUE;
        goto shop;
    } else {
        return;
    }
end:
    func_8004655C_4715C(system->current_player_index);
    HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.3f));
    HuPrcChildWatch();
}

void func_80108320_2E6A50_name_45(void) {
    char paid[16];
    char total[16];
    s16 space;
    GW_SYSTEM *system;

    space = func_800558F4_564F4();
    system = &GwSystem;
    if (system->current_player_index == 4) {
        return;
    }
    if (func_80047DE8_489E8(system->current_player_index) <= 0) {
        func_80067170_67D70(CUR_PLAYER, 3);
    }
    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    switch (space) {
    case 12:
        func_80056C30_57830(CUR_PLAYER, 8, 108);
        break;
    case 34:
        func_80056C30_57830(CUR_PLAYER, 8, 107);
        break;
    }
    HuPrcSleep(8);
    func_8007959C_7A19C(230);
    if (func_80047DE8_489E8(system->current_player_index) > 0) {
        func_80046D2C_4792C(system->current_player_index);
        if (gPlayers[system->current_player_index].coins != 0 && gPlayers[system->current_player_index].coins < 5) {
            sprintf(paid, D_80112EF8_2F1628_name_45, gPlayers[system->current_player_index].coins);
            sprintf(total, D_80112EF8_2F1628_name_45, D_800F8CE4_F98E4.bank_coins + gPlayers[system->current_player_index].coins);
            func_80056368_56F68(2, 0x17, (s32)paid, (s32)total, 0, 0, 0);
            func_80056144_56D44();
            D_800F8CE4_F98E4.bank_coins += gPlayers[system->current_player_index].coins;
            func_80106174_2E48A4_name_45();
            func_8004CA34_4D634(system->current_player_index, -gPlayers[system->current_player_index].coins);
            func_800614B4_620B4(system->current_player_index, -gPlayers[system->current_player_index].coins);
            HuPrcSleep(30);
            func_80056124_56D24();
        } else if (gPlayers[system->current_player_index].coins == 0) {
            sprintf(paid, D_80112EF8_2F1628_name_45, D_800F8CE4_F98E4.bank_coins);
            func_80056368_56F68(2, 0x18, (s32)paid, 0, 0, 0, 0);
        } else {
            sprintf(paid, D_80112EF8_2F1628_name_45, D_800F8CE4_F98E4.bank_coins + 5);
            func_80056368_56F68(2, 0x16, (s32)paid, 0, 0, 0, 0);
            func_80056144_56D44();
            D_800F8CE4_F98E4.bank_coins += 5;
            func_80106174_2E48A4_name_45();
            func_8004CA34_4D634(system->current_player_index, -5);
            func_800614B4_620B4(system->current_player_index, -5);
            HuPrcSleep(30);
            func_80056124_56D24();
        }
        func_80056458_57058();
        func_80056144_56D44();
        func_80056168_56D68();
        func_8004655C_4715C(system->current_player_index);
    } else if (D_800F8CE4_F98E4.bank_coins != 0) {
        sprintf(paid, D_80112EF8_2F1628_name_45, D_800F8CE4_F98E4.bank_coins);
        func_80056368_56F68(2, 0x19, (s32)paid, 0, 0, 0, 0);
        func_80056144_56D44();
        func_8004CA34_4D634(system->current_player_index, D_800F8CE4_F98E4.bank_coins);
        func_800614B4_620B4(system->current_player_index, D_800F8CE4_F98E4.bank_coins);
        D_800F8CE4_F98E4.bank_coins = 0;
        func_80106174_2E48A4_name_45();
        func_8005670C_5730C(&BoardPlayerGet(CUR_PLAYER)->player_obj->rot);
        func_8005DD68_5E968(CUR_PLAYER, 5, 0);
        func_80079718_7A318(259, gPlayers[system->current_player_index].character);
        HuPrcSleep(30);
        func_80056124_56D24();
        func_80056458_57058();
        func_80056144_56D44();
        func_80056168_56D68();
    } else {
        func_8005600C_56C0C(2, 0x1A);
    }
}

s32 func_80108754_2E6E84_name_45(s32 arg0) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801130C8_2F17F8_name_45[i] != 0) {
            if (D_80111610_2EFD40_name_45[D_801130C4_2F17F4_name_45][i] == arg0) {
                return i;
            }
        }
    }
    return -1;
}

s32 func_801087C0_2E6EF0_name_45(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_80111610_2EFD40_name_45[D_801130C4_2F17F4_name_45][i] == -1) {
            break;
        }
    }
    return i;
}

void func_8010880C_2E6F3C_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    u8 enabled[8];
    char texts[5][4];
    Vec rot;
    GW_PLAYER *player;
    void *data;

    s16 group;
    s16 anim;
    s32 shop;
    s32 count;
    s32 choice;
    s32 answer;
    s32 i;

    player = BoardPlayerGet(CUR_PLAYER);
    if (system->current_player_index == 4) {
        return;
    }
    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    func_80056C30_57830(CUR_PLAYER, 8, 111);
    HuPrcSleep(8);
    func_80046D2C_4792C(system->current_player_index);
    func_8007959C_7A19C(230);
    if (system->current_turn == system->total_turns) {
        func_8005600C_56C0C(1, 0x1F9);
    } else if (gPlayers[system->current_player_index].item != -1) {
        func_8005600C_56C0C(1, 0x1F0);
    } else if (gPlayers[system->current_player_index].coins < 10) {
        func_8005600C_56C0C(1, 0x1EF);
    } else {
retry:
        func_800560A4_56CA4(1, 0x1EE);
        answer = func_80103FB0_2E26E0_name_45();
        func_80056144_56D44();
        func_80056168_56D68();
        switch (answer) {
        case 0:
shop:
            for (i = 0; i < 2; i++) {
                if (system->current_turn >= D_80111604_2EFD34_name_45[system->current_game_length][i] && system->current_turn < D_80111604_2EFD34_name_45[system->current_game_length][i + 1]) {
                    break;
                }
            }
            shop = D_801115F8_2EFD28_name_45[i][func_80059FD0_5ABD0(system->current_player_index)];
            count = 0;
            for (i = 0; i < 5; i++) {
                enabled[i] = 1;
                texts[i][0] = 0;
                if (D_80111610_2EFD40_name_45[shop][i] != -1) {
                    if (D_800CC000[D_80111610_2EFD40_name_45[shop][i]] > gPlayers[system->current_player_index].coins) {
                        enabled[i] = 0;
                        texts[i][0] = 1;
                    }
                    texts[i][1] = 0;
                    count++;
                }
            }
            for (; i < 8; i++) {
                enabled[i] = 1;
            }
            func_8008DAC0_8E6C0(40);
            func_80056524_57124(40);
            func_80056368_56F68(1, D_80111634_2EFD64_name_45[shop], (s32)texts[0], (s32)texts[1], (s32)texts[2], (s32)texts[3], (s32)texts[4]);
            func_80056524_57124(0);
            D_801130C4_2F17F4_name_45 = shop;
            D_801130C8_2F17F8_name_45 = enabled;
            choice = func_80103CF4_2E2424_name_45(enabled);
            func_80056144_56D44();
            func_80056168_56D68();
            if (choice == count) {
                D_800FC734_FD334 = 0;
                func_8004E484_4F084(system->current_player_index);
                D_800FC734_FD334 = 1;
                goto shop;
            }
            if (choice == count + 1 || choice == -1) {
                goto retry;
            }

            func_8004CA34_4D634(system->current_player_index, -D_800CC000[D_80111610_2EFD40_name_45[shop][choice]]);
            func_800614B4_620B4(system->current_player_index, -D_800CC000[D_80111610_2EFD40_name_45[shop][choice]]);
            HuPrcSleep(30);
            gPlayers[system->current_player_index].item = D_80111610_2EFD40_name_45[shop][choice];
            group = SprCreate(1, 5);
            data = DataRead(D_800CCBDC_CD7DC[D_80111610_2EFD40_name_45[shop][choice]]);
            anim = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(group, 0, anim, 0);
            SprPrioSet(group, 0, 10);
            func_8008225C_82E5C(group, 0, 0);
            SprAttrSet(group, 0, 0x1000);
            SprPosSet(group, 0, 160, 90);
            func_80082488_83088(group, 0, 0);
            func_8005670C_5730C(&rot);
            func_80056B78_57778(&player->player_obj->rot, &rot, &player->player_obj->rot, 10);
            func_8007959C_7A19C(25);
            for (i = 0; i < 10; i++) {
                func_80082488_83088(group, 0, i * 25);
                HuPrcVSleep();
            }
            func_80082488_83088(group, 0, 256);
            func_8005DD68_5E968(CUR_PLAYER, 5, 0);
            HuPrcSleep(5);
            func_80079718_7A318(259, gPlayers[system->current_player_index].character);
            HuPrcSleep(45);
            func_8005DD68_5E968(CUR_PLAYER, -1, 2);
            HuPrcSleep(10);
            SprAnimKill(anim);
            SprKill(group);
            break;
        case 1:
            func_8005600C_56C0C(1, 0x1F1);
            break;
        case 2:
            func_80103A64_2E2194_name_45();
            goto retry;
        }
    }
    func_8004655C_4715C(system->current_player_index);
}

void func_80108E18_2E7548_name_45(Object *arg0) {
    s32 i;

    func_80044258_44E58(arg0);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        func_8002D0A0_2DCA0(arg0->omObj1->model[0], i);
        func_8002D0A0_2DCA0(arg0->omObj2->model[0], i);
    }
    func_8002D0A0_2DCA0(arg0->omObj1->model[0], 0xFF);
    func_8002D0A0_2DCA0(arg0->omObj2->model[0], 0xFF);
}

void func_80108EB8_2E75E8_name_45(Object *arg0) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        func_8002D0A0_2DCA0(arg0->omObj1->model[0], i);
        func_8002D0A0_2DCA0(arg0->omObj2->model[0], i);
    }

    func_8002D0A0_2DCA0(arg0->omObj1->model[0], 0);
    func_8002D0A0_2DCA0(arg0->omObj2->model[0], 0);
    func_800442DC_44EDC(arg0);
}

s32 func_80108F58_2E7688_name_45(s32 playerNo) {
    s16 groups[MAX_PLAYERS];
    s16 anim;
    s16 playerAnim;
    s16 group;
    void *data;
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    if (playerNo == -1) {
        data = DataRead(0xA000B);
        anim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (i == GwSystem.current_player_index || gPlayers[i].stars == 0) {
                groups[i] = -1;
            } else {
                groups[i] = SprCreate(1, 5);
                SprAnimSet(groups[i], 0, anim, 0);
                SprPrioSet(groups[i], 0, 10);
                func_8008225C_82E5C(groups[i], 0, 0);
                SprAttrSet(groups[i], 0, 0x1000);
                SprPosSet(groups[i], 0, D_8011166C_2EFD9C_name_45[i].x, D_8011166C_2EFD9C_name_45[i].y);
                func_80082488_83088(groups[i], 0, 0);
            }
        }
        func_8007959C_7A19C(887);
        for (j = 0; j < 17; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * D_8011168C_2EFDBC_name_45[i].x + D_8011166C_2EFD9C_name_45[i].x,
                              j * D_8011168C_2EFDBC_name_45[i].y + D_8011166C_2EFD9C_name_45[i].y);
                    func_80082488_83088(groups[i], 0, j * 16);
                }
            }
            HuPrcVSleep();
        }
        count = 0;
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (groups[i] != -1) {
                func_80082488_83088(groups[i], 0, 255);
                gPlayers[i].stars--;
                count++;
                func_80067170_67D70(i, 5);
            }
        }
        func_8007959C_7A19C(228);
        for (j = 0; j < 30; j++) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, D_8011168C_2EFDBC_name_45[i].x * 16.0f + D_8011166C_2EFD9C_name_45[i].x,
                              D_8011168C_2EFDBC_name_45[i].y * 16.0f + D_8011166C_2EFD9C_name_45[i].y +
                                  2.0f * sinf((j * 90) * 0.017453292519943295));
                }
            }
            HuPrcVSleep();
        }
        for (j = 16; j >= 0; j--) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if (groups[i] != -1) {
                    SprPosSet(groups[i], 0, j * D_8011168C_2EFDBC_name_45[i].x + D_8011166C_2EFD9C_name_45[i].x,
                              j * D_8011168C_2EFDBC_name_45[i].y + D_8011166C_2EFD9C_name_45[i].y);
                    func_80082488_83088(groups[i], 0, j * 16);
                }
            }
            HuPrcVSleep();
        }
        for (i = 0; i < MAX_PLAYERS; i++) {
            if (groups[i] != -1) {
                SprKill(groups[i]);
            }
        }
        SprAnimKill(anim);
        return count;
    } else {
        group = SprCreate(1, 5);
        data = DataRead(0xA000B);
        playerAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, 0, playerAnim, 0);
        SprPrioSet(group, 0, 10);
        func_8008225C_82E5C(group, 0, 0);
        SprAttrSet(group, 0, 0x1000);
        SprPosSet(group, 0, D_8011166C_2EFD9C_name_45[playerNo].x, D_8011166C_2EFD9C_name_45[playerNo].y);
        func_80082488_83088(group, 0, 0);
        func_8007959C_7A19C(887);
        for (k = 0; k < 17; k++) {
            SprPosSet(group, 0, k * D_8011168C_2EFDBC_name_45[playerNo].x + D_8011166C_2EFD9C_name_45[playerNo].x,
                      k * D_8011168C_2EFDBC_name_45[playerNo].y + D_8011166C_2EFD9C_name_45[playerNo].y);
            func_80082488_83088(group, 0, k * 16);
            HuPrcVSleep();
        }
        func_80082488_83088(group, 0, 255);
        gPlayers[playerNo].stars--;
        func_80067170_67D70(playerNo, 5);
        func_8007959C_7A19C(228);
        for (k = 0; k < 30; k++) {
            SprPosSet(group, 0, D_8011168C_2EFDBC_name_45[playerNo].x * 16.0f + D_8011166C_2EFD9C_name_45[playerNo].x,
                      D_8011168C_2EFDBC_name_45[playerNo].y * 16.0f + D_8011166C_2EFD9C_name_45[playerNo].y +
                          2.0f * sinf((k * 90) * 0.017453292519943295));
            HuPrcVSleep();
        }
        for (k = 16; k >= 0; k--) {
            SprPosSet(group, 0, k * D_8011168C_2EFDBC_name_45[playerNo].x + D_8011166C_2EFD9C_name_45[playerNo].x,
                      k * D_8011168C_2EFDBC_name_45[playerNo].y + D_8011166C_2EFD9C_name_45[playerNo].y);
            func_80082488_83088(group, 0, k * 16);
            HuPrcVSleep();
        }
        SprKill(group);
        SprAnimKill(playerAnim);
        return 1;
    }
}

void func_80109834_2E7F64_name_45(void) {
    func_80055E60_56A60();
    omDelPrcObj(NULL);
}

s32 func_80109858_2E7F88_name_45(s32 playerIndex) {
    char name[16];
    s16 booGrp;
    s16 booAnim;
    s16 playerGrp;
    s16 playerAnim;
    void *data;
    s32 i;
    s32 state;
    s32 playerShown;
    s16 delay;
    s32 angle;
    s32 presses;
    UnkVibrateProcess *vib;

    booGrp = SprCreate(1, 5);
    data = DataRead(0xA000B);
    booAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(booGrp, 0, booAnim, 0);
    SprPrioSet(booGrp, 0, 10);
    func_8008225C_82E5C(booGrp, 0, 0);
    SprAttrSet(booGrp, 0, 0x1000);
    SprPosSet(booGrp, 0, D_8011166C_2EFD9C_name_45[playerIndex].x, D_8011166C_2EFD9C_name_45[playerIndex].y);
    func_80082488_83088(booGrp, 0, 0);

    playerGrp = SprCreate(1, 5);
    playerShown = 0;
    data = DataRead(D_801116AC_2EFDDC_name_45[gPlayers[playerIndex].character]);
    playerAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(playerGrp, 0, playerAnim, 0);
    SprPrioSet(playerGrp, 0, 10);
    func_8008225C_82E5C(playerGrp, 0, 1);
    if (playerIndex & 1) {
        SprAttrSet(playerGrp, 0, 0x1001);
    } else {
        SprAttrSet(playerGrp, 0, 0x1000);
    }
    SprPosSet(playerGrp, 0,
              D_8011166C_2EFD9C_name_45[playerIndex].x - (D_8011168C_2EFDBC_name_45[playerIndex].x * 16.0f) - 8.0f,
              D_8011166C_2EFD9C_name_45[playerIndex].y + (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f));
    func_80082488_83088(playerGrp, 0, 0);

    for (i = 0; i < 17; i++) {
        SprPosSet(booGrp, 0, (i * D_8011168C_2EFDBC_name_45[playerIndex].x) + D_8011166C_2EFD9C_name_45[playerIndex].x,
                  (i * D_8011168C_2EFDBC_name_45[playerIndex].y) + D_8011166C_2EFD9C_name_45[playerIndex].y);
        func_80082488_83088(booGrp, 0, i << 4);
        func_80082488_83088(playerGrp, 0, i << 4);
        HuPrcVSleep();
    }
    func_80082488_83088(booGrp, 0, 255);
    func_80082488_83088(playerGrp, 0, 255);

    name[0] = 24;
    name[1] = gPlayers[playerIndex].character;
    name[2] = 0;
    func_80055C88_56888(0x6BA, name, 0, 0, 0, 0);
    func_80067170_67D70(playerIndex, 2);
    func_80055E3C_56A3C(playerIndex);

    presses = 0;
    state = 0;
    func_8007959C_7A19C(0x376);
    vib = func_800672BC_67EBC(playerIndex, 3, 5);
    delay = func_8005A358_5AF58(10.0f) + 1;
    i = 0;
    angle = 0;

    for (; i < 150; i++, delay--) {
        if (delay == 0) {
            func_8007959C_7A19C(0xE4);
            delay = func_8005A358_5AF58(15.0f) + 30;
        }
        state -= !(state < 2);
        if (state == 0) {
            SprPosSet(booGrp, 0,
                      (D_8011168C_2EFDBC_name_45[playerIndex].x * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].x,
                      (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].y +
                          (sinf((i * 90) * 0.017453292519943295) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (D_8011168C_2EFDBC_name_45[playerIndex].x * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].x +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      D_8011166C_2EFD9C_name_45[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * 0.017453292519943295) * 2.0f),
                      (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            angle++;
        }

        if (gPlayers[playerIndex].flags & 1) {
            if (state == 0) {
                goto press;
            } else if (gPlayers[playerIndex].cpu_difficulty2 == 0) {
                if (state < 7) {
                    goto press;
                }
            } else if (gPlayers[playerIndex].cpu_difficulty2 == 1) {
                if (state < 8) {
                    goto press;
                }
            } else if (state < 10) {
                goto press;
            }
        } else if (D_800F6098_F6C98[gPlayers[playerIndex].port] & 0x8000) {
        press:
            presses++;
            state = 10;
            if (!playerShown) {
                func_800822A8_82EA8(playerGrp, 0, 1, 0);
                func_8008225C_82E5C(playerGrp, 0, 1);
                playerShown = 1;
                SprPosSet(playerGrp, 0, D_8011166C_2EFD9C_name_45[playerIndex].x - 8.0f,
                          (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            }
        }
        if ((state == 0) && (playerShown == 1)) {
            func_800822A8_82EA8(playerGrp, 0, 0, 0);
            func_8008225C_82E5C(playerGrp, 0, 1);
            playerShown = 0;
            SprPosSet(playerGrp, 0,
                      D_8011166C_2EFD9C_name_45[playerIndex].x - (D_8011168C_2EFDBC_name_45[playerIndex].x * 16.0f) - 8.0f,
                      (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].y);
        }
        HuPrcVSleep();
    }

    func_8006735C_67F5C(vib);
    omAddPrcObj(func_80109834_2E7F64_name_45, 0x1000, 0, 0);

    if (presses == 0) {
        for (i = 16; i >= 0; i -= 2) {
            SprPosSet(booGrp, 0, (i * D_8011168C_2EFDBC_name_45[playerIndex].x) + D_8011166C_2EFD9C_name_45[playerIndex].x,
                      (i * D_8011168C_2EFDBC_name_45[playerIndex].y) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            func_80082488_83088(booGrp, 0, i << 4);
            func_80082488_83088(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 16; i >= -16; i -= 2) {
            SprPosSet(booGrp, 0, (i * D_8011168C_2EFDBC_name_45[playerIndex].x) + D_8011166C_2EFD9C_name_45[playerIndex].x,
                      (i * D_8011168C_2EFDBC_name_45[playerIndex].y) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      ((i - 16) * D_8011168C_2EFDBC_name_45[playerIndex].x) + D_8011166C_2EFD9C_name_45[playerIndex].x - 8.0f,
                      (i * D_8011168C_2EFDBC_name_45[playerIndex].y) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            HuPrcVSleep();
        }
        func_800822A8_82EA8(playerGrp, 0, 0, 0);
        func_8008225C_82E5C(playerGrp, 0, 1);
        for (i = 16; i >= 0; i -= 2) {
            func_80082488_83088(booGrp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    SprKill(booGrp);
    SprAnimKill(booAnim);
    SprKill(playerGrp);
    SprAnimKill(playerAnim);

    for (i = 0; i < 6U; i++) {
        if ((GwSystem.current_turn >= D_801116C4_2EFDF4_name_45[i][0]) && (GwSystem.current_turn <= D_801116C4_2EFDF4_name_45[i][1])) {
            break;
        }
    }
    playerShown = D_801116C4_2EFDF4_name_45[i][2];
    for (i = 0; i < 14U; i++) {
        if ((presses >= D_801116D8_2EFE08_name_45[i][0]) && (presses <= D_801116D8_2EFE08_name_45[i][1])) {
            break;
        }
    }
    playerShown -= D_801116D8_2EFE08_name_45[i][2];
    if (playerShown >= gPlayers[playerIndex].coins) {
        playerShown = -1;
    }
    return playerShown;
}

void func_8010A594_2E8CC4_name_45(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = func_80043F7C_44B7C(D_801130CC_2F17FC_name_45);
    f32 angle;

    func_800B3170_B3D70(&obj->coords, &src->coords);
    func_800B3160_B3D60(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    func_80044258_44E58(obj);
    angle = func_8005A358_5AF58(360.0f);
    while (1) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        func_800B39F0_B45F0(D_800FC834_FD434[obj->omObj1->model[0]].mtx, angle);
    }
    func_8004430C_44F0C(obj);
    omDelPrcObj(NULL);
}

void func_8010A6E8_2E8E18_name_45(s32 arg0) {
    Process *process = omAddPrcObj(func_8010A594_2E8CC4_name_45, 0x1000, 0, 0);

    process->user_data = (void *)arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010A724_2E8E54_name_45);

void func_8010B124_2E9854_name_45(void) {
    func_80106700_2E4E30_name_45(0);
}

void func_8010B140_2E9870_name_45(void) {
    func_80106700_2E4E30_name_45(1);
}

omObjData *func_8010B15C_2E988C_name_45(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, func_8010B29C_2E99CC_name_45);
    work = omObj->data = func_80027154_27D54(sizeof(SparkleWork), 0x7918);
    work->alpha = 255.0f;
    work->scaleSpeed = scaleSpeed;
    work->speed = speed;
    func_800B3170_B3D70(&work->dir, dir);

    obj = MBModelFileCreate(0xA015C, 0, 1.0f, 0.0f, 0);
    func_800297E8_2A3E8(obj->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    obj->coords.x = pos->x;
    obj->coords.y = pos->y;
    obj->coords.z = pos->z;
    func_8002D124_2DD24(obj->omObj1->model[0]);
    func_8002D0A0_2DCA0(obj->omObj1->model[0], 255);
    work->obj = obj;
    work->life = life;
    return omObj;
}

void func_8010B29C_2E99CC_name_45(omObjData *arg0) {
    Object *obj;
    SparkleWork *work;
    f32 size;

    work = arg0->data;
    obj = work->obj;
    func_800B31C0_B3DC0(&obj->coords, &obj->coords, &work->dir);
    size = obj->scale.z + work->scaleSpeed;
    obj->scale.z = size;
    obj->scale.y = size;
    obj->scale.x = size;
    work->alpha = work->alpha - work->speed;
    if (work->alpha < 0.0f) {
        work->alpha = 0.0f;
        if (work->life != 0) {
            func_8004430C_44F0C(work->obj);
            omDelObj(arg0);
            return;
        }
        omSetStatBit(arg0, 8);
    }
    func_8002D0A0_2DCA0(obj->omObj1->model[0], work->alpha);
}

void func_8010B3B4_2E9AE4_name_45(void) {
    Vec pos;
    s16 link;
    s16 index;
    GW_PLAYER *player;
    Object *lamp;
    UnkVibrateProcess *vib;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = BoardPlayerGet(CUR_PLAYER);
    func_8010C054_2EA784_name_45();
    lamp = func_80043510_44110(0x71, NULL);
    func_800297E8_2A3E8(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    func_800B3170_B3D70(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    func_8007959C_7A19C(0x366);
    func_800114E8_120E8(D_800FA188_FAD88, 180);
    vib = func_800672BC_67EBC(CUR_PLAYER, 3, 5);

    angle = 180;
    i = 0;
    while (angle < 1080) {
        VecTbl8 sparkleDir = { {
            { 1.0f, 1.0f, 1.0f },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f },
        } };

        lamp->coords.y = (2.0f * func_800B83C0_B8FC0(angle)) + 30.0f;
        if (i & 1) {
            func_800B3160_B3D60(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            func_8010B15C_2E988C_name_45(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        angle += 20;
        HuPrcVSleep();
        i++;
    }

    func_8006735C_67F5C(vib);
    func_8008F624_90224(255, 255, 255);
    func_80054C78_55878(D_80110D34_2EF464_name_45[system->star_spawn_indices[system->unk_0A]], &link, &index);
    player->cur_chain_index = link;
    player->cur_space_index = index;
    player->next_chain_index = link;
    player->next_space_index = index + 1;
    func_800650BC_65CBC();
    func_80078FF8_79BF8();

    while (1) {
        VecTbl8 sparkleDir = { {
            { 1.0f, 1.0f, 1.0f },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f },
        } };

        lamp->coords.y = (2.0f * func_800B83C0_B8FC0(angle)) + 30.0f;
        if (i & 1) {
            func_800B3160_B3D60(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            func_8010B15C_2E988C_name_45(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        i++;
        HuPrcVSleep();
        angle += 20;
        if (angle == 1280) {
            func_800115B4_121B4(0);
        }
    }
}

void func_8010B750_2E9E80_name_45(void) {
    GW_SYSTEM *system = &GwSystem;

    D_800CCC16 = 1;
    func_800556F4_562F4(D_80110D34_2EF464_name_45[system->star_spawn_indices[system->unk_0A]], 1);
    D_800CCC16 = 0;
    if (func_800670B0_67CB0() >= 0) {
        HuPrcSleep(-1);
    }
}

void func_8010B7C0_2E9EF0_name_45(void) {
    s32 playerNo;
    s16 space;
    GW_PLAYER *player;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    func_8010C054_2EA784_name_45();
    func_80047A50_48650(playerNo);
    _SetFlag(4);
    func_80046F98_47B98(playerNo);
    func_80078FF8_79BF8();
    func_80064FF8_65BF8();
    HuPrcSleep(5);
    func_80067170_67D70(CUR_PLAYER, 3);
    HuPrcSleep(25);
    func_8005DD68_5E968(playerNo, 2, 0);
    func_80059120_59D20(gPlayers[playerNo].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    func_80047BB8_487B8(playerNo);
    func_8005DDEC_5E9EC(playerNo, -1, 0, 10, 2);
    HuPrcSleep(20);
    func_80053F7C_54B7C();
    func_8004CDE0_4D9E0();
    func_8004CE80_4DA80();
    func_8004D5B0_4E1B0();
    func_80053F54_54B54();
    _ClearFlag(4);
    func_80079848_7A448(func_80046F98_47B98(playerNo));
    func_80046EDC_47ADC(playerNo);
    func_80060210_60E10(25);
    while (func_800609D8_615D8()) {
        HuPrcVSleep();
    }
    func_80062824_63424(0);
    func_80060210_60E10(26);
    while (func_800609D8_615D8()) {
        HuPrcVSleep();
    }
    func_80047D78_48978(playerNo, -1);
    space = func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index);
    func_800558E8_564E8(space);
    func_800556F4_562F4(space, 1);
    if (func_800670B0_67CB0() >= 0) {
        HuPrcSleep(-1);
    }
    func_80045650_46250(playerNo);
}

void func_8010B9AC_2EA0DC_name_45(void) {
    Process *process = HuPrcCurrentGet();
    WarpBlockSwapWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    func_8006296C_6356C(GwSystem.current_player_index, &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            SprPosSet(work->spriteGroup, 0, work->startX + (deltaX * i), work->startY + (deltaY * i));
        }
        func_800629AC_635AC(GwSystem.current_player_index, spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        SprPosSet(work->spriteGroup, 0, work->endX, work->endY);
    }
    func_800629AC_635AC(GwSystem.current_player_index, work->endX + spriteX - work->startX, work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

Process *func_8010BBF8_2EA328_name_45(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(func_8010B9AC_2EA0DC_name_45, 0x4001, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;
    work->duration = duration;
    work->spriteGroup = spriteGroup;
    return process;
}

void func_8010BCA4_2EA3D4_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    Process *proc;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(D_801116AC_2EFDDC_name_45[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    func_8008225C_82E5C(group, 0, 1);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, 0x1001);
    } else {
        SprAttrSet(group, 0, 0x1000);
    }
    SprPosSet(group, 0, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y);
    func_80082488_83088(group, 0, 0);
    for (i = 0; i < 17; i++) {
        func_80082488_83088(group, 0, i * 16);
        HuPrcVSleep();
    }
    func_80082488_83088(group, 0, 255);
    func_800822A8_82EA8(group, 0, 1, 0);
    func_8008225C_82E5C(group, 0, 1);
    HuPrcSleep(20);
    func_8007959C_7A19C(885);
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(group, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, 30));
    HuPrcChildWatch();
    HuPrcSleep(10);
    func_800822A8_82EA8(group, 0, 0, 0);
    func_8008225C_82E5C(group, 0, 1);
    for (i = 1; i < 10; i++) {
        func_800629F0_635F0(system->current_player_index, 255 - i * 25);
        func_800628C0_634C0(system->current_player_index, 0.0f, 2.0f);
        HuPrcVSleep();
    }
    func_800629F0_635F0(system->current_player_index, 0);
    func_8005DD68_5E968(CUR_PLAYER, 5, 0);
    func_80079718_7A318(259, gPlayers[system->current_player_index].character);
    HuPrcSleep(50);
    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    SprKill(group);
    SprAnimKill(anim);
}

void func_8010C054_2EA784_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    s32 alpha;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(D_801116AC_2EFDDC_name_45[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    func_8008225C_82E5C(group, 0, 1);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, 0x1001);
    } else {
        SprAttrSet(group, 0, 0x1000);
    }
    SprPosSet(group, 0, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y);
    func_80082488_83088(group, 0, 0);
    for (i = 0; i < 17; i++) {
        func_80082488_83088(group, 0, i * 16);
        HuPrcVSleep();
    }
    func_80082488_83088(group, 0, 255);
    func_800822A8_82EA8(group, 0, 1, 0);
    func_8008225C_82E5C(group, 0, 1);
    HuPrcSleep(20);
    func_8007959C_7A19C(885);
    func_8010BBF8_2EA328_name_45(group, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, D_80111874_2EFFA4_name_45[system->current_player_index].x, D_80111874_2EFFA4_name_45[system->current_player_index].y, 30);
    HuPrcSleep(20);
    for (i = 1; i < 10; i++) {
        alpha = 255 - i * 25;
        func_800629F0_635F0(system->current_player_index, alpha);
        func_80082488_83088(group, 0, alpha);
        HuPrcVSleep();
    }
    func_800629F0_635F0(system->current_player_index, 0);
    func_80082488_83088(group, 0, 0);
    HuPrcSleep(2);
    SprKill(group);
    SprAnimKill(anim);
}

void func_8010C3A0_2EAAD0_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;

    group = SprCreate(1, 5);
    data = DataRead(D_801116AC_2EFDDC_name_45[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    func_8008225C_82E5C(group, 0, 1);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, 0x1001);
    } else {
        SprAttrSet(group, 0, 0x1000);
    }
    SprPosSet(group, 0, D_80111894_2EFFC4_name_45[system->current_player_index].x, D_80111894_2EFFC4_name_45[system->current_player_index].y);
    func_80082488_83088(group, 0, 0);
    for (i = 0; i < 17; i++) {
        func_80082488_83088(group, 0, i * 16);
        HuPrcVSleep();
    }
    func_80082488_83088(group, 0, 255);
    func_800822A8_82EA8(group, 0, 1, 0);
    func_8008225C_82E5C(group, 0, 1);
    HuPrcSleep(20);
    func_8007959C_7A19C(885);
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(group, D_80111894_2EFFC4_name_45[system->current_player_index].x, D_80111894_2EFFC4_name_45[system->current_player_index].y, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, 30));
    HuPrcChildWatch();
    for (i = 1; i < 10; i++) {
        func_80082488_83088(group, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    func_80082488_83088(group, 0, 0);
    SprKill(group);
    SprAnimKill(anim);
}

void func_8010C6CC_2EADFC_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 j;

    group = SprCreate(1, 5);
    data = DataRead(D_801116AC_2EFDDC_name_45[gPlayers[system->current_player_index].character]);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 10);
    func_8008225C_82E5C(group, 0, 1);
    if (system->current_player_index & 1) {
        SprAttrSet(group, 0, 0x1001);
    } else {
        SprAttrSet(group, 0, 0x1000);
    }
    SprPosSet(group, 0, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y);
    func_80082488_83088(group, 0, 0);
    for (i = 0; i < 17; i++) {
        func_80082488_83088(group, 0, i * 16);
        HuPrcVSleep();
    }
    func_80082488_83088(group, 0, 255);
    func_800822A8_82EA8(group, 0, 1, 0);
    func_8008225C_82E5C(group, 0, 1);
    HuPrcSleep(20);
    func_8007959C_7A19C(885);
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(group, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, 30));
    HuPrcChildWatch();
    HuPrcSleep(10);
    func_800822A8_82EA8(group, 0, 0, 0);
    func_8008225C_82E5C(group, 0, 1);
    for (i = 1; i < 10; i++) {
        func_80082488_83088(group, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    func_80082488_83088(group, 0, 0);
    if (gPlayers[system->current_player_index].item == 7) {
        func_8007959C_7A19C(873);
    }
    for (i = 0; i < 1081; i += 30) {
        func_80062A28_63628(system->current_player_index, func_800B83C0_B8FC0(i) * 30.0f);
        HuPrcVSleep();
    }
    for (j = 1; j < 10; j++) {
        func_800629F0_635F0(system->current_player_index, 255 - j * 25);
        func_80062A28_63628(system->current_player_index, func_800B83C0_B8FC0(i) * 30.0f);
        i += 30;
        HuPrcVSleep();
    }
    func_800629F0_635F0(system->current_player_index, 0);
    SprKill(group);
    SprAnimKill(anim);
}

void func_8010CB30_2EB260_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s8 players[MAX_PLAYERS];
    char taker[16];
    char loser[16];
    Object *obj;
    s32 count;
    s32 i;


    count = 0;
    func_8010C054_2EA784_name_45();
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(-1, D_80111874_2EFFA4_name_45[system->current_player_index].x, D_80111874_2EFFA4_name_45[system->current_player_index].y, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, 1));
    HuPrcChildWatch();
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i != system->current_player_index && gPlayers[i].item != -1) {
            players[count] = i;
            count++;
        }
    }
    obj = func_80043510_44110(110, NULL);
    func_800297E8_2A3E8(obj->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    func_800B3170_B3D70(&obj->coords, &BoardPlayerGet(CUR_PLAYER)->player_obj->coords);
    func_80029E80_2AA80(obj->omObj1->model[0], 2, 1);
    obj->velocity.x = 100.0f;
    do {
        obj->velocity.x -= 1.0f;
        HuPrcVSleep();
    } while (obj->velocity.x > 30.0f);
    if (count != 0) {
        func_8007959C_7A19C(875);
        for (i = 0; i < 1081; i += 30) {
            func_800B3160_B3D60(&obj->scale, func_800B83C0_B8FC0(i) / 2.0f + 1.0f, func_800B83C0_B8FC0(i) / 2.0f + 1.0f, func_800B83C0_B8FC0(i) / 2.0f + 1.0f);
            HuPrcVSleep();
        }
    }
    func_80029E80_2AA80(obj->omObj1->model[0], 1, 0);
    HuPrcSleep(20);
    if (count == 0) {
        func_8005DD68_5E968(CUR_PLAYER, 3, 0);
        HuPrcSleep(20);
        func_80055E90_56A90(0x1E3);
        func_8005DD68_5E968(CUR_PLAYER, -1, 2);
        func_8004430C_44F0C(obj);
        gPlayers[system->current_player_index].item = -1;
        return;
    }
    count = players[func_8005A358_5AF58(count)];
    gPlayers[system->current_player_index].item = gPlayers[count].item;
    gPlayers[count].item = -1;
    func_80067170_67D70(count, 3);
    func_800629F0_635F0(count, 0);
    func_80062588_63188(system->current_player_index);
    func_800629F0_635F0(system->current_player_index, 256);
    func_8007959C_7A19C(25);
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(-1, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, D_80111894_2EFFC4_name_45[system->current_player_index].x, D_80111894_2EFFC4_name_45[system->current_player_index].y, 5));
    HuPrcChildWatch();
    func_80079718_7A318(245, gPlayers[system->current_player_index].character);
    func_8005DD68_5E968(CUR_PLAYER, 5, 0);
    HuPrcSleep(50);
    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    func_8004430C_44F0C(obj);
    taker[0] = 24;
    taker[1] = gPlayers[count].character;
    taker[2] = 0;
    loser[0] = 24;
    loser[1] = gPlayers[system->current_player_index].character;
    loser[2] = 0;
    func_80056368_56F68(-1, 0x1E2, (s32)taker, (s32)loser, 0, 0, 0);
    func_80056144_56D44();
    func_80056168_56D68();
    func_8010C3A0_2EAAD0_name_45();
}

void func_8010D0A8_2EB7D8_name_45(void) {
    GW_PLAYER *player;
    Object *smoke;
    f32 scale;
    f32 angle;

    player = BoardPlayerGet(CUR_PLAYER);
    func_8005070C_5130C();
    func_800442DC_44EDC(D_800CC1F0_CCDF0);
    D_800CC1F0_CCDF0->omObj1->scale.x = 0.0f;
    D_800CC1F0_CCDF0->omObj1->scale.y = 0.0f;
    D_800CC1F0_CCDF0->omObj1->scale.z = 0.0f;
    func_80067170_67D70(CUR_PLAYER, 3);
    func_8007959C_7A19C(0x36C);

    smoke = func_80043510_44110(0x6F, NULL);
    func_800B3170_B3D70(&smoke->coords, &player->player_obj->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 0.5) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_800442DC_44EDC(player->player_obj);
    func_80044258_44E58(D_800CC1F0_CCDF0);

    for (; scale >= 1.0f; scale -= 0.5) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
    HuPrcSleep(20);
    func_800508E4_514E4(5, 2);
    HuPrcSleep(40);
    func_800508E4_514E4(-1, 2);
    func_80055E90_56A90(0x1E6);
}

void func_8010D318_2EBA48_name_45(void) {
    Vec forward;
    GW_PLAYER *player;
    Object *smoke;
    f32 scale;
    f32 angle;

    player = BoardPlayerGet(CUR_PLAYER);
    func_800508E4_514E4(-1, 2);
    func_8005670C_5730C(&forward);
    func_80056B78_57778(&player->player_obj->rot, &forward, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    func_8007959C_7A19C(0x36C);

    smoke = func_80043510_44110(0x6F, NULL);
    func_800B3170_B3D70(&smoke->coords, &player->player_obj->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 0.5) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_80044258_44E58(player->player_obj);
    func_80050860_51460();

    for (; scale >= 1.0f; scale -= 0.5) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
}

void func_8010D54C_2EBC7C_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    gPlayers[system->current_player_index].item = 3;
    func_80060210_60E10(25);
    while (func_800609D8_615D8()) {
        HuPrcVSleep();
    }
    func_80062824_63424(1);
    func_800629F0_635F0(system->current_player_index, 0);
    func_80060210_60E10(26);
    while (func_800609D8_615D8()) {
        HuPrcVSleep();
    }
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(-1, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, 1));
    HuPrcChildWatch();
    func_8007959C_7A19C(25);
    for (i = 1; i < 10; i++) {
        func_800629F0_635F0(system->current_player_index, i * 25);
        HuPrcVSleep();
    }
    func_800629F0_635F0(system->current_player_index, 256);
    func_8005DD68_5E968(CUR_PLAYER, 3, 0);
    HuPrcSleep(30);
    func_80055E90_56A90(D_801118B4_2EFFE4_name_45[system->current_board_index]);
    func_8007959C_7A19C(885);
    HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(-1, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, 30));
    HuPrcChildWatch();
    HuPrcSleep(10);
    func_80060210_60E10(25);
    while (func_800609D8_615D8()) {
        HuPrcVSleep();
    }
    func_80062824_63424(0);
    func_80060210_60E10(26);
    while (func_800609D8_615D8()) {
        HuPrcVSleep();
    }
}

void func_8010D860_2EBF90_name_45(void) {
    GW_SYSTEM *system;
    Vec rot;
    SpaceData *space;
    GW_PLAYER *player;
    Object *obj;
    f32 scale;
    f32 angle;
    s32 savedPlayer;
    s32 i;
    s32 j;

    player = BoardPlayerGet(CUR_PLAYER);
    system = &GwSystem;
    HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.3f));
    HuPrcChildWatch();
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].item == 3) {
            func_80060210_60E10(25);
            while (func_800609D8_615D8()) {
                HuPrcVSleep();
            }
            func_80062824_63424(1);
            func_800629F0_635F0(i, 256);
            func_80060210_60E10(26);
            while (func_800609D8_615D8()) {
                HuPrcVSleep();
            }
            HuPrcSleep(20);
            func_800636F8_642F8(3);
            savedPlayer = system->current_player_index;
            system->current_player_index = i;
            func_8007959C_7A19C(885);
            HuPrcChildLink(HuPrcCurrentGet(), func_8010BBF8_2EA328_name_45(-1, D_80111834_2EFF64_name_45[system->current_player_index].x, D_80111834_2EFF64_name_45[system->current_player_index].y, D_80111854_2EFF84_name_45[system->current_player_index].x, D_80111854_2EFF84_name_45[system->current_player_index].y, 30));
            HuPrcChildWatch();
            HuPrcSleep(20);
            for (j = 1; j < 10; j++) {
                func_800629F0_635F0(i, 255 - j * 25);
                func_800628C0_634C0(i, 0.0f, 2.0f);
                HuPrcVSleep();
            }
            func_800629F0_635F0(i, 0);
            gPlayers[i].item = -1;
            system->current_player_index = savedPlayer;
            func_800636F8_642F8(1);
            break;
        }
    }
    if (D_800F8CE4_F98E4.unk_2E != 0) {
        func_801078E0_2E6010_name_45();
        HuPrcSleep(30);
    }
    func_80067170_67D70(0, 4);
    func_80067170_67D70(1, 4);
    func_80067170_67D70(2, 4);
    func_80067170_67D70(3, 4);
    func_8007959C_7A19C(876);
    obj = func_80043510_44110(111, NULL);
    func_800B3170_B3D70(&obj->coords, &D_800F64C8_F70C8->coords);
    obj->coords.z += 20.0f;
    obj->coords.y += 30.0f;
    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        func_800B3B80_B4780((void *)D_800FC834_FD434[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    func_800509FC_515FC();
    func_800442DC_44EDC(D_800F64C8_F70C8);
    for (; scale >= 1.0f; scale -= 1.0) {
        func_800B3160_B3D60(&obj->scale, scale, scale, scale);
        func_800B3B80_B4780((void *)D_800FC834_FD434[obj->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }
    func_8004430C_44F0C(obj);
    func_80054C78_55878(D_80110D34_2EF464_name_45[system->unk_1C], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    space = GetSpaceData(D_80110D34_2EF464_name_45[system->unk_1C]);
    func_80056658_57258(&player->player_obj->coords, &space->coords, &rot);
    func_80056B78_57778(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    func_800508E4_514E4(0, 2);
    func_80056D80_57980(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 10);
    HuPrcSleep(10);
    func_800508E4_514E4(CUR_PLAYER, 2);
    if (func_8006286C_6346C(0)) {
        func_80060210_60E10(25);
        while (func_800609D8_615D8()) {
            HuPrcVSleep();
        }
        func_80062824_63424(0);
        func_80060210_60E10(26);
        while (func_800609D8_615D8()) {
            HuPrcVSleep();
        }
    }
    func_8005670C_5730C(&rot);
    func_80056B78_57778(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    func_800508E4_514E4(5, 2);
    HuPrcSleep(30);
    func_8007959C_7A19C(291);
    func_8005600C_56C0C(D_801118CC_2EFFFC_name_45[system->current_board_index], D_801118B4_2EFFE4_name_45[system->current_board_index] + 1);
    func_800508E4_514E4(CUR_PLAYER, 2);
    HuPrcVSleep();
    func_800495D8_4A1D8(system->current_player_index, 3);
}

void func_8010DED4_2EC604_name_45(void) {
    Object *smoke;
    f32 scale;
    f32 angle;

    func_800794A8_7A0A8(60);
    func_8007959C_7A19C(0x36C);
    smoke = func_80043510_44110(0x6F, NULL);
    func_800B3170_B3D70(&smoke->coords, &D_800CC1F0_CCDF0->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += 1.0) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_800636F8_642F8(3);
    func_80050860_51460();

    for (; scale >= 1.0f; scale -= 1.0) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
    PlayMusic(func_800632FC_63EFC());
    func_80055E90_56A90(D_801118B4_2EFFE4_name_45[GwSystem.current_board_index] + 8);
    D_800F8CE4_F98E4.unk_32 = 0;
}

void func_8010E108_2EC838_name_45(void) {
    GW_SYSTEM *system;
    s8 players[MAX_PLAYERS];
    Vec rot;
    char names[4][4];
    GW_PLAYER *player;
    s32 playerNo;
    s32 count;
    s32 i;
    s32 total;
    s32 max;
    s32 richest;
    s32 hadItem;

    playerNo = GwSystem.current_player_index;
    player = BoardPlayerGet(CUR_PLAYER);
    system = &GwSystem;
    count = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (func_80054BB0_557B0(gPlayers[playerNo].cur_chain_index, gPlayers[playerNo].cur_space_index) == func_80054BB0_557B0(gPlayers[i].cur_chain_index, gPlayers[i].cur_space_index)) {
            players[count] = i;
            count++;
            func_80067170_67D70(i, 4);
        }
    }
    if (count == 0) {
        return;
    }
    hadItem = func_80046D2C_4792C(playerNo);
    func_800508E4_514E4(CUR_PLAYER, 2);
    func_8005670C_5730C(&rot);
    func_80056B78_57778(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    func_8007959C_7A19C(291);
    total = 0;
    for (i = 0; i < count; i++) {
        total += gPlayers[players[i]].coins;
    }
    if (total == 0) {
        if (count == 1) {
            names[0][0] = 24;
            names[0][1] = gPlayers[players[0]].character;
            names[0][2] = 0;
            func_80056368_56F68(D_801118CC_2EFFFC_name_45[system->current_board_index], D_801118B4_2EFFE4_name_45[system->current_board_index] + 6, (s32)names[0], 0, 0, 0, 0);
            func_80056458_57058();
            func_80056144_56D44();
            func_80056168_56D68();
        } else {
            func_8005600C_56C0C(D_801118CC_2EFFFC_name_45[system->current_board_index], D_801118B4_2EFFE4_name_45[system->current_board_index] + 7);
        }
    } else {
        names[0][0] = names[1][0] = names[2][0] = names[3][0] = 0;
        for (i = 0; i < count; i++) {
            names[i][0] = 24;
            names[i][1] = gPlayers[players[i]].character;
            names[i][2] = 0;
        }
        func_80056368_56F68(D_801118CC_2EFFFC_name_45[system->current_board_index], D_801118B4_2EFFE4_name_45[system->current_board_index] + 1 + count, (s32)names[0], (s32)names[1], (s32)names[2], (s32)names[3], 0);
        func_80056458_57058();
        if (system->current_board_index == 4) {
            func_80056458_57058();
        }
        func_80056144_56D44();
        func_80056168_56D68();
        richest = -1;
        max = 0;
        for (i = 0; i < count; i++) {
            if (max < gPlayers[players[i]].coins) {
                richest = players[i];
                max = gPlayers[players[i]].coins;
            }
        }
        for (i = 0; i < count; i++) {
            if (gPlayers[players[i]].coins >= 5) {
                func_800797DC_7A3DC(252, players[i]);
            }
            func_80067170_67D70(players[i], 3);
            func_8004CA14_4D614(players[i], -gPlayers[players[i]].coins);
            if (richest == players[i]) {
                func_8006135C_61F5C(richest, -gPlayers[richest].coins, 1);
            } else {
                func_8006135C_61F5C(players[i], -gPlayers[players[i]].coins, 0);
            }
        }
        func_800508E4_514E4(5, 2);
        HuPrcSleep(30);
    }
    if (hadItem != 0) {
        func_8004655C_4715C(GwSystem.current_player_index);
    }
    func_800508E4_514E4(0, 2);
}

void func_8010E618_2ECD48_name_45(void) {
    s16 group;
    s16 anim;
    void *data;
    s32 i;
    s32 result;

    result = func_8005A358_5AF58(6.0f);
    if (result >= 5) {
        result = -1;
    }
    if (result != -1) {
        group = SprCreate(1, 5);
        data = DataRead(D_800CCBDC_CD7DC[D_800CAFD8[result]]);
        anim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, 0, anim, 0);
        SprPrioSet(group, 0, 10);
        func_8008225C_82E5C(group, 0, 0);
        SprAttrSet(group, 0, 0x1000);
        SprPosSet(group, 0, 160, 90);
        func_80082488_83088(group, 0, 0);
        for (i = 0; i < 10; i++) {
            func_80082488_83088(group, 0, i * 25);
            HuPrcVSleep();
        }
        func_80082488_83088(group, 0, 256);
        func_8005DD68_5E968(CUR_PLAYER, 5, 0);
        HuPrcSleep(50);
        func_8005DD68_5E968(CUR_PLAYER, -1, 2);
        HuPrcSleep(10);
        SprAnimKill(anim);
        SprKill(group);
        gPlayers[GwSystem.current_player_index].item = D_800CAFD8[result];
    } else {
        func_8005DD68_5E968(CUR_PLAYER, 3, 0);
        HuPrcSleep(50);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010E828_2ECF58_name_45);

void func_8010E9D0_2ED100_name_45(void) {
    Object *obj = HuPrcCurrentGet()->user_data;
    f32 distance;

    while (TRUE) {
        distance = func_800B34B0_B40B0(&D_801130D0_2F1800_name_45, &obj->coords);
        func_800B3160_B3D60(&obj->scale, 6.0f, 6.0f, distance / 6.0f);
        HuPrcVSleep();
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010EA40_2ED170_name_45);

s32 func_8010F680_2EDDB0_name_45(s32 arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = { { 1, 2, 4, 8 } };
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                if (arg0 == 0) {
                    steps = func_80044800_45400(D_80111964_2F0094_name_45) + 1;
                } else {
                    steps = func_80044800_45400(D_801119A0_2F00D0_name_45) + 1;
                }
                keys[gPlayers[i].port] = 0x400;
            } else {
                func_8008D59C_8E19C(D_800F9052_F9C52, masks.mask[gPlayers[i].port]);
                keys[gPlayers[i].port] = -1;
            }
        } else {
            keys[gPlayers[i].port] = 0;
        }
    }

    if (steps != 0) {
        func_80089284_89E84(D_800F9052_F9C52, 2, 2);
        for (j = 0; steps != 0; j++) {
            if (--steps == 0) {
                keys[gPlayers[GwSystem.current_player_index].port] = -0x8000;
            }
            if (j == 0) {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], func_80057718_58318());
            } else {
                func_8008CFD0_8DBD0(keys[0], keys[1], keys[2], keys[3], 0x10);
            }
        }
    } else {
        func_8008D07C_8DC7C(keys[0], keys[1], keys[2], keys[3]);
    }

    return func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010F8E0_2EE010_name_45);

void func_8010FBD8_2EE308_name_45(void) {
    Vec rot;
    s32 index;
    s16 *path;
    Object *obj;
    SpaceData *space;
    s32 step;

    index = (s32)HuPrcCurrentGet()->user_data;
    path = &D_80111A90_2F01C0_name_45[index].path[D_80111A9C_2F01CC_name_45[index]];
    obj = D_801130B8_2F17E8_name_45[index];
    step = 0;
    space = GetSpaceData(*path);
    HuPrcSleep(10);
    do {
        step++;
        if (step > D_80111AA4_2F01D4_name_45[index * 2] && step <= D_80111AA4_2F01D4_name_45[index * 2 + 1]) {
            HuPrcChildLink(HuPrcCurrentGet(), func_80057150_57D50(&obj->coords, &space->coords, &obj->coords, step / 13.0f + 3.0f));
        } else {
            HuPrcChildLink(HuPrcCurrentGet(), func_80056FD4_57BD4(&obj->coords, &space->coords, &obj->coords, 3.0f));
        }
        HuPrcChildWatch();
        if (*path != -1) {
            path++;
            if (*path != -1) {
                space = GetSpaceData(*path);
                if (*path != -1) {
                    func_80056658_57258(&obj->coords, &space->coords, &rot);
                    func_80056B78_57778(&obj->rot, &rot, &obj->rot, 5);
                }
            }
        }
    } while (*path != -1);
    omDelPrcObj(NULL);
}

void func_8010FDCC_2EE4FC_name_45(void *arg0) {
    omAddPrcObj(func_8010FBD8_2EE308_name_45, 0xF000, 0, 0)->user_data = arg0;
}

void func_8010FE08_2EE538_name_45(void) {
    Vec pos;
    EscapeWork *work;
    UnkVibrateProcess *vibrate;
    GW_PLAYER *player;
    Object *obj;
    Object *target;
    Process *process;
    s16 *path;
    s32 start;
    s32 pathNo;
    SpaceData *space;
    f32 speed;

    work = HuPrcCurrentGet()->user_data;
    target = D_801130DC_2F180C_name_45;
    speed = 2.5f;
    player = BoardPlayerGet(work->playerNo);
    obj = player->player_obj;
    start = work->start;
    pathNo = work->path;
    path = D_80111A8C_2F01BC_name_45[pathNo];
    path += start + 1;
    if (pathNo & 1) {
        speed = 3.0f;
    }
    process = HuPrcCurrentGet();
    while (!(func_800B34B0_B40B0(&GetSpaceData(func_80054BB0_557B0(player->cur_chain_index, player->cur_space_index))->coords, &target->coords) < 31.0f)) {
        func_80056658_57258(&obj->coords, &target->coords, &obj->rot);
        HuPrcVSleep();
    }
    vibrate = func_800672BC_67EBC(work->playerNo, 0, 5);
    func_800797DC_7A3DC(0x111, work->playerNo);
    func_80044494_45094(obj, 1, 2);
    while (path[1] != -1) {
        space = GetSpaceData(*path);
        path++;
        func_800B3170_B3D70(&pos, &space->coords);
        pos.x += D_80111AB4_2F01E4_name_45[work->order].x;
        pos.z += D_80111AB4_2F01E4_name_45[work->order].z;
        func_80056658_57258(&obj->coords, &pos, &obj->rot);
        HuPrcChildLink(process, func_80057150_57D50(&obj->coords, &pos, &obj->coords, speed));
        HuPrcChildWatch();
    }
    func_800B3170_B3D70(&pos, &GetSpaceData(D_80111AAC_2F01DC_name_45[pathNo])->coords);
    pos.x += D_80111AB4_2F01E4_name_45[work->order].x;
    pos.z += D_80111AB4_2F01E4_name_45[work->order].z;
    func_80056658_57258(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(process, func_80056FD4_57BD4(&obj->coords, &pos, &obj->coords, speed));
    HuPrcChildWatch();
    func_8006735C_67F5C(vibrate);
    func_80044494_45094(obj, -1, 2);
    func_80054C78_55878(D_80111AAC_2F01DC_name_45[pathNo], &player->cur_chain_index, &player->cur_space_index);
    player->next_chain_index = player->cur_chain_index;
    player->next_space_index = player->cur_space_index + 1;
    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8011012C_2EE85C_name_45);

void func_80110658_2EED88_name_45(void) {
    func_8011012C_2EE85C_name_45(0);
}

void func_80110674_2EEDA4_name_45(void) {
    func_8011012C_2EE85C_name_45(1);
}

void func_80110690_2EEDC0_name_45(void) {
    func_80020070_20C70(2);
    CameraScissorSet(1, &D_80111BFC_2F032C_name_45);
    func_801059C4_2E40F4_name_45();
    func_80066C34_67834(2);
    omAddPrcObj(func_80102FFC_2E172C_name_45, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_801106E4_2EEE14_name_45);

s32 func_80110908_2EF038_name_45(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    s32 slot;
    s32 i;
    s32 item;
    s32 otherSlot;

    player = BoardPlayerGet(CUR_PLAYER);
    slot = -1;
    for (i = 0; i < D_80112EAC_2F15DC_name_45[player->character]; i++) {
        item = D_80112E34_2F1564_name_45[player->character][i];
        slot = func_80108754_2E6E84_name_45(item);
        if (slot != -1 && D_800CC000[item] + 20 <= gPlayers[system->current_player_index].coins) {
            if (func_8005694C_5754C(D_80112E94_2F15C4_name_45[player->character][i]) != 0) {
                break;
            }
        }
    }
    if (i == D_80112EAC_2F15DC_name_45[player->character]) {
        slot = -1;
    }
    if (slot != -1) {
        if (func_80108754_2E6E84_name_45(9) == slot) {
            return slot + 1;
        }
        if (func_80108754_2E6E84_name_45(7) == slot && D_800CC000[7] + 50 <= gPlayers[system->current_player_index].coins) {
            return slot + 1;
        }
    }
    if (func_80044800_45400(D_80112D40_2F1470_name_45) == 0 && gPlayers[system->current_player_index].coins >= D_800CC000[1]) {
        otherSlot = func_80108754_2E6E84_name_45(1);
        if (otherSlot != -1) {
            return otherSlot + 1;
        }
    }
    if (slot != -1) {
        return slot + 1;
    }
    i = func_80044800_45400(D_80112D58_2F1488_name_45);
    if (i == 0) {
        for (; i < D_80112EAC_2F15DC_name_45[player->character]; i++) {
            item = D_80112E34_2F1564_name_45[player->character][i];
            slot = func_80108754_2E6E84_name_45(item);
            if (slot != -1 && D_800CC000[item] <= gPlayers[system->current_player_index].coins) {
                if (func_8005694C_5754C(D_80112E94_2F15C4_name_45[player->character][i]) != 0) {
                    return slot + 1;
                }
            }
        }
    }
    if (system->current_board_index == 4) {
        D_80112DE8_2F1518_name_45 = 1;
        return func_801087C0_2E6EF0_name_45() + 2;
    }
    slot = func_80108754_2E6E84_name_45(0);
    if (slot != -1) {
        return slot + 1;
    }
    return 1;
}

s32 func_80110C84_2EF3B4_name_45(void) {
    if (D_80112DE8_2F1518_name_45 != 0) {
        D_80112DE8_2F1518_name_45 = 0;
        return 2;
    }
    return func_80044800_45400(D_80112DC4_2F14F4_name_45) + 1;
}
