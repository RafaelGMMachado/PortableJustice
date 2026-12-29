/* FUN_0012f2c0: um golpe: quando o contador acaba, sorteia outra animacao e os efeitos do projetil; depois trata
 * a colisao com o alvo (irma de FUN_00131448). Nomes sao hipoteses. */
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
    char p4[0x780];
    s32 f784;           /* 0x784 */
    char p788[4];
    s32 f78C;           /* 0x78C */
} Obj;

typedef struct Def {
    char p0[4];
    s32 len;
} Def;

typedef struct A {
    char pad0[4];
    void *h4;
    char pad8[4];
    u32 ligado : 1;     /* 0x0C */
    u32 idx : 3;
    s32 tempo;          /* 0x10 */
    Def *defs[5];       /* 0x14 */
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
typedef void (*IntFn)(void *, s32);

extern u32 D_003F7278;
extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern f32 FUN_00187d78(void *, void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00106a88(f32, void *, void *, s32);
#ifdef __mips__
extern void FUN_00122e68(void *, s32, s32, s32, s32, f32, s32, s32, s32, f32, f32, s32);
#else
extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#endif

static inline s32 angle(Obj *o) { VEntry *e = &o->vt[3]; return ((AngFn)e->f)((char *)o + e->d); }

static inline Obj *body(Obj *o) { VEntry *e = &o->vt[35]; return ((GetFn)e->f)((char *)o + e->d); }

static inline Obj *modelo(Obj *o) { VEntry *e = &o->vt[39]; return ((GetFn)e->f)((char *)o + e->d); }

static inline void avisa(Obj *o, s32 n) { VEntry *e = &o->vt[11]; ((IntFn)e->f)((char *)o + e->d, n); }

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

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 ocupado(A *a, Obj *me)
{
    s32 r = 0;

    if (!a->ligado || (me->f784 ^ 15) != 0 || (~me->f78C != 0 && (me->f78C ^ 15) != 0))
        r = 1;
    return r;
}

void EffectFlashBlock_v3(A *a0, B *a1)
{
    Obj *me;
    Obj *o;
    void *h;
    VEntry *e;

    me = handle_target(&a0->h4);
    if (ocupado(a0, me))
        return;
    if (a0->tempo <= 0) {
        Obj *q = handle_target(&a0->h4);
        u16 n;

        avisa(modelo(q), 0x64000032);
        do {
            n = rnd() % 5;
        } while (n == a0->idx);
        a0->idx = n;
        FUN_00106a88(0.02f, (char *)q + 0xA8, a0->defs[a0->idx], 0x802);
        a0->tempo = a0->defs[a0->idx]->len;
#ifdef __mips__
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 4, 6, 2500, 0.25f, 64, 15, 15, 1.0f, 1.0f, 50);
#else
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 4, 6, 2500, 64, 15, 15, 0.25f, 1.0f, 1.0f, 50);
#endif
#ifdef __mips__
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 5, 7, 2500, 0.25f, 64, 15, 15, 1.0f, 1.0f, 50);
#else
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 5, 7, 2500, 64, 15, 15, 0.25f, 1.0f, 1.0f, 50);
#endif
#ifdef __mips__
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 6, 2, 1250, 0.25f, 102, 102, 0, 1.0f, 1.0f, 50);
#else
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 6, 2, 1250, 102, 102, 0, 0.25f, 1.0f, 1.0f, 50);
#endif
#ifdef __mips__
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 7, 3, 1250, 0.25f, 102, 102, 0, 1.0f, 1.0f, 50);
#else
        FUN_00122e68(q, a0->defs[a0->idx]->len * 2, 7, 3, 1250, 102, 102, 0, 0.25f, 1.0f, 1.0f, 50);
#endif
        if ((u32)a0->idx >= 4)
            a0->idx = 0;
        else
            a0->idx++;
    }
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
                }
            }
        }
    }
}
