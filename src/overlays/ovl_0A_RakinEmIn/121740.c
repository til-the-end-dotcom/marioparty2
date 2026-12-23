#include "common.h"
#include "game/mgactor.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/data.h"

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct RakeStand {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec center;
    /* 0x18 */ Vec side[2];
    /* 0x30 */ Vec rakePos;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ s16 target[4];
} RakeStand; // sizeof 0x48

typedef struct RakeTarget {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 hitNo;
    /* 0x04 */ f32 dist;
    /* 0x08 */ f32 angle;
} RakeTarget; // sizeof 0xC

typedef struct RakeScore {
    /* 0x00 */ u16 score;
    /* 0x02 */ u16 shown;
    /* 0x04 */ u16 anim;
    /* 0x08 */ f32 angle;
} RakeScore; // sizeof 0xC

typedef struct RakeSpritePos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} RakeSpritePos;

typedef struct RakeComRate {
    u16 value[4];
} RakeComRate;

#define MODEL(id) D_800FC834_FD434[id]

#define PLUS_X(value, angle, dist) ((value) + func_800B80D0_B8CD0(angle) * (dist))

#define PLUS_Z(value, angle, dist) ((value) + func_800B75D0_B81D0(angle) * (dist))

#define SET_VEC(dst, src) \
    (dst).x = (src).x; \
    (dst).y = (src).y; \
    (dst).z = (src).z

extern omObjData *D_80107AC0_126A00_RakinEmIn;
extern omObjData *D_80107370_1262B0_RakinEmIn;
extern UnkActor D_801073B8_1262F8_RakinEmIn[];
extern UnkActor D_80107520_126460_RakinEmIn[];

void func_801069D8_125918_RakinEmIn(void);
void func_801065BC_1254FC_RakinEmIn(void);
void func_801065E0_125520_RakinEmIn(omObjData *obj);
void func_801033B0_1222F0_RakinEmIn(omObjData *obj);
void func_80106164_1250A4_RakinEmIn(omObjData *obj);
void func_80103BB0_122AF0_RakinEmIn(omObjData *obj);
void func_801051D8_124118_RakinEmIn(omObjData *obj);
void func_80105E98_124DD8_RakinEmIn(omObjData *obj);
void func_80106920_125860_RakinEmIn(omObjData *obj);

extern RakeStand D_80106CC0_125C00_RakinEmIn[];
extern Vec D_80106DEC_125D2C_RakinEmIn[];
extern u16 D_80106F14_125E54_RakinEmIn[];
extern RakeSpritePos D_80106F1C_125E5C_RakinEmIn[];
extern s32 D_80106F5C_125E9C_RakinEmIn[];
extern s32 D_80106F74_125EB4_RakinEmIn;
extern s16 D_80106F90_125ED0_RakinEmIn;
extern u16 D_801070A0_125FE0_RakinEmIn;
extern s16 D_801070A2_125FE2_RakinEmIn;
extern s16 D_801070A4_125FE4_RakinEmIn;
extern u64 D_801070B0_125FF0_RakinEmIn;
extern RakeTarget D_801070B8_125FF8_RakinEmIn[];
extern u8 D_801071A8_1260E8_RakinEmIn;
extern u8 D_801071A9_1260E9_RakinEmIn;
extern u8 D_801071AA_1260EA_RakinEmIn;
extern u8 D_801071AB_1260EB_RakinEmIn;
extern u8 D_801071AC_1260EC_RakinEmIn;
extern RakeScore D_801071B0_1260F0_RakinEmIn[];
extern s16 D_801071E0_126120_RakinEmIn[];
extern UnkActor D_80107250_126190_RakinEmIn[];
void func_80106C10_125B50_RakinEmIn(void);
void func_80106C94_125BD4_RakinEmIn(void);
f64 func_800B80D0_B8CD0(f64 angle);
void func_801036F4_122634_RakinEmIn(void);
void func_8010378C_1226CC_RakinEmIn(omObjData *obj);
void func_80103F9C_122EDC_RakinEmIn(omObjData *obj);
void func_801055F4_124534_RakinEmIn(omObjData *obj);
void func_8003E4F4_3F0F4(s16 anim, s32 arg1, s32 arg2);

extern u16 D_80106DE0_125D20_RakinEmIn[];
extern u16 D_80106F78_125EB8_RakinEmIn[][2];
extern f32 D_801070A8_125FE8_RakinEmIn;
extern f32 D_801070AC_125FEC_RakinEmIn;
f64 func_800B75D0_B81D0(f64 angle);
void func_8000C024_CC24(omObjData *obj, u8 index, s8 value);
s32 func_8003D8F0_3E4F0(HmfData *hmf, void *data, s32 arg2, char *name);
void func_800798F8_7A4F8(s32 seNo, s32 pan);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);
void func_80104BCC_123B0C_RakinEmIn(omObjData *obj);

extern u16 D_80106F0C_125E4C_RakinEmIn[];

void func_801030E4_122024_RakinEmIn(omObjData *obj);

void func_80102800_121740_RakinEmIn(void) {
    func_801069D8_125918_RakinEmIn();
}

void func_8010281C_12175C_RakinEmIn(u8 player) {
    D_800F9D24_FA924[gPlayers[player].port] = 0;
    D_8010163C_10223C[gPlayers[player].port] = 0;
    D_800F870C_F930C[gPlayers[player].port] = 0;
    D_800FDC94_FE894[gPlayers[player].port] = 0;
}

u8 func_801028A0_1217E0_RakinEmIn(u8 num, u64 *used) {
    u8 count = num;
    u8 i = count;
    u8 no;
    u64 bits;

    for (bits = *used; bits != 0; bits >>= 1) {
        if (bits & 1) {
            i--;
        }
    }
    no = rand8() % i;
    bits = *used;
    for (i = 0; i < count; bits >>= 1, i++) {
        if (bits & 1) {
            continue;
        }
        if (no-- == 0) {
            break;
        }
    }
    i = (i < count) ? i : 0;
    *used |= 1 << i;
    return i;
}

