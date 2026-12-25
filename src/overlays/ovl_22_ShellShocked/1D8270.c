/*
 * Shell Shocked: the cameras.
 * One camera for each tank, with modes for the opening, the game and the winner, and a shake after a hit.
 */
#include "common.h"
#include "overlays/ovl_22.h"
#include "game/camera.h"
#include "game/sprite.h"
#include "libfuncs.h"

#define LERP(from, to, rate) ((from) + ((to) - (from)) * (rate))

typedef struct TankCam {
    /* 0x00 */ s32 no;
    /* 0x04 */ Vec eye;
    /* 0x10 */ Vec center;
    /* 0x1C */ Vec up;
    /* 0x28 */ f32 fov;
    /* 0x2C */ f32 near;
    /* 0x30 */ f32 far;
    /* 0x34 */ f32 dist;
    /* 0x38 */ s32 mode;
    /* 0x3C */ Vec ofs;
    /* 0x48 */ s32 unk48; // only written
    /* 0x4C */ u32 timer;
    /* 0x50 */ f32 angle;
} TankCam; // sizeof 0x54

typedef struct TankViewport {
    /* 0x00 */ Vec scale;
    /* 0x0C */ Vec trans;
} TankViewport; // sizeof 0x18

/* scissor of every view while the view of the winner grows over the screen */
static const RectF shellShocked_WinnerScissors[TANK_MAX * TANK_MAX] = {
    { 24.0f, 16.0f, 294.0f, 222.0f },
    { 296.0f, 16.0f, 296.0f, 224.0f },
    { 24.0f, 224.0f, 296.0f, 224.0f },
    { 296.0f, 224.0f, 296.0f, 224.0f },
    { 24.0f, 16.0f, 24.0f, 224.0f },
    { 26.0f, 16.0f, 296.0f, 222.0f },
    { 24.0f, 224.0f, 24.0f, 224.0f },
    { 24.0f, 224.0f, 296.0f, 224.0f },
    { 24.0f, 16.0f, 296.0f, 16.0f },
    { 296.0f, 16.0f, 296.0f, 16.0f },
    { 24.0f, 18.0f, 296.0f, 222.0f },
    { 296.0f, 16.0f, 296.0f, 224.0f },
    { 24.0f, 16.0f, 24.0f, 16.0f },
    { 24.0f, 16.0f, 296.0f, 16.0f },
    { 24.0f, 16.0f, 24.0f, 224.0f },
    { 26.0f, 18.0f, 296.0f, 224.0f },
};
static const TankViewport shellShocked_WinnerViewport = { { 640.0f, 480.0f, 511.0f }, { 640.0f, 480.0f, 511.0f } };

extern RectF shellShocked_CameraScissors[];
extern TankViewport shellShocked_CameraViewports[];
extern TankCam shellShocked_Cameras[];
extern s32 shellShocked_CameraNum;

void shellShocked_CameraSetup(omObjData *obj);
void shellShocked_CameraMain(omObjData *obj);
void shellShocked_CameraUpdate(s32 no);

