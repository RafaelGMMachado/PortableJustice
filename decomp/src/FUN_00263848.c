#include "../include/common.h"

typedef struct Obj Obj;
/* Handle de objeto: so o ponteiro. */
typedef struct Handle { Obj *p; } Handle;

/* Os dois handles locais, vizinhos na pilha como no jogo. */
typedef struct Pair { Handle a, b; } __attribute__((aligned(16))) Pair;

extern void FUN_00393d30(Handle *, s32);
extern Obj *FUN_00393d48(Handle *);
extern void FUN_0011f010(Obj *, s32);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Comando de script: passa args[3] ao objeto args[1], so para o tipo 1. */
s32 FUN_00263848(void *vm, s32 *args)
{
    Pair h;

    h_init(&h.a, args[1]);
    if (h.a.p != 0) {
        h_init(&h.b, args[3]);
        if (args[2] == 1)
            FUN_0011f010(FUN_00393d48(&h.a), args[3]);
    }
    return 0;
}
