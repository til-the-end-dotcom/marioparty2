#include "common.h"
#include "game/hvq.h"
#include "game/board.h"
#include "rom.h"

#define SlideReadUint(buffer,src) do { (buffer) = ((*src++) << 24); (buffer) += ((*src++) << 16); (buffer) += ((*src++) << 8); (buffer) += (*src++); } while (0)
#define gSPScisTextureRectangle_MP(pkt,xl,yl,xh,yh,tile,s,t,dsdx,dtdy) { Gfx *_g = (pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16)(xh),0), 12, 12) | _SHIFTL(MAX((s16)(yh),0), 0, 12)); _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl),0), 12, 12) | _SHIFTL(MAX((s16)(yl),0), 0, 12)); gImmp1(pkt, G_RDPHALF_1, (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl)*(s16)(dsdx))>>7),0)) : (MIN((((s16)(xl)*(s16)(dsdx))>>7),0))) : 0)), 16, 16) | _SHIFTL(((t) - (((s32)(yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl)*(s16)(dtdy))>>7),0)) : (MIN((((s16)(yl)*(s16)(dtdy))>>7),0))) : 0)), 0, 16))); gImmp1(pkt, G_RDPHALF_2, (_SHIFTL((s16)(dsdx), 16, 16) | _SHIFTL((s16)(dtdy), 0, 16))); }

typedef struct UnkModelStruct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
} UnkModelStruct;

typedef struct UnkBgAnim {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 *unk_04;
    /* 0x08 */ u32 *unk_08;
} UnkBgAnim; // sizeof 0xC

void func_80050B20_51720(s32 arg0, s32 arg1);
void func_800517C0_523C0(void);
void func_80053200_53E00(void);
void func_800512F8_51EF8(void);
void func_800A5530_A6130(void *, int);
void func_80053DEC_549EC(void);
void func_80042D38_43938(Vec *);
s32 func_80051864_52464(u16 arg0);
void func_80052B4C_5374C(Gfx **dl, s32 arg1, u8 camIndex);
void func_80051788_52388(void);
void func_800514F0_520F0(void);
void func_80052FE8_53BE8(void);
void func_8005390C_5450C(u8 arg0);
void func_80052E68_53A68(f32 zoom);
u32 func_80053EB0_54AB0(u16);
s32 func_80053EEC_54AEC(u16);
void func_80053230_53E30(void);

extern u32 D_800DF9B0_E05B0;
extern u32 D_800DF9B4_E05B4;
extern u8 D_01164160[]; // ROM address of the board backgrounds
extern UnkModelStruct* D_800CC208_CCE08;
extern s32* D_800CC200_CCE00;
extern u8* D_800DF9CC_E05CC;
extern u32* D_800CC204_CCE04;
extern HvqFileHeader* D_800DFE50_E0A50;
extern s16 D_800DF9C2_E05C2;
extern s16 D_800DF9C4_E05C4;
extern s16 D_800DF9C6_E05C6;
extern f32 D_800CC210_CCE10;
extern s16 D_800DF9C8_E05C8;
extern u16 D_800DF9C0_E05C0;
extern OSMesgQueue D_800DFE68_E0A68;
extern OSMesgQueue D_800E12C0_E1EC0;
extern OSMesgQueue D_800E1480_E2080;
extern void* D_800DFE80_E0A80;
extern void* D_800E12D8_E1ED8;
extern OSMesgQueue D_800E13A0_E1FA0;
extern void* D_800E13B8_E1FB8;
extern void* D_800E1498_E2098;
extern OSPri D_800E0AB0_E16B0;
extern OSThread D_800E0900_E1500;
extern OSThread D_800DFF48_E0B48;
extern OverlayBgEntry D_800DF9D8_E05D8[50];
extern OverlayBgEntry *D_800DFDC0_E09C0[6][6];
extern u32 D_800DF9B8_E05B8;
extern Process* D_800E18B4_E24B4;
extern Process* D_800E18B0_E24B0;
extern f32 D_800CC218_CCE18;
extern f32 D_800CC214_CCE14;
extern f32 D_800E18B8_E24B8;
extern Vec2f D_800E18A0_E24A0;
extern f32 D_800E18BC_E24BC;
extern f32 D_800E18A8_E24A8[2];
extern u8 D_800CC20C_CCE0C;
extern f32 D_800DF9BC_E05BC;
extern Process *D_800CC220_CCE20;
extern OSPri D_800CC224_CCE24;
extern Vec D_800FDC88_FE888;
extern Vec D_800FDC74_FE874;
extern Vec D_80101060_101C60;
extern s32 D_801027B8_1033B8;
extern HvqHeader *D_800DF9D0_E05D0;
extern UnkBgAnim *D_800DFE64_E0A64;
extern s32 D_800DFE60_E0A60;
extern Vec D_800E18C0_E24C0;

extern u8 D_016EC470[];
extern s32 *D_800CC21C_CCE1C;
extern s32 D_800CC270_CCE70;
extern u8 *D_800DFE54_E0A54;
extern s32 D_800DFE58_E0A58;
extern u8 D_800E14A0_E20A0[0x400];
void func_80053F30_54B30(u16 arg0);

#define ALIGN16(size) (((u32)((size) + 15) / 16) * 16)

// Unpacks LZSS data with a window of 0x400 bytes.

extern Gfx D_800CC228_CCE28[];
void func_80051BCC_527CC(Gfx **, u16 *, s16, s16);

void func_80050A30_51630(u8 *romAddr) {
    HuArchive *archive;
    s32 *offsets;
    u32 size;

    D_800DF9B0_E05B0 = (u32)romAddr;
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead((u32)romAddr, (u8 *)archive, sizeof(HuArchive));
    D_800DF9B4_E05B4 = archive->count;
    HuMemMemoryFreeTemp(archive);
    size = D_800DF9B4_E05B4 * 4;
    offsets = HuMemMemoryAllocTemp(size);
    D_800CC200_CCE00 = offsets;
    dmaRead((u32)(romAddr + 4), (u8 *)offsets, size);
    D_800DF9CC_E05CC = HuMemMemoryAllocTemp(0x300);
    D_800CC208_CCE08 = NULL;
}

