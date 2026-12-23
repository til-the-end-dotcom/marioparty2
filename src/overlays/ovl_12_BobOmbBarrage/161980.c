#include "common.h"
#include "types.h"

typedef struct StormChasersCCC0 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ omObjData *unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} StormChasersCCC0;

typedef struct UnkPair {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
} UnkPair;

extern StormChasersCCC0 D_80109378_167698_BobOmbBarrage;
extern UnkPair D_80109320_167640_BobOmbBarrage[4];
extern s32 D_8010A1C4_1684E4_BobOmbBarrage;

void func_80103DE4_162104_BobOmbBarrage(omObjData *);
void func_80103DDC_1620FC_BobOmbBarrage(omObjData *object);
void func_8010868C_1669AC_BobOmbBarrage(void *ptr);
void func_80108998_166CB8_BobOmbBarrage(void *ptr);

void func_80103660_161980_BobOmbBarrage(void) {
    s32 i;

    D_8010A1C4_1684E4_BobOmbBarrage = 0;
    for (i = 0; i < 4; i++) {
        D_80109320_167640_BobOmbBarrage[i].unk04 = 0;
        D_80109320_167640_BobOmbBarrage[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801036A0_1619C0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801036F0_161A10_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80103D58_162078_BobOmbBarrage);

void func_80103DDC_1620FC_BobOmbBarrage(omObjData *obj) {
}

void func_80103DE4_162104_BobOmbBarrage(omObjData *arg0) {
    arg0->func = func_80103DDC_1620FC_BobOmbBarrage;
}

omObjData *func_80103DF4_162114_BobOmbBarrage(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, func_80103DE4_162104_BobOmbBarrage);

    func_80103DE4_162104_BobOmbBarrage(obj);
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80103E40_162160_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80103E9C_1621BC_BobOmbBarrage);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", D_801090FC_16741C_BobOmbBarrage);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", D_80109108_167428_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80104778_162A98_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80104850_162B70_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801049E0_162D00_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_8010561C_16393C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801056D4_1639F4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80105754_163A74_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80105964_163C84_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801059E4_163D04_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80106150_164470_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_8010684C_164B6C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80107700_165A20_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108114_166434_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108308_166628_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108414_166734_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801084A4_1667C4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801084E0_166800_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801085DC_1668FC_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_8010868C_1669AC_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108844_166B64_BobOmbBarrage);

void func_80108998_166CB8_BobOmbBarrage(void *ptr) {
    func_8010868C_1669AC_BobOmbBarrage(ptr);
}

void func_801089B4_166CD4_BobOmbBarrage(void) {
    D_80109378_167698_BobOmbBarrage.unk00 = -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801089C4_166CE4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_801089E4_166D04_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108AB0_166DD0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108AD4_166DF4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108B80_166EA0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108BCC_166EEC_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/161980", func_80108D24_167044_BobOmbBarrage);
