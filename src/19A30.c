#include "common.h"

typedef struct UnkC1F0 {
    char unk_00[0x18];
} UnkC1F0;

extern u8 D_800C99C1_CA5C1;
extern s32 D_800FA5B8_FB1B8;
extern UnkC1F0 D_800FC8F8_FD4F8[];

void func_8002E544_2F144(void *, struct HmfModel *);
extern u8 D_800C99C0_CA5C0;

void func_80018E30_19A30(s32 arg0) {
    D_800C99C0_CA5C0 = arg0;
    func_80020070_20C70(D_800C99C0_CA5C0);
    D_800C9B80_CA780[0].fov = 45.0f;
    D_800C99C1_CA5C1 = 0;
}

s32 func_80018E78_19A78(void) {
    s32 temp_s0;

    temp_s0 = D_800C99C1_CA5C1;
    func_80020718_21318(D_800C99C1_CA5C1, &func_8002E544_2F144, &D_800FA5B8_FB1B8);
    D_800C99C1_CA5C1++;
    return temp_s0;
}

void func_80018ED0_19AD0(s32 arg0) {
    s32 i;

    D_800C99C0_CA5C0 = arg0;
    func_80020070_20C70(D_800C99C0_CA5C0);

    for (i = 0; i < D_800C99C0_CA5C0; i++) {
        D_800C9B80_CA780[i].fov = 45.0f;
    }

    D_800C99C1_CA5C1 = 0;
}

s32 func_80018F58_19B58(s32 arg0) {
    s32 i;

    for (i = 0; i < arg0; i++) {
        func_80020718_21318(i, &func_8002E544_2F144, &D_800FC8F8_FD4F8[i]);
        D_800C99C1_CA5C1++;
    }

    return D_800C99C1_CA5C1;
}
