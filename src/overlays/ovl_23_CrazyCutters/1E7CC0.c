/*
 * Crazy Cutters: the mask of the paper.
 * Makes a copy of the picture on the paper and erases the pixels that were cut, for textures with 4 and 8 bits per
 * pixel; counts what is left.
 */
#include "common.h"
#include "game/malloc.h"
#include "game/sprite.h"

typedef struct CutterColor {
    /* 0x00 */ u8 high;
    /* 0x01 */ u8 low; // bit 0 is alpha
} CutterColor; // sizeof 2
s8 *crazyCutters_MaskCreate(s16 group, s16 member, s32 *width, s32 *height);
s32 crazyCutters_MaskErase(s16 group, s16 member, s32 x, s32 y, s32 width, s32 height, s8 *mask);
s32 crazyCutters_PointErase(s16 group, s16 member, s32 x, s32 y);
s32 crazyCutters_PixelSet4(u32 x, s32 y, u32 width, u8 *data, u8 index);
s32 crazyCutters_PixelSet8(u32 x, s32 y, u32 width, u8 *data, u8 index);
u16 crazyCutters_ClearColorGet(CutterColor *palette, u16 format);
s32 crazyCutters_MaskCount(s16 group, s16 member, s32 x, s32 y, s32 width, s32 height, s8 *mask);
s32 crazyCutters_PixelCheck4(u32 x, s32 y, u32 width, u8 *data, u8 index);
s32 crazyCutters_PixelCheck8(u32 x, s32 y, u32 width, u8 *data, u8 index);

/* makes a list of the points that a picture has a color for (255: yes, 0: no) */
s8 *crazyCutters_MaskCreate(s16 group, s16 member, s32 *width, s32 *height) {
    HuSprite *sprite = HuSprGet(group, member);
    HuSprBitmap *bmp = &sprite->res->images[sprite->imageNo];
    u8 *mask = HuMemAllocTag(bmp->width * bmp->height, OM_OBJ_TAG);
    u8 *data = bmp->pixels;
    u16 *palette = sprite->res->palette;
    u8 *dst;
    u16 shade;
    s32 stride;
    s32 evenWidth;
    u32 x;
    u32 y;
    u8 index;

    *width = bmp->width;
    *height = bmp->height;
    switch (sprite->res->pixelBits & 0xF) {
    case 4:
        stride = bmp->width;
        evenWidth = stride + (bmp->width & 1);
        stride = evenWidth >> 1;
        for (y = 0; y < bmp->height; y++) {
            for (x = 0; x < bmp->width; x++) {
                index = *(data + stride * y + (x >> 1));
                if (x & 1) {
                    index &= 0xF;
                } else {
                    index >>= 4;
                }
                shade = palette[index];
                dst = mask + bmp->width * y + x;
                if (shade >= 0x80) {
                    *dst = 0xFF;
                } else {
                    *dst = 0;
                }
            }
        }
        break;
    case 8:
        for (y = 0; y < bmp->height; y++) {
            for (x = 0; x < bmp->width; x++) {
                stride = bmp->width;
                shade = palette[*(data + stride * y + x)];
                *(mask + stride * y + x) = (shade & 1) ? 0xFF : 0;
            }
        }
        break;
    }
    return (s8 *)mask;
}

/* makes the points of a sprite transparent where mask is set, and counts those that change */
s32 crazyCutters_MaskErase(s16 group, s16 member, s32 x, s32 y, s32 width, s32 height, s8 *mask) {
    u8 *data;
    s32 w = width;
    s32 h = height;
    s32 (*func)(u32, s32, u32, u8 *, u8) = NULL;
    HuSprite *sprite = HuSprGet(group, member);
    u8 index = crazyCutters_ClearColorGet(sprite->res->palette, sprite->res->pixelBits);
    HuSprBitmap *bmp = &sprite->res->images[sprite->imageNo];
    s32 num;
    s32 i;
    s32 j;

    data = bmp->pixels;
    switch (sprite->res->pixelBits & 0xF) {
    case 4:
        func = crazyCutters_PixelSet4;
        break;
    case 8:
        func = crazyCutters_PixelSet8;
        break;
    }
    num = 0;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            if (j + x >= 0 && j + x < bmp->width && i + y >= 0 && i + y < bmp->height && *(mask + w * i + j) != 0) {
                num += func(j + x, i + y, bmp->width, data, index) != 0;
            }
        }
    }
    return num;
}

