#include "common.h"
#include "types.h"

extern u8 D_800F9D20_FA920;
extern u8 D_800FC9E8_FD5E8;
extern u8 D_800FDEA1_FEAA1;
extern Gfx D_800CDCA8_CE8A8[];
extern f32 D_800FCE88_FDA88;
extern f32 D_80101054_101C54;
extern Gfx D_800CDC58_CE858[];
extern s32 D_800CDC54_CE854;
extern u8 D_8010116C_101D6C;
extern s32 D_80101638_102238;
typedef struct {
    /* 0x00 */ s16 width;
    /* 0x02 */ s16 height;
    /* 0x04 */ void *data;
} WipeMask;

extern WipeMask D_800FD834_FE434;
extern s32 D_800ED8F0_EE4F0;
extern s32 D_800ED8F4_EE4F4;
extern u8 D_800ED8F8_EE4F8;
extern void *D_800ED8FC_EE4FC;
extern s16 D_800ED900_EE500;
extern s16 D_800ED902_EE502;

s32 func_8008F640_90240(Gfx **dl);
void func_8008F7F4_903F4(Gfx **dl, u8 alpha, Gfx *arg2);
s32 func_8008F71C_9031C(Gfx **dl);
s32 func_8008F8C8_904C8(Gfx **dl);
void func_8008FD5C_9095C(Gfx **, s32);
s32 func_8008FA5C_9065C(Gfx **dl);
void func_8008FB34_90734(Gfx **dl, s32 arg1);
void func_8003F710_40310(Gfx **dl, s32 img, s32 arg2, s32 arg3, s32 width, s32 height, s32 uls, s32 ult,
                        s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void func_8008FD1C_9091C(Gfx **dl);
s32 func_8008FFE4_90BE4(void *ptr);
void func_8009110C_91D0C(s32 arg0, f32 arg1, f32 arg2);
void *func_80091024_91C24(s32 arg0);
s32 func_80091EC0_92AC0(s32 arg0);
s32 func_80091FC8_92BC8(s32 arg0);
void func_80092A24_93624(Gfx **gfx);
void func_80092A5C_9365C(Gfx **gfx);

extern Gfx D_800CDCC8_CE8C8[];
extern s32 D_800F8418_F9018;
extern u8 D_800F92DC_F9EDC;

extern u8 D_800CDC50_CE850;
extern u8 D_800F8C56_F9856;
struct N_PVoice_s {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ s32 offset;
};
typedef struct N_ALVoice_s {
    ALLink node;
    struct N_PVoice_s *pvoice;
    ALWaveTable *table;
    void *clientPrivate;
    s16 state;
    s16 priority;
    s16 fxBus;
    s16 unityPitch;
} N_ALVoice;
typedef struct ALParam_s {
    /* 0x00 */ struct ALParam_s *next;
    /* 0x04 */ s32 delta;
    /* 0x08 */ s16 type;
    /* 0x0A */ s16 unity;
    /* 0x0C */ union {
        f32 f;
        s32 i;
    } data;
    /* 0x10 */ union {
        f32 f;
        s32 i;
    } moredata;
    /* 0x14 */ union {
        f32 f;
        s32 i;
    } stillmoredata;
    /* 0x18 */ union {
        f32 f;
        s32 i;
    } yetstillmoredata;
} ALParam;
typedef struct {
    /* 0x00 */ struct ALParam_s *next;
    /* 0x04 */ s32 delta;
    /* 0x08 */ s16 type;
    /* 0x0A */ s16 unity;
    /* 0x0C */ f32 pitch;
    /* 0x10 */ s16 volume;
    /* 0x12 */ u8 pan;
    /* 0x13 */ u8 fxMix;
    /* 0x14 */ s32 samples;
    /* 0x18 */ ALWaveTable *wave;
} ALStartParamAlt;
typedef struct {
    ALPlayer *head; /* client list head                     */
    ALPlayer *n_seqp1; /* for fade in / fade out */
    ALPlayer *n_seqp2;
    ALPlayer *n_sndp;

    ALLink pFreeList; /* list of free physical voices         */
    ALLink pAllocList; /* list of allocated physical voices    */
    ALLink pLameList; /* list of voices ready to be freed     */
    s32 paramSamples;
    s32 curSamples; /* samples from start of game           */
    ALDMANew dma;
    ALHeap *heap;
    struct ALParam_s *paramList;
    struct N_ALMainBus_s *mainBus;
    struct N_ALAuxBus_s *auxBus;
    s32 numPVoices;
    s32 maxAuxBusses;
    s32 outputRate;
    s32 maxOutSamples;
    s32 sv_dramout;
    s32 sv_first;
} N_ALSynth;
enum {
    AL_FILTER_FREE_VOICE,
    AL_FILTER_SET_SOURCE,
    AL_FILTER_ADD_SOURCE,
    AL_FILTER_ADD_UPDATE,
    AL_FILTER_RESET,
    AL_FILTER_SET_WAVETABLE,
    AL_FILTER_SET_DRAM,
    AL_FILTER_SET_PITCH,
    AL_FILTER_SET_UNITY_PITCH,
    AL_FILTER_START,
    AL_FILTER_SET_STATE,
    AL_FILTER_SET_VOLUME,
    AL_FILTER_SET_PAN,
    AL_FILTER_START_VOICE_ALT,
    AL_FILTER_START_VOICE,
    AL_FILTER_STOP_VOICE,
    AL_FILTER_SET_FXAMT
};
ALParam *func_800A13EC_A1FEC(void);
extern u8 D_800F8428_F9028;
s32 func_800A150C_A210C(ALMicroTime t);

#include "game/wipe.h"
#include "engine/mallocblock.h"

typedef struct {
    /* 0x00 */ Vtx *vtx;
    /* 0x04 */ Gfx *dl;
} WipeQuadWork;

extern WipeQuadWork *D_800F8FD8_F9BD8;
extern Mtx D_800FDDA0_FE9A0[];
extern Mtx D_00101400[];
extern Mtx D_80101400_102000[];
extern s16 D_800FFFD6_100BD6;
extern Vp D_800CDCB8_CE8B8;

void func_80068DAC_699AC(void);
s32 func_8008FF08_90B08(Gfx **dl);
Gfx *func_80090000_90C00(Gfx *dl, Vtx *vtx);
s32 func_80090460_91060(Gfx **dl);
s32 func_80090E84_91A84(s32 arg0);
s32 func_80090F40_91B40(s32 arg0);
s32 func_80091B20_92720(s32 arg0);
s32 func_80091BE0_927E0(s32 arg0);
s32 func_80091CB4_928B4(s32 arg0);
s32 func_80091DBC_929BC(s32 arg0);
s32 func_800920CC_92CCC(s32 arg0);
s32 func_800921D4_92DD4(s32 arg0);
s32 func_800922D8_92ED8(s32 arg0);
s32 func_80092398_92F98(s32 arg0);
s32 func_8009246C_9306C(s32 arg0);
s32 func_8009252C_9312C(s32 arg0);
s32 func_80092600_93200(s32 arg0, s32 dataNum);
s32 func_8009270C_9330C(s32 arg0, s32 dataNum);
void func_80068E64_69A64(Gfx **);
void func_800A46C0_A52C0(Mtx *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);
void func_800A29A0_A35A0(Mtx *m, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);

void func_8008EFB0_8FBB0(void) {
    D_800F92DC_F9EDC = 0;
    D_800F8C56_F9856 = 0;
    D_800FDEA1_FEAA1 = 0;
    D_800FC9E8_FD5E8 = 0;
    D_800F9D20_FA920 = 0;
    D_8010116C_101D6C = 0;
    func_80068DAC_699AC();
}

void func_8008EFF8_8FBF8(Gfx **dl) {
    if (D_800F8C56_F9856 == 3) {
        if (D_800CDC50_CE850 == 0xFE) {
            func_8008FD1C_9091C(dl);
        } else {
            func_8008F7F4_903F4(dl, 0xFF, D_800CDCA8_CE8A8);
        }
        return;
    }
    func_80068E64_69A64(dl);
    if (D_800F8C56_F9856 == 0) {
        return;
    }
    switch (D_800F8C56_F9856) {
        case 1:
            switch (D_800CDC50_CE850) {
                case 0:
                    D_800F92DC_F9EDC = func_8008F640_90240(dl);
                    break;
                case 0xFE:
                    D_800F92DC_F9EDC = func_8008F8C8_904C8(dl);
                    break;
                case 0xFD:
                    D_800F92DC_F9EDC = func_8008FF08_90B08(dl);
                    break;
                case 0xFC:
                    D_800F92DC_F9EDC = 0;
                    break;
                case 1:
                    D_800F92DC_F9EDC = func_80090E84_91A84((s32)dl);
                    break;
                case 2:
                    D_800F92DC_F9EDC = func_80091B20_92720((s32)dl);
                    break;
                case 3:
                    D_800F92DC_F9EDC = func_80091CB4_928B4((s32)dl);
                    break;
                case 4:
                    D_800F92DC_F9EDC = func_80091EC0_92AC0((s32)dl);
                    break;
                case 5:
                    D_800F92DC_F9EDC = func_800920CC_92CCC((s32)dl);
                    break;
                case 6:
                    D_800F92DC_F9EDC = func_800922D8_92ED8((s32)dl);
                    break;
                case 7:
                    D_800F92DC_F9EDC = func_8009246C_9306C((s32)dl);
                    break;
                case 8:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x1C);
                    break;
                case 9:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x20);
                    break;
                case 0xA:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x21);
                    break;
                case 0xB:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x22);
                    break;
                case 0xC:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x1D);
                    break;
                case 0xD:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x1E);
                    break;
                case 0xE:
                    D_800F92DC_F9EDC = func_80092600_93200((s32)dl, 0x1F);
                    break;
            }
            D_80101054_101C54 += 1.0f;
            if (D_800F92DC_F9EDC == 0) {
                func_8008F624_90224(0, 0, 0);
                if (D_800CDC54_CE854 != 0) {
                    if (D_8010116C_101D6C == 0) {
                        HuMemMemoryFreePerm((void *)D_800CDC54_CE854);
                    }
                    D_800CDC54_CE854 = 0;
                }
                func_800273A8_27FA8(28000);
            }
            break;
        case 2:
            switch (D_800CDC50_CE850) {
                case 0:
                    D_800F92DC_F9EDC = func_8008F71C_9031C(dl);
                    break;
                case 0xFE:
                    D_800F92DC_F9EDC = func_8008FA5C_9065C(dl);
                    break;
                case 0xFD:
                    D_800F92DC_F9EDC = func_8008FFE4_90BE4(dl);
                    break;
                case 0xFC:
                    D_800F92DC_F9EDC = func_80090460_91060(dl);
                    break;
                case 1:
                    D_800F92DC_F9EDC = func_80090F40_91B40((s32)dl);
                    break;
                case 2:
                    D_800F92DC_F9EDC = func_80091BE0_927E0((s32)dl);
                    break;
                case 3:
                    D_800F92DC_F9EDC = func_80091DBC_929BC((s32)dl);
                    break;
                case 4:
                    D_800F92DC_F9EDC = func_80091FC8_92BC8((s32)dl);
                    break;
                case 5:
                    D_800F92DC_F9EDC = func_800921D4_92DD4((s32)dl);
                    break;
                case 6:
                    D_800F92DC_F9EDC = func_80092398_92F98((s32)dl);
                    break;
                case 7:
                    D_800F92DC_F9EDC = func_8009252C_9312C((s32)dl);
                    break;
                case 8:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x1C);
                    break;
                case 9:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x20);
                    break;
                case 0xA:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x21);
                    break;
                case 0xB:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x22);
                    break;
                case 0xC:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x1D);
                    break;
                case 0xD:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x1E);
                    break;
                case 0xE:
                    D_800F92DC_F9EDC = func_8009270C_9330C((s32)dl, 0x1F);
                    break;
            }
            D_80101054_101C54 += 1.0f;
            break;
    }
    if (D_800F92DC_F9EDC == 0) {
        if (D_800F8C56_F9856 == 2) {
            D_800F8C56_F9856 = 3;
        } else {
            D_800F8C56_F9856 = 0;
        }
        D_80101054_101C54 = 0.0f;
    }
}

