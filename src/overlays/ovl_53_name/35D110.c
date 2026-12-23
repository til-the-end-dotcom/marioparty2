#include "common.h"
#include "types.h"

void func_800615F0_621F0(s32 arg0);
s32 func_80060210_60E10(s32 arg0);

extern s32 D_80105DC4_3606D4_name_53;
extern s32 D_80105DC8_3606D8_name_53;
extern s16 D_80105DBA_3606CA_name_53;
extern s16 D_80105DBC_3606CC_name_53;
extern u32 D_800FDC6C_FE86C;
extern u32 D_80105C70_360580_name_53;
extern s16 D_80105DD2_3606E2_name_53;
extern s16 D_80105D70_360680_name_53[5][5];
extern omObjData *D_80105DA8_3606B8_name_53;
extern s16 D_80105DAC_3606BC_name_53[2];
extern s16 D_80105DB0_3606C0_name_53;
extern s16 D_80105DB4_3606C4_name_53;
extern s16 D_80105DB2_3606C2_name_53;
extern s16 D_80105DB8_3606C8_name_53;
extern s16 D_80105DB6_3606C6_name_53;
extern s16 D_80105D6A_36067A_name_53;
extern u8 D_80105B88_360498_name_53;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102800_35D110_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102A08_35D318_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102D28_35D638_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102D54_35D664_name_53);

void func_80102E84_35D794_name_53(void) {
    if (D_800FDC6C_FE86C >= (D_80105C70_360580_name_53 + 4)) {
        func_8007959C_7A19C(0x324);
        D_80105C70_360580_name_53 = D_800FDC6C_FE86C;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80102ED0_35D7E0_name_53);

s32 func_80103ECC_35E7DC_name_53(void) {
    return D_80105DC4_3606D4_name_53;
}

s32 func_80103ED8_35E7E8_name_53(void) {
    return D_80105DC8_3606D8_name_53;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80103EE4_35E7F4_name_53);

void func_80103F00_35E810_name_53(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80105D70_360680_name_53); i++) {
        D_80105D70_360680_name_53[i][0] = -1;
    }

    D_80105DA8_3606B8_name_53 = NULL;

    for (i = 0; i < ARRAY_COUNT(D_80105DAC_3606BC_name_53); i++) {
        D_80105DAC_3606BC_name_53[i] = -1;
    }

    D_80105DB0_3606C0_name_53 = -1;
    D_80105DB4_3606C4_name_53 = -1;
    D_80105DB2_3606C2_name_53 = -1;
    D_80105DB8_3606C8_name_53 = -1;
    D_80105DB6_3606C6_name_53 = -1;
    D_80105DBC_3606CC_name_53 = -1;
    D_80105DBA_3606CA_name_53 = -1;
    D_80105DC4_3606D4_name_53 = -1;
    D_80105D6A_36067A_name_53 = -1;
}

void func_80103FB8_35E8C8_name_53(void) {
    if (D_80105DBA_3606CA_name_53 != -1) {
        SprKill(D_80105DBA_3606CA_name_53);
        D_80105DBA_3606CA_name_53 = -1;
    }
    if (D_80105DBC_3606CC_name_53 != -1) {
        SprAnimKill(D_80105DBC_3606CC_name_53);
        D_80105DBC_3606CC_name_53 = -1;
    }
}

void func_8010401C_35E92C_name_53(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80105D70_360680_name_53); i++) {
        s16 *temp = D_80105D70_360680_name_53[i];
        if (temp[0] != -1) {
            func_8008CCA8_8D8A8(temp[0]);
            temp[0] = -1;
        }
    }

    if (D_80105D6A_36067A_name_53 != -1) {
        func_8008CCA8_8D8A8(D_80105D6A_36067A_name_53);
        D_80105D6A_36067A_name_53 = -1;
    }

    if (D_80105DA8_3606B8_name_53 != NULL) {
        omDelObj(D_80105DA8_3606B8_name_53);
        D_80105DA8_3606B8_name_53 = NULL;
    }

    if (D_80105DB6_3606C6_name_53 != -1) {
        SprKill(D_80105DB6_3606C6_name_53);
        D_80105DB6_3606C6_name_53 = -1;
    }

    if (D_80105DB8_3606C8_name_53 != -1) {
        SprAnimKill(D_80105DB8_3606C8_name_53);
        D_80105DB8_3606C8_name_53 = -1;
    }

    if (D_80105DB2_3606C2_name_53 != -1) {
        SprKill(D_80105DB2_3606C2_name_53);
        D_80105DB2_3606C2_name_53 = -1;
    }

    if (D_80105DB4_3606C4_name_53 != -1) {
        SprAnimKill(D_80105DB4_3606C4_name_53);
        D_80105DB4_3606C4_name_53 = -1;
    }

    for (i = 0; i < ARRAY_COUNT(D_80105DAC_3606BC_name_53); i++) {
        if (D_80105DAC_3606BC_name_53[i] != -1) {
            SprKill(D_80105DAC_3606BC_name_53[i]);
            D_80105DAC_3606BC_name_53[i] = -1;
        }
    }

    if (D_80105DB0_3606C0_name_53 != -1) {
        SprAnimKill(D_80105DB0_3606C0_name_53);
        D_80105DB0_3606C0_name_53 = -1;
    }

    func_80103FB8_35E8C8_name_53();
}

