#include "common.h"
#include "game/board.h"
#include "types.h"

#define HUSPR_READ16(p) (((p)[0] << 8) + (p)[1])

#define HUSPR_READ32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])

typedef struct {
    u8 image[2];
    u8 duration[2];
    u8 unk04;
    u8 unk05;
    u8 unk06;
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

typedef struct UnkSprAnmKey {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} UnkSprAnmKey;

typedef struct UnkSprAnmSub {
    /* 0x00 */ u16 unk00;
    /* 0x04 */ UnkSprAnmKey *unk04;
} UnkSprAnmSub;

typedef struct UnkSprPalCel {
    /* 0x00 */ s16 time;
    /* 0x04 */ UnkSprAnmKey *keys;
} UnkSprPalCel;

typedef struct UnkSprPalGrp {
    /* 0x00 */ u16 keyNum;
    /* 0x02 */ u16 celNum;
    /* 0x04 */ UnkSprPalCel **cels;
} UnkSprPalGrp;

typedef struct UnkSprPalDesc {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 grpNum;
    /* 0x04 */ UnkSprPalGrp **grps;
    /* 0x08 */ u16 palNum;
    /* 0x0C */ u16 *pal;
} UnkSprPalDesc;

typedef struct UnkSprPalWork {
    /* 0x00 */ UnkSprPalDesc *desc;
    /* 0x04 */ u16 cel[16];
    /* 0x24 */ f32 time[16];
    /* 0x64 */ f32 speed;
    /* 0x68 */ u16 bufNo;
    /* 0x6C */ u16 *cur;
    /* 0x70 */ u16 *buf[3];
} UnkSprPalWork;

extern void *D_800FA5F8_FB1F8[3];
extern s32 D_800FD8BC_FE4BC;
extern u8 D_800FDBE0_FE7E0;
extern void *D_801016C0_1022C0;
extern HuSprite_Unk84_Struct *D_800F60B0_F6CB0[];
extern u16 D_800F8F88_F9B88;
extern HuSprite_Unk84_Struct *D_800FCEA0_FDAA0[];
extern u16 D_80101630_102230;

void SprFree(HuSprite *arg0);
void func_800B30D0_B3CD0(Mtx *, Mtx *);
HuSprite_Unk84_Struct *SprAnimGet(s16 arg0);
void SprAnimInit(void);
void InitAnimState(HuSprAnm *arg0);
void func_80082FE4_83BE4(HuSprAnm *arg0, s16 arg1, u16 arg2, u16 arg3);
s16 func_800832FC_83EFC(HuSprAnm *arg0);
void AnimateSprite(HuSprAnm *arg0);
void SprClose(void);
void SprAnimKillAll(void);
void func_80084148_84D48(void);
f64 func_800B0D98_B1998(f64, f64);
void func_800A5140_A5D40(f32 mf[4][4], f32, f32, f32);
void func_800A3F10_A4B10(f32 a[4][4], f32 b[4][4], f32 c[4][4]);
void func_80083CC0_848C0(void);
u16 func_80083C64_84864(u8 **arg0);
u32 func_80083C88_84888(u8 **arg0);
void func_80083F70_84B70(s16 arg0);
void func_800841B8_84DB8(HuSprAnmDesc **arg0);

void RestoreAnimState(HuSprite *arg0);
#define offsetof(st,m) ((u32) & (((st *)0)->m))
extern Gfx *D_800ED650_EE250;
extern Vp D_800CD5A0_CE1A0;
extern Mtx D_800ED610_EE210;
void SprPos3DSet(s16, s16, s16, f32, f32, f32);
extern f32 D_800ED654_EE254;
extern s16 D_800FFFD6_100BD6;
extern HuSprGrp *D_800F64B4_F70B4;
extern HuSprGrp *D_800F8C40_F9840;
extern u16 D_80101074_101C74;
void func_800B3820_B4420(Mtx *);
void SprBegin(void);
HuSprite *GetFirstSprite(void);
extern void *D_800F9294_F9E94;
void SprDisp(Gfx **, HuSprite *, s32);
extern u16 D_800F841C_F901C;
extern void func_800A43C0_A4FC0(Mtx *m, float l, float r, float b, float t,
      float n, float f, float scale);
extern s16 D_800FC89C_FD49C;
extern s16 D_800FD2A6_FDEA6;
extern void func_800A46C0_A52C0(Mtx *m, u16 *perspNorm, float fovy,
     float aspect, float near, float far, float scale);
extern void func_800A29A0_A35A0(Mtx *m,
   float xEye, float yEye, float zEye,
   float xAt, float yAt, float zAt,
   float xUp, float yUp, float zUp);

void SprExec(Gfx **, s32, s32);
void SprLayerHook(Gfx **, Mtx *, HuCamera *);
#define SPRITE_STACK_MAX 256

// The sprites of one priority layer, as the ends of their part of the draw list.
typedef struct SprLayer {
    /* 0x00 */ HuSprite *last;
    /* 0x04 */ HuSprite *first;
} SprLayer; // Size 0x8

void func_8007F630_80230(void) {
    s16 i;
    void **p;

    D_80101074_101C74 = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        D_800FA1B0_FADB0[i] = NULL;
    }
    D_800F8C40_F9840 = NULL;
    D_800F64B4_F70B4 = NULL;
    D_800F841C_F901C = 0;
    D_800FA5F8_FB1F8[0] =
        D_800FA5F8_FB1F8[1] =
            D_800FA5F8_FB1F8[2] =
                D_801016C0_1022C0 = NULL;
    D_800FD8BC_FE4BC = NULL;
    func_800A43C0_A4FC0(&D_800ED610_EE210, -160.0f, 160.0f, -120.0f, 120.0f, 0.0f, 8000.0f, 2.0f);
    D_800FC89C_FD49C = func_8002838C_28F8C(0, SprExec, 0);
    func_80029EDC_2AADC(D_800FC89C_FD49C, 1);
    D_800FD2A6_FDEA6 = func_8002838C_28F8C(0, SprLayerHook, 6);
    SprAnimInit();
    func_80083CC0_848C0();
}

HuSprGrp *SprAlloc(s16 arg0, u16 arg1) {
    HuSprGrp *temp_v0;

    // Allocation assumes 'members' is the last member of HuSprGrp.
    temp_v0 = func_80027138_27D38(offsetof(HuSprGrp, members) + arg0 * sizeof(*temp_v0->members));
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unk_08 = arg1;
    temp_v0->unk_0A = arg0;
    if (D_800F64B4_F70B4 == NULL) {
        D_800F64B4_F70B4 = temp_v0;
    }
    temp_v0->next = D_800F8C40_F9840;
    if (temp_v0->next != NULL) {
        temp_v0->next->prev = temp_v0;
    }
    temp_v0->prev = NULL;
    D_800F8C40_F9840 = temp_v0;
    D_80101074_101C74++;
    return temp_v0;
}

void SprFree(HuSprite *arg0) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (arg0->unk_128[i] != NULL) {
            func_80027340_27F40(arg0->unk_128[i]);
        }
        if (arg0->unk_134[i] != NULL) {
            func_80027340_27F40(arg0->unk_134[i]);
        }
        if (arg0->unk_108[i] != NULL) {
            func_80027340_27F40(arg0->unk_108[i]);
        }
    }
    func_80027340_27F40(arg0);
}

