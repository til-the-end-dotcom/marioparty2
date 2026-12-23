#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04; // gid?
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA; // x center
    /* 0x0C */ s16 unkC; // y center
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ char unk22[2];
} D_800CD1DC_main_Struct;

typedef struct UnkSprPal {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ u16 *pal;
    /* 0x10 */ char unk10[0xA];
    /* 0x1A */ u16 count;
} UnkSprPal;

extern u16 D_800F608C_F6C8C;
extern u16 D_800F8434_F9034;
extern D_800CD1DC_main_Struct *D_800F93FC_F9FFC;
extern s16 D_80101332_101F32;
extern UnkSprPal *D_800F60B0_F6CB0[];

void espInit(void) {
    u16 var_a0;

    func_8007F630_80230();
    D_800F93FC_F9FFC = func_80027138_27D38(0x100 * sizeof(D_800CD1DC_main_Struct));
    D_800F608C_F6C8C = 0x100;
    D_800F8434_F9034 = 0;
    for (var_a0 = 0; var_a0 < 0x100; var_a0++) {
        D_800CD1DC_main_Struct *temp_v0 = &D_800F93FC_F9FFC[var_a0];

        temp_v0->unk00 = 0;
        temp_v0->unk02 = var_a0 + 1;
        temp_v0->unk1C = 0xFF;
        temp_v0->unk1E = 0xFF;
        temp_v0->unk20 = 0;
    }
    D_80101332_101F32 = 0;
}

s16 func_8001A2F8_1AEF8(s32 arg0) {
    void *temp_v0;
    s16 temp_s0;

    temp_v0 = DataRead(arg0);
    temp_s0 = SprAnimRead(temp_v0);
    HuMemMemoryFreePerm(temp_v0);
    return temp_s0;
}

void func_8001A340_1AF40(s16 id, f32 r, f32 g, f32 b) {
    UnkSprPal *spr = D_800F60B0_F6CB0[id];
    u16 *pal = spr->pal;
    s32 i;
    u16 cr;
    u16 cg;
    u16 cb;
    u16 ca;

    for (i = 0; i < spr->count; i++, pal++) {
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

void func_8001A4C0_1B0C0() {
    func_80083B9C_8479C();
    func_800271D8_27DD8(D_800F93FC_F9FFC);
    D_800F93FC_F9FFC = NULL;
}

void espMain(void) {
    D_800CD1DC_main_Struct *sprite;
    s16 gid;
    s32 i;

    if (D_800F93FC_F9FFC == NULL) {
        return;
    }
    for (i = 0; i < D_800F608C_F6C8C; i++) {
        if (D_800F93FC_F9FFC[i].unk00 & 1) {
            sprite = &D_800F93FC_F9FFC[i];
            gid = sprite->unk04;
            SprPosSet(gid, 0, sprite->unkA, sprite->unkC);
            if (sprite->unk00 & 2) {
                func_80082488_83088(gid, 0, sprite->unk1E);
                sprite->unk1E += sprite->unk20;
                if (sprite->unk20 > 0) {
                    if (sprite->unk1E > sprite->unk1C) {
                        sprite->unk1E = sprite->unk1C;
                    }
                } else {
                    if (sprite->unk1E < sprite->unk1C) {
                        sprite->unk1E = sprite->unk1C;
                    }
                }
                if (sprite->unk1E == sprite->unk1C) {
                    sprite->unk00 &= ~2;
                }
            }
        }
    }
}

// espDispOn?
void espDispOn(u16 arg0) {
    SprAttrReset(D_800F93FC_F9FFC[arg0].unk04, 0, 0x8000);
}

// espDispOn?
void espDispOff(u16 arg0) {
    SprAttrSet(D_800F93FC_F9FFC[arg0].unk04, 0, 0x8000);
}

// Set sprite center.
void espPosSet(u16 spriteId, s16 x, s16 y) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    sprite->unkA = x;
    sprite->unkC = y;
}

void func_8001A6BC_1B2BC(u16 spriteId, s16 arg1) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    sprite->unk1E = arg1;
    sprite->unk1C = arg1;
    func_80082488_83088(sprite->unk04, 0, arg1);
}

// espAttrSet?
void func_8001A708_1B308(u16 arg0, u16 arg1) {
    D_800CD1DC_main_Struct *temp = &D_800F93FC_F9FFC[arg0];

    SprAttrSet(temp->unk04, 0, arg1);
}