void func_80050AD4_516D4(void) {
    D_800CC208_CCE08 = NULL;
}

void func_80050AE0_516E0(void) {
    if (D_800CC200_CCE00 != NULL) {
        HuMemMemoryFreeTemp(D_800CC200_CCE00);
        D_800CC200_CCE00 = NULL;
        HuMemMemoryFreeTemp(D_800DF9CC_E05CC);
    }
}

void func_80050B20_51720(s32 arg0, s32 arg1) {
    HuArchive *archive;
    u32 *offsets;
    u32 size;

    D_801027B8_1033B8 = arg0;
    D_800DF9B8_E05B8 = D_800DF9B0_E05B0 + D_800CC200_CCE00[arg0];
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead(D_800DF9B8_E05B8, (u8 *)archive, sizeof(HuArchive));
    arg0 = archive->count;
    HuMemMemoryFreeTemp(archive);
    arg0++;
    size = arg0 * 4;
    offsets = HuMemMemoryAllocTemp(size);
    D_800CC204_CCE04 = offsets;
    dmaRead(D_800DF9B8_E05B8 + 4, (u8 *)offsets, size);
    D_800CC208_CCE08 = HuMemMemoryAllocTemp(sizeof(UnkModelStruct));
    dmaRead(D_800DF9B8_E05B8 + D_800CC204_CCE04[0], (u8 *)D_800CC208_CCE08, sizeof(UnkModelStruct));
    D_800CC208_CCE08->unk18 *= 5.0f;
    D_800CC208_CCE08->unk1C *= 5.0f;
    D_800CC208_CCE08->unk20 *= 5.0f;
    D_800CC208_CCE08->unk24 *= 5.0f;
    D_800CC208_CCE08->unk28 *= 5.0f;
    D_800CC208_CCE08->unk2C *= 5.0f;
    if (D_800CC208_CCE08->unk1C >= 5000.0f) {
        D_800CC208_CCE08->unk18 /= 1.2f;
        D_800CC208_CCE08->unk1C /= 1.2f;
        D_800CC208_CCE08->unk20 /= 1.2f;
        D_800CC208_CCE08->unk14 /= 1.2f;
    }
    D_800DFE50_E0A50 = HuMemMemoryAllocTemp(func_80051864_52464(0));
    dmaRead(D_800DF9B8_E05B8 + D_800CC204_CCE04[1], (u8 *)D_800DFE50_E0A50, func_80051864_52464(0));
    D_800DF9C4_E05C4 = 0;
    D_800DF9C2_E05C2 = 0;
    D_800DF9C6_E05C6 = D_800CC208_CCE08->unk0 * D_800CC208_CCE08->unk8 / 2;
    D_800DF9C8_E05C8 = D_800CC208_CCE08->unk4 * D_800CC208_CCE08->unkC / 2;
    D_800DF9C0_E05C0 = 1;
    func_8002D018_2DC18(0, func_80052B4C_5374C);
    func_80051788_52388();
    func_800514F0_520F0();
    if (arg1 != 0) {
        func_80052FE8_53BE8();
    }
    func_80053608_54208(1.0f);
    func_8005390C_5450C(0xFF);
    func_80053980_54580(-1.0f);
    D_800CC214_CCE14 = 0.0f;
    D_800CC218_CCE18 = 0.0f;
    func_80052E68_53A68(1.0f);
}

void func_80050E00_51A00(s32 arg0) {
    func_80050B20_51720(arg0, 1);
}

void func_80050E1C_51A1C(void) {
    if (D_800CC204_CCE04 != NULL) {
        HuMemMemoryFreeTemp(D_800CC204_CCE04);
        D_800CC204_CCE04 = NULL;
        HuMemMemoryFreeTemp(D_800CC208_CCE08);
        HuMemMemoryFreeTemp(D_800DFE50_E0A50);
        func_8002D018_2DC18(0, 0);
        func_800517C0_523C0();
        func_80053200_53E00();
    }
}

void func_80050E84_51A84(s16 arg0, s16 arg1) {
    D_800DF9C2_E05C2 = arg0;
    D_800DF9C4_E05C4 = arg1;
}

u16 func_80050E98_51A98(Vec2f* arg0, f32 arg1) {
    u16 var_v1;

    var_v1 = 0;
    if (arg0->x <= (((-D_800DF9C6_E05C6 + 160.0f) / arg1) + 160.0f)) {
        arg0->x = ((-D_800DF9C6_E05C6 + 160.0f) / arg1) + 160.0f;
        var_v1 = 1;
    }
    if (((D_800DF9C6_E05C6 - 160.0f) / arg1) + 160.0f + ((320.0f / arg1) - (320.0f / (arg1 * D_800CC210_CCE10))) <= arg0->x) {
        arg0->x = ((D_800DF9C6_E05C6 - 160.0f) / arg1) + 160.0f + ((320.0f / arg1) - (320.0f / (arg1 * D_800CC210_CCE10)));
        var_v1 |= 2;
    }
    if (arg0->y <= ((-D_800DF9C8_E05C8 + 120.0f) / arg1) + 120.0f) {
        arg0->y = ((-D_800DF9C8_E05C8 + 120.0f) / arg1) + 120.0f;
        var_v1 |= 4;
    }
    if (((D_800DF9C8_E05C8 - 120.0f) / arg1) + 120.0f + ((240.0f / arg1) - (240.0f / (arg1 * D_800CC210_CCE10))) <= arg0->y) {
        arg0->y = ((D_800DF9C8_E05C8 - 120.0f) / arg1) + 120.0f + ((240.0f / arg1) - (240.0f / (arg1 * D_800CC210_CCE10)));
        var_v1 |= 8;
    }
    return var_v1;
}