void InitFadeIn(s16 type, s16 duration) {
    if (D_800F92DC_F9EDC == 0) {
        D_800F8C56_F9856 = 1;
        D_800F92DC_F9EDC = 1;
        if (type != 0xFF) {
            D_800CDC50_CE850 = type;
        }
        D_800FCE88_FDA88 = duration;
        D_80101054_101C54 = 0;
    }
}

void InitFadeOut(s16 type, s16 duration) {
    if (D_800F92DC_F9EDC == 0) {
        D_800F8C56_F9856 = 2;
        D_800F92DC_F9EDC = 1;
        if (type != 0xFF) {
            D_800CDC50_CE850 = type;
        }
        D_800FCE88_FDA88 = duration;
        D_80101054_101C54 = 0;
    }
}

s32 func_8008F618_90218(void) {
    return D_800F92DC_F9EDC;
}

void func_8008F624_90224(u8 arg0, u8 arg1, u8 arg2) {
    D_800F9D20_FA920 = arg0;
    D_800FC9E8_FD5E8 = arg1;
    D_800FDEA1_FEAA1 = arg2;
}

s32 func_8008F640_90240(Gfx **dl) {
    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    func_8008F7F4_903F4(dl, 255.0f - D_80101054_101C54 / D_800FCE88_FDA88 * 255.0f, D_800CDCA8_CE8A8);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_8008F71C_9031C(Gfx **dl) {
    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    func_8008F7F4_903F4(dl, D_80101054_101C54 / D_800FCE88_FDA88 * 255.0f, D_800CDCA8_CE8A8);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

void func_8008F7F4_903F4(Gfx **dl, u8 alpha, Gfx *arg2) {
    gSPDisplayList((*dl)++, D_800CDC58_CE858);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, D_800F9D20_FA920, D_800FC9E8_FD5E8, D_800FDEA1_FEAA1, alpha);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

s32 func_8008F8C8_904C8(Gfx **dl) {
    u8 alpha;

    if (D_800CDC54_CE854 == 0) {
        return 0;
    }
    if (D_800FCE88_FDA88 == 0.0f) {
        goto end;
    }
    alpha = 255.0f - D_80101054_101C54 / D_800FCE88_FDA88 * 255.0f;
    gSPDisplayList((*dl)++, D_800CDC58_CE858);
    gDPSetCombineMode((*dl)++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, alpha);
    func_8008FD5C_9095C(dl, D_80101638_102238);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
    end:
        if (D_8010116C_101D6C == 0) {
            HuMemMemoryFreePerm((void *)D_800CDC54_CE854);
        }
        D_800CDC54_CE854 = 0;
        return 0;
    }
    return 1;
}

s32 func_8008FA5C_9065C(Gfx **dl) {
    gSPDisplayList((*dl)++, D_800CDC58_CE858);
    if (D_80101054_101C54 == 0.0f) {
        D_800CDC54_CE854 = (s32)HuMemMemoryAllocPerm(0x25840);
        D_80101638_102238 = (D_800CDC54_CE854 + 0x3F) & ~0x3F;
        func_8008FB34_90734(dl, D_80101638_102238);
        return 1;
    }
    func_8008FD5C_9095C(dl, D_80101638_102238);
    if (D_80101054_101C54 > 1.0f) {
        return 0;
    }
    return 1;
}

void func_8008FB34_90734(Gfx **dl, s32 img) {
    s16 y;
    s16 x;

    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, img);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            func_8003F710_40310(dl, (x + y * 320) * 2 + 0x02000000, 0, 2, 320, 240, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x02000000);
}