/* one step of a camera */
void shellShocked_CameraUpdate(s32 no) {
    Vec pos;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec e;
    Vec f;
    Vec g;
    Vec h;
    TankCam *cam = &shellShocked_Cameras[no];
    Tank *tank = &shellShocked_Tanks[cam->no];
    f32 camAngle;

    switch (cam->mode) {
        case TANK_CAM_INIT:
        case TANK_CAM_MIDDLE:
        case TANK_CAM_MIDDLE_TO_TANK:
        case TANK_CAM_AROUND:
        case TANK_CAM_FOLLOW:
        case TANK_CAM_WINNER:
        case TANK_CAM_WINNER_GROW:
        case TANK_CAM_WINNER_END:
            break;
        default:
            if (shellShocked_TankOutCheck(cam->no) != 0) {
                shellShocked_CameraModeSet(no, TANK_CAM_FOLLOW);
            }
            break;
    }
    switch (cam->mode) {
        case TANK_CAM_INIT:
            HuVecCopyXYZ(&cam->eye, 0.0f, 100.0f, 0.0f);
            HuVecCopyXYZ(&cam->center, 0.0f, 1.0f, -100.0f);
            HuVecCopyXYZ(&cam->up, 0.0f, 1.0f, 0.0f);
            Hu3DCamSetPerspective(no, 80.0f, 400.0f, 2000.0f);
            Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
            shellShocked_CameraModeSet(no, TANK_CAM_MIDDLE);
            break;
        case TANK_CAM_OFFSET:
            // pos is not set here. No part of the game asks for this mode.
            HuVecCopyXYZ(&cam->center, pos.x, pos.y, pos.z);
            HuVecCopyXYZ(&cam->eye, pos.x + cam->ofs.x, pos.y + cam->ofs.y, pos.z + cam->ofs.z);
            Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
            Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
            break;
        case TANK_CAM_FOLLOW: {
                f32 dist;

                camAngle = tank->rot.y;
                dist = cam->dist;
                camAngle = (camAngle > 270.0f) ? camAngle - 270.0f : tank->rot.y + 90.0f;
                pos.x = tank->pos.x;
                pos.y = tank->pos.y + 100.0f;
                pos.z = tank->pos.z;
                cam->ofs.x = dist * cosdf(camAngle);
                cam->ofs.y = cam->dist * 0.1f + 100.0f;
                cam->ofs.z = -dist * sindf(camAngle);
                HuVecCopyXYZ(&cam->center, pos.x, pos.y, pos.z);
                HuVecCopyXYZ(&cam->eye, pos.x + cam->ofs.x, pos.y + cam->ofs.y, pos.z + cam->ofs.z);
                HuVecCopyXYZ(&cam->up, 0.0f, 1.0f, 0.0f);
                Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
                Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
                break;
            }
        case TANK_CAM_CIRCLE_START:
            cam->angle = tank->rot.y;
            cam->angle = (cam->angle > 270.0f) ? cam->angle - 270.0f : cam->angle + 90.0f;
            pos.x = tank->pos.x;
            pos.y = tank->pos.y + 100.0f;
            pos.z = tank->pos.z;
            break;
        case TANK_CAM_CIRCLE:
            shellShocked_CameraModeSet(no, TANK_CAM_CIRCLE);
            cam->angle += 0.5f;
            cam->angle = (cam->angle > 360.0f) ? cam->angle - 360.0f : cam->angle;
            cam->ofs.x = cosdf(cam->angle) * cam->dist;
            cam->ofs.y = cam->dist * 0.1f + 100.0f;
            cam->ofs.z = -cam->dist * sindf(cam->angle);
            HuVecCopyXYZ(&cam->eye, cam->center.x + cam->ofs.x, cam->center.y + cam->ofs.y, cam->center.z + cam->ofs.z);
            HuVecCopyXYZ(&cam->up, 0.0f, 1.0f, 0.0f);
            Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
            Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
            break;
        case TANK_CAM_TOP: {
                f32 sinA;
                f32 cosA;

                camAngle = tank->rot.y;
                pos.x = tank->pos.x;
                pos.y = tank->pos.y + 100.0f;
                pos.z = tank->pos.z;
                camAngle = (camAngle > 270.0f) ? camAngle - 270.0f : tank->rot.y + 90.0f;
                sinA = sindf(camAngle);
                cosA = cosdf(camAngle);
                HuVecCopyXYZ(&cam->ofs, 0.0f, 900.0f, 0.0f);
                HuVecCopyXYZ(&cam->center, pos.x, pos.y, pos.z);
                HuVecCopyXYZ(&cam->eye, pos.x, pos.y + cam->ofs.y, pos.z);
                HuVecCopyXYZ(&cam->up, -cosA, 0.0f, sinA);
                Hu3DCamSetPerspective(no, 80.0f, 400.0f, 2000.0f);
                Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
                break;
            }
        case TANK_CAM_TO_FOLLOW:
            shellShocked_CameraModeSet(no, TANK_CAM_FOLLOW);
            break;
        case TANK_CAM_MIDDLE: {
                f32 angle;
                f32 sinA;
                f32 cosA;

                angle = tank->rot.y;
                angle = (angle > 270.0f) ? angle - 270.0f : tank->rot.y + 90.0f;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                sinA = sindf(angle);
                cosA = cosdf(angle);
                HuVecCopyXYZ(&cam->center, tank->pos.x * 0.2f, 100.0f, tank->pos.z * 0.2f);
                HuVecCopyXYZ(&cam->eye, cam->center.x - cosA * 200.0f, cam->center.y + 120.0f, sinA * 200.0f + cam->center.z);
                HuVecCopyXYZ(&cam->up, 0.0f, 1.0f, 0.0f);
                cam->timer = 0;
                Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
                Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
                shellShocked_CameraModeSet(no, TANK_CAM_AROUND);
                break;
            }
        case TANK_CAM_MIDDLE_TO_TANK: {
                f32 rate;
                f32 rotY;
                f32 angle;
                f32 sinA;
                f32 cosA;

                rate = cam->timer * (1.0f / 30.0f);
                if (cam->timer != 30) {
                    cam->timer++;
                } else {
                    shellShocked_CameraModeSet(no, TANK_CAM_FOLLOW);
                }
                rotY = tank->rot.y;
                rotY = (rotY > 270.0f) ? rotY - 270.0f : tank->rot.y + 90.0f;
                sinA = sindf(rotY);
                cosA = cosdf(rotY);
                HuVecCopyXYZ(&a, tank->pos.x * 0.2f, 100.0f, tank->pos.z * 0.2f);
                HuVecCopyXYZ(&b, tank->pos.x, 100.0f, tank->pos.z);
                c.x = LERP(a.x, b.x, rate);
                c.y = LERP(a.y, b.y, rate);
                c.z = LERP(a.z, b.z, rate);
                HuVecCopy3F(&cam->center, &c);
                HuVecCopyXYZ(&a, tank->pos.x * 0.2f - cosA * 200.0f, 220.0f, tank->pos.z * 0.2f + sinA * 200.0f);
                HuVecCopyXYZ(&b, cosA * 200.0f + tank->pos.x, 220.0f, tank->pos.z - sinA * 200.0f);
                d.x = LERP(a.x, b.x, rate);
                d.y = LERP(a.y, b.y, rate);
                d.z = LERP(a.z, b.z, rate);
                b.x = d.x - c.x;
                b.z = d.z - c.z;
                angle = (1.0f - rate) * 180.0f;
                sinA = sindf(angle);
                cosA = cosdf(angle);
                a.x = cosA * b.x + c.x + sinA * b.z;
                a.z = c.z - sinA * b.x + cosA * b.z;
                HuVecCopyXYZ(&cam->eye, a.x, a.y, a.z);
                Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
                Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
                break;
            }
        case TANK_CAM_AROUND: {
                f32 rate;
                f32 rotY;
                f32 sinA;
                f32 cosA;

                if (++cam->timer > 80) {
                    shellShocked_CameraModeSet(no, TANK_CAM_FOLLOW);
                    cam->timer = 0;
                }
                rate = 1.0f - cam->timer * (1.0f / 80.0f);
                rotY = tank->rot.y;
                rotY = (rotY > 270.0f) ? rotY - 270.0f : tank->rot.y + 90.0f;
                sinA = sindf(rotY);
                cosA = cosdf(rotY);
                e.x = cosA * 200.0f;
                e.z = sinA * -200.0f;
                HuVecCopy3F(&d, &tank->pos);
                sinA = sindf(rate * 360.0f);
                cosA = cosdf(rate * 360.0f);
                f.x = cosA * e.x + sinA * e.z;
                f.z = -e.x * sinA + cosA * e.z;
                cam->center.x = d.x;
                cam->center.y = d.y + 100.0f - sindf(rate * 180.0f) * 60.0f;
                cam->center.z = d.z;
                cam->eye.x = cam->center.x + f.x;
                cam->eye.y = d.y + 100.0f + 120.0f - sindf(rate * 180.0f) * 60.0f;
                cam->eye.z = cam->center.z + f.z;
                Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
                Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
                break;
            }
        case TANK_CAM_WINNER: {
                f32 angle;
                f32 sinA;
                f32 cosA;

                angle = tank->rot.y;
                angle = (angle > 270.0f) ? angle - 270.0f : tank->rot.y + 90.0f;
                if (angle > 360.0f) {
                    angle -= 360.0f;
                }
                sinA = sindf(angle);
                cosA = cosdf(angle);
                HuVecCopyXYZ(&cam->center, tank->pos.x, 100.0f, tank->pos.z);
                HuVecCopyXYZ(&cam->eye, cam->center.x - cosA * 200.0f, cam->center.y + 120.0f, sinA * 200.0f + cam->center.z);
                HuVecCopyXYZ(&cam->up, 0.0f, 1.0f, 0.0f);
                shellShocked_CameraModeSet(no, TANK_CAM_WINNER_GROW);
                cam->timer = 0;
                espDispOff(shellShocked_Tanks[cam->no].lifeSpr);
                break;
            }
        case TANK_CAM_WINNER_GROW: {
                f32 rate;
                f32 rotY;
                f32 angle;
                f32 sinA;
                f32 cosA;
                f32 zoom;
                f32 dx1;
                f32 dy1;
                f32 dx2;
                f32 dy2;
                f32 x1;
                f32 y1;
                f32 x2;
                f32 y2;
                s32 winner;
                s32 time;

                time = shellShocked_TimerGet();
                rate = time * (1.0f / 80.0f);
                if (time >= 68) {
                    rate = 67 * (1.0f / 80.0f);
                }
                rotY = tank->rot.y;
                rotY = (rotY > 270.0f) ? rotY - 270.0f : tank->rot.y + 90.0f;
                if (rotY > 360.0f) {
                    rotY -= 360.0f;
                }
                sinA = sindf(rotY);
                cosA = cosdf(rotY);
                h.x = cosA * 200.0f;
                h.z = sinA * -200.0f;
                HuVecCopy3F(&e, &tank->pos);
                angle = rate * 180.0f;
                sinA = sindf(angle);
                cosA = cosdf(angle);
                g.x = cosA * h.x + sinA * h.z;
                g.z = -h.x * sinA + cosA * h.z;
                cam->center.x = e.x;
                cam->center.y = e.y + 100.0f - sindf(angle) * 60.0f;
                cam->center.z = e.z;
                cam->eye.x = cam->center.x + g.x;
                cam->eye.y = e.y + 100.0f + 120.0f - sindf(angle) * 60.0f;
                cam->eye.z = cam->center.z + g.z;
                winner = shellShocked_WinnerGet();
                time = shellShocked_TimerGet();
                if (time < 60.0f) {
                    zoom = time * (1.0f / 60.0f);
                } else {
                    zoom = 1.0f;
                }
                dx1 = shellShocked_WinnerScissors[winner * TANK_MAX + no].x1 - shellShocked_CameraScissors[no].x1;
                dy1 = shellShocked_WinnerScissors[winner * TANK_MAX + no].y1 - shellShocked_CameraScissors[no].y1;
                dx2 = shellShocked_WinnerScissors[winner * TANK_MAX + no].x2 - shellShocked_CameraScissors[no].x2;
                dy2 = shellShocked_WinnerScissors[winner * TANK_MAX + no].y2 - shellShocked_CameraScissors[no].y2;
                x1 = zoom * dx1 + shellShocked_CameraScissors[no].x1;
                y1 = zoom * dy1 + shellShocked_CameraScissors[no].y1;
                x2 = shellShocked_CameraScissors[no].x2 + zoom * dx2;
                y2 = shellShocked_CameraScissors[no].y2 + zoom * dy2;
                ScissorSet(no, x1, y1, x2, y2);
                // the four work variables now hold the viewport scale and translation
                dx1 = LERP(shellShocked_CameraViewports[no].scale.x, shellShocked_WinnerViewport.scale.x, zoom);
                dy1 = LERP(shellShocked_CameraViewports[no].scale.y, shellShocked_WinnerViewport.scale.y, zoom);
                dx2 = LERP(shellShocked_CameraViewports[no].trans.x, shellShocked_WinnerViewport.trans.x, zoom);
                dy2 = LERP(shellShocked_CameraViewports[no].trans.y, shellShocked_WinnerViewport.trans.y, zoom);
                ViewportSet(no, dx1, dy1, shellShocked_CameraViewports[no].scale.z, dx2, dy2, shellShocked_CameraViewports[no].trans.z);
                Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
                Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
                break;
            }
        case 11:
        case TANK_CAM_WINNER_END:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
            break;
        default:
            Hu3DCamSetPerspective(no, cam->fov, cam->near, cam->far);
            Hu3DCamSetPositionOrientation(no, &cam->eye, &cam->center, &cam->up);
            break;
    }
}

