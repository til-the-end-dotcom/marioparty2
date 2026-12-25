/* libultra: io/conteeplongread.c and os/getcurrfaultedthread.c. Mario Party 3: src/2.0L/io/conteeplongread.c. */
#include "common.h"
#include "types.h"

extern Process *current_process;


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

// Libultra: the thread that crashed last.
Process *__osGetCurrFaultedThread() {
    return current_process;
}
