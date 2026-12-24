#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"
#include "game/mgobj.h"
#include "game/audio.h"
#include "game/gamemes.h"

#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct ArcherCoin {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u16 delay;
    /* 0x0E */ u8 active;
} ArcherCoin; // sizeof 0x10

typedef struct ArcherPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} ArcherPos;

typedef struct ArcherVoice {
    s16 seId[3];
} ArcherVoice;

typedef struct ArcherFile {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 no;
} ArcherFile;

typedef struct ArcherPlayerFiles {
    ArcherFile file[6];
} ArcherPlayerFiles;

typedef struct ArcherDummyFiles {
    ArcherFile file[3];
} ArcherDummyFiles;

typedef struct ArcherSpeed {
    s16 speed[3];
} ArcherSpeed;

typedef struct ArcherTarget {
    /* 0x00 */ u16 dist;
    /* 0x02 */ u16 no;
} ArcherTarget;

typedef struct ArcherMotionFile {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 unk04;
} ArcherMotionFile;

void func_8003E808_3F408(s16 arg0, f32 arg1);
extern s16 D_80107626_186246_Archerival;
extern u8 D_80107628_186248_Archerival;
extern u8 D_80107629_186249_Archerival;
extern u8 D_8010762A_18624A_Archerival;
extern u8 D_8010762B_18624B_Archerival;
extern s16 D_80107906_186526_Archerival;
void func_800B1F50_B2B50(f32 *, f32, f32, f32);
void func_8000C024_CC24(omObjData *obj, u8 index, s8 value);
void func_80018CCC_198CC(omObjData *obj, u16 index, s32 file);
void func_80023DAC_249AC(s16 arg0, char *name1, s16 arg2, char *name2);
extern f32 D_801073B0_185FD0_Archerival[];
extern ArcherMotionFile D_801073EC_18600C_Archerival[][9];
extern char *D_80107598_1861B8_Archerival[][2];
extern char *D_801075C8_1861E8_Archerival[][2];
extern s16 D_801075F8_186218_Archerival[];
extern u16 D_80107604_186224_Archerival[];
extern u8 D_801078F0_186510_Archerival;
extern u8 D_801073C8_185FE8_Archerival[];
extern u8 D_801073CC_185FEC_Archerival[];
extern u8 D_801073D0_185FF0_Archerival[];
extern s16 D_80107624_186244_Archerival;
extern s16 D_80107870_186490_Archerival;
extern ArcherTarget D_801078C8_1864E8_Archerival[];
extern HuSprite_Unk84_Struct *D_801078F4_186514_Archerival;

extern omObjData *D_80107C38_186858_Archerival;
extern omObjData *D_80107BF0_186810_Archerival;
extern HuSprite_Unk84_Struct *D_801078F4_186514_Archerival;
extern s16 D_80108732_187352_Archerival;
extern void *D_801078F8_186518_Archerival[];
extern s16 D_80107904_186524_Archerival;
extern char *D_8010760C_18622C_Archerival[];

void func_801070A8_185CC8_Archerival(void);
void func_80103660_182280_Archerival(omObjData *);
void func_80102EEC_181B0C_Archerival(omObjData *);
void func_8010697C_18559C_Archerival(omObjData *obj);
void func_80106C00_185820_Archerival(omObjData *);
void func_80103458_182078_Archerival(omObjData *obj);
void func_80102BC0_1817E0_Archerival(Gfx **, s32, s32);
void func_80106FCC_185BEC_Archerival(omObjData *obj);

extern ArcherPos D_80107390_185FB0_Archerival[];
extern u8 D_801073D4_185FF4_Archerival[];
extern s32 D_801073DC_185FFC_Archerival;
extern f32 D_801073E0_186000_Archerival;
extern f32 D_801073E4_186004_Archerival;
extern s32 D_8010762C_18624C_Archerival;
extern s16 D_80107630_186250_Archerival;
extern ArcherCoin D_80107878_186498_Archerival[];
extern u8 D_801078DC_1864FC_Archerival;
extern u16 D_801078DE_1864FE_Archerival;
extern u16 D_801078E0_186500_Archerival;
extern s16 D_801078E2_186502_Archerival;
extern s16 D_801078E4_186504_Archerival;
extern u8 D_801078E6_186506_Archerival;
extern u16 D_801078E8_186508_Archerival;
extern u8 D_801078EA_18650A_Archerival;
extern u8 D_801078EB_18650B_Archerival;
extern f32 D_801078EC_18650C_Archerival;
extern UnkActor D_80107920_186540_Archerival[];
extern s16 D_80108730_187350_Archerival[];
extern UnkStruct_800CBB60 *D_800F86D8_F92D8;
f64 func_800B80D0_B8CD0(f64 angle);
f64 func_800B75D0_B81D0(f64 angle);
void func_801072E0_185F00_Archerival(void);
void func_80107364_185F84_Archerival(void);
u8 func_801038B4_1824D4_Archerival(omObjData *obj);
void func_801040B0_182CD0_Archerival(omObjData *obj);
void func_80104AEC_18370C_Archerival(omObjData *obj);
void func_80105878_184498_Archerival(omObjData *obj, UnkActor *actor);
u32 func_800A4890_A5490(void);
s16 func_800797DC_7A3DC(s16 seNo, s16 player);

void func_80102800_181420_Archerival(void) {
    func_801070A8_185CC8_Archerival();
}

void func_8010281C_18143C_Archerival(u8 player) {
    D_800F9D24_FA924[gPlayers[player].port] = 0;
    D_8010163C_10223C[gPlayers[player].port] = 0;
    D_800F870C_F930C[gPlayers[player].port] = 0;
    D_800FDC94_FE894[gPlayers[player].port] = 0;
}

void func_801028A0_1814C0_Archerival(void) {
    s32 i;

    if (D_801073DC_185FFC_Archerival == 0) {
        D_801073DC_185FFC_Archerival = 1;
        for (i = 0; i < 2; i++) {
            func_800202DC_20EDC(i, 30.0f, 80.0f, 8000.0f);
            D_800F94A8_FA0A8[i] = 950.0f;
            D_80102770_103370[i].x = 339.0f;
            D_80102770_103370[i].y = 0.0f;
            D_80102770_103370[i].z = 0.0f;
            D_801013B0_101FB0[i].x = 0.0f;
            D_801013B0_101FB0[i].y = 160.0f;
            D_801013B0_101FB0[i].z = 133.0f;
        }
    }
}

void func_801029B8_1815D8_Archerival(void) {
}

