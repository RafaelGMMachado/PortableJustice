#include "../include/function_names.h"
typedef int s32;
struct VEnt { short delta; short index; void *(*fn)(void *, ...); };
struct Obj { struct VEnt *vt; };
typedef struct Self { struct VEnt *vt; char sub[4]; } Self;

void StandardAction_v3();

#define VC(o, n) (((struct Obj *)(o))->vt[n].fn((char *)(o) + ((struct Obj *)(o))->vt[n].delta))

void ImmobileBehavior_v3(Self *self, s32 arg1) {
    struct Obj *a;
    struct Obj *b;

    StandardAction_v3(self->sub, arg1);
    a = VC(self, 9);
    b = VC(a, 6);
    b->vt[3].fn((char *)b + b->vt[3].delta, arg1);
}
