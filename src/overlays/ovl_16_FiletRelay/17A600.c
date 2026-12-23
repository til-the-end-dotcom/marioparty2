#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"
#include "game/audio.h"
#include "game/mgobj.h"
#include "game/data.h"
#include "game/esprite.h"
#include "engine/mallocblock.h"

typedef struct RelaySetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s32 file;
    /* 0x20 */ s32 attr;
    /* 0x24 */ u16 flags;
    /* 0x26 */ u16 func;
} RelaySetup; // sizeof 0x28

typedef struct RelayMotion {
    /* 0x00 */ f32 length;
    /* 0x04 */ s16 time;
} RelayMotion;

typedef struct RelayObjWork {
    /* 0x00 */ s32 motion;
    /* 0x04 */ RelayMotion motions[3];
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec speed;
    /* 0x34 */ Vec accel;
    /* 0x40 */ s16 step;
    /* 0x42 */ s16 timer;
    /* 0x44 */ s16 wait;
    /* 0x46 */ s16 no;
    /* 0x48 */ f32 angle;
    /* 0x4C */ s32 unk4C[3];
} RelayObjWork; // sizeof 0x58

typedef struct RelayMotionSetup {
    /* 0x00 */ s32 file;
    /* 0x04 */ s16 time;
} RelayMotionSetup;

typedef struct RelaySpriteSetup {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s32 file;
    /* 0x08 */ s32 dispOn;
    /* 0x0C */ u16 prio;
} RelaySpriteSetup; // sizeof 0x10

typedef struct RelayHit {
    /* 0x00 */ Vec from;
    /* 0x0C */ Vec to;
    /* 0x18 */ Vec normal;
    /* 0x24 */ Vec pos;
} RelayHit;

typedef struct RelayFace {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 index[4];
} RelayFace;

typedef struct RelayVertex {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} RelayVertex;

#define ABS(x) (((x) < 0.0f) ? -(x) : (x))

#define MODEL(id) D_800FC834_FD434[id]

#define OBJ_WORK(no) ((RelayObjWork *)D_80109670_181420_FiletRelay[0][no]->data)

extern s16 D_80109678_181428_FiletRelay[];

s32 func_80102CFC_17AAAC_FiletRelay(RelayHit *hit, void *func);
void func_8002F290_2FE90(void *, s32);
void func_80103A30_17B7E0_FiletRelay(void);
void func_80103CF0_17BAA0_FiletRelay(void);

extern RelaySetup D_80108C70_180A20_FiletRelay[];
extern RelaySpriteSetup D_80109120_180ED0_FiletRelay[];
extern RelayMotionSetup D_80109130_180EE0_FiletRelay[];
extern omObjFunc D_80109148_180EF8_FiletRelay[];
extern omObjData **D_80109670_181420_FiletRelay[];
extern s16 D_80109674_181424_FiletRelay[];
void func_800B33E0_B3FE0(Vec *vec);
void func_800B3530_B4130(Vec *out, Vec *a, Vec *b);
void func_800B3270_B3E70(Vec *out, Vec *a, f32 scalar, Vec *b);
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y);
void func_8002F1A4_2FDA4(void);
f32 func_8002CA14_2D614(s16 motion);
void func_800795D8_7A1D8(s16 index, s8 pan);
u8 func_80108990_180740_FiletRelay(void);
void func_80108714_1804C4_FiletRelay(s32 no, Vec *center);
void func_80108BCC_18097C_FiletRelay(void);
void func_801080E0_17FE90_FiletRelay(Vec *vec);
s32 func_80104034_17BDE4_FiletRelay(RelayHit *hit);
s32 func_80104054_17BE04_FiletRelay(RelayHit *hit);
s32 func_80102CD8_17AA88_FiletRelay(void *arg0, u16 *face);
s32 func_80102CEC_17AA9C_FiletRelay(void *arg0, u16 *face);

