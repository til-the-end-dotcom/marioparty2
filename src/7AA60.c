#include "common.h"
#include "types.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} UnkStruct_800D6A78;

extern UnkStruct_800D6A78 D_8010270C_10330C;
extern UnkStruct_800D6A78 D_800F9518_FA118[4];
extern Gfx *D_800FDBCC_FE7CC;

void func_8007A2CC_7AECC(s32, s16, s32, f32, Vec *, Vec *);
void func_8007A4A0_7B0A0(u8, s32, s32, s32, f32, s32, s32);
void func_8007B658_7C258(UnkStruct_800D6A78 *, UnkStruct_800D6A78 *);

extern omObjData *D_800FA5D4_FB1D4;
extern s32 D_80102748_103348;

void func_8007BA14_7C614(omObjData *arg0);
void func_8007B818_7C418(Vec *, Vec *, f32 *, Vec *, Vec *);
typedef struct UnkStruct_8004B7B0 {
    /* 0x00 */ s16 unk00;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ UnkStruct_800D6A78 unk20;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ HuCamera *unk30;
} UnkStruct_8004B7B0;
void func_8007AFDC_7BBDC(omObjData *);
void func_8007B284_7BE84(omObjData *);
typedef struct UnkStripDraw {
    /* 0x00 */ s16 sprite;
    /* 0x04 */ f32 scaleX;
    /* 0x08 */ f32 scaleY;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ char unk20[0x10];
    /* 0x30 */ HuCamera *cam;
} UnkStripDraw;
extern f32 D_800FA5BC_FB1BC[];
extern f32 D_80101078_101C78;
extern f32 D_800F8410_F9010;
extern f32 D_800FC8F8_FD4F8[][6];
extern f32 D_800F92E8_F9EE8[];
extern f32 D_80100018_100C18[];
void func_800209C4_215C4(s16, UnkStruct_800D6A78 *, f32 *);
typedef struct UnkStruct_8004CF30 {
    /* 0x00 */ f32 *unk00;
    /* 0x04 */ f32 *unk04;
    /* 0x08 */ f32 *unk08;
    /* 0x0C */ f32 *unk0C;
    /* 0x10 */ u8 *unk10;
} UnkStruct_8004CF30;
extern omObjData *D_801026F0_1032F0;
void func_8007BB74_7C774(omObjData *);
extern str800D5298 D_800FD480_FE080;
extern s16 D_800CD530_CE130;
s32 func_80015388_15F88(s16);
void func_800155B8_161B8(s16, s16);
void func_80015868_16468(s16);

void func_80079E60_7AA60(omObjData *object) {
    Vec pos, at, up;
    f32 rot_x = D_800FD474_FE074.x;
    f32 rot_y = D_800FD474_FE074.y;

    pos.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(rot_y) * func_800B7890_B8490(rot_x) * D_800FA610_FB210;
    pos.y = D_8010274C_10334C.y + -func_800B83C0_B8FC0(rot_x) * D_800FA610_FB210;
    pos.z = D_8010274C_10334C.z + func_800B7890_B8490(rot_y) * func_800B7890_B8490(rot_x) * D_800FA610_FB210;
    at.x = D_8010274C_10334C.x;
    at.y = D_8010274C_10334C.y;
    at.z = D_8010274C_10334C.z;
    up.x = func_800B83C0_B8FC0(rot_y) * func_800B83C0_B8FC0(rot_x);
    up.y = func_800B7890_B8490(rot_x);
    up.z = func_800B7890_B8490(rot_y) * func_800B83C0_B8FC0(rot_x);
    D_800FA5BC_FB1BC[0] = pos.x;
    D_800FA5BC_FB1BC[1] = pos.z;
    D_800FA5BC_FB1BC[-1] = D_800FD474_FE074.y; // actually D_800CE178_main?
    D_800FA5BC_FB1BC[2] = D_800C9B80_CA780->fov;
    D_800FA5BC_FB1BC[3] = D_80101078_101C78;
    D_800FA5BC_FB1BC[4] = D_800F8410_F9010;
    func_80020260_20E60(0, &pos, &at, &up);
    func_800203DC_20FDC(0);
}

