#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct { void *p; } Handle;
typedef struct { Handle h; char pad[12]; } TmpHandle;
typedef struct Def {
    char pad0[8];
    s32 flags;              /* 0x08 */
    f32 step;               /* 0x0C */
    char *vt;               /* 0x10 */
} Def;
typedef struct Self {
    char *vt;               /* 0x00 */
    char pad4[0x54];
    Def *def;               /* 0x58 */
    Handle owner;           /* 0x5C */
    char move[0x48];        /* 0x60 */
    char list[0xC];         /* 0xA8 */
    s16 life;               /* 0xB4 */
    s16 delay;              /* 0xB6 */
    char padB8[8];
    s64 mask;               /* 0xC0 */
} Self;
typedef struct Hit {
    Self *owner;
    f32 amount;
    V3 pos;
    u16 flags;
    s32 extra;
} Hit;

extern s32 D_003F75AC;

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern void list_free_all(Handle *);
extern void FUN_00182110(Self *);
extern void FUN_0027d478(Self *, s32);
extern void StandardEffects_v8(char *, Hit *);
extern void StandardExternalForce_v2(char *, Hit *);
#ifdef __mips__
extern void FUN_0027b320(Self *, V3 *, s32, s64);
#else
extern void FUN_0027b320(Self *, V3 *, s32, TargetMask);
#endif

static inline s64 handle_flags(Handle *h, TmpHandle *t)
{
    s64 f;

    t->h.p = 0;
    handle_set(&t->h, handle_target(h));
    f = actor_get_flags(handle_target(&t->h));
    list_free_all(&t->h);
    return f;
}

static inline V3 *vpos(Self *o)
{
    VE *e = (VE *)(o->vt + 8);

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void hit_at(Def *d, V3 *p, V3 *dir)
{
    VE *e = (VE *)(d->vt + 0x18);

    ((void (*)(void *, V3 *, V3 *))e->fn)((char *)d + e->delta, p, dir);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

/* Passo de um projetil: move e testa os pontos do caminho (nomes sao hipoteses). */
void ActorProjectile_v23(Self *self)
{
    TmpHandle t1, t2;

    if (D_003F75AC) {
        Handle *h = &self->owner;

        if ((handle_flags(h, &t1) & 0x100000) && (handle_flags(h, &t2) & 0x800000)) {
            FUN_00182110(self);
            return;
        }
    }
    if (--self->delay < 0) {
        Hit hit;
        V3 a, b, d, p, s;
        f32 t;
        Hit *ph = &hit;

        hit.owner = self;
        ph->amount = 1.0f;
        v3_set(&hit.pos, 0.0f, 0.0f, 0.0f);
        hit.flags = 0;
        hit.extra = 0;
        if (self->def->flags & 4)
            FUN_0027d478(self, 0);
        StandardEffects_v8(self->list, ph);
        StandardExternalForce_v2(self->move, ph);
        a = *vpos(self);
        b = hit.pos;
        FUN_0027b320(self, &b, 0, self->mask);
        b = *vpos(self);
        v3_sub(&d, &b, &a);
        for (t = self->def->step; t <= 1.0f; t += self->def->step) {
            v3_scale(&s, &d, t);
            v3_add(&p, &a, &s);
            hit_at(self->def, &p, &hit.pos);
        }
        if (--self->life <= 0 && !(self->def->flags & 2))
            FUN_00182110(self);
    }
}
