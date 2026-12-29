/* Lê um f32 do objeto i da tabela de handles pela vtable (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

extern Handle D_006CA758[];
extern void *handle_target(Handle *);

f32 FUN_002a12d8(s32 i)
{
    Handle *h = &D_006CA758[i];
    Obj *o = 0;
    VEnt *e;

    if (h->p)
        o = handle_target(h);
    e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}