void SprKill(s16 arg0) {
    HuSprGrp *group = D_800FA1B0_FADB0[arg0];
    HuSprGrp *next = group->next;
    HuSprGrp *prev = group->prev;

    if (group->members[0] != NULL) {
        s16 i;
        HuSprite **mp = group->members;

        for (i = 0; i < group->unk_0A; i++) {
            SprFree(*mp++);
        }
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (prev != NULL) {
        prev->next = next;
    }
    if (D_800F64B4_F70B4 == group) {
        D_800F64B4_F70B4 = prev;
        if (prev != NULL) {
            prev->next = NULL;
        }
    }
    if (D_800F8C40_F9840 == group) {
        D_800F8C40_F9840 = next;
        if (next != NULL) {
            next->prev = NULL;
        }
    }
    func_800271D8_27DD8(group);
    D_800FA1B0_FADB0[arg0] = NULL;
    D_80101074_101C74--;
}

void SprClose(void) {
    s16 i;

    D_80101074_101C74 = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (D_800FA1B0_FADB0[i] != NULL) {
            SprKill(i);
        }
    }
    D_800F8C40_F9840 = NULL;
    D_800F64B4_F70B4 = NULL;
    D_800F841C_F901C = 0;
}

s16 SprCreate(u16 arg0, u16 arg1) {
    HuSprGrp *temp_v0_2;
    HuSprite **var_s2;
    HuSprite *temp_v0_3;
    s16 var_s4;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (D_800FA1B0_FADB0[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    var_s4 = i;
    temp_v0_2 = SprAlloc(arg0, arg1);
    if (temp_v0_2 == NULL) {
        return -1;
    }
    D_800FA1B0_FADB0[var_s4] = temp_v0_2;
    temp_v0_2->unk_0A = 0;
    var_s2 = temp_v0_2->members;
    for (i = 0; i < arg0; i++) {
        *(var_s2++) = temp_v0_3 = func_80027138_27D38(sizeof(HuSprite));
        if (temp_v0_3 == NULL) {
            SprKill(var_s4);
            return -1;
        }
        temp_v0_2->unk_0A++;
    }
    InitData(temp_v0_2, arg0);
    return var_s4;
}

s32 func_8007FBB4_807B4(s16 group, s16 member, u16 count) {
    HuSprGrp *groupPtr = D_800FA1B0_FADB0[group];
    HuSprite **mp = &groupPtr->members[member];
    HuSprite *sprite;
    s16 i;

    for (i = 0; i < count; i++) {
        SprFree(*mp++);
    }
    groupPtr->unk_0A -= count;
    if (groupPtr->unk_0A == 0) {
        groupPtr->members[0] = NULL;
        SprKill(group);
        return 0;
    }
    HuMemMemoryReallocPerm(groupPtr, offsetof(HuSprGrp, members) + groupPtr->unk_0A * sizeof(*groupPtr->members));
    mp = &groupPtr->members[member];
    for (i = 0; i < groupPtr->unk_0A - member; i++) {
        *mp = mp[count];
        mp++;
    }
    for (i = 0; i < groupPtr->unk_0A; i++) {
        sprite = groupPtr->members[i];
        sprite->unk_00 = i;
        sprite->unk_02 = groupPtr->unk_0A;
    }
    return 0;
}

s32 func_8007FD58_80958(s16 group, s16 member, u16 count) {
    HuSprGrp *oldGroup = D_800FA1B0_FADB0[group];
    HuSprGrp *newGroup;
    HuSprite **mp;
    HuSprite *sprite;
    s16 newSlot;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (D_800FA1B0_FADB0[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    newSlot = i;
    newGroup = SprAlloc(count + oldGroup->unk_0A, oldGroup->unk_08);
    if (newGroup == NULL) {
        return -1;
    }
    D_800FA1B0_FADB0[newSlot] = newGroup;
    newGroup->unk_0A = 0;
    mp = newGroup->members;
    for (i = 0; i < count; i++) {
        *(mp++) = sprite = func_80027138_27D38(sizeof(HuSprite));
        if (sprite == NULL) {
            SprKill(newSlot);
            return -1;
        }
        newGroup->unk_0A++;
    }
    InitData(newGroup, count);
    newGroup->members[0]->unk_2E = 0;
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
    for (i = 0; i < oldGroup->unk_0A - (member + 1); i++) {
        *(mp++) = (oldGroup->members + member)[i + 1];
    }
    newGroup->unk_0A = count + oldGroup->unk_0A;
    for (i = 0; i < newGroup->unk_0A; i++) {
        HuSprite *member_sprite = newGroup->members[i];

        member_sprite->unk_00 = i;
        member_sprite->unk_02 = newGroup->unk_0A;
    }
    oldGroup->members[0] = NULL;
    SprKill(group);
    D_800FA1B0_FADB0[group] = newGroup;
    D_800FA1B0_FADB0[newSlot] = NULL;
    return 0;
}

void InitAnimState(HuSprAnm *arg0) {
    arg0->unk00 = NULL;
    arg0->unk04 = 0;
    arg0->unk06 = 0;
    arg0->unk08 = 0;
    arg0->unk0A = 0;
    arg0->unk0C = 0.0f;
    arg0->unk10 = 1.0f;
    arg0->unk14 = 0;
    arg0->unk16 = 0;
    arg0->unk18 = 0;
    arg0->unk17 = 0;
}

void RestoreAnimState(HuSprite *arg0) {
    arg0->unk_68.unk00 = arg0->unk_84;
    arg0->unk_68.unk04 = arg0->unk_88;
    arg0->unk_68.unk06 = arg0->unk_0E;
    arg0->unk_68.unk0A = arg0->unk_8A;
    arg0->unk_68.unk08 = arg0->unk_0C;
    arg0->unk_68.unk0C = arg0->unk_8C;
    arg0->unk_68.unk10 = arg0->unk_10;
    arg0->unk_68.unk16 = arg0->unk_92;
    arg0->unk_68.unk14 = arg0->unk_90;
    arg0->unk_68.unk18 = 0;
    arg0->unk_68.unk17 = 0;
}

void InitData(HuSprGrp *group, u16 count) {
    HuSprite *sprite;
    s16 i;
    s16 j;

    for (i = 0; i < count; i++) {
        sprite = group->members[i];
        sprite->unk_04 = 0;
        sprite->unk_08 = 0;
        sprite->unk_18 = sprite->unk_1C = 1.0f;
        sprite->prio = 0x8000;
        sprite->unk_20 = 0;
        sprite->unk_24 = 0;
        sprite->unk_28[0] = sprite->unk_28[1] = sprite->unk_28[2] = 0;
        sprite->unk_2C = 0x100;
        if (i != 0) {
            sprite->unk_2E = 0;
        } else {
            sprite->unk_2E = -1;
        }
        sprite->unk_30.f = sprite->unk_34.f = 1.0f;
        sprite->unk_38 = sprite->unk_3A = 0;
        sprite->unk_3C = sprite->unk_3E = sprite->unk_40 = sprite->unk_42 = 0;
        sprite->unk_44 = 0;
        sprite->unk_116 = sprite->unk_114 = -1;
        sprite->unk_48 = 0.0f;
        sprite->unk_4C = 0.0f;
        sprite->unk_50 = sprite->unk_54 = 1.0f;
        sprite->unk_58 = 0.0f;
        sprite->unk_5C = 0;
        sprite->unk_60 = sprite->unk_64 = 1.0f;
        InitAnimState(&sprite->unk_68);
        sprite->unk_84 = sprite->unk_68.unk00;
        sprite->unk_88 = sprite->unk_68.unk04;
        sprite->unk_0E = (u16)sprite->unk_68.unk06;
        sprite->unk_0C = (u16)sprite->unk_68.unk08;
        sprite->unk_8C = sprite->unk_68.unk0C;
        sprite->unk_10 = sprite->unk_68.unk10;
        sprite->unk_90 = (u16)sprite->unk_68.unk14;
        sprite->unk_92 = sprite->unk_68.unk16;
        sprite->unk_93 = sprite->unk_68.unk17;
        sprite->unk_94 = sprite->unk_68.unk18;
        sprite->unk_98 = NULL;
        sprite->unk_FC.f = 1.0f;
        for (j = 0; j < 0x10; j++) {
            sprite->unk_9C[j] = 0xFFFF;
            sprite->unk_BC[j] = 0;
        }
        sprite->unk_100 = 0;
        sprite->unk_104 = 0;
        sprite->unk_108[0] = sprite->unk_108[1] = sprite->unk_108[2] = NULL;
        sprite->unk_00 = i;
        sprite->unk_02 = count;
        sprite->unk_118 = sprite->unk_11C = NULL;
        sprite->unk_128[0] = sprite->unk_128[1] = sprite->unk_128[2] = NULL;
        sprite->unk_134[0] = sprite->unk_134[1] = sprite->unk_134[2] = NULL;
        func_800B3820_B4420(&sprite->unk_140[0]);
        func_800B3820_B4420(&sprite->unk_140[1]);
        func_800B3820_B4420(&sprite->unk_140[2]);
        sprite->unk_120 = 0;
        sprite->unk_124 = NULL;
    }
}

void LinkSprite(HuSprite *sprite, HuSprite *next, HuSprite *prev) {
    if (next != NULL) {
        next->unk_11C = sprite;
    }
    if (prev != NULL) {
        prev->unk_118 = sprite;
    }
    sprite->unk_118 = next;
    sprite->unk_11C = prev;
}

HuSprite *GetFirstSprite(void) {
    SprLayer layers[256];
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
    D_800F841C_F901C = 0;
    group = D_800F64B4_F70B4;
    for (layer = 0; layer < 256; layer++) {
        layers[layer].last = layers[layer].first = NULL;
    }
    while (group != NULL) {
        for (i = 0; i < group->unk_0A; i++) {
            sprite = group->members[i];
            if (sprite->unk_24 & 0x8000) {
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
                    other = other->unk_118;
                }
                if (other != NULL) {
                    LinkSprite(sprite, other, other->unk_11C);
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
            D_800F841C_F901C++;
        }
        group = group->prev;
    }
    return layers[max].first;
}

s16 func_80080698_81298(HuSprGrp *arg0) {
    HuSprite *sprite;
    s16 result = 0;
    s16 i;
    s16 j;

    for (j = 0; j < arg0->unk_0A; j++) {
        sprite = arg0->members[j];
        sprite->unk_116 = -1;
        sprite->unk_114 = -1;
    }
    for (i = 0; i < arg0->unk_0A; i++) {
        sprite = arg0->members[i];

        if (sprite->unk_2E >= 0) {
            HuSprite *parent = arg0->members[sprite->unk_2E];

            if (parent->unk_116 < 0) {
                parent->unk_116 = i;
            } else {
                for (j = 0; j < i; j++) {
                    HuSprite *other = arg0->members[j];

                    if (j != i && sprite->unk_2E == other->unk_2E && other->unk_114 < 0) {
                        other->unk_114 = i;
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

void CalcGroupCenter(f32 a0[][2], f32 a1[][2], f32 a2[][2]) {
    s16 i;

    for (i = 0; i < 3; i++) {
        a2[i][0] = a0[i][0] * a1[0][0] + a0[i][1] * a1[1][0];
        a2[i][1] = a0[i][0] * a1[0][1] + a0[i][1] * a1[1][1];
    }
    a2[2][0] += a1[2][0];
    a2[2][1] += a1[2][1];
}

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
    for (grp = D_800F64B4_F70B4; grp != NULL; grp = grp->prev) {
        switch ((u16)grp->unk_08) {
            case 0:
                for (cur = 0; cur < grp->unk_0A; cur++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    sprite->unk_04 = sprite->unk_93 + sprite->unk_48;
                    sprite->unk_08 = sprite->unk_94 + sprite->unk_4C;
                    sprite->unk_20 = sprite->unk_58;
                    func_80083748_84348(sprite);
                }
                break;
            case 1:
                cur = func_80080698_81298(grp);
                for (i = 0; i < grp->unk_0A; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->unk_2E < 0) {
                        sprite->unk_04 = sprite->unk_93 + sprite->unk_48;
                        sprite->unk_08 = sprite->unk_94 + sprite->unk_4C;
                        sprite->unk_20 = sprite->unk_58;
                    } else {
                        parent = grp->members[sprite->unk_2E];
                        sprite->unk_04 = sprite->unk_93 + sprite->unk_48;
                        sprite->unk_08 = sprite->unk_94 + sprite->unk_4C;
                        sprite->unk_20 = parent->unk_20 + sprite->unk_58;
                    }
                    func_80083748_84348(sprite);
                    if (sprite->unk_116 >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->unk_116;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->unk_114 < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->unk_114;
                    }
                }
                break;
            case 2:
                cur = func_80080698_81298(grp);
                for (i = 0; i < grp->unk_0A; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->unk_2E < 0) {
                        sprite->unk_04 = sprite->unk_93 + sprite->unk_48;
                        sprite->unk_08 = sprite->unk_94 + sprite->unk_4C;
                    } else {
                        parent = grp->members[sprite->unk_2E];
                        sprite->unk_04 = (sprite->unk_93 + sprite->unk_48) * sprite->unk_18 + parent->unk_04;
                        sprite->unk_08 = (sprite->unk_94 + sprite->unk_4C) * sprite->unk_1C + parent->unk_08;
                    }
                    sprite->unk_20 = sprite->unk_58;
                    func_80083748_84348(sprite);
                    if (sprite->unk_116 >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->unk_116;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->unk_114 < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->unk_114;
                    }
                }
                break;
            case 3:
                cur = func_80080698_81298(grp);
                for (i = 0; i < grp->unk_0A; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->unk_2E < 0) {
                        sprite->unk_04 = sprite->unk_93 + sprite->unk_48;
                        sprite->unk_08 = sprite->unk_94 + sprite->unk_4C;
                        sprite->unk_20 = sprite->unk_58;
                    } else {
                        parent = grp->members[sprite->unk_2E];
                        sprite->unk_04 = (sprite->unk_93 + sprite->unk_48) * sprite->unk_18 + parent->unk_04;
                        sprite->unk_08 = (sprite->unk_94 + sprite->unk_4C) * sprite->unk_1C + parent->unk_08;
                        sprite->unk_20 = parent->unk_20 + sprite->unk_58;
                    }
                    func_80083748_84348(sprite);
                    if (sprite->unk_116 >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->unk_116;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->unk_114 < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->unk_114;
                    }
                }
                break;
            case 4:
                cur = func_80080698_81298(grp);
                for (i = 0; i < grp->unk_0A; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->unk_2E < 0) {
                        a[0][0] = a[1][1] = 1.0f;
                        a[0][1] = a[1][0] = 0.0f;
                        a[2][0] = sprite->unk_93 + sprite->unk_48;
                        a[2][1] = sprite->unk_94 + sprite->unk_4C;
                        sprite->unk_04 = sprite->unk_48;
                        sprite->unk_08 = sprite->unk_4C;
                    } else {
                        b[0][0] = b[1][1] = 1.0f;
                        b[0][1] = b[1][0] = 0.0f;
                        b[2][0] = (sprite->unk_93 + sprite->unk_48) * sprite->unk_18;
                        b[2][1] = (sprite->unk_94 + sprite->unk_4C) * sprite->unk_1C;
                        CalcGroupCenter(b, mtx[sprite->unk_2E], a);
                        sprite->unk_04 = (s16)a[2][0];
                        sprite->unk_08 = (s16)a[2][1];
                    }
                    sprite->unk_20 = sprite->unk_58;
                    angle = -sprite->unk_58 * (3.141592654 / 180.0);
                    b[0][0] = b[1][1] = cosf(angle);
                    b[0][1] = sinf(angle);
                    b[1][0] = -b[0][1];
                    b[2][0] = b[2][1] = 0.0f;
                    CalcGroupCenter(b, a, mtx[sprite->unk_00]);
                    func_80083748_84348(sprite);
                    if (sprite->unk_116 >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->unk_116;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->unk_114 < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->unk_114;
                    }
                }
                break;
            case 5:
                cur = func_80080698_81298(grp);
                for (i = 0; i < grp->unk_0A; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->unk_2E < 0) {
                        a[0][0] = a[1][1] = 1.0f;
                        a[0][1] = a[1][0] = 0.0f;
                        a[2][0] = sprite->unk_93 + sprite->unk_48;
                        a[2][1] = sprite->unk_94 + sprite->unk_4C;
                        sprite->unk_04 = sprite->unk_48;
                        sprite->unk_08 = sprite->unk_4C;
                        sprite->unk_20 = sprite->unk_58;
                    } else {
                        parent = grp->members[sprite->unk_2E];
                        b[0][0] = b[1][1] = 1.0f;
                        b[0][1] = b[1][0] = 0.0f;
                        b[2][0] = (sprite->unk_93 + sprite->unk_48) * sprite->unk_18;
                        b[2][1] = (sprite->unk_94 + sprite->unk_4C) * sprite->unk_1C;
                        CalcGroupCenter(b, mtx[sprite->unk_2E], a);
                        sprite->unk_04 = (s16)a[2][0];
                        sprite->unk_08 = (s16)a[2][1];
                        sprite->unk_20 = parent->unk_20 + sprite->unk_58;
                    }
                    angle = -sprite->unk_58 * (3.141592654 / 180.0);
                    b[0][0] = b[1][1] = cosf(angle);
                    b[0][1] = sinf(angle);
                    b[1][0] = -b[0][1];
                    b[2][0] = b[2][1] = 0.0f;
                    CalcGroupCenter(b, a, mtx[sprite->unk_00]);
                    func_80083748_84348(sprite);
                    if (sprite->unk_116 >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->unk_116;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->unk_114 < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->unk_114;
                    }
                }
                break;
        }
    }
}

void func_80081378_81F78(void) {
    if (D_800FA5F8_FB1F8[D_800FDBE0_FE7E0] != NULL) {
        func_800271D8_27DD8(D_800FA5F8_FB1F8[D_800FDBE0_FE7E0]);
    }
    if (D_800FD8BC_FE4BC != NULL) {
        D_800FA5F8_FB1F8[D_800FDBE0_FE7E0] = func_80027138_27D38(D_800FD8BC_FE4BC);
    } else {
        D_800FA5F8_FB1F8[D_800FDBE0_FE7E0] = NULL;
    }
    D_801016C0_1022C0 = D_800FA5F8_FB1F8[D_800FDBE0_FE7E0];
}

void SprExec(Gfx **gfx, s32 arg1, s32 arg2) {
    HuSprite *sprite;
    HuSprite *next;
    s8 flag;
    Gfx *dlA;
    Gfx *dlB;

    flag = 0;
    dlA = NULL;
    dlB = NULL;
    D_800FD8BC_FE4BC = NULL;
    SprBegin();
    sprite = GetFirstSprite();
    func_80081378_81F78();
    D_800F9294_F9E94 = func_80027138_27D38(0x4000);
    gSPViewport((*gfx)++, &D_800CD5A0_CE1A0);
    gSPPerspNormalize((*gfx)++, 0x8000);
    gSPMatrix((*gfx)++, osVirtualToPhysical(&D_800ED610_EE210), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPPipeSync((*gfx)++);
    gDPSetTexturePersp((*gfx)++, G_TP_NONE);
    gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
    gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
    gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
    gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
    D_800ED650_EE250 = NULL;
    while (sprite != NULL) {
        if (sprite->unk_24 & 0x4000) {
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
                if (D_800ED650_EE250 == NULL) {
                    D_800ED650_EE250 = *gfx;
                }
            }
            flag = 1;
        }
        SprDisp(gfx, sprite, arg2);
        next = sprite->unk_118;
        sprite->unk_11C = NULL;
        sprite->unk_118 = NULL;
        sprite = next;
    }
    if (flag) {
        gSPEndDisplayList((*gfx)++);
        if (dlA != NULL) {
            gSPBranchList(dlA, *gfx);
        }
    } else if (D_800ED650_EE250 != NULL) {
        gSPEndDisplayList(dlB);
    }
    gDPSetTextureLUT((*gfx)++, G_TT_NONE);
    func_800271D8_27DD8(D_800F9294_F9E94);
    gSPMatrix((*gfx)++, (Mtx *)arg1, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix((*gfx)++, (Mtx *)arg1 + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, ((HuCamera *)arg2)->screenLeft, ((HuCamera *)arg2)->screenTop,
                  ((HuCamera *)arg2)->screenRight, ((HuCamera *)arg2)->screenBottom);
}

void SprLayerHook(Gfx **gfx, Mtx *mtx, HuCamera *cam) {
    if (D_800ED650_EE250 != NULL) {
        gSPViewport((*gfx)++, &D_800CD5A0_CE1A0);
        gSPPerspNormalize((*gfx)++, 0x8000);
        gSPMatrix((*gfx)++, osVirtualToPhysical(&D_800ED610_EE210), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPPipeSync((*gfx)++);
        gDPSetTexturePersp((*gfx)++, G_TP_NONE);
        gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
        gSPSetGeometryMode((*gfx)++, G_ZBUFFER | G_TEXTURE_GEN_LINEAR);
        gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
        gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
        gSPDisplayList((*gfx)++, D_800ED650_EE250);
        gDPSetTextureLUT((*gfx)++, G_TT_NONE);
        gSPMatrix((*gfx)++, mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix((*gfx)++, mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, cam->screenLeft, cam->screenTop, cam->screenRight, cam->screenBottom);
    }
}

void SprPosSet(s16 group, s16 member, s16 x, s16 y) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_48 = x;
    sprite->unk_4C = y;
}

void func_80081B28_82728(s16 group, s16 member, s16 arg2) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_44 = arg2;
}

void TransformPoint(Mtx *m, f32 x, f32 y, f32 z, f32 w, f32 *ox, f32 *oy, f32 *oz, f32 *ow) {
    f32 mf[4][4];

    func_800B30D0_B3CD0((Mtx *)mf, m);
    *ox = x * mf[0][0] + y * mf[1][0] + z * mf[2][0] + mf[3][0];
    *oy = x * mf[0][1] + y * mf[1][1] + z * mf[2][1] + mf[3][1];
    *oz = x * mf[0][2] + y * mf[1][2] + z * mf[2][2] + mf[3][2];
    *ow = x * mf[0][3] + y * mf[1][3] + z * mf[2][3] + mf[3][3];
}

void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprGrp *grp = D_800FA1B0_FADB0[group];
    HuSprite *sprite = grp->members[member];
    HuCamera *c = &D_800C9B80_CA780[cam];
    Mtx persp;
    Mtx lookat;
    u16 perspNorm;
    f32 x1, y1, z1, w1;
    f32 x2, y2, z2, w2;
    s32 depth;
    f32 s;

    func_800A46C0_A52C0(&persp, &perspNorm, c->fov, 4.0f / 3.0f, c->near, c->far, 1.0f);
    func_800A29A0_A35A0(&lookat, c->pos.x, c->pos.y, c->pos.z, c->at.x, c->at.y, c->at.z, c->up.x, c->up.y, c->up.z);
    TransformPoint(&lookat, x, y, z, 1.0f, &x1, &y1, &z1, &w1);
    TransformPoint(&persp, x1, y1, z1, w1, &x2, &y2, &z2, &w2);
    if (w2 != 0.0f) {
        depth = (c->viewports[D_800FFFD6_100BD6].vp.vscale[2] << 5) * z2 / w2 + (c->viewports[D_800FFFD6_100BD6].vp.vtrans[2] << 5);
    } else {
        depth = c->viewports[D_800FFFD6_100BD6].vp.vtrans[2] << 5;
    }
    if (depth < 0) {
        depth = 0;
    } else if (depth > 0x7FC0) {
        depth = 0x7FC0;
    }
    s = func_800B83C0_B8FC0(D_800C9B80_CA780[cam].fov * 0.5) * z1 / func_800B7890_B8490(D_800C9B80_CA780[cam].fov * 0.5);
    D_800ED654_EE254 = (f32)__builtin_fabs(s);
    if (D_800ED654_EE254 != 0.0) {
        sprite->unk_48 = c->viewports[D_800FFFD6_100BD6].vp.vscale[0] / 4.0 * x1 / D_800ED654_EE254 / 1.33333337306976318 + c->viewports[D_800FFFD6_100BD6].vp.vtrans[0] / 4.0;
        sprite->unk_4C = c->viewports[D_800FFFD6_100BD6].vp.vscale[1] / 4.0 * -y1 / D_800ED654_EE254 + c->viewports[D_800FFFD6_100BD6].vp.vtrans[1] / 4.0;
    }
    sprite->unk_44 = depth;
}

void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 arg3, f32 arg4, f32 arg5) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];
    HuCamera *camera = &D_800C9B80_CA780[cam];

    SprPos3DSet(group, member, cam, arg3, arg4, arg5);
    if (D_800ED654_EE254 != 0.0) {
        sprite->unk_60 = camera->viewports[D_800FFFD6_100BD6].vp.vscale[0] / 4.0 / D_800ED654_EE254 / 1.33333337306976318;
        sprite->unk_64 = camera->viewports[D_800FFFD6_100BD6].vp.vscale[1] / 4.0 / D_800ED654_EE254;
    }
}

void SprBankSet(s16 group, s16 member, s32 arg2) {
    D_800FA1B0_FADB0[group]->members[member]->unk_90 = arg2;
}

void SprAnimSet(s16 group, s16 member, s16 arg2, u16 arg3) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->unk_84 = D_800F60B0_F6CB0[arg2];
    if (D_800F60B0_F6CB0[arg2]->unk04 != 0) {
        sprite_ptr->unk_0E = 1;
    }
    sprite_ptr->unk_0C = arg3;
    sprite_ptr->unk_8C = 0.0f;
    sprite_ptr->unk_10 = 1.0f;
    sprite_ptr->unk_8A = 0;
    sprite_ptr->unk_88 = 0;
    sprite_ptr->unk_90 = 0;
    RestoreAnimState(sprite_ptr);
}

void func_8008221C_82E1C(s16 group, s16 member, f32 arg2) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->unk_10 = arg2;
    RestoreAnimState(sprite_ptr);
}

