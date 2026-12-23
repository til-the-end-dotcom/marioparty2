#include "common.h"
#include "game/hvq.h"
#include "gcc/string.h"

typedef struct HvqBitStream {
    u32 mask;
    u32 word;
    u32 *nextWord;
} HvqBitStream;

typedef struct HvqHuffmanTree {
    s16 root;
    /* Nodes below 256 are leaves; left holds their decoded values. */
    s16 left[512];
    s16 right[512];
} HvqHuffmanTree;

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

static const char sHvqSignature[] = "HVQ-MPS 1.1";
/* Preserve the original string storage, including its trailing zero padding. */
static const char sHvqInvalidSignatureError[52] = "Error : This file is not HVQ-MPS 1.1";

extern u8 D_800ED910_EE510[768];
extern u8 D_800EDC10_EE810[768];
extern s32 D_800EDF10_EEB10;
extern void (*D_800EDF14_EEB14)(u16 *, s16 *, s16 *, s16 *);
extern s32 D_800EDF18_EEB18;
extern HvqHuffmanTree D_800EDF20_EEB20;
extern HvqHuffmanTree D_800EE730_EF330;
extern HvqHuffmanTree D_800EEF40_EFB40;
extern HvqHuffmanTree D_800EF750_F0350;
extern s16 D_800EFF52_F0B52;
extern s16 D_800EFF54_F0B54;
extern HvqBitStream D_800EFF58_F0B58;
extern HvqBitStream D_800EFF68_F0B68[2];
extern HvqBitStream D_800EFF80_F0B80[3];
extern HvqBitStream D_800EFFA8_F0BA8[3];
extern u8 *D_800EFFCC_F0BCC[3];
extern u8 D_800EFFE0_F0BE0[2660];
extern u8 *D_800F0A44_F1644;
extern s32 D_800F0A48_F1648;
extern s32 D_800F0A4C_F164C;
extern s32 D_800F0A50_F1650;
extern s32 D_800F0A54_F1654;
extern HvqBlockState D_800F0A58_F1658;
extern HvqBlockState D_800F0A78_F1678;
extern HvqBlockState D_800F0A98_F1698;
extern HvqBlockState D_800F0AB8_F16B8;
extern s32 D_800F0AE0_F16E0[512];
extern u8 *D_800F12E0_F1EE0[3];
extern u8 *D_800F12EC_F1EEC[3];
extern u16 D_800F12F8_F1EF8;
extern u16 D_800F12FA_F1EFA;
extern s32 D_800F12FC_F1EFC;
extern u16 D_800F1300_F1F00;
extern u16 D_800F1302_F1F02;
extern u16 D_800F1304_F1F04;
extern u16 D_800F1306_F1F06;
extern u16 D_800F1308_F1F08;
extern u16 D_800F130A_F1F0A;
extern u8 D_800F130C_F1F0C;
extern u8 D_800F130D_F1F0D;
extern s32 D_800F1310_F1F10;
extern s32 D_800F1314_F1F14;
extern s16 D_800F1318_F1F18[64];
extern s16 D_800F1398_F1F98[16];
extern s16 D_800F13B8_F1FB8[16];
extern s32 D_800F13D8_F1FD8;
extern s32 D_800F13DC_F1FDC;

void func_80094058_94C58(u16 *, s16 *, s16 *, s16 *);
void func_800945F0_951F0(u16 *, s16 *, s16 *, s16 *);

static inline u32 HvqReadBit(HvqBitStream *stream) {
    u32 bit;

    /* Consume each input word from most significant bit to least significant bit. */
    if (stream->mask == 0) {
        stream->word = *stream->nextWord++;
        stream->mask = 0x80000000;
    }
    bit = stream->word & stream->mask;
    stream->mask >>= 1;
    return bit;
}

static inline s16 HvqReadSymbol(HvqBitStream *stream, HvqHuffmanTree *tree) {
    s16 node = tree->root;

    while (node >= 256) {
        if (HvqReadBit(stream)) {
            node = tree->right[node];
        } else {
            node = tree->left[node];
        }
    }
    return tree->left[node];
}

