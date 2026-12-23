#include "common.h"
#include "game/board.h"
#include "types.h"

#define RM_BLEND(m1b,m2a,m2b,flags,mode) ((GBL_c1(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)) | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))
#define RM_OPA(flags,mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)
#define RM_XLU(flags,mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)
#define RM_BLEND_FOG(m1b,m2a,m2b,flags,mode) (G_RM_FOG_SHADE_A | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))
#define RM_FOG_XLU(flags,mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)
#define RM_FOG_OPA(flags,mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)
#define RM_PASS(flags,mode) RM_BLEND(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)
#define RM_FOG_PASS(flags,mode) RM_BLEND_FOG(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)
#define SET_COMBINE(hi, lo)   \
    {                         \
        cc = (u64)(hi) << 32; \
        cc |= (lo);           \
    }

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ char unk1[7];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ f32 unkC;
} UnkStruct_800D2070;

typedef struct UnkAnimTrack {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 axis;
    /* 0x02 */ u8 interp;
    /* 0x03 */ char unk03;
    /* 0x04 */ s16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ u16 target;
    /* 0x0A */ s16 timeIdx;
    /* 0x0C */ s16 valueIdx;
    /* 0x0E */ s16 count;
} UnkAnimTrack;

typedef struct UnkAnimKeys {
    /* 0x00 */ u8 count;
    /* 0x01 */ char unk01[7];
    /* 0x08 */ UnkAnimTrack **tracks;
    /* 0x0C */ u8 *kinds;
    /* 0x10 */ s16 *times;
    /* 0x14 */ f32 *values;
} UnkAnimKeys;

typedef struct {
    /* 0x00 */ f32 v;
    /* 0x04 */ f32 t0;
    /* 0x08 */ f32 t1;
} UnkMotKey;

typedef struct UnkMtnTrack {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} UnkMtnTrack;

typedef struct {
    /* 0x00 */ u8 n;
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 idx[4];
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
} HmfFace;

typedef struct UnkHmfJoint {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1A];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ HmfData *unk48;
    /* 0x4C */ f32 unk4C[4][4];
} UnkHmfJoint;

typedef struct UnkHmfNode {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x1A];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 *unk50;
    /* 0x54 */ HmfData *unk54;
    /* 0x58 */ f32 unk58[4][4];
} UnkHmfNode;

typedef struct {
    /* 0x00 */ char unk00[0x44];
    /* 0x44 */ Mtx *unk44;
} UnkHmfDrawArg;

typedef struct {
    /* 0x00 */ u8 next;
    /* 0x01 */ u8 prev;
    /* 0x02 */ s16 idx;
    /* 0x04 */ f32 dist;
} HmfSortNode;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x42];
    /* 0x44 */ Mtx *unk44;
    /* 0x48 */ HmfData *unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
} HmfSortEntry;

typedef struct UnkHmfObjXform {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ char unk2C[0x20];
    /* 0x4C */ f32 unk4C[4][4];
} UnkHmfObjXform;

typedef struct {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ char unk18[0x50];
    /* 0x68 */ s16 unk64;
    /* 0x6A */ char unk66[2];
    /* 0x6C */ struct UnkHmfObjXform *unk68;
    /* 0x70 */ char unk6C[0x14];
    /* 0x84 */ s32 unk80;
    /* 0x88 */ char unk84[8];
    /* 0x90 */ s32 unk8C;
    /* 0x94 */ char unk90[0x40];
    /* 0xD4 */ void (*unkD4)(f32 (*)[4], f32, f32, f32);
} UnkStruct_8002CAE4;

typedef struct UnkHmfObjXform2 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk28[0x28];
    /* 0x50 */ s16 *unk50;
    /* 0x54 */ char unk54[4];
    /* 0x58 */ f32 unk58[4][4];
} UnkHmfObjXform2;

typedef struct UnkMtnHmf {
    /* 0x00 */ char unk00[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ char unk10[0x20];
    /* 0x30 */ u8 *unk30;
    /* 0x34 */ u8 *unk34;
    /* 0x38 */ char unk38[0x64];
    /* 0x9C */ void *unk98;
} UnkMtnHmf;

typedef struct UnkMtnAnimEntry {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ char unk08[8];
} UnkMtnAnimEntry;

typedef struct UnkMtnAnimBlock {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ UnkMtnAnimEntry entries[1];
} UnkMtnAnimBlock;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 *unk8;
    /* 0x0C */ u8 (*unkC)[4];
} UnkHmfAnimEntry;

typedef struct {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ UnkHmfAnimEntry entries[1];
} UnkHmfAnimBlock;

typedef struct {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos0;
    /* 0x14 */ Vec rot0;
    /* 0x20 */ char unk20[0xC];
    /* 0x2C */ Vec pos;
    /* 0x38 */ Vec rot;
    /* 0x44 */ u8 posDirty;
    /* 0x45 */ u8 rotDirty;
    /* 0x46 */ char unk46[0x46];
} UnkAnimObj;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ Vec pos0;
    /* 0x10 */ Vec rot0;
    /* 0x1C */ Vec scale0;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec rot;
    /* 0x40 */ Vec scale;
    /* 0x4C */ u8 posDirty;
    /* 0x4D */ u8 rotDirty;
    /* 0x4E */ u8 scaleDirty;
    /* 0x4F */ char unk4F[0x49];
} UnkAnimNode;

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 frame;
    /* 0x0C */ UnkHmfAnimEntry entries[1];
} UnkHmfColorAnimBlock;

typedef struct UnkEspAnim {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ u16 unk04;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ u16 unk08;
} UnkEspAnim;

typedef struct UnkStruct_800D59F8 {
    /* 0x00 */ void *unk00;
    /* 0x04 */ u8 *unk04;
    /* 0x08 */ u8 *unk08;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
} UnkStruct_800D59F8;

typedef struct UnkStruct_80030208_Unk58 {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 frame;
    /* 0x04 */ s16 *pos;
    /* 0x08 */ u8 *color;
    /* 0x0C */ u8 *flags;
} UnkStruct_80030208_Unk58; // sizeof 0x10

typedef struct {
    /* 0x00 */ char unk00[0x1E];
    /* 0x1E */ s16 numColors;
    /* 0x20 */ char unk20[8];
    /* 0x28 */ void *img;
} HmfPalette;

typedef struct {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u8 fmt;
    /* 0x1D */ u8 siz;
    /* 0x1E */ u8 width;
    /* 0x1F */ u8 height;
    /* 0x20 */ char unk20[8];
    /* 0x28 */ void *img;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ HmfPalette *pal;
} HmfTexture;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2[4];
    /* 0x0A */ u8 unkA;
    /* 0x0C */ HmfData_Unk88_Entry *unkC;
    /* 0x10 */ HmfData_Unk84_Entry *unk10;
} UnkHmfPoly; // size: 0x14

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x02 */ s16 unk2[11];
} UnkHmfPolyInfo; // size: 0x18

typedef struct UnkStruct_800FD4F0 {
    /* 0x00 */ Hilite hilite;
    /* 0x10 */ char unk10[0x30];
    /* 0x40 */ LookAt lookat;
} UnkStruct_800FD4F0; // sizeof 0x60

typedef struct UnkStruct_80031324_Shape {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u16 count;
    /* 0x1E */ char unk1E[0xA];
    /* 0x28 */ s16 *idx;
    /* 0x2C */ s16 *pos;
    /* 0x30 */ s8 *color;
} UnkStruct_80031324_Shape;

typedef struct UnkStruct_80031324_Key {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 frameNum;
    /* 0x04 */ s16 *shape;
} UnkStruct_80031324_Key;

typedef struct UnkStruct_80031324 {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ u16 vtxNum;
    /* 0x1A */ char unk1A[8];
    /* 0x22 */ s16 keyNum;
    /* 0x24 */ char unk24[0x1C];
    /* 0x40 */ Vtx_t *vtx;
    /* 0x44 */ Vtx_t *vtxBuf[4];
    /* 0x54 */ char unk54[8];
    /* 0x5C */ UnkStruct_80030208_Unk58 *work;
    /* 0x60 */ s16 *vtxIdx;
    /* 0x64 */ char unk64[0x54];
    /* 0xB8 */ UnkStruct_80031324_Shape *shape;
    /* 0xBC */ UnkStruct_80031324_Key *key;
} UnkStruct_80031324;

typedef struct UnkStruct_800303C8 {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ u8 unk08;
    /* 0x09 */ char unk09[0x5B];
    /* 0x64 */ UnkStruct_80031324 *hmf;
} UnkStruct_800303C8;

void func_800268D0_274D0(void);
void func_8003B9D0_3C5D0(void);
void func_8003CAA0_3D6A0(void);
void func_80031FD8_32BD8(HmfData *, s16, Mtx *, Mtx *);
void func_800B30D0_B3CD0(Mtx *, Mtx *);
void func_80036B98_37798(void);
void func_80036C44_37844(s32 arg0, u32 flags, s16 arg2);
void func_80036D5C_3795C(HmfData *, s16);
void func_80037C7C_3887C(s32 arg0, s16 arg1);
s16 func_80038398_38F98(HmfData *, const char *);
void func_800384C8_390C8(HmfData *, s16, HmfData *);
s32 func_80038E38_39A38(void *, HmfData *);
f32 func_8003A154_3AD54(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time);
void func_8003B7A8_3C3A8(s16, s16, s32, s16, s16, s16);
void func_8003057C_3117C(HmfData *hmf);
void func_80026C40_27840(void);
void func_8003076C_3136C(HmfData *hmf);
void func_80038C04_39804(Gfx **gfx, s16 n, u32 color);
void func_800329E8_335E8(HmfData *hmf, s16 idx);
void func_80030668_31268(HmfData *hmf);
void func_8003BB58_3C758(HmfData *hmf);
void func_800A4150_A4D50(float mf[4][4]);
s32 func_80038024_38C24(HmfData *arg0, s16 arg1, s32 arg2, s32 arg3);
void func_80025BA4_267A4(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_80039B54_3A754(HmfData *, f32, HmfModelData_Unk64_Unk8C_Struct *, s32);
void func_8003A4B8_3B0B8(HmfData *, f32, f32);
void func_80030D58_31958(HmfData *, s16);
void func_800316F0_322F0(HmfData *, s32);
void func_80031170_31D70(HmfData *, s32);
void func_800B37C0_B43C0(f32 (*)[4]);
void func_80025830_26430(f32 (*)[4], f32, f32, f32);
void func_800B1E50_B2A50(f32 (*)[4], f32, f32, f32);
void func_8003EBC8_3F7C8(HmfData *hmf);
void func_800260A4_26CA4(s32, s32);
s32 func_8003811C_38D1C(UnkStruct_8002CAE4 *, s16, s16);
s32 func_8001F4AC_200AC(const char *arg0);
void func_800386DC_392DC(UnkStruct_8002CAE4 *, s16);
void func_80038964_39564(UnkStruct_8002CAE4 *, s16);
s32 func_80038F30_39B30(s32 arg0, u8 *data, s16 slot);
s32 func_80039110_39D10(D_800CCF58_main_Struct *, s32);
u8 *func_8001EA88_1F688(s32, void *, void *);
u8 *func_8001EB18_1F718(void *);
s16 func_8001DE08_1EA08(void *, s16);
s32 func_800398AC_3A4AC(HmfData *, s16, u8 *);
s32 func_800395F8_3A1F8(D_800CCF58_main_Struct *anim, s16 idx, u8 *data);
s32 func_80039A88_3A688(D_800CCF58_main_Struct *esp, void *data);
f32 func_8003A2B0_3AEB0(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time);
void func_8003BAD8_3C6D8(s32);
void func_8003C6AC_3D2AC(UnkStruct_80031324 *hmf, f32 frame);
void func_8003BD08_3C908(UnkStruct_80031324 *, s16, f32);

extern u8 D_800CA080_CAC80[];
extern u16 D_800F60A0_F6CA0;
extern u8 D_800F842C_F902C;
extern u8 D_800F8C48_F9848;
extern s16 D_800F8C54_F9854;
extern void *D_800F8C58_F9858;
extern void *D_800F93D8_F9FD8[];
extern u8 D_800F9D2C_FA92C;
extern u8 D_800FA60C_FB20C;
extern s32 D_800FA620_FB220;
extern u8 D_800FC9E9_FD5E9;
extern u8 D_800FD2A4_FDEA4;
extern Gfx *D_800FD810_FE410[];
extern u16 D_800FDBC8_FE7C8;
extern u8 D_800FDBE0_FE7E0;
extern UnkStruct_800D2070 *D_800FDC48_FE848[];
extern u8 D_8010002C_100C2C;
extern f32 D_8010105C_101C5C;
extern u16 D_8010116E_101D6E;
extern f32 D_80101300_101F00;
extern void *D_80102728_103328[];
extern s16 D_801027FA_1033FA;
extern s16 D_80101648_102248;
extern s16 D_80102758_103358[];
extern s32 D_800CA098_CAC98[];
extern Gfx *D_800FDBCC_FE7CC;
extern Gfx D_800CA030_CAC30[];
extern u32 D_800FD84C_FE44C;
extern u16 D_800DEFC0_DFBC0;
extern u16 D_800DEFC2_DFBC2;
extern s16 D_800FA6E4_FB2E4;
extern void *D_80101170_101D70;
extern s16 D_800FA61C_FB21C;
extern s16 D_800FA1AA_FADAA;
extern s32 D_800F64C4_F70C4;
extern u16 D_80101646_102246;
extern Gfx *D_8010271C_10331C;
extern u8 D_80101502_102102;
extern u16 D_800FA19A_FAD9A;
extern u16 D_800FA5B0_FB1B0;
extern u16 D_800F9D38_FA938;
extern u64 D_800FD8A0_FE4A0;
extern u64 D_800FA720_FB320;
extern s32 D_800FC888_FD488;
extern Light *D_800F8424_F9024;
extern u16 D_800FD850_FE450;
extern u16 D_800FD8C0_FE4C0;
extern u16 D_800F9D22_FA922;
extern s32 D_800F8C4C_F984C;
extern u16 D_8010106C_101C6C;
extern f32 D_801016D0_1022D0[][4][4];
extern s16 D_800FD470_FE070;
extern s16 D_8010107C_101C7C;
extern f32 D_80100050_100C50[][4][4];
extern void *D_800FD83C_FE43C;
extern s16 D_800F928C_F9E8C;
extern u8 D_800F9914_FA514;
extern Gfx *D_800FDBD0_FE7D0;
extern s16 D_800FA1A6_FADA6;
extern HmfModelData_Unk64_Unk60_Struct *D_800DEFB0_DFBB0;
extern f32 D_80111830_13D420_HotRopeJump;
extern s16 D_800CA028_CAC28;
extern UnkStruct_800D59F8 *D_801016C4_1022C4;

extern s16 D_800CA090_CAC90[];
extern u8 D_800FD800_FE400;
extern u8 D_800FDC84_FE884;
extern u8 D_800FDEA0_FEAA0;

void func_800368B4_374B4(u32 flags);
extern u16 D_800FDCD0_FE8D0;
extern UnkStruct_800FD4F0 D_800FD4F0_FE0F0[];
extern UnkStruct_800FD4F0 *D_800FA658_FB258;
extern s16 D_80102722_103322;
extern u8 D_800FA5D8_FB1D8;
extern s16 D_800FCE00_FDA00;
extern s16 D_80102718_103318;
extern s16 D_800F8D24_F9924;
extern s16 D_800FFDFA_1009FA;
extern s16 D_800F9050_F9C50;
extern s32 D_800FDC98_FE898;
extern s16 D_800FD8BA_FE4BA;
extern s16 D_800CAD20_CB920;
void func_800274A4_280A4(void);
void func_80026994_27594(void);
void func_8002024C_20E4C(void);
extern Gfx D_800CACC8_CB8C8[];
extern u8 *D_800CAD04_CB904[];
extern HuCamera *D_800FD2A8_FDEA8;
void func_800A3D08_A4908(Mtx *m, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);
void func_800A36B4_A42B4(Mtx *m, LookAt *l, Hilite *h, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt,
                         f32 xUp, f32 yUp, f32 zUp, f32 xl1, f32 yl1, f32 zl1, f32 xl2, f32 yl2, f32 zl2, s32 twidth, s32 theight);
void func_80036EF8_37AF8(HmfTexture *tex, u8 cms, u8 cmt);
extern s16 D_800F64B2_F70B2;
extern u8 D_800F94C0_FA0C0;
void func_800B1F50_B2B50(f32 (*)[4], f32, f32, f32);
extern u32 D_800F92E0_F9EE0;
extern u32 D_800F956C_FA16C;
extern u32 D_801026D0_1032D0;
extern u32 D_800F60A4_F6CA4;
extern u32 D_800FDBD4_FE7D4;

#define TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 \
                               : (n) < 9   ? 3 \
                               : (n) < 17  ? 4 \
                               : (n) < 33  ? 5 \
                               : (n) < 65  ? 6 \
                               : (n) < 129 ? 7 \
                               : (n) < 257 ? 8 \
                                           : 9)
