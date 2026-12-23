#include "common.h"
#include "types.h"
#include "overlays/ovl_1D.h"

typedef struct HockeySetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s32 file;
    /* 0x10 */ s32 attr;
    /* 0x14 */ u16 func;
} HockeySetup; // sizeof 0x18

typedef struct HockeySprite {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s32 file;
    /* 0x08 */ s32 dispOn;
} HockeySprite; // sizeof 0xC

typedef void (*HockeyFunc)(omObjData *, HockeyWork *);

#define ABS(x) (((x) < 0.0f) ? -(x) : (x))

#define OBJ_WORK(no) ((HockeyWork *)D_80106CA0_1B8DF0_SpeedHockey[0][no]->data)

#define ADD_EDGE(no) \
    func_800B31C0_B3DC0(&D_80106774_1B88C4_SpeedHockey[num].start, &work->pos, &D_801066F4_1B8844_SpeedHockey[no].start); \
    func_800B31C0_B3DC0(&D_80106774_1B88C4_SpeedHockey[num].end, &work->pos, &D_801066F4_1B8844_SpeedHockey[no].end); \
    D_80106774_1B88C4_SpeedHockey[num].paddle = paddle; \
    num++

#define WRAP_ROT(obj) \
    if ((obj)->rot.y > 360.0f) { \
        (obj)->rot.y -= 360.0f; \
    } \
    if ((obj)->rot.y < -360.0f) { \
        (obj)->rot.y += 360.0f; \
    }

extern f32 D_80106A7C_1B8BCC_SpeedHockey;
extern f32 D_80106A80_1B8BD0_SpeedHockey;

void func_8010411C_1B626C_SpeedHockey(void);
void func_8010443C_1B658C_SpeedHockey(void);

extern HockeySetup D_801065E0_1B8730_SpeedHockey[];
extern HockeySprite D_80106688_1B87D8_SpeedHockey[];
extern HockeyEdge D_801066F4_1B8844_SpeedHockey[];
extern HockeyRect D_80106764_1B88B4_SpeedHockey;
extern HockeyEdge D_80106774_1B88C4_SpeedHockey[];
extern HockeyRect D_80106A4C_1B8B9C_SpeedHockey[];
extern HockeyFunc D_80106A84_1B8BD4_SpeedHockey[];
extern HockeyFunc D_80106A94_1B8BE4_SpeedHockey[];
extern omObjFunc D_80106AA8_1B8BF8_SpeedHockey[];
extern omObjData **D_80106CA0_1B8DF0_SpeedHockey[];
extern s16 D_80106CA4_1B8DF4_SpeedHockey[];
extern HockeyRect D_80106CB8_1B8E08_SpeedHockey[];
extern Vec D_80106CF8_1B8E48_SpeedHockey[];
extern s32 D_80106E30_1B8F80_SpeedHockey[];
void func_800B33E0_B3FE0(Vec *vec);
void func_800798F8_7A4F8(s32 seNo, s32 pitch);
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
void func_8001A91C_1B51C(u16 spriteId, f32 x, f32 y);
void func_8002F1A4_2FDA4(void);
u8 func_80106548_1B8698_SpeedHockey(void);
void func_80106074_1B81C4_SpeedHockey(Vec *vec);
void func_80106554_1B86A4_SpeedHockey(u16 mode);
void func_80106580_1B86D0_SpeedHockey(s16 side);

s32 func_80102CD4_1B4E24_SpeedHockey(HockeyWork *puck, s32 count);

s32 func_8010308C_1B51DC_SpeedHockey(HockeyWork *puck, s32 count);

s32 func_80102850_1B49A0_SpeedHockey(Vec *pos, HockeyRect *rect) {
    s32 result = FALSE;

    if (pos->x >= rect->minX && pos->x <= rect->maxX && pos->z >= rect->minZ && pos->z <= rect->maxZ) {
        result = TRUE;
    }
    return result;
}