s16 func_80092E80_93A80(HvqBitStream *stream, HvqHuffmanTree *tree) {
    s32 node;
    u32 bit7, bit6, bit5, bit4, bit3, bit2, bit1, bit0;

    /* A set bit introduces a branch, followed by its left and right subtrees. */
    if (HvqReadBit(stream)) {
        node = D_800EDF18_EEB18++;
        tree->left[node] = func_80092E80_93A80(stream, tree);
        tree->right[node] = func_80092E80_93A80(stream, tree);
        return node;
    }

    /* A leaf contains an eight-bit symbol, most significant bit first. */
    bit7 = HvqReadBit(stream) != 0;
    bit6 = HvqReadBit(stream) != 0;
    bit5 = HvqReadBit(stream) != 0;
    bit4 = HvqReadBit(stream) != 0;
    bit3 = HvqReadBit(stream) != 0;
    bit2 = HvqReadBit(stream) != 0;
    bit1 = HvqReadBit(stream) != 0;
    bit0 = HvqReadBit(stream) != 0;
    return (bit7 << 7) | (bit6 << 6) | (bit5 << 5) | (bit4 << 4) | (bit3 << 3) | (bit2 << 2) | (bit1 << 1) | bit0;
}

s32 func_80093134_93D34(HvqBitStream *stream) {
    s16 value;
    s16 symbol;

    symbol = HvqReadSymbol(stream, &D_800EDF20_EEB20);
    value = symbol;
    /* Endpoint symbols extend the value with one or more additional symbols. */
    if (symbol == D_800EFF54_F0B54 || symbol == D_800EFF52_F0B52) {
        do {
            symbol = HvqReadSymbol(stream, &D_800EDF20_EEB20);
            value += symbol;
        } while (symbol <= D_800EFF54_F0B54 || symbol >= D_800EFF52_F0B52);
    }
    return value;
}

static inline s32 HvqReadMean(s32 component) {
    return func_80093134_93D34(&D_800EFFA8_F0BA8[component]);
}

static inline s32 HvqPatternScale(s32 *amplitude, u16 code, s16 maximum, s32 component) {
    s32 value;

    /* Huffman deltas supply the coarse amplitude; the code adds two low
     * bits and a sign. Normalize by the pattern's largest deviation. */
    *amplitude += HvqReadSymbol(&D_800EFF80_F0B80[component], &D_800EEF40_EFB40);
    value = *amplitude + ((code >> 13) & 3);
    return ((code & 0x8000) ? -D_800F0AE0_F16E0[maximum] : D_800F0AE0_F16E0[maximum]) * value;
}

static inline s32 HvqAbsSample(s16 value) {
    return value < 0 ? -value : value;
}

static inline s32 HvqDecodePattern(s16 *sample, u16 code, s32 *amplitude, s32 component) {
    u8 *row, *entry;
    s32 xStep, yStep;
    s32 sum;
    s16 maximum, magnitude;

    if (D_800F0A54_F1654 == 0) {
        row = D_800F0A44_F1644 + ((code & 0x3F) + ((code >> 6) & 0x1F) * D_800F0A48_F1648);
        xStep = ((code >> 11) & 1) + 1;
        yStep = ((code >> 12) & 1) == 0 ? D_800F0A48_F1648 : D_800F0A50_F1650;
    } else {
        row = D_800F0A44_F1644 + (((code >> 6) & 0x1F) + (code & 0x3F) * D_800F0A48_F1648);
        xStep = ((code >> 12) & 1) + 1;
        yStep = ((code >> 11) & 1) == 0 ? D_800F0A48_F1648 : D_800F0A50_F1650;
    }
    /* Sample a 4x4 pattern and remove its mean before scaling. */
    sum = 0;
    entry = row;
    sum += sample[0] = *entry;
    entry += xStep;
    sum += sample[1] = *entry;
    entry += xStep;
    sum += sample[2] = *entry;
    entry += xStep;
    sum += sample[3] = *entry;
    row += yStep;
    entry = row;
    sum += sample[4] = *entry;
    entry += xStep;
    sum += sample[5] = *entry;
    entry += xStep;
    sum += sample[6] = *entry;
    entry += xStep;
    sum += sample[7] = *entry;
    row += yStep;
    entry = row;
    sum += sample[8] = *entry;
    entry += xStep;
    sum += sample[9] = *entry;
    entry += xStep;
    sum += sample[10] = *entry;
    entry += xStep;
    sum += sample[11] = *entry;
    row += yStep;
    entry = row;
    sum += sample[12] = *entry;
    entry += xStep;
    sum += sample[13] = *entry;
    entry += xStep;
    sum += sample[14] = *entry;
    entry += xStep;
    sum += sample[15] = *entry;
    sum >>= 4;
    *sample -= sum;
    maximum = HvqAbsSample(*sample++);
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = HvqAbsSample(*sample++);
    if (magnitude > maximum) {
        maximum = magnitude;
    }
    return HvqPatternScale(amplitude, code, maximum, component);
}

