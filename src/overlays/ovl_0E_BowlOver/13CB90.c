#include "common.h"
#include "game/mgplayer.h"
#include "types.h"

extern s8 D_80109A20_143DB0_BowlOver;

void func_8002C628_2D228(s16, s16, const char *);
u32 func_800A4890_A5490(void);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", D_80109AC0_143E50_BowlOver);

extern s32 D_80109A3C_143DCC_BowlOver;

s32 func_80106E8C_14121C_BowlOver(u32 seed);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80102800_13CB90_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80102E04_13D194_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801040A0_13E430_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801041CC_13E55C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801042F0_13E680_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", D_80109B5C_143EEC_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_8010487C_13EC0C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80104D78_13F108_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801051B4_13F544_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80105974_13FD04_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80105AFC_13FE8C_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80105D14_1400A4_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80105EE4_140274_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801063D0_140760_BowlOver);

void func_80106450_1407E0_BowlOver(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        if (D_80109A20_143DB0_BowlOver == 0) {
            InitFadeOut(0, 20);
            D_80109A20_143DB0_BowlOver = 1;
        } else if (func_8008F618_90218() == 0) {
            func_800794A8_7A0A8(40);
            func_80069770_6A370();
            omOvlReturnEx(1);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801064C8_140858_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_8010655C_1408EC_BowlOver);

s32 func_80106648_1409D8_BowlOver(omObjData *obj, omObjData *other) {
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

/* start of a constant table; no code reads these three values */
const f32 D_80109BA4_143F34_BowlOver[] = { 259.2260132f, -281.0872498f, -354.0884399f };

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80106704_140A94_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801068D0_140C60_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_801069D0_140D60_BowlOver);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", D_80109BB4_143F44_BowlOver);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0E_BowlOver/13CB90", func_80106C94_141024_BowlOver);

s32 func_80106E8C_14121C_BowlOver(u32 seed) {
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

void func_80106F60_1412F0_BowlOver(void) {
    D_80109A3C_143DCC_BowlOver = func_80106E8C_14121C_BowlOver(D_80109A3C_143DCC_BowlOver);
}
