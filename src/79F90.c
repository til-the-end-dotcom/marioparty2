#include "common.h"
#include "game/audio.h"
#include "game/gamework_data.h"
#include "game/vibrator.h"

typedef struct {
    /* 0x00 */ f32 *unk00;
    /* 0x04 */ f32 *unk04;
    /* 0x08 */ f32 *unk08;
    /* 0x0C */ f32 *unk0C;
    /* 0x10 */ u8 *unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s16 unk34;
} UnkStruct_800D6A40_5C;

typedef struct {
    /* 0x00 */ char unk00[0x50];
    /* 0x50 */ UnkStruct_800D6A40_5C *unk50;
} UnkStruct_800D6A40;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char unk0C[0x1D];
} UnkAudStruct;

void func_800155B8_161B8(s32, s16);
void func_80011354_11F54(s8);
void func_8001138C_11F8C(s16, s16);
void func_80015664_16264(s16, s16);
s32 func_80014B30_15730(s16, UnkAudStruct *);
void func_80015868_16468(s16);
s32 func_800153CC_15FCC(s16);
void func_80015710_16310(s16, s16);
s32 func_80015388_15F88(s16 arg0);
s32 func_80010E58_11A58(s32 arg0);
s32 func_80011430_12030(s32 arg0);
s32 func_80014B14_15714(s32 arg0);
void func_80015580_16180(s32 arg0);
s32 func_80011018_11C18(s32 arg0);

extern u16 D_8010163C_10223C[];
extern s16 D_800CD524_CE124;
extern u16 D_800CD526_CE126;
extern UnkStruct_800D6A40 *D_801026F0_1032F0;
extern s16 D_800CD530_CE130;
extern s8 D_801026F8_1032F8[];
extern s8 D_800FD3E4_FDFE4[];
extern s16 D_800F92D4_F9ED4[];
extern s16 D_800FA19C_FAD9C[];
extern s16 D_800F851C_F911C[];
extern u16 D_800CD520_CE120;
extern u16 D_800CD522_CE122;
extern s16 D_800E2140_E2D40[6];

void func_8000E3FC_EFFC(str800D5298 *);
extern u8 D_01750450[];
extern u8 D_0190A090[];
extern u8 D_01CBF410[];
extern str800D5298 D_80101100_101D00;
extern s16 D_800CD52A_CE12A;
extern s16 D_800CD52E_CE12E;

s16 PlayMusic(s16 musId) {
    if (D_800CD520_CE120 == 0) {
        return 0;
    }
    if (D_800CD524_CE124 == musId) {
        return 0;
    }
    func_80011128_11D28(D_800FA188_FAD88);
    D_800CD524_CE124 = musId;
    D_800CD526_CE126 |= 2;
    D_800CD526_CE126 &= ~(1 | 8);
    D_800FA188_FAD88 = func_80010E58_11A58(musId);
    return D_800FA188_FAD88;
}

s16 func_80079428_7A028(s16 arg0) {
    if (D_800CD520_CE120 == 0) {
        return 0;
    }
    return func_80010E58_11A58(arg0);
}

void func_80079464_7A064(void) {
    D_800CD524_CE124 = -1;
    func_80011128_11D28(D_800FA188_FAD88);
    D_800CD526_CE126 &= ~(2 | 8);
    D_800CD526_CE126 |= 1;
}

void func_800794A8_7A0A8(s16 speed) {
    D_800CD524_CE124 = -1;
    func_800114E8_120E8(D_800FA188_FAD88, speed);
    D_800CD526_CE126 |= 8;
}

void func_800794F0_7A0F0(s8 arg0) {
    func_8001122C_11E2C(D_800FA188_FAD88, (s32)arg0);
}

void func_80079518_7A118(s8 arg0) {
    func_80011354_11F54(arg0);
    D_800CD526_CE126 &= ~8;
}

void func_8007954C_7A14C(s16 arg0) {
    func_8001138C_11F8C(D_800FA188_FAD88, arg0);
}

s16 func_80079574_7A174(void) {
    return func_80011430_12030(D_800FA188_FAD88);
}

s16 func_8007959C_7A19C(s16 seNo) {
    if (D_800CD522_CE122 == 0) {
        return 0;
    }
    return func_80014B14_15714(seNo);
}

void func_800795D8_7A1D8(s16 index, s8 val) {
    D_800FA660_FB260[index] = val;
    func_800155B8_161B8(index, val);
}

void func_80079614_7A214(s16 arg0) {
    s32 i;

    if (D_801026F0_1032F0 != 0) {
        for (i = 0; i < D_800CD530_CE130; i++) {
            func_800799A4_7A5A4(i, arg0);
        }
    }
}

void func_80079684_7A284(s8 arg0) {
    s32 i;

    for (i = 0; i < D_800CD530_CE130; i++) {
        D_800FA660_FB260[i] = arg0;
    }
    func_80015580_16180(arg0);
}

void func_800796F0_7A2F0(s32 seNo, s32 pitch) {
    func_80015664_16264(seNo, pitch);
}

