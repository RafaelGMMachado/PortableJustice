/* FUN_00166b68: distancia de um ponto (x,y) aos segmentos de caminhos (lista D_00575530, filtrada pelo
 * nome `tag`); devolve a distancia/raio ou 0 se estiver sobre um segmento, e a normal em `out`.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Pt { f32 x, y; char pad[0x38]; } Pt;
typedef struct Path { char *name; s32 n; s32 closed; char p0C[8]; Pt *pts; } Path;

asm(".extern D_003F7850, 4");
extern s32 D_003F7850;
extern Path *D_00575530[];

extern s32 lib_strcasecmp(char *, char *);
extern s32 lib_fixunssfsi(f32);
extern float sqrtf(float);

static inline void v2_set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline f32 v2_len(V2 v)
{
    return sqrtf(v.x * v.x + v.y * v.y);
}
static inline void v2_normalize(V2 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y);

    v->x *= s;
    v->y *= s;
}
static inline void v2_unit(V2 *out, V2 *v, f32 len, V2 *w)
{
    f32 s = 1.0f / len;

    v2_set(w, v->x * s, v->y * s);
    *out = *w;
}

f32 FUN_00166b68(f32 r, V3 *org, V3 *out, char *tag)
{
    V2 n0, n1;
    V2 o, a, b, e, t, d1, d2, w1, w2, w3;
    f32 best = r + r;
    f32 bestn = best * -2.0f;
    f32 dist, prod, len, len2;
    s32 i, j, n;
    Path *P;

    o.x = org->x;
    o.y = org->y;
    n0.x = 0.0f;
    n0.y = 0.0f;
    n1.x = 0.0f;
    n1.y = 0.0f;
    for (i = 0; i < D_003F7850; i++) {
        P = D_00575530[i];
        if (tag != 0 && lib_strcasecmp(P->name, tag) != 0)
            continue;
        n = P->n - (P->closed == 0);
        for (j = 0; j < n; j++) {
            v2_set(&a, P->pts[j].x, P->pts[j].y);
            v2_set(&b, P->pts[(j + 1) % P->n].x, P->pts[(j + 1) % P->n].y);
            v2_set(&e, b.x - a.x, b.y - a.y);
            if (!(__builtin_fabsf(e.x) < 1e-5f) || !(__builtin_fabsf(e.y) < 1e-5f)) {
                v2_normalize(&e);
                t = e;
                v2_set(&t, e.y, -e.x);
                v2_set(&d1, o.x - a.x, o.y - a.y);
                v2_set(&d2, o.x - b.x, o.y - b.y);
                prod = (d1.x * e.x + d1.y * e.y) * (d2.x * e.x + d2.y * e.y);
                dist = d1.x * t.x + d1.y * t.y;
                if (prod > 0.0f) {
                    if (dist >= 0.0f) {
                        v2_set(&w1, d1.x, d1.y);
                        len = sqrtf(w1.x * w1.x + w1.y * w1.y);
                        if (len < best) {
                            best = len;
                            v2_unit(&n0, &w1, best, &w2);
                        }
                        v2_set(&w2, o.x - b.x, o.y - b.y);
                        len2 = sqrtf(w2.x * w2.x + w2.y * w2.y);
                        if (len2 < best) {
                            best = len2;
                            v2_unit(&n0, &w2, best, &w3);
                        }
                    }
                } else if (__builtin_fabsf(dist) < 0.0001f) {
                    if (out) {
                        out->x = t.x;
                        out->y = t.y;
                        out->z = 0.0f;
                    }
                    return 0.0f;
                } else if (dist < 0.0f) {
                    if (bestn < dist) {
                        n1 = t;
                        bestn = dist;
                    }
                } else {
                    if (dist < best) {
                        n0 = t;
                        best = dist;
                    }
                }
            }
        }
    }
    if (-best < bestn) {
        if (out) {
            out->x = n1.x;
            out->y = n1.y;
            out->z = 0.0f;
        }
        return 0.0f;
    }
    if (out) {
        out->x = n0.x;
        out->y = n0.y;
        out->z = 0.0f;
    }
    return best / r;
}