void func_8008225C_82E5C(s16 group, s16 member, s32 arg2) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->unk_88 &= 0x7F;
    sprite_ptr->unk_0E = arg2;
    RestoreAnimState(sprite_ptr);
}

void func_800822A8_82EA8(s16 group, s16 member, u16 arg2, s32 arg3) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_88 &= 0x7F;
    sprite->unk_0C = arg2;
    sprite->unk_8A = arg3;
    sprite->unk_8C = 0;
    RestoreAnimState(sprite);
}

HuSprite_Unk84_Struct *SprAnimGet(s16 arg0) {
    return D_800F60B0_F6CB0[arg0];
}

u8 func_80082314_82F14(s16 group, s16 member) {
    return D_800FA1B0_FADB0[group]->members[member]->unk_88;
}

void SprScaleSet(s16 group, s16 member, f32 x, f32 y) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_50 = x;
    sprite->unk_54 = y;
    sprite->unk_60 = sprite->unk_64 = 1.0f;
}

void SprPrioSet(s16 group, s16 member, u16 arg2) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->prio = arg2;
}

void SprRotSet(s16 group, s16 member, f32 arg2) {
    D_800FA1B0_FADB0[group]->members[member]->unk_58 = arg2;
}

void SprAttrReset(s16 group, s16 member, s32 attr) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_5C &= ~attr;
    sprite->unk_24 = sprite->unk_5C;
}

