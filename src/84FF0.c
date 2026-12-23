#include "common.h"
#include "stdarg.h"
#include "game/vibrator.h"
#include "types.h"

void func_8008DCDC_8E8DC(u32 mesId);
extern s8 D_800ED8E6_EE4E6;
extern s16 D_800ED8E8_EE4E8;
extern u8 D_800ED8E9_EE4E9;
extern s16 D_800ED8EA_EE4EA;
extern s8 D_8010106E_101C6E[5];

typedef struct UnkWinIconTbl {
    /* 0x00 */ u32 file;
    /* 0x04 */ u32 fileAlt;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
} UnkWinIconTbl;

typedef struct UnkStruct_800CDA88 {
    /* 0x00 */ s16 unk0[4];
    /* 0x08 */ s16 unk8;
} UnkStruct_800CDA88;

extern s32 D_800ED680_EE280;
extern s32 D_800ED684_EE284;
extern s32 D_800ED688_EE288;
extern s32 D_800CD5B0_CE1B0;
extern s16 D_800ED6B0_EE2B0[4];
extern s16 D_800ED8A8_EE4A8;
extern functionListEntry D_800ED890_EE490;
extern functionListEntry D_800ED89C_EE49C;
extern s16 D_800ED8E4_EE4E4;
extern UnkWinIconTbl D_800CD988_CE588[];
extern s16 D_800ED8B8_EE4B8[12];
extern u8 D_800F9512_FA112;
extern UnkStruct_800CDA88 D_800FA048_FAC48[];
extern u8 D_800FD808_FE408;
extern u8 D_801026D4_1032D4;
extern u8 D_800CDA98_CE698[];
extern u8 *D_800CDAB0_CE6B0[];
extern u8 D_801013FA_101FFA;