extern s32 D_800DEFB4_DFBB4;
extern u8 D_800CA088_CAC88[];
extern s16 D_800FCE92_FDA92;
extern UnkHmfPoly D_800F9918_FA518[];
void func_80033288_33E88(HmfData *hmf, s32 *flags);

void func_8002F960_30560(HuAllocFunc malloc, HuFreeFunc free, u16 arg2, u16 arg3, u16 arg4, u8 arg5) {
    s16 i;

    D_800FDBCA_FE7CA = arg5;
    D_800FDBE0_FE7E0 = 0;
    func_800270C0_27CC0(malloc, free);
    D_800FDBC8_FE7C8 = arg2;
    D_800F60A0_F6CA0 = arg4;
    D_8010116E_101D6E = arg3;
    for (i = 0; i < arg5; i++) {
        D_80102728_103328[i] = func_80027138_27D38(arg2 * 16);
        D_800F93D8_F9FD8[i] = func_80027138_27D38(arg4 * 64);
        D_800FD810_FE410[i] = func_80027138_27D38(arg3 * 8);
    }
    for (i = 0; i < 8; i++) {
        D_800FDC48_FE848[i] = func_80027138_27D38(D_800CA080_CAC80[i] * 8);
    }
    D_800F8C58_F9858 = func_80027138_27D38(0x8400);
    D_800FA620_FB220 = 0;
    func_800268D0_274D0();
    func_8003CAA0_3D6A0();
    func_8003B9D0_3C5D0();
    D_800F842C_F902C = 1;
    D_800FD2A4_FDEA4 = 2;
    D_80101300_101F00 = 1.0f;
    D_8010105C_101C5C = 1.0f;
    D_800FA60C_FB20C = 0;
    D_800F9D2C_FA92C = 0xFF;
    D_8010002C_100C2C = 0xFF;
    D_800FC9E9_FD5E9 = 0xFF;
    D_801027FA_1033FA = 950;
    D_800F8C54_F9854 = 1000;
    D_800F8C48_F9848 = 1;
}

void func_8002FB6C_3076C(void) {
    func_800274A4_280A4();
    if (D_800FDCD0_FE8D0 != 0) {
        D_80101170_101D70 = D_80102728_103328[D_800FDBE0_FE7E0];
        D_800FD83C_FE43C = D_800F93D8_F9FD8[D_800FDBE0_FE7E0];
        D_800FDBD0_FE7D0 = D_800FDBCC_FE7CC = D_800FD810_FE410[D_800FDBE0_FE7E0];
        D_800FA658_FB258 = &D_800FD4F0_FE0F0[D_800FDBE0_FE7E0];
        if (++D_800FDBE0_FE7E0 >= D_800FDBCA_FE7CA) {
            D_800FDBE0_FE7E0 = 0;
        }
        func_80026994_27594();
        D_800FA61C_FB21C = 0;
        D_800F928C_F9E8C = 0;
        D_800FD8BA_FE4BA = 0;
        D_80102722_103322 = 0;
        D_800FA5D8_FB1D8 = 0;
        D_800FCE00_FDA00 = 0;
        D_80102718_103318 = 0;
        D_800F8D24_F9924 = 0;
        D_800FFDFA_1009FA = 0;
        D_800F9050_F9C50 = 0;
        func_8002024C_20E4C();
        D_800FDC98_FE898++;
    }
}

void func_8002FCAC_308AC(void) {
    s16 i;

    for (i = 0; i < 8; i++) {
        D_80102758_103358[i] = 2;
        D_800FDC48_FE848[i]->unk0 = 1;
        D_800FDC48_FE848[i]->unk9 = 0;
        D_800FDC48_FE848[i]->unk8 = 0;
        D_800FDC48_FE848[i]->unkC = 200000.0f;
    }
    D_80101648_102248 = 0;
}

void func_8002FD38_30938(HmfData *hmf) {
    s16 savedVtxNum;
    s16 maxGfx;
    Gfx *savedGfx;
    void *savedVtx;
    HmfModelData_Unk64_Unk60_Struct *model;
    Gfx *gfxBuf;
    Gfx *subBuf;
    s32 size;
    s32 flags;
    s16 vtxNum;
    s16 i;
    s16 j;
    s32 gfxSize;
    Vtx *vtx;
    u16 *buf;

    maxGfx = 0;
    if (hmf->unk10 == 0 || hmf->unk14 == 0) {
        return;
    }
    savedGfx = D_800FDBCC_FE7CC;
    savedVtx = D_80101170_101D70;
    savedVtxNum = D_800FA61C_FB21C;
    hmf->unk3C = func_80027154_27D54(hmf->unk10 * 4, D_800FA1AA_FADAA);
    subBuf = func_80027138_27D38(200);
    size = hmf->unk1C * 4 + hmf->unk10 * 8;
    D_80101170_101D70 = func_80027138_27D38(size * 16);
    if (hmf->unkB4 != 0 || (D_800F64C4_F70C4 & 0x400000)) {
        if (hmf->unk5C != NULL) {
            func_800271D8_27DD8(hmf->unk5C);
        }
        hmf->unk5C = func_80027138_27D38(hmf->unk14 * 2);
        hmf->unk28 = 0;
    }
    if (D_80101170_101D70 == NULL) {
        D_80101170_101D70 = hmf->unk40 = (void *)(D_800FA61C_FB21C << 4);
    }
    gfxSize = hmf->unk1C * 32;
    gfxBuf = func_80027138_27D38(gfxSize + 4000);
    if (gfxBuf == NULL) {
        gfxBuf = D_800FDBCC_FE7CC;
    }
    if (hmf->unkCC != NULL) {
        for (i = 0; i < hmf->unk10; i++) {
            if ((*hmf->unkCC)[i] != NULL) {
                func_80027340_27F40((*hmf->unkCC)[i]);
            }
        }
        func_800271D8_27DD8(*hmf->unkCC);
        func_800271D8_27DD8(hmf->unkCC);
        hmf->unkCC = NULL;
    }
    func_8003057C_3117C(hmf);
    D_800FA61C_FB21C = 0;
    D_80101646_102246 = 0;
    func_80026C40_27840();
    func_8003076C_3136C(hmf);
    model = hmf->unk60;
    for (i = 0; i < hmf->unk10; i++, model++) {
        D_800FDBCC_FE7CC = gfxBuf;
        D_8010271C_10331C = subBuf;
        D_80101502_102102 = 0;
        vtxNum = D_800FA61C_FB21C;
        D_800FA19A_FAD9A = D_800FA5B0_FB1B0 = D_800F9D38_FA938 = 0;
        D_800FD8A0_FE4A0 = D_800FA720_FB320 = 0xFFFFFFFF;
        D_800FC888_FD488 = 0;
        func_80038C04_39804(&D_800FDBCC_FE7CC, 1, 0);
        if (D_800F64C4_F70C4 & 0x200) {
            gSPLight(D_800FDBCC_FE7CC++, D_800F8424_F9024, *(s16 *)D_800FA620_FB220 + 1);
            D_800FD850_FE450 = D_800F8424_F9024->l.col[0];
            D_800FD8C0_FE4C0 = D_800F8424_F9024->l.col[1];
            D_800F9D22_FA922 = D_800F8424_F9024->l.col[2];
        }
        flags = model->unk50;
        model->unk28 = D_800FA61C_FB21C;
        model->unk2C = D_80101646_102246;
        model->unk50 &= ~0x06000000;
        func_800329E8_335E8(hmf, i);
        flags &= 0x06000000;
        if (flags) {
            model->unk50 |= flags;
        }
        model->unk2A = D_800FA61C_FB21C - model->unk28;
        model->unk2E = D_80101646_102246 - model->unk2C;
        gSPEndDisplayList(D_800FDBCC_FE7CC++);
        model->unk60 = D_800FC888_FD488;
        if (D_8010271C_10331C == subBuf) {
            size = (D_800FDBCC_FE7CC - gfxBuf) * sizeof(Gfx);
            ((Gfx **)hmf->unk3C)[i] = func_80027154_27D54(size, D_800FA1AA_FADAA);
            bcopy(gfxBuf, ((Gfx **)hmf->unk3C)[i], size);
            model->unk5C = 0;
            *(Gfx **)model->unk64 = NULL;
        } else {
            gSPEndDisplayList(D_8010271C_10331C++);
            model->unk5C = D_800F8C4C_F984C;
            ((Gfx **)hmf->unk3C)[i] = func_80027154_27D54((D_800FDBCC_FE7CC - gfxBuf + D_8010271C_10331C - subBuf) * sizeof(Gfx), D_800FA1AA_FADAA);
            bcopy(gfxBuf, ((Gfx **)hmf->unk3C)[i], (D_800FDBCC_FE7CC - gfxBuf) * sizeof(Gfx));
            *(Gfx **)model->unk64 = ((Gfx **)hmf->unk3C)[i] + (D_800FDBCC_FE7CC - gfxBuf);
            bcopy(subBuf, *(Gfx **)model->unk64, (D_8010271C_10331C - subBuf) * sizeof(Gfx));
        }
        if (maxGfx < D_800FDBCC_FE7CC - gfxBuf) {
            maxGfx = D_800FDBCC_FE7CC - gfxBuf;
        }
        if (model->unk50 & 0x06000000) {
            if (hmf->unkCC == NULL) {
                hmf->unkCC = func_80027154_27D54(4, D_800FA1AA_FADAA);
                *hmf->unkCC = func_80027154_27D54(hmf->unk10 * 4, D_800FA1AA_FADAA);
                for (j = 0; j < hmf->unk10; j++) {
                    (*hmf->unkCC)[j] = NULL;
                }
            }
            D_800FDBCC_FE7CC = gfxBuf;
            D_800FA61C_FB21C = vtxNum;
            D_800FD850_FE450 = D_800FD8C0_FE4C0 = D_800F9D22_FA922 = D_800FA19A_FAD9A = D_800FA5B0_FB1B0 = D_800F9D38_FA938 = 0;
            D_800FD8A0_FE4A0 = D_800FA720_FB320 = 0xFFFFFFFF;
            D_800FC888_FD488 = 0;
            func_800329E8_335E8(hmf, i);
            gSPEndDisplayList(D_800FDBCC_FE7CC++);
            (*hmf->unkCC)[i] = func_80027154_27D54((D_800FDBCC_FE7CC - gfxBuf) * sizeof(Gfx), D_800FA1AA_FADAA);
            bcopy(gfxBuf, (*hmf->unkCC)[i], (D_800FDBCC_FE7CC - gfxBuf) * sizeof(Gfx));
        }
    }
    hmf->unk18 = D_800FA61C_FB21C;
    hmf->unk1A = D_80101646_102246;
    vtx = func_80027154_27D54(D_800FA61C_FB21C * sizeof(Vtx), D_800FA1AA_FADAA);
    bcopy(D_80101170_101D70, vtx, D_800FA61C_FB21C * sizeof(Vtx));
    hmf->unk40 = vtx;
    func_80030668_31268(hmf);
    for (i = 0; i < ARRAY_COUNT(hmf->unk44); i++) {
        hmf->unk44[i] = vtx;
    }
    if (hmf->unk5C != NULL) {
        buf = func_80027154_27D54(hmf->unk14 * 2, D_800FA1AA_FADAA);
        bcopy(hmf->unk5C, buf, hmf->unk14 * 2);
        func_800271D8_27DD8(hmf->unk5C);
        hmf->unk5C = buf;
    }
    if (hmf->unkB4 != 0 || (D_800F64C4_F70C4 & 0x400000)) {
        func_8003BB58_3C758(hmf);
    }
    if (hmf->unk1C * 4 + hmf->unk10 * 8 < D_800FA61C_FB21C) {
        osSyncPrintf("Vertex Over!\n");
    }
    func_800271D8_27DD8(D_80101170_101D70);
    func_800271D8_27DD8(gfxBuf);
    func_800271D8_27DD8(subBuf);
    D_800FA61C_FB21C = savedVtxNum;
    D_80101170_101D70 = savedVtx;
    D_800FDBCC_FE7CC = savedGfx;
}

void func_8003057C_3117C(HmfData *hmf) {
    s16 flag;
    s16 i;
    u16 total;

    flag = 0;
    i = 0;
    total = 0;

    for (; i < hmf->unk10; i++) {
        if (hmf->unk60[i].unk50 & 0x20000) {
            flag = 1;
        }
        total += (u16)hmf->unk60[i].unk22;
    }
    if (flag && hmf->unkB0 == NULL) {
        hmf->unkB0 = func_80027154_27D54(total * 0x18, D_800FA1AA_FADAA);
    }
}

void func_80030668_31268(HmfData *hmf) {
    HmfFace *face;
    s16 *idx;
    Vtx *v;
    s16 i;
    s16 j;
    u16 n;
    f32 x;
    f32 y;
    f32 z;

    if (hmf->unkB0 != NULL) {
        face = hmf->unkB0;
        for (i = 0; i < (s16)hmf->unk1A; i++, face++) {
            idx = face->idx;
            n = face->n;
            x = y = z = 0.0f;
            for (j = 0; j < n; j++, idx++) {
                v = &((Vtx *)hmf->unk40)[*idx];
                x += v->v.ob[0];
                y += v->v.ob[1];
                z += v->v.ob[2];
            }
            face->x = x / n;
            face->y = y / n;
            face->z = z / n;
        }
    }
}

void func_8003076C_3136C(HmfData *arg0) {
    s16 textureIndex;
    s16 i, j;

    textureIndex = 4; // TODO: why does this start at 4?

    for (i = 0; i < arg0->unk12; i++) {
        /* Skip entries marked as 0xFF */
        if (arg0->unk84[i].unk9 == 0xFF) {
            continue;
        }

        /* Find first entry with different unkC value */
        for (j = 0; j < i; j++) {
            if (arg0->unk84[i].unkC == arg0->unk84[j].unkC) {
                break;
            }
        }

        /* Copy or assign texture indices */
        if (j != i) {
            arg0->unk84[i].unk3 = arg0->unk84[j].unk3;
            arg0->unk84[i].unk4 = arg0->unk84[j].unk4;
        } else {
            arg0->unk84[i].unk3 = textureIndex++;
            if (arg0->unk84[i].unkC->unk_30 != NULL) {
                arg0->unk84[i].unk4 = textureIndex++;
            }

            if (textureIndex > 16) {
                osSyncPrintf("Texture Anime Over\n");
                return;
            }
        }
    }
}

s32 func_800308D8_314D8(HmfData *arg0) {
    s32 var_s2;
    s16 i;

    var_s2 = 0;
    if (arg0->unk40 != NULL) {
        for (i = 0; i < ARRAY_COUNT(arg0->unk44); i++) {
            if (arg0->unk40 != arg0->unk44[i]) {
                if (arg0->unk0A != 0) {
                    func_80027340_27F40(arg0->unk44[i]);
                } else {
                    func_800271D8_27DD8(arg0->unk44[i]);
                }
                arg0->unk44[i] = arg0->unk40;
                var_s2 = 1;
            }
        }

        if (arg0->unk0A != 0) {
            func_80027340_27F40(arg0->unk40);
        } else {
            func_800271D8_27DD8(arg0->unk40);
        }
    }
    if (arg0->unk3C != NULL) {
        for (i = 0; i < arg0->unk10; i++) {
            if (arg0->unk0A != 0) {
                func_80027340_27F40(arg0->unk3C->unk00[i]);
            } else {
                func_800271D8_27DD8(arg0->unk3C->unk00[i]);
            }
        }

        if (arg0->unk0A != 0) {
            func_80027340_27F40(arg0->unk3C);
        } else {
            func_800271D8_27DD8(arg0->unk3C);
        }
    }
    D_8010106C_101C6C = arg0->unk0E;
    D_800FA1AA_FADAA = arg0->unk0E + 1;
    func_8002FD38_30938(arg0);
    return var_s2;
}