void func_8008FD1C_9091C(Gfx **dl) {
    gSPDisplayList((*dl)++, D_800CDC58_CE858);
    func_8008FD5C_9095C(dl, D_80101638_102238);
}

void func_8008FD5C_9095C(Gfx **dl, s32 img) {
    s16 y;
    s16 x;

    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            func_8003F710_40310(dl, img + (x + y * 320) * 2, 0, 2, 320, 240, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
}

s32 func_8008FF08_90B08(Gfx **dl) {
    WipeQuadWork *work;

    if (D_80101054_101C54 == 0.0f) {
        D_800F8FD8_F9BD8 = func_80027154_27D54(sizeof(WipeQuadWork), 28000);
        work = D_800F8FD8_F9BD8;
        work->vtx = func_80027154_27D54(100 * 4 * sizeof(Vtx), 28000);
        work->dl = func_80027154_27D54(1000 * sizeof(Gfx), 28000);
        func_80090000_90C00(work->dl, work->vtx);
    }
    work = D_800F8FD8_F9BD8;
    gSPDisplayList((*dl)++, work->dl);
    if (D_80101054_101C54 >= 60.0f) {
        return 0;
    }
    return 1;
}

s32 func_8008FFE4_90BE4(void *ptr) {
    return func_8008FA5C_9065C(ptr);
}

Gfx *func_80090000_90C00(Gfx *dl, Vtx *vtx) {
    u16 norm;
    Gfx *gfx = dl;
    s32 ofs;
    s16 x;
    s16 y;

    gSPDisplayList(gfx++, D_800CDC58_CE858);
    gDPSetCombineMode(gfx++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    func_800A46C0_A52C0(&D_800FDDA0_FE9A0[D_800FFFD6_100BD6], &norm, 20.0f, 320.0f / 240.0f, 80.0f, 8000.0f, 1.0f);
    func_800A29A0_A35A0(&D_80101400_102000[D_800FFFD6_100BD6], 0.0f, 0.0f, 3000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    gSPPerspNormalize(gfx++, &norm);
    gSPViewport(gfx++, &D_800CDCB8_CE8B8);
    gSPMatrix(gfx++, osVirtualToPhysical(&D_800FDDA0_FE9A0[D_800FFFD6_100BD6]), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(gfx++, &D_00101400[D_800FFFD6_100BD6], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    for (y = 96; y >= -120; y -= 24) {
        for (x = -160; x < 160; x += 32) {
            ofs = (96 - y) * 320 + 160;
            func_8003F710_40310(&gfx, D_80101638_102238 + (x + ofs) * 2, 0, 2, 320, 240, 0, 0, 32, 24, 0, 2, 2, 5, 5, 0, 0);
            gSPVertex(gfx++, osVirtualToPhysical(vtx), 4, 0);
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
            vtx->n.ob[0] = x * 10;
            vtx->n.ob[1] = y * 10;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0x300;
            vtx->n.a = 255;
            vtx++;
            vtx->n.ob[0] = x * 10;
            vtx->n.ob[1] = y * 10 + 240;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0;
            vtx->n.a = 255;
            vtx++;
            vtx->n.ob[0] = x * 10 + 320;
            vtx->n.ob[1] = y * 10 + 240;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0;
            vtx->n.a = 255;
            vtx++;
            vtx->n.ob[0] = x * 10 + 320;
            vtx->n.ob[1] = y * 10;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0x300;
            vtx->n.a = 255;
            vtx++;
        }
    }
    gSPEndDisplayList(gfx++);
    return gfx;
}

s32 func_80090460_91060(Gfx **dl) {
    f32 scale;
    f32 inv;
    s32 img;
    s16 y;
    s16 x;

    if (D_800FCE88_FDA88 - 1.0f <= D_80101054_101C54) {
        func_8008F7F4_903F4(dl, 255, D_800CDCA8_CE8A8);
        return 0;
    }
    scale = 1.0f - D_80101054_101C54 / D_800FCE88_FDA88;
    inv = 1.0f / scale;
    gSPDisplayList((*dl)++, D_800CDC58_CE858);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 0);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    img = D_800F8418_F9018;
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x003D0800);
    gSPDisplayList((*dl)++, D_800CDCC8_CE8C8);
    gDPSetCombineMode((*dl)++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode((*dl)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            func_8003F710_40310(dl, img + (x + y * 320) * 2, 0, 2, 320, 240, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * scale * 4.0f, y * scale * 4.0f, (x * scale + scale * 64.0f) * 4.0f,
                                (y * scale + scale * 16.0f) * 4.0f, G_TX_RENDERTILE, 0, 0, inv * 1024.0f, inv * 1024.0f);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x02000000);
    img = 0x803D0800;
    for (y = 0; y < scale * 240.0f + 15.0f; y += 16) {
        for (x = 0; x < scale * 320.0f + 31.0f; x += 32) {
            func_8003F710_40310(dl, img + (x + y * 320) * 2, 0, 2, 320, 240, 0, 0, 32, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * inv * 4.0f, y * inv * 4.0f, (x + 32) * inv * 4.0f, (y + 16) * inv * 4.0f,
                                G_TX_RENDERTILE, 0, 0, scale * 1024.0f, scale * 1024.0f);
        }
    }
    gDPPipeSync((*dl)++);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 0, 0, 0, 8);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
    return 1;
}

s32 func_80090E84_91A84(s32 arg0) {
    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(21);
    }
    func_8009110C_91D0C(arg0, D_80101054_101C54 / D_800FCE88_FDA88, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80090F40_91B40(s32 arg0) {
    f32 t;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(21);
    }
    t = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 1.1f;
    func_8009110C_91D0C(arg0, t, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

void *func_80091024_91C24(s32 arg0) {
    u8 *data = DataRead(arg0);
    u8 *p = data + (data[2] << 8) + data[3];

    D_800FD834_FE434.width = (p[4] << 8) + p[5];
    D_800FD834_FE434.height = (p[6] << 8) + p[7];
    p = data + (p[2] << 8) + p[3];
    D_800FD834_FE434.data = func_80027154_27D54(D_800FD834_FE434.width * D_800FD834_FE434.height, 28000);
    bcopy(p, D_800FD834_FE434.data, D_800FD834_FE434.width * D_800FD834_FE434.height);
    DataClose(data);
    return data;
}

void func_8009110C_91D0C(s32 arg0, f32 progress, f32 alpha) {
    Gfx **dl = (Gfx **)arg0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    f32 size;
    f32 scale;

    if (progress == 0.0f) {
        func_8008F7F4_903F4(dl, 255, D_800CDCA8_CE8A8);
        return;
    }
    gSPDisplayList((*dl)++, D_800CDC58_CE858);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombine((*dl)++, 0xFFB3FF, 0xFF65FEFF);
    gDPLoadTextureBlock((*dl)++, D_800FD834_FE434.data, G_IM_FMT_I, G_IM_SIZ_8b, D_800FD834_FE434.width,
                        D_800FD834_FE434.height, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor((*dl)++, 0, 0, D_800F9D20_FA920, D_800FC9E8_FD5E8, D_800FDEA1_FEAA1, alpha * 255.0f);
    size = progress * 160.0f;
    x0 = 160.0f - size;
    y0 = 120.0f - size;
    x1 = size + 160.0f;
    y1 = size + 120.0f;
    scale = ((f32)x1 - (f32)x0) / D_800FD834_FE434.width;
    gSPScisTextureRectangle((*dl)++, x0 * 4, y0 * 4, x1 * 4, y1 * 4, G_TX_RENDERTILE, 0, 0, 1.0f / scale * 1024.0f,
                            1.0f / scale * 1024.0f);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombine((*dl)++, 0xFFFFFF, 0xFFFDF6FB);
    gDPSetPrimColor((*dl)++, 0, 0, D_800F9D20_FA920, D_800FC9E8_FD5E8, D_800FDEA1_FEAA1, alpha * 255.0f);
    if (y0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, 0, 320, y0);
    } else {
        y0 = 0;
    }
    if (y1 < 240) {
        gDPScisFillRectangle((*dl)++, 0, y1, 320, 240);
    } else {
        y1 = 240;
    }
    if (x0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, y0, x0, y1);
    }
    if (x1 < 320) {
        gDPScisFillRectangle((*dl)++, x1, y0, 320, y1);
    }
}

s32 func_80091B20_92720(s32 arg0) {
    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(22);
    }
    func_8009110C_91D0C(arg0, (D_80101054_101C54 / D_800FCE88_FDA88) * 2, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80091BE0_927E0(s32 arg0) {
    f32 t;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(22);
    }
    t = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    func_8009110C_91D0C(arg0, t, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80091CB4_928B4(s32 arg0) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(0x17);
    }
    scale = D_80101054_101C54 / D_800FCE88_FDA88 * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 > half) {
        alpha = 1.0f - (D_80101054_101C54 - half) / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80091DBC_929BC(s32 arg0) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(0x17);
    }
    scale = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 < half) {
        alpha = D_80101054_101C54 / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80091EC0_92AC0(s32 arg0) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(0x18);
    }
    scale = D_80101054_101C54 / D_800FCE88_FDA88 * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 > half) {
        alpha = 1.0f - (D_80101054_101C54 - half) / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80091FC8_92BC8(s32 arg0) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(0x18);
    }
    scale = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 < half) {
        alpha = D_80101054_101C54 / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_800920CC_92CCC(s32 arg0) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(0x19);
    }
    scale = D_80101054_101C54 / D_800FCE88_FDA88 * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 > half) {
        alpha = 1.0f - (D_80101054_101C54 - half) / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_800921D4_92DD4(s32 arg0) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(0x19);
    }
    scale = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 < half) {
        alpha = D_80101054_101C54 / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_800922D8_92ED8(s32 arg0) {
    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(26);
    }
    func_8009110C_91D0C(arg0, (D_80101054_101C54 / D_800FCE88_FDA88) * 2, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80092398_92F98(s32 arg0) {
    f32 t;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(26);
    }
    t = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    func_8009110C_91D0C(arg0, t, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_8009246C_9306C(s32 arg0) {
    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(27);
    }
    func_8009110C_91D0C(arg0, (D_80101054_101C54 / D_800FCE88_FDA88) * 2, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_8009252C_9312C(s32 arg0) {
    f32 t;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(27);
    }
    t = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    func_8009110C_91D0C(arg0, t, 1.0f);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_80092600_93200(s32 arg0, s32 dataNum) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(dataNum);
    }
    scale = D_80101054_101C54 / D_800FCE88_FDA88 * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 > half) {
        alpha = 1.0f - (D_80101054_101C54 - half) / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

s32 func_8009270C_9330C(s32 arg0, s32 dataNum) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800FCE88_FDA88 == 0.0f) {
        return 0;
    }
    if (D_80101054_101C54 == 0.0f) {
        func_80091024_91C24(dataNum);
    }
    scale = (1.0f - D_80101054_101C54 / D_800FCE88_FDA88) * 2;
    half = D_800FCE88_FDA88 * 0.5f;
    if (D_80101054_101C54 < half) {
        alpha = D_80101054_101C54 / half;
    } else {
        alpha = 1.0f;
    }
    func_8009110C_91D0C(arg0, scale, alpha);
    if (D_80101054_101C54 >= D_800FCE88_FDA88) {
        return 0;
    }
    return 1;
}

void func_80092814_93414(void) {
    Gfx *gfx;

    D_800ED8F0_EE4F0 = (s32)func_80027138_27D38(0x25840);
    gfx = D_800ED8FC_EE4FC = func_80027138_27D38(0x1900);
    D_800ED8F4_EE4F4 = (D_800ED8F0_EE4F0 + 0x3F) & ~0x3F;
    D_800ED900_EE500 = func_8002838C_28F8C(0, (void (*)(Gfx **, s32, s32))func_80092A24_93624, 6);
    gSPDisplayList(gfx++, D_800CDC58_CE858);
    func_8008FB34_90734(&gfx, D_800ED8F4_EE4F4);
    gSPEndDisplayList(gfx);
    D_800ED8F8_EE4F8 = 0;
}

s32 func_800928D0_934D0(void) {
    if (D_800ED8F8_EE4F8 < 3) {
        return 0;
    }
    func_80027340_27F40(D_800ED8FC_EE4FC);
    func_800283DC_28FDC(D_800ED900_EE500);
    return 1;
}

void func_80092914_93514(void) {
    Gfx *gfx;

    gfx = D_800ED8FC_EE4FC = func_80027138_27D38(0x1900);
    D_800ED902_EE502 = func_8002838C_28F8C(0, (void (*)(Gfx **, s32, s32))func_80092A5C_9365C, 0);
    gSPDisplayList(gfx++, D_800CDC58_CE858);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 128);
    func_8008FD5C_9095C(&gfx, D_800ED8F4_EE4F4);
    gSPEndDisplayList(gfx);
}

void func_800929EC_935EC(void) {
    func_80027340_27F40(D_800ED8FC_EE4FC);
    func_80027340_27F40(D_800ED8F0_EE4F0);
    func_800283DC_28FDC(D_800ED902_EE502);
}

void func_80092A24_93624(Gfx **gfx) {
    gSPDisplayList((*gfx)++, D_800ED8FC_EE4FC);
    D_800ED8F8_EE4F8++;
}

void func_80092A5C_9365C(Gfx **gfx) {
    gSPDisplayList((*gfx)++, D_800ED8FC_EE4FC);
}

void func_80092A80_93680(void) {
    D_800ED8F0_EE4F0 = D_800CDC54_CE854;
    D_800ED8F4_EE4F4 = D_80101638_102238;
    D_8010116C_101D6C = 1;
}

void func_80092AB0_936B0(void) {
    func_80027340_27F40(D_800ED8FC_EE4FC);
    HuMemMemoryFreePerm(D_800ED8F0_EE4F0);
    func_800283DC_28FDC(D_800ED902_EE502);
    D_8010116C_101D6C = 0;
}
