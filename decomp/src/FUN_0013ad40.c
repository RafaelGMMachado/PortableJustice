/* FUN_0013ad40 (EffectLassoCapture): acrescenta ao laço os atores perto do primeiro alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x49C];
    void *rope;             /* 0x4A0 */
} Actor;

/* EffectLassoCapture (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 f0C;                /* 0x0C */
    s32 kind;               /* 0x10 */
    f32 f14;                /* 0x14 */
    s32 f18;
    f32 radius;             /* 0x1C */
    void *rope;             /* 0x20 */
    Actor *hero;            /* 0x24 */
    s32 count;              /* 0x28 */
    s32 sound;              /* 0x2C */
    Handle target[11];      /* 0x30 */
    f32 scale;              /* 0x5C */
    s32 max;                /* 0x60 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

#define POS(o) ((V3 *)vptr(o, 0x8))
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern f32 sqrtf(f32);
extern s64 D_003F7D88;
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern s32 EffectNoLasso_type(void);
extern void lasso_capture_nearby(Self *);
extern void *lib_memset(void *, s32, s32);
typedef struct Part { char p00[0xC]; s32 f0C; } Part;

/* consulta por typeid ao componente do ator (slot 0x150) */
static inline Part *part_of(void *t)
{
    VE *e = VENT(t, 0x20);
    char *self = (char *)t + e->d;

    return ((Part *(*)(void *, s32))e->f)(self, EffectNoLasso_type());
}

typedef struct Slot { char p00[0x30]; Handle h; } Slot;

static inline f32 v3_dist(V3 *d, V3 *a, V3 *b)
{
    v3_sub(d, a, b);
    return sqrtf(d->x * d->x + d->y * d->y + d->z * d->z);
}

static inline void h_init(Handle *h, void *o) { h->p = 0; handle_set(h, o); }
static inline void h_copy(Handle *d, Handle *s) { handle_set(d, handle_target(s)); }
static inline void h_free(Handle *h) { list_free_all(h); }

static inline void v3_dec(V3 *r, V3 *a) { r->x -= a->x; r->y -= a->y; r->z -= a->z; }
static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }

void lasso_capture_nearby(Self *self)
{
    Actor *list[64];
    V3 lo, hi;
    V3 t, a, b;
    Actor **p;
    s32 n;

    if (self->count > self->max || self->count >= 10)
        return;
    lib_memset(list, 0, 0x100);
    v3_zero(&lo);
    v3_zero(&hi);
    hi = *POS(handle_target(self->target));
    lo = hi;
    v3_set(&a, 12.0f, 12.0f, 12.0f);
    v3_mul(&t, &a, self->scale);
    v3_dec(&lo, &t);
    v3_set(&b, 12.0f, 12.0f, 12.0f);
    v3_mul(&t, &b, self->scale);
    v3_inc(&hi, &t);
    {
        s64 old = D_003F7D88;

        D_003F7D88 = ((s64)0x8002 << 22) | 0x100200;
        FUN_00182890(&lo, &hi, list, 64);
        D_003F7D88 = old;
    }
    for (p = list; *p; p++) {
        Actor *o;

        if (self->count > self->max || self->count >= 10)
            return;
        o = *p;
        if (o && (actor_get_flags(o) & ((s64)0x8000 << 21)) && (actor_get_flags(o) & ((s64)0x8000 << 16))) {
            Part *part = part_of(vptr(o, 0x150));

            if (!part || !part->f0C) {
                s32 found = 0;
                s32 j;

                for (j = 0; j < self->count && !found; j++)
                    if (handle_target(&self->target[j]) == o)
                        found = 1;
                if (!found) {
                    V3 *at = POS(o);

                    if (!(v3_dist(&t, at, POS(handle_target(self->target))) > self->scale * 12.0f)) {
                        n = self->count;
                        h_init((Handle *)&t, o);
                        h_copy(&((Slot *)((Handle *)self + n))->h, (Handle *)&t);
                        h_free((Handle *)&t);
                        self->count++;
                    }
                }
            }
        }
    }
}
