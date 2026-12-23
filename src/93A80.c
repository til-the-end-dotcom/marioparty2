#include "common.h"
#include "game/hvq.h"
#include "types.h"

typedef struct HvqBlockState {
    u8 *aboveMode;
    u8 *aboveMean;
    u8 *currentMode;
    u8 *currentMean;
    u8 *belowMode;
    u8 *belowMean;
    u8 rightMode;
    u8 rightMean;
    u8 mode;
    u8 mean;
    u8 leftMean;
} HvqBlockState;

extern HvqBlockState D_800F0A98_F1698;
extern s16 D_800F1398_F1F98[16];
extern u16 D_800F1306_F1F06;
extern void (*D_800EDF14_EEB14)(u16 *, s16 *, s16 *, s16 *);
extern HvqBlockState D_800F0AB8_F16B8;
extern s16 D_800F13B8_F1FB8[16];
extern s32 D_800EDF10_EEB10;
extern HvqBlockState D_800F0A58_F1658;
extern s16 D_800F1318_F1F18[64];
extern s32 D_800F1310_F1F10;
extern HvqBlockState D_800F0A78_F1678;
extern u8 *D_800F12EC_F1EEC[3];
extern u8 *D_800F12E0_F1EE0[3];
extern u16 D_800F1308_F1F08;
extern u16 D_800F1300_F1F00;
extern s32 D_800F1314_F1F14;
extern u8 D_800EDC10_EE810[768];
extern u8 D_800ED910_EE510[768];
extern s32 D_800F0AE0_F16E0[512];

void func_800932E4_93EE4(s16 *output, HvqBlockState *state, s32 component);
void func_8009576C_9636C(u16 *output);

INCLUDE_ASM("asm/nonmatchings/93A80", func_80092E80_93A80);

INCLUDE_ASM("asm/nonmatchings/93A80", func_80093134_93D34);

INCLUDE_ASM("asm/nonmatchings/93A80", func_800932E4_93EE4);

INCLUDE_ASM("asm/nonmatchings/93A80", func_80094058_94C58);

INCLUDE_ASM("asm/nonmatchings/93A80", func_800945F0_951F0);