s16 func_80079718_7A318(s16 seNo, u8 ofs) {
    if (D_800CD522_CE122 == 0) {
        return 0;
    }
    return func_80014B14_15714(seNo + ofs);
}

s32 func_8007975C_7A35C(s16 arg0, s16 arg1) {
    UnkAudStruct sp10;

    sp10.unk00 = 0x200;
    sp10.unk08 = arg1 + 1;
    return func_80014B30_15730(arg0, &sp10);
}

s16 func_80079798_7A398(s16 arg0, s16 arg1) {
    if (D_800CD522_CE122 == 0) {
        return 0;
    }
    return func_8007975C_7A35C(arg0, arg1);
}

s16 func_800797DC_7A3DC(s16 arg0, s16 player) {
    if (D_800CD522_CE122 == 0) {
        return 0;
    }
    return func_8007975C_7A35C(arg0 + gPlayers[player].character, player);
}

void func_80079848_7A448(s32 seNo) {
    func_80015868_16468(seNo);
}

void func_80079868_7A468() {
    func_80015868_16468(-1);
}

s16 func_80079884_7A484(s16 arg0) {
    s16 ret = func_800153CC_15FCC(arg0);

    if (ret != -1) {
        func_80015868_16468(ret);
    }
    return ret;
}

void func_800798D4_7A4D4(s16 arg0) {
    func_80015710_16310(-1, arg0);
}

void func_800798F8_7A4F8(s32 seNo, s32 pitch) {
    func_80015710_16310(seNo, pitch);
}

void func_80079920_7A520(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_800E2140_E2D40[i] = -1;
    }
    switch (func_80011018_11C18(D_800FA188_FAD88)) {
        case 0:
            D_800CD526_CE126 |= 1;
            D_800CD526_CE126 &= ~(2 | 8);
            break;
        case 1:
            break;
        case 2:
            break;
    }
}

void func_800799A4_7A5A4(s16 arg0, s16 arg1) {
    UnkStruct_800D6A40_5C *p;

    if (D_801026F0_1032F0 != NULL && func_80015388_15F88(arg0) != 0) {
        p = D_801026F0_1032F0->unk50;
        p->unk10[arg0] |= 1;
        p->unk00[arg0] = D_800FA660_FB260[arg0];
        p->unk04[arg0] = D_800FA660_FB260[arg0] / (f32)arg1;
    }
}

void func_80079A70_7A670(s16 arg0) {
    UnkStruct_800D6A40_5C *p;
    s32 i;

    if (D_801026F0_1032F0 != NULL) {
        p = D_801026F0_1032F0->unk50;
        for (i = 0; i < D_800CD530_CE130; i++) {
            p->unk10[i] |= 6;
            if (p->unk10[i] & 1) {
                p->unk08[i] = p->unk00[i];
                p->unk0C[i] = p->unk00[i] / arg0;
            } else {
                p->unk08[i] = D_800FA660_FB260[i];
                p->unk0C[i] = D_800FA660_FB260[i] / (f32)arg0;
            }
        }
    }
}

void func_80079B88_7A788(void) {
    UnkStruct_800D6A40_5C *p;
    s32 i;
    s16 vol;

    if (D_801026F0_1032F0 != NULL) {
        p = D_801026F0_1032F0->unk50;
        for (i = 0; i < D_800CD530_CE130; i++) {
            p->unk10[i] &= ~6;
            if (p->unk10[i] & 1) {
                vol = p->unk00[i];
            } else {
                vol = D_800FA660_FB260[i];
            }
            func_800155B8_161B8(i, vol);
        }
    }
}

void func_80079C60_7A860(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_801026F8_1032F8[i] = D_800F870C_F930C[i];
        D_800FD3E4_FDFE4[i] = D_800FDC94_FE894[i];
        D_800F92D4_F9ED4[i] = D_800F9D24_FA924[i];
        D_800FA19C_FAD9C[i] = D_8010163C_10223C[i];
        D_800F851C_F911C[i] = D_800FD410_FE010[i];
    }
}

void func_80079D10_7A910(s16 player, s16 duration, s16 off, s16 on) {
    if (!(gPlayers[player].flags & PLAYER_IS_CPU)) {
        func_80088604_89204(gPlayers[player].port, duration, off, on);
    }
}

s32 func_80079D7C_7A97C(void) {
    if (D_800CD528_CE128 == D_800CD52A_CE12A) {
        return D_800CD52C_CE12C != D_800CD52E_CE12E;
    }
    return 1;
}

void func_80079DB4_7A9B4(void) {
    str800D5298 *info;

    func_8000E9E8_F5E8(&D_80101100_101D00);
    info = &D_80101100_101D00;
    info->unk28 = 1;
    if (D_800CD52C_CE12C == 0) {
        D_80101100_101D00.unk8 = D_01750450;
        D_80101100_101D00.unkC = D_0190A090;
    } else {
        D_80101100_101D00.unk8 = D_01750450;
        D_80101100_101D00.unkC = D_01CBF410;
    }
    func_8000E3FC_EFFC(&D_80101100_101D00);
    if (_CheckFlag(2) != 0) {
        func_8000EA88_F688(0);
    } else {
        func_8000EA88_F688(1);
    }
}
