#ifndef _OVERLAYS_OVL_15_H
#define _OVERLAYS_OVL_15_H

#include "types.h"
#include "game/object.h"
#include "game/mgplayer.h"

extern u8 lightsOut_IsStartUsed[];
extern s16 lightsOut_Anims[];
extern MgLightActor lightsOut_Actors[];

void lightsOut_ActorClear(void);
void lightsOut_AnimClear(void);

#endif
