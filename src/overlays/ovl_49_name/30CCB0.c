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

extern s16 D_80112C48_31D0F8_name_49[];
extern s16 D_80112C58_31D108_name_49[];
extern Object *D_801149F0_31EEA0_name_49;
extern Object *D_801149F8_31EEA8_name_49[];
extern s16 D_80112D04_31D1B4_name_49[];
extern Object *D_800F64C8_F70C8;
extern s32 D_80112D14_31D1C4_name_49;
extern s32 D_80112DF4_31D2A4_name_49[];
extern s32 D_80112DD0_31D280_name_49[];
extern Object *D_80114A68_31EF18_name_49[];
extern s32 D_80112DAC_31D25C_name_49[];
extern s16 D_80112E3C_31D2EC_name_49;
extern s16 D_80112CD0_31D180_name_49[][2];
extern u8 *D_80114A84_31EF34_name_49;
extern s8 D_801134F8_31D9A8_name_49[][5];
extern s32 D_80114A80_31EF30_name_49;
extern s32 D_801146D8_31EB88_name_49;
extern u8 D_801134A0_2A8770_name_3E[];
extern u8 D_801146C0_31EB70_name_49[];

void func_8005B338_5BF38(Object **arg0);
void func_80106084_310534_name_49(s16 arg0);
void func_80106964_310E14_name_49(void);
void func_8010BE48_3162F8_name_49(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102800_30CCB0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102830_30CCE0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010285C_30CD0C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102A44_30CEF4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102AB0_30CF60_name_49);

void func_80102B54_30D004_name_49(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(D_80112C48_31D0F8_name_49[i]);
    }
    func_8005521C_55E1C(D_80112C58_31D108_name_49[system->star_spawn_indices[system->unk_0A]], 14);
    _ClearFlag(D_80112C48_31D0F8_name_49[system->star_spawn_indices[system->unk_0A]]);
    if (system->unk_1C != -1) {
        func_8005521C_55E1C(D_80112C58_31D108_name_49[system->unk_1C], 15);
        func_800509C4_515C4(D_80112C58_31D108_name_49[system->unk_1C]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102C3C_30D0EC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102D28_30D1D8_name_49);

void func_80102F4C_30D3FC_name_49(Object **arg0) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80102FFC_30D4AC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103500_30D9B0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103920_30DDD0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010399C_30DE4C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103A1C_30DECC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103D28_30E1D8_name_49);

