/*
 * Textures and palettes of the models (HuTex, HuPal) and texture animations (HmfAnim).
 *
 * Mario Party 3: src/32160.c and src/34DD0.c.
 */
#include "common.h"
#include "types.h"
#include "game/hmfman.h"
#include "game/hmf.h"
#include "gcc/string.h"

#define HUTEX_MAX 128
#define HUPAL_MAX 128
#define HMFANIM_MAX 128 // players
#define HUANIM_DATA_MAX 32

// Memory tags.
#define HUTEX_TAG 15000 // textures and palettes
#define HUANIM_TAG(id) ((id) + 20000)

#define TMEM_SIZE 0x1000 // of the RDP; half of it if there is a palette

#define ANIM_SPEED_1 16 // normal speed of a player

#define TEXANIM_OFF 0x80 // HmfTexAttr.animNo: no player, or it is hidden

extern HmfPalette *HuPalTbl;
// Tables by G_IM_SIZ_*, the numbers of the macros in gbi.h.
extern u32 HuGfxSizLineBytesTbl[4]; // G_IM_SIZ_*_LINE_BYTES
extern u32 HuSprSizBytesTbl[4]; // G_IM_SIZ_*_BYTES
extern u32 HuSprSizLoadBlockTbl[4]; // G_IM_SIZ_*_LOAD_BLOCK
extern u32 HuSprSizIncrTbl[4]; // G_IM_SIZ_*_INCR
extern u32 HuSprSizShiftTbl[4]; // G_IM_SIZ_*_SHIFT
extern HmfTexEntry HuTexDefault;

HmfTexEntry *HuTexSearch(HmfData *file, const char *name);
void HuTexLoadPal(HmfData *load);
void HuPalSetup(u8 *p, HmfData *file, HmfPalette *out);
HmfPalette *HuPalSearch(HmfData *file, s16 nameNum);
void HuPalFree(HmfPalette *pal);
void HuTexAnimInit(void);
void HuAnimDataInit(void);
s16 HmfAnimAlloc(void);
s16 HuAnimDataAlloc(void);
void HuTexSetup(u8 *chunk, HmfData *load, HmfTexEntry *entry);
s16 HuAnimDataFromTrack(HmfData *file, u8 *data);

// Allocate the texture and palette tables and set up the animation tables.
void HuTexInit(void) {
    s16 i;

    HuTexTbl = HuMemAlloc(HUTEX_MAX * sizeof(HmfTexEntry));
    HuPalTbl = HuMemAlloc(HUPAL_MAX * sizeof(HmfPalette));
    for (i = 0; i < HUTEX_MAX; i++) {
        HuTexTbl[i].nameHash = 0;
    }
    for (i = 0; i < HUPAL_MAX; i++) {
        HuPalTbl[i].nameHash = 0;
    }
    HmfLoadFlags = 0;
    HuTexAnimInit();
}

// Register every "BMP1" chunk of a model file (after its palettes). A texture with the same name and id is shared.
void HuTexLoadBmp(HmfData *load) {
    char name[32];
    u8 *chunk;
    s16 id;
    s16 i;
    HmfTexEntry *entry;

    HuTexLoadPal(load);
    for (chunk = load->chunks; chunk < load->fileEnd; chunk = HmfChunkNext(chunk + 4)) {
        chunk = HmfChunkFind(HMF_TAG_BMP1, chunk, load->fileEnd);
        if (chunk == NULL) {
            break;
        }
        id = HmfStringGet(load, name, (chunk[8] << 8) + chunk[9]);
        for (i = 0; i < HUTEX_MAX; i++) {
            if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
                break;
            }
        }
        if (i == HUTEX_MAX) {
            for (i = 0; i < HUTEX_MAX; i++) {
                if (HuTexTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == HUTEX_MAX) {
                osSyncPrintf("TEXTURE OVER!\n");
                return;
            }
            entry = &HuTexTbl[i];
            entry->nameHash = id;
            strcpy(entry->name, name);
            entry->file = load;
            HuTexSetup(chunk, load, entry);
        } else {
            entry = &HuTexTbl[i];
            if (HmfLoadFlags & HU3D_ATTR_TEX_RELOAD) {
                HuMemDelayedFree(entry->img);
                entry->file = load;
                HuTexSetup(chunk, load, entry);
            }
        }
    }
}

