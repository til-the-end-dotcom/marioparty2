#include "common.h"
#include "gcc/string.h"
#include "stdarg.h"

void func_80068E64_69A64(Gfx **arg0);
s16 func_8006A67C_6B27C(GAMEMES *gMes, const char *arg1, u8 arg2, s16 arg3, s16 arg4);
u32 func_8006AA90_6B690(u8 *, u8);
s32 func_80068D50_69950(void);
s32 func_8006B1BC_6BDBC(GAMEMES *gMes, s32, s32);
s32 func_800698F0_6A4F0(GAMEMES *gMes, Gfx **arg1);
s32 func_80069C20_6A820(GAMEMES *gMes, Gfx **arg1);
s32 func_8006A018_6AC18(GAMEMES *gMes, Gfx **arg1);
s32 func_8006AE38_6BA38(GAMEMES *gMes, Gfx **arg1);
s32 func_8006B4C4_6C0C4(GAMEMES *gMes, Gfx **arg1);
s32 func_8006B858_6C458(GAMEMES *gMes, Gfx **arg1);
s32 func_8006C3F4_6CFF4(GAMEMES *gMes, Gfx **arg1);
s32 func_8006CB20_6D720(GAMEMES *gMes, Gfx **arg1);
s32 func_8006CDF0_6D9F0(GAMEMES *gMes, Gfx **arg1);
s32 func_8006CF9C_6DB9C(GAMEMES *gMes, Gfx **arg1);
s32 func_8006D55C_6E15C(GAMEMES *gMes, Gfx **gfx);
s32 func_8006DA60_6E660(GAMEMES *gMes, Gfx **gfx);
s32 func_8006DA84_6E684(GAMEMES *gMes, Gfx **gfx);
s32 func_8006DAA8_6E6A8(GAMEMES *gMes, Gfx **arg1);
s32 func_8006E1C0_6EDC0(GAMEMES *gMes, Gfx **arg1);
s32 func_8006E45C_6F05C(GAMEMES *gMes, Gfx **arg1);
s32 func_8006E71C_6F31C(GAMEMES *gMes, Gfx **gfx);
s32 func_8006EB78_6F778(GAMEMES *gMes, Gfx **gfx);
s32 func_8006F924_70524(GAMEMES *gMes, Gfx **gfx);
s32 func_8006BEE8_6CAE8(GAMEMES *gMes, Gfx **gfx);
s32 func_8006F10C_6FD0C(GAMEMES *gMes, Gfx **gfx);
s32 func_8006FCE4_708E4(GAMEMES *gMes, Gfx **gfx);
s32 func_800708AC_714AC(GAMEMES *gMes, Gfx **gfx);
s32 func_80071928_72528(GAMEMES *gMes, Gfx **arg1);
s32 func_80071FDC_72BDC(GAMEMES *gMes, Gfx **arg1);
s16 func_80089234_89E34(u8 *str);
void func_8006BD2C_6C92C(GAMEMES *gMes, s32 dataNum);

typedef struct GMesStr6 {
    char str[6];
} GMesStr6;

extern const GMesStr6 D_800D330C_D3F0C; // "WON\xC4 "
extern GAMEMES D_800F9570_FA170[];
extern s8 D_8010002D_100C2D;
extern u8 D_800FD432_FE032;
extern Gfx *D_800FDBCC_FE7CC;
extern u8 D_800FD842_FE442;
extern s16 D_800F9508_FA108;
extern u8 D_80102708_103308;
extern s8 D_800CCFC8_CDBC8[];
extern s16 D_800CCFC0_CDBC0[];
extern char *D_800CD028_CDC28[];
extern s8 D_800FDC9C_FE89C;

extern s8 D_800FC988_FD588;
s16 func_8006ADC4_6B9C4(s16);
extern s16 D_800FD85C_FE45C[];
extern s16 D_800FDEA2_FEAA2[];
extern u8 D_800CD014_CDC14[];
s32 func_8006D580_6E180(GAMEMES *gMes, char *str, s16 seId);

s32 func_80068D50_69950(void) {
    s32 index = 0;

    switch (D_800FA63C_FB23C) {
        case 0x4A:
            index++;
        case 0x48:
            index++;
        case 0x46:
            index++;
        case 0x44:
            index++;
        case 0x42:
            index++;
        case 0x3F:
            return index + 0x3B;
        default:
            return GwSystem.chosenMinigameIndex;
    }
}

void func_80068DAC_699AC(void) {
    s16 i;

    D_800FC988_FD588 = 0;
    for (i = 0; i < 8; i++) {
        D_800F9570_FA170[i].mesNo = 0;
    }
    for (i = 0; i < 5; i++) {
        D_800FDEA2_FEAA2[i] = D_800FD85C_FE45C[i] = -1;
    }
    D_800FD432_FE032 = 0;
    D_8010002D_100C2D = -1;
    D_800FD842_FE442 = 0;
}

void func_80068E64_69A64(Gfx **gfx) {
    s16 result = FALSE;
    s16 i;
    s16 j;

    if (D_800FDC9C_FE89C != 0 && !D_800FD432_FE032) {
        return;
    }
    for (i = 0; i < GMES_MAX; i++) {
        if (D_800F9570_FA170[i].stat != GMES_STAT_NONE) {
            GAMEMES *gMes = &D_800F9570_FA170[i];

            switch (gMes->mesNo) {
                case 0:
                    result = func_800698F0_6A4F0(gMes, gfx);
                    break;
                case 1:
                    result = func_80069C20_6A820(gMes, gfx);
                    break;
                case 2:
                    result = func_8006A018_6AC18(gMes, gfx);
                    break;
                case 3:
                    result = func_8006AE38_6BA38(gMes, gfx);
                    break;
                case 4:
                    result = func_8006B4C4_6C0C4(gMes, gfx);
                    break;
                case 5:
                    result = func_8006B858_6C458(gMes, gfx);
                    break;
                case 7:
                    result = func_8006C3F4_6CFF4(gMes, gfx);
                    break;
                case 8:
                    result = func_8006CB20_6D720(gMes, gfx);
                    break;
                case 9:
                    result = func_8006CDF0_6D9F0(gMes, gfx);
                    break;
                case GMES_MES_TIMER:
                    result = func_8006CF9C_6DB9C(gMes, gfx);
                    break;
                case 11:
                    result = func_8006D55C_6E15C(gMes, gfx);
                    break;
                case 12:
                    result = func_8006DA60_6E660(gMes, gfx);
                    break;
                case 13:
                    result = func_8006DA84_6E684(gMes, gfx);
                    break;
                case 14:
                    result = func_8006DAA8_6E6A8(gMes, gfx);
                    break;
                case 18:
                    result = func_8006E1C0_6EDC0(gMes, gfx);
                    break;
                case 20:
                    result = func_8006E45C_6F05C(gMes, gfx);
                    break;
                case 16:
                    result = func_8006E71C_6F31C(gMes, gfx);
                    break;
                case 15:
                    result = func_8006EB78_6F778(gMes, gfx);
                    break;
                case 19:
                    result = func_8006F924_70524(gMes, gfx);
                    break;
                case 6:
                    result = func_8006BEE8_6CAE8(gMes, gfx);
                    break;
                case 17:
                    result = func_8006F10C_6FD0C(gMes, gfx);
                    break;
                case 21:
                    result = func_8006FCE4_708E4(gMes, gfx);
                    break;
                case 22:
                    result = func_800708AC_714AC(gMes, gfx);
                    break;
                case 23:
                    result = func_80071928_72528(gMes, gfx);
                    break;
                case 24:
                    result = func_80071FDC_72BDC(gMes, gfx);
                    break;
            }
            gMes->unk04++;
            if (gMes->unk04 >= 0x4000) {
                gMes->unk04 = 0x2000;
            }
            if (result == FALSE) {
                gMes->stat = GMES_STAT_NONE;
                if (D_800FD842_FE442 == 0) {
                    for (j = 0; j < GMES_MAX; j++) {
                        if (D_800F9570_FA170[j].stat != GMES_STAT_NONE && D_800F9570_FA170[j].mesNo != GMES_MES_TIMER) {
                            break;
                        }
                    }
                    if (j == GMES_MAX) {
                        func_80069770_6A370();
                    }
                }
            }
        }
    }
}

