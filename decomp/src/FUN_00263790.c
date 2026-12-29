#include "../include/common.h"

typedef struct Obj Obj;
/* Handle de objeto: so o ponteiro. */
typedef struct Handle { Obj *p; } Handle;

/* Os dois handles locais, vizinhos na pilha como no jogo. */
typedef struct Pair { Handle a, b; } __attribute__((aligned(16))) Pair;

extern void FUN_00393d30(Handle *, s32);
extern Obj *FUN_00393d48(Handle *);
extern void FUN_00134df8(Obj *, s32, Obj *);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *h_obj(Handle *h)
{
    return FUN_00393d48(h);
}

/* Comando de script: efeito entre dois objetos (args[1] e args[4]), so para o tipo 1. */
s32 FUN_00263790(void *vm, s32 *args)
{
    Pair h;

    h_init(&h.a, args[1]);
    h_init(&h.b, args[4]);
    if (h.a.p != 0 && h.b.p != 0) {
        if (args[2] == 1) {
            Obj *o = h_obj(&h.a);

            FUN_00134df8(o, args[3], h_obj(&h.b));
        }
    }
    return 0;
}
