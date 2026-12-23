#include "common.h"

void func_800B33E0_B3FE0(Vec *);

f32 func_80042BE0_437E0(Vec *arg0) {
    f32 temp_f16;

    if (arg0->x != 0.0f || arg0->z != 0.0f) {
        if (arg0->x == 0.0f) {
            if (0.0f < arg0->z) {
                return 0.0f;
            }
            return 180.0f;
        }

        if (arg0->z == 0.0f) {
            if (0.0f < arg0->x) {
                return 90.0f;
            }
            return 270.0f;
        }

        temp_f16 = func_800B75A8_B81A8(arg0->z, arg0->x);

        if (arg0->z < 0.0f) {
            temp_f16 = 90.0f - temp_f16;
        } else {
            temp_f16 = 90.0f - temp_f16;
            if (temp_f16 < 0.0f) {
                temp_f16 += 360.0f;
            }
        }
        return temp_f16;
    }

    return -1.0f;
}

void func_80042D38_43938(Vec *vec) {
    if ((vec->x == 0.0f) && (vec->y == 0.0f) && (vec->z == 0.0f)) {
        vec->z = 1.0f;
    }

    func_800B33E0_B3FE0(vec);
}

void func_80042DA8_439A8(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.y = arg0->y;
    sp10.z = arg0->z;

    arg0->y = ((func_800B7890_B8490(arg1) * sp10.y) - (func_800B83C0_B8FC0(arg1) * sp10.z));
    arg0->z = ((func_800B7890_B8490(arg1) * sp10.z) + (func_800B83C0_B8FC0(arg1) * sp10.y));
}

void func_80042E44_43A44(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.x = arg0->x;
    sp10.z = arg0->z;

    arg0->x = ((func_800B7890_B8490(arg1) * sp10.x) + (func_800B83C0_B8FC0(arg1) * sp10.z));
    arg0->z = ((func_800B7890_B8490(arg1) * sp10.z) - (func_800B83C0_B8FC0(arg1) * sp10.x));
}

void func_80042EE0_43AE0(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.x = arg0->x;
    sp10.y = arg0->y;

    arg0->x = ((func_800B7890_B8490(arg1) * sp10.x) - (func_800B83C0_B8FC0(arg1) * sp10.y));
    arg0->y = ((func_800B7890_B8490(arg1) * sp10.y) + (func_800B83C0_B8FC0(arg1) * sp10.x));
}

INCLUDE_ASM("asm/nonmatchings/437E0", func_80042F7C_43B7C);

INCLUDE_ASM("asm/nonmatchings/437E0", func_800431FC_43DFC);
