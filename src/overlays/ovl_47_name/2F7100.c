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

extern s16 D_801109A4_3052A4_name_47[];
extern s16 D_801109B4_3052B4_name_47[];
extern Object *D_801122EC_306BEC_name_47;
extern Object *D_801122F0_306BF0_name_47[];
extern s16 D_80110A78_305378_name_47[];
extern Object *D_800F64C8_F70C8;
extern s32 D_80110A88_305388_name_47;
extern s32 D_80110B64_305464_name_47[];
extern s32 D_80110B40_305440_name_47[];
extern Object *D_80112344_306C44_name_47[];
extern s32 D_80110B1C_30541C_name_47[];
extern s16 D_80110BB0_3054B0_name_47;
extern s16 D_80110A54_305354_name_47[][2];
extern u8 *D_80112374_306C74_name_47;
extern s8 D_80110DEC_3056EC_name_47[][5];
extern s32 D_80112370_306C70_name_47;
extern s32 D_801120A0_3069A0_name_47;
extern u8 D_801134A0_2A8770_name_3E[];
extern DecisionTreeNonLeafNode D_80112070_306970_name_47[];
extern PadMaskTbl D_80112170_306A70_name_47;
extern s32 D_801122E0_306BE0_name_47;
extern DecisionTreeNonLeafNode D_80110CA0_3055A0_name_47[];
extern DecisionTreeNonLeafNode D_80110CB8_3055B8_name_47[];
extern DecisionTreeNonLeafNode D_80111200_305B00_name_47[];
extern DecisionTreeNonLeafNode D_801116DC_305FDC_name_47[];
extern DecisionTreeNonLeafNode D_801116F4_305FF4_name_47[];
// sizeof 0x20
extern s16 D_80110A68_305368_name_47[];
extern s16 D_80110A2C_30532C_name_47[][2];
extern Object *D_80112340_306C40_name_47;
extern u8 D_80110B11_305411_name_47[][2];
extern s16 D_80110B0C_30540C_name_47[];
extern s16 D_80110A60_305360_name_47[][2];
extern s16 D_80110A58_305358_name_47[][2];
extern s16 D_800FA188_FAD88;
extern omObjData *D_80112360_306C60_name_47[];
extern Object *D_80112350_306C50_name_47[];
extern VecTbl8 D_801121C8_306AC8_name_47;
/* 0.5 / 1.0 step constants, still in the overlay's rodata */
extern const f64 D_80112228_306B28_name_47;
extern const f64 D_80112230_306B30_name_47;
extern const f64 D_80112238_306B38_name_47;
extern const f64 D_80112240_306B40_name_47;
extern const f64 D_80112188_306A88_name_47;
extern const f64 D_80112190_306A90_name_47;
extern const f64 D_80112258_306B58_name_47;
extern const f64 D_80112260_306B60_name_47;
extern s32 D_80111088_305988_name_47[];
extern s16 D_80110CF8_3055F8_name_47[];
extern DecisionTreeNonLeafNode D_80110C74_305574_name_47[];
extern DecisionTreeNonLeafNode D_80110C8C_30558C_name_47[];
extern s16 D_801109C4_3052C4_name_47[];
extern s16 D_80110A10_305310_name_47[];
extern s16 D_80110A1C_30531C_name_47[];
// buttons pressed this frame, per pad
extern ScreenPos D_80110E48_305748_name_47[];
extern s32 D_80110E88_305788_name_47[];
extern ScreenPos D_80110E68_305768_name_47[];
extern const f64 D_801121B0_306AB0_name_47;
extern const f64 D_801121B8_306AB8_name_47;
extern u16 D_800F6098_F6C98[];
extern u8 D_80110EA0_3057A0_name_47[6][3];
extern u8 D_80110EB4_3057B4_name_47[14][3];
extern RectF D_80111850_306150_name_47;
extern event_table_entry D_80110F90_305890_name_47[];
extern event_table_entry D_80111728_306028_name_47[];
extern event_table_entry D_80110FF8_3058F8_name_47[];
extern s32 D_801122A4_306BA4_name_47;
extern Unk3 *D_801122A8_306BA8_name_47;
extern Unk3 *D_801122AC_306BAC_name_47;
extern Unk3 *D_801122B8_306BB8_name_47;
extern Unk3 *D_801122B0_306BB0_name_47;
extern Unk3 *D_801122B4_306BB4_name_47;
extern s16 D_80110BAC_3054AC_name_47[];
extern s16 D_80110A4C_30534C_name_47[][2];
extern Object *D_80112378_306C78_name_47;
extern const f64 D_801121C0_306AC0_name_47;
extern Object *D_80112318_306C18_name_47[10];
extern Object *D_80112314_306C14_name_47;
extern s16 D_80110A90_305390_name_47[];
extern Vec D_80110A94_305394_name_47[];
extern Vec D_80110AD0_3053D0_name_47[];
extern Object *D_80112310_306C10_name_47[];
extern Object *D_8011230C_306C0C_name_47;
// set when the second star greeting is used
extern s16 D_80110A8C_30538C_name_47[];
extern s16 D_80110A48_305348_name_47[][2];

