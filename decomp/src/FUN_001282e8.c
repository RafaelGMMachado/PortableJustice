/* FUN_001282e8: passo de uma interpolacao em n quadros: ao fim destroi o objeto; senao soma
 * o passo ao deslocamento e chama FUN_00186828 no alvo do handle. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void *, s32);
} VEnt;

typedef struct Handle { void *p; } Handle;

typedef struct Self {
    s32 f0;
    Handle h;
    VEnt *vt;
    s32 count;
    s32 frame;
    V3 start;
    V3 vel;
    void *f2C;
    s32 f30;
    s32 f34;
} Self;

extern V3 D_004D5838;

extern void *handle_target(Handle *);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *r, V3 *a, f32 k) {
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_addto(V3 *r, V3 *a) {
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

s32 EffectVelocity_v2(Self *self) {
    V3 d;

    self->frame++;
    if (self->frame >= self->count) {
        if (self != 0) {
            VEnt *e = &self->vt[21];
            e->fn((char *)self + e->delta, 3);
        }
        return 0;
    }
    if (self->f34) {
        v3_sub(&d, &D_004D5838, &self->start);
        v3_scale(&d, &d, 1.0f / self->count);
        v3_addto(&self->vel, &d);
    }
    FUN_00186828(handle_target(&self->h), &self->vel, self->f2C, self->f30, 0, 0);
    return 1;
}