void func_80051020_51C20(u16 arg0) {
    if (arg0) {
        D_800DF9C0_E05C0 = D_800DF9C0_E05C0 | 1;
    } else {
        D_800DF9C0_E05C0 = D_800DF9C0_E05C0 & ~1;
    }
}

void func_80051054_51C54(void) {
    OverlayBgEntry* sp10;

    while (1) {
        osRecvMesg(&D_800DFE68_E0A68, (OSMesg)&sp10, OS_MESG_BLOCK);
        if (sp10 == NULL) {
            break;
        }
        dmaRead(sp10->romAddr, (u8 *)sp10->compressedData, sp10->compressedSize);
        osSendMesg(&D_800E12C0_E1EC0, (OSMesg)sp10, OS_MESG_NOBLOCK);
    }

    osSendMesg(&D_800E1480_E2080, (OSMesg)1, OS_MESG_NOBLOCK);
    osDestroyThread(NULL);
}

void func_800510CC_51CCC(u8 *src, u8 *dst, s32 size) {
    u16 flags = 0;
    u16 pos = 0x3BE;
    s32 offset;
    s32 length;
    s32 i;

    func_800A5530_A6130(D_800E14A0_E20A0, sizeof(D_800E14A0_E20A0));
    while (size != 0) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            flags = *src++ | 0xFF00;
        }
        if (flags & 1) {
            D_800E14A0_E20A0[pos++] = *dst++ = *src++;
            pos &= 0x3FF;
            size--;
        } else {
            offset = *src++;
            length = *src++;
            offset |= (length & ~0x3F) << 2;
            length = (length & 0x3F) + 3;
            for (i = 0; i < length; i++) {
                D_800E14A0_E20A0[pos++] = *dst++ = D_800E14A0_E20A0[(offset + i) & 0x3FF];
                pos &= 0x3FF;
            }
            size -= i;
        }
    }
}

void func_80051204_51E04(u8 *input, u8 *output, s32 compressedSize) {
    u8 *src = input + 4;       // Skip metadata
    s32 flagLen = 0;           // Remaining bits in the bit buffer
    s32 flag = 0;              // Buffer holding bits for control decisions
    s32 size = compressedSize; // Bytes left to decompress
    u8 *matchPtr;              // Pointer for back-reference matches
    u32 offset, len;           // Offset and length for back-references
    u32 dist;                  // Temporary value for reading data

    while (size != 0) {
        // Refill the bit buffer if empty
        if (flagLen == 0) {
            SlideReadUint(flag, src);
            flagLen = 32;
        }

        // Determine if the next data is a literal or back-reference
        if (flag >> 31) {
            *output++ = *src++; // Write literal byte
            size--;
        } else {
            // Read the next 16 bits for the back-reference
            dist = (*src++ << 8);
            dist += (*src++);
            len = (dist >> 12) & 0xF;
            dist &= 0xFFF;
            // Calculate the pointer for the back-reference match
            matchPtr = output - dist;

            // Handle extended match lengths
            if (len == 0) {
                len = (*src++) + 0x12;
            } else {
                len += 2;
            }

            size -= len;
            if (size < 0) {
                break; // Prevent buffer overflow
            }

            // Copy the match data from the back-reference
            while (len > 0) {
                *output++ = matchPtr[-1];
                matchPtr++;
                len--;
            }
        }

        // Shift the bit buffer and decrement remaining bits
        flag <<= 1;
        flagLen--;

        // Exit if all bytes have been decompressed
        if (size == 0) {
            break;
        }
    }
}

void func_800512F8_51EF8(void) {
    OverlayBgEntry *entry;
    s16 prof;

    func_80096C10_97810(0xFF);
    func_80096708_97308(D_800DFE50_E0A50); // "HVQ-MPS 1.1"
    while (1) {
        osRecvMesg(&D_800E12C0_E1EC0, (OSMesg *)&entry, OS_MESG_BLOCK);
        if (entry != NULL) {
            D_800DF9D0_E05D0 = entry->compressedData;
            prof = func_8007C058_7CC58(0xFF, 0xFF, 0xFF);
            if (D_800DF9D0_E05D0->magic == ASCII_HVQS) {
                func_80096188_96D88(&D_800DF9D0_E05D0->data.image, entry->pixels, 0x40, D_800DF9CC_E05CC);
            } else {
                // 0x1800 size for decoded tile
                func_80051204_51E04(D_800DF9D0_E05D0->data.slide, (u8 *)entry->pixels, 0x1800);
            }
            func_8007C094_7CC94(prof);
            osSendMesg(&D_800E13A0_E1FA0, (OSMesg)entry, OS_MESG_NOBLOCK);
        } else {
            break;
        }
    }
    osSendMesg(&D_800E1480_E2080, (OSMesg)2, OS_MESG_NOBLOCK);
    osDestroyThread(NULL);
}

void func_800513FC_51FFC(void) {
    osCreateMesgQueue(&D_800DFE68_E0A68, &D_800DFE80_E0A80, 50);
    osCreateMesgQueue(&D_800E12C0_E1EC0, &D_800E12D8_E1ED8, 50);
    osCreateMesgQueue(&D_800E13A0_E1FA0, &D_800E13B8_E1FB8, 50);
    osCreateMesgQueue(&D_800E1480_E2080, &D_800E1498_E2098, 2);
    D_800E0AB0_E16B0 = 1;
    osCreateThread(&D_800E0900_E1500, 0x64, (void (*)(void*))func_800512F8_51EF8, NULL, &D_800E12C0_E1EC0, D_800E0AB0_E16B0);
    osStartThread(&D_800E0900_E1500);
    osCreateThread(&D_800DFF48_E0B48, 0x65, (void (*)(void*))func_80051054_51C54, NULL, &D_800E0900_E1500, 4);
    osStartThread(&D_800DFF48_E0B48);
}

void func_800514F0_520F0(void) {
    D_800E0AB0_E16B0 = 3;
}

void func_80051500_52100(void) {
    D_800E0AB0_E16B0 = 1;
}