void func_8003F710_40310(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void func_8003FED8_40AD8(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height, s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt);
void func_80086C08_87808(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt);
void func_8003F93C_4053C(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile,
                        s32 tmem);
void func_80040148_40D48(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile,
                        s32 tmem);
void func_800404B0_410B0(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height, s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void func_80088540_89140(s16 *contId);
void func_80088080_88C80(void);
void func_80088510_89110(s16);
void func_800884DC_890DC(s16 *contId);
void func_8008857C_8917C(s16);
s16 func_8008925C_89E5C(s32 arg0);
s16 func_800896A0_8A2A0(s16, s16);
s32 func_8008A6DC_8B2DC(TextWindow *);
s32 func_8008A700_8B300(TextWindow *, s32);
s32 func_8008A7A0_8B3A0(TextWindow *window);
s32 func_8008A7E8_8B3E8(TextWindow *);
void func_8008A834_8B434(TextWindow *);
void func_8008A8C0_8B4C0(TextWindow *);
void *func_8008B3BC_8BFBC(s16);
void func_8008B66C_8C26C(TextWindow *);
void func_8008A960_8B560(s16);
void func_8008AA44_8B644(s16 win);
s32 func_8008AA90_8B690(s16, s16);
void func_8008B154_8BD54(s16 id, s16 x, s16 y, s16 w, s16 h);
void func_8008B62C_8C22C(s16 arg0);
void func_8008D0BC_8DCBC(s16, s16, s16, s16, s16);
void func_8008D12C_8DD2C(u16 *buf);
s16 func_8008D250_8DE50(TextWindow *);
u8 func_8008D3C8_8DFC8(u8 *arg0);
void func_8008D8BC_8E4BC(u8 *src, u8 *dst);
void func_8008DAC0_8E6C0(s8);

extern OSPfs D_800ED6C0_EE2C0[4];
extern VibratorState D_800ED860_EE460[4];

void func_800885AC_891AC(VibratorSetting *setting);

#define INR(x, hi) ((0.0f <= (x)) & ((x) < (hi)))

extern f32 D_800ED660_EE260[8];

s32 DispCheck(f32 *quad);
void func_8008C828_8D428(TextWindow *, TextWindowUnkF4 *);
typedef struct MgModelObjPart {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 ofsY;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
} MgModelObjPart;
typedef struct MgModelObjWork {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ void (*init)(omObjData *);
    /* 0x008 */ void (*update)(omObjData *);
    /* 0x00C */ void (*draw)(omObjData *);
    /* 0x010 */ Vec unk10;
    /* 0x01C */ f32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ MgModelObjPart partsA[10];
    /* 0x13C */ MgModelObjPart partsB[10];
    /* 0x254 */ s16 unk254[23];
    /* 0x282 */ u16 unk282;
    /* 0x284 */ u16 unk284;
    /* 0x286 */ u16 unk286;
    /* 0x288 */ u16 unk288;
    /* 0x28A */ u16 unk28A;
    /* 0x28C */ u16 unk28C;
    /* 0x28E */ u16 unk28E;
} MgModelObjWork;
void func_800873D8_87FD8(omObjData *);
void func_80087D4C_8894C(omObjData *);
void func_80087F48_88B48(omObjData *);
typedef struct MgObjCallbacks {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void (*init)(omObjData *);
    /* 0x08 */ void (*update)(omObjData *);
    /* 0x0C */ void (*draw)(omObjData *);
} MgObjCallbacks;

s32 SprDispCheck(HuSprite *sprite) {
    HuSprite_Unk84_Unk00_Struct *cel;
    f32 sinVal;
    f32 cosVal;
    f32 x0, y0, x1, y1;

    cel = &sprite->unk_84->unk00[sprite->unk_90];
    sinVal = func_800B83C0_B8FC0(sprite->unk_20);
    cosVal = func_800B7890_B8490(sprite->unk_20);
    if (!(sprite->unk_24 & 0x10000)) {
        x0 = -cel->unk08 * sprite->unk_18;
        y0 = -cel->unk0A * sprite->unk_1C;
        x1 = (cel->unk04 - cel->unk08) * sprite->unk_18;
        y1 = (cel->unk06 - cel->unk0A) * sprite->unk_1C;
    } else {
        x0 = sprite->unk_3C;
        y0 = sprite->unk_3E;
        x1 = sprite->unk_40;
        y1 = sprite->unk_42;
    }
    D_800ED660_EE260[0] = cosVal * x0 + sinVal * y0 + sprite->unk_04;
    D_800ED660_EE260[1] = -sinVal * x0 + cosVal * y0 + sprite->unk_08;
    D_800ED660_EE260[2] = cosVal * x1 + sinVal * y0 + sprite->unk_04;
    D_800ED660_EE260[3] = -sinVal * x1 + cosVal * y0 + sprite->unk_08;
    D_800ED660_EE260[4] = cosVal * x1 + sinVal * y1 + sprite->unk_04;
    D_800ED660_EE260[5] = -sinVal * x1 + cosVal * y1 + sprite->unk_08;
    D_800ED660_EE260[6] = cosVal * x0 + sinVal * y1 + sprite->unk_04;
    D_800ED660_EE260[7] = -sinVal * x0 + cosVal * y1 + sprite->unk_08;
    return DispCheck(D_800ED660_EE260);
}

s32 DispCheck(f32 *quad) {
    s32 i;
    s32 j;
    f32 dx;
    f32 dy;
    f32 t;
    f32 p;
    f32 cx;
    f32 cy;

    for (i = 0; i < 4; i++) {
        if (0.0f <= quad[i * 2] && quad[i * 2] < 320.0f && 0.0f <= quad[i * 2 + 1] && quad[i * 2 + 1] < 240.0f) {
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        j = i + 1;
        if (j >= 4) {
            j = 0;
        }
        dx = quad[j * 2] - quad[i * 2];
        dy = quad[j * 2 + 1] - quad[i * 2 + 1];
        if (dy != 0.0f) {
            t = (0.0f - quad[i * 2 + 1]) / dy;
            if (INR(t, 1.0f)) {
                p = quad[i * 2] + t * dx;
                if (INR(p, 320.0f)) {
                    return 1;
                }
            }
            t = (240.0f - quad[i * 2 + 1]) / dy;
            if (INR(t, 1.0f)) {
                p = quad[i * 2] + t * dx;
                if (INR(p, 320.0f)) {
                    return 1;
                }
            }
        }
        if (dx != 0.0f) {
            t = (0.0f - quad[i * 2]) / dx;
            if (INR(t, 1.0f)) {
                p = quad[i * 2 + 1] + t * dy;
                if (INR(p, 240.0f)) {
                    return 1;
                }
            }
            t = (320.0f - quad[i * 2]) / dx;
            if (INR(t, 1.0f)) {
                p = quad[i * 2 + 1] + t * dy;
                if (INR(p, 240.0f)) {
                    return 1;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        j = i + 1;
        if (j >= 4) {
            j = 0;
        }
        dx = quad[j * 2] - quad[i * 2];
        dy = quad[j * 2 + 1] - quad[i * 2 + 1];
        cx = 160.0f - quad[j * 2];
        cy = 120.0f - quad[j * 2 + 1];
        if (dx * cy - dy * cx < 0.0f) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", SprDisp);

INCLUDE_ASM("asm/nonmatchings/84FF0", PutSprite);

void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprite_Unk84_Unk00_Struct *tex = &sprite->unk_84->unk00[sprite->unk_90];
    Gfx *gfx = *gdl;

    switch (D_800ED688_EE288) {
        case 0:
            gDPLoadTextureTile_4b(gfx++, 0x02000000, D_800ED680_EE280, tex->unk04, height, uls, ult, lrs, lrt, 0, cms,
                                  cmt, masks, maskt, 0, 0);
            break;
        case 1:
            func_8003FED8_40AD8(&gfx, (u8 *)0x02000000, D_800ED680_EE280, tex->unk04, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0);
            break;
        case 2:
            func_8003F710_40310(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, tex->unk06, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 3:
            func_8003FB9C_4079C(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
    }
    if (sprite->unk_24 & 0x2000) {
        func_80086C08_87808(&gfx, sprite, height, uls, ult, lrs, lrt, cms, cmt, masks, maskt);
    }
    *gdl = gfx;
}

void func_80086C08_87808(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprite_Unk84_Unk00_Struct *tex = &sprite->unk_84->unk00[sprite->unk_90];
    Gfx *gfx = *gdl;

    switch (D_800ED688_EE288) {
        case 0:
            gDPLoadMultiTile_4b(gfx++, 0x02000000, D_800CD5B0_CE1B0, 1, D_800ED680_EE280, tex->unk04, height, uls, ult,
                                lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 1:
            func_800404B0_410B0(&gfx, (u8 *)0x02000000, D_800ED680_EE280, tex->unk04, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0, 1, D_800CD5B0_CE1B0);
            break;
        case 2:
            func_8003F93C_4053C(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, tex->unk06, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, D_800CD5B0_CE1B0);
            break;
        case 3:
            func_80040148_40D48(&gfx, (void *)0x02000000, D_800ED680_EE280, D_800ED684_EE284, tex->unk04, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, D_800CD5B0_CE1B0);
            break;
    }
    *gdl = gfx;
}

void func_80087010_87C10(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800ED6B0_EE2B0[i] = -1;
    }
}

omObjData *func_80087044_87C44(s16 prio, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    omObjData *obj;
    MgModelObjWork *work;
    s32 i;
    s16 *model;

    obj = omAddObj(prio, 23, 0, -1, func_800873D8_87FD8);
    model = obj->model;
    for (i = 0; i < 23; i++) {
        *model++ = -1;
    }
    work = func_80027154_27D54(sizeof(MgModelObjWork), 0x7918);
    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgModelObjWork));
    work->unk282 = arg1;
    work->unk284 = arg2;
    work->unk286 = arg3;
    work->unk288 = arg4;
    work->unk28A = 24;
    work->unk28C = 120;
    work->unk28E = 1;
    work->unk20 = 0;
    work->init = NULL;
    work->update = func_80087D4C_8894C;
    work->draw = func_80087F48_88B48;
    return obj;
}

void func_80087150_87D50(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->trans.x = x;
    arg0->trans.y = y;
    arg0->trans.z = z;
}

void func_80087160_87D60(omObjData *arg0, f32 x, f32 y, f32 z) {
    arg0->rot.x = x;
    arg0->rot.y = y;
    arg0->rot.z = z;
}

void func_80087170_87D70(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjWork *work = obj->data;
    s16 model;

    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
    work->unk28C = y * 120.0f;
    work->unk28E = y;
    model = obj->model[2];
    if (model >= 0) {
        func_80029714_2A314(model, y * 3.0f, y * 3.0f, y * 3.0f);
    }
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80087270_87E70);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008727C_87E7C);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80087290_87E90);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008729C_87E9C);

void func_800872A8_87EA8(omObjData *obj, u16 mode) {
    MgModelObjWork *work;
    s16 model;
    s16 i;
    MgModelObjPart *part;

    model = obj->model[0];
    if (model >= 0) {
        switch (mode) {
            case 0:
                func_80029C74_2A874(model, 0.0f);
                break;
            case 4:
                part = ((MgModelObjWork *)obj->data)->partsA;
                for (i = 10; i != 0; i--) {
                    part->unk18 = 0;
                    part++;
                }
                part = ((MgModelObjWork *)obj->data)->partsB;
                for (i = 10; i != 0; i--) {
                    part->unk18 = 0;
                    part++;
                }
                break;
        }
        func_800298A4_2A4A4(model, 4, mode);
        func_800298A4_2A4A4(obj->model[1], 4, mode);
        for (i = 2; i < 23; i++) {
            func_800298A4_2A4A4(obj->model[i], 4, 4);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_800873D8_87FD8);

void func_80087794_88394(omObjData *obj) {
    MgObjCallbacks *callbacks = obj->data;

    if (callbacks->init != NULL) {
        callbacks->init(obj);
    }
    if (callbacks->update != NULL) {
        callbacks->update(obj);
    }
    if (callbacks->draw != NULL) {
        callbacks->draw(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_800877FC_883FC);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80087D4C_8894C);

void func_80087F48_88B48(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model = obj->model[1];
    f32 base;
    f32 scale;

    func_80029714_2A314(model, obj->trans.x, work->unk1C, obj->trans.z);
    scale = obj->trans.y - work->unk1C - obj->scale.y * 50.0f;
    if (work->unk288 == 0) {
        base = obj->scale.y * 0.58f;
    } else {
        base = obj->scale.y * 1.2f;
    }
    if (scale < 0.0f) {
        scale = base;
    } else {
        scale = base - scale * 0.002f;
        if (scale < 0.00001f) {
            scale = 0.00001f;
        }
    }
    func_800297E8_2A3E8(model, scale, scale, scale);
    func_8002979C_2A39C(model, obj->rot.x, obj->rot.y, obj->rot.z);
}

void func_80088080_88C80(void) {
    s16 i;
    VibratorState *state;
    OSPfs *pfs;

    if (D_800ED8A8_EE4A8 == 0) {
        for (i = 0; i < 4; i++) {
            state = &D_800ED860_EE460[i];
            pfs = &D_800ED6C0_EE2C0[i];

            if (state->stat != 0) {
                if (state->duration != 0) {
                    state->duration--;
                    osMotorStop(pfs);
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            state = &D_800ED860_EE460[i];
            pfs = &D_800ED6C0_EE2C0[i];

            switch (state->mode) {
                case 1:
                    // stopping mode
                    state->duration--;
                    if (state->duration == 0) {
                        state->stat = 1;
                        state->mode = 0;
                    }
                    osMotorStop(pfs);
                    break;

                case 2:
                    // starting mode
                    osMotorStart(pfs);
                    state->stat = 2;
                    state->mode = 0;
                    break;

                case 3:
                    // oscillating mode
                    if (state->timer <= 0) {
                        switch (state->stat) {
                            case 1:
                                if (state->onTime != 0) {
                                    osMotorStart(pfs);
                                    state->stat = 2;
                                    state->timer = state->onTime;
                                }
                                break;
                            case 2:
                                if (state->offTime != 0) {
                                    osMotorStop(pfs);
                                    state->stat = 1;
                                    state->timer = state->offTime;
                                }
                                break;
                        }
                    }
                    state->timer--;

                    // check if oscillation should end
                    if (state->duration != 0) {
                        state->duration--;
                        if (state->duration == 0) {
                            state->mode = 1;
                            state->duration = 3;
                        }
                    }
                    break;
            }
        }
    }
}

void func_800882BC_88EBC(void) {
    s16 i;
    s16 id;

    D_800ED8A8_EE4A8 = 0;

    for (i = 0; i < 4; ++i) {
        id = i;
        func_80088540_89140(&id);
    }
}

s32 func_8008830C_88F0C(void) {
    s16 i;

    for (i = 0; i < 4; ++i) {
        func_800883B8_88FB8(&i);
    }

    return 0;
}

void func_80088350_88F50(void) {
    unkMesg siMesg;

    D_800ED8A8_EE4A8 = 1;
    func_8007EE0C_7FA0C(&siMesg, &func_8008830C_88F0C, NULL, 1);
    func_8007EB8C_7F78C(&D_800ED890_EE490, 0, &func_80088080_88C80);
    func_8007EB8C_7F78C(&D_800ED89C_EE49C, 1, &func_800882BC_88EBC);
}

s32 func_800883B8_88FB8(s16 *contId) {
    s16 id;
    s32 result;

    id = *contId;
    result = osMotorInit(&D_800FA5E0_FB1E0, &D_800ED6C0_EE2C0[id], (s32)id);
    if (result == 0) {
        D_800ED860_EE460[*contId].stat = 1; // motor initialized and off
        osMotorStop(&D_800ED6C0_EE2C0[*contId]);
    } else {
        D_800ED860_EE460[*contId].stat = 0; // no rumble pak
    }
    D_800ED860_EE460[*contId].mode = 0; // set to idle mode
    return result;
}

void func_800884AC_890AC(s16 contId) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, func_800883B8_88FB8, &contId, 1);
}

void func_800884DC_890DC(s16 *contId) {
    VibratorState *state;

    state = &D_800ED860_EE460[*contId];
    if (state->stat != 0) {
        state->mode = 2; // set to starting mode
    }
}

void func_80088510_89110(s16 contId) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, func_800884DC_890DC, &contId, 1);
}

void func_80088540_89140(s16 *contId) {
    VibratorState *state;

    state = &D_800ED860_EE460[*contId];
    if (state->stat != 0) {
        state->mode = 1;     // set to stopping mode
        state->duration = 3; // 3-frame wind-down
    }
}

void func_8008857C_8917C(s16 contId) {
    unkMesg siMesg;
    func_8007EE0C_7FA0C(&siMesg, func_80088540_89140, &contId, 1);
}

void func_800885AC_891AC(VibratorSetting *setting) {
    VibratorState *state;

    state = &D_800ED860_EE460[setting->stateIdx];
    if (state->stat != 0) {
        state->stat = 1; // start with motor off
        state->mode = 3; // oscillating mode
        state->onTime = setting->onTime;
        state->offTime = setting->offTime;
        state->duration = setting->duration;
        state->timer = 0;
    }
}

void func_80088604_89204(s16 contId, s16 onTime, s16 offTime, s16 duration) {
    unkMesg siMesg;
    VibratorSetting setting;

    setting.stateIdx = contId;
    setting.onTime = onTime;
    setting.offTime = offTime;
    setting.duration = duration;
    func_8007EE0C_7FA0C(&siMesg, func_800885AC_891AC, &setting, 1);
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80088640_89240);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_800888A8_894A8);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80088F44_89B44);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_800890CC_89CCC);

s16 func_80089234_89E34(u8 *str) {
    s32 len;

    for (len = 0; *str != 0; len++) {
        str++;
    }
    return len;
}

s16 func_8008925C_89E5C(s32 arg0) {
    s16 sp10[4];

    func_8008DACC_8E6CC(1, sp10, arg0);
    return sp10[0];
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80089284_89E84);

s32 func_800892D8_89ED8(s16 arg0) {
    return (s32)D_800F920C_F9E0C[arg0].unk_38;
}

void func_80089308_89F08(s16 win_id, u32 arg1, s8 arg2) {
    TextWindow *textWindow = &D_800F920C_F9E0C[win_id];

    if (textWindow->unk_B8[arg2] != 0) {
        if (textWindow->usingStringIDBool[arg2] != 0) {
            func_80068D24_69924(textWindow->unk_B8[arg2]);
        }
    }
    // pointer check
    if (0x80000000 < arg1) {
        textWindow->usingStringIDBool[arg2] = 0;
        textWindow->unk_B8[arg2] = (char *)arg1;
    } else {
        textWindow->usingStringIDBool[arg2] = 1;
        textWindow->unk_B8[arg2] = func_80068CD4_698D4(arg1);
    }
    textWindow->unk_B2[arg2] = -1;
}

s16 func_80089404_8A004(s16 win_id, u32 spriteMainFsPair, s16 arg2, s16 arg3, s16 arg4) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 spriteId;
    void *spriteBytes;
    s16 i;

    for (i = 4; i < 0xC; i++) {
        if (window->unk_6E[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0xC) {
        return -1;
    }

    spriteBytes = DataRead(spriteMainFsPair);
    spriteId = SprAnimRead(spriteBytes);
    window->unk_6E[i] = spriteId;
    HuMemMemoryFreePerm(spriteBytes);
    SprAnimSet(window->unk_6C, i, spriteId, arg4);
    SprPosSet(window->unk_6C, i, arg2, arg3);
    func_800824F4_830F4(window->unk_6C, i, 0);
    return i;
}

void func_80089544_8A144(s16 arg0, s16 arg1) {
    SprAnimKill(func_800896A0_8A2A0(arg0, arg1));
    D_800F920C_F9E0C[arg0].unk_6E[arg1] = -1;
}

s16 func_800895C0_8A1C0(s16 win_id, u32 spriteMainFsPair, s16 x, s16 y, s16 arg4) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 ret = func_80089404_8A004(win_id, spriteMainFsPair, x, y, arg4);
    TextWindowUnkF4 *entry = &window->unkF4[window->unk_30];

    entry->unk02 = x;
    entry->unk04 = y;
    entry->unk06 = 0;
    entry->unk08 = 0;
    entry->unk00 = 1;
    window->unk_30++;
    return ret;
}

TextWindow *func_80089674_8A274(s16 arg0) {
    return &D_800F920C_F9E0C[arg0];
}

s16 func_800896A0_8A2A0(s16 arg0, s16 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    return window->unk_6E[arg1];
}

void func_800896DC_8A2DC(s16 winId, s16 arg1, s16 arg2) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];

    SprPosSet(window->unk_6C, 0, arg1, arg2);
    window->unk3C = arg1;
    window->unk3E = arg2;
}

