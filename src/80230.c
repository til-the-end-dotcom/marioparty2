/*
 * Sprite manager: groups of sprites that move together (HuSprGrp), animation files, images, palettes
 * and palette animations.
 *
 * Mario Party 3: src/sprman.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "libfuncs.h"
#include "game/sprite.h"

#define HUSPR_READ16(p) (((p)[0] << 8) + (p)[1])

#define HUSPR_READ32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])
#define offsetof(st,m) ((u32) & (((st *)0)->m))
#define SPRITE_STACK_MAX 256
#define SPRITE_LAYER_MAX 256 // the upper byte of the priority
#define PAL_TRACK_MAX 16

#define TMEM_SIZE 0x1000 // of the RDP; half of it if there is a palette

#define DEG_TO_RAD(deg) ((deg) * (3.141592654 / 180.0))

// What the members of a sprite group take over from their parent (HuSprGrp.type).
enum {
    GRP_PLAIN, // nothing: there are no parents
    GRP_ROT, // the angle
    GRP_POS, // the position
    GRP_POS_ROT,
    GRP_TURN, // the position, which goes round with the parent's angle
    GRP_TURN_ROT
};

typedef struct {
    u8 image[2];
    u8 duration[2];
    u8 ofsX;
    u8 ofsY;
    u8 flip;
} HuSprFileFrame;

typedef struct {
    u8 images[4];
    u8 animations[4];
    u8 pixels[4];
    u8 palette[4];
    u8 imageCount[2];
    u8 animationCount[2];
    u8 width[2];
    u8 height[2];
    u8 pixelBits[2];
    u8 paletteCount;
} HuSprFileHeader;

typedef struct {
    u8 pixels[4];
    u8 width[2];
    u8 height[2];
    u8 centerX[2];
    u8 centerY[2];
} HuSprFileImage;

typedef struct SprPalKey {
    /* 0x00 */ u16 index;
    /* 0x02 */ u16 color;
} SprPalKey;

typedef struct SprPalCel {
    /* 0x00 */ s16 time;
    /* 0x04 */ SprPalKey *keys;
} SprPalCel;

typedef struct SprPalTrack {
    /* 0x00 */ u16 keyNum;
    /* 0x02 */ u16 celNum;
    /* 0x04 */ SprPalCel **cels;
} SprPalTrack;

typedef struct SprPalDesc {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 grpNum;
    /* 0x04 */ SprPalTrack **grps;
    /* 0x08 */ u16 palNum;
    /* 0x0C */ u16 *pal;
} SprPalDesc;

typedef struct SprPalWork {
    /* 0x00 */ SprPalDesc *desc;
    /* 0x04 */ u16 cel[PAL_TRACK_MAX];
    /* 0x24 */ f32 time[PAL_TRACK_MAX];
    /* 0x64 */ f32 speed;
    /* 0x68 */ u16 bufNo;
    /* 0x6C */ u16 *cur;
    /* 0x70 */ u16 *buf[3];
} SprPalWork;

// The sprites of one priority layer, as the ends of their part of the draw list.
typedef struct SprLayer {
    /* 0x00 */ HuSprite *last;
    /* 0x04 */ HuSprite *first;
} SprLayer; // size: 0x8

extern void *HuSprWorkBuf[3];
extern s32 HuSprGfxBufSize;
extern u16 HuSprResNum;
extern SprPalDesc *HuSprPalAnmTbl[];
extern u16 HuSprPalAnimNum;
extern Gfx *HuSprDispListStart;
extern Vp HuSprViewport;
extern Mtx HuSprProjMtx;
extern f32 HuSprPos3DDepth;
extern HuSprGrp *HuSprGrpLast;
extern HuSprGrp *HuSprGrpFirst;
extern u16 HuSprGrpNum;
extern u16 HuSprDrawNum;
extern s16 HuSprHookModelId;

void SprFree(HuSprite *sprite);
void SprAnimInit(void);
void InitAnimState(HuSprAnm *anm);
void HuSprAnmInit(HuSprAnm *anm, s16 resNo, u16 animNo, u16 mode);
s16 HuSprAnmRefresh(HuSprAnm *anm);
void AnimateSprite(HuSprAnm *anm);
void SprClose(void);
void SprAnimKillAll(void);
void HuSprPalAnmKillAll(void);
void HuSprPalAnmInit(void);
u16 HuSprRead16(u8 **src);
u32 HuSprRead32(u8 **src);
void HuSprPalAnmKill(s16 animNo);
void HuSprPalAnmUpdate(SprPalDesc **anmPtr);

void RestoreAnimState(HuSprite *sprite);
void SprBegin(void);
HuSprite *GetFirstSprite(void);

void SprLayerHook(Gfx **gfx, Mtx *mtx, HuCamera *cam);
void InitData(HuSprGrp *group, u16 count);
void SprFinish(HuSprite *sprite);
void HuSprDrawPrepare(HuSprite *sprite);

// Sets up the sprite system: clears all groups and resource tables, builds the 2D projection and registers the two draw callbacks.
void HuSprInit(void) {
    s16 i;

    HuSprGrpNum = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        HuSprGrpData[i] = NULL;
    }
    HuSprGrpFirst = NULL;
    HuSprGrpLast = NULL;
    HuSprDrawNum = 0;
    HuSprWorkBuf[0] =
        HuSprWorkBuf[1] =
            HuSprWorkBuf[2] =
                HuSprVtxBufPtr = NULL;
    HuSprGfxBufSize = 0;
    guOrtho(&HuSprProjMtx, -160.0f, 160.0f, -120.0f, 120.0f, 0.0f, 8000.0f, 2.0f);
    HuSprHookModelId = Hu3DHookFuncCreate(0, SprExec, HU3D_LAYER_BACK);
    Hu3DModelCameraSet(HuSprHookModelId, 1);
    HuSprReplayHookModelId = Hu3DHookFuncCreate(0, (void (*)(Gfx **, s32, s32))SprLayerHook, HU3D_LAYER_SCREEN);
    SprAnimInit();
    HuSprPalAnmInit();
}

// Allocates a group with room for memberNum members (type is the hierarchy type) and puts it at the head of the group list. Mario Party 3: HuSprGrpAlloc
HuSprGrp *SprAlloc(s16 memberNum, u16 type) {
    HuSprGrp *group;

    // Allocation assumes 'members' is the last member of HuSprGrp.
    group = HuMemAlloc(offsetof(HuSprGrp, members) + memberNum * sizeof(*group->members));
    if (group == NULL) {
        return NULL;
    }
    group->type = type;
    group->memberNum = memberNum;
    if (HuSprGrpLast == NULL) {
        HuSprGrpLast = group;
    }
    group->next = HuSprGrpFirst;
    if (group->next != NULL) {
        group->next->prev = group;
    }
    group->prev = NULL;
    HuSprGrpFirst = group;
    HuSprGrpNum++;
    return group;
}

// Frees one member sprite and the buffers it owns. Mario Party 3: HuSprMemberFree
void SprFree(HuSprite *sprite) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (sprite->dlBuf[i] != NULL) {
            HuMemDelayedFree(sprite->dlBuf[i]);
        }
        if (sprite->vtxBuf[i] != NULL) {
            HuMemDelayedFree(sprite->vtxBuf[i]);
        }
        if (sprite->palBuf[i] != NULL) {
            HuMemDelayedFree(sprite->palBuf[i]);
        }
    }
    HuMemDelayedFree(sprite);
}

// Frees a group and all of its members. Mario Party 3: HuSprGrpKill
void SprKill(s16 groupNo) {
    HuSprGrp *group = HuSprGrpData[groupNo];
    HuSprGrp *next = group->next;
    HuSprGrp *prev = group->prev;

    if (group->members[0] != NULL) {
        s16 i;
        HuSprite **mp = group->members;

        for (i = 0; i < group->memberNum; i++) {
            SprFree(*mp++);
        }
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (prev != NULL) {
        prev->next = next;
    }
    if (HuSprGrpLast == group) {
        HuSprGrpLast = prev;
        if (prev != NULL) {
            prev->next = NULL;
        }
    }
    if (HuSprGrpFirst == group) {
        HuSprGrpFirst = next;
        if (next != NULL) {
            next->prev = NULL;
        }
    }
    HuMemFree(group);
    HuSprGrpData[groupNo] = NULL;
    HuSprGrpNum--;
}

// Frees every sprite group. Mario Party 3: HuSprGrpKillAll
void SprClose(void) {
    s16 i;

    HuSprGrpNum = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] != NULL) {
            SprKill(i);
        }
    }
    HuSprGrpFirst = NULL;
    HuSprGrpLast = NULL;
    HuSprDrawNum = 0;
}

