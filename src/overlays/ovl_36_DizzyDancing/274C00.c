#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"

extern UnkActor D_80107870_274F50_DizzyDancing[];
extern s16 D_80108680_275D60_DizzyDancing[];

void func_80107520_274C00_DizzyDancing(void) {
    UnkActor *actor = D_80107870_274F50_DizzyDancing;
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

void func_801075A4_274C84_DizzyDancing(void) {
    s16 *anim = D_80108680_275D60_DizzyDancing;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
