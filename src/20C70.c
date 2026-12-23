#include "common.h"

void func_800B3820_B4420(Mtx *);
void func_800A46C0_A52C0(Mtx *m, u16 *perspNorm, float fovy,
     float aspect, float near, float far, float scale);
void func_800A29A0_A35A0(Mtx *m,
   float xEye, float yEye, float zEye,
   float xAt, float yAt, float zAt,
   float xUp, float yUp, float zUp);
void func_800B1960_B2560(float mf[4][4], float xEye, float yEye, float zEye,
        float xAt, float yAt, float zAt,
        float xUp, float yUp, float zUp);

extern u8 D_800FDBE0_FE7E0;
extern s16 D_800FFFD6_100BD6;
extern s16 D_800F64B2_F70B2;
extern Vec D_800C9B84_CA784;
extern Vec D_800C9BC0_CA7C0;
extern RectF D_800C9BFC_CA7FC;
extern HuCamera *D_800FD2A8_FDEA8;
extern HuCamMtxs *D_800FC88C_FD48C;

void func_80020070_20C70(u32 arg0) {
    s16 var_s3;
    s16 var_s2;

    D_800F64B2_F70B2 = arg0;
    D_800FFFD6_100BD6 = 0;
    if (D_800C9B80_CA780 != NULL) {
        func_800271D8_27DD8(D_800C9B80_CA780);
    }
    D_800C9B80_CA780 = func_80027138_27D38(6 * sizeof(HuCamera));
    for (var_s3 = 0; var_s3 < 6; var_s3++) {
        D_800C9B80_CA780[var_s3].fov = 45.0f;
        D_800C9B80_CA780[var_s3].near = 80.0f;
        D_800C9B80_CA780[var_s3].far = 8000.0f;
        D_800C9B80_CA780[var_s3].unk2 = 0;
        CameraViewportSet(var_s3, &D_800C9B84_CA784, &D_800C9BC0_CA7C0);
        CameraScissorSet(var_s3, &D_800C9BFC_CA7FC);
        D_800C9B80_CA780[var_s3].unkA8 = NULL;
        D_800C9B80_CA780[var_s3].unkB0 = NULL;
        D_800C9B80_CA780[var_s3].unkB4 = NULL;
        for (var_s2 = 0; var_s2 < D_800FDBCA_FE7CA; var_s2++) {
            func_800B3820_B4420(&D_800C9B80_CA780[var_s3].mtxs[var_s2].perspMtx);
            func_800B3820_B4420(&D_800C9B80_CA780[var_s3].mtxs[var_s2].lookAtMtx);
        }
    }
    D_800FD2A8_FDEA8 = D_800C9B80_CA780;
    D_800FC88C_FD48C = D_800C9B80_CA780->mtxs;
}

void func_8002024C_20E4C(void) {
    D_800FFFD6_100BD6 = D_800FDBE0_FE7E0;
}

void func_80020260_20E60(s16 camIndex, Vec *pos, Vec *at, Vec *up) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    camera->pos = *pos;
    camera->at = *at;
    camera->up = *up;
}

void func_800202DC_20EDC(s16 camIndex, f32 fov, f32 near, f32 far) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    camera->fov = fov;
    camera->near = near;
    camera->far = far;
    camera->perspNorm = 1;
}

void CameraScissorSet(s16 camIndex, RectF *arg1) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    camera->screenLeft = arg1->x1;
    camera->screenTop = arg1->y1;
    camera->screenRight = arg1->x2;
    camera->screenBottom = arg1->y2;
}

void CameraViewportSet(s16 camIndex, Vec *arg1, Vec *arg2) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    camera->screenScale = *arg1;
    camera->screenPos = *arg2;
}