s16 func_800691FC_69DFC(s16 mesNo, ...) {
    GAMEMES *gMes;
    va_list args;
    s32 chr;
    s16 mesId;
    s16 i;

    va_start(args, mesNo);
    for (mesId = 0; mesId < GMES_MAX; mesId++) {
        if (D_800F9570_FA170[mesId].stat == GMES_STAT_NONE) {
            break;
        }
    }
    if (mesId == GMES_MAX) {
        return GMES_ID_NONE;
    }
    gMes = &D_800F9570_FA170[mesId];
    gMes->stat = GMES_STAT_EXIST;
    gMes->mesNo = mesNo;
    gMes->unk04 = 0;
    gMes->unk60 = 160.0f;
    gMes->unk64 = 120.0f;
    gMes->unk6C = 1.0f;
    gMes->unk68 = 1.0f;
    gMes->unk70 = 0;
    gMes->unk03 = 0xFF;
    gMes->unk06 = 0x3C;
    gMes->unk0E = 0;
    gMes->unk0C = 0;
    gMes->unk0A = 0;
    gMes->unk08 = 0;
    gMes->unk10 = gMes->unk14 = 0.0f;
    for (i = 0; i < GMES_STRMAX; i++) {
        gMes->strSprId[i] = gMes->strGId[i] = HUSPR_NONE;
    }
    switch (mesNo) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 16:
        case 18:
        case 20:
        case 23:
        case 24:
            gMes->unk06 = 0x2D;
            break;
        case 14:
            gMes->unk60 = 160.0f;
            gMes->unk64 = 200.0f;
            break;
        case 6:
        case 7:
            gMes->unk0E = chr = va_arg(args, s32);
            break;
        case 8:
        case 9:
            gMes->unk1C = va_arg(args, s32);
            gMes->unk60 = va_arg(args, s32);
            gMes->unk64 = va_arg(args, s32);
            gMes->unk68 = va_arg(args, f64);
            gMes->unk6C = va_arg(args, f64);
            gMes->unk02 = va_arg(args, s32);
            break;
        case GMES_MES_TIMER:
            D_8010002D_100C2D = mesId;
            gMes->unk08 = va_arg(args, s32);
            gMes->unk60 = va_arg(args, s32);
            gMes->unk64 = va_arg(args, s32);
            gMes->unk60 = 160.0f;
            gMes->unk64 = 28.0f;
            break;
        case 17:
            gMes->unk0C = chr = va_arg(args, s32);
            gMes->unk0E = chr = va_arg(args, s32);
            break;
        case 21:
            gMes->unk0A = chr = va_arg(args, s32);
            gMes->unk0C = chr = va_arg(args, s32);
            gMes->unk0E = chr = va_arg(args, s32);
            break;
        case 22:
            gMes->unk08 = chr = va_arg(args, s32);
            gMes->unk0A = chr = va_arg(args, s32);
            gMes->unk0C = chr = va_arg(args, s32);
            gMes->unk0E = chr = va_arg(args, s32);
            break;
    }
    D_800F9508_FA108 = 0x5A;
    va_end(args);
    return mesId;
}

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

s32 func_800696E4_6A2E4(void) {
    s32 stat;

    if (D_800FDC9C_FE89C != 0) {
        return 1;
    }
    if (D_801011FC_101DFC != 0) {
        return 1;
    }
    stat = func_80069538_6A138();
    if (stat == 0 || (stat & 2)) {
        if (_CheckFlag(0xC) != 0) {
            return 0;
        }
        if (--D_800F9508_FA108 < 0) {
            return 0;
        }
    }
    return 1;
}

void func_80069764_6A364(s16 arg0) {
    D_800F9508_FA108 = arg0;
}

void func_80069770_6A370(void) {
    s16 i;

    for (i = 0; i < 5; i++) {
        if (i != 2 || D_8010002D_100C2D == -1) {
            if (D_800FDEA2_FEAA2[i] != -1) {
                SprAnimKill(D_800FDEA2_FEAA2[i]);
            }
            if (D_800FD85C_FE45C[i] != -1) {
                SprAnimKill(D_800FD85C_FE45C[i]);
            }
            D_800FDEA2_FEAA2[i] = D_800FD85C_FE45C[i] = -1;
        }
    }
}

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

s32 func_800698F0_6A4F0(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n = 5;

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 4;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, "START", 1, -1, -1);
            SprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 0.0f);
                func_80082488_83088(gMes->strGId[0], i + 1, 0);
            }
            gMes->unk08 = 1;
            break;
        case 1:
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, gMes->unk04 * 0.05f);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk04 * 12);
            }
            if (gMes->unk04 >= 20) {
                gMes->unk08 = 2;
                for (i = 0; i < n; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            break;
        case 2:
            if (gMes->unk04 >= 30) {
                gMes->unk08 = 3;
                gMes->unk0A = 0;
            }
            break;
        case 3:
            gMes->stat = 2;
            gMes->unk0A += 6;
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, 1.0f, func_800B7890_B8490(gMes->unk0A));
            }
            if (gMes->unk04 >= gMes->unk06) {
                for (i = 0; i < n; i++) {
                    SprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                }
                gMes->unk08 = 4;
            }
            break;
        case 4:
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

s32 func_80069C20_6A820(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = "START";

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

s32 func_8006A018_6AC18(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = "START";

    n = func_800A5610_A6210(str);
    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 5;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, str, 1, -1, -1);
            gMes->unk6C = gMes->unk68 = 0.3f;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 40.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, 40);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, 0);
            }
            gMes->unk08 = 1;
            gMes->unk0A = 0;
            gMes->unk0C = 0;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 1:
            gMes->unk68 = gMes->unk10 + 0.3f;
            gMes->unk6C = gMes->unk10 + 0.3f;
            gMes->unk60 = 160.0f;
            gMes->unk64 += gMes->unk14;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, func_800B83C0_B8FC0(gMes->unk0C) * 255.0f);
            }
            gMes->unk0C += 6;
            gMes->unk10 += 0.046666667f;
            gMes->unk14 += 0.8f;
            if (gMes->unk64 >= 120.0f) {
                gMes->unk64 = 120.0f;
                gMes->unk14 = -5.0f;
                SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
                for (i = 0; i < n; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
                gMes->unk08 = 2;
            }
            break;
        case 2:
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            gMes->unk64 += gMes->unk14;
            gMes->unk14 += 1.5f;
            if (gMes->unk64 >= 120.0f) {
                gMes->unk64 = 120.0f;
                gMes->unk14 = -3.0f;
                SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
                gMes->unk08 = 3;
            }
            break;
        case 3:
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            gMes->unk64 += gMes->unk14;
            gMes->unk14 += 1.5f;
            if (gMes->unk64 >= 120.0f) {
                gMes->unk64 = 120.0f;
                SprPosSet(gMes->strGId[0], 0, gMes->unk60, 120);
                gMes->unk08 = 4;
            }
            break;
        case 4:
            gMes->stat = 2;
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 5;
            }
            break;
        case 5:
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

