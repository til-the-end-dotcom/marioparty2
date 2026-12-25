/*
 * Board: the background picture and the camera over it. The picture is far larger than the screen. Two
 * threads load and decode the tiles around the view, and a small cache holds the results.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/FA250.c.
 */
#include "common.h"
#include "game/hvq.h"
#include "game/board.h"
#include "rom.h"
#include "engine/debug.h"
#include "libfuncs.h"

#define SlideReadUint(buffer,src) do { (buffer) = ((*src++) << 24); (buffer) += ((*src++) << 16); (buffer) += ((*src++) << 8); (buffer) += (*src++); } while (0)
#define gSPScisTextureRectangle_MP(pkt,xl,yl,xh,yh,tile,s,t,dsdx,dtdy) { Gfx *_g = (pkt); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(MAX((s16)(xh),0), 12, 12) | _SHIFTL(MAX((s16)(yh),0), 0, 12)); _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl),0), 12, 12) | _SHIFTL(MAX((s16)(yl),0), 0, 12)); gImmp1(pkt, G_RDPHALF_1, (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl)*(s16)(dsdx))>>7),0)) : (MIN((((s16)(xl)*(s16)(dsdx))>>7),0))) : 0)), 16, 16) | _SHIFTL(((t) - (((s32)(yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl)*(s16)(dtdy))>>7),0)) : (MIN((((s16)(yl)*(s16)(dtdy))>>7),0))) : 0)), 0, 16))); gImmp1(pkt, G_RDPHALF_2, (_SHIFTL((s16)(dsdx), 16, 16) | _SHIFTL((s16)(dtdy), 0, 16))); }

#define ALIGN16(size) (((u32)((size) + 15) / 16) * 16)

// A tile of the picture, 16 bits per pixel.
#define BACK_TILE_W 64
#define BACK_TILE_H 48
#define BACK_TILE_SIZE (BACK_TILE_W * BACK_TILE_H * sizeof(u16))
#define BACK_GRID_NUM 6 // tiles that cover the view in each direction

// Flags of mbBackDirtyF.
enum {
    BACK_DRAW = 0x1,
    BACK_SCROLL = 0x2, // the view still moves
    BACK_DECODE = 0x4, // the threads run
    BACK_INVERT = 0x8,
    BACK_FLIP = 0x10
};

typedef struct MBBackInfo {
    /* 0x00 */ s32 tileW;
    /* 0x04 */ s32 tileH;
    /* 0x08 */ s32 tileCols;
    /* 0x0C */ s32 tileRows;
    /* 0x10 */ f32 fov;
    /* 0x14 */ f32 scale;
    /* 0x18 */ f32 posX;
    /* 0x1C */ f32 posY;
    /* 0x20 */ f32 posZ;
    /* 0x24 */ f32 atX;
    /* 0x28 */ f32 atY;
    /* 0x2C */ f32 atZ;
    /* 0x30 */ f32 upX;
    /* 0x34 */ f32 upY;
    /* 0x38 */ f32 upZ;
} MBBackInfo;

typedef struct MBBackAnimList {
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 *tileNo;
    /* 0x08 */ u8 **addr;
} MBBackAnimList; // sizeof 0xC

extern u8 *mbBackRomAddr;
extern u32 mbBackFileNum;
extern MBBackInfo* mbBackModelWork;
extern s32* mbBackFileOfsTbl;
extern u8* mbBackFrameBuf;
extern u32* mbBackTileOfsTbl;
extern HvqFileHeader* mbBackFileHeader;
extern s16 mbBackTileX;
extern s16 mbBackTileY;
extern s16 mbBackImageHalfW;
extern f32 mbCameraZoom;
extern s16 mbBackImageHalfH;
extern u16 mbBackDirtyF;
extern OSMesgQueue mbBackDmaQueue;
extern OSMesgQueue mbBackDecodeQueue;
extern OSMesgQueue mbBackSyncQueue;
extern OSMesg mbBackDmaMesg[50];
extern OSMesg mbBackDecodeMesg[50];
extern OSMesgQueue mbBackDoneQueue;
extern OSMesg mbBackDoneMesg[50];
extern OSMesg mbBackSyncMesg[2];
extern OSPri mbBackThreadPri;
extern OSThread mbBackDecodeThread;
extern OSThread mbBackDmaThread;
extern OverlayBgEntry mbBackTiles[50];
extern OverlayBgEntry *mbBackTileGrid[BACK_GRID_NUM][BACK_GRID_NUM];
extern u8 *mbBackFileAddr;
extern Process* mbBackScaleProc2;
extern Process* mbBackScaleProc1;
extern f32 mbCameraNearZ;
extern f32 mbCameraFarZ;
extern f32 mbCameraScrollDiv;
extern Vec2f mbBackScreenCenter;
extern f32 mbCameraScale;
extern f32 mbBackSubPixel[2];
extern u8 mbBackFadeAlpha;
extern f32 mbCameraSpeed;
extern Process *mbBackAnimProc;
extern s32 mbBackAnimOnF;
extern Vec mbBackCamOfs1;
extern Vec mbBackCamOfs2;
extern Vec mbBackCamOfs3;
extern HvqHeader *mbBackHeader;
extern MBBackAnimList *mbBackAnimListTbl;
extern s32 mbBackTileCacheNo;
extern Vec mbBackCamRight;

extern s32 *mbBackAnimFileTbl; // file offsets in the directory of the board's background animations
extern s32 mbBackAnimOnFSave; // state that MBBackAnimOn restores
extern u8 *mbBackAnimDirAddr;
extern s32 mbBackAnimNum;
extern u8 mbBackLzBuf[0x400]; // window of the tile decompression


extern Gfx mbBackInitDL[];