void func_80102850_17A600_FiletRelay(Vec *normal, Vec *a, Vec *b, Vec *c) {
    Vec ab;
    Vec ac;

    func_800B3200_B3E00(&ab, b, a);
    func_800B3200_B3E00(&ac, c, a);
    func_800B3530_B4130(normal, &ab, &ac);
    if (func_800B33B0_B3FB0(normal) > 1e-5f) {
        func_800B33E0_B3FE0(normal);
    }
}

s32 func_801028F4_17A6A4_FiletRelay(s32 num, Vec *points, Vec *normal, Vec *pos) {
    Vec prev;
    Vec cur;
    Vec first;
    Vec cross;
    f32 dot;
    f32 sign;
    Vec *point = points;
    s32 i;

    func_800B3200_B3E00(&first, point++, pos);
    func_800B3200_B3E00(&cur, point++, pos);
    func_800B3530_B4130(&cross, &first, &cur);
    dot = func_800B3500_B4100(&cross, normal);
    if (dot == 0.0f) {
        return TRUE;
    }
    sign = (dot < 0.0f) ? -1.0f : 1.0f;
    for (i = 1; i < num - 1; i++) {
        func_800B3170_B3D70(&prev, &cur);
        func_800B3200_B3E00(&cur, point++, pos);
        func_800B3530_B4130(&cross, &prev, &cur);
        dot = func_800B3500_B4100(&cross, normal);
        if (dot == 0.0f) {
            return TRUE;
        }
        if (dot * sign < 0.0f) {
            return FALSE;
        }
    }
    func_800B3530_B4130(&cross, &cur, &first);
    if (func_800B3500_B4100(&cross, normal) * sign < 0.0f) {
        return FALSE;
    }
    return TRUE;
}

s32 func_80102AD4_17A884_FiletRelay(RelayHit *hit, RelayVertex *vertices, RelayFace *face) {
    Vec points[4];
    Vec line;
    Vec offset;
    s32 result = FALSE;
    s32 num = (face->flags >> 14) + 2;
    f32 div;
    f32 dist;
    f32 rate;
    RelayVertex *vertex;
    s32 i;

    HANG_IF(num < 3);
    for (i = 0; i < num; i++) {
        vertex = &vertices[face->index[i]];
        func_800B3160_B3D60(&points[i], vertex->x, vertex->y, vertex->z);
    }
    func_80102850_17A600_FiletRelay(&hit->normal, &points[0], &points[1], &points[2]);
    func_800B3200_B3E00(&line, &hit->to, &hit->from);
    func_800B3200_B3E00(&offset, &hit->from, &points[0]);
    div = func_800B3500_B4100(&line, &hit->normal);
    dist = func_800B3500_B4100(&offset, &hit->normal);
    if (div != 0.0f) {
        rate = -dist / div;
        if (rate >= 0.0f && rate <= 1.0f) {
            func_800B3270_B3E70(&hit->pos, &hit->from, rate, &line);
            result = func_801028F4_17A6A4_FiletRelay(num, points, &hit->normal, &hit->pos);
        }
    }
    return result;
}

s32 func_80102CD8_17AA88_FiletRelay(void *arg0, u16 *face) {
    s32 type = face[-1] & 0x3F00;

    return type > 0x200;
}

s32 func_80102CEC_17AA9C_FiletRelay(void *arg0, u16 *face) {
    s32 type = face[-1] & 0x3F00;

    return type <= 0x200;
}

