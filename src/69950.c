#include "common.h"
#include "gcc/string.h"

void func_80068E64_69A64(Gfx **arg0);
s16 func_8006A67C_6B27C(GAMEMES *gMes, const char *arg1, u8 arg2, s16 arg3, s16 arg4);
u32 func_8006AA90_6B690(u8 *, u8);
s32 func_80068D50_69950(void);
s32 func_8006B1BC_6BDBC(GAMEMES *gMes, s32, s32);

extern GAMEMES D_800F9570_FA170[];
extern s8 D_8010002D_100C2D;
extern u8 D_800FD432_FE032;
extern Gfx *D_800FDBCC_FE7CC;
extern u8 D_800FD842_FE442;
extern s16 D_800F9508_FA108;
extern const char D_800D325C_D3E5C[]; // "START"
extern u8 D_80102708_103308;
extern s8 D_800CCFC8_CDBC8[];
extern s16 D_800CCFC0_CDBC0[];
extern char *D_800CD028_CDC28[];

INCLUDE_ASM("asm/nonmatchings/69950", func_80068D50_69950);

INCLUDE_ASM("asm/nonmatchings/69950", func_80068DAC_699AC);

INCLUDE_ASM("asm/nonmatchings/69950", func_80068E64_69A64);

INCLUDE_ASM("asm/nonmatchings/69950", func_800691FC_69DFC);

s32 func_80069538_6A138(void) {
    s16 stat;
    s16 i;

    for (i = 0, stat = GMES_STAT_NONE; i < GMES_MAX; i++) {
        if (D_800F9570_FA170[i].mesNo != GMES_MES_TIMER) {
            stat |= D_800F9570_FA170[i].stat;
        }
    }
    return stat;
}

u8 func_800695AC_6A1AC(s16 arg0) {
    return D_800F9570_FA170[arg0].stat;
}

void func_800695D8_6A1D8(s16 arg0, s16 arg1) {
    if (arg1 == -1) {
        arg1 = 0x7FFF;
    }
    D_800F9570_FA170[arg0].unk06 = arg1;
}

void func_8006961C_6A21C(s16 arg0, f32 arg1, f32 arg2) {
    D_800F9570_FA170[arg0].unk60 = arg1;
    D_800F9570_FA170[arg0].unk64 = arg2;
}

void func_80069654_6A254(s16 arg0) {
    if (D_800F9570_FA170[arg0].stat != 0) {
        D_800F9570_FA170[arg0].stat = 4;
    }
}

void func_80069698_6A298(void) {
    D_8010002D_100C2D = -1;
    D_800FD432_FE032 = TRUE;
    func_80068E64_69A64(&D_800FDBCC_FE7CC);
    D_800FD432_FE032 = FALSE;
    func_80069770_6A370();
    D_800FD842_FE442 = 0;
}

INCLUDE_ASM("asm/nonmatchings/69950", func_800696E4_6A2E4);