static inline void HvqExpandBlock(s16 *output, s32 mode, u8 mean, s32 component) {
    s16 pattern[16];
    s32 pixels[16];
    s32 amplitude;
    s32 count;
    u16 code;
    s32 scale;

    /* Mode 8 stores raw pixels; modes 1 through 7 add that many patterns.
     * The fixed 16-sample operations are unrolled in the original code. */
    if (mode == 8) {
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
        *output++ = *D_800EFFCC_F0BCC[component]++;
    } else {
        amplitude = 0;
        pixels[0] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[1] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[2] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[3] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[4] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[5] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[6] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[7] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[8] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[9] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[10] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[11] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[12] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[13] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[14] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        pixels[15] = (mean << D_800F13D8_F1FD8) + D_800F13DC_F1FDC;
        for (count = mode; count > 0; count--) {
            code = *D_800EFFCC_F0BCC[component]++ << 8;
            code |= *D_800EFFCC_F0BCC[component]++;
            scale = HvqDecodePattern(pattern, code, &amplitude, component);
            pixels[0] += scale * pattern[0];
            pixels[1] += scale * pattern[1];
            pixels[2] += scale * pattern[2];
            pixels[3] += scale * pattern[3];
            pixels[4] += scale * pattern[4];
            pixels[5] += scale * pattern[5];
            pixels[6] += scale * pattern[6];
            pixels[7] += scale * pattern[7];
            pixels[8] += scale * pattern[8];
            pixels[9] += scale * pattern[9];
            pixels[10] += scale * pattern[10];
            pixels[11] += scale * pattern[11];
            pixels[12] += scale * pattern[12];
            pixels[13] += scale * pattern[13];
            pixels[14] += scale * pattern[14];
            pixels[15] += scale * pattern[15];
        }
        output[0] = pixels[0] >> D_800F13D8_F1FD8;
        output[1] = pixels[1] >> D_800F13D8_F1FD8;
        output[2] = pixels[2] >> D_800F13D8_F1FD8;
        output[3] = pixels[3] >> D_800F13D8_F1FD8;
        output[4] = pixels[4] >> D_800F13D8_F1FD8;
        output[5] = pixels[5] >> D_800F13D8_F1FD8;
        output[6] = pixels[6] >> D_800F13D8_F1FD8;
        output[7] = pixels[7] >> D_800F13D8_F1FD8;
        output[8] = pixels[8] >> D_800F13D8_F1FD8;
        output[9] = pixels[9] >> D_800F13D8_F1FD8;
        output[10] = pixels[10] >> D_800F13D8_F1FD8;
        output[11] = pixels[11] >> D_800F13D8_F1FD8;
        output[12] = pixels[12] >> D_800F13D8_F1FD8;
        output[13] = pixels[13] >> D_800F13D8_F1FD8;
        output[14] = pixels[14] >> D_800F13D8_F1FD8;
        output[15] = pixels[15] >> D_800F13D8_F1FD8;
    }
}

