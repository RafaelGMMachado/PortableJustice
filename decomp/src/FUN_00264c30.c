#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    s32 f0;
    void *h;                /* 0x04 */
    char pad8[0x10 - 8];
    char f10[0x30 - 0x10];  /* 0x10 */
    s16 f30;                /* 0x30 */
    char pad32[0x58 - 0x32];
    char f58[0xB0 - 0x58];  /* 0x58 */
    s32 count;              /* 0xB0 */
    s8 fB4;                 /* 0xB4 */
} Self;

extern void *handle_target(void **h);
extern s64 actor_get_flags(void *o);
extern void FUN_00181f50(void *o, s32 v);
extern void FUN_00259790(void *o, s32 n, V3 *a, V3 *b);
extern short FUN_00142d70(f32, f32);
extern void emitter_update(V3 *, void *, void *, s32, s32, s32, s32, s32);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

s32 EffectParticleEmitter_v2(Self *self)
{
    V3 a;
    V3 b;

    if (actor_get_flags(handle_target(&self->h)) & ((s64)0x8000 << 17))
        FUN_00181f50(handle_target(&self->h), 600);
    self->count++;
    v3_zero(&a);
    v3_zero(&b);
    FUN_00259790(handle_target(&self->h), self->fB4, &a, &b);
    if (b.x != 0.0f || b.y != 0.0f || b.z != 0.0f) {
        s16 save = self->f30;

        self->f30 -= FUN_00142d70(b.y, b.z);
        emitter_update(&a, self->f58, self->f10, self->count, FUN_00142d70(b.y, b.x), 0, 0, 0);
        self->f30 = save;
    } else {
        emitter_update(&a, self->f58, self->f10, self->count, 0, 0, 0, 0);
    }
    return 1;
}
