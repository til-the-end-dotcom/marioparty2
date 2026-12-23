#include "common.h"
#include "types.h"

extern Process *D_800CDED4_CEAD4;

Process* func_8009CCB0_9D8B0();

s32 osEepromLongRead(OSMesgQueue *mq, u8 address, u8 *buffer, int length) {
    s32 ret = 0;

    while (length > 0) {
        ret = osEepromRead(mq, address, buffer);
        if (ret != 0) {
            return ret;
        }
        length -= EEPROM_BLOCK_SIZE;
        address++;
        buffer += EEPROM_BLOCK_SIZE;
    }
    return ret;
}

Process *func_8009CCB0_9D8B0() {
    return D_800CDED4_CEAD4;
}
