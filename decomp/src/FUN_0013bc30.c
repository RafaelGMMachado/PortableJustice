#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
typedef struct P { char pad[8]; V *vt; int a; int b; int c; } P;
extern void *FUN_0017b380(int);
extern P *EffectNoLasso_construct(void *, O *);
extern void *EffectNoLasso_type(void);

int FUN_0013bc30(O *o, int a, int b, int c)
{
    P *s3 = 0;
    O *p;
    O *q;
    V *v;
    char *x;
    p = o->vt[42].f((char *)o + o->vt[42].d);
    v = p->vt + 4;
    x = (char *)p + v->d;
    if (v->f(x, EffectNoLasso_type()) == 0) {
        s3 = EffectNoLasso_construct(FUN_0017b380(24), o);
        s3->a = a;
        s3->b = b;
        s3->c = c;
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
