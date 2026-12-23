#include "common.h"
#include "types.h"

extern u8 D_800FDBE0_FE7E0;

void func_80107350_1C2ED0_DungeonDash(s32);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801071C0_1C2D40_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107290_1C2E10_DungeonDash);

void func_80107350_1C2ED0_DungeonDash(s32 arg0) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107358_1C2ED8_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107484_1C3004_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107494_1C3014_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801074BC_1C303C_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801074F0_1C3070_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107560_1C30E0_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107584_1C3104_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801075A8_1C3128_DungeonDash);

s32 func_80107608_1C3188_DungeonDash(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_8010764C_1C31CC_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801077C8_1C3348_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801078BC_1C343C_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80107C6C_1C37EC_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108054_1C3BD4_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108308_1C3E88_DungeonDash);

void func_801083A8_1C3F28_DungeonDash(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_801083B0_1C3F30_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108574_1C40F4_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108A14_1C4594_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108B54_1C46D4_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108BFC_1C477C_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108C8C_1C480C_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80108F9C_1C4B1C_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80109884_1C5404_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_80109958_1C54D8_DungeonDash);

void func_8010A340_1C5EC0_DungeonDash(s16 modelId, HuSprite_Unk84_Struct *anim, s16 frame) {
    HmfModel *model = &D_800FC834_FD434[modelId];
    HmfData *hmf = model->hmf;
    Gfx *gfx = hmf->unk3C->unk00[D_800FDBE0_FE7E0 + 1];

    hmf->unk3C->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x04, osVirtualToPhysical(anim->unk00[frame].unk00));
    gSPSegment(&gfx[2], 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPDisplayList(&gfx[3], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPPipeSync(&gfx[4]);
    gSPEndDisplayList(&gfx[5]);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_8010A430_1C5FB0_DungeonDash);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1F_DungeonDash/1C2D40", func_8010A4DC_1C605C_DungeonDash);