f32 func_801029F0_121930_RakinEmIn(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

void func_80102B40_121A80_RakinEmIn(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = func_800B1820_B2420(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f || d.z != 0.0f) {
            yaw = func_801029F0_121930_RakinEmIn(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f || d.y != 0.0f) {
            pitch = func_801029F0_121930_RakinEmIn(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = func_800B1820_B2420(d.y * d.y + len * len);
    out->x = len;
    out->y = pitch;
    out->z = yaw;
}

f32 func_80102EB4_121DF4_RakinEmIn(f32 angle, f32 delta) {
    angle += delta;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

void func_80102F0C_121E4C_RakinEmIn(void) {
    s32 i;

    if (D_80106F74_125EB4_RakinEmIn == 0) {
        D_80106F74_125EB4_RakinEmIn = 1;
        for (i = 0; i < 2; i++) {
            func_800202DC_20EDC(i, 24.287f, 80.0f, 8000.0f);
            D_800F94A8_FA0A8[i] = 2560.929f;
            D_80102770_103370[i].x = 324.783f;
            D_80102770_103370[i].y = 0.0f;
            D_80102770_103370[i].z = 0.0f;
            D_801013B0_101FB0[i].x = 0.0f;
            D_801013B0_101FB0[i].y = 83.450005f;
            D_801013B0_101FB0[i].z = 61.75f;
        }
    }
}

void func_8010302C_121F6C_RakinEmIn(UnkActor *actor, s16 no, u16 anim, u16 x, u16 y) {
    D_801071E0_126120_RakinEmIn[(u16)(no + 10)] = anim;
    SprAnimSet(actor->unk04, no, anim, 0);
    SprAttrSet(actor->unk04, no, 0x1000);
    SprPosSet(actor->unk04, no, x, y);
    SprPrioSet(actor->unk04, no, 0xFFF4);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_0A_RakinEmIn/121740", func_801030E4_122024_RakinEmIn);

void func_801033B0_1222F0_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[30];
    s16 anim;
    s16 no;
    s16 i;

    func_800B0EF0_B1AF0(D_801071B0_1260F0_RakinEmIn, 0, sizeof(RakeScore) * 4);
    actor->unk04 = SprCreate(24, 0);
    for (i = 0; i < 4; i++) {
        anim = func_8001A2F8_1AEF8(D_80106F5C_125E9C_RakinEmIn[gPlayers[i].character]);
        func_8010302C_121F6C_RakinEmIn(actor, i, anim, D_80106F1C_125E5C_RakinEmIn[i].x, D_80106F1C_125E5C_RakinEmIn[i].y);
    }
    anim = func_8001A2F8_1AEF8(0x17000F);
    for (; i < 8; i++) {
        func_8010302C_121F6C_RakinEmIn(actor, i, anim, D_80106F1C_125E5C_RakinEmIn[i].x, D_80106F1C_125E5C_RakinEmIn[i].y);
    }
    anim = func_8001A2F8_1AEF8(0x170010);
    for (; i < 12; i++) {
        func_8010302C_121F6C_RakinEmIn(actor, i, anim, D_80106F1C_125E5C_RakinEmIn[i].x, D_80106F1C_125E5C_RakinEmIn[i].y);
    }
    anim = func_8001A2F8_1AEF8(0x43);
    for (no = i; no < 16; no++) {
        func_8010302C_121F6C_RakinEmIn(actor, i++, anim, D_80106F1C_125E5C_RakinEmIn[no].x, D_80106F1C_125E5C_RakinEmIn[no].y);
        func_8010302C_121F6C_RakinEmIn(actor, i, anim, D_80106F1C_125E5C_RakinEmIn[no].x + 12, D_80106F1C_125E5C_RakinEmIn[no].y);
        SprAttrSet(actor->unk04, i++, 0x8000);
        func_8010302C_121F6C_RakinEmIn(actor, i, anim, D_80106F1C_125E5C_RakinEmIn[no].x + 24, D_80106F1C_125E5C_RakinEmIn[no].y);
        SprAttrSet(actor->unk04, i++, 0x8000);
    }
    obj->func = func_801030E4_122024_RakinEmIn;
}

void func_801036B8_1225F8_RakinEmIn(void) {
    D_80107AC0_126A00_RakinEmIn = omAddObj(600, 0, 0, -1, func_801033B0_1222F0_RakinEmIn);
}

void func_801036F4_122634_RakinEmIn(void) {
    Vec from;
    Vec to;
    Vec polar;

    D_801070A8_125FE8_RakinEmIn = 0.0f;
    D_801070A8_125FE8_RakinEmIn = func_800B1820_B2420(D_801070A8_125FE8_RakinEmIn);
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 62.5f;
    to.y = 0.0f;
    to.z = D_801070A8_125FE8_RakinEmIn;
    func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
    D_801070AC_125FEC_RakinEmIn = polar.z;
    D_801070A8_125FE8_RakinEmIn = 0.0f;
    D_801070AC_125FEC_RakinEmIn = 90.0f;
}

void func_8010378C_1226CC_RakinEmIn(omObjData *obj) {
    RakeTarget *target;
    UnkActor *actor;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    u16 alpha;
    s16 i;

    target = D_801070B8_125FF8_RakinEmIn;
    for (i = 0; i < 20; i++, target++) {
        target->flags ^= 2;
    }
    obj->rot.y = func_80102EB4_121DF4_RakinEmIn(obj->rot.y, 0.75f);
    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    for (i = 0; i < 20; i++) {
        target = &D_801070B8_125FF8_RakinEmIn[i];
        if (target->flags & 4) {
            continue;
        }
        actor = &D_80107520_126460_RakinEmIn[i];
        other = actor->obj;
        to.x = other->trans.x;
        to.y = other->trans.y;
        to.z = other->trans.z;
        func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
        target->dist = polar.x;
        polar.z = func_80102EB4_121DF4_RakinEmIn(polar.z, 0.75f);
        other->trans.x = target->dist * func_800B80D0_B8CD0(polar.z);
        other->trans.z = target->dist * func_800B75D0_B81D0(polar.z);
        if (polar.z < 90.0f) {
            target->angle = polar.z;
        } else if (polar.z < 180.0f) {
            target->angle = polar.z - 90.0f;
        } else if (polar.z < 270.0f) {
            target->angle = polar.z - 180.0f;
        } else {
            target->angle = polar.z - 270.0f;
        }
        other->rot.y = func_80102EB4_121DF4_RakinEmIn(other->rot.y, 0.75f);
        if (other->rot.y >= 240.0f) {
            alpha = other->rot.y - 240.0f;
        } else if (other->rot.y >= 120.0f) {
            alpha = other->rot.y - 120.0f;
        } else {
            alpha = other->rot.y;
        }
        actor->unk22 = alpha / 3.75;
        func_8003E560_3F160(actor->unk20, actor->unk22);
        if (polar.x >= 450.0f) {
            actor->unk38[2] = (other->trans.x > 0.0f) ? 6.5f : -6.5f;
            actor->unk38[3] = (other->trans.z > 0.0f) ? 6.5f : -6.5f;
            actor->unk38[0] = -1.0f;
            actor->unk38[1] = 0.0f;
            actor->unk2C = 1;
            target->flags |= 4;
        } else {
            actor->unk38[2] = other->trans.x;
            actor->unk38[3] = other->trans.z;
        }
    }
}

void func_80103BB0_122AF0_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[4];
    MgObjWork *work;

    func_800B0EF0_B1AF0(D_801070B8_125FF8_RakinEmIn, 0, sizeof(RakeTarget) * 20);
    func_801036F4_122634_RakinEmIn();
    D_801071A8_1260E8_RakinEmIn = 3;
    D_801071A9_1260E9_RakinEmIn = 2;
    D_801071AA_1260EA_RakinEmIn = 18;
    D_801071AC_1260EC_RakinEmIn = 0;
    D_801071AB_1260EB_RakinEmIn = 0;
    D_801071E0_126120_RakinEmIn[0] = func_8001A2F8_1AEF8(0x1A0000);
    actor->unk04 = SprCreate(1, 0);
    SprAttrReset(actor->unk04, 0, -1);
    SprScaleSet(actor->unk04, 0, 1.0f, 1.0f);
    SprAnimSet(actor->unk04, 0, D_801071E0_126120_RakinEmIn[0], 0);
    SprBankSet(actor->unk04, 0, 0);
    SprAttrSet(actor->unk04, 0, 0x5000);
    SprPosSet(actor->unk04, 0, 160, 120);
    func_8008225C_82E5C(actor->unk04, 0, 0);
    SprPrioSet(actor->unk04, 0, 0xFFF0);
    obj->model[0] = func_80018A98_19698(0x1A0001, 0x6B9);
    obj->model[1] = func_80018A98_19698(0x1A0002, 0x6B9);
    D_800FC7B0_FD3B0[D_800F8FE0_F9BE0++] = obj;
    work = obj->data = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 0;
    func_8000BEA4_CAA4(obj, 20.0f);
    func_8000BE8C_CA8C(obj, 1.0f);
    func_8000BF24_CB24(D_800FC7B0_FD3B0[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    func_80029EDC_2AADC(obj->model[0], 1);
    func_80029EDC_2AADC(obj->model[1], 1);
    obj->func = func_8010378C_1226CC_RakinEmIn;
}

void func_80103E04_122D44_RakinEmIn(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_80107370_1262B0_RakinEmIn = omAddObj(10, 2, 0, -1, func_80103BB0_122AF0_RakinEmIn);
}

void func_80103E4C_122D8C_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[obj->work[0]];
    UnkActor *rake = &D_80107250_126190_RakinEmIn[obj->work[0] + 5];
    f32 time;

    switch (actor->unk2A) {
        case 0:
            if (rake->unk2A != 0 && rake->unk2A < 3) {
                func_80029E80_2AA80(obj->model[0], 1, 0);
                func_80029C74_2A874(obj->model[0], 0.0f);
                actor->unk2A = 1;
            } else if (rake->unk24 != 0) {
                func_80029B80_2A780(obj->model[0], obj->motion[rake->unk24]);
                func_80029E80_2AA80(obj->model[0], 1, 0);
                func_80029C74_2A874(obj->model[0], 0.0f);
                actor->unk2A = 2;
            }
            break;
        case 1:
            time = func_80029CE4_2A8E4(obj->model[0]);
            if (time >= func_80029D0C_2A90C(obj->model[0])) {
                func_80029E80_2AA80(obj->model[0], 0, 1);
                actor->unk2A = 0;
            }
            break;
        case 2:
            break;
    }
}

void func_80103F9C_122EDC_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[obj->work[0]];
    s8 character = gPlayers[obj->work[0]].character;
    s32 dir = D_800CD438_CE038[character][1];
    s32 rakeDir = 0x1A0000;
    s32 file = D_800CD438_CE038[character][2];
    MgPlayerData *data;
    RakeStand *stand;

    obj->data = func_80027154_27D54(sizeof(MgPlayerData), 0x7918);
    func_800B0EF0_B1AF0(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->unkE8 = func_80027154_27D54(obj->mtncnt * 12, 0x7918);
    data->unk57 = gPlayers[obj->work[0]].port;
    obj->model[0] = func_80018A98_19698(dir | file, 0x6B9);
    func_80018CCC_198CC(obj, 0, D_80106F78_125EB8_RakinEmIn[character][0] | rakeDir);
    func_80018CCC_198CC(obj, 1, D_80106F78_125EB8_RakinEmIn[character][1] | rakeDir);
    data->unk52 = 0;
    data->unkB4 = 1.0f;
    data->unkD0 = 0xFFFF;
    data->unk38 = 1000.0f;
    data->unk50 = 0;
    func_80029B80_2A780(obj->model[0], obj->motion[0]);
    func_80029E80_2AA80(obj->model[0], 1, 1);
    func_8000C024_CC24(obj, 0, 2);
    stand = &D_80106CC0_125C00_RakinEmIn[obj->work[0]];
    obj->rot.y = stand->rotY;
    obj->trans.x = stand->pos.x + func_800B80D0_B8CD0(obj->rot.y) * -3.0 * 5.0;
    obj->trans.y = stand->pos.y + 37.5;
    obj->trans.z = stand->pos.z + func_800B75D0_B81D0(obj->rot.y) * -3.0 * 5.0;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.1f;
    func_8010281C_12175C_RakinEmIn(obj->work[0]);
    actor->unk2C = gPlayers[obj->work[0]].flags & 1;
    func_80029EDC_2AADC(obj->model[0], 1);
    obj->func = func_80103E4C_122D8C_RakinEmIn;
}

void func_8010428C_1231CC_RakinEmIn(void) {
    UnkActor *actor = D_80107250_126190_RakinEmIn;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(200, 1, 3, -1, func_80103F9C_122EDC_RakinEmIn);
        obj->work[0] = actor->unk2E = i;
        actor->obj = obj;
        D_800FFFD8_100BD8[i] = obj;
        D_800FC87A_FD47A++;
    }
}

s16 func_80104340_123280_RakinEmIn(s16 no, s16 target) {
    RakeStand *stand = &D_80106CC0_125C00_RakinEmIn[no];
    s16 result = FALSE;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (stand->target[i] == target) {
            result = TRUE;
            break;
        }
    }
    return result;
}

void func_801043B0_1232F0_RakinEmIn(s16 no, s16 target) {
    RakeStand *stand = &D_80106CC0_125C00_RakinEmIn[no];
    s16 i;

    for (i = 0; i < 4; i++) {
        if (stand->target[i] == -1) {
            stand->target[i] = target;
            break;
        }
    }
}

void func_80104418_123358_RakinEmIn(s16 no) {
    RakeStand *stand = &D_80106CC0_125C00_RakinEmIn[no];
    s16 i;

    for (i = 0; i < 4; i++) {
        stand->target[i] = -1;
    }
}

void func_80104474_1233B4_RakinEmIn(UnkActor *actor) {
    RakeComRate exactRate = { { 15, 30, 50, 70 } };
    RakeComRate missRate = { { 60, 40, 20, 10 } };
    RakeComRate missNum = { { 2, 1, 1, 1 } };
    f32 offset = 0.0f;
    s16 num;

    actor->unk26 = 0;
    if (rand8() % 100 > exactRate.value[actor->unk28]) {
        offset = rand8() % 10 + 10;
        if (rand8() & 1) {
            offset = -offset;
        }
    }
    if (rand8() % 100 < missRate.value[actor->unk28]) {
        num = missNum.value[actor->unk28];
        actor->unk26 = (num != 0) ? rand8() % num + 1 : num;
    }
    actor->unk38[2] = offset;
}

s16 func_8010468C_1235CC_RakinEmIn(UnkActor *actor, s16 no) {
    RakeTarget *target;
    UnkActor *other;
    omObjData *obj;
    f32 angle;
    f32 endAngle;
    s16 result = FALSE;
    s16 i;

    for (i = 0; i < 20; i++) {
        target = &D_801070B8_125FF8_RakinEmIn[i];
        if (target->flags & 4) {
            continue;
        }
        if (D_801071AA_1260EA_RakinEmIn >= 5 && func_80104340_123280_RakinEmIn(no, i)) {
            continue;
        }
        other = &D_80107520_126460_RakinEmIn[i];
        if (other->unk28 == 1) {
            continue;
        }
        obj = other->obj;
        result = FALSE;
        switch (no) {
            case 0:
                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                    result = TRUE;
                }
                break;
            case 1:
                if (obj->trans.x > 0.0f && obj->trans.z < 0.0f) {
                    result = TRUE;
                }
                break;
            case 2:
                if (obj->trans.x < 0.0f && obj->trans.z > 0.0f) {
                    result = TRUE;
                }
                break;
            default:
                if (obj->trans.x > 0.0f && obj->trans.z > 0.0f) {
                    result = TRUE;
                }
                break;
        }
        if (!result) {
            continue;
        }
        angle = (450.0f - target->dist) / 18.75f + actor->unk38[2];
        if (angle < 0.0f) {
            angle = 0.0f;
        }
        endAngle = angle + 0.75f;
        if (angle <= target->angle && target->angle <= endAngle) {
            break;
        }
        result = FALSE;
    }
    if (D_801071AA_1260EA_RakinEmIn >= 5) {
        if (result) {
            if (actor->unk26 != 0) {
                func_801043B0_1232F0_RakinEmIn(no, i);
                actor->unk26--;
                result = FALSE;
            } else {
                func_80104418_123358_RakinEmIn(no);
            }
        }
    }
    return result;
}

void func_80104950_123890_RakinEmIn(omObjData *obj, s16 no) {
    RakeTarget *target;
    UnkActor *actor;
    omObjData *other;
    f32 range = 5625.0f;
    f32 x;
    f32 z;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (i != no) {
            target = &D_801070B8_125FF8_RakinEmIn[i];
            if (!(target->flags & 4)) {
                actor = &D_80107520_126460_RakinEmIn[i];
                other = actor->obj;
                if (target->flags == 0) {
                    x = abs((s32)(other->trans.x - obj->trans.x));
                    z = abs((s32)(other->trans.z - obj->trans.z));
                    if (x * x + z * z <= range) {
                        target->flags |= 1;
                        target->hitNo = no;
                    }
                }
            }
        }
    }
}

u8 func_80104A6C_1239AC_RakinEmIn(f32 center, f32 angle, f32 range) {
    f32 start = center - range;
    f32 end = center + range;
    u8 result = FALSE;

    if (start < 0.0f) {
        if (angle >= 0.0f && angle <= end) {
            result = TRUE;
        } else if (angle >= start + 360.0f) {
            result = TRUE;
        }
    } else if (end > 360.0f) {
        if (angle >= start && angle <= 360.0f) {
            result = TRUE;
        } else if (angle <= end - 360.0f) {
            result = TRUE;
        }
    } else if (angle >= start && angle <= end) {
        result = TRUE;
    }
    return result;
}

void func_80104BCC_123B0C_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[obj->work[0]];
    RakeTarget *target;
    omObjData *other;
    Vec from;
    Vec to;
    Vec polar;
    RakeComRate pan = { { 32, 96, 48, 80 } };
    s16 player = obj->work[0] - 5;
    Vec *rakePos = &D_80106CC0_125C00_RakinEmIn[player].rakePos;
    f32 x;
    f32 z;
    f32 hitRange;
    f32 pushDist;
    s16 press = 0;
    s16 i;

    switch (actor->unk2A) {
        case 0:
            if (D_801070A0_125FE0_RakinEmIn == 2) {
                if (actor->unk2C != 0) {
                    press = func_8010468C_1235CC_RakinEmIn(actor, player);
                } else if (D_8010163C_10223C[gPlayers[player].port] & 0x8000) {
                    press = 1;
                }
                if (press) {
                    func_80029E80_2AA80(obj->model[0], 1, 0);
                    func_80029C74_2A874(obj->model[0], 0.0f);
                    actor->unk38[1] = (func_80029D0C_2A90C(obj->model[0]) - 10.0f) / 2.0f;
                    actor->unk2A = 1;
                    func_80079798_7A398(0x159, player);
                }
            } else if (D_801070A0_125FE0_RakinEmIn == 4) {
                actor->unk2A = _CheckFlag(12) ? 4 : 3;
            }
            break;
        case 1:
            if (func_80029CE4_2A8E4(obj->model[0]) >= actor->unk38[1]) {
                actor->unk38[1] = func_80029D0C_2A90C(obj->model[0]);
                actor->unk2A = 2;
                actor->unk38[0] = D_801070A8_125FE8_RakinEmIn + 600.0f;
            }
            break;
        case 2:
            if (func_80029CE4_2A8E4(obj->model[0]) >= actor->unk38[1]) {
                func_80029E80_2AA80(obj->model[0], 0, 1);
                actor->unk2A = 0;
                func_80104474_1233B4_RakinEmIn(actor);
            }
            break;
        case 3:
            if (D_801071B0_1260F0_RakinEmIn[player].score == D_801071AC_1260EC_RakinEmIn) {
                func_80029B80_2A780(obj->model[0], obj->motion[1]);
                func_80029E80_2AA80(obj->model[0], 1, 0);
                func_80029C74_2A874(obj->model[0], 0.0f);
                actor->unk24 = 1;
                if (D_801071AB_1260EB_RakinEmIn >= 2) {
                    func_800798F8_7A4F8(func_800797DC_7A3DC(0x103, player), (s16)pan.value[player]);
                } else if (D_801071AB_1260EB_RakinEmIn == 1) {
                    func_800797DC_7A3DC(0x103, player);
                }
            } else {
                func_80029B80_2A780(obj->model[0], obj->motion[2]);
                func_80029E80_2AA80(obj->model[0], 1, 0);
                func_80029C74_2A874(obj->model[0], 0.0f);
            }
            actor->unk2A = 4;
            break;
        case 4:
            break;
    }
    if (actor->unk2A == 2) {
        rakePos->x = obj->trans.x + func_800B80D0_B8CD0(obj->rot.y) * actor->unk38[0];
        rakePos->z = obj->trans.z + func_800B75D0_B81D0(obj->rot.y) * actor->unk38[0];
        actor->unk38[0] -= 12.5f;
        pushDist = 100.0f;
        hitRange = 10000.0f;
        for (i = 0; i < 20; i++) {
            target = &D_801070B8_125FF8_RakinEmIn[i];
            if (target->flags & 4) {
                continue;
            }
            other = D_80107520_126460_RakinEmIn[i].obj;
            x = abs((s32)(other->trans.x - rakePos->x));
            z = abs((s32)(other->trans.z - rakePos->z));
            if (x * x + z * z <= hitRange) {
                from.x = rakePos->x;
                from.y = rakePos->y;
                from.z = rakePos->z;
                to.x = other->trans.x;
                to.y = other->trans.y;
                to.z = other->trans.z;
                func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
                if (func_80104A6C_1239AC_RakinEmIn(func_80102EB4_121DF4_RakinEmIn(obj->rot.y, 180.0f), polar.z, D_801070AC_125FEC_RakinEmIn)) {
                    other->trans.x = rakePos->x + pushDist * func_800B80D0_B8CD0(polar.z);
                    other->trans.z = rakePos->z + pushDist * func_800B75D0_B81D0(polar.z);
                    target->flags |= 2;
                    func_80104950_123890_RakinEmIn(other, i);
                }
            }
        }
    }
}

