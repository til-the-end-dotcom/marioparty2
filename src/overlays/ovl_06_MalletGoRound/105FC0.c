#include "common.h"
#include "game/mgplayer.h"
#include "types.h"

extern s8 D_80108490_10BC50_MalletGoRound;

void func_8002C628_2D228(s16, s16, const char *);
u32 func_800A4890_A5490(void);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108510_10BCD0_MalletGoRound);

extern s32 D_801084A8_10BC68_MalletGoRound;

s32 func_801054D4_108C94_MalletGoRound(u32 seed);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80102800_105FC0_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80102C14_1063D4_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80102CAC_10646C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801037B0_106F70_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80103DB4_107574_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80103E7C_10763C_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80103F78_107738_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108530_10BCF0_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108544_10BD04_MalletGoRound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", D_80108558_10BD18_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801042D4_107A94_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80104BC8_108388_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_801050B0_108870_MalletGoRound);

void func_801050F0_1088B0_MalletGoRound(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        if (D_80108490_10BC50_MalletGoRound == 0) {
            InitFadeOut(0, 20);
            D_80108490_10BC50_MalletGoRound = 1;
        } else if (func_8008F618_90218() == 0) {
            func_800794A8_7A0A8(40);
            func_80069770_6A370();
            omOvlReturnEx(1);
        }
    }
}

s32 func_80105168_108928_MalletGoRound(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;
    MgPlayerData *otherWork = other->data;

    if (!(otherWork->unk50 & 0x20)) {
        return FALSE;
    }
    if (otherWork->unk50 & 0x10) {
        return FALSE;
    }
    if (work->unk50 & 0x10) {
        return FALSE;
    }
    work->unk50 |= 0x10;
    otherWork->unk50 |= 0x10;
    work->unkC8 = other;
    func_8002C628_2D228(other->model[0], obj->model[0], "item_hook");
    func_800298A4_2A4A4(other->model[0], 0x4000, 0x4000);
    work->unkB4 = otherWork->unk74;
    return TRUE;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105224_1089E4_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105284_108A44_MalletGoRound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_06_MalletGoRound/105FC0", func_80105308_108AC8_MalletGoRound);

s32 func_801054D4_108C94_MalletGoRound(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= func_800A4890_A5490();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

void func_801055A8_108D68_MalletGoRound(void) {
    D_801084A8_10BC68_MalletGoRound = func_801054D4_108C94_MalletGoRound(D_801084A8_10BC68_MalletGoRound);
}

u16 func_801055D0_108D90_MalletGoRound(s32 arg0, s32 arg1, u8 arg2) {
    s32 temp_s0;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s0 = func_80020EBC_21ABC(temp_v0, arg1, arg2);
    HuMemMemoryFreePerm(temp_v0);
    return temp_s0;
}