void func_80079FF4_7ABF4(omObjData *object) {
    u8 i;

    for (i = 0; i < object->work[0]; i++) {
        Vec pos, at, up;
        f32 rot_x = D_80102770_103370[i].x;
        f32 rot_y = D_80102770_103370[i].y;

        pos.x = D_801013B0_101FB0[i].x + func_800B83C0_B8FC0(rot_y) * func_800B7890_B8490(rot_x) * D_800F94A8_FA0A8[i];
        pos.y = D_801013B0_101FB0[i].y + -func_800B83C0_B8FC0(rot_x) * D_800F94A8_FA0A8[i];
        pos.z = D_801013B0_101FB0[i].z + func_800B7890_B8490(rot_y) * func_800B7890_B8490(rot_x) * D_800F94A8_FA0A8[i];
        at.x = D_801013B0_101FB0[i].x;
        at.y = D_801013B0_101FB0[i].y;
        at.z = D_801013B0_101FB0[i].z;
        up.x = func_800B83C0_B8FC0(rot_y) * func_800B83C0_B8FC0(rot_x);
        up.y = func_800B7890_B8490(rot_x);
        up.z = func_800B7890_B8490(rot_y) * func_800B83C0_B8FC0(rot_x);
        D_800FC8F8_FD4F8[i][1] = pos.x;
        D_800FC8F8_FD4F8[i][2] = pos.z;
        D_800FC8F8_FD4F8[i][0] = D_80102770_103370[i].y;
        D_800FC8F8_FD4F8[i][3] = D_800C9B80_CA780[i].fov;
        D_800FC8F8_FD4F8[i][4] = D_800F92E8_F9EE8[i];
        D_800FC8F8_FD4F8[i][5] = D_80100018_100C18[i];
        func_80020260_20E60(i, &pos, &at, &up);
        func_800203DC_20FDC(i);
    }
}

void func_8007A27C_7AE7C(s32 arg0, s16 arg1, s32 arg2, f32 arg3, Vec *arg4, Vec *arg5) {
    D_8010270C_10330C.unk0 = 0;
    D_8010270C_10330C.unk4 = 1.0f;
    D_8010270C_10330C.unk8 = 0;
    func_8007A2CC_7AECC(arg0, arg1, arg2, arg3, arg4, arg5);
}

void func_8007A2CC_7AECC(s32 arg0, s16 arg1, s32 arg2, f32 arg3, Vec *arg4, Vec *arg5) {
    omObjData *obj;
    UnkStruct_8004B7B0 *w;
    HuCamera *cam;
    Mtx unused;

    obj = omAddObj(arg0, 0, 0, -1, func_8007AFDC_7BBDC);
    omSetStatBit(obj, 0xA0);
    w = func_80027154_27D54(sizeof(UnkStruct_8004B7B0), 0x7918);
    obj->data = w;
    w->unk2C = arg2;
    w->unk00 = arg1;
    func_8007B818_7C418(arg4, arg5, &D_800FA610_FB210, &D_800FD474_FE074, &D_8010274C_10334C);
    func_800202DC_20EDC(0, arg3, 80.0f, 8000.0f);
    cam = D_800C9B80_CA780;
    func_8007B658_7C258(&w->unk20, &D_8010270C_10330C);
    w->unk14 = D_800FA610_FB210;
    w->unk0C = cam->screenScale.x / 640.0f;
    w->unk10 = cam->screenScale.y / 480.0f;
    w->unk04 = w->unk0C;
    w->unk08 = w->unk10;
    w->unk30 = cam;
}

void func_8007A420_7B020(u8 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800F9518_FA118[i].unk0 = 0;
        D_800F9518_FA118[i].unk4 = 1.0f;
        D_800F9518_FA118[i].unk8 = 0;
    }
    func_8007A4A0_7B0A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}

