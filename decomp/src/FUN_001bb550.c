/* FUN_001bb550: soma uma luz circular (queda quadrática) na grade 32x32 dos objetos tocados pela caixa */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Grid {
    s16 h[33][40];
    s16 delta[33][32];
} Grid;
typedef struct Res {
    s32 pad0, pad4;
    Grid *grid;
} Res;
typedef struct Obj {
    Res *res;
    s32 pad4;
    V3 lo;
    V3 hi;
    s32 pad20[2];
    s32 ox, oy, oz;
    s32 pad34[2];
} Obj;

extern void FUN_001bb270(void *, V3 *, V3 *, Obj **, s32); /* a definição recebe V3 por valor: ver lá */

static inline void vset(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* No EE a struct por valor chega como ponteiro, e quem chama passa um ponteiro; no i386 ela iria na pilha. */
#ifdef __mips__
s32 FUN_001bb550(void *tree, V3 pos, f32 power, f32 r)
{
#else
s32 FUN_001bb550(void *tree, V3 *at, f32 power, f32 r)
{
    V3 pos = *at;
#endif
    Obj *hits[16];
    V3 mn, mx, q;
    V3 *pp = &pos;
    Obj **hp = hits;
    s32 n;

    vset(&mn, pos.x - r, pos.y - r, pos.z - 1.0f);
    vset(&mx, pos.x + r, pos.y + r, pos.z + 60.0f);
    FUN_001bb270(tree, &mn, &mx, hp, 16);
    for (n = 0; hits[n] != 0; n++) {
        Obj *o = hits[n];
        Grid *g = o->res->grid;
        if (g != 0) {
            f32 width, inv, rc, r2, k, sc;
            s32 i, j, ilo, ihi, jlo, jhi;

            sc = 32.0f;
            width = o->hi.x - o->lo.x;
            width = (f32)(s32)(width * 0.083333336f + 0.5f) * 12.0f;
            inv = 1.0f / width;
            vset(&q, (pp->y - o->oy * 0.25f) * sc * inv + 16.0f, (pp->x - o->ox * 0.25f) * sc * inv + 16.0f, pp->z - o->oz * 0.25f);
            rc = r * sc * inv;
            ilo = (s32)(q.y - r - 1.0f);
            jlo = (s32)(q.x - r - 1.0f);
            r2 = rc * rc;
            if (jlo < 0) jlo = 0;
            jhi = (s32)(q.x + r + 1.0f);
            if (ilo < 0) ilo = 0;
            if (jhi >= 32) jhi = 31;
            k = power / r2;
            ihi = (s32)(q.y + r + 1.0f);
            if (ihi >= 32) ihi = 31;
            for (i = ilo; i <= ihi; i++) {
                for (j = jlo; j <= jhi; j++) {
                    f32 a = j - q.x;
                    f32 b = i - q.y;
                    f32 d2 = a * a + b * b;
                    if (!(r2 < d2)) {
                        s32 v = (s32)(power - d2 * k) + g->delta[i + 1][j];
                        if (v > 0x7FFF)
                            v = 0x7FFF;
                        g->delta[i + 1][j] = v;
                    }
                }
            }
        }
    }
    return n;
}
