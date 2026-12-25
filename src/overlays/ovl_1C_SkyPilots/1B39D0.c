/*
 * Sky Pilots: the start, the end and the computer players.
 * Counts down, moves the planes and cameras before the start and after the goal, and gives the stick of the pilot and
 * the wingman when the computer plays them.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "math.h"
#include "overlays/ovl_1C.h"
#include "libfuncs.h"

/* start the race */
extern s32 skyPilots_IntroCameraTimer;
extern s32 skyPilots_WinCameraTimer;
extern f32 skyPilots_WinCameraTurn;
extern f32 skyPilots_WaitStickAngle[2];
extern f32 skyPilots_WinStickAngle[2];
extern f32 skyPilots_PilotStickAngle[2];
extern f32 skyPilots_WingmanStickAngle[2];
extern f32 skyPilots_IntroRotY[2];
extern f32 skyPilots_IntroRotX[2];
extern f32 skyPilots_IntroZoom[2];
extern f32 skyPilots_WinCameraStart;
extern f32 skyPilots_WinCameraZoom;

// Lets both planes fly.
void skyPilots_PlanesStart(void) {
    omObjData *obj = skyPilots_PlaneObjs[0];

    obj->func = skyPilots_PlaneMain;
    obj = skyPilots_PlaneObjs[1];
    obj->func = skyPilots_PlaneMain;
}

/* camera flight before the start */
void skyPilots_IntroCameraMain(omObjData *obj) {
    Plane *plane = obj->data;
    s32 no = plane->no;

    if (skyPilots_IntroCameraTimer < 90) {
        CRotM[no].y = plane->rotY;
        skyPilots_IntroRotY[no] = plane->rotY;
        CRotM[no].x = skyPilots_IntroRotX[no] = -1.0f;
        skyPilots_IntroZoom[no] = 320.0f;
    } else if (skyPilots_IntroCameraTimer < 270) {
        CRotM[no].y = skyPilots_IntroRotY[no];
        skyPilots_IntroRotY[no] += 2.0f;
        CRotM[no].x = skyPilots_IntroRotX[no];
        skyPilots_IntroRotX[no] -= 0.1f;
        skyPilots_IntroZoom[no] += 2.0f;
    }
    CenterM[no].x = obj->trans.x;
    CenterM[no].y = obj->trans.y - (CRotM[no].x * 5.0f - 20.0f);
    CenterM[no].z = obj->trans.z;
    CZoomM[no] = plane->speed * 5.0f + skyPilots_IntroZoom[no];
    skyPilots_IntroCameraTimer++;
}

/* camera flight around the winner */
void skyPilots_WinCameraMain(omObjData *obj) {
    Plane *plane = obj->data;
    s32 no = plane->no;

    if (skyPilots_WinCameraTimer == 0) {
        skyPilots_WinCameraStart = CRotM[no].y;
        skyPilots_WinCameraZoom = CZoomM[no];
    }
    if (skyPilots_WinCameraTimer < 180) {
        skyPilots_WinCameraTurn += 2.0f;
        skyPilots_WinCameraZoom -= 10.0f;
        if (skyPilots_WinCameraZoom < 400.0f) {
            skyPilots_WinCameraZoom = 400.0f;
        }
    }
    CRotM[no].y = skyPilots_WinCameraStart + skyPilots_WinCameraTurn;
    CenterM[no].x = obj->trans.x;
    CenterM[no].y = obj->trans.y - (CRotM[no].x * 5.0f - 20.0f);
    CenterM[no].z = obj->trans.z;
    CZoomM[no] = skyPilots_WinCameraZoom;
    skyPilots_WinCameraTimer++;
}

/* a plane before the start */
void skyPilots_PlaneWaitMain(omObjData *obj) {
    Plane *plane = obj->data;
    s32 no = plane->no;

    plane->stickX = -8;
    plane->stickY = 0;
    plane->partnerStickY = sindf(skyPilots_WaitStickAngle[no]) * 60.0f;
    skyPilots_WaitStickAngle[no] = HuAngleWrap(skyPilots_WaitStickAngle[no] + 12.0f);
    skyPilots_PlaneMain(obj);
    skyPilots_IntroCameraMain(obj);
}