void func_800932E4_93EE4(s16 *output, HvqBlockState *state, s32 component) {
    s32 mode = state->mode;
    u8 mean = state->mean;

    /* Interpolate the block mean with the four neighboring block means.
     * Non-interpolated neighbors use the current mean at that boundary. */
    if (mode == 0) {
        s16 *pixel = output;
        u8 right, above, below, left;
        s32 base, twiceMean;
        s32 belowValue, rightValue;
        s32 aboveBelow, leftRight, diagonalSum, diagonalDifference;
        s32 aboveRight, belowRight, aboveLeft, belowLeft;
        s32 aboveRightSum, belowRightSum, aboveLeftSum, belowLeftSum;
        s16 p0, p1, p2, p3;
        s16 p4, p5, p6, p7;
        s16 p8, p9, p10, p11;
        s16 p12, p13, p14;

        right = mean;
        if (state->rightMode == 0) {
            right = state->rightMean;
        }
        above = *state->aboveMode == 0 ? *state->aboveMean : mean;
        below = *state->belowMode == 0 ? *state->belowMean : mean;
        left = state->leftMean;
        belowValue = below;
        rightValue = right;
        twiceMean = mean << 1;
        base = (mean << 3) + 4;
        belowRightSum = belowValue + rightValue - twiceMean;
        aboveBelow = above - below;
        leftRight = left - right;
        diagonalSum = aboveBelow + leftRight;
        diagonalDifference = aboveBelow - leftRight;
        aboveRight = above - right;
        belowRight = below - right;
        aboveLeft = above - left;
        belowLeft = below - left;
        aboveRightSum = above + right - twiceMean;
        aboveLeftSum = above + left - twiceMean;
        belowLeftSum = left + below - twiceMean;

        p0 = (base + diagonalSum + aboveLeftSum) >> 3;
        p1 = (base + diagonalSum + aboveLeft) >> 3;
        p2 = (base + diagonalDifference + aboveRight) >> 3;
        p3 = (base + diagonalDifference + aboveRightSum) >> 3;
        p4 = (base + diagonalSum - aboveLeft) >> 3;
        p5 = (base - belowRightSum) >> 3;
        p6 = (base - belowLeftSum) >> 3;
        p7 = (base + diagonalDifference - aboveRight) >> 3;
        p8 = (base - diagonalDifference - belowLeft) >> 3;
        p9 = (base - aboveRightSum) >> 3;
        p10 = (base - aboveLeftSum) >> 3;
        p11 = (base - diagonalSum - belowRight) >> 3;
        p12 = (base - diagonalDifference + belowLeftSum) >> 3;
        p13 = (base - diagonalDifference + belowLeft) >> 3;
        p14 = (base - diagonalSum + belowRight) >> 3;
        pixel[0] = p0;
        pixel[1] = p1;
        pixel[2] = p2;
        pixel[3] = p3;
        pixel[4] = p4;
        pixel[5] = p5;
        pixel[6] = p6;
        pixel[7] = p7;
        pixel[8] = p8;
        pixel[9] = p9;
        pixel[10] = p10;
        pixel[11] = p11;
        pixel[12] = p12;
        pixel[13] = p13;
        pixel[14] = p14;
        pixel[15] = (base - diagonalSum + belowRightSum) >> 3;
        state->leftMean = mean;
    } else {
        HvqExpandBlock(output, mode, mean, component);
        state->leftMean = state->rightMean;
    }
    state->aboveMode++;
    state->aboveMean++;
    state->belowMode++;
    state->belowMean++;
}

static inline u16 HvqPackPixel(s16 y, s16 red, s16 green, s16 blue) {
    return (D_800ED910_EE510[(y + red) >> 6] << 10) | (D_800ED910_EE510[(y + green) >> 6] << 5) | D_800EDC10_EE810[(y + blue) >> 6];
}

void func_80094058_94C58(u16 *output, s16 *luma, s16 *cb, s16 *cr) {
    s16 *left = luma;
    s16 *right = left + 16;
    u16 *pixel;
    s32 row;
    s16 y, u, v;
    s16 red, green, blue;

    /* Each chroma sample colors two adjacent pixels in the two 4x4 luma blocks.
     * Six fractional bits retain precision; 0x4020 adds the clamp-table bias
     * of 256 and rounds to the nearest integer before packing RGBA5551. */
    for (row = 4; row > 0; row--) {
        pixel = output;
        v = *cr++;
        y = *left++ << 6;
        u = *cb++;
        v -= 128;
        red = 90 * v + 0x4020;
        u -= 128;
        green = (-22 * u) + (-46 * v) + 0x4020;
        blue = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red, green, blue);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red, green, blue);

        v = *cr++;
        y = *left++ << 6;
        u = *cb++;
        v -= 128;
        red = 90 * v + 0x4020;
        u -= 128;
        green = (-22 * u) + (-46 * v) + 0x4020;
        blue = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red, green, blue);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red, green, blue);

        v = *cr++;
        y = *right++ << 6;
        u = *cb++;
        v -= 128;
        red = 90 * v + 0x4020;
        u -= 128;
        green = (-22 * u) + (-46 * v) + 0x4020;
        blue = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red, green, blue);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red, green, blue);

        v = *cr++;
        y = *right++ << 6;
        u = *cb++;
        v -= 128;
        red = 90 * v + 0x4020;
        u -= 128;
        green = (-22 * u) + (-46 * v) + 0x4020;
        blue = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red, green, blue);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red, green, blue);

        output += D_800F12FC_F1EFC;
    }
}

