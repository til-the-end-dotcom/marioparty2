#include "common.h"
#include "types.h"
#include "game/pause.h"

void func_80103E34_36CA54_name_56(omObjData *);
void func_80103E90_36CAB0_name_56(void);
void func_80103DB8_36C9D8_name_56(void);

extern u16 D_80103EC0_36CAE0_name_56;
extern Vec D_80104E80_36DAA0_name_56;

typedef struct CharMotion {
    /* 0x00 */ s32 current;
    /* 0x04 */ s32 previous;
} CharMotion;

extern s16 D_80103EC4_36CAE4_name_56[];
extern s16 D_80104214_36CE34_name_56;
extern s16 D_80104218_36CE38_name_56;
extern s32 D_80104E90_36DAB0_name_56[][3];
extern CharMotion D_80104ED8_36DAF8_name_56[];
void func_80102954_36B574_name_56(omObjData *);
void func_801038D4_36C4F4_name_56(omObjData *);
void func_80102A8C_36B6AC_name_56(omObjData *);
void func_801034E4_36C104_name_56(s16 set);
void func_80103778_36C398_name_56(s16);
void func_80072FDC_73BDC(void);
f32 func_8003B628_3C228(HmfModelData_Unk64_Unk8C_Struct *, u16, f32, f32, f32);

extern u16 D_8010163C_10223C[];
extern s32 D_800F8420_F9020;
extern u16 D_8010421A_36CE3A_name_56;
extern u8 D_8010421C_36CE3C_name_56;
extern u8 D_8010421E_36CE3E_name_56;
extern s16 D_80104216_36CE36_name_56;
extern u8 D_80103EC2_36CAE2_name_56;
extern char *D_80103ED0_36CAF0_name_56[];
extern char D_80104D80_36D9A0_name_56[];

extern s32 D_80104220_36CE40_name_56[];

