#include "common.h"
#include "game/mgplayer.h"

typedef struct MinigameCbPairWork {
    /* 0x000 */ char unk000[0x34];
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 unk40;
    /* 0x044 */ char unk044[4];
    /* 0x048 */ f32 radius;
    /* 0x04C */ char unk04C[4];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[2];
    /* 0x054 */ s8 unk54;
    /* 0x055 */ char unk055[4];
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk05A[0x12];
    /* 0x06C */ f32 reach;
    /* 0x070 */ f32 hitRadius;
    /* 0x074 */ char unk074[0x18];
    /* 0x08C */ f32 unk8C;
    /* 0x090 */ char unk090[0x20];
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ char unk0B4[0xC];
    /* 0x0C0 */ s16 unkC0;
    /* 0x0C2 */ char unk0C2;
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ char unk0C4[0x48];
    /* 0x10C */ s32 (*callback10C)(void);
    /* 0x110 */ s32 (*callback110)(omObjData *, s32);
    /* 0x114 */ s32 (*callback114)(omObjData *, f32 *);
    /* 0x118 */ s32 (*callback118)(omObjData *);
    /* 0x11C */ s32 (*callback11C)(omObjData *, s32);
    /* 0x120 */ char unk120[4];
    /* 0x124 */ s32 (*callback124)(void);
    /* 0x128 */ char unk128[4];
    /* 0x12C */ s32 (*callbackA)(omObjData *);
    /* 0x130 */ s32 (*callbackB)(omObjData *);
    /* 0x134 */ s32 (*callback134)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x138 */ s32 (*callback138)(omObjData *, f32 *, f32 *, f32 *);
    /* 0x13C */ s32 (*callback13C)(void);
    /* 0x140 */ char unk140[8];
    /* 0x148 */ s32 (*callback148)(omObjData *, omObjData *, f32, f32);
    /* 0x14C */ s32 (*callback14C)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
} MinigameCbPairWork;

typedef struct MinigameActorWork {
    /* 0x000 */ char unk000[0x50];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[0xCE];
    /* 0x120 */ s32 (*callback)(omObjData *, s32);
} MinigameActorWork;

extern f32 D_800BF7A4_C03A4;
extern f32 D_800BF7C4_C03C4;
extern f32 D_800BF7D0_C03D0;
extern f32 D_800BF7CC_C03CC;

void func_8000ABE8_B7E8(omObjData *, MinigameCbPairWork *);
s32 func_80019B9C_1A79C(omObjData *, u16);
void func_8000B164_BD64(omObjData *, MinigameCbPairWork *);
void func_8000C584_D184(MinigameCbPairWork *, s32);
void func_8000CF58_DB58(omObjData *obj);
void func_8000D81C_E41C(omObjData *, f32);
void func_800191D4_19DD4(omObjData *, u8, f32, f32, f32, f32, f32);
void func_8000D9F4_E5F4(omObjData *);
typedef struct MinigameCbWork {
    /* 0x000 */ char unk000[0x140];
    /* 0x140 */ s32 (*callback)(void);
} MinigameCbWork;
void func_800098D0_A4D0(omObjData *, f32, f32, f32);
typedef struct MinigameCb128Work {
    /* 0x000 */ char unk000[0x128];
    /* 0x128 */ s32 (*callback)(void);
} MinigameCb128Work;
void func_800097EC_A3EC(omObjData *);
typedef struct MinigameE4510Work {
    /* 0x000 */ char unk000[0x144];
    /* 0x144 */ s32 (*callback)(void);
} MinigameE4510Work;
f32 func_8000DA2C_E62C(f32, f32, f32, f32);
extern f32 D_800BF7C8_C03C8;
extern f32 D_800BF7C0_C03C0;
f32 func_8002D958_2E558(f32);
extern u8 D_800BF799_C0399;
void func_8003C984_3D584(s16, Vec *);
void func_80019B28_1A728(omObjData *, s32);