void MBBackCreate(s32 backNo, s32 cameraF);
void MBCameraClose(void);
void sMBBackDecodeThread(void);
s32 sMBBackTileSizeGet(u16 tileNo);
void sMBBackDraw(Gfx **dl, s32 arg1, u8 camIndex);
void sMBBackScaleInit(void);
u8 *sMBBackAnimRomGet(u16);
s32 sMBBackAnimSizeGet(u16);
void sMBCameraProc(void);
void MBBackAnimSet(u16 animNo);
void sMBBackTileDraw(Gfx **, u16 *, s16, s16);

// Open the background picture archive at romAddr: read its entry count and offset table and allocate a work buffer.
void MBBackDataInit(u8 *romAddr) {
    HuArchive *archive;
    s32 *offsets;
    u32 size;

    mbBackRomAddr = romAddr;
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead(romAddr, archive, sizeof(HuArchive));
    mbBackFileNum = archive->count;
    HuMemMemoryFreeTemp(archive);
    size = mbBackFileNum * 4;
    offsets = HuMemMemoryAllocTemp(size);
    mbBackFileOfsTbl = offsets;
    dmaRead(romAddr + 4, offsets, size);
    mbBackFrameBuf = HuMemMemoryAllocTemp(0x300);
    mbBackModelWork = NULL;
}

// Forget the loaded background header. Run when the board closes.
void MBBackStateInit(void) {
    mbBackModelWork = NULL;
}

// Free the archive's offset table and work buffer, if open.
void MBBackClose(void) {
    if (mbBackFileOfsTbl != NULL) {
        HuMemMemoryFreeTemp(mbBackFileOfsTbl);
        mbBackFileOfsTbl = NULL;
        HuMemMemoryFreeTemp(mbBackFrameBuf);
    }
}

// Load a background's header and set up its tile tables. cameraF also sets up the camera over it.
void MBBackCreate(s32 backNo, s32 cameraF) {
    HuArchive *archive;
    u32 *offsets;
    u32 size;

    mbBackNo = backNo;
    mbBackFileAddr = mbBackRomAddr + mbBackFileOfsTbl[backNo];
    archive = HuMemMemoryAllocTemp(sizeof(HuArchive));
    dmaRead(mbBackFileAddr, archive, sizeof(HuArchive));
    backNo = archive->count;
    HuMemMemoryFreeTemp(archive);
    backNo++;
    size = backNo * 4;
    offsets = HuMemMemoryAllocTemp(size);
    mbBackTileOfsTbl = offsets;
    dmaRead(mbBackFileAddr + 4, offsets, size);
    mbBackModelWork = HuMemMemoryAllocTemp(sizeof(MBBackInfo));
    dmaRead(mbBackFileAddr + mbBackTileOfsTbl[0], mbBackModelWork, sizeof(MBBackInfo));
    mbBackModelWork->posX *= 5.0f;
    mbBackModelWork->posY *= 5.0f;
    mbBackModelWork->posZ *= 5.0f;
    mbBackModelWork->atX *= 5.0f;
    mbBackModelWork->atY *= 5.0f;
    mbBackModelWork->atZ *= 5.0f;
    if (mbBackModelWork->posY >= 5000.0f) {
        mbBackModelWork->posX /= 1.2f;
        mbBackModelWork->posY /= 1.2f;
        mbBackModelWork->posZ /= 1.2f;
        mbBackModelWork->scale /= 1.2f;
    }
    mbBackFileHeader = HuMemMemoryAllocTemp(sMBBackTileSizeGet(0));
    dmaRead(mbBackFileAddr + mbBackTileOfsTbl[1], mbBackFileHeader, sMBBackTileSizeGet(0));
    mbBackTileY = 0;
    mbBackTileX = 0;
    mbBackImageHalfW = mbBackModelWork->tileW * mbBackModelWork->tileCols / 2;
    mbBackImageHalfH = mbBackModelWork->tileH * mbBackModelWork->tileRows / 2;
    mbBackDirtyF = BACK_DRAW;
    Hu3DLayerHookSet(0, sMBBackDraw);
    MBBackDecodeStart();
    MBBackDecodeFast();
    if (cameraF != 0) {
        sMBBackScaleInit();
    }
    MBCameraScrollDivSet(1.0f);
    MBBackTPLvlSet(0xFF);
    MBCameraSpeedSet(-1.0f);
    mbCameraFarZ = 0.0f;
    mbCameraNearZ = 0.0f;
    MBCameraZoomSet(1.0f);
}

// Load one board background.
void MBBackLoad(s32 backNo) {
    MBBackCreate(backNo, 1);
}

// Free the loaded background.
void MBBackKill(void) {
    if (mbBackTileOfsTbl != NULL) {
        HuMemMemoryFreeTemp(mbBackTileOfsTbl);
        mbBackTileOfsTbl = NULL;
        HuMemMemoryFreeTemp(mbBackModelWork);
        HuMemMemoryFreeTemp(mbBackFileHeader);
        Hu3DLayerHookSet(0, NULL);
        MBBackDecodeStop();
        MBCameraClose();
    }
}

// Set the background offset.
void MBBackOffsetSet(s16 x, s16 y) {
    mbBackTileX = x;
    mbBackTileY = y;
}

// Keep a view position inside the picture. Returns which edges it hit.
u16 MBBackPosClamp(Vec2f* pos, f32 scale) {
    u16 edges;

    edges = 0;
    if (pos->x <= (((-mbBackImageHalfW + 160.0f) / scale) + 160.0f)) {
        pos->x = ((-mbBackImageHalfW + 160.0f) / scale) + 160.0f;
        edges = 1;
    }
    if (((mbBackImageHalfW - 160.0f) / scale) + 160.0f + ((320.0f / scale) - (320.0f / (scale * mbCameraZoom))) <= pos->x) {
        pos->x = ((mbBackImageHalfW - 160.0f) / scale) + 160.0f + ((320.0f / scale) - (320.0f / (scale * mbCameraZoom)));
        edges |= 2;
    }
    if (pos->y <= ((-mbBackImageHalfH + 120.0f) / scale) + 120.0f) {
        pos->y = ((-mbBackImageHalfH + 120.0f) / scale) + 120.0f;
        edges |= 4;
    }
    if (((mbBackImageHalfH - 120.0f) / scale) + 120.0f + ((240.0f / scale) - (240.0f / (scale * mbCameraZoom))) <= pos->y) {
        pos->y = ((mbBackImageHalfH - 120.0f) / scale) + 120.0f + ((240.0f / scale) - (240.0f / (scale * mbCameraZoom)));
        edges |= 8;
    }
    return edges;
}