void func_8005B338_5BF38(Object **arg0);
void func_80105CE8_2FA5E8_name_47(s16 arg0);
void func_801065AC_2FAEAC_name_47(void);
void func_8010B7D0_3000D0_name_47(void);
s32 func_80110588_304E88_name_47(void);
s32 func_80110904_305204_name_47(void);
void func_80104F7C_2F987C_name_47(void);
s32 func_8010ED54_303654_name_47(void);
void func_8010B0C0_2FF9C0_name_47(omObjData *arg0);
void func_80106A6C_2FB36C_name_47(s32 arg0);
void func_80106B44_2FB444_name_47(s32 arg0);
void func_80106844_2FB144_name_47(void);
void func_800632E4_63EE4(void (*func)(void));
void func_8010BE78_300778_name_47(void);
void func_80105E74_2FA774_name_47(void);
void func_80103BC4_2F84C4_name_47(void);
void func_80103C94_2F8594_name_47(void);
void func_8010285C_2F715C_name_47(void);
void func_80102A44_2F7344_name_47(void);
void func_80102AB0_2F73B0_name_47(void);
void func_80102B54_2F7454_name_47(void);
void func_80105DEC_2FA6EC_name_47(void);
void func_801060C4_2FA9C4_name_47(void);
void func_80106388_2FAC88_name_47(void);
void func_8010654C_2FAE4C_name_47(void);
void func_80106718_2FB018_name_47(void);
void func_80106790_2FB090_name_47(void);
void func_80106BBC_2FB4BC_name_47(void);
void func_8010A56C_2FEE6C_name_47(void);
void func_8010B1D8_2FFAD8_name_47(void);
void func_8010B574_2FFE74_name_47(void);
void func_8010B5E4_2FFEE4_name_47(void);
void func_8010BAC8_3003C8_name_47(void);
void func_8010C4F0_300DF0_name_47(void);
void func_8010C954_301254_name_47(void);
void func_8010CECC_3017CC_name_47(void);
void func_8010D13C_301A3C_name_47(void);
void func_8010D370_301C70_name_47(void);
void func_8010D684_301F84_name_47(void);
void func_8010DCF8_3025F8_name_47(void);
void func_8010DF2C_30282C_name_47(void);
void func_8010E43C_302D3C_name_47(void);
void func_80110364_304C64_name_47(void);
f32 sinf(f32 x);
void func_8010967C_2FDF7C_name_47(void);
void func_801066AC_2FAFAC_name_47(s32);
void func_8010E738_303038_name_47(s32);
void func_80102FFC_2F78FC_name_47(void);
void func_80103548_2F7E48_name_47(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102800_2F7100_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102830_2F7130_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010285C_2F715C_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102A44_2F7344_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102AB0_2F73B0_name_47);

void func_80102B54_2F7454_name_47(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(D_801109A4_3052A4_name_47[i]);
    }
    func_8005521C_55E1C(D_801109B4_3052B4_name_47[system->star_spawn_indices[system->unk_0A]], 14);
    _ClearFlag(D_801109A4_3052A4_name_47[system->star_spawn_indices[system->unk_0A]]);
    if (system->unk_1C != -1) {
        func_8005521C_55E1C(D_801109B4_3052B4_name_47[system->unk_1C], 15);
        func_800509C4_515C4(D_801109B4_3052B4_name_47[system->unk_1C]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102C3C_2F753C_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102D28_2F7628_name_47);

void func_80102F4C_2F784C_name_47(Object **arg0) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80102FFC_2F78FC_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80103548_2F7E48_name_47);

void func_80103968_2F8268_name_47(void *arg0) {
    Process *process;

    D_800FC734_FD334 = 0;
    D_801122A4_306BA4_name_47 = 0;
    process = omAddPrcObj(func_80103548_2F7E48_name_47, 0x4800, 0, 0);
    process->user_data = arg0;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    D_800FC734_FD334 = 1;
}

void func_801039E4_2F82E4_name_47(void *arg0) {
    Process *process;

    D_800FC734_FD334 = 0;
    D_801122A4_306BA4_name_47 = 1;
    process = omAddPrcObj(func_80103548_2F7E48_name_47, 0x4800, 0, 0);
    process->user_data = arg0;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    D_800FC734_FD334 = 1;
}

