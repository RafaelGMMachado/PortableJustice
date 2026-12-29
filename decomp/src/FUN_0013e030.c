#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
typedef struct P { char pad[8]; V *vt; } P;
extern void *FUN_0017b380(int);
extern P *EffectZatannaLift_construct(void *, O *);
extern void *EffectZatannaLift_type(void);

int FUN_0013e030(O *o)
{
    P *s3 = 0;
    O *p;
    O *q;
    V *e;
    char *a;
    p = o->vt[42].f((char *)o + o->vt[42].d);
    e = p->vt + 4;
    a = (char *)p + e->d;
    if (e->f(a, EffectZatannaLift_type()) == 0) {
        s3 = EffectZatannaLift_construct(FUN_0017b380(12), o);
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