void func_80030A78_31678(HmfData *hmf, f32 (*arg1)[4], f32 (*arg2)[4]) {
    f32 mtx[4][4];

    if (hmf->unk14 == 0) {
        return;
    }
    func_80030CD4_318D4(D_801016D0_1022D0[0], arg1);
    D_800FD470_FE070 = 1;
    func_800A4150_A4D50(D_801016D0_1022D0[1]);
    D_8010107C_101C7C = 0;
    func_80030CD4_318D4(D_80100050_100C50[0], arg2);
    if (hmf->unk01 & 4) {
        if (hmf->unk60->unk50 & 0x70000000) {
            func_80038024_38C24(hmf, 0, (s32)arg1, (s32)mtx);
            func_80025BA4_267A4(arg2, mtx, arg1);
        }
        func_800B3040_B3C40((Mtx *)arg1, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C);
        func_80031FD8_32BD8(hmf, 0, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C++, (Mtx *)arg1);
        return;
    }
    if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
        if (hmf->unk8C != NULL) {
            func_80039B54_3A754(hmf, hmf->unkA0, hmf->unk8C, 1);
            if (hmf->unk90 != NULL) {
                func_8003A4B8_3B0B8(hmf, hmf->unkA4, hmf->unkA8);
            }
            if (hmf->unk94 != NULL) {
                func_80039B54_3A754(hmf, hmf->unkAC, hmf->unk94, 0);
            }
        }
        if (hmf->unk64 == 0) {
            return;
        }
        func_80030D58_31958(hmf, 0);
    } else {
        if (hmf->unk16 == 0) {
            return;
        }
        if (D_800F9914_FA514 != 0 && (u8)hmf->unk0B == 1 && (u8)hmf->unk0C != 0) {
            func_800316F0_322F0(hmf, 0);
        } else {
            if (hmf->unk8C != NULL) {
                func_80039B54_3A754(hmf, hmf->unkA0, hmf->unk8C, 1);
                if (hmf->unk90 != NULL) {
                    func_8003A4B8_3B0B8(hmf, hmf->unkA4, hmf->unkA8);
                }
                if (hmf->unk94 != NULL) {
                    func_80039B54_3A754(hmf, hmf->unkAC, hmf->unk94, 0);
                }
            }
            func_80031170_31D70(hmf, 0);
        }
    }
    if (D_800F60A0_F6CA0 <= D_800F928C_F9E8C) {
        osSyncPrintf("Mtx Over\n");
    }
}

void func_80030CD4_318D4(f32 (*dst)[4], f32 (*src)[4]) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = src[0][3];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = src[1][3];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = src[2][3];
    dst[3][0] = src[3][0];
    dst[3][1] = src[3][1];
    dst[3][2] = src[3][2];
    dst[3][3] = src[3][3];
}

