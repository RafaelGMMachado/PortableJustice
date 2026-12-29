/* FUN_00131448: colisao de um golpe com o alvo: freia o projetil e marca o dono. Irma de FUN_00130f18 e
 * FUN_00131d08. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef struct A {
    char pad0[4];
    void *h4;
    char pad8[4];
    s32 fC;
} A;

typedef struct B {
    char pad0[4];
    void *h4;
    f32 f8;
    char padC[4];
    s32 f10;
} B;

typedef void *(*GetFn)(void *);
typedef s32 (*AngFn)(void *);
typedef V3 (*VecFn)(void *);
typedef void (*VecOut)(V3 *, void *);

extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern f32 FUN_00187d78(void *, void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline s32 angle(Obj *o) { VEntry *e = &o->vt[3]; return ((AngFn)e->f)((char *)o + e->d); }

static inline Obj *body(Obj *o) { VEntry *e = &o->vt[35]; return ((GetFn)e->f)((char *)o + e->d); }

/* Retorno de struct gravado direto no destino (no EE o ponteiro vai em a0). */
static inline void vel_to(V3 *r, Obj *o) {
    VEntry *e = &o->vt[5];
#ifdef __mips__
    ((VecOut)e->f)(r, (char *)o + e->d);
#else
    *r = ((VecFn)e->f)((char *)o + e->d);
#endif
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

void EffectManhunterBlock_v3(A *a0, B *a1)
{
    Obj *me;
    Obj *o;
    void *h;
    VEntry *e;

    me = handle_target(&a0->h4);
    o = handle_target(&a1->h4);
    if (!(a1->f10 & 0x20)) {
        if (o != 0) {
            h = handle_target(&a0->h4);
            e = (VEntry *)((char *)o->vt + 8);
            if (-0.1f < FUN_00187d78(h, ((GetFn)e->f)((char *)o + e->d))) {
                if (a1->f10 & 0x8000) {
                    a1->f8 = a1->f8 * 0.5f;
                } else {
                    a1->f8 = 0.0f;
                }
                a0->fC |= 0xE;
            } else if (actor_get_flags(o) & 0x40000000) {
                V3 side;
                V3 vel;
                f32 s = FUN_00142c98(angle(me));
                v3_set(&side, s, FUN_00142d50(angle(me)), 0.0f);
                {
                    V3 *r = &vel;
                    vel_to(r, body(o));
                }
                if (v3_dot(&side, &vel) < 0.0f) {
                    a1->f8 = 0.0f;
                    a0->fC |= 0xE;
                }
            }
        }
    }
}