// Creates a group of memberNum sprites in the first free slot. type is the hierarchy type, see SprBegin. Returns the group id, or -1. Mario Party 3: HuSprGrpCreate
s16 SprCreate(u16 memberNum, u16 type) {
    HuSprGrp *group;
    HuSprite **memberPtr;
    HuSprite *sprite;
    s16 groupNo;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    groupNo = i;
    group = SprAlloc(memberNum, type);
    if (group == NULL) {
        return -1;
    }
    HuSprGrpData[groupNo] = group;
    group->memberNum = 0;
    memberPtr = group->members;
    for (i = 0; i < memberNum; i++) {
        *(memberPtr++) = sprite = HuMemAlloc(sizeof(HuSprite));
        if (sprite == NULL) {
            SprKill(groupNo);
            return -1;
        }
        group->memberNum++;
    }
    InitData(group, memberNum);
    return groupNo;
}

// Removes `count` members starting at `member` and shrinks the group. An emptied group is killed.
s32 HuSprGrpMemberKill(s16 group, s16 member, u16 count) {
    HuSprGrp *groupPtr = HuSprGrpData[group];
    HuSprite **mp = &groupPtr->members[member];
    HuSprite *sprite;
    s16 i;

    for (i = 0; i < count; i++) {
        SprFree(*mp++);
    }
    groupPtr->memberNum -= count;
    if (groupPtr->memberNum == 0) {
        groupPtr->members[0] = NULL;
        SprKill(group);
        return 0;
    }
    HuMemMemoryReallocPerm(groupPtr, offsetof(HuSprGrp, members) + groupPtr->memberNum * sizeof(*groupPtr->members));
    mp = &groupPtr->members[member];
    for (i = 0; i < groupPtr->memberNum - member; i++) {
        *mp = mp[count];
        mp++;
    }
    for (i = 0; i < groupPtr->memberNum; i++) {
        sprite = groupPtr->members[i];
        sprite->memberNo = i;
        sprite->memberNum = groupPtr->memberNum;
    }
    return 0;
}

// Inserts `count` new sprites after `member` (-1 puts them at the front). The group keeps its id. The first new sprite gets member 0 as its parent.
s32 HuSprGrpMemberAdd(s16 group, s16 member, u16 count) {
    HuSprGrp *oldGroup = HuSprGrpData[group];
    HuSprGrp *newGroup;
    HuSprite **mp;
    HuSprite *sprite;
    s16 newSlot;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    newSlot = i;
    newGroup = SprAlloc(count + oldGroup->memberNum, oldGroup->type);
    if (newGroup == NULL) {
        return -1;
    }
    HuSprGrpData[newSlot] = newGroup;
    newGroup->memberNum = 0;
    mp = newGroup->members;
    for (i = 0; i < count; i++) {
        *(mp++) = sprite = HuMemAlloc(sizeof(HuSprite));
        if (sprite == NULL) {
            SprKill(newSlot);
            return -1;
        }
        newGroup->memberNum++;
    }
    InitData(newGroup, count);
    newGroup->members[0]->parent = 0;
    if (member >= 0) {
        mp = newGroup->members + count - 1;
        for (i = 0; i < count; i++) {
            mp[member + 1] = *mp;
            mp--;
        }
        mp = newGroup->members;
        for (i = 0; i < member + 1; i++) {
            *(mp++) = oldGroup->members[i];
        }
    }
    mp = &newGroup->members[member] + count + 1;
    for (i = 0; i < oldGroup->memberNum - (member + 1); i++) {
        *(mp++) = (oldGroup->members + member)[i + 1];
    }
    newGroup->memberNum = count + oldGroup->memberNum;
    for (i = 0; i < newGroup->memberNum; i++) {
        HuSprite *member_sprite = newGroup->members[i];

        member_sprite->memberNo = i;
        member_sprite->memberNum = newGroup->memberNum;
    }
    oldGroup->members[0] = NULL;
    SprKill(group);
    HuSprGrpData[group] = newGroup;
    HuSprGrpData[newSlot] = NULL;
    return 0;
}

// Resets animation playback state: no image resource, normal speed. Mario Party 3: HuSprAnmReset
void InitAnimState(HuSprAnm *anm) {
    anm->res = NULL;
    anm->flags = 0;
    anm->mode = 0;
    anm->animNo = 0;
    anm->frame = 0;
    anm->time = 0.0f;
    anm->speed = 1.0f;
    anm->imageNo = 0;
    anm->flip = 0;
    anm->ofsY = 0;
    anm->ofsX = 0;
}

// Copies a sprite's saved animation fields into its HuSprAnm before the animation code runs. Mario Party 3: HuSprAnmLoad
void RestoreAnimState(HuSprite *sprite) {
    sprite->anm.res = sprite->res;
    sprite->anm.flags = sprite->animFlags;
    sprite->anm.mode = sprite->animMode;
    sprite->anm.frame = sprite->animFrame;
    sprite->anm.animNo = sprite->animNo;
    sprite->anm.time = sprite->animTime;
    sprite->anm.speed = sprite->animSpeed;
    sprite->anm.flip = sprite->frameFlip;
    sprite->anm.imageNo = sprite->imageNo;
    sprite->anm.ofsY = 0;
    sprite->anm.ofsX = 0;
}

// Gives `count` new members their default values. Mario Party 3: HuSprMemberInit
void InitData(HuSprGrp *group, u16 count) {
    HuSprite *sprite;
    s16 i;
    s16 j;

    for (i = 0; i < count; i++) {
        sprite = group->members[i];
        sprite->x = 0;
        sprite->y = 0;
        sprite->scaleX = sprite->scaleY = 1.0f;
        sprite->prio = 0x8000;
        sprite->rot = 0;
        sprite->drawAttr = 0;
        sprite->color[0] = sprite->color[1] = sprite->color[2] = 0;
        sprite->alpha = 0x100;
        if (i != 0) {
            sprite->parent = 0;
        } else {
            sprite->parent = -1;
        }
        sprite->texScaleX.f = sprite->texScaleY.f = 1.0f;
        sprite->maskS = sprite->maskT = 0;
        sprite->rectX0 = sprite->rectY0 = sprite->rectX1 = sprite->rectY1 = 0;
        sprite->depth = 0;
        sprite->firstChild = sprite->nextSibling = -1;
        sprite->posX = 0.0f;
        sprite->posY = 0.0f;
        sprite->baseScaleX = sprite->baseScaleY = 1.0f;
        sprite->baseRot = 0.0f;
        sprite->attr = 0;
        sprite->depthScaleX = sprite->depthScaleY = 1.0f;
        InitAnimState(&sprite->anm);
        sprite->res = sprite->anm.res;
        sprite->animFlags = sprite->anm.flags;
        sprite->animMode = (u16)sprite->anm.mode;
        sprite->animNo = (u16)sprite->anm.animNo;
        sprite->animTime = sprite->anm.time;
        sprite->animSpeed = sprite->anm.speed;
        sprite->imageNo = (u16)sprite->anm.imageNo;
        sprite->frameFlip = sprite->anm.flip;
        sprite->frameOfsX = sprite->anm.ofsX;
        sprite->frameOfsY = sprite->anm.ofsY;
        sprite->palAnm = NULL;
        sprite->palSpeed.f = 1.0f;
        for (j = 0; j < PAL_TRACK_MAX; j++) {
            sprite->palCel[j] = 0xFFFF;
            sprite->palTime[j] = 0;
        }
        sprite->palBufNo = 0;
        sprite->palCur = 0;
        sprite->palBuf[0] = sprite->palBuf[1] = sprite->palBuf[2] = NULL;
        sprite->memberNo = i;
        sprite->memberNum = count;
        sprite->drawNext = sprite->drawPrev = NULL;
        sprite->dlBuf[0] = sprite->dlBuf[1] = sprite->dlBuf[2] = NULL;
        sprite->vtxBuf[0] = sprite->vtxBuf[1] = sprite->vtxBuf[2] = NULL;
        HuMtxIdent(&sprite->mtx[0]);
        HuMtxIdent(&sprite->mtx[1]);
        HuMtxIdent(&sprite->mtx[2]);
        sprite->dlNo = 0;
        sprite->dlCur = NULL;
    }
}

