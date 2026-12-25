/*
 * Two start functions of Tile Driver: they clear the list of actors and the list of pictures.
 */
#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"

extern MgActor tileDriver_actors[];
extern s16 tileDriver_Anims[]; // pictures of the sprites

// Clears the list of actors.
void tileDriver_ActorClear(void) {
    MgActor *actor = tileDriver_actors;
    u32 i;

    for (i = 0; i < 100; i++, actor++) {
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

// Clears the list of pictures.
void tileDriver_AnimClear(void) {
    s16 *anim = tileDriver_Anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