void func_800203DC_20FDC(s16 camIndex) {
    HuCamera *camera;
    HuCamMtxs *mtxs;

    camera = &D_800C9B80_CA780[camIndex];
    mtxs = &camera->mtxs[D_800FFFD6_100BD6];

    func_800A46C0_A52C0(&mtxs->perspMtx, &camera->perspNorm, camera->fov, (SCREEN_WIDTH / SCREEN_HEIGHT), camera->near, camera->far, 1.0f);
    func_800A29A0_A35A0(&mtxs->lookAtMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
}

void func_800204C0_210C0(s16 camIndex, Gfx **dispList) {
    HuCamMtxs *camMtx;
    HuCamera *camera;

    camera = &D_800C9B80_CA780[camIndex];
    camMtx = &camera->mtxs[D_800FFFD6_100BD6];
    camera->viewports[D_800FFFD6_100BD6].vp.vscale[0] = (s16)camera->screenScale.x;
    camera->viewports[D_800FFFD6_100BD6].vp.vscale[1] = (s16)camera->screenScale.y;
    camera->viewports[D_800FFFD6_100BD6].vp.vscale[2] = (s16)camera->screenScale.z;
    camera->viewports[D_800FFFD6_100BD6].vp.vtrans[0] = (s16)camera->screenPos.x;
    camera->viewports[D_800FFFD6_100BD6].vp.vtrans[1] = (s16)camera->screenPos.y;
    camera->viewports[D_800FFFD6_100BD6].vp.vtrans[2] = (s16)camera->screenPos.z;

    gSPViewport((*dispList)++, &camera->viewports[D_800FFFD6_100BD6].vp);
    gSPPerspNormalize((*dispList)++, camera->perspNorm);
    gSPMatrix((*dispList)++, osVirtualToPhysical(&camMtx->perspMtx), G_MTX_PROJECTION | G_MTX_LOAD);
    gSPMatrix((*dispList)++, OS_PHYSICAL_TO_K0(&camMtx->lookAtMtx), G_MTX_LOAD);
}

void func_8002064C_2124C(s16 camIndex, Gfx **dispList) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    gDPSetScissor((*dispList)++, G_SC_NON_INTERLACE, camera->screenLeft, camera->screenTop, camera->screenRight, camera->screenBottom);
}

void func_80020718_21318(s16 camIndex, void (*arg1)(void *, struct HmfModel *), void *arg2) {
    HuCamera *camera = &D_800C9B80_CA780[camIndex];
    camera->unkA8 = arg1;
    camera->unkAC = arg2;
}

void func_80020754_21354(s16 camIndex, void (*arg1)(s16)) {
    D_800C9B80_CA780[camIndex].unkB0 = arg1;
}

void func_8002078C_2138C(s16 camIndex, void (*arg1)(s16)) {
    D_800C9B80_CA780[camIndex].unkB4 = arg1;
}

void func_800207C4_213C4(s16 camIndex, Vec *worldPos, Vec2f *outPos) {
    f32 x;
    f32 y;
    f32 z;
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    HuCamera *camera;
    HuMtx4F viewMtx;

    camera = &D_800C9B80_CA780[camIndex];
    func_800B1960_B2560(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);

    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    projectedY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = func_800B83C0_B8FC0(camera->fov / 2.0f) / func_800B7890_B8490(camera->fov / 2.0f) * projectedZ * ASPECT_RATIO;
    y = (func_800B83C0_B8FC0(camera->fov / 2.0f) / func_800B7890_B8490(camera->fov / 2.0f)) * projectedZ;
    outPos->x = (projectedX * (SCREEN_WIDTH_CENTER / (-x))) + SCREEN_WIDTH_CENTER;
    outPos->y = ((projectedY * (SCREEN_HEIGHT_CENTER / y)) + SCREEN_HEIGHT_CENTER);
}

void func_800209C4_215C4(s16 camIndex, Vec *worldPos, Vec *outPos) {
    f32 x;
    f32 y;
    f32 z;
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    HuCamera *camera;
    HuMtx4F viewMtx;
    f32 f2;
    f32 f4;

    camera = &D_800C9B80_CA780[camIndex];
    func_800B1960_B2560(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);

    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    projectedY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = func_800B83C0_B8FC0(camera->fov / 2.0f) / func_800B7890_B8490(camera->fov / 2.0f) * projectedZ * (camera->screenScale.x / camera->screenScale.y);
    y = (func_800B83C0_B8FC0(camera->fov / 2.0f) / func_800B7890_B8490(camera->fov / 2.0f)) * projectedZ;
    f2 = camera->screenPos.x / 4.0f;
    outPos->x = (projectedX * (f2 / (-x))) + f2;
    f4 = camera->screenPos.y / 4.0f;
    outPos->y = ((projectedY * (f4 / y)) + f4);
}

void func_80020BC4_217C4(s16 camIndex, f32 dist, Vec2f *screen, Vec2f *out) {
    HuCamera *camera;
    HuMtx4F viewMtx;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;

    camera = &D_800C9B80_CA780[camIndex];
    func_800B1960_B2560(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);
    y = func_800B83C0_B8FC0(camera->fov / 2.0f) / func_800B7890_B8490(camera->fov / 2.0f) * dist;
    x = y * ASPECT_RATIO;
    sx = screen->x / 320.0f;
    sy = (240.0f - screen->y) / 240.0f;
    out->x = (x + x) * sx - x;
    out->y = (y + y) * sy - y;
}
