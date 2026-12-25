/* libultra: io/epiread.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"
#include "PR/piint.h"


s32 osEPiReadIo(OSPiHandle *pihandle, u32 devAddr, u32 *data) {
    register s32 ret;

    __osPiGetAccess();
    ret = osEPiRawReadIo(pihandle, devAddr, data);
    __osPiRelAccess();
    return ret;
}
