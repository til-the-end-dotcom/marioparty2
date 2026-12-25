/*
 * Archer-ival: the lists of objects. The object keeps a list entry for each thing in the game (sprite, state, timer,
 * player); these functions clear the entries before use.
 */
#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"
#include "overlays/ovl_17.h"

// Empties the list of objects.
void archerival_ActorClear(void) {
    MgActor *actor = archerival_Actors;
    u32 i;

    for (i = 0; i < 50; i++, actor++) {
        actor->obj = NULL;
        actor->sprite = 0;
        actor->x = 0.0f;
        actor->y = 0.0f;
        actor->z = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk20 = 0;
        actor->unk22 = 0;
        actor->unk24 = 0;
        actor->unk26 = 0;
        actor->unk28 = 0;
        actor->unk2A = 0;
        actor->comF = 0;
        actor->no = 0;
        actor->workS[0] = 0;
        actor->workS[1] = 0;
        actor->workS[2] = 0;
        actor->workS[3] = 0;
        actor->workF[0] = 0.0f;
        actor->workF[1] = 0.0f;
        actor->workF[2] = 0.0f;
        actor->workF[3] = 0.0f;
    }
}

// Empties the list of sprites.
void archerival_AnimClear(void) {
    s16 *anim = archerival_Anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