void func_801051D8_124118_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[obj->work[0]];
    s16 player = obj->work[0] - 5;
    RakeStand *stand;
    void *data;
    s8 character;
    s32 dir = 0x1A0000;
    f64 angle;
    f64 angle2;

    actor->unk2C = gPlayers[player].flags & 1;
    if (actor->unk2C != 0) {
        actor->unk28 = gPlayers[player].cpu_difficulty;
        func_80104474_1233B4_RakinEmIn(actor);
    }
    character = gPlayers[player].character;
    obj->model[0] = func_80018A98_19698(dir | 3, 0x6A9);
    data = DataRead(dir | D_80106DE0_125D20_RakinEmIn[character]);
    func_8003D8F0_3E4F0(MODEL(obj->model[0]).hmf, data, 0, "arm_tex_00_DEF");
    DataClose(data);
    func_80029A8C_2A68C(obj->model[0]);
    func_80029AFC_2A6FC(obj->model[0]);
    stand = &D_80106CC0_125C00_RakinEmIn[player];
    obj->trans.x = stand->pos.x;
    obj->trans.y = stand->pos.y;
    obj->trans.z = stand->pos.z;
    obj->rot.y = stand->rotY;
    func_80018CCC_198CC(obj, 1, dir | 4);
    func_80018CCC_198CC(obj, 2, dir | 5);
    func_80029E80_2AA80(obj->model[0], 1, 1);
    stand->center.x = obj->trans.x + func_800B80D0_B8CD0(obj->rot.y) * 30.0 * 5.0;
    stand->center.y = obj->trans.y;
    stand->center.z = obj->trans.z + func_800B75D0_B81D0(obj->rot.y) * 30.0 * 5.0;
    angle = func_80102EB4_121DF4_RakinEmIn(obj->rot.y, 90.0f);
    stand->side[0].x = stand->center.x + func_800B80D0_B8CD0(angle) * 15.0 * 5.0;
    stand->side[0].y = stand->center.y;
    stand->side[0].z = stand->center.z + func_800B75D0_B81D0(angle) * 15.0 * 5.0;
    angle2 = func_80102EB4_121DF4_RakinEmIn(obj->rot.y, -90.0f);
    stand->side[1].x = stand->center.x + func_800B80D0_B8CD0(angle2) * 15.0 * 5.0;
    stand->side[1].y = stand->center.y;
    stand->side[1].z = stand->center.z + func_800B75D0_B81D0(angle2) * 15.0 * 5.0;
    actor->unk38[0] = D_801070A8_125FE8_RakinEmIn + 225.0f;
    func_80029EDC_2AADC(obj->model[0], 1);
    obj->func = func_80104BCC_123B0C_RakinEmIn;
}