void func_8000AAE0_B6E0(omObjData *obj, MinigameCbPairWork *work) {
    if (work->flags & 0x40) {
        if (work->unk38 == 1000.0f && (work->callbackA == NULL || work->callbackA(obj) != 1)) {
            func_80019B9C_1A79C(obj, 0x23);
        }
    } else {
        func_8000ABE8_B7E8(obj, work);
    }
}

void func_8000AB64_B764(omObjData *obj, MinigameCbPairWork *work) {
    if (work->flags & 0x40) {
        if (work->unk38 == 1000.0f && (work->callbackB == NULL || work->callbackB(obj) != 1)) {
            func_80019B9C_1A79C(obj, 0x24);
        }
    } else {
        func_8000B164_BD64(obj, work);
    }
}

void func_8000ABE8_B7E8(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback10C == NULL || work->callback10C() != 1) {
        if (work->unkB0 == 1.0f && func_80019B9C_1A79C(obj, 6) == 1) {
            work->unk38 = -D_800BF7A4_C03A4;
            work->flags &= ~0x80;
            func_8000C584_D184(work, 3);
        }
    }
}

void func_8000AC8C_B88C(omObjData *obj, MinigameCbPairWork *work, s32 arg2, s16 dx, s16 dy) {
    if (work->callback110 != NULL && work->callback110(obj, arg2) == 1) {
        return;
    }
    if (abs(dx) < 8 && abs(dy) < 8) {
        work->unk40 = D_800BF7D0_C03D0;
        func_80019B9C_1A79C(obj, 0x15);
        func_8000C584_D184(work, 4);
        func_8000CF58_DB58(obj);
    } else {
        func_80019B9C_1A79C(obj, 1);
        work->unk40 = D_800BF7C4_C03C4;
        func_8000C584_D184(work, 1);
    }
}

void func_8000AD78_B978(omObjData *obj, MinigameCbPairWork *work) {
    s32 r = func_80019B9C_1A79C(obj, 8);

    if (r == 1 && (work->callback118 == NULL || work->callback118(obj) != 1)) {
        work->unk40 = D_800BF7D0_C03D0;
        work->unk38 = -D_800BF7A4_C03A4 * 0.1f;
        if (work->flags & 0x10) {
            func_8000D81C_E41C(obj, D_800BF7CC_C03CC * 0.6f);
        }
        func_8000C584_D184(work, 10);
    }
}

void func_8000AE58_BA58(omObjData *obj, MinigameCbPairWork *work, s32 arg2, f32 x, f32 y, f32 z) {
    if (work->callback11C == NULL || work->callback11C(obj, arg2) != 1) {
        work->unk38 = -D_800BF7A4_C03A4 * 0.6f;
        func_800191D4_19DD4(obj, 7, x, y, z, 0, 0);
        func_800191D4_19DD4(obj, 8, x, y, z, 0, 0);
        work->flags |= 0x80;
        func_8000C584_D184(work, 11);
        func_80079D10_7A910(work->player, 10, 0, 10);
    }
}

void func_8000AF60_BB60(omObjData *obj, MinigameActorWork *work, s32 arg2, f32 x, f32 y, f32 z) {
    if (work->callback == NULL || work->callback(obj, arg2) != 1) {
        func_80019B9C_1A79C(obj, 0x12);
        func_800191D4_19DD4(obj, 8, x, y, z, 0, 0);
        work->flags &= ~0x80;
    }
}

void func_8000AFFC_BBFC(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback13C == NULL || ((s32(*)(omObjData *))work->callback13C)(obj) != 1) {
        if (work->flags & 0x10) {
            if (func_80019B9C_1A79C(obj, 20) == 1) {
                work->unk38 = -D_800BF7A4_C03A4 * 0.4f;
                func_8000D9F4_E5F4(obj);
                func_8000C584_D184(work, 12);
            }
        } else if (func_80019B9C_1A79C(obj, 7) == 1) {
            work->unk38 = -D_800BF7A4_C03A4 * 0.4f;
            func_8000C584_D184(work, 6);
        }
    }
}