// Puts a sprite between two others in the draw list.
void LinkSprite(HuSprite *sprite, HuSprite *next, HuSprite *prev) {
    if (next != NULL) {
        next->drawPrev = sprite;
    }
    if (prev != NULL) {
        prev->drawNext = sprite;
    }
    sprite->drawNext = next;
    sprite->drawPrev = prev;
}

// Links all visible sprites into one list, highest priority first, so they are drawn back to front. Returns the first one. Mario Party 3: HuSprDrawListBuild
HuSprite *GetFirstSprite(void) {
    SprLayer layers[SPRITE_LAYER_MAX];
    HuSprGrp *group;
    HuSprite *sprite;
    HuSprite *other;
    s16 layer;
    s16 min;
    s16 max;
    s16 i;
    s16 j;

    min = -1;
    max = 0;
    other = NULL;
    HuSprDrawNum = 0;
    group = HuSprGrpLast;
    for (layer = 0; layer < SPRITE_LAYER_MAX; layer++) {
        layers[layer].last = layers[layer].first = NULL;
    }
    while (group != NULL) {
        for (i = 0; i < group->memberNum; i++) {
            sprite = group->members[i];
            if (sprite->drawAttr & HUSPR_ATTR_DISPOFF) {
                continue;
            }
            layer = (u8)(sprite->prio >> 8);
            if (min < 0) {
                min = max = layer;
                layers[(u16)max].last = layers[(u16)max].first = sprite;
            } else {
                if (layer <= max) {
                    for (j = layer; j < max + 1; j++) {
                        other = layers[j].first;
                        if (other != NULL && sprite->prio <= other->prio) {
                            if (layers[j].last != NULL && sprite->prio <= layers[j].last->prio) {
                                other = layers[j].last;
                            }
                            break;
                        }
                    }
                    if (j == max + 1) {
                        other = layers[max].first;
                    }
                } else {
                    other = layers[max].first;
                }
                while (other != NULL && other->prio >= sprite->prio) {
                    other = other->drawNext;
                }
                if (other != NULL) {
                    LinkSprite(sprite, other, other->drawPrev);
                } else {
                    LinkSprite(sprite, NULL, layers[min].last);
                }
                if (layers[layer].last == NULL || sprite->prio <= layers[layer].last->prio) {
                    layers[layer].last = sprite;
                }
                if (layers[layer].first == NULL || sprite->prio > layers[layer].first->prio) {
                    layers[layer].first = sprite;
                }
                if (layer < min) {
                    min = layer;
                }
                if (layer > max) {
                    max = layer;
                }
            }
            HuSprDrawNum++;
        }
        group = group->prev;
    }
    return layers[max].first;
}

// Turns each member's parent index into first-child and next-sibling links. Returns the index of the root.
s16 HuSprGrpTreeBuild(HuSprGrp *group) {
    HuSprite *sprite;
    s16 result = 0;
    s16 i;
    s16 j;

    for (j = 0; j < group->memberNum; j++) {
        sprite = group->members[j];
        sprite->firstChild = -1;
        sprite->nextSibling = -1;
    }
    for (i = 0; i < group->memberNum; i++) {
        sprite = group->members[i];

        if (sprite->parent >= 0) {
            HuSprite *parent = group->members[sprite->parent];

            if (parent->firstChild < 0) {
                parent->firstChild = i;
            } else {
                for (j = 0; j < i; j++) {
                    HuSprite *other = group->members[j];

                    if (j != i && sprite->parent == other->parent && other->nextSibling < 0) {
                        other->nextSibling = i;
                        break;
                    }
                }
            }
        } else {
            result = i;
        }
    }
    return result;
}

// Multiplies two 3x2 2D matrices: out = a * b. Mario Party 3: HuSprMtxMul
void CalcGroupCenter(f32 a0[][2], f32 a1[][2], f32 a2[][2]) {
    s16 i;

    for (i = 0; i < 3; i++) {
        a2[i][0] = a0[i][0] * a1[0][0] + a0[i][1] * a1[1][0];
        a2[i][1] = a0[i][0] * a1[0][1] + a0[i][1] * a1[1][1];
    }
    a2[2][0] += a1[2][0];
    a2[2][1] += a1[2][1];
}

// Updates every sprite and works out where it is drawn. The group type, GRP_*, says how members follow their parent. Mario Party 3: HuSprUpdateAll
void SprBegin(void) {
    f32 mtx[SPRITE_STACK_MAX][3][2];
    f32 a[3][2];
    f32 b[3][2];
    s16 stack[SPRITE_STACK_MAX];
    HuSprGrp *grp;
    HuSprite *sprite;
    HuSprite *parent;
    u16 depth;
    s16 cur;
    s16 i;
    f32 angle;

    depth = 0;
    for (grp = HuSprGrpLast; grp != NULL; grp = grp->prev) {
        switch ((u16)grp->type) {
            case GRP_PLAIN:
                for (cur = 0; cur < grp->memberNum; cur++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    sprite->x = sprite->frameOfsX + sprite->posX;
                    sprite->y = sprite->frameOfsY + sprite->posY;
                    sprite->rot = sprite->baseRot;
                    HuSprDrawPrepare(sprite);
                }
                break;
            case GRP_ROT:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = sprite->baseRot;
                    } else {
                        parent = grp->members[sprite->parent];
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = parent->rot + sprite->baseRot;
                    }
                    HuSprDrawPrepare(sprite);
                    // Next in the tree: the first child, else the next sibling, else back up.
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_POS:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                    } else {
                        parent = grp->members[sprite->parent];
                        sprite->x = (sprite->frameOfsX + sprite->posX) * sprite->scaleX + parent->x;
                        sprite->y = (sprite->frameOfsY + sprite->posY) * sprite->scaleY + parent->y;
                    }
                    sprite->rot = sprite->baseRot;
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_POS_ROT:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = sprite->baseRot;
                    } else {
                        parent = grp->members[sprite->parent];
                        sprite->x = (sprite->frameOfsX + sprite->posX) * sprite->scaleX + parent->x;
                        sprite->y = (sprite->frameOfsY + sprite->posY) * sprite->scaleY + parent->y;
                        sprite->rot = parent->rot + sprite->baseRot;
                    }
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_TURN:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        a[0][0] = a[1][1] = 1.0f;
                        a[0][1] = a[1][0] = 0.0f;
                        a[2][0] = sprite->frameOfsX + sprite->posX;
                        a[2][1] = sprite->frameOfsY + sprite->posY;
                        sprite->x = sprite->posX;
                        sprite->y = sprite->posY;
                    } else {
                        b[0][0] = b[1][1] = 1.0f;
                        b[0][1] = b[1][0] = 0.0f;
                        b[2][0] = (sprite->frameOfsX + sprite->posX) * sprite->scaleX;
                        b[2][1] = (sprite->frameOfsY + sprite->posY) * sprite->scaleY;
                        // The position in the matrix of the parent.
                        CalcGroupCenter(b, mtx[sprite->parent], a);
                        sprite->x = (s16)a[2][0];
                        sprite->y = (s16)a[2][1];
                    }
                    sprite->rot = sprite->baseRot;
                    // The matrix that the children use.
                    angle = DEG_TO_RAD(-sprite->baseRot);
                    b[0][0] = b[1][1] = cosf(angle);
                    b[0][1] = sinf(angle);
                    b[1][0] = -b[0][1];
                    b[2][0] = b[2][1] = 0.0f;
                    CalcGroupCenter(b, a, mtx[sprite->memberNo]);
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_TURN_ROT:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        a[0][0] = a[1][1] = 1.0f;
                        a[0][1] = a[1][0] = 0.0f;
                        a[2][0] = sprite->frameOfsX + sprite->posX;
                        a[2][1] = sprite->frameOfsY + sprite->posY;
                        sprite->x = sprite->posX;
                        sprite->y = sprite->posY;
                        sprite->rot = sprite->baseRot;
                    } else {
                        parent = grp->members[sprite->parent];
                        b[0][0] = b[1][1] = 1.0f;
                        b[0][1] = b[1][0] = 0.0f;
                        b[2][0] = (sprite->frameOfsX + sprite->posX) * sprite->scaleX;
                        b[2][1] = (sprite->frameOfsY + sprite->posY) * sprite->scaleY;
                        CalcGroupCenter(b, mtx[sprite->parent], a);
                        sprite->x = (s16)a[2][0];
                        sprite->y = (s16)a[2][1];
                        sprite->rot = parent->rot + sprite->baseRot;
                    }
                    angle = DEG_TO_RAD(-sprite->baseRot);
                    b[0][0] = b[1][1] = cosf(angle);
                    b[0][1] = sinf(angle);
                    b[1][0] = -b[0][1];
                    b[2][0] = b[2][1] = 0.0f;
                    CalcGroupCenter(b, a, mtx[sprite->memberNo]);
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
        }
    }
}