void func_80103A64_2F8364_name_47(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

void func_80103AF4_2F83F4_name_47(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80103B70_2F8470_name_47);

void func_80103BC4_2F84C4_name_47(void) {
    while (func_80053998_54598() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    D_801122A8_306BA8_name_47 = func_8004CC7C_4D87C(0, 0x92, 1);
    D_801122AC_306BAC_name_47 = func_8004CC7C_4D87C(1, 0xA0, 1);
    D_801122B8_306BB8_name_47 = func_8004CC7C_4D87C(0xD, 0xAE, 1);
    D_801122B0_306BB0_name_47 = func_8004CC7C_4D87C(3, 0xBC, 1);
    D_801122B4_306BB4_name_47 = func_8004CC7C_4D87C(0xB, 0xCA, 1);
    HuPrcSleep(3);
    D_800FA198_FAD98 = 1;
    D_80101058_101C58 = 1;
}

void func_80103C94_2F8594_name_47(void) {
    D_800FA198_FAD98 = 0;
    D_80101058_101C58 = 0;
    func_8004CD70_4D970(D_801122A8_306BA8_name_47);
    func_8004CD70_4D970(D_801122AC_306BAC_name_47);
    func_8004CD70_4D970(D_801122B8_306BB8_name_47);
    func_8004CD70_4D970(D_801122B0_306BB0_name_47);
    func_8004CD70_4D970(D_801122B4_306BB4_name_47);
}

s32 func_80103CF4_2F85F4_name_47(u8 *arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = func_80110588_304E88_name_47();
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

void func_80103FB0_2F88B0_name_47(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = func_80110904_305204_name_47();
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_801041D4_2F8AD4_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80104380_2F8C80_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_801045C0_2F8EC0_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80104778_2F9078_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80104F7C_2F987C_name_47);

s32 func_8010537C_2F9C7C_name_47(u8 *arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                func_80104F7C_2F987C_name_47();
                steps = D_801122E0_306BE0_name_47 + 1;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80105630_2F9F30_name_47);

void func_801058A4_2FA1A4_name_47(void) {
    GwSystem.current_board_index = 4;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x3D, 0, 0x192);
}

void func_801058E0_2FA1E0_name_47(void) {
    omInitObjMan(10, 0);
    func_800572E0_57EE0(0, 0, 0);
    func_800572E0_57EE0(1, 0, 0);
    func_800572E0_57EE0(2, 0, 0);
    func_800572E0_57EE0(3, 0, 0);
    _SetFlag(0x43);
    func_8010285C_2F715C_name_47();
    D_800F8CE4_F98E4.unk_3C = 0;
    D_800F8CE4_F98E4.bank_coins = 0;
    D_800F8CE4_F98E4.unk_34 = 0;
    D_800F8CE4_F98E4.unk_32 = 0;
    D_800F8CE4_F98E4.unk_2E = 0;
    D_800F8CE4_F98E4.data[0] = 0;
    D_800F8CE4_F98E4.data[1] = 0;
    D_800F8CE4_F98E4.data[2] = 0;
    D_800F8CE4_F98E4.data[3] = 0;
    omOvlReturnEx(1);
}

void func_80105984_2FA284_name_47(void) {
    SpaceData *space;
    Vec dir;
    s32 i;

    omInitObjMan(160, 40);
    func_80026DAC_279AC(1, 100, 100, 100);
    func_80026DAC_279AC(2, 200, 200, 200);
    func_80062E10_63A10(30, 0x44, 35, 0);
    func_80055928_56528(D_80110A10_305310_name_47);
    func_80055980_56580(D_80110A1C_30531C_name_47);

    space = GetSpaceData(105);
    func_80056658_57258(&space->coords, &GetSpaceData(83)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);
    space = GetSpaceData(106);
    func_80056658_57258(&space->coords, &GetSpaceData(85)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);
    space = GetSpaceData(111);
    func_80056658_57258(&space->coords, &GetSpaceData(87)->coords, &dir);
    func_80054268_54E68(func_80042BE0_437E0(&dir) + 180.0f);

    func_8004D60C_4E20C(0, func_8010A56C_2FEE6C_name_47);
    func_8004D60C_4E20C(1, func_8010B1D8_2FFAD8_name_47);
    func_8004D60C_4E20C(8, func_8010B574_2FFE74_name_47);
    func_8004D60C_4E20C(2, func_8010B5E4_2FFEE4_name_47);
    func_8004D60C_4E20C(3, func_8010C954_301254_name_47);
    func_8004D60C_4E20C(4, func_8010CECC_3017CC_name_47);
    func_8004D60C_4E20C(5, func_8010D13C_301A3C_name_47);
    func_8004D60C_4E20C(6, func_8010BAC8_3003C8_name_47);
    func_8004D60C_4E20C(7, func_8010C4F0_300DF0_name_47);
    func_8004D60C_4E20C(9, func_8010D370_301C70_name_47);
    func_8004D60C_4E20C(10, func_8010D684_301F84_name_47);
    func_8004D60C_4E20C(12, func_8010DCF8_3025F8_name_47);
    func_8004D60C_4E20C(11, func_8010DF2C_30282C_name_47);
    func_8004D60C_4E20C(13, func_8010E43C_302D3C_name_47);
    func_80044D98_45998(func_80110364_304C64_name_47);

    for (i = 0; i < 7; i++) {
        func_800542E8_54EE8(i, D_801109C4_3052C4_name_47[i]);
    }

    if (_CheckFlag(0x4D)) {
        _ClearFlag(0x4D);
        if (D_800F8CE4_F98E4.unk_2E != 0) {
            func_80102A44_2F7344_name_47();
        } else {
            func_80102AB0_2F73B0_name_47();
        }
    }
    func_80102B54_2F7454_name_47();
    func_80105E74_2FA774_name_47();
    func_80105DEC_2FA6EC_name_47();
    func_801060C4_2FA9C4_name_47();
    func_80106388_2FAC88_name_47();
    func_8010654C_2FAE4C_name_47();
    func_80106718_2FB018_name_47();
    func_80106790_2FB090_name_47();
    func_80106BBC_2FB4BC_name_47();
}

void func_80105C5C_2FA55C_name_47(void) {
    PlayMusic(12);
    func_800632F0_63EF0(12);
    func_80020070_20C70(2);
    func_80105984_2FA284_name_47();
    func_8005568C_5628C(D_80110F90_305890_name_47);
    func_8005568C_5628C(D_80111728_306028_name_47);
    func_8005568C_5628C(D_80110FF8_3058F8_name_47);
    func_80066C34_67834(0);
}

void func_80105CBC_2FA5BC_name_47(void) {
    func_80020070_20C70(1U);
    func_80105984_2FA284_name_47();
    func_80066C34_67834(1U);
}

void func_80105CE8_2FA5E8_name_47(s16 arg0) {
    Object *obj;

    if (D_801122F0_306BF0_name_47[arg0] == NULL) {
        if (D_801122EC_306BEC_name_47 == NULL) {
            obj = func_80043510_44110(0x17, NULL);
            func_80043DAC_449AC(obj);
            D_801122EC_306BEC_name_47 = obj;
        } else {
            obj = func_80043F7C_44B7C(D_801122EC_306BEC_name_47);
        }
        D_801122F0_306BF0_name_47[arg0] = obj;
        obj->flags |= 2;
        func_80056754_57354(obj);
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110A68_305368_name_47[arg0])->coords);
        func_80041AEC_426EC(6, obj, D_80110A2C_30532C_name_47[arg0][0], D_80110A2C_30532C_name_47[arg0][1]);
    }
}