void func_80030D58_31958(HmfData *hmf, s16 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfJoint *joint = &((UnkHmfJoint *)hmf->unk68)[idx];
    s16 model = joint->unk00;
    s8 scaled = 0;
    s8 pushed = 0;

    if (hmf->unk8C == NULL) {
        func_80025BA4_267A4(joint->unk4C, D_801016D0_1022D0[0], mtx);
    } else {
        func_800B37C0_B43C0(mtx);
        if (joint->unk2C != 0.0f || joint->unk30 != 0.0f || joint->unk34 != 0.0f) {
            func_80025770_26370((Mtx *)mtx, joint->unk2C, joint->unk30, joint->unk34);
            pushed = 1;
        }
        if (joint->unk38 != 0.0f || joint->unk3C != 0.0f || joint->unk40 != 0.0f) {
            hmf->unkD4(mtx, joint->unk38, joint->unk3C, joint->unk40);
            pushed = 1;
        }
        if (joint->unk20 != 1.0f || joint->unk24 != 1.0f || joint->unk28 != 1.0f) {
            func_80025830_26430(mtx, joint->unk20, joint->unk24, joint->unk28);
            func_800B37C0_B43C0(tmp);
            func_80025830_26430(tmp, joint->unk20, joint->unk24, joint->unk28);
            D_8010107C_101C7C++;
            func_80025BA4_267A4(tmp, D_80100050_100C50[D_8010107C_101C7C - 1], D_80100050_100C50[D_8010107C_101C7C]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed) {
            D_800FD470_FE070++;
            func_80025BA4_267A4(mtx, D_801016D0_1022D0[D_800FD470_FE070 - 1], D_801016D0_1022D0[D_800FD470_FE070]);
        }
        func_80025BA4_267A4(D_801016D0_1022D0[D_800FD470_FE070], D_801016D0_1022D0[0], mtx);
    }
    if (model >= 0) {
        if (joint->unk48->unk60[model].unk50 & 0x70000000) {
            func_80038024_38C24(joint->unk48, model, (s32)mtx, (s32)tmp);
            func_80025BA4_267A4(D_80100050_100C50[D_8010107C_101C7C], tmp, mtx);
        }
        func_800B3040_B3C40((Mtx *)mtx, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C);
        func_80031FD8_32BD8(joint->unk48, model, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C, (Mtx *)mtx);
        D_800F928C_F9E8C++;
    }
    if (joint->unk04 != 0) {
        func_80030D58_31958(hmf, idx + joint->unk04);
    }
    if (pushed) {
        D_800FD470_FE070--;
    }
    if (scaled) {
        D_8010107C_101C7C--;
    }
    if (model >= 0 && joint->unk48 == hmf && hmf->unk60[model].unk58 != NULL) {
        func_80030D58_31958(hmf->unk60[model].unk58, 0);
    }
    if (joint->unk02 != 0) {
        func_80030D58_31958(hmf, idx + joint->unk02);
    }
}

void func_80031170_31D70(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfNode *node;
    s16 *children;
    s16 scaled;
    s16 pushed;
    s16 i;
    s16 child;
    s16 mtxIdx;
    s16 count;

    node = &((UnkHmfNode *)hmf->unk80)[idx & 0x7FFF];
    scaled = 0;
    pushed = 0;
    if (hmf->unk8C == NULL) {
        func_80025BA4_267A4(node->unk58, D_801016D0_1022D0[0], mtx);
        if (node->unk1C != 1.0f || node->unk20 != 1.0f || node->unk24 != 1.0f) {
            func_800B1E50_B2A50(tmp, node->unk1C, node->unk20, node->unk24);
            D_8010107C_101C7C++;
            func_80025BA4_267A4(tmp, D_80100050_100C50[D_8010107C_101C7C - 1], D_80100050_100C50[D_8010107C_101C7C]);
            scaled = 1;
        }
    } else {
        if (node->unk28 != 0.0f || node->unk2C != 0.0f || node->unk30 != 0.0f) {
            func_800B1F50_B2B50(mtx, node->unk28, node->unk2C, node->unk30);
            pushed = 1;
        }
        if (node->unk34 != 0.0f || node->unk38 != 0.0f || node->unk3C != 0.0f) {
            if (!pushed) {
                hmf->unkD8(mtx, node->unk34, node->unk38, node->unk3C);
            } else {
                hmf->unkD4(mtx, node->unk34, node->unk38, node->unk3C);
            }
            pushed = 1;
        }
        if (node->unk40 != 1.0f || node->unk44 != 1.0f || node->unk48 != 1.0f) {
            if (pushed) {
                func_80025830_26430(mtx, node->unk40, node->unk44, node->unk48);
            } else {
                func_800B1E50_B2A50(mtx, node->unk40, node->unk44, node->unk48);
            }
            func_800B1E50_B2A50(tmp, node->unk40, node->unk44, node->unk48);
            D_8010107C_101C7C++;
            func_80025BA4_267A4(tmp, D_80100050_100C50[D_8010107C_101C7C - 1], D_80100050_100C50[D_8010107C_101C7C]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed) {
            D_800FD470_FE070++;
            func_80025BA4_267A4(mtx, D_801016D0_1022D0[D_800FD470_FE070 - 1], D_801016D0_1022D0[D_800FD470_FE070]);
        }
        if (D_800F64B2_F70B2 != 1 && hmf->unk0B == 1) {
            func_80030CD4_318D4(node->unk58, D_801016D0_1022D0[D_800FD470_FE070]);
        }
        func_80025BA4_267A4(D_801016D0_1022D0[D_800FD470_FE070], D_801016D0_1022D0[0], mtx);
    }
    func_800B3040_B3C40((Mtx *)mtx, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C);
    mtxIdx = D_800F928C_F9E8C++;
    children = node->unk50;
    for (i = 0, count = node->unk00; i < count; i++) {
        child = *children++;
        if (child & 0x8000) {
            if (child != -1) {
                func_80031170_31D70(hmf, child & 0x7FFF);
            }
        } else {
            if (node->unk54->unk60[child].unk50 & 0x70000000) {
                func_80038024_38C24(node->unk54, child, (s32)mtx, (s32)tmp);
                func_80025BA4_267A4(D_80100050_100C50[D_8010107C_101C7C], tmp, mtx);
                func_800B3040_B3C40((Mtx *)mtx, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C);
                mtxIdx = D_800F928C_F9E8C++;
            }
            func_80031FD8_32BD8(node->unk54, child, (Mtx *)D_800FD83C_FE43C + mtxIdx, (Mtx *)mtx);
            if (hmf->unk60[child].unk58 != NULL && hmf == node->unk54) {
                func_80031170_31D70(hmf->unk60[child].unk58, 0);
            }
        }
    }
    if (pushed) {
        D_800FD470_FE070--;
    }
    if (scaled) {
        D_8010107C_101C7C--;
    }
}

void func_800316F0_322F0(HmfData *hmf, s32 idx) {
    f32 mtx[4][4];
    f32 tmp[4][4];
    UnkHmfNode *node;
    s16 *children;
    s8 scaled;
    s16 i;
    s16 child;
    s16 mtxIdx;
    s16 count;

    node = &((UnkHmfNode *)hmf->unk80)[idx & 0x7FFF];
    scaled = 0;
    func_80025BA4_267A4(node->unk58, D_801016D0_1022D0[0], mtx);
    if (node->unk1C != 1.0f || node->unk20 != 1.0f || node->unk24 != 1.0f) {
        func_800B1E50_B2A50(tmp, node->unk1C, node->unk20, node->unk24);
        D_8010107C_101C7C++;
        func_80025BA4_267A4(tmp, D_80100050_100C50[D_8010107C_101C7C - 1], D_80100050_100C50[D_8010107C_101C7C]);
        scaled = 1;
    }
    func_800B3040_B3C40((Mtx *)mtx, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C);
    mtxIdx = D_800F928C_F9E8C++;
    children = node->unk50;
    count = node->unk00;
    for (i = 0; i < count; i++) {
        child = *children++;
        if (child & 0x8000) {
            if (child != -1) {
                func_800316F0_322F0(hmf, child & 0x7FFF);
            }
        } else {
            if (node->unk54->unk60[child].unk50 & 0x70000000) {
                func_80038024_38C24(node->unk54, child, (s32)mtx, (s32)tmp);
                func_80025BA4_267A4(D_80100050_100C50[D_8010107C_101C7C], tmp, mtx);
                func_800B3040_B3C40((Mtx *)mtx, (Mtx *)D_800FD83C_FE43C + D_800F928C_F9E8C);
                mtxIdx = D_800F928C_F9E8C++;
            }
            func_80031FD8_32BD8(node->unk54, child, (Mtx *)D_800FD83C_FE43C + mtxIdx, (Mtx *)mtx);
            if (hmf->unk60[child].unk58 != NULL && hmf == node->unk54) {
                func_800316F0_322F0(hmf->unk60[child].unk58, 0);
            }
        }
    }
    if (scaled) {
        D_8010107C_101C7C--;
    }
}

void func_800319EC_325EC(HmfData *hmf, s16 idx, UnkHmfDrawArg *arg2) {
    HmfModelData_Unk64_Unk60_Struct *model;
    HmfData_Unk88_Entry *color;
    s32 flags = hmf->unk60[idx].unk50;

    if (flags & 0x06000000) {
        if (D_800F64C4_F70C4 == 0) {
            hmf->unk60[idx].unk50 = flags & ~0x06000000;
            gSPSegment(D_800FDBCC_FE7CC++, 1, osVirtualToPhysical(D_80101170_101D70));
            func_800319EC_325EC(hmf, idx, arg2);
            hmf->unk60[idx].unk50 = flags;
        } else {
            model = &hmf->unk60[idx];
            func_80036C44_37844((s32)hmf, model->unk50 & ~0x06000000, idx);
            gSPSegment(D_800FDBCC_FE7CC++, 1, osVirtualToPhysical(hmf->unk44[D_800FDBE0_FE7E0]));
            if (model->unk5C) {
                if ((D_800FC888_FD488 != model->unk5C && model->unk5C != -1) || hmf->unk38 != 0) {
                    gSPDisplayList(D_800FDBCC_FE7CC++, *(Gfx **)model->unk64);
                }
                D_800FC888_FD488 = model->unk60;
            } else {
                D_800FC888_FD488 = 0;
            }
            gSPDisplayList(D_800FDBCC_FE7CC++, ((Gfx **)hmf->unk3C)[idx]);
            func_80036C44_37844((s32)hmf, model->unk50, idx);
            gSPMatrix(D_800FDBCC_FE7CC++, osVirtualToPhysical(arg2->unk44), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(D_800FDBCC_FE7CC++, (*hmf->unkCC)[idx]);
            return;
        }
    }
    model = &hmf->unk60[idx];
    func_80036C44_37844((s32)hmf, model->unk50, idx);
    if (model->unk50 & 0x40000) {
        func_8003EBC8_3F7C8(hmf);
    }
    if (model->unk20 != -1 || (hmf->unk98 != NULL && (hmf->unk88[model->unk1E].unk09 & 4))) {
        color = &hmf->unk88[model->unk1E];
        gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, color->unk05, color->unk06, color->unk07, model->unk20);
    }
    if (D_800F64C4_F70C4 & 0x10000) {
        gDPSetEnvColor(D_800FDBCC_FE7CC++, hmf->unk02[4], hmf->unk02[5], hmf->unk02[6], hmf->unk02[7]);
        gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, hmf->unk02[0], hmf->unk02[1], hmf->unk02[2], hmf->unk02[3]);
    }
    if (D_800F64C4_F70C4 & 1) {
        if (((Gfx **)hmf->unk3C)[idx] == NULL) {
            return;
        }
        if (model->unk5C) {
            if ((D_800FC888_FD488 != model->unk5C && model->unk5C != -1) || hmf->unk38 != 0) {
                gSPDisplayList(D_800FDBCC_FE7CC++, *(Gfx **)model->unk64);
            }
            D_800FC888_FD488 = model->unk60;
        } else {
            D_800FC888_FD488 = 0;
        }
        gSPSegment(D_800FDBCC_FE7CC++, 1, osVirtualToPhysical(hmf->unk44[D_800FDBE0_FE7E0]));
        gSPDisplayList(D_800FDBCC_FE7CC++, ((Gfx **)hmf->unk3C)[idx]);
    } else {
        gSPSegment(D_800FDBCC_FE7CC++, 1, osVirtualToPhysical(D_80101170_101D70));
        func_800329E8_335E8(hmf, idx);
    }
    if (D_800FDBCC_FE7CC >= D_800FDBD0_FE7D0 + D_8010116E_101D6E * 8) {
        osSyncPrintf("GfxMax Over\n");
    }
}

void func_80031F7C_32B7C(s32 arg0, s16 arg1, Mtx *arg2) {
    Mtx sp10;

    func_800B30D0_B3CD0(&sp10, arg2);
    func_80031FD8_32BD8((HmfData *)arg0, arg1, arg2, &sp10);
}

void func_80031FD8_32BD8(HmfData *hmf, s16 arg1, Mtx *arg2, Mtx *arg3) {
    f32(*mf)[4] = (f32(*)[4])arg3;
    HmfSortNode *nodes;
    HmfSortNode *node;
    HmfSortEntry *entry;
    s16 kind;
    s16 count;
    s16 i;
    s32 flags;
    f32 dist;
    f32 x, y, z;

    kind = hmf->unk00;
    count = D_80102758_103358[kind];
    if (count >= D_800CA080_CAC80[kind]) {
        osSyncPrintf("Model Object Entry Over!! UCODE%d\n", kind);
        return;
    }
    nodes = (HmfSortNode *)D_800FDC48_FE848[kind];
    if (hmf->unk60[arg1].unk50 & 0x81210000) {
        x = mf[3][0];
        y = mf[3][1];
        z = mf[3][2];
        dist = x * x + y * y + z * z;
        if (dist != 0.0f) {
            dist = func_800B1830_B2430(dist);
        } else {
            dist = 0.0f;
        }
        flags = hmf->unk60[arg1].unk50;
        if (flags & 0x80010000) {
            dist = 100000.0f - dist;
        } else if (!(flags & 0x01000000)) {
            dist = -dist;
        }
        for (i = nodes[0].next; nodes[i].next != 0; i = nodes[i].next) {
            if (dist < nodes[i].dist) {
                break;
            }
        }
    } else {
        i = nodes[0].next;
        dist = 0.0f;
    }
    hmf->unk60[arg1].unk1D = count;
    i = nodes[i].prev;
    node = &nodes[count];
    node->prev = i;
    node->next = nodes[i].next;
    nodes[i].next = count;
    nodes[node->next].prev = count;
    D_80102758_103358[kind]++;
    node->dist = dist;
    entry = &((HmfSortEntry *)D_800F8C58_F9858)[D_80101648_102248];
    node->idx = D_80101648_102248++;
    entry->unk44 = arg2;
    entry->unk48 = hmf;
    entry->unk00 = arg1;
    entry->unk50 = D_800F64C4_F70C4;
    entry->unk4C = hmf->unk60[arg1].unk50;
    entry->unk54 = hmf->unkD0;
}

Gfx *func_800322BC_32EBC(s16 camera, Gfx *setup, Gfx *init) {
    s16 drawn;
    u8 r;
    u8 g;
    u8 b;
    Gfx *start;
    s32 flush;
    HmfSortNode *node;
    HmfSortEntry *entry;
    HmfData *hmf;
    s16 i;
    s16 j;
    s16 k;
    s16 prev;
    s16 proc;

    proc = func_8007C058_7CC58(0, 0, 0xE6);
    start = D_800FDBCC_FE7CC;
    if (init != NULL) {
        gSPDisplayList(D_800FDBCC_FE7CC++, init);
    }
    flush = D_800FA5D8_FB1D8 != 0;
    func_8002699C_2759C(camera);
    r = D_800F8424_F9024->l.col[0];
    g = D_800F8424_F9024->l.col[1];
    b = D_800F8424_F9024->l.col[2];
    for (i = 0, drawn = 0; i < 8; i++) {
        if (D_80102758_103358[i] == 2) {
            continue;
        }
        if (flush) {
            gDPFullSync(D_800FDBCC_FE7CC++);
            gSPEndDisplayList(D_800FDBCC_FE7CC++);
            func_8001D054_1DC54(start, D_800FA5D8_FB1D8, 0, NULL, 0);
            start = D_800FDBCC_FE7CC;
        }
        func_8002064C_2124C(camera, &D_800FDBCC_FE7CC);
        drawn++;
        flush = 1;
        D_800FA5D8_FB1D8 = i;
        gSPDisplayList(D_800FDBCC_FE7CC++, setup);
        D_800FD8A0_FE4A0 = D_800FA720_FB320 = 0xFFFFFFFF;
        D_800FD84C_FE44C = -1;
        D_800FC888_FD488 = 0;
        gSPNumLights(D_800FDBCC_FE7CC++, *(s16 *)D_800FA620_FB220);
        for (k = 1; k < *(s16 *)D_800FA620_FB220 + 1; k++) {
            gSPLight(D_800FDBCC_FE7CC++, &D_800F8424_F9024[k], k);
        }
        gSPLight(D_800FDBCC_FE7CC++, &D_800F8424_F9024[0], *(s16 *)D_800FA620_FB220 + 1);
        D_800FD800_FE400 = D_800FDEA0_FEAA0 = D_800F94C0_FA0C0 = 0xFF;
        func_80036B98_37798();
        prev = -1;
        node = &((HmfSortNode *)D_800FDC48_FE848[i])[((HmfSortNode *)D_800FDC48_FE848[i])->next];
        for (j = 2; j < D_80102758_103358[i]; j++) {
            entry = &((HmfSortEntry *)D_800F8C58_F9858)[node->idx];
            hmf = entry->unk48;
            D_800FD850_FE450 = r;
            D_800FD8C0_FE4C0 = g;
            D_800F9D22_FA922 = b;
            D_800FA19A_FAD9A = D_800FA5B0_FB1B0 = D_800F9D38_FA938 = 0;
            func_80038C04_39804(&D_800FDBCC_FE7CC, *(s16 *)D_800FA620_FB220 + 1, (D_800FD850_FE450 << 24) + (D_800FD8C0_FE4C0 << 16) + (D_800F9D22_FA922 << 8));
            func_80038C04_39804(&D_800FDBCC_FE7CC, 1, 0);
            if (entry->unk54) {
                gSPLight(D_800FDBCC_FE7CC++, &((HmfData_UnkD0 *)hmf->unkD0)->unk08[D_800FDBE0_FE7E0], 2);
            }
            if (prev != entry->unk4C) {
                prev = entry->unk4C;
                func_800368B4_374B4((u16)prev);
            }
            gSPMatrix(D_800FDBCC_FE7CC++, osVirtualToPhysical(entry->unk44), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            D_800F64C4_F70C4 = entry->unk50;
            func_800319EC_325EC(hmf, entry->unk00, (UnkHmfDrawArg *)entry);
            if (entry->unk54) {
                gSPLight(D_800FDBCC_FE7CC++, &D_800F8424_F9024[2], 2);
            }
            node = &((HmfSortNode *)D_800FDC48_FE848[i])[node->next];
            if (node->next == 0) {
                break;
            }
        }
    }
    if (drawn == 0) {
        gSPDisplayList(D_800FDBCC_FE7CC++, setup);
        gSPNumLights(D_800FDBCC_FE7CC++, *(s16 *)D_800FA620_FB220);
        for (k = 1; k < *(s16 *)D_800FA620_FB220 + 1; k++) {
            gSPLight(D_800FDBCC_FE7CC++, &D_800F8424_F9024[k], k);
        }
        gSPLight(D_800FDBCC_FE7CC++, &D_800F8424_F9024[0], *(s16 *)D_800FA620_FB220 + 1);
    }
    func_8007C094_7CC94(proc);
    return start;
}

void func_800329E8_335E8(HmfData *hmf, s16 idx) {
    s16 i;
    s16 count;
    u16 maxVtx;
    HmfData_Unk88_Entry *prevMat;
    HmfData_Unk84_Entry *prevTex;
    HmfModelData_Unk64_Unk60_Unk54_Struct *node;
    HmfData_Unk88_Entry *mat;
    HmfData_Unk84_Entry *tex;
    s32 flags;
    s16 hasInfo;
    s16 lit;
    s16 prevLit;
    UnkHmfPoly *poly;
    s16 n;
    s16 j;
    s16 *pos;
    s8 *col;
    s16 tw;
    s16 th;
    s16 s;
    s16 t;
    Vtx *v;
    s16 vi;

    D_800DEFB0_DFBB0 = &hmf->unk60[idx];
    count = D_800DEFB0_DFBB0->unk22;
    D_800FCE92_FDA92 = 0;
    D_800DEFB4_DFBB4 = -1;
    D_800FA1A6_FADA6 = D_800FA61C_FB21C;
    node = D_800DEFB0_DFBB0->unk54;
    prevMat = &hmf->unk88[node->unk30];
    flags = D_800DEFB0_DFBB0->unk50 &= ~0x40000;
    hasInfo = (flags & 0x6020000) == 0x20000;
    if ((D_800F64C4_F70C4 & 0x2001) == 0x2001) {
        func_80035C18_36818(hmf, idx);
    }
    prevLit = lit = node->unk00 & 0x80;
    if (lit) {
        gSPClearGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
    } else {
        gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
    }
    if (node->unk32 >= 0) {
        prevTex = &hmf->unk84[node->unk32];
    } else {
        prevTex = (HmfData_Unk84_Entry *)-1;
    }
    maxVtx = D_800CA088_CAC88[(D_800F64C4_F70C4 & 0x1C00U) >> 10];
    for (i = 0; i < count; i++) {
        node = &hmf->unk60[idx].unk54[i];
        if (node->unk00 < 3) {
            continue;
        }
        mat = &hmf->unk88[node->unk30];
        if (node->unk32 >= 0) {
            tex = &hmf->unk84[node->unk32];
        } else {
            tex = (HmfData_Unk84_Entry *)-1;
        }
        lit = node->unk00 & 0x80;
        if (D_800FA61C_FB21C - D_800FA1A6_FADA6 > maxVtx || prevMat != mat || prevTex != tex || D_800FCE92_FDA92 >= 0x30 ||
            lit != prevLit) {
            prevMat = mat;
            prevTex = tex;
            func_80033288_33E88(hmf, &D_800DEFB0_DFBB0->unk50);
            if (lit != prevLit) {
                if (lit) {
                    gSPClearGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
                } else {
                    gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
                }
                prevLit = lit;
            }
            D_800FCE92_FDA92 = 0;
        }
        poly = &D_800F9918_FA518[D_800FCE92_FDA92];
        n = poly->unk0 = (u8)(node->unk00 & 0x7F);
        if (n == 2) {
            continue;
        }
        poly->unkC = mat;
        poly->unk10 = tex;
        if (tex != (HmfData_Unk84_Entry *)-1) {
            tw = tex->unkC->unk_1E << 5;
            th = tex->unkC->unk_1F << 5;
        } else {
            tw = th = 0;
        }
        if (hasInfo) {
            ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)D_80101646_102246].unk0 = n;
        }
        for (j = 0; j < n; j++) {
            pos = (s16 *)hmf->unk50 + node->unk04[j] * 3;
            if (lit) {
                col = (s8 *)&hmf->unk88[node->unk2C[j]].unk05;
            } else {
                col = (s8 *)hmf->unk54 + node->unk04[j] * 3;
            }
            s = node->unk0C[j] * tw;
            t = node->unk1C[j] * th;
            vi = D_800FA61C_FB21C;
            v = &((Vtx *)D_80101170_101D70)[vi - 1];
            if (flags & 0x20000) {
                if (hasInfo) {
                    ((UnkHmfPolyInfo *)hmf->unkB0)[(s16)D_80101646_102246].unk2[j] = vi;
                }
                vi = D_800FA1A6_FADA6;
            } else {
                for (vi = D_800FA61C_FB21C - 1; vi >= D_800FA1A6_FADA6; vi--, v--) {
                    if (v->n.ob[0] == pos[0] && v->n.ob[1] == pos[1] && v->n.ob[2] == pos[2] && v->n.n[0] == col[0] &&
                        v->n.n[1] == col[1] && v->n.n[2] == col[2] && v->n.tc[0] == s && v->n.tc[1] == t) {
                        break;
                    }
                }
            }
            if (vi <= D_800FA1A6_FADA6) {
                v = (Vtx *)D_80101170_101D70 + D_800FA61C_FB21C;
                v->n.ob[0] = pos[0];
                v->n.ob[1] = pos[1];
                v->n.ob[2] = pos[2];
                v->n.n[0] = col[0];
                v->n.n[1] = col[1];
                v->n.n[2] = col[2];
                v->n.tc[0] = s;
                v->n.tc[1] = t;
                v->n.a = 0xFF;
                poly->unk2[j] = D_800FA61C_FB21C - D_800FA1A6_FADA6;
                poly->unkA = lit;
                if (hmf->unk5C != NULL) {
                    hmf->unk5C[node->unk04[j]] = D_800FA61C_FB21C;
                }
                D_800FA61C_FB21C++;
                D_800FFDFA_1009FA++;
            } else {
                D_800F9050_F9C50++;
                poly->unk2[j] = vi - D_800FA1A6_FADA6;
                if (hmf->unk5C != NULL) {
                    hmf->unk5C[node->unk04[j]] = vi;
                }
            }
        }
        if (hasInfo) {
            D_80101646_102246++;
        }
        D_800FCE92_FDA92++;
    }
    if (D_800FA61C_FB21C != D_800FA1A6_FADA6) {
        if (lit != prevLit) {
            if (lit) {
                gSPClearGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
            } else {
                gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
            }
        }
        func_80033288_33E88(hmf, &D_800DEFB0_DFBB0->unk50);
        gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
    }
}

INCLUDE_ASM("asm/nonmatchings/30560", func_80033288_33E88);

void func_80035C18_36818(HmfData *hmf, s16 idx) {
    s16 *p;

    gSPClearGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING);
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk46;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk4C;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk42;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk4C;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk4A;
    *p = hmf->unk60[idx].unk4C;
    p = (s16 *)((Vtx *)D_80101170_101D70 + D_800FA61C_FB21C++);
    *p++ = hmf->unk60[idx].unk48;
    *p++ = hmf->unk60[idx].unk44;
    *p = hmf->unk60[idx].unk4C;
    gSPVertex(D_800FDBCC_FE7CC++, (Vtx *)0x01000000 + D_800FA1A6_FADA6, D_800FA61C_FB21C - D_800FA1A6_FADA6, 0);
    D_800FA1A6_FADA6 = D_800FA61C_FB21C;
    gSPCullDisplayList(D_800FDBCC_FE7CC++, 0, 7);
}