// Replaces this frame buffer's sprite work memory with a block of the size counted during the update.
void HuSprWorkAlloc(void) {
    if (HuSprWorkBuf[Hu3DBufNo] != NULL) {
        HuMemFree(HuSprWorkBuf[Hu3DBufNo]);
    }
    if (HuSprGfxBufSize != 0) {
        HuSprWorkBuf[Hu3DBufNo] = HuMemAlloc(HuSprGfxBufSize);
    } else {
        HuSprWorkBuf[Hu3DBufNo] = NULL;
    }
    HuSprVtxBufPtr = HuSprWorkBuf[Hu3DBufNo];
}

// Draw callback for all sprites. Sprites without attribute BACK are also chained into a display list that SprLayerHook draws again in a later pass. Mario Party 3: HuSprDraw
void SprExec(Gfx **gfx, s32 mtx, s32 cam) {
    HuSprite *sprite;
    HuSprite *next;
    s8 flag;
    Gfx *dlA;
    Gfx *dlB;

    flag = 0;
    dlA = NULL;
    dlB = NULL;
    HuSprGfxBufSize = 0;
    SprBegin();
    sprite = GetFirstSprite();
    HuSprWorkAlloc();
    HuSprDispListBuf = HuMemAlloc(0x4000);
    gSPViewport((*gfx)++, &HuSprViewport);
    gSPPerspNormalize((*gfx)++, 0x8000);
    gSPMatrix((*gfx)++, osVirtualToPhysical(&HuSprProjMtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPPipeSync((*gfx)++);
    gDPSetTexturePersp((*gfx)++, G_TP_NONE);
    gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
    gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
    gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
    HuSprDispListStart = NULL;
    while (sprite != NULL) {
        if (sprite->drawAttr & HUSPR_ATTR_BACK) {
            if (flag) {
                if (dlA != NULL) {
                    gSPBranchList(dlA, *gfx + 1);
                }
                dlB = (*gfx)++;
            }
            flag = 0;
        } else {
            if (!flag) {
                if (dlB != NULL) {
                    gSPBranchList(dlB, *gfx + 1);
                }
                dlA = (*gfx)++;
                if (HuSprDispListStart == NULL) {
                    HuSprDispListStart = *gfx;
                }
            }
            flag = 1;
        }
        SprDisp(gfx, sprite, cam);
        next = sprite->drawNext;
        sprite->drawPrev = NULL;
        sprite->drawNext = NULL;
        sprite = next;
    }
    if (flag) {
        gSPEndDisplayList((*gfx)++);
        if (dlA != NULL) {
            gSPBranchList(dlA, *gfx);
        }
    } else if (HuSprDispListStart != NULL) {
        gSPEndDisplayList(dlB);
    }
    gDPSetTextureLUT((*gfx)++, G_TT_NONE);
    HuMemFree(HuSprDispListBuf);
    gSPMatrix((*gfx)++, (Mtx *)mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix((*gfx)++, (Mtx *)mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, ((HuCamera *)cam)->screenLeft, ((HuCamera *)cam)->screenTop,
                  ((HuCamera *)cam)->screenRight, ((HuCamera *)cam)->screenBottom);
}

// Second draw callback: replays the display list saved by SprExec. Mario Party 3: HuSprDrawReplay
void SprLayerHook(Gfx **gfx, Mtx *mtx, HuCamera *cam) {
    if (HuSprDispListStart != NULL) {
        gSPViewport((*gfx)++, &HuSprViewport);
        gSPPerspNormalize((*gfx)++, 0x8000);
        gSPMatrix((*gfx)++, osVirtualToPhysical(&HuSprProjMtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPPipeSync((*gfx)++);
        gDPSetTexturePersp((*gfx)++, G_TP_NONE);
        gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
        gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
        gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
        gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
        gSPDisplayList((*gfx)++, HuSprDispListStart);
        gDPSetTextureLUT((*gfx)++, G_TT_NONE);
        gSPMatrix((*gfx)++, mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix((*gfx)++, mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, cam->screenLeft, cam->screenTop, cam->screenRight, cam->screenBottom);
    }
}

// Sets a sprite's position. Mario Party 3: HuSprPosSet
void SprPosSet(s16 group, s16 member, s16 x, s16 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->posX = x;
    sprite->posY = y;
}

// Sets the sprite's depth value.
void HuSprDepthSet(s16 group, s16 member, s16 depth) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->depth = depth;
}

// Transforms the vector (x, y, z, w) by a fixed-point matrix. Mario Party 3: HuSprVecXform
void TransformPoint(Mtx *m, f32 x, f32 y, f32 z, f32 w, f32 *ox, f32 *oy, f32 *oz, f32 *ow) {
    f32 mf[4][4];

    HuMtxL2F(mf, m);
    *ox = x * mf[0][0] + y * mf[1][0] + z * mf[2][0] + mf[3][0];
    *oy = x * mf[0][1] + y * mf[1][1] + z * mf[2][1] + mf[3][1];
    *oz = x * mf[0][2] + y * mf[1][2] + z * mf[2][2] + mf[3][2];
    *ow = x * mf[0][3] + y * mf[1][3] + z * mf[2][3] + mf[3][3];
}

// Places a sprite on screen over a 3D point seen by camera `cam`, and sets its depth. Mario Party 3: HuSprPos3DSet
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprGrp *grp = HuSprGrpData[group];
    HuSprite *sprite = grp->members[member];
    HuCamera *c = &gCameraList[cam];
    Mtx persp;
    Mtx lookat;
    u16 perspNorm;
    f32 x1, y1, z1, w1;
    f32 x2, y2, z2, w2;
    s32 depth;
    f32 s;

    guPerspective(&persp, &perspNorm, c->fov, 4.0f / 3.0f, c->near, c->far, 1.0f);
    guLookAt(&lookat, c->pos.x, c->pos.y, c->pos.z, c->at.x, c->at.y, c->at.z, c->up.x, c->up.y, c->up.z);
    TransformPoint(&lookat, x, y, z, 1.0f, &x1, &y1, &z1, &w1);
    TransformPoint(&persp, x1, y1, z1, w1, &x2, &y2, &z2, &w2);
    if (w2 != 0.0f) {
        depth = (c->viewports[Hu3DCamBufNo].vp.vscale[2] << 5) * z2 / w2 + (c->viewports[Hu3DCamBufNo].vp.vtrans[2] << 5);
    } else {
        depth = c->viewports[Hu3DCamBufNo].vp.vtrans[2] << 5;
    }
    if (depth < 0) {
        depth = 0;
    } else if (depth > 0x7FC0) {
        depth = 0x7FC0;
    }
    s = sindf(gCameraList[cam].fov * 0.5) * z1 / cosdf(gCameraList[cam].fov * 0.5);
    HuSprPos3DDepth = (f32)__builtin_fabs(s);
    if (HuSprPos3DDepth != 0.0) {
        sprite->posX = c->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * x1 / HuSprPos3DDepth / 1.33333337306976318 + c->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        sprite->posY = c->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -y1 / HuSprPos3DDepth + c->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
    }
    sprite->depth = depth;
}

// Same as SprPos3DSet, and also scales the sprite with distance. Mario Party 3: HuSprPosScale3DSet
void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];
    HuCamera *camera = &gCameraList[cam];

    SprPos3DSet(group, member, cam, x, y, z);
    if (HuSprPos3DDepth != 0.0) {
        sprite->depthScaleX = camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 / HuSprPos3DDepth / 1.33333337306976318;
        sprite->depthScaleY = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 / HuSprPos3DDepth;
    }
}

// Sets which image of the resource the sprite shows. Mario Party 3: HuSprImageSet
void SprBankSet(s16 group, s16 member, s32 imageNo) {
    HuSprGrpData[group]->members[member]->imageNo = imageNo;
}

// Gives a sprite a loaded resource (slot resNo) and restarts it on animation animNo. Mario Party 3: HuSprResSet
void SprAnimSet(s16 group, s16 member, s16 resNo, u16 animNo) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->res = HuSprResTbl[resNo];
    if (HuSprResTbl[resNo]->anims != NULL) {
        sprite_ptr->animMode = HUSPR_ANM_FRAMES;
    }
    sprite_ptr->animNo = animNo;
    sprite_ptr->animTime = 0.0f;
    sprite_ptr->animSpeed = 1.0f;
    sprite_ptr->animFrame = 0;
    sprite_ptr->animFlags = 0;
    sprite_ptr->imageNo = 0;
    RestoreAnimState(sprite_ptr);
}

// Sets the animation speed (time added per update).
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->animSpeed = speed;
    RestoreAnimState(sprite_ptr);
}