s32 func_80102CFC_17AAAC_FiletRelay(RelayHit *hit, void *func) {
    f32 pos[3];
    Vec hitPos;
    Vec hitNormal;
    RelayVertex *vertices;
    RelayFace *face;
    f32 min = 100001.0f;
    f32 dist;
    s32 i;

    pos[0] = hit->to.x;
    pos[1] = hit->to.y;
    pos[2] = hit->to.z;
    for (i = 0; i < 30; i++) {
        if (D_80108C70_180A20_FiletRelay[i].flags & 1) {
            func_8002F2C4_2FEC4(D_80109670_181420_FiletRelay[0][i]->model[0], D_80109678_181428_FiletRelay, func, pos);
            vertices = (RelayVertex *)MODEL(D_80109670_181420_FiletRelay[0][i]->model[0]).hmf->unk50;
            face = (RelayFace *)func_8002F848_30448(D_80109678_181428_FiletRelay);
            while (face != NULL) {
                if (func_80102AD4_17A884_FiletRelay(hit, vertices, face)) {
                    dist = func_800B34B0_B40B0(&hit->from, &hit->pos);
                    if (dist < min) {
                        min = dist;
                        func_800B3170_B3D70(&hitPos, &hit->pos);
                        func_800B3170_B3D70(&hitNormal, &hit->normal);
                    }
                }
                face = (RelayFace *)func_8002F848_30448(D_80109678_181428_FiletRelay);
            }
        }
    }
    if (min > 100000.0f) {
        return FALSE;
    }
    func_800B3170_B3D70(&hit->pos, &hitPos);
    func_800B3170_B3D70(&hit->normal, &hitNormal);
    return TRUE;
}

void func_80102EB4_17AC64_FiletRelay(omObjData *obj, s32 motion, f32 speed) {
    RelayObjWork *work = obj->data;

    if (work->motion != motion) {
        func_80029FE4_2ABE4(obj->model[0], 1.0f);
        if (work->motions[motion].time < 0) {
            func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 0);
        } else {
            func_80029BF0_2A7F0(obj->model[0], obj->motion[motion], 0, 5, 2);
            func_80029FBC_2ABBC(obj->model[0], work->motions[motion].time);
        }
        func_80029FE4_2ABE4(obj->model[0], speed);
        work->motion = motion;
    }
}

