/* FUN_00267d88: atualizacao do personagem que se vira para o alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Obj { char *vt; };
struct Rc { char p0[0xC]; s32 fC; };
struct H { struct Rc *p; };
struct Ref {
    struct Obj *obj;        /* 0x00 */
    char p4[0x10];
    u16 h14;                /* 0x14 */
};
struct Self {
    char *vt;               /* 0x000 */
    char c4[0x38];          /* 0x004 */
    char c3C[0x11C];        /* 0x03C */
    char c158[0x60];        /* 0x158 */
    char c1B8[0x60];        /* 0x1B8 */
    char c218[0x24];        /* 0x218 */
    s8 b23C;                /* 0x23C */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV3)(V3 *, void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
/* metodo que devolve V3 por valor: o destino vai escondido em a0 */
#define VVEC(r, o, off) { V3 *r_ = (r); char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((PFV3)e_->f)(r_, o_ + e_->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern void *handle_target(struct H *);
extern s32 FUN_00258c90(void *, V3 *);
extern void StandardAnimation_v2(void *, struct Ref *, f32);
extern f32 StandardActivityMetrics_v17(void *);
extern void StandardAction_v2(void *, struct Ref *);
extern void StandardAction_v5(void *, void *, s32);
extern s32 StandardAction_v11(void *);
extern s32 StandardAction_v12(void *);
extern void StandardBehaviorThread_v2(void *, struct Ref *, s32);
extern void *StandardBehaviorThread_v6(void *);
extern f32 sqrtf(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3addto(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline s32 valid(struct H *h)
{
    s32 r = 0;

    if (h->p)
        r = h->p->fC != 0;
    return r;
}
static inline struct H *target(void *t) { return vget(t, 0x30); }

union Locals {
    struct { V3 v; f32 pad; } s[4];
};
#define S(off) (l.s[(off) >> 4].v)

void ImmobileBehavior_v2(struct Self *self, struct Ref *ref)
{
    union Locals l;
    struct Obj *o = ref->obj;
    struct Obj *t;
    s16 a;

    StandardAnimation_v2(self->c3C, ref, vflt(vget(o, 0x150), 0x68));
    StandardAction_v2(self->c4, ref);
    self->b23C = 1;
    { char *w1 = self->c158; StandardBehaviorThread_v2(w1, ref, StandardAction_v11(self->c4)); }
    self->b23C = 2;
    {
        char *w2 = self->c1B8;
        s32 on = StandardAction_v11(self->c4);

        StandardBehaviorThread_v2(w2, ref, (on & (vint(StandardBehaviorThread_v6(self->c158), 0x20) ^ 1)) != 0);
    }
    if (vint(StandardBehaviorThread_v6(self->c158), 0x20))
        self->b23C = 1;
    t = vget(vget(self, 0x48), 0x30);
    if (StandardAction_v12(self->c4)) {
        if (vint(vget(self, 0x48), 0x40) & 4) {
            if (vint(vget(vget(self, 0x48), 0x30), 0x20)) {
                if (valid(target(t))) {
                    S(0x00) = *POS(handle_target(target(t)));
                    if (StandardActivityMetrics_v17(self->c218) != 0.0f) {
                        f32 k;

                        VVEC(&S(0x20), vget(handle_target(target(t)), 0x148), 0x78)
                        VVEC(&S(0x30), vget(handle_target(target(t)), 0x148), 0x78)
                        v3set(&S(0x10), S(0x20).x, S(0x30).y, 0.0f);
                        {
                            V3 *p = POS(o);
                            V3 *q = POS(handle_target(target(t)));
                            f32 x = p->x - q->x;
                            f32 y = p->y - q->y;

                            k = sqrtf(x * x + y * y);
                        }
                        k = k / StandardActivityMetrics_v17(self->c218);
                        v3scale(&S(0x20), &S(0x10), k);
                        v3addto(&S(0x00), &S(0x20));
                    }
                    a = FUN_00258c90(o, &S(0x00));
                } else {
                    a = FUN_00258c90(o, (V3 *)vget(t, 0x40));
                }
                ref->h14 += (s32)((f32)a * vflt(vget(o, 0x150), 0x68));
            }
        }
    }
    if (StandardAction_v11(self->c4))
        StandardAction_v5(self->c4, o, 1);
    self->b23C = 1;
}
