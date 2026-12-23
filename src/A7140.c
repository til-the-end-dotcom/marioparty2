#include "common.h"
#include "types.h"

extern u32 D_800F8414_F9014;
extern OSTime D_800FA6E8_FB2E8;

OSTime osGetTime(void) {
    u32 tmptime;
    u32 elapseCount;
    OSTime currentCount;
    register u32 saveMask;

    saveMask = __osDisableInt();
    tmptime = osGetCount();
    elapseCount = tmptime - D_800F8414_F9014;
    currentCount = D_800FA6E8_FB2E8;
    __osRestoreInt(saveMask);
    return currentCount + elapseCount;
}
