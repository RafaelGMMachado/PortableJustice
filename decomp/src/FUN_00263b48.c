#include "../include/common.h"

typedef struct Obj Obj;
/* Handle de objeto: so o ponteiro. */
typedef struct Handle { Obj *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern Obj *FUN_00393d48(Handle *);
extern void FUN_0013f630(Obj *, s32);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Comando de script: passa args[2] ao objeto args[1]. */
s32 FUN_00263b48(void *vm, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0)
        FUN_0013f630(FUN_00393d48(&h), args[2]);
    return 0;
}