s16 func_8006A608_6B208(GAMEMES *gMes, const char *arg1, u8 arg2, s16 arg3, s16 arg4) {
    s16 i;

    for (i = 0; i < 16; i++) {
        gMes->strGId[i] = -1;
        gMes->strSprId[i] = -1;
    }
    return func_8006A67C_6B27C(gMes, arg1, arg2, arg3, arg4);
}

s16 func_8006A67C_6B27C(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y) {
    s16 i;
    s16 j;
    s16 code;
    s16 group;
    s16 n;
    s16 width;
    s16 yofs;
    s16 w;
    u8 *p;
    u32 ret;

    n = func_80089234_89E34((u8 *)str);
    for (i = 0; i < 16; i++) {
        if (gMes->strSprId[i] == -1 && gMes->strGId[i] == -1) {
            break;
        }
    }
    group = gMes->strGId[i] = SprCreate(n + 1, 5);
    if (flags & 1) {
        w = 22;
    } else {
        w = 15;
    }
    p = (u8 *)str;
    width = 0;
    for (; *p != 0; p++) {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 0x90 && *p <= 0xAF) || (*p >= 0xD0 && *p <= 0xEF)) {
            width += 10;
        } else if (*p == '\\') {
            width += (w == 15) ? 4 : 8;
        } else if (*p == 0x10 || *p == 0x20) {
            width += (w == 15) ? 8 : 11;
        } else {
            width += w;
        }
    }
    if (x == -1) {
        x = -(width / 2) + w / 2;
    } else {
        x = -x;
    }
    if (y == -1) {
        y = 0;
    } else {
        y = -y;
    }
    for (j = 1; *(u8 *)str != 0; j++) {
        ret = func_8006AA90_6B690((u8 *)str, flags);
        code = ret >> 16;
        SprAnimSet(group, j, code, ret & 0xFF);
        if ((*(u8 *)str >= 'a' && *(u8 *)str <= 'z') || (*(u8 *)str >= 0x90 && *(u8 *)str <= 0xAF) || (*(u8 *)str >= 0xD0 && *p <= 0xEF)) {
            yofs = 1;
        } else {
            yofs = 0;
        }
        SprPosSet(group, j, x, yofs);
        func_80082488_83088(group, j, 0xFF);
        SprPrioSet(group, j, 5);
        SprAttrReset(group, j, 0xFFFF);
        SprAttrSet(group, j, 0x1008);
        if ((*(u8 *)str >= 'a' && *(u8 *)str <= 'z') || (*(u8 *)str >= 0x90 && *(u8 *)str <= 0xAF) || (*(u8 *)str >= 0xD0 && *(u8 *)str <= 0xEF)) {
            x += 10;
        } else if (*(u8 *)str == '\\') {
            x += (w == 15) ? 8 : 12;
        } else if (*(u8 *)str == 0x10 || *(u8 *)str == 0x20) {
            x += (w == 15) ? 8 : 11;
        } else {
            x += w;
        }
        func_800824F4_830F4(group, j, 0);
        if ((u8)str[1] >= 0x80 && (u8)str[1] <= 0x81) {
            str++;
        }
        str++;
    }
    SprAnimSet(group, 0, code, 0);
    SprAttrSet(group, 0, 0x8000);
    func_800824F4_830F4(group, 0, -1);
    return i;
}

u32 func_8006AA90_6B690(u8 *str, u8 flags) {
    u8 c = *str;
    s16 anim;
    u16 index;
    u16 i;

    if (c >= 'A' && c <= 'Z') {
        if (flags & 1) {
            if (D_800FD85C_FE45C[0] == -1) {
                anim = D_800FD85C_FE45C[0] = func_8006ADC4_6B9C4(0x39);
            } else {
                anim = D_800FD85C_FE45C[0];
            }
        } else {
            if (D_800FDEA2_FEAA2[0] == -1) {
                anim = D_800FDEA2_FEAA2[0] = func_8006ADC4_6B9C4(0x37);
            } else {
                anim = D_800FDEA2_FEAA2[0];
            }
        }
        index = c - 'A';
    } else if (c >= 'a' && c <= 'z') {
        if (!(flags & 1)) {
            if (D_800FDEA2_FEAA2[1] == -1) {
                anim = D_800FDEA2_FEAA2[1] = func_8006ADC4_6B9C4(0x44);
            } else {
                anim = D_800FDEA2_FEAA2[1];
            }
        }
        index = c - 'a';
    } else if (c >= '0' && c <= '9') {
        if (flags & 1) {
            if (D_800FD85C_FE45C[2] == -1) {
                anim = D_800FD85C_FE45C[2] = func_8006ADC4_6B9C4(0x3A);
            } else {
                anim = D_800FD85C_FE45C[2];
            }
        } else {
            if (D_800FDEA2_FEAA2[2] == -1) {
                anim = D_800FDEA2_FEAA2[2] = func_8006ADC4_6B9C4(0x38);
            } else {
                anim = D_800FDEA2_FEAA2[2];
            }
        }
        index = c - '0';
    } else if ((c >= 0x90 && c <= 0xAF) || (c >= 0xD0 && c <= 0xEF)) {
        if (flags & 1) {
            return 0;
        }
        if (D_800FDEA2_FEAA2[4] == -1) {
            anim = D_800FDEA2_FEAA2[4] = func_8006ADC4_6B9C4(0x41);
        } else {
            anim = D_800FDEA2_FEAA2[4];
        }
        for (i = 0; i < 19; i++) {
            if (c == D_800CD014_CDC14[i]) {
                break;
            }
        }
        index = i;
    } else {
        if (flags & 1) {
            if (D_800FD85C_FE45C[3] == -1) {
                anim = D_800FD85C_FE45C[3] = func_8006ADC4_6B9C4(0x3C);
            } else {
                anim = D_800FD85C_FE45C[3];
            }
        } else {
            if (D_800FDEA2_FEAA2[3] == -1) {
                anim = D_800FDEA2_FEAA2[3] = func_8006ADC4_6B9C4(0x3B);
            } else {
                anim = D_800FDEA2_FEAA2[3];
            }
        }
        switch (c) {
            case 0x85:
                index = 7;
                break;
            case 0x84:
                index = 2;
                break;
            case 0xC2:
                index = 1;
                break;
            case 0xC4:
                index = 1;
                break;
            case 0xC5:
                index = 3;
                break;
            case 0xC3:
                index = 3;
                break;
            case 0x3D:
                index = 4;
                break;
            case 0x5C:
                index = 5;
                break;
            case 0x7D:
                index = 6;
                break;
            case '-':
            default:
                index = 0;
                break;
        }
    }
    return (anim << 16) | index;
}

s16 func_8006ADC4_6B9C4(s16 arg0) {
    void *data = DataReadTemp(arg0);
    s16 ret = SprAnimRead(data);

    DataCloseTemp(data);
    return ret;
}

void func_8006AE14_6BA14(GAMEMES *gMes) {
    func_8006985C_6A45C(gMes);
    func_80069770_6A370();
}

s32 func_8006AE38_6BA38(GAMEMES *gMes, Gfx **arg1) {
    return func_8006B1BC_6BDBC(gMes, 0xB00D9, 0xD8);
}

