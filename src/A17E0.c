#include "common.h"

#include "PR/synthInternals.h"

void func_800A1610_A2210(ALSynth *drvr, ALPlayer *client);

void func_800A0BE0_A17E0(ALSndPlayer *sndp) {
    func_800A1610_A2210(&D_800CDE50_CEA50->drvr, &sndp->node);
}