void func_80069764_6A364(s16 arg0) {
    D_800F9508_FA108 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/69950", func_80069770_6A370);

void func_8006985C_6A45C(GAMEMES *gMes) {
    s16 i;

    for (i = 0; i < 16; i++) {
        if (gMes->strGId[i] != -1) {
            SprKill(gMes->strGId[i]);
        }
        if (gMes->strSprId[i] != -1) {
            SprAnimKill(gMes->strSprId[i]);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D325C_D3E5C);

INCLUDE_ASM("asm/nonmatchings/69950", func_800698F0_6A4F0);

s32 func_80069C20_6A820(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = D_800D325C_D3E5C;

    n = func_800A5610_A6210(str);
    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 3;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, str, 1, -1, -1);
            gMes->unk6C = gMes->unk68 = 0.3f;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            gMes->unk03 = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk08 = 1;
            gMes->unk0A = 0;
            gMes->unk0C = 0;
            gMes->unk0E = 9;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->unk68 = gMes->unk10 + 0.3f;
            gMes->unk6C = gMes->unk10 + 0.3f;
            gMes->unk64 = 120.0f - func_800B83C0_B8FC0(gMes->unk0A) * 20.0f;
            gMes->unk03 += 12;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk0A += gMes->unk0E;
            gMes->unk0C += 4;
            gMes->unk10 += 0.035f;
            if (gMes->unk04 >= 20) {
                gMes->unk08 = 2;
                SprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
                for (i = 0; i < n; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            break;
        case 2:
            gMes->stat = 2;
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 3;
            }
            break;
        case 3:
            func_8006985C_6A45C(gMes);
            D_80102708_103308 = 0;
            ret = 0;
            break;
    }
    if (gMes->unk04 == 10) {
        func_8007959C_7A19C(0xCE);
    }
    if (gMes->unk04 == 38 && D_800CCFC8_CDBC8[func_80068D50_69950()] != -1) {
        func_8007959C_7A19C(D_800CCFC0_CDBC0[D_800CCFC8_CDBC8[func_80068D50_69950()]]);
    }
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/69950", func_8006A018_6AC18);

s16 func_8006A608_6B208(GAMEMES *gMes, const char *arg1, u8 arg2, s16 arg3, s16 arg4) {
    s16 i;

    for (i = 0; i < 16; i++) {
        gMes->strGId[i] = -1;
        gMes->strSprId[i] = -1;
    }
    return func_8006A67C_6B27C(gMes, arg1, arg2, arg3, arg4);
}

INCLUDE_ASM("asm/nonmatchings/69950", func_8006A67C_6B27C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006AA90_6B690);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006ADC4_6B9C4);

void func_8006AE14_6BA14(GAMEMES *gMes) {
    func_8006985C_6A45C(gMes);
    func_80069770_6A370();
}

s32 func_8006AE38_6BA38(GAMEMES *gMes, Gfx **arg1) {
    return func_8006B1BC_6BDBC(gMes, 0xB00D9, 0xD8);
}

INCLUDE_ASM("asm/nonmatchings/69950", func_8006AE5C_6BA5C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006B1BC_6BDBC);

s32 func_8006B4C4_6C0C4(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 4;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006BD2C_6C92C(gMes, 0xB00D9);
            func_8007959C_7A19C(0xD8);
            D_80102708_103308 = 1;
            gMes->unk6C = gMes->unk68 = 1.0f;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, 120);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, 0xFF);
            }
            gMes->unk08 = 1;
            gMes->unk0A = 0;
            gMes->unk0C = 0;
            gMes->unk0E = 9;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            if (gMes->unk04 >= 25) {
                gMes->unk08 = 2;
            }
            break;
        case 2:
            gMes->unk68 = 1.0f - gMes->unk10;
            gMes->unk6C = 1.0f - gMes->unk10;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f - func_800B83C0_B8FC0(gMes->unk0A) * 50.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, func_800B7890_B8490(gMes->unk0C) * 255.0f);
            }
            gMes->unk0A += gMes->unk0E;
            gMes->unk0C += 4;
            gMes->unk10 += 0.035f;
            if (gMes->unk04 > gMes->unk06 - 10) {
                gMes->stat = 2;
            }
            if (gMes->unk04 >= gMes->unk06) {
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, 0);
                }
                gMes->unk08 = 4;
            }
            break;
        case 4:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/69950", func_8006B858_6C458);

void func_8006BD2C_6C92C(GAMEMES *gMes, s32 dataNum) {
    void *data;
    s16 spr0;
    s16 spr1;
    s16 group;

    data = DataReadTemp(dataNum);
    gMes->strSprId[0] = spr0 = SprAnimRead(data);
    DataCloseTemp(data);
    data = DataReadTemp(dataNum + 1);
    gMes->strSprId[1] = spr1 = SprAnimRead(data);
    DataCloseTemp(data);
    gMes->strGId[0] = group = SprCreate(2, 5);
    SprAnimSet(group, 0, spr0, 0);
    func_80082488_83088(group, 0, 0xFF);
    SprPrioSet(group, 0, 5);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, 0x1008);
    SprPosSet(group, 0, 0xA0, gMes->unk64);
    func_800824F4_830F4(group, 0, -1);
    SprAnimSet(group, 1, spr1, 0);
    func_80082488_83088(group, 1, 0xFF);
    SprPrioSet(group, 1, 6);
    SprAttrReset(group, 1, 0xFFFF);
    SprAttrSet(group, 1, 0x1008);
    func_80082450_83050(group, 1, 0x45, 2, 0x85);
    func_800824F4_830F4(group, 1, 0);
}

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D32D4_D3ED4);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D32DC_D3EDC);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D32E4_D3EE4);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D32EC_D3EEC);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D32F4_D3EF4);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D32FC_D3EFC);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D3304_D3F04);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D330C_D3F0C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006BEE8_6CAE8);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006C3F4_6CFF4);