void func_8009576C_9636C(u16 *output) {
    s32 count;

    D_800F0A98_F1698.rightMode = *D_800F0A98_F1698.currentMode;
    D_800F0A98_F1698.rightMean = D_800F0A98_F1698.leftMean = *D_800F0A98_F1698.currentMean;
    D_800F0AB8_F16B8.rightMode = *D_800F0AB8_F16B8.currentMode;
    D_800F0AB8_F16B8.rightMean = D_800F0AB8_F16B8.leftMean = *D_800F0AB8_F16B8.currentMean;
    D_800F0A58_F1658.rightMode = *D_800F0A58_F1658.currentMode;
    D_800F0A58_F1658.rightMean = D_800F0A58_F1658.leftMean = *D_800F0A58_F1658.currentMean;
    if (D_800EDF10_EEB10) {
        D_800F0A78_F1678.rightMode = *D_800F0A78_F1678.currentMode;
        D_800F0A78_F1678.rightMean = D_800F0A78_F1678.leftMean = *D_800F0A78_F1678.currentMean;
    }

    for (count = D_800F1306_F1F06 - 1; count > 0; count--) {
        D_800F0A58_F1658.mode = D_800F0A58_F1658.rightMode;
        D_800F0A58_F1658.rightMode = *++D_800F0A58_F1658.currentMode;
        D_800F0A58_F1658.mean = D_800F0A58_F1658.rightMean;
        D_800F0A58_F1658.rightMean = *++D_800F0A58_F1658.currentMean;
        func_800932E4_93EE4(D_800F1318_F1F18, &D_800F0A58_F1658, 0);
        D_800F0A58_F1658.mode = D_800F0A58_F1658.rightMode;
        D_800F0A58_F1658.rightMode = *++D_800F0A58_F1658.currentMode;
        D_800F0A58_F1658.mean = D_800F0A58_F1658.rightMean;
        D_800F0A58_F1658.rightMean = *++D_800F0A58_F1658.currentMean;
        func_800932E4_93EE4(D_800F1318_F1F18 + 16, &D_800F0A58_F1658, 0);
        if (D_800EDF10_EEB10) {
            D_800F0A78_F1678.mode = D_800F0A78_F1678.rightMode;
            D_800F0A78_F1678.rightMode = *++D_800F0A78_F1678.currentMode;
            D_800F0A78_F1678.mean = D_800F0A78_F1678.rightMean;
            D_800F0A78_F1678.rightMean = *++D_800F0A78_F1678.currentMean;
            func_800932E4_93EE4(D_800F1318_F1F18 + 32, &D_800F0A78_F1678, 0);
            D_800F0A78_F1678.mode = D_800F0A78_F1678.rightMode;
            D_800F0A78_F1678.rightMode = *++D_800F0A78_F1678.currentMode;
            D_800F0A78_F1678.mean = D_800F0A78_F1678.rightMean;
            D_800F0A78_F1678.rightMean = *++D_800F0A78_F1678.currentMean;
            func_800932E4_93EE4(D_800F1318_F1F18 + 48, &D_800F0A78_F1678, 0);
        }
        D_800F0A98_F1698.mode = D_800F0A98_F1698.rightMode;
        D_800F0A98_F1698.rightMode = *++D_800F0A98_F1698.currentMode;
        D_800F0A98_F1698.mean = D_800F0A98_F1698.rightMean;
        D_800F0A98_F1698.rightMean = *++D_800F0A98_F1698.currentMean;
        func_800932E4_93EE4(D_800F1398_F1F98, &D_800F0A98_F1698, 1);
        D_800F0AB8_F16B8.mode = D_800F0AB8_F16B8.rightMode;
        D_800F0AB8_F16B8.rightMode = *++D_800F0AB8_F16B8.currentMode;
        D_800F0AB8_F16B8.mean = D_800F0AB8_F16B8.rightMean;
        D_800F0AB8_F16B8.rightMean = *++D_800F0AB8_F16B8.currentMean;
        func_800932E4_93EE4(D_800F13B8_F1FB8, &D_800F0AB8_F16B8, 2);
        D_800EDF14_EEB14(output, D_800F1318_F1F18, D_800F1398_F1F98, D_800F13B8_F1FB8);
        output += D_800F1310_F1F10;
    }

    /* Repeat the rightmost mode and mean at the image boundary. */
    D_800F0A58_F1658.mode = D_800F0A58_F1658.rightMode;
    D_800F0A58_F1658.rightMode = *++D_800F0A58_F1658.currentMode;
    D_800F0A58_F1658.mean = D_800F0A58_F1658.rightMean;
    D_800F0A58_F1658.rightMean = *++D_800F0A58_F1658.currentMean;
    func_800932E4_93EE4(D_800F1318_F1F18, &D_800F0A58_F1658, 0);
    D_800F0A58_F1658.mode = D_800F0A58_F1658.rightMode;
    D_800F0A58_F1658.currentMode++;
    D_800F0A58_F1658.mean = D_800F0A58_F1658.rightMean;
    D_800F0A58_F1658.currentMean++;
    func_800932E4_93EE4(D_800F1318_F1F18 + 16, &D_800F0A58_F1658, 0);
    if (D_800EDF10_EEB10) {
        D_800F0A78_F1678.mode = D_800F0A78_F1678.rightMode;
        D_800F0A78_F1678.rightMode = *++D_800F0A78_F1678.currentMode;
        D_800F0A78_F1678.mean = D_800F0A78_F1678.rightMean;
        D_800F0A78_F1678.rightMean = *++D_800F0A78_F1678.currentMean;
        func_800932E4_93EE4(D_800F1318_F1F18 + 32, &D_800F0A78_F1678, 0);
        D_800F0A78_F1678.mode = D_800F0A78_F1678.rightMode;
        D_800F0A78_F1678.currentMode++;
        D_800F0A78_F1678.mean = D_800F0A78_F1678.rightMean;
        D_800F0A78_F1678.currentMean++;
        func_800932E4_93EE4(D_800F1318_F1F18 + 48, &D_800F0A78_F1678, 0);
    }
    D_800F0A98_F1698.mode = D_800F0A98_F1698.rightMode;
    D_800F0A98_F1698.currentMode++;
    D_800F0A98_F1698.mean = D_800F0A98_F1698.rightMean;
    D_800F0A98_F1698.currentMean++;
    func_800932E4_93EE4(D_800F1398_F1F98, &D_800F0A98_F1698, 1);
    D_800F0AB8_F16B8.mode = D_800F0AB8_F16B8.rightMode;
    D_800F0AB8_F16B8.currentMode++;
    D_800F0AB8_F16B8.mean = D_800F0AB8_F16B8.rightMean;
    D_800F0AB8_F16B8.currentMean++;
    func_800932E4_93EE4(D_800F13B8_F1FB8, &D_800F0AB8_F16B8, 2);
    D_800EDF14_EEB14(output, D_800F1318_F1F18, D_800F1398_F1F98, D_800F13B8_F1FB8);
}