// espAttrSet?
void func_8001A748_1B348(u16 arg0, u16 arg1) {
    D_800CD1DC_main_Struct *temp = &D_800F93FC_F9FFC[arg0];

    SprAttrReset(temp->unk04, 0, arg1);
}

INCLUDE_ASM("asm/nonmatchings/1AE60", func_8001A788_1B388);

void func_8001A7C8_1B3C8(u16 spriteId, f32 arg1) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    func_8008221C_82E1C(sprite->unk04, 0, arg1);
}

void func_8001A810_1B410(u16 spriteId, s16 arg1) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    SprBankSet(sprite->unk04, 0, arg1);
}

void func_8001A854_1B454(u16 spriteId, s32 arg1, s32 arg2) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    func_800822A8_82EA8(sprite->unk04, 0, arg1, (u16)arg2);
}

// espAttrSet?
void func_8001A89C_1B49C(u16 arg0, u16 arg1) {
    D_800CD1DC_main_Struct *temp = &D_800F93FC_F9FFC[arg0];

    func_8008225C_82E5C(temp->unk04, 0, arg1);
}

u8 func_8001A8DC_1B4DC(u16 spriteId) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    return func_80082314_82F14(sprite->unk04, 0);
}

// Scale sprite.
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    SprScaleSet(sprite->unk04, 0, x, y);
}

void func_8001A96C_1B56C(u16 spriteId, s32 arg1, s32 arg2, s32 arg3) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    func_80082450_83050(sprite->unk04, 0, arg1, arg2, arg3);
}

void func_8001A9C0_1B5C0(u16 spriteId, f32 arg1) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    SprRotSet(sprite->unk04, 0, arg1);
}

void func_8001AA08_1B608(u16 spriteId, s16 arg1, s16 arg2, s16 arg3) {
    u16 temp_v0;
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + spriteId;
    sprite->unk00 |= 2;
    sprite->unk1C = arg1;
    if (arg2 > 0) {
        sprite->unk1E = arg2;
    }
    sprite->unk20 = arg3;
}

void func_8001AA4C_1B64C(u16 spriteId, s16 arg1) {
    u16 temp_v0;
    D_800CD1DC_main_Struct *sprite;
    u16 phi_return;

    sprite = D_800F93FC_F9FFC + spriteId;
    sprite->unk00 &= 0xFFFD;
    if (arg1 > 0) {
        sprite->unk1E = arg1;
        sprite->unk1C = arg1;
        func_80082488_83088(sprite->unk04, 0, arg1 & 0xFFFF);
    }
}

s16 func_8001AAAC_1B6AC(s16 arg0, s16 arg1, u16 arg2) {
    D_800CD1DC_main_Struct *temp_s0;
    s16 temp_s3;
    s16 temp_v0;

    if (D_800F8434_F9034 == D_800F608C_F6C8C) {
        return -1;
    }
    D_800F8434_F9034++;
    temp_s3 = D_80101332_101F32;
    temp_s0 = &D_800F93FC_F9FFC[temp_s3];
    D_80101332_101F32 = temp_s0->unk02;
    temp_s0->unk04 = temp_v0 = SprCreate(1, 0);
    temp_s0->unk00 |= 1;
    temp_s0->unk06 = arg0;
    temp_s0->unk10 = temp_s0->unk14 = 1.0f;
    func_80082488_83088(temp_v0, 0, 0x100);
    SprAttrReset(temp_v0, 0, 0xFFFF);
    SprAttrSet(temp_v0, 0, 0x1000);
    SprScaleSet(temp_v0, 0, 1.0f, 1.0f);
    func_8008225C_82E5C(temp_v0, 0, arg2);
    SprAnimSet(temp_v0, 0, arg0, arg1);
    SprPrioSet(temp_v0, 0, 10);
    if (arg2 == 0) {
        SprBankSet(temp_v0, 0, 0);
    }
    return temp_s3;
}

// CloseEsprite
void func_8001AC44_1B844(u16 arg0) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800F93FC_F9FFC + arg0;
    if ((sprite->unk00 & 1) != 0) {
        SprKill(sprite->unk04);
        sprite->unk00 = 0;
        sprite->unk02 = D_80101332_101F32;
        D_80101332_101F32 = arg0;
        D_800F8434_F9034--;
    }
}