s32 func_801028B8_1B4A08_SpeedHockey(Vec *line, HockeyEdge *edge, Vec *out) {
    f32 ax = line[0].x;
    f32 az = line[0].z;
    f32 bx = line[1].x;
    f32 bz = line[1].z;
    f32 cx = edge->start.x;
    f32 cz = edge->start.z;
    f32 dx = edge->end.x;
    f32 dz = edge->end.z;
    f32 det;
    f32 rate;
    f32 s;
    f32 t;

    det = (bx - ax) * (dz - cz) - (bz - az) * (dx - cx);
    if (det < 1e-6f && det > -1e-6f) {
        return FALSE;
    }
    rate = 1.0f / det;
    s = ((az - cz) * (bx - ax) - (ax - cx) * (bz - az)) * rate;
    t = ((az - cz) * (dx - cx) - (ax - cx) * (dz - cz)) * rate;
    if (s < 0.0f || s > 1.0f) {
        return FALSE;
    }
    if (t < 0.0f || t > 1.0f) {
        return FALSE;
    }
    out->x = (bx - ax) * t + ax;
    out->y = 0.0f;
    out->z = (bz - az) * t + az;
    return TRUE;
}

s32 func_80102A88_1B4BD8_SpeedHockey(Vec *pos, HockeyRect *rect) {
    s32 result;

    if (pos->z > rect->maxZ) {
        result = 6;
    } else if (pos->z < rect->minZ) {
        result = 0;
    } else {
        result = 3;
    }
    if (pos->x > rect->maxX) {
        result += 2;
    } else if (!(pos->x < rect->minX)) {
        result += 1;
    }
    return result;
}

void func_80102B04_1B4C54_SpeedHockey(HockeyWork *puck, HockeyEdge *edge, Vec *hit) {
    Vec offset;
    Vec *pos = &puck->pos;
    f32 dist = edge->start.x - edge->end.x;

    if (ABS(dist) < 1.0f) {
        puck->dir.x = -puck->dir.x;
        pos->x = (hit->x - pos->x) * 2.0f + pos->x;
    } else {
        puck->dir.z = -puck->dir.z;
        pos->z = (hit->z - pos->z) * 2.0f + pos->z;
    }
    func_800B3200_B3E00(&offset, pos, hit);
    if (func_800B33B0_B3FB0(&offset) != 0.0f) {
        func_800B33E0_B3FE0(&offset);
        func_800B3240_B3E40(&offset, 0.001f, &offset);
    } else {
        func_800B3200_B3E00(&offset, &puck->prevPos, hit);
        if (func_800B33B0_B3FB0(&offset) != 0.0f) {
            func_800B33E0_B3FE0(&offset);
            func_800B3240_B3E40(&offset, 0.001f, &offset);
        } else {
            HANG_IF(TRUE);
        }
        func_800B31C0_B3DC0(&puck->pos, hit, &offset);
    }
    func_800B31C0_B3DC0(&puck->prevPos, hit, &offset);
    func_8007959C_7A19C((edge->paddle < 0) ? 0x21C : 0x220);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B49A0", func_80102CD4_1B4E24_SpeedHockey);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1D_SpeedHockey/1B49A0", func_8010308C_1B51DC_SpeedHockey);

s32 func_80103488_1B55D8_SpeedHockey(HockeyWork *puck) {
    HockeyWork *work;
    s32 count = 0;
    s32 num;
    s32 result;
    s32 paddle;
    s32 i;

    do {
        num = 10;
        for (i = 0, paddle = 0; i < 4; i++, paddle++) {
            work = OBJ_WORK(paddle);
            D_80106CB8_1B8E08_SpeedHockey[i].minX = D_80106764_1B88B4_SpeedHockey.minX + work->pos.x;
            D_80106CB8_1B8E08_SpeedHockey[i].maxX = D_80106764_1B88B4_SpeedHockey.maxX + work->pos.x;
            D_80106CB8_1B8E08_SpeedHockey[i].minZ = D_80106764_1B88B4_SpeedHockey.minZ + work->pos.z;
            D_80106CB8_1B8E08_SpeedHockey[i].maxZ = D_80106764_1B88B4_SpeedHockey.maxZ + work->pos.z;
            switch (func_80102A88_1B4BD8_SpeedHockey(&puck->prevPos, &D_80106CB8_1B8E08_SpeedHockey[i])) {
                case 0:
                    ADD_EDGE(0);
                    ADD_EDGE(2);
                    break;
                case 1:
                    ADD_EDGE(0);
                    break;
                case 2:
                    ADD_EDGE(0);
                    ADD_EDGE(3);
                    break;
                case 3:
                    ADD_EDGE(2);
                    break;
                case 4:
                    break;
                case 5:
                    ADD_EDGE(3);
                    break;
                case 6:
                    ADD_EDGE(1);
                    ADD_EDGE(2);
                    break;
                case 7:
                    ADD_EDGE(1);
                    break;
                case 8:
                    ADD_EDGE(1);
                    ADD_EDGE(3);
                    break;
                default:
                    HANG_IF(TRUE);
                    break;
            }
        }
        result = func_8010308C_1B51DC_SpeedHockey(puck, num);
        if (result == 1 && ++count > 20) {
            return FALSE;
        }
    } while (result != 0);
    return TRUE;
}