// Sets the playback mode, HUSPR_ANM_*.
void HuSprAnmModeSet(s16 group, s16 member, s32 mode) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->animFlags &= HUSPR_ANMFLAG_READY - 1;
    sprite_ptr->animMode = mode;
    RestoreAnimState(sprite_ptr);
}

// Selects animation animNo and starts it at the given frame.
void HuSprAnmSet(s16 group, s16 member, u16 animNo, s32 frame) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->animFlags &= HUSPR_ANMFLAG_READY - 1;
    sprite->animNo = animNo;
    sprite->animFrame = frame;
    sprite->animTime = 0;
    RestoreAnimState(sprite);
}

// Returns the loaded sprite resource in slot resNo. Mario Party 3: HuSprResGet
HuSprRes *SprAnimGet(s16 resNo) {
    return HuSprResTbl[resNo];
}

// Returns the animation flags, HUSPR_ANMFLAG_*. Ping-pong playback sets LOOP, not FRAME, on every frame change.
u8 HuSprAnmFlagsGet(s16 group, s16 member) {
    return HuSprGrpData[group]->members[member]->animFlags;
}

// Sets a sprite's scale. Mario Party 3: HuSprScaleSet
void SprScaleSet(s16 group, s16 member, f32 x, f32 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->baseScaleX = x;
    sprite->baseScaleY = y;
    sprite->depthScaleX = sprite->depthScaleY = 1.0f;
}

// Sets the draw priority. Higher values are drawn first, so lower values end up on top. Mario Party 3: HuSprPriSet
void SprPrioSet(s16 group, s16 member, u16 prio) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->prio = prio;
}

// Sets the sprite's rotation in degrees. Mario Party 3: HuSprZRotSet
void SprRotSet(s16 group, s16 member, f32 angle) {
    HuSprGrpData[group]->members[member]->baseRot = angle;
}

// Clears attribute bits. HUSPR_ATTR_DISPOFF hides the sprite. Mario Party 3: HuSprAttrReset
void SprAttrReset(s16 group, s16 member, s32 attr) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->attr &= ~attr;
    sprite->drawAttr = sprite->attr;
}

// Sets attribute bits. HUSPR_ATTR_DISPOFF hides the sprite. Mario Party 3: HuSprAttrSet
void SprAttrSet(s16 group, s16 member, s32 attr) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->attr |= attr;
    sprite->drawAttr = sprite->attr;
}

// Sets the sprite's primitive color.
void HuSprColorSet(s16 group, s16 member, u8 r, u8 g, u8 b) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->color[0] = r;
    sprite_ptr->color[1] = g;
    sprite_ptr->color[2] = b;
}

// Sets the sprite's opacity. 0x100, the default, selects the opaque drawing path.
void HuSprAlphaSet(s16 group, s16 member, u16 alpha) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->alpha = alpha;
}

// Sets color and transparency together.
void HuSprColorAlphaSet(s16 group, s16 member, u8 r, u8 g, u8 b, u16 alpha) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->color[0] = r;
    sprite_ptr->color[1] = g;
    sprite_ptr->color[2] = b;
    sprite_ptr->alpha = alpha;
}

// Sets the parent member used by grouped transforms (-1 for none).
void HuSprParentSet(s16 group, s16 member, s16 parent) {
    HuSprGrpData[group]->members[member]->parent = parent;
}

// Sets the sprite's frame offset. The next animation update overwrites it.
void HuSprOffsetSet(s16 group, s16 member, u8 x, u8 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->frameOfsX = x;
    sprite->frameOfsY = y;
}

// Returns the sprite for a group member.
HuSprite *HuSprGet(s16 group, s16 member) {
    return HuSprGrpData[group]->members[member];
}

// Sets the rectangle (x0, y0, x1, y1) the image is stretched or tiled over.
void HuSprRectSet(s16 group, s16 member, u16 x0, u16 y0, u16 x1, u16 y1) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->rectX0 = x0;
    sprite->rectY0 = y0;
    sprite->rectX1 = x1;
    sprite->rectY1 = y1;
}

// Sets the texture scale. Callers pass floats through these integer arguments.
void HuSprTexScaleSet(s16 group, s16 member, s32 scaleX, s32 scaleY) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->texScaleX.i = scaleX;
    sprite->texScaleY.i = scaleY;
}

// Sets the texture wrap masks (power of two of the repeat size).
void HuSprTexMaskSet(s16 group, s16 member, u16 maskS, u16 maskT) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->maskS = maskS;
    sprite->maskT = maskT;
}

// Empties the sprite resource table. Mario Party 3: HuSprResInit
void SprAnimInit(void) {
    s16 i;

    HuSprResNum = 0;
    for (i = 0; i < HUSPR_RES_MAX; i++) {
        HuSprResTbl[i] = NULL;
    }
}

// Frees a loaded sprite resource (not a sprite in a group). Mario Party 3: HuSprKill
void SprAnimKill(s16 resNo) {
    HuSprRes *desc = HuSprResTbl[resNo];
    s16 i;

    if (desc->anims != NULL) {
        HuSprCelAnm *cel = *desc->anims;
        if (cel != NULL) {
            for (i = 0; i < desc->animNum; i++) {
                HuMemFree(cel->frames);
                cel++;
            }
        }
        HuMemFree(*desc->anims);
        HuMemFree(desc->anims);
    }
    HuMemDelayedFree(desc->palette);
    {
        HuSprBitmap *cel = desc->images;
        for (i = 0; i < desc->imageNum; i++) {
            HuMemDelayedFree(cel->pixels);
            cel++;
        }
    }
    HuMemFree(desc->images);
    HuMemFree(desc);
    HuSprResTbl[resNo] = NULL;
    HuSprResNum--;
}

// Frees every sprite resource. Mario Party 3: HuSprResKillAll
void SprAnimKillAll(void) {
    s16 i;

    for (i = 0; i < HUSPR_RES_MAX; i++) {
        if (HuSprResTbl[i] != NULL) {
            SprAnimKill(i);
        }
    }
}

