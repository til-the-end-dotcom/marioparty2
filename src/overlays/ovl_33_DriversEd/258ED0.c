#include "common.h"
#include "types.h"
#include "game/mgactor.h"

extern UnkActorCar D_80108720_2599A0_DriversEd[];
extern s16 D_8010A4D0_25B750_DriversEd[];

void func_80107C50_258ED0_DriversEd(void) {
    UnkActorCar *actor = D_80108720_2599A0_DriversEd;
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
        actor->unk70[0] = 0;
        actor->unk70[1] = 0;
        actor->unk70[2] = 0;
        actor->unk70[3] = 0;
        actor->unk70[4] = 0;
        actor->unk70[5] = 0;
        actor->unk70[6] = 0;
        actor->unk7E = 0;
        actor->unk80[0] = 0;
        actor->unk80[1] = 0;
        actor->unk80[2] = 0;
        actor->unk80[3] = 0;
        actor->unk88[0] = 0;
        actor->unk88[1] = 0;
        actor->unk88[2] = 0;
        actor->unk88[3] = 0;
        actor->unk2C = 0;
        for (j = 0; j < 2; j++) {
            actor->unk20[j] = 0;
            actor->unk24[j] = 0;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                actor->unk30[j][k] = 0.0f;
            }
        }
    }
}

void func_80107D44_258FC4_DriversEd(void) {
    s16 *anim = D_8010A4D0_25B750_DriversEd;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