void func_80035FBC_36BBC(HmfData_Unk88_Entry *mat, HmfData_Unk84_Entry *tex, u32 flags) {
    u8 mflags;
    s16 xlu;
    u64 cc;
    u64 om;
    s16 cvg;
    s32 zbits;
    Gfx *g;

    mflags = mat->unk09;
    xlu = 0;
    if ((D_800F64C4_F70C4 & 0x180) != 0x100) {
        xlu = D_800F64C4_F70C4 & 0x180;
    }
    if (flags & 0x80000) {
        return;
    }
    if (D_800F64C4_F70C4 & 0x80000) {
        SET_COMBINE(0xFCFFFFFF, 0xFFFFFFFF);
    } else if (D_800F64C4_F70C4 & 0x10000) {
        SET_COMBINE(0xFC127E24, 0x55FDF2F9);
    } else if (flags & 0x200000) {
        SET_COMBINE(0xFCFFFFFF, 0xFFFE793C);
    } else if (tex == (HmfData_Unk84_Entry *)-1) {
        if (mat->unk09 & 1) {
            SET_COMBINE(0xFC327E64, 0xFFFFF7FB);
        } else {
            if (!(mflags & 4)) {
                gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, mat->unk05, mat->unk06, mat->unk07, 1);
            }
            if (!D_800FA60C_FB20C) {
                SET_COMBINE(0xFC327E64, 0xFFFFFDFE);
            } else {
                SET_COMBINE(0xFC327FFF, 0xFFFFFC38);
            }
        }
    } else if (tex->unkC->unk_1C == 3) {
        if (!D_800FA60C_FB20C) {
            SET_COMBINE(0xFC119623, 0xFF2FFFFF);
        } else {
            SET_COMBINE(0xFC1197FF, 0xFFFFFE38);
        }
        mflags |= 1;
    } else if (tex->unkC->unk_1C == 4) {
        if (!D_800FA60C_FB20C) {
            SET_COMBINE(0xFCFF97FF, 0xFF2DFEFF);
        } else {
            SET_COMBINE(0xFCFF97FF, 0xFFFDFE38);
        }
        mflags |= 1;
    } else if (tex->unkC->unk_1D == 3) {
        if (!D_800FA60C_FB20C) {
            SET_COMBINE(0xFC121624, 0xFF2FFFFF);
        } else {
            SET_COMBINE(0xFC1217FF, 0xFFFFFE38);
        }
        mflags |= 1;
    } else if (mflags & 1) {
        if (!D_800FA60C_FB20C) {
            SET_COMBINE(0xFC121624, 0xFF2FFFFF);
        } else {
            SET_COMBINE(0xFC1217FF, 0xFFFFFE38);
        }
    } else {
        if (!D_800FA60C_FB20C) {
            SET_COMBINE(0xFC127E24, 0xFFFFF3F9);
        } else {
            SET_COMBINE(0xFC127FFF, 0xFFFFF238);
        }
    }
    zbits = D_800F64C4_F70C4 & 0x60;
    if (zbits == 0x20) {
        cvg = IM_RD | AA_EN;
    } else if (zbits == 0x40) {
        cvg = AA_EN;
    } else {
        cvg = 0;
    }
    if (D_800F64C4_F70C4 & 0x80000) {
        om = RM_OPA(FORCE_BL | CVG_X_ALPHA | CVG_DST_SAVE | CLR_ON_CVG | IM_RD | Z_UPD | Z_CMP, 0);
    } else if (flags & 0x8000) {
        gDPSetBlendColor(D_800FDBCC_FE7CC++, 0, 0, 0, 1);
        gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, mat->unk05, mat->unk06, mat->unk07, mat->unk0A);
        }
        om = tex == (HmfData_Unk84_Entry *)-1 ? 0x50007B : 0x50307B;
        D_800FA720_FB320 = 0;
    } else if (flags & 0x200000) {
        om = RM_XLU(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_XLU | IM_RD | Z_CMP | AA_EN, 0);
    } else if ((s32)flags < 0) {
        if (mflags & 1) {
            gDPSetBlendColor(D_800FDBCC_FE7CC++, 0, 0, 0, 1);
            gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_THRESHOLD);
            if (!(mflags & 4)) {
                gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, mat->unk05, mat->unk06, mat->unk07, mat->unk0A);
            }
            if (!D_800FA60C_FB20C) {
                om = RM_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            }
        } else {
            gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_NONE);
            if (!D_800FA60C_FB20C) {
                om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP, cvg);
            } else {
                om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP, cvg);
            }
        }
        D_800DEFB0_DFBB0->unk1E = mat->unk00;
    } else if (mflags & 1) {
        gDPSetBlendColor(D_800FDBCC_FE7CC++, 0, 0, 0, 1);
        gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, mat->unk05, mat->unk06, mat->unk07, mat->unk0A);
        }
        if (cvg != 0) {
            cvg |= CVG_DST_WRAP | CLR_ON_CVG;
        } else {
            cvg |= CVG_DST_FULL;
        }
        if (xlu) {
            if (!D_800FA60C_FB20C) {
                om = RM_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            }
        } else {
            if (!D_800FA60C_FB20C) {
                om = RM_XLU(FORCE_BL | IM_RD, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | IM_RD, cvg);
            }
        }
        D_800DEFB0_DFBB0->unk1E = mat->unk00;
    } else {
        gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_NONE);
        if (tex == (HmfData_Unk84_Entry *)-1) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (xlu) {
                if (!D_800FA60C_FB20C) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!D_800FA60C_FB20C) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else if (D_800F64C4_F70C4 & 0x20000) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (xlu) {
                if (!D_800FA60C_FB20C) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!D_800FA60C_FB20C) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else {
            if (xlu) {
                if (!D_800FA60C_FB20C) {
                    om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                }
            } else {
                if (!D_800FA60C_FB20C) {
                    om = RM_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                } else {
                    om = RM_FOG_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                }
            }
        }
    }
    if (D_800FD8A0_FE4A0 != cc || D_800FA720_FB320 != om) {
        gDPPipeSync(D_800FDBCC_FE7CC++);
        if (D_800FD8A0_FE4A0 != cc) {
            D_800FD8A0_FE4A0 = cc;
            g = D_800FDBCC_FE7CC++;
            g->words.w0 = cc >> 32;
            g->words.w1 = cc;
        }
        if (D_800FA720_FB320 != om) {
            gSPSetOtherMode(D_800FDBCC_FE7CC++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, om);
            D_800FA720_FB320 = om;
        }
    }
}

void func_800368B4_374B4(u32 flags) {
    u8 mode;

    mode = (flags >> 7) & 3;
    if (mode != D_800FD800_FE400) {
        D_800FD800_FE400 = mode;
        gDPSetTextureFilter(D_800FDBCC_FE7CC++, D_800CA090_CAC90[mode]);
    }
    if (D_800FDC84_FE884 != D_800FDEA0_FEAA0) {
        D_800FDEA0_FEAA0 = D_800FDC84_FE884;
        if (D_800FDC84_FE884 == 0) {
            gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_SHADING_SMOOTH);
        } else {
            gSPClearGeometryMode(D_800FDBCC_FE7CC++, G_SHADING_SMOOTH);
        }
    }
    mode = (flags >> 9) & 3;
    if (mode != D_800F94C0_FA0C0) {
        D_800F94C0_FA0C0 = mode;
        switch (mode) {
            case 0:
                gDPSetColorDither(D_800FDBCC_FE7CC++, G_CD_DISABLE);
                break;
            case 1:
                gDPSetColorDither(D_800FDBCC_FE7CC++, G_CD_NOISE);
                break;
            case 2:
                gDPSetColorDither(D_800FDBCC_FE7CC++, G_CD_BAYER);
                break;
            case 3:
                gDPSetColorDither(D_800FDBCC_FE7CC++, G_CD_MAGICSQ);
                break;
        }
    }
    if (D_800FA60C_FB20C != 0) {
        gSPFogPosition(D_800FDBCC_FE7CC++, D_801027FA_1033FA, D_800F8C54_F9854);
        gDPSetFogColor(D_800FDBCC_FE7CC++, D_800FC9E9_FD5E9, D_8010002C_100C2C, D_800F9D2C_FA92C, 0xFF);
    }
}

void func_80036B98_37798(void) {
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RNX, D_800CA098_CAC98[D_800F8C48_F9848 * 2]);
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RNY, D_800CA098_CAC98[D_800F8C48_F9848 * 2]);
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RPX, D_800CA098_CAC98[D_800F8C48_F9848 * 2 + 1]);
    gMoveWd(D_800FDBCC_FE7CC++, G_MW_CLIP, G_MWO_CLIP_RPY, D_800CA098_CAC98[D_800F8C48_F9848 * 2 + 1]);
}

void func_80036C44_37844(s32 arg0, u32 flags, s16 arg2) {
    if (D_800FD84C_FE44C != flags || (flags & 0x0E000000)) {
        D_800FD84C_FE44C = flags;
        gSPDisplayList(D_800FDBCC_FE7CC++, D_800CA030_CAC30);
        if (flags & 0x2000) {
            gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_CULL_BACK);
        }
        if (D_800FA60C_FB20C) {
            gDPSetCycleType(D_800FDBCC_FE7CC++, G_CYC_2CYCLE);
            gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_FOG);
        }
        if (flags & 0x06000000) {
            func_80037C7C_3887C(arg0, arg2);
        } else if (flags & 0x08000000) {
            func_80036D5C_3795C((HmfData *)arg0, arg2);
        }
    }
}

void func_80036D5C_3795C(HmfData *hmf, s16 index) {
    Mtx mtx;

    if (hmf->unk60[index].unk1C != 0xFF) {
        gDPPipeSync(D_800FDBCC_FE7CC++);
        func_800A3D08_A4908(&mtx, &D_800FA658_FB258->lookat, 0.0f, 40.0f, 200.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f);
        gSPLookAt(D_800FDBCC_FE7CC++, &D_800FA658_FB258->lookat);
        gSPTexture(D_800FDBCC_FE7CC++, 0x07C0, 0x07C0, 0, G_TX_RENDERTILE, G_ON);
        if (hmf->unk9C == NULL) {
            func_80036EF8_37AF8((HmfTexture *)hmf->unk84[hmf->unk60[index].unk1C].unkC, 0, 0);
        } else {
            func_80036EF8_37AF8(hmf->unk9C, 0, 0);
        }
        gSPSetGeometryMode(D_800FDBCC_FE7CC++, G_LIGHTING | G_TEXTURE_GEN);
    }
}

void func_80036EF8_37AF8(HmfTexture *tex, u8 cms, u8 cmt) {
    if (tex->fmt != G_IM_FMT_CI) {
        gDPSetTextureLUT(D_800FDBCC_FE7CC++, G_TT_NONE);
        switch (tex->siz) {
            case G_IM_SIZ_16b:
                D_800F92E0_F9EE0 = G_IM_SIZ_16b;
                D_800F956C_FA16C = 0;
                D_801026D0_1032D0 = 2;
                D_800F60A4_F6CA4 = 2;
                D_800FDBD4_FE7D4 = 0;
                break;
            case G_IM_SIZ_8b:
                D_800F92E0_F9EE0 = G_IM_SIZ_16b;
                D_800F956C_FA16C = 1;
                D_801026D0_1032D0 = 1;
                D_800F60A4_F6CA4 = 1;
                D_800FDBD4_FE7D4 = 1;
                break;
            case G_IM_SIZ_4b:
                D_800F92E0_F9EE0 = G_IM_SIZ_16b;
                D_800F956C_FA16C = 3;
                D_801026D0_1032D0 = 0;
                D_800F60A4_F6CA4 = 0;
                D_800FDBD4_FE7D4 = 2;
                break;
            default:
                D_800F92E0_F9EE0 = G_IM_SIZ_32b;
                D_800F956C_FA16C = 0;
                D_801026D0_1032D0 = 4;
                D_800F60A4_F6CA4 = 2;
                D_800FDBD4_FE7D4 = 0;
                break;
        }
        gDPSetTextureImage(D_800FDBCC_FE7CC++, tex->fmt, D_800F92E0_F9EE0, 1, tex->img);
        gDPSetTile(D_800FDBCC_FE7CC++, tex->fmt, D_800F92E0_F9EE0, 0, 0, G_TX_LOADTILE, 0, cmt, TEX_MASK(tex->height), 0, cms,
                   TEX_MASK(tex->width), 0);
        gDPLoadSync(D_800FDBCC_FE7CC++);
        gDPLoadBlock(D_800FDBCC_FE7CC++, G_TX_LOADTILE, 0, 0, ((tex->width * tex->height + D_800F956C_FA16C) >> D_800FDBD4_FE7D4) - 1,
                     ((1 << G_TX_DXT_FRAC) + MAX(1, tex->width * D_801026D0_1032D0 / 8) - 1) / MAX(1, tex->width * D_801026D0_1032D0 / 8));
        gDPPipeSync(D_800FDBCC_FE7CC++);
        gDPSetTile(D_800FDBCC_FE7CC++, tex->fmt, tex->siz, ((tex->width * D_800F60A4_F6CA4) + 7) >> 3, 0, G_TX_RENDERTILE, 0, cmt,
                   TEX_MASK(tex->height), 0, cms, TEX_MASK(tex->width), 0);
        gDPSetTileSize(D_800FDBCC_FE7CC++, G_TX_RENDERTILE, 0, 0, (tex->width - 1) << G_TEXTURE_IMAGE_FRAC,
                       (tex->height - 1) << G_TEXTURE_IMAGE_FRAC);
    } else {
        gDPSetTextureLUT(D_800FDBCC_FE7CC++, G_TT_RGBA16);
        if (tex->pal->numColors <= 16) {
            gDPLoadTLUT_pal16(D_800FDBCC_FE7CC++, 0, tex->pal->img);
            gDPLoadTextureBlock_4b(D_800FDBCC_FE7CC++, tex->img, tex->fmt, tex->width, tex->height, 0, cms, cmt,
                                   TEX_MASK(tex->width), TEX_MASK(tex->height), 0, 0);
        } else {
            gDPLoadTLUT_pal256(D_800FDBCC_FE7CC++, tex->pal->img);
            gDPLoadTextureBlock(D_800FDBCC_FE7CC++, tex->img, tex->fmt, G_IM_SIZ_8b, tex->width, tex->height, 0, cms, cmt,
                                TEX_MASK(tex->width), TEX_MASK(tex->height), 0, 0);
        }
    }
}