// Free the textures (and their palettes) of a model that no other loaded model refers to.
void HuTexRelease(HmfData *hmf) {
    HmfTexEntry *tex;
    HmfData *other;
    s16 i;
    s16 j;
    s16 k;

    if (hmf->texAttrs == NULL) {
        return;
    }
    for (i = 0; i < hmf->texAttrNum; i++) {
        tex = hmf->texAttrs[i].tex;
        if (tex->nameHash == 0) {
            continue;
        }
        for (j = 0; j < HU3D_MODEL_MAX; j++) {
            other = HmfModelData[j].hmf;
            if (other == NULL || (u8)HmfModelData[j].layer != 0 || hmf == other) {
                continue;
            }
            if (other->texAttrs == NULL) {
                continue;
            }
            for (k = 0; k < other->texAttrNum; k++) {
                if (other->texAttrs[k].tex == tex) {
                    break;
                }
            }
            if (k != other->texAttrNum) {
                break;
            }
        }
        if (j == HU3D_MODEL_MAX) {
            tex->nameHash = 0;
            tex->file = NULL;
            if (tex->fmt == G_IM_FMT_CI) {
                HuPalFree(tex->palette);
            }
            HuMemDelayedFree(tex->img);
        }
    }
}

// Find the texture with name number nameNum of a file.
HmfTexEntry *HuTexSearchByNum(HmfData *file, s16 nameNum) {
    char name[0x20];

    HmfStringGet(file, name, nameNum);
    return HuTexSearch(file, name);
}

// Find a texture by name.
HmfTexEntry *HuTexSearchByName(HmfData *hmf, const char *name) {
    return HuTexSearch(hmf, name);
}

