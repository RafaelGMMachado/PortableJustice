#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Xf {
    char p0[4];
    f32 sx;      /* 0x04 */
    f32 sy;      /* 0x08 */
    f32 sz;      /* 0x0C */
    char p1[0x34];
    f32 m[9];    /* 0x44 */
} Xf;

void lib_memset(void *p, s32 v, s32 n);
void FUN_00142930(void *dst, f32 *src);
void FUN_00141040(void *a, void *b, void *c);

static inline void mzero(f32 *p) { lib_memset(p, 0, 0x24); }

void FUN_00108be8(Xf *o, void *arg1)
{
    f32 a[9];
    f32 b[9];
    f32 *pb;

    mzero(a);
    mzero(b);
    pb = b;
    a[0] = o->m[0] * o->sx;
    a[3] = o->m[3] * o->sx;
    a[6] = o->m[6] * o->sx;
    a[1] = o->m[1] * o->sy;
    a[4] = o->m[4] * o->sy;
    a[7] = o->m[7] * o->sy;
    a[2] = o->m[2] * o->sz;
    a[5] = o->m[5] * o->sz;
    a[8] = o->m[8] * o->sz;
    FUN_00142930(pb, o->m);
    FUN_00141040(arg1, a, pb);
}
