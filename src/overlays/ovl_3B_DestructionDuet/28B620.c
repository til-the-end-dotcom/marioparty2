#include "common.h"
#include "game/mgplayer.h"

typedef struct UnkTeamPlayer {
    /* 0x00 */ s8 character;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ s8 unk02;
} UnkTeamPlayer;

extern UnkTeamPlayer *D_80108AD0_2918F0_DestructionDuet[4];
extern f32 D_80108420_291240_DestructionDuet[];

void func_80105CFC_28EB1C_DestructionDuet(omObjData *, s32, s32, s32, f32, f32, f32);
void func_801063CC_28F1EC_DestructionDuet(omObjData *);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108430_291250_DestructionDuet);

void func_80104684_28D4A4_DestructionDuet(s32);
void func_801046D8_28D4F8_DestructionDuet(s32, s32);
void func_801046A0_28D4C0_DestructionDuet(s32 arg0);
void func_801046BC_28D4DC_DestructionDuet(s32 arg0);
void func_80104A2C_28D84C_DestructionDuet(omObjData *);
void func_80104A3C_28D85C_DestructionDuet(omObjData *object);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80102800_28B620_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80102D40_28BB60_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_801030E4_28BF04_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80104204_28D024_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80104550_28D370_DestructionDuet);

void func_80104668_28D488_DestructionDuet(s32 arg0) {
    func_801046D8_28D4F8_DestructionDuet(arg0, 0);
}

void func_80104684_28D4A4_DestructionDuet(s32 arg0) {
    func_801046D8_28D4F8_DestructionDuet(arg0, 1);
}

void func_801046A0_28D4C0_DestructionDuet(s32 arg0) {
    func_801046D8_28D4F8_DestructionDuet(arg0, 2);
}

void func_801046BC_28D4DC_DestructionDuet(s32 arg0) {
    func_801046D8_28D4F8_DestructionDuet(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_801046D8_28D4F8_DestructionDuet);

void func_80104A2C_28D84C_DestructionDuet(omObjData *arg0) {
    arg0->func = func_80104A3C_28D85C_DestructionDuet;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80104A3C_28D85C_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108780_2915A0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108784_2915A4_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108788_2915A8_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108790_2915B0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108798_2915B8_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087A0_2915C0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087A4_2915C4_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087A8_2915C8_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087B0_2915D0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087B8_2915D8_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087C0_2915E0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087C8_2915E8_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087D0_2915F0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087D8_2915F8_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087E0_291600_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087E8_291608_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087F0_291610_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_801087F8_291618_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108800_291620_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108808_291628_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80105CFC_28EB1C_DestructionDuet);

void func_80106044_28EE64_DestructionDuet(omObjData *obj) {
    UnkTeamPlayer *player = D_80108AD0_2918F0_DestructionDuet[0];
    s32 motion = D_800CD438_CE038[player->character][2];
    s32 model = D_800CD438_CE038[player->character][1];

    func_80105CFC_28EB1C_DestructionDuet(obj, model, motion, 0, D_80108420_291240_DestructionDuet[player->unk02], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->unk59 = 0;
    obj->func = func_801063CC_28F1EC_DestructionDuet;
}

void func_801060E0_28EF00_DestructionDuet(omObjData *obj) {
    UnkTeamPlayer *player = D_80108AD0_2918F0_DestructionDuet[1];
    s32 motion = D_800CD438_CE038[player->character][2];
    s32 model = D_800CD438_CE038[player->character][1];

    func_80105CFC_28EB1C_DestructionDuet(obj, model, motion, 1, D_80108420_291240_DestructionDuet[player->unk02], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->unk59 = 1;
    obj->func = func_801063CC_28F1EC_DestructionDuet;
}

void func_80106180_28EFA0_DestructionDuet(omObjData *obj) {
    UnkTeamPlayer *player = D_80108AD0_2918F0_DestructionDuet[2];
    s32 motion = D_800CD438_CE038[player->character][2];
    s32 model = D_800CD438_CE038[player->character][1];

    func_80105CFC_28EB1C_DestructionDuet(obj, model, motion, 2, D_80108420_291240_DestructionDuet[player->unk02], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->unk59 = 2;
    obj->func = func_801063CC_28F1EC_DestructionDuet;
}

void func_80106220_28F040_DestructionDuet(omObjData *obj) {
    UnkTeamPlayer *player = D_80108AD0_2918F0_DestructionDuet[3];
    s32 motion = D_800CD438_CE038[player->character][2];
    s32 model = D_800CD438_CE038[player->character][1];

    func_80105CFC_28EB1C_DestructionDuet(obj, model, motion, 3, D_80108420_291240_DestructionDuet[player->unk02], 0.0f, -350.0f);
    ((MgPlayerData *)obj->data)->unk59 = 3;
    obj->func = func_801063CC_28F1EC_DestructionDuet;
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108810_291630_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108820_291640_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108830_291650_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_801062C0_28F0E0_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108840_291660_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108858_291678_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_80108868_291688_DestructionDuet);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", D_8010886C_29168C_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_801063CC_28F1EC_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80107F48_290D68_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_801081F0_291010_DestructionDuet);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_80108258_291078_DestructionDuet);

void func_80108318_291138_DestructionDuet(s16 model, s32 value) {
    HmfModel *m = &D_800FC834_FD434[model];

    m->hmf->unk98->unk08 = (s16)value;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_3B_DestructionDuet/28B620", func_8010835C_29117C_DestructionDuet);
