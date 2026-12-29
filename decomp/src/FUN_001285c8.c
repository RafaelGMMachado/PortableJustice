#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { void *p; } Handle;
typedef struct { f32 x, y, z; } V3;

typedef struct Self {
    s32 f0;
    Handle owner;
    VEnt *vt;
    void *fC;
    s32 f10;
    u32 f14;
    s32 period;
    s32 count;
} Self;

typedef void *(*GetFn)(void *);
typedef s32 (*GetIFn)(void *);
typedef f32 (*GetFFn)(void *);
typedef void (*DtorFn)(void *, s32);

extern struct { u32 seed; } D_003F7278;
extern u8 D_004D5838[];

extern Base *handle_target(Handle *);
extern void FUN_0017e2c0(void *, V3 *, void *, void *, u32, V3 *, V3 *, f32);
extern void particle_add(void *, V3 *, void *, f32);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline void *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline s32 vgeti(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((GetIFn)e->f)(SELFP(o, e));
}

static inline f32 vgetf(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((GetFFn)e->f)(SELFP(o, e));
}

static inline void destroy(Self *self)
{
    if (self) {
        VEnt *e = VENT(self, 0xA8);

        ((DtorFn)e->f)(SELFP(self, e), 3);
    }
}

/* Emite o rastro do ator seguido e encerra o efeito quando o dono some (nomes sao hipoteses). */
s32 EffectBlinkingLight_v2(Self *self)
{
    Handle *h = &self->owner;
    V3 off;
    V3 vel;
    V3 pos;
    V3 *pp;
    V3 *pv;
    void *a;
    void *b;
    void *c;

    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    a = vget((Base *)vget(handle_target(h), 0x138), 0x10);
    pos = *(V3 *)vget(handle_target(h), 0x8);
    pp = &pos;
    b = vget(handle_target(h), 0x18);
    c = vget((Base *)vget((Base *)vget(handle_target(h), 0x120), 0x40), 0x58);
    pv = &vel;
    FUN_0017e2c0(a, pp, b, c, self->f14, &off, pv, vgetf(handle_target(h), 0x78));
    pos.x = vel.x * 1.5f;
    pos.y = vel.y * 1.5f;
    pos.z = vel.z * 1.5f;
    off.x += pos.x;
    off.y += pos.y;
    off.z += pos.z;
    if (++self->count >= self->period) {
        particle_add(self->fC, &off, D_004D5838, 0.0f);
        D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
        self->count = (s32)(D_003F7278.seed >> 16) % self->period;
    }
    if (vgeti((Base *)vget(handle_target(h), 0x138), 0x40) > 0
        || *(s32 *)vget((Base *)vget(handle_target(h), 0x130), 0x30) != 0) {
        destroy(self);
        return 0;
    }
    return 1;
}