s32 func_8006AE5C_6BA5C(GAMEMES *gMes, char *str, s32 seNo) {
    f32 len;
    f32 i;
    f32 t;

    len = func_800A5610_A6210(str);
    if (gMes->unk04 == 0) {
        func_8006A67C_6B27C(gMes, str, 1, -1, -1);
        SprPosSet(gMes->strGId[0], 0, 160, gMes->unk64);
        gMes->unk08 = -1000;
        gMes->unk0A = 300;
        func_8007959C_7A19C(seNo);
        D_80102708_103308 = 1;
    }
    if (gMes->unk04 > gMes->unk06 || D_800FD432_FE032 || gMes->stat == 4) {
        func_8006985C_6A45C(gMes);
        return 0;
    }
    if (gMes->unk04 > gMes->unk06 - 10) {
        gMes->stat = 2;
        t = gMes->unk04 - (gMes->unk06 - 10);
        for (i = 0.0f; i < len; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f - t / 6.0f, 1.8f - t / 6.0f);
            func_80082488_83088(gMes->strGId[0], i + 1.0f, 255.0f - t * 25.5f);
        }
        gMes->unk08 += gMes->unk0A;
        gMes->unk64 += gMes->unk08 / 100.0f;
        SprPosSet(gMes->strGId[0], 0, 160, gMes->unk64);
    } else {
        for (i = 0.0f; i < len; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f, 1.8f);
        }
    }
    return 1;
}

s32 func_8006B1BC_6BDBC(GAMEMES *gMes, s32 dataNum, s32 seNo) {
    s32 i;
    s32 ret;

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 4;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006BD2C_6C92C(gMes, dataNum);
            func_8007959C_7A19C(seNo);
            D_80102708_103308 = 1;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            gMes->unk6C = gMes->unk68 = 1.0f;
            gMes->unk70 = 0.0f;
            gMes->unk03 = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            SprRotSet(gMes->strGId[0], 0, gMes->unk70);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            gMes->unk08 = 1;
            break;
        case 1:
            if (gMes->unk04 >= 25) {
                gMes->unk08 = 2;
            }
            break;
        case 2:
            gMes->unk60 += 8.0f;
            gMes->unk64 -= 6.0f;
            gMes->unk6C = gMes->unk68 -= 0.06f;
            gMes->unk03 -= 17;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            if (gMes->unk04 > gMes->unk06 - 10) {
                gMes->stat = 2;
            }
            if (gMes->unk04 >= 40) {
                gMes->unk08 = 3;
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            if (gMes->unk04 >= gMes->unk06) {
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

s32 func_8006B858_6C458(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 5;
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
            break;
        case 1:
            if (gMes->unk04 >= 10) {
                gMes->unk08 = 2;
                gMes->unk14 = -4.0f;
            }
            break;
        case 2:
            gMes->unk64 += gMes->unk14;
            gMes->unk14 += 1.5f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            if (gMes->unk64 >= 120.0f) {
                gMes->unk64 = 120.0f;
                gMes->unk14 = -6.0f;
                gMes->unk08 = 3;
            }
            break;
        case 3:
            gMes->unk64 += gMes->unk14;
            gMes->unk14 += 1.5f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            if (gMes->unk64 >= 120.0f) {
                gMes->unk64 = 120.0f;
                gMes->unk14 = -10.0f;
                gMes->unk10 = 0.0f;
                gMes->unk08 = 4;
                gMes->unk0A = 0;
                gMes->unk0C = 0;
            }
            break;
        case 4:
            gMes->unk64 += gMes->unk14;
            gMes->unk10 += 0.058333334f;
            gMes->unk68 = 1.0f - gMes->unk10;
            gMes->unk6C = 1.0f - gMes->unk10;
            gMes->unk0C += 7;
            gMes->unk14 += 1.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, func_800B7890_B8490(gMes->unk0C) * 255.0f);
            }
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            if (gMes->unk04 > gMes->unk06 - 10) {
                gMes->stat = 2;
            }
            if (++gMes->unk0A >= 12) {
                for (i = 0; i < 2; i++) {
                    func_80082488_83088(gMes->strGId[0], i, 0);
                }
                gMes->unk08 = 5;
            }
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 6;
            }
            break;
        case 6:
            func_8006985C_6A45C(gMes);
            D_80102708_103308 = 0;
            ret = 0;
            break;
    }
    return ret;
}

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

s32 func_8006BEE8_6CAE8(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 won = D_800D330C_D3F0C;
    f32 len1;
    f32 len2;
    f32 total;
    f32 i;
    s32 ret;

    len1 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0E]);
    len2 = func_800A5610_A6210(won.str);
    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 5;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0E], 1, -1, -1);
            func_8006A67C_6B27C(gMes, won.str, 1, -1, -1);
            total = len1 + len2 + 1.0f;
            gMes->unk0A = 160.0f - total * 22.0f / 2.0f + len1 * 22.0f / 2.0f;
            gMes->unk60 = gMes->unk0A;
            gMes->unk64 = 180.0f;
            gMes->unk68 = gMes->unk6C = 1.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
            }
            gMes->unk0C = 160.0f - total * 22.0f / 2.0f + len1 * 22.0f / 2.0f + len1 * 22.0f;
            gMes->unk60 = gMes->unk0C;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, 0xFF);
            }
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 1:
            gMes->unk64 = func_800B83C0_B8FC0(gMes->unk14) + 180.0f;
            gMes->unk60 = gMes->unk0C + func_800B83C0_B8FC0(gMes->unk10);
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            gMes->unk10 += 90.0f;
            gMes->unk14 += 45.0f;
            if (gMes->unk10 >= 360.0f) {
                gMes->unk10 = 0.0f;
            }
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            break;
        case 5:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 > 50) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_8006C3F4_6CFF4(GAMEMES *gMes, Gfx **arg1) {
    char buf[] = "LOSES";
    f32 len1;
    f32 len2;
    f32 x;
    f32 t;
    s16 i;

    len1 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk08]);
    len2 = func_800A5610_A6210(buf);
    if (gMes->unk04 == 0) {
        func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk08], 1, -1, -1);
        func_8006A67C_6B27C(gMes, buf, 1, -1, -1);
        x = (320.0f - (len1 + len2 + 1.0f) * 24.0f) / 2.0f;
        SprPosSet(gMes->strGId[0], 0, x + len1 * 24.0f / 2.0f, gMes->unk64 + 40.0f);
        SprPosSet(gMes->strGId[1], 0, 320.0f - x - len2 * 24.0f / 2.0f, gMes->unk64 + 40.0f);
        for (i = 0; i < len1; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, 0x8000);
        }
        for (i = 0; i < len2; i++) {
            SprAttrSet(gMes->strGId[1], i + 1, 0x8000);
        }
        gMes->unk0A = 0;
    }
    if (D_800FD432_FE032 || gMes->stat == 4) {
        func_8006985C_6A45C(gMes);
        return 0;
    }
    if (gMes->unk04 >= 81) {
        gMes->stat = 2;
    }
    if (gMes->unk04 >= 51) {
        if (!(++gMes->unk0A & 0x40)) {
            return 1;
        }
        {
            t = gMes->unk0A & 0x1F;
            t = func_800B7890_B8490(t * (360.0f / 31.0f)) * 55.0f + 200.0f;
            for (i = 0; i < len1; i++) {
                func_80082488_83088(gMes->strGId[0], i + 1, t);
            }
            for (i = 0; i < len2; i++) {
                func_80082488_83088(gMes->strGId[1], i + 1, t);
            }
        }
    } else {
        t = gMes->unk04;
        if (t <= 30.0f) {
            for (i = 0; i < len1; i++) {
                SprAttrReset(gMes->strGId[0], i + 1, 0x8000);
                func_80082488_83088(gMes->strGId[0], i + 1, t * 8.5f);
            }
        }
        t = gMes->unk04 - 20;
        if (t <= 30.0f && t > 0.0f) {
            for (i = 0; i < len2; i++) {
                SprAttrReset(gMes->strGId[1], i + 1, 0x8000);
                func_80082488_83088(gMes->strGId[1], i + 1, t * 8.5f);
            }
        }
    }
    return 1;
}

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

