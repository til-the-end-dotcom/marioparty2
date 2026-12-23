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

extern s16 D_80111974_2A6C44_name_3E[];
extern s16 D_80111984_2A6C54_name_3E[];
extern s16 D_80111A30_2A6D00_name_3E[][2];
extern s16 D_80111A54_2A6D24_name_3E[];
extern s32 D_80111A64_2A6D34_name_3E;
extern s32 D_80111AF8_2A6DC8_name_3E[];
extern s32 D_80111B1C_2A6DEC_name_3E[];
extern s32 D_80111B40_2A6E10_name_3E[];
extern s16 D_80111B8C_2A6E5C_name_3E;
extern s8 D_801122E0_2A75B0_name_3E[][5];
extern u8 D_801134A0_2A8770_name_3E[];
extern s32 D_801134C4_2A8794_name_3E;
extern Object *D_8011371C_2A89EC_name_3E;
extern Object *D_80113720_2A89F0_name_3E[];
extern Object *D_8011377C_2A8A4C_name_3E[];
extern s32 D_801138B4_2A8B84_name_3E;
extern u8 *D_801138B8_2A8B88_name_3E;
extern Object *D_800F64C8_F70C8;

void func_80105C50_29AF20_name_3E(s16 arg0);
void func_80106518_29B7E8_name_3E(void);
void func_8010CCD4_2A1FA4_name_3E(void);
void func_8005B338_5BF38(Object **arg0);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102800_297AD0_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102830_297B00_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010285C_297B2C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102A44_297D14_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102AB0_297D80_name_3E);

