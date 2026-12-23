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
extern u8 D_801134A0_2A8770_name_3E[];
extern DecisionTreeNonLeafNode D_80112DC4_2F14F4_name_45[];
extern PadMaskTbl D_80112EC0_2F15F0_name_45;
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
extern VecTbl8 D_80112F28_2F1658_name_45;
/* 0.5 / 1.0 step constants, still in the overlay's rodata */
extern const f64 D_80112F88_2F16B8_name_45;
extern const f64 D_80112F90_2F16C0_name_45;
extern const f64 D_80112F98_2F16C8_name_45;
extern const f64 D_80112FA0_2F16D0_name_45;
extern const f64 D_80112EE8_2F1618_name_45;
extern const f64 D_80112EF0_2F1620_name_45;
extern const f64 D_80112FB8_2F16E8_name_45;
extern const f64 D_80112FC0_2F16F0_name_45;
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
extern const f64 D_80112F10_2F1640_name_45;
extern const f64 D_80112F18_2F1648_name_45;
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
extern const f64 D_80112F20_2F1650_name_45;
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
void func_801106E4_2EEE14_name_45(void);
f32 sinf(f32 x);
void func_80109834_2E7F64_name_45(void);
void func_80106700_2E4E30_name_45(s32);
void func_8011012C_2EE85C_name_45(s32);
void func_80102FFC_2E172C_name_45(void);
void func_80103548_2E1C78_name_45(void);
void func_80105FF4_2E4724_name_45(s16 arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102800_2E0F30_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102830_2E0F60_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010285C_2E0F8C_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102A44_2E1174_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102C3C_2E136C_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102D28_2E1458_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80102FFC_2E172C_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80103548_2E1C78_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80103B70_2E22A0_name_45);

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
    PadMaskTbl masks = D_80112EC0_2F15F0_name_45;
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

void func_80103FB0_2E26E0_name_45(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112EC0_2F15F0_name_45;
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

    func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_801041D4_2E2904_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80104380_2E2AB0_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_801045C0_2E2CF0_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80104778_2E2EA8_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80104F7C_2E36AC_name_45);

s32 func_8010537C_2E3AAC_name_45(u8 *arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112EC0_2F15F0_name_45;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80105630_2E3D60_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80105EC4_2E45F4_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80106700_2E4E30_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80106A74_2E51A4_name_45);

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

void func_80106C70_2E53A0_name_45(s32 arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112EC0_2F15F0_name_45;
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

    func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80106EC8_2E55F8_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_801072D8_2E5A08_name_45);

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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112EE8_2F1618_name_45) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_80105FAC_2E46DC_name_45();
    D_800F8CE4_F98E4.unk_2E = 0;
    func_800542B8_54EB8(0);
    func_80105EC4_2E45F4_name_45();

    for (; scale >= 1.0f; scale -= D_80112EF0_2F1620_name_45) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80107AE0_2E6210_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80108320_2E6A50_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_801087C0_2E6EF0_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010880C_2E6F3C_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80108F58_2E7688_name_45);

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
                          (sinf((i * 90) * D_80112F10_2F1640_name_45) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (D_8011168C_2EFDBC_name_45[playerIndex].x * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].x +
                          (sinf((angle * 90) * D_80112F18_2F1648_name_45) * 2.0f),
                      (D_8011168C_2EFDBC_name_45[playerIndex].y * 16.0f) + D_8011166C_2EFD9C_name_45[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      D_8011166C_2EFD9C_name_45[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * D_80112F18_2F1648_name_45) * 2.0f),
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
        obj->velocity.x += D_80112F20_2F1650_name_45;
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
        VecTbl8 sparkleDir = D_80112F28_2F1658_name_45;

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
        VecTbl8 sparkleDir = D_80112F28_2F1658_name_45;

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010B7C0_2E9EF0_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010BCA4_2EA3D4_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010C054_2EA784_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010C3A0_2EAAD0_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010C6CC_2EADFC_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010CB30_2EB260_name_45);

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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112F88_2F16B8_name_45) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_800442DC_44EDC(player->player_obj);
    func_80044258_44E58(D_800CC1F0_CCDF0);

    for (; scale >= 1.0f; scale -= D_80112F90_2F16C0_name_45) {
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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112F98_2F16C8_name_45) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_80044258_44E58(player->player_obj);
    func_80050860_51460();

    for (; scale >= 1.0f; scale -= D_80112FA0_2F16D0_name_45) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010D54C_2EBC7C_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010D860_2EBF90_name_45);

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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112FB8_2F16E8_name_45) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_800636F8_642F8(3);
    func_80050860_51460();

    for (; scale >= 1.0f; scale -= D_80112FC0_2F16F0_name_45) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010E108_2EC838_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010E618_2ECD48_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010E828_2ECF58_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010E9D0_2ED100_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010EA40_2ED170_name_45);

void func_8010F680_2EDDB0_name_45(s32 arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112EC0_2F15F0_name_45;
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

    func_8008BB48_8C748(D_800F9052_F9C52, 0, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010F8E0_2EE010_name_45);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010FBD8_2EE308_name_45);

void func_8010FDCC_2EE4FC_name_45(void *arg0) {
    omAddPrcObj(func_8010FBD8_2EE308_name_45, 0xF000, 0, 0)->user_data = arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_8010FE08_2EE538_name_45);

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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_45_name/2E0F30", func_80110908_2EF038_name_45);

s32 func_80110C84_2EF3B4_name_45(void) {
    if (D_80112DE8_2F1518_name_45 != 0) {
        D_80112DE8_2F1518_name_45 = 0;
        return 2;
    }
    return func_80044800_45400(D_80112DC4_2F14F4_name_45) + 1;
}