void SprAttrSet(s16 group, s16 member, s32 attr) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_5C |= attr;
    sprite->unk_24 = sprite->unk_5C;
}

void func_80082450_83050(s16 group, s16 member, u8 r, u8 g, u8 b) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->unk_28[0] = r;
    sprite_ptr->unk_28[1] = g;
    sprite_ptr->unk_28[2] = b;
}

void func_80082488_83088(s16 group, s16 member, u16 arg2) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->unk_2C = arg2;
}

void func_800824B4_830B4(s16 group, s16 member, u8 arg2, u8 arg3, u8 arg4, u16 arg5) {
    HuSprite *sprite_ptr = D_800FA1B0_FADB0[group]->members[member];

    sprite_ptr->unk_28[0] = arg2;
    sprite_ptr->unk_28[1] = arg3;
    sprite_ptr->unk_28[2] = arg4;
    sprite_ptr->unk_2C = arg5;
}

void func_800824F4_830F4(s16 group, s16 member, s16 arg2) {
    D_800FA1B0_FADB0[group]->members[member]->unk_2E = arg2;
}

void func_80082520_83120(s16 group, s16 member, u8 arg2, u8 arg3) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_93 = arg2;
    sprite->unk_94 = arg3;
}

HuSprite *func_80082550_83150(s16 group, s16 member) {
    return D_800FA1B0_FADB0[group]->members[member];
}

