#include "common.h"
#include "types.h"

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", D_8010B230_1B48C0_SkyPilots);

extern u16 D_8010B34C_1B49DC_SkyPilots[];

void func_80102D3C_1AC3CC_SkyPilots(void);
void func_8010608C_1AF71C_SkyPilots(s16, s16);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80102800_1ABE90_SkyPilots);

void func_80102D3C_1AC3CC_SkyPilots(void) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80102D68_1AC3F8_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80102EF0_1AC580_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010369C_1ACD2C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010394C_1ACFDC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80103A6C_1AD0FC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80103BC0_1AD250_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80103CA8_1AD338_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80103E34_1AD4C4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010413C_1AD7CC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80104454_1ADAE4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801044D4_1ADB64_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801044EC_1ADB7C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80104654_1ADCE4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010489C_1ADF2C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80104940_1ADFD0_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80104A4C_1AE0DC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80104C10_1AE2A0_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80104DC0_1AE450_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80105018_1AE6A8_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801051F0_1AE880_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80105258_1AE8E8_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801052C0_1AE950_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80105400_1AEA90_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80105548_1AEBD8_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010560C_1AEC9C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80105890_1AEF20_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801058EC_1AEF7C_SkyPilots);

void func_8010608C_1AF71C_SkyPilots(s16 index, s16 time) {
    s16 grp = D_8010B34C_1B49DC_SkyPilots[index];
    s16 digit;
    s16 rem;

    SprAttrReset(grp, 0, 0x8000);
    digit = time / 3600;
    func_800822A8_82EA8(grp, 0, digit, 0);
    func_8008225C_82E5C(grp, 0, 1);
    time = time - digit * 3600;
    SprAttrReset(grp, 1, 0x8000);
    func_800822A8_82EA8(grp, 1, 10, 0);
    func_8008225C_82E5C(grp, 1, 1);
    SprAttrReset(grp, 2, 0x8000);
    digit = time / 600;
    func_800822A8_82EA8(grp, 2, digit, 0);
    func_8008225C_82E5C(grp, 2, 1);
    time -= digit * 600;
    digit = time / 60;
    rem = digit;
    SprAttrReset(grp, 3, 0x8000);
    func_800822A8_82EA8(grp, 3, rem, 0);
    func_8008225C_82E5C(grp, 3, 1);
    rem = time * 100 / 60 - digit * 100;
    SprAttrReset(grp, 4, 0x8000);
    func_800822A8_82EA8(grp, 4, 11, 0);
    func_8008225C_82E5C(grp, 4, 1);
    SprAttrReset(grp, 5, 0x8000);
    digit = rem / 10;
    func_800822A8_82EA8(grp, 5, digit, 0);
    func_8008225C_82E5C(grp, 5, 1);
    digit = rem % 10;
    SprAttrReset(grp, 6, 0x8000);
    func_800822A8_82EA8(grp, 6, digit, 0);
    func_8008225C_82E5C(grp, 6, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80106384_1AFA14_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801063C4_1AFA54_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010641C_1AFAAC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801065CC_1AFC5C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010677C_1AFE0C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80106810_1AFEA0_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80106A7C_1B010C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80106CD0_1B0360_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80106E98_1B0528_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80107074_1B0704_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801073A8_1B0A38_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801076E8_1B0D78_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80107EAC_1B153C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801083CC_1B1A5C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801084E4_1B1B74_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010890C_1B1F9C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80108A00_1B2090_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80108A90_1B2120_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80108C24_1B22B4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80108DB4_1B2444_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80108ECC_1B255C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010916C_1B27FC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_801092F8_1B2988_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80109878_1B2F08_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_80109BBC_1B324C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A024_1B36B4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A0BC_1B374C_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A154_1B37E4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A1F4_1B3884_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A294_1B3924_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A340_1B39D0_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A364_1B39F4_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A53C_1B3BCC_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A6C0_1B3D50_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A768_1B3DF8_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010A8F4_1B3F84_SkyPilots);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_SkyPilots/1ABE90", func_8010AB84_1B4214_SkyPilots);