// Turn background drawing on or off.
void MBBackDispSet(u16 on) {
    if (on) {
        mbBackDirtyF = mbBackDirtyF | BACK_DRAW;
    } else {
        mbBackDirtyF = mbBackDirtyF & ~BACK_DRAW;
    }
}

// Thread: copy compressed tiles from ROM and pass them to the decoder.
void sMBBackDmaThread(void) {
    OverlayBgEntry* tile;

    while (1) {
        osRecvMesg(&mbBackDmaQueue, (OSMesg)&tile, OS_MESG_BLOCK);
        if (tile == NULL) {
            break;
        }
        dmaRead(tile->romAddr, tile->compressedData, tile->compressedSize);
        osSendMesg(&mbBackDecodeQueue, (OSMesg)tile, OS_MESG_NOBLOCK);
    }

    osSendMesg(&mbBackSyncQueue, (OSMesg)1, OS_MESG_NOBLOCK);
    osDestroyThread(NULL);
}

// Decompresses the data of one tile.
void sMBBackTileDecompress(u8 *src, u8 *dst, s32 size) {
    u16 flags = 0;
    u16 pos = 0x3BE;
    s32 offset;
    s32 length;
    s32 i;

    bzero(mbBackLzBuf, sizeof(mbBackLzBuf));
    while (size != 0) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            flags = *src++ | 0xFF00;
        }
        if (flags & 1) {
            mbBackLzBuf[pos++] = *dst++ = *src++;
            pos &= 0x3FF;
            size--;
        } else {
            offset = *src++;
            length = *src++;
            offset |= (length & ~0x3F) << 2;
            length = (length & 0x3F) + 3;
            for (i = 0; i < length; i++) {
                mbBackLzBuf[pos++] = *dst++ = mbBackLzBuf[(offset + i) & 0x3FF];
                pos &= 0x3FF;
            }
            size -= i;
        }
    }
}

// Decompress an LZ compressed tile. Each control bit picks a literal byte or a copy of bytes already written.
void sMBBackLzDecode(u8 *input, u8 *output, s32 compressedSize) {
    u8 *src = input + 4;       // Skip metadata
    s32 flagLen = 0;           // Remaining bits in the bit buffer
    s32 flag = 0;              // Buffer holding bits for control decisions
    s32 size = compressedSize; // Bytes left to decompress
    u8 *matchPtr;              // Pointer for back-reference matches
    u32 len;           // Offset and length for back-references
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

// Thread: decode the loaded tiles into RGBA5551 pixels.
void sMBBackDecodeThread(void) {
    OverlayBgEntry *entry;
    s16 prof;

    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(mbBackFileHeader); // "HVQ-MPS 1.1"
    while (1) {
        osRecvMesg(&mbBackDecodeQueue, (OSMesg *)&entry, OS_MESG_BLOCK);
        if (entry != NULL) {
            mbBackHeader = entry->compressedData;
            prof = HuProfGfxSampleStart(0xFF, 0xFF, 0xFF);
            if (mbBackHeader->magic == ASCII_HVQS) {
                hvqMpsDecode1(&mbBackHeader->data.image, entry->pixels, 0x40, mbBackFrameBuf);
            } else {
                sMBBackLzDecode(mbBackHeader->data.slide, (u8 *)entry->pixels, BACK_TILE_SIZE);
            }
            HuProfGfxSampleEnd(prof);
            osSendMesg(&mbBackDoneQueue, (OSMesg)entry, OS_MESG_NOBLOCK);
        } else {
            break;
        }
    }
    osSendMesg(&mbBackSyncQueue, (OSMesg)2, OS_MESG_NOBLOCK);
    osDestroyThread(NULL);
}

// Create the background loading and decoding threads.
void sMBBackThreadCreate(void) {
    osCreateMesgQueue(&mbBackDmaQueue, mbBackDmaMesg, ARRAY_COUNT(mbBackDmaMesg));
    osCreateMesgQueue(&mbBackDecodeQueue, mbBackDecodeMesg, ARRAY_COUNT(mbBackDecodeMesg));
    osCreateMesgQueue(&mbBackDoneQueue, mbBackDoneMesg, ARRAY_COUNT(mbBackDoneMesg));
    osCreateMesgQueue(&mbBackSyncQueue, mbBackSyncMesg, ARRAY_COUNT(mbBackSyncMesg));
    mbBackThreadPri = 1;
    // The stack of each thread ends where the next variable begins.
    osCreateThread(&mbBackDecodeThread, 0x64, (void (*)(void*))sMBBackDecodeThread, NULL, &mbBackDecodeQueue, mbBackThreadPri);
    osStartThread(&mbBackDecodeThread);
    osCreateThread(&mbBackDmaThread, 0x65, (void (*)(void*))sMBBackDmaThread, NULL, &mbBackDecodeThread, 4);
    osStartThread(&mbBackDmaThread);
}

// Ask for the decode thread to run at priority 3 (faster tile loading).
void MBBackDecodeFast(void) {
    mbBackThreadPri = 3;
}

// Ask for the decode thread to go back to priority 1.
void MBBackDecodeSlow(void) {
    mbBackThreadPri = 1;
}

// Apply the decode thread priority.
void sMBBackDecodePriUpdate(void) {
    if (osGetThreadPri(&mbBackDecodeThread) != mbBackThreadPri) {
        osSetThreadPri(&mbBackDecodeThread, mbBackThreadPri);
    }
}

// Free tile data that is no longer used.
void sMBBackTileDataFree(void) {
    OverlayBgEntry* tile;

    while (1) {
        if (osRecvMesg(&mbBackDoneQueue, (OSMesg)&tile, OS_MESG_NOBLOCK) != 0) {
            break;
        }
        if (tile != NULL) {
            HuMemMemoryFreeTemp(tile->compressedData);
            tile->compressedData = NULL;
        }
    }
}

// Stop the background threads.
void sMBBackThreadKill(void) {
    s32 i;

    osJamMesg(&mbBackDmaQueue, NULL, OS_MESG_NOBLOCK);
    osJamMesg(&mbBackDecodeQueue, NULL, OS_MESG_NOBLOCK);

    MBBackDecodeFast();
    sMBBackDecodePriUpdate();

    osRecvMesg(&mbBackSyncQueue, NULL, OS_MESG_BLOCK);
    osRecvMesg(&mbBackSyncQueue, NULL, OS_MESG_BLOCK);

    for (i = 0; i < ARRAY_COUNT(mbBackTiles); i++) {
        OverlayBgEntry* temp = &mbBackTiles[i];
        if (temp->compressedData != NULL) {
            HuMemMemoryFreeTemp(temp->compressedData);
            temp->compressedData = NULL;
        }
    }
}

// Empty the tile cache and allocate a pixel buffer for each entry.
void sMBBackTileInit(void) {
    OverlayBgEntry* entry = mbBackTiles;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBackTiles); i++, entry++) {
        entry->usedF = 0;
        entry->animNo = 0;
        entry->tileNo = -1;
        entry->pixels = HuMemAlloc(BACK_TILE_SIZE);
        entry->compressedData = NULL;
    }

    bzero(mbBackTileGrid, sizeof(mbBackTileGrid));
}

