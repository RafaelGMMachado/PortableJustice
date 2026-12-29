/* Desloca um quarto das particulas vivas de um anel na direcao do angulo dado (hipotese). */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Part { u16 unk0[3]; u16 x; u16 y; } Part;
typedef struct Self {
    char pad[0x7E];
    s16 dx;         /* 0x7E */
    s16 dy;         /* 0x80 */
    s16 count;      /* 0x82 */
    s16 tail;       /* 0x84 */
    s16 head;       /* 0x86 */
    char pad88[0x428];
    Part *parts;    /* 0x4B0 */
} Self;

extern f32 FUN_00142c98(s32 angle);
extern f32 FUN_00142d50(s32 angle);
extern u32 FUN_00188c60(Self *self);
extern f32 sqrtf(f32 x);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 v3_dot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3_normalize(V3 *v) {
    f32 inv = 1.0f / sqrtf(v3_dot(v, v));

    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void FUN_0014b070(Self *self, s32 angle) {
    V3 v;
    s32 i;
    s32 phase;

    v3_set(&v, FUN_00142c98(angle), FUN_00142d50(angle), 0.0f);
    i = self->head;
    v3_normalize(&v);
    self->dx = v.x * 3.7333333f;
    self->dy = v.y * 3.7333333f;
    phase = FUN_00188c60(self) & 3;
    while (i != self->tail) {
        Part *p = &self->parts[i];

        if ((i & 3) == phase) {
            p->x += self->dx;
            p->y += self->dy;
        }
        i++;
        if (i == self->count) {
            i = 0;
        }
    }
}
