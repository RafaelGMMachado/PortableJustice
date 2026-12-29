#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 index; void *fn; } VE;
typedef struct { char *vt; } Obj;

typedef struct Self {
    char pad0[4];
    char alvo[4];       /* 0x04: referencia ao dono */
    char *vt;           /* 0x08 */
    f32 raio;           /* 0x0C */
    f32 dano;           /* 0x10 */
    s32 tremor;         /* 0x14 */
    u64 ignora;         /* 0x18 */
} Self;

extern Obj *handle_target(void *h);
extern void FUN_00155c80(V3 *pos, f32 forca, s32 a, s32 b, s32 c, s32 d);
extern void FUN_00181bb8(s64 *mask);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *min, V3 *max, Obj **lista, s32 n);
extern u64 actor_get_flags(Obj *o);
extern void *EffectExplodeOnDeath_type(void);
extern void FUN_00163408(f32 a, f32 b, Obj *o, Obj *de, u32 flags, s32 c, f32 *d, s32 *e, V3 *f);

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

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Quando o chao do dono chega a altura do impacto: treme a tela, acerta todos
 * os objetos no cubo em volta (menos o dono e os ignorados) e se destroi. */
void EffectExplodeOnDeath_v3(Self *self, const V3 *chao)
{
    Obj *o;
    VE *e;
    Obj *m;
    f32 h;
    V3 lo, hi, r;

    o = handle_target(self->alvo);
    e = (VE *)(o->vt + 0x148);
    m = ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
    e = (VE *)(m->vt + 0x58);
    h = ((f32 (*)(void *))e->fn)((char *)m + e->delta);
    if (h - chao->z <= 0.0f) {
        if (self->tremor) {
            f32 forca = fmin_s(5.0f, self->raio / 30.0f);

            lo = *vpos(handle_target(self->alvo));
            FUN_00155c80(&lo, forca, 0, 0, 0, 0);
        }
        {
            s64 mask = ((s64)0x9002 << 22) | 0x200;
            Obj *list[64];
            s32 i;

            FUN_00181bb8(&mask);
            {
                V3 *pos = vpos(handle_target(self->alvo));

                v3_set(&hi, self->raio, self->raio, self->raio);
                v3_sub(&lo, pos, &hi);
            }
            {
                V3 *pos = vpos(handle_target(self->alvo));

                v3_set(&r, self->raio, self->raio, self->raio);
                v3_add(&hi, pos, &r);
            }
            FUN_00182890(&lo, &hi, list, 0x40);
            FUN_00181bd0();
            for (i = 0; list[i]; i++) {
                Obj *alvo = list[i];

                if (!(actor_get_flags(alvo) & self->ignora)) {
                    Obj *q;
                    VE *t;

                    e = (VE *)(alvo->vt + 0x150);
                    q = ((Obj *(*)(void *))e->fn)((char *)alvo + e->delta);
                    t = (VE *)(q->vt + 0x20);
                    if (!((s32 (*)(void *, void *))t->fn)((char *)q + t->delta, EffectExplodeOnDeath_type()) && alvo &&
                        alvo != handle_target(self->alvo)) {
                        FUN_00163408(self->dano, self->dano, alvo, handle_target(self->alvo), 0x420, 0, 0, 0, 0);
                    }
                }
            }
        }
        if (self) {
            e = (VE *)(self->vt + 0xA8);
            ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
        }
    }
}
