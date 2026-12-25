/*
 * Mecha Marathon: the lists of objects. The object keeps a list entry for each thing in the game (sprite, state,
 * timer, player); these functions clear the entries before use.
 */
#include "common.h"
#include "engine/graphics.h"
#include "game/mgactor.h"
#include "overlays/ovl_25.h"

extern MgActor mechaMarathon_Actors[];
extern s16 mechaMarathon_Anims[];

/* clears the list of objects */
void mechaMarathon_ActorClear(void) {
    MgActor *actor = mechaMarathon_Actors;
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

/* clears the list of sprite animations */
void mechaMarathon_AnimClear(void) {
    s16 *anim = mechaMarathon_Anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
