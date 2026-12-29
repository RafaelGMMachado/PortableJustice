#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct { void *p; } Handle;
typedef struct { s16 r, g, b, a; } Color;
typedef struct {
    u8 pad0[0xA];
    Color c0;
    Color c1;
    u8 pad1A[2];
    f32 sx;
    f32 isx;
    f32 sy;
    f32 isy;
    u8 pad2C[4];
    V3 pos;
} Emitter;
typedef struct {
    u8 pad0[0x58];
    Emitter em;
    Handle target;
    f32 r, g, b, a;
    f32 dr, dg, db, da;
    f32 size, dsize;
    s32 life;
    s32 negative;
} Self;

extern s32 D_003F736C;

extern void *handle_target(Handle *);
extern s32 actor_get_flags(void *);
extern void handle_set(Handle *, void *);
extern void FUN_00173298(Emitter *);
extern void FUN_00182110(Self *);

typedef V3 *(*PosFn)(void *);
typedef f32 (*FltFn)(void *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))
#ifdef __mips__
static inline f32 MINF(f32 a, f32 b) { f32 r; asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 MAXF(f32 a, f32 b) { f32 r; asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 MINF(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 MAXF(f32 a, f32 b) { return a > b ? a : b; }
#endif

/* std::min/std::max por referencia (s16). */
static inline const s16 *mn(const s16 *a, const s16 *b) { return *b < *a ? b : a; }
static inline const s16 *mx(const s16 *a, const s16 *b) { return *a < *b ? b : a; }

/* Os dois ramos do `if (negative)` expandem isto inteiro; o compilador funde as caudas iguais. */
static inline void clamp_rgb(Self *s, f32 lo, f32 hi)
{
    s->r = MAXF(s->r, lo);
    s->g = MAXF(s->g, lo);
    s->b = MAXF(s->b, lo);
    s->r = MINF(s->r, hi);
    s->g = MINF(s->g, hi);
    s->b = MINF(s->b, hi);
}

static inline void v3_add(V3 *out, V3 *a, V3 *b)
{
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void set_size(Emitter *e, f32 w, f32 h)
{
    e->sx = w;
    e->sy = h;
    e->isx = 1.0f / (w * w);
    e->isy = 1.0f / (h * h);
}

static inline s32 handle_ok(Handle *h) { return h->p != 0; }

void LightEffect_v23(Self *self)
{
    V3 sum;
    V3 off;
    s16 hi0[1], lo0[1], hi1[1], lo1[1]; /* constantes temporarias do min/max (vetores: ficam na pilha) */
    void *obj;

    self->r += self->dr;
    self->g += self->dg;
    self->b += self->db;
    self->a += self->da;
    self->size += self->dsize;
    if (self->negative)
        clamp_rgb(self, -255.0f, 255.0f);
    else
        clamp_rgb(self, 0.0f, 255.0f);

    self->em.c0.r = (s16)self->r;
    self->em.c0.g = (s16)self->g;
    self->em.c0.b = (s16)self->b;
    self->em.c0.a = (s16)self->a;
    self->em.c1.r = (s16)self->r;
    self->em.c1.g = (s16)self->g;
    self->em.c1.b = (s16)self->b;
    self->em.c1.a = (s16)self->a;

    hi0[0] = 127;
    lo0[0] = 0;
    self->em.c0.a = *mx(lo0, mn(hi0, &self->em.c0.a));
    hi1[0] = 127;
    lo1[0] = 0;
    self->em.c1.a = *mx(lo1, mn(hi1, &self->em.c1.a));
    self->em.c0.a = self->em.c0.a * 0.25f + 0.5f;
    self->em.c1.a = self->em.c1.a * 0.25f + 0.5f;

    obj = 0;
    set_size(&self->em, self->size, self->size);
    if (handle_ok(&self->target)) {
        if (actor_get_flags(handle_target(&self->target)) & 0x800000)
            handle_set(&self->target, 0);
        obj = handle_target(&self->target);
    }
    if (obj) {
        V3 *p = VCALL(PosFn, (Obj *)obj, 1);

        off.z = VCALL(FltFn, (Obj *)obj, 7) * 1.1f;
        off.x = 0.0f;
        off.y = 0.0f;
        v3_add(&sum, p, &off);
        self->em.pos = sum;
    }
    FUN_00173298(&self->em);
    if (obj == 0 && self->life < 0)
        FUN_00182110(self);
    else if (self->life > 0 && D_003F736C >= self->life)
        FUN_00182110(self);
}