s32 func_8010389C_1B59EC_SpeedHockey(Vec *pos) {
    if (pos->x < D_80106A7C_1B8BCC_SpeedHockey) {
        return 3;
    }
    if (pos->x > D_80106A80_1B8BD0_SpeedHockey) {
        return 2;
    }
    return 0;
}

void func_801038E8_1B5A38_SpeedHockey(omObjData *obj, HockeyWork *puck) {
    f32 x;
    f32 z;
    s32 dirZ;

    if (puck->timer++ < 30) {
        func_800B3170_B3D70(&puck->prevPos, &puck->pos);
        x = (rand8() % 20 - 10) * 0.1f;
        z = (rand8() % 20 - 10) * 0.1f;
        func_800B3160_B3D60(&puck->pos, x, 0.0f, z + 0.0f);
        omSetTra(obj, puck->pos.x, puck->pos.y, puck->pos.z);
        puck->rotSpeed = rand8() % 20 - 10;
        obj->rot.y += puck->rotSpeed;
        WRAP_ROT(obj);
    } else {
        puck->state = 1;
        puck->timer = 0;
        func_800B3160_B3D60(&puck->pos, 0.0f, 0.0f, 0.0f);
        func_800B3170_B3D70(&puck->prevPos, &puck->pos);
        puck->speed = 4.0f;
        dirZ = rand8() % 10 - 5;
        if (dirZ == 0) {
            dirZ = 1;
        }
        if (rand8() & 1) {
            func_800B3160_B3D60(&puck->dir, -3.0f, 0.0f, dirZ);
        } else {
            func_800B3160_B3D60(&puck->dir, 3.0f, 0.0f, dirZ);
        }
        func_80106074_1B81C4_SpeedHockey(&puck->dir);
    }
}

void func_80103B94_1B5CE4_SpeedHockey(omObjData *obj, HockeyWork *puck) {
    Vec move;

    func_800B3170_B3D70(&puck->prevPos, &puck->pos);
    func_800B3240_B3E40(&move, puck->speed, &puck->dir);
    func_800B31C0_B3DC0(&puck->pos, &puck->prevPos, &move);
    obj->rot.y += puck->rotSpeed;
    WRAP_ROT(obj);
    puck->goal = func_8010389C_1B59EC_SpeedHockey(&puck->pos);
    if (puck->goal != 0) {
        puck->state = 2;
    } else {
        if (func_80103488_1B55D8_SpeedHockey(puck) == 0) {
            puck->state = 3;
        }
        omSetTra(obj, puck->pos.x, puck->pos.y, puck->pos.z);
    }
}

void func_80103CB0_1B5E00_SpeedHockey(omObjData *obj, HockeyWork *puck) {
    s32 side = puck->goal - 2;
    s32 no;

    if (++puck->score[side] >= 3) {
        func_80106580_1B86D0_SpeedHockey(side);
        func_80106554_1B86A4_SpeedHockey(3);
    } else {
        puck->state = 3;
    }
    func_800B3170_B3D70(&puck->pos, &puck->prevPos);
    puck->speed = 0.0f;
    if (side == 0) {
        func_800798F8_7A4F8(func_8007959C_7A19C(0x21D), 0x20);
    } else {
        func_800798F8_7A4F8(func_8007959C_7A19C(0x21D), 0x60);
    }
    no = side * 3 - 1;
    no += puck->score[side];
    no += 3;
    espDispOn(D_80106CA4_1B8DF4_SpeedHockey[no]);
}

void func_80103D9C_1B5EEC_SpeedHockey(omObjData *obj, HockeyWork *puck) {
    if (puck->timer++ > 30) {
        func_8007959C_7A19C(0x21F);
        func_800B3160_B3D60(&puck->pos, 0.0f, 0.0f, 0.0f);
        puck->timer = 0;
        puck->state = 0;
    }
}