s32 func_8006D55C_6E15C(GAMEMES *gMes, Gfx **gfx) {
    return func_8006D580_6E180(gMes, "GREAT\xC4", -1);
}

s32 func_8006D580_6E180(GAMEMES *gMes, char *str, s16 seId) {
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 x2;
    f32 x3;
    f32 y2;
    f32 ofs2;
    s32 ang;
    f32 neg;
    f32 y;
    f32 ofs;
    s16 time;
    s16 i;

    if (gMes->unk04 == 0) {
        func_8006A67C_6B27C(gMes, str, 1, -1, -1);
        SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
        gMes->unk08 = func_800A5610_A6210(str);
        for (i = 0; i < gMes->unk08; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, 0x8000);
        }
        D_80102708_103308 = 1;
    }
    if (D_800FD432_FE032 != 0 || gMes->stat == 4) {
        func_8006985C_6A45C(gMes);
        return 0;
    }
    if (gMes->unk04 == 20 && seId != -1) {
        func_8007959C_7A19C(seId);
    }
    if (gMes->unk04 >= 69) {
        gMes->stat = 2;
    }
    if (gMes->unk04 > 20 && gMes->unk04 < 39) {
        time = gMes->unk04 - 20;
        for (i = 0; i < gMes->unk08; i++) {
            scaleX = func_800B83C0_B8FC0(time * 10) * 0.5f + 1.0;
            scaleY = func_800B83C0_B8FC0(time * 10) * 0.5f + 1.0;
            SprScaleSet(gMes->strGId[0], i + 1, scaleX, scaleY);
        }
    } else if (gMes->unk04 < 16) {
        for (i = 0; i < gMes->unk08; i++) {
            time = gMes->unk04;
            if (time < 0 || time >= 15) {
                SprPosSet(gMes->strGId[0], i + 1, -(gMes->unk08 * 22) / 2 + i * 22 + 12, 0);
            } else {
                ofs = func_800B83C0_B8FC0(i * 10 + 430) * 100.0f;
                x2 = gMes->unk08 * -11 + 12;
                if (!(i & 1)) {
                    ofs = -ofs;
                }
                x = x2 - ofs;
                y = -(func_800B7890_B8490(i * 20 + 430) * 50.0f);
                SprAttrReset(gMes->strGId[0], i + 1, 0x8000);
                ofs2 = (15 - time) * 10 + func_800B83C0_B8FC0(time * 20 + (ang = i * 10 + 130)) * 100.0f;
                x3 = x + i * 22;
                if (!(i & 1)) {
                    neg = -ofs2;
                    x = x3 + neg;
                } else {
                    x = x3 + ofs2;
                }
                y2 = y + func_800B7890_B8490(time * 20 - -(i * 20 + 130)) * 50.0f;
                SprPosSet(gMes->strGId[0], i + 1, x, y2);
            }
        }
    }
    return 1;
}

s32 func_8006DA60_6E660(GAMEMES *gMes, Gfx **gfx) {
    return func_8006D580_6E180(gMes, "BRAVO\xC4", -1);
}

s32 func_8006DA84_6E684(GAMEMES *gMes, Gfx **gfx) {
    return func_8006D580_6E180(gMes, "STRIKE\xC4", 0xD2);
}

s32 func_8006DAA8_6E6A8(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    f32 x;
    char *str1 = "NEW";
    char *str2 = "RECORD";

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 4;
    }
    ret = 1;
    n1 = func_800A5610_A6210(str1);
    n2 = func_800A5610_A6210(str2);
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, str1, 1, -1, -1);
            func_8006A67C_6B27C(gMes, str2, 1, -1, -1);
            gMes->unk68 = gMes->unk6C = 0.5f;
            x = 160.0f - ((n1 + n2 + 1) * 11 * gMes->unk68 - n1 * 11 * gMes->unk6C);
            SprPosSet(gMes->strGId[0], 0, gMes->unk60 - 160.0f + x, gMes->unk64);
            gMes->unk03 = 0;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            x = (n1 + n2 + 1) * 11 * gMes->unk68 - n2 * 11 * gMes->unk6C + 160.0f;
            gMes->unk70 = 0.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60 - 160.0f + x, gMes->unk64);
            SprRotSet(gMes->strGId[1], 0, gMes->unk70);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk6C, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            D_80102708_103308 = 1;
            gMes->unk08 = 1;
            gMes->unk10 = 90.0f;
            break;
        case 1:
            gMes->unk10 += 21.0f;
            gMes->unk68 += 0.016666668f;
            gMes->unk6C = 1.0f - func_800B83C0_B8FC0(gMes->unk10) * 0.5f;
            x = 160.0f - ((n1 + n2 + 1) * 11 * gMes->unk68 - n1 * 11 * gMes->unk68);
            gMes->unk70 += 12.0f;
            gMes->unk03 += 8;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60 - 160.0f + x, gMes->unk64);
            SprRotSet(gMes->strGId[0], 0, gMes->unk70);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            x = (n1 + n2 + 1) * 11 * gMes->unk68 - n2 * 11 * gMes->unk68 + 160.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60 - 160.0f + x, gMes->unk64);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk6C, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            if (gMes->unk04 >= 30) {
                gMes->stat = 2;
                SprRotSet(gMes->strGId[0], 0, 0.0f);
                for (i = 0; i < n1; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0; i < n2; i++) {
                    func_80082488_83088(gMes->strGId[1], i + 1, 0xFF);
                }
                gMes->unk0A = 30;
                gMes->unk08 = 2;
            }
            break;
        case 2:
            if (--gMes->unk0A == -1) {
                gMes->unk0A = 0xFF;
                gMes->unk08 = 3;
            }
            break;
        case 3:
            if ((gMes->unk0A -= 16) <= 0) {
                gMes->unk0A = 0;
                gMes->unk08 = 4;
            }
            for (i = 0; i < n1; i++) {
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk0A);
            }
            for (i = 0; i < n2; i++) {
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk0A);
            }
            break;
        case 4:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 == 10) {
        func_8007959C_7A19C(0xD3);
    }
    if (gMes->unk04 >= 31) {
        gMes->stat = 2;
    }
    return ret;
}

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

