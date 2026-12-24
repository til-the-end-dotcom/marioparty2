#ifndef _ROM_H
#define _ROM_H

#include "ultra64.h"
#include "common_structs.h"

// src/rom.c
void dmaInit(void);
s32 dmaRead(void *src, void *dest, s32 size);
s32 HuRomDmaCodeRead(void *src, void *dest, s32 size);

extern OSPiHandle *dmaPiHandle;

// Addresses of the files in the ROM. They are segments of marioparty2.yaml.
extern u8 mainfs_ROM_START[]; // models, sprites and other files, see DataInit
extern u8 strings_ROM_START[]; // messages
extern u8 hvq_data_ROM_START[]; // background pictures
extern u8 hvq_anim_ROM_START[]; // moving parts of the background pictures
extern u8 audio_mbf0_ROM_START[]; // music
extern u8 audio_sbf0_ROM_START[]; // sound effects
extern u8 audio_sbf1_ROM_START[];
extern u8 audio_fxd0_ROM_START[]; // reverb settings

#endif
