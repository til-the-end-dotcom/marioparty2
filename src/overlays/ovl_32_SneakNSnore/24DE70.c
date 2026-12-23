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
extern u8 D_80108469_253AD9_SneakNSnore;

void func_8003EE44_3FA44(HmfData *);
void func_8003EEA4_3FAA4(HmfData *);
void func_8003E4F4_3F0F4(s16, s32, s32);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80102800_24DE70_SneakNSnore);

void func_80102940_24DFB0_SneakNSnore(void) {
    s32 camIndex;

    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = -100.0f;
    D_8010274C_10334C.z = -100.0f;
    D_800FD474_FE074.x = -25.0f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_800FA610_FB210 = 1600.0f;
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(camIndex, 30.0f, 80.0f, 8000.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_32_SneakNSnore/24DE70", func_80102A54_24E0C4_SneakNSnore);

s16 func_80103994_24F004_SneakNSnore(s16 model, s32 dirAndFile) {
    void *data;
    s32 anim;
    s16 motion;
    s16 idx;

    if (D_80108468_253AD8_SneakNSnore != 0xFF) {
        func_8003E888_3F488(D_80108468_253AD8_SneakNSnore);
        func_8003E888_3F488(D_80108469_253AD9_SneakNSnore);
    }
    data = DataRead(dirAndFile);
    anim = func_8003D8F0_3E4F0(D_800FC834_FD434[model].hmf, data, 0, "c165n_4_DEF");
    D_80108469_253AD9_SneakNSnore = anim;
    idx = anim;
    func_8003E4F4_3F0F4(idx, 1, 1);
    DataClose(data);
    motion = D_800FD7F8_FE3F8[idx].unk00;
    D_80108468_253AD8_SneakNSnore = func_8003DBE8_3E7E8(D_800FC834_FD434[model].hmf, anim, 0, "c165n_4_DEF");
    func_80029A8C_2A68C(model);
    return motion;
}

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