void func_80102800_36B420_name_56(void) {
    func_80020070_20C70(1);
    func_8002D4D0_2E0D0(1);
    func_80020D20_21920(0x19);
    omInitObjMan(0x33, 0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    omAddObj(0x2710, 0, 0, -1, func_80103E34_36CA54_name_56);
    func_80026D28_27928(3);
    func_80026DAC_279AC(0, 0x78, 0x78, 0x78);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
    func_80026E00_27A00(1, -100.0f, 100.0f, 100.0f);
    func_80026DAC_279AC(2, 0, 0, 0);
    func_80026DAC_279AC(3, 0, 0, 0);
    func_80103DB8_36C9D8_name_56();
    omAddObj(0x7D0, 10, 10, -1, func_80102954_36B574_name_56);
    omAddObj(0x7D0, 0, 0, -1, func_801038D4_36C4F4_name_56);
    InitFadeIn(0, 0x10);
    func_80029708_2A308(1);
    func_80072FDC_73BDC();
}

void func_80102954_36B574_name_56(omObjData *obj) {
    s16 i;

    obj->model[0] = -1;
    for (i = 0; i < 6; i++) {
        D_80104E90_36DAB0_name_56[i][0] = D_80104E90_36DAB0_name_56[i][1] = D_80104E90_36DAB0_name_56[i][2] = D_80104ED8_36DAF8_name_56[i].current = D_80104ED8_36DAF8_name_56[i].previous = -1;
    }
    D_8010421A_36CE3A_name_56 = 0;
    func_801034E4_36C104_name_56(0);
    func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 0);
    func_80029E80_2AA80(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 2, 2);
    obj->func = func_80102A8C_36B6AC_name_56;
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104340_36CF60_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010434C_36CF6C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104358_36CF78_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104364_36CF84_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104370_36CF90_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010437C_36CF9C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104388_36CFA8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104394_36CFB4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043A0_36CFC0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043AC_36CFCC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043B8_36CFD8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043C4_36CFE4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043D0_36CFF0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043DC_36CFFC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043E8_36D008_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801043F4_36D014_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104400_36D020_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010440C_36D02C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104418_36D038_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104424_36D044_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104430_36D050_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010443C_36D05C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104448_36D068_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104454_36D074_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104460_36D080_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010446C_36D08C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104478_36D098_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104484_36D0A4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104490_36D0B0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010449C_36D0BC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044A8_36D0C8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044B4_36D0D4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044C0_36D0E0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044CC_36D0EC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044D8_36D0F8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044E4_36D104_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044F0_36D110_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801044FC_36D11C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104508_36D128_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104514_36D134_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104520_36D140_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010452C_36D14C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104538_36D158_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104544_36D164_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104550_36D170_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010455C_36D17C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104568_36D188_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104574_36D194_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104580_36D1A0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010458C_36D1AC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104598_36D1B8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045A4_36D1C4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045B0_36D1D0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045BC_36D1DC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045C8_36D1E8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045D4_36D1F4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045E0_36D200_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045EC_36D20C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801045F8_36D218_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104604_36D224_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104610_36D230_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010461C_36D23C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104628_36D248_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104634_36D254_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104640_36D260_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010464C_36D26C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104658_36D278_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104664_36D284_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104670_36D290_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010467C_36D29C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104688_36D2A8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104694_36D2B4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046A0_36D2C0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046AC_36D2CC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046B8_36D2D8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046C4_36D2E4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046D0_36D2F0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046DC_36D2FC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046E8_36D308_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801046F4_36D314_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104700_36D320_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010470C_36D32C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104718_36D338_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104724_36D344_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104730_36D350_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010473C_36D35C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104748_36D368_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104754_36D374_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104760_36D380_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010476C_36D38C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104778_36D398_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104784_36D3A4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104790_36D3B0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010479C_36D3BC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047A8_36D3C8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047B4_36D3D4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047C0_36D3E0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047CC_36D3EC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047D8_36D3F8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047E4_36D404_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047F0_36D410_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801047FC_36D41C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104808_36D428_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104814_36D434_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104820_36D440_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010482C_36D44C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104838_36D458_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104844_36D464_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104850_36D470_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010485C_36D47C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104868_36D488_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104874_36D494_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104880_36D4A0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010488C_36D4AC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104898_36D4B8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048A4_36D4C4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048B0_36D4D0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048BC_36D4DC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048C8_36D4E8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048D4_36D4F4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048E0_36D500_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048EC_36D50C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801048F8_36D518_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104904_36D524_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104910_36D530_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010491C_36D53C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104928_36D548_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104934_36D554_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104940_36D560_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010494C_36D56C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104958_36D578_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104964_36D584_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104970_36D590_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_8010497C_36D59C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104988_36D5A8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104994_36D5B4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049A0_36D5C0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049AC_36D5CC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049B8_36D5D8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049C4_36D5E4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049D0_36D5F0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049DC_36D5FC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049E8_36D608_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_801049F4_36D614_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A00_36D620_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A0C_36D62C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A18_36D638_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A24_36D644_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A30_36D650_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A3C_36D65C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A48_36D668_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A54_36D674_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A60_36D680_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A6C_36D68C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A78_36D698_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A84_36D6A4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A90_36D6B0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104A9C_36D6BC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AA8_36D6C8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AB4_36D6D4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AC0_36D6E0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104ACC_36D6EC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AD8_36D6F8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AE4_36D704_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AF0_36D710_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104AFC_36D71C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B08_36D728_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B14_36D734_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B20_36D740_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B2C_36D74C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B38_36D758_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B44_36D764_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B50_36D770_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B5C_36D77C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B68_36D788_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B74_36D794_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B80_36D7A0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B8C_36D7AC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104B98_36D7B8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BA4_36D7C4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BB0_36D7D0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BBC_36D7DC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BC8_36D7E8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BD4_36D7F4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BE0_36D800_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BEC_36D80C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104BF8_36D818_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C04_36D824_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C10_36D830_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C1C_36D83C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C28_36D848_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C34_36D854_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C40_36D860_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C4C_36D86C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C58_36D878_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C64_36D884_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C70_36D890_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C7C_36D89C_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C88_36D8A8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104C94_36D8B4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CA0_36D8C0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CAC_36D8CC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CB8_36D8D8_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CC4_36D8E4_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CD0_36D8F0_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CDC_36D8FC_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CE8_36D908_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104CF4_36D914_name_56);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_56_name/36B420", D_80104D00_36D920_name_56);

