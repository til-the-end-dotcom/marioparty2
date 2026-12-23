#include "common.h"
#include "types.h"

extern u32 D_800CDE30_CEA30;
extern OSMesg D_800F4CD0_F58D0[];
extern OSMesgQueue D_800FC9A0_FD5A0;

void __osSiCreateAccessQueue(void);

void __osPiCreateAccessQueue(void) {
    D_800CDE30_CEA30 = 1;
    osCreateMesgQueue(&D_800FC9A0_FD5A0, D_800F4CD0_F58D0, 1);
    osSendMesg(&D_800FC9A0_FD5A0, NULL, OS_MESG_NOBLOCK);
}

void __osPiGetAccess(void) {
    OSMesg dummyMesg;

    if (!D_800CDE30_CEA30) {
        __osPiCreateAccessQueue();
    }
    osRecvMesg(&D_800FC9A0_FD5A0, &dummyMesg, OS_MESG_BLOCK);
}

void __osPiRelAccess(void) {
    osSendMesg(&D_800FC9A0_FD5A0, NULL, OS_MESG_NOBLOCK);
}