void func_80082578_83178(s16 group, s16 member, u16 arg2, u16 arg3, u16 arg4, u16 arg5) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_3C = arg2;
    sprite->unk_3E = arg3;
    sprite->unk_40 = arg4;
    sprite->unk_42 = arg5;
}

void func_800825B8_831B8(s16 group, s16 member, s32 arg2, s32 arg3) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_30.i = arg2;
    sprite->unk_34.i = arg3;
}

void func_800825E8_831E8(s16 group, s16 member, u16 arg2, u16 arg3) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];

    sprite->unk_38 = arg2;
    sprite->unk_3A = arg3;
}

void SprAnimInit(void) {
    s16 i;

    D_800F8F88_F9B88 = 0;
    for (i = 0; i < 0x100; i++) {
        D_800F60B0_F6CB0[i] = NULL;
    }
}

void SprAnimKill(s16 arg0) {
    HuSprite_Unk84_Struct *desc = D_800F60B0_F6CB0[arg0];
    s16 i;

    if (desc->unk04 != NULL) {
        HuSprCelAnm *cel = *desc->unk04;
        if (cel != NULL) {
            for (i = 0; i < desc->unk12; i++) {
                func_800271D8_27DD8(cel->unk04);
                cel++;
            }
        }
        func_800271D8_27DD8(*desc->unk04);
        func_800271D8_27DD8(desc->unk04);
    }
    func_80027340_27F40(desc->unk0C);
    {
        HuSprite_Unk84_Unk00_Struct *cel = desc->unk00;
        for (i = 0; i < desc->unk10; i++) {
            func_80027340_27F40(cel->unk00);
            cel++;
        }
    }
    func_800271D8_27DD8(desc->unk00);
    func_800271D8_27DD8(desc);
    D_800F60B0_F6CB0[arg0] = NULL;
    D_800F8F88_F9B88--;
}

void SprAnimKillAll(void) {
    s16 i;

    for (i = 0; i < 0x100; i++) {
        if (D_800F60B0_F6CB0[i] != NULL) {
            SprAnimKill(i);
        }
    }
}

