#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "types.h"

typedef struct BobsledStickWork {
    /* 0x00 */ char unk_00[0x74];
    /* 0x74 */ s32 history[6]; // stick x in the upper half, y in the lower half
} BobsledStickWork;
void func_80006F34_7B34(); // called without a prototype: the 0.0f is passed as a double
s32 func_801038C4_192464_BobsledRun(omObjData *obj, f32 x, f32 y, f32 z);
void func_8010AC18_1997B8_BobsledRun(omObjData *obj);
void func_8010AB30_1996D0_BobsledRun(s8 player, Vec *normal);
f32 func_80003910_4510(omObjData *obj, f32 y);
s32 func_80018FF0_19BF0(omObjData *obj);
void func_800192E4_19EE4(omObjData *obj);
f32 func_8002CA14_2D614(s16);

extern s16 *D_8010CA00_19B5A0_BobsledRun;
extern s16 *D_8010CA04_19B5A4_BobsledRun;
extern s16 *D_8010CA08_19B5A8_BobsledRun;
extern s16 D_8010CA0C_19B5AC_BobsledRun;
extern s16 D_8010CA0E_19B5AE_BobsledRun;
extern s16 D_8010CA10_19B5B0_BobsledRun;

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107550_1960F0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_801075C8_196168_BobsledRun);