s32 func_8006CB20_6D720(GAMEMES *gMes, Gfx **arg1) {
    u8 *buf;
    f32 i;
    f32 s;

    if (gMes->unk04 == 0) {
        buf = HuMemMemoryAllocPerm(0x100);
        func_8008D4DC_8E0DC(buf, (u8 *)gMes->unk1C);
        func_8006A67C_6B27C(gMes, buf, gMes->unk02, -1, -1);
        gMes->unk08 = func_800A5610_A6210(buf);
        SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
        HuMemMemoryFreePerm(buf);
    }
    if (gMes->unk04 > gMes->unk06 || D_800FD432_FE032 != 0 || gMes->stat == 4) {
        func_8006985C_6A45C(gMes);
        return 0;
    }
    if (gMes->unk04 < 14) {
        s = func_800B83C0_B8FC0(gMes->unk04 * 10.0f) + (1.0f - func_800B83C0_B8FC0(130.0f));
        for (i = 0.0f; i < gMes->unk08;) {
            i += 1.0f;
            SprScaleSet(gMes->strGId[0], i, gMes->unk68, s * gMes->unk6C);
        }
    }
    if (gMes->unk04 > gMes->unk06 - 10) {
        gMes->stat = 2;
        s = func_800B7890_B8490((gMes->unk04 - (gMes->unk06 - 10)) * 9.0f);
        for (i = 0.0f; i < gMes->unk08;) {
            i += 1.0f;
            SprScaleSet(gMes->strGId[0], i, gMes->unk68, s * gMes->unk6C);
        }
    }
    return 1;
}

s32 func_8006CDF0_6D9F0(GAMEMES *gMes, Gfx **arg1) {
    u8 *buf;
    f32 i;

    if (gMes->unk04 == 0) {
        buf = HuMemMemoryAllocPerm(0x100);
        func_8008D4DC_8E0DC(buf, (u8 *)gMes->unk1C);
        func_8006A67C_6B27C(gMes, buf, gMes->unk02, -1, -1);
        gMes->unk08 = func_800A5610_A6210(buf);
        HuMemMemoryFreePerm(buf);
    }
    if (gMes->unk04 > gMes->unk06 || D_800FD432_FE032 != 0 || gMes->stat == 4) {
        func_8006985C_6A45C(gMes);
        return 0;
    }
    SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
    SprRotSet(gMes->strGId[0], 0, gMes->unk70);
    for (i = 0.0f; i < gMes->unk08;) {
        i += 1.0f;
        SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
        func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
    }
    return 1;
}

s32 func_8006CF9C_6DB9C(GAMEMES *gMes, Gfx **arg1) {
    f32 temp_f22;
    u8 temp_s2;
    u8 temp_s0;

    if (gMes->unk04 == 0) {
        func_8006A67C_6B27C(gMes, "99", 0, -1, -1);
        SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
        func_80082488_83088(gMes->strGId[0], 1, 0x100);
        func_80082488_83088(gMes->strGId[0], 2, 0x100);
        gMes->unk0A = 0;
    }
    temp_s2 = gMes->unk08 % 100;
    temp_s0 = temp_s2 / 10;
    if (temp_s0 == 0) {
        SprAttrSet(gMes->strGId[0], 1, 0x8000);
    } else {
        SprAttrReset(gMes->strGId[0], 1, 0x8000);
    }
    func_800822A8_82EA8(gMes->strGId[0], 1, temp_s0, 0);
    func_8008225C_82E5C(gMes->strGId[0], 1, 1);
    temp_s0 = temp_s2 % 10;
    func_800822A8_82EA8(gMes->strGId[0], 2, temp_s0, 0);
    func_8008225C_82E5C(gMes->strGId[0], 2, 1);
    switch (gMes->unk0A) {
        case 0:
            if (gMes->unk04 < 14) {
                temp_f22 = func_800B83C0_B8FC0(gMes->unk04 * 10.0f) * 5.0f + (1.0f - func_800B83C0_B8FC0(130.0f) * 5.0f);
                SprScaleSet(gMes->strGId[0], 1, temp_f22, temp_f22);
                SprScaleSet(gMes->strGId[0], 2, temp_f22, temp_f22);
            } else {
                gMes->unk0A = 1;
            }
            break;
        case 1:
            if (gMes->unk0E != gMes->unk08 && gMes->unk08 < 6) {
                gMes->unk0C = 0;
                if (gMes->unk08 != 0) {
                    gMes->unk0A = 3;
                    func_8007959C_7A19C(8);
                }
            } else {
                func_80082488_83088(gMes->strGId[0], 1, 0x100);
                func_80082488_83088(gMes->strGId[0], 2, 0x100);
            }
            break;
        case 2:
            if (gMes->unk0C < 10) {
                func_80082488_83088(gMes->strGId[0], 1, 230 - gMes->unk0C * 23);
                func_80082488_83088(gMes->strGId[0], 2, 230 - gMes->unk0C * 23);
            } else {
                gMes->unk0A = 1;
                gMes->stat = GMES_STAT_KILL;
            }
            gMes->unk0C++;
            break;
        case 3:
            if (gMes->unk0C < 11) {
                temp_f22 = 1.0f + func_800B83C0_B8FC0(gMes->unk0C * 18.0f);
                SprScaleSet(gMes->strGId[0], 1, temp_f22, temp_f22);
                SprScaleSet(gMes->strGId[0], 2, temp_f22, temp_f22);
                temp_f22 = 230.0f - func_800B83C0_B8FC0(gMes->unk0C * 18.0f) * 60.0f;
                func_80082488_83088(gMes->strGId[0], 1, temp_f22);
                func_80082488_83088(gMes->strGId[0], 2, temp_f22);
            } else {
                gMes->unk0A = 1;
            }
            gMes->unk0C++;
            break;
    }
    gMes->unk0E = gMes->unk08;
    if (D_800FD432_FE032 || gMes->stat == GMES_STAT_KILL) {
        func_8006985C_6A45C(gMes);
        D_8010002D_100C2D = -1;
        return FALSE;
    }
    return TRUE;
}

