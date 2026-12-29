/* FUN_001f20a8 (EffectTimestop): desacelera cada alvo dentro da esfera e solta particulas as costas dele; fora
   dela, devolve a velocidade normal. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char anim[0x2C0];       /* 0x0A8 */
    s32 player;             /* 0x368 */
    char p36C[0x38C];
    char powers[0x8C];      /* 0x6F8 */
    s32 action;             /* 0x784 */
} Actor;

/* EffectTimestop (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 state;              /* 0x0C */
    V3 pos;                 /* 0x10 */
    f32 radius;             /* 0x1C */
    f32 maxRadius;          /* 0x20 */
    s32 height;             /* 0x24 */
    s32 power;              /* 0x28 */
    s32 timer;              /* 0x2C */
    s32 end;                /* 0x30 */
    s32 duration;           /* 0x34 */
    s32 sound;              /* 0x38 */
    f32 f3C;                /* 0x3C */
    char p40[0x18];
    Handle target[32];      /* 0x58 */
    Actor *o;               /* 0xD8 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))
#define ANG(o) vint(o, 0x18)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern struct { u32 v; } D_003F7278; /* semente do gerador (objeto no C++) */

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern void FUN_001f20a8(Self *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern char D_006C40C0[];
extern f32 sqrtf(f32);
static inline f32 frand(void) { return (f32)(s32)rnd() * 0.000015258789f; }

/* sorteia um vetor na esfera unitaria */
static inline void randvec(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    do {
        v->x = 2.0f * frand() - 1.0f;
        v->y = 2.0f * frand() - 1.0f;
        v->z = 2.0f * frand() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

/* velocidade do tempo do ator (membro devolvido pelo slot 0x150) */
static inline void set_speed(Actor *o, f32 k)
{
    void *t = vptr(o, 0x150);
    VE *e = VENT(t, 0x70);

    ((void (*)(void *, f32))e->f)((char *)t + e->d, k);
}

static inline f32 dist2d(V3 *d, V3 *a, V3 *b)
{
    v3_sub(d, a, b);
    return sqrtf(d->x * d->x + d->y * d->y);
}

static inline s32 inside(Self *self, V3 *d, V3 *b) { return dist2d(d, &self->pos, b) < self->radius; }

/* velocidade do tempo do ator; macro porque o fator e lido depois da primeira chamada virtual */
#define SPEED(o, k)                                                      \
    {                                                                    \
        void *t_ = vptr(o, 0x150);                                       \
        VE *e_ = VENT(t_, 0x70);                                         \
        ((void (*)(void *, f32))e_->f)((char *)t_ + e_->d, k);           \
    }

void FUN_001f20a8(Self *self)
{
    V3 d, dir, off, p, vel, back, t, u, r;
    Handle *h = self->target;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (h->p) {
            Actor *o = handle_target(h);

            if (actor_get_flags(o) & ((s64)0x8000 << 23)) {
                SPEED(o, 1.0f - (1.0f - self->f3C) * 0.2f);
            } else {
                SPEED(o, self->f3C);
            }
            if (inside(self, &d, POS(o))) {
                s32 yaw = ANG(o);
                f32 dist;

                v3_set(&dir, FUN_00142c98(yaw), FUN_00142d50(yaw), 0.0f);
                dist = vflt(o, 0x28) * 1.6f;
                if ((actor_get_flags(o) & ((s64)0x8000 << 21)) || (actor_get_flags(o) & ((s64)0x8000 << 19))) {
                    s32 lo = yaw - 0x3FFF;
                    s32 hi = yaw + 0x3FFF;
                    s32 j;

                    for (j = 0; j < 10; j++) {
                        s32 ang = lo + (s32)rnd() % (hi - lo);

                        v3_set(&off, FUN_00142c98(ang) * dist, FUN_00142d50(ang) * dist, 0.0f);
                        v3_add(&p, POS(o), &off);
                        p.z += vflt(o, 0x38) * 0.5f;
                        v3_mul(&back, &dir, -20.0f);
                        randvec(&r);
                        u = r;
                        v3_mul(&t, &u, 5.0f);
                        v3_sub(&vel, &back, &t);
                        particle_add(D_006C40C0, &p, &vel, 0.0f);
                    }
                }
            } else {
                set_speed(o, 1.0f);
            }
        }
        h++;
    }
}