s32 func_80102FC0_17AD70_FiletRelay(omObjData *obj) {
    RelayObjWork *work = obj->data;
    s32 time;

    if (work->motions[work->motion].time < 0) {
        time = func_80029E3C_2AA3C(obj->model[0]);
        if (time == -1) {
            time = func_80029CE4_2A8E4(obj->model[0]);
        }
        if (time >= work->motions[work->motion].length) {
            work->motion = -1;
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_8010307C_17AE2C_FiletRelay(s32 no) {
    return OBJ_WORK(no)->step;
}

void func_8010309C_17AE4C_FiletRelay(s32 no) {
    omObjData *obj = D_80109670_181420_FiletRelay[0][no];
    RelayObjWork *work = obj->data;

    if (work->step == 0) {
        func_800B3170_B3D70(&work->pos, &D_80108C70_180A20_FiletRelay[no].pos);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        func_800B3160_B3D60(&work->accel, 0.0f, 0.0f, 0.0f);
        work->wait ^= 1;
        if (work->wait == 0) {
            func_800B3160_B3D60(&work->speed, 13.0f / 3.0f, 10.0f, 0.0f);
        } else {
            func_800B3160_B3D60(&work->speed, 2.8f, 10.0f, 0.0f);
        }
        if (work->timer == 1) {
            work->speed.x = -work->speed.x;
        }
        work->step = 1;
    }
}

void func_8010317C_17AF2C_FiletRelay(omObjData *obj) {
    RelayObjWork *work = obj->data;
    Vec center;
    s32 volume;
    s32 i;

    switch (work->step) {
        case 1:
            func_800B3240_B3E40(&work->speed, 0.992f, &work->speed);
            func_800B3160_B3D60(&work->accel, 0.0f, -0.45f, 0.0f);
            func_800B31C0_B3DC0(&work->speed, &work->speed, &work->accel);
            func_800B31C0_B3DC0(&work->pos, &work->pos, &work->speed);
            if (work->pos.y < -100.0f) {
                if (func_80108990_180740_FiletRelay() == 2) {
                    for (i = 0; i < 2; i++) {
                        func_80108714_1804C4_FiletRelay(i, &center);
                        volume = (s32)ABS(center.z - work->pos.z) / 3 - 50;
                        if (volume < 127) {
                            if (volume < 0) {
                                volume = 0;
                            }
                            func_800795D8_7A1D8(func_8007959C_7A19C(0x1D5), 127 - volume);
                        }
                    }
                }
                func_800B3160_B3D60(&work->speed, 0.0f, 0.0f, 0.0f);
                work->step = 2;
            }
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            break;
        case 2:
            func_800B3240_B3E40(&work->speed, 0.992f, &work->speed);
            func_800B3160_B3D60(&work->accel, 0.0f, -0.45f * 0.1f, 0.0f);
            func_800B31C0_B3DC0(&work->speed, &work->speed, &work->accel);
            func_800B31C0_B3DC0(&work->pos, &work->pos, &work->speed);
            if (work->pos.y < -150.0f) {
                work->step = 0;
            }
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            break;
    }
}

void func_801033D8_17B188_FiletRelay(omObjData *obj) {
    RelayObjWork *work = obj->data;

    switch (work->step) {
        case 0:
            work->wait = rand8() % 30 + 60;
            work->step++;
        case 1:
            if (work->timer++ > work->wait && func_8010307C_17AE2C_FiletRelay(work->no) == 0) {
                work->step++;
            }
            break;
        case 2:
            func_80102EB4_17AC64_FiletRelay(obj, 1, 0.5f);
            work->step++;
            break;
        case 3:
            if (func_80102FC0_17AD70_FiletRelay(obj)) {
                work->step++;
            }
            break;
        case 4:
            func_80102EB4_17AC64_FiletRelay(obj, 2, 0.5f);
            work->timer = 0;
            work->step++;
            break;
        case 5:
            if (func_80102FC0_17AD70_FiletRelay(obj)) {
                func_80102EB4_17AC64_FiletRelay(obj, 0, 0.5f);
                work->timer = 0;
                work->step = 0;
            }
            if (++work->timer == 10) {
                func_8010309C_17AE4C_FiletRelay(work->no);
            }
            break;
    }
}

void func_8010354C_17B2FC_FiletRelay(omObjData *obj) {
    RelayObjWork *work = obj->data;

    switch (work->step) {
        case 0:
            break;
        case 1:
            func_8007959C_7A19C(0x1D6);
            work->speed.y = rand8() % 10 * 0.1f + 5.6f;
            work->pos.y = obj->trans.y;
            work->wait = rand8() % 15;
            work->step++;
            break;
        case 2:
            if (work->timer++ > work->wait) {
                work->step++;
            }
            break;
        case 3:
            work->speed.y += -0.6f;
            work->pos.y += work->speed.y;
            if (work->pos.y < -95.0f) {
                work->speed.y = -work->speed.y;
                work->pos.y = -95.0f;
            }
            obj->trans.y = work->pos.y;
            break;
    }
}

void func_801036E8_17B498_FiletRelay(omObjData *obj) {
    RelayObjWork *work = obj->data;
    Vec center;
    f32 x;
    f32 z;
    f32 scale;

    work->angle += 10.0f;
    if (work->angle > 360.0f) {
        work->angle -= 360.0f;
    }
    work->speed.x = func_800B83C0_B8FC0(work->angle) * 0.3f;
    work->speed.y += -0.05f;
    work->speed.z -= -0.05f;
    func_800B31C0_B3DC0(&work->pos, &work->pos, &work->speed);
    if (work->pos.y < -150.0f) {
        func_80108714_1804C4_FiletRelay(rand8() & 1, &center);
        z = center.z - rand8() % 30 * 10 - 200.0f;
        if (z < -1150.0f) {
            z -= 550.0f;
        }
        x = 250 - rand8() % 25 * 20;
        func_800B3160_B3D60(&work->pos, x, rand8() % 100 + -20.0f, z);
        func_800B3240_B3E40(&work->speed, 0.5f, &work->speed);
        scale = rand8() % 100 * 0.005f + 1.5f;
        work->angle = rand8() % 36 * 10.0f;
        omSetSca(obj, scale, scale, scale);
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

void func_80103A30_17B7E0_FiletRelay(void) {
    omObjData *obj;
    RelayObjWork *work;
    s32 motionNum;
    s32 i;
    s32 j;

    func_80076BD0_777D0(1, 30);
    D_80109670_181420_FiletRelay[0] = func_80076D80_77980(1);
    for (i = 0; i < 30; i++) {
        if (i == 5 || i == 6 || i == 7 || i == 8) {
            motionNum = 3;
        } else {
            motionNum = 0;
        }
        obj = omAddObj(2, 1, motionNum, 1, D_80109148_180EF8_FiletRelay[D_80108C70_180A20_FiletRelay[i].func]);
        obj->model[0] = func_80018A30_19630(D_80108C70_180A20_FiletRelay[i].file, D_80108C70_180A20_FiletRelay[i].attr);
        omSetTra(obj, D_80108C70_180A20_FiletRelay[i].pos.x, D_80108C70_180A20_FiletRelay[i].pos.y, D_80108C70_180A20_FiletRelay[i].pos.z);
        omSetRot(obj, D_80108C70_180A20_FiletRelay[i].rot.x, D_80108C70_180A20_FiletRelay[i].rot.y, D_80108C70_180A20_FiletRelay[i].rot.z);
        omSetSca(obj, D_80108C70_180A20_FiletRelay[i].scale, D_80108C70_180A20_FiletRelay[i].scale, D_80108C70_180A20_FiletRelay[i].scale);
        work = func_80027154_27D54(sizeof(RelayObjWork), 0x7918);
        HANG_IF(work == NULL);
        func_800B0EF0_B1AF0(work, 0, sizeof(RelayObjWork));
        D_80109670_181420_FiletRelay[0][i]->data = work;
        D_80109670_181420_FiletRelay[0][i] = obj;
        if (i == 1 || i == 3) {
            work->timer = 1;
        } else if (i == 2 || i == 4) {
            work->wait = 1;
        }
        if (motionNum == 3) {
            for (j = 0; j < 3; j++) {
                obj->motion[j] = func_8002C8B8_2D4B8(DataRead(D_80109130_180EE0_FiletRelay[j].file), 0x18);
                HANG_IF(obj->motion[j] < 0);
                work->motions[j].length = func_8002CA14_2D614(obj->motion[j]);
                work->motions[j].time = D_80109130_180EE0_FiletRelay[j].time;
            }
            work->no = i - 4;
            func_80102EB4_17AC64_FiletRelay(obj, 0, 0.5f);
        }
    }
}

void func_80103CF0_17BAA0_FiletRelay(void) {
    s16 id;
    s32 i;

    for (i = 0; i < 1; i++) {
        id = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(D_80109120_180ED0_FiletRelay[i].file), 0, 0);
        HANG_IF(id == -1);
        espPosSet(id, D_80109120_180ED0_FiletRelay[i].x, D_80109120_180ED0_FiletRelay[i].y);
        func_8001A788_1B388(id, D_80109120_180ED0_FiletRelay[i].prio);
        if (D_80109120_180ED0_FiletRelay[i].dispOn == 0) {
            espDispOff(id);
        }
        D_80109674_181424_FiletRelay[i] = id;
    }
}

void func_80103DF0_17BBA0_FiletRelay(void) {
    func_8002D4D0_2E0D0(40);
    func_8002F290_2FE90(D_80109678_181428_FiletRelay, 192);
    func_80103A30_17B7E0_FiletRelay();
    func_80103CF0_17BAA0_FiletRelay();
    func_8002CA48_2D648(84, 96, 128);
    func_80029708_2A308(1);
}

void func_80103E44_17BBF4_FiletRelay(void) {
    s32 i;

    for (i = 0; i < 30; i++) {
        omDelObj(func_80076D98_77998(1, i));
    }
    for (i = 0; i < 1; i++) {
        func_8001AC44_1B844(D_80109674_181424_FiletRelay[i]);
    }
    func_80108BCC_18097C_FiletRelay();
    func_8002F1A4_2FDA4();
    func_8002CA48_2D648(0, 0, 0);
    func_80029708_2A308(1);
}

s32 func_80103EE0_17BC90_FiletRelay(Vec *pos, f32 radius, Vec *hitPos) {
    omObjData *obj;
    RelayObjWork *work;
    s32 i;

    for (i = 1; i < 5; i++) {
        obj = D_80109670_181420_FiletRelay[0][i];
        work = obj->data;
        func_800B3160_B3D60(hitPos, obj->trans.x, obj->trans.y, obj->trans.z);
        if (func_800B34B0_B40B0(pos, hitPos) < radius + 25.0f) {
            if (work->step == 1) {
                return 1;
            }
            if (work->step == 2 && hitPos->y > -125.0f) {
                return 2;
            }
        }
    }
    return 0;
}

void func_80103FF8_17BDA8_FiletRelay(void) {
    s32 i;

    for (i = 9; i < 15; i++) {
        OBJ_WORK(i)->step = 1;
    }
}

s32 func_80104034_17BDE4_FiletRelay(RelayHit *hit) {
    return func_80102CFC_17AAAC_FiletRelay(hit, func_80102CD8_17AA88_FiletRelay);
}

s32 func_80104054_17BE04_FiletRelay(RelayHit *hit) {
    return func_80102CFC_17AAAC_FiletRelay(hit, func_80102CEC_17AA9C_FiletRelay);
}

s32 func_80104074_17BE24_FiletRelay(Vec *pos, Vec *nextPos, Vec *speed, Vec *normal, f32 *move) {
    RelayHit hit;
    Vec groundPos;
    Vec dir;
    Vec wallDir;
    s32 result = FALSE;
    f32 dist;

    func_800B3170_B3D70(&hit.from, pos);
    func_800B3170_B3D70(&hit.to, nextPos);
    if (func_80104034_17BDE4_FiletRelay(&hit)) {
        func_800B3200_B3E00(&dir, &hit.pos, &hit.from);
        dir.y = 0.0f;
        dist = func_800B33B0_B3FB0(&dir);
        if (dist != 0.0f) {
            func_800B3240_B3E40(&dir, -(1.0f / dist), &dir);
            func_800B31C0_B3DC0(&hit.to, &hit.pos, &dir);
        }
        func_800B3170_B3D70(&dir, speed);
        func_800B3170_B3D70(&wallDir, &hit.normal);
        dir.y = wallDir.y = 0.0f;
        func_801080E0_17FE90_FiletRelay(&dir);
        func_801080E0_17FE90_FiletRelay(&wallDir);
        func_800B3240_B3E40(&wallDir, 1.5f, &wallDir);
        func_800B31C0_B3DC0(&dir, &wallDir, &dir);
        *move *= 0.3f;
        if (*move < 1.25f) {
            *move = 1.25f;
        }
        func_800B3240_B3E40(speed, *move, &dir);
        result = TRUE;
    }
    func_800B3170_B3D70(&groundPos, &hit.to);
    func_800B3160_B3D60(&hit.from, hit.to.x, hit.to.y + 100.0f, hit.to.z);
    func_800B3160_B3D60(&hit.to, hit.to.x, hit.to.y - 500.0f, hit.to.z);
    if (func_80104054_17BE04_FiletRelay(&hit)) {
        hit.pos.y += 1.0f;
        func_800B3170_B3D70(nextPos, &hit.pos);
    } else {
        func_800B3170_B3D70(nextPos, &groundPos);
    }
    func_800B3170_B3D70(normal, &hit.normal);
    return result;
}

void func_801042D0_17C080_FiletRelay(s32 no, s16 x, s16 y, f32 scale) {
    if (no < 0 || no >= 1) {
        return;
    }
    espPosSet(D_80109674_181424_FiletRelay[no], x, y);
    func_8001A91C_1B51C(D_80109674_181424_FiletRelay[no], scale, scale);
}
