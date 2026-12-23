#include "common.h"
#include "engine/graphics.h"
#include "overlays/ovl_29.h"

extern UnkActor D_801072F0_211240_TotemPolePound[];
extern s16 D_80107260_2111B0_TotemPolePound[];

void func_80106BC0_210B10_TotemPolePound(void) {
    UnkActor *actor = D_801072F0_211240_TotemPolePound;
    u32 i;

    for (i = 0; i < 50; i++, actor++) {
        actor->obj = NULL;
        actor->unk04 = 0;
        actor->unk08 = 0.0f;
        actor->unk0C = 0.0f;
        actor->unk10 = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk20[0] = 0;
        actor->unk20[1] = 0;
        actor->unk20[2] = 0;
        actor->unk20[3] = 0;
        actor->unk20[4] = 0;
        actor->unk20[5] = 0;
        actor->unk20[6] = 0;
        actor->unk2E = 0;
        actor->unk30[0] = 0;
        actor->unk30[1] = 0;
        actor->unk30[2] = 0;
        actor->unk30[3] = 0;
        actor->unk38[0] = 0;
        actor->unk38[1] = 0;
        actor->unk38[2] = 0;
        actor->unk38[3] = 0;
    }
}

void func_80106C44_210B94_TotemPolePound(void) {
    s16 *anim = D_80107260_2111B0_TotemPolePound;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