// Loads a sprite resource from file data (images, palette, animations). Returns its slot, or -1. Mario Party 3: HuSprResRead
s16 SprAnimRead(void *data) {
    HuSprCelFrame *frames[0x100];
    HuSprRes *desc;
    HuSprBitmap *image;
    HuSprCelAnm **animations;
    HuSprCelAnm *animation;
    HuSprCelFrame *frame;
    HuSprFileHeader *header = data;
    HuSprFileImage *fileImage;
    u8(*animationOffsets)[4];
    u8 *pixels;
    u8 *palette;
    u8 *dest;
    u8 *src;
    s32 size;
    u32 j;
    s16 i;
    s16 slot;
    s16 k;

    for (i = 0; i < HUSPR_RES_MAX && HuSprResTbl[i] != NULL; i++) {
    }
    if (i == HUSPR_RES_MAX) {
        return -1;
    }
    slot = i;
    desc = HuMemAlloc(sizeof(*desc));
    if (desc == NULL) {
        return -1;
    }
    fileImage = (HuSprFileImage *)((u8 *)header + HUSPR_READ32(header->images));
    animationOffsets = (u8(*)[4])((u8 *)header + HUSPR_READ32(header->animations));
    pixels = (u8 *)header + HUSPR_READ32(header->pixels);
    palette = (u8 *)header + HUSPR_READ32(header->palette);
    desc->imageNum = HUSPR_READ16(header->imageCount);
    desc->animNum = HUSPR_READ16(header->animationCount);
    desc->width = HUSPR_READ16(header->width);
    desc->height = HUSPR_READ16(header->height);
    desc->pixelBits = HUSPR_READ16(header->pixelBits);
    desc->palColorNum = header->paletteCount;
    // A zero palette count represents 256 colors for 8-bit images.
    if (desc->pixelBits == 8 && desc->palColorNum == 0) {
        desc->palColorNum = 0x100;
    }
    desc->images = NULL;
    desc->anims = NULL;
    desc->firstPixels = NULL;
    desc->palette = NULL;
    HuSprResTbl[slot] = desc;
    HuSprResNum++;
    image = HuMemAlloc(desc->imageNum * sizeof(*image));
    if (image != NULL) {
        desc->images = image;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->imageNum; i++) {
        image->width = HUSPR_READ16(fileImage->width);
        image->height = HUSPR_READ16(fileImage->height);
        image->centerX = HUSPR_READ16(fileImage->centerX);
        image->centerY = HUSPR_READ16(fileImage->centerY);
        size = image->width * image->height * HUSPR_PIX_BITS(desc->pixelBits) / 8;
        image->pixels = HuMemAlloc(size);
        if (image->pixels == NULL) {
            desc->imageNum = i;
            SprAnimKill(slot);
            return -1;
        }
        for (j = 0; j < size; j++) {
            ((u8 *)image->pixels)[j] = *pixels++;
        }
        fileImage++;
        if (i == 0) {
            desc->firstPixels = image->pixels;
        }
        image++;
    }
    if (desc->palColorNum != 0) {
        dest = HuMemAlloc(desc->palColorNum * sizeof(u16));
        if (dest != NULL) {
            desc->palette = dest;
        } else {
            SprAnimKill(slot);
            return -1;
        }
        for (i = 0; i < desc->palColorNum; i++) {
            *dest++ = palette[i * 2];
            *dest++ = palette[i * 2 + 1];
        }
    }
    if (desc->animNum == 0) {
        return slot;
    }
    animations = HuMemAlloc(desc->animNum * (s32)sizeof(*animations));
    if (animations != NULL) {
        desc->anims = animations;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    animation = HuMemAlloc(desc->animNum * (s32)sizeof(*animation));
    if (animation == NULL) {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->animNum; i++) {
        // A mistake in the original: the index is scaled by the size of the record twice. Only the first pointer is used.
        animations[i] = &animation[i * sizeof(*animation)];
    }
    for (k = 0; k < desc->animNum; k++) {
        src = (u8 *)header + HUSPR_READ32(animationOffsets[k]);
        animation->frameNum = HUSPR_READ16(src);
        src += 2;
        frames[k] = HuMemAlloc(animation->frameNum * sizeof(*frame));
        if (frames[k] == NULL) {
            desc->animNum = k;
            SprAnimKill(slot);
            return -1;
        }
        animation->frames = frames[k];
        frame = frames[k];
        for (i = 0; i < animation->frameNum; i++) {
            frame->imageNo = HUSPR_READ16(((HuSprFileFrame *)src)->image);
            frame->time = HUSPR_READ16(((HuSprFileFrame *)src)->duration);
            frame->ofsX = ((HuSprFileFrame *)src)->ofsX;
            frame->ofsY = ((HuSprFileFrame *)src)->ofsY;
            frame->flip = ((HuSprFileFrame *)src)->flip;
            src += sizeof(HuSprFileFrame);
            frame++;
        }
        animation++;
    }
    return slot;
}

// Creates a blank resource with imageNum images of width x height, `bits` bits per pixel and palNum palette colors. Mario Party 3: HuSprResCreate
s32 SprAnimMake(u16 width, u16 height, u16 bits, u16 palNum, u16 imageNum) {
    HuSprRes *desc;
    HuSprBitmap *cel;
    s16 i;
    s16 slot;

    for (i = 0; i < HUSPR_RES_MAX && HuSprResTbl[i] != NULL; i++) {
    }
    if (i == HUSPR_RES_MAX) {
        return -1;
    }
    slot = i;
    desc = HuMemAlloc(sizeof(*desc));
    if (desc == NULL) {
        return -1;
    }
    desc->imageNum = imageNum;
    desc->animNum = 0;
    desc->width = width;
    desc->height = height * imageNum;
    desc->pixelBits = bits;
    desc->palColorNum = palNum;
    desc->images = NULL;
    desc->anims = NULL;
    desc->firstPixels = NULL;
    desc->palette = NULL;
    HuSprResTbl[slot] = desc;
    HuSprResNum++;
    cel = HuMemAlloc(desc->imageNum * sizeof(*cel));
    if (cel != NULL) {
        desc->images = cel;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->imageNum; i++) {
        s32 size;

        cel->width = width;
        cel->height = height;
        cel->centerX = width >> 1;
        cel->centerY = height >> 1;
        size = cel->width * cel->height * HUSPR_PIX_BITS(desc->pixelBits);
        cel->pixels = HuMemAlloc(size / 8);
        if (cel->pixels == NULL) {
            desc->imageNum = i;
            SprAnimKill(slot);
            return -1;
        }
        if (i == 0) {
            desc->firstPixels = cel->pixels;
        }
        cel++;
    }
    if (desc->palColorNum != 0) {
        void *pal = HuMemAlloc(desc->palColorNum * sizeof(u16));

        if (pal != NULL) {
            desc->palette = pal;
        } else {
            SprAnimKill(slot);
            return -1;
        }
    }
    return slot;
}

// Sets up a stand-alone animation on resource resNo, with animation animNo and playback mode mode.
void HuSprAnmInit(HuSprAnm *anm, s16 resNo, u16 animNo, u16 mode) {
    InitAnimState(anm);
    anm->mode = mode;
    anm->animNo = animNo;
    anm->res = SprAnimGet(resNo);
}

// Loads a resource and sets up an animation on it.
s16 HuSprAnmRead(void *data, HuSprAnm *anm, u16 animNo, u16 mode) {
    s16 temp = SprAnimRead(data);

    HuSprAnmInit(anm, temp, animNo, mode);
    return temp;
}

// Returns image entry imageNo of a resource. Mario Party 3: HuSprResImageGet
HuSprBitmap *SprAnimBmpDirectGet(HuSprRes **desc, u16 imageNo) {
    return &(*desc)->images[imageNo];
}

// Returns image entry imageNo of the resource in slot resNo. Mario Party 3: HuSprImageGet
HuSprBitmap *SprAnimBmpGet(s16 resNo, u16 imageNo) {
    return &HuSprResTbl[resNo]->images[imageNo];
}

// Returns the image entry the animation is showing.
HuSprBitmap *HuSprAnmImageGet(HuSprAnm *anm) {
    return &anm->res->images[anm->imageNo];
}

// Returns the pixel data of image imageNo. Mario Party 3: HuSprResPixelsGet
void *SprAnimBmpDataDirectGet(HuSprRes **desc, u16 imageNo) {
    HuSprBitmap *entry = &(*desc)->images[imageNo];

    return entry->pixels;
}

// Returns the pixel data of image imageNo in slot resNo. Mario Party 3: HuSprPixelsGet
void *SprAnimBmpDataGet(s16 resNo, u16 imageNo) {
    HuSprBitmap *entry = &HuSprResTbl[resNo]->images[imageNo];

    return entry->pixels;
}

// Frees image imageNo's pixel data and replaces it with pixels.
void HuSprResPixelsSet(HuSprRes **desc, u16 imageNo, void *pixels) {
    HuSprBitmap *entry = &(*desc)->images[imageNo];

    HuMemDelayedFree(entry->pixels);
    entry->pixels = pixels;
}

// Same as HuSprResPixelsSet, by resource slot.
void HuSprPixelsSet(s16 resNo, u16 imageNo, void *pixels) {
    HuSprBitmap *entry = &HuSprResTbl[resNo]->images[imageNo];

    HuMemDelayedFree(entry->pixels);
    entry->pixels = pixels;
}

// Returns the pixel data of the image the animation is showing.
void *HuSprAnmPixelsGet(HuSprAnm *anm) {
    HuSprBitmap *entry = &anm->res->images[anm->imageNo];

    return entry->pixels;
}

// Returns a resource's palette. Mario Party 3: HuSprResPaletteGet
void *SprAnimBmpPalDirectGet(HuSprRes **desc) {
    return (*desc)->palette;
}

// Returns the palette of the resource in slot resNo. Mario Party 3: HuSprPaletteGet
void *SprAnimBmpPalGet(s16 resNo) {
    return HuSprResTbl[resNo]->palette;
}

// Frees a resource's palette and replaces it.
void HuSprResPaletteSet(HuSprRes **desc, void *pal) {
    HuMemDelayedFree((*desc)->palette);
    (*desc)->palette = pal;
}

// Same as HuSprResPaletteSet, by resource slot.
void HuSprPaletteSet(s16 resNo, void *pal) {
    HuMemDelayedFree(HuSprResTbl[resNo]->palette);
    HuSprResTbl[resNo]->palette = pal;
}

// Fills in the image and offsets for the current frame without advancing time. Returns -1 if there is no resource.
s16 HuSprAnmRefresh(HuSprAnm *anm) {
    HuSprRes *desc = anm->res;

    if (desc == NULL) {
        return -1;
    }
    if (anm->mode == HUSPR_ANM_FRAMES) {
        HuSprCelAnm *cel;
        HuSprCelFrame *frame;

        if (desc->anims == NULL) {
            return 0;
        }
        cel = &(*desc->anims)[anm->animNo];
        frame = &cel->frames[anm->frame];
        anm->imageNo = frame->imageNo;
        anm->ofsX = frame->ofsX;
        anm->ofsY = frame->ofsY;
        anm->flip = frame->flip;
    } else if (anm->mode >= HUSPR_ANM_LOOP) {
        if (anm->mode <= HUSPR_ANM_PINGPONG) {
            anm->imageNo = anm->frame;
        }
    }
    return 0;
}

// Advances an animation by one update according to its playback mode. Mario Party 3: HuSprAnmUpdate
void AnimateSprite(HuSprAnm *anm) {
    HuSprRes *desc = anm->res;
    HuSprCelAnm *cel;
    HuSprCelFrame *frame;
    s16 old;

    if (desc != NULL) {
        anm->flags &= HUSPR_ANMFLAG_READY;
        switch (anm->mode) {
            case HUSPR_ANM_STOP:
                break;
            case HUSPR_ANM_FRAMES:
                if (desc->anims != NULL) {
                    cel = &(*desc->anims)[anm->animNo];
                    frame = &cel->frames[anm->frame];
                    anm->time += anm->speed;
                    if ((s16)anm->time > (s16)frame->time) {
                        anm->time = 0.0f;
                        anm->frame++;
                        anm->flags |= HUSPR_ANMFLAG_FRAME;
                        if (anm->frame >= cel->frameNum) {
                            anm->mode = HUSPR_ANM_STOP;
                            anm->flags |= HUSPR_ANMFLAG_END;
                        } else if ((s16)cel->frames[anm->frame].time < 0) {
                            anm->frame = 0;
                            anm->flags |= HUSPR_ANMFLAG_LOOP;
                        }
                    }
                    anm->imageNo = frame->imageNo;
                    anm->ofsX = frame->ofsX;
                    anm->ofsY = frame->ofsY;
                    anm->flip = frame->flip;
                    anm->flags |= HUSPR_ANMFLAG_UPDATE;
                }
                break;
            case HUSPR_ANM_LOOP:
                old = anm->frame;
                anm->time += anm->speed;
                anm->frame = (s32)anm->time + anm->frame;
                if (anm->frame != old) {
                    anm->time -= anm->frame - old;
                    anm->flags |= HUSPR_ANMFLAG_FRAME;
                }
                if (anm->frame >= anm->res->imageNum) {
                    anm->frame = 0;
                    anm->time = 0.0f;
                    anm->flags |= HUSPR_ANMFLAG_LOOP;
                }
                anm->imageNo = anm->frame;
                anm->flags |= HUSPR_ANMFLAG_UPDATE;
                break;
            case HUSPR_ANM_PINGPONG:
                old = anm->frame;
                anm->time += anm->speed;
                anm->frame = (s32)anm->time + anm->frame;
                if (anm->frame != old) {
                    anm->time -= anm->frame - old;
                    anm->flags |= HUSPR_ANMFLAG_LOOP;
                }
                if (anm->frame < 0 || anm->frame >= anm->res->imageNum) {
                    anm->frame = (anm->speed < 0.0f) ? 1 : anm->res->imageNum - 2;
                    anm->time = 0.0f;
                    anm->speed = -anm->speed;
                    anm->flags |= HUSPR_ANMFLAG_LOOP;
                }
                anm->imageNo = anm->frame;
                anm->flags |= HUSPR_ANMFLAG_UPDATE;
                break;
        }
    }
}

// Runs a sprite's animation (held while paused unless attribute NOPAUSE is set), then copies the result back and combines the two scale factors. Mario Party 3: HuSprMemberUpdate
void SprFinish(HuSprite *sprite) {
    HuSprAnm *anm = &sprite->anm;

    RestoreAnimState(sprite);
    if (!(sprite->anm.flags & HUSPR_ANMFLAG_READY)) {
        if (HuSprAnmRefresh(anm) == 0) {
            sprite->anm.flags |= HUSPR_ANMFLAG_READY;
        }
    } else {
        if (HmfPauseF == 0 || (sprite->drawAttr & HUSPR_ATTR_NOPAUSE)) {
            AnimateSprite(anm);
        }
    }
    sprite->animFlags = anm->flags;
    sprite->animMode = (u16)anm->mode;
    sprite->imageNo = (u16)anm->imageNo;
    sprite->frameOfsX = anm->ofsX;
    sprite->frameOfsY = anm->ofsY;
    sprite->frameFlip = anm->flip;
    sprite->animFrame = (u16)anm->frame;
    sprite->animTime = anm->time;
    sprite->animSpeed = anm->speed;
    sprite->scaleX = sprite->baseScaleX * sprite->depthScaleX;
    sprite->scaleY = sprite->baseScaleY * sprite->depthScaleY;
    if (sprite->palAnm != NULL) {
        HuSprPalAnmUpdate(&sprite->palAnm);
    }
}

// Works out the draw attributes. A rotated sprite, or one with certain attributes, is drawn in strips that fit in texture memory, and the work memory those need is counted or allocated.
void HuSprDrawPrepare(HuSprite *sprite) {
    HuSprBitmap *tex;
    s32 shift;
    s32 siz;
    s32 w;
    u32 rows;
    u32 n;
    u32 diff;

    siz = 0;
    shift = 0;
    sprite->drawAttr = (u8)sprite->frameFlip ^ sprite->attr;
    if (sprite->res == NULL || (sprite->drawAttr & HUSPR_ATTR_DISPOFF)) {
        return;
    }
    if (__builtin_fabs(fmod(sprite->rot, 360.0)) > 0.1f || (sprite->drawAttr & (HUSPR_ATTR_WRAP_S | HUSPR_ATTR_WRAP_T | HUSPR_ATTR_AA | HUSPR_ATTR_AA_FAST)) || (sprite->drawAttr & HUSPR_ATTR_TILE) == HUSPR_ATTR_TILE || (sprite->drawAttr & HUSPR_ATTR_TRI)) {
        tex = &sprite->res->images[sprite->imageNo];
        switch HUSPR_PIX_BITS(sprite->res->pixelBits) {
            case 4:
                siz = 2;
                shift = 0;
                break;
            case 8:
                siz = 2;
                shift = 1;
                break;
            case 16:
                siz = 0;
                shift = 2;
                break;
            case 24:
                siz = 0;
                shift = 3;
                break;
        }
        w = ((tex->width << shift) >> 4 << 4) >> shift;
        if (w < tex->width) {
            w += 16 >> shift;
        }
        switch (siz) {
            case 2:
                if ((TMEM_SIZE >> shift) >= tex->height * w) {
                    rows = tex->height;
                } else {
                    rows = (TMEM_SIZE >> shift) / w;
                }
                break;
            case 4:
                rows = tex->height;
                if (tex->height * w > TMEM_SIZE) {
                    rows = TMEM_SIZE / w;
                }
                break;
            default:
                if ((TMEM_SIZE * 2 >> shift) >= tex->height * w) {
                    rows = tex->height;
                } else {
                    rows = (TMEM_SIZE * 2 >> shift) / w;
                }
                break;
        }
        n = tex->height / rows;
        sprite->drawAttr |= HUSPR_ATTR_TRI_MODE;
        if (!(sprite->drawAttr & HUSPR_ATTR_CACHE)) {
            HuSprGfxBufSize += !(sprite->drawAttr & HUSPR_ATTR_BLEND) ? (n + 2) * 32 : (n + 2) * 64;
        } else {
            diff = sprite->drawAttr ^ sprite->prevDrawAttr;
            if (sprite->dlCur == NULL || (diff & HUSPR_ATTR_TRI_MODE)) {
                sprite->drawAttr |= HUSPR_ATTR_REMAKE;
            }
            if (sprite->drawAttr & HUSPR_ATTR_REMAKE) {
                if (sprite->dlBuf[sprite->dlNo] != NULL) {
                    HuMemFree(sprite->dlBuf[sprite->dlNo]);
                    HuMemFree(sprite->vtxBuf[sprite->dlNo]);
                    sprite->dlBuf[sprite->dlNo] = NULL;
                    sprite->vtxBuf[sprite->dlNo] = NULL;
                }
                sprite->vtxBuf[sprite->dlNo] = HuMemAlloc(!(sprite->drawAttr & HUSPR_ATTR_BLEND) ? (n + 2) * 32 : (n + 2) * 64);
            }
        }
    } else {
        sprite->drawAttr &= ~HUSPR_ATTR_TRI_MODE;
        if (sprite->drawAttr & HUSPR_ATTR_CACHE) {
            diff = sprite->drawAttr ^ sprite->prevDrawAttr;
            if (sprite->dlCur == NULL || (diff & HUSPR_ATTR_TRI_MODE)) {
                sprite->drawAttr |= HUSPR_ATTR_REMAKE;
            }
            if ((sprite->drawAttr & HUSPR_ATTR_REMAKE) && sprite->dlBuf[sprite->dlNo] != NULL) {
                HuMemFree(sprite->dlBuf[sprite->dlNo]);
                HuMemFree(sprite->vtxBuf[sprite->dlNo]);
                sprite->dlBuf[sprite->dlNo] = NULL;
                sprite->vtxBuf[sprite->dlNo] = NULL;
            }
        }
    }
    sprite->prevDrawAttr = sprite->drawAttr;
}

// Frees all groups, resources, palette animations and frame work memory.
void HuSprClose(void) {
    s16 i;

    SprClose();
    SprAnimKillAll();
    HuSprPalAnmKillAll();
    for (i = 0; i < 3; i++) {
        if (HuSprWorkBuf[i] != NULL) {
            HuMemFree(HuSprWorkBuf[i]);
        }
    }
}

// Unused in the game: calls a few math routines and drops the results.
void HuSprDummy(void) {
    f32 mtx0[4][4];
    Mtx mtx1;
    Mtx mtx2;

    fmod(0.0, 0.0);
    guTranslateF(mtx0, 0.0f, 0.0f, 0.0f);
    guMtxCatL(&mtx1, &mtx2, &mtx1);
}

// Reads a big-endian u16 and advances the pointer.
u16 HuSprRead16(u8 **src) {
    u8 *p = *src;
    u16 val = (p[0] << 8) + p[1];

    *src = p + 2;
    return val;
}

// Reads a big-endian u32 and advances the pointer.
u32 HuSprRead32(u8 **src) {
    u8 *p = *src;
    u32 val = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];

    *src = p + 4;
    return val;
}