// Return the loaded texture with this name, or NULL.
HmfTexEntry *HuTexSearch(HmfData *file, const char *name) {
    u16 id;
    u16 i;

    id = HmfStringHash(name);
    for (i = 0; i < HUTEX_MAX; i++) {
        if (HuTexTbl[i].nameHash != 0 && HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == HUTEX_MAX) {
        return NULL;
    }
    return &HuTexTbl[i];
}

// Fill a texture entry from a "BMP1" chunk: size, format and pixel data. 24 bit images are converted to RGBA16
// using only their red byte, so they come out gray. Of an image too big for the texture memory, only 16x16 texels are used.
void HuTexSetup(u8 *chunk, HmfData *load, HmfTexEntry *entry) {
    u8 *dst;
    u8 value;
    u16 color;
    u16 format;
    u16 size;
    u16 i;

    chunk += 0xB;
    entry->width = chunk[3];
    entry->height = chunk[5];
    if (chunk[0] == 0x28) {
        entry->fmt = G_IM_FMT_CI;
        entry->palette = HuPalSearch(load, (chunk[6] << 8) + chunk[7]);
        entry->paletteNo = (chunk[8] << 8) + chunk[9];
        entry->siz = G_IM_SIZ_8b;
        if (entry->palette->numColors <= 16) {
            format = 1;
        } else {
            format = 2;
        }
        chunk += 4;
    } else {
        switch (chunk[1]) {
            case 8:
                entry->siz = G_IM_SIZ_8b;
                format = 2;
                break;
            case 16:
                entry->siz = G_IM_SIZ_16b;
                format = 4;
                break;
            case 4:
                entry->siz = G_IM_SIZ_4b;
                format = 1;
                break;
            case 32:
                entry->siz = G_IM_SIZ_32b;
                format = 8;
                break;
            default:
                entry->siz = G_IM_SIZ_16b;
                format = 6;
                break;
        }
        switch (chunk[0]) {
            case 0x26:
                entry->fmt = G_IM_FMT_RGBA;
                break;
            case 0x27:
                entry->fmt = G_IM_FMT_RGBA;
                break;
            case 0x25:
                entry->fmt = G_IM_FMT_IA;
                break;
            default:
                entry->fmt = G_IM_FMT_I;
                break;
        }
    }
    size = (chunk[8] << 8) + chunk[9];
    if (format != 6) {
        if ((entry->fmt == G_IM_FMT_CI && size > TMEM_SIZE / 2) || size > TMEM_SIZE) {
            entry->width = entry->height = 16;
        }
        entry->img = HuMemAllocTag(size, HUTEX_TAG);
        bcopy(chunk + 0xA, entry->img, size);
    } else {
        size = size / 3 * 2;
        if (size > TMEM_SIZE) {
            entry->width = entry->height = 16;
        }
        entry->img = HuMemAllocTag(size, HUTEX_TAG);
        dst = entry->img;
        chunk += 0xA;
        for (i = 0; i < size; i += 2) {
            value = *chunk & 0xF8;
            color = (value << 8) + (value << 3) + (value >> 2) + 1;
            /* red, green and blue */
            chunk++;
            chunk++;
            chunk++;
            *dst++ = color >> 8;
            *dst++ = color;
        }
    }
}

// Register every "PAL1" chunk of a model file, counting how often each palette is used.
void HuTexLoadPal(HmfData *load) {
    char name[32];
    u8 *chunk;
    s16 id;
    s16 i;
    HmfPalette *entry;

    for (chunk = load->chunks; chunk < load->fileEnd; chunk = HmfChunkNext(chunk + 4)) {
        chunk = HmfChunkFind(HMF_TAG_PAL1, chunk, load->fileEnd);
        if (chunk == NULL) {
            break;
        }
        id = HmfStringGet(load, name, (chunk[8] << 8) + chunk[9]);
        for (i = 0; i < HUPAL_MAX; i++) {
            if (HuPalTbl[i].nameHash == id && strcmp(HuPalTbl[i].name, name) == 0) {
                break;
            }
        }
        if (i == HUPAL_MAX) {
            for (i = 0; i < HUPAL_MAX; i++) {
                if (HuPalTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == HUPAL_MAX) {
                return;
            }
            entry = &HuPalTbl[i];
            entry->nameHash = id;
            strcpy(entry->name, name);
            entry->file = load;
            entry->refCount = 1;
            HuPalSetup(chunk, load, entry);
        } else {
            entry = &HuPalTbl[i];
            if (HmfLoadFlags & HU3D_ATTR_TEX_RELOAD) {
                HuMemDelayedFree(entry->img);
                entry->file = load;
                HuPalSetup(chunk, load, entry);
            }
            entry->refCount++;
        }
    }
}

// Return the palette with name number nameNum of a file, or NULL.
HmfPalette *HuPalSearch(HmfData *file, s16 nameNum) {
    char name[0x20];
    u16 id;
    u16 i;

    id = HmfStringGet(file, name, nameNum);
    for (i = 0; i < HUPAL_MAX; i++) {
        if ((u16)HuPalTbl[i].nameHash != 0 && (u16)HuPalTbl[i].nameHash == id && strcmp(HuPalTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == HUPAL_MAX) {
        return NULL;
    }
    return &HuPalTbl[i];
}

// Free all palettes that belong to a file.
void HuPalFreeFile(HmfData *file) {
    s16 i;

    for (i = 0; i < HUPAL_MAX; i++) {
        if (HuPalTbl[i].nameHash != 0 && HuPalTbl[i].file == file) {
            HuPalFree(&HuPalTbl[i]);
        }
    }
}

// Free one palette entry.
void HuPalFree(HmfPalette *pal) {
    pal->nameHash = 0;
    pal->file = NULL;
    HuMemDelayedFree(pal->img);
}

// Convert a "PAL1" chunk of 32 bit colors to an RGBA16 palette. Alpha below 0x80 becomes transparent.
void HuPalSetup(u8 *p, HmfData *file, HmfPalette *out) {
    s16 count;
    u16 *pal;
    s16 i;

    p += 0xA;
    count = (p[0] << 8) + p[1];
    out->img = HuMemAllocTag(count * 2, HUTEX_TAG);
    out->numColors = count;
    p += 2;
    pal = out->img;
    for (i = 0; i < count; i++) {
        pal[i] = ((p[i * 4] & 0xF8) << 8) + ((p[i * 4 + 1] & 0xF8) << 3) + ((p[i * 4 + 2] & 0xF8) >> 2) + (p[i * 4 + 3] >= 0x80 ? 1 : 0);
    }
}

// Makes every model that uses the given texture use the default entry instead.
void HuTexReplaceDefault(HmfTexEntry *tex) {
    HmfData *hmf;
    s16 i;
    s16 j;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (HmfModelData[i].hmf != NULL) {
            hmf = HmfModelData[i].hmf;
            for (j = 0; j < hmf->texAttrNum; j++) {
                if (hmf->texAttrs[j].tex == tex) {
                    hmf->texAttrs[j].tex = &HuTexDefault;
                }
            }
        }
    }
}

// Allocate and clear the animation players and the animation data table.
void HuTexAnimInit(void) {
    s16 i;

    HmfAnimTbl = HuMemAlloc(HMFANIM_MAX * sizeof(HmfAnimPlayer));
    for (i = 0; i < HMFANIM_MAX; i++) {
        HmfAnimTbl[i].dataNo = -1;
    }
    HuAnimDataInit();
}

// Create an animation player from the animation data and attach it to the named texture of one model, or of every model if hmf is -1. Returns the player number, or -1.
s32 HmfAnimCreate(HmfData *hmf, void *data, s32 bankArg, const char *name) {
    s16 a2 = bankArg;

    s16 id;
    s16 i;
    s16 j;
    s16 k;
    HmfTexEntry *tex;

    id = HmfStringHash(name);
    for (i = 0; i < HUTEX_MAX; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == HUTEX_MAX) {
        osSyncPrintf("Can't Find TextureName! EntryAnimMAn\n");
        return -1;
    }
    for (j = 0; j < HMFANIM_MAX; j++) {
        if (HmfAnimTbl[j].dataNo == -1) {
            break;
        }
    }
    if (j == HMFANIM_MAX) {
        return -1;
    }
    HmfAnimTbl[j].dataNo = HuAnimDataRead(data);
    HmfAnimTbl[j].bankNo = a2;
    HmfAnimTbl[j].frameNo = 0;
    HmfAnimTbl[j].time = 0;
    HmfAnimTbl[j].speed = ANIM_SPEED_1;
    HmfAnimTbl[j].attr = 0;
    HuAnimDataTbl[HmfAnimTbl[j].dataNo].refCount = 1;
    tex = &HuTexTbl[i];
    if (hmf != (HmfData *)-1) {
        for (i = 0; i < hmf->texAttrNum; i++) {
            if (hmf->texAttrs[i].tex == tex) {
                hmf->texAttrs[i].animNo = j;
            }
        }
    } else {
        for (k = 0; k < HU3D_MODEL_MAX; k++) {
            if (HmfModelData[k].hmf != NULL && (u8)HmfModelData[k].layer == 0) {
                hmf = HmfModelData[k].hmf;
                for (i = 0; i < hmf->texAttrNum; i++) {
                    if (hmf->texAttrs[i].tex == tex) {
                        hmf->texAttrs[i].animNo = j;
                    }
                }
            }
        }
    }
    return j;
}

// Like HmfAnimCreate, but the new player shares the animation data of the existing player srcPlayer.
s16 HmfAnimLink(HmfData *hmf, u16 srcPlayer, s16 bank, const char *name) {
    s16 i;
    s16 j;
    s16 id;
    s16 idx;
    HmfTexEntry *entry;
    HmfAnimPlayer *p;

    id = HmfStringHash(name);
    for (i = 0; i < HUTEX_MAX; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i == HUTEX_MAX) {
        osSyncPrintf("Can't Find TextureName! LinkAnimMAn\n");
        return -1;
    }
    idx = HmfAnimAlloc();
    if (idx == -1) {
        return -1;
    }
    p = &HmfAnimTbl[idx];
    p->dataNo = HmfAnimTbl[srcPlayer].dataNo;
    p->bankNo = bank;
    p->attr = 0;
    p->time = 0;
    p->frameNo = 0;
    p->speed = ANIM_SPEED_1;
    HuAnimDataTbl[p->dataNo].refCount++;
    entry = &HuTexTbl[i];
    if (hmf != (HmfData *)-1) {
        for (i = 0; i < hmf->texAttrNum; i++) {
            if (hmf->texAttrs[i].tex == entry) {
                hmf->texAttrs[i].animNo = idx;
            }
        }
    } else {
        for (j = 0; j < HU3D_MODEL_MAX; j++) {
            if (HmfModelData[j].hmf != NULL && (u8)HmfModelData[j].layer == 0) {
                hmf = HmfModelData[j].hmf;
                for (i = 0; i < hmf->texAttrNum; i++) {
                    if (hmf->texAttrs[i].tex == entry) {
                        hmf->texAttrs[i].animNo = idx;
                    }
                }
            }
        }
    }
    return idx;
}

// Allocate the animation data table and mark all 32 sets free.
void HuAnimDataInit(void) {
    s16 i;

    HuAnimDataTbl = HuMemAlloc(HUANIM_DATA_MAX * sizeof(HmfAnimData));
    for (i = 0; i < HUANIM_DATA_MAX; i++) {
        HuAnimDataTbl[i].images = NULL;
    }
}

// Unpack an animation file (palette, images and frame banks) into a free data set. A file without banks gets one bank that shows each image for one frame. Returns the set number, or -1 if all are used.
s16 HuAnimDataRead(void *fileData) {
    u8 *data = fileData;
    HmfAnimData *anim;
    HmfAnimBmp *tex;
    HmfAnimFrame *frame;
    u8 *p;
    u8 *src;
    u8 *img;
    s16 id;
    s16 i;
    s16 j;
    s16 count;
    s16 w;
    s16 h;
    s16 n;
    s16 total;
    s16 dur;
    s16 v;
    s16 bpp;
    s32 npal;

    for (id = 0; id < HUANIM_DATA_MAX; id++) {
        if (HuAnimDataTbl[id].images == NULL) {
            break;
        }
    }
    if (id == HUANIM_DATA_MAX) {
        return -1;
    }
    anim = &HuAnimDataTbl[id];
    anim->flags = (data[0x18] << 8) + data[0x19];
    bpp = anim->flags & 0xFF;
    anim->colorNum = npal = data[0x1A];
    p = data + (data[0xD] << 16) + (data[0xE] << 8) + data[0xF];
    if (bpp < 9) {
        if (npal >= 2 && !(anim->flags & 0x8000)) {
            npal *= 2;
            anim->palette = HuMemAllocTag(npal, HUANIM_TAG(id));
            bcopy(p, anim->palette, npal);
        } else {
            anim->colorNum = 0;
            anim->palette = NULL;
        }
    } else {
        anim->colorNum = 0;
        anim->palette = NULL;
    }
    anim->bmpNum = count = (data[0x10] << 8) + data[0x11];
    anim->images = HuMemAllocTag(count * sizeof(HmfAnimBmp), HUANIM_TAG(id));
    p = data + (data[1] << 16) + (data[2] << 8) + data[3];
    for (i = 0; i < count; i++, p += 12) {
        tex = &anim->images[i];
        img = data + (p[1] << 16) + (p[2] << 8) + p[3];
        w = tex->width = (p[4] << 8) + p[5];
        h = tex->height = (p[6] << 8) + p[7];
        tex->centerX = (p[8] << 8) + p[9];
        tex->centerY = (p[10] << 8) + p[11];
        tex->data = HuMemAllocTag(w * h * bpp / 8, HUANIM_TAG(id));
        bcopy(img, tex->data, w * h * bpp / 8);
        tex->palette = anim->palette;
        tex->colorNum = anim->colorNum;
    }
    anim->bankNum = n = (data[0x12] << 8) + data[0x13];
    if (n != 0) {
        anim->banks = HuMemAllocTag(n * sizeof(HmfAnimBank), HUANIM_TAG(id));
        p = data + (data[5] << 16) + (data[6] << 8) + data[7];
        for (i = 0; i < n; i++) {
            src = data + (p[i * 4 + 1] << 16) + (p[i * 4 + 2] << 8) + p[i * 4 + 3];
            anim->banks[i].frameNum = v = (src[0] << 8) + src[1];
            anim->banks[i].frames = HuMemAllocTag(v * sizeof(HmfAnimFrame), HUANIM_TAG(id));
            src += 2;
            total = 0;
            for (j = 0; j < v; j++, src += 7) {
                frame = &anim->banks[i].frames[j];
                frame->imageNo = (src[0] << 8) + src[1];
                frame->time = dur = (src[2] << 8) + src[3];
                if (dur > 0) {
                    total += dur;
                }
                frame->ofsX = src[4];
                frame->ofsY = src[5];
                frame->flip = src[6];
            }
            anim->banks[i].totalTime = total;
        }
    } else {
        anim->bankNum = 1;
        anim->banks = HuMemAllocTag(sizeof(HmfAnimBank), HUANIM_TAG(id));
        anim->banks->frameNum = v = count;
        anim->banks->frames = HuMemAllocTag(v * sizeof(HmfAnimFrame), HUANIM_TAG(id));
        for (j = 0; j < v; j++) {
            frame = &anim->banks->frames[j];
            frame->imageNo = j;
            frame->time = 1;
            frame->ofsY = 0;
            frame->ofsX = 0;
            frame->flip = 0;
        }
        anim->banks->totalTime = v;
    }
    return id;
}

// Clear the player flags in clearBits, then set those in setBits.
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];

    p->attr = setBits | (p->attr & ~clearBits);
}

// Switch the player to another frame bank, from its first frame.
void HmfAnimBankSet(s32 player, u8 bank) {
    HmfAnimPlayer *p = &HmfAnimTbl[(s16)player];

    p->bankNo = bank;
    p->frameNo = 0;
    p->time = 0;
}

// Jump to a frame of the current bank and reset the speed to normal.
void HmfAnimFrameSet(s32 player, u8 frame) {
    HmfAnimPlayer *p = &HmfAnimTbl[(s16)player];
    HmfAnimBank *e;

    p->frameNo = frame;
    e = &HuAnimDataTbl[p->dataNo].banks[p->bankNo];
    if (e->frameNum <= frame) {
        p->frameNo = frame % e->frameNum;
    }
    p->time = 0;
    p->speed = ANIM_SPEED_1;
}

// Return the number of frames in the player's current bank.
u8 HmfAnimFrameCountGet(s16 player) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];
    HmfAnimBank *e = &HuAnimDataTbl[p->dataNo].banks[p->bankNo];

    return e->frameNum;
}