void func_80102B54_297E24_name_3E(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < 7; i++) {
        _SetFlag(D_80111974_2A6C44_name_3E[i]);
    }
    func_8005521C_55E1C(D_80111984_2A6C54_name_3E[system->star_spawn_indices[system->unk_0A]], 14);
    _ClearFlag(D_80111974_2A6C44_name_3E[system->star_spawn_indices[system->unk_0A]]);
    if (system->unk_1C != -1) {
        func_8005521C_55E1C(D_80111984_2A6C54_name_3E[system->unk_1C], 15);
        func_800509C4_515C4(D_80111984_2A6C54_name_3E[system->unk_1C]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102C3C_297F0C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102D28_297FF8_name_3E);

void func_80102F4C_29821C_name_3E(Object **arg0) {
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80102FFC_2982CC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103548_298818_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103968_298C38_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801039E4_298CB4_name_3E);

void func_80103A64_298D34_name_3E(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

void func_80103AF4_298DC4_name_3E(void) {
    D_800FA198_FAD98 = 1;
    D_800FC734_FD334 = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    func_80067C6C_6886C(gPlayers[GwSystem.current_player_index].port);
    D_800FA198_FAD98 = 0;
    D_800FC734_FD334 = 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103B70_298E40_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103BC4_298E94_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103C94_298F64_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103CF4_298FC4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80103FB0_299280_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801041D4_2994A4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80104380_299650_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801045C0_299890_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80104778_299A48_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80104F7C_29A24C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010537C_29A64C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105630_29A900_name_3E);

void func_801058A4_29AB74_name_3E(void) {
    GwSystem.current_board_index = 0;
    omInitObjMan(10, 0);
    omOvlGotoEx(0x3D, 0, 0x192);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801058DC_29ABAC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105974_29AC44_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105B9C_29AE6C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105C24_29AEF4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105C50_29AF20_name_3E);

void func_80105D54_29B024_name_3E(void) {
    s32 i;

    D_8011371C_2A89EC_name_3E = NULL;
    for (i = 0; i < 7; i++) {
        D_80113720_2A89F0_name_3E[i] = NULL;
        if (_CheckFlag(D_80111A54_2A6D24_name_3E[i]) == 0) {
            func_80105C50_29AF20_name_3E(i);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105DDC_29B0AC_name_3E);

void func_80105EC4_29B194_name_3E(void) {
    if (D_800F64C8_F70C8 != NULL) {
        func_8004430C_44F0C(D_800F64C8_F70C8);
    }
    if (D_80111A64_2A6D34_name_3E != -1) {
        func_80041B40_42740(D_80111A64_2A6D34_name_3E);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80105F0C_29B1DC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010602C_29B2FC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010608C_29B35C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106188_29B458_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801062F4_29B5C4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010635C_29B62C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801064B8_29B788_name_3E);

void func_80106518_29B7E8_name_3E(void) {
    HuPrcSleep(D_80111B40_2A6E10_name_3E[GwSystem.current_board_index]);
    func_8007959C_7A19C(D_80111B1C_2A6DEC_name_3E[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

void func_80106574_29B844_name_3E(s32 arg0) {
    func_80029E80_2AA80(D_8011377C_2A8A4C_name_3E[arg0]->omObj1->model[0], 5, 0);
    if (D_80111AF8_2A6DC8_name_3E[GwSystem.current_board_index] != -1) {
        func_8007959C_7A19C(D_80111AF8_2A6DC8_name_3E[GwSystem.current_board_index]);
    }
    if (D_80111B1C_2A6DEC_name_3E[GwSystem.current_board_index] != -1) {
        omAddPrcObj(func_80106518_29B7E8_name_3E, 0x1000, 0, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106618_29B8E8_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106684_29B954_name_3E);

void func_801066FC_29B9CC_name_3E(void) {
    func_80041B60_42760(9, &GetSpaceData(D_80111B8C_2A6E5C_name_3E)->coords, D_80111A30_2A6D00_name_3E[0][0], D_80111A30_2A6D00_name_3E[0][1]);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106738_29BA08_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106944_29BC14_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801069C8_29BC98_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106B08_29BDD8_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106C44_29BF14_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106D78_29C048_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106DCC_29C09C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80106FE0_29C2B0_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801075F8_29C8C8_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80107C54_29CF24_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80107D6C_29D03C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80107E84_29D154_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80107F9C_29D26C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801080B4_29D384_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801081CC_29D49C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108424_29D6F4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010871C_29D9EC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108A14_29DCE4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108A38_29DD08_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108A5C_29DD2C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108A80_29DD50_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108AA4_29DD74_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108AC8_29DD98_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108AEC_29DDBC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108B10_29DDE0_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108B34_29DE04_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108B58_29DE28_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108B7C_29DE4C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108BA0_29DE70_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108BC4_29DE94_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108BE8_29DEB8_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108C0C_29DEDC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80108E0C_29E0DC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010964C_29E91C_name_3E);

s32 func_80109A78_29ED48_name_3E(s32 arg0) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801138B8_2A8B88_name_3E[i] != 0) {
            if (D_801122E0_2A75B0_name_3E[D_801138B4_2A8B84_name_3E][i] == arg0) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80109AE4_29EDB4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80109B30_29EE00_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010A13C_29F40C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010A1DC_29F4AC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010A27C_29F54C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010AB58_29FE28_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010AB7C_29FE4C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010B8B8_2A0B88_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010BA0C_2A0CDC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010BA48_2A0D18_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010C44C_2A171C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010C468_2A1738_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010C484_2A1754_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010C5C4_2A1894_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010C6DC_2A19AC_name_3E);

void func_8010CA78_2A1D48_name_3E(void) {
    GW_SYSTEM *system = &GwSystem;

    D_800CCC16 = 1;
    func_800556F4_562F4(D_80111984_2A6C54_name_3E[system->star_spawn_indices[system->unk_0A]], 1);
    D_800CCC16 = 0;
    if (func_800670B0_67CB0() >= 0) {
        HuPrcSleep(-1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010CAE8_2A1DB8_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010CCD4_2A1FA4_name_3E);

Process *func_8010CF20_2A21F0_name_3E(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(func_8010CCD4_2A1FA4_name_3E, 0x4001, 0, 0x40);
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

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010CFCC_2A229C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010D37C_2A264C_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010D6C8_2A2998_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010D9F4_2A2CC4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010DE58_2A3128_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010E3D0_2A36A0_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010E640_2A3910_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010E874_2A3B44_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010EB88_2A3E58_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010F1FC_2A44CC_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010F430_2A4700_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010F940_2A4C10_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010FB50_2A4E20_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8010FD84_2A5054_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801104E0_2A57B0_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80110794_2A5A64_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80110F78_2A6248_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_801112E4_2A65B4_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_80111338_2A6608_name_3E);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3E_name/297AD0", func_8011155C_2A682C_name_3E);

s32 func_801118D8_2A6BA8_name_3E(void) {
    if (D_801134C4_2A8794_name_3E != 0) {
        D_801134C4_2A8794_name_3E = 0;
        return 2;
    }
    return func_80044800_45400(D_801134A0_2A8770_name_3E) + 1;
}
