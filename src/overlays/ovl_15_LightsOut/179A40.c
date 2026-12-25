/*
 * Lights Out: the lists of objects. The object keeps a list entry for each thing in the game (sprite, state, timer,
 * player); these functions clear the entries before use.
 */
#include "common.h"
#include "engine/graphics.h"
#include "types.h"
#include "game/mgactor.h"
#include "overlays/ovl_15.h"

extern u8 lightsOut_Unused; // only cleared

// Empties the list of objects.
void lightsOut_ActorClear(void) {
    MgLightActor *actor = lightsOut_Actors;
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
        actor->no = 0;
        actor->workS[0] = 0;
        actor->workS[1] = 0;
        actor->workS[2] = 0;
        actor->workS[3] = 0;
        actor->workF[0] = 0;
        actor->workF[1] = 0;
        actor->workF[2] = 0;
        actor->workF[3] = 0;
        actor->reachY = 0;
        for (j = 0; j < 2; j++) {
            actor->pathNum[j] = 0;
            actor->path[j] = 0;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                actor->mtx[j][k] = 0.0f;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        lightsOut_IsStartUsed[i] = 0;
    }
    lightsOut_Unused = 0;
}

// Empties the list of sprites.
void lightsOut_AnimClear(void) {
    s16 *anim = lightsOut_Anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
