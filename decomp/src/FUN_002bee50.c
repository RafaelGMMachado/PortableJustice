#include "../include/function_names.h"
typedef signed short s16; typedef int s32;
struct VEnt { s16 delta; s16 index; void *(*fn)(void *); };
struct VArg { s16 delta; s16 index; void (*fn)(void *, s32); };
typedef struct Node { char *vt; } Node;
typedef struct Obj { char *vt; char pad[0x2D8 - 4]; s32 time; } Obj;
extern void StandardAction_v3(void *, s32);
extern s32 D_003F736C;

void StandardBehavior_v3(Obj *self, s32 arg)
{
    struct VEnt *e;
    struct VArg *a;
    Node *p;
    Node *q;

    StandardAction_v3((char *)self + 0x120, arg);
    e = (struct VEnt *)(self->vt + 0x48);
    p = (Node *)e->fn((char *)self + e->delta);
    e = (struct VEnt *)(p->vt + 0x30);
    q = (Node *)e->fn((char *)p + e->delta);
    a = (struct VArg *)(q->vt + 0x18);
    a->fn((char *)q + a->delta, arg);
    self->time = D_003F736C;
}