void func_800945F0_951F0(u16 *output, s16 *luma, s16 *cb, s16 *cr) {
    s16 *left = luma;
    s16 *right = (luma += 16);
    u16 *pixel;
    s32 row;
    s16 y, u, v;
    s16 red0, green0, blue0;
    s16 red1, green1, blue1;
    s16 red2, green2, blue2;
    s16 red3, green3, blue3;

    /* Four 4x4 luma blocks form an 8x8 tile. Each chroma sample is
     * shared by two columns and two rows; retain its color offsets
     * while writing the second row. */
    for (row = 4; row > 0; row -= 2) {
        pixel = output;
        v = *cr++;
        y = *left++ << 6;
        u = *cb++;
        v -= 128;
        red0 = 90 * v + 0x4020;
        u -= 128;
        green0 = (-22 * u) + (-46 * v) + 0x4020;
        blue0 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);

        v = *cr++;
        y = *left++ << 6;
        u = *cb++;
        v -= 128;
        red1 = 90 * v + 0x4020;
        u -= 128;
        green1 = (-22 * u) + (-46 * v) + 0x4020;
        blue1 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);

        v = *cr++;
        y = *right++ << 6;
        u = *cb++;
        v -= 128;
        red2 = 90 * v + 0x4020;
        u -= 128;
        green2 = (-22 * u) + (-46 * v) + 0x4020;
        blue2 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);

        v = *cr;
        y = *right++ << 6;
        u = *cb;
        v -= 128;
        red3 = 90 * v + 0x4020;
        u -= 128;
        green3 = (-22 * u) + (-46 * v) + 0x4020;
        blue3 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);

        output += D_800F12FC_F1EFC;
        pixel = output;
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);
        output += D_800F12FC_F1EFC;
        cr++;
        cb++;
    }

    left = (luma += 16);
    right = left + 16;
    for (row = 4; row > 0; row -= 2) {
        pixel = output;
        v = *cr++;
        y = *left++ << 6;
        u = *cb++;
        v -= 128;
        red0 = 90 * v + 0x4020;
        u -= 128;
        green0 = (-22 * u) + (-46 * v) + 0x4020;
        blue0 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);

        v = *cr++;
        y = *left++ << 6;
        u = *cb++;
        v -= 128;
        red1 = 90 * v + 0x4020;
        u -= 128;
        green1 = (-22 * u) + (-46 * v) + 0x4020;
        blue1 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);

        v = *cr++;
        y = *right++ << 6;
        u = *cb++;
        v -= 128;
        red2 = 90 * v + 0x4020;
        u -= 128;
        green2 = (-22 * u) + (-46 * v) + 0x4020;
        blue2 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);

        v = *cr;
        y = *right++ << 6;
        u = *cb;
        v -= 128;
        red3 = 90 * v + 0x4020;
        u -= 128;
        green3 = (-22 * u) + (-46 * v) + 0x4020;
        blue3 = 113 * u + 0x4020;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);

        output += D_800F12FC_F1EFC;
        pixel = output;
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red0, green0, blue0);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);
        y = *left++ << 6;
        *pixel++ = HvqPackPixel(y, red1, green1, blue1);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red2, green2, blue2);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);
        y = *right++ << 6;
        *pixel++ = HvqPackPixel(y, red3, green3, blue3);
        output += D_800F12FC_F1EFC;
        cr++;
        cb++;
    }
}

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

static inline void HvqInitStream(u32 *data, HvqBitStream *stream) {
    if (*data != 0) {
        stream->nextWord = data + 1;
        stream->mask = 0;
    } else {
        stream->nextWord = NULL;
        stream->mask = 0;
    }
}

