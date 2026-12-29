/* Efeito temporizado preso a um ator: marcas no chão, dois anéis de 60 partículas e som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

typedef struct Timer {
    s32 start;
    f32 t;
} Timer;

typedef struct Obj {
    char pad0[4];
    H owner;            /* 0x04 */
    char *vt;           /* 0x08 */
    f32 len;            /* 0x0C */
    Timer timer;        /* 0x10 */
    V3 f18;             /* 0x18 */
    V3 off;             /* 0x24 */
    s32 marks;          /* 0x30 */
    s32 snd;            /* 0x34 */
} Obj;

typedef void *(*PFP)(void *);

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define GET(h) ((char *)FUN_0025a298(h))

extern char D_003CABC8[];
extern char D_003CABD8[];
extern char D_004D4A20[];
extern char D_004D4A78[];
extern u32 D_003F7278;
extern struct { s32 n; } D_003F736C;

extern void *lump_get_entry(char *, char *, s32);
extern void *handle_target(H *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a36b8(s32);
extern f32 lib_sinf(f32); /* seno */
extern f32 sqrtf(f32);        /* FUN_0036e610 */
extern void floor_sprite_add_rotated(BYREF(V3), s16, s32, s32, s32, f32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern f32 FUN_003837c0(Timer *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    V3 *p = b;

    v3set(r, a->x + b->x, a->y + p->y, a->z + p->z);
}

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}
static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline void sphere(V3 *out, V3 *t)
{
    v3set(t, 0.0f, 0.0f, 0.0f);
    do {
        v3set(t, srnd(), srnd(), srnd());
    } while (t->x * t->x + t->y * t->y + t->z * t->z > 1.0f);
    *out = *t;
}

static inline f32 envelope(Timer *tm, f32 len)
{
    f32 k = 1.0f;
    f32 end = len - 2.0f;
    f32 t = tm->t;

    if (t < 0.5f)
        k = t / 0.5f;
    else if (t > end)
        k -= (t - end) * 0.5f;
    else
        k += lib_sinf((t - 0.5f) * 1.5f * 3.1415927f) * 0.1f;
    return k;
}

static inline void timer_step(Timer *t)
{
    t->t += (D_003F736C.n - t->start) * (1.0f / 60.0f);
    t->start = D_003F736C.n;
}

s32 EffectHydrantWaterSpray_v2(Obj *self)
{
    V3 pos;
    V3 vel;
    V3 center;
    V3 p;
    V3 d;
    V3 t1;
    V3 t2;
    Timer *tm;
    f32 k;
    f32 end;
    f32 t;
    f32 radius;
    s32 i;

    if (self->snd == -1) {
        void *snd = lump_get_entry(D_003CABC8, D_003CABD8, 1);

        pos = *POS(GET(&self->owner));
        self->snd = FUN_001a4640(snd, &pos, 1.0f);
        FUN_001a36b8(self->snd);
    }
    v3set(&pos, 0.0f, 0.0f, 0.0f);
    v3set(&vel, 0.0f, 0.0f, 0.0f);
    v3add(&center, POS(GET(&self->owner)), &self->off);
    k = envelope(&self->timer, self->len);
    if (self->marks < 10 && self->len * self->marks * 0.1f < ({ Timer *q = &self->timer; q->t; })) {
        f32 s;

        pos = center;
        v3set(&vel, frnd() - 0.5f, frnd() - 0.5f, 0.0f);
        s = sqrtf(vel.x * vel.x + vel.y * vel.y);
        s = k * ((frnd() * 2.0f + 2.0f) * 20.700001f / s);
        pos.x += vel.x * s;
        pos.y += vel.y * s;
        floor_sprite_add_rotated(BYREF_ARG(pos), irand(), 1, 0, 0, (frnd() * 0.5f + 0.5f) * 12.0f);
        self->marks++;
    }
    radius = k * 208.26f;
    for (i = 0; i < 60; i++) {
        f32 h;
        f32 s;

        sphere(&d, &t1);
        v3add(&p, &center, &d);
        pos = p;
        h = fmin_s(1.0f, frnd() + frnd()) * radius;
        vel.x = frnd() - 0.5f;
        vel.y = frnd() - 0.5f;
        vel.z = frnd() - 0.5f + frnd() * 12.0f;
        pos.z = fmax_s(center.z, pos.z) + h;
        s = sqrtf(vel.x * vel.x + vel.y * vel.y);
        s = k * (h / radius) * (20.700001f / s + (frnd() - 0.5f) * 6.071999f);
        vel.x *= s;
        vel.y *= s;
        particle_add(D_004D4A20, &pos, &vel, 0.0f);
    }
    for (i = 0; i < 60; i++) {
        f32 h;
        f32 s;

        sphere(&d, &t2);
        v3add(&p, &center, &d);
        pos = p;
        h = fmin_s(1.0f, frnd() + frnd()) * radius;
        vel.x = frnd() - 0.5f;
        vel.y = frnd() - 0.5f;
        vel.z = 0.0f;
        pos.z = fmax_s(center.z, pos.z) + h;
        s = sqrtf(vel.x * vel.x + vel.y * vel.y);
        s = k * (h / radius) * (20.102951f / s + (frnd() - 0.5f) * 9.196995f);
        vel.x *= s;
        vel.y *= s;
        particle_add(D_004D4A78, &pos, &vel, 0.0f);
    }
    timer_step(&self->timer);
    if (FUN_003837c0(&self->timer) > self->len) {
        floor_sprite_add_rotated(BYREF_ARG(center), irand(), 1, 0, 0, (frnd() * 2.0f + 2.0f) * 12.0f);
        if (self) {
            VE *e = (VE *)(self->vt + 0xA8);

            ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
        }
    }
    return 1;
}