void func_80089764_8A364(s16 arg0, f32 x, f32 y) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];
    s16 i;

    window->unkEC = x;
    window->unkF0 = y;
    for (i = 0; i < 22; i++) {
        SprScaleSet(window->unk_6C, i, x, y);
    }
}

void func_8008980C_8A40C(s16 id, f32 x, f32 y) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    s16 i;

    window->unkEC = x;
    window->unkF0 = y;
    for (i = 0; i < 4; i++) {
        SprScaleSet(window->unk_6C, i, x, y);
    }
    for (i = 12; i < 22; i++) {
        SprScaleSet(window->unk_6C, i, x, y);
    }
}

void func_800898F0_8A4F0(s16 id, s16 x, s16 y) {
    TextWindow *win = &D_800F920C_F9E0C[id];
    HuSprite *sprite;
    s16 i;

    win->unk48 = x;
    win->unk4A = y;
    sprite = func_80082550_83150(win->unk_6C, 0);
    sprite->unk_84->unk00->unk08 = x;
    sprite->unk_84->unk00->unk0A = y;
    sprite = func_80082550_83150(win->unk_6C, 1);
    for (i = 0; i < sprite->unk_84->unk12; i++) {
        sprite->unk_84->unk00[i].unk08 = x;
        sprite->unk_84->unk00[i].unk0A = y;
    }
}