static inline void HvqReadModes(void) {
    s32 i;
    u8 *first, *second;
    u8 mode;

    /* Each chroma symbol packs one mode for each color component. */
    first = D_800F12E0_F1EE0[0];
    for (i = D_800F1304_F1F04; i > 0; i--) {
        *first++ = HvqReadSymbol(&D_800EFF68_F0B68[0], &D_800EE730_EF330);
    }
    first = D_800F12E0_F1EE0[1];
    second = D_800F12E0_F1EE0[2];
    for (i = D_800F130A_F1F0A; i > 0; i--) {
        mode = HvqReadSymbol(&D_800EFF68_F0B68[1], &D_800EE730_EF330);
        *first++ = mode & 15;
        *second++ = mode >> 4;
    }
}

void func_80096188_96D88(void *data, u16 *output, s32 stride, u8 *workBuffer) {
    HvqImageHeader *header = data;
    u8 *file = data;
    u8 *work = workBuffer;
    s32 i, rows;
    u8 *first, *second, *aboveFirst, *aboveSecond;
    u32 firstMean, secondMean;

    HvqInitStream((u32 *)(file + header->modeOffsets[0]), &D_800EFF68_F0B68[0]);
    HvqInitStream((u32 *)(file + header->modeOffsets[1]), &D_800EFF68_F0B68[1]);
    {
        s32 i;

        for (i = 0; i < 3; i++) {
            HvqInitStream((u32 *)(file + header->meanOffsets[i]), &D_800EFFA8_F0BA8[i]);
            HvqInitStream((u32 *)(file + header->amplitudeOffsets[i]), &D_800EFF80_F0B80[i]);
            D_800EFFCC_F0BCC[i] = file + header->rawOffsets[i] + 4;
        }
    }

    D_800F12E0_F1EE0[0] = work;
    D_800F12EC_F1EEC[0] = D_800F12E0_F1EE0[0] + D_800F1304_F1F04;
    D_800F12E0_F1EE0[1] = D_800F12EC_F1EEC[0] + D_800F1304_F1F04;
    D_800F12EC_F1EEC[1] = D_800F12E0_F1EE0[1] + D_800F130A_F1F0A;
    D_800F12E0_F1EE0[2] = D_800F12EC_F1EEC[1] + D_800F130A_F1F0A;
    D_800F12EC_F1EEC[2] = D_800F12E0_F1EE0[2] + D_800F130A_F1F0A;
    D_800F12FC_F1EFC = stride;
    D_800F1310_F1F10 = D_800F130C_F1F0C * 4;
    D_800F1314_F1F14 = stride * (D_800F130D_F1F0D << 2);

    HvqReadModes();

    {
        u32 firstMean;
        u8 *aboveFirst;

        /* The first row uses horizontal deltas. Later rows predict from the
         * previous sample and the sample above the next column. */

        firstMean = 0;
        first = aboveFirst = D_800F12EC_F1EEC[0];
        for (i = D_800F1300_F1F00; i > 0; i--) {
            firstMean += HvqReadMean(0);
            *first++ = firstMean;
        }
        for (rows = D_800F1302_F1F02; rows > 1; rows--) {
            firstMean = *aboveFirst;
            for (i = D_800F1300_F1F00; i > 0; i--) {
                firstMean = ((u32) * ++aboveFirst + (*first++ = firstMean + HvqReadMean(0))) >> 1;
            }
        }
    }

    firstMean = secondMean = 0;
    first = aboveFirst = D_800F12EC_F1EEC[1];
    second = aboveSecond = D_800F12EC_F1EEC[2];
    for (i = D_800F1306_F1F06; i > 0; i--) {
        firstMean += HvqReadMean(1);
        *first++ = firstMean;
        secondMean += HvqReadMean(2);
        *second++ = secondMean;
    }
    for (rows = D_800F1308_F1F08; rows > 1; rows--) {
        firstMean = *aboveFirst;
        secondMean = *aboveSecond;
        for (i = D_800F1306_F1F06; i > 0; i--) {
            firstMean = ((u32) * ++aboveFirst + (*first++ = firstMean + HvqReadMean(1))) >> 1;
            secondMean = ((u32) * ++aboveSecond + (*second++ = secondMean + HvqReadMean(2))) >> 1;
        }
    }
    func_80095D70_96970(output);
}