s16 SprAnimRead(void *arg0) {
    HuSprCelFrame *frames[0x100];
    HuSprite_Unk84_Struct *desc;
    HuSprite_Unk84_Unk00_Struct *image;
    HuSprCelAnm **animations;
    HuSprCelAnm *animation;
    HuSprCelFrame *frame;
    HuSprFileHeader *header = arg0;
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

    for (i = 0; i < 0x100 && D_800F60B0_F6CB0[i] != NULL; i++) {
    }
    if (i == 0x100) {
        return -1;
    }
    slot = i;
    desc = func_80027138_27D38(sizeof(*desc));
    if (desc == NULL) {
        return -1;
    }
    fileImage = (HuSprFileImage *)((u8 *)header + HUSPR_READ32(header->images));
    animationOffsets = (u8(*)[4])((u8 *)header + HUSPR_READ32(header->animations));
    pixels = (u8 *)header + HUSPR_READ32(header->pixels);
    palette = (u8 *)header + HUSPR_READ32(header->palette);
    desc->unk10 = HUSPR_READ16(header->imageCount);
    desc->unk12 = HUSPR_READ16(header->animationCount);
    desc->unk14 = HUSPR_READ16(header->width);
    desc->unk16 = HUSPR_READ16(header->height);
    desc->unk18 = HUSPR_READ16(header->pixelBits);
    desc->unk1A = header->paletteCount;
    // A zero palette count represents 256 colors for 8-bit images.
    if (desc->unk18 == 8 && desc->unk1A == 0) {
        desc->unk1A = 0x100;
    }
    desc->unk00 = NULL;
    desc->unk04 = NULL;
    desc->unk08 = NULL;
    desc->unk0C = NULL;
    D_800F60B0_F6CB0[slot] = desc;
    D_800F8F88_F9B88++;
    image = func_80027138_27D38(desc->unk10 * sizeof(*image));
    if (image != NULL) {
        desc->unk00 = image;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->unk10; i++) {
        image->unk04 = HUSPR_READ16(fileImage->width);
        image->unk06 = HUSPR_READ16(fileImage->height);
        image->unk08 = HUSPR_READ16(fileImage->centerX);
        image->unk0A = HUSPR_READ16(fileImage->centerY);
        size = image->unk04 * image->unk06 * (desc->unk18 & 0x7FFF) / 8;
        image->unk00 = func_80027138_27D38(size);
        if (image->unk00 == NULL) {
            desc->unk10 = i;
            SprAnimKill(slot);
            return -1;
        }
        for (j = 0; j < size; j++) {
            ((u8 *)image->unk00)[j] = *pixels++;
        }
        fileImage++;
        if (i == 0) {
            desc->unk08 = image->unk00;
        }
        image++;
    }
    if (desc->unk1A != 0) {
        dest = func_80027138_27D38(desc->unk1A * 2);
        if (dest != NULL) {
            desc->unk0C = dest;
        } else {
            SprAnimKill(slot);
            return -1;
        }
        for (i = 0; i < desc->unk1A; i++) {
            *dest++ = palette[i * 2];
            *dest++ = palette[i * 2 + 1];
        }
    }
    if (desc->unk12 == 0) {
        return slot;
    }
    animations = func_80027138_27D38(desc->unk12 * (s32)sizeof(*animations));
    if (animations != NULL) {
        desc->unk04 = animations;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    animation = func_80027138_27D38(desc->unk12 * (s32)sizeof(*animation));
    if (animation == NULL) {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->unk12; i++) {
        // The original loader scales this index by the record size twice.
        animations[i] = &animation[i * sizeof(*animation)];
    }
    for (k = 0; k < desc->unk12; k++) {
        src = (u8 *)header + HUSPR_READ32(animationOffsets[k]);
        animation->unk00 = HUSPR_READ16(src);
        src += 2;
        frames[k] = func_80027138_27D38(animation->unk00 * sizeof(*frame));
        if (frames[k] == NULL) {
            desc->unk12 = k;
            SprAnimKill(slot);
            return -1;
        }
        animation->unk04 = frames[k];
        frame = frames[k];
        for (i = 0; i < animation->unk00; i++) {
            frame->unk00 = HUSPR_READ16(((HuSprFileFrame *)src)->image);
            frame->unk02 = HUSPR_READ16(((HuSprFileFrame *)src)->duration);
            frame->unk04 = ((HuSprFileFrame *)src)->unk04;
            frame->unk05 = ((HuSprFileFrame *)src)->unk05;
            frame->unk06 = ((HuSprFileFrame *)src)->unk06;
            src += sizeof(HuSprFileFrame);
            frame++;
        }
        animation++;
    }
    return slot;
}

s32 SprAnimMake(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    HuSprite_Unk84_Struct *desc;
    HuSprite_Unk84_Unk00_Struct *cel;
    s16 i;
    s16 slot;

    for (i = 0; i < 0x100 && D_800F60B0_F6CB0[i] != NULL; i++) {
    }
    if (i == 0x100) {
        return -1;
    }
    slot = i;
    desc = func_80027138_27D38(0x1C);
    if (desc == NULL) {
        return -1;
    }
    desc->unk10 = arg4;
    desc->unk12 = 0;
    desc->unk14 = arg0;
    desc->unk16 = arg1 * arg4;
    desc->unk18 = arg2;
    desc->unk1A = arg3;
    desc->unk00 = NULL;
    desc->unk04 = 0;
    desc->unk08 = NULL;
    desc->unk0C = NULL;
    D_800F60B0_F6CB0[slot] = desc;
    D_800F8F88_F9B88++;
    cel = func_80027138_27D38(desc->unk10 * 0xC);
    if (cel != NULL) {
        desc->unk00 = cel;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->unk10; i++) {
        s32 size;

        cel->unk04 = arg0;
        cel->unk06 = arg1;
        cel->unk08 = arg0 >> 1;
        cel->unk0A = arg1 >> 1;
        size = cel->unk04 * cel->unk06 * (desc->unk18 & 0x7FFF);
        cel->unk00 = func_80027138_27D38(size / 8);
        if (cel->unk00 == NULL) {
            desc->unk10 = i;
            SprAnimKill(slot);
            return -1;
        }
        if (i == 0) {
            desc->unk08 = cel->unk00;
        }
        cel++;
    }
    if (desc->unk1A != 0) {
        void *pal = func_80027138_27D38(desc->unk1A * 2);

        if (pal != NULL) {
            desc->unk0C = pal;
        } else {
            SprAnimKill(slot);
            return -1;
        }
    }
    return slot;
}

void func_80082FE4_83BE4(HuSprAnm *arg0, s16 arg1, u16 arg2, u16 arg3) {
    InitAnimState(arg0);
    arg0->unk06 = arg3;
    arg0->unk08 = arg2;
    arg0->unk00 = SprAnimGet(arg1);
}

s16 func_80083044_83C44(void *arg0, HuSprAnm *arg1, u16 arg2, u16 arg3) {
    s16 temp = SprAnimRead(arg0);

    func_80082FE4_83BE4(arg1, temp, arg2, arg3);
    return temp;
}

HuSprite_Unk84_Unk00_Struct *SprAnimBmpDirectGet(HuSprite_Unk84_Struct **arg0, u16 arg1) {
    return &(*arg0)->unk00[arg1];
}

HuSprite_Unk84_Unk00_Struct *SprAnimBmpGet(s16 arg0, u16 arg1) {
    return &D_800F60B0_F6CB0[arg0]->unk00[arg1];
}

HuSprite_Unk84_Unk00_Struct *func_800830F8_83CF8(HuSprAnm *arg0) {
    return &arg0->unk00->unk00[arg0->unk14];
}

void *SprAnimBmpDataDirectGet(HuSprite_Unk84_Struct **arg0, u16 arg1) {
    HuSprite_Unk84_Unk00_Struct *entry = &(*arg0)->unk00[arg1];

    return entry->unk00;
}

void *SprAnimBmpDataGet(s16 arg0, u16 arg1) {
    HuSprite_Unk84_Unk00_Struct *entry = &D_800F60B0_F6CB0[arg0]->unk00[arg1];

    return entry->unk00;
}

void func_80083170_83D70(HuSprite_Unk84_Struct **arg0, u16 arg1, void *arg2) {
    HuSprite_Unk84_Unk00_Struct *entry = &(*arg0)->unk00[arg1];

    func_80027340_27F40(entry->unk00);
    entry->unk00 = arg2;
}

void func_800831C0_83DC0(s16 arg0, u16 arg1, void *arg2) {
    HuSprite_Unk84_Unk00_Struct *entry = &D_800F60B0_F6CB0[arg0]->unk00[arg1];

    func_80027340_27F40(entry->unk00);
    entry->unk00 = arg2;
}

void *func_80083220_83E20(HuSprAnm *arg0) {
    HuSprite_Unk84_Unk00_Struct *entry = &arg0->unk00->unk00[arg0->unk14];

    return entry->unk00;
}

void *SprAnimBmpPalDirectGet(HuSprite_Unk84_Struct **arg0) {
    return (*arg0)->unk0C;
}

void *SprAnimBmpPalGet(s16 arg0) {
    return D_800F60B0_F6CB0[arg0]->unk0C;
}

void func_8008326C_83E6C(HuSprite_Unk84_Struct **arg0, void *arg1) {
    func_80027340_27F40((*arg0)->unk0C);
    (*arg0)->unk0C = arg1;
}

void func_800832AC_83EAC(s16 arg0, void *arg1) {
    func_80027340_27F40(D_800F60B0_F6CB0[arg0]->unk0C);
    D_800F60B0_F6CB0[arg0]->unk0C = arg1;
}

s16 func_800832FC_83EFC(HuSprAnm *arg0) {
    HuSprite_Unk84_Struct *desc = arg0->unk00;

    if (desc == NULL) {
        return -1;
    }
    if (arg0->unk06 == 1) {
        HuSprCelAnm *cel;
        HuSprCelFrame *frame;

        if (desc->unk04 == NULL) {
            return 0;
        }
        cel = &(*desc->unk04)[arg0->unk08];
        frame = &cel->unk04[arg0->unk0A];
        arg0->unk14 = frame->unk00;
        arg0->unk17 = frame->unk04;
        arg0->unk18 = frame->unk05;
        arg0->unk16 = frame->unk06;
    } else if (arg0->unk06 >= 2) {
        if (arg0->unk06 < 4) {
            arg0->unk14 = arg0->unk0A;
        }
    }
    return 0;
}

void AnimateSprite(HuSprAnm *anm) {
    HuSprite_Unk84_Struct *desc = anm->unk00;
    HuSprCelAnm *cel;
    HuSprCelFrame *frame;
    s16 old;

    if (desc != NULL) {
        anm->unk04 &= 0x80;
        switch (anm->unk06) {
            case 0:
                break;
            case 1:
                if (desc->unk04 != NULL) {
                    cel = &(*desc->unk04)[anm->unk08];
                    frame = &cel->unk04[anm->unk0A];
                    anm->unk0C += anm->unk10;
                    if ((s16)anm->unk0C > (s16)frame->unk02) {
                        anm->unk0C = 0.0f;
                        anm->unk0A++;
                        anm->unk04 |= 4;
                        if (anm->unk0A >= cel->unk00) {
                            anm->unk06 = 0;
                            anm->unk04 |= 2;
                        } else if ((s16)cel->unk04[anm->unk0A].unk02 < 0) {
                            anm->unk0A = 0;
                            anm->unk04 |= 8;
                        }
                    }
                    anm->unk14 = frame->unk00;
                    anm->unk17 = frame->unk04;
                    anm->unk18 = frame->unk05;
                    anm->unk16 = frame->unk06;
                    anm->unk04 |= 1;
                }
                break;
            case 2:
                old = anm->unk0A;
                anm->unk0C += anm->unk10;
                anm->unk0A = (s32)anm->unk0C + anm->unk0A;
                if (anm->unk0A != old) {
                    anm->unk0C -= anm->unk0A - old;
                    anm->unk04 |= 4;
                }
                if (anm->unk0A >= anm->unk00->unk10) {
                    anm->unk0A = 0;
                    anm->unk0C = 0.0f;
                    anm->unk04 |= 8;
                }
                anm->unk14 = anm->unk0A;
                anm->unk04 |= 1;
                break;
            case 3:
                old = anm->unk0A;
                anm->unk0C += anm->unk10;
                anm->unk0A = (s32)anm->unk0C + anm->unk0A;
                if (anm->unk0A != old) {
                    anm->unk0C -= anm->unk0A - old;
                    anm->unk04 |= 8;
                }
                if (anm->unk0A < 0 || anm->unk0A >= anm->unk00->unk10) {
                    anm->unk0A = (anm->unk10 < 0.0f) ? 1 : anm->unk00->unk10 - 2;
                    anm->unk0C = 0.0f;
                    anm->unk10 = -anm->unk10;
                    anm->unk04 |= 8;
                }
                anm->unk14 = anm->unk0A;
                anm->unk04 |= 1;
                break;
        }
    }
}

void SprFinish(HuSprite *sprite) {
    HuSprAnm *anm = &sprite->unk_68;

    RestoreAnimState(sprite);
    if (!(sprite->unk_68.unk04 & 0x80)) {
        if (func_800832FC_83EFC(anm) == 0) {
            sprite->unk_68.unk04 |= 0x80;
        }
    } else {
        if (D_800FDC9C_FE89C == 0 || (sprite->unk_24 & 0x1000000)) {
            AnimateSprite(anm);
        }
    }
    sprite->unk_88 = anm->unk04;
    sprite->unk_0E = (u16)anm->unk06;
    sprite->unk_90 = (u16)anm->unk14;
    sprite->unk_93 = anm->unk17;
    sprite->unk_94 = anm->unk18;
    sprite->unk_92 = anm->unk16;
    sprite->unk_8A = (u16)anm->unk0A;
    sprite->unk_8C = anm->unk0C;
    sprite->unk_10 = anm->unk10;
    sprite->unk_18 = sprite->unk_50 * sprite->unk_60;
    sprite->unk_1C = sprite->unk_54 * sprite->unk_64;
    if (sprite->unk_98 != NULL) {
        func_800841B8_84DB8(&sprite->unk_98);
    }
}

void func_80083748_84348(HuSprite *sprite) {
    HuSprite_Unk84_Unk00_Struct *tex;
    s32 shift;
    s32 siz;
    s32 w;
    u32 rows;
    u32 n;
    u32 diff;

    siz = 0;
    shift = 0;
    sprite->unk_24 = (u8)sprite->unk_92 ^ sprite->unk_5C;
    if (sprite->unk_84 == NULL || (sprite->unk_24 & 0x8000)) {
        return;
    }
    if (__builtin_fabs(func_800B0D98_B1998(sprite->unk_20, 360.0)) > 0.1f || (sprite->unk_24 & 0x3C0C00) || (sprite->unk_24 & 0x30000) == 0x30000 || (sprite->unk_24 & 0x20000000)) {
        tex = &sprite->unk_84->unk00[sprite->unk_90];
        switch (sprite->unk_84->unk18 & 0x7FFF) {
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
        w = ((tex->unk04 << shift) >> 4 << 4) >> shift;
        if (w < tex->unk04) {
            w += 16 >> shift;
        }
        switch (siz) {
            case 2:
                if ((0x1000 >> shift) >= tex->unk06 * w) {
                    rows = tex->unk06;
                } else {
                    rows = (0x1000 >> shift) / w;
                }
                break;
            case 4:
                rows = tex->unk06;
                if (tex->unk06 * w > 0x1000) {
                    rows = 0x1000 / w;
                }
                break;
            default:
                if ((0x2000 >> shift) >= tex->unk06 * w) {
                    rows = tex->unk06;
                } else {
                    rows = (0x2000 >> shift) / w;
                }
                break;
        }
        n = tex->unk06 / rows;
        sprite->unk_24 |= 0x40000000;
        if (!(sprite->unk_24 & 0x8000000)) {
            D_800FD8BC_FE4BC += !(sprite->unk_24 & 0x2000) ? (n + 2) * 32 : (n + 2) * 64;
        } else {
            diff = sprite->unk_24 ^ sprite->unk_200;
            if (sprite->unk_124 == NULL || (diff & 0x40000000)) {
                sprite->unk_24 |= 0x10000000;
            }
            if (sprite->unk_24 & 0x10000000) {
                if (sprite->unk_128[sprite->unk_120] != NULL) {
                    func_800271D8_27DD8(sprite->unk_128[sprite->unk_120]);
                    func_800271D8_27DD8(sprite->unk_134[sprite->unk_120]);
                    sprite->unk_128[sprite->unk_120] = NULL;
                    sprite->unk_134[sprite->unk_120] = NULL;
                }
                sprite->unk_134[sprite->unk_120] = func_80027138_27D38(!(sprite->unk_24 & 0x2000) ? (n + 2) * 32 : (n + 2) * 64);
            }
        }
    } else {
        sprite->unk_24 &= ~0x40000000;
        if (sprite->unk_24 & 0x8000000) {
            diff = sprite->unk_24 ^ sprite->unk_200;
            if (sprite->unk_124 == NULL || (diff & 0x40000000)) {
                sprite->unk_24 |= 0x10000000;
            }
            if ((sprite->unk_24 & 0x10000000) && sprite->unk_128[sprite->unk_120] != NULL) {
                func_800271D8_27DD8(sprite->unk_128[sprite->unk_120]);
                func_800271D8_27DD8(sprite->unk_134[sprite->unk_120]);
                sprite->unk_128[sprite->unk_120] = NULL;
                sprite->unk_134[sprite->unk_120] = NULL;
            }
        }
    }
    sprite->unk_200 = sprite->unk_24;
}

void func_80083B9C_8479C(void) {
    s16 i;

    SprClose();
    SprAnimKillAll();
    func_80084148_84D48();
    for (i = 0; i < 3; i++) {
        if (D_800FA5F8_FB1F8[i] != NULL) {
            func_800271D8_27DD8(D_800FA5F8_FB1F8[i]);
        }
    }
}

void func_80083C18_84818(void) {
    f32 sp10[4][4];
    f32 sp50[4][4];
    f32 sp90[4][4];

    func_800B0D98_B1998(0.0, 0.0);
    func_800A5140_A5D40(sp10, 0.0f, 0.0f, 0.0f);
    func_800A3F10_A4B10(sp50, sp90, sp50);
}

u16 func_80083C64_84864(u8 **arg0) {
    u8 *p = *arg0;
    u16 val = (p[0] << 8) + p[1];

    *arg0 = p + 2;
    return val;
}

u32 func_80083C88_84888(u8 **arg0) {
    u8 *p = *arg0;
    u32 val = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];

    *arg0 = p + 4;
    return val;
}

void func_80083CC0_848C0(void) {
    s16 i;

    D_80101630_102230 = 0;
    for (i = 0; i < 0x100; i++) {
        D_800FCEA0_FDAA0[i] = NULL;
    }
}

s16 func_80083D08_84908(u8 *data) {
    u8 *base = data;
    u8 *p;
    HuSprAnmDesc *desc;
    HuSprAnmEntry *grp;
    UnkSprAnmSub *sub;
    UnkSprAnmKey *key;
    s32 slot;
    s32 i, j, k;

    for (k = 0; k < 0x100; k++) {
        if (D_800FCEA0_FDAA0[k] == NULL) {
            break;
        }
    }
    if (k == 0x100) {
        return -1;
    }
    slot = k;
    desc = func_80027138_27D38(sizeof(HuSprAnmDesc));
    desc->unk00 = func_80083C64_84864(&data);
    desc->unk02 = func_80083C64_84864(&data);
    desc->unk04 = func_80027138_27D38(desc->unk02 * 4);
    for (i = 0; i < desc->unk02; i++) {
        desc->unk04[i] = grp = func_80027138_27D38(sizeof(HuSprAnmEntry));
        p = base + func_80083C88_84888(&data);
        grp->unk00 = func_80083C64_84864(&p);
        if (grp->unk00 != 0) {
            grp->unk02 = func_80083C64_84864(&p);
            grp->unk04 = func_80027138_27D38(grp->unk02 * 4);
            for (j = 0; j < grp->unk02; j++) {
                sub = func_80027138_27D38(sizeof(UnkSprAnmSub));
                grp->unk04[j] = (HuSprAnmEntry *)sub;
                sub->unk00 = func_80083C64_84864(&p);
                key = func_80027138_27D38(grp->unk00 * 4);
                sub->unk04 = key;
                for (k = 0; k < grp->unk00; k++, key++) {
                    key->unk00 = func_80083C64_84864(&p);
                    key->unk02 = func_80083C64_84864(&p);
                }
            }
        }
    }
    desc->unk08 = func_80083C64_84864(&data);
    desc->unk0C = func_80027138_27D38(desc->unk08 * 2);
    for (k = 0; k < desc->unk08; k++) {
        ((u16 *)desc->unk0C)[k] = func_80083C64_84864(&data);
    }
    D_800FCEA0_FDAA0[slot] = desc;
    D_80101630_102230++;
    return slot;
}

void func_80083F70_84B70(s16 arg0) {
    HuSprAnmDesc *desc = D_800FCEA0_FDAA0[arg0];
    s32 i;

    for (i = 0; i < desc->unk02; i++) {
        HuSprAnmEntry *group = desc->unk04[i];

        if (group->unk00 != 0) {
            s32 j;

            for (j = 0; j < group->unk02; j++) {
                HuSprAnmEntry *cel = group->unk04[j];

                func_800271D8_27DD8(cel->unk04);
                func_800271D8_27DD8(cel);
            }
            func_800271D8_27DD8(group->unk04);
        }
        func_800271D8_27DD8(group);
    }
    func_800271D8_27DD8(desc->unk04);
    func_800271D8_27DD8(desc->unk0C);
    func_800271D8_27DD8(desc);
    D_800FCEA0_FDAA0[arg0] = NULL;
    D_80101630_102230--;
}

void func_80084098_84C98(s16 group, s16 member, s16 arg2) {
    HuSprite *sprite = D_800FA1B0_FADB0[group]->members[member];
    s32 i;

    sprite->unk_98 = D_800FCEA0_FDAA0[arg2];
    sprite->unk_FC.f = 1.0f;
    for (i = 0; i < 0x10; i++) {
        sprite->unk_9C[i] = 0xFFFF;
        sprite->unk_BC[i] = 0;
    }
    sprite->unk_104 = 0;
}

void func_8008411C_84D1C(s16 group, s16 member, s32 arg2) {
    D_800FA1B0_FADB0[group]->members[member]->unk_FC.i = arg2;
}

void func_80084148_84D48(void) {
    s16 i;

    for (i = 0; i < 0x100; i++) {
        if (D_800FCEA0_FDAA0[i] != NULL) {
            func_80083F70_84B70(i);
        }
    }
}

void func_800841B8_84DB8(HuSprAnmDesc **arg0) {
    UnkSprPalWork *work = (UnkSprPalWork *)arg0;
    UnkSprPalDesc *desc;
    UnkSprPalGrp *grp;
    UnkSprAnmKey *key;
    s32 changed;
    s32 i;
    s32 j;
    s32 t;
    UnkSprPalCel *cel;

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
            work->buf[work->bufNo] = func_80027138_27D38(desc->palNum * 2);
        }
        work->cur = work->buf[work->bufNo];
        bcopy(desc->pal, work->cur, desc->palNum * 2);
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
                work->cur[key->unk00] = key->unk02;
                key++;
            }
        }
    }
}
