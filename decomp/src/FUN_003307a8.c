#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f64 x, y; } Pt;
typedef struct { f32 x, y; } V2;

extern f64 lib_fptodp(f32 v);           /* fptodp */
extern f64 lib_dpadd(f64 a, f64 b);    /* dpadd */
extern f64 lib_dpsub(f64 a, f64 b);    /* dpsub */
extern f64 lib_dpmul(f64 a, f64 b);    /* dpmul */
extern f64 lib_dpdiv(f64 a, f64 b);    /* dpdiv */
extern s32 lib_dpcmp(f64 a, f64 b);    /* dpcmp */

static inline f64 sub(f64 a, f64 b)
{
    return lib_dpsub(a, b);
}

/* 0 = ponto dentro do polígono, 1 = fora (cruzamentos de um raio). */
s32 FUN_003307a8(Pt *poly, s32 n, V2 *pt)
{
    Pt p1, p2;
    s32 count = 0, i;
    f64 xi;

    p1 = poly[0];
    for (i = 1; i <= n; i++) {
        p2 = poly[i % n];
        {
            f64 v = lib_fptodp(pt->y), a = p1.y, b = p2.y;

            if (lib_dpcmp(a, b) < 0 ? lib_dpcmp(v, a) > 0 : lib_dpcmp(v, b) > 0) {
                f64 v = lib_fptodp(pt->y), a = p1.y, b = p2.y;

                if (lib_dpcmp(a, b) > 0 ? lib_dpcmp(v, a) <= 0 : lib_dpcmp(v, b) <= 0) {
                    f64 v = lib_fptodp(pt->x), a = p1.x, b = p2.x;

                    if (lib_dpcmp(a, b) > 0 ? lib_dpcmp(v, a) <= 0 : lib_dpcmp(v, b) <= 0) {
                        if (lib_dpcmp(p1.y, p2.y) != 0) {
                            xi = lib_dpadd(lib_dpdiv(lib_dpmul(lib_dpsub(lib_fptodp(pt->y), p1.y),
                                                                        lib_dpsub(p2.x, p1.x)),
                                                           sub(p2.y, p1.y)),
                                              p1.x);
                            if (lib_dpcmp(p1.x, p2.x) == 0 || lib_dpcmp(lib_fptodp(pt->x), xi) <= 0)
                                count++;
                        }
                    }
                }
            }
        }
        p1 = p2;
    }
    return (count & 1) ^ 1;
}