void func_80051510_52110(void) {
    if (osGetThreadPri(&D_800E0900_E1500) != D_800E0AB0_E16B0) {
        osSetThreadPri(&D_800E0900_E1500, D_800E0AB0_E16B0);
    }
}

void func_8005154C_5214C(void) {
    OverlayBgEntry* sp10;

    while (1) {
        if (osRecvMesg(&D_800E13A0_E1FA0, (OSMesg)&sp10, 0) != OS_MESG_NOBLOCK) {
            break;
        }
        if (sp10 != NULL) {
            HuMemMemoryFreeTemp(sp10->compressedData);
            sp10->compressedData = NULL;
        }
    }
}

void func_8005159C_5219C(void) {
    s32 i;

    osJamMesg(&D_800DFE68_E0A68, NULL, OS_MESG_NOBLOCK);
    osJamMesg(&D_800E12C0_E1EC0, NULL, OS_MESG_NOBLOCK);

    func_800514F0_520F0();
    func_80051510_52110();

    osRecvMesg(&D_800E1480_E2080, NULL, OS_MESG_BLOCK);
    osRecvMesg(&D_800E1480_E2080, NULL, OS_MESG_BLOCK);

    for (i = 0; i < ARRAY_COUNT(D_800DF9D8_E05D8); i++) {
        OverlayBgEntry* temp = &D_800DF9D8_E05D8[i];
        if (temp->compressedData != NULL) {
            HuMemMemoryFreeTemp(temp->compressedData);
            temp->compressedData = NULL;
        }
    }
}

void func_80051664_52264(void) {
    OverlayBgEntry* var_s0 = D_800DF9D8_E05D8;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800DF9D8_E05D8); i++, var_s0++) {
        var_s0->unk0 = 0;
        var_s0->unk1 = 0;
        var_s0->unk2 = -1;
        var_s0->pixels = func_80027138_27D38(0x1800);
        var_s0->compressedData = NULL;
    }

    func_800A5530_A6130(D_800DFDC0_E09C0, sizeof(D_800DFDC0_E09C0));
}

void func_800516DC_522DC(void) {
    OverlayBgEntry* var_v1 = D_800DF9D8_E05D8;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800DF9D8_E05D8); i++, var_v1++) {
        if ((var_v1->compressedData == NULL) && (var_v1->unk0 == 0)) {
            var_v1->unk2 = -1;
        }
        var_v1->unk0 = 0;
    }
}

void func_80051720_52320(void) {
    OverlayBgEntry* var_s0 = D_800DF9D8_E05D8;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800DF9D8_E05D8); i++, var_s0++) {
        var_s0->unk0 = 0;
        var_s0->unk2 = -1;

        if (var_s0->pixels != NULL) {
            func_800271D8_27DD8(var_s0->pixels);
            var_s0->pixels = NULL;
        }
    }
}

void func_80051788_52388(void) {
    func_80051664_52264();
    func_800513FC_51FFC();
    D_800DF9C0_E05C0 |= 4;
}

void func_800517C0_523C0(void) {
    func_8005159C_5219C();
    func_80051720_52320();
    D_800DF9C0_E05C0 &= ~4;
}

void func_800517F8_523F8(void) {
    D_800DF9C0_E05C0 &= ~4;
}

f32 func_80051810_52410(void) {
    if (D_800CC208_CCE08 == NULL) {
        return 1.0f;
    } else {
        return D_800CC208_CCE08->unk14;
    }
}

u16 func_80051834_52434(s32 arg0, s32 arg1) {
    return ((((D_800CC208_CCE08->unkC - arg1) - 1) * D_800CC208_CCE08->unk8) + arg0 + 1);
}

s32 func_80051864_52464(u16 arg0) {
    arg0++;
    return D_800CC204_CCE04[(arg0 + 1)] - D_800CC204_CCE04[(arg0 + 0)];
}

s32 func_8005188C_5248C(u16 arg0) {
    arg0++;
    return D_800DF9B8_E05B8 + D_800CC204_CCE04[(arg0)];
}

OverlayBgEntry *func_800518B8_524B8(u16 arg0) {
    OverlayBgEntry *entry;
    OverlayBgEntry *slot;
    u16 bank;
    u16 frame;
    s32 i;

    slot = NULL;
    entry = D_800DF9D8_E05D8;
    bank = 0;

    if (D_800DFE5C_E0A5C != 0) {
        for (i = 0; i < D_800DFE64_E0A64[D_800DFE60_E0A60].unk_00 - 1; i++) {
            if (arg0 == D_800DFE64_E0A64[D_800DFE60_E0A60].unk_04[i]) {
                bank = D_800DFE5C_E0A5C;
                frame = i;
            }
        }
    }

    for (i = 0; i < 50; i++, entry++) {
        if (entry->unk2 == -1) {
            slot = entry;
        } else if (entry->unk2 == arg0) {
            if (entry->unk1 == bank) {
                entry->unk0 = 1;
                return entry;
            }
        }
    }

    if (slot != NULL) {
        slot->unk0 = 1;
        slot->unk2 = arg0;
        slot->unk1 = bank;
        if (bank != 0) {
            slot->romAddr = func_80053EB0_54AB0(frame);
            slot->compressedSize = func_80053EEC_54AEC(frame);
        } else {
            slot->romAddr = func_8005188C_5248C(arg0);
            slot->compressedSize = func_80051864_52464(arg0);
        }
        slot->compressedData = HuMemMemoryAllocPerm(slot->compressedSize);
        osSendMesg(&D_800DFE68_E0A68, slot, OS_MESG_NOBLOCK);
    }
    return slot;
}