void func_80105DEC_2FA6EC_name_47(void) {
    s32 i;

    D_801122EC_306BEC_name_47 = NULL;
    for (i = 0; i < 7; i++) {
        D_801122F0_306BF0_name_47[i] = NULL;
        if (_CheckFlag(D_80110A78_305378_name_47[i]) == 0) {
            func_80105CE8_2FA5E8_name_47(i);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80105E74_2FA774_name_47);

void func_80105F5C_2FA85C_name_47(void) {
    if (D_800F64C8_F70C8 != NULL) {
        func_8004430C_44F0C(D_800F64C8_F70C8);
    }
    if (D_80110A88_305388_name_47 != -1) {
        func_80041B40_42740(D_80110A88_305388_name_47);
    }
}

void func_80105FA4_2FA8A4_name_47(s16 arg0) {
    Object *obj;

    if (D_80112310_306C10_name_47[arg0] != NULL) {
        return;
    }
    if (D_8011230C_306C0C_name_47 == NULL) {
        obj = func_80043510_44110(8, NULL);
        func_8002D124_2DD24(obj->omObj1->model[0]);
        func_8002D124_2DD24(obj->omObj2->model[0]);
        D_8011230C_306C0C_name_47 = obj;
    } else {
        obj = func_80043F7C_44B7C(D_8011230C_306C0C_name_47);
    }
    func_800442DC_44EDC(obj);
    D_80112310_306C10_name_47[arg0] = obj;
    obj->flags |= 2;
    obj->velocity.x = 10.0f;
    func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110A8C_30538C_name_47[arg0])->coords);
    func_80041AEC_426EC(8, obj, D_80110A48_305348_name_47[arg0][0], D_80110A48_305348_name_47[arg0][1]);
}

void func_801060C4_2FA9C4_name_47(void) {
    s32 i;

    D_8011230C_306C0C_name_47 = 0;
    for (i = 0; i < 1; i++) {
        D_80112310_306C10_name_47[i] = 0;
        func_80105FA4_2FA8A4_name_47(i);
    }
}

void func_80106120_2FAA20_name_47(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (D_800F8CE4_F98E4.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            func_80044258_44E58(D_80112318_306C18_name_47[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            func_800442DC_44EDC(D_80112318_306C18_name_47[(bank * 5) + i]);
        }
    }
}

void func_8010621C_2FAB1C_name_47(s16 arg0) {
    Object *obj;

    if (D_80112318_306C18_name_47[arg0] != NULL) {
        return;
    }
    if (D_80112314_306C14_name_47 == NULL) {
        obj = func_80043510_44110(0x6C, NULL);
        func_80043DAC_449AC(obj);
        D_80112314_306C14_name_47 = obj;
    } else {
        obj = func_80043F7C_44B7C(D_80112314_306C14_name_47);
    }
    D_80112318_306C18_name_47[arg0] = obj;
    obj->flags |= 2;
    func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110A90_305390_name_47[arg0 / 5])->coords);
    func_800B31C0_B3DC0(&obj->coords, &D_80110A94_305394_name_47[arg0 % 5], &obj->coords);
    obj->omObj1->rot.x = D_80110AD0_3053D0_name_47[arg0 % 5].x;
    obj->omObj1->rot.z = D_80110AD0_3053D0_name_47[arg0 % 5].z;
    func_800442DC_44EDC(obj);
}

void func_80106388_2FAC88_name_47(void) {
    s32 i;

    D_80112314_306C14_name_47 = NULL;
    for (i = 0; i < 10; i++) {
        D_80112318_306C18_name_47[i] = NULL;
        func_8010621C_2FAB1C_name_47(i);
    }
    func_80106120_2FAA20_name_47();
}

void func_801063F0_2FACF0_name_47(s16 arg0) {
    Object *obj;
    SpaceData *space;
    s32 pad[2]; // unused: the original stack frame has 8 spare bytes here

    if (D_80112344_306C44_name_47[arg0] == NULL) {
        if (D_80112340_306C40_name_47 == NULL) {
            obj = func_80043510_44110(D_80110B11_305411_name_47[GwSystem.current_board_index][0], NULL);
            func_80043DAC_449AC(obj);
            D_80112340_306C40_name_47 = obj;
        } else {
            obj = func_80043F7C_44B7C(D_80112340_306C40_name_47);
        }
        D_80112344_306C44_name_47[arg0] = obj;
        obj->flags |= 2;
        func_80029E80_2AA80(obj->omObj1->model[0], 2, 1);
        func_800B3170_B3D70(&obj->coords, &GetSpaceData(D_80110B0C_30540C_name_47[arg0])->coords);

        space = GetSpaceData(D_80110A60_305360_name_47[arg0][0]);
        func_80056658_57258(&GetSpaceData(D_80110A60_305360_name_47[arg0][1])->coords, &space->coords, &obj->rot);
        func_80041AEC_426EC(12, obj, D_80110A58_305358_name_47[arg0][0], D_80110A58_305358_name_47[arg0][1]);
    }
}