void func_8007A4A0_7B0A0(u8 count, s32 arg1, s32 arg2, s32 arg3, f32 fov, s32 arg5, s32 arg6) {
    omObjData *obj;
    UnkStruct_8004B7B0 *w;
    HuCamera *cam;
    s32 i;
    Mtx unused;
    f32 near;
    f32 far;

    obj = omAddObj((s16)arg1, 0, 0, -1, func_8007B284_7BE84);
    omSetStatBit(obj, 0xA0);
    w = obj->data = func_80027154_27D54(count * sizeof(UnkStruct_8004B7B0), 0x7918);
    func_8007B818_7C418((Vec *)arg5, (Vec *)arg6, &D_800FA610_FB210, &D_800FD474_FE074, &D_8010274C_10334C);
    near = 80.0f;
    far = 8000.0f;
    obj->work[0] = count;
    for (i = 0; i < count; i++, w++) {
        func_800202DC_20EDC(i, fov, near, far);
        w->unk2C = arg3;
        w->unk00 = ((s16 *)arg2)[i];
        D_800F94A8_FA0A8[i] = D_800FA610_FB210;
        D_80102770_103370[i] = D_800FD474_FE074;
        D_801013B0_101FB0[i] = D_8010274C_10334C;
        cam = &D_800C9B80_CA780[i];
        func_8007B658_7C258(&w->unk20, &D_800F9518_FA118[i]);
        w->unk14 = D_800FA610_FB210;
        w->unk0C = cam->screenScale.x / 640.0f;
        w->unk10 = cam->screenScale.y / 480.0f;
        w->unk04 = w->unk0C;
        w->unk08 = w->unk10;
        w->unk30 = cam;
    }
}

