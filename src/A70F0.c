#include "common.h"
#include "types.h"

extern OSThread *D_800CDEC8_CEAC8;
extern OSThread *D_800CDED0_CEAD0;

void func_8009D33C_9DF3C(OSThread **);

void osYieldThread(void) {
    register u32 saveMask = __osDisableInt();

    D_800CDED0_CEAD0->state = OS_STATE_RUNNABLE;
    func_8009D33C_9DF3C(&D_800CDEC8_CEAC8);
    __osRestoreInt(saveMask);
}
