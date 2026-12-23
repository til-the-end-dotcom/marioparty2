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

extern StormChasersCCC0 D_801092C0_1675E0_BobOmbBarrage;
extern Process *D_80109310_167630_BobOmbBarrage;
extern s32 *D_80109318_167638_BobOmbBarrage;
extern Process *D_8010931C_16763C_BobOmbBarrage;
extern StormChasersCCC0 D_80109378_167698_BobOmbBarrage;

void func_8010281C_160B3C_BobOmbBarrage(void *ptr);
void func_80102800_160B20_BobOmbBarrage(void *ptr);
Process* func_801035B4_1618D4_BobOmbBarrage();
void func_801035F8_161918_BobOmbBarrage(s32*);
Process* func_80103604_161924_BobOmbBarrage();
Process* func_8010364C_16196C_BobOmbBarrage();
void func_80103DE4_162104_BobOmbBarrage(omObjData *);
void func_80103DDC_1620FC_BobOmbBarrage(omObjData *object);
void func_8010868C_1669AC_BobOmbBarrage(void *ptr);
void func_80108998_166CB8_BobOmbBarrage(void *ptr);

void func_80102800_160B20_BobOmbBarrage(void *ptr) {
    func_8010281C_160B3C_BobOmbBarrage(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010281C_160B3C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801028F0_160C10_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102B2C_160E4C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102B50_160E70_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102C04_160F24_BobOmbBarrage);

void func_80102C64_160F84_BobOmbBarrage(void) {
    D_801092C0_1675E0_BobOmbBarrage.unk00 = -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102C74_160F94_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102D94_1610B4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102DA0_1610C0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102E14_161134_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102E60_161180_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102E78_161198_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80102EC8_1611E8_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801033A8_1616C8_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801033F4_161714_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010340C_16172C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010359C_1618BC_BobOmbBarrage);

Process *func_801035B4_1618D4_BobOmbBarrage() {
    return D_80109310_167630_BobOmbBarrage;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801035C0_1618E0_BobOmbBarrage);

/* Set pointer to swapchain task's ucode addresses */
void func_801035F8_161918_BobOmbBarrage(s32 *uCodeAdresses) {
    D_80109318_167638_BobOmbBarrage = uCodeAdresses;
}

Process *func_80103604_161924_BobOmbBarrage() {
    return D_80109318_167638_BobOmbBarrage;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103610_161930_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103628_161948_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010364C_16196C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103660_161980_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801036A0_1619C0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801036F0_161A10_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103D58_162078_BobOmbBarrage);

void func_80103DDC_1620FC_BobOmbBarrage(omObjData *obj) {
}

void func_80103DE4_162104_BobOmbBarrage(omObjData *arg0) {
    arg0->func = func_80103DDC_1620FC_BobOmbBarrage;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103DF4_162114_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103E40_162160_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80103E9C_1621BC_BobOmbBarrage);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", D_801090FC_16741C_BobOmbBarrage);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", D_80109108_167428_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80104778_162A98_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80104850_162B70_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801049E0_162D00_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010561C_16393C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801056D4_1639F4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80105754_163A74_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80105964_163C84_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801059E4_163D04_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80106150_164470_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010684C_164B6C_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80107700_165A20_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108114_166434_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108308_166628_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108414_166734_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801084A4_1667C4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801084E0_166800_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801085DC_1668FC_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010868C_1669AC_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108844_166B64_BobOmbBarrage);

void func_80108998_166CB8_BobOmbBarrage(void *ptr) {
    func_8010868C_1669AC_BobOmbBarrage(ptr);
}

void func_801089B4_166CD4_BobOmbBarrage(void) {
    D_80109378_167698_BobOmbBarrage.unk00 = -1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801089C4_166CE4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_801089E4_166D04_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108AB0_166DD0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108AD4_166DF4_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108B80_166EA0_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108BCC_166EEC_BobOmbBarrage);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_80108D24_167044_BobOmbBarrage);
