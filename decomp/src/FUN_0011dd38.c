#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
typedef struct P { char pad[8]; V *vt; } P;
extern void *FUN_0017b380(int);
extern P *EffectShock_construct(void *, O *, float, int, int, int, int, int);
extern void *EffectShock_type(void);

int FUN_0011dd38(O *o, float f, int a, int b, int c, int d, int e)
{
    P *s3 = 0;
    O *p;
    O *q;
    V *v;
    char *x;
    p = o->vt[42].f((char *)o + o->vt[42].d);
    v = p->vt + 4;
    x = (char *)p + v->d;
    if (v->f(x, EffectShock_type()) == 0) {
        s3 = EffectShock_construct(FUN_0017b380(76), o, f, a, b, c, d, e);
        q = o->vt[42].f((char *)o + o->vt[42].d);
        if (q->vt[2].f((char *)q + q->vt[2].d, s3) != 0) {
            return 1;
        }
    }
    if (s3 != 0) {
        s3->vt[21].f((char *)s3 + s3->vt[21].d, 3);
    }
    return 0;
}