void func_800899F4_8A5F4(s16 winId, f32 arg1) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];
    SprRotSet(window->unk_6C, 0, arg1);
}

void func_80089A48_8A648(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unk25 = arg1;
    window->unk26 = arg1;
}

void func_80089A7C_8A67C(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];
    s16 i;

    window->unk60 = arg1;
    for (i = 0; i < 22; i++) {
        SprPrioSet(window->unk_6C, i, arg1);
    }
    if (window->unk6A != -1) {
        SprPrioSet(window->unk_6C, 2, arg1 - 1);
    }
}

void func_80089B2C_8A72C(s16 winId, s16 arg1) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];

    if (arg1 == 0) {
        SprAttrSet(window->unk_6C, 0, 0x8000);
    } else {
        SprAttrReset(window->unk_6C, 0, 0x8000);
    }
    func_80082488_83088(window->unk_6C, 0, arg1 & 0xFFFF);
}

void func_80089BBC_8A7BC(s16 win_id, s32 alpha) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 i;

    func_80082488_83088(window->unk_6C, 1, alpha);
    for (i = 12; i < 22; i++) {
        if (window->unk_6E[i] != -1) {
            func_80082488_83088(window->unk_6C, i, alpha);
        }
    }
}

void func_80089C78_8A878(s16 arg0, s32 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unk22 = arg1;
    window->unk23 = arg1;
}