// One step of all cameras.
void shellShocked_CameraMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < shellShocked_CameraNum; i++) {
        shellShocked_CameraUpdate(i);
        Hu3DCamUpdateMtx(i);
    }
}

/* sets up the four cameras */
void shellShocked_CameraSetup(omObjData *obj) {
    s32 i;

    shellShocked_StartPlaceShuffle();
    CZoom = 2200.0f;
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 420.0f;
    Center.z = 300.0f;
    shellShocked_CameraNum = TANK_MAX;
    for (i = 0; i < TANK_MAX; i++) {
        TankCam *cam = &shellShocked_Cameras[i];
        f32 x;

        cam->no = i;
        x = (i * 10.0f + -20.0f) * 10.0f;
        HuVecCopyXYZ(&cam->eye, x, 600.0f, 1500.0f);
        HuVecCopyXYZ(&cam->center, x, 0.0f, -200.0f);
        HuVecCopyXYZ(&cam->up, 0.0f, 1.0f, 0.0f);
        cam->fov = 60.0f;
        cam->near = 80.0f;
        cam->far = 8000.0f;
        cam->dist = 200.0f;
        shellShocked_CameraModeSet(cam->no, TANK_CAM_INIT);
        HuVecCopyXYZ(&cam->ofs, 0.0f, 0.0f, 0.0f);
        cam->ofs.y = cam->dist * 0.1f + 100.0f;
        cam->angle = 0.0f;
        cam->timer = 0;
        cam->unk48 = 0;
    }
    for (i = 0; i < TANK_MAX; i++) {
        ScissorSet(i, shellShocked_CameraScissors[i].x1, shellShocked_CameraScissors[i].y1, shellShocked_CameraScissors[i].x2, shellShocked_CameraScissors[i].y2);
        ViewportSet(i, shellShocked_CameraViewports[i].scale.x, shellShocked_CameraViewports[i].scale.y, shellShocked_CameraViewports[i].scale.z, shellShocked_CameraViewports[i].trans.x, shellShocked_CameraViewports[i].trans.y, shellShocked_CameraViewports[i].trans.z);
    }
    shellShocked_CameraMain(NULL);
}