void func_80102A8C_36B6AC_name_56(omObjData *obj) {
    HmfModel *m;
    HmfModel *dst;
    s16 i;

    if (D_8010421E_36CE3E_name_56 != 0) {
        D_8010421E_36CE3E_name_56--;
        if (D_8010421E_36CE3E_name_56 == 0) {
            func_801034E4_36C104_name_56(D_8010421A_36CE3A_name_56);
            func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 0);
            func_80029E80_2AA80(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 2, 2);
        }
    }
    if ((u16)D_800FC9E0_FD5E0[0] & 0x8000) {
        D_80104216_36CE36_name_56++;
        if (D_80104216_36CE36_name_56 >= 209) {
            D_80104216_36CE36_name_56 = 0;
        }
        func_80103778_36C398_name_56(D_80104216_36CE36_name_56);
        func_800732B0_73EB0((D_80103EC4_36CAE4_name_56[D_80104214_36CE34_name_56] << 16) | D_80104216_36CE36_name_56);
    }
    if ((u16)D_800FC9E0_FD5E0[0] & 0x4000) {
        D_80104216_36CE36_name_56--;
        if (D_80104216_36CE36_name_56 < 0) {
            D_80104216_36CE36_name_56 = 208;
        }
        func_80103778_36C398_name_56(D_80104216_36CE36_name_56);
        func_800732B0_73EB0((D_80103EC4_36CAE4_name_56[D_80104214_36CE34_name_56] << 16) | D_80104216_36CE36_name_56);
    }
    if (D_8010163C_10223C[0] & 0x1000) {
        D_8010421C_36CE3C_name_56++;
    }
    if (D_8010163C_10223C[0] & 4) {
        func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 4);
        m = &D_800FC834_FD434[D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56]];
        D_80104218_36CE38_name_56++;
        if (D_80104218_36CE38_name_56 >= 3) {
            D_80104218_36CE38_name_56 = 0;
        }
        func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 0);
        dst = &D_800FC834_FD434[D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56]];
        dst->unk02 = m->unk02;
        dst->unk40 = m->unk40;
        dst->unk03 = m->unk03;
        dst->unk4C = m->unk4C;
        dst->unk05 = m->unk05;
        dst->unk04 = m->unk04;
    }
    if (D_8010163C_10223C[0] & 8) {
        for (i = 0; i < 6; i++) {
            if (D_80104E90_36DAB0_name_56[i][0] != -1) {
                func_800283DC_28FDC(D_80104E90_36DAB0_name_56[i][0]);
                func_800283DC_28FDC(D_80104E90_36DAB0_name_56[i][1]);
                func_800283DC_28FDC(D_80104E90_36DAB0_name_56[i][2]);
            }
        }
        D_8010421A_36CE3A_name_56++;
        if (D_8010421A_36CE3A_name_56 >= 4) {
            D_8010421A_36CE3A_name_56 = 0;
        }
        D_8010421E_36CE3E_name_56 = 5;
    }
    if (D_8010163C_10223C[0] & 2) {
        func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 4);
        D_80104214_36CE34_name_56++;
        if (D_80104214_36CE34_name_56 >= 6) {
            D_80104214_36CE34_name_56 = 0;
        }
        func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 0);
        func_8002C9C0_2D5C0(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], D_80104ED8_36DAF8_name_56[D_80104214_36CE34_name_56].current);
        func_80029E80_2AA80(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 2, 2);
        func_800732B0_73EB0((D_80103EC4_36CAE4_name_56[D_80104214_36CE34_name_56] << 16) | D_80104216_36CE36_name_56);
    }
    if (D_8010163C_10223C[0] & 1) {
        func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 4);
        D_80104214_36CE34_name_56--;
        if (D_80104214_36CE34_name_56 < 0) {
            D_80104214_36CE34_name_56 = 5;
        }
        func_800298A4_2A4A4(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 4, 0);
        func_8002C9C0_2D5C0(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], D_80104ED8_36DAF8_name_56[D_80104214_36CE34_name_56].current);
        func_80029E80_2AA80(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], 2, 2);
        func_800732B0_73EB0((D_80103EC4_36CAE4_name_56[D_80104214_36CE34_name_56] << 16) | D_80104216_36CE36_name_56);
    }
    if ((u16)D_800FC9E0_FD5E0[1] & 0xC000) {
        m = &D_800FC834_FD434[D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56]];
        if ((u16)D_800FC9E0_FD5E0[1] & 0x4000) {
            m->unk03 |= 4;
        }
        m->unk03 &= ~1;
        m->unk40 = func_8003B628_3C228((HmfModelData_Unk64_Unk8C_Struct *)&D_800F92B4_F9EB4[m->unk02], m->unk03, m->unk40, m->unk48, 2.0f * m->unk44);
        m->unk4C = func_8003B628_3C228((HmfModelData_Unk64_Unk8C_Struct *)&D_800F92B4_F9EB4[m->unk04], m->unk05, m->unk4C, m->unk54, 2.0f * m->unk50);
        m->unk03 = (m->unk03 & ~4) | 1;
    }
    if ((D_800F9D24_FA924[0] & 0x30) == 0x30) {
        D_80103EC0_36CAE0_name_56 = 1;
    }
    if (D_8010163C_10223C[1] & 0x1000) {
        D_80103EC2_36CAE2_name_56 = !D_80103EC2_36CAE2_name_56;
    }
    if (D_80103EC2_36CAE2_name_56 != 0) {
        m = &D_800FC834_FD434[D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56]];
        D_800F8420_F9020 = 15;
        sprintf(D_80104D80_36D9A0_name_56, "MOTIONNO.%3d <%s>", D_80104216_36CE36_name_56, D_80103ED0_36CAF0_name_56[D_80104216_36CE36_name_56]);
        DrawDebugText(24, 182, D_80104D80_36D9A0_name_56);
        sprintf(D_80104D80_36D9A0_name_56, "CENTER:%3.3f,%3.3f,%3.3f", D_8010274C_10334C.x, D_8010274C_10334C.y, D_8010274C_10334C.z);
        DrawDebugText(24, 190, D_80104D80_36D9A0_name_56);
        sprintf(D_80104D80_36D9A0_name_56, "ROTATE:%3.3f,%3.3f,%3.3f", D_800FD474_FE074.x, D_800FD474_FE074.y, D_800FD474_FE074.z);
        DrawDebugText(24, 198, D_80104D80_36D9A0_name_56);
        sprintf(D_80104D80_36D9A0_name_56, "ZOOM:  %3.3f", D_800FA610_FB210);
        DrawDebugText(24, 206, D_80104D80_36D9A0_name_56);
        sprintf(D_80104D80_36D9A0_name_56, "M_TIME:%d", (u16)(u32)m->unk40);
        DrawDebugText(24, 214, D_80104D80_36D9A0_name_56);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_56_name/36B420", func_801034E4_36C104_name_56);

