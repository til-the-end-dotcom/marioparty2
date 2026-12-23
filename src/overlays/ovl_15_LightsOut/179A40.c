#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"

extern u8 D_8010CD00_17A690_LightsOut[];
extern u8 D_8010EC08_17C598_LightsOut;
extern UnkActorCarLight D_8010CD90_17A720_LightsOut[];
extern s16 D_8010CD18_17A6A8_LightsOut[];

void func_8010C0B0_179A40_LightsOut(void) {
    UnkActorCarLight *actor = D_8010CD90_17A720_LightsOut;
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 50; i++, actor++) {
        actor->obj = NULL;
        actor->unk04 = 0;
        actor->unk08 = 0.0f;
        actor->unk0C = 0.0f;
        actor->unk10 = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk74[0] = 0;
        actor->unk74[1] = 0;
        actor->unk74[2] = 0;
        actor->unk74[3] = 0;
        actor->unk74[4] = 0;
        actor->unk74[5] = 0;
        actor->unk74[6] = 0;
        actor->unk82 = 0;
        actor->unk84[0] = 0;
        actor->unk84[1] = 0;
        actor->unk84[2] = 0;
        actor->unk84[3] = 0;
        actor->unk8C[0] = 0;
        actor->unk8C[1] = 0;
        actor->unk8C[2] = 0;
        actor->unk8C[3] = 0;
        actor->unk30 = 0;
        for (j = 0; j < 2; j++) {
            actor->unk24[j] = 0;
            actor->unk28[j] = 0;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                actor->unk34[j][k] = 0.0f;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        D_8010CD00_17A690_LightsOut[i] = 0;
    }
    D_8010EC08_17C598_LightsOut = 0;
}

void func_8010C1C8_179B58_LightsOut(void) {
    s16 *anim = D_8010CD18_17A6A8_LightsOut;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