void func_80089CAC_8A8AC(s16 id, u8 idx, u8 r, u8 g, u8 b) {
    TextWindow *win = &D_800F920C_F9E0C[id];
    HuSprite *sprite = func_80082550_83150(win->unk_6C, 1);
    void *buf;

    win->unk_00[idx + 1] = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E) | 1;
    buf = func_80027138_27D38(0x20);
    bcopy(win->unk_00, buf, 0x20);
    func_80027340_27F40(sprite->unk_84->unk0C);
    sprite->unk_84->unk0C = buf;
}

void func_80089DA0_8A9A0(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_80089CAC_8A8AC(arg0, 0, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_80089DDC_8A9DC);

s32 func_8008A6DC_8B2DC(TextWindow *arg0) {
    return func_8008A700_8B300(arg0, arg0->unk_34 + arg0->unk_29);
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008A700_8B300);

s32 func_8008A7A0_8B3A0(TextWindow *window) {
    window->unk54 = window->unk4C;
    window->unk56 += window->unk28 + window->unk_2A;
    return window->unk56 + window->unk28 <= window->unk4E + window->unk52;
}

s32 func_8008A7E8_8B3E8(TextWindow *window) {
    window->unk54 = window->unk4C;
    window->unk56 += (window->unk28 >> 2) + window->unk_2A;
    return window->unk56 + window->unk28 <= window->unk4E + window->unk52;
}

void func_8008A834_8B434(TextWindow *window) {
    void *buf;

    func_8008B66C_8C26C(window);
    buf = func_8008B3BC_8BFBC(((u32)window - (u32)D_800F920C_F9E0C) / sizeof(TextWindow));
    if (window->unkE0[0] != NULL) {
        func_800B0EF0_B1AF0(buf, 0, window->unk44 * window->unk46 / 2);
    }
    func_8008A8C0_8B4C0(window);
}

void func_8008A8C0_8B4C0(TextWindow *window) {
    s16 i;

    window->unk54 = window->unk4C;
    window->unk56 = window->unk4E;
    window->unk_30 = 0;
    window->unk_6E[22] = 0;
    for (i = 12; i < 22; i++) {
        if (window->unk_6E[i] != -1) {
            SprAttrSet(window->unk_6C, i, 0x8000);
            window->unk_6E[i] = -1;
        }
    }
}

void func_8008A960_8B560(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];

    SprAnimSet(window->unk_6C, 3, D_800ED8E4_EE4E4, 0);
    SprAttrReset(window->unk_6C, 3, 0xFFFF);
    SprAttrSet(window->unk_6C, 3, 0x1000000);
    SprPrioSet(window->unk_6C, 3, window->unk60 - 1);
    SprPosSet(window->unk_6C, 3, window->unk58 - window->unk48, window->unk5A - window->unk4A);
    if (window->unk_38 & 8) {
        SprAttrSet(window->unk_6C, 3, 0x8000);
    }
}

void func_8008AA44_8B644(s16 win) {
    TextWindow *window = &D_800F920C_F9E0C[win];

    SprAttrSet(window->unk_6C, 3, 0x8000);
}

