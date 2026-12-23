#include "common.h"
#include "types.h"

s32 func_800A8540_A9140(OSPiHandle *, u32, u32);
void __osPiGetAccess(void);
void __osPiRelAccess(void);

s32 osEPiWriteIo(OSPiHandle *pihandle, u32 devAddr, u32 data) {
    register s32 ret;

    __osPiGetAccess();
    ret = func_800A8540_A9140(pihandle, devAddr, data);
    __osPiRelAccess();
    return ret;
}
