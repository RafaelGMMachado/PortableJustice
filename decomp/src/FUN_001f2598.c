/* FUN_001f2598 (EffectTimestop): refaz a lista de alvos com os atores da caixa em volta da esfera.
   Nomes sao hipoteses. */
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern V3 D_004D5838;
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern void FUN_001f2598(Self *);

/* velocidade do tempo do ator (membro devolvido pelo slot 0x150) */
static inline void set_speed(Actor *o, f32 k)
{
    void *t = vptr(o, 0x150);
    VE *e = VENT(t, 0x70);

    ((void (*)(void *, f32))e->f)((char *)t + e->d, k);
}

extern s64 D_003F7D88;
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
extern s32 EffectFrozen_type(void);
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline s32 is_a(void *t)
{
    VE *e = VENT(t, 0x20);
    char *self = (char *)t + e->d;

    return ((s32 (*)(void *, s32))e->f)(self, EffectFrozen_type());
}

typedef struct Slot { char p00[0x58]; Handle h; } Slot;

static inline s32 hvalid(Handle *h) { return h->p != 0; }

/* no EE a ordem dos parametros decide a ordem dos moves; fora dele vale a ordem da definicao */
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, s32, s32, V3 *);
#define DAMAGE(a, b, x, y, f, v) FUN_00163408(a, b, x, y, f, 0, 0, 0, v)
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, V3 *);
#define DAMAGE(a, b, x, y, f, v) FUN_00163408(x, y, a, b, f, 0, 0, 0, v)
#endif

void FUN_001f2598(Self *self)
{
    V3 lo, hi, t, a, b;
    Actor *list[32];
    s32 n;
    s32 i;
    s32 k;

    v3_zero(&lo);
    v3_zero(&hi);
    hi = self->pos;
    lo = hi;
    v3_set(&a, 1.0f, 1.0f, 0.1f);
    v3_mul(&t, &a, self->radius);
    v3_sub(&lo, &lo, &t);
    v3_set(&b, 1.0f, 1.0f, 0.1f);
    v3_mul(&t, &b, self->radius);
    v3_add(&hi, &hi, &t);
    {
        s64 old = D_003F7D88;

        D_003F7D88 = ((s64)0x8002 << 22) | 0x200;
        FUN_00182890(&lo, &hi, list, 32);
        D_003F7D88 = old;
    }
    for (i = 0; i < 32; i++) {
        if (hvalid(&((Slot *)((Handle *)self + i))->h)) {
            set_speed(handle_target(&((Slot *)((Handle *)self + i))->h), 1.0f);
            handle_set(&self->target[i], 0);
        }
    }
    n = 0;
    for (k = 0; list[k]; k++) {
        Actor *o = list[k];

        if (!is_a(vptr(o, 0x150))) {
            if (actor_get_flags(o) & ((s64)0x8000 << 18)) {
                handle_set(&self->target[n], o);
                n++;
            } else if ((actor_get_flags(o) & ((s64)0x8000 << 21)) || (actor_get_flags(o) & ((s64)0x8000 << 19))) {
                if (self->radius < self->maxRadius)
                    DAMAGE(o, self->o, 0.0f, 0.0f, 0x8000020, &D_004D5838);
                handle_set(&self->target[n], o);
                n++;
            }
        }
    }
}
