/* FUN_001419e8: gira a matriz 3x3 em torno de um eixo local (0 = x, 1 = y, 2 = z). Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Mat33 { f32 m[3][3]; } Mat33;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

void FUN_001419e8(Mat33 *m, s32 axis, s16 angle)
{
    f32 c = FUN_00142c98(angle);
    f32 s = FUN_00142d50(angle);
    f32 t;

    switch (axis) {
    case 0:
        t = c * m->m[0][1] - s * m->m[0][2];
        m->m[0][2] = s * m->m[0][1] + c * m->m[0][2];
        m->m[0][1] = t;
        t = c * m->m[1][1] - s * m->m[1][2];
        m->m[1][2] = s * m->m[1][1] + c * m->m[1][2];
        m->m[1][1] = t;
        t = c * m->m[2][1] - s * m->m[2][2];
        m->m[2][2] = s * m->m[2][1] + c * m->m[2][2];
        m->m[2][1] = t;
        break;
    case 1:
        t = c * m->m[0][0] + s * m->m[0][2];
        m->m[0][2] = -s * m->m[0][0] + c * m->m[0][2];
        m->m[0][0] = t;
        t = c * m->m[1][0] + s * m->m[1][2];
        m->m[1][2] = -s * m->m[1][0] + c * m->m[1][2];
        m->m[1][0] = t;
        t = c * m->m[2][0] + s * m->m[2][2];
        m->m[2][2] = -s * m->m[2][0] + c * m->m[2][2];
        m->m[2][0] = t;
        break;
    case 2:
        t = c * m->m[0][0] - s * m->m[0][1];
        m->m[0][1] = s * m->m[0][0] + c * m->m[0][1];
        m->m[0][0] = t;
        t = c * m->m[1][0] - s * m->m[1][1];
        m->m[1][1] = s * m->m[1][0] + c * m->m[1][1];
        m->m[1][0] = t;
        t = c * m->m[2][0] - s * m->m[2][1];
        m->m[2][1] = s * m->m[2][0] + c * m->m[2][1];
        m->m[2][0] = t;
        break;
    }
}
