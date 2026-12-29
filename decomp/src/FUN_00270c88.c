/* FUN_00270c88: amortece a velocidade e a reflete quando a inclinacao passa de 10 graus (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char p0[0x118];
    V3 side;                    /* 0x118 */
    V3 back;                    /* 0x124 */
    char p130[0x198 - 0x130];
    V3 vel;                     /* 0x198 */
    char p1A4[0x1B0 - 0x1A4];
    V3 k;                       /* 0x1B0 */
    char p1BC[0x1F8 - 0x1BC];
    V3 force;                   /* 0x1F8 */
} Self;

extern f32 lib_acosf(f32);
extern void FUN_001423f8(V3 *out, V3 *m, V3 *v);
extern void FUN_00271370(Self *self, V3 *v);
extern void FUN_00270ff0(Self *self);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline V3 cross(V3 *a, V3 *b)
{
    V3 r;

    v3_set(&r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
    return r;
}

static inline f32 dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline V3 crossf(V3 *a, f32 bx, f32 by, f32 bz)
{
    V3 r;

    v3_set(&r, a->y * bz - a->z * by, a->z * bx - a->x * bz, a->x * by - a->y * bx);
    return r;
}

void FUN_00270c88(Self *self)
{
    V3 up;
    V3 fwd;
    V3 side;
    V3 right;
    V3 t;
    f32 ang;
    f32 n;

    self->vel.x += self->force.x * self->k.x;
    self->vel.y += self->force.y * self->k.y;
    self->vel.z += self->force.z * self->k.z;
    v3_scale(&self->vel, 0.87f);
    v3_set(&up, 0.0f, 0.0f, 1.0f);
    v3_set(&fwd, -self->back.x, -self->back.y, -self->back.z);
    v3_set(&side, self->side.x, self->side.y, self->side.z);
    /* zero gravado como inteiro (0.0f em IEEE); a releitura abaixo fica em $f20 ate o primeiro teste */
    *(s32 *)&self->vel.z = 0;
    v3_set(&right, 0.0f, 0.0f, 0.0f);
    v3_set(&t, 0.0f, 0.0f, 0.0f);
    n = self->vel.z;
    right = crossf(&fwd, n, n, 1.0f);
    t = cross(&right, &fwd);
    ang = lib_acosf(dot(&t, &side)) * 57.2948f - 90.0f;
    if (ang <= -10.0f && self->vel.y < n)
        self->vel.y = -self->vel.y;
    if (10.0f <= ang && 0.0f < self->vel.y)
        self->vel.y = -self->vel.y;
    FUN_001423f8(&t, &self->side, &up);
    ang = lib_acosf(dot(&fwd, &t)) * 57.2948f - 90.0f;
    if (ang <= -10.0f && self->vel.x < 0.0f)
        self->vel.x = -self->vel.x;
    if (10.0f <= ang && 0.0f < self->vel.x)
        self->vel.x = -self->vel.x;
    {
        V3 v = self->vel;

        FUN_00271370(self, &v);
    }
    FUN_00270ff0(self);
}
