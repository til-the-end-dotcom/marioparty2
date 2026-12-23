#include "common.h"

typedef struct UnkStruct_800D1714 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ char unk08[2];
    /* 0x0A */ u8 unk0A;
} UnkStruct_800D1714;

extern UnkStruct_800D1714 *D_800FD7F8_FE3F8;
extern u8 D_80108468_253AD8_SneakNSnore;

void func_8003EE44_3FA44(HmfData *);
void func_8003EEA4_3FAA4(HmfData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80102800_24DE70_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80102940_24DFB0_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80102A54_24E0C4_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80103994_24F004_SneakNSnore);

void func_80103AC8_24F138_SneakNSnore(s16 model, s16 motion) {
    UnkStruct_800D1714 *work;

    if (D_80108468_253AD8_SneakNSnore != 0xFF) {
        if (motion == -1) {
            func_8003EE44_3FA44(D_800FC834_FD434[model].hmf);
        } else {
            func_8003EEA4_3FAA4(D_800FC834_FD434[model].hmf);
            work = &D_800FD7F8_FE3F8[D_80108468_253AD8_SneakNSnore];
            work->unk00 = motion;
            work->unk04 = 0;
            work->unk0A = 0;
            work->unk06 = 0;
            work->unk02 = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80103B98_24F208_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80104218_24F888_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80105574_250BE4_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_801055AC_250C1C_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80105D78_2513E8_SneakNSnore);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80105E18_251488_SneakNSnore);

void func_80105F58_2515C8_SneakNSnore(Vec *out, Vec *from, Vec *to) {
    f32 length;

    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    length = out->x * out->x + out->y * out->y;
    length = func_800B1830_B2430(length + out->z * out->z);
    if (length != 0.0f) {
        out->x /= length;
        out->y /= length;
        out->z /= length;
    }
}
