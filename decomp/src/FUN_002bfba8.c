#include "../include/function_names.h"
typedef signed char s8; typedef short s16; typedef int s32;
typedef struct E { s16 off; s16 pad2; void (*fn)(void *, s32); } E;
typedef struct VT { char pad[0x20]; E e; } VT;
typedef struct O { VT *vt; } O;
typedef struct Q { s32 pad; s32 (*f)(void *); } Q;
typedef struct P { char pad[8]; Q *q; } P;
void StandardEffects_v3(O *arg0, P *arg1) {
    E *e = &arg0->vt->e;
    void *self = (char *)arg0 + e->off;
    e->fn(self, arg1->q->f(arg0));
}