void func_801041E4_35EAF4_name_53(void) {
    void *data;
    s32 i;

    if (D_80105DB6_3606C6_name_53 == -1) {
        D_80105DB6_3606C6_name_53 = SprCreate(1, 5);
        data = DataRead(0xA0019);
        D_80105DB8_3606C8_name_53 = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_80105DB6_3606C6_name_53, 0, D_80105DB8_3606C8_name_53, 0);
        SprPrioSet(D_80105DB6_3606C6_name_53, 0, 0x4770);
        SprAttrSet(D_80105DB6_3606C6_name_53, 0, 0x1000);
        SprPosSet(D_80105DB6_3606C6_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, D_80105D70_360680_name_53[0][2] + 50);
        func_80082450_83050(D_80105DB6_3606C6_name_53, 0, 0, 0, 0);
        D_80105DB2_3606C2_name_53 = SprCreate(1, 5);
        data = DataRead(0xA001C);
        D_80105DB4_3606C4_name_53 = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_80105DB2_3606C2_name_53, 0, D_80105DB4_3606C4_name_53, 0);
        SprPrioSet(D_80105DB2_3606C2_name_53, 0, 0x4770);
        SprAttrSet(D_80105DB2_3606C2_name_53, 0, 0x1000);
        SprPosSet(D_80105DB2_3606C2_name_53, 0, D_80105D70_360680_name_53[0][1] + 100, D_80105D70_360680_name_53[0][2] - 30);
        data = DataRead(0xA010D);
        D_80105DB0_3606C0_name_53 = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 2; i++) {
            D_80105DAC_3606BC_name_53[i] = SprCreate(1, 5);
            SprAnimSet(D_80105DAC_3606BC_name_53[i], 0, D_80105DB0_3606C0_name_53, 1);
            SprPrioSet(D_80105DAC_3606BC_name_53[i], 0, 0x4770);
            SprAttrSet(D_80105DAC_3606BC_name_53[i], 0, 0x1000);
            SprPosSet(D_80105DAC_3606BC_name_53[i], 0, D_80105D70_360680_name_53[0][1] + i * 200, D_80105D70_360680_name_53[0][2] - 40);
            func_80082450_83050(D_80105DAC_3606BC_name_53[i], 0, 0xFF, 0, 0);
        }
    }
}

void func_801044A8_35EDB8_name_53(void) {
    void *temp_v0;

    if (D_80105DBA_3606CA_name_53 == -1) {
        D_80105DBA_3606CA_name_53 = SprCreate(1, 5);
        temp_v0 = DataRead(0xA001D);
        D_80105DBC_3606CC_name_53 = SprAnimRead(temp_v0);
        DataClose(temp_v0);
        SprAnimSet(D_80105DBA_3606CA_name_53, 0, D_80105DBC_3606CC_name_53, 0);
        SprPrioSet(D_80105DBA_3606CA_name_53, 0, 0x100);
        SprAttrSet(D_80105DBA_3606CA_name_53, 0, 0x1000);
        SprPosSet(D_80105DBA_3606CA_name_53, 0, 0x32, D_80105B88_360498_name_53);
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_53_name/35D110", D_80105D58_360668_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104570_35EE80_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104A30_35F340_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104A40_35F350_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104AEC_35F3FC_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80104D6C_35F67C_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105088_35F998_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105150_35FA60_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_8010565C_35FF6C_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105870_360180_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105948_360258_name_53);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_53_name/35D110", func_80105A10_360320_name_53);

void func_80105B24_360434_name_53(void) {
    func_800615F0_621F0(D_80105DD2_3606E2_name_53);
    func_80060210_60E10(0x18);
    func_800615F0_621F0(-1);
    HuPrcSleep(20);
}