// Advance every running player by a number of ticks, stopping or looping at the end of its bank.
void HmfAnimExec(u16 ticks) {
    s16 i;
    s16 j;
    HmfAnimPlayer *p;
    HmfAnimBank *e;

    for (i = 0; i < HMFANIM_MAX; i++) {
        if (HmfAnimTbl[i].dataNo == -1 || (HmfAnimTbl[i].attr & HMFANIM_ATTR_MOTION)) {
            continue;
        }
        p = &HmfAnimTbl[i];
        if (p->attr & HMFANIM_ATTR_STOP) {
            continue;
        }
        e = &HuAnimDataTbl[p->dataNo].banks[p->bankNo];
        for (j = 0; j < ticks; j++) {
            p->time += p->speed;
            while (p->time >= e->frames[p->frameNo].time * ANIM_SPEED_1) {
                p->time -= e->frames[p->frameNo].time * ANIM_SPEED_1;
                p->frameNo++;
                if (e->frameNum <= p->frameNo) {
                    if ((p->attr & HMFANIM_ATTR_ONCE) || e->frames[p->frameNo - 1].time != -1) {
                        p->frameNo--;
                    } else {
                        p->frameNo = 0;
                        p->time = 0;
                    }
                }
            }
        }
    }
}

// Set a player's speed (1.0 is normal).
void HmfAnimSpeedSet(s16 player, f32 speed) {
    HmfAnimTbl[player].speed = speed * ANIM_SPEED_1;
}