// Mark all cached tiles as unused.
void sMBBackTileUseReset(void) {
    OverlayBgEntry* tile = mbBackTiles;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBackTiles); i++, tile++) {
        if ((tile->compressedData == NULL) && (tile->usedF == 0)) {
            tile->tileNo = -1;
        }
        tile->usedF = 0;
    }
}

// Free the tile cache.
void sMBBackTileClose(void) {
    OverlayBgEntry* tile = mbBackTiles;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbBackTiles); i++, tile++) {
        tile->usedF = 0;
        tile->tileNo = -1;

        if (tile->pixels != NULL) {
            HuMemFree(tile->pixels);
            tile->pixels = NULL;
        }
    }
}

// Make the tile cache and start the threads that load and decode.
void MBBackDecodeStart(void) {
    sMBBackTileInit();
    sMBBackThreadCreate();
    mbBackDirtyF |= BACK_DECODE;
}

// Stop the threads and free the tile cache.
void MBBackDecodeStop(void) {
    sMBBackThreadKill();
    sMBBackTileClose();
    mbBackDirtyF &= ~BACK_DECODE;
}

// Stop asking for new tiles and drawing; the threads and the cache stay.
void MBBackDecodeOff(void) {
    mbBackDirtyF &= ~BACK_DECODE;
}

// Get the scale models need to match the background.
f32 MBBackMdlScaleGet(void) {
    if (mbBackModelWork == NULL) {
        return 1.0f;
    } else {
        return mbBackModelWork->scale;
    }
}

// Get the number of the tile at a column and row.
u16 sMBBackTileNoGet(s32 col, s32 row) {
    return ((((mbBackModelWork->tileRows - row) - 1) * mbBackModelWork->tileCols) + col + 1);
}

// Get the size of a tile in the archive.
s32 sMBBackTileSizeGet(u16 tileNo) {
    tileNo++;
    return mbBackTileOfsTbl[(tileNo + 1)] - mbBackTileOfsTbl[(tileNo + 0)];
}

// Get the ROM address of a tile.
u8 *sMBBackTileRomGet(u16 tileNo) {
    tileNo++;
    return mbBackFileAddr + mbBackTileOfsTbl[(tileNo)];
}

// Find a tile in the cache or queue it for loading.
OverlayBgEntry *sMBBackTileGet(u16 tileNo) {
    OverlayBgEntry *entry;
    OverlayBgEntry *slot;
    u16 bank;
    u16 frame;
    s32 i;

    slot = NULL;
    entry = mbBackTiles;
    bank = 0;

    if (mbBackAnimNo != 0) {
        for (i = 0; i < mbBackAnimListTbl[mbBackTileCacheNo].num - 1; i++) {
            if (tileNo == mbBackAnimListTbl[mbBackTileCacheNo].tileNo[i]) {
                bank = mbBackAnimNo;
                frame = i;
            }
        }
    }

    for (i = 0; i < ARRAY_COUNT(mbBackTiles); i++, entry++) {
        if (entry->tileNo == -1) {
            slot = entry;
        } else if (entry->tileNo == tileNo) {
            if (entry->animNo == bank) {
                entry->usedF = 1;
                return entry;
            }
        }
    }

    if (slot != NULL) {
        slot->usedF = 1;
        slot->tileNo = tileNo;
        slot->animNo = bank;
        if (bank != 0) {
            slot->romAddr = sMBBackAnimRomGet(frame);
            slot->compressedSize = sMBBackAnimSizeGet(frame);
        } else {
            slot->romAddr = sMBBackTileRomGet(tileNo);
            slot->compressedSize = sMBBackTileSizeGet(tileNo);
        }
        slot->compressedData = HuMemMemoryAllocPerm(slot->compressedSize);
        osSendMesg(&mbBackDmaQueue, slot, OS_MESG_NOBLOCK);
    }
    return slot;
}