void func_80095D70_96970(u16 *output) {
    s32 count;

    /* Repeat the first row above the image. */
    D_800F0A98_F1698.aboveMode = D_800F0A98_F1698.currentMode = D_800F12E0_F1EE0[1];
    D_800F0A98_F1698.aboveMean = D_800F0A98_F1698.currentMean = D_800F12EC_F1EEC[1];
    D_800F0A98_F1698.belowMode = D_800F0A98_F1698.currentMode + D_800F1306_F1F06;
    D_800F0A98_F1698.belowMean = D_800F0A98_F1698.currentMean + D_800F1306_F1F06;
    D_800F0AB8_F16B8.aboveMode = D_800F0AB8_F16B8.currentMode = D_800F12E0_F1EE0[2];
    D_800F0AB8_F16B8.aboveMean = D_800F0AB8_F16B8.currentMean = D_800F12EC_F1EEC[2];
    D_800F0AB8_F16B8.belowMode = D_800F0AB8_F16B8.currentMode + D_800F1306_F1F06;
    D_800F0AB8_F16B8.belowMean = D_800F0AB8_F16B8.currentMean + D_800F1306_F1F06;
    D_800F0A58_F1658.aboveMode = D_800F0A58_F1658.currentMode = D_800F12E0_F1EE0[0];
    D_800F0A58_F1658.aboveMean = D_800F0A58_F1658.currentMean = D_800F12EC_F1EEC[0];
    D_800F0A58_F1658.belowMode = D_800F0A58_F1658.currentMode + D_800F1300_F1F00;
    D_800F0A58_F1658.belowMean = D_800F0A58_F1658.currentMean + D_800F1300_F1F00;
    if (D_800EDF10_EEB10) {
        D_800F0A78_F1678.aboveMode = D_800F0A58_F1658.currentMode;
        D_800F0A78_F1678.aboveMean = D_800F0A58_F1658.currentMean;
        D_800F0A78_F1678.currentMode = D_800F0A58_F1658.belowMode;
        D_800F0A78_F1678.currentMean = D_800F0A58_F1658.belowMean;
        D_800F0A78_F1678.belowMode = D_800F0A78_F1678.currentMode + D_800F1300_F1F00;
        D_800F0A78_F1678.belowMean = D_800F0A78_F1678.currentMean + D_800F1300_F1F00;
    }

    func_8009576C_9636C(output);
    output += D_800F1314_F1F14;
    D_800F0A98_F1698.aboveMode = D_800F12E0_F1EE0[1];
    D_800F0A98_F1698.aboveMean = D_800F12EC_F1EEC[1];
    D_800F0AB8_F16B8.aboveMode = D_800F12E0_F1EE0[2];
    D_800F0AB8_F16B8.aboveMean = D_800F12EC_F1EEC[2];
    if (D_800EDF10_EEB10) {
        D_800F0A58_F1658.currentMode += D_800F1300_F1F00;
        D_800F0A58_F1658.currentMean += D_800F1300_F1F00;
        D_800F0A58_F1658.belowMode += D_800F1300_F1F00;
        D_800F0A58_F1658.belowMean += D_800F1300_F1F00;
        D_800F0A78_F1678.aboveMode += D_800F1300_F1F00;
        D_800F0A78_F1678.aboveMean += D_800F1300_F1F00;
        D_800F0A78_F1678.currentMode += D_800F1300_F1F00;
        D_800F0A78_F1678.currentMean += D_800F1300_F1F00;
        D_800F0A78_F1678.belowMode += D_800F1300_F1F00;
        D_800F0A78_F1678.belowMean += D_800F1300_F1F00;
    } else {
        D_800F0A58_F1658.aboveMode = D_800F12E0_F1EE0[0];
        D_800F0A58_F1658.aboveMean = D_800F12EC_F1EEC[0];
    }

    for (count = D_800F1308_F1F08 - 2; count > 0; count--) {
        func_8009576C_9636C(output);
        output += D_800F1314_F1F14;
        if (D_800EDF10_EEB10) {
            D_800F0A58_F1658.aboveMode += D_800F1300_F1F00;
            D_800F0A58_F1658.aboveMean += D_800F1300_F1F00;
            D_800F0A58_F1658.currentMode += D_800F1300_F1F00;
            D_800F0A58_F1658.currentMean += D_800F1300_F1F00;
            D_800F0A58_F1658.belowMode += D_800F1300_F1F00;
            D_800F0A58_F1658.belowMean += D_800F1300_F1F00;
            D_800F0A78_F1678.aboveMode += D_800F1300_F1F00;
            D_800F0A78_F1678.aboveMean += D_800F1300_F1F00;
            D_800F0A78_F1678.currentMode += D_800F1300_F1F00;
            D_800F0A78_F1678.currentMean += D_800F1300_F1F00;
            D_800F0A78_F1678.belowMode += D_800F1300_F1F00;
            D_800F0A78_F1678.belowMean += D_800F1300_F1F00;
        }
    }

    /* Repeat the last row below the image. */
    D_800F0A98_F1698.belowMode = D_800F0A98_F1698.currentMode;
    D_800F0A98_F1698.belowMean = D_800F0A98_F1698.currentMean;
    D_800F0AB8_F16B8.belowMode = D_800F0AB8_F16B8.currentMode;
    D_800F0AB8_F16B8.belowMean = D_800F0AB8_F16B8.currentMean;
    if (D_800EDF10_EEB10) {
        D_800F0A78_F1678.belowMode = D_800F0A78_F1678.currentMode;
        D_800F0A78_F1678.belowMean = D_800F0A78_F1678.currentMean;
    } else {
        D_800F0A58_F1658.belowMode = D_800F0A58_F1658.currentMode;
        D_800F0A58_F1658.belowMean = D_800F0A58_F1658.currentMean;
    }
    func_8009576C_9636C(output);
}

INCLUDE_ASM("asm/nonmatchings/93A80", func_80096188_96D88);

INCLUDE_ASM("asm/nonmatchings/93A80", func_80096708_97308);

void func_80096C10_97810(u8 alpha) {
    s32 index;
    s32 i;
    s32 minColorAlpha;

    D_800F0AE0_F16E0[0] = 0;
    for (index = 1; index < 512; index++) {
        D_800F0AE0_F16E0[index] = 4096 / index;
    }

    alpha >>= 7;
    minColorAlpha = alpha;
    /* Clamp the extended color range and pack five color bits plus alpha. */
    for (i = -256, index = 0; index < 768; index++, i++) {
        if (i < 0) {
            D_800ED910_EE510[index] = 0;
            D_800EDC10_EE810[index] = minColorAlpha;
        } else if (i >= 256) {
            D_800ED910_EE510[index] = 0x3E;
            D_800EDC10_EE810[index] = 0x3E | minColorAlpha;
        } else {
            D_800ED910_EE510[index] = (i >> 2) & 0x3E;
            D_800EDC10_EE810[index] = D_800ED910_EE510[index] | alpha;
        }
    }
}