/* a plane that has won */
void skyPilots_PlaneWinMain(omObjData *obj) {
    Plane *plane = obj->data;
    s32 no = plane->no;
    f32 x = sindf(plane->rotY) * 100.0f + obj->trans.x;
    f32 z = cosdf(plane->rotY) * 100.0f + obj->trans.z;
    f32 stick = (COURSE_RADIUS - kmc_sqrtf(x * x + z * z)) * 0.1f;

    if (stick > 64.0f) {
        stick = 64.0f;
    }
    if (stick < -64.0f) {
        stick = -64.0f;
    }
    if (fabs(stick) > 50.0) {
        plane->stickX = stick;
    }
    plane->partnerStickY = sindf(skyPilots_WinStickAngle[no]) * 60.0f;
    skyPilots_WinStickAngle[no] = HuAngleWrap(skyPilots_WinStickAngle[no] + 10.0f);
    skyPilots_PlaneMain(obj);
    skyPilots_WinCameraMain(obj);
}

/* computer player that steers */
void skyPilots_PilotCom(omObjData *obj) {
    Plane *plane = obj->data;
    s32 player;
    s32 level;
    s32 i;
    f32 angle;
    f32 x;
    f32 z;
    f32 stick;

    if (gPlayers[plane->player].flags & PLAYER_IS_CPU) {
        player = plane->player;
        plane->stickX = 0;
        plane->stickY = 0;
        level = gPlayers[player].cpu_difficulty;
        if (!(gPlayers[plane->partner].flags & PLAYER_IS_CPU)) {
            level++;
            if (level > 3) {
                level = 3;
            }
        }
        switch (level) {
            case 0:
            case 1:
                break;
            case 2:
            case 3:
                angle = skyPilots_PlaneAngle[plane->no];
                for (i = 0; i < 4; i++) {
                    if (skyPilots_CannonPlaces[i].angle - 18.0f < angle &&
                        angle < skyPilots_CannonPlaces[i].angle) {
                        plane->stickY = sindf(skyPilots_PilotStickAngle[player]) * 70.0f;
                        skyPilots_PilotStickAngle[player] = HuAngleWrap(skyPilots_PilotStickAngle[player] + 1.0f);
                        break;
                    }
                }
                if (plane->stickY == 0) {
                    if (obj->trans.y > 100.0f) {
                        plane->stickY = 60;
                    }
                    if (obj->trans.y < -100.0f) {
                        plane->stickY = -60;
                    }
                }
                break;
        }
        x = obj->trans.x;
        z = obj->trans.z;
        stick = (COURSE_RADIUS - kmc_sqrtf(x * x + z * z)) * 0.1f;
        if (stick > 64.0f) {
            stick = 64.0f;
        }
        if (stick < -64.0f) {
            stick = -64.0f;
        }
        plane->stickX = stick;
    }
}

/* computer player that moves the wings */
void skyPilots_WingmanCom(omObjData *obj) {
    Plane *plane = obj->data;
    s32 player = plane->partner;
    s32 level;
    f32 step;
    f32 stick;

    if (gPlayers[player].flags & PLAYER_IS_CPU) {
        level = gPlayers[player].cpu_difficulty;
        if (!(gPlayers[plane->player].flags & PLAYER_IS_CPU)) {
            level++;
            if (level > 3) {
                level = 3;
            }
        }
        switch (level) {
            case 0:
                stick = 70.0f;
                step = rand8() / 32;
                break;
            case 1:
                stick = 70.0f;
                step = rand8() / 34;
                break;
            case 2:
                stick = 65.0f;
                step = rand8() / 36;
                break;
            case 3:
                stick = 60.0f;
                step = rand8() / 37;
                break;
        }
        step += 12.0f;
        plane->partnerStickY = sindf(skyPilots_WingmanStickAngle[player]) * stick;
        skyPilots_WingmanStickAngle[player] = HuAngleWrap(step + skyPilots_WingmanStickAngle[player]);
    }
}