void func_80103DFC_1B5F4C_SpeedHockey(omObjData *obj, HockeyWork *puck) {
    if (D_80106A84_1B8BD4_SpeedHockey[puck->state] != NULL) {
        D_80106A84_1B8BD4_SpeedHockey[puck->state](obj, puck);
    }
}

void func_80103E34_1B5F84_SpeedHockey(omObjData *obj, HockeyWork *puck) {
    Vec move;

    func_800B3170_B3D70(&puck->prevPos, &puck->pos);
    func_800B3240_B3E40(&move, puck->speed, &puck->dir);
    func_800B31C0_B3DC0(&puck->pos, &puck->prevPos, &move);
    obj->rot.y += puck->rotSpeed;
    WRAP_ROT(obj);
    puck->goal = func_8010389C_1B59EC_SpeedHockey(&puck->pos);
    if (puck->goal != 0) {
        func_800B3170_B3D70(&puck->pos, &puck->prevPos);
        puck->speed = 0.0f;
    } else {
        func_80103488_1B55D8_SpeedHockey(puck);
        omSetTra(obj, puck->pos.x, puck->pos.y, puck->pos.z);
    }
    puck->speed *= 0.9f;
    puck->rotSpeed *= 0.9f;
}

void func_80103F78_1B60C8_SpeedHockey(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        OBJ_WORK(i)->hit = FALSE;
    }
    if (D_80106A94_1B8BE4_SpeedHockey[func_80106548_1B8698_SpeedHockey()] != NULL) {
        D_80106A94_1B8BE4_SpeedHockey[func_80106548_1B8698_SpeedHockey()](obj, obj->data);
    }
}

void func_80104020_1B6170_SpeedHockey(omObjData *obj) {
    HockeyWork *work = obj->data;
    HockeyWork *target;

    if (work->target != NULL) {
        target = work->target->data;
        func_800B3170_B3D70(&work->prevPos, &work->pos);
        func_800B3170_B3D70(&work->pos, &target->prevPos);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        omSetRot(obj, 0.0f, work->target->rot.y, 0.0f);
    }
}

void func_801040B0_1B6200_SpeedHockey(omObjData *obj) {
    HockeyWork *work = obj->data;

    if (work->target != NULL) {
        omSetTra(obj, work->target->trans.x, 0.0f, work->target->trans.z);
        func_800B3170_B3D70(&work->prevPos, &work->pos);
        func_800B3160_B3D60(&work->pos, work->target->trans.x, 0.0f, work->target->trans.z);
    }
}

void func_8010411C_1B626C_SpeedHockey(void) {
    HockeyWork *work;
    s32 i;

    func_80076BD0_777D0(1, 7);
    D_80106CA0_1B8DF0_SpeedHockey[0] = func_80076D80_77980(1);
    for (i = 0; i < 7; i++) {
        D_80106CA0_1B8DF0_SpeedHockey[0][i] = omAddObj(3, 1, 0, 1, D_80106AA8_1B8BF8_SpeedHockey[D_801065E0_1B8730_SpeedHockey[i].func]);
        D_80106CA0_1B8DF0_SpeedHockey[0][i]->model[0] = func_80018A30_19630(D_801065E0_1B8730_SpeedHockey[i].file, D_801065E0_1B8730_SpeedHockey[i].attr);
        omSetTra(D_80106CA0_1B8DF0_SpeedHockey[0][i], D_801065E0_1B8730_SpeedHockey[i].pos.x, D_801065E0_1B8730_SpeedHockey[i].pos.y, D_801065E0_1B8730_SpeedHockey[i].pos.z);
        omSetSca(D_80106CA0_1B8DF0_SpeedHockey[0][i], 0.1f, 0.1f, 0.1f);
        work = func_80027154_27D54(sizeof(HockeyWork), 0x7918);
        func_800B0EF0_B1AF0(work, 0, sizeof(HockeyWork));
        D_80106CA0_1B8DF0_SpeedHockey[0][i]->data = work;
        if (i < 4) {
            omSetSca(D_80106CA0_1B8DF0_SpeedHockey[0][i], 0.09f, 0.1f, 0.12f);
        }
        if (i == 4) {
            func_800B3160_B3D60(&work->pos, D_801065E0_1B8730_SpeedHockey[i].pos.x, D_801065E0_1B8730_SpeedHockey[i].pos.y, D_801065E0_1B8730_SpeedHockey[i].pos.z);
            func_800B3160_B3D60(&work->prevPos, D_801065E0_1B8730_SpeedHockey[i].pos.x, D_801065E0_1B8730_SpeedHockey[i].pos.y, D_801065E0_1B8730_SpeedHockey[i].pos.z);
        }
        if (D_801065E0_1B8730_SpeedHockey[i].attr == 0x689) {
            func_8002D124_2DD24(D_80106CA0_1B8DF0_SpeedHockey[0][i]->model[0]);
            if (i == 5) {
                work->target = D_80106CA0_1B8DF0_SpeedHockey[0][4];
                func_8002D0A0_2DCA0(D_80106CA0_1B8DF0_SpeedHockey[0][i]->model[0], 0x80);
            } else {
                work->target = D_80106CA0_1B8DF0_SpeedHockey[0][5];
                func_8002D0A0_2DCA0(D_80106CA0_1B8DF0_SpeedHockey[0][i]->model[0], 0x40);
            }
            func_800B3160_B3D60(&work->pos, D_801065E0_1B8730_SpeedHockey[i].pos.x, D_801065E0_1B8730_SpeedHockey[i].pos.y, D_801065E0_1B8730_SpeedHockey[i].pos.z);
            func_800B3160_B3D60(&work->prevPos, D_801065E0_1B8730_SpeedHockey[i].pos.x, D_801065E0_1B8730_SpeedHockey[i].pos.y, D_801065E0_1B8730_SpeedHockey[i].pos.z);
        }
    }
}