// Free a player and release its animation data.
void HmfAnimKill(s16 player) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];

    if (p->dataNo != -1) {
        HuAnimDataRelease(p->dataNo);
        p->dataNo = -1;
    }
}

// Drop one reference to a data set and free it when none are left.
void HuAnimDataRelease(s16 set) {
    if (HuAnimDataTbl[set].images != NULL) {
        HuAnimDataTbl[set].refCount--;
        if (HuAnimDataTbl[set].refCount == 0) {
            HuMemDelayedFreeAllWithTag(HUANIM_TAG(set));
            HuAnimDataTbl[set].images = NULL;
        }
    }
}

// Same as HmfAnimKill.
void HmfAnimKill2(s16 player) {
    HmfAnimKill(player);
}

// Free all animation data and mark all players free.
void HmfAnimKillAll(void) {
    s16 i;

    for (i = 0; i < HUANIM_DATA_MAX; i++) {
        if (HuAnimDataTbl[i].images != NULL) {
            HuAnimDataTbl[i].images = NULL;
            HuMemDelayedFreeAllWithTag(HUANIM_TAG(i));
        }
    }
    for (i = 0; i < HMFANIM_MAX; i++) {
        HmfAnimTbl[i].dataNo = -1;
    }
}

// Forget all textures and palettes and free their memory.
void HuTexKillAll(void) {
    s16 i;

    for (i = 0; i < HUTEX_MAX; i++) {
        HuTexTbl[i].nameHash = 0;
    }
    for (i = 0; i < HUPAL_MAX; i++) {
        HuPalTbl[i].nameHash = 0;
    }
    HuMemDelayedFreeAllWithTag(HUTEX_TAG);
}