// Sets up the cameras and starts them.
void shellShocked_CameraInit(omObjData *obj) {
    shellShocked_CameraSetup(obj);
    obj->func = shellShocked_CameraMain;
}

/* sets what a camera does */
void shellShocked_CameraModeSet(s32 no, s32 mode) {
    shellShocked_Cameras[no].mode = mode;
}

/* returns whether a camera still shows the start or the end of the game */
s32 shellShocked_CameraDemoCheck(s32 no) {
    s32 mode;

    if (no < 0) {
        mode = shellShocked_Cameras[0].mode;
    } else {
        mode = shellShocked_Cameras[no].mode;
    }
    switch (mode) {
        case TANK_CAM_INIT:
        case 1:
        case TANK_CAM_MIDDLE:
        case TANK_CAM_MIDDLE_TO_TANK:
        case TANK_CAM_AROUND:
        case TANK_CAM_OFFSET:
        case TANK_CAM_WINNER:
        case TANK_CAM_WINNER_GROW:
        case TANK_CAM_WINNER_END:
        case 26:
        case 27:
            return 1;
        default:
            return 0;
    }
}

/* shakes the picture of a player */
void shellShocked_CameraShake(s32 no, s32 x, s32 y) {
    ViewportSet(no, shellShocked_CameraViewports[no].scale.x + x, shellShocked_CameraViewports[no].scale.y + y, shellShocked_CameraViewports[no].scale.z + x, shellShocked_CameraViewports[no].trans.x + y, shellShocked_CameraViewports[no].trans.y, shellShocked_CameraViewports[no].trans.z);
}
