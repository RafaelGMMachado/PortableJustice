#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Edge {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    char pad08[0x3C];
    /* 0x44 */ struct Edge *next;
} Edge;

extern f64 lib_fptodp(f32 v);           /* fptodp */
extern f64 lib_dpadd(f64 a, f64 b);    /* dpadd */
extern f64 lib_dpsub(f64 a, f64 b);    /* dpsub */
extern f64 lib_dpmul(f64 a, f64 b);    /* dpmul */

f64 FUN_003305f0(Edge *poly)
{
    f64 sum = 0.0;
    Edge *e;

    if (poly->next->next) {
        for (e = poly; e->next; e = e->next) {
            Edge *n = e->next;
            f32 x0, y0, x1, y1, a, b;

            x0 = e->x;
            y1 = n->y;
            x1 = n->x;
            y0 = e->y;
            asm("" : : "f"(y0));
            a = x0 * y1;
            b = y0 * x1;
            sum = lib_dpadd(sum, lib_fptodp(a - b));
        }
        sum = lib_dpadd(sum, lib_fptodp(e->x * poly->y - e->y * poly->x));
    }
    return sum;
}
