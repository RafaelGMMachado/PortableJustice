/* FUN_00194358: move um ator para perto de um alvo: testa 24 pontos em volta dele e escolhe o ponto valido
 * mais proximo do alvo; sem ponto valido, avanca na direcao do alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Actor { char *vt; } Actor;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })

typedef void *(*PFP)(void *);
typedef void (*PFV2)(void *, V3 *, s32);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern s32 FUN_001924c8(V2 *, s32 *, s32 *);
extern s32 FUN_00192620(s32, s32, s32);
extern u32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);

extern s32 D_003D2110[];
extern s32 D_003D2170[];

static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3sum(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }

static inline void v3copy(V3 *o, V3 *a) { *o = *a; }

static inline void v2from(V2 *o, V3 *p) { v2set(o, p->x, p->y); }

static inline f32 v2len(V2 *v) { return sqrtf(v->x * v->x + v->y * v->y); }


static inline f32 rsqrt(f32 v)
{
    union { f32 f; u32 u; } r;

    r.f = v;
    r.u = lib_fixunssfsi((f32)r.u * -0.5f + 1.5973587e9f);
    return r.f;
}

static inline V3 *v3norm(V3 *v)
{
    f32 k = rsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3set(v, v->x * k, v->y * k, v->z * k);
    return v;
}

void FUN_00194358(Actor *self, V3 *to, f32 radius)
{
    V2 best;
    V2 tgt;
    V2 cand;
    V3 a;
    V3 e;
    V3 n;
    V3 w;
    V3 k;
    V2 *q = (V2 *)&a;
    s32 o1, o2;
    s32 o3, o4;
    f32 min;
    s32 found;
    s32 i;
    V3 *p;

    o1 = 0;
    o2 = 0;
    v2set(&best, 0.0f, 0.0f);
    v2set(&cand, 0.0f, 0.0f);
    v2from(&tgt, to);
    v2from((V2 *)&a, to);
    found = -1;
    FUN_001924c8(q, &o1, &o2);
    min = 1e17f;
    v2from((V2 *)&a, POS(self));
    FUN_001924c8(q, &o1, &o2);

    for (i = 0; i < 24; i++) {
        cand.x = POS(self)->x + D_003D2110[i];
        cand.y = POS(self)->y + D_003D2170[i];
        if (!FUN_00192620(FUN_001924c8(&cand, &o3, &o4), 0, -1)) {
            f32 len;

            a.x = tgt.x - cand.x;
            a.y = tgt.y - cand.y;
            len = v2len((V2 *)&a);
            if (len < min) {
                best = cand;
                min = len;
                found = i;
            }
        }
        if (i == 7 && found != -1)
            break;
    }

    if (found != -1) {
        void *m;
        void *c;

        a.x = best.x;
        q->y = best.y;
        ((V3 *)q)->z = 0.0f;
        m = VCALL(PFP, self, 0x120);
        c = VCALL(PFP, m, 0x60);
        VCALL2(PFV2, c, 0x30, &a, 1);
    } else {
        f32 r;
        void *m;
        void *c;

        v3set(&a, 0.0f, 0.0f, 0.0f);
        v3sub(&e, to, POS(self));
        r = radius + 12.0f;
        v3copy(&n, v3norm(&e));
        p = POS(self);
        k = e;
        v3scale(&w, &k, r);
        v3sum(&n, p, &w);
        a = n;
        n = a;
        m = VCALL(PFP, self, 0x120);
        c = VCALL(PFP, m, 0x60);
        VCALL2(PFV2, c, 0x30, &n, 1);
    }
}