static inline void HvqReadTree(u32 *data, HvqBitStream *stream, HvqHuffmanTree *tree) {
    if (*data != 0) {
        stream->nextWord = data + 1;
        stream->mask = 0;
        if (tree != NULL) {
            D_800EDF18_EEB18 = 256;
            tree->root = func_80092E80_93A80(stream, tree);
        }
    } else {
        stream->nextWord = NULL;
        stream->mask = 0;
    }
}

static inline void HvqReadTable(HvqBitStream *stream) {
    /* Table entries are stored as Huffman-coded deltas. */
    s32 value = 0;
    u8 *output = D_800F0A44_F1644;
    s32 i;

    for (i = 2660; i > 0; i--) {
        value += HvqReadSymbol(stream, &D_800EF750_F0350);
        *output++ = value;
    }
}

void func_80096708_97308(void *data) {
    HvqFileHeader *header = data;
    u8 *file = data;
    s32 i;
    s8 symbol;
    s32 shift;
    s32 tableShift;

    if (func_800B0FD0_B1BD0(header->signature, sHvqSignature) != 0) {
        osSyncPrintf(sHvqInvalidSignatureError);
        return;
    }

    D_800F12F8_F1EF8 = header->width;
    D_800F12FA_F1EFA = header->height;
    D_800F130C_F1F0C = header->horizontalSampling;
    D_800F130D_F1F0D = header->verticalSampling;
    D_800F1300_F1F00 = D_800F12F8_F1EF8 / 4;
    D_800F1302_F1F02 = D_800F12FA_F1EFA / 4;
    D_800F1304_F1F04 = D_800F1300_F1F00 * D_800F1302_F1F02;
    D_800F1306_F1F06 = D_800F1300_F1F00 / D_800F130C_F1F0C;
    D_800F1308_F1F08 = D_800F1302_F1F02 / D_800F130D_F1F0D;
    D_800F130A_F1F0A = D_800F1306_F1F06 * D_800F1308_F1F08;
    if (D_800F130D_F1F0D == 1) {
        D_800EDF10_EEB10 = 0;
        D_800EDF14_EEB14 = func_80094058_94C58;
    } else {
        D_800EDF10_EEB10 = 1;
        D_800EDF14_EEB14 = func_800945F0_951F0;
    }
    D_800F0A54_F1654 = header->componentOrder;
    if (D_800F0A54_F1654 == 0) {
        D_800F0A48_F1648 = 70;
        D_800F0A4C_F164C = 38;
    } else {
        D_800F0A48_F1648 = 38;
        D_800F0A4C_F164C = 70;
    }
    D_800F0A50_F1650 = D_800F0A48_F1648 * 2;

    HvqReadTree((u32 *)(file + header->treeOffsets[0]), &D_800EFF58_F0B58, &D_800EE730_EF330);
    HvqReadTree((u32 *)(file + header->treeOffsets[1]), &D_800EFF58_F0B58, &D_800EDF20_EEB20);
    HvqReadTree((u32 *)(file + header->treeOffsets[2]), &D_800EFF58_F0B58, &D_800EEF40_EFB40);
    HvqReadTree((u32 *)(file + header->treeOffsets[3]), &D_800EFF58_F0B58, &D_800EF750_F0350);

    /* Translate leaf symbols to the signed, scaled values used by each tree. */
    shift = header->shifts >> 4;
    tableShift = header->shifts & 15;
    for (i = 0, symbol = 0; i < 256; i++, symbol++) {
        D_800EEF40_EFB40.left[i] = symbol << 2;
        D_800EDF20_EEB20.left[i] = symbol << shift;
        D_800EF750_F0350.left[i] = symbol << 4;
        D_800EE730_EF330.left[i] = i;
    }
    D_800EFF52_F0B52 = 127 << shift;
    D_800EFF54_F0B54 = -128 << shift;
    D_800F13D8_F1FD8 = 12 - tableShift;
    D_800F13DC_F1FDC = 1 << (D_800F13D8_F1FD8 - 1);

    D_800F0A44_F1644 = D_800EFFE0_F0BE0;
    HvqReadTable(&D_800EFF58_F0B58);
}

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
