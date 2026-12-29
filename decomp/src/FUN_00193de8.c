/* FUN_00193de8: procura um ponto livre perto de um alvo para um ator. Testa 24 pontos fixos em volta do alvo;
 * sem ponto valido, testa 12 direcoes em raios crescentes ate a distancia do ator. Devolve posicao e celula.
 * Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Actor { char *vt; } Actor;
typedef struct Spot {
    V3 pos;
    s32 cell;           /* 0xC */
} Spot;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

typedef void *(*PFP)(void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern V3 *FUN_00388bd0(V3 *);
extern s32 FUN_001924c8(V2 *, s32 *, s32 *);
extern s32 FUN_00192620(s32, s32, s32);
extern s32 FUN_001926a8(V3 *, u16, s32);
extern f32 sqrtf(f32);

extern s32 D_003D2110[];
extern s32 D_003D2170[];
extern f32 D_003D20B0[];
extern f32 D_003D20E0[];

static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v2from(V2 *o, V3 *p) { v2set(o, p->x, p->y); }
static inline f32 v2len(V2 *v) { return sqrtf(v->x * v->x + v->y * v->y); }
static inline f32 v3len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

Spot FUN_00193de8(f32 radius, Actor *self, V3 *to, u16 mask)
{
    Spot r;
    V2 tgt;
    V2 cand;
    V3 a;
    V3 d;
    V2 c;
    f32 y;              /* declarado antes de x: decide a ordem dos registradores de float */
    f32 x;
    s32 *p1;
    s32 *p2;
    V2 *q;
    s32 o1, o2;
    s32 o3, o4;
    f32 min;
    f32 len;
    f32 lim;
    s32 found;
    s32 cell;
    s32 i;
    s32 j;

    found = -1;
    o1 = 0;
    o2 = 0;
    FUN_00388bd0(&r.pos);
    min = 1e17f;
    x = to->x;
    y = to->y;
    v2set(&tgt, x, y);
    v2set(&cand, 0.0f, 0.0f);
    if (radius < 0.001f)
        radius = 12.0f;
    v2set((V2 *)&a, x, y);
    p1 = &o1;
    p2 = &o2;
    q = (V2 *)&a;
    {
        s32 c0 = FUN_001924c8(q, p1, p2);

        r.pos = *to;
        r.cell = c0;
    }

    for (i = 0; i < 24; i++) {
        v2set(&cand, to->x + D_003D2110[i], to->y + D_003D2170[i]);
        cell = FUN_001924c8(&cand, &o3, &o4);
        if (!FUN_00192620(cell, 0, -1)) {
            f32 dist;

            a.x = tgt.x - cand.x;
            a.y = tgt.y - cand.y;
            dist = v2len((V2 *)&a);
            if (dist < min) {
                r.pos.x = cand.x;
                r.pos.y = cand.y;
                r.cell = cell;
                min = dist;
                found = i;
            }
        }
        if (i == 7 && found != -1)
            break;
    }
    if (found != -1)
        return r;

    v2from((V2 *)&a, to);
    v3set(&d, 0.0f, 0.0f, 0.0f);
    a.z = 0.0f;
    lim = radius + 48.0f;
    d.x = POS(self)->x - to->x;
    d.y = POS(self)->y - to->y;
    d.z = 0.0f;
    len = sqrtf(d.x * d.x + d.y * d.y + d.z) - lim;
    min = 1e17f;
    while (lim < len) {
        for (j = 0; j < 12; j++) {
            a.x = to->x + lim * D_003D20B0[j];
            a.y = to->y + lim * D_003D20E0[j];
            if (!FUN_001926a8(&a, mask, -1)) {
                d.x = POS(self)->x - a.x;
                d.y = POS(self)->y - a.y;
                len = v3len(&d);
                if (len < min) {
                    r.pos = a;
                    min = len;
                    v2from(&c, &a);
                    found = FUN_001924c8(&c, &o1, &o2);
                    r.cell = found;
                }
            }
        }
        if (found != -1)
            return r;
        lim += 12.0f;
        min = 1e17f;
    }
    return r;
}
