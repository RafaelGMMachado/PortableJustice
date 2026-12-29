#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Trail {
    s16 x, y, z, a, b;
} Trail;

typedef struct Self {
    char pad0[8];
    f32 size;               /* 0x08 */
    char padC[0x70 - 0xC];
    f32 speed;              /* 0x70 */
    char pad74[0x82 - 0x74];
    s16 max;                /* 0x82 */
    s16 head;               /* 0x84 */
    s16 tail;               /* 0x86 */
    char pad88[0x4B0 - 0x88];
    Trail *ring;            /* 0x4B0 */
} Self;

extern V3 FUN_00188d68(Self *self);
extern f32 FUN_00188c88(Self *self);

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    f32 x = a->x * k;
    f32 y = a->y * k;
    f32 z = a->z * k;

    r->x = x;
    r->y = y;
    r->z = z;
}

static inline s32 spin(Self *self)
{
    return (s32)((FUN_00188c88(self) - 0.5f) * 16.0f * 14.0f / 60.0f);
}

void FUN_0014b1c0(Self *self)
{
    V3 v;
    V3 d;
    s32 i;
    s32 next;
    Trail *t;

    d = FUN_00188d68(self);
    v3_scale(&v, &d, self->size * self->speed);
    if (v.z < 0.0f)
        v.z = -v.z;
    i = self->head;
    next = i + 1;
    if (next == self->max)
        next = 0;
    if (next != self->tail) {
        t = &self->ring[i];
        t->x = (s32)(v.x * 16.0f);
        t->y = (s32)(v.y * 16.0f);
        t->z = (s32)(v.z * 16.0f);
        t->a = spin(self);
        t->b = spin(self);
        self->head = next;
    }
}