void func_8000B0E4_BCE4(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbWork *work = obj->data;

    if (work->callback == NULL || work->callback() != 1) {
        func_800098D0_A4D0(obj, x, y, z);
    }
}

void func_8000B164_BD64(omObjData *obj, MinigameCbPairWork *work) {
    if (work->callback124 == NULL || work->callback124() != 1) {
        if (work->flags & 0x10) {
            if (func_80019B9C_1A79C(obj, 20) == 1) {
                func_8000D9F4_E5F4(obj);
                func_8000C584_D184(work, 12);
            }
        } else if (func_80019B9C_1A79C(obj, 5) == 1) {
            func_8000C584_D184(work, 5);
        }
    }
}

void func_8000B204_BE04(omObjData *obj, s32 flags, f32 x, f32 y, f32 z) {
    MinigameCb128Work *work = obj->data;

    if (work->callback == NULL || work->callback() != 1) {
        if (flags & 0x80) {
            func_800097EC_A3EC(obj);
        } else {
            func_800098D0_A4D0(obj, x, y, z);
        }
    }
}

void func_8000B298_BE98(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbPairWork *work = obj->data;
    MinigameCbPairWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->callback134 == NULL || work->callback134(obj, &x, &y, &z) != 1) {
        func_8002C570_2D170(obj->model[0]);
        frame = func_80029E3C_2AA3C(obj->model[0]);
        if (frame == -1.0f) {
            frame = func_80029CE4_2A8E4(obj->model[0]);
        }
        if (frame >= 30.0f && frame <= 50.0f) {
            x += func_800B83C0_B8FC0(work->angle) * (work->reach + work->radius);
            z += func_800B7890_B8490(work->angle) * (work->reach + work->radius);
            for (i = 0; i < D_800FC87A_FD47A; i++) {
                other = D_800FFFD8_100BD8[i];
                otherWork = other->data;
                if (work != otherWork) {
                    dx = other->trans.x - x;
                    dy = other->trans.y - y;
                    dz = other->trans.z - z;
                    if (func_800B1830_B2430(dx * dx + dy * dy + dz * dz) < otherWork->radius + work->hitRadius) {
                        func_80019B28_1A728(other, 1);
                        func_80019B9C_1A79C(other, 0);
                        func_800191D4_19DD4(obj, 7, x, y, z, 0.0f, 0.0f);
                    }
                }
            }
        }
    }
}

void func_8000B4D8_C0D8(omObjData *obj, f32 x, f32 y, f32 z) {
    MinigameCbPairWork *work = obj->data;
    MinigameCbPairWork *otherWork;
    omObjData *other;
    f32 frame;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    if (work->callback138 == NULL || work->callback138(obj, &x, &y, &z) != 1) {
        func_8002C570_2D170(obj->model[0]);
        frame = func_80029E3C_2AA3C(obj->model[0]);
        if (frame == -1.0f) {
            frame = func_80029CE4_2A8E4(obj->model[0]);
        }
        if (frame >= 10.0f && frame <= 25.0f) {
            angle = work->angle - 90.0f + (frame - 10.0f) * 12.0f;
            x += func_800B83C0_B8FC0(angle) * (work->reach + work->radius);
            z += func_800B7890_B8490(angle) * (work->reach + work->radius);
            for (i = 0; i < D_800FC87A_FD47A; i++) {
                other = D_800FFFD8_100BD8[i];
                otherWork = other->data;
                if (work != otherWork) {
                    dx = other->trans.x - x;
                    dy = other->trans.y - y;
                    dz = other->trans.z - z;
                    if (func_800B1830_B2430(dx * dx + dy * dy + dz * dz) < otherWork->radius + work->hitRadius) {
                        func_80019B9C_1A79C(other, 0x25);
                        otherWork->unk40 = D_800BF7C0_C03C0 * 2.0f;
                        otherWork->angle = func_8002D958_2E558(func_800B75A8_B81A8(dx, dz) + 90.0f);
                        otherWork->unkC0 = 90;
                    }
                }
            }
        }
    }
}