void func_80103778_36C398_name_56(s16 arg0) {
    void *data;
    s16 i;

    for (i = 0; i < 6; i++) {
        if (D_80104ED8_36DAF8_name_56[i].previous != -1) {
            func_80039018_39C18(D_80104ED8_36DAF8_name_56[i].previous);
        }
        D_80104ED8_36DAF8_name_56[i].previous = D_80104ED8_36DAF8_name_56[i].current;
        data = DataReadTemp((D_80103EC4_36CAE4_name_56[i] << 16) | arg0);
        D_80104ED8_36DAF8_name_56[i].current = func_8002C8B8_2D4B8(data, 0);
        DataCloseTemp(data);
    }
    func_80029BF0_2A7F0(D_80104E90_36DAB0_name_56[D_80104214_36CE34_name_56][D_80104218_36CE38_name_56], D_80104ED8_36DAF8_name_56[D_80104214_36CE34_name_56].current, 0, 10, 2);
}

void func_801038D4_36C4F4_name_56(omObjData *obj) {
    f32 rx;
    f32 ry;
    f32 spd;
    f32 len;
    f32 s;

    if (D_800F9D24_FA924[0] & 0x1000) {
        func_80103DB8_36C9D8_name_56();
    }
    if (D_800F9D24_FA924[0] & 0x20) {
        D_800FA610_FB210 = (D_800F9D24_FA924[0] & 0x2000) ? D_800FA610_FB210 + 30.0f : D_800FA610_FB210 + 10.0f;
    }
    if ((D_800F9D24_FA924[0] & 0x10) && D_800FA610_FB210 - 10.0f != 0.0f) {
        D_800FA610_FB210 = (D_800F9D24_FA924[0] & 0x2000) ? D_800FA610_FB210 - 30.0f : D_800FA610_FB210 - 10.0f;
    }
    rx = D_80104E80_36DAA0_name_56.x;
    ry = D_80104E80_36DAA0_name_56.y;
    spd = (D_800F9D24_FA924[0] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800F870C_F930C[0] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    D_80104E80_36DAA0_name_56.y = ry;
    rx += (s8)(D_800FDC94_FE894[0] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    D_80104E80_36DAA0_name_56.x = rx;
    D_800FD474_FE074.x = (s16)rx;
    D_800FD474_FE074.y = (s16)D_80104E80_36DAA0_name_56.y;
    spd = (D_800F9D24_FA924[0] & 0x2000) ? 10.0f : 2.0f;
    if (D_800F9D24_FA924[0] & 0x800) {
        D_8010274C_10334C.x += func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx) * -spd;
        D_8010274C_10334C.y += func_800B7890_B8490(rx) * -spd;
        D_8010274C_10334C.z += func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx) * -spd;
    } else if (D_800F9D24_FA924[0] & 0x400) {
        D_8010274C_10334C.x += func_800B83C0_B8FC0(ry) * func_800B83C0_B8FC0(rx) * spd;
        D_8010274C_10334C.y += func_800B7890_B8490(rx) * spd;
        D_8010274C_10334C.z += func_800B7890_B8490(ry) * func_800B83C0_B8FC0(rx) * spd;
    } else if (D_800F9D24_FA924[0] & 0x200) {
        rx = D_800C9B80_CA780->pos.z - D_8010274C_10334C.z;
        s = -(D_800C9B80_CA780->pos.x - D_8010274C_10334C.x);
        len = 1.0f / func_800B1830_B2430(rx * rx + s * s);
        D_8010274C_10334C.x += rx * len * spd;
        D_8010274C_10334C.y += 0.0f;
        D_8010274C_10334C.z += s * len * spd;
    } else if (D_800F9D24_FA924[0] & 0x100) {
        rx = -(D_800C9B80_CA780->pos.z - D_8010274C_10334C.z);
        s = D_800C9B80_CA780->pos.x - D_8010274C_10334C.x;
        len = 1.0f / func_800B1830_B2430(rx * rx + s * s);
        D_8010274C_10334C.x += rx * len * spd;
        D_8010274C_10334C.y += 0.0f;
        D_8010274C_10334C.z += s * len * spd;
    }
}

void func_80103DB8_36C9D8_name_56(void) {
    D_80104E80_36DAA0_name_56.x = D_80104E80_36DAA0_name_56.y = D_80104E80_36DAA0_name_56.z = 0.0f;
    D_800FD474_FE074.x = D_800FD474_FE074.y = D_800FD474_FE074.z = 0.0f;
    D_800FA610_FB210 = 400.0f;
    D_8010274C_10334C.x = D_8010274C_10334C.z = 0.0f;
    D_8010274C_10334C.y = 64.0f;
    D_800C9B80_CA780->fov = 45.0f;
}

void func_80103E34_36CA54_name_56(omObjData *obj) {
    if (D_80103EC0_36CAE0_name_56 != 0 || D_801011FC_101DFC != 0) {
        InitFadeOut(0, 8);
        obj->func = (void *)func_80103E90_36CAB0_name_56;
        func_800794A8_7A0A8(60);
    }
}

void func_80103E90_36CAB0_name_56(void) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}