s32 func_8006E71C_6F31C(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 4;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006BD2C_6C92C(gMes, 0xB00E1);
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, 120);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, 0.0f, 2.0f);
            }
            D_80102708_103308 = 1;
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->unk68 = func_800B83C0_B8FC0(gMes->unk10);
            gMes->unk6C = 2.0f - (1.0f - func_800B7890_B8490(gMes->unk10));
            gMes->unk10 += 9.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
            }
            if (gMes->unk04 < 10) {
                break;
            }
            gMes->unk08 = 2;
            gMes->unk10 = 90.0f;
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
            }
        case 2:
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
            }
            gMes->unk68 = 1.5f - ABS(func_800B83C0_B8FC0(gMes->unk10)) * 0.5f;
            gMes->unk6C = ABS(func_800B83C0_B8FC0(gMes->unk10)) * 0.7f + 0.3f;
            gMes->unk10 += 12.0f;
            if (gMes->unk04 >= 25) {
                for (i = 0; i < 2; i++) {
                }
                gMes->unk08 = 3;
                gMes->unk10 = 0.0f;
            }
            break;
        case 3:
            gMes->unk03 = func_800B7890_B8490(gMes->unk10) * 55.0f + 200.0f;
            gMes->unk10 += 20.0f;
            for (i = 0; i < 2; i++) {
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 4;
            }
            break;
        case 4:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 == 10) {
        func_8007959C_7A19C(0xD9);
    }
    if (gMes->unk04 > 50) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_8006EB78_6F778(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    char *str1 = "READY";
    char *str2 = "GO\xC4";

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 6;
    }
    ret = 1;
    n1 = func_800A5610_A6210(str1);
    n2 = func_800A5610_A6210(str2);
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, str1, 1, -1, -1);
            func_8006A67C_6B27C(gMes, str2, 1, -1, -1);
            gMes->unk68 = 0.5f;
            gMes->unk03 = 0;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            for (i = 0; i < n2; i++) {
                SprAttrSet(gMes->strGId[1], i + 1, 0x8000);
            }
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            gMes->unk08 = 1;
            gMes->unk0C = 0;
            gMes->unk0A = 0;
            break;
        case 1:
            gMes->unk68 += 0.1f;
            gMes->unk03 += 25;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            if (gMes->unk04 >= 10) {
                for (i = 0; i < n1; i++) {
                    SprScaleSet(gMes->strGId[0], i + 1, 1.5f, 1.5f);
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
                gMes->unk08 = 2;
            }
            break;
        case 2:
            if (gMes->unk04 >= 35) {
                gMes->unk08 = 3;
            }
            break;
        case 3:
            gMes->unk68 += 0.05f;
            gMes->unk03 -= 51;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            if (gMes->unk04 >= 40) {
                for (i = 0; i < n1; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0);
                }
                gMes->unk08 = 4;
            }
            break;
        case 4:
            gMes->unk68 = gMes->unk6C = func_800B83C0_B8FC0(gMes->unk0A * 15) * 3.0f;
            for (i = 0; i < n2; i++) {
                SprAttrReset(gMes->strGId[1], i + 1, 0x8000);
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
            }
            gMes->unk0A++;
            if (gMes->unk04 >= 50) {
                if (D_800CCFC8_CDBC8[func_80068D50_69950()] != -1) {
                    func_8007959C_7A19C(D_800CCFC0_CDBC0[D_800CCFC8_CDBC8[func_80068D50_69950()]]);
                }
                gMes->unk08 = 5;
                gMes->unk03 = 0xFF;
            }
            break;
        case 5:
            gMes->stat = 2;
            gMes->unk03 -= 51;
            for (i = 0; i < n2; i++) {
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            gMes->unk0C++;
            if (gMes->unk04 >= 55) {
                for (i = 0; i < n2; i++) {
                    SprAttrSet(gMes->strGId[1], i + 1, 0x8000);
                }
                gMes->unk08 = 6;
            }
            break;
        case 6:
            func_8006985C_6A45C(gMes);
            D_80102708_103308 = 0;
            ret = 0;
            break;
    }
    if (gMes->unk04 == 10) {
        func_8007959C_7A19C(0xCF);
    }
    if (gMes->unk04 == 35) {
        func_8007959C_7A19C(0xD0);
    }
    return ret;
}