void func_80037C7C_3887C(s32 arg0, s16 index) {
    HmfData *hmf = (HmfData *)arg0;
    Mtx mtx;
    HmfData_Unk88_Entry *mat;
    u8 *timg;

    gSPDisplayList(D_800FDBCC_FE7CC++, D_800CACC8_CB8C8);
    func_800A36B4_A42B4(&mtx, &D_800FA658_FB258->lookat, &D_800FA658_FB258->hilite,
                        D_800FD2A8_FDEA8->pos.x, D_800FD2A8_FDEA8->pos.y, D_800FD2A8_FDEA8->pos.z,
                        D_800FD2A8_FDEA8->at.x, D_800FD2A8_FDEA8->at.y, D_800FD2A8_FDEA8->at.z,
                        D_800FD2A8_FDEA8->up.x, D_800FD2A8_FDEA8->up.y, D_800FD2A8_FDEA8->up.z,
                        0.0f, 0.0f, 115.0f, 0.0f, 0.0f, 115.0f, 32, 32);
    gSPLookAt(D_800FDBCC_FE7CC++, &D_800FA658_FB258->lookat);
    mat = &hmf->unk88[hmf->unk60[index].unk54->unk30];
    gDPSetPrimColor(D_800FDBCC_FE7CC++, 0, 0, mat->unk0B[0], mat->unk0B[1], mat->unk0B[2], 0xFF);
    gDPSetEnvColor(D_800FDBCC_FE7CC++, 0x40, 0x40, 0x40, 0x80);
    timg = D_800CAD04_CB904[((u32)hmf->unk60[index].unk50 >> 25) & 3];
    gDPLoadTextureBlock(D_800FDBCC_FE7CC++, timg, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetHilite1Tile(D_800FDBCC_FE7CC++, G_TX_RENDERTILE, &D_800FA658_FB258->hilite, 32, 32);
    if (hmf->unk60[index].unk50 & 0x10000) {
        gDPSetRenderMode(D_800FDBCC_FE7CC++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    } else {
        gDPSetRenderMode(D_800FDBCC_FE7CC++, G_RM_ZB_OVL_SURF, G_RM_ZB_OVL_SURF2);
    }
    D_800FC888_FD488 = 0;
    D_800FD8A0_FE4A0 = D_800FA720_FB320 = 0xFFFFFFFF;
}

s32 func_80038024_38C24(HmfData *arg0, s16 arg1, s32 arg2, s32 arg3) {
    if (!(arg0->unk60[arg1].unk50 & 0x70000000)) {
        return 0;
    }
    func_800260A4_26CA4(arg2, arg3);
    return 1;
}

void func_80038084_38C84(UnkStruct_8002CAE4 *arg0, s16 arg1, f32 (*arg2)[4]) {
    D_800FD470_FE070 = 0;
    func_800A4150_A4D50(D_801016D0_1022D0[0]);
    if (arg0->unk80 == -1 && arg0->unk64 != 0) {
        func_8003811C_38D1C(arg0, 0, arg1);
        func_80030CD4_318D4(arg2, D_801016D0_1022D0[D_800FD470_FE070]);
    }
}

s32 func_8003811C_38D1C(UnkStruct_8002CAE4 *arg0, s16 idx, s16 target) {
    f32 mtx[4][4];
    UnkHmfObjXform *obj = &arg0->unk68[idx];
    s8 pushed = 0;

    func_800A4150_A4D50(mtx);
    if (obj->unk08 != 0.0f || obj->unk0C != 0.0f || obj->unk10 != 0.0f) {
        func_80025770_26370((Mtx *)mtx, obj->unk08, obj->unk0C, obj->unk10);
        pushed = 1;
    }
    if (obj->unk14 != 0.0f || obj->unk18 != 0.0f || obj->unk1C != 0.0f) {
        arg0->unkD4(mtx, obj->unk14, obj->unk18, obj->unk1C);
        pushed = 1;
    }
    if (obj->unk20 != 1.0f || obj->unk24 != 1.0f || obj->unk28 != 1.0f) {
        func_80025830_26430(mtx, obj->unk20, obj->unk24, obj->unk28);
        pushed = 1;
    }
    if (pushed) {
        D_800FD470_FE070++;
        func_80025BA4_267A4(mtx, D_801016D0_1022D0[D_800FD470_FE070 - 1], D_801016D0_1022D0[D_800FD470_FE070]);
    }
    if (target == idx) {
        return 0;
    }
    if (obj->unk04 != 0 && func_8003811C_38D1C(arg0, idx + obj->unk04, target) == 0) {
        return 0;
    }
    if (pushed) {
        D_800FD470_FE070--;
    }
    if (obj->unk02 != 0 && func_8003811C_38D1C(arg0, idx + obj->unk02, target) == 0) {
        return 0;
    }
    return 1;
}

s16 func_80038398_38F98(HmfData *hmf, const char *name) {
    s16 id = func_8001F4AC_200AC(name);
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        if (hmf->unk60[i].unk26 == id && func_800B0FD0_B1BD0(hmf->unk60[i].unk00, name) == 0) {
            break;
        }
    }
    if (i == hmf->unk10) {
        osSyncPrintf("Can't find ObjName %s\n", name);
        return -1;
    }
    return i;
}

void func_8003847C_3907C(HmfData *hmf, const char *name, HmfData *arg2) {
    s16 index = func_80038398_38F98(hmf, name);

    if (index != -1) {
        func_800384C8_390C8(hmf, index, arg2);
    }
}

void func_800384C8_390C8(HmfData *hmf, s16 index, HmfData *other) {
    s16 key = hmf->unk60[index].unk26;
    s16 i;
    s16 j;
    HmfData_Unk68_Entry *entry;

    for (i = 0; i < other->unk10; i++) {
        if (other->unk60[i].unk26 == key && func_800B0FD0_B1BD0(other->unk60[i].unk00, hmf->unk60[index].unk00) == 0) {
            break;
        }
    }
    if (i != other->unk10) {
        for (j = 0; j < hmf->unk64; j++) {
            entry = &hmf->unk68[j];
            if (entry->unk00 == index) {
                entry->unk48 = other;
                entry->unk00 = i;
            }
        }
    }
}

void func_80038654_39254(UnkStruct_8002CAE4 *arg0) {
    if (arg0->unk14 != 0) {
        D_8010107C_101C7C = 0;
        D_800FD470_FE070 = 0;
        func_800B37C0_B43C0(D_801016D0_1022D0[0]);
        if (arg0->unk80 == -1) {
            if (arg0->unk64 != 0) {
                func_800386DC_392DC(arg0, 0);
            }
        } else if (arg0->unk16 != 0) {
            func_80038964_39564(arg0, 0);
        }
    }
}

void func_800386DC_392DC(UnkStruct_8002CAE4 *arg0, s16 idx) {
    f32 mtx[4][4];
    UnkHmfObjXform *obj = &arg0->unk68[idx];
    s8 scaled = 0;
    s8 pushed = 0;

    func_800B37C0_B43C0(mtx);
    if (arg0->unk8C == 0) {
        if (obj->unk08 != 0.0f || obj->unk0C != 0.0f || obj->unk10 != 0.0f) {
            func_80025770_26370((Mtx *)mtx, obj->unk08, obj->unk0C, obj->unk10);
            pushed = 1;
        }
        if (obj->unk14 != 0.0f || obj->unk18 != 0.0f || obj->unk1C != 0.0f) {
            arg0->unkD4(mtx, obj->unk14, obj->unk18, obj->unk1C);
            pushed = 1;
        }
    }
    if (obj->unk20 != 1.0f || obj->unk24 != 1.0f || obj->unk28 != 1.0f) {
        func_80025830_26430(mtx, obj->unk20, obj->unk24, obj->unk28);
        scaled = 1;
        pushed = 1;
    }
    if (pushed) {
        D_800FD470_FE070++;
        func_80025BA4_267A4(mtx, D_801016D0_1022D0[D_800FD470_FE070 - 1], D_801016D0_1022D0[D_800FD470_FE070]);
    }
    func_80030CD4_318D4(obj->unk4C, D_801016D0_1022D0[D_800FD470_FE070]);
    if (obj->unk04 != 0) {
        func_800386DC_392DC(arg0, idx + obj->unk04);
    }
    if (pushed) {
        D_800FD470_FE070--;
    }
    if (scaled) {
        D_8010107C_101C7C--;
    }
    if (obj->unk02 != 0) {
        func_800386DC_392DC(arg0, idx + obj->unk02);
    }
}

void func_80038964_39564(UnkStruct_8002CAE4 *arg0, s16 idx) {
    f32 mtx[4][4];
    UnkHmfObjXform2 *obj = &((UnkHmfObjXform2 *)arg0->unk80)[idx];
    s8 scaled = 0;
    s8 pushed = 0;
    s16 i;
    s16 child;

    func_800B37C0_B43C0(mtx);
    if (obj->unk04 != 0.0f || obj->unk08 != 0.0f || obj->unk0C != 0.0f) {
        func_80025770_26370((Mtx *)mtx, obj->unk04, obj->unk08, obj->unk0C);
        pushed = 1;
    }
    if (obj->unk10 != 0.0f || obj->unk14 != 0.0f || obj->unk18 != 0.0f) {
        arg0->unkD4(mtx, obj->unk10, obj->unk14, obj->unk18);
        pushed = 1;
    }
    if (obj->unk1C != 1.0f || obj->unk20 != 1.0f || obj->unk24 != 1.0f) {
        func_80025830_26430(mtx, obj->unk1C, obj->unk20, obj->unk24);
        scaled = 1;
        pushed = 1;
    }
    if (pushed) {
        D_800FD470_FE070++;
        func_80025BA4_267A4(mtx, D_801016D0_1022D0[D_800FD470_FE070 - 1], D_801016D0_1022D0[D_800FD470_FE070]);
    }
    func_80030CD4_318D4(obj->unk58, D_801016D0_1022D0[D_800FD470_FE070]);
    for (i = 0; i < obj->unk00; i++) {
        child = obj->unk50[i];
        if (child & 0x8000) {
            if (child != -1) {
                func_80038964_39564(arg0, child & 0x7FFF);
            }
        }
    }
    if (pushed) {
        D_800FD470_FE070--;
    }
    if (scaled) {
        D_8010107C_101C7C--;
    }
}

void func_80038C04_39804(Gfx **gfx, s16 n, u32 col) {
    switch (n) {
        case 0:
        case 1:
            gSPLightColor((*gfx)++, LIGHT_1, col);
            break;
        case 2:
            gSPLightColor((*gfx)++, LIGHT_2, col);
            break;
        case 3:
            gSPLightColor((*gfx)++, LIGHT_3, col);
            break;
        case 4:
            gSPLightColor((*gfx)++, LIGHT_4, col);
            break;
        case 5:
            gSPLightColor((*gfx)++, LIGHT_5, col);
            break;
        case 6:
            gSPLightColor((*gfx)++, LIGHT_6, col);
            break;
        case 7:
            gSPLightColor((*gfx)++, LIGHT_7, col);
            break;
        default:
            gSPLightColor((*gfx)++, LIGHT_8, col);
            break;
    }
}

void func_80038DD0_399D0(void) {
    s16 i;

    D_800F92B4_F9EB4 = func_80027138_27D38(128 * sizeof(D_800CCF58_main_Struct));
    for (i = 0; i < 128; i++) {
        D_800F92B4_F9EB4[i].unk02 = -1;
    }
}

s32 func_80038E38_39A38(void *data, HmfData *hmf) {
    s16 i;
    s32 slot;

    for (i = 0; i < 128; i++) {
        if (D_800F92B4_F9EB4[i].unk02 == -1) {
            break;
        }
    }
    if (i == 128) {
        return -1;
    }
    slot = i;
    if ((s16)func_80038F30_39B30((s32)hmf, data, slot) != 0) {
        if (hmf == NULL) {
            return slot;
        }
        hmf->unkA0 = 0.0f;
        return i;
    }
    return -1;
}

s32 func_80038F0C_39B0C(void *arg0) {
    return (s16)func_80038E38_39A38(arg0, NULL);
}

s32 func_80038F30_39B30(s32 arg0, u8 *data, s16 slot) {
    s32 size;
    void *buf;

    D_800FA6E4_FB2E4 = slot + 0x2874;
    D_800F92B4_F9EB4[slot].unk00 = 0;
    if (arg0 != 0) {
        return func_80039110_39D10(&D_800F92B4_F9EB4[slot], arg0) != 0;
    }
    size = ((s32 *)data)[1] + 8;
    buf = func_80027154_27D54(size, D_800FA6E4_FB2E4);
    bcopy(data, buf, size);
    func_80039A88_3A688(&D_800F92B4_F9EB4[slot], buf);
    return 1;
}

void func_80039018_39C18(s16 arg0) {
    if (arg0 != 0xFF) {
        func_80027274_27E74((s16)(arg0 + 0x2874));
        D_800F92B4_F9EB4[arg0].unk02 = -1;
    }
}

void func_80039074_39C74(void) {
    s16 i;

    for (i = 0; i < 128; i++) {
        if (D_800F92B4_F9EB4[i].unk02 != -1) {
            func_80027274_27E74(i + 10356);
            D_800F92B4_F9EB4[i].unk02 = -1;
        }
    }
}

s32 func_80039110_39D10(D_800CCF58_main_Struct *esp, s32 arg1) {
    UnkMtnHmf *hmf = (UnkMtnHmf *)arg1;
    u8 *chunk;
    u8 *p;
    s16 total;
    UnkMtnTrack *tracks;
    s16 i;
    s16 id;
    s16 nchunks;
    s16 maxLen;
    void *buf2;
    void *buf1;
    s16 j;
    s16 k;
    s16 nAnim;
    s16 n;
    s16 type;

    chunk = hmf->unk34;
    total = 0;
    nchunks = 0;
    while ((chunk = func_8001EA88_1F688(0x4D544E31, chunk, hmf->unk30)) != NULL) {
        type = chunk[2];
        if (type == 'N' || type == 0xD || type == 8) {
            total += chunk[10];
        }
        nchunks++;
        chunk = func_8001EB18_1F718(chunk + 4);
    }
    if (total == 0) {
        return 0;
    }
    esp->unk08 = func_80027154_27D54(total * 4, D_800FA6E4_FB2E4);
    esp->unk0C = func_80027154_27D54(total, D_800FA6E4_FB2E4);
    buf1 = esp->unk10 = func_80027154_27D54(0x2000, D_800FA6E4_FB2E4);
    buf2 = esp->unk14 = func_80027154_27D54(0x4000, D_800FA6E4_FB2E4);
    D_800DEFC2_DFBC2 = 0;
    D_800DEFC0_DFBC0 = 0;
    maxLen = 0;
    chunk = hmf->unk34;
    for (i = 0, k = 0, nAnim = 0; i < nchunks; i++) {
        chunk = func_8001EA88_1F688(0x4D544E31, chunk, hmf->unk30);
        p = chunk;
        id = func_8001DE08_1EA08(hmf, (chunk[8] << 8) + chunk[9]);
        n = chunk[10];
        if (n != 0) {
            if ((chunk[11] << 8) + chunk[12] > maxLen) {
                maxLen = (chunk[11] << 8) + chunk[12];
            }
            p += 13;
            tracks = func_80027154_27D54(n * 16, D_800FA6E4_FB2E4);
            for (j = 0; j < n; j++) {
                type = p[2];
                ((u8 *)esp->unk0C)[k] = type;
                esp->unk08[k] = &tracks[j];
                switch (type) {
                    case 'N':
                        if (func_800395F8_3A1F8(esp, k, p + 2)) {
                            k++;
                        }
                        break;
                    case 0xD:
                        if (func_800395F8_3A1F8(esp, k, p + 2)) {
                            ((UnkMtnTrack *)esp->unk08[k])->unk8 = id;
                            if (id == -1) {
                                ((u8 *)esp->unk0C)[k] = 'N';
                            }
                            k++;
                        }
                        break;
                    case 8:
                        if (nAnim == 0) {
                            hmf->unk98 = func_80027154_27D54(0x10C, hmf->unkE + 1);
                        }
                        if (func_800398AC_3A4AC((HmfData *)hmf, nAnim, p + 4)) {
                            nAnim++;
                        }
                        break;
                }
                p += (p[0] << 8) + p[1] + 2;
            }
            chunk = func_8001EB18_1F718(chunk + 4);
        }
    }
    if (nAnim != 0) {
        ((UnkMtnAnimBlock *)hmf->unk98)->unk0 = nAnim;
        ((UnkMtnAnimBlock *)hmf->unk98)->unk8 = 0;
        for (j = 0, i = 0; j < nAnim; j++) {
            if (((UnkMtnAnimEntry *)((u8 *)hmf->unk98 + 0xC))[j].unk6 > i) {
                i = ((UnkMtnAnimEntry *)((u8 *)hmf->unk98 + 0xC))[j].unk6;
            }
        }
        ((UnkMtnAnimBlock *)hmf->unk98)->unk4 = i;
        ((UnkMtnAnimBlock *)hmf->unk98)->unk2 = 0;
    }
    esp->unk10 = func_80027154_27D54(D_800DEFC0_DFBC0 * 2, D_800FA6E4_FB2E4);
    bcopy(buf1, esp->unk10, D_800DEFC0_DFBC0 * 2);
    func_800271D8_27DD8(buf1);
    esp->unk14 = func_80027154_27D54(D_800DEFC2_DFBC2 * 4, D_800FA6E4_FB2E4);
    bcopy(buf2, esp->unk14, D_800DEFC2_DFBC2 * 4);
    func_800271D8_27DD8(buf2);
    esp->unk02 = maxLen;
    esp->unk00 = k;
    return 1;
}

s32 func_800395F8_3A1F8(D_800CCF58_main_Struct *anim, s16 idx, u8 *data) {
    UnkMtnTrack *track;
    u16 temp; // holds the chunk type first, then the key time index
    s16 i;
    f32 scale;
    f32 *val;
    union {
        s32 i;
        f32 f;
    } u;

    track = anim->unk08[idx];
    temp = *data++;
    track->unk0 = data[0];
    scale = 1.0f;
    track->unk4 = (data[1] << 8) + data[2];
    track->unk6 = (data[3] << 8) + data[4];
    track->unk1 = data[5];
    if ((s16)temp == 'N') {
        track->unk8 = data[6];
        data++;
    }
    track->unk2 = data[6];
    data += 7;
    if (track->unk2 == 0x49) {
        track->unk3 = data[0];
        track->unkE = data[1];
        data += 2;
        track->unkA = D_800DEFC0_DFBC0;
        track->unkC = D_800DEFC2_DFBC2;
        for (i = 0; i < track->unkE; i++) {
            temp = D_800DEFC0_DFBC0++;
            ((u16 *)anim->unk10)[temp] = (data[0] << 8) + data[1];
            u.i = (data[2] << 24) + (data[3] << 16) + (data[4] << 8) + data[5];
            ((f32 *)anim->unk14)[D_800DEFC2_DFBC2++] = scale * u.f;
            data += 6;
        }
    } else if (track->unk2 == 0x23) {
        data++;
        track->unkE = data[0];
        data++;
        track->unkA = D_800DEFC0_DFBC0;
        track->unkC = D_800DEFC2_DFBC2;
        val = &((f32 *)anim->unk14)[D_800DEFC2_DFBC2];
        for (i = 0; i < track->unkE; i++) {
            temp = D_800DEFC0_DFBC0++;
            ((u16 *)anim->unk10)[temp] = (data[0] << 8) + data[1];
            ((u8 *)val)[0] = data[2];
            ((u8 *)val)[1] = data[3];
            ((u8 *)val)[2] = data[4];
            ((u8 *)val)[3] = data[5];
            ((u8 *)val)[4] = data[6];
            ((u8 *)val)[5] = data[7];
            ((u8 *)val)[6] = data[8];
            ((u8 *)val)[7] = data[9];
            ((u8 *)val)[8] = data[10];
            ((u8 *)val)[9] = data[11];
            ((u8 *)val)[10] = data[12];
            ((u8 *)val)[11] = data[13];
            val[0] = scale * val[0];
            val += 3;
            D_800DEFC2_DFBC2 += 3;
            data += 14;
        }
    }
    return 1;
}

s32 func_800398AC_3A4AC(HmfData *hmf, s16 idx, u8 *data) {
    UnkHmfAnimEntry *ent = &((UnkHmfAnimBlock *)hmf->unk98)->entries[idx];
    s16 count;
    s16 i;
    u16 total;

    ent->unk4 = (data[0] << 8) + data[1];
    ent->unk0 = (data[2] << 8) + data[3];
    hmf->unk88[ent->unk0].unk09 |= 5;
    count = ent->unk2 = (data[6] << 8) + data[7];
    ent->unk8 = func_80027154_27D54(count * 2, hmf->unk0E + 1);
    ent->unkC = func_80027154_27D54(count * 4, hmf->unk0E + 1);
    data += 8;
    for (i = 0, total = 0; i < count; i++) {
        ent->unkC[i][0] = data[0];
        ent->unkC[i][1] = data[1];
        ent->unkC[i][2] = data[2];
        ent->unkC[i][3] = data[3];
        ent->unk8[i] = (data[4] << 8) + data[5];
        total += ent->unk8[i];
        data += 6;
    }
    ent->unk8[i - 1]++;
    ent->unk6 = total + 1;
    return 1;
}

s32 func_80039A88_3A688(D_800CCF58_main_Struct *esp, void *data) {
    u8 *buf = data;
    s16 count;
    void **tbl;
    s32 *offs;
    s16 i;

    count = esp->unk00 = buf[9];
    esp->unk02 = *(u16 *)(buf + 0xA);
    esp->unk0C = buf + *(s32 *)(buf + 0xC);
    esp->unk10 = buf + *(s32 *)(buf + 0x10);
    esp->unk14 = buf + *(s32 *)(buf + 0x14);
    esp->unk08 = func_80027154_27D54(count * 4, D_800FA6E4_FB2E4);
    offs = (s32 *)(buf + 0x18);
    tbl = esp->unk08;
    for (i = 0; i < count; i++) {
        *tbl = buf + *offs;
        tbl++;
        offs++;
    }
    return 1;
}

void func_80039B54_3A754(HmfData *hmf, f32 time, HmfModelData_Unk64_Unk8C_Struct *anim, s32 reset) {
    UnkAnimKeys *keys = (UnkAnimKeys *)anim;
    UnkAnimTrack *track;
    UnkAnimObj *obj;
    UnkAnimObj *target;
    UnkAnimNode *node;
    f32 *dst;
    s16 i;
    s16 idx;
    s16 count;
    s32 v;

    if (reset) {
        if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
            obj = (UnkAnimObj *)hmf->unk68;
            idx = hmf->unk64;
            for (i = 0; i < idx; i++, obj++) {
                if (obj->posDirty) {
                    obj->pos = obj->pos0;
                }
                if (obj->rotDirty) {
                    obj->rot = obj->rot0;
                }
                obj->posDirty = 0;
                obj->rotDirty = 0;
            }
        } else {
            node = (UnkAnimNode *)hmf->unk80;
            count = hmf->unk16;
            for (i = 0; i < count; i++, node++) {
                if (node->posDirty) {
                    node->pos = node->pos0;
                }
                if (node->rotDirty) {
                    node->rot = node->rot0;
                }
                if (node->scaleDirty) {
                    node->scale = node->scale0;
                }
                node->posDirty = node->rotDirty = node->scaleDirty = 0;
            }
        }
    }
    if (keys != (UnkAnimKeys *)-1) {
        count = keys->count;
        for (i = 0; i < count; i++) {
            track = keys->tracks[i];
            if (!(track->flags & 0x8000)) {
                v = track->target & 0x7FFF;
                idx = (v != 0x7FFF) ? v : 0;
                if (!(time < keys->times[track->timeIdx])) {
                    switch (keys->kinds[i]) {
                        case 'N':
                            switch (track->type) {
                                case 0x4C:
                                    target = &((UnkAnimObj *)hmf->unk68)[idx];
                                    dst = &target->rot.x;
                                    if (track->axis != 'E') {
                                        if (track->axis == 'F') {
                                            dst = &target->rot.y;
                                        } else {
                                            dst += 2;
                                        }
                                    }
                                    if (track->interp == 'I') {
                                        *dst = func_8003A154_3AD54(keys, track, time);
                                    } else {
                                        *dst = func_8003A2B0_3AEB0(keys, track, time);
                                    }
                                    ((UnkAnimObj *)hmf->unk68)[idx].rotDirty = 0x80;
                                    break;
                                case 0x4F:
                                    target = &((UnkAnimObj *)hmf->unk68)[idx];
                                    dst = &target->pos.x;
                                    if (track->axis != 'E') {
                                        if (track->axis == 'F') {
                                            dst = &target->pos.y;
                                        } else {
                                            dst += 2;
                                        }
                                    }
                                    if (track->interp == 'I') {
                                        *dst = func_8003A154_3AD54(keys, track, time);
                                    } else {
                                        *dst = func_8003A2B0_3AEB0(keys, track, time);
                                    }
                                    ((UnkAnimObj *)hmf->unk68)[idx].posDirty = 0x80;
                                    break;
                                case 0x17:
                                    dst = &((UnkAnimObj *)hmf->unk68)[idx].pos.x;
                                    if (track->axis != 'E') {
                                        if (track->axis == 'F') {
                                            dst += 1;
                                        } else {
                                            dst += 2;
                                        }
                                    }
                                    if (track->interp == 'I') {
                                        *dst = func_8003A154_3AD54(keys, track, time);
                                    } else {
                                        *dst = func_8003A2B0_3AEB0(keys, track, time);
                                    }
                                    ((UnkAnimObj *)hmf->unk68)[idx].posDirty = 0x80;
                                    break;
                            }
                            break;
                        case 0xD:
                            node = &((UnkAnimNode *)hmf->unk80)[idx];
                            switch (track->type) {
                                case 0x17:
                                    dst = &node->pos.x;
                                    if (track->axis == 'F') {
                                        dst = &node->pos.y;
                                    } else if (track->axis == 'G') {
                                        dst += 2;
                                    }
                                    if (track->interp == 'I') {
                                        *dst = func_8003A154_3AD54(keys, track, time);
                                    } else {
                                        *dst = func_8003A2B0_3AEB0(keys, track, time);
                                    }
                                    node->posDirty = 0x80;
                                    break;
                                case 0x4C:
                                    dst = &node->rot.x;
                                    if (track->axis == 'F') {
                                        dst = &node->rot.y;
                                    } else if (track->axis == 'G') {
                                        dst += 2;
                                    }
                                    if (track->interp == 'I') {
                                        *dst = func_8003A154_3AD54(keys, track, time);
                                    } else {
                                        *dst = func_8003A2B0_3AEB0(keys, track, time);
                                    }
                                    node->rotDirty = 0x80;
                                    break;
                                case 0x1B:
                                    dst = &node->scale.x;
                                    if (track->axis == 'F') {
                                        dst = &node->scale.y;
                                    } else if (track->axis == 'G') {
                                        dst += 2;
                                    }
                                    if (track->interp == 'I') {
                                        *dst = func_8003A154_3AD54(keys, track, time);
                                    } else {
                                        *dst = func_8003A2B0_3AEB0(keys, track, time);
                                    }
                                    node->scaleDirty = 0x80;
                                    break;
                            }
                            break;
                    }
                }
            }
        }
    }
}

