#include "common.h"
#include "types.h"

extern Process *D_8010931C_16763C_BobOmbBarrage;

void func_8010281C_160B3C_BobOmbBarrage(void *ptr);
void func_80102800_160B20_BobOmbBarrage(void *ptr);

void func_80102800_160B20_BobOmbBarrage(void *ptr) {
    func_8010281C_160B3C_BobOmbBarrage(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_BobOmbBarrage/160B20", func_8010281C_160B3C_BobOmbBarrage);
