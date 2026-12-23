#include "common.h"
#include "types.h"
#include "game/mgplayer.h"

void func_801060E8_F77F8_CoffinCongestion(void);
void func_80106118_F7828_CoffinCongestion(void);
void func_80106314_F7A24_CoffinCongestion(void);
void func_80104478_F5B88_CoffinCongestion(void);
void func_801054C4_F6BD4_CoffinCongestion(void);
void func_801064C8_F7BD8_CoffinCongestion(void);

void func_80102800_F3F10_CoffinCongestion(void) {
    func_801060E8_F77F8_CoffinCongestion();
    D_800F8FE0_F9BE0 = 0;
    D_800FC87A_FD47A = 0;
    D_800FA606_FB206 = 0;
    func_80106118_F7828_CoffinCongestion();
    func_80106314_F7A24_CoffinCongestion();
    func_80104478_F5B88_CoffinCongestion();
    func_801054C4_F6BD4_CoffinCongestion();
    func_801064C8_F7BD8_CoffinCongestion();
}