void func_8010654C_2FAE4C_name_47(void) {
    s32 i;

    D_80112340_306C40_name_47 = NULL;
    for (i = 0; i < 2; i++) {
        D_80112344_306C44_name_47[i] = 0;
        func_801063F0_2FACF0_name_47(i);
    }
}

void func_801065AC_2FAEAC_name_47(void) {
    HuPrcSleep(D_80110B64_305464_name_47[GwSystem.current_board_index]);
    func_8007959C_7A19C(D_80110B40_305440_name_47[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

void func_80106608_2FAF08_name_47(s32 arg0) {
    func_80029E80_2AA80(D_80112344_306C44_name_47[arg0]->omObj1->model[0], 5, 0);
    if (D_80110B1C_30541C_name_47[GwSystem.current_board_index] != -1) {
        func_8007959C_7A19C(D_80110B1C_30541C_name_47[GwSystem.current_board_index]);
    }
    if (D_80110B40_305440_name_47[GwSystem.current_board_index] != -1) {
        omAddPrcObj(func_801065AC_2FAEAC_name_47, 0x1000, 0, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_801066AC_2FAFAC_name_47);

void func_80106718_2FB018_name_47(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_80041B60_42760(10, &GetSpaceData(D_80110BAC_3054AC_name_47[i])->coords, D_80110A4C_30534C_name_47[i][0], D_80110A4C_30534C_name_47[i][1]);
    }
}

void func_80106790_2FB090_name_47(void) {
    func_80041B60_42760(9, &GetSpaceData(D_80110BB0_3054B0_name_47)->coords, D_80110A54_305354_name_47[0][0], D_80110A54_305354_name_47[0][1]);
}

void func_801067CC_2FB0CC_name_47(s32 arg0) {
    if (D_80112360_306C60_name_47[arg0] != NULL) {
        omDelObj(D_80112360_306C60_name_47[arg0]);
        D_80112360_306C60_name_47[arg0] = NULL;
    }
    if (D_80112350_306C50_name_47[arg0] != NULL) {
        func_8004430C_44F0C(D_80112350_306C50_name_47[arg0]);
        D_80112350_306C50_name_47[arg0] = NULL;
    }
}

void func_80106844_2FB144_name_47(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80112360_306C60_name_47[i] != NULL) {
            omDelObj(D_80112360_306C60_name_47[i]);
            D_80112360_306C60_name_47[i] = NULL;
        }
    }
}

void func_801068A8_2FB1A8_name_47(omObjData *obj) {
    GW_PLAYER *player;
    Object *model;
    s32 playerNo;

    playerNo = obj->work[0];

    if ((GwSystem.current_player_index == 4) && (obj->work[2] == 0)) {
        if (obj->work[1] == 0) {
            obj->work[1] = 40;
            return;
        }
        obj->work[1]--;
        if (obj->work[1] != 0) {
            return;
        }
        obj->work[2] = 1;
    }

    player = BoardPlayerGet(playerNo);
    model = D_80112350_306C50_name_47[playerNo];
    func_800B3170_B3D70(&model->coords, &player->player_obj->coords);
    model->velocity.x = player->player_obj->velocity.x + 20.0f;
    func_800B3170_B3D70(&model->scale, &player->player_obj->scale);
    func_800B3170_B3D70(&model->rot, &player->player_obj->rot);
    model->coords.x += func_800B83C0_B8FC0(obj->rot.x) * obj->trans.x;
    model->coords.z += func_800B7890_B8490(obj->rot.x) * obj->trans.x;

    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->trans.x <= 5.0f) {
        obj->trans.x += 0.25f;
    }

    if (player->player_obj->flags & 8) {
        func_80044258_44E58(model);
    } else {
        func_800442DC_44EDC(model);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80106A6C_2FB36C_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80106B44_2FB444_name_47);

void func_80106BBC_2FB4BC_name_47(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80112360_306C60_name_47[i] = NULL;
        D_80112350_306C50_name_47[i] = NULL;
        if (D_800F8CE4_F98E4.data[i] != 0) {
            func_80106A6C_2FB36C_name_47(i);
            func_80106B44_2FB444_name_47(i);
        }
    }
    func_800632E4_63EE4(func_80106844_2FB144_name_47);
}

void func_80106C60_2FB560_name_47(s32 arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                if (arg0 == 0) {
                    steps = func_80044800_45400(D_80110CA0_3055A0_name_47) + 1;
                } else {
                    steps = func_80044800_45400(D_80110CB8_3055B8_name_47) + 1;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80106EC0_2FB7C0_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_801071B8_2FBAB8_name_47);

void func_801074B0_2FBDB0_name_47(void) {
    void *win;
    s32 result;
    s32 count;
    s32 i;

    func_8005DD68_5E968(CUR_PLAYER, -1, 2);
    HuPrcVSleep();
    func_80103BC4_2F84C4_name_47();
    win = func_80041A74_42674(GwSystem.current_player_index, D_80110CF8_3055F8_name_47);
    func_800417EC_423EC(win, GwSystem.current_player_index, 0);
    if (func_8005DCA0_5E8A0(CUR_PLAYER)) {
        if (GwSystem.current_player_index == 4) {
            count = func_80044800_45400(D_80110C8C_30558C_name_47);
        } else {
            count = func_80044800_45400(D_80110C74_305574_name_47);
        }
        for (i = 0; i < count; i++) {
            func_80041610_42210(win, -2);
        }
        func_80041610_42210(win, -4);
    }
    result = func_800418D8_424D8(win);
    func_8004108C_41C8C(win);
    func_80103C94_2F8594_name_47();
    if (result == 0) {
        func_8005734C_57F4C(CUR_PLAYER, 3, 0);
    } else {
        func_8005734C_57F4C(CUR_PLAYER, 5, 0);
    }
    omDelPrcObj(NULL);
}

void func_801075C8_2FBEC8_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 1, 0);
}

