/* FUN_00143a00: converte uma matriz de rotacao 3x3 em quaternion (x, y, z, w). */
#include "../include/common.h"

typedef struct Quat { f32 q[4]; } Quat;
typedef struct Mat33 { f32 m[3][3]; } Mat33;
typedef struct I3 { s32 v[3]; } I3;

extern const I3 D_003CB950;

static inline void qset(Quat *d, f32 x, f32 y, f32 z, f32 w)
{
    d->q[0] = x;
    d->q[1] = y;
    d->q[2] = z;
    d->q[3] = w;
}

void FUN_00143a00(Quat *out, Mat33 *a)
{
    f32 q[4];
    f32 tr = a->m[0][0] + a->m[1][1] + a->m[2][2];
    I3 nxt = D_003CB950;
    f32 s;

    if (tr > 0.0f) {
        s = __builtin_sqrtf(tr + 1.0f);
        out->q[3] = s * 0.5f;
        s = 0.5f / s;
        out->q[0] = (a->m[1][2] - a->m[2][1]) * s;
        out->q[1] = (a->m[2][0] - a->m[0][2]) * s;
        out->q[2] = (a->m[0][1] - a->m[1][0]) * s;
    } else {
        s32 i, j, k;

        i = 0;
        if (a->m[1][1] > a->m[0][0]) {
            i = 1;
        }
        if (a->m[2][2] > a->m[i][i]) {
            i = 2;
        }
        j = nxt.v[i];
        k = nxt.v[j];
        s = __builtin_sqrtf(a->m[i][i] - (a->m[j][j] + a->m[k][k]) + 1.0f);
        q[i] = s * 0.5f;
        if (s != 0.0f) {
            s = 0.5f / s;
        }
        q[3] = (a->m[j][k] - a->m[k][j]) * s;
        q[j] = (a->m[i][j] + a->m[j][i]) * s;
        q[k] = (a->m[i][k] + a->m[k][i]) * s;
        qset(out, q[0], q[1], q[2], q[3]);
    }
}