void func_80103DBC_30E26C_name_49(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

void func_80103E4C_30E2FC_name_49(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103EC8_30E378_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103F1C_30E3CC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80103FEC_30E49C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010404C_30E4FC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80104308_30E7B8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010452C_30E9DC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801046D8_30EB88_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80104918_30EDC8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80104AD0_30EF80_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801052D4_30F784_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801056D4_30FB84_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80105988_30FE38_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80105BFC_3100AC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80105C38_3100E8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80105CE8_310198_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80105F94_310444_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106058_310508_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106084_310534_name_49);

void func_80106188_310638_name_49(void) {
    s32 i;

    D_801149F0_31EEA0_name_49 = NULL;
    for (i = 0; i < 7; i++) {
        D_801149F8_31EEA8_name_49[i] = NULL;
        if (_CheckFlag(D_80112D04_31D1B4_name_49[i]) == 0) {
            func_80106084_310534_name_49(i);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106210_3106C0_name_49);

void func_801062F8_3107A8_name_49(void) {
    if (D_800F64C8_F70C8 != NULL) {
        func_8004430C_44F0C(D_800F64C8_F70C8);
    }
    if (D_80112D14_31D1C4_name_49 != -1) {
        func_80041B40_42740(D_80112D14_31D1C4_name_49);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106340_3107F0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106460_310910_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801064C0_310970_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801065D4_310A84_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106740_310BF0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801067A8_310C58_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106904_310DB4_name_49);

void func_80106964_310E14_name_49(void) {
    HuPrcSleep(D_80112DF4_31D2A4_name_49[GwSystem.current_board_index]);
    func_8007959C_7A19C(D_80112DD0_31D280_name_49[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

void func_801069C0_310E70_name_49(s32 arg0) {
    func_80029E80_2AA80(D_80114A68_31EF18_name_49[arg0]->omObj1->model[0], 5, 0);
    if (D_80112DAC_31D25C_name_49[GwSystem.current_board_index] != -1) {
        func_8007959C_7A19C(D_80112DAC_31D25C_name_49[GwSystem.current_board_index]);
    }
    if (D_80112DD0_31D280_name_49[GwSystem.current_board_index] != -1) {
        omAddPrcObj(func_80106964_310E14_name_49, 0x1000, 0, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106A64_310F14_name_49);

void func_80106AD0_310F80_name_49(void) {
    func_80041B60_42760(9, &GetSpaceData(D_80112E3C_31D2EC_name_49)->coords, D_80112CD0_31D180_name_49[0][0], D_80112CD0_31D180_name_49[0][1]);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106B0C_310FBC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106B84_311034_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106BF8_3110A8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106D34_3111E4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106D94_311244_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106EAC_31135C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80106FC4_311474_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801070D4_311584_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801071EC_31169C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010744C_3118FC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107744_311BF4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107A3C_311EEC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107A60_311F10_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107A84_311F34_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107AA8_311F58_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107ACC_311F7C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107AF0_311FA0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107B14_311FC4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107B38_311FE8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107B5C_31200C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107B80_312030_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107BA4_312054_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107BC8_312078_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107BEC_31209C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107C10_3120C0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80107E10_3122C0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80108650_312B00_name_49);

s32 func_80108BF0_3130A0_name_49(s32 arg0) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_80114A84_31EF34_name_49[i] != 0) {
            if (D_801134F8_31D9A8_name_49[D_80114A80_31EF30_name_49][i] == arg0) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80108C5C_31310C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80108CA8_313158_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801092B4_313764_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80109354_313804_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801093F4_3138A4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80109CD0_314180_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80109CF4_3141A4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010AA30_314EE0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010AB84_315034_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010ABC0_315070_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010B5C0_315A70_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010B5DC_315A8C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010B5F8_315AA8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010B738_315BE8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010B850_315D00_name_49);

void func_8010BBEC_31609C_name_49(void) {
    GW_SYSTEM *system = &GwSystem;

    D_800CCC16 = 1;
    func_800556F4_562F4(D_80112C58_31D108_name_49[system->star_spawn_indices[system->unk_0A]], 1);
    D_800CCC16 = 0;
    if (func_800670B0_67CB0() >= 0) {
        HuPrcSleep(-1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010BC5C_31610C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010BE48_3162F8_name_49);

Process *func_8010C094_316544_name_49(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(func_8010BE48_3162F8_name_49, 0x4001, 0, 0x40);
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010C140_3165F0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010C4F0_3169A0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010C83C_316CEC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010CB68_317018_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010CFCC_31747C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010D544_3179F4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010D7B4_317C64_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010D9E8_317E98_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010DCFC_3181AC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010E370_318820_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010E5A4_318A54_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010EAB4_318F64_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010ECC4_319174_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F320_3197D0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F340_3197F0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F360_319810_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F380_319830_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F3A0_319850_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F3C0_319870_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F3E0_319890_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F400_3198B0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F56C_319A1C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F694_319B44_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F754_319C04_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F918_319DC8_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010F9A0_319E50_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010FC3C_31A0EC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010FE80_31A330_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8010FF2C_31A3DC_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80110188_31A638_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801101E0_31A690_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_8011056C_31AA1C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111300_31B7B0_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111588_31BA38_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111A78_31BF28_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111A94_31BF44_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111AB0_31BF60_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111ACC_31BF7C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111C64_31C114_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111C80_31C130_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111C9C_31C14C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111CB8_31C168_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111E50_31C300_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111E6C_31C31C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111E88_31C338_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111EA4_31C354_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111EC0_31C370_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80111EDC_31C38C_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_801125B0_31CA60_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80112604_31CAB4_name_49);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_49_name/30CCB0", func_80112828_31CCD8_name_49);

s32 func_80112BA4_31D054_name_49(void) {
    if (D_801146D8_31EB88_name_49 != 0) {
        D_801146D8_31EB88_name_49 = 0;
        return 2;
    }
    return func_80044800_45400(D_801146C0_31EB70_name_49) + 1;
}