// Write the width and height of the named texture to out[0] and out[1]; unchanged if not found.
void HuTexSizeGet(const char *name, u16 *out) {
    u16 id = HmfStringHash(name);
    u16 i;
    HmfTexEntry *entry;

    for (i = 0; i < HUTEX_MAX; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i != HUTEX_MAX) {
        entry = HuTexTbl;
        out[0] = entry[i].width;
        out[1] = entry[i].height;
    }
}

// Before drawing a model: point each texture segment (and its palette segment) at the current animation frame, or at the model's own texture if it has no active player.
void HmfAnimSetSegments(HmfData *hmf) {
    HmfAnimPlayer *p;
    HmfAnimData *q;
    HmfTexEntry *tex;
    s16 i;
    s32 id;
    s32 frame;
    HmfAnimBank *e;
    s32 no;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].imgSeg == -1) {
            continue;
        }
        no = hmf->texAttrs[i].animNo;
        if (!(no & TEXANIM_OFF)) {
            if (HmfAnimTbl[no].dataNo != -1) {
                p = &HmfAnimTbl[no];
                id = HmfAnimTbl[no].dataNo;
                e = &HuAnimDataTbl[id].banks[p->bankNo];
                frame = e->frames[p->frameNo].imageNo;
                q = &HuAnimDataTbl[id];
                id = frame;
                if (id != -1) {
                    gSPSegment(gMainGfxPos++, hmf->texAttrs[i].imgSeg, osVirtualToPhysical(q->images[id].data));
                    if (HuAnimDataTbl[p->dataNo].palette != NULL) {
                        gSPSegment(gMainGfxPos++, hmf->texAttrs[i].palSeg, osVirtualToPhysical(q->images[id].palette));
                    }
                    continue;
                }
            }
        }
        tex = hmf->texAttrs[i].tex;
        gSPSegment(gMainGfxPos++, hmf->texAttrs[i].imgSeg, osVirtualToPhysical(tex->img));
        if (tex->palette != NULL) {
            gSPSegment(gMainGfxPos++, hmf->texAttrs[i].palSeg, osVirtualToPhysical(tex->palette->img));
            // NO-EFFECT-REVIEW: this test does nothing. Without it the ROM's registers don't match.
            if (hmf->texAttrs[i].imgSeg && hmf->texAttrs[i].palSeg) {}
        }
    }
}

// Show the model's own textures instead of its animations.
void HmfAnimHide(HmfData *hmf) {
    s16 i;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].imgSeg != -1) {
            hmf->texAttrs[i].animNo |= TEXANIM_OFF;
        }
    }
}

// Turn the model's texture animations back on.
void HmfAnimShow(HmfData *hmf) {
    s16 i;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].imgSeg != -1) {
            hmf->texAttrs[i].animNo &= TEXANIM_OFF - 1;
        }
    }
}

