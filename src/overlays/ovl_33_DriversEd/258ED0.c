/*
 * Driver's Ed: the lists of objects. The object keeps a list entry for each thing in the game (sprite, state, timer,
 * player); these functions clear the entries before use.
 */
#include "common.h"
#include "types.h"
#include "game/mgactor.h"
#include "overlays/ovl_33.h"

extern s16 driversEd_ActorAnims[];

/* clears the list of objects */
void driversEd_ActorClear(void) {
    MgCarActor *actor = driversEd_Actors;
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 50; i++, actor++) {
        actor->obj = NULL;
        actor->sprite = 0;
        actor->x = 0.0f;
        actor->y = 0.0f;
        actor->z = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->work[0] = 0;
        actor->work[1] = 0;
        actor->work[2] = 0;
        actor->work[3] = 0;
        actor->work[4] = 0;
        actor->work[5] = 0;
        actor->work[6] = 0;
        actor->comTimer = 0;
        actor->workS[0] = 0;
        actor->workS[1] = 0;
        actor->workS[2] = 0;
        actor->workS[3] = 0;
        actor->workF[0] = 0;
        actor->workF[1] = 0;
        actor->workF[2] = 0;
        actor->workF[3] = 0;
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

/* clears the list of sprite animations */
void driversEd_AnimClear(void) {
    s16 *anim = driversEd_ActorAnims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