void func_801075EC_2FBEEC_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 1, 0);
}

void func_80107610_2FBF10_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 2, 0);
}

void func_80107634_2FBF34_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 1, 10);
}

void func_80107658_2FBF58_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 7, 0);
}

void func_8010767C_2FBF7C_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 2, 16);
}

void func_801076A0_2FBFA0_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 7, 0);
}

void func_801076C4_2FBFC4_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 8, 0);
}

void func_801076E8_2FBFE8_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 9, 0);
}

void func_8010770C_2FC00C_name_47(void) {
    func_8005734C_57F4C(CUR_PLAYER, 11, 0);
}

void func_80107730_2FC030_name_47(void) {
    Object *smoke;
    f32 scale;
    f32 angle;

    func_8007959C_7A19C(0x36C);
    smoke = func_80043510_44110(0x6F, NULL);
    func_800B3170_B3D70(&smoke->coords, &D_800F64C8_F70C8->coords);
    smoke->coords.z += 20.0f;
    smoke->coords.y += 30.0f;

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale += D_80112188_306A88_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_80105F5C_2FA85C_name_47();
    D_800F8CE4_F98E4.unk_2E = 0;
    func_800542B8_54EB8(0);
    func_80105E74_2FA774_name_47();

    for (; scale >= 1.0f; scale -= D_80112190_306A90_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80107930_2FC230_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80108170_2FCA70_name_47);

s32 func_8010859C_2FCE9C_name_47(s32 arg0) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_80112374_306C74_name_47[i] != 0) {
            if (D_80110DEC_3056EC_name_47[D_80112370_306C70_name_47][i] == arg0) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80108608_2FCF08_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80108654_2FCF54_name_47);

void func_80108C60_2FD560_name_47(Object *arg0) {
    s32 i;

    func_80044258_44E58(arg0);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        func_8002D0A0_2DCA0(arg0->omObj1->model[0], i);
        func_8002D0A0_2DCA0(arg0->omObj2->model[0], i);
    }
    func_8002D0A0_2DCA0(arg0->omObj1->model[0], 0xFF);
    func_8002D0A0_2DCA0(arg0->omObj2->model[0], 0xFF);
}

void func_80108D00_2FD600_name_47(Object *arg0) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        func_8002D0A0_2DCA0(arg0->omObj1->model[0], i);
        func_8002D0A0_2DCA0(arg0->omObj2->model[0], i);
    }

    func_8002D0A0_2DCA0(arg0->omObj1->model[0], 0);
    func_8002D0A0_2DCA0(arg0->omObj2->model[0], 0);
    func_800442DC_44EDC(arg0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80108DA0_2FD6A0_name_47);

void func_8010967C_2FDF7C_name_47(void) {
    func_80055E60_56A60();
    omDelPrcObj(NULL);
}