/* makes one point of a sprite transparent */
s32 crazyCutters_PointErase(s16 group, s16 member, s32 x, s32 y) {
    HuSprite *sprite = HuSprGet(group, member);
    u8 index = crazyCutters_ClearColorGet(sprite->res->palette, sprite->res->pixelBits);
    HuSprBitmap *bmp = &sprite->res->images[sprite->imageNo];
    u8 *data = bmp->pixels;
    switch (sprite->res->pixelBits & 0xF) {
    case 4:
        return crazyCutters_PixelSet4(x, y, bmp->width, data, index);
    case 8:
        return crazyCutters_PixelSet8(x, y, bmp->width, data, index);
    }
    return 0;
}

/* sets a point of a picture with 4 bits per point; unlike the next one it never says that the point has changed */
s32 crazyCutters_PixelSet4(u32 x, s32 y, u32 width, u8 *data, u8 index) {
    data += ((width >> 1) + (width & 1)) * y;
    data += x >> 1;
    if (x & 1) {
        *data = (*data & 0xF0) | (index & 0xF);
    } else {
        *data = (*data & 0xF) | (index << 4);
    }
    return 0;
}

/* sets a point of a picture with 8 bits per point, and returns whether it has changed */
s32 crazyCutters_PixelSet8(u32 x, s32 y, u32 width, u8 *data, u8 index) {
    u8 old;

    data += width * y;
    data += x;
    old = *data;
    *data = index;
    return *data != old;
}

/* looks for a transparent color */
u16 crazyCutters_ClearColorGet(CutterColor *palette, u16 format) {
    u16 num = 256;
    u16 i;

    if ((format & 0xF) == 4) {
        num = 16;
    }
    for (i = 0; i < num; i++) {
        if (!(palette[i].low & 1)) {
            return i;
        }
    }
    // i is num here, so this is far behind the palette. The original surely meant palette[num - 1].
    palette[(num - 1) * i].low &= ~1;
    return num - 1;
}

/* counts the points of a sprite that are not transparent where mask is set */
s32 crazyCutters_MaskCount(s16 group, s16 member, s32 x, s32 y, s32 width, s32 height, s8 *mask) {
    u8 *data;
    HuSprite *sprite = HuSprGet(group, member);
    s32 w = width;
    s32 h = height;
    s32 (*func)(u32, s32, u32, u8 *, u8) = NULL;
    u8 index = crazyCutters_ClearColorGet(sprite->res->palette, sprite->res->pixelBits);
    HuSprBitmap *bmp = &sprite->res->images[sprite->imageNo];
    s32 num;
    s32 i;
    s32 j;

    data = bmp->pixels;
    switch (sprite->res->pixelBits & 0xF) {
    case 4:
        func = crazyCutters_PixelCheck4;
        break;
    case 8:
        func = crazyCutters_PixelCheck8;
        break;
    }
    num = 0;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            if (j + x >= 0 && j + x < bmp->width && i + y >= 0 && i + y < bmp->height && *(mask + w * i + j) != 0) {
                num += func(j + x, i + y, bmp->width, data, index) != 0;
            }
        }
    }
    return num;
}

/* returns whether a point is not transparent (4 bits per point) */
s32 crazyCutters_PixelCheck4(u32 x, s32 y, u32 width, u8 *data, u8 index) {
    u8 value;

    data += ((width >> 1) + (width & 1)) * y;
    data += x >> 1;
    if (x & 1) {
        value = (*data & 0xF0) | (index & 0xF);
    } else {
        value = (*data & 0xF) | (index << 4);
    }
    return index != value;
}

/* returns whether a point is not transparent (8 bits per point) */
s32 crazyCutters_PixelCheck8(u32 x, s32 y, u32 width, u8 *data, u8 index) {
    data += width * y;
    data += x;
    return index != *data;
}