// Create a player for each "VX" (texture swap) track in the file's "MTN1" chunks and attach it to the texture it replaces. Returns 0 if there are none.
s32 HmfMotionTexSetup(HmfData *hmf) {
    u8 buf[32];
    u8 *chunk;
    u8 *p;
    u8 *q;
    s16 count;
    s16 i;
    s16 n;
    s16 idx;
    s16 id;
    s16 k;
    HmfTexAttr *ref;
    HmfTexEntry *tex;

    count = 0;
    chunk = hmf->chunks;
    while (1) {
        chunk = HmfChunkFind(HMF_TAG_MTN1, chunk, hmf->fileEnd);
        if (chunk == NULL) {
            break;
        }
        p = chunk + 13;
        n = chunk[10];
        for (i = 0; i < n; i++) {
            q = p;
            p += (p[0] << 8) + p[1] + 2;
            if (q[2] == 'V' && q[3] == 'X') {
                q += 4;
                idx = HmfAnimAlloc();
                if (idx == -1) {
                    break;
                }
                buf[count] = idx;
                HmfAnimTbl[idx].dataNo = HuAnimDataFromTrack(hmf, q);
                HmfAnimTbl[idx].bankNo = 0;
                HmfAnimTbl[idx].frameNo = 0;
                HmfAnimTbl[idx].time = 0;
                HmfAnimTbl[idx].speed = ANIM_SPEED_1;
                HmfAnimTbl[idx].attr = HMFANIM_ATTR_MOTION;
                HuAnimDataTbl[HmfAnimTbl[idx].dataNo].refCount = 1;
                ref = &hmf->texAttrs[(q[2] << 8) + q[3]];
                id = ref->tex->nameHash;
                for (k = 0; k < HUTEX_MAX; k++) {
                    if (HuTexTbl[k].nameHash == id && strcmp(HuTexTbl[k].name, ref->tex->name) == 0) {
                        break;
                    }
                }
                tex = &HuTexTbl[k];
                for (k = 0; k < hmf->texAttrNum; k++) {
                    if (hmf->texAttrs[k].tex == tex) {
                        hmf->texAttrs[k].animNo = idx;
                    }
                }
                count++;
            }
        }
        chunk = HmfChunkNext(chunk + 4);
    }
    if (count == 0) {
        hmf->texAnimNo = NULL;
        return 0;
    }
    hmf->texAnimNo = HuMemAllocTag(count, hmf->memTag + 1);
    for (k = 0; k < count; k++) {
        hmf->texAnimNo[k] = buf[k];
    }
    hmf->texAnimNum = count;
    return 1;
}

// Build a data set from a motion's list of textures and durations, ending with a loop-back frame.
s16 HuAnimDataFromTrack(HmfData *file, u8 *data) {
    HmfAnimData *b;
    HmfAnimFrame *f = NULL;
    HmfAnimBmp *t;
    HmfTexEntry *src;
    u8 *p;
    s16 id;
    s16 count;
    s16 tag;
    s16 i;
    s16 total;

    id = HuAnimDataAlloc();
    if (id == -1) {
        return -1;
    }
    b = &HuAnimDataTbl[id];
    b->bmpNum = count = (data[4] << 8) + data[5];
    b->images = HuMemAllocTag(count * sizeof(HmfAnimBmp), tag = HUANIM_TAG(id));
    p = data + 6;
    b->flags = (data[0x18] << 8) + data[0x19];
    b->bankNum = 1;
    b->banks = HuMemAllocTag(sizeof(HmfAnimBank), tag);
    b->banks->frameNum = count + 1;
    b->banks->frames = HuMemAllocTag((count + 1) * sizeof(HmfAnimFrame), tag);
    total = 0;
    for (i = 0; i < count; i++, p += 4) {
        t = &b->images[i];
        f = &b->banks->frames[i];
        src = HuTexSearchByNum(file, (p[0] << 8) + p[1]);
        t->width = src->width;
        t->height = src->height;
        t->centerY = 0;
        t->centerX = 0;
        t->data = src->img;
        f->imageNo = i;
        f->time = (p[2] << 8) + p[3];
        if (f->time == 0) {
            f->time = 1;
        }
        if (f->time > 0) {
            total += f->time;
        }
        f->ofsX = f->ofsY = f->flip = 0;
        if (src->fmt == G_IM_FMT_CI) {
            t->colorNum = src->palette->numColors;
            t->palette = src->palette->img;
        }
    }
    f++;
    f->imageNo = 0;
    f->time = -1;
    b->banks->totalTime = total;
    b->colorNum = b->images->colorNum;
    b->palette = b->images->palette;
    return id;
}

// Return a free player number, or -1.
s16 HmfAnimAlloc(void) {
    s16 i;

    for (i = 0; i < HMFANIM_MAX; i++) {
        if (HmfAnimTbl[i].dataNo == -1) {
            return i;
        }
    }
    return -1;
}