f32 func_8003A154_3AD54(UnkAnimKeys *keys, UnkAnimTrack *track, f32 time) {
    f32 *values = &keys->values[track->valueIdx];
    s16 *times;
    s16 i;
    s16 j;
    s16 dt;

    if (time == 0.0f || track->count == 1) {
        return values[0];
    }
    times = &keys->times[track->timeIdx];
    for (i = 0; i < track->count; i++) {
        if (time < times[i]) {
            break;
        }
    }
    if (i == track->count) {
        return values[track->count - 1];
    }
    j = i - 1;
    dt = times[i] - times[j];
    return (values[i] - values[j]) / dt * (time - times[j]) + values[j];
}

f32 func_8003A2B0_3AEB0(UnkAnimKeys *data, UnkAnimTrack *track, f32 frame) {
    UnkMotKey *keys;
    UnkMotKey *p0;
    UnkMotKey *p1;
    s16 *frames;
    s16 *fp;
    s16 f0;
    s16 f1;
    s16 n;
    s16 i;
    f32 t;
    f32 inv;
    f32 inv2;
    f32 t2;
    f32 a;
    f32 b;
    f32 h;
    f32 g;

    keys = (UnkMotKey *)&data->values[track->valueIdx];
    if (frame == 0.0f || track->count == 1) {
        return keys->v;
    }
    frames = &data->times[track->timeIdx];
    n = track->count;
    for (fp = frames, i = 0; i < n; i++) {
        if (frame < *fp++) {
            break;
        }
    }
    if (i == n) {
        return keys[track->count - 1].v;
    }
    p1 = &keys[i];
    f1 = frames[i];
    i--;
    p0 = &keys[i];
    f0 = frames[i];
    t = frame - f0;
    inv = 1.0 / (f1 - f0);
    inv2 = inv * inv;
    t2 = t * t;
    a = t2 * inv;
    b = t2 * t * inv2;
    h = 2.0 * b * inv;
    g = t2 * 3.0 * inv2;
    return (h - g + 1.0f) * p0->v + (-h + g) * p1->v + (b - a - a + t) * p0->t0 + (b - a) * p0->t1;
}

void func_8003A4B8_3B0B8(HmfData *hmf, f32 time, f32 t) {
    UnkAnimKeys *keys = (UnkAnimKeys *)hmf->unk90;
    UnkAnimTrack *track;
    UnkAnimObj *obj;
    UnkAnimNode *node;
    f32 *dst;
    f32 inv;
    f32 val;
    s16 i;
    s16 idx;
    s32 c;
    u8 flags;
    s32 v;

    inv = 1.0f - t;
    for (i = 0; i < keys->count; i++) {
        track = keys->tracks[i];
        if (!(track->flags & 0x8000)) {
            v = track->target & 0x7FFF;
            if (v == 0x7FFF) {
                v = 0;
            }
            idx = v;
            if (!(time < keys->times[track->timeIdx])) {
                c = (track->axis != 'E') ? ((track->axis == 'F') ? 1 : 2) : 0;
                switch (keys->kinds[i]) {
                    case 'N':
                        switch (track->type) {
                            case 0x4C:
                                dst = &((UnkAnimObj *)hmf->unk68)[idx].rot.x + c;
                                if (track->interp == 'I') {
                                    val = func_8003A154_3AD54(keys, track, time);
                                } else {
                                    val = func_8003A2B0_3AEB0(keys, track, time);
                                }
                                if (val < -180.0f) {
                                    val += 360.0f;
                                }
                                if (*dst < -180.0f) {
                                    *dst += 360.0f;
                                }
                                if (val > 180.0f) {
                                    val -= 360.0f;
                                }
                                if (*dst > 180.0f) {
                                    *dst -= 360.0f;
                                }
                                *dst = inv * *dst + val * t;
                                ((UnkAnimObj *)hmf->unk68)[idx].rotDirty |= (1 << c) | 0x40;
                                break;
                            case 0x4F:
                                dst = &((UnkAnimObj *)hmf->unk68)[idx].pos.x + c;
                                if (track->interp == 'I') {
                                    val = func_8003A154_3AD54(keys, track, time);
                                } else {
                                    val = func_8003A2B0_3AEB0(keys, track, time);
                                }
                                *dst = inv * *dst + val * t;
                                ((UnkAnimObj *)hmf->unk68)[idx].posDirty |= (1 << c) | 0x40;
                                break;
                        }
                        break;
                    case 0xD:
                        switch (track->type) {
                            case 0x17:
                                dst = &((UnkAnimNode *)hmf->unk80)[idx].pos.x + c;
                                if (track->interp == 'I') {
                                    val = func_8003A154_3AD54(keys, track, time);
                                } else {
                                    val = func_8003A2B0_3AEB0(keys, track, time);
                                }
                                *dst = inv * *dst + val * t;
                                ((UnkAnimNode *)hmf->unk80)[idx].posDirty |= (1 << c) | 0x40;
                                break;
                            case 0x4C:
                                dst = &((UnkAnimNode *)hmf->unk80)[idx].rot.x + c;
                                if (track->interp == 'I') {
                                    val = func_8003A154_3AD54(keys, track, time);
                                } else {
                                    val = func_8003A2B0_3AEB0(keys, track, time);
                                }
                                if (val < 0.0f) {
                                    val += 360.0f;
                                }
                                if (*dst < 0.0f) {
                                    *dst += 360.0f;
                                }
                                if (val < 180.0f) {
                                    if (val + 180.0f < *dst) {
                                        *dst -= 360.0f;
                                    }
                                } else if (*dst < val - 180.0f) {
                                    val -= 360.0f;
                                }
                                *dst = inv * *dst + val * t;
                                ((UnkAnimNode *)hmf->unk80)[idx].rotDirty |= (1 << c) | 0x40;
                                break;
                            case 0x1B:
                                dst = &((UnkAnimNode *)hmf->unk80)[idx].scale.x + c;
                                if (track->interp == 'I') {
                                    val = func_8003A154_3AD54(keys, track, time);
                                } else {
                                    val = func_8003A2B0_3AEB0(keys, track, time);
                                }
                                *dst = inv * *dst + val * t;
                                ((UnkAnimNode *)hmf->unk80)[idx].scaleDirty |= (1 << c) | 0x40;
                                break;
                        }
                        break;
                }
            }
        }
    }
    if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
        obj = (UnkAnimObj *)hmf->unk68;
        idx = hmf->unk64;
        for (i = 0; i < idx; i++, obj++) {
            if (obj->posDirty) {
                flags = obj->posDirty;
                dst = &obj->pos.x;
                if (!(flags & 0x40)) {
                    obj->pos.x = inv * obj->pos.x + t * obj->pos0.x;
                    obj->pos.y = inv * obj->pos.y + t * obj->pos0.y;
                    obj->pos.z = inv * obj->pos.z + t * obj->pos0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * obj->pos0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * obj->pos0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * obj->pos0.z;
                    }
                }
            }
            if (obj->rotDirty) {
                flags = obj->rotDirty;
                dst = &obj->rot.x;
                if (!(flags & 0x40)) {
                    obj->rot.x = inv * obj->rot.x + t * obj->rot0.x;
                    obj->rot.y = inv * obj->rot.y + t * obj->rot0.y;
                    obj->rot.z = inv * obj->rot.z + t * obj->rot0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * obj->rot0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * obj->rot0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * obj->rot0.z;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < hmf->unk16; i++) {
            node = &((UnkAnimNode *)hmf->unk80)[i];
            if (node->posDirty) {
                flags = node->posDirty;
                dst = &node->pos.x;
                if (!(flags & 0x40)) {
                    node->pos.x = inv * node->pos.x + t * node->pos0.x;
                    node->pos.y = inv * node->pos.y + t * node->pos0.y;
                    node->pos.z = inv * node->pos.z + t * node->pos0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->pos0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->pos0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->pos0.z;
                    }
                }
            }
            if (node->rotDirty) {
                flags = node->rotDirty;
                dst = &node->rot.x;
                if (!(flags & 0x40)) {
                    node->rot.x = inv * node->rot.x + t * node->rot0.x;
                    node->rot.y = inv * node->rot.y + t * node->rot0.y;
                    node->rot.z = inv * node->rot.z + t * node->rot0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->rot0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->rot0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->rot0.z;
                    }
                }
            }
            if (node->scaleDirty) {
                flags = node->scaleDirty;
                dst = &node->scale.x;
                if (!(flags & 0x40)) {
                    node->scale.x = inv * node->scale.x + t * node->scale0.x;
                    node->scale.y = inv * node->scale.y + t * node->scale0.y;
                    node->scale.z = inv * node->scale.z + t * node->scale0.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->scale0.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->scale0.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->scale0.z;
                    }
                }
            }
        }
    }
}