s32 func_8008AA90_8B690(s16 win_id, s16 icon) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 spriteId;
    void *spriteBytes;
    s16 i;
    u8 r, g, b;

    spriteId = D_800ED8B8_EE4B8[icon];
    if (spriteId == -1) {
        if (window->unk_38 & 0x2000) {
            spriteBytes = DataRead(D_800CD988_CE588[icon].file);
        } else {
            spriteBytes = DataRead(D_800CD988_CE588[icon].fileAlt);
        }
        D_800ED8B8_EE4B8[icon] = spriteId = SprAnimRead(spriteBytes);
        HuMemMemoryFreePerm(spriteBytes);
    }
    for (i = 0xC; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0x16) {
        return 0;
    }
    window->unk_6E[i] = spriteId;
    SprAttrSet(window->unk_6C, i, 0x1000);
    SprAnimSet(window->unk_6C, i, spriteId, D_800CD988_CE588[icon].unk8);
    SprPosSet(window->unk_6C, i, window->unk54 - window->unk48, window->unk56 - window->unk4A);
    func_800824F4_830F4(window->unk_6C, i, 0);
    if ((u8)window->unk22 == 0) {
        func_80082450_83050(window->unk_6C, i, 0, 0, 0);
    } else if (window->unk_38 & 0x2000) {
        func_80082450_83050(window->unk_6C, i, 0x61, 0x61, 0xF8);
    } else {
        func_80082450_83050(window->unk_6C, i, 0x38, 0xF8, 0x25);
    }
    if (window->unk_38 & 8) {
        SprAttrSet(window->unk_6C, i, 0x8000);
    } else {
        SprAttrReset(window->unk_6C, i, 0x8000);
    }
    return D_800CD988_CE588[icon].unk9;
}

void func_8008AD44_8B944(s16 arg0) {
    func_8008A834_8B434(&D_800F920C_F9E0C[arg0]);
}

void func_8008AD84_8B984(void) {
    D_800F9512_FA112 = 1;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008AD94_8B994);

void func_8008B154_8BD54(s16 id, s16 x, s16 y, s16 w, s16 h) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    u8 *p;
    s16 i, j;

    func_8008B62C_8C22C(id);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    if (window->unkE0[0] != NULL) {
        p = (u8 *)func_8008B3BC_8BFBC(id) + (x + y * window->unk44) / 2;
        if (x & 1) {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] &= 0xF0;
                    p[j + 1] &= 0xF;
                }
                p += window->unk44 / 2;
            }
        } else {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] = 0;
                }
                p += window->unk44 / 2;
            }
        }
    }
}

void *func_8008B3BC_8BFBC(s16 win_id) {
    TextWindow *window = &D_800F920C_F9E0C[win_id];
    s16 sprId = window->unk_6C;
    HuSprite *spr;
    s16 w;
    s16 h;
    s16 i;

    if (window->unkE0[0] != NULL) {
        return func_80082550_83150(sprId, 1)->unk_84->unk00[window->unk24].unk00;
    } else {
        w = window->unk44;
        h = window->unk46;
        spr = func_80082550_83150(sprId, 1);
        for (i = 0; i < 3; i++) {
            func_800271D8_27DD8(spr->unk_84->unk00[i].unk00);
            spr->unk_84->unk00[i].unk04 = w;
            spr->unk_84->unk00[i].unk06 = window->unk42;
            spr->unk_84->unk00[i].unk00 = window->unkE0[i] = func_80027138_27D38(w * h / 2);
            func_800B0EF0_B1AF0(window->unkE0[i], 0, w * h / 2);
        }
        func_800271D8_27DD8(spr->unk_84->unk0C);
        spr->unk_84->unk0C = func_80027138_27D38(0x20);
        bcopy(window, spr->unk_84->unk0C, 0x20);
        if (!(window->unk_38 & 8)) {
            SprAttrReset(sprId, 1, 0x8000);
        }
    }
    return spr->unk_84->unk00[window->unk24].unk00;
}

void func_8008B5AC_8C1AC(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];

    SprBankSet(window->unk_6C, 1, window->unk24);
    window->unk24++;
    if (window->unk24 >= 3) {
        window->unk24 = 0;
    }
    window->unk_38 &= ~0x100;
}

void func_8008B62C_8C22C(s16 arg0) {
    func_8008B66C_8C26C(&D_800F920C_F9E0C[arg0]);
}

void func_8008B66C_8C26C(TextWindow *window) {
    u8 prev;

    if (window->unk24 != 0) {
        prev = window->unk24 - 1;
    } else {
        prev = 2;
    }
    if (!(window->unk_38 & 0x100)) {
        window->unk_38 |= 0x100;
        if (window->unkE0[0] != NULL) {
            bcopy(window->unkE0[prev], window->unkE0[window->unk24], window->unk44 * window->unk46 / 2);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008B6F4_8C2F4);

s16 func_8008BA30_8C630(s16 id) {
    s16 cur;
    s16 flags = 0;

    if (id != -1) {
        return D_800F920C_F9E0C[id].unk20;
    }
    cur = D_800F920C_F9E0C[0].unk64;
    while (D_800F920C_F9E0C[cur].unk64 != -1) {
        flags |= D_800F920C_F9E0C[cur].unk20;
        cur = D_800F920C_F9E0C[cur].unk64;
    }
    return flags;
}

void func_8008BB18_8C718(s16 arg0, s16 arg1) {
    D_800F920C_F9E0C[arg0].unk_35 = arg1;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008BB48_8C748);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008BCB8_8C8B8);

void func_8008C828_8D428(TextWindow *window, TextWindowUnkF4 *arg1) {
    f32 dx;
    f32 dy;
    f32 len;
    f32 ox;
    f32 oy;
    f32 sx;
    f32 sy;
    f32 x;
    f32 y;

    sy = 1.0f;
    x = arg1->unk02 - 12;
    y = arg1->unk04 + 8;
    sx = sy;
    switch (window->unk_6E[22]) {
        case 0:
            if (window->unk6A == -1) {
                return;
            }
            SprAttrSet(window->unk_6C, 2, 0x8000);
            return;
        case 1:
            if (window->unk_38 & 0x8000) {
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            } else {
                sy = window->unk_6E[27] / 8.0f;
                window->unk_6E[27]++;
                sx = sy;
                if (window->unk_6E[27] >= 8) {
                    window->unk_6E[27] = 0;
                    window->unk_6E[22] = 2;
                }
            }
            break;
        case 3:
            window->unk_6E[27]++;
            dx = window->unk_6E[25] - window->unk_6E[23];
            dy = window->unk_6E[26] - window->unk_6E[24];
            len = func_800B1830_B2430(dx * dx + dy * dy);
            ox = dx / len * 10.0f * window->unk_6E[27];
            oy = dy / len * 10.0f * window->unk_6E[27];
            dx = window->unk_6E[23] + ox - window->unk_6E[25];
            dy = window->unk_6E[24] + oy - window->unk_6E[26];
            if (dx * dx + dy * dy < 100.0f) {
                x = window->unk_6E[25];
                y = window->unk_6E[26];
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            } else {
                x = window->unk_6E[23] + ox;
                y = window->unk_6E[24] + oy;
            }
            break;
        case 2:
            window->unk_6E[27] = window->unk_6E[27] + 10.0f;
            if (window->unk_6E[27] >= 181) {
                window->unk_6E[27] = 0;
            }
            x += func_800B83C0_B8FC0(window->unk_6E[27]) * 4.0f;
            break;
        case 4:
            if (window->unk_38 & 0x8000) {
                sy = 0.0f;
            } else if (window->unk_6E[27] >= 11) {
                sy = 1.3333334f;
            } else {
                sy = ++window->unk_6E[27] / 30.0f + 1.0f;
            }
            sx = sy;
            break;
        case 5:
            if (--window->unk_6E[27] == 0) {
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            }
            break;
    }
    if (sx == 0.0f || sy == 0.0f) {
        SprAttrSet(window->unk_6C, 2, 0x8000);
        return;
    }
    dy = 0.8f;
    dx = sx * dy;
    SprScaleSet(window->unk_6C, 2, dx * window->unkEC, (dy = sy * dy) * window->unkF0);
    SprPosSet(window->unk_6C, 2, dx = x / dx * window->unkEC, dy = y / dy * window->unkF0);
    if (!(window->unk_38 & 8)) {
        SprAttrReset(window->unk_6C, 2, 0x8000);
    }
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008CCA8_8D8A8);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008CE5C_8DA5C);