s32 func_8006F10C_6FD0C(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 won = D_800D330C_D3F0C;
    f32 len1;
    f32 len2;
    f32 len3;
    f32 i;
    s32 ret;

    len1 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0C]);
    len2 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0E]);
    len3 = func_800A5610_A6210(won.str);
    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 5;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0C], 1, -1, -1);
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0E], 1, -1, -1);
            func_8006A67C_6B27C(gMes, won.str, 1, -1, -1);
            gMes->unk60 = 85.0f;
            gMes->unk64 = 0.0f;
            gMes->unk68 = gMes->unk6C = 1.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
            }
            gMes->unk60 = 220.0f;
            if (gMes->unk0C == 5) {
                gMes->unk60 = 236.0f;
            }
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, 0xFF);
            }
            for (i = 0.0f; i < len3; i++) {
                SprAttrSet(gMes->strGId[2], i + 1, 0x8000);
            }
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 1.5f;
            break;
        case 1:
            gMes->unk10 += gMes->unk14;
            gMes->unk64 += gMes->unk10;
            gMes->unk60 = 85.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            gMes->unk60 = 220.0f;
            if (gMes->unk0C == 5) {
                gMes->unk60 = 236.0f;
            }
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            if (gMes->unk04 >= 15) {
                gMes->unk08 = 2;
                gMes->unk10 = -12.0f;
                gMes->unk14 = 1.0f;
            }
            break;
        case 2:
            gMes->unk10 += gMes->unk14;
            gMes->unk64 += gMes->unk10;
            gMes->unk60 = 85.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            gMes->unk60 = 220.0f;
            if (gMes->unk0C == 5) {
                gMes->unk60 = 236.0f;
            }
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            if (gMes->unk04 >= 25) {
                gMes->unk08 = 3;
                gMes->unk0A = gMes->unk64;
            }
            break;
        case 3:
            gMes->unk60 = 170.0f;
            gMes->unk64 = 145.0f;
            gMes->unk68 = gMes->unk6C = 1.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[2], i + 1, 0xFF);
                SprAttrReset(gMes->strGId[2], i + 1, 0x8000);
            }
            gMes->unk08 = 4;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 4:
            gMes->unk60 = func_800B83C0_B8FC0(gMes->unk10) + 170.0f;
            gMes->unk64 = func_800B83C0_B8FC0(gMes->unk14) + 145.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            gMes->unk10 += 90.0f;
            gMes->unk14 += 45.0f;
            if (gMes->unk10 >= 360.0f) {
                gMes->unk10 = 0.0f;
            }
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            break;
        case 5:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 > 50) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_8006F924_70524(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 3;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006BD2C_6C92C(gMes, 0xB00DF);
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            D_80102708_103308 = 1;
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            gMes->unk68 = gMes->unk6C = 0.5f;
            gMes->unk70 = 0.0f;
            gMes->unk03 = 0xFF;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            SprRotSet(gMes->strGId[0], 0, gMes->unk70);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            gMes->unk08 = 1;
            break;
        case 1:
            gMes->unk6C = gMes->unk68 = gMes->unk68 + 0.05f;
            gMes->unk70 += 36.0f;
            SprRotSet(gMes->strGId[0], 0, gMes->unk70);
            for (i = 0; i < 2; i++) {
                SprScaleSet(gMes->strGId[0], i, gMes->unk68, gMes->unk6C);
            }
            if (gMes->unk04 >= 10) {
                SprRotSet(gMes->strGId[0], 0, 0.0f);
                for (i = 0; i < 2; i++) {
                    SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
                }
                gMes->unk08 = 2;
                gMes->unk10 = 0.0f;
            }
            break;
        case 2:
            gMes->unk03 = func_800B7890_B8490(gMes->unk10) * 55.0f + 200.0f;
            gMes->unk10 += 20.0f;
            for (i = 0; i < 2; i++) {
                func_80082488_83088(gMes->strGId[0], i, gMes->unk03);
            }
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 3;
            }
            break;
        case 3:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 == 30) {
        func_8007959C_7A19C(0xDA);
    }
    if (gMes->unk04 == 50) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_8006FCE4_708E4(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 won = D_800D330C_D3F0C;
    f32 len1;
    f32 len2;
    f32 len3;
    f32 len4;
    f32 i;
    s32 ret;

    len1 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0A]);
    len2 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0C]);
    len3 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0E]);
    len4 = func_800A5610_A6210(won.str);
    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 5;
    }
    ret = 1;
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0A], 1, -1, -1);
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0C], 1, -1, -1);
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0E], 1, -1, -1);
            func_8006A67C_6B27C(gMes, won.str, 1, -1, -1);
            gMes->unk60 = 95.0f;
            gMes->unk64 = 80.0f;
            gMes->unk68 = gMes->unk6C = 0.5f;
            gMes->unk03 = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk60 = 210.0f;
            gMes->unk64 = 80.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            gMes->unk60 = 155.0f;
            gMes->unk64 = 140.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[2], i + 1, gMes->unk03);
            }
            for (i = 0.0f; i < len4; i++) {
                SprAttrSet(gMes->strGId[3], i + 1, 0x8000);
            }
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->unk60 = 95.0f + gMes->unk10 / 30.0f * 137.0f;
            gMes->unk64 = 80.0f + gMes->unk10 / 30.0f * 37.0f;
            gMes->unk68 = gMes->unk6C = gMes->unk10 / 30.0f * 0.5f + 0.5f;
            gMes->unk03 += 8;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk60 = 210.0f - gMes->unk10 / 30.0f * 127.0f;
            gMes->unk64 = 80.0f + gMes->unk10 / 30.0f * 37.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            gMes->unk60 = 155.0f;
            gMes->unk64 = 140.0f - gMes->unk10 / 30.0f * 60.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[2], i + 1, gMes->unk03);
            }
            gMes->unk10 += 1.0f;
            if (gMes->unk04 >= 30) {
                for (i = 0.0f; i < len1; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len2; i++) {
                    func_80082488_83088(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len3; i++) {
                    func_80082488_83088(gMes->strGId[2], i + 1, 0xFF);
                }
                gMes->unk08 = 2;
            }
            break;
        case 2:
            gMes->unk60 = 170.0f;
            gMes->unk64 = 145.0f;
            gMes->unk68 = gMes->unk6C = 1.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len4; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[3], i + 1, 0xFF);
                SprAttrReset(gMes->strGId[3], i + 1, 0x8000);
            }
            gMes->unk08 = 3;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 3:
            gMes->unk60 = func_800B83C0_B8FC0(gMes->unk10) + 170.0f;
            gMes->unk64 = func_800B83C0_B8FC0(gMes->unk14) + 145.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->unk60, gMes->unk64);
            gMes->unk10 += 90.0f;
            gMes->unk14 += 45.0f;
            if (gMes->unk10 >= 360.0f) {
                gMes->unk10 = 0.0f;
            }
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            break;
        case 5:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 >= 51) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_800708AC_714AC(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 won = D_800D330C_D3F0C;
    f32 len1;
    f32 len2;
    f32 len3;
    f32 len4;
    f32 len5;
    f32 i;
    s32 ret;

    len1 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk08]);
    len2 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0A]);
    len3 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0C]);
    len4 = func_800A5610_A6210(D_800CD028_CDC28[gMes->unk0E]);
    len5 = func_800A5610_A6210(won.str);
    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk10 = 5.0f;
    }
    ret = 1;
    switch ((s32)gMes->unk10) {
        case 0:
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk08], 1, -1, -1);
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0A], 1, -1, -1);
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0C], 1, -1, -1);
            func_8006A67C_6B27C(gMes, D_800CD028_CDC28[gMes->unk0E], 1, -1, -1);
            func_8006A67C_6B27C(gMes, won.str, 1, -1, -1);
            gMes->unk60 = 50.0f;
            gMes->unk64 = 45.0f;
            gMes->unk68 = gMes->unk6C = 0.5f;
            gMes->unk03 = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk60 = 260.0f;
            gMes->unk64 = 45.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            gMes->unk60 = 50.0f;
            gMes->unk64 = 200.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[2], i + 1, gMes->unk03);
            }
            gMes->unk60 = 260.0f;
            gMes->unk64 = 200.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len4; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[3], i + 1, gMes->unk03);
            }
            for (i = 0.0f; i < len5; i++) {
                SprAttrSet(gMes->strGId[4], i + 1, 0x8000);
            }
            gMes->unk10 = 1.0f;
            gMes->unk14 = 0.0f;
            break;
        case 1:
            gMes->unk60 = 50.0f + gMes->unk14 / 30.0f * 45.0f;
            gMes->unk64 = 45.0f + gMes->unk14 / 30.0f * 50.0f;
            gMes->unk68 = gMes->unk6C = gMes->unk14 / 30.0f * 0.5f + 0.5f;
            gMes->unk03 += 8;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk60 = 260.0f - gMes->unk14 / 30.0f * 45.0f;
            gMes->unk64 = 45.0f + gMes->unk14 / 30.0f * 50.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            gMes->unk60 = 50.0f + gMes->unk14 / 30.0f * 45.0f;
            gMes->unk64 = 200.0f - gMes->unk14 / 30.0f * 50.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[2], i + 1, gMes->unk03);
            }
            gMes->unk60 = 260.0f - gMes->unk14 / 30.0f * 45.0f;
            gMes->unk64 = 200.0f - gMes->unk14 / 30.0f * 50.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len4; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[3], i + 1, gMes->unk03);
            }
            gMes->unk14 += 1.0f;
            if (gMes->unk04 >= 30) {
                for (i = 0.0f; i < len1; i++) {
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len2; i++) {
                    func_80082488_83088(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len3; i++) {
                    func_80082488_83088(gMes->strGId[2], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len4; i++) {
                    func_80082488_83088(gMes->strGId[3], i + 1, 0xFF);
                }
                gMes->unk10 = 2.0f;
            }
            break;
        case 2:
            gMes->unk60 = 160.0f;
            gMes->unk64 = 120.0f;
            gMes->unk68 = gMes->unk6C = 1.0f;
            SprPosSet(gMes->strGId[4], 0, gMes->unk60, gMes->unk64);
            for (i = 0.0f; i < len5; i++) {
                SprScaleSet(gMes->strGId[4], i + 1, gMes->unk68, gMes->unk6C);
                func_80082488_83088(gMes->strGId[4], i + 1, 0xFF);
                SprAttrReset(gMes->strGId[4], i + 1, 0x8000);
            }
            gMes->unk10 = 3.0f;
            gMes->unk14 = 0.0f;
            break;
        case 3:
            gMes->unk60 = 95.0f - gMes->unk14 / 10.0f * 15.0f;
            gMes->unk64 = 95.0f - gMes->unk14 / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            gMes->unk60 = 215.0f + gMes->unk14 / 10.0f * 15.0f;
            gMes->unk64 = 95.0f - gMes->unk14 / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            gMes->unk60 = 95.0f - gMes->unk14 / 10.0f * 15.0f;
            gMes->unk64 = 150.0f + gMes->unk14 / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[2], 0, gMes->unk60, gMes->unk64);
            gMes->unk60 = 215.0f + gMes->unk14 / 10.0f * 15.0f;
            gMes->unk64 = 150.0f + gMes->unk14 / 10.0f * 10.0f;
            SprPosSet(gMes->strGId[3], 0, gMes->unk60, gMes->unk64);
            gMes->unk14 += 1.0f;
            if (gMes->unk04 >= 40) {
                gMes->unk10 = 4.0f;
                gMes->unk14 = 0.0f;
                gMes->unk18 = 0.0f;
            }
            break;
        case 4:
            gMes->unk60 = func_800B83C0_B8FC0(gMes->unk14) + 160.0f;
            gMes->unk64 = func_800B83C0_B8FC0(gMes->unk18) + 120.0f;
            SprPosSet(gMes->strGId[4], 0, gMes->unk60, gMes->unk64);
            gMes->unk14 += 90.0f;
            gMes->unk18 += 45.0f;
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            if (gMes->unk18 >= 360.0f) {
                gMes->unk18 = 0.0f;
            }
            break;
        case 5:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 >= 51) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_80071928_72528(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    char *str1 = "GOT";
    char *str2 = "ITEM\xC4";

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 4;
    }
    ret = 1;
    n1 = func_800A5610_A6210(str1);
    n2 = func_800A5610_A6210(str2);
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, str1, 1, -1, -1);
            func_8006A67C_6B27C(gMes, str2, 1, -1, -1);
            gMes->unk68 = gMes->unk6C = 0.5f;
            gMes->unk60 = func_800B7890_B8490(0.0f) * 55.0f + 149.0f;
            gMes->unk64 = func_800B83C0_B8FC0(0.0f) * 55.0f + 120.0f;
            gMes->unk03 = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk60 = func_800B7890_B8490(180.0f) * 55.0f + 149.0f;
            gMes->unk64 = func_800B83C0_B8FC0(180.0f) * 55.0f + 120.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk6C, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, 0);
            }
            D_80102708_103308 = 1;
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 180.0f;
            break;
        case 1:
            gMes->unk10 += 12.0f;
            gMes->unk14 += 12.0f;
            gMes->unk6C = gMes->unk68 = gMes->unk68 + 0.033333335f;
            gMes->unk60 = func_800B7890_B8490(gMes->unk10) * 55.0f + 149.0f;
            gMes->unk64 = func_800B83C0_B8FC0(gMes->unk10) * 55.0f + 120.0f;
            gMes->unk03 += 17;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk60 = func_800B7890_B8490(gMes->unk14) * 55.0f + 149.0f;
            gMes->unk64 = func_800B83C0_B8FC0(gMes->unk14) * 55.0f + 120.0f;
            SprPosSet(gMes->strGId[1], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk6C, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            if (gMes->unk04 >= 15) {
                gMes->unk08 = 2;
                gMes->unk10 = 630.0f;
            }
            break;
        case 2:
            gMes->unk6C = gMes->unk68 = func_800B83C0_B8FC0(gMes->unk10) * 0.1f + 1.1f;
            gMes->unk10 += 36.0f;
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
            }
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk68, gMes->unk68);
            }
            if (gMes->unk04 >= 35) {
                for (i = 0; i < n1; i++) {
                    SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                for (i = 0; i < n2; i++) {
                    SprScaleSet(gMes->strGId[1], i + 1, 1.0f, 1.0f);
                }
                gMes->unk08 = 3;
            }
            break;
        case 3:
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 4;
            }
            break;
        case 4:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 == 1) {
        func_8007959C_7A19C(0xF0);
    }
    if (gMes->unk04 >= 31) {
        gMes->stat = 2;
    }
    return ret;
}