void func_80051A74_52674(void) {
    s32 x;
    s32 y;
    s32 i;
    s32 j;

    y = (D_800DF9C8_E05C8 + D_800DF9C4_E05C4 - 120) / 48;
    for (j = 0; j < 6; j++, y++) {
        x = (D_800DF9C6_E05C6 + D_800DF9C2_E05C2 - 160) / 64;
        for (i = 0; i < 6; i++, x++) {
            if (x < 0 || y < 0 || x >= D_800CC208_CCE08->unk8 || y >= D_800CC208_CCE08->unkC) {
                D_800DFDC0_E09C0[i][j] = NULL;
            } else {
                D_800DFDC0_E09C0[i][j] = func_800518B8_524B8(func_80051834_52434(x, y));
            }
        }
    }
}

void func_80051BCC_527CC(Gfx** arg0, u16* arg1, s16 arg2, s16 arg3) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;

    temp_f20 = ((f32) arg2 + (D_800E18A8_E24A8[0] / 4.0f)) - (f32) (s32) (D_800E18A8_E24A8[0] / 4.0f);
    temp_f22 = ((f32) arg3 + (D_800E18A8_E24A8[1] / 4.0f)) - (f32) (s32) (D_800E18A8_E24A8[1] / 4.0f);
    func_8003FB9C_4079C(arg0, arg1, 0, 2, 0x40, 0x20, 0, 0, 0x40, 0x20, 0, 1, 1, 6, 5, 0, 0);
    if (!(D_800DF9C0_E05C0 & 0x10)) {
        gSPScisTextureRectangle_MP((*arg0)++,
            /*xl*/(temp_f20 * D_800CC210_CCE10 * 4.0f),
            /*yl*/(temp_f22 * D_800CC210_CCE10 * 4.0f),
            /*xh*/(temp_f20 + 64.0f) * D_800CC210_CCE10 * 4.0f,
            /*yh*/(temp_f22 + 32.0f) * D_800CC210_CCE10 * 4.0f,
            /*tile*/0,
            /*s*/0,
            /*t*/0,
            /*dsdx*/(1024.0f / D_800CC210_CCE10),
            /*dtdy*/(1024.0f / D_800CC210_CCE10)
        );
    } else {
        gSPScisTextureRectangle_MP((*arg0)++,
            /*xl*/((256.0f - temp_f20) * D_800CC210_CCE10 * 4.0f),
            /*yl*/((temp_f22 * D_800CC210_CCE10 * 4.0f)),
            /*xh*/((320.0f - temp_f20) * D_800CC210_CCE10 * 4.0f),
            /*yh*/((temp_f22 + 32.0f) * D_800CC210_CCE10 * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / D_800CC210_CCE10),
            /*dtdy*/(1024.0f / D_800CC210_CCE10)
        );
    }
    func_8003FB9C_4079C(arg0, arg1 + (64 * 32), 0, 2, 0x40, 0x10, 0, 0, 0x40, 0x10, 0, 1, 1, 6, 4, 0, 0);
    if (!(D_800DF9C0_E05C0 & 0x10)) {
        gSPScisTextureRectangle_MP((*arg0)++,
            /*xl*/(temp_f20 * D_800CC210_CCE10 * 4.0f),
            /*yl*/((temp_f22 + 32.0f) * D_800CC210_CCE10 * 4.0f),
            /*xh*/((temp_f20 + 64.0f) * D_800CC210_CCE10 * 4.0f),
            /*yh*/((temp_f22 + 48.0f) * D_800CC210_CCE10 * 4.0f),
            /*tile*/0,
            /*s*/0,
            /*t*/0,
            /*dsdx*/(1024.0f / D_800CC210_CCE10),
            /*dtdy*/(1024.0f / D_800CC210_CCE10)
        );
    } else {
        gSPScisTextureRectangle_MP((*arg0)++,
            /*xl*/((256.0f - temp_f20) * D_800CC210_CCE10 * 4.0f),
            /*yl*/((temp_f22 + 32.0f) * D_800CC210_CCE10 * 4.0f),
            /*xh*/((320.0f - temp_f20) * D_800CC210_CCE10 * 4.0f),
            /*yh*/((temp_f22 + 48.0f) * D_800CC210_CCE10 * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / D_800CC210_CCE10),
            /*dtdy*/(1024.0f / D_800CC210_CCE10)
        );
    }
}