void func_8010443C_1B658C_SpeedHockey(void) {
    s16 id;
    s32 i;

    for (i = 0; i < 9; i++) {
        id = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(D_80106688_1B87D8_SpeedHockey[i].file), 0, 0);
        HANG_IF(id == -1);
        espPosSet(id, D_80106688_1B87D8_SpeedHockey[i].x, D_80106688_1B87D8_SpeedHockey[i].y);
        if (D_80106688_1B87D8_SpeedHockey[i].dispOn == 0) {
            espDispOff(id);
        }
        D_80106CA4_1B8DF4_SpeedHockey[i] = id;
    }
}

void func_80104540_1B6690_SpeedHockey(void) {
    func_8002D4D0_2E0D0(17);
    func_8010411C_1B626C_SpeedHockey();
    func_8010443C_1B658C_SpeedHockey();
    func_8002CA48_2D648(0, 0, 0);
    func_80029708_2A308(1);
}

void func_80104584_1B66D4_SpeedHockey(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        omDelObj(func_80076D98_77998(1, i));
    }
    for (i = 0; i < 9; i++) {
        func_8001AC44_1B844(D_80106CA4_1B8DF4_SpeedHockey[i]);
    }
    func_8002F1A4_2FDA4();
    func_8002CA48_2D648(0, 0, 0);
    func_80029708_2A308(1);
}

void func_8010461C_1B676C_SpeedHockey(s32 no, omObjData *obj) {
    OBJ_WORK(no)->target = obj;
}

void func_8010463C_1B678C_SpeedHockey(Vec *dir, Vec *pos, Vec *prevPos) {
    HockeyWork *puck = OBJ_WORK(4);

    func_800B3170_B3D70(dir, &puck->dir);
    func_800B3170_B3D70(pos, &puck->pos);
    func_800B3170_B3D70(prevPos, &puck->prevPos);
}

s32 func_801046A0_1B67F0_SpeedHockey(omObjData *obj) {
    HockeyWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = OBJ_WORK(i);
        if (work->target == obj) {
            return work->hit;
        }
    }
    return FALSE;
}

s32 func_801046EC_1B683C_SpeedHockey(void) {
    HockeyWork *puck = OBJ_WORK(4);

    if (puck->score[0] < puck->score[1]) {
        return 1;
    }
    if (puck->score[0] > puck->score[1]) {
        return 0;
    }
    return -1;
}

void func_8010472C_1B687C_SpeedHockey(u32 no, s16 x, s16 y, f32 scale) {
    if (no < 9) {
        espPosSet(D_80106CA4_1B8DF4_SpeedHockey[no], x, y);
        func_8001A91C_1B51C(D_80106CA4_1B8DF4_SpeedHockey[no], scale, scale);
    }
}
