/* FUN_001131c8: mistura cada vertice da linha com o da linha anterior (peso t) e guarda a posicao. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Vert {
    V3 pos;
    f32 padC;
    V3 prev;        /* 0x10 */
    char pad1C[0x14];
} Vert;
typedef struct Self {
    char pad0[0x39C];
    Vert *vert;     /* 0x39C */
    char pad3A0[8];
    u32 width;      /* 0x3A8 */
} Self;

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

void FUN_001131c8(Self *self, s32 row, f32 t)
{
    f32 s = 1.0f - t;
    u32 i = row * self->width;
    u32 end = i + self->width;

    for (; i < end; i++) {
        V3 sum, a, b;

        self->vert[i].pos = *({
            v3_set(&a, self->vert[i - self->width].pos.x * t, self->vert[i - self->width].pos.y * t,
                   self->vert[i - self->width].pos.z * t);
            v3_set(&b, self->vert[i].pos.x * s, self->vert[i].pos.y * s, self->vert[i].pos.z * s);
            v3_set(&sum, a.x + b.x, a.y + b.y, a.z + b.z);
            &sum;
        });
        self->vert[i].prev = self->vert[i].pos;
    }
}