s32 func_80107720_1962C0_BobsledRun(omObjData *obj) {
    BobsledStickWork *work = obj->data;
    s32 sumX;
    s16 sumY;
    s16 x;
    u8 i;

    sumY = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->history[i] >> 16;
        sumY += work->history[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumY /= 6;
    return (x << 16) | (sumY & 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_801077A4_196344_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107920_1964C0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107C6C_19680C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107CF4_196894_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107E38_1969D8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80107EA4_196A44_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010982C_1983CC_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80109D94_198934_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_80109F78_198B18_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010A3AC_198F4C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010A648_1991E8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010A840_1993E0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010AB30_1996D0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1960F0", func_8010AC18_1997B8_BobsledRun);

void func_8010ADD8_199978_BobsledRun(omObjData *obj, Vec *normal) {
    MgPlayerData *work = obj->data;
    f32 rotX = -(func_800B75A8_B81A8(normal->y, normal->z) - 90.0f);
    f32 rotZ = func_800B75A8_B81A8(normal->y, normal->x) - 90.0f;
    f32 curX = work->unk9C;
    f32 curZ = work->unkA4;

    if (curX < rotX) {
        work->unk9C += 0.8f;
        if (work->unk9C > rotX) {
            work->unk9C = rotX;
        }
    } else if (curX > rotX) {
        work->unk9C -= 0.8f;
        if (work->unk9C < rotX) {
            work->unk9C = rotX;
        }
    }
    if (curZ < rotZ) {
        work->unkA4 += 0.8f;
        if (work->unkA4 > rotZ) {
            work->unkA4 = rotZ;
        }
    } else if (curZ > rotZ) {
        work->unkA4 -= 0.8f;
        if (work->unkA4 < rotZ) {
            work->unkA4 = rotZ;
        }
    }
    obj->rot.x = work->unk9C;
    obj->rot.z = work->unkA4;
}

f32 func_8010AF5C_199AFC_BobsledRun(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    Vec *normal = NULL;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    MgObjWork *standing;
    s16 (*verts)[3];
    s16 *face;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    s16 model;

    work->unk53 = work->unk54 = index;
    speed = work->unk40 * work->unkB4;
    nx = x + func_800B83C0_B8FC0(angle) * speed + D_800F94A0_FA0A0;
    nz = z + func_800B7890_B8490(angle) * speed + D_80101308_101F08;
    ceiling = top = -65536.0f;
    if (func_801038C4_192464_BobsledRun(obj, nx, y, nz) != 2) {
        func_8010AC18_1997B8_BobsledRun(obj);
        speed = work->unk40;
        nx = x + func_800B83C0_B8FC0(angle) * speed;
        nz = z + func_800B7890_B8490(angle) * speed;
        pos[0] = nx + D_800F94A0_FA0A0;
        pos[1] = y + work->unk48;
        pos[2] = nz + D_80101308_101F08;
        pos[3] = work->unk48;
        func_80006F34_7B34(obj, pos, 0.0f);
        func_8010AC18_1997B8_BobsledRun(obj);
        if (!(work->unk00[D_800BF794_C0394] & 1)) {
            floor = D_800FC7B0_FD3B0[D_800BF794_C0394]->data;
            if (floor->flags & 0x1A) {
                if (func_8000DC10_E810((Vec *)pos, floor) == 1) {
                    height = floor->unk14;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = D_800BF794_C0394;
                        if (top > ceiling && ceiling < y + 50.0f) {
                            ceiling = top;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = D_800FC7B0_FD3B0[D_800BF794_C0394]->model[0];
                verts = D_800FC834_FD434[model].hmf->unk50;
                func_8002F2C4_2FEC4(model, D_800F9D30_FA930, func_80005110_5D10, pos);
                face = func_8002F848_30448(D_800F9D30_FA930);
                while (face != NULL) {
                    height = func_8002DBA4_2E7A4(nx, y, nz, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = D_800BF794_C0394;
                    }
                    if (height > ceiling && height < y + 150.0f) {
                        ceiling = height;
                        D_8010CA0C_19B5AC_BobsledRun = face[1];
                        D_8010CA0E_19B5AE_BobsledRun = face[2];
                        D_8010CA10_19B5B0_BobsledRun = face[3];
                        D_8010CA00_19B5A0_BobsledRun = verts[D_8010CA0C_19B5AC_BobsledRun];
                        D_8010CA04_19B5A4_BobsledRun = verts[D_8010CA0E_19B5AE_BobsledRun];
                        D_8010CA08_19B5A8_BobsledRun = verts[D_8010CA10_19B5B0_BobsledRun];
                        func_8002DA3C_2E63C(D_8010CA00_19B5A0_BobsledRun, D_8010CA04_19B5A4_BobsledRun, D_8010CA08_19B5A8_BobsledRun, &faceNormal);
                        normal = &faceNormal;
                    }
                    face = func_8002F848_30448(D_800F9D30_FA930);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = func_800023CC_2FCC(obj, nx + D_800F94A0_FA0A0, y, nz + D_80101308_101F08, &wallNormal);
        if (height > top && height < y + 50.0f) {
            index = D_800BF798_C0398;
            top = height;
        } else {
            if (height < y + 150.0f && height > y + 50.0f) {
                top = 65536.0f;
            }
            work->unk53 = -1;
        }
        if (height > ceiling && height < y + 50.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top > y - 50.0f && top < y + 50.0f) {
            if (index != -1) {
                work->unk53 = index;
            }
            y = top;
            work->unk38 = 1000.0f;
        } else {
            work->unk38 = D_800BF7A4_C03A4 * 0.1f;
            work->unk53 = -1;
            func_8007959C_7A19C(0x1FA);
            return 65536.0f;
        }
    } else {
        pos[0] = nx + D_800F94A0_FA0A0;
        pos[1] = y;
        pos[2] = nz + D_80101308_101F08;
        pos[3] = work->unk48;
        func_80006F34_7B34(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        func_800298A4_2A4A4(obj->model[1], 4, 4);
    }
    if (work->unk53 >= 0) {
        standing = D_800FC7B0_FD3B0[work->unk53]->data;
        work->unk90 = normal->x * standing->unk10;
        work->unk94 = normal->y;
        work->unk98 = normal->z * standing->unk10;
        func_8010ADD8_199978_BobsledRun(obj, normal);
        func_8010AB30_1996D0_BobsledRun(work->unk59, normal);
    } else {
        work->unk90 = work->unk94 = work->unk98 = 0.0f;
        work->unk9C = work->unkA4 = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

f32 func_8010B630_19A1D0_BobsledRun(omObjData *obj, f32 x, f32 y, f32 z) {
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 scale;
    s16 model;

    work->unk53 = work->unk54 = -1;
    speed = work->unk40 * work->unk4C;
    nx = x + func_800B83C0_B8FC0(work->unk3C) * speed + D_800F94A0_FA0A0;
    nz = z + func_800B7890_B8490(work->unk3C) * speed + D_80101308_101F08;
    top = ceiling = -65536.0f;
    if (func_801038C4_192464_BobsledRun(obj, nx, y, nz) != 2) {
        func_8010AC18_1997B8_BobsledRun(obj);
        speed = work->unk40;
        nx = x + func_800B83C0_B8FC0(work->unk3C) * speed;
        nz = z + func_800B7890_B8490(work->unk3C) * speed;
        pos[0] = nx + D_800F94A0_FA0A0;
        pos[1] = y;
        pos[2] = nz + D_80101308_101F08;
        pos[3] = work->unk48;
        func_80006F34_7B34(obj, pos, 0.0f);
        func_8010AC18_1997B8_BobsledRun(obj);
        pos[0] = nx + D_800F94A0_FA0A0;
        pos[1] = y;
        pos[2] = nz + D_80101308_101F08;
        if (!(work->unk00[D_800BF794_C0394] & 1)) {
            floor = D_800FC7B0_FD3B0[D_800BF794_C0394]->data;
            if (floor->flags & 0x1A) {
                if (func_8000DC10_E810((Vec *)pos, floor) == 1) {
                    height = floor->unk14;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        D_800BF798_C0398 = D_800BF794_C0394;
                        if (top > ceiling && ceiling < y + 35.0f) {
                            ceiling = top;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = D_800FC7B0_FD3B0[D_800BF794_C0394]->model[0];
                verts = D_800FC834_FD434[model].hmf->unk50;
                func_8002F2C4_2FEC4(model, D_800F9D30_FA930, func_80005110_5D10, pos);
                face = func_8002F848_30448(D_800F9D30_FA930);
                while (face != NULL) {
                    height = func_8002DBA4_2E7A4(nx + D_800F94A0_FA0A0, y, nz + D_80101308_101F08, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        D_800BF798_C0398 = D_800BF794_C0394;
                    }
                    if (height > ceiling && ceiling < y + 35.0f) {
                        ceiling = height;
                        func_8002DA3C_2E63C(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = func_8002F848_30448(D_800F9D30_FA930);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = func_800023CC_2FCC(obj, nx + D_800F94A0_FA0A0, y, nz + D_80101308_101F08, &wallNormal);
        if (height > top && height < y + 150.0f) {
            top = height;
        } else {
            work->unk53 = -1;
        }
        if (height > ceiling && height < y + 150.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top == -65536.0f) {
            ceiling = -65536.0f;
            work->unk4C = 0.5f;
            if (work->unk38 < 0.0f) {
                work->unk38 = 0.0f;
            }
            work->unk53 = -1;
        } else if (top > y) {
            work->unk53 = D_800BF798_C0398;
            y = func_80003910_4510(obj, top);
            work->unk38 = 1000.0f;
            work->unk50 &= ~8;
        } else {
            work->unk53 = -1;
        }
    } else {
        pos[0] = nx + D_800F94A0_FA0A0;
        pos[1] = y;
        pos[2] = nz + D_80101308_101F08;
        pos[3] = work->unk48;
        func_80006F34_7B34(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        if (ceiling != -65536.0f) {
            func_80029714_2A314(obj->model[1], nx, ceiling, nz);
            ceiling = y - ceiling;
            if (ceiling > 200.0f) {
                scale = 1.5f;
            } else {
                scale = 2.0f - __builtin_fabsf(ceiling) / 2000.0f;
            }
            func_800297E8_2A3E8(obj->model[1], scale, scale, scale);
            func_8003C984_3D584(obj->model[1], normal);
            func_800298A4_2A4A4(obj->model[1], 4, 0);
        } else {
            func_800298A4_2A4A4(obj->model[1], 4, 4);
        }
    }
    work->unk90 = work->unk94 = work->unk98 = 0.0f;
    return y;
}

void func_8010BD18_19A8B8_BobsledRun(omObjData *obj, s16 player) {
    u16 model = obj->model[0];
    MgPlayerData *work = obj->data;
    MinigameTimerC *timer;
    f32 frame;
    s16 motion;
    s32 attr;
    u16 interp;
    s16 chr;
    MgPlayerMotion *entry;

    if (work->unkD6 != 0) {
        chr = gPlayers[player].character;
        attr = 0;
        if (work->unkD2 != 0) {
            timer = &work->timer;
            if (timer->unk00 & 4) {
                motion = obj->motion[timer->unk02] & 0x3FFF;
                work->unkB8 = func_8002CA14_2D614(motion);
                interp = work->unkB8 / 5.0f;
            } else {
                motion = func_80029E14_2AA14(obj->motion[timer->unk02] & 0x3FFF);
                work->unkB8 = func_80029D0C_2A90C(obj->motion[timer->unk02] & 0x3FFF);
                interp = work->unkB8 / 5.0f;
            }
            if (timer->unk00 & 1) {
                attr = 2;
            }
            if (timer->unk06 >= 0) {
                func_80025554_26154((u8)work->unk5A, (u8)work->unk5B, chr, timer->unk06);
            }
            func_80029BF0_2A7F0(model, motion, 0, interp, attr);
            func_80029FBC_2ABBC(model, timer->unk0C);
            if (work->unk50 & 0x100) {
                func_800192E4_19EE4(obj);
            }
        }
        work->unkD6 = 0;
    } else {
        entry = &work->unkE8[(u16)func_80018FF0_19BF0(obj)];
        if (entry->unk00 & 1) {
            return;
        }
        frame = func_80029E3C_2AA3C(model);
        if (frame == -1.0f) {
            frame = func_80029CE4_2A8E4(model);
        }
        if (frame >= work->unkB8) {
            work->unkD0++;
            if (work->unkD2 <= work->unkD0) {
                work->unkD2 = 0;
                work->unkD0 = 0xFFFF;
            }
        }
    }
}