void func_80105550_124490_RakinEmIn(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        UnkActor *actor = &D_801073B8_1262F8_RakinEmIn[i];
        omObjData *obj = omAddObj(100, 1, 3, -1, func_801051D8_124118_RakinEmIn);

        obj->work[0] = actor->unk2E = i + 5;
        actor->obj = obj;
    }
}

void func_801055F4_124534_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[obj->work[0]];
    s16 i = obj->work[0] - 10; /* target number, later loop counter */
    RakeTarget *target = &D_801070B8_125FF8_RakinEmIn[i];
    RakeStand *stand;
    RakeScore *score;
    omObjData *other;
    Vec *side;
    Vec from;
    Vec to;
    Vec polar;
    f32 dist;
    f32 range;
    f32 x;
    f32 z;
    f32 angle;
    f32 nearDist;
    f32 farDist;
    s16 standNo;
    s16 value;
    s16 se;

    switch (actor->unk2C) {
        case 0:
            if (target->flags & 1) {
                target->flags ^= 1;
                dist = 75.0f;
                range = 5625.0f;
                other = D_80107520_126460_RakinEmIn[target->hitNo].obj;
                x = abs((s32)(obj->trans.x - other->trans.x));
                z = abs((s32)(obj->trans.z - other->trans.z));
                if (x * x + z * z <= range) {
                    SET_VEC(from, other->trans);
                    SET_VEC(to, obj->trans);
                    func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
                    obj->trans.x = other->trans.x + func_800B80D0_B8CD0(polar.z) * dist;
                    obj->trans.z = other->trans.z + func_800B75D0_B81D0(polar.z) * dist;
                    target->flags |= 2;
                    func_80104950_123890_RakinEmIn(obj, i);
                }
            }
            break;
        case 1:
            obj->trans.x += actor->unk38[2];
            obj->trans.z += actor->unk38[3];
            obj->trans.y += actor->unk38[0];
            actor->unk38[0] -= actor->unk38[1];
            if (actor->unk38[1] < 6.0f) {
                actor->unk38[1] += 2.0f;
            }
            if (obj->trans.y < -5.0f) {
                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                    standNo = 0;
                } else if (obj->trans.x > 0.0f && obj->trans.z < 0.0f) {
                    standNo = 1;
                } else if (obj->trans.x < 0.0f && obj->trans.z > 0.0f) {
                    standNo = 2;
                } else {
                    standNo = 3;
                }
                stand = &D_80106CC0_125C00_RakinEmIn[standNo];
                for (i = 0; i < 2; i++) {
                    if (target->flags & 0x30) {
                        break;
                    }
                    side = &stand->side[1];
                    if (i == 0) {
                        side = &stand->side[0];
                    }
                    angle = (i != 0) ? -90.0f : 90.0f;
                    SET_VEC(from, *side);
                    SET_VEC(to, obj->trans);
                    func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
                    angle = func_80102EB4_121DF4_RakinEmIn(stand->rotY, angle);
                    farDist = 100.0f;
                    nearDist = 62.5f;
                    if (func_80104A6C_1239AC_RakinEmIn(angle, polar.z, 90.0f)) {
                        if (polar.x > nearDist && polar.x < farDist) {
                            SET_VEC(from, obj->trans);
                            SET_VEC(to, stand->center);
                            func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
                            actor->unk38[0] = 14.0f;
                            actor->unk38[1] = 0.0f;
                            actor->unk38[2] = func_800B80D0_B8CD0(polar.z) * 7.0;
                            actor->unk38[3] = func_800B75D0_B81D0(polar.z) * 7.0;
                            actor->unk2A = standNo;
                            target->flags |= 0x10;
                        } else if (polar.x >= farDist && polar.x < farDist + 37.5f) {
                            SET_VEC(from, stand->center);
                            SET_VEC(to, obj->trans);
                            func_80102B40_121A80_RakinEmIn(&from, &to, &polar);
                            actor->unk38[1] = 0.0f;
                            actor->unk38[2] = func_800B80D0_B8CD0(polar.z) * 2.0;
                            actor->unk38[3] = func_800B75D0_B81D0(polar.z) * 2.0;
                            target->flags |= 0x20;
                        }
                    }
                }
            }
            if (obj->trans.y < -175.0f) {
                obj->trans.y = -175.0f;
                actor->unk2C = 2;
            }
            break;
        case 2:
            if (target->flags & 0x10) {
                actor->unk30[0] = D_80106F0C_125E4C_RakinEmIn[actor->unk28];
            } else if (!(target->flags & 0x20)) {
                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                    standNo = 0;
                } else if (obj->trans.x > 0.0f && obj->trans.z < 0.0f) {
                    standNo = 1;
                } else if (obj->trans.x < 0.0f && obj->trans.z > 0.0f) {
                    standNo = 2;
                } else {
                    standNo = 3;
                }
                stand = &D_80106CC0_125C00_RakinEmIn[standNo];
                range = 22500.0f;
                x = abs((s32)(obj->trans.x - stand->center.x));
                z = abs((s32)(obj->trans.z - stand->center.z));
                if (x * x + z * z <= range) {
                    actor->unk30[0] = D_80106F0C_125E4C_RakinEmIn[actor->unk28];
                    actor->unk2A = standNo;
                }
            } else {
                actor->unk30[0] = 0;
            }
            actor->unk2C = 3;
            break;
        case 3:
            if (actor->unk30[0] != 0) {
                score = &D_801071B0_1260F0_RakinEmIn[actor->unk2A];
                value = score->score + actor->unk30[0];
                if (value < 0) {
                    value = 0;
                } else if (value >= 1000) {
                    value = 999;
                }
                score->score = value;
                if (actor->unk30[0] >= 2) {
                    se = 0x15B;
                } else if (actor->unk30[0] < 0) {
                    se = 0x15C;
                } else {
                    se = 0x15A;
                }
                func_8007959C_7A19C(se);
                if (D_801073B8_1262F8_RakinEmIn[actor->unk2A].unk2C == 0) {
                    func_80079D10_7A910(actor->unk2A, 10, 0, 10);
                }
            }
            actor->unk2C = 4;
            if (actor->unk28 != 1) {
                D_801071AA_1260EA_RakinEmIn--;
            }
            break;
        case 4:
            break;
    }
}

