#include "../include/common.h"
typedef struct { f32 m[3][3]; } Mat33;
f32 FUN_00142c98(s32);
f32 FUN_00142d50(s32);

void FUN_001417d8(Mat33 *m, s32 axis, s16 angle) {
    f32 a = FUN_00142c98(angle);
    f32 b = FUN_00142d50(angle);
    f32 t;

    switch (axis) {
        case 0:
            t = a*m->m[1][0] + b*m->m[2][0]; m->m[2][0] = (-b)*m->m[1][0] + a*m->m[2][0]; m->m[1][0] = t;
            t = a*m->m[1][1] + b*m->m[2][1]; m->m[2][1] = (-b)*m->m[1][1] + a*m->m[2][1]; m->m[1][1] = t;
            t = a*m->m[1][2] + b*m->m[2][2]; m->m[2][2] = (-b)*m->m[1][2] + a*m->m[2][2]; m->m[1][2] = t;
            break;
        case 1:
            t = a*m->m[0][0] - b*m->m[2][0]; m->m[2][0] = b*m->m[0][0] + a*m->m[2][0]; m->m[0][0] = t;
            t = a*m->m[0][1] - b*m->m[2][1]; m->m[2][1] = b*m->m[0][1] + a*m->m[2][1]; m->m[0][1] = t;
            t = a*m->m[0][2] - b*m->m[2][2]; m->m[2][2] = b*m->m[0][2] + a*m->m[2][2]; m->m[0][2] = t;
            break;
        case 2:
            t = a*m->m[0][0] + b*m->m[1][0]; m->m[1][0] = (-b)*m->m[0][0] + a*m->m[1][0]; m->m[0][0] = t;
            t = a*m->m[0][1] + b*m->m[1][1]; m->m[1][1] = (-b)*m->m[0][1] + a*m->m[1][1]; m->m[0][1] = t;
            t = a*m->m[0][2] + b*m->m[1][2]; m->m[1][2] = (-b)*m->m[0][2] + a*m->m[1][2]; m->m[0][2] = t;
            break;
    }
}
