#include "common.h"
#include "game/board.h"

void func_80102880_328AB0_RulesLand(s32 arg0, s32 arg1);
void func_80103590_3297C0_RulesLand(void);
void func_80103438_329668_RulesLand(void);
void func_80103294_3294C4_RulesLand(void);
void func_801033E4_329614_RulesLand(omObjData *);
void func_80103330_329560_RulesLand(omObjData *);
void func_8005321C_53E1C(f32, f32);
u16 func_800445B8_451B8(Object *);

extern s16 D_80104006_32A236_RulesLand;
extern s8 D_80104004_32A234_RulesLand;
extern u8 D_01164160[];

void func_80102800_328A30_RulesLand(void) {
    D_80104004_32A234_RulesLand = GwSystem.current_board_index;
    omInitObjMan(0x32, 0xA);
    func_80103590_3297C0_RulesLand();
    func_80103438_329668_RulesLand();
    func_80088640_89240();
    omAddPrcObj(func_80103294_3294C4_RulesLand, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, func_801033E4_329614_RulesLand);
}

void func_80102880_328AB0_RulesLand(s32 arg0, s32 arg1) {
    GW_PLAYER *a;
    GW_PLAYER *b;
    void *temp;

    a = BoardPlayerGet(arg0);
    b = BoardPlayerGet(arg1);
    temp = HuMemMemoryAllocPerm(sizeof(GW_PLAYER));
    bcopy(a, temp, sizeof(GW_PLAYER));
    bcopy(b, a, sizeof(GW_PLAYER));
    bcopy(temp, b, sizeof(GW_PLAYER));
    HuMemMemoryFreePerm(temp);
}

void func_80102908_328B38_RulesLand(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (gPlayers[j].turn > gPlayers[j + 1].turn) {
                func_80102880_328AB0_RulesLand(j, j + 1);
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_801029AC_328BDC_RulesLand);

void func_80102A50_328C80_RulesLand(Object *obj) {
    obj->velocity.y = 20.0f;
    obj->velocity.z = -3.0f;
    func_80044494_45094(obj, 0, 0);
    HuPrcSleep(3);
    while (!func_800445B8_451B8(obj)) {
        HuPrcVSleep();
    }
    func_80044494_45094(obj, -1, 2);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80102AD4_328D04_RulesLand);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80103220_329450_RulesLand);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80103294_3294C4_RulesLand);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80103330_329560_RulesLand);

void func_801033E4_329614_RulesLand(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        func_8008F624_90224(255, 255, 255);
        InitFadeOut(2, 20);
        obj->func = func_80103330_329560_RulesLand;
    }
}

void func_80103438_329668_RulesLand(void) {
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80103464_329694_RulesLand);

void func_80103590_3297C0_RulesLand(void) {
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_80050E00_51A00(60);
    func_8005321C_53E1C(200.0f, 2500.0f);
}

void func_8010364C_32987C_RulesLand() {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80103670_3298A0_RulesLand);

void func_801036B0_3298E0_RulesLand(void) {
    func_8008E4D0_8F0D0(D_80104006_32A236_RulesLand, 1);
    func_8008E6AC_8F2AC(D_80104006_32A236_RulesLand);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_801036E0_329910_RulesLand);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_RulesLand/328A30", func_80103748_329978_RulesLand);
