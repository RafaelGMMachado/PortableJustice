#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s32 pad0[2];
    void *vtbl;
    V3 pos;
    f32 radius;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    u16 f38;
    u16 f3A;
    s32 f3C;
} Obj;

extern void Effect_construct(Obj *self, void *actor);
extern f32 world_ground_height(s32 world, V3 *pos, f32 r);
extern s32 FUN_001bb488(s32 world, V3 *pos, V3 *out, f32 r);
extern struct { s32 v; } D_003F7368;
extern struct { s32 v; } D_003F736C;
extern char D_003B8C80[];

/* abs.s em asm: com __builtin_fabsf o reorg leva o "li 1" para o delay slot do bc1. */
static inline f32 fabs_(f32 x)
{
#ifdef __mips__
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
#else
    return __builtin_fabsf(x);
#endif
}

Obj *Power_EffectShockWave_construct(Obj *self, void *actor, const V3 *pos, s32 a3, s32 t0, s32 t1, u16 t2, u16 t3, f32 radius, s32 st)
{
    V3 tmp;
    V3 hit;
    f32 h;

    Effect_construct(self, actor);
    self->vtbl = D_003B8C80;
    self->pos = *pos;
    self->radius = radius;
    self->f1C = a3;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = t1;
    self->f2C = 0;
    self->f30 = D_003F736C.v;
    self->f34 = 0;
    self->f38 = t2;
    self->f3A = t3;
    self->f3C = st;
    tmp = *pos;
    h = world_ground_height(D_003F7368.v, &tmp, 6.0f);
    {
        s32 r = 1;
        if (!(fabs_(h - pos->z) >= 144.0f)) r = 0;
        self->f24 = r;
    }
    tmp = *pos;
    self->f20 = FUN_001bb488(D_003F7368.v, &tmp, &hit, 8.0f) != 0;
    if (self->f20) {
        self->f24 = 0;
    }
    self->f2C = t0;
    return self;
}