void func_801029C0_1815E0_Archerival(omObjData *obj) {
    UnkActor *actor = &D_80107920_186540_Archerival[9];
    MgObjWork *work;

    D_80108730_187350_Archerival[0] = func_8001A2F8_1AEF8(0x27000C);
    actor->unk04 = SprCreate(1, 0);
    SprAttrReset(actor->unk04, 0, -1);
    SprScaleSet(actor->unk04, 0, 1.0f, 1.0f);
    SprAnimSet(actor->unk04, 0, D_80108730_187350_Archerival[0], 0);
    SprBankSet(actor->unk04, 0, 0);
    SprAttrSet(actor->unk04, 0, 0x5000);
    SprPosSet(actor->unk04, 0, 160, 120);
    func_8008225C_82E5C(actor->unk04, 0, 0);
    SprPrioSet(actor->unk04, 0, 0xFFF0);
    D_800FC7B0_FD3B0[D_800F8FE0_F9BE0++] = obj;
    work = obj->data = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    work->unk03 = 1;
    work->unk04 = 0;
    func_8000BEA4_CAA4(obj, 20.0f);
    func_8000BE8C_CA8C(obj, 1.0f);
    func_8000BF24_CB24(D_800FC7B0_FD3B0[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    obj->func = func_801029B8_1815D8_Archerival;
}

void func_80102B78_181798_Archerival(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_80107920_186540_Archerival[9].obj = omAddObj(10, 0, 0, -1, func_801029C0_1815E0_Archerival);
}

void func_80102BC0_1817E0_Archerival(Gfx **gfxp, s32 arg1, s32 arg2) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, D_801078F4_186514_Archerival->unk0C);
    for (i = 0; i < 40; i += 8) {
        gDPLoadTextureTile(gfx++, D_801078F4_186514_Archerival->unk08, G_IM_FMT_RGBA, G_IM_SIZ_8b, 192, 0, 0, i, 191, i + 7, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 192 << 2, 8 << 2);
        gSPTextureRectangle(gfx++, 64 << 2, (i + 114) << 2, 256 << 2, (i + 122) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

void func_80102EE4_181B04_Archerival(void) {
}

void func_80102EEC_181B0C_Archerival(omObjData *obj) {
    D_80108732_187352_Archerival = func_8001A2F8_1AEF8(0x27000D);
    D_801078F4_186514_Archerival = SprAnimGet(D_80108732_187352_Archerival);
    func_80029EDC_2AADC(func_8002838C_28F8C(0, func_80102BC0_1817E0_Archerival, 2), 1);
    obj->func = func_80102EE4_181B04_Archerival;
}

void func_80102F64_181B84_Archerival(void) {
    D_80107BF0_186810_Archerival = omAddObj(10, 0, 0, -1, func_80102EEC_181B0C_Archerival);
}

f32 func_80102FA0_181BC0_Archerival(f32 x) {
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

void func_801030F0_181D10_Archerival(Vec *from, Vec *to, Vec *out) {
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
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = func_80102FA0_181BC0_Archerival(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_80102FA0_181BC0_Archerival(d.y / len) * 57.29577951308232;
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

void func_80103458_182078_Archerival(omObjData *obj) {
    UnkActor *actor = &D_80107920_186540_Archerival[11];
    Vec from;
    Vec to;
    Vec polar;

    switch ((u16)actor->unk20) {
        case 1:
            obj->rot.x = 270.0f;
            obj->rot.z = 180.0f;
            actor->unk20 = 2;
            D_801073E0_186000_Archerival = 11.75f;
            D_801073E4_186004_Archerival = 8.0f;
            break;
        case 2:
            from.x = obj->trans.x;
            from.y = obj->trans.y;
            from.z = obj->trans.z;
            to.x = obj->trans.x = obj->trans.x + D_801073E0_186000_Archerival * func_800B80D0_B8CD0(obj->rot.y);
            to.z = obj->trans.z = obj->trans.z + D_801073E0_186000_Archerival * func_800B75D0_B81D0(obj->rot.y);
            to.y = obj->trans.y = obj->trans.y + D_801073E4_186004_Archerival;
            func_801030F0_181D10_Archerival(&from, &to, &polar);
            obj->rot.x = polar.y + 180.0f;
            D_801073E4_186004_Archerival -= 0.53f;
            func_80029714_2A314(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
            func_80029714_2A314(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
            if (D_801073E4_186004_Archerival < 0.0f) {
                func_80029EDC_2AADC(obj->model[0], 1);
                if (obj->trans.y < -50.0f) {
                    actor->unk20 = 0;
                }
            }
            break;
    }
}

void func_80103660_182280_Archerival(omObjData *obj) {
    obj->model[0] = func_80018A98_19698(0x27000A, 0x2B9);
    func_800298A4_2A4A4(obj->model[0], 4, 4);
    func_80029EDC_2AADC(obj->model[0], 2);
    obj->func = func_80103458_182078_Archerival;
}

void func_801036C8_1822E8_Archerival(void) {
    D_80107C38_186858_Archerival = omAddObj(200, 1, 0, -1, func_80103660_182280_Archerival);
}

void func_80103704_182324_Archerival(omObjData *obj, u8 anim) {
    s8 character = gPlayers[obj->work[0]].character;

    func_8003E888_3F488(D_80107904_186524_Archerival);
    D_80107904_186524_Archerival = func_8003D8F0_3E4F0(D_800FC834_FD434[obj->model[0]].hmf, D_801078F8_186518_Archerival[anim], 0, D_8010760C_18622C_Archerival[character]);
}

u8 func_801037C4_1823E4_Archerival(u8 num, u8 *used) {
    u8 count = num;
    u8 i = count;
    u8 no;
    u8 bits;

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

u8 func_801038B4_1824D4_Archerival(omObjData *obj) {
    u8 level = gPlayers[obj->work[0]].cpu_difficulty;
    u8 hitCom = rand8() % 100 < D_801073C8_185FE8_Archerival[level];
    u8 hitPlayer = rand8() % 100 < D_801073CC_185FEC_Archerival[level];
    u8 random = rand8() % 100 < D_801073D0_185FF0_Archerival[level];
    u8 comNum = 0;
    u8 playerNum = 0;
    u8 num = 0;
    u16 bestDist = 0xFFFF;
    u8 best = 0;
    ArcherTarget *target;
    UnkActor *actor;
    u16 dist;
    u16 i;
    u16 j;
    u16 distTemp;
    u16 noTemp;
    u16 distNext;
    u16 noNext;

    target = D_801078C8_1864E8_Archerival;
    for (i = 0; i < 5; i++, target++) {
        target->dist = bestDist;
        target->no = best;
    }
    for (i = 1; i < 6; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk26 == 0) {
            if (i < 4) {
                if (actor->unk2C == 0) {
                    playerNum++;
                }
                comNum++;
            }
            num++;
        }
    }
    if (num == 0) {
        return 0;
    }
    hitPlayer = (playerNum != 0) ? hitPlayer : 0;
    hitCom = (comNum != 0) ? hitCom : 0;
    hitPlayer = (random == 1) ? 0 : hitPlayer;
    for (i = 1; i < 6; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk26 != 0) {
            continue;
        }
        if (hitPlayer) {
            if (actor->unk2C != 0) {
                continue;
            }
        } else if (hitCom) {
            if (i >= 4) {
                continue;
            }
        }
        dist = abs((s32)(obj->trans.x + D_801078EC_18650C_Archerival - actor->obj->trans.x));
        if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
        target = D_801078C8_1864E8_Archerival;
        for (j = 0; j < 5; j++, target++) {
            if (dist < target->dist) {
                distTemp = target->dist;
                noTemp = target->no;
                target->dist = dist;
                target->no = i;
                for (j++, target++; j < 5; j++, target++) {
                    distNext = target->dist;
                    noNext = target->no;
                    target->dist = distTemp;
                    target->no = noTemp;
                    distTemp = distNext;
                    noTemp = noNext;
                }
                break;
            }
        }
    }
    return best;
}

s16 func_80103C1C_18283C_Archerival(omObjData *obj, UnkActor *actor, s16 *dir, u8 *targetNo) {
    UnkActor *target;
    s16 result = FALSE;

    if (*targetNo != 0) {
        target = &D_80107920_186540_Archerival[*targetNo];
        if ((u16)abs((s32)(obj->trans.x + D_801078EC_18650C_Archerival - target->obj->trans.x)) < 8) {
            result = TRUE;
        } else {
            *dir = (s32)(target->obj->trans.x - (obj->trans.x + D_801078EC_18650C_Archerival));
        }
    } else {
        *targetNo = func_801038B4_1824D4_Archerival(obj);
    }
    return result;
}

void func_80103CF0_182910_Archerival(omObjData *obj, u16 motion, s16 start, s16 time, s16 speed) {
    func_80029BF0_2A7F0(obj->model[0], func_80029E14_2AA14(obj->motion[motion]), start, time, speed);
}

static inline void PlayArcherWalkSe(omObjData *obj) {
    if (D_80107624_186244_Archerival >= 0) {
        func_80079848_7A448(D_80107624_186244_Archerival);
    }
    D_80107624_186244_Archerival = func_80079798_7A398(0x34, obj->work[0]);
    D_80107870_186490_Archerival = 21;
}

void func_80103D7C_18299C_Archerival(omObjData *obj, s16 speed, s16 *state) {
    u16 motion = 4;
    u16 stopMotion;

    if (D_801078E6_186506_Archerival == 0) {
        motion = 1;
    }
    stopMotion = (D_801078E6_186506_Archerival != 0) ? 3 : 0;
    if (speed != 0) {
        switch (*state) {
            case 0:
                func_80103CF0_182910_Archerival(obj, motion, 0, 7, 1);
                *state = 1;
                PlayArcherWalkSe(obj);
                break;
            case 1:
                if (func_80029E3C_2AA3C(obj->model[0]) == -1.0f) {
                    func_80029B80_2A780(obj->model[0], obj->motion[motion]);
                    func_80029C74_2A874(obj->model[0], 0.0f);
                    if (speed > 0) {
                        func_80029E80_2AA80(obj->model[0], 2, 2);
                    } else {
                        func_80029E80_2AA80(obj->model[0], 6, 6);
                    }
                    *state = 2;
                }
                if (--D_80107870_186490_Archerival == 0) {
                    PlayArcherWalkSe(obj);
                }
                break;
            case 2:
                if (func_80029CE4_2A8E4(obj->model[0]) >= func_80029D0C_2A90C(obj->model[0])) {
                    func_80029B80_2A780(obj->model[0], obj->motion[motion]);
                    func_80029C74_2A874(obj->model[0], 0.0f);
                    if (speed > 0) {
                        func_80029E80_2AA80(obj->model[0], 2, 2);
                    } else {
                        func_80029E80_2AA80(obj->model[0], 6, 6);
                    }
                }
                if (--D_80107870_186490_Archerival == 0) {
                    PlayArcherWalkSe(obj);
                }
                break;
        }
        obj->trans.x += (speed > 0) ? 4.0f : -4.0f;
        if (speed > 0 && obj->trans.x > 200.0f - D_801078EC_18650C_Archerival) {
            obj->trans.x = 200.0f - D_801078EC_18650C_Archerival;
        } else if (speed < 0 && obj->trans.x < -(D_801078EC_18650C_Archerival + 200.0f)) {
            obj->trans.x = -(D_801078EC_18650C_Archerival + 200.0f);
        }
    } else if (*state != 0) {
        func_80103CF0_182910_Archerival(obj, stopMotion, 0, 7, 1);
        *state = 0;
        if (D_80107624_186244_Archerival >= 0) {
            func_80079848_7A448(D_80107624_186244_Archerival);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107660_186280_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107674_186294_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107688_1862A8_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010769C_1862BC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076B0_1862D0_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076C4_1862E4_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076DC_1862FC_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_801076F0_186310_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010770C_18632C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107720_186340_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107734_186354_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107744_186364_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107754_186374_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107760_186380_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_8010776C_18638C_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107778_186398_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107784_1863A4_Archerival);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_17_Archerival/181420", D_80107790_1863B0_Archerival);

void func_801040B0_182CD0_Archerival(omObjData *obj) {
    UnkActor *actor = D_80107920_186540_Archerival;
    UnkActor *arrowActor = &actor[11];
    omObjData *arrow = arrowActor->obj;
    s16 dir = 0;
    s16 done = FALSE;
    s16 i;
    u8 used;
    u8 no;
    f32 offset;

    switch (D_801078E6_186506_Archerival) {
        case 0:
            if (D_801078DE_1864FE_Archerival == 2) {
                if (actor->unk2C == 0) {
                    if ((u16)arrowActor->unk20 == 0 && (D_8010163C_10223C[gPlayers[obj->work[0]].port] & 0x8000)) {
                        done = TRUE;
                    } else {
                        dir = D_800F870C_F930C[gPlayers[obj->work[0]].port];
                    }
                } else if ((u16)arrowActor->unk20 == 0) {
                    done = func_80103C1C_18283C_Archerival(obj, actor, &dir, &D_80107628_186248_Archerival);
                }
                if (done) {
                    func_80103CF0_182910_Archerival(obj, 2, 0, 5, 1);
                    D_801078E6_186506_Archerival = 1;
                } else {
                    func_80103D7C_18299C_Archerival(obj, dir, &D_80107626_186246_Archerival);
                }
            } else if (D_801078DE_1864FE_Archerival == 3) {
                func_80103CF0_182910_Archerival(obj, 0, 0, 5, 1);
                if (_CheckFlag(12)) {
                    D_801078E6_186506_Archerival = 9;
                } else {
                    D_801078E6_186506_Archerival = 7;
                    actor->unk30[0] = (obj->trans.x <= 0.0f) ? -20 : 20;
                }
            }
            break;
        case 1:
            if (func_80029E3C_2AA3C(obj->model[0]) == -1.0f) {
                func_80029B80_2A780(obj->model[0], obj->motion[2]);
                func_80029C74_2A874(obj->model[0], 0.0f);
                D_801078E6_186506_Archerival = 2;
                if (arrow != NULL) {
                    func_80029EDC_2AADC(arrow->model[0], 2);
                    func_800298A4_2A4A4(arrow->model[0], 4, 0);
                    func_800298A4_2A4A4(arrow->model[0], 0x4000, 0x4000);
                    func_8002C628_2D228(arrow->model[0], obj->model[0], "item_hook");
                }
            }
            break;
        case 2:
            if (func_80029CE4_2A8E4(obj->model[0]) == 56.0f) {
                func_8007959C_7A19C(0x1D7);
            }
            if (func_80029CE4_2A8E4(obj->model[0]) >= func_80029D0C_2A90C(obj->model[0])) {
                D_801078E6_186506_Archerival = 3;
                D_80107626_186246_Archerival = 0;
                D_80107629_186249_Archerival = 0;
                if (actor->unk2C != 0) {
                    if (rand8() % 100 < 50) {
                        D_80107628_186248_Archerival = 0;
                    }
                    if (gPlayers[obj->work[0]].cpu_difficulty == 0) {
                        for (i = 0; i < 5; i++) {
                            if (D_801078C8_1864E8_Archerival[i].no == 0) {
                                break;
                            }
                        }
                        if (i >= 2) {
                            if (i < 3) {
                                D_8010762A_18624A_Archerival = i;
                            } else {
                                D_8010762A_18624A_Archerival = 3;
                            }
                            D_8010762B_18624B_Archerival = 0;
                            D_80107628_186248_Archerival = D_801078C8_1864E8_Archerival[func_801037C4_1823E4_Archerival(D_8010762A_18624A_Archerival, &D_8010762B_18624B_Archerival)].no;
                            D_80107629_186249_Archerival = rand8() % 3;
                        }
                    }
                }
            }
            break;
        case 3:
            if (D_801078DE_1864FE_Archerival != 3) {
                if (actor->unk2C == 0) {
                    if (D_8010163C_10223C[gPlayers[obj->work[0]].port] & 0x8000) {
                        done = TRUE;
                    } else {
                        dir = D_800F870C_F930C[gPlayers[obj->work[0]].port];
                    }
                } else {
                    done = func_80103C1C_18283C_Archerival(obj, actor, &dir, &D_80107628_186248_Archerival);
                    if (done && D_80107629_186249_Archerival != 0) {
                        used = D_8010762B_18624B_Archerival;
                        no = func_801037C4_1823E4_Archerival(D_8010762A_18624A_Archerival, &D_8010762B_18624B_Archerival);
                        D_8010762B_18624B_Archerival = used ^ D_8010762B_18624B_Archerival;
                        D_80107628_186248_Archerival = D_801078C8_1864E8_Archerival[no].no;
                        D_80107629_186249_Archerival--;
                        done = FALSE;
                    }
                }
            } else {
                done = TRUE;
            }
            if (done) {
                func_80103CF0_182910_Archerival(obj, 3, 0, 1, 1);
                D_801078E6_186506_Archerival = 4;
            } else {
                func_80103D7C_18299C_Archerival(obj, dir, &D_80107626_186246_Archerival);
            }
            break;
        case 4:
            if (func_80029E3C_2AA3C(obj->model[0]) == -1.0f) {
                func_80029B80_2A780(obj->model[0], obj->motion[3]);
                func_80029C74_2A874(obj->model[0], 0.0f);
                func_80079798_7A398(0x1D8, obj->work[0]);
                if (actor->unk2C == 0) {
                    func_80079D10_7A910(obj->work[0], 20, 0, 20);
                }
                D_801078E6_186506_Archerival = 5;
                if (arrow != NULL) {
                    func_800298A4_2A4A4(arrow->model[0], 0x4000, 0);
                    arrowActor->unk20 = 1;
                    arrow->trans.x = obj->trans.x + D_801078EC_18650C_Archerival;
                    arrow->trans.y = obj->trans.y + 100.0f;
                    arrow->trans.z = obj->trans.z;
                    arrow->rot.y = obj->rot.y;
                }
            }
            break;
        case 5:
            if (func_80029CE4_2A8E4(obj->model[0]) >= func_80029D0C_2A90C(obj->model[0])) {
                func_80103CF0_182910_Archerival(obj, 0, 0, 20, 1);
                D_801078E6_186506_Archerival = 6;
            }
            break;
        case 6:
            if (func_80029E3C_2AA3C(obj->model[0]) == -1.0f) {
                func_80029B80_2A780(obj->model[0], obj->motion[0]);
                func_80029C74_2A874(obj->model[0], 0.0f);
                func_80029E80_2AA80(obj->model[0], 2, 2);
                D_801078E6_186506_Archerival = 0;
                D_80107626_186246_Archerival = 0;
                D_80107628_186248_Archerival = 0;
            }
            break;
        case 7:
            if (obj->rot.y == 0.0f) {
                done = TRUE;
            } else {
                obj->rot.y += actor->unk30[0];
                if (obj->rot.y >= 360.0f || obj->rot.y <= 0.0f) {
                    obj->rot.y = 0.0f;
                    done = TRUE;
                }
            }
            if (done && func_80029E3C_2AA3C(obj->model[0]) == -1.0f) {
                D_801078E6_186506_Archerival = 8;
            }
            break;
        case 8:
            if (D_801078E0_186500_Archerival == 1) {
                func_80029B80_2A780(obj->model[0], obj->motion[5]);
                func_80029C74_2A874(obj->model[0], 0.0f);
                func_80103704_182324_Archerival(obj, 1);
                switch (gPlayers[obj->work[0]].character) {
                    case 0:
                        D_80107906_186526_Archerival = 49;
                        break;
                    case 1:
                        D_80107906_186526_Archerival = 58;
                        break;
                    case 2:
                        D_80107906_186526_Archerival = 53;
                        break;
                    case 3:
                        D_80107906_186526_Archerival = 38;
                        break;
                    case 4:
                        D_80107906_186526_Archerival = 45;
                        break;
                    case 5:
                        D_80107906_186526_Archerival = 27;
                        break;
                }
                PlayMusic(0x51);
                D_801078E6_186506_Archerival = 9;
            } else if (D_801078E0_186500_Archerival == 2) {
                func_80029B80_2A780(obj->model[0], obj->motion[6]);
                func_80029C74_2A874(obj->model[0], 0.0f);
                func_80103704_182324_Archerival(obj, 2);
                PlayMusic(0x52);
                D_801078E6_186506_Archerival = 9;
            }
            break;
        case 9:
            if (D_801078E0_186500_Archerival == 1 && D_80107906_186526_Archerival > 0) {
                if (--D_80107906_186526_Archerival == 0) {
                    func_800797DC_7A3DC(0x103, obj->work[0]);
                }
            }
            break;
    }
    if (D_801078F0_186510_Archerival) {
        offset = (D_801078E6_186506_Archerival < 7) ? 50.0f : 0.0f;
    } else {
        offset = 15.0f;
    }
    offset += obj->trans.z;
    func_80029714_2A314(obj->model[1], obj->trans.x, actor->unk38[0], offset);
}

void func_80104AEC_18370C_Archerival(omObjData *obj) {
    s8 character;
    s32 dir;
    s32 file;
    s32 bowDir = 0x270000;
    MgPlayerData *data;
    s16 i;

    D_80107920_186540_Archerival[0].unk2C = gPlayers[obj->work[0]].flags & 1;
    character = gPlayers[obj->work[0]].character;
    D_801078F0_186510_Archerival = (character == 5);
    dir = D_800CD438_CE038[character][1];
    file = D_800CD438_CE038[character][3];
    D_801078EC_18650C_Archerival = D_801073B0_185FD0_Archerival[character];
    obj->data = func_80027154_27D54(sizeof(MgPlayerData), 0x7918);
    func_800B0EF0_B1AF0(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->unkE8 = func_80027154_27D54(obj->mtncnt * 12, 0x7918);
    data->unk57 = gPlayers[obj->work[0]].port;
    obj->model[0] = func_80018A98_19698(dir | file, 0x6A9);
    for (i = 0; i < 3; i++) {
        dir = D_801075F8_186218_Archerival[character] << 16;
        D_801078F8_186518_Archerival[i] = DataRead(dir | D_80107604_186224_Archerival[i]);
    }
    D_80107904_186524_Archerival = func_8003D8F0_3E4F0(D_800FC834_FD434[obj->model[0]].hmf, D_801078F8_186518_Archerival[0], 0, D_8010760C_18622C_Archerival[character]);
    func_80029A8C_2A68C(obj->model[0]);
    func_80029AFC_2A6FC(obj->model[0]);
    obj->model[1] = func_80018A30_19630(1, 0xA9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    func_80029A8C_2A68C(obj->model[1]);
    func_80029AFC_2A6FC(obj->model[1]);
    func_800B1F50_B2B50(D_800FC834_FD434[obj->model[1]].mtx, 0.0f, 15.0f, 0.0f);
    func_800298A4_2A4A4(obj->model[1], 0x60, 0x20);
    func_800298A4_2A4A4(obj->model[1], 0x180, 0);
    func_80018CCC_198CC(obj, 0, dir | D_801073EC_18600C_Archerival[character][0].no);
    func_80018CCC_198CC(obj, 1, dir | D_801073EC_18600C_Archerival[character][1].no);
    func_80018CCC_198CC(obj, 2, dir | D_801073EC_18600C_Archerival[character][2].no);
    func_80018CCC_198CC(obj, 3, dir | D_801073EC_18600C_Archerival[character][3].no);
    func_80018CCC_198CC(obj, 4, dir | D_801073EC_18600C_Archerival[character][4].no);
    func_80018CCC_198CC(obj, 5, dir | D_801073EC_18600C_Archerival[character][7].no);
    func_80018CCC_198CC(obj, 6, dir | D_801073EC_18600C_Archerival[character][8].no);
    data->unk52 = 0;
    data->unkB4 = 1.0f;
    data->unkD0 = 0xFFFF;
    data->unk38 = 1000.0f;
    data->unk50 = 0;
    func_80029B80_2A780(obj->model[0], obj->motion[0]);
    func_80029C74_2A874(obj->model[0], 0.0f);
    func_80029E80_2AA80(obj->model[0], 2, 2);
    func_8000C024_CC24(obj, 0, 2);
    obj->model[9] = func_80018A98_19698(D_801073EC_18600C_Archerival[character][5].no | bowDir, 0xAAD);
    func_80023DAC_249AC(obj->model[9], D_80107598_1861B8_Archerival[character][0], obj->model[0], D_801075C8_1861E8_Archerival[character][0]);
    func_80029A8C_2A68C(obj->model[9]);
    obj->model[10] = func_80018A98_19698(D_801073EC_18600C_Archerival[character][6].no | bowDir, 0xAAD);
    func_80023DAC_249AC(obj->model[10], D_80107598_1861B8_Archerival[character][1], obj->model[0], D_801075C8_1861E8_Archerival[character][1]);
    func_80029A8C_2A68C(obj->model[10]);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 225.0f;
    obj->rot.y = 180.0f;
    D_80107920_186540_Archerival[0].unk38[0] = obj->trans.y;
    func_8010281C_18143C_Archerival(obj->work[0]);
    func_80029EDC_2AADC(obj->model[0], 2);
    func_80029EDC_2AADC(obj->model[1], 2);
    func_80029EDC_2AADC(obj->model[9], 2);
    func_80029EDC_2AADC(obj->model[10], 2);
    obj->func = func_801040B0_182CD0_Archerival;
}

static inline UnkActor *GetArcherActor(s32 actorNo) {
    UnkActor *actor = D_80107920_186540_Archerival;

    return &actor[actorNo];
}

static inline s32 GetPlayerArcherNo(s32 playerNo) {
    switch (playerNo) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
        case 0:
            return 0;
    }
}

void func_8010506C_183C8C_Archerival(void) {
    UnkActor *actor = D_80107920_186540_Archerival;
    omObjData *obj;
    u16 no;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    no = GetPlayerArcherNo(i);
    obj = omAddObj(100, 11, 60, -1, func_80104AEC_18370C_Archerival);
    obj->work[0] = actor->unk2E = no;
    actor->obj = obj;
    D_800FFFD8_100BD8[D_800FC87A_FD47A] = obj;
    D_800FC87A_FD47A++;
}

void func_80105180_183DA0_Archerival(f32 x, f32 y, f32 z, u8 num) {
    ArcherCoin *coin;
    u16 i;

    for (i = 0; i < num; i++) {
        if (D_801078EB_18650B_Archerival >= 5) {
            break;
        }
        coin = &D_80107878_186498_Archerival[D_801078EB_18650B_Archerival++];
        coin->pos.x = x;
        coin->pos.y = y;
        coin->pos.z = z;
        coin->active = 1;
        coin->delay = i * 5;
    }
}

void func_8010520C_183E2C_Archerival(omObjData *obj, UnkActor *actor, s16 dir) {
    ArcherVoice voice = { { 0x1DB, 0x1DD, 0x1DA } };
    UnkActor *arrowActor = &D_80107920_186540_Archerival[11];
    omObjData *arrow = arrowActor->obj;
    s16 left = obj->trans.x - 27.0f;
    s16 right = obj->trans.x + 27.0f;
    s16 z = obj->trans.z;
    s16 arrowX = arrow->trans.x;
    f32 arrowZ = arrow->trans.z - 84.0f;
    s16 front = arrowZ + 11.75f + 1.0f;
    s16 back = arrowZ;
    u8 num;

    if ((u16)arrowActor->unk20 == 2) {
        if (front > z && back < z) {
            if (left <= arrowX && right >= arrowX) {
                arrowActor->unk20 = 0;
                func_800298A4_2A4A4(arrow->model[0], 4, 4);
                func_8007959C_7A19C(0x1D9);
                if (D_801078DE_1864FE_Archerival == 2) {
                    if (obj->work[0] < 4) {
                        D_801078E8_186508_Archerival++;
                        func_800797DC_7A3DC(0x1DF, obj->work[0]);
                        actor->unk26 = 1;
                        if (actor->unk2C == 0) {
                            func_80079D10_7A910(obj->work[0], 20, 0, 20);
                        }
                    } else {
                        num = D_801073D4_185FF4_Archerival[obj->work[0]];
                        func_8007959C_7A19C(voice.seId[obj->work[0] - 4]);
                        actor->unk26 = 1;
                        func_80105180_183DA0_Archerival(obj->trans.x, obj->trans.y + 50.0f, obj->trans.z + 30.0f, num);
                        D_801078EA_18650A_Archerival += num;
                    }
                }
                func_80029714_2A314(obj->model[1], arrow->trans.x, arrow->trans.y, obj->trans.z + 30.0f);
                func_800298A4_2A4A4(obj->model[1], 4, 0);
            }
        }
    }
}

s16 func_8010549C_1840BC_Archerival(omObjData *obj, UnkActor *actor, s16 speed) {
    s16 left = obj->trans.x + speed - 27.0f;
    s16 right = obj->trans.x + speed + 27.0f;
    s16 blocked = 0;
    s16 moved = speed;
    UnkActor *arrowActor;
    omObjData *other;
    s16 otherLeft;
    s16 otherRight;
    s16 front;
    s16 back;
    f32 arrowZ;
    s16 i;

    if (speed > 0 && obj->trans.x >= 200.0f) {
        obj->trans.x = 200.0f;
        blocked = speed;
        speed = 0;
        moved = 0;
    } else if (speed < 0 && obj->trans.x <= -200.0f) {
        obj->trans.x = -200.0f;
        blocked = speed;
        speed = 0;
        moved = 0;
    } else if (speed != 0) {
        for (i = 1; i < 6; i++) {
            actor = &D_80107920_186540_Archerival[i];
            if (actor->unk2E == obj->work[0] || actor->unk26 != 0) {
                continue;
            }
            other = actor->obj;
            otherLeft = other->trans.x - 27.0f;
            otherRight = other->trans.x + 27.0f;
            if (speed > 0) {
                if (right >= otherLeft && left < otherRight) {
                    obj->trans.x = otherLeft - 27;
                    blocked = speed;
                    speed = 0;
                    break;
                }
            } else {
                if (otherRight >= left && otherLeft < right) {
                    obj->trans.x = otherRight + 27;
                    blocked = speed;
                    speed = 0;
                    break;
                }
            }
        }
        arrowActor = &D_80107920_186540_Archerival[11];
        other = arrowActor->obj;
        arrowZ = other->trans.z - 84.0f;
        front = arrowZ + 11.75f + 1.0f;
        back = arrowZ;
        if (speed != 0) {
            if ((u16)arrowActor->unk20 == 2) {
                if ((!(obj->trans.z < front) || !(obj->trans.z > back)) && obj->trans.z >= back && obj->trans.z < other->trans.z + 10.0f) {
                    if (other->trans.x >= left && other->trans.x <= right) {
                        if (speed > 0) {
                            if (obj->trans.x < other->trans.x) {
                                speed = 0;
                            }
                        } else if (obj->trans.x > other->trans.x) {
                            speed = 0;
                        }
                    }
                }
            }
        }
    }
    if (speed != 0) {
        obj->trans.x += speed;
        if (speed <= 0) {
            obj->rot.y = 180.0f;
        } else {
            obj->rot.y = 0.0f;
        }
    }
    if (blocked != 0) {
        if (blocked <= 0) {
            obj->rot.y = 180.0f;
        } else {
            obj->rot.y = 0.0f;
        }
    }
    return moved;
}

void func_80105878_184498_Archerival(omObjData *obj, UnkActor *actor) {
    ArcherSpeed speeds = { { 1, 2, 3 } };
    UnkActor *arrowActor = &D_80107920_186540_Archerival[11];
    omObjData *arrow = arrowActor->obj;
    s16 front = arrow->trans.z - 84.0f + 11.75f + 1.0f;
    s16 speed;
    s16 left;
    s16 right;
    s16 dir;
    s16 dodge;
    s8 stick;
    u8 level;
    s32 pad[2]; // unused, but the stack frame has room for it

    if (obj->work[0] < 4) {
        level = gPlayers[obj->work[0]].cpu_difficulty;
    } else {
        level = 3;
    }
    if ((u16)arrowActor->unk20 == 0) {
        actor->unk24 = 0;
    } else if (actor->unk24 == 0) {
        actor->unk24 = (rand8() % 100 < D_801073D4_185FF4_Archerival[level]) ? 1 : 2;
    }
    speed = 0;
    dodge = FALSE;
    if (D_801078DE_1864FE_Archerival == 2) {
        if (actor->unk2C == 0) {
            stick = D_800F870C_F930C[gPlayers[obj->work[0]].port];
            speed = stick;
            if (stick != 0) {
                speed = (stick > 0) ? 2 : -2;
                func_8010549C_1840BC_Archerival(obj, actor, speed);
            }
        } else {
            if (actor->unk24 & 1) {
                if (obj->trans.z <= front) {
                    left = obj->trans.x - 27.0f;
                    right = obj->trans.x + 27.0f;
                    if (left <= arrow->trans.x && arrow->trans.x <= right) {
                        if (arrow->trans.x - 27.0f <= -196.0f) {
                            dir = 1;
                        } else if (arrow->trans.x + 27.0f >= 196.0f) {
                            dir = -1;
                        } else {
                            dir = obj->trans.x - arrow->trans.x;
                        }
                        speed = speeds.speed[actor->unk28];
                        if (dir < 0) {
                            speed = ~speed + 1;
                        }
                        dodge = TRUE;
                    }
                }
            }
            if (!dodge) {
                if (--actor->unk2A != 0) {
                    speed = actor->unk30[0];
                } else {
                    speed = speeds.speed[actor->unk28];
                    if (rand8() & 1) {
                        speed = ~speed + 1;
                    }
                    actor->unk2A = (rand8() % 5 + 1) * 15;
                }
            }
            if (func_8010549C_1840BC_Archerival(obj, actor, speed) == 0) {
                speed = ~speed + 1;
            }
            if (speed != 0) {
                actor->unk30[0] = speed;
            }
        }
    }
    func_8010520C_183E2C_Archerival(obj, actor, speed);
}

void func_80105C84_1848A4_Archerival(omObjData *obj, UnkActor *actor) {
    switch (actor->unk26) {
        case 0:
            func_80105878_184498_Archerival(obj, actor);
            break;
        case 1:
            if (obj->rot.y != 0.0f) {
                obj->rot.x += 4.0f;
                if (obj->rot.x >= 120.0f) {
                    obj->rot.x = 120.0f;
                }
            } else {
                if (obj->rot.x == 0.0f) {
                    obj->rot.x = 360.0f;
                }
                obj->rot.x -= 4.0f;
                if (obj->rot.x <= 240.0f) {
                    obj->rot.x = 240.0f;
                }
            }
            obj->trans.y -= 1.3f;
            obj->trans.z += 0.4f;
            if (obj->trans.y < 0.0f) {
                actor->unk26 = 2;
            }
            break;
        case 2:
            break;
    }
}

void func_80105DD0_1849F0_Archerival(omObjData *obj) {
    UnkActor *actor;
    s16 i;

    for (i = 1; i < 4; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk2E == obj->work[0]) {
            break;
        }
    }
    func_80105C84_1848A4_Archerival(obj, actor);
}

void func_80105E38_184A58_Archerival(omObjData *obj) {
    ArcherPlayerFiles files = { {
        { 0, 0 },
        { 0, 1 },
        { 0, 2 },
        { 0, 3 },
        { 0, 4 },
        { 0, 5 },
    } };
    UnkActor *actor;
    u8 character;
    u8 posNo;
    s16 i;

    for (i = 1; i < 4; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk2E == obj->work[0]) {
            break;
        }
    }
    character = gPlayers[obj->work[0]].character;
    posNo = func_801037C4_1823E4_Archerival(5, &D_801078DC_1864FC_Archerival);
    obj->trans.x = D_80107390_185FB0_Archerival[posNo].x;
    obj->trans.y = D_80107390_185FB0_Archerival[posNo].y;
    obj->trans.z = D_80107390_185FB0_Archerival[posNo].z;
    obj->model[0] = func_80018A98_19698(files.file[character].no | 0x270000, 0x2B9);
    obj->model[1] = func_80018A98_19698(10, 0x28D);
    func_800297E8_2A3E8(obj->model[1], 0.4f, 0.4f, 0.4f);
    if (gPlayers[obj->work[0]].flags & 1) {
        actor->unk2C = 1;
    } else {
        actor->unk2C = 0;
        func_8010281C_18143C_Archerival(obj->work[0]);
    }
    actor->unk30[0] = 0;
    actor->unk28 = actor->unk2A = 1;
    actor->unk26 = 0;
    actor->unk24 = 0;
    func_80029EDC_2AADC(obj->model[0], 1);
    func_80029EDC_2AADC(obj->model[1], 1);
    obj->func = func_80105DD0_1849F0_Archerival;
}

static inline void SetArcherPlayer(UnkActor *actor, omObjData *obj, s32 playerNo) {
    u16 no;

    switch ((s16)playerNo) {
        case 1:
            no = 1;
            break;
        case 2:
            no = 2;
            break;
        case 3:
            no = 3;
            break;
        default:
        case 0:
            no = 0;
            break;
    }
    obj->work[0] = actor->unk2E = no;
    actor->obj = obj;
}

void func_80106064_184C84_Archerival(void) {
    UnkActor *actor;
    omObjData *obj;
    s32 playerNo;
    s32 actorNo;
    s16 i;

    D_801078DC_1864FC_Archerival = 4;
    actorNo = 1;
    for (i = 0; i < 4; i++) {
        if (D_80107920_186540_Archerival[0].unk2E == i) {
            continue;
        }
        actor = (UnkActor *)(actorNo * sizeof(UnkActor) + (u32)D_80107920_186540_Archerival);
        obj = omAddObj(300, 2, 1, -1, func_80105E38_184A58_Archerival);
        playerNo = i;
        SetArcherPlayer(actor, obj, playerNo);
        actorNo++;
    }
}

void func_8010618C_184DAC_Archerival(omObjData *obj) {
    UnkActor *actor;
    s16 i;

    for (i = 4; i < 6; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk2E == obj->work[0]) {
            break;
        }
    }
    func_80105C84_1848A4_Archerival(obj, actor);
}

void func_801061F4_184E14_Archerival(omObjData *obj) {
    ArcherDummyFiles files = { {
        { 0, 6 },
        { 0, 7 },
        { 0, 8 },
    } };
    UnkActor *actor;
    u8 type;
    u8 posNo;
    s16 i;

    for (i = 4; i < 6; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk2E == obj->work[0]) {
            break;
        }
    }
    type = actor->unk2E - 4;
    if (++D_8010762C_18624C_Archerival == 1) {
        D_801078DC_1864FC_Archerival ^= 4;
    }
    posNo = func_801037C4_1823E4_Archerival(5, &D_801078DC_1864FC_Archerival);
    obj->trans.x = D_80107390_185FB0_Archerival[posNo].x;
    obj->trans.y = D_80107390_185FB0_Archerival[posNo].y;
    obj->trans.z = D_80107390_185FB0_Archerival[posNo].z;
    obj->model[0] = func_80018A98_19698(files.file[type].no | 0x270000, 0x2B9);
    obj->model[1] = func_80018A98_19698(10, 0x28D);
    func_800297E8_2A3E8(obj->model[1], 0.4f, 0.4f, 0.4f);
    actor->unk2C = 1;
    actor->unk30[0] = 0;
    actor->unk2A = 1;
    actor->unk28 = actor->unk2E - 4;
    actor->unk26 = 0;
    actor->unk24 = 0;
    func_80029EDC_2AADC(obj->model[0], 1);
    func_80029EDC_2AADC(obj->model[1], 1);
    obj->func = func_8010618C_184DAC_Archerival;
}

void func_801063FC_18501C_Archerival(void) {
    UnkActor *actor;
    omObjData *obj;
    u8 used;
    s16 i;

    i = 0;
    used = 0;
    for (; i < 2; i++) {
        actor = &D_80107920_186540_Archerival[4 + i];
        obj = omAddObj(400, 2, 1, -1, func_801061F4_184E14_Archerival);
        obj->work[0] = actor->unk2E = func_801037C4_1823E4_Archerival(3, &used) + 4;
        actor->obj = obj;
    }
}

void func_801064BC_1850DC_Archerival(omObjData *obj) {
    UnkActor *actor;
    ArcherCoin *coin;
    s16 i;

    for (i = 12; i < 17; i++) {
        actor = &D_80107920_186540_Archerival[i];
        if (actor->unk2E == obj->work[0]) {
            break;
        }
    }
    coin = &D_80107878_186498_Archerival[i - 12];
    switch ((u16)actor->unk20) {
        case 0:
            if (coin->active) {
                if (coin->delay == 0) {
                    obj->trans.x = coin->pos.x;
                    obj->trans.y = coin->pos.y;
                    obj->trans.z = coin->pos.z;
                    func_800298A4_2A4A4(obj->model[0], 4, 0);
                    actor->unk20 = 1;
                    actor->unk38[0] = 15.0f;
                    func_8007959C_7A19C(9);
                } else {
                    coin->delay--;
                }
            }
            break;
        case 1:
            obj->trans.y += actor->unk38[0];
            actor->unk38[0] += -1.5f;
            if (actor->unk38[0] <= 0.0f) {
                actor->unk22 = 8;
                actor->unk20 = 2;
            }
            break;
        case 2:
            if (actor->unk22-- == 0) {
                func_800298A4_2A4A4(obj->model[0], 4, 4);
                func_80029714_2A314(obj->model[1], obj->trans.x, obj->trans.y + 10.0f, obj->trans.z + 20.0f);
                func_800298A4_2A4A4(obj->model[1], 4, 0);
                actor->unk20 = 3;
            }
            break;
    }
}

void func_801066C0_1852E0_Archerival(omObjData *obj) {
    u16 id;
    u32 time;

    obj->model[0] = func_80018A98_19698(7, 0x68D);
    id = func_80018D64_19964(14, 0xA89, 8);
    obj->model[0] = D_800F86D8_F92D8[id].unk00;
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    time = func_800A4890_A5490() / 16 % 300;
    time /= 100;
    func_8003E808_3F408(D_800F86D8_F92D8[id].unk02, time);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    func_800298A4_2A4A4(obj->model[0], 4, 4);
    obj->model[1] = func_80018A98_19698(8, 0x68D);
    func_800297E8_2A3E8(obj->model[1], 0.6f, 0.6f, 0.6f);
    func_8002CDF0_2D9F0(obj->model[1], 0x3F, 0x1F, 0, 0x3F);
    func_80029EDC_2AADC(obj->model[0], 1);
    func_80029EDC_2AADC(obj->model[1], 1);
    obj->func = func_801064BC_1850DC_Archerival;
}

void func_8010687C_18549C_Archerival(void) {
    UnkActor *actor;
    omObjData *obj;
    s16 i;

    for (i = 0; i < 5; i++) {
        actor = &D_80107920_186540_Archerival[12 + i];
        obj = omAddObj(600, 2, 2, -1, func_801066C0_1852E0_Archerival);
        obj->work[0] = actor->unk2E = i;
        actor->obj = obj;
    }
}

void func_8010691C_18553C_Archerival(omObjData *obj) {
    if (D_80107630_186250_Archerival != 0) {
        D_80107630_186250_Archerival--;
        if (D_80107630_186250_Archerival == 0) {
            func_8006D518_6E118();
        }
    }
    if (D_801078E4_186504_Archerival != 0) {
        D_801078E4_186504_Archerival--;
    }
}

void func_8010697C_18559C_Archerival(omObjData *obj) {
    if (D_801078E2_186502_Archerival != 0) {
        D_801078E2_186502_Archerival--;
    }
    func_8006D4D0_6E0D0((D_801078E2_186502_Archerival + 29) / 30);
    if (D_801078DE_1864FE_Archerival == 3) {
        D_801078E4_186504_Archerival = 60;
        func_800691FC_69DFC(3);
        func_800794A8_7A0A8(40);
        obj->func = func_8010691C_18553C_Archerival;
        D_801078E2_186502_Archerival = 0;
    }
}

void func_80106A30_185650_Archerival(omObjData *obj) {
    func_800691FC_69DFC(10, 30, 160, 28);
    obj->func = func_8010697C_18559C_Archerival;
}

void func_80106A70_185690_Archerival(omObjData *obj) {
    switch (D_801078DE_1864FE_Archerival) {
        case 1:
            if (D_801078E2_186502_Archerival == 0) {
                func_800691FC_69DFC(0);
                D_801078E2_186502_Archerival++;
            }
            break;
        case 2:
            obj->func = func_80106A30_185650_Archerival;
            break;
    }
}

static inline s16 IsArcherWinner(omObjData *obj) {
    s16 win = FALSE;

    if (D_801078E0_186500_Archerival == 1) {
        if (gPlayers[obj->work[0]].group == 0) {
            win = TRUE;
        }
    } else {
        if (gPlayers[obj->work[0]].group != 0) {
            win = TRUE;
        }
    }
    return win;
}

void func_80106AE4_185704_Archerival(void) {
    omObjData *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        obj = GetArcherActor(i)->obj;
        if (obj != NULL) {
            if (IsArcherWinner(obj)) {
                gPlayers[obj->work[0]].coins_mg_bonus = 10;
            }
        }
    }
}

void func_80106BDC_1857FC_Archerival(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106C00_185820_Archerival(omObjData *obj) {
    s16 i;

    if (func_8008F618_90218() == 0) {
        for (i = 0; i < 3; i++) {
            DataClose(D_801078F8_186518_Archerival[i]);
        }
        obj->func = func_80106BDC_1857FC_Archerival;
    }
}

void func_80106C80_1858A0_Archerival(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_80106C00_185820_Archerival;
    }
}

void func_80106CD8_1858F8_Archerival(omObjData *obj) {
    u8 character[4];
    omObjData *playerObj;
    GW_PLAYER *player;
    s16 no;
    s16 i;

    switch (D_801078DE_1864FE_Archerival) {
        case 0:
            if (D_801078E2_186502_Archerival == 0) {
                PlayMusic(0x20);
            }
            if (D_801078E2_186502_Archerival++ > 30) {
                D_801078DE_1864FE_Archerival = 1;
                D_801078E2_186502_Archerival = 0;
            }
            break;
        case 1:
            if (func_80069538_6A138() == 0) {
                D_801078DE_1864FE_Archerival = 2;
                D_801078E2_186502_Archerival = 901;
            }
            break;
        case 2:
            if (D_801078E2_186502_Archerival == 0 || D_801078E8_186508_Archerival >= 3) {
                D_801078DE_1864FE_Archerival = 3;
            }
            break;
        case 3:
            if (func_80069538_6A138() == 0 && D_801078E6_186506_Archerival >= 7) {
                D_801078E0_186500_Archerival = (D_801078E8_186508_Archerival == 3) ? 1 : 2;
                D_801078DE_1864FE_Archerival = 4;
                D_801078E2_186502_Archerival = 0;
                if (!_CheckFlag(12)) {
                    if (D_801078E0_186500_Archerival == 1) {
                        character[0] = gPlayers[D_80107920_186540_Archerival[0].obj->work[0]].character;
                        func_800691FC_69DFC(6, character[0]);
                        D_801078E2_186502_Archerival = 120;
                    } else {
                        no = 0;
                        for (i = 1; i < 4; i++) {
                            playerObj = GetArcherActor(i)->obj;
                            character[no++] = gPlayers[playerObj->work[0]].character;
                        }
                        func_800691FC_69DFC(0x15, character[0], character[1], character[2]);
                        D_801078E2_186502_Archerival = 168;
                    }
                }
                func_80106AE4_185704_Archerival();
                playerObj = D_80107920_186540_Archerival[0].obj;
                player = &gPlayers[playerObj->work[0]];
                player->coins_mg = D_801078EA_18650A_Archerival;
            }
            break;
        case 4:
            if (_CheckFlag(12)) {
                if (D_801078E4_186504_Archerival == 0) {
                    D_801078DE_1864FE_Archerival = 5;
                }
            } else {
                D_801078E2_186502_Archerival--;
                if (D_801078E2_186502_Archerival == 0) {
                    D_801078DE_1864FE_Archerival = 5;
                }
            }
            break;
        case 5:
            InitFadeOut(0, 20);
            obj->func = func_80106C00_185820_Archerival;
            break;
    }
    func_801028A0_1814C0_Archerival();
}

void func_80106FCC_185BEC_Archerival(omObjData *obj) {
    func_801072E0_185F00_Archerival();
    func_80107364_185F84_Archerival();
    func_80102B78_181798_Archerival();
    func_80102F64_181B84_Archerival();
    func_801036C8_1822E8_Archerival();
    func_8010506C_183C8C_Archerival();
    func_80106064_184C84_Archerival();
    func_801063FC_18501C_Archerival();
    func_8010687C_18549C_Archerival();
    InitFadeIn(0, 16);
    obj->func = func_80106CD8_1858F8_Archerival;
    D_801078DE_1864FE_Archerival = 0;
    D_801078E2_186502_Archerival = 0;
    D_801078E4_186504_Archerival = 0;
    D_801078E8_186508_Archerival = 0;
    D_801078EA_18650A_Archerival = 0;
    D_801078E0_186500_Archerival = 0;
    D_801078EB_18650B_Archerival = 0;
    D_801078E6_186506_Archerival = 0;
    omAddObj(900, 0, 0, -1, func_80106A70_185690_Archerival);
}

const s16 D_80107860_186480_Archerival[] = { -0x7DA0, -0x7D9F, -0x7D9E, 0 };

void func_801070A8_185CC8_Archerival(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 64, 64, 64);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, 0.0f, 100.0f, 100.0f);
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
    omAddObj(1000, 0, 0, -1, func_80106FCC_185BEC_Archerival);
    omAddObj(1000, 0, 0, -1, func_80106C80_1858A0_Archerival);
    func_8007273C_7333C(D_80107860_186480_Archerival, 0);
    func_8007273C_7333C(D_80107860_186480_Archerival, 1);
}
