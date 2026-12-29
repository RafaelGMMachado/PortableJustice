#include "../include/function_names.h"
typedef struct VE { short d; short i; void *(*fn)(void *); } VE;
typedef struct VI { short d; short i; void (*fn)(void *, int); } VI;
typedef struct VG { short d; short i; float (*fn)(void *); } VG;
typedef struct VF { short d; short i; void (*fn)(void *, float); } VF;
typedef struct Obj { char *vt; } Obj;

static __inline__ void *vget(void *o, int k)
{
    VE *e = &(*(VE **)o)[k];
    return e->fn((char *)o + e->d);
}

int BehaviorlessTileActor_v27(void *self, char *p)
{
    char *start = p;
    void *a;
    void *x;
    void *y;
    VI *s;
    VG *g;
    VF *e;
    char *tgt;

    a = vget(self, 39);
    s = &(*(VI **)a)[9];
    s->fn((char *)a + s->d, *(int *)((p += 4) - 4));
    x = vget(self, 41);
    e = &(*(VF **)x)[10];
    tgt = (char *)x + e->d;
    y = vget(self, 41);
    g = &(*(VG **)y)[9];
    e->fn(tgt, g->fn((char *)y + g->d) * *(float *)((p += 4) - 4));
    return p - start;
}
