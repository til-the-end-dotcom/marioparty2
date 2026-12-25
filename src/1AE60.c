/*
 * Sprites with one simple call per property (esp functions). They are built on the sprite groups of
 * 80230.c.
 *
 * Mario Party 3: src/esprite.c.
 */
#include "common.h"
#include "types.h"
#include "game/sprite.h"

extern u16 espMax; // number of slots
extern u16 espNum; // slots in use
extern s16 espFreeSlot; // first free slot

// Set up the sprite system and 256 free slots.
void espInit(void) {
    u16 i;

    HuSprInit();
    espData = HuMemAlloc(0x100 * sizeof(EspData));
    espMax = 0x100;
    espNum = 0;
    for (i = 0; i < 0x100; i++) {
        EspData *slot = &espData[i];

        slot->flags = 0;
        slot->next = i + 1;
        slot->targetAlpha = 0xFF;
        slot->alpha = 0xFF;
        slot->alphaSpeed = 0;
    }
    espFreeSlot = 0;
}

// Load a sprite file from the data archive and register it. Returns its file id.
s16 espFileLoad(s32 dataId) {
    void *data;
    s16 fileId;

    data = DataRead(dataId);
    fileId = SprAnimRead(data);
    HuMemMemoryFreePerm(data);
    return fileId;
}

// Multiply every color in a sprite file's palette by r, g, b.
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b) {
    HuSprRes *spr = HuSprResTbl[id];
    u16 *pal = spr->palette;
    s32 i;
    u16 cr;
    u16 cg;
    u16 cb;
    u16 ca;

    for (i = 0; i < spr->palColorNum; i++, pal++) {
        cr = *pal >> 11;
        cg = (*pal >> 6) & 0x1F;
        cb = (*pal >> 1) & 0x1F;
        ca = *pal & 1;
        cr = cr * r;
        cg = cg * g;
        cb = cb * b;
        ca |= (cr << 11) | (cg << 6) | (cb << 1);
        *pal = ca;
    }
}

// Shut down the sprite system and free the slots.
void espClose(void) {
    HuSprClose();
    HuMemFree(espData);
    espData = NULL;
}

// Moves every shown sprite to its position and runs the fades. Mario Party 3: espUpdate
void espMain(void) {
    EspData *sprite;
    s16 gid;
    s32 i;

    if (espData == NULL) {
        return;
    }
    for (i = 0; i < espMax; i++) {
        if (espData[i].flags & 1) {
            sprite = &espData[i];
            gid = sprite->sprGrp;
            SprPosSet(gid, 0, sprite->x, sprite->y);
            if (sprite->flags & 2) {
                HuSprAlphaSet(gid, 0, sprite->alpha);
                sprite->alpha += sprite->alphaSpeed;
                if (sprite->alphaSpeed > 0) {
                    if (sprite->alpha > sprite->targetAlpha) {
                        sprite->alpha = sprite->targetAlpha;
                    }
                } else {
                    if (sprite->alpha < sprite->targetAlpha) {
                        sprite->alpha = sprite->targetAlpha;
                    }
                }
                if (sprite->alpha == sprite->targetAlpha) {
                    sprite->flags &= ~2;
                }
            }
        }
    }
}

// Show a sprite (clears the hidden attribute).
void espDispOn(u16 spriteId) {
    SprAttrReset(espData[spriteId].sprGrp, 0, HUSPR_ATTR_DISPOFF);
}

// Hide a sprite.
void espDispOff(u16 spriteId) {
    SprAttrSet(espData[spriteId].sprGrp, 0, HUSPR_ATTR_DISPOFF);
}

// Set the position of a sprite's center. Takes effect at the next update.
void espPosSet(u16 spriteId, s16 x, s16 y) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->x = x;
    sprite->y = y;
}

// Set opacity at once (0x100 is solid). A running fade ends at the next update.
void espTPLvlSet(u16 spriteId, s16 alpha) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->alpha = alpha;
    sprite->targetAlpha = alpha;
    HuSprAlphaSet(sprite->sprGrp, 0, alpha);
}

// Set flags of a sprite.
void espAttrSet(u16 spriteId, u16 attr) {
    EspData *temp = &espData[spriteId];

    SprAttrSet(temp->sprGrp, 0, attr);
}

