#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat4 { f32 m[4][4]; } Mat4;

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

f32 matrix_transform_point_w(V3 *out, Mat4 *m, V3 *v)
{
    V3 p;

    v3_zero(&p);
    p = *v;
    out->x = m->m[0][0] * p.x + m->m[1][0] * p.y + m->m[2][0] * p.z + m->m[3][0];
    out->y = m->m[0][1] * p.x + m->m[1][1] * p.y + m->m[2][1] * p.z + m->m[3][1];
    out->z = m->m[0][2] * p.x + m->m[1][2] * p.y + m->m[2][2] * p.z + m->m[3][2];
    return m->m[0][3] * p.x + m->m[1][3] * p.y + m->m[2][3] * p.z + m->m[3][3];
}