s32 func_8003AFF4_3BBF4(HmfData *hmf) {
    UnkHmfAnimEntry *ent;
    s16 i;
    s16 j;
    s16 k;
    s16 frame;
    s16 sum;
    s16 t;
    f32 alpha;

    for (i = 0; i < ((UnkHmfColorAnimBlock *)hmf->unk98)->count; i++) {
        ent = &((UnkHmfColorAnimBlock *)hmf->unk98)->entries[i];
        frame = ((UnkHmfColorAnimBlock *)hmf->unk98)->frame;
        sum = 0;
        for (j = 0; j < ent->unk2; j++) {
            sum += ent->unk8[j];
            if (!(sum < frame)) {
                break;
            }
        }
        if (j < ent->unk2 - 1) {
            sum -= ent->unk8[j];
            t = frame - sum;
            alpha = ent->unkC[j + 1][0] - ent->unkC[j][0];
            hmf->unk88[ent->unk0].unk05 = ent->unkC[j][0] + alpha / (s16)ent->unk8[j] * t;
            alpha = ent->unkC[j + 1][1] - ent->unkC[j][1];
            hmf->unk88[ent->unk0].unk06 = ent->unkC[j][1] + alpha / (s16)ent->unk8[j] * t;
            alpha = ent->unkC[j + 1][2] - ent->unkC[j][2];
            hmf->unk88[ent->unk0].unk07 = ent->unkC[j][2] + alpha / (s16)ent->unk8[j] * t;
            alpha = ent->unkC[j + 1][3] - ent->unkC[j][3];
            alpha = ent->unkC[j][3] + alpha / (s16)ent->unk8[j] * t;
        } else {
            hmf->unk88[ent->unk0].unk05 = ent->unkC[j][0];
            hmf->unk88[ent->unk0].unk06 = ent->unkC[j][1];
            hmf->unk88[ent->unk0].unk07 = ent->unkC[j][2];
            alpha = ent->unkC[j][3];
        }
        for (k = 0; k < hmf->unk10; k++) {
            if (hmf->unk60[k].unk1E == ent->unk0) {
                hmf->unk60[k].unk20 = alpha;
            }
        }
    }
    return 1;
}

void func_8003B4D8_3C0D8(HmfData *arg0, f32 arg1) {
    if (!(arg0->unk98->unk02 & 1)) {
        arg0->unk98->unk08 += arg1;
        if (arg0->unk98->unk04 <= arg0->unk98->unk08) {
            if (arg0->unk98->unk02 & 2) {
                arg0->unk98->unk08 = 0.0f;
            } else {
                arg0->unk98->unk08 = arg0->unk98->unk04;
            }
        }
    }
}

void func_8003B55C_3C15C(HmfData *arg0, f32 arg1) {
    arg0->unkA0 += arg1;
    if (arg0->unkA0 >= arg0->unk8C->unk02) {
        if (D_800CAD20_CB920 != 0) {
            arg0->unkA0 = 0.0f;
        } else {
            arg0->unkA0 = arg0->unk8C->unk02;
        }
    }
}

void func_8003B5CC_3C1CC(HmfData *arg0, f32 arg1) {
    arg0->unkA0 -= arg1;
    if (arg0->unkA0 < 0.0f) {
        if (D_800CAD20_CB920 != 0) {
            arg0->unkA0 = arg0->unk8C->unk02;
        } else {
            arg0->unkA0 = 0.0f;
        }
    }
}

f32 func_8003B628_3C228(HmfModelData_Unk64_Unk8C_Struct *arg0, u16 flags, f32 cur, f32 start, f32 speed) {
    speed *= D_800CA028_CAC28;
    if (!(flags & 9)) {
        if (!(flags & 4)) {
            cur += speed;
            if (arg0->unk02 <= cur) {
                if (flags & 2) {
                    return start;
                }
                return arg0->unk02;
            }
        } else {
            cur -= speed;
            if (cur < start) {
                if (flags & 2) {
                    return arg0->unk02 - speed;
                }
                return start;
            }
        }
    }
    return cur;
}

void func_8003B6E8_3C2E8(HmfData *arg0) {
    arg0->unkA0 = 0;
}

void func_8003B6F0_3C2F0(HmfData *arg0) {
    arg0->unkA0 = arg0->unk8C->unk02 - 1;
}

s16 func_8003B710_3C310(HmfData *arg0) {
    return arg0->unkA0;
}

void func_8003B72C_3C32C(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    func_8003B7A8_3C3A8(arg0, arg1, arg2, arg3, arg4, -0x8000);
}

void func_8003B76C_3C36C(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    func_8003B7A8_3C3A8(arg0, arg1, arg2, arg3, arg4, 0);
}

void func_8003B7A8_3C3A8(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4, s16 arg5) {
    D_800CCF58_main_Struct *esp;
    HmfData *hmf;
    UnkEspAnim *e;
    s16 id;
    s16 i;
    s16 j;

    esp = &D_800F92B4_F9EB4[arg1];
    hmf = D_800FC834_FD434[arg0].hmf;
    id = func_80038398_38F98(hmf, (const char *)arg2);
    for (i = 0; i < hmf->unk16; i++) {
        for (j = 0; j < hmf->unk80[i].unk00; j++) {
            if (hmf->unk80[i].unk50[j] == id) {
                break;
            }
        }
        if (j != hmf->unk80[i].unk00) {
            break;
        }
    }
    for (j = 0; j < esp->unk00; j++) {
        e = esp->unk08[j];
        if ((e->unk08 & 0x7FFF) == i && e->unk00 == arg3 && e->unk01 == arg4) {
            e->unk04 = arg5 | (e->unk04 & 0x7FFF);
            return;
        }
    }
}

void func_8003B9D0_3C5D0(void) {
    s16 i;

    D_801016C4_1022C4 = func_80027138_27D38(16 * sizeof(UnkStruct_800D59F8));
    for (i = 0; i < 16; i++) {
        D_801016C4_1022C4[i].unk08 = NULL;
    }
}

s32 func_8003BA2C_3C62C(void *arg0, u8 *data) {
    UnkStruct_800D59F8 *entry;
    s16 i;

    for (i = 0; i < 16; i++) {
        if (D_801016C4_1022C4[i].unk08 == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    entry = &D_801016C4_1022C4[i];
    entry->unk00 = arg0;
    entry->unk04 = data;
    entry->unk0C = (data[8] << 8) + data[9];
    entry->unk0E = (data[10] << 8) + data[11];
    entry->unk08 = data + 12;
    return i;
}

void func_8003BAD8_3C6D8(s32 arg0) {
    D_801016C4_1022C4[arg0].unk08 = NULL;
}

void func_8003BAF0_3C6F0(void) {
    s16 i;

    for (i = 0; i < 0x10; i++) {
        if (D_801016C4_1022C4[i].unk08 != 0) {
            func_8003BAD8_3C6D8(i);
        }
    }
}

void func_8003BB58_3C758(HmfData *hmf) {
    UnkStruct_80030208_Unk58 *work;
    Vtx *vtx;
    s16 *pos;
    u8 *color;
    s16 count;
    s16 i;

    if (hmf->unk58 != NULL) {
        work = hmf->unk58;
        func_800271D8_27DD8(work->pos);
        func_800271D8_27DD8(work->color);
        func_800271D8_27DD8(work->flags);
        func_800271D8_27DD8(work);
    }
    count = hmf->unk18;
    work = func_80027154_27D54(sizeof(UnkStruct_80030208_Unk58), D_800FA1AA_FADAA);
    hmf->unk58 = work;
    work->count = count;
    work->pos = pos = func_80027154_27D54(count * 6, D_800FA1AA_FADAA);
    work->color = color = func_80027154_27D54(count * 3, D_800FA1AA_FADAA);
    work->flags = func_80027154_27D54((count + 7) / 8, D_800FA1AA_FADAA);
    vtx = hmf->unk40;
    for (i = 0; i < count; i++) {
        pos[0] = vtx->v.ob[0];
        pos[1] = vtx->v.ob[1];
        pos[2] = vtx->v.ob[2];
        color[0] = vtx->v.cn[0];
        color[1] = vtx->v.cn[1];
        color[2] = vtx->v.cn[2];
        vtx++;
        pos += 3;
        color += 3;
    }
}

void func_8003BCBC_3C8BC(UnkStruct_800303C8 *arg0, f32 frame) {
    if (arg0->hmf->shape != NULL) {
        func_8003C6AC_3D2AC(arg0->hmf, frame);
    } else {
        func_8003BD08_3C908(arg0->hmf, arg0->unk08, frame);
    }
}

// Add one packed delta to dst. odd is set when src points into the middle of a byte.
#define DELTA_4BIT(dst)                                            \
    if (!odd) {                                                    \
        value = src[0] >> 4;                                       \
    } else {                                                       \
        value = (u8)(src[0] & 0xF);                                \
        src++;                                                     \
    }                                                              \
    odd ^= 1;                                                      \
    dst += (value & 8) ? (value | 0xFFF0) : value

#define DELTA_8BIT(dst)                                            \
    if (!odd) {                                                    \
        value = src[0];                                            \
    } else {                                                       \
        value = ((src[0] & 0xF) << 4) | (src[1] >> 4);             \
    }                                                              \
    src++;                                                         \
    dst += (value & 0x80) ? (value | 0xFF00) : value

#define DELTA_16BIT(dst)                                           \
    if (!odd) {                                                    \
        value = src[0] << 8;                                       \
    } else {                                                       \
        value = (((u8)(src[0] & 0xF) << 4) | (src[1] >> 4)) << 8;  \
    }                                                              \
    total = value;                                                 \
    src++;                                                         \
    if (!odd) {                                                    \
        total |= src[0];                                           \
        value = total;                                             \
    } else {                                                       \
        total |= ((src[0] & 0xF) * 16) | (src[1] >> 4);            \
        value = total;                                             \
    }                                                              \
    src++;                                                         \
    dst += value

#define DELTA_COLOR(dst)                                           \
    do {                                                           \
        if (!odd) {                                                \
            value = src[0];                                        \
        } else {                                                   \
            value = ((src[0] & 0xF) << 4) | (src[1] >> 4);         \
        }                                                          \
        src++;                                                     \
        dst += value;                                              \
    } while (0)

void func_8003BD08_3C908(UnkStruct_80031324 *arg0, s16 arg1, f32 time) {
    UnkStruct_800D59F8 *anim = &D_801016C4_1022C4[arg1];
    UnkStruct_80030208_Unk58 *work = arg0->work;
    Vtx_t *vtx;
    s16 *pos;
    s8 *color;
    s16 *posDst;
    s8 *colorDst;
    u8 *data;
    u8 *src;
    u8 *codes;
    s16 frame;
    s16 num;
    s16 count;
    s16 i;
    s16 value;
    s32 total;
    u16 code;
    s32 idx;
    u16 vtxNo;
    u8 bit;
    u8 byte;
    u8 odd;

    time = time / anim->unk0E;
    if (time >= anim->unk0C - 1) {
        time = anim->unk0C - 1;
    }
    frame = time;
    data = &anim->unk08[frame * 4];
    num = (data[0] << 8) + data[1];
    src = &anim->unk08[anim->unk0C * 4];
    data = anim->unk08;
    for (i = 0; i < frame; i++) {
        src += ((data[0] << 8) + data[1]) * 2 + (data[2] << 8) + data[3];
        data += 4;
    }
    codes = src;
    src = codes + num * 2;
    if (frame != arg0->work->frame) {
        pos = work->pos;
        color = (s8 *)work->color;
        count = work->count;
        if (frame == 0) {
            vtx = arg0->vtx;
            for (i = 0; i < count; i++) {
                pos[0] = vtx->ob[0];
                pos[1] = vtx->ob[1];
                pos[2] = vtx->ob[2];
                color[0] = vtx->cn[0];
                color[1] = vtx->cn[1];
                color[2] = vtx->cn[2];
                vtx++;
                pos += 3;
                color += 3;
            }
        }
        for (i = 0; i < (count + 7) / 8; i++) {
            work->flags[i] = 0;
        }
        pos = work->pos;
        color = (s8 *)work->color;
        odd = 0;
        for (i = 0; i < num; i++) {
            code = (codes[0] << 8) + codes[1];
            idx = code & 0xFFF;
            vtxNo = arg0->vtxIdx[idx];
            bit = 1 << (vtxNo & 7);
            byte = vtxNo >> 3;
            if (work->flags[byte] & bit) {
                if ((code & 0xC000) != 0xC000) {
                    if ((code & 0xC000) == 0x8000) {
                        src++;
                        if (odd) {
                            src++;
                        }
                        odd ^= 1;
                    } else if ((code & 0xC000) == 0x4000) {
                        src += 3;
                    } else {
                        src += 6;
                    }
                }
                if ((code & 0x3000) != 0x2000) {
                    if ((code & 0x3000) == 0x1000) {
                        src++;
                        if (odd) {
                            src++;
                        }
                        odd ^= 1;
                    } else {
                        src += 3;
                    }
                }
            } else {
                work->flags[byte] |= bit;
                posDst = &pos[arg0->vtxIdx[idx] * 3];
                if ((code & 0xC000) != 0xC000) {
                    if ((code & 0xC000) == 0x8000) {
                        DELTA_4BIT(posDst[0]);
                        DELTA_4BIT(posDst[1]);
                        DELTA_4BIT(posDst[2]);
                    } else if ((code & 0xC000) == 0x4000) {
                        DELTA_8BIT(posDst[0]);
                        DELTA_8BIT(posDst[1]);
                        DELTA_8BIT(posDst[2]);
                    } else {
                        DELTA_16BIT(posDst[0]);
                        DELTA_16BIT(posDst[1]);
                        DELTA_16BIT(posDst[2]);
                    }
                }
                colorDst = &color[arg0->vtxIdx[idx] * 3];
                if ((code & 0x3000) != 0x2000) {
                    if ((code & 0x3000) == 0x1000) {
                        DELTA_4BIT(colorDst[0]);
                        DELTA_4BIT(colorDst[1]);
                        DELTA_4BIT(colorDst[2]);
                    } else {
                        DELTA_COLOR(colorDst[0]);
                        DELTA_COLOR(colorDst[1]);
                        DELTA_COLOR(colorDst[2]);
                    }
                }
            }
            codes++;
            codes++;
        }
    }
    pos = work->pos;
    color = (s8 *)work->color;
    vtx = arg0->vtxBuf[D_800FDBE0_FE7E0];
    count = arg0->vtxNum;
    for (i = 0; i < count; i++) {
        vtx->ob[0] = pos[0];
        vtx->ob[1] = pos[1];
        vtx->ob[2] = pos[2];
        if (color[0] != 0 || color[1] != 0 || color[2] != 0) {
            vtx->cn[0] = color[0];
            vtx->cn[1] = color[1];
            vtx->cn[2] = color[2];
            color += 3;
        }
        vtx++;
        pos += 3;
    }
    arg0->work->frame = frame;
}

void func_8003C6AC_3D2AC(UnkStruct_80031324 *hmf, f32 frame) {
    UnkStruct_80031324_Shape *shape;
    Vtx_t *src;
    Vtx_t *dst;
    s16 *idx;
    s16 *pos;
    s8 *color;
    s16 i;
    s16 j;
    s16 n;

    if (hmf->shape == NULL || hmf->key == NULL) {
        return;
    }
    src = hmf->vtx;
    dst = hmf->vtxBuf[D_800FDBE0_FE7E0];
    n = hmf->vtxNum;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    src = hmf->vtxBuf[D_800FDBE0_FE7E0];
    if (frame >= hmf->key->frameNum - 1) {
        frame = hmf->key->frameNum - 1;
    }
    for (j = 0; j < hmf->keyNum; j++) {
        shape = &hmf->shape[hmf->key[j].shape[(s16)frame]];
        idx = shape->idx;
        pos = shape->pos;
        color = shape->color;
        n = shape->count;
        for (i = 0; i < n; i++) {
            dst = &src[hmf->vtxIdx[*idx]];
            dst->ob[0] = pos[0];
            dst->ob[1] = pos[1];
            dst->ob[2] = pos[2];
            if (color[0] != 0 || color[1] != 0 || color[2] != 0) {
                dst->cn[0] = color[0];
                dst->cn[1] = color[1];
                dst->cn[2] = color[2];
            }
            idx++;
            pos += 3;
            color += 3;
        }
    }
}