s32 func_801096A0_2FDFA0_name_47(s32 playerIndex) {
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
    SprPosSet(booGrp, 0, D_80110E48_305748_name_47[playerIndex].x, D_80110E48_305748_name_47[playerIndex].y);
    func_80082488_83088(booGrp, 0, 0);

    playerGrp = SprCreate(1, 5);
    playerShown = 0;
    data = DataRead(D_80110E88_305788_name_47[gPlayers[playerIndex].character]);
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
              D_80110E48_305748_name_47[playerIndex].x - (D_80110E68_305768_name_47[playerIndex].x * 16.0f) - 8.0f,
              D_80110E48_305748_name_47[playerIndex].y + (D_80110E68_305768_name_47[playerIndex].y * 16.0f));
    func_80082488_83088(playerGrp, 0, 0);

    for (i = 0; i < 17; i++) {
        SprPosSet(booGrp, 0, (i * D_80110E68_305768_name_47[playerIndex].x) + D_80110E48_305748_name_47[playerIndex].x,
                  (i * D_80110E68_305768_name_47[playerIndex].y) + D_80110E48_305748_name_47[playerIndex].y);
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
                      (D_80110E68_305768_name_47[playerIndex].x * 16.0f) + D_80110E48_305748_name_47[playerIndex].x,
                      (D_80110E68_305768_name_47[playerIndex].y * 16.0f) + D_80110E48_305748_name_47[playerIndex].y +
                          (sinf((i * 90) * D_801121B0_306AB0_name_47) * 2.0f));
        } else if (state == 9) {
            SprPosSet(booGrp, 0,
                      (D_80110E68_305768_name_47[playerIndex].x * 16.0f) + D_80110E48_305748_name_47[playerIndex].x +
                          (sinf((angle * 90) * D_801121B8_306AB8_name_47) * 2.0f),
                      (D_80110E68_305768_name_47[playerIndex].y * 16.0f) + D_80110E48_305748_name_47[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      D_80110E48_305748_name_47[playerIndex].x - 8.0f +
                          (sinf((angle * 90) * D_801121B8_306AB8_name_47) * 2.0f),
                      (D_80110E68_305768_name_47[playerIndex].y * 16.0f) + D_80110E48_305748_name_47[playerIndex].y);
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
                SprPosSet(playerGrp, 0, D_80110E48_305748_name_47[playerIndex].x - 8.0f,
                          (D_80110E68_305768_name_47[playerIndex].y * 16.0f) + D_80110E48_305748_name_47[playerIndex].y);
            }
        }
        if ((state == 0) && (playerShown == 1)) {
            func_800822A8_82EA8(playerGrp, 0, 0, 0);
            func_8008225C_82E5C(playerGrp, 0, 1);
            playerShown = 0;
            SprPosSet(playerGrp, 0,
                      D_80110E48_305748_name_47[playerIndex].x - (D_80110E68_305768_name_47[playerIndex].x * 16.0f) - 8.0f,
                      (D_80110E68_305768_name_47[playerIndex].y * 16.0f) + D_80110E48_305748_name_47[playerIndex].y);
        }
        HuPrcVSleep();
    }

    func_8006735C_67F5C(vib);
    omAddPrcObj(func_8010967C_2FDF7C_name_47, 0x1000, 0, 0);

    if (presses == 0) {
        for (i = 16; i >= 0; i -= 2) {
            SprPosSet(booGrp, 0, (i * D_80110E68_305768_name_47[playerIndex].x) + D_80110E48_305748_name_47[playerIndex].x,
                      (i * D_80110E68_305768_name_47[playerIndex].y) + D_80110E48_305748_name_47[playerIndex].y);
            func_80082488_83088(booGrp, 0, i << 4);
            func_80082488_83088(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 16; i >= -16; i -= 2) {
            SprPosSet(booGrp, 0, (i * D_80110E68_305768_name_47[playerIndex].x) + D_80110E48_305748_name_47[playerIndex].x,
                      (i * D_80110E68_305768_name_47[playerIndex].y) + D_80110E48_305748_name_47[playerIndex].y);
            SprPosSet(playerGrp, 0,
                      ((i - 16) * D_80110E68_305768_name_47[playerIndex].x) + D_80110E48_305748_name_47[playerIndex].x - 8.0f,
                      (i * D_80110E68_305768_name_47[playerIndex].y) + D_80110E48_305748_name_47[playerIndex].y);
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
        if ((GwSystem.current_turn >= D_80110EA0_3057A0_name_47[i][0]) && (GwSystem.current_turn <= D_80110EA0_3057A0_name_47[i][1])) {
            break;
        }
    }
    playerShown = D_80110EA0_3057A0_name_47[i][2];
    for (i = 0; i < 14U; i++) {
        if ((presses >= D_80110EB4_3057B4_name_47[i][0]) && (presses <= D_80110EB4_3057B4_name_47[i][1])) {
            break;
        }
    }
    playerShown -= D_80110EB4_3057B4_name_47[i][2];
    if (playerShown >= gPlayers[playerIndex].coins) {
        playerShown = -1;
    }
    return playerShown;
}

void func_8010A3DC_2FECDC_name_47(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = func_80043F7C_44B7C(D_80112378_306C78_name_47);
    f32 angle;

    func_800B3170_B3D70(&obj->coords, &src->coords);
    func_800B3160_B3D60(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    func_80044258_44E58(obj);
    angle = func_8005A358_5AF58(360.0f);
    while (1) {
        HuPrcVSleep();
        obj->velocity.x += D_801121C0_306AC0_name_47;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        func_800B39F0_B45F0(D_800FC834_FD434[obj->omObj1->model[0]].mtx, angle);
    }
    func_8004430C_44F0C(obj);
    omDelPrcObj(NULL);
}

void func_8010A530_2FEE30_name_47(s32 arg0) {
    Process *process = omAddPrcObj(func_8010A3DC_2FECDC_name_47, 0x1000, 0, 0);

    process->user_data = (void *)arg0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010A56C_2FEE6C_name_47);

void func_8010AF48_2FF848_name_47(void) {
    func_801066AC_2FAFAC_name_47(0);
}

void func_8010AF64_2FF864_name_47(void) {
    func_801066AC_2FAFAC_name_47(1);
}

omObjData *func_8010AF80_2FF880_name_47(Vec *pos, f32 scaleSpeed, f32 speed, s16 life, Vec *dir) {
    omObjData *omObj;
    SparkleWork *work;
    Object *obj;

    omObj = omAddObj(0x1F4, 0, 0, -1, func_8010B0C0_2FF9C0_name_47);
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

void func_8010B0C0_2FF9C0_name_47(omObjData *arg0) {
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

void func_8010B1D8_2FFAD8_name_47(void) {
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
    func_8010BE78_300778_name_47();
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
        VecTbl8 sparkleDir = D_801121C8_306AC8_name_47;

        lamp->coords.y = (2.0f * func_800B83C0_B8FC0(angle)) + 30.0f;
        if (i & 1) {
            func_800B3160_B3D60(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            func_8010AF80_2FF880_name_47(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        angle += 20;
        HuPrcVSleep();
        i++;
    }

    func_8006735C_67F5C(vib);
    func_8008F624_90224(255, 255, 255);
    func_80054C78_55878(D_801109B4_3052B4_name_47[system->star_spawn_indices[system->unk_0A]], &link, &index);
    player->cur_chain_index = link;
    player->cur_space_index = index;
    player->next_chain_index = link;
    player->next_space_index = index + 1;
    func_800650BC_65CBC();
    func_80078FF8_79BF8();

    while (1) {
        VecTbl8 sparkleDir = D_801121C8_306AC8_name_47;

        lamp->coords.y = (2.0f * func_800B83C0_B8FC0(angle)) + 30.0f;
        if (i & 1) {
            func_800B3160_B3D60(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            func_8010AF80_2FF880_name_47(&pos, 0.1f, 2.0f, 1, &sparkleDir.v[(i / 2) & 7]);
        }
        i++;
        HuPrcVSleep();
        angle += 20;
        if (angle == 1280) {
            func_800115B4_121B4(0);
        }
    }
}

void func_8010B574_2FFE74_name_47(void) {
    GW_SYSTEM *system = &GwSystem;

    D_800CCC16 = 1;
    func_800556F4_562F4(D_801109B4_3052B4_name_47[system->star_spawn_indices[system->unk_0A]], 1);
    D_800CCC16 = 0;
    if (func_800670B0_67CB0() >= 0) {
        HuPrcSleep(-1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010B5E4_2FFEE4_name_47);

void func_8010B7D0_3000D0_name_47(void) {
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

Process *func_8010BA1C_30031C_name_47(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(func_8010B7D0_3000D0_name_47, 0x4001, 0, 0x40);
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010BAC8_3003C8_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010BE78_300778_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010C1C4_300AC4_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010C4F0_300DF0_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010C954_301254_name_47);

void func_8010CECC_3017CC_name_47(void) {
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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112228_306B28_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_800442DC_44EDC(player->player_obj);
    func_80044258_44E58(D_800CC1F0_CCDF0);

    for (; scale >= 1.0f; scale -= D_80112230_306B30_name_47) {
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

void func_8010D13C_301A3C_name_47(void) {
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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112238_306B38_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_80044258_44E58(player->player_obj);
    func_80050860_51460();

    for (; scale >= 1.0f; scale -= D_80112240_306B40_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010D370_301C70_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010D684_301F84_name_47);

void func_8010DCF8_3025F8_name_47(void) {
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
    for (scale = 1.0f; scale < 10.0f; scale += D_80112258_306B58_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_800636F8_642F8(3);
    func_80050860_51460();

    for (; scale >= 1.0f; scale -= D_80112260_306B60_name_47) {
        func_800B3160_B3D60(&smoke->scale, scale, scale, scale);
        func_800B3B80_B4780(&D_800FC834_FD434[smoke->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    func_8004430C_44F0C(smoke);
    PlayMusic(func_800632FC_63EFC());
    func_80055E90_56A90(D_80111088_305988_name_47[GwSystem.current_board_index] + 8);
    D_800F8CE4_F98E4.unk_32 = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010DF2C_30282C_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010E43C_302D3C_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010E64C_302F4C_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010E738_303038_name_47);

void func_8010EA94_303394_name_47(void) {
    func_8010E738_303038_name_47(0);
}

void func_8010EAB0_3033B0_name_47(void) {
    func_8010E738_303038_name_47(1);
}

void func_8010EACC_3033CC_name_47(void) {
    func_8010E738_303038_name_47(2);
}

void func_8010EAE8_3033E8_name_47(void) {
    func_8010E738_303038_name_47(3);
}

void func_8010EB04_303404_name_47(void) {
    func_8010E738_303038_name_47(4);
}

void func_8010EB20_303420_name_47(void) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = func_80044800_45400(D_80111200_305B00_name_47) + 1;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010ED54_303654_name_47);

s32 func_8010EE00_303700_name_47(u8 *arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                steps = func_8010ED54_303654_name_47() + 1;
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

    for (i = 0; i < 4; i++) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010F098_303998_name_47);

void func_8010F6B0_303FB0_name_47(s32 arg0) {
    s32 steps = 0;
    s16 keys[MAX_PLAYERS];
    PadMaskTbl masks = D_80112170_306A70_name_47;
    s32 i;
    s32 j;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (gPlayers[i].flags & 1) {
                if (arg0 == 0) {
                    steps = func_80044800_45400(D_801116DC_305FDC_name_47) + 1;
                } else {
                    steps = func_80044800_45400(D_801116F4_305FF4_name_47) + 1;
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_8010F910_304210_name_47);

void func_80110310_304C10_name_47(void) {
    func_80020070_20C70(2);
    CameraScissorSet(1, &D_80111850_306150_name_47);
    func_80105984_2FA284_name_47();
    func_80066C34_67834(2);
    omAddPrcObj(func_80102FFC_2F78FC_name_47, 4101, 4096, 0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80110364_304C64_name_47);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_name/2F7100", func_80110588_304E88_name_47);

s32 func_80110904_305204_name_47(void) {
    if (D_801120A0_3069A0_name_47 != 0) {
        D_801120A0_3069A0_name_47 = 0;
        return 2;
    }
    return func_80044800_45400(D_80112070_306970_name_47) + 1;
}
