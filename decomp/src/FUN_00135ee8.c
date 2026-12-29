#include "../include/function_names.h"
typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O { V *vt; } O;
extern void *FUN_0017b380(int);
extern void *EffectFlashFadeActor_construct(void *, O *, int);
extern void *EffectFlashFadeActor_type(void);

int FUN_00135ee8(O *o, int a)
{
    O *p;
    O *q;
    V *e;
    void *s;
    char *c;
    p = o->vt[42].f((char *)o + o->vt[42].d);
    e = p->vt + 4;
    c = (char *)p + e->d;
    if (e->f(c, EffectFlashFadeActor_type()) != 0) {
        return 0;
    }
    s = EffectFlashFadeActor_construct(FUN_0017b380(0x14), o, a);
    q = o->vt[42].f((char *)o + o->vt[42].d);
    q->vt[2].f((char *)q + q->vt[2].d, s);
    return 1;
}