// Empties the palette animation table.
void HuSprPalAnmInit(void) {
    s16 i;

    HuSprPalAnimNum = 0;
    for (i = 0; i < HUSPR_PALANM_MAX; i++) {
        HuSprPalAnmTbl[i] = NULL;
    }
}

// Parses palette animation data into a free table slot. Returns the slot, or -1.
s16 HuSprPalAnmRead(u8 *data) {
    u8 *base = data;
    u8 *p;
    SprPalDesc *desc;
    SprPalTrack *grp;
    SprPalCel *sub;
    SprPalKey *key;
    s32 slot;
    s32 i, j, k;

    for (k = 0; k < HUSPR_PALANM_MAX; k++) {
        if (HuSprPalAnmTbl[k] == NULL) {
            break;
        }
    }
    if (k == HUSPR_PALANM_MAX) {
        return -1;
    }
    slot = k;
    desc = HuMemAlloc(sizeof(SprPalDesc));
    desc->unk00 = HuSprRead16(&data);
    desc->grpNum = HuSprRead16(&data);
    desc->grps = HuMemAlloc(desc->grpNum * sizeof(*desc->grps));
    for (i = 0; i < desc->grpNum; i++) {
        desc->grps[i] = grp = HuMemAlloc(sizeof(SprPalTrack));
        p = base + HuSprRead32(&data);
        grp->keyNum = HuSprRead16(&p);
        if (grp->keyNum != 0) {
            grp->celNum = HuSprRead16(&p);
            grp->cels = HuMemAlloc(grp->celNum * sizeof(*grp->cels));
            for (j = 0; j < grp->celNum; j++) {
                sub = HuMemAlloc(sizeof(SprPalCel));
                grp->cels[j] = sub;
                sub->time = HuSprRead16(&p);
                key = HuMemAlloc(grp->keyNum * sizeof(*key));
                sub->keys = key;
                for (k = 0; k < grp->keyNum; k++, key++) {
                    key->index = HuSprRead16(&p);
                    key->color = HuSprRead16(&p);
                }
            }
        }
    }
    desc->palNum = HuSprRead16(&data);
    desc->pal = HuMemAlloc(desc->palNum * sizeof(u16));
    for (k = 0; k < desc->palNum; k++) {
        desc->pal[k] = HuSprRead16(&data);
    }
    HuSprPalAnmTbl[slot] = desc;
    HuSprPalAnimNum++;
    return slot;
}

