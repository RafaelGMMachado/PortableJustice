#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f64 x, y; } Pt;

extern f64 lib_fptodp(f32 v);           /* fptodp */
extern f64 lib_dpadd(f64 a, f64 b);    /* dpadd */
extern f64 lib_dpsub(f64 a, f64 b);    /* dpsub */
extern f64 lib_dpmul(f64 a, f64 b);    /* dpmul */

f64 FUN_003304f8(s32 n, Pt *p)
{
    f64 sum = 0.0;
    s32 i;

    if (n >= 3) {
        for (i = 1; i < n; i++)
            sum = lib_dpadd(sum, lib_dpsub(lib_dpmul(p[i].x, p[i + 1].y), lib_dpmul(p[i].y, p[i + 1].x)));
        sum = lib_dpadd(sum, lib_dpsub(lib_dpmul(p[n].x, p[1].y), lib_dpmul(p[n].y, p[1].x)));
    }
    return sum;
}
