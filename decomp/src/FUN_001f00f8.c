#include "../include/function_names.h"
#include "../include/common.h"

/* Power::EffectHeal::EffectHeal. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub *, V3 *, V3 *);
static inline void sub_zero(Sub *s)
{
    s->on = 0;
    s->id = 0;
    lib_memset(s->mat, 0, 0x30);
}
/* macro: a e b sao temporarios do chamador e nao dividem a vaga com os locais seguintes */
#define SUB_INIT(s, a, b) \
    sub_zero(s); \
    a.x = 0.0f; a.y = 0.0f; a.z = 0.0f; \
    v3_set(&b, 0.0f, 1.0f, 0.0f); \
    FUN_00383760(s, &a, &b)
extern void handle_set(H *, void *);
static inline void h_init(H *h, void *p) { h->p = 0; handle_set(h, p); }

typedef struct Emit { char p0[0x58]; char node[0x30]; V3 pos; } Emit;
typedef struct Heal {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 rate;       /* 0x0C */
    s32 end;        /* 0x10 */
    Sub sub;        /* 0x14 */
    V3 pt[3];       /* 0x4C */
    u8 alpha;       /* 0x70 */
    s32 ring[13];   /* 0x74 */
    f32 rise;       /* 0xA8 */
    s32 level;      /* 0xAC */
    s32 fB0;        /* 0xB0 */
    s32 fB4;        /* 0xB4 */
    H emit;         /* 0xB8 */
    H hBC;          /* 0xBC */
} Heal;

extern char D_003B8548[];
extern struct { s32 n; } D_003F736C;
extern Heal *Effect_construct(Heal *, void *);
extern void *Power_GlowOscillator_construct(void *, void *, u32, s32, s32, s32, s32, f32);
extern f32 lib_cosf(f32);
extern f32 lib_sinf(f32);
extern s64 actor_get_flags(void *);
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

static inline void pts_init(V3 *p)
{
    s32 n = 2;

    do {
        v3_set(p, 0.0f, 0.0f, 0.0f);
        n--;
        p++;
    } while (n != -1);
}

Heal *Power_EffectHeal_construct(Heal *self, void *owner, s32 time, s32 level, s32 a4, f32 rate)
{
    V3 a, b, v, t;
    s32 i, n;
    f32 life;

    Effect_construct(self, owner);
    self->vt = D_003B8548;
    self->rate = rate * (1.0f / 60.0f);
    SUB_INIT(&self->sub, a, b);
    pts_init(self->pt);
    self->alpha = 255;
    Power_GlowOscillator_construct(self->ring, owner, 0x30C95CD, 3, 10, 0, 0, 0.35f);
    self->level = level;
    self->fB0 = 0;
    self->fB4 = a4;
    h_init(&self->emit, 0);
    h_init(&self->hBC, 0);
    self->end = D_003F736C.n + time;
    n = self->level >= 2;
    if (self->level >= 3) n++;
    if (self->level >= 5) n++;
    for (i = 0; i < n; i++) {
        v3_set(&v, 1.0f, 0.0f, 0.0f);
        {
            f32 ang = (f32)i * (6.2831855f / (f32)n);
            f32 c = lib_cosf(ang);
            f32 s = lib_sinf(ang);
            f32 x = v.x * c + v.y * s;
            f32 y = -v.x * s + v.y * c;

            v.x = x;
            v.y = y;
        }
        self->pt[i] = *({ f32 r = VC(f32, owner, 0x28) + 7.0f; v3_scale(&t, &v, r); &t; });
    }
    self->rise = (VC(f32, owner, 0x38) + 50.0f) / (f32)time;
    life = (f32)time / 60.0f;
    if (actor_get_flags(owner) & 0x100000) {
        v = *POS(handle_target(&self->h));
        v.z += VC(f32, handle_target(&self->h), 0x38) * 0.5f;
        handle_set(&self->emit, LightEffect_construct(FUN_0017b380(0xC8), &v, 0, 0, 205.0f, 149.0f, 12.0f, 255.0f, 205.0f, 149.0f, 12.0f, 255.0f, 100.0f, 70.0f, 1.0f, life));
    }
    return self;
}
