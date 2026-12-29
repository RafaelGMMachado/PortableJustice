#include "../include/common.h"

typedef struct { f64 x, y; } Pt;

/* Inverte a ordem dos vértices 1..n. */
void FUN_00330710(s32 n, Pt *pts, f64 *aux)
{
    s32 i, j;

    if (n < 3)
        return;
    for (i = 1, j = n; i < j; i++, j--) {
        Pt t;
        f64 v;

        t = pts[i];
        pts[i] = pts[j];
        pts[j] = t;
        v = aux[i];
        aux[i] = aux[j];
        aux[j] = v;
    }
}