void func_8007A718_7B318(void) {
    gDPPipeSync(D_800FDBCC_FE7CC++);
    gDPSetCycleType(D_800FDBCC_FE7CC++, G_CYC_1CYCLE);
    gDPSetCombineLERP(D_800FDBCC_FE7CC++, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0);
    gDPSetRenderMode(D_800FDBCC_FE7CC++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetAlphaCompare(D_800FDBCC_FE7CC++, G_AC_THRESHOLD);
    gDPSetTextureFilter(D_800FDBCC_FE7CC++, G_TF_BILERP);
    gDPSetTexturePersp(D_800FDBCC_FE7CC++, G_TP_NONE);
}

void func_8007A7FC_7B3FC(UnkStripDraw *arg0) {
    HuSprite *spr;
    u16 width;
    u16 height;
    u16 rows;
    s16 ulx;
    s16 uly;
    s16 lrx;
    s16 lry;
    s32 t;
    f32 hw;
    f32 hh;
    f32 x0;
    f32 y;
    f32 x1;
    f32 y1;
    f32 step;
    f32 yEnd;

    spr = func_80082550_83150(arg0->sprite, 0);
    width = spr->unk_84->unk14;
    height = spr->unk_84->unk16;
    gDPSetTextureLUT(D_800FDBCC_FE7CC++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(D_800FDBCC_FE7CC++, spr->unk_84->unk0C);
    ulx = arg0->cam->screenLeft;
    uly = arg0->cam->screenTop;
    lrx = arg0->cam->screenRight;
    lry = arg0->cam->screenBottom;
    gDPSetScissorFrac(D_800FDBCC_FE7CC++, G_SC_NON_INTERLACE, ulx * 4.0f, uly * 4.0f, lrx * 4.0f, lry * 4.0f);
    hw = width / 2.0f * arg0->scaleX;
    hh = height / 2.0f * arg0->scaleY;
    x0 = (lrx - ulx) / 2.0f - hw - arg0->x + ulx;
    y = (lry - uly) / 2.0f - hh - arg0->y + uly;
    x1 = (lrx - ulx) / 2.0f + hw - arg0->x + ulx;
    y1 = (lry - uly) / 2.0f + hh - arg0->y + uly;
    rows = 0x800 / width - 1;
    x1 -= 1.0f;
    y1 -= 1.0f;
    step = (f32)fabs((f64)y1 - y) / (u16)(height / rows);
    for (t = 0; t < height - 1; t += rows) {
        if (t + rows >= height - 1) {
            rows = height - t - 1;
        }
        yEnd = y + step;
        if (uly <= yEnd) {
            if (y1 < yEnd) {
                step = y1 - y;
            }
            gDPLoadTextureTile(D_800FDBCC_FE7CC++, spr->unk_84->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, t, width,
                               t + rows, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(D_800FDBCC_FE7CC++, (s32)(x0 * 4.0f), (s32)(y * 4.0f), (s32)(x1 * 4.0f),
                                    (s32)((y + step) * 4.0f), G_TX_RENDERTILE, 0, t << 5,
                                    (s32)(1024.0f / arg0->scaleX), (s32)(1024.0f / arg0->scaleY));
        }
        y += step;
        if (lry <= y) {
            break;
        }
    }
}

void func_8007AFDC_7BBDC(omObjData *object) {
    UnkStruct_8004B7B0 *w = object->data;
    Vec pos, at, up;
    UnkStruct_800D6A78 hit;
    f32 a[2];
    f32 b[2];
    f32 dist;
    f32 rot_x = D_800FD474_FE074.x;
    f32 rot_y = D_800FD474_FE074.y;

    pos.x = D_8010274C_10334C.x + D_800FA610_FB210 * (func_800B83C0_B8FC0(rot_y) * func_800B7890_B8490(rot_x));
    pos.y = D_8010274C_10334C.y + -func_800B83C0_B8FC0(rot_x) * D_800FA610_FB210;
    pos.z = D_8010274C_10334C.z + func_800B7890_B8490(rot_y) * func_800B7890_B8490(rot_x) * D_800FA610_FB210;
    at.x = D_8010274C_10334C.x;
    at.y = D_8010274C_10334C.y;
    at.z = D_8010274C_10334C.z;
    up.x = func_800B83C0_B8FC0(rot_y) * func_800B83C0_B8FC0(rot_x);
    up.y = func_800B7890_B8490(rot_x);
    up.z = func_800B7890_B8490(rot_y) * func_800B83C0_B8FC0(rot_x);
    D_800FA5BC_FB1BC[0] = pos.x;
    D_800FA5BC_FB1BC[1] = pos.z;
    D_800FA5BC_FB1BC[-1] = D_800FD474_FE074.y;
    D_800FA5BC_FB1BC[2] = D_800C9B80_CA780->fov;
    D_800FA5BC_FB1BC[3] = D_80101078_101C78;
    D_800FA5BC_FB1BC[4] = D_800F8410_F9010;
    func_80020260_20E60(0, &pos, &at, &up);
    func_800203DC_20FDC(0);
    dist = func_800B1830_B2430((D_8010274C_10334C.x - pos.x) * (D_8010274C_10334C.x - pos.x) + (D_8010274C_10334C.y - pos.y) * (D_8010274C_10334C.y - pos.y) + (D_8010274C_10334C.z - pos.z) * (D_8010274C_10334C.z - pos.z));
    w->unk04 = w->unk14 / dist * w->unk0C;
    w->unk08 = w->unk14 / dist * w->unk10;
    func_8007B658_7C258(&hit, &D_8010270C_10330C);
    func_800209C4_215C4(0, &hit, a);
    func_800209C4_215C4(0, &w->unk20, b);
    w->unk18 = (a[0] - b[0]) * w->unk0C;
    w->unk1C = (a[1] - b[1]) * w->unk10;
    if (w->unk2C != 0) {
        func_8007A718_7B318();
        ((void (*)(UnkStruct_8004B7B0 *))w->unk2C)(w);
        gSPEndDisplayList(D_800FDBCC_FE7CC++);
    }
}

void func_8007B284_7BE84(omObjData *object) {
    UnkStruct_8004B7B0 *w = object->data;
    s32 i;

    func_8007A718_7B318();
    for (i = 0; i < object->work[0]; i++, w++) {
        Vec pos, at, up;
        UnkStruct_800D6A78 hit;
        f32 a[2];
        f32 b[2];
        f32 dist;
        f32 rot_x = D_80102770_103370[i].x;
        f32 rot_y = D_80102770_103370[i].y;

        pos.x = D_801013B0_101FB0[i].x + func_800B83C0_B8FC0(rot_y) * func_800B7890_B8490(rot_x) * D_800F94A8_FA0A8[i];
        pos.y = D_801013B0_101FB0[i].y + -func_800B83C0_B8FC0(rot_x) * D_800F94A8_FA0A8[i];
        pos.z = D_801013B0_101FB0[i].z + D_800F94A8_FA0A8[i] * (func_800B7890_B8490(rot_y) * func_800B7890_B8490(rot_x));
        at.x = D_801013B0_101FB0[i].x;
        at.y = D_801013B0_101FB0[i].y;
        at.z = D_801013B0_101FB0[i].z;
        up.x = func_800B83C0_B8FC0(rot_y) * func_800B83C0_B8FC0(rot_x);
        up.y = func_800B7890_B8490(rot_x);
        up.z = func_800B7890_B8490(rot_y) * func_800B83C0_B8FC0(rot_x);
        D_800FC8F8_FD4F8[i][1] = pos.x;
        D_800FC8F8_FD4F8[i][2] = pos.z;
        D_800FC8F8_FD4F8[i][0] = D_80102770_103370[i].y;
        D_800FC8F8_FD4F8[i][3] = D_800C9B80_CA780[i].fov;
        D_800FC8F8_FD4F8[i][4] = D_800F92E8_F9EE8[i];
        D_800FC8F8_FD4F8[i][5] = D_80100018_100C18[i];
        func_80020260_20E60(i, &pos, &at, &up);
        func_800203DC_20FDC(i);
        dist = func_800B1830_B2430((D_801013B0_101FB0[i].x - pos.x) * (D_801013B0_101FB0[i].x - pos.x) + (D_801013B0_101FB0[i].y - pos.y) * (D_801013B0_101FB0[i].y - pos.y) + (D_801013B0_101FB0[i].z - pos.z) * (D_801013B0_101FB0[i].z - pos.z));
        w->unk04 = w->unk14 / dist * w->unk0C;
        w->unk08 = w->unk14 / dist * w->unk10;
        func_8007B658_7C258(&hit, &D_800F9518_FA118[i]);
        func_800209C4_215C4(0, &hit, a);
        func_800209C4_215C4(0, &w->unk20, b);
        w->unk18 = (a[0] - b[0]) * w->unk0C;
        w->unk1C = (a[1] - b[1]) * w->unk10;
        if (w->unk2C != 0) {
            ((void (*)(UnkStruct_8004B7B0 *))w->unk2C)(w);
            if (i != object->work[0] - 1) {
                gDPPipeSync(D_800FDBCC_FE7CC++);
            }
        }
    }
    gSPEndDisplayList(D_800FDBCC_FE7CC++);
}

void func_8007B658_7C258(UnkStruct_800D6A78 *out, UnkStruct_800D6A78 *normal) {
    Vec eye;
    f32 rotX;
    f32 rotY;
    f32 dx, dy, dz;
    f32 dist;
    f32 t;

    rotX = D_800FD474_FE074.x;
    rotY = D_800FD474_FE074.y;
    eye.x = D_8010274C_10334C.x + func_800B83C0_B8FC0(rotY) * func_800B7890_B8490(rotX) * D_800FA610_FB210;
    eye.y = -func_800B83C0_B8FC0(rotX) * D_800FA610_FB210 + D_8010274C_10334C.y;
    eye.z = func_800B7890_B8490(rotY) * func_800B7890_B8490(rotX) * D_800FA610_FB210 + D_8010274C_10334C.z;
    dist = func_800B1830_B2430((D_8010274C_10334C.x - eye.x) * (D_8010274C_10334C.x - eye.x) + (D_8010274C_10334C.y - eye.y) * (D_8010274C_10334C.y - eye.y) + (D_8010274C_10334C.z - eye.z) * (D_8010274C_10334C.z - eye.z));
    dx = (eye.x - D_8010274C_10334C.x) / dist;
    dy = (eye.y - D_8010274C_10334C.y) / dist;
    dz = (eye.z - D_8010274C_10334C.z) / dist;
    dist = dx * normal->unk0 + dy * normal->unk4 + dz * normal->unk8;
    t = (-eye.x * normal->unk0 + -eye.y * normal->unk4 + -eye.z * normal->unk8) / dist;
    out->unk0 = dx * t + eye.x;
    out->unk4 = dy * t + eye.y;
    out->unk8 = dz * t + eye.z;
}

void func_8007B818_7C418(Vec *eye, Vec *target, f32 *zoom, Vec *rot, Vec *center) {
    f32 m[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 x;
    f32 y;

    dx = eye->x - target->x;
    dy = eye->y - target->y;
    dz = eye->z - target->z;
    *zoom = func_800B1830_B2430(dx * dx + dy * dy + dz * dz);
    angle = func_800B75A8_B81A8(dz, dx);
    rot->y = -(angle - 90.0f);
    angle = -angle;
    m[0][0] = m[2][2] = func_800B7890_B8490(angle);
    m[2][0] = -func_800B83C0_B8FC0(angle);
    m[0][2] = func_800B83C0_B8FC0(angle);
    m[1][1] = m[3][3] = 1.0f;
    m[1][0] = m[3][0] = m[0][1] = m[2][1] = m[3][1] = m[1][2] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
    x = dx * m[0][0] + dy * m[1][0] + dz * m[2][0];
    y = dx * m[0][1] + dy * m[1][1] + dz * m[2][1];
    rot->x = -func_800B75A8_B81A8(y, x);
    rot->z = 0.0f;
    center->x = target->x;
    center->y = target->y;
    center->z = target->z;
}

void func_8007B9B8_7C5B8(void) {
    D_800FA5D4_FB1D4 = omAddObj(0x7FD8, 0, 0, -1, func_8007BA14_7C614);
    omSetStatBit(D_800FA5D4_FB1D4, 0xA0);
    *OM_GET_WORK_PTR(D_800FA5D4_FB1D4, u32) = D_80102748_103348;
}

void func_8007BA14_7C614(omObjData *arg0) {
    u32 *timer = OM_GET_WORK_PTR(arg0, u32);

    if (*timer == 0) {
        D_801011FC_101DFC = 1;
        return;
    }
    *timer -= 1;
}

void func_8007BA44_7C644(void) {
    UnkStruct_8004CF30 *w;
    s32 i;

    D_801026F0_1032F0 = omAddObj(0x7FD8, 0, 0, -1, func_8007BB74_7C774);
    D_801026F0_1032F0->data = func_80027154_27D54(sizeof(UnkStruct_8004CF30), 0x7918);
    w = D_801026F0_1032F0->data;
    func_8000E9E8_F5E8(&D_800FD480_FE080);
    D_800CD530_CE130 = D_800FD480_FE080.unk56;
    w->unk00 = func_80027154_27D54(D_800CD530_CE130 * 4, 0x7918);
    w->unk04 = func_80027154_27D54(D_800CD530_CE130 * 4, 0x7918);
    w->unk08 = func_80027154_27D54(D_800CD530_CE130 * 4, 0x7918);
    w->unk0C = func_80027154_27D54(D_800CD530_CE130 * 4, 0x7918);
    w->unk10 = func_80027154_27D54(D_800CD530_CE130, 0x7918);
    omSetStatBit(D_801026F0_1032F0, 0xA0);
    for (i = 0; i < D_800CD530_CE130; i++) {
        w->unk10[i] = 0;
    }
}

void func_8007BB74_7C774(omObjData *obj) {
    UnkStruct_8004CF30 *w;
    s16 i;
    u8 flags;
    s32 playing;

    w = D_801026F0_1032F0->data;
    for (i = 0; i < D_800CD530_CE130; i++) {
        flags = w->unk10[i];
        playing = func_80015388_15F88(i);
        if (flags & 2) {
            if (playing == 0) {
                w->unk10[i] &= ~1;
                w->unk10[i] &= ~4;
            } else if (flags & 4) {
                w->unk08[i] -= w->unk0C[i];
                if (w->unk08[i] <= 0.0f) {
                    w->unk08[i] = 0.0f;
                    func_800155B8_161B8(i, 0);
                    w->unk10[i] &= ~4;
                } else {
                    func_800155B8_161B8(i, w->unk08[i]);
                }
            }
        } else if (w->unk10[i] & 1) {
            if (playing == 0) {
                w->unk10[i] &= ~1;
            } else {
                w->unk00[i] -= w->unk04[i];
                if (w->unk00[i] <= 0.0f) {
                    w->unk00[i] = 0.0f;
                    func_800155B8_161B8(i, 0);
                    func_80015868_16468(i);
                    w->unk10[i] &= ~1;
                } else {
                    func_800155B8_161B8(i, w->unk00[i]);
                }
            }
        }
    }
}