void func_8006D4D0_6E0D0(s16 arg0) {
    if (D_8010002D_100C2D < 0 || arg0 < 0) {
        return;
    }
    D_800F9570_FA170[D_8010002D_100C2D].unk08 = arg0;
}

void func_8006D518_6E118(void) {
    if (D_8010002D_100C2D < 0) {
        return;
    }
    D_800F9570_FA170[D_8010002D_100C2D].unk0A = 2;
    D_800F9570_FA170[D_8010002D_100C2D].unk0C = 0;
}

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D3344_D3F44);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006D55C_6E15C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006D580_6E180);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D3358_D3F58);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006DA60_6E660);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D3360_D3F60);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006DA84_6E684);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006DAA8_6E6A8);

s32 func_8006E1C0_6EDC0(GAMEMES *gMes, Gfx **arg1) {
    s32 ret;
    s32 i;
    f32 s;

    if (D_800FD432_FE032 != 0 || gMes->stat == 4) {
        gMes->unk08 = 3;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006BD2C_6C92C(gMes, 0xB00DB);
            func_8007959C_7A19C(0xD7);
            D_80102708_103308 = 1;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            gMes->unk68 = 1.0f;
            gMes->unk6C = 1.0f;
            gMes->unk03 = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            s = func_800B83C0_B8FC0(gMes->unk10) * 0.2f + 1.0f;
            gMes->unk6C = gMes->unk68 = s;
            gMes->unk10 += 15.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
            }
            if (gMes->unk04 > gMes->unk06 - 10) {
                gMes->stat = 2;
                gMes->unk03 -= 25;
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
                }
            }
            if (gMes->unk04 > gMes->unk06) {
                gMes->unk08 = 3;
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    return ret;
}

s32 func_8006E45C_6F05C(GAMEMES *gMes, Gfx **arg1) {
    s32 ret;
    s32 i;
    f32 s;

    if (D_800FD432_FE032 != 0 || gMes->stat == 4) {
        gMes->unk08 = 3;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006BD2C_6C92C(gMes, 0xB00DD);
            func_8007959C_7A19C(0xD6);
            D_80102708_103308 = 1;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            gMes->unk68 = 1.0f;
            gMes->unk6C = 1.0f;
            gMes->unk03 = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            if (gMes->unk04 >= 10) {
                gMes->unk08 = 2;
            }
            break;
        case 2:
            s = func_800B83C0_B8FC0(gMes->unk10) * 0.3f + 1.0f;
            gMes->unk6C = gMes->unk68 = s;
            gMes->unk10 += 20.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
            }
            if (gMes->unk04 >= 40) {
                gMes->unk03 -= 51;
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
                }
            }
            if (gMes->unk04 >= gMes->unk06) {
                gMes->stat = 2;
                gMes->unk08 = 3;
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/69950", func_8006E71C_6F31C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006EB78_6F778);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D33AC_D3FAC);

INCLUDE_RODATA("asm/nonmatchings/69950", jtbl_800D33B0_D3FB0);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006F10C_6FD0C);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006F924_70524);

INCLUDE_ASM("asm/nonmatchings/69950", func_8006FCE4_708E4);

INCLUDE_ASM("asm/nonmatchings/69950", func_800708AC_714AC);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D3478_D4078);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D347C_D407C);

INCLUDE_ASM("asm/nonmatchings/69950", func_80071928_72528);

INCLUDE_ASM("asm/nonmatchings/69950", func_80071FDC_72BDC);

INCLUDE_RODATA("asm/nonmatchings/69950", D_800D34A4_D40A4);

INCLUDE_RODATA("asm/nonmatchings/69950", jtbl_800D34A8_D40A8);

void func_8007273C_7333C(const s16 *str, s32 arg1) {
    u8 *buf = HuMemMemoryAllocPerm(0x200);
    u8 *p = buf;

    func_8008D4DC_8E0DC(buf, (u8 *)str);
    while (*p != 0) {
        func_8006AA90_6B690(p, arg1);
        if (p[1] >= 0x80 && p[1] <= 0x81) {
            p++;
        }
        p++;
    }
    D_800FD842_FE442 = 1;
    HuMemMemoryFreePerm(buf);
}
