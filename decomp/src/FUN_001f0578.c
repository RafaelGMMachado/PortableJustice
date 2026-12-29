#include "../include/function_names.h"
#include "../include/common.h"

/* Power::EffectHeal: aviva o emissor enquanto dura e leva a luz ate' o osso 9 do dono. Nomes sao hipoteses. */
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
static inline void sub_init(Sub *s)
{
    V3 a;
    V3 b;

    s->on = 0;
    s->id = 0;
    lib_memset(s->mat, 0, 0x30);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(s, &a, &b);
}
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

extern s32 D_003F736C;
extern V3 FUN_001894d0(void *, s32);
extern void Power_GlowOscillator_v2(void *);
extern void FUN_00173298(void *);

static inline s32 h_ok(H *h) { return h->p != 0; }

void Power_EffectHeal_v1(Heal *self)
{
    if (D_003F736C < self->end)
        Power_GlowOscillator_v2(self->ring);
    if (h_ok(&self->emit)) {
        Emit *e = handle_target(&self->emit);

        e->pos = FUN_001894d0(handle_target(&self->h), 9);
        FUN_00173298(e->node);
    }
}