void func_80105E98_124DD8_RakinEmIn(omObjData *obj) {
    UnkActor *actor = &D_80107250_126190_RakinEmIn[obj->work[0]];
    Vec *pos;
    void *data;
    s32 dir;
    u8 type;

    if (D_801071A8_1260E8_RakinEmIn != 0) {
        type = 2;
        D_801071A8_1260E8_RakinEmIn--;
    } else if (D_801071A9_1260E9_RakinEmIn != 0) {
        type = 1;
        D_801071A9_1260E9_RakinEmIn--;
    } else {
        type = 0;
    }
    dir = 0x1A0000;
    obj->model[0] = func_80018A30_19630(0x1A000C, 0x6A9);
    data = DataRead(D_80106F14_125E54_RakinEmIn[type] | dir);
    actor->unk20 = func_8003D8F0_3E4F0(MODEL(obj->model[0]).hmf, data, 0, "kin0_001_DEF");
    DataClose(data);
    func_80029A8C_2A68C(obj->model[0]);
    func_80029AFC_2A6FC(obj->model[0]);
    func_8003E4F4_3F0F4(actor->unk20, 1, 1);
    func_8003E560_3F160(actor->unk20, actor->unk22);
    pos = D_80106DEC_125D2C_RakinEmIn;
    pos += func_801028A0_1217E0_RakinEmIn(24, &D_801070B0_125FF0_RakinEmIn);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    actor->unk28 = type;
    func_80029EDC_2AADC(obj->model[0], 1);
    obj->func = func_801055F4_124534_RakinEmIn;
}

