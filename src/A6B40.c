#include "common.h"
#include "types.h"

extern u32 D_800CDEB0_CEAB0;
extern OSMesg D_800F4D20_F5920[];
extern OSMesgQueue D_801027E0_1033E0;

inline void __osSiCreateAccessQueue(void);

inline void __osSiCreateAccessQueue(void) {
    D_800CDEB0_CEAB0 = 1;
    osCreateMesgQueue(&D_801027E0_1033E0, D_800F4D20_F5920, 1);
    osSendMesg(&D_801027E0_1033E0, NULL, OS_MESG_NOBLOCK);
}

void osSiGetAccess(void) {
    OSMesg dummyMesg;

    if (!D_800CDEB0_CEAB0) {
        __osSiCreateAccessQueue();
    }
    osRecvMesg(&D_801027E0_1033E0, &dummyMesg, OS_MESG_BLOCK);
}

void __osSiRelAccess(void) {
    osSendMesg(&D_801027E0_1033E0, NULL, 0);
}