void func_8008CFD0_8DBD0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4) {
    func_8008D0BC_8DCBC(-(arg0 == -1), -(arg1 == -1), -(arg2 == -1), -(arg3 == -1), arg4);
    func_8008D0BC_8DCBC(arg0, arg1, arg2, arg3, 1);
}

void func_8008D07C_8DC7C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_8008D0BC_8DCBC(arg0, arg1, arg2, arg3, 1);
}

void func_8008D0BC_8DCBC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    D_800FA048_FAC48[D_800FD808_FE408].unk0[0] = arg0;
    D_800FA048_FAC48[D_800FD808_FE408].unk0[1] = arg1;
    D_800FA048_FAC48[D_800FD808_FE408].unk0[2] = arg2;
    D_800FA048_FAC48[D_800FD808_FE408].unk0[3] = arg3;
    D_800FA048_FAC48[D_800FD808_FE408].unk8 = arg4;
    D_800FD808_FE408 = (D_800FD808_FE408 + 1) & 0x1F;
}

void func_8008D12C_8DD2C(u16 *buf) {
    UnkStruct_800CDA88 *queue;
    UnkStruct_800CDA88 *entry;
    s32 no;
    s16 i;

    if (D_801026D4_1032D4 == D_800FD808_FE408) {
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
    } else {
        i = 0;
        no = D_801026D4_1032D4;
        queue = D_800FA048_FAC48;
        entry = &queue[no];
        for (; i < 4; i++) {
            buf[i] = entry->unk0[i];
            if ((s16)buf[i] == -1) {
                buf[i] = D_800FC9E0_FD5E0[i];
            }
        }
        D_800FA048_FAC48[D_801026D4_1032D4].unk8--;
        if (D_800FA048_FAC48[D_801026D4_1032D4].unk8 == 0) {
            D_801026D4_1032D4 = (D_801026D4_1032D4 + 1) & 0x1F;
        }
    }
}

void func_8008D23C_8DE3C(void) {
    D_800FD808_FE408 = 0;
    D_801026D4_1032D4 = 0;
}

s16 func_8008D250_8DE50(TextWindow *window) {
    u16 buf[4];
    s16 btns = 0;

    if (window->unk_38 & 2) {
        func_8008D12C_8DD2C(buf);
    }
    if (window->unk21 & 1) {
        if (window->unk_38 & 2) {
            btns |= buf[0];
        } else {
            btns |= (D_800FC9E0_FD5E0[0] & 0x3FFF) | (D_800F6098_F6C98[0] & 0xC000);
        }
    }
    if (window->unk21 & 2) {
        if (window->unk_38 & 2) {
            btns |= buf[1];
        } else {
            btns |= (D_800FC9E0_FD5E0[1] & 0x3FFF) | (D_800F6098_F6C98[1] & 0xC000);
        }
    }
    if (window->unk21 & 4) {
        if (window->unk_38 & 2) {
            btns |= buf[2];
        } else {
            btns |= (D_800FC9E0_FD5E0[2] & 0x3FFF) | (D_800F6098_F6C98[2] & 0xC000);
        }
    }
    if (window->unk21 & 8) {
        if (window->unk_38 & 2) {
            btns |= buf[3];
        } else {
            btns |= (D_800FC9E0_FD5E0[3] & 0x3FFF) | (D_800F6098_F6C98[3] & 0xC000);
        }
    }
    return btns;
}

u8 func_8008D3C8_8DFC8(u8 *arg0) {
    s16 i, j;

    for (i = 0; i < 10; i += 2) {
        if (D_800CDA98_CE698[i] == arg0[0] && D_800CDA98_CE698[i + 1] == arg0[1]) {
            return i / 2;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 32; j += 2) {
            if (D_800CDAB0_CE6B0[i][j] == arg0[0] && D_800CDAB0_CE6B0[i][j + 1] == arg0[1]) {
                return i * 16 + j / 2;
            }
        }
    }
    return 16;
}

