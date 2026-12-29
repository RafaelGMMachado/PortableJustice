#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj Obj;
/* Handle de objeto: so o ponteiro. */
typedef struct Handle { Obj *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern char D_006C7400[];
extern char D_003E20A0[];
extern void debug_print(s32, char *, ...);
extern void FUN_0013bc30(Obj *, s32, s32, s32);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* get() inline do handle: devolve o objeto nulo quando vazio. */
static inline Obj *h_get(Handle *h)
{
    if (h->p)
        return h->p;
    return (Obj *)D_006C7400;
}

/* Comando de script: tres opcoes booleanas para o objeto; avisa se ele nao existe. */
s32 FUN_00263408(void *vm, s32 *args)
{
    Handle h;
    Obj *o;

    h_init(&h, args[1]);
    o = h_get(&h);
    if (o != 0) {
        FUN_0013bc30(o, args[2] != 0, args[3] != 0, args[4] != 0);
        return 1;
    }
    debug_print(0x1000, D_003E20A0);
    return 0;
}
