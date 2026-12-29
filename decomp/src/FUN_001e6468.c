/* FUN_001e6468: onda em anel que cresce com o tempo: particulas na circunferencia,
 * som e tremor esporadicos, e autodestruicao no fim. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Self {
    s32 pad0[2];
    VEnt *vt;       /* 0x08 */
    V3 pos;         /* 0x0C */
    f32 radius;     /* 0x18 */
    void *emitter;  /* 0x1C */
    s32 sound;      /* 0x20 */
    s32 pad24;
    s32 sparks;     /* 0x28 */
    s32 duration;   /* 0x2C */
    s32 start;      /* 0x30 */
    s32 lastSound;  /* 0x34 */
    u16 first;      /* 0x38 */
    u16 last;       /* 0x3A */
    s32 step;       /* 0x3C */
} Self;

extern s32 D_003F736C;
extern s32 D_003F7368;
extern u32 D_003F7278;
extern char D_003F8A18[];
extern char D_003D9D78[];
extern char D_003D9D90[];
extern char D_006C3AE8[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void FUN_001bb550(s32, V3 *, f32, f32);

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 *max_ref(s32 *a, s32 *b) {
    return *a < *b ? b : a;
}

static inline s32 imax(s32 a, s32 b) {
    return *max_ref(&a, &b);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 Power_EffectShockWave_v2(Self *self) {
    s32 elapsed = D_003F736C - self->start;
    f32 r = 1.0f - (f32)elapsed / (f32)self->duration;
    s32 last = self->last;
    s32 step;
    s32 half;
    s32 a;

    r = r * r;
    r = (1.0f - r) * (self->radius + 1.0f);
    half = (last / imax(1, (s32)(r * 6.2831855f + 0.5f))) * 2;
    step = imax(self->step * half, 100);
    for (a = self->first; a < last; a += step) {
        V3 dir;
        V3 pos;

        v3_set(&dir, FUN_00142c98(a), FUN_00142d50(a), 0.0f);
        pos = self->pos;
        pos.x += r * dir.x;
        pos.y += r * dir.y;
        particle_add(self->emitter, &pos, &dir, 0.0f);
        if (!(rnd() & 0x7F)) {
            dir.x *= 20.0f;
            dir.y *= 20.0f;
            if (self->sparks != 0) {
                particle_add(D_006C3AE8, &pos, &dir, 0.0f);
            }
            if (self->sound != 0 && D_003F736C - self->lastSound >= 6) {
                V3 d;
                V3 off;

                FUN_001a4640(lump_get_entry(D_003F8A18, (rnd() & 1) ? D_003D9D78 : D_003D9D90, 1),
                             &pos, 0.4f);
                v3_set(&off, 0.0f, 0.0f, 12.0f);
                v3_set(&d, pos.x - off.x, pos.y - off.y, pos.z - off.z);
                FUN_001bb550(D_003F7368, &d, 2000.0f, 48.0f);
                self->lastSound = D_003F736C;
            }
        }
    }
    if (elapsed >= self->duration) {
        if (self != 0) {
            VEnt *e = &self->vt[21];

            ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
        }
    }
    return 1;
}
