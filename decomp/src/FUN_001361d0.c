#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
extern void *FUN_0017b380(int);
extern void *EffectE7L1RecycleOneshot_construct(void *, O *, int);
extern void *EffectE7L1RecycleOneshot_type(void);

int FUN_001361d0(O *o, int a)
{
    O *p;
    O *q;
    V *e;
    void *s;
    char *c;
    p = o->vt[42].f((char *)o + o->vt[42].d);
    e = p->vt + 4;
    c = (char *)p + e->d;
    if (e->f(c, EffectE7L1RecycleOneshot_type()) != 0) {
        return 0;
    }
    s = EffectE7L1RecycleOneshot_construct(FUN_0017b380(0x14), o, a);
    q = o->vt[42].f((char *)o + o->vt[42].d);
    q->vt[2].f((char *)q + q->vt[2].d, s);
    return 1;
}