void func_8008D4DC_8E0DC(u8 *dst, s32 arg1) {
    u8 *src = (u8 *)arg1;

    while (*src != 0) {
        *dst = func_8008D3C8_8DFC8(src);
        src += 2;
        dst++;
    }
    *dst = 0;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008D530_8E130);

void func_8008D59C_8E19C(s16 arg0, s16 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unk21 = (window->unk21 & 0xF0) | arg1;
}

void func_8008D5D8_8E1D8(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    s16 i;

    SprAttrSet(window->unk_6C, 0, 0x8000);
    SprAttrSet(window->unk_6C, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            SprAttrSet(window->unk_6C, i, 0x8000);
        }
    }
    if (window->unk6A != -1) {
        SprAttrSet(window->unk_6C, 2, 0x8000);
    }
    if (window->unk20 & 2) {
        SprAttrSet(window->unk_6C, 3, 0x8000);
    }
    func_80089284_89E84(id, 0x4008, 8);
}

void func_8008D6F0_8E2F0(s16 id) {
    TextWindow *window = &D_800F920C_F9E0C[id];
    s16 i;

    SprAttrReset(window->unk_6C, 0, 0x8000);
    SprAttrReset(window->unk_6C, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            SprAttrReset(window->unk_6C, i, 0x8000);
        }
    }
    if (window->unk6A != -1) {
        SprAttrReset(window->unk_6C, 2, 0x8000);
    }
    if (window->unk20 & 2) {
        SprAttrReset(window->unk_6C, 3, 0x8000);
    }
    func_80089284_89E84(id, 0x4008, 0x4000);
}

void func_8008D808_8E408(s16 winId, s32 arg1) {
    TextWindow *window;

    window = &D_800F920C_F9E0C[winId];
    if (arg1 != 0) {
        window->unk_38 |= 0x10;
    } else {
        window->unk_38 &= ~0x10;
    }
}

// Sets an option disabled.
void func_8008D854_8E454(s32 winId, s16 choice) {
    TextWindow *window = &D_800F920C_F9E0C[winId];

    window->unkF4[choice].unk00 = 2;
}

void func_8008D88C_8E48C(s16 winId) {
}

s16 func_8008D894_8E494(s32 winId) {
    return D_800F920C_F9E0C[winId].unk_31;
}

void func_8008D8BC_8E4BC(u8 *src, u8 *dst) {
    while (*src != 0) {
        if (*src == '\n') {
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = *src;
}

void func_8008D904_8E504(s16 arg0, u32 arg1, s8 arg2) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    func_80089308_89F08(arg0, arg1, arg2);
    func_8008D8BC_8E4BC(window->unk_B8[arg2], window->unk_B8[arg2]);
}

void func_8008D974_8E574(u32 arg0, s16 arg1) {
    D_800ED8E6_EE4E6 = 1;
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;
    func_8008DCDC_8E8DC(arg0);
    D_8010106E_101C6E[arg1] = D_800ED8E9_EE4E9;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008D9D0_8E5D0);

void func_8008DA84_8E684(s16 arg0, s16 arg1, s8 arg2) {
    D_800F920C_F9E0C[arg0].unk_B2[arg1] = arg2;
}

void func_8008DAC0_8E6C0(s8 arg0) {
    D_801013FA_101FFA = arg0;
}

void func_8008DACC_8E6CC(s16 count, s16 *out, ...) {
    va_list ap;
    s16 i;

    D_800ED8E6_EE4E6 = 0;
    va_start(ap, out);
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;
    for (i = 0; i < count; i++) {
        func_8008DCDC_8E8DC(va_arg(ap, u32));
    }
    for (i = 0; i < 5; i++) {
        D_8010106E_101C6E[i] = 0;
    }
    D_801013FA_101FFA = 0xC;
    out[0] = D_800ED8E8_EE4E8 + 10;
    out[1] = D_800ED8EA_EE4EA + 6;
    va_end(ap);
}

void func_8008DBE0_8E7E0(s16 *arg0, s16 arg1, s16 arg2) {
    u32 i;

    if (arg2 < arg1) {
        arg0[1] = 0x64;
        arg0[0] = 0x64;
        return;
    }

    D_800ED8E6_EE4E6 = 0;
    D_800ED8EA_EE4EA = 0;
    D_800ED8E8_EE4E8 = 0;

    for (i = arg1; arg2 >= i; i++) {
        func_8008DCDC_8E8DC(i);
    }

    for (i = 0; i < ARRAY_COUNT(D_8010106E_101C6E); i++) {
        D_8010106E_101C6E[i] = 0;
    }

    D_801013FA_101FFA = 0xC;
    arg0[0] = D_800ED8E8_EE4E8 + 10;
    arg0[1] = D_800ED8EA_EE4EA + 6;
}

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3740_D4340);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3764_D4364);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3788_D4388);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D37AC_D43AC);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D37D0_D43D0);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D37F4_D43F4);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3818_D4418);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D383C_D443C);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3860_D4460);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3884_D4484);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D38A8_D44A8);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D38CC_D44CC);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D38F0_D44F0);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3914_D4514);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D3938_D4538);

INCLUDE_RODATA("asm/nonmatchings/84FF0", D_800D395C_D455C);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008DCDC_8E8DC);

void func_8008DF9C_8EB9C(s32 arg0, s16 arg1) {
    TextWindow *window = &D_800F920C_F9E0C[arg0];

    window->unkA6 = arg1;
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008DFC4_8EBC4);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E2DC_8EEDC);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E434_8F034);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E4D0_8F0D0);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E644_8F244);

void func_8008E6AC_8F2AC(s16 arg0) {
    func_8008CCA8_8D8A8(arg0);
}

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E6CC_8F2CC);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E73C_8F33C);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008E978_8F578);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008EBE4_8F7E4);

INCLUDE_ASM("asm/nonmatchings/84FF0", func_8008EED8_8FAD8);
