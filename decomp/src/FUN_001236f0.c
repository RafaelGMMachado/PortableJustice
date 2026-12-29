#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char p0[0xC];
    s32 state;              /* 0x0C */
    V3 start;               /* 0x10 */
    V3 end;                 /* 0x1C */
    s32 f28;                /* 0x28 */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern f32 FUN_00142d50(s32);
extern void face_sprite_add(V3 *v, f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s32 h1C, s32 h1E);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void EffectMarsLamp_v1(Self *self)
{
    if (self->state == 1) {
        f32 r = FUN_00142d50(D_003F736C * 0x2EE);
        V3 d;
        f32 t;

        self->f28 = (s32)(r * 6.0f) + 0x18;
        v3_sub(&d, &self->end, &self->start);
        for (t = 0.1f; t < 0.9f; t += 0.1f) {
            V3 p;
            V3 s;

            v3_scale(&s, &d, t);
            v3_add(&p, &self->start, &s);
            face_sprite_add(&p, 12.0f, 18000.0f, 0, 0x80, 0xC8, self->f28, D_003FAC0C, 0, 6);
        }
    }
}