// Return a free animation data set number, or -1.
s16 HuAnimDataAlloc(void) {
    s16 i;

    for (i = 0; i < HUANIM_DATA_MAX; i++) {
        if (HuAnimDataTbl[i].images == NULL) {
            return i;
        }
    }
    return -1;
}

// Restart the player's bank and step it forward by count frames.
void HmfAnimTimeSet(s16 idx, s16 count) {
    HmfAnimPlayer *p;
    HmfAnimBank *e;
    s16 j;

    if (HmfAnimTbl[idx].dataNo == -1) {
        return;
    }
    p = &HmfAnimTbl[idx];
    e = &HuAnimDataTbl[p->dataNo].banks[p->bankNo];
    p->frameNo = 0;
    p->time = 0;
    for (j = 0; j < count; j++) {
        p->time++;
        while (p->time >= e->frames[p->frameNo].time) {
            p->time -= e->frames[p->frameNo].time;
            p->frameNo++;
            if (e->frameNum <= p->frameNo) {
                if ((p->attr & HMFANIM_ATTR_ONCE) || e->frames[p->frameNo - 1].time != -1) {
                    p->frameNo--;
                } else {
                    p->frameNo = 0;
                    p->time = 0;
                }
            }
        }
    }
}

// Overlay that explains a minigame: one for the first 30, one for the others.
s32 MgExplanationOvlGet(s16 overlayID) {
    s32 explanationOverlayID;

    if (overlayID < 30) {
        explanationOverlayID = 0x5F;
    } else {
        explanationOverlayID = 0x60;
    }
    return explanationOverlayID;
}

// Appends commands that load a rectangle of a texture and set up the render tile.
void HuGfxLoadTile(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, 0,
               G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                   lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    *gdl = gfx;
}

// Loads a tile of a texture, with a chosen render tile and texture memory address.
void HuGfxLoadTileEx(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, tmem,
               G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                   lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    *gdl = gfx;
}

// The commands of gDPLoadTextureBlock, but as a function whose format and size can be variables.
void HuGfxLoadBlock(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;
    timg = (u8 *)timg + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 1,
                       timg);
    gDPSetTile(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 0, 0, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0,
                 (((width * height) + HuSprSizIncrTbl[siz]) >> HuSprSizShiftTbl[siz]) - 1,
                 CALC_DXT(width, HuSprSizBytesTbl[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((width * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

// Block load for 4-bit textures.
void HuGfxLoadBlock4b(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;
    timg += (width * ult) >> 1;

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, (((width >> 1) + 7) >> 3), 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

// Block load with a chosen render tile and texture memory address.
void HuGfxLoadBlockEx(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;
    timg = (u8 *)timg + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 1, timg);
    gDPSetTile(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 0, tmem, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0,
                 (((width * height) + HuSprSizIncrTbl[siz]) >> HuSprSizShiftTbl[siz]) - 1,
                 CALC_DXT(width, HuSprSizBytesTbl[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((width * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

// 4-bit block load with a chosen render tile and texture memory address.
void HuGfxLoadBlock4bEx(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;
    timg += (width * ult) >> 1;

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, (((width >> 1) + 7) >> 3), tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

// Sets the rotation and translation parts of a matrix for 2D use (angle in degrees).
void HuMtx2DSet(f32 (*m)[4], f64 x, f64 y, f64 angle) {
    f32 rad;

    angle -= (s32)(angle / 360.0) * 360;
    rad = angle * 3.14159 / 180.0;
    m[0][0] = cosf(rad);
    m[0][1] = sinf(rad);
    m[1][0] = -sinf(rad);
    m[1][1] = cosf(rad);
    m[3][0] = x;
    m[3][1] = y;
}

// Offsets the matrix by a point and writes the result as a fixed-point matrix.
void HuMtx2DApply(Vec2f *v, f32 (*m)[4], s16 *out) {
    m[3][0] = v->x * m[0][0] + m[3][0] + v->y * m[1][0];
    m[3][1] = v->x * m[0][1] + m[3][1] + v->y * m[1][1];
    out[0] = (s32)(m[0][0] * 65536.0f) >> 16;
    out[1] = (s32)(m[0][1] * 65536.0f) >> 16;
    out[4] = (s32)(m[1][0] * 65536.0f) >> 16;
    out[5] = (s32)(m[1][1] * 65536.0f) >> 16;
    out[12] = (s32)(m[3][0] * 65536.0f) >> 16;
    out[13] = (s32)(m[3][1] * 65536.0f) >> 16;
    out[16] = (s32)(m[0][0] * 65536.0f);
    out[17] = (s32)(m[0][1] * 65536.0f);
    out[20] = (s32)(m[1][0] * 65536.0f);
    out[21] = (s32)(m[1][1] * 65536.0f);
    out[28] = (s32)(m[3][0] * 65536.0f);
    out[29] = (s32)(m[3][1] * 65536.0f);
}
