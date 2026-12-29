#include "../include/function_names.h"
struct tbl { char pad[8]; short n; };
extern int FUN_001085e0(void *);
extern void anim_blend_poses(void *, int);
extern void FUN_00140fb0(void *);
extern void FUN_00104f40(struct tbl *, int, void *);
extern struct tbl D_004BECC0;
static __inline__ int *pmax(int *a, int *b) { return *a < *b ? b : a; }
static __inline__ int *pmin(int *a, int *b) { return *b < *a ? b : a; }

void FUN_00107ef8(struct tbl **o, int v, void *w)
{
    int pad;
    struct tbl *t;
    asm("" : "=m"(pad));
    if (!FUN_001085e0(o) || !o) {
        FUN_00140fb0(w);
        return;
    }
    if (*o == 0) {
        anim_blend_poses(o, 0);
    }
    t = *o;
    if (t == 0) {
        t = &D_004BECC0;
    }
    {
        int lo = 0, hi;
        v = *pmax(&v, &lo);
        hi = t->n - 1;
        v = *pmin(&v, &hi);
    }
    FUN_00104f40(t, v, w);
}
