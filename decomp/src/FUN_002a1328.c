/* Grava um f32 no objeto i da tabela de handles pela vtable (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

extern Handle D_006CA758[];
extern void *handle_target(Handle *);

void FUN_002a1328(s32 i, f32 v)
{
    Handle *h = &D_006CA758[i];
    Obj *o;
    VEnt *e;

    if (!h->p)
        o = 0;
    else
        o = handle_target(h);
    e = &o->vt[6];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}
