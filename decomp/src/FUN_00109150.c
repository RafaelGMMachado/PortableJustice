/* FUN_00109150: passo de integracao de um corpo rigido (orientacao, momento linear e angular).
 * Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V4 { f32 x, y, z, w; } V4;

typedef struct Body {
    char p0[0x1C];
    V4 q;               /* 0x1C */
    V3 lin;             /* 0x2C */
    V3 ang;             /* 0x38 */
    char m44[0x24];     /* 0x44 */
    char v68[0x24];     /* 0x68 */
    V3 omega;           /* 0x8C */
} Body;

extern void FUN_00142ae0(V4 *, V4 *, V4 *);
extern void FUN_00142bb0(V4 *);
extern void FUN_00108af8(void *, V4 *);
extern void FUN_00108be8(Body *, void *);
extern void FUN_00108bc0(Body *, V3 *);

static inline void v4_set(V4 *v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_addto(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }

void FUN_00109150(Body *self, BYREF_PARAM(V3, force), BYREF_PARAM(V3, torque), f32 dt) { BYREF_LOCAL(V3, force) BYREF_LOCAL(V3, torque)
    V4 w;
    V4 dq;

    w.x = self->omega.x;
    w.y = self->omega.y;
    w.z = self->omega.z;
    v4_set(&dq, 0.0f, 0.0f, 0.0f, 0.0f);
    w.w = 0.0f;
    FUN_00142ae0(&dq, &w, &self->q);
    {
        f32 h = dt * 0.5f;
        self->q.w += dq.w * h;
        self->q.x += dq.x * h;
        self->q.y += dq.y * h;
        self->q.z += dq.z * h;
    }
    v3_scale(&force, dt);
    v3_addto(&self->lin, &force);
    v3_scale(&torque, dt);
    v3_addto(&self->ang, &torque);
    FUN_00142bb0(&self->q);
    FUN_00108af8(self->m44, &self->q);
    FUN_00108be8(self, self->v68);
    FUN_00108bc0(self, &self->omega);
}