void func_80052B4C_5374C(Gfx **dl, s32 arg1, u8 camIndex) {
    s32 x;
    s32 y;
    s16 ofsX;
    s16 ofsY;
    s16 prof;
    s16 i;
    s16 j;

    if (camIndex == 0 && (D_800DF9C0_E05C0 & 4)) {
        func_8005154C_5214C();
        if (D_800DF9C0_E05C0 & 1) {
            func_800516DC_522DC();
            prof = func_8007C058_7CC58(0, 0, 0);
            func_80051A74_52674();
            func_8007C094_7CC94(prof);
            y = D_800DF9C8_E05C8 + D_800DF9C4_E05C4 - 120;
            ofsY = y % 48;
            x = D_800DF9C6_E05C6 + D_800DF9C2_E05C2;
            y = x - 160;
            ofsX = y % 64;
            gSPDisplayList((*dl)++, D_800CC228_CCE28);
            gDPSetEnvColor((*dl)++, 255, 255, 255, D_800CC20C_CCE0C);
            if (D_800CC20C_CCE0C < 255) {
                if (D_800DF9C0_E05C0 & 8) {
                    gDPSetCombineLERP((*dl)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT,
                                      ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
                } else {
                    gDPSetCombineLERP((*dl)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT,
                                      0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
                }
                gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            } else {
                if (D_800DF9C0_E05C0 & 8) {
                    gDPSetCombineLERP((*dl)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0,
                                      ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0);
                }
                gDPSetRenderMode((*dl)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
            }
            for (i = 0; i < 6; i++) {
                for (j = 0; j < 6; j++) {
                    if (D_800DFDC0_E09C0[j][i] != NULL) {
                        func_80051BCC_527CC(dl, D_800DFDC0_E09C0[j][i]->pixels, j * 64 - ofsX, i * 48 - ofsY);
                    }
                }
            }
            func_80051510_52110();
        }
    }
}

f32 func_80052E5C_53A5C(void) {
    return D_800CC210_CCE10;
}

void func_80052E68_53A68(f32 zoom) {
    D_800CC210_CCE10 = zoom;
}

void func_80052E74_53A74(void) {
    f32 target;
    f32 diff;
    f32 step;
    f32 next;
    f32 temp;

    target = *(f32 *)HuPrcCurrentGet()->user_data;

    while (1) {
        diff = D_800CC210_CCE10 - target;
        step = (0.0f < diff) ? diff : 0.0f - (D_800CC210_CCE10 - target);
        
        if (step <= 0.005f) {
            break;
        }
        
        step /= 4.0f;
        if (step < 0.005f) {
            step = 0.005f;
        }
        if (target < D_800CC210_CCE10) {
            next = D_800CC210_CCE10 - step;
        } else {
            next = step + D_800CC210_CCE10;
        }
        D_800CC210_CCE10 = next;
        HuPrcVSleep();
    }

    D_800CC210_CCE10 = target;
    D_800E18B4_E24B4 = NULL;
    omDelPrcObj(NULL);
}

Process* func_80052F70_53B70(f32 arg0) {
    Process* temp_v0;
    f32* temp_v0_2;

    if (D_800E18B4_E24B4 != NULL) {
        omDelPrcObj(D_800E18B4_E24B4);
    }
    D_800E18B4_E24B4 = omAddPrcObj(func_80052E74_53A74, 1U, 0, 0x40);

    temp_v0_2 = HuMemMemoryAlloc(D_800E18B4_E24B4->heap, 0x10);
    D_800E18B4_E24B4->user_data = temp_v0_2;
    *temp_v0_2 = arg0;
    return D_800E18B4_E24B4;
}

void func_80052FE8_53BE8(void) {
    Process *process;

    D_800E18BC_E24BC = (f32)(D_800CC208_CCE08->unk4 * D_800CC208_CCE08->unkC) / 240.0f;
    D_800FDC88_FE888.x = D_800CC208_CCE08->unk18;
    D_800FDC88_FE888.y = D_800CC208_CCE08->unk1C;
    D_800FDC88_FE888.z = D_800CC208_CCE08->unk20;
    D_800FDC74_FE874.x = D_800CC208_CCE08->unk24;
    D_800FDC74_FE874.y = D_800CC208_CCE08->unk28;
    D_800FDC74_FE874.z = D_800CC208_CCE08->unk2C;
    D_80101060_101C60.x = D_800CC208_CCE08->unk30;
    D_80101060_101C60.y = D_800CC208_CCE08->unk34;
    D_80101060_101C60.z = D_800CC208_CCE08->unk38;
    D_800E18C0_E24C0.x = D_800E18BC_E24BC * 640.0f;
    D_800E18C0_E24C0.y = D_800E18BC_E24BC * 480.0f;
    D_800E18C0_E24C0.z = 511.0f;
    D_800E18A8_E24A8[0] = 640.0f;
    D_800E18A8_E24A8[1] = 480.0f;
    D_800E18A0_E24A0.x = 159.5f;
    D_800E18A0_E24A0.y = 119.5f;
    D_800E18B8_E24B8 = 1.0f;
    process = omAddPrcObj(func_80053230_53E30, 0x1001, 0, 0);
    D_800E18B0_E24B0 = process;
    omPrcSetStatBit(process, 0x80);
    D_800E18B4_E24B4 = 0;
    func_800202DC_20EDC(0, D_800CC208_CCE08->unk10, 10.0f, 200.0f);
    func_80020260_20E60(0, &D_800FDC88_FE888, &D_800FDC74_FE874, &D_80101060_101C60);
    func_800203DC_20FDC(0);
}

void func_800531AC_53DAC(void) {
    if (D_800E18B0_E24B0 != NULL) {
        omDelPrcObj(D_800E18B0_E24B0);
        D_800E18B0_E24B0 = NULL;
    }
    if (D_800E18B4_E24B4 != NULL) {
        omDelPrcObj(D_800E18B4_E24B4);
        D_800E18B4_E24B4 = NULL;
    }
}

void func_80053200_53E00(void) {
    func_800531AC_53DAC();
}

void func_8005321C_53E1C(f32 arg0, f32 arg1) {
    D_800CC218_CCE18 = arg0;
    D_800CC214_CCE14 = arg1;
}

void func_80053230_53E30(void) {
    Vec sp10;
    s16 sp20[2];
    Vec sp28;
    Vec sp38;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;

    while (1) {
        temp_f4 = func_800B34B0_B40B0(&D_800FDC88_FE888, &D_800FDC74_FE874);
        var_f2 = D_800CC214_CCE14;
        if ((var_f2 == 0.0f) || (var_f0 = D_800CC218_CCE18, (var_f0 == 0.0f))) {
            var_f2 = temp_f4 + 1000.0f;
            var_f0 = var_f2 - 4000.0f;
        }
        if (var_f0 < 10.0f) {
            var_f0 = 10.0f;
        }
        func_800202DC_20EDC(0, D_800CC208_CCE08->unk10, var_f0, var_f2);
        func_80020260_20E60(0, &D_800FDC88_FE888, &D_800FDC74_FE874, &D_80101060_101C60);
        func_800203DC_20FDC(0);

        sp38.x = ((((D_800E18A0_E24A0.x - 160.0f) * D_800E18BC_E24BC * -4.0f) + 640.0f) - D_800E18A8_E24A8[0]) / D_800E18B8_E24B8;
        sp38.y = ((((D_800E18A0_E24A0.y - 120.0f) * D_800E18BC_E24BC * -4.0f) + 480.0f) - D_800E18A8_E24A8[1]) / D_800E18B8_E24B8;
        sp38.z = 0.0f;

        temp_f2 = func_800B33B0_B3FB0(&sp38) / 4.0f;

        if (temp_f2 <= 1.0f) {
            D_800DF9C0_E05C0 &= 0xFFFD;
            D_800E18A8_E24A8[0] = ((D_800E18A0_E24A0.x - 160.0f) * D_800E18BC_E24BC * -4.0f) + 640.0f;
            D_800E18A8_E24A8[1] = ((D_800E18A0_E24A0.y - 120.0f) * D_800E18BC_E24BC * -4.0f) + 480.0f;
        } else {
            D_800DF9C0_E05C0 |= 2;
            if ((D_800DF9BC_E05BC >= 0.0f) && (D_800DF9BC_E05BC < temp_f2)) {
                func_80042D38_43938(&sp38);
                func_800B3240_B3E40(&sp38, D_800DF9BC_E05BC * 4.0f, &sp38);
            }
            D_800E18A8_E24A8[0] += sp38.x;
            D_800E18A8_E24A8[1] = D_800E18A8_E24A8[1] + sp38.y;
        }

        sp20[0] = D_800E18A8_E24A8[0] / 4.0f;
        sp20[1] = D_800E18A8_E24A8[1] / 4.0f;

        sp10.x = D_800E18A8_E24A8[0] * D_800CC210_CCE10;
        sp10.y = D_800E18A8_E24A8[1] * D_800CC210_CCE10;
        sp10.z = 511.5f;

        sp28.x = D_800E18BC_E24BC * 640.0f * D_800CC210_CCE10;
        sp28.y = D_800E18BC_E24BC * 480.0f * D_800CC210_CCE10;
        sp28.z = 511.0f;

        CameraViewportSet(0, &sp28, &sp10);
        func_80050E84_51A84(-sp20[0] + 0xA0, -sp20[1] + 0x78);
        HuPrcVSleep();
    }
}

void func_80053608_54208(f32 zoom) {
    D_800E18B8_E24B8 = zoom;
}

f32 func_80053614_54214(void) {
    return D_800E18B8_E24B8;
}

u16 func_80053620_54220(Vec *arg0) {
    Vec sp10;
    f32 scale;
    f32 halfW;
    f32 halfH;
    Vec2f* temp;

    func_800B3160_B3D60(&sp10, arg0->x, arg0->y + 10.0f, arg0->z);
    func_800207C4_213C4(0, &sp10, &D_800E18A0_E24A0);

    temp = &D_800E18A0_E24A0;

    halfW = 320.0f / (2.0f * D_800E18BC_E24BC);
    temp->x += halfW - (halfW / D_800CC210_CCE10);

    halfH = 240.0f / (2.0f * D_800E18BC_E24BC);
    D_800E18A0_E24A0.y += halfH - (halfH / D_800CC210_CCE10);

    return func_80050E98_51A98(&D_800E18A0_E24A0, D_800E18BC_E24BC);
}

u16 func_800536E4_542E4(Vec2f *arg0) {
    D_800E18A0_E24A0.x = arg0->x / D_800E18BC_E24BC + 160.0f;
    D_800E18A0_E24A0.y = arg0->y / D_800E18BC_E24BC + 120.0f;
    return func_80050E98_51A98(&D_800E18A0_E24A0, D_800E18BC_E24BC);
}

void func_80053754_54354(Vec2f* arg0) {
    arg0->x = (D_800E18A0_E24A0.x - 160.0f) * D_800E18BC_E24BC;
    arg0->y = (D_800E18A0_E24A0.y - 120.0f) * D_800E18BC_E24BC;
}

void func_800537A0_543A0(Vec2f *arg0) {
    arg0->x = -((D_800E18A8_E24A8[0] / 4.0f) - 160.0f);
    arg0->y = -((D_800E18A8_E24A8[1] / 4.0f) - 120.0f);
}

void func_800537F8_543F8(Vec *arg0, Vec2f *arg1) {
    typedef struct UnkData {
        Vec2f vec;
        f32 unk_08;
        f32 unk_0C;
    } UnkData;

    UnkData sp10;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f6;

    func_800207C4_213C4(0, arg0, &sp10.vec);
    temp_f6 = 2.0f * D_800E18BC_E24BC;
    temp_f2 = 320.0f / temp_f6;
    sp10.vec.x = (temp_f2 - (temp_f2 / D_800CC210_CCE10)) + sp10.vec.x;
    temp_f0 = 240.0f / temp_f6;
    sp10.vec.y = (temp_f0 - (temp_f0 / D_800CC210_CCE10)) + sp10.vec.y;
    sp10.vec.x = ((sp10.vec.x - 160.0f) * D_800E18BC_E24BC) + 160.0f;
    sp10.vec.y = ((sp10.vec.y - 120.0f) * D_800E18BC_E24BC) + 120.0f;
    sp10.unk_08 = (D_800E18A8_E24A8[0] / 4.0f) - 160.0f;
    sp10.unk_0C = (D_800E18A8_E24A8[1] / 4.0f) - 120.0f;
    arg1->x = sp10.vec.x + sp10.unk_08;
    arg1->y = sp10.vec.y + sp10.unk_0C;
}

void func_8005390C_5450C(u8 arg0) {
    D_800CC20C_CCE0C = arg0;
}

void func_80053918_54518(s16 arg0) {
    if (arg0) {
        D_800DF9C0_E05C0 |= 8;
    } else {
        D_800DF9C0_E05C0 &= ~8;
    }
}

void func_8005394C_5454C(s16 arg0) {
    if (arg0) {
        D_800DF9C0_E05C0 |= 0x10;
    } else {
        D_800DF9C0_E05C0 &= ~0x10;
    }
}

void func_80053980_54580(f32 zoom) {
    D_800DF9BC_E05BC = zoom;
}

f32 func_8005398C_5458C(void) {
    return D_800DF9BC_E05BC;
}

s32 func_80053998_54598(void) {
    return D_800DF9C0_E05C0 & 2;
}

void func_800539A8_545A8(void) {
    s32 delay = 16;
    s32 frame = 0;
    s16 x = D_800DF9C2_E05C2;
    s16 y = D_800DF9C4_E05C4;

    while (TRUE) {
        if (x == D_800DF9C2_E05C2 && y == D_800DF9C4_E05C4 && D_800CC224_CCE24 == 1) {
            if (--delay == 0) {
                if (++frame > D_800DFE58_E0A58) {
                    frame = 0;
                }
                func_80053F30_54B30(frame);
                delay = 16;
            }
        }
        x = D_800DF9C2_E05C2;
        y = D_800DF9C4_E05C4;
        HuPrcVSleep();
    }
}

void func_80053A8C_5468C(void) {
    D_800DFE5C_E0A5C = 0;
    D_800CC220_CCE20 = NULL;
}

void func_80053AA0_546A0(s32 index) {
    s32 *header;
    u8 *anim;
    s32 headerSize;
    s32 size;
    s32 i;
    s32 j;

    D_800DFE54_E0A54 = D_016EC470;
    D_800DFE60_E0A60 = 0;
    D_800DFE5C_E0A5C = 0;
    headerSize = (index + 1) * 16;
    header = HuMemMemoryAllocTemp(headerSize);
    dmaRead((u32)D_800DFE54_E0A54, (u8 *)header, headerSize);
    if (header[0] < index - 1) {
        return;
    }
    D_800DFE54_E0A54 += header[index + 1];
    HuMemMemoryFreeTemp(header);
    header = HuMemMemoryAllocTemp(16);
    dmaRead((u32)D_800DFE54_E0A54, (u8 *)header, 16);
    D_800DFE58_E0A58 = header[0];
    size = D_800DFE58_E0A58 * 4;
    size = ALIGN16(size);
    D_800CC21C_CCE1C = HuMemMemoryAllocTemp(size);
    dmaRead((u32)(D_800DFE54_E0A54 + 4), (u8 *)D_800CC21C_CCE1C, size);
    D_800DFE64_E0A64 = HuMemMemoryAllocTemp(D_800DFE58_E0A58 * sizeof(UnkBgAnim));
    for (i = 0; i < D_800DFE58_E0A58; i++) {
        anim = D_800DFE54_E0A54 + D_800CC21C_CCE1C[i];
        dmaRead((u32)anim, (u8 *)header, 16);
        D_800DFE64_E0A64[i].unk_00 = header[0];
        size = D_800DFE64_E0A64[i].unk_00 * 4;
        size = ALIGN16(size);
        D_800DFE64_E0A64[i].unk_08 = HuMemMemoryAllocTemp(size);
        dmaRead((u32)(anim + 4), (u8 *)D_800DFE64_E0A64[i].unk_08, size);
        for (j = 0; j < D_800DFE64_E0A64[i].unk_00; j++) {
            D_800DFE64_E0A64[i].unk_08[j] += (u32)anim;
        }
        D_800DFE64_E0A64[i].unk_04 = HuMemMemoryAllocTemp(size);
        for (j = 0; j < D_800DFE64_E0A64[i].unk_00 - 1; j++) {
            dmaRead(D_800DFE64_E0A64[i].unk_08[j], (u8 *)header, 16);
            D_800DFE64_E0A64[i].unk_04[j] = header[0];
        }
    }
    HuMemMemoryFreeTemp(header);
    D_800CC220_CCE20 = omAddPrcObj(func_800539A8_545A8, 0x1001, 0, 0);
    omPrcSetStatBit(D_800CC220_CCE20, 0x80);
    D_800CC224_CCE24 = 1;
}

void func_80053DD0_549D0(void) {
    func_80053DEC_549EC();
}

void func_80053DEC_549EC(void) {
    s32 i;

    if (D_800CC220_CCE20 != NULL) {
        for (i = 0; i < D_800DFE58_E0A58; i++) {
            HuMemMemoryFreeTemp(D_800DFE64_E0A64[i].unk_04);
            HuMemMemoryFreeTemp(D_800DFE64_E0A64[i].unk_08);
        }
        HuMemMemoryFreeTemp(D_800DFE64_E0A64);
        HuMemMemoryFreeTemp(D_800CC21C_CCE1C);
        omDelPrcObj(D_800CC220_CCE20);
        D_800CC220_CCE20 = NULL;
    }
    D_800DFE5C_E0A5C = 0;
}

u32 func_80053EB0_54AB0(u16 arg0) {
    return D_800DFE64_E0A64[D_800DFE60_E0A60].unk_08[arg0] + 4;
}

s32 func_80053EEC_54AEC(u16 arg0) {
    return D_800DFE64_E0A64[D_800DFE60_E0A60].unk_08[arg0 + 1] - D_800DFE64_E0A64[D_800DFE60_E0A60].unk_08[arg0] - 4;
}

void func_80053F30_54B30(u16 arg0) {
    D_800DFE5C_E0A5C = arg0;
    if (arg0 != 0) {
        D_800DFE60_E0A60 = arg0 - 1;
    }
}

void func_80053F54_54B54(void) {
    D_800CC224_CCE24 = D_800CC270_CCE70;
    func_800514F0_520F0();
}

void func_80053F7C_54B7C(void) {
    D_800CC270_CCE70 = D_800CC224_CCE24;
    D_800CC224_CCE24 = 0;
    func_80051500_52100();
}

void func_80053FAC_54BAC(void) {
    D_800CC224_CCE24 = 1;
}

void func_80053FBC_54BBC(void) {
    D_800CC224_CCE24 = NULL;
}

void func_80053FC8_54BC8(void) {
    func_80050A30_51630(D_01164160);
}

void func_80053FE8_54BE8(s32 arg0) {
    func_80050B20_51720(arg0, 1);
    omDelPrcObj(D_800E18B0_E24B0);
    D_800E18B0_E24B0 = NULL;
}

void func_80054018_54C18(s16 arg0, s16 arg1) {
    func_80050E84_51A84(arg0, arg1);
}

void func_80054040_54C40(s16 arg0, s16 arg1) {
    D_800E18A0_E24A0.x = (arg0 / D_800E18BC_E24BC) + 160.0f;
    D_800E18A0_E24A0.y = (arg1 / D_800E18BC_E24BC) + 120.0f;
}
