/* FUN_00270ff0: gera a rotacao de correcao quando a inclinacao passa de 10 graus (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char p0[0x118];
    V3 side;                    /* 0x118 */
    V3 back;                    /* 0x124 */
} Self;

extern f32 lib_acosf(f32);
extern void FUN_001423f8(V3 *out, V3 *m, V3 *v);
extern void FUN_00271370(Self *self, V3 *v);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline V3 cross(V3 *a, V3 *b)
{
    V3 r;

    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

static inline f32 dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void FUN_00270ff0(Self *self)
{
    V3 up;
    V3 fwd;
    V3 side;
    V3 right;
    V3 t;
    V3 rot;
    f32 roll;
    f32 pitch;

    v3_set(&up, 0.0f, 0.0f, 1.0f);
    v3_set(&fwd, -self->back.x, -self->back.y, -self->back.z);
    v3_set(&side, self->side.x, self->side.y, self->side.z);
    v3_set(&right, 0.0f, 0.0f, 0.0f);
    v3_set(&t, 0.0f, 0.0f, 0.0f);
    v3_set(&rot, 0.0f, 0.0f, 0.0f);
    right = cross(&fwd, &up);
    t = cross(&right, &fwd);
    roll = lib_acosf(dot(&t, &side)) * 57.2948f - 90.0f;
    if (roll <= -10.0f)
        rot.y = 0.002f;
    if (10.0f <= roll)
        rot.y = -0.002f;
    FUN_001423f8(&t, &self->side, &up);
    pitch = lib_acosf(dot(&fwd, &t)) * 57.2948f - 90.0f;
    if (pitch <= -10.0f)
        rot.x = 0.002f;
    if (10.0f <= pitch)
        rot.x = -0.002f;
    if (10.0f < __builtin_fabsf(pitch) + __builtin_fabsf(roll)) {
        if (rot.x == 0.0f)
            rot.x = pitch < 0.0f ? 0.002f : -0.002f;
        if (rot.y == 0.0f)
            rot.y = roll < 0.0f ? 0.002f : -0.002f;
    }
    if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f)
        FUN_00271370(self, &rot);
}