void func_80106060_124FA0_RakinEmIn(void) {
    s16 i;

    for (i = 0; i < 20; i++) {
        UnkActor *actor = &D_80107520_126460_RakinEmIn[i];
        omObjData *obj = omAddObj(300, 1, 0, -1, func_80105E98_124DD8_RakinEmIn);

        obj->work[0] = actor->unk2E = i + 10;
        actor->obj = obj;
    }
}

void func_80106104_125044_RakinEmIn(omObjData *obj) {
    if (D_80106F90_125ED0_RakinEmIn != 0) {
        D_80106F90_125ED0_RakinEmIn--;
        if (D_80106F90_125ED0_RakinEmIn == 0) {
            func_8006D518_6E118();
        }
    }
    if (D_801070A4_125FE4_RakinEmIn != 0) {
        D_801070A4_125FE4_RakinEmIn--;
    }
}

void func_80106164_1250A4_RakinEmIn(omObjData *obj) {
    if (D_801070A2_125FE2_RakinEmIn != 0) {
        D_801070A2_125FE2_RakinEmIn--;
    }
    func_8006D4D0_6E0D0((D_801070A2_125FE2_RakinEmIn + 29) / 30);
    if (D_801070A0_125FE0_RakinEmIn == 3) {
        D_801070A4_125FE4_RakinEmIn = 60;
        func_800691FC_69DFC(3);
        func_800794A8_7A0A8(40);
        obj->func = func_80106104_125044_RakinEmIn;
        D_801070A2_125FE2_RakinEmIn = 0;
    }
}

