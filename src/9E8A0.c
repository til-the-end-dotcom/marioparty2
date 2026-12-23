#include "common.h"
extern s32 D_800CDE20_CEA20;
extern OSPiHandle D_800FC738_FD338;
extern void func_800A5530_A6130(void *, int);
extern OSPiHandle *D_800CDE0C_CEA0C;

OSPiHandle *osCartRomInit(void) {
    u32 value = 0;
    u32 saveMask;
    register u32 stat;
    u32 latency;
    u32 pulse;
    u32 pageSize;
    u32 relDuration;

    __osPiGetAccess();
    if (!D_800CDE20_CEA20) {
        __osPiRelAccess();
        return &D_800FC738_FD338;
    }
    D_800CDE20_CEA20 = 0;
    D_800FC738_FD338.type = 0;
    D_800FC738_FD338.baseAddress = 0xB0000000;
    D_800FC738_FD338.domain = 0;
    D_800FC738_FD338.speed = 0;
    func_800A5530_A6130(&D_800FC738_FD338.transferInfo, sizeof(__OSTranxInfo));
    stat = *(vu32 *)0xA4600010;
    while (stat & 3) {
        stat = *(vu32 *)0xA4600010;
    }
    latency = *(vu32 *)0xA4600014;
    pageSize = *(vu32 *)0xA460001C;
    relDuration = *(vu32 *)0xA4600020;
    pulse = *(vu32 *)0xA4600018;
    *(vu32 *)0xA4600014 = 0xFF;
    *(vu32 *)0xA460001C = 0;
    *(vu32 *)0xA4600020 = 3;
    *(vu32 *)0xA4600018 = 0xFF;
    value = *(vu32 *)(D_800FC738_FD338.baseAddress | 0xA0000000);
    *(vu32 *)0xA4600014 = latency;
    *(vu32 *)0xA460001C = pageSize;
    *(vu32 *)0xA4600020 = relDuration;
    *(vu32 *)0xA4600018 = pulse;
    D_800FC738_FD338.latency = value & 0xFF;
    D_800FC738_FD338.pageSize = (value >> 16) & 0xF;
    D_800FC738_FD338.relDuration = (value >> 20) & 0xF;
    D_800FC738_FD338.pulse = (value >> 8) & 0xFF;
    saveMask = __osDisableInt();
    D_800FC738_FD338.next = D_800CDE0C_CEA0C;
    D_800CDE0C_CEA0C = &D_800FC738_FD338;
    __osRestoreInt(saveMask);
    __osPiRelAccess();
    return &D_800FC738_FD338;
}