s32 func_80071FDC_72BDC(GAMEMES *gMes, Gfx **arg1) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    s32 n3;
    char *str1 = "GOT";
    char *str2 = "ITEM";
    char *str3 = "\xC3";

    if (D_800FD432_FE032 || gMes->stat == 4) {
        gMes->unk08 = 5;
    }
    ret = 1;
    n1 = func_800A5610_A6210(str1);
    n2 = func_800A5610_A6210(str2);
    n3 = func_800A5610_A6210(str3);
    switch (gMes->unk08) {
        case 0:
            func_8006A67C_6B27C(gMes, str1, 1, -1, -1);
            func_8006A67C_6B27C(gMes, str2, 1, -1, -1);
            func_8006A67C_6B27C(gMes, str3, 1, -1, -1);
            gMes->unk68 = gMes->unk6C = 0.5f;
            gMes->unk60 = 99.0f;
            gMes->unk64 = 45.0f;
            gMes->unk03 = 0;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk0A = 189;
            gMes->unk0C = 195;
            SprPosSet(gMes->strGId[1], 0, gMes->unk0A, 195);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk6C, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            SprPosSet(gMes->strGId[2], 0, gMes->unk0A, gMes->unk0C);
            for (i = 0; i < n3; i++) {
                SprAttrSet(gMes->strGId[2], 1, 0x8000);
                SprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                func_80082488_83088(gMes->strGId[2], i + 1, 0xFF);
            }
            D_80102708_103308 = 1;
            gMes->unk08 = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->unk10 += 12.0f;
            gMes->unk6C = gMes->unk68 = gMes->unk68 + 0.033333335f;
            gMes->unk60 = func_800B83C0_B8FC0(gMes->unk10) * 20.0f + 94.0f;
            gMes->unk64 += 5.0f;
            gMes->unk03 += 17;
            SprPosSet(gMes->strGId[0], 0, gMes->unk60, gMes->unk64);
            for (i = 0; i < n1; i++) {
                SprScaleSet(gMes->strGId[0], i + 1, gMes->unk68, gMes->unk68);
                func_80082488_83088(gMes->strGId[0], i + 1, gMes->unk03);
            }
            gMes->unk0A = func_800B83C0_B8FC0(gMes->unk10) * 20.0f + 194.0f;
            gMes->unk0C -= 5;
            SprPosSet(gMes->strGId[1], 0, gMes->unk0A, gMes->unk0C);
            for (i = 0; i < n2; i++) {
                SprScaleSet(gMes->strGId[1], i + 1, gMes->unk6C, gMes->unk6C);
                func_80082488_83088(gMes->strGId[1], i + 1, gMes->unk03);
            }
            if (gMes->unk04 >= 15) {
                gMes->unk0A = 330;
                SprPosSet(gMes->strGId[2], 0, 330, gMes->unk0C);
                for (i = 0; i < n1; i++) {
                    SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                    func_80082488_83088(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0; i < n2; i++) {
                    SprScaleSet(gMes->strGId[1], i + 1, 1.0f, 1.0f);
                    func_80082488_83088(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0; i < n3; i++) {
                    SprAttrReset(gMes->strGId[2], i + 1, 0x8000);
                    SprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                    func_80082488_83088(gMes->strGId[2], i + 1, 0xFF);
                }
                gMes->unk08 = 2;
            }
            break;
        case 2:
            gMes->unk0A -= 16;
            SprPosSet(gMes->strGId[2], 0, gMes->unk0A, gMes->unk0C);
            if (gMes->unk04 >= 20) {
                gMes->unk08 = 3;
                gMes->unk10 = 630.0f;
            }
            break;
        case 3:
            gMes->unk68 = func_800B83C0_B8FC0(gMes->unk10) * 0.5f + 1.5f;
            gMes->unk10 += 36.0f;
            for (i = 0; i < n3; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, gMes->unk68, gMes->unk68);
            }
            if (gMes->unk04 >= 40) {
                for (i = 0; i < n3; i++) {
                    SprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                }
                gMes->unk08 = 4;
            }
            break;
        case 4:
            if (gMes->unk04 >= gMes->unk06) {
                gMes->unk08 = 5;
            }
            break;
        case 5:
            func_8006985C_6A45C(gMes);
            ret = 0;
            break;
    }
    if (gMes->unk04 == 1) {
        func_8007959C_7A19C(0xF1);
    }
    if (gMes->unk04 >= 31) {
        gMes->stat = 2;
    }
    return ret;
}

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