// Request the 6 x 6 tiles around the view.
void sMBBackTileUpdate(void) {
    s32 x;
    s32 y;
    s32 i;
    s32 j;

    y = (mbBackImageHalfH + mbBackTileY - 120) / BACK_TILE_H;
    for (j = 0; j < BACK_GRID_NUM; j++, y++) {
        x = (mbBackImageHalfW + mbBackTileX - 160) / BACK_TILE_W;
        for (i = 0; i < BACK_GRID_NUM; i++, x++) {
            if (x < 0 || y < 0 || x >= mbBackModelWork->tileCols || y >= mbBackModelWork->tileRows) {
                mbBackTileGrid[i][j] = NULL;
            } else {
                mbBackTileGrid[i][j] = sMBBackTileGet(sMBBackTileNoGet(x, y));
            }
        }
    }
}

// Draw one 64 by 48 tile as two rectangles, scaled by the zoom and mirrored if the flip flag is set.
void sMBBackTileDraw(Gfx** gfx, u16* pixels, s16 x, s16 y) {
    f32 posX;
    f32 posY;

    posX = ((f32) x + (mbBackSubPixel[0] / 4.0f)) - (f32) (s32) (mbBackSubPixel[0] / 4.0f);
    posY = ((f32) y + (mbBackSubPixel[1] / 4.0f)) - (f32) (s32) (mbBackSubPixel[1] / 4.0f);
    HuGfxLoadBlock(gfx, pixels, 0, 2, 0x40, 0x20, 0, 0, 0x40, 0x20, 0, 1, 1, 6, 5, 0, 0);
    if (!(mbBackDirtyF & BACK_FLIP)) {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/(posX * mbCameraZoom * 4.0f),
            /*yl*/(posY * mbCameraZoom * 4.0f),
            /*xh*/(posX + 64.0f) * mbCameraZoom * 4.0f,
            /*yh*/(posY + 32.0f) * mbCameraZoom * 4.0f,
            /*tile*/0,
            /*s*/0,
            /*t*/0,
            /*dsdx*/(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    } else {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/((256.0f - posX) * mbCameraZoom * 4.0f),
            /*yl*/((posY * mbCameraZoom * 4.0f)),
            /*xh*/((320.0f - posX) * mbCameraZoom * 4.0f),
            /*yh*/((posY + 32.0f) * mbCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    }
    HuGfxLoadBlock(gfx, pixels + (64 * 32), 0, 2, 0x40, 0x10, 0, 0, 0x40, 0x10, 0, 1, 1, 6, 4, 0, 0);
    if (!(mbBackDirtyF & BACK_FLIP)) {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/(posX * mbCameraZoom * 4.0f),
            /*yl*/((posY + 32.0f) * mbCameraZoom * 4.0f),
            /*xh*/((posX + 64.0f) * mbCameraZoom * 4.0f),
            /*yh*/((posY + 48.0f) * mbCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0,
            /*t*/0,
            /*dsdx*/(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    } else {
        gSPScisTextureRectangle_MP((*gfx)++,
            /*xl*/((256.0f - posX) * mbCameraZoom * 4.0f),
            /*yl*/((posY + 32.0f) * mbCameraZoom * 4.0f),
            /*xh*/((320.0f - posX) * mbCameraZoom * 4.0f),
            /*yh*/((posY + 48.0f) * mbCameraZoom * 4.0f),
            /*tile*/0,
            /*s*/0x7e0,
            /*t*/0,
            /*dsdx*/-(s16)(1024.0f / mbCameraZoom),
            /*dtdy*/(1024.0f / mbCameraZoom)
        );
    }
}

// Draw hook run every frame: free finished data, request the tiles in view and draw the 6 by 6 grid, with fade, invert and blended tiles.
void sMBBackDraw(Gfx **dl, s32 arg1, u8 camIndex) {
    s32 x;
    s32 y;
    s16 ofsX;
    s16 ofsY;
    s16 prof;
    s16 i;
    s16 j;

    if (camIndex == 0 && (mbBackDirtyF & BACK_DECODE)) {
        sMBBackTileDataFree();
        if (mbBackDirtyF & BACK_DRAW) {
            sMBBackTileUseReset();
            prof = HuProfGfxSampleStart(0, 0, 0);
            sMBBackTileUpdate();
            HuProfGfxSampleEnd(prof);
            y = mbBackImageHalfH + mbBackTileY - 120;
            ofsY = y % BACK_TILE_H;
            x = mbBackImageHalfW + mbBackTileX;
            y = x - 160;
            ofsX = y % BACK_TILE_W;
            gSPDisplayList((*dl)++, mbBackInitDL);
            gDPSetEnvColor((*dl)++, 255, 255, 255, mbBackFadeAlpha);
            if (mbBackFadeAlpha < 255) {
                if (mbBackDirtyF & BACK_INVERT) {
                    gDPSetCombineLERP((*dl)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT,
                                      ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
                } else {
                    gDPSetCombineLERP((*dl)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT,
                                      0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
                }
                gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            } else {
                if (mbBackDirtyF & BACK_INVERT) {
                    gDPSetCombineLERP((*dl)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0,
                                      ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0);
                }
                gDPSetRenderMode((*dl)++, G_RM_AA_SUB_SURF, G_RM_AA_SUB_SURF2);
            }
            for (i = 0; i < BACK_GRID_NUM; i++) {
                for (j = 0; j < BACK_GRID_NUM; j++) {
                    if (mbBackTileGrid[j][i] != NULL) {
                        sMBBackTileDraw(dl, mbBackTileGrid[j][i]->pixels, j * BACK_TILE_W - ofsX, i * BACK_TILE_H - ofsY);
                    }
                }
            }
            sMBBackDecodePriUpdate();
        }
    }
}

// The current background zoom.
f32 MBCameraZoomGet(void) {
    return mbCameraZoom;
}

// Set the background zoom at once.
void MBCameraZoomSet(f32 zoom) {
    mbCameraZoom = zoom;
}

// Zoom the camera, moving a quarter of the remaining way each frame.
void sMBCameraZoomProc(void) {
    f32 target;
    f32 diff;
    f32 step;
    f32 next;

    target = *(f32 *)HuPrcCurrentGet()->user_data;

    while (1) {
        diff = mbCameraZoom - target;
        step = (0.0f < diff) ? diff : 0.0f - (mbCameraZoom - target);
        
        if (step <= 0.005f) {
            break;
        }
        
        step /= 4.0f;
        if (step < 0.005f) {
            step = 0.005f;
        }
        if (target < mbCameraZoom) {
            next = mbCameraZoom - step;
        } else {
            next = step + mbCameraZoom;
        }
        mbCameraZoom = next;
        HuPrcVSleep();
    }

    mbCameraZoom = target;
    mbBackScaleProc2 = NULL;
    omDelPrcObj(NULL);
}

// Start a camera zoom that slows down as it gets close.
Process* MBCameraZoomMotStart(f32 zoom) {
    f32* work;

    if (mbBackScaleProc2 != NULL) {
        omDelPrcObj(mbBackScaleProc2);
    }
    mbBackScaleProc2 = omAddPrcObj(sMBCameraZoomProc, 1U, 0, 0x40);

    work = HuMemMemoryAlloc(mbBackScaleProc2->heap, 0x10);
    mbBackScaleProc2->user_data = work;
    *work = zoom;
    return mbBackScaleProc2;
}

// Set the camera up from the background's header and start the camera process.
void sMBBackScaleInit(void) {
    Process *process;

    mbCameraScale = (f32)(mbBackModelWork->tileH * mbBackModelWork->tileRows) / 240.0f;
    mbBackCamOfs1.x = mbBackModelWork->posX;
    mbBackCamOfs1.y = mbBackModelWork->posY;
    mbBackCamOfs1.z = mbBackModelWork->posZ;
    mbBackCamOfs2.x = mbBackModelWork->atX;
    mbBackCamOfs2.y = mbBackModelWork->atY;
    mbBackCamOfs2.z = mbBackModelWork->atZ;
    mbBackCamOfs3.x = mbBackModelWork->upX;
    mbBackCamOfs3.y = mbBackModelWork->upY;
    mbBackCamOfs3.z = mbBackModelWork->upZ;
    mbBackCamRight.x = mbCameraScale * 640.0f;
    mbBackCamRight.y = mbCameraScale * 480.0f;
    mbBackCamRight.z = 511.0f;
    mbBackSubPixel[0] = 640.0f;
    mbBackSubPixel[1] = 480.0f;
    mbBackScreenCenter.x = 159.5f;
    mbBackScreenCenter.y = 119.5f;
    mbCameraScrollDiv = 1.0f;
    process = omAddPrcObj(sMBCameraProc, 0x1001, 0, 0);
    mbBackScaleProc1 = process;
    omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
    mbBackScaleProc2 = NULL;
    Hu3DCamSetPerspective(0, mbBackModelWork->fov, 10.0f, 200.0f);
    Hu3DCamSetPositionOrientation(0, &mbBackCamOfs1, &mbBackCamOfs2, &mbBackCamOfs3);
    Hu3DCamUpdateMtx(0);
}

// Stop the camera and zoom processes.
void MBBackScaleProcKill(void) {
    if (mbBackScaleProc1 != NULL) {
        omDelPrcObj(mbBackScaleProc1);
        mbBackScaleProc1 = NULL;
    }
    if (mbBackScaleProc2 != NULL) {
        omDelPrcObj(mbBackScaleProc2);
        mbBackScaleProc2 = NULL;
    }
}

// Stops the camera and zoom processes.
void MBCameraClose(void) {
    MBBackScaleProcKill();
}

// Set the camera's near and far clip distances. 0 lets the game choose them.
void MBCameraNearFarSet(f32 nearZ, f32 farZ) {
    mbCameraNearZ = nearZ;
    mbCameraFarZ = farZ;
}

// Every frame: set up the camera and scroll the view toward its target.
void sMBCameraProc(void) {
    Vec viewTrans;
    s16 ofs[2];
    Vec viewScale;
    Vec move;
    f32 dist;
    f32 camDist;
    f32 nearZ;
    f32 farZ;

    while (1) {
        camDist = HuVecDistance(&mbBackCamOfs1, &mbBackCamOfs2);
        farZ = mbCameraFarZ;
        if ((farZ == 0.0f) || (nearZ = mbCameraNearZ, (nearZ == 0.0f))) {
            farZ = camDist + 1000.0f;
            nearZ = farZ - 4000.0f;
        }
        if (nearZ < 10.0f) {
            nearZ = 10.0f;
        }
        Hu3DCamSetPerspective(0, mbBackModelWork->fov, nearZ, farZ);
        Hu3DCamSetPositionOrientation(0, &mbBackCamOfs1, &mbBackCamOfs2, &mbBackCamOfs3);
        Hu3DCamUpdateMtx(0);

        move.x = ((((mbBackScreenCenter.x - 160.0f) * mbCameraScale * -4.0f) + 640.0f) - mbBackSubPixel[0]) / mbCameraScrollDiv;
        move.y = ((((mbBackScreenCenter.y - 120.0f) * mbCameraScale * -4.0f) + 480.0f) - mbBackSubPixel[1]) / mbCameraScrollDiv;
        move.z = 0.0f;

        dist = HuVecGetLength3F(&move) / 4.0f;

        if (dist <= 1.0f) {
            mbBackDirtyF &= ~BACK_SCROLL;
            mbBackSubPixel[0] = ((mbBackScreenCenter.x - 160.0f) * mbCameraScale * -4.0f) + 640.0f;
            mbBackSubPixel[1] = ((mbBackScreenCenter.y - 120.0f) * mbCameraScale * -4.0f) + 480.0f;
        } else {
            mbBackDirtyF |= BACK_SCROLL;
            if ((mbCameraSpeed >= 0.0f) && (mbCameraSpeed < dist)) {
                MBVecNormalize(&move);
                HuVecMulScalar(&move, mbCameraSpeed * 4.0f, &move);
            }
            mbBackSubPixel[0] += move.x;
            mbBackSubPixel[1] = mbBackSubPixel[1] + move.y;
        }

        ofs[0] = mbBackSubPixel[0] / 4.0f;
        ofs[1] = mbBackSubPixel[1] / 4.0f;

        viewTrans.x = mbBackSubPixel[0] * mbCameraZoom;
        viewTrans.y = mbBackSubPixel[1] * mbCameraZoom;
        viewTrans.z = 511.5f;

        viewScale.x = mbCameraScale * 640.0f * mbCameraZoom;
        viewScale.y = mbCameraScale * 480.0f * mbCameraZoom;
        viewScale.z = 511.0f;

        CameraViewportSet(0, &viewScale, &viewTrans);
        MBBackOffsetSet(-ofs[0] + 0xA0, -ofs[1] + 0x78);
        HuPrcVSleep();
    }
}

// Set the scroll divisor: each frame the view covers 1/div of the way to its target.
void MBCameraScrollDivSet(f32 div) {
    mbCameraScrollDiv = div;
}

// The current scroll divisor.
f32 MBCameraScrollDivGet(void) {
    return mbCameraScrollDiv;
}

// Move the view to a position in the world. Returns which edges of the picture it hit.
u16 MBCameraPos3DSet(Vec *pos) {
    Vec raised;
    f32 halfW;
    f32 halfH;
    Vec2f* temp;

    HuVecCopyXYZ(&raised, pos->x, pos->y + 10.0f, pos->z);
    Hu3DCam3DToScreen(0, &raised, &mbBackScreenCenter);

    temp = &mbBackScreenCenter;

    halfW = 320.0f / (2.0f * mbCameraScale);
    temp->x += halfW - (halfW / mbCameraZoom);

    halfH = 240.0f / (2.0f * mbCameraScale);
    mbBackScreenCenter.y += halfH - (halfH / mbCameraZoom);

    return MBBackPosClamp(&mbBackScreenCenter, mbCameraScale);
}

// Move the view to a position, counted from the middle of the picture. Returns which edges it hit.
u16 MBCameraPos2DSet(Vec2f *pos) {
    mbBackScreenCenter.x = pos->x / mbCameraScale + 160.0f;
    mbBackScreenCenter.y = pos->y / mbCameraScale + 120.0f;
    return MBBackPosClamp(&mbBackScreenCenter, mbCameraScale);
}

// Get the middle of the view the camera moves to, counted from the middle of the picture.
void MBCameraPos3DGet(Vec2f* pos) {
    pos->x = (mbBackScreenCenter.x - 160.0f) * mbCameraScale;
    pos->y = (mbBackScreenCenter.y - 120.0f) * mbCameraScale;
}

// Get how far the picture is scrolled now, in pixels.
void MBCameraPos2DGet(Vec2f *pos) {
    pos->x = -((mbBackSubPixel[0] / 4.0f) - 160.0f);
    pos->y = -((mbBackSubPixel[1] / 4.0f) - 120.0f);
}

// Screen position of a board position.
void MBCamera3Dto2D(Vec *pos, Vec2f *screen) {
    Vec2f pos2d;
    Vec2f ofs;
    f32 halfH;
    f32 halfW;
    f32 div;

    Hu3DCam3DToScreen(0, pos, &pos2d);
    div = 2.0f * mbCameraScale;
    halfW = 320.0f / div;
    pos2d.x = (halfW - (halfW / mbCameraZoom)) + pos2d.x;
    halfH = 240.0f / div;
    pos2d.y = (halfH - (halfH / mbCameraZoom)) + pos2d.y;
    pos2d.x = ((pos2d.x - 160.0f) * mbCameraScale) + 160.0f;
    pos2d.y = ((pos2d.y - 120.0f) * mbCameraScale) + 120.0f;
    ofs.x = (mbBackSubPixel[0] / 4.0f) - 160.0f;
    ofs.y = (mbBackSubPixel[1] / 4.0f) - 120.0f;
    screen->x = pos2d.x + ofs.x;
    screen->y = pos2d.y + ofs.y;
}

// Set the background transparency.
void MBBackTPLvlSet(u8 alpha) {
    mbBackFadeAlpha = alpha;
}

// Set the background color inversion.
void MBBackInvertSet(s16 on) {
    if (on) {
        mbBackDirtyF |= BACK_INVERT;
    } else {
        mbBackDirtyF &= ~BACK_INVERT;
    }
}

// Set the background flip.
void MBBackFlipSet(s16 on) {
    if (on) {
        mbBackDirtyF |= BACK_FLIP;
    } else {
        mbBackDirtyF &= ~BACK_FLIP;
    }
}

// Limit how far the view scrolls per frame; a negative value means no limit.
void MBCameraSpeedSet(f32 speed) {
    mbCameraSpeed = speed;
}

// The current scroll speed limit.
f32 MBCameraSpeedGet(void) {
    return mbCameraSpeed;
}

// Check whether the camera has stopped.
s32 MBCameraStopCheck(void) {
    return mbBackDirtyF & BACK_SCROLL;
}

// Process: changes the tiles of the animated background while the view stands still.
void sMBBackAnimProc(void) {
    s32 delay = 16;
    s32 frame = 0;
    s16 x = mbBackTileX;
    s16 y = mbBackTileY;

    while (TRUE) {
        if (x == mbBackTileX && y == mbBackTileY && mbBackAnimOnF == 1) {
            if (--delay == 0) {
                if (++frame > mbBackAnimNum) {
                    frame = 0;
                }
                MBBackAnimSet(frame);
                delay = 16;
            }
        }
        x = mbBackTileX;
        y = mbBackTileY;
        HuPrcVSleep();
    }
}

// Forgets the background animation.
void MBBackAnimInit(void) {
    mbBackAnimNo = 0;
    mbBackAnimProc = NULL;
}

// Reads the tables of the animated backgrounds and starts the animation process.
void MBBackAnimCreate(s32 index) {
    s32 *header;
    u8 *anim;
    s32 headerSize;
    s32 size;
    s32 i;
    s32 j;

    mbBackAnimDirAddr = hvq_anim_ROM_START;
    mbBackTileCacheNo = 0;
    mbBackAnimNo = 0;
    headerSize = (index + 1) * 16;
    header = HuMemMemoryAllocTemp(headerSize);
    dmaRead(mbBackAnimDirAddr, header, headerSize);
    if (header[0] < index - 1) {
        return;
    }
    mbBackAnimDirAddr += header[index + 1];
    HuMemMemoryFreeTemp(header);
    header = HuMemMemoryAllocTemp(16);
    dmaRead(mbBackAnimDirAddr, header, 16);
    mbBackAnimNum = header[0];
    size = mbBackAnimNum * 4;
    size = ALIGN16(size);
    mbBackAnimFileTbl = HuMemMemoryAllocTemp(size);
    dmaRead(mbBackAnimDirAddr + 4, mbBackAnimFileTbl, size);
    mbBackAnimListTbl = HuMemMemoryAllocTemp(mbBackAnimNum * sizeof(MBBackAnimList));
    for (i = 0; i < mbBackAnimNum; i++) {
        anim = mbBackAnimDirAddr + mbBackAnimFileTbl[i];
        dmaRead(anim, header, 16);
        mbBackAnimListTbl[i].num = header[0];
        size = mbBackAnimListTbl[i].num * 4;
        size = ALIGN16(size);
        mbBackAnimListTbl[i].addr = HuMemMemoryAllocTemp(size);
        dmaRead(anim + 4, mbBackAnimListTbl[i].addr, size);
        for (j = 0; j < mbBackAnimListTbl[i].num; j++) {
            mbBackAnimListTbl[i].addr[j] += (u32)anim;
        }
        mbBackAnimListTbl[i].tileNo = HuMemMemoryAllocTemp(size);
        for (j = 0; j < mbBackAnimListTbl[i].num - 1; j++) {
            dmaRead(mbBackAnimListTbl[i].addr[j], header, 16);
            mbBackAnimListTbl[i].tileNo[j] = header[0];
        }
    }
    HuMemMemoryFreeTemp(header);
    mbBackAnimProc = omAddPrcObj(sMBBackAnimProc, 0x1001, 0, 0);
    omPrcSetStatBit(mbBackAnimProc, OM_STAT_NO_ALL_PAUSE);
    mbBackAnimOnF = 1;
}

// Ends the background animation.
void MBBackAnimKill(void) {
    MBBackAnimClose();
}

// Frees the tables of the animated backgrounds and ends the process.
void MBBackAnimClose(void) {
    s32 i;

    if (mbBackAnimProc != NULL) {
        for (i = 0; i < mbBackAnimNum; i++) {
            HuMemMemoryFreeTemp(mbBackAnimListTbl[i].tileNo);
            HuMemMemoryFreeTemp(mbBackAnimListTbl[i].addr);
        }
        HuMemMemoryFreeTemp(mbBackAnimListTbl);
        HuMemMemoryFreeTemp(mbBackAnimFileTbl);
        omDelPrcObj(mbBackAnimProc);
        mbBackAnimProc = NULL;
    }
    mbBackAnimNo = 0;
}

// ROM address of one tile of the animation.
u8 *sMBBackAnimRomGet(u16 animNo) {
    return mbBackAnimListTbl[mbBackTileCacheNo].addr[animNo] + 4;
}

// Size of one tile of the animation.
s32 sMBBackAnimSizeGet(u16 animNo) {
    return mbBackAnimListTbl[mbBackTileCacheNo].addr[animNo + 1] - mbBackAnimListTbl[mbBackTileCacheNo].addr[animNo] - 4;
}

// Picks the frame of the animation that is shown. 0 is the plain background.
void MBBackAnimSet(u16 animNo) {
    mbBackAnimNo = animNo;
    if (animNo != 0) {
        mbBackTileCacheNo = animNo - 1;
    }
}

// Lets the background animation run again.
void MBBackAnimOn(void) {
    mbBackAnimOnF = mbBackAnimOnFSave;
    MBBackDecodeFast();
}

// Stops the background animation and remembers its state.
void MBBackAnimOff(void) {
    mbBackAnimOnFSave = mbBackAnimOnF;
    mbBackAnimOnF = 0;
    MBBackDecodeSlow();
}

// Starts the background animation.
void MBBackAnimStart(void) {
    mbBackAnimOnF = 1;
}

// Stops the background animation.
void MBBackAnimStop(void) {
    mbBackAnimOnF = 0;
}

// Open the archive of the background pictures.
void MBBackHvqDataInit(void) {
    MBBackDataInit(hvq_data_ROM_START);
}

// Switch to another background.
void MBBackChange(s32 backNo) {
    MBBackCreate(backNo, 1);
    omDelPrcObj(mbBackScaleProc1);
    mbBackScaleProc1 = NULL;
}

// Sets the offset that is added to the view, for example to shake it.
void MBCameraOffsetSet(s16 x, s16 y) {
    MBBackOffsetSet(x, y);
}

// Set the camera's screen position.
void MBCameraScrPosSet(s16 x, s16 y) {
    mbBackScreenCenter.x = (x / mbCameraScale) + 160.0f;
    mbBackScreenCenter.y = (y / mbCameraScale) + 120.0f;
}
