#include "common.h"
#include "types.h"

extern u32 D_800CDE30_CEA30;
extern OSMesg D_800F4CD0_F58D0[];
extern OSMesgQueue D_800FC9A0_FD5A0;

inline void __osPiCreateAccessQueue(void) {
    D_800CDE30_CEA30 = 1;
    osCreateMesgQueue(&D_800FC9A0_FD5A0, D_800F4CD0_F58D0, 1);
    osSendMesg(&D_800FC9A0_FD5A0, NULL, OS_MESG_NOBLOCK);
}

INCLUDE_ASM("asm/nonmatchings/9EDE0", __osPiGetAccess);

void __osPiRelAccess(void) {
    osSendMesg(&D_800FC9A0_FD5A0, NULL, OS_MESG_NOBLOCK);
}