s32 func_8000B770_C370(omObjData *obj) {
    MinigameE4510Work *work = obj->data;

    if (work->callback != NULL && work->callback() == 1) {
        return 0;
    }
    return 1;
}

void func_8000B7AC_C3AC(omObjData *obj, omObjData *other, f32 dx, f32 dz, u16 arg4) {
    MinigameCbPairWork *work = obj->data;
    MinigameCbPairWork *otherWork = other->data;
    f32 dot;

    if (work->callback148 == NULL || work->callback148(obj, other, dx, dz) != 1) {
        if (!(otherWork->flags & 0x200)) {
            dot = func_800B83C0_B8FC0(otherWork->angle);
            dot = func_8000DA2C_E62C(dot, func_800B7890_B8490(otherWork->angle), dx, dz);
            if (otherWork->flags & 0x10) {
                func_8000D81C_E41C(other, D_800BF7C8_C03C8);
            }
            if (dot < 0.0f) {
                func_80019B9C_1A79C(other, 0x1E);
                if (otherWork->unk38 == 1000.0f) {
                    otherWork->unk40 = -D_800BF7C0_C03C0;
                } else {
                    otherWork->unk40 = -D_800BF7C0_C03C0;
                    otherWork->unk38 = -D_800BF7A4_C03A4 * 0.6f;
                }
                otherWork->angle = func_8002D958_2E558(work->angle + 180.0f);
            } else {
                func_80019B9C_1A79C(other, 0x1F);
                if (otherWork->unk38 == 1000.0f) {
                    otherWork->unk40 = D_800BF7C0_C03C0;
                } else {
                    otherWork->unk40 = D_800BF7C0_C03C0;
                    otherWork->unk38 = -D_800BF7A4_C03A4 * 0.6f;
                }
                otherWork->angle = work->angle;
            }
            func_800191D4_19DD4(obj, 6, other->trans.x, other->trans.y, other->trans.z, 0.0f, func_800B75A8_B81A8(dx, dz) + 180.0f);
            func_8000C584_D184(work, 8);
            func_80079D10_7A910(work->player, 2, 3, 10);
            func_80079D10_7A910(otherWork->player, 20, 0, 20);
        }
        work->unk54 = arg4;
        otherWork->unkC3 = work->player;
    }
}

void func_8000BA38_C638(omObjData *obj, f32 y) {
    MinigameCbPairWork *work = obj->data;

    if (work->callback114 == NULL || work->callback114(obj, &y) != 1) {
        if (work->unk38 == 1000.0f) {
            work->unkB0 = (work->unk8C - y) / work->unk34;
        } else if (work->unk38 < 0.0f) {
            work->unk38 = D_800BF7A4_C03A4 * 0.1f;
        }
    }
}

void func_8000BAF0_C6F0(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal) {
    MinigameCbPairWork *work = obj->data;
    f32 scale;

    if (work->callback14C == NULL || work->callback14C(obj, &x, &y, &z, &floorY, normal) != 1) {
        if (floorY != -65536.0f) {
            if (y != floorY) {
                if (D_800BF799_C0399 == 1) {
                    floorY += 2.0f;
                }
                func_80029714_2A314(obj->model[1], x, floorY, z);
                floorY = y - floorY;
                if (floorY > 200.0f) {
                    scale = 0.6f;
                } else {
                    scale = 1.0 - fabs(floorY) / 500.0;
                }
                func_800297E8_2A3E8(obj->model[1], scale, scale, scale);
            } else {
                if (D_800BF799_C0399 == 1) {
                    floorY += 2.0f;
                }
                func_80029714_2A314(obj->model[1], x, floorY, z);
            }
            func_8003C984_3D584(obj->model[1], normal);
            func_800298A4_2A4A4(obj->model[1], 4, 0);
        } else {
            func_800298A4_2A4A4(obj->model[1], 4, 4);
        }
    }
}