void func_80106218_125158_RakinEmIn(omObjData *obj) {
    func_800691FC_69DFC(10, 30, 160, 28);
    obj->func = func_80106164_1250A4_RakinEmIn;
}

void func_80106258_125198_RakinEmIn(omObjData *obj) {
    switch (D_801070A0_125FE0_RakinEmIn) {
        case 1:
            if (D_801070A2_125FE2_RakinEmIn == 0) {
                func_800691FC_69DFC(0);
                D_801070A2_125FE2_RakinEmIn++;
            }
            break;
        case 2:
            obj->func = func_80106218_125158_RakinEmIn;
            break;
    }
}

void func_801062CC_12520C_RakinEmIn(void) {
    u16 rank[4];
    u16 done;
    u16 temp;
    RakeScore *score;
    s16 i;
    s16 j;

    score = D_801071B0_1260F0_RakinEmIn;
    for (i = 0; i < 4; i++, score++) {
        rank[i] = score->score;
    }
    for (j = 0; j < 3; j++) {
        for (i = j + 1; i < 4; i++) {
            if (rank[j] == rank[i]) {
                rank[i] = 0;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        for (i = 3; i > j; i--) {
            if (rank[i] > rank[i - 1]) {
                temp = rank[i];
                rank[i] = rank[i - 1];
                rank[i - 1] = temp;
            }
        }
    }
    for (j = 0, done = 0; j < 4; j++) {
        score = D_801071B0_1260F0_RakinEmIn;
        for (i = 0; i < 4; i++, score++) {
            if (!((done >> i) & 1) && score->score == rank[j]) {
                gPlayers[i].coins_mg_bonus = j;
                done |= 1 << i;
            }
        }
    }
}

u8 func_801064C8_125408_RakinEmIn(void) {
    u8 busy = FALSE;
    u8 i;
    UnkActor *actor;
    RakeScore *score;

    for (i = 0; i < 4; i++) {
        actor = &D_801073B8_1262F8_RakinEmIn[i];
        if (actor->unk2A != 0) {
            busy = TRUE;
            break;
        }
    }
    if (!busy) {
        for (i = 0; i < 20; i++) {
            actor = &D_80107520_126460_RakinEmIn[i];
            if (actor->unk2C & 3) {
                busy = TRUE;
                break;
            }
        }
    }
    if (!busy) {
        for (i = 0; i < 4; i++) {
            score = &D_801071B0_1260F0_RakinEmIn[i];
            if (score->anim != 0) {
                busy = TRUE;
                break;
            }
        }
    }
    return busy ^ 1;
}

void func_801065BC_1254FC_RakinEmIn(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_801065E0_125520_RakinEmIn(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_801065BC_1254FC_RakinEmIn;
    }
}

void func_80106618_125558_RakinEmIn(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_801065E0_125520_RakinEmIn;
    }
}

void func_80106670_1255B0_RakinEmIn(omObjData *obj) {
    RakeScore *score;
    s16 i;

    switch (D_801070A0_125FE0_RakinEmIn) {
        case 0:
            if (D_801070A2_125FE2_RakinEmIn == 0) {
                func_8007959C_7A19C(0x4A1);
            }
            if (D_801070A2_125FE2_RakinEmIn++ > 30) {
                D_801070A0_125FE0_RakinEmIn = 1;
                PlayMusic(0x2B);
                D_801070A2_125FE2_RakinEmIn = 0;
            }
            break;
        case 1:
            if (func_80069538_6A138() == 0) {
                D_801070A0_125FE0_RakinEmIn = 2;
                D_801070A2_125FE2_RakinEmIn = 901;
            }
            break;
        case 2:
            if (D_801070A2_125FE2_RakinEmIn == 0 || D_801071AA_1260EA_RakinEmIn == 0) {
                D_801070A0_125FE0_RakinEmIn = 3;
            }
            break;
        case 3:
            if (func_80069538_6A138() == 0 && func_801064C8_125408_RakinEmIn()) {
                if (D_801070A2_125FE2_RakinEmIn < 20) {
                    D_801070A2_125FE2_RakinEmIn++;
                    if (D_801070A2_125FE2_RakinEmIn < 20) {
                        break;
                    }
                }
                for (i = 0; i < 4; i++) {
                    score = &D_801071B0_1260F0_RakinEmIn[i];
                    if (score->score == D_801071AC_1260EC_RakinEmIn) {
                        D_801071AB_1260EB_RakinEmIn++;
                    } else if (score->score > D_801071AC_1260EC_RakinEmIn) {
                        D_801071AC_1260EC_RakinEmIn = score->score;
                        D_801071AB_1260EB_RakinEmIn = 1;
                    }
                }
                D_801070A0_125FE0_RakinEmIn = 4;
                if (!_CheckFlag(12)) {
                    D_801070A2_125FE2_RakinEmIn = (D_801071AB_1260EB_RakinEmIn == 1) ? 120 : 168;
                    PlayMusic((D_801071AB_1260EB_RakinEmIn >= 2) ? 0x52 : 0x51);
                }
                func_801062CC_12520C_RakinEmIn();
            }
            break;
        case 4:
            if (_CheckFlag(12)) {
                if (D_801070A4_125FE4_RakinEmIn == 0) {
                    D_801070A0_125FE0_RakinEmIn = 5;
                }
            } else {
                D_801070A2_125FE2_RakinEmIn--;
                if (D_801070A2_125FE2_RakinEmIn == 0) {
                    D_801070A0_125FE0_RakinEmIn = 5;
                }
            }
            break;
        case 5:
            InitFadeOut(0, 20);
            obj->func = func_801065E0_125520_RakinEmIn;
            break;
    }
    func_80102F0C_121E4C_RakinEmIn();
}

void func_80106920_125860_RakinEmIn(omObjData *obj) {
    func_80106C10_125B50_RakinEmIn();
    func_80106C94_125BD4_RakinEmIn();
    D_801070B0_125FF0_RakinEmIn = 0;
    func_80103E04_122D44_RakinEmIn();
    func_8010428C_1231CC_RakinEmIn();
    func_80105550_124490_RakinEmIn();
    func_80106060_124FA0_RakinEmIn();
    func_801036B8_1225F8_RakinEmIn();
    InitFadeIn(0, 16);
    obj->func = func_80106670_1255B0_RakinEmIn;
    D_801070A0_125FE0_RakinEmIn = 0;
    D_801070A2_125FE2_RakinEmIn = 0;
    D_801070A4_125FE4_RakinEmIn = 0;
    omAddObj(900, 0, 0, -1, func_80106258_125198_RakinEmIn);
}

const s16 D_80107098_125FD8_RakinEmIn[] = { -0x7DA0, -0x7D9F, -0x7D9E, 0 };

void func_801069D8_125918_RakinEmIn(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 0, 0, 0);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, 0.0f, 20.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 26.2f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 26.2f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_80106920_125860_RakinEmIn);
    omAddObj(1000, 0, 0, -1, func_80106618_125558_RakinEmIn);
    func_8007273C_7333C(D_80107098_125FD8_RakinEmIn, 0);
    func_8007273C_7333C(D_80107098_125FD8_RakinEmIn, 1);
}
