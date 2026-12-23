#include "ultra64.h"

extern s32 D_800CDD20_CE920;
extern u8 D_800F207C_F2C7C;
extern u16 D_800D3B34_D4734[];
extern u16 D_800D3B48_D4748[][16];
extern u8 D_800D3C48_D4848[][16];
u16 func_80098964_99564(u32);

s32 func_80098A90_99690(u32 startLba, u32 count, s32 *bytes) {
    u32 total;
    u32 blockSize;
    u16 zone;
    u16 physZone;
    s32 first;

    if (!D_800CDD20_CE920) {
        return -1;
    }
    total = 0;
    zone = 1;
    first = 1;
    startLba += 24;
    while (count != 0) {
        if (first || D_800D3B48_D4748[D_800F207C_F2C7C][zone] == startLba) {
            zone = func_80098964_99564(startLba);
            physZone = D_800D3C48_D4848[D_800F207C_F2C7C][zone];
            if (physZone > 7) {
                physZone -= 7;
            }
            blockSize = D_800D3B34_D4734[physZone];
        }
        total += blockSize;
        startLba++;
        count--;
        if (count != 0 && startLba > 0x10DB) {
            return 0x20;
        }
        first = 0;
    }
    *bytes = total;
    return 0;
}