// Frees the palette animation in slot animNo.
void HuSprPalAnmKill(s16 animNo) {
    SprPalDesc *desc = HuSprPalAnmTbl[animNo];
    s32 i;

    for (i = 0; i < desc->grpNum; i++) {
        SprPalTrack *group = desc->grps[i];

        if (group->keyNum != 0) {
            s32 j;

            for (j = 0; j < group->celNum; j++) {
                SprPalCel *cel = group->cels[j];

                HuMemFree(cel->keys);
                HuMemFree(cel);
            }
            HuMemFree(group->cels);
        }
        HuMemFree(group);
    }
    HuMemFree(desc->grps);
    HuMemFree(desc->pal);
    HuMemFree(desc);
    HuSprPalAnmTbl[animNo] = NULL;
    HuSprPalAnimNum--;
}

// Attaches a palette animation to a sprite and rewinds it.
void HuSprPalAnmSet(s16 group, s16 member, s16 animNo) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];
    s32 i;

    sprite->palAnm = HuSprPalAnmTbl[animNo];
    sprite->palSpeed.f = 1.0f;
    for (i = 0; i < PAL_TRACK_MAX; i++) {
        sprite->palCel[i] = 0xFFFF;
        sprite->palTime[i] = 0;
    }
    sprite->palCur = 0;
}

// Sets the palette animation speed. The argument holds a float.
void HuSprPalAnmSpeedSet(s16 group, s16 member, s32 speed) {
    HuSprGrpData[group]->members[member]->palSpeed.i = speed;
}

// Frees every palette animation.
void HuSprPalAnmKillAll(void) {
    s16 i;

    for (i = 0; i < HUSPR_PALANM_MAX; i++) {
        if (HuSprPalAnmTbl[i] != NULL) {
            HuSprPalAnmKill(i);
        }
    }
}

// Steps each palette color track. If any changed, builds a new palette in the next of three buffers.
void HuSprPalAnmUpdate(SprPalDesc **anmPtr) {
    SprPalWork *work = (SprPalWork *)anmPtr;
    SprPalDesc *desc;
    SprPalTrack *grp;
    SprPalKey *key;
    s32 changed;
    s32 i;
    s32 j;
    SprPalCel *cel;

    changed = 0;
    desc = work->desc;
    for (j = 0; j < desc->grpNum; j++) {
        grp = desc->grps[j];
        if (grp->keyNum == 0) {
            continue;
        }
        work->time[j] -= work->speed;
        do {
            if (work->time[j] <= 0.0f) {
                work->cel[j]++;
                if (work->cel[j] >= grp->celNum) {
                    work->cel[j] = 0;
                    cel = grp->cels[0];
                } else {
                    cel = grp->cels[work->cel[j]];
                    if (cel->time <= 0) {
                        work->cel[j] = 0;
                        cel = grp->cels[0];
                    }
                }
                work->time[j] += cel->time;
                changed = 1;
            }
        } while (work->time[j] < 0.0f);
    }
    if (changed) {
        if (work->buf[work->bufNo] == NULL) {
            work->buf[work->bufNo] = HuMemAlloc(desc->palNum * sizeof(u16));
        }
        work->cur = work->buf[work->bufNo];
        bcopy(desc->pal, work->cur, desc->palNum * sizeof(u16));
        work->bufNo++;
        if (work->bufNo >= 3) {
            work->bufNo = 0;
        }
        for (i = 0; i < desc->grpNum; i++) {
            grp = desc->grps[i];
            if (grp->keyNum == 0) {
                continue;
            }
            cel = grp->cels[work->cel[i]];
            key = cel->keys;
            for (j = 0; j < grp->keyNum; j++) {
                work->cur[key->index] = key->color;
                key++;
            }
        }
    }
}