// Clear flags of a sprite.
void espAttrReset(u16 spriteId, u16 attr) {
    EspData *temp = &espData[spriteId];

    SprAttrReset(temp->sprGrp, 0, attr);
}

// Set the priority of a sprite, which decides the drawing order.
void espPriSet(u16 spriteId, u16 prio) {
    EspData *temp = &espData[spriteId];

    SprPrioSet(temp->sprGrp, 0, prio);
}

// Set animation playback speed (1.0 is normal).
void espSpeedSet(u16 spriteId, f32 speed) {
    EspData *sprite;

    sprite = espData + spriteId;
    HuSprAnmSpeedSet(sprite->sprGrp, 0, speed);
}

// Choose which image of the sprite file to draw.
void espImageSet(u16 spriteId, s16 image) {
    EspData *sprite;

    sprite = espData + spriteId;
    SprBankSet(sprite->sprGrp, 0, image);
}

// Jump to a frame of one of the animations.
void espAnimFrameSet(u16 spriteId, u16 anim, s32 frame) {
    EspData *sprite;

    sprite = espData + spriteId;
    HuSprAnmSet(sprite->sprGrp, 0, anim, (u16)frame);
}

// Set the playback mode of the animation (see HuSprAnmModeSet).
void espAnimTypeSet(u16 spriteId, u16 animType) {
    EspData *temp = &espData[spriteId];

    HuSprAnmModeSet(temp->sprGrp, 0, animType);
}

// Read the sprite's animation state flags.
u8 espAttrGet(u16 spriteId) {
    EspData *sprite;

    sprite = espData + spriteId;
    return HuSprAnmFlagsGet(sprite->sprGrp, 0);
}

// Scale sprite.
void espScaleSet(u16 spriteId, f32 x, f32 y) {
    EspData *sprite;

    sprite = espData + spriteId;
    SprScaleSet(sprite->sprGrp, 0, x, y);
}

// Set the sprite color.
void espColorSet(u16 spriteId, s32 r, s32 g, s32 b) {
    EspData *sprite;

    sprite = espData + spriteId;
    HuSprColorSet(sprite->sprGrp, 0, r, g, b);
}

// Rotate the sprite, in degrees.
void espZRotSet(u16 spriteId, f32 rot) {
    EspData *sprite;

    sprite = espData + spriteId;
    SprRotSet(sprite->sprGrp, 0, rot);
}

// Start a fade toward target. A start of 0 or less keeps the current opacity.
void espTPLvlFadeSet(u16 spriteId, s16 target, s16 start, s16 step) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->flags |= 2;
    sprite->targetAlpha = target;
    if (start > 0) {
        sprite->alpha = start;
    }
    sprite->alphaSpeed = step;
}

// Stop a fade. An alpha above 0 is applied at once.
void espTPLvlFadeStop(u16 spriteId, s16 alpha) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->flags &= ~2;
    if (alpha > 0) {
        sprite->alpha = alpha;
        sprite->targetAlpha = alpha;
        HuSprAlphaSet(sprite->sprGrp, 0, alpha);
    }
}

// Take a free slot and make its sprite from a loaded file. Returns -1 if full.
s16 InitEspriteSlot(s16 fileId, s16 anim, u16 animType) {
    EspData *sprite;
    s16 slot;
    s16 group;

    if (espNum == espMax) {
        return -1;
    }
    espNum++;
    slot = espFreeSlot;
    sprite = &espData[slot];
    espFreeSlot = sprite->next;
    sprite->sprGrp = group = SprCreate(1, 0);
    sprite->flags |= 1;
    sprite->fileNo = fileId;
    sprite->scaleX = sprite->scaleY = 1.0f;
    HuSprAlphaSet(group, 0, 0x100);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    HuSprAnmModeSet(group, 0, animType);
    SprAnimSet(group, 0, fileId, anim);
    SprPrioSet(group, 0, 10);
    if (animType == 0) {
        SprBankSet(group, 0, 0);
    }
    return slot;
}

// Remove a sprite.
void espKill(u16 spriteId) {
    EspData *sprite;

    sprite = espData + spriteId;
    if ((sprite->flags & 1) != 0) {
        SprKill(sprite->sprGrp);
        sprite->flags = 0;
        sprite->next = espFreeSlot;
        espFreeSlot = spriteId;
        espNum--;
    }
}
